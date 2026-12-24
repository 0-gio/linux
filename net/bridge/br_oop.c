#include <linux/cache.h>
#include <linux/skbuff.h>
#include <linux/kmod.h>
#include <linux/vmalloc.h>
#include <linux/netdevice.h>
#include <linux/module.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/in.h>
#include <linux/if_vlan.h>
#include <net/route.h>
#include <net/ip.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <net/netfilter/nf_nat_core.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_core.h>
#include <linux/netfilter/nf_conntrack_common.h>
#include <linux/netfilter_ipv4/ip_tables.h>
#include <linux/proc_fs.h>
#include <linux/kernel.h>

enum {
	BR_NOLOOP,
	BR_LOOP
};

unsigned int broop = 0;

#ifdef CONFIG_PROC_FS

static ssize_t broop_read(struct file *file, char __user *buf, size_t size, loff_t *ppos)
{
	int len = 0;

	len = sprintf(buf, "%d\n", broop);
	printk(KERN_NOTICE "%d\n", broop);

	*ppos = len;

	return 0;
}

static ssize_t broop_ctrl(struct file *file, const char __user *buffer, size_t length, loff_t *data)
{
	int tmp = 0;

	tmp = simple_strtol(buffer, NULL, 0);

	if(tmp==BR_NOLOOP || tmp==BR_LOOP)
		broop = tmp;
       
	return length;
}

static const struct file_operations broop_ctrl_proc_ops = {
	.write = broop_ctrl,
	.read = broop_read,
};
#endif

static int __init init(void)
{
#ifdef CONFIG_PROC_FS
	struct proc_dir_entry *p;

	p = proc_create("broop", 0600, NULL, &broop_ctrl_proc_ops);
#endif
	return 0;
}

static void __exit fini(void)
{
#ifdef CONFIG_PROC_FS
	remove_proc_entry("broop", NULL);
#endif
}

EXPORT_SYMBOL(broop);

module_init(init);
module_exit(fini);
MODULE_LICENSE("GPL");
