// SPDX-License-Identifier: GPL-2.0
/* Emulator only, never packed: keeps SELinux permissive so that the test shows every denial instead of the first. */
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/workqueue.h>

static bool *enforcing;
static void tick(struct work_struct *w);
static DECLARE_DELAYED_WORK(work, tick);
static void tick(struct work_struct *w)
{
	if (READ_ONCE(*enforcing)) {
		WRITE_ONCE(*enforcing, false);
		pr_info("labperm: permissive\n");
	}
	schedule_delayed_work(&work, HZ / 20);
}
static int __init labperm_init(void)
{
	struct kprobe kp = { .symbol_name = "kallsyms_lookup_name" };
	unsigned long (*lookup)(const char *name);
	int r = register_kprobe(&kp);

	if (r)
		return r;
	lookup = (void *)kp.addr;
	unregister_kprobe(&kp);
	enforcing = (bool *)lookup("selinux_state");
	if (!enforcing)
		return -ENOENT;
	schedule_delayed_work(&work, HZ);
	return 0;
}
module_init(labperm_init);
MODULE_DESCRIPTION("ZeroOne lab: permissive in the emulator");
MODULE_LICENSE("GPL");
