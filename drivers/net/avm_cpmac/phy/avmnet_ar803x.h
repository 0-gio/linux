#if !defined(_AVM_NET_AR803X_H_)
#define _AVM_NET_AR803X_H_

#include <linux/ethtool.h>

struct athphy_config
{
    unsigned int supported;
    unsigned int advertise;
    unsigned int autoneg;
    unsigned int speed;
    unsigned int duplex;
    unsigned int port;
    unsigned int mdi;
    unsigned int rx_pause;
    unsigned int tx_pause;
};

struct athphy_context {
    avmnet_module_t         *this_module;
    unsigned short          phyAddr;
    unsigned int            reset;
    unsigned int            irq;
    unsigned int            gbit;
    struct athphy_config    config;
};

int avmnet_ar803x_status_poll(avmnet_module_t *this_module);
int avmnet_ar803x_setup_interrupt(avmnet_module_t *this_module, unsigned int on_off);
int avmnet_ar803x_setup(avmnet_module_t *this_module);
int avmnet_ar803x_init(avmnet_module_t *this_module);
int avmnet_ar803x_exit(avmnet_module_t *this_module);
int avmnet_ar803x_powerup(avmnet_module_t *this);
int avmnet_ar803x_powerdown(avmnet_module_t *this);

int avmnet_ar803x_ethtool_get_settings(avmnet_module_t *this, struct ethtool_cmd *cmd);
int avmnet_ar803x_ethtool_set_settings(avmnet_module_t *this, struct ethtool_cmd *cmd);
u32 avmnet_ar803x_ethtool_get_link(avmnet_module_t *this_module);

#endif
