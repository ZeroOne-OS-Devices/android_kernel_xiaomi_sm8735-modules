// SPDX-License-Identifier: GPL-2.0
/* Emulator only, never packed: runs the real fast mapping driver past the 4 GB wrap, the way storage does on the phone. */
#include <linux/module.h>
#include <linux/export.h>
#include <linux/iommu.h>
#include <linux/iova.h>
#include <linux/scatterlist.h>
#include <linux/platform_device.h>
#include <linux/random.h>
#include <linux/dma-map-ops.h>
#include <linux/dma-mapping-fast.h>
#include <linux/io-pgtable-fast.h>
#include <linux/qcom-io-pgtable.h>
#include <linux/qcom-iommu-util.h>
#undef EXPORT_SYMBOL
#define EXPORT_SYMBOL(x)
#undef EXPORT_SYMBOL_GPL
#define EXPORT_SYMBOL_GPL(x)
static struct iommu_domain tdom;
#define iommu_get_domain_for_dev(d) (&tdom)
#define qcom_iommu_get_msi_size(d, s) (-ENODEV)
#define qcom_iommu_get_mappings_configuration(d) (-ENODEV)
#define qcom_iommu_get_resv_regions(d, l) do { } while (0)
#undef pr_fmt
#include "../../ack73/drivers/iommu/io-pgtable-fast.c"
#undef pr_fmt
#define pr_fmt(fmt) fmt
#include "../../ack73/drivers/iommu/qcom-dma-iommu-generic.c"
#include FASTSRC

#define LIVE 32
#define SEGS 128
static struct { struct scatterlist sg[SEGS]; int n; } *live;
static const struct iommu_domain_ops tops;

static int run(struct device *dev, u64 end, u64 want, const char *what)
{
	struct qcom_io_pgtable_info info = { .iova_base = 0, .iova_end = end,
		.cfg = { .ias = 32, .oas = 48, .pgsize_bitmap = SZ_4K, .coherent_walk = true } };
	struct io_pgtable *iop = av8l_fast_alloc_pgtable(&info.cfg, NULL);
	struct dma_fast_smmu_mapping *m;
	u64 done = 0, last = 0; int i, k, r = 0, wraps = 0, refused = 0;

	if (!iop) return -ENOMEM;
	iop->ops = iop->ops; iop->cfg = info.cfg;
	memset(&tdom, 0, sizeof(tdom)); tdom.ops = &tops;
	tdom.geometry.aperture_end = end;
	r = fast_smmu_init_mapping(dev, &tdom, &iop->ops);
	if (r) return r;
	m = fast_smmu_lookup_mapping(&tdom);
	for (k = 0; done < want; k = (k + 1) % LIVE) {
		struct scatterlist *s; int nr = 1 + get_random_u32() % SEGS; u64 at, len = 0;

		if (live[k].n) { fast_smmu_unmap_sg(dev, live[k].sg, live[k].n, DMA_FROM_DEVICE, DMA_ATTR_FORCE_COHERENT | DMA_ATTR_SKIP_CPU_SYNC); live[k].n = 0; }
		sg_init_table(live[k].sg, nr);
		for_each_sg(live[k].sg, s, nr, i) {
			unsigned int l = SZ_4K << (get_random_u32() % 5);
			sg_set_page(s, pfn_to_page(PHYS_PFN(virt_to_phys(live)) + get_random_u32() % 4096), l, 0); len += l;
		}
		if (!fast_smmu_map_sg(dev, live[k].sg, nr, DMA_FROM_DEVICE, DMA_ATTR_FORCE_COHERENT | DMA_ATTR_SKIP_CPU_SYNC)) { refused++; if (refused > 100000) break; done += SZ_4K; continue; }
		live[k].n = nr; at = sg_dma_address(live[k].sg);
		if (at < last) wraps++;
		last = at; done += len;
		if (at + len - 1 > end) { pr_err("LABFAST %s: %llx+%llx is outside\n", what, at, len); r = -ERANGE; break; }
		for_each_sg(live[k].sg, s, nr, i) {
			unsigned int o;
			for (o = 0; o < s->length; o += SZ_4K, at += SZ_4K)
				if (av8l_fast_iova_to_phys(&iop->ops, at) != sg_phys(s) + o) { pr_err("LABFAST %s: wrong page at %llx\n", what, at); r = -EIO; goto out; }
		}
		cond_resched();
	}
out:
	for (k = 0; k < LIVE; k++) { if (live[k].n) fast_smmu_unmap_sg(dev, live[k].sg, live[k].n, DMA_FROM_DEVICE, DMA_ATTR_FORCE_COHERENT | DMA_ATTR_SKIP_CPU_SYNC); live[k].n = 0; }
	pr_info("LABFAST %s: result %d, %llu MB mapped, %d wraps, %d refused, bits left %u\n", what, r, done >> 20, wraps, refused, bitmap_weight(m->bitmap, m->num_4k_pages));
	fast_smmu_put_dma_cookie(&tdom); av8l_fast_free_pgtable(iop);
	return r;
}
static int __init labfast_init(void)
{
	struct platform_device *p = platform_device_register_simple("labfast", -1, NULL, 0);
	int r;

	if (IS_ERR(p)) return PTR_ERR(p);
	live = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO, get_order(LIVE * sizeof(*live)));
	if (!live) return -ENOMEM;
	r = run(&p->dev, SZ_4G - 1, 20ULL * SZ_1G, "4 GB like UFS");
	if (!r) r = run(&p->dev, SZ_64M - 1, SZ_1G, "64 MB, runs full");
	pr_info("LABFAST FINISHED %d\n", r);
	return r;
}
module_init(labfast_init);
MODULE_DESCRIPTION("ZeroOne lab: fast mapping test");
MODULE_LICENSE("GPL");
