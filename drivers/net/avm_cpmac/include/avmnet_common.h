
#if !defined(__AVM_NET_COMMON_)
#define __AVM_NET_COMMON_

#include <linux/netdevice.h>
#include <avmnet_module.h>

int avmnet_set_macaddr(int device_nr, struct net_device *dev);

int avmnet_timer_add(avmnet_module_t *module, avmnet_timer_enum_t type);
int avmnet_timer_del(avmnet_module_t *module, avmnet_timer_enum_t type);

unsigned int avmnet_tokenize(char          *str, 
                             const char    *delim,
                             unsigned int   max_tokens,
                             char         **tokens);

unsigned int calc_advertise_pause_param( unsigned int mac_support_sym, unsigned int mac_support_asym, enum avmnet_pause_setup pause_setup );


#endif
