// labrsc: emulator only. Answers the power controller's requests like the hardware does: clears the trigger, raises "done"
#include <linux/module.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/kprobes.h>
#define DRV 0x217a20000UL
static void __iomem *b, *gic; static struct task_struct *t; static unsigned long n;
static int run(void *x)
{
	void __iomem *tcs = b + 0xd00; int i, k;
	while (!kthread_should_stop()) {
		for (i = 0; i < 8; i++) {
			void __iomem *c = tcs + 672 * i + 0x24;
			if (!(readl(c) & BIT(24))) continue;
			for (k = 0; k < 16; k++) writel(BIT(16) | BIT(8) | BIT(0), tcs + 672 * i + 24 * k + 0x40);
			writel(readl(c) & ~BIT(24), c);
			if (!(readl(tcs) & BIT(i))) { n++; continue; }	/* nobody waits for this one */
			writel(0, tcs + 0x08); writel(BIT(i), tcs + 0x04); wmb();
			for (k = 0; !(readl(tcs + 0x08) & BIT(i)); k++) {
				if (!k) writel(BIT((32 + 5) % 32), gic + 0x200 + 4 * ((32 + 5) / 32));
				if (kthread_should_stop()) return 0;
				usleep_range(10, 30);
				if (k == 100000) pr_info("labrsc: no answer from handler: tcs %d status %x clear %x enable %x ispend %x isen %x\n", i, readl(tcs+4), readl(tcs+8), readl(tcs), readl(gic+0x204), readl(gic+0x104));
			}
			writel(0, tcs + 0x04); writel(0, tcs + 0x08); n++;
			if (!(n % 100)) pr_info("labrsc: %lu requests answered\n", n);
		}
		cond_resched(); cpu_relax();
		{ static unsigned long l; if (time_after(jiffies, l + 20*HZ)) { l = jiffies; pr_info("labrsc: idle, answered %lu, control %x %x %x %x %x %x %x %x\n", n, readl(tcs+0x24), readl(tcs+672+0x24), readl(tcs+672*2+0x24), readl(tcs+672*3+0x24), readl(tcs+672*4+0x24), readl(tcs+672*5+0x24), readl(tcs+672*6+0x24), readl(tcs+672*7+0x24)); } }
	}
	return 0;
}
/* The emulator's interrupt controller has 224 lines, the phone's 988 and more: let the drivers have the others too */
static int type_ret(struct kretprobe_instance *ri, struct pt_regs *regs) { regs->regs[0] = 0; return 0; }
static struct kretprobe rp = { .kp.symbol_name = "__irq_set_trigger", .handler = type_ret, .maxactive = 64 };
/* The display and camera resource managers wait for an interrupt that never comes here: done at once */
#include <linux/completion.h>
#include <soc/qcom/crm.h>
struct crm_sw_votes {
	struct crm_cmd cmd;
	struct completion compl;
	bool in_progress;
	wait_queue_head_t wait;
};
static int crm_wait(struct kprobe *p, struct pt_regs *regs)
{
	struct completion *c = (void *)regs->regs[0]; char b[96];
	if ((unsigned long)c < PAGE_OFFSET) return 0;
	snprintf(b, sizeof(b), "%ps", (void *)regs->regs[30]);
	if (strstr(b, "crm_v2")) { container_of(c, struct crm_sw_votes, compl)->in_progress = false; complete(c); }
	return 0;
}
static struct kprobe cw = { .symbol_name = "wait_for_completion_timeout", .pre_handler = crm_wait };
static int __init in(void)
{
	pr_info("labrsc: crm wait probe %d\n", register_kprobe(&cw));
	pr_info("labrsc: gic_set_type probe %d\n", register_kretprobe(&rp));
	b = ioremap(DRV, 0x10000); gic = ioremap(0x08000000, 0x10000);
	if (!b || !gic) return -ENOMEM;
	{ int i; for (i = 0; i < 8; i++) writel(1, b + 0xd00 + 672 * i + 0x28); }
	t = kthread_run(run, NULL, "labrsc"); return PTR_ERR_OR_ZERO(t);
}
module_init(in); MODULE_DESCRIPTION("emulator power controller"); MODULE_LICENSE("GPL");
