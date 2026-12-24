#if !defined(__AVM_NET_CFG_HW177_)
#define __AVM_NET_CFG_HW177_

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_intern.h>
#endif

#include <avmnet_module.h>
#include <avmnet_config.h>
#include "../phy/phy_11G.h"
#include "../switch/ifx/common/swi_ifx_common.h"
#include "../switch/ifx/vr9/swi_vr9.h"
#include "../switch/ifx/vr9/mac_vr9.h"

extern avmnet_module_t hw177_avmnet_mac_vr9_0;
extern avmnet_module_t hw177_avmnet_mac_vr9_1;
extern avmnet_module_t hw177_avmnet_mac_vr9_2;
extern avmnet_module_t hw177_avmnet_mac_vr9_4;

avmnet_device_t hw177_avmnet_avm_device_0 =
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
   .sizeof_priv       = sizeof(avmnet_netdev_priv_t),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags             = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw177_avmnet_mac_vr9_4,
};

avmnet_device_t hw177_avmnet_avm_device_1 =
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
   .sizeof_priv       = sizeof(avmnet_netdev_priv_t),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags             = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw177_avmnet_mac_vr9_2,
};

avmnet_device_t hw177_avmnet_avm_device_2 =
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
   .sizeof_priv       = sizeof(avmnet_netdev_priv_t),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags             = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw177_avmnet_mac_vr9_0,
};

avmnet_device_t hw177_avmnet_avm_device_3 =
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
   .sizeof_priv       = sizeof(avmnet_netdev_priv_t),
   .device_setup      = ifx_ppa_setup_eth,
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags             = AVMNET_DEVICE_IFXPPA_ETH_LAN,
   .mac_module        = &hw177_avmnet_mac_vr9_1,
};

avmnet_device_t hw177_avmnet_avm_device_4 =
{
   .device            = NULL,
   .device_name       = "ptm_vr9",
   .external_port_no  = 255,
   .device_ops        = {
                      /*--- .ndo_get_stats          = ptm_get_stats, ---*/
                            .ndo_set_mac_address    = ifx_ppa_eth_set_mac_address,
                        },
   .sizeof_priv       = sizeof(avmnet_netdev_priv_t),
   .device_setup_priv = ifx_ppa_setup_priv,
   .flags             = AVMNET_DEVICE_IFXPPA_PTM_WAN | AVMNET_DEVICE_FLAG_WAIT_FOR_MODULE_FUNCTIONS,
   .mac_module        = NULL,
};

avmnet_device_t *hw177_avmnet_avm_devices[] = {
    &hw177_avmnet_avm_device_0,
    &hw177_avmnet_avm_device_1,
    &hw177_avmnet_avm_device_2,
    &hw177_avmnet_avm_device_3,
    &hw177_avmnet_avm_device_4
}; 

avmnet_module_t hw177_avmnet =
{
    .name               = "swi_vr9",
    .type               = avmnet_modtype_switch,
    .priv               = NULL,
    .initdata.swi       = { 
                            .flags = SWI_DISABLE_LEARNING,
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
    .suspend            = avmnet_swi_vr9_suspend,
    .resume             = avmnet_swi_vr9_resume,
    
    .parent             = NULL,
    .num_children       = 4,
    .children           = { &hw177_avmnet_mac_vr9_0,
                            &hw177_avmnet_mac_vr9_1,
                            &hw177_avmnet_mac_vr9_2,
                            &hw177_avmnet_mac_vr9_4
                          }
};


extern avmnet_module_t hw177_avmnet_phy_11G_0;
extern avmnet_module_t hw177_avmnet_phy_11G_1;
extern avmnet_module_t hw177_avmnet_phy_11G_2;
extern avmnet_module_t hw177_avmnet_phy_11G_3;

avmnet_module_t hw177_avmnet_mac_vr9_0 =
{
    .name               = "mac_vr9_0",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 0,
                            .mac_mode = MAC_MODE_RGMII_1000,
                            .flags = AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_ASYM |
                                     AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_SYM,
                          },

     MAC_VR9_STDFUNCS,

    .parent             = &hw177_avmnet,
    .num_children       = 1,
    .children           = { &hw177_avmnet_phy_11G_2 }
};

avmnet_module_t hw177_avmnet_mac_vr9_1 =
{
    .name               = "mac_vr9_1",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 1,
                            .mac_mode = MAC_MODE_RGMII_1000,
                            .flags = AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_ASYM |
                                     AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_SYM,
                          },

     MAC_VR9_STDFUNCS,
    
    .parent             = &hw177_avmnet,
    .num_children       = 1,
    .children           = { &hw177_avmnet_phy_11G_3 }
};

avmnet_module_t hw177_avmnet_mac_vr9_2 =
{
    .name               = "mac_vr9_2",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 2,
                            .mac_mode = MAC_MODE_GMII,
                            .flags = AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_ASYM |
                                     AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_SYM,
                          },

     MAC_VR9_STDFUNCS,
    
    .parent             = &hw177_avmnet,
    .num_children       = 1,
    .children           = { &hw177_avmnet_phy_11G_1 }
};

avmnet_module_t hw177_avmnet_mac_vr9_4 =
{
    .name               = "mac_vr9_4",
    .type               = avmnet_modtype_mac,
    .priv               = NULL,
    .initdata.mac       = { 
                            .mac_nr = 4,
                            .mac_mode =  MAC_MODE_GMII,
                            .flags = AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_ASYM |
                                     AVMNET_CONFIG_FLAG_MAC_SUPPORT_FC_SYM,
                          },

     MAC_VR9_STDFUNCS,

    .parent             = &hw177_avmnet,
    .num_children       = 1,
    .children           = { &hw177_avmnet_phy_11G_0 }
};

avmnet_module_t hw177_avmnet_phy_11G_0 =
{
    .name               = "phy_11G_0",
    .device_id          = &hw177_avmnet_avm_device_0,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = (AVMNET_CONFIG_FLAG_PHY_GBIT
                                     |AVMNET_CONFIG_FLAG_MDIOADDR
                                     |AVMNET_CONFIG_FLAG_INTERNAL
                                     |AVMNET_CONFIG_FLAG_POLARITY
                                     |AVMNET_CONFIG_FLAG_DEFAULT_EN_FC_RX
                                     ),
                            .polarity =
                                    (AVMNET_POLARITY_MDIX
                                     | AVMNET_POLARITY_10MBIT
//                                     | AVMNET_POLARITY_100MBIT
//                                     | AVMNET_POLARITY_1000MBIT
                                     )
                                    << AVMNET_POLARITY_B_SHIFT,
                            .mdio_addr = 0x13,
                          },

     PHY_11G_STDFUNCS,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw177_avmnet_mac_vr9_4,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw177_avmnet_phy_11G_1 =
{
    .name               = "phy_11G_1",
    .device_id          = &hw177_avmnet_avm_device_1,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = (AVMNET_CONFIG_FLAG_PHY_GBIT
                                     |AVMNET_CONFIG_FLAG_MDIOADDR
                                     |AVMNET_CONFIG_FLAG_INTERNAL
                                     |AVMNET_CONFIG_FLAG_POLARITY
                                     |AVMNET_CONFIG_FLAG_DEFAULT_EN_FC_RX
                                     ),
                            .polarity =
                                    (AVMNET_POLARITY_MDIX
                                     | AVMNET_POLARITY_10MBIT
//                                     | AVMNET_POLARITY_100MBIT
//                                     | AVMNET_POLARITY_1000MBIT
                                     )
                                    << AVMNET_POLARITY_B_SHIFT,
                            .mdio_addr = 0x11,
                          },

     PHY_11G_STDFUNCS,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw177_avmnet_mac_vr9_2,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw177_avmnet_phy_11G_2 =
{
    .name               = "phy_11G_2",
    .device_id          = &hw177_avmnet_avm_device_2,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = (AVMNET_CONFIG_FLAG_PHY_GBIT
                                     |AVMNET_CONFIG_FLAG_MDIOADDR
                                     |AVMNET_CONFIG_FLAG_POLARITY
                                     |AVMNET_CONFIG_FLAG_RESET
                                     |AVMNET_CONFIG_FLAG_DEFAULT_EN_FC_RX
                                     ),
                            .polarity =
                                    (AVMNET_POLARITY_MDIX
                                     | AVMNET_POLARITY_10MBIT
//                                     | AVMNET_POLARITY_100MBIT
//                                     | AVMNET_POLARITY_1000MBIT
                                     )
                                    << AVMNET_POLARITY_B_SHIFT,
                            .reset = 37,
                            .mdio_addr = 0x00,
                          },

     PHY_11G_STDFUNCS,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw177_avmnet_mac_vr9_0,
    .num_children       = 0,
    .children           = {}
};

avmnet_module_t hw177_avmnet_phy_11G_3 =
{
    .name               = "phy_11G_3",
    .device_id          = &hw177_avmnet_avm_device_3,
    .type               = avmnet_modtype_phy,
    .priv               = NULL,
    .initdata.phy       = {
                            .flags = (AVMNET_CONFIG_FLAG_PHY_GBIT
                                     |AVMNET_CONFIG_FLAG_MDIOADDR
                                     |AVMNET_CONFIG_FLAG_POLARITY
                                     |AVMNET_CONFIG_FLAG_RESET
                                     |AVMNET_CONFIG_FLAG_DEFAULT_EN_FC_RX
                                     ),
                            .polarity =
                                    (AVMNET_POLARITY_MDIX
                                     | AVMNET_POLARITY_10MBIT
//                                     | AVMNET_POLARITY_100MBIT
//                                     | AVMNET_POLARITY_1000MBIT
                                     )
                                    << AVMNET_POLARITY_B_SHIFT,
                            .reset = 44,
                            .mdio_addr = 0x01,
                          },

     PHY_11G_STDFUNCS,
    
    .ethtool_ops        = PHY_11G_ETHOPS,

    .parent             = &hw177_avmnet_mac_vr9_1,
    .num_children       = 0,
    .children           = {}
};

#endif
