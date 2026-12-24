/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2006,2007,2008,2009,2010 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation version 2 of the License.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*------------------------------------------------------------------------------------------*/

#include <stdarg.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/timer.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#if !defined(CONFIG_NETCHIP_ADM69961)
#define CONFIG_NETCHIP_ADM69961
#endif
#include <linux/avm_event.h>
#if defined(CONFIG_MIPS_OHIO)
#include <asm/mips-boards/ohio.h>
#endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#include <linux/version.h>
#if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE)
#include <linux/env.h>
#else /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
#include <asm/mips-boards/prom.h>
#endif /*--- #else ---*/ /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
#if defined(CONFIG_ARCH_PUMA5)
#include <mach/hw_gpio.h>
#endif /*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#if defined(CONFIG_MIPS_UR8)
#include <asm/mips-boards/ur8.h>
#include <asm/mach-ur8/hw_nwss.h>
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/
#include <asm/mach_avm.h>

#include "cpmac_if.h"
#include "cpmac_const.h"
#include "cpmac_debug.h"
#include "cpphy_const.h"
#include "cpphy_types.h"
#include "cpphy_main.h"
#include "cpmac_main.h"
#include "cpphy_adm6996.h"
#include "cpphy_ar8216.h"
#include "cpphy_mdio.h"
#include "cpgmac_f.h"
#include "cpmac_product_conf.h"
#include "cpphy_mgmt.h"
#include "cpphy_if.h"
#include "cpmac_fusiv_if.h"
#include "cpmac_ar9_if.h"


MODULE_AUTHOR("Maintainer: AVM GmbH");
MODULE_DESCRIPTION("Ethernet driver for FRITZ!Box");
MODULE_LICENSE("GPL v2");

/*------------------------------------------------------------------------------------------*\
 * FIXME
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mdio_check_link_arx188(cpphy_mdio_t *mdio);

/*----------------------------------------------------------------------------------*\
 * Zugriff auf cpmac_cpphy_global aus anderen Modulen ueber phy_handle              *
\*----------------------------------------------------------------------------------*/
cpmac_global_t cpmac_global;
extern cpmac_product_struct cpmac_products;


/*------------------------------------------------------------------------------------------*\
 * Global resources                                                                         *
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)
static struct resource cpmac_resource_reset_gpio_phy0 = {
    .name = "CPMAC reset phy 0",
    .flags = IORESOURCE_IO		
};

static struct resource cpmac_resource_reset_gpio_phy1 = {
    .name = "CPMAC reset phy 1",
    .flags = IORESOURCE_IO		
};
#endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void cpphy_entry_invalid_product_warning(void) {
    DEB_ERR("*****************************************************************************\n");
    DEB_ERR("*****************************************************************************\n");
    DEB_ERR("*****************************************************************************\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("*** ATTENTION! There is no valid ethernet configuration for this product! ***\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("***                                                                       ***\n");
    DEB_ERR("*****************************************************************************\n");
    DEB_ERR("*****************************************************************************\n");
    DEB_ERR("*****************************************************************************\n");
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int cpphy_entry_check_for_emv(void) {
    unsigned long long m0, m1, m2, m3, m4, m5, mac;
    unsigned char *macstring = prom_getenv("maca");
    if(macstring == NULL)
        return 0;

    sscanf(macstring, "%llx:%llx:%llx:%llx:%llx:%llx", &m0, &m1, &m2, &m3, &m4, &m5);
    mac =   ((m0 & 0xff) << 40)
          | ((m1 & 0xff) << 32)
          | ((m2 & 0xff) << 24)
          | ((m3 & 0xff) << 16)
          | ((m4 & 0xff) <<  8)
          | ((m5 & 0xff) <<  0);

    return (   0
            || ((mac >= 0x001C4A000000ull) && (mac <= 0x001C4AFFFFFFull))
            || ((mac >= 0x001F3F000000ull) && (mac <= 0x001F3F345DC9ull))
            || ((mac >= 0x001F3F3AE817ull) && (mac <= 0x001F3F6DE11Cull))
            || ((mac >= 0x0024FE000000ull) && (mac <= 0x0024FE1EE1F9ull)) 
           );
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void cpphy_entry_set_config(unsigned char                instance, 
                                   cpmac_product_config_struct *config,
                                   unsigned char                phy_number) {
    cpphy_global_t *cpphy = &cpmac_global.cpphy[instance];
    cpphy_mdio_t *mdio = &cpphy->mdio;
    phy_global_t *phy = &cpmac_global.phy[instance];
    unsigned char mode, device, external_ports, port, port_modes_possible;

    mdio->Mode = 0 | CPPHY_SWITCH_MODE_WRITE | CPPHY_SWITCH_MODE_READ; /* 32 Bit, read, write */
    mdio->switch_config.cpu_port = 5;
    mdio->switch_config.used_portset = config->phy[phy_number].ports;
    mdio->switch_config.mii_portmask = config->phy[phy_number].mii_portmask;
    mdio->switch_config.port_offset = 0;
    /* FIXME */
    /*--- mdio.switch_config.port_offset = cpmac_global.ports; ---*/
    mdio->mode_pppoa = 0;
    if(config->phy[phy_number].reset_pin != 0xffff) {
#       if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)
        /* FIXME AR9/VR9 */
        struct resource *resource_ptr;
        if(phy_number == 0) {
            resource_ptr = &cpmac_resource_reset_gpio_phy0;
        } else {
            resource_ptr = &cpmac_resource_reset_gpio_phy1;
        }
        resource_ptr->start = resource_ptr->end = config->phy[phy_number].reset_pin;
        if(request_resource(&gpio_resource, resource_ptr)) {
            DEB_ERR("[%s] Error! Could not reserve GPIO %u for reset!\n", __FUNCTION__, config->phy[phy_number].reset_pin);
            return;
        }
#       endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5) ---*/
#       if defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)
        mdio->reset_bit = config->phy[phy_number].reset_pin;
        avm_gpio_ctrl(mdio->reset_bit, GPIO_PIN, GPIO_OUTPUT_PIN);
        avm_gpio_out_bit(mdio->reset_bit, 0);
#       else /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
#       if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
        if(0 > (mdio->reset_bit = avm_register_reset_gpio(config->phy[phy_number].reset_pin, LOW_ACTIVE))) {
            DEB_ERR("[%s] Error! Could not register GPIO %u for reset!\n", __FUNCTION__, config->phy[phy_number].reset_pin);
            return;
        }
#       endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) ---*/
#       endif /*--- #else ---*/ /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
        cpphy_mgmt_global_power(mdio, 0);
        cpphy_mgmt_global_power_set(CPPHY_POWER_GLOBAL_OFF);
    }

    switch(config->phy[phy_number].type) {
        case CPMAC_PHY_TYPE_NONE:
            port_modes_possible = 1 << ADM_PHY_POWER_OFF;
            external_ports = 0;
            break;
#       if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
        case CPMAC_PHY_TYPE_ADM6996L:
            DEB_INFOTRC("[%s] Configure functions for ADM6996L\n", __FUNCTION__);
            phy->f->init_phy               = adm_adm6996l_init;
            phy->f->check_link             = adm_6996l_check_link;
            goto generic_adm_setup;
        case CPMAC_PHY_TYPE_ADM6996FC:
            DEB_INFOTRC("[%s] Configure functions for ADM6996xC\n", __FUNCTION__);
            {
                char *hwrev;
                hwrev = prom_getenv("HWRevision");
                if(hwrev && (   (!(strncmp( "94", hwrev, 2)) && (strlen(hwrev) < 4)) /* First 7170 revision */
                             || (!(strncmp( "95", hwrev, 2)) && (strlen(hwrev) < 4)) /* First 7140 revision */
                             || (!(strncmp("107", hwrev, 3)) && (strlen(hwrev) < 5)) /* First 7140 Annex A revision */
                            )         ) {
                    DEB_INFOTRC("switch works in read only 32 bit mode\n");
                    mdio->Mode &= ~CPPHY_SWITCH_MODE_WRITE;
                    phy->f->init_phy           = adm_adm6996l_init;
                    phy->f->check_link         = adm_6996l_check_link;
                } else {
                    phy->f->init_phy           = adm_adm6996xc_init;
                    phy->f->check_link         = adm_6996xc_check_link;
                }
            }
generic_adm_setup:
            phy->f->check_external_tagging  = cpphy_if_check_external_tagging;
            phy->f->config_ports            = adm_config_ports;
            phy->f->configure_special       = cpphy_switch_configure_special;
            phy->f->config_vlan_group       = adm_adm6996_config_vlan_group;
            phy->f->get_new_vid             = cpphy_adm_get_new_vid;
            phy->f->get_switch_register     = ADM_GET_EEPROM_REG;
            phy->f->mgmt_check_link         = cpphy_mgmt_check_link_orig;
            phy->f->prepare_reboot          = adm_prepare_reboot;
            phy->f->set_default_vid         = cpphy_adm_set_default_vid;
            phy->f->set_good_vid_bitshift   = adm_set_good_vid_bitshift;
            phy->f->set_port_vid_mapping    = cpphy_adm_set_port_vid_mapping;
            phy->f->set_switch_register     = adm_write;
            phy->f->switch_dump             = switch_dump_adm6996;
            phy->f->switch_port_power       = adm_switch_port_power_6996;
            phy->f->vlan_clear              = adm_vlan_clear;
            phy->f->update_hw_status        = cpphy_adm_update_hw_status;
            phy->f->set_wan_keep_tagging    = adm_set_wan_keep_tagging;
            phy->f->switch_wan_keep_tagging = adm_switch_wan_keep_tagging_adm6996;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.ports                = 6;
            cpphy->mdio.switch_config.external_port_offset = 0;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            port_modes_possible =   (1 << ADM_PHY_POWER_OFF)
                                  | (1 << ADM_PHY_POWER_ON)
                                  | (1 << ADM_PHY_POWER_SAVE);
            external_ports = 4;
            break;
        case CPMAC_PHY_TYPE_TANTOS:
            DEB_INFOTRC("[%s] Configure functions for Tantos\n", __FUNCTION__);
            phy->f->init_phy               = adm_tantos_init;
            phy->f->switch_dump            = switch_dump_tantos;
            /*--- phy->f->config_ports     = adm_tantos_config_ports; ---*/
            phy->f->switch_port_power      = adm_switch_port_power_tantos;
            /* FIXME Tantos reset before rebooting */
            /*--- phy->f->prepare_reboot        = adm_switch_port_power; ---*/
            phy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            phy->f->check_link             = adm_tantos_check_link;
            /* FIXME Tantos config vlan group */
            /*--- phy->f->config_vlan_group  = adm_adm6996_config_vlan_group; ---*/
            phy->f->configure_special      = cpphy_switch_configure_special;
            phy->f->set_switch_register    = adm_write;
            phy->f->get_switch_register    = ADM_GET_EEPROM_REG;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.ports                = 7;
            cpphy->mdio.switch_config.external_port_offset = 0;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            port_modes_possible =   (1 << ADM_PHY_POWER_OFF)
                                  | (1 << ADM_PHY_POWER_ON)
                                  | (1 << ADM_PHY_POWER_SAVE);
            external_ports = 4;
            break;
#       endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
        case CPMAC_PHY_TYPE_AR8216:
            DEB_INFOTRC("[%s] Configure functions for AR8216\n", __FUNCTION__);
#           if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
            phy->f->set_wan_keep_tagging    = adm_set_wan_keep_tagging;
            phy->f->switch_wan_keep_tagging = adm_switch_wan_keep_tagging_ar8x16;
#           endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
            /*--- phy->f->switch_port_power       = ar_switch_port_power_orig; ---*/
            /*--- phy->f->power_on_boot           = ar_switch_port_power_on_boot_orig; ---*/
            phy->f->check_link              = cpphy->mdio.switch_config.use_EMV ? ar_check_link_emv
                                                                                  : ar_check_link_orig;
            phy->f->dump_counters           = ar8216_dump_counters;
            phy->f->init_phy                = ar_ar8216_init;
            phy->f->mgmt_check_link         = cpphy->mdio.switch_config.use_EMV ? cpphy_mgmt_check_link_emv
                                                                                  : cpphy_mgmt_check_link_orig;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            port_modes_possible = 1 << ADM_PHY_POWER_ON;
            goto generic_atheros;
        case CPMAC_PHY_TYPE_AR8226:
            DEB_INFOTRC("[%s] Configure functions for AR8226\n", __FUNCTION__);
#           if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
            phy->f->set_wan_keep_tagging    = adm_set_wan_keep_tagging;
            phy->f->switch_wan_keep_tagging = adm_switch_wan_keep_tagging_ar8x16;
#           endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
            phy->f->check_link             = ar_check_link_orig;
            phy->f->init_phy               = ar_ar8226_init;
            phy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            phy->f->switch_port_power      = ar8316_switch_port_power;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            port_modes_possible = 1 << ADM_PHY_POWER_ON;
            goto generic_atheros;
        case CPMAC_PHY_TYPE_AR8316:
            DEB_INFOTRC("[%s] Configure functions for AR8316\n", __FUNCTION__);
            phy->f->check_link             = ar_check_link_orig;
            phy->f->dump_counters          = ar8316_dump_counters;
            phy->f->init_phy               = ar_ar8316_init;
            phy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            phy->f->print_mac_table        = ar8316_print_table;
            phy->f->switch_port_power      = ar8316_switch_port_power;
#           if defined(POWERMANAGEMENT_THROTTLE_ETH)
            cpphy->f->switch_port_speed_throttle = ar8316_switch_port_speed_throttle;
#           endif /*--- #if defined(POWERMANAGEMENT_THROTTLE_ETH) ---*/
            cpphy->mdio.switch_config.max_vid_groups       = 32;
            port_modes_possible =   (1 << ADM_PHY_POWER_OFF)
                                  | (1 << ADM_PHY_POWER_ON)
                                  | (1 << ADM_PHY_POWER_SAVE);
generic_atheros:
#           if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
            phy->f->check_external_tagging = cpphy_if_check_external_tagging;
#           endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
#           if defined(CONFIG_FUSIV_VX180)
            fusiv_device_name_init("cpmac");
#           endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
            phy->f->ar_work_item            = ar8216_ar_work_item;
            phy->f->config_ports            = ar_config_ports;
            phy->f->configure_special       = cpphy_switch_configure_special;
            phy->f->config_vlan_group       = ar_config_vlan_group;
            phy->f->get_new_vid             = cpphy_ar_get_new_vid;
            phy->f->get_phy_port            = ar8216_get_phy_port;
            phy->f->get_switch_register     = ar8216_mdio_read32;
            phy->f->set_default_vid         = cpphy_ar_set_default_vid;
            phy->f->set_switch_register     = ar8216_mdio_write32;
            phy->f->switch_dump             = switch_dump_atheros;
            phy->f->vlan_clear              = ar_vlan_clear;
            cpphy->mdio.switch_config.cpu_port             = 0;
            cpphy->mdio.switch_config.external_port_offset = 1;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.ports                = 6;
            external_ports = 4;
            break;
        case CPMAC_PHY_TYPE_VITESSE:
            DEB_INFOTRC("[%s] Configure functions for VITESSE\n", __FUNCTION__);
#           if defined(CONFIG_FUSIV_VX180)
            fusiv_device_name_init("eth");
#           endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
            phy->f->check_link             = cpphy_mdio_check_link_vitesse;
            phy->f->init_phy               = cpphy_mdio_init_vitesse;
            phy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            cpphy->mdio.switch_config.ports  = 1;
            external_ports = 1;
            port_modes_possible =   (1 << ADM_PHY_POWER_OFF)
                                  | (1 << ADM_PHY_POWER_ON);
            break;
        case CPMAC_PHY_TYPE_11G:
            /*--- phy->f->check_link             = cpphy_mdio_check_link_11G; ---*/
            phy->f->init_phy               = cpphy_mdio_init_11G;
            port_modes_possible = 1 << ADM_PHY_POWER_ON;
            external_ports = 1;
            /* TODO */
            /* TODO */
            /* TODO */
            /* TODO */
            /* TODO */
            break;
        case CPMAC_PHY_TYPE_ARX188:
            phy->f->init_phy               = cpphy_mdio_init_ar9;
            phy->f->check_link             = cpphy_mdio_check_link_arx188;
            phy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            port_modes_possible = 1 << ADM_PHY_POWER_ON;
            cpphy->mdio.switch_config.ports  = 2;
            cpphy->mdio.switch_config.external_port_offset = 0;
            external_ports = 2;
            /* TODO */
            /* TODO */
            /* TODO */
            /* TODO */
            /* TODO */
            break;
        case CPMAC_PHY_TYPE_ADM7001:
        case CPMAC_PHY_TYPE_INTERNAL:
            DEB_INFOTRC("[%s] Configure functions for PHY\n", __FUNCTION__);
            phy->f->init_phy        = cpphy_mdio_init_phy;
            phy->f->mgmt_check_link = cpphy_mgmt_check_link_phy;
            cpphy->mdio.switch_config.external_port_offset = 0;
            port_modes_possible =   (1 << ADM_PHY_POWER_OFF)
                                  | (1 << ADM_PHY_POWER_ON);
            external_ports = 1;
            break;
        default:
            cpphy->mdio.switch_config.external_port_offset = 0;
            port_modes_possible = 1 << ADM_PHY_POWER_ON;
            external_ports = 1;
            break;
    }
    switch(config->phy[phy_number].config) {
        case CPMAC_PHY_MODE_7170:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_7170][0]);
            break;
        case CPMAC_PHY_MODE_VINAX5:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_VINAX5][0]);
            break;
        case CPMAC_PHY_MODE_VINAX7:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_VINAX7][0]);
#           if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
            phy->f->set_mode_pppoa = adm_set_mode_pppoa;
#           endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
            break;
#       if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
        case CPMAC_PHY_MODE_PROFI2:
            {
                char *cpu_nr, *cmdline = prom_getcmdline();

                mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_PROFIVOIP2][0]);
                cpu_nr = strstr(cmdline, "CPU_NR=");
                if(cpu_nr == NULL) {
                    DEB_INFO("[%s] ProfiVoIP: running on first CPU\n", __FUNCTION__);
                    mdio->switch_predefined_configs = switch_configuration[CPMAC_SWITCH_CONF_PROFIVOIP2];
                } else {
                    DEB_INFO("[%s] ProfiVoIP: running on second CPU\n", __FUNCTION__);
                    mdio->Mode = 0; /* No access at all! */
                    mdio->linked = 1;
                }
            }
            break;
#       endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
        case CPMAC_PHY_MODE_AR8216:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_AR8216][0]);
            break;
        case CPMAC_PHY_MODE_MAGPIE:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_MAGPIE][0]);
            break;
        case CPMAC_PHY_MODE_PROFI1:
        case CPMAC_PHY_MODE_DEFAULT:
        case CPMAC_PHY_MODE_PASSIVE:
            mdio->switch_predefined_configs = NULL;
            break;
        default:
            DEB_ERR("[%s] Illegal config %u for this architecture!\n", __FUNCTION__, config->phy[phy_number].config);
            return;
    }
    DEB_INFOTRC("[%s] Adjusting portsets to product specific portset\n", __FUNCTION__);
    if(mdio->switch_predefined_configs != NULL) {
        for(mode = 0; mode < CPMAC_MODE_MAX_NO; mode++) {
            for(device = 0; device < mdio->switch_predefined_configs[mode].number_of_devices; device++) {
                unsigned short oldset = mdio->switch_predefined_configs[mode].device[device].target_mask;

                mdio->switch_predefined_configs[mode].device[device].target_mask &= mdio->switch_config.used_portset;
                if(oldset != mdio->switch_predefined_configs[mode].device[device].target_mask) {
                    DEB_TRC("[%s] Adjusted mode %#x, device %u: portset %#x -> %#x\n", 
                            __FUNCTION__, 
                            mode, 
                            device, 
                            oldset,
                            mdio->switch_predefined_configs[mode].device[device].target_mask);
                }
            }
        }
    }
    for(port = 0; port < external_ports; port++) {
        cpmac_global.map_port_to_phy[cpmac_global.ports] = phy_number;
        /* Check, whether the port should be used */
        if((1 << port) & config->phy[phy_number].ports) {
            cpmac_global.power.port_modes_possible[cpmac_global.ports] = port_modes_possible;
        } else {
            cpmac_global.power.port_modes_possible[cpmac_global.ports] = (1 << ADM_PHY_POWER_OFF);
        }
        DEB_INFOTRC("[%s] Mapping port %u to instance %u\n", __FUNCTION__, cpmac_global.ports, phy_number);
        cpmac_global.ports++;
    }

    if(config->phy[phy_number].type == CPMAC_PHY_TYPE_NONE) {
        DEB_INFO("[%s] PHY %u: none\n", __FUNCTION__, phy_number);
    } else {
        DEB_INFO("[%s] PHY %u: %s, reset %u, mode %s, ports %#x, mii_port %#x, port modes %s%s%s\n", __FUNCTION__,
                 phy_number,
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_ADM6996L)  ? "ADM6996L switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_ADM6996FC) ? "ADM6996LC/FC switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_TANTOS)    ? "Tantos switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_AR8216)    ? "AR8216 switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_AR8226)    ? "AR8226 switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_AR8316)    ? "AR8316 switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_ADM7001)   ? "ADM7001 PHY" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_VITESSE)   ? "VITESSE PHY" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_ARX188)    ? "ARX188 switch" :
                 (config->phy[phy_number].type == CPMAC_PHY_TYPE_11G)       ? "11G PHY" 
                 : "unknown",
                 (config->phy[phy_number].reset_pin == 0xffff) ? 9999 : config->phy[phy_number].reset_pin,
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_DEFAULT) ? "default" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_PASSIVE) ? "passive" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_7170)    ? "7170" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_VINAX5)  ? "VINAX5" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_VINAX7)  ? "VINAX7" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_PROFI1)  ? "PROFI1" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_PROFI2)  ? "PROFI2" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_AR8216)  ? "AR8216" :
                 (config->phy[phy_number].config == CPMAC_PHY_MODE_MAGPIE)  ? "MAGPIE" : "unknown",
                 config->phy[phy_number].ports,
                 config->phy[phy_number].mii_portmask,
                 (port_modes_possible & (1 << ADM_PHY_POWER_ON)) ? "ON " : "",
                 (port_modes_possible & (1 << ADM_PHY_POWER_SAVE)) ? "SAVE " : "",
                 (port_modes_possible & (1 << ADM_PHY_POWER_OFF)) ? "OFF " : ""
                );
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int __init cpphy_entry_probe(void) {
    char *hwrev, buff[AVM_CPMAC_MAX_HWREV_LENGTH], *p;
    unsigned char instance = 0;
    unsigned char phy_number, phy_count;
    cpmac_product_config_struct *config = NULL;

    /* Print driver version */
    DEB_ERR("Version: %s\n", AVM_CPMAC_VERSION);

    /* Initialize administrative array */
    memset(&cpmac_global, 0, sizeof(cpmac_global_t));
    cpmac_global.products = &cpmac_products;

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    hwrev = prom_getenv("HWRevision");
    /*--- DEB_TRC("HWRevision=\"%s\"\n", hwrev); ---*/
    if(!hwrev) {
        return -ENODEV;
    }

    strncpy(buff, hwrev, 17);
    buff[AVM_CPMAC_MAX_HWREV_LENGTH - 1] = 0;
    assert(strlen(buff) < AVM_CPMAC_MAX_HWREV_LENGTH - 2); /* To ease Klocwork checking */
    strncat(buff, " ", 1);
    assert(strlen(buff) < AVM_CPMAC_MAX_HWREV_LENGTH); /* To ease Klocwork checking */
    /*----------------------------------------------------------------------------------*\
     * aus "94.0.0.1 "  -->   "94 " erzeugen
    \*----------------------------------------------------------------------------------*/
    p = strchr(buff, '.');
    if(p) {
        *p++ = ' ';
        *p   = '\0';
    }

    for(cpmac_global.product_id = 0; cpmac_global.product_id < cpmac_global.products->number_of_products; cpmac_global.product_id++) {
        if(!strncmp(cpmac_global.products->product[cpmac_global.product_id].hwrev, buff, AVM_CPMAC_MAX_HWREV_LENGTH)) {
            config = &cpmac_global.products->product[cpmac_global.product_id];

            break; /* Product found */
        }
    }
    /* Was a product found? */
    if(config == NULL) {
        cpphy_entry_invalid_product_warning();
        return -ENODEV;
    }

    /* Reset and prepare structures */
    cpmac_global.ports = 0;
    for(instance = 0; instance < AVM_CPMAC_MAX_INSTANCES; instance++) {
        memset(&cpmac_global.cpphy[instance], 0, sizeof(cpphy_global_t));
    }
    for(phy_number = 0; phy_number < AVM_CPMAC_MAX_PHYS; phy_number++) {
        memset(&cpmac_global.phy[phy_number], 0, sizeof(phy_global_t));
    }

    instance = 0;
    phy_count = 0;
    for(phy_number = 0; phy_number < config->phys; phy_number++) {
        if(config->phy[phy_number].type == CPMAC_PHY_TYPE_NONE) {
            continue;
        }
        cpmac_global.phy[phy_count].is_used = 1;
        cpmac_global.phy[phy_count].f = kzalloc(sizeof(cpmac_funcs_t), GFP_KERNEL);
        if(cpmac_global.phy[phy_count].f == NULL) {
            unsigned int i;

            DEB_ERR("[%s] Out of memory!\n", __FUNCTION__);
            for(i = 0; i < phy_count; i++) {
                DEB_INFOTRC("[%s] Freeing function array for PHY %u.\n", __FUNCTION__, i);
                kfree(cpmac_global.phy[i].f);
            }
            return -ENOMEM;
        }
        if(config->phy[phy_number].is_an_instance) {
            cpmac_global.cpphy[instance].is_used = 1;
            cpmac_global.cpphy[instance].instance = instance;
            /* Create dependency information */
            cpmac_global.cpphy[instance].phy = phy_count;
            cpmac_global.phy[phy_count].instance = instance;

            /* Check, whether we need EMV handling for the W503V */
            if(!(strncmp( "136 ", hwrev, 3))) {
                cpmac_global.cpphy[instance].mdio.switch_config.use_EMV = cpphy_entry_check_for_emv() ? 1 : 0;
            }
            cpmac_global.cpphy[instance].mdio.high_phy = (phy_number > 0) ? 1 : 0;
            cpmac_global.cpphy[instance].mdio.inst = instance;

            /* TODO Temporary solution */
            cpmac_global.cpphy[instance].mdio.f = cpmac_global.phy[phy_count].f;
            cpmac_global.cpphy[instance].cppi.f = cpmac_global.phy[phy_count].f;
            instance++;
        } else {
            cpmac_global.phy[phy_count].instance = config->phy[phy_number].connected_to_instance;
        }
        cpphy_entry_set_config(phy_count, config, phy_number);
        phy_count++;
    }
    cpmac_global.instances = instance;
    cpmac_global.phys = phy_count;

    DEB_INFO("[%s] HWRev %s: This hardware has %u PHY(s) and %u instance(s) (with %u external ports):\n", 
             __FUNCTION__, hwrev, cpmac_global.phys, cpmac_global.instances, cpmac_global.ports);

    cpmac_global.workqueue = create_singlethread_workqueue("CPMAC workqueue");

#   if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
    /* Register all instances */
    for(instance = 0; instance < cpmac_global.instances; instance++) {
        if(cpmac_global.cpphy[instance].is_used) {
            if(CPMAC_ERR_NOERR != cpphy_main_register(&cpmac_global.cpphy[instance])) {
                return -ENODEV;
            }
        }
    }
#   endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
    cpmac_main_probe();

    /* Continuation via callback in cpphy_if_init() */
    return 0;
}


/*----------------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------------*/
static void cpphy_entry_exit(void) {
    unsigned char instance;

    DEB_INFO("cpphy_entry_exit, init\n");
    for(instance = 0; instance < AVM_CPMAC_MAX_INSTANCES; instance++) {
        cpmac_if_release(cpmac_global.cpphy[instance].cpmac_priv);
    }
    flush_workqueue(cpmac_global.workqueue);
    destroy_workqueue(cpmac_global.workqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpphy_entry_prepare_reboot(struct notifier_block *self __attribute__ ((unused)),
                               unsigned long          kind __attribute__ ((unused)),
                               void                  *cmd  __attribute__ ((unused))) {
    unsigned char instance;

    /* We are neither interested in the kind of powerdown nor the command */

    for(instance = 0; instance < AVM_CPMAC_MAX_INSTANCES; instance++) {
        if(cpmac_global.phy[instance].f->prepare_reboot) {
            DEB_INFO("System is going down. Resetting VLAN.\n");
            cpmac_global.phy[instance].f->prepare_reboot(&cpmac_global.cpphy[instance].mdio);
        }
    }

    return NOTIFY_DONE;
}


module_init(cpphy_entry_probe);
module_exit(cpphy_entry_exit);

