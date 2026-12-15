#ifndef __TI_LINUX_PORTING_H__
#define __TI_LINUX_PORTING_H__

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0)
#define NETDEV_PRIV(net_dev)  (net_dev)->priv
#else
#define NETDEV_PRIV(net_dev)  netdev_priv(net_dev)
#endif


#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0)
#define FREE_NETDEV(net_dev)  kfree(net_dev)
#else
#define FREE_NETDEV(net_dev)  free_netdev(net_dev)
#endif

#endif /* __TI_LINUX_PORTING_H__ */
