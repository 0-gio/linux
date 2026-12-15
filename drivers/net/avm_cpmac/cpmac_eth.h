
struct net_device *
cpmac_register_eth_device(char *name,
                          struct net_device *real_dev,
					      unsigned short VID);

struct net_device *
cpmac_register_wan_device(char *name,
                          struct net_device *real_dev,
					      unsigned short VID);

void cpmac_unregister_device(struct net_device *dev);

void cpmac_update_device(struct net_device *dev, unsigned short VID);
