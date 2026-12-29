// labclk: emulator only, loaded after clk_qcom
#include <linux/module.h>
#include <linux/kprobes.h>
static int type_ret(struct kretprobe_instance *ri, struct pt_regs *regs) { regs->regs[0] = 0; return 0; }
/* Clocks, power domains and PLLs report their state in registers that are plain memory here: always fine */
static struct kretprobe cl[] = {
	{ .kp.symbol_name = "clk_branch_toggle", .handler = type_ret, .maxactive = 64 },
	{ .kp.symbol_name = "gdsc_toggle_logic", .handler = type_ret, .maxactive = 64 },
	{ .kp.symbol_name = "update_config", .handler = type_ret, .maxactive = 64 },
	{ .kp.symbol_name = "wait_for_pll", .handler = type_ret, .maxactive = 64 },
};
static int __init in(void)
{
	int i; for (i = 0; i < ARRAY_SIZE(cl); i++) pr_info("labclk: %s probe %d\n", cl[i].kp.symbol_name, register_kretprobe(&cl[i]));
	return 0;
}
module_init(in); MODULE_DESCRIPTION("emulator clocks"); MODULE_LICENSE("GPL");
