#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_l3_dect.h"
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"


int nla_l3_init(void)
{
	print_trace("");
	return 0;
}
