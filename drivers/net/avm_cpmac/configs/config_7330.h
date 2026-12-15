#if !defined(__AVMNET_CFG_HW179_)
#define __AVMNET_CFG_HW179_

#include <avmnet_module.h>
#include <avmnet_config.h>
#include "../phy/avmnet_ar803x.h"
#include "../switch/ifx/ar9/swi_ar9.h"
#include "../switch/ifx/ar9/mac_ar9.h"

extern avmnet_module_t hw179_avmnet_mac_ar9_0;
extern avmnet_module_t hw179_avmnet_mac_ar9_1;

avmnet_device_t hw179_avmnet_avm_device_0 =
{
   .device            = NULL,
   .device_name       = "eth0",
   .external_port_no  = 0,
   .device_ops        = {
                             .ndo_init             = avmnet_swi_ar9_eth_init,
                             .ndo_get_stats        = avmnet_swi_ar9_get_net_device_stats,
                             .ndo_open             = avmnet_netdev_open,
                             .ndo_stop             = avmnet_netdev_stop,
                             .ndo_set_mac_address  = avmnet_swi_ar9_set_mac_address,
                             .ndo_do_ioctl         = avmnet_swi_ar9_ioctl,
                             .ndo_tx_timeout       = avmnet_swi_ar9_tx_timeout,
                             .ndo_start_xmit       = avmnet_swi_ar9_start_xmit
                        },
   .sizeof_priv       = sizeof(struct avmnet_swi_ar9_eth_priv),
   .device_setup      = avmnet_swi_ar9_setup_eth,
   .device_setup_priv = avmnet_swi_ar9_setup_eth_priv,
   .mac_module        = &hw179_avmnet_mac_ar9_0,
};

avmnet_device_t hw179_avmnet_avm_device_1 =
{
   .device            = NULL,
   .device_name       = "eth1",
   .external_port_no  = 1,
   .device_ops        = {
                            .ndo_init             = avmnet_swi_ar9_eth_init,
                            .ndo_get_stats        = avmnet_swi_ar9_get_net_device_stats,
                            .ndo_open             = avmnet_netdev_open,
                            .ndo_stop             = avmnet_netdev_stop,
                            .ndo_set_mac_address  = avmnet_swi_ar9_set_mac_address,
                            .ndo_do_ioctl         = avmnet_swi_ar9_ioctl,
                            .ndo_tx_timeout       = avmnet_swi_ar9_tx_timeout,
                            .ndo_start_xmit       = avmnet_swi_ar9_start_xmit
                        },
   .sizeof_priv       = sizeof(struct avmnet_swi_ar9_eth_priv),
   .device_setup      = avmnet_swi_ar9_setup_eth,
   .device_setup_priv = avmnet_swi_ar9_setup_eth_priv,
   .mac_module        = &hw179_avmnet_mac_ar9_1,
};


avmnet_device_t *hw179_avmnet_avm_devices[] = {
    &hw179_avmnet_avm_device_0,
    &hw179_avmnet_avm_device_1
}; 

avmnet_module_t hw179_avmnet =
{
    .name               = "swi_ar9",
    .type               = avmnet_modtype_switch,
    .priv               = NULL,
    .initdata.swi       = { 
                          },
    .init               = avmnet_swi_ar9_init,
    .setup              = avmnet_swi_ar9_setup,
    .exit               = avmnet_swi_ar9_exit,
    
    .reg_read           = avmnet_swi_ar9_reg_read,
    .reg_write          = avmnet_swi_ar9_reg_write,
    .lock               = avmnet_swi_ar9_lock,
    .unlock             = avmnet_swi_ar9_unlock,
    .status_changed     = avmnet_swi_ar9_status_changed,
    .set_status         = avmnet_swi_ar9_set_status,
    .poll               = avmnet_swi_ar9_poll,
    .setup_irq          = avmnet_swi_ar9_setup_irq,
    .powerup            = avmnet_swi_ar9_powerup,
    .powerdown          = avmnet_swi_ar9_powerdown,
    
    .parent             = NULL,
    .num_children       = 2,
    .children           = { &hw179_avmnet_mac_ar9_0,
                            &hw179_avmnet_mac_ar9_1,
                          }
};


extern avmnet_module_t hw179_avmnet_phy_ar803x_0;
extern avmnet_module_t hw179_avmnet_phy_ar803x_1;

avmnet_module_t hw179_avmnet_mac_ar9_0 =
{
    .name               = "mac_ar9_0",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 0,
                            .mac_mode = MAC_MODE_RGMII_1000,
                          },
    .init               = avmnet_mac_ar9_init,
    .setup              = avmnet_mac_ar9_setup,
    .exit               = avmnet_mac_ar9_exit,
    .reg_read           = avmnet_mac_ar9_reg_read,
    .reg_write          = avmnet_mac_ar9_reg_write,
    .lock               = avmnet_mac_ar9_lock,
    .unlock             = avmnet_mac_ar9_unlock,
    .status_changed     = avmnet_mac_ar9_status_changed,
    .set_status         = avmnet_mac_ar9_set_status,
    .poll               = avmnet_mac_ar9_poll,
    .setup_irq          = avmnet_mac_ar9_setup_irq,
    .powerup            = avmnet_mac_ar9_powerup,
    .powerdown          = avmnet_mac_ar9_powerdown,

    .parent             = &hw179_avmnet,
    .num_children       = 1,
    .children           = { &hw179_avmnet_phy_ar803x_0 }
};

avmnet_module_t hw179_avmnet_mac_ar9_1 =
{
    .name               = "mac_ar9_1",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 1,
                            .mac_mode = MAC_MODE_RMII,
                          },
    .init               = avmnet_mac_ar9_init,
    .setup              = avmnet_mac_ar9_setup,
    .exit               = avmnet_mac_ar9_exit,
    
    .reg_read           = avmnet_mac_ar9_reg_read,
    .reg_write          = avmnet_mac_ar9_reg_write,
    .lock               = avmnet_mac_ar9_lock,
    .unlock             = avmnet_mac_ar9_unlock,
    .status_changed     = avmnet_mac_ar9_status_changed,
    .set_status         = avmnet_mac_ar9_set_status,
    .poll               = avmnet_mac_ar9_poll,
    .setup_irq          = avmnet_mac_ar9_setup_irq,
    .powerup            = avmnet_mac_ar9_powerup,
    .powerdown          = avmnet_mac_ar9_powerdown,
    
    .parent             = &hw179_avmnet,
    .num_children       = 1,
    .children           = { &hw179_avmnet_phy_ar803x_1 }
};

avmnet_module_t hw179_avmnet_phy_ar803x_0 =
{
    .name               = "phy_ar803x_0",
    .device_id          = &hw179_avmnet_avm_device_0,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_MDIOADDR
                                        | AVMNET_CONFIG_FLAG_RESET
                                        | AVMNET_CONFIG_FLAG_PHY_GBIT,

                            .mdio_addr = 0x00,
                            .reset = 36
                          },
    .init               = avmnet_ar803x_init,
    .setup              = avmnet_ar803x_setup,
    .exit               = avmnet_ar803x_exit,

    .reg_read           = 0,
    .reg_write          = 0,
    .lock               = 0,
    .unlock             = 0,
    .status_changed     = 0,
    .poll               = avmnet_ar803x_status_poll,
    .setup_irq          = avmnet_ar803x_setup_interrupt,
    .powerup            = avmnet_ar803x_powerup,
    .powerdown          = avmnet_ar803x_powerdown,
    
    .ethtool_ops        = {
                            .get_settings   = avmnet_ar803x_ethtool_get_settings,
                            .set_settings   = avmnet_ar803x_ethtool_set_settings,
                            .get_link       = avmnet_ar803x_ethtool_get_link
                          },

    .parent             = &hw179_avmnet_mac_ar9_0,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw179_avmnet_phy_ar803x_1 =
{
    .name               = "phy_ar803x_1",
    .device_id          = &hw179_avmnet_avm_device_1,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_MDIOADDR
                                        | AVMNET_CONFIG_FLAG_RESET,

                            .mdio_addr = 0x01,
                            .reset = 34
                          },
    .init               = avmnet_ar803x_init,
    .setup              = avmnet_ar803x_setup,
    .exit               = avmnet_ar803x_exit,

    .reg_read           = 0,
    .reg_write          = 0,
    .lock               = 0,
    .unlock             = 0,
    .status_changed     = 0,
    .poll               = avmnet_ar803x_status_poll,
    .setup_irq          = avmnet_ar803x_setup_interrupt,
    .powerup            = avmnet_ar803x_powerup,
    .powerdown          = avmnet_ar803x_powerdown,

    .ethtool_ops        = {
                            .get_settings   = avmnet_ar803x_ethtool_get_settings,
                            .set_settings   = avmnet_ar803x_ethtool_set_settings,
                            .get_link       = avmnet_ar803x_ethtool_get_link
                          },

    .parent             = &hw179_avmnet_mac_ar9_1,
    .num_children       = 0,
    .children           = {}
};

#endif
