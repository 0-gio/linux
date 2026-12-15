#if !defined(__AVM_NET_CFG_HW185_)
#define __AVM_NET_CFG_HW185_

#include <avmnet_module.h>
#include <avmnet_config.h>
#include "../phy/phy_11G.h"
#include "../switch/ifx/vr9/swi_vr9.h"
#include "../switch/ifx/vr9/mac_vr9.h"
#include "../phy/avmnet_ar803x.h"
#include "../phy/phy_wasp.h"

extern avmnet_module_t hw185_avmnet_mac_vr9_0;
extern avmnet_module_t hw185_avmnet_mac_vr9_1;
extern avmnet_module_t hw185_avmnet_mac_vr9_2;
extern avmnet_module_t hw185_avmnet_mac_vr9_4;
extern avmnet_module_t hw185_avmnet_mac_vr9_5;

avmnet_device_t hw185_avmnet_avm_device_0 =
{
   .device            = NULL,
   .device_name       = "eth0",
   .external_port_no  = 0,
   .device_ops        = {
                         .ndo_init             = ifx_ppa_eth_init,
                         .ndo_get_stats        = avmnet_swi_vr9_get_net_device_stats,
                         .ndo_open             = avmnet_netdev_open,
                         .ndo_stop             = avmnet_netdev_stop,
                         .ndo_set_mac_address  = ifx_ppa_eth_set_mac_address,
                         .ndo_do_ioctl         = ifx_ppa_eth_ioctl,
                         .ndo_tx_timeout       = ifx_ppa_eth_tx_timeout,
                         .ndo_start_xmit       = ifx_ppa_eth_hard_start_xmit
                        },
   .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags		  	  = AVMNET_DEVICE_IFXPPA_ETH_WAN | AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw185_avmnet_mac_vr9_4,
};

avmnet_device_t hw185_avmnet_avm_device_1 =
{
   .device            = NULL,
   .device_name       = "eth1",
   .external_port_no  = 1,
   .device_ops        = {
                         .ndo_init             = ifx_ppa_eth_init,
                         .ndo_get_stats        = avmnet_swi_vr9_get_net_device_stats,
                         .ndo_open             = avmnet_netdev_open,
                         .ndo_stop             = avmnet_netdev_stop,
                         .ndo_set_mac_address  = ifx_ppa_eth_set_mac_address,
                         .ndo_do_ioctl         = ifx_ppa_eth_ioctl,
                         .ndo_tx_timeout       = ifx_ppa_eth_tx_timeout,
                         .ndo_start_xmit       = ifx_ppa_eth_hard_start_xmit
                        },
   .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags		  	  = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw185_avmnet_mac_vr9_2,
};

avmnet_device_t hw185_avmnet_avm_device_2 =
{
   .device            = NULL,
   .device_name       = "eth2",
   .external_port_no  = 2,
   .device_ops        = {
                         .ndo_init             = ifx_ppa_eth_init,
                         .ndo_get_stats        = avmnet_swi_vr9_get_net_device_stats,
                         .ndo_open             = avmnet_netdev_open,
                         .ndo_stop             = avmnet_netdev_stop,
                         .ndo_set_mac_address  = ifx_ppa_eth_set_mac_address,
                         .ndo_do_ioctl         = ifx_ppa_eth_ioctl,
                         .ndo_tx_timeout       = ifx_ppa_eth_tx_timeout,
                         .ndo_start_xmit       = ifx_ppa_eth_hard_start_xmit
                        },
   .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags		  	  = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw185_avmnet_mac_vr9_0,
};

avmnet_device_t hw185_avmnet_avm_device_3 =
{
   .device            = NULL,
   .device_name       = "eth3",
   .external_port_no  = 3,
   .device_ops        = {
                         .ndo_init             = ifx_ppa_eth_init,
                         .ndo_get_stats        = avmnet_swi_vr9_get_net_device_stats,
                         .ndo_open             = avmnet_netdev_open,
                         .ndo_stop             = avmnet_netdev_stop,
                         .ndo_set_mac_address  = ifx_ppa_eth_set_mac_address,
                         .ndo_do_ioctl         = ifx_ppa_eth_ioctl,
                         .ndo_tx_timeout       = ifx_ppa_eth_tx_timeout,
                         .ndo_start_xmit       = ifx_ppa_eth_hard_start_xmit
                        },
   .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags		  	  = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw185_avmnet_mac_vr9_1,
};

avmnet_device_t hw185_avmnet_avm_device_4 =
{
   .device            = NULL,
   .device_name       = "wasp",
   .external_port_no  = 255,
   .device_ops        = {
                         .ndo_init             = ifx_ppa_eth_init,
                         .ndo_get_stats        = avmnet_swi_vr9_get_net_device_stats,
                         .ndo_open             = avmnet_netdev_open,
                         .ndo_stop             = avmnet_netdev_stop,
                         .ndo_set_mac_address  = ifx_ppa_eth_set_mac_address,
                         .ndo_do_ioctl         = ifx_ppa_eth_ioctl,
                         .ndo_tx_timeout       = ifx_ppa_eth_tx_timeout,
                         .ndo_start_xmit       = ifx_ppa_eth_hard_start_xmit
                        },
   .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags		  	  = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw185_avmnet_mac_vr9_5,
};

avmnet_device_t hw185_avmnet_avm_device_5 =
{
    .device            = NULL,
    .device_name       = "ptm_vr9",
    .external_port_no  = 255,
    .device_ops        = {
                       /*--- .ndo_get_stats          = ptm_get_stats, ---*/
                             .ndo_set_mac_address    = ifx_ppa_eth_set_mac_address,
                         },
    .sizeof_priv       = sizeof(struct ifx_ppa_privdata),
    .device_setup_priv = ifx_ppa_setup_priv,
    .flags			  = AVMNET_DEVICE_IFXPPA_PTM_WAN | AVMNET_DEVICE_FLAG_WAIT_FOR_MODULE_FUNCTIONS,
    .mac_module        = NULL,
};

avmnet_device_t *hw185_avmnet_avm_devices[] = {
    &hw185_avmnet_avm_device_0,
    &hw185_avmnet_avm_device_1,
    &hw185_avmnet_avm_device_2,
    &hw185_avmnet_avm_device_3,
    &hw185_avmnet_avm_device_4,
    &hw185_avmnet_avm_device_5
}; 

avmnet_module_t hw185_avmnet =
{
    .name               = "swi_vr9",
    .type               = avmnet_modtype_switch,
    .priv               = NULL,
    .initdata.swi       = { 
                            .flags = SWI_DISABLE_LEARNING |
                                     SWI_DISABLE_LANTIQ_PPA,
                          },
    .init               = avmnet_swi_vr9_init,
    .setup              = avmnet_swi_vr9_setup,
    .exit               = avmnet_swi_vr9_exit,
    
    .reg_read           = avmnet_swi_vr9_reg_read,
    .reg_write          = avmnet_swi_vr9_reg_write,
    .lock               = avmnet_swi_vr9_lock,
    .unlock             = avmnet_swi_vr9_unlock,
    .status_changed     = avmnet_swi_vr9_status_changed,
    .set_status         = avmnet_swi_vr9_set_status,
    .poll               = avmnet_swi_vr9_poll,
    .setup_irq          = avmnet_swi_vr9_setup_irq,
    .powerup            = avmnet_swi_vr9_powerup,
    .powerdown          = avmnet_swi_vr9_powerdown,
    
    .parent             = NULL,
    .num_children       = 5,
    .children           = {
                            &hw185_avmnet_mac_vr9_5,
                            &hw185_avmnet_mac_vr9_0,
                            &hw185_avmnet_mac_vr9_1,
                            &hw185_avmnet_mac_vr9_2,
                            &hw185_avmnet_mac_vr9_4
                          }
};


extern avmnet_module_t hw185_avmnet_phy_ar803x_0;
extern avmnet_module_t hw185_avmnet_phy_ar803x_1;
extern avmnet_module_t hw185_avmnet_phy_11G_0;
extern avmnet_module_t hw185_avmnet_phy_11G_1;
extern avmnet_module_t hw185_avmnet_phy_wasp;

avmnet_module_t hw185_avmnet_mac_vr9_0 =
{
    .name               = "mac_vr9_0",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 0,
                            .mac_mode = MAC_MODE_RGMII_1000,
                          },
    .init               = avmnet_mac_vr9_init,
    .setup              = avmnet_mac_vr9_setup,
    .exit               = avmnet_mac_vr9_exit,
    .reg_read           = avmnet_mac_vr9_reg_read,
    .reg_write          = avmnet_mac_vr9_reg_write,
    .lock               = avmnet_mac_vr9_lock,
    .unlock             = avmnet_mac_vr9_unlock,
    .status_changed     = avmnet_mac_vr9_status_changed,
    .set_status         = avmnet_mac_vr9_set_status,
    .poll               = avmnet_mac_vr9_poll,
    .setup_irq          = avmnet_mac_vr9_setup_irq,
    .powerup            = avmnet_mac_vr9_powerup,
    .powerdown          = avmnet_mac_vr9_powerdown,
    
    .parent             = &hw185_avmnet,
    .num_children       = 1,
    .children           = { &hw185_avmnet_phy_ar803x_0 }
};

avmnet_module_t hw185_avmnet_mac_vr9_1 =
{
    .name               = "mac_vr9_1",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 1,
                            .mac_mode = MAC_MODE_RGMII_1000,
                          },
    .init               = avmnet_mac_vr9_init,
    .setup              = avmnet_mac_vr9_setup,
    .exit               = avmnet_mac_vr9_exit,
    
    .reg_read           = avmnet_mac_vr9_reg_read,
    .reg_write          = avmnet_mac_vr9_reg_write,
    .lock               = avmnet_mac_vr9_lock,
    .unlock             = avmnet_mac_vr9_unlock,
    .status_changed     = avmnet_mac_vr9_status_changed,
    .set_status         = avmnet_mac_vr9_set_status,
    .poll               = avmnet_mac_vr9_poll,
    .setup_irq          = avmnet_mac_vr9_setup_irq,
    .powerup            = avmnet_mac_vr9_powerup,
    .powerdown          = avmnet_mac_vr9_powerdown,
    
    .parent             = &hw185_avmnet,
    .num_children       = 1,
    .children           = { &hw185_avmnet_phy_ar803x_1 }
};

avmnet_module_t hw185_avmnet_mac_vr9_2 =
{
    .name               = "mac_vr9_2",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 2,
                            .mac_mode = MAC_MODE_GMII,
                          },
    .init               = avmnet_mac_vr9_init,
    .setup              = avmnet_mac_vr9_setup,
    .exit               = avmnet_mac_vr9_exit,
    
    .reg_read           = avmnet_mac_vr9_reg_read,
    .reg_write          = avmnet_mac_vr9_reg_write,
    .lock               = avmnet_mac_vr9_lock,
    .unlock             = avmnet_mac_vr9_unlock,
    .status_changed     = avmnet_mac_vr9_status_changed,
    .set_status         = avmnet_mac_vr9_set_status,
    .poll               = avmnet_mac_vr9_poll,
    .setup_irq          = avmnet_mac_vr9_setup_irq,
    .powerup            = avmnet_mac_vr9_powerup,
    .powerdown          = avmnet_mac_vr9_powerdown,
    
    .parent             = &hw185_avmnet,
    .num_children       = 1,
    .children           = { &hw185_avmnet_phy_11G_1 }
};

avmnet_module_t hw185_avmnet_mac_vr9_4 =
{
    .name               = "mac_vr9_4",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 4,
                            .mac_mode =  MAC_MODE_GMII,
                          },
    .init               = avmnet_mac_vr9_init,
    .setup              = avmnet_mac_vr9_setup,
    .exit               = avmnet_mac_vr9_exit,
    
    .reg_read           = avmnet_mac_vr9_reg_read,
    .reg_write          = avmnet_mac_vr9_reg_write,
    .lock               = avmnet_mac_vr9_lock,
    .unlock             = avmnet_mac_vr9_unlock,
    .status_changed     = avmnet_mac_vr9_status_changed,
    .set_status         = avmnet_mac_vr9_set_status,
    .poll               = avmnet_mac_vr9_poll,
    .setup_irq          = avmnet_mac_vr9_setup_irq,
    .powerup            = avmnet_mac_vr9_powerup,
    .powerdown          = avmnet_mac_vr9_powerdown,
    
    .parent             = &hw185_avmnet,
    .num_children       = 1,
    .children           = { &hw185_avmnet_phy_11G_0 }
};

avmnet_module_t hw185_avmnet_mac_vr9_5 =
{
    .name               = "mac_vr9_5",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = {
                            .flags = AVMNET_CONFIG_FLAG_RX_DELAY | AVMNET_CONFIG_FLAG_TX_DELAY,
                            .mac_nr = 5,
                            .mac_mode =  MAC_MODE_RGMII_1000,
                            .rx_delay = 5,
                            .tx_delay = 1,
                          },
    .init               = avmnet_mac_vr9_init,
    .setup              = avmnet_mac_vr9_setup,
    .exit               = avmnet_mac_vr9_exit,

    .reg_read           = avmnet_mac_vr9_reg_read,
    .reg_write          = avmnet_mac_vr9_reg_write,
    .lock               = avmnet_mac_vr9_lock,
    .unlock             = avmnet_mac_vr9_unlock,
    .status_changed     = avmnet_mac_vr9_status_changed,
    .set_status         = avmnet_mac_vr9_set_status,
    .poll               = avmnet_mac_vr9_poll,
    .setup_irq          = avmnet_mac_vr9_setup_irq,
    .powerup            = avmnet_mac_vr9_powerup,
    .powerdown          = avmnet_mac_vr9_powerdown,

    .parent             = &hw185_avmnet,
    .num_children       = 1,
    .children           = { &hw185_avmnet_phy_wasp }
};

avmnet_module_t hw185_avmnet_phy_ar803x_0 =
{
    .name               = "phy_ar803x_0",
    .device_id          = &hw185_avmnet_avm_device_2,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_MDIOADDR
                                        | AVMNET_CONFIG_FLAG_RESET
                                        | AVMNET_CONFIG_FLAG_PHY_GBIT,
                            .mdio_addr = 0x00,
                            .reset = 32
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

    .parent             = &hw185_avmnet_mac_vr9_0,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw185_avmnet_phy_ar803x_1 =
{
    .name               = "phy_ar803x_1",
    .device_id          = &hw185_avmnet_avm_device_3,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_MDIOADDR
                                        | AVMNET_CONFIG_FLAG_RESET
                                        | AVMNET_CONFIG_FLAG_PHY_GBIT,
                            .mdio_addr = 0x01,
                            .reset = 44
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

    .parent             = &hw185_avmnet_mac_vr9_1,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw185_avmnet_phy_11G_0 =
{
    .name               = "phy_11G_0",
    .device_id          = &hw185_avmnet_avm_device_0,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_PHY_GBIT |
                                     AVMNET_CONFIG_FLAG_INTERNAL,
                            .mdio_addr = 0x13,
                          },
    .init               = avmnet_phy_11G_init,
    .setup              = avmnet_phy_11G_setup,
    .exit               = avmnet_phy_11G_exit,
    
    .reg_read           = avmnet_phy_11G_reg_read,
    .reg_write          = avmnet_phy_11G_reg_write,
    .lock               = avmnet_phy_11G_lock,
    .unlock             = avmnet_phy_11G_unlock,
    .status_changed     = avmnet_phy_11G_status_changed,
    .set_status         = avmnet_phy_11G_set_status,
    .poll               = avmnet_phy_11G_poll,
    .setup_irq          = avmnet_phy_11G_setup_irq,
    .powerup            = avmnet_phy_11G_powerup,
    .powerdown          = avmnet_phy_11G_powerdown,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw185_avmnet_mac_vr9_4,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw185_avmnet_phy_11G_1 =
{
    .name               = "phy_11G_1",
    .device_id          = &hw185_avmnet_avm_device_1,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = AVMNET_CONFIG_FLAG_PHY_GBIT |
                                     AVMNET_CONFIG_FLAG_INTERNAL,
                            .mdio_addr = 0x11,
                          },
    .init               = avmnet_phy_11G_init,
    .setup              = avmnet_phy_11G_setup,
    .exit               = avmnet_phy_11G_exit,
    
    .reg_read           = avmnet_phy_11G_reg_read,
    .reg_write          = avmnet_phy_11G_reg_write,
    .lock               = avmnet_phy_11G_lock,
    .unlock             = avmnet_phy_11G_unlock,
    .status_changed     = avmnet_phy_11G_status_changed,
    .set_status         = avmnet_phy_11G_set_status,
    .poll               = avmnet_phy_11G_poll,
    .setup_irq          = avmnet_phy_11G_setup_irq,
    .powerup            = avmnet_phy_11G_powerup,
    .powerdown          = avmnet_phy_11G_powerdown,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw185_avmnet_mac_vr9_2,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw185_avmnet_phy_wasp =
{
    .name               = "phy_wasp",
    .device_id          = &hw185_avmnet_avm_device_4,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .mdio_addr = 0x07,
                            .reset = 34,
                          },
    .init               = avmnet_phy_wasp_init,
    .setup              = avmnet_phy_wasp_setup,
    .exit               = avmnet_phy_wasp_exit,

    .reg_read           = avmnet_phy_wasp_reg_read,
    .reg_write          = avmnet_phy_wasp_reg_write,
    .lock               = avmnet_phy_wasp_lock,
    .unlock             = avmnet_phy_wasp_unlock,
    .status_changed     = avmnet_phy_wasp_status_changed,
    .set_status         = avmnet_phy_wasp_set_status,
    .poll               = avmnet_phy_wasp_poll,
    .setup_irq          = avmnet_phy_wasp_setup_irq,
    .powerup            = avmnet_phy_wasp_powerup,
    .powerdown          = avmnet_phy_wasp_powerdown,

    .parent             = &hw185_avmnet_mac_vr9_5,
    .num_children       = 0,
    .children           = {}
};

#endif // __AVM_NET_CFG_HW185_
