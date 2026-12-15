#include <linux/module.h>
#include <linux/netdevice.h>

struct net_device *(*fp_eth_oam_dev)(void) = NULL;
EXPORT_SYMBOL(fp_eth_oam_dev);
