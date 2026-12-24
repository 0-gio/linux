#if !defined(__AVM_NET_CFG_ATHEROS_195)
#define __AVM_NET_CFG_ATHEROS_195

#include <avmnet_module.h>
#include <avmnet_config.h>
#include "../switch/atheros/atheros_mac.h"
#include "../phy/avmnet_ar803x.h"
#include "../phy/avmnet_ar8326.h"

#include <asm/mach-atheros/934x.h>

extern avmnet_module_t hw195_gmac0;
extern avmnet_module_t hw195_gmac1;

avmnet_device_t avmnet_hw195_avm_device_0 ____cacheline_aligned =
{
   .device            = NULL,
   .device_name       = "eth0",
   .external_port_no  = 0,
   .device_ops        = {
                          /*--- .ndo_get_stats        = athr_gmac_get_stats, ---*/
                          .ndo_open             = athr_gmac_open,
                          .ndo_stop             = athr_gmac_stop,
                          /*--- .ndo_do_ioctl         = athr_gmac_do_ioctl, ---*/
                          .ndo_tx_timeout       = athr_gmac_tx_timeout,
                          .ndo_start_xmit       = athr_gmac_hard_start
                        },
   .mac_module        = &hw195_gmac0,
   /*--- .vlanID      = 0, ---*/ /*--- 0 ist keine gültige vlanID - eth0 hat hier kein VLAN ---*/
   .sizeof_priv       = sizeof(struct athr_gmac_privdata),
   .device_setup      = athr_gmac_setup_eth,
   .device_setup_priv = athr_gmac_setup_eth_priv,
};

avmnet_device_t avmnet_hw195_avm_device_1 ____cacheline_aligned =
{
   .device            = NULL,
   .device_name       = "eth3",
   .external_port_no  = 3,
   .device_ops        = {
                          /*--- .ndo_get_stats        = athr_gmac_get_stats, ---*/
                          .ndo_open             = athr_gmac_open,
                          .ndo_stop             = athr_gmac_stop,
                          /*--- .ndo_do_ioctl         = athr_gmac_do_ioctl, ---*/
                          .ndo_tx_timeout       = athr_gmac_tx_timeout,
                          .ndo_start_xmit       = athr_gmac_hard_start
                        },
   .mac_module        = &hw195_gmac1,
   .vlanID            = 1,
   .sizeof_priv       = sizeof(struct athr_gmac_privdata),
   .device_setup      = athr_gmac_setup_eth,
   .device_setup_priv = athr_gmac_setup_eth_priv,
};

avmnet_device_t avmnet_hw195_avm_device_2 ____cacheline_aligned =
{
   .device            = NULL,
   .device_name       = "eth2",
   .external_port_no  = 2,
   .device_ops        = {
                          /*--- .ndo_get_stats        = athr_gmac_get_stats, ---*/
                          .ndo_open             = athr_gmac_open,
                          .ndo_stop             = athr_gmac_stop,
                          /*--- .ndo_do_ioctl         = athr_gmac_do_ioctl, ---*/
                          .ndo_tx_timeout       = athr_gmac_tx_timeout,
                          .ndo_start_xmit       = athr_gmac_hard_start
                        },
   .mac_module        = &hw195_gmac1,
   .vlanID            = 2,
   .sizeof_priv       = sizeof(struct athr_gmac_privdata),
   .device_setup      = athr_gmac_setup_eth,
   .device_setup_priv = athr_gmac_setup_eth_priv,
};

avmnet_device_t avmnet_hw195_avm_device_3 ____cacheline_aligned =
{
   .device            = NULL,
   .device_name       = "eth1",
   .external_port_no  = 1,
   .device_ops        = {
                          /*--- .ndo_get_stats        = athr_gmac_get_stats, ---*/
                          .ndo_open             = athr_gmac_open,
                          .ndo_stop             = athr_gmac_stop,
                          /*--- .ndo_do_ioctl         = athr_gmac_do_ioctl, ---*/
                          .ndo_tx_timeout       = athr_gmac_tx_timeout,
                          .ndo_start_xmit       = athr_gmac_hard_start
                        },
   .mac_module        = &hw195_gmac1,
   .vlanID            = 3,
   .sizeof_priv       = sizeof(struct athr_gmac_privdata),
   .device_setup      = athr_gmac_setup_eth,
   .device_setup_priv = athr_gmac_setup_eth_priv,
};

avmnet_device_t *avmnet_hw195_avm_devices[] = {
    &avmnet_hw195_avm_device_0,
    &avmnet_hw195_avm_device_1,
    &avmnet_hw195_avm_device_2,
    &avmnet_hw195_avm_device_3
}; 

avmnet_module_t avmnet_HW195 ____cacheline_aligned =
{
    .name           = "athmac",
    .type           = avmnet_modtype_switch,
    .priv           = NULL,
    .initdata       = { .mac = { .flags = 0 }},

    .init           = athmac_init,
    .setup          = athmac_setup,
    .exit           = athmac_exit,
    
    .parent         = NULL,
    .num_children   = 2,
    .children       = { &hw195_gmac0, &hw195_gmac1 }
};

extern avmnet_module_t hw195_ath_switch, hw195_module_eth0, hw195_module_eth1, hw195_module_eth2, hw195_module_eth3;

avmnet_device_t *hw195_mac0_net_devices[] = { &avmnet_hw195_avm_device_0 };
avmnet_device_t *hw195_mac1_net_devices[] = { &avmnet_hw195_avm_device_1, &avmnet_hw195_avm_device_2, &avmnet_hw195_avm_device_3};

avmnet_module_t hw195_gmac0 ____cacheline_aligned =
{
    .name           = "gmac0",
    .type           = avmnet_modtype_switch,
    .priv           = NULL,
    .initdata.mac   = { .flags = AVMNET_CONFIG_FLAG_BASEADDR | AVMNET_CONFIG_FLAG_IRQ, 
                        .base_addr = ATH_GE0_BASE, 
                        .irq = ATH_CPU_IRQ_GE0,
                        .mac_nr = 0 
                      },

    .init           = athmac_gmac_init,
    .setup          = athmac_gmac_setup,
    .exit           = athmac_gmac_exit,

    .reg_read       = athmac_reg_read,
    .reg_write      = athmac_reg_write,
    .lock           = athmac_lock,
    .unlock         = athmac_unlock,
    .status_changed = athmac_status_changed,
    .poll           = athmac_poll,
    .set_status     = athmac_set_status,
    .setup_irq      = athmac_setup_irq,

    .parent         = &avmnet_HW195,
    .num_children   = 1,
    .children       = { &hw195_module_eth0 },
    .num_net_devices = 1,
    .net_devices    = &hw195_mac0_net_devices[0]

};

avmnet_module_t hw195_gmac1 ____cacheline_aligned =
{
    .name           = "gmac1",
    .type           = avmnet_modtype_switch,
    .priv           = NULL,
    .initdata.mac   = {  .flags = AVMNET_CONFIG_FLAG_BASEADDR | AVMNET_CONFIG_FLAG_IRQ, 
                         .base_addr = ATH_GE1_BASE, 
                         .irq = ATH_CPU_IRQ_GE1, 
                         .mac_nr = 1
                      },

    .init           = athmac_gmac_init,
    .setup          = athmac_gmac_setup,
    .exit           = athmac_gmac_exit,

    .reg_read       = athmac_reg_read,
    .reg_write      = athmac_reg_write,
    .lock           = athmac_lock,
    .unlock         = athmac_unlock,
    .status_changed = athmac_status_changed,
    .poll           = athmac_poll,
    .set_status     = athmac_set_status,
    .setup_irq      = athmac_setup_irq,

    .parent         = &avmnet_HW195,
    .num_children   = 1,
    .children       = { &hw195_ath_switch },
    .num_net_devices = 3,
    .net_devices    = &hw195_mac1_net_devices[0]
};

avmnet_module_t hw195_ath_switch ____cacheline_aligned =
{
    .name           = "ar8326",
    .type           = avmnet_modtype_switch,
    .priv           = NULL,
    .initdata       = { .swi = { .flags = AVMNET_CONFIG_FLAG_IRQ, .irq = ATH_MISC_IRQ_ENET_LINK }},

    .init           = avmnet_ar8326_init,
    .setup          = avmnet_ar8326_setup,
    .exit           = avmnet_ar8326_exit,

    .reg_read       = avmnet_s27_rd_phy,
    .reg_write      = avmnet_s27_wr_phy,
    .lock           = avmnet_s27_lock,
    .unlock         = avmnet_s27_unlock,
    .status_changed = avmnet_ar8326_status_changed,
    .poll           = avmnet_ar8326_status_poll,
    .set_status     = avmnet_ar8326_set_status,
    .setup_irq      = avmnet_ar8326_setup_interrupt,

    .parent         = &hw195_gmac1,
    .num_children   = 3,
    .children       = { &hw195_module_eth1, &hw195_module_eth2, &hw195_module_eth3 }
};

avmnet_module_t hw195_module_eth0 ____cacheline_aligned =
{
    .name           = "ar803x0",
    .device_id      = &avmnet_hw195_avm_device_0,
    .type           = avmnet_modtype_phy,
    .priv           = NULL,
    .initdata.phy   = { .flags =   AVMNET_CONFIG_FLAG_RESET 
                                 | AVMNET_CONFIG_FLAG_PHY_GBIT
                                 | AVMNET_CONFIG_FLAG_IRQ
                                 | AVMNET_CONFIG_FLAG_MDIOADDR
                                 | AVMNET_CONFIG_FLAG_RX_DELAY
                                 | AVMNET_CONFIG_FLAG_TX_DELAY,
                                 .tx_delay = 0x2d47,
                                 .rx_delay = 0x2ee,
                                 .mdio_addr = 0, 
                                 .irq = ATH_GPIO_IRQn(11), 
                                 .reset = 109 
                      },

    .init           = avmnet_ar803x_init,
    .setup          = avmnet_ar803x_setup,
    .exit           = avmnet_ar803x_exit,

    .powerup        = avmnet_ar803x_powerup,
    .powerdown      = avmnet_ar803x_powerdown,
    
    .reg_read       = 0,
    .reg_write      = 0,
    .lock           = 0,
    .unlock         = 0,
    .status_changed = 0,
    .poll           = avmnet_ar803x_status_poll,
    .setup_irq      = avmnet_ar803x_setup_interrupt,
    
    .ethtool_ops    = {
                        .get_settings   = avmnet_ar803x_ethtool_get_settings,
                        .set_settings   = avmnet_ar803x_ethtool_set_settings,
                        .get_link       = avmnet_ar803x_ethtool_get_link
                      },

    .parent         = &hw195_gmac0,
    .num_children   = 0,
    .children       = {}
};

avmnet_module_t hw195_module_eth1 ____cacheline_aligned =
{
    .name           = "ar803x1",
    .device_id      = &avmnet_hw195_avm_device_1,
    .type           = avmnet_modtype_phy,
    .priv           = NULL,
    .initdata.phy   = { .flags = AVMNET_CONFIG_FLAG_MDIOADDR | AVMNET_CONFIG_FLAG_INTERNAL, .mdio_addr = 0 },

    .init           = avmnet_ar803x_init,
    .setup          = avmnet_ar803x_setup,
    .exit           = avmnet_ar803x_exit,

    .powerup        = avmnet_ar803x_powerup,
    .powerdown      = avmnet_ar803x_powerdown,
         
    .reg_read       = 0,
    .reg_write      = 0,
    .lock           = 0,
    .unlock         = 0,
    .status_changed = 0,
    .poll           = avmnet_ar803x_status_poll,
    .setup_irq      = avmnet_ar803x_setup_interrupt,
    
    .ethtool_ops    = {
                        .get_settings   = avmnet_ar803x_ethtool_get_settings,
                        .set_settings   = avmnet_ar803x_ethtool_set_settings,
                        .get_link       = avmnet_ar803x_ethtool_get_link
                      },

    .parent         = &hw195_ath_switch,
    .num_children   = 0,
    .children       = {}
};

avmnet_module_t hw195_module_eth2 ____cacheline_aligned =
{
    .name           = "ar803x2",
    .device_id      = &avmnet_hw195_avm_device_2,
    .type           = avmnet_modtype_phy,
    .priv           = NULL,
    .initdata.phy   = { .flags = AVMNET_CONFIG_FLAG_MDIOADDR | AVMNET_CONFIG_FLAG_INTERNAL, .mdio_addr = 1 },

    .powerup        = avmnet_ar803x_powerup,
    .powerdown      = avmnet_ar803x_powerdown,
        
    .init           = avmnet_ar803x_init,
    .setup          = avmnet_ar803x_setup,
    .exit           = avmnet_ar803x_exit,
    
    .reg_read       = 0,
    .reg_write      = 0,
    .lock           = 0,
    .unlock         = 0,
    .status_changed = 0,
    .poll           = avmnet_ar803x_status_poll,
    .setup_irq      = avmnet_ar803x_setup_interrupt,

    .ethtool_ops    = {
                        .get_settings   = avmnet_ar803x_ethtool_get_settings,
                        .set_settings   = avmnet_ar803x_ethtool_set_settings,
                        .get_link       = avmnet_ar803x_ethtool_get_link
                      },

    .parent         = &hw195_ath_switch,
    .num_children   = 0,
    .children       = {}
};

avmnet_module_t hw195_module_eth3 ____cacheline_aligned =
{
    .name           = "ar803x3",
    .device_id      = &avmnet_hw195_avm_device_3,
    .type           = avmnet_modtype_phy,
    .priv           = NULL,
    .initdata.phy   = { .flags = AVMNET_CONFIG_FLAG_MDIOADDR | AVMNET_CONFIG_FLAG_INTERNAL, .mdio_addr = 2 },

    .powerup        = avmnet_ar803x_powerup,
    .powerdown      = avmnet_ar803x_powerdown,

    .init           = avmnet_ar803x_init,
    .setup          = avmnet_ar803x_setup,
    .exit           = avmnet_ar803x_exit,
    
    .reg_read       = 0,
    .reg_write      = 0,
    .lock           = 0,
    .unlock         = 0,
    .status_changed = 0,
    .poll           = avmnet_ar803x_status_poll,
    .setup_irq      = avmnet_ar803x_setup_interrupt,

    .ethtool_ops    = {
                        .get_settings   = avmnet_ar803x_ethtool_get_settings,
                        .set_settings   = avmnet_ar803x_ethtool_set_settings,
                        .get_link       = avmnet_ar803x_ethtool_get_link
                      },

    .parent         = &hw195_ath_switch,
    .num_children   = 0,
    .children       = {}
};

#endif
