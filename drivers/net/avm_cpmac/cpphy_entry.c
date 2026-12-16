/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2006,2007,2008,2009 AVM GmbH <fritzbox_info@avm.de>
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
#include <asm/mips-boards/prom.h>
#include <asm/mach_avm.h>
#include <asm/mips-boards/ur8.h>
#include <asm/mach-ur8/hw_nwss.h>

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

MODULE_AUTHOR("Maintainer: AVM GmbH");
MODULE_DESCRIPTION("Ethernet driver for FRITZ!Box");

/*----------------------------------------------------------------------------------*\
  Zugriff auf cpmac_cpphy_global aus anderen Modulen ueber phy_handle
\*----------------------------------------------------------------------------------*/
cpmac_global_t cpmac_global;
extern cpmac_product_struct cpmac_products;


/*------------------------------------------------------------------------------------------*\
 * Global resources
\*------------------------------------------------------------------------------------------*/
static struct resource cpmac_resource_reset_gpio_phy0 = {
    .name = "CPMAC reset phy 0",
    .flags = IORESOURCE_IO		
};

static struct resource cpmac_resource_reset_gpio_phy1 = {
    .name = "CPMAC reset phy 1",
    .flags = IORESOURCE_IO		
};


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
static void cpphy_entry_set_config(cpphy_global_t              *cpphy, 
                                   cpmac_product_config_struct *config,
                                   unsigned char                phy) {
    cpphy_mdio_t *mdio = &cpphy->mdio;
    unsigned char mode, device;

    mdio->Mode = 0 | CPPHY_SWITCH_MODE_WRITE | CPPHY_SWITCH_MODE_READ; /* 32 Bit, read, write */
    mdio->switch_config.cpu_port = 5;
    mdio->switch_config.used_portset = config->phy[phy].ports;
    mdio->mode_pppoa = 0;
    if(config->phy[phy].reset_pin != 0xffff) {
        struct resource *resource_ptr;
        if(phy == 0) {
            resource_ptr = &cpmac_resource_reset_gpio_phy0;
        } else {
            resource_ptr = &cpmac_resource_reset_gpio_phy1;
        }
        resource_ptr->start = resource_ptr->end = config->phy[phy].reset_pin;
        if(request_resource(&gpio_resource, resource_ptr)) {
            DEB_ERR("[%s] Error! Could not reserve GPIO %u for reset!\n", __FUNCTION__, config->phy[phy].reset_pin);
            return;
        }
#       if defined(CONFIG_FUSIV_VX180)
        mdio->reset_bit = config->phy[phy].reset_pin;
#       else /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
        if(0 > (mdio->reset_bit = avm_register_reset_gpio(config->phy[phy].reset_pin, LOW_ACTIVE))) {
            DEB_ERR("[%s] Error! Could not register GPIO %u for reset!\n", __FUNCTION__, config->phy[phy].reset_pin);
            return;
        }
#       endif /*--- #else ---*/ /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
        cpphy_mgmt_global_power(mdio, 0);
        cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_OFF);
    }

    switch(config->phy[phy].type) {
#       if !defined(CONFIG_FUSIV_VX180)
        case CPMAC_PHY_TYPE_ADM6996L:
            DEB_INFOTRC("[%s] Configure functions for ADM6996L\n", __FUNCTION__);
            cpphy->f->init_phy               = adm_adm6996l_init;
            cpphy->f->check_link             = adm_6996l_check_link;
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
                    cpphy->f->init_phy           = adm_adm6996l_init;
                    cpphy->f->check_link         = adm_6996l_check_link;
                } else {
                    cpphy->f->init_phy           = adm_adm6996xc_init;
                    cpphy->f->check_link         = adm_6996xc_check_link;
                }
            }
generic_adm_setup:
            cpphy->f->check_external_tagging  = cpphy_if_check_external_tagging;
            cpphy->f->config_ports            = adm_config_ports;
            cpphy->f->configure_special       = adm_configure_special;
            cpphy->f->config_vlan_group       = adm_adm6996_config_vlan_group;
            cpphy->f->get_new_vid             = cpphy_adm_get_new_vid;
            cpphy->f->get_switch_register     = ADM_GET_EEPROM_REG;
            cpphy->f->mgmt_check_link         = cpphy_mgmt_check_link_orig;
            cpphy->f->prepare_reboot          = adm_prepare_reboot;
            cpphy->f->set_default_vid         = cpphy_adm_set_default_vid;
            cpphy->f->set_good_vid_bitshift   = adm_set_good_vid_bitshift;
            cpphy->f->set_port_vid_mapping    = cpphy_adm_set_port_vid_mapping;
            cpphy->f->set_switch_register     = adm_write;
            cpphy->f->switch_dump             = switch_dump_adm6996;
            cpphy->f->switch_port_power       = adm_switch_port_power_6996;
            cpphy->f->vlan_clear              = adm_vlan_clear;
            cpphy->f->update_hw_status        = cpphy_adm_update_hw_status;
            cpphy->f->set_wan_keep_tagging    = adm_set_wan_keep_tagging;
            cpphy->f->switch_wan_keep_tagging = adm_switch_wan_keep_tagging_adm6996;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.ports                = 6;
            cpphy->mdio.switch_config.external_port_offset = 0;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            break;
        case CPMAC_PHY_TYPE_TANTOS:
            DEB_INFOTRC("[%s] Configure functions for Tantos\n", __FUNCTION__);
            cpphy->f->init_phy               = adm_tantos_init;
            cpphy->f->switch_dump            = switch_dump_tantos;
            /*--- cpphy->f->config_ports     = adm_tantos_config_ports; ---*/
            cpphy->f->switch_port_power      = adm_switch_port_power_tantos;
#           warning "Tantos reset before rebooting"
            /*--- cpphy->f->prepare_reboot        = adm_switch_port_power; ---*/
            cpphy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            cpphy->f->check_link             = adm_tantos_check_link;
#           warning "Tantos config vlan group"
            /*--- cpphy->f->config_vlan_group  = adm_adm6996_config_vlan_group; ---*/
            cpphy->f->configure_special      = adm_configure_special;
            cpphy->f->set_switch_register    = adm_write;
            cpphy->f->get_switch_register    = ADM_GET_EEPROM_REG;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.ports                = 7;
            cpphy->mdio.switch_config.external_port_offset = 0;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            break;
#       endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
        case CPMAC_PHY_TYPE_AR8216:
            DEB_INFOTRC("[%s] Configure functions for AR8216\n", __FUNCTION__);
#           if !defined(CONFIG_FUSIV_VX180)
            cpphy->f->check_external_tagging  = cpphy_if_check_external_tagging;
            cpphy->f->set_wan_keep_tagging    = adm_set_wan_keep_tagging;
            cpphy->f->switch_wan_keep_tagging = adm_switch_wan_keep_tagging_ar8x16;
#           endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
            cpphy->f->init_phy                = ar_ar8216_init;
            cpphy->f->switch_dump             = switch_dump_atheros;
            /*--- cpphy->f->switch_port_power       = ar_switch_port_power_orig; ---*/
            /*--- cpphy->f->power_on_boot           = ar_switch_port_power_on_boot_orig; ---*/
            /*--- cpphy->f->prepare_reboot           = adm_switch_port_power; ---*/
            cpphy->f->get_phy_port            = ar8216_get_phy_port;
            cpphy->f->ar_work_item            = ar8216_ar_work_item;
            cpphy->f->mgmt_check_link         = cpphy->mdio.switch_config.use_EMV ? cpphy_mgmt_check_link_emv
                                                                                  : cpphy_mgmt_check_link_orig;
            cpphy->f->check_link              = cpphy->mdio.switch_config.use_EMV ? ar_check_link_emv
                                                                                  : ar_check_link_orig;
            cpphy->f->vlan_config             = ar_vlan_config;
            cpphy->f->config_vlan_group       = ar_config_vlan_group;
            cpphy->f->vlan_clear              = ar_vlan_clear;
            cpphy->f->set_switch_register     = ar8216_mdio_write32;
            cpphy->f->get_switch_register     = ar8216_mdio_read32;
            cpphy->f->get_new_vid             = cpphy_ar_get_new_vid;
            cpphy->f->set_default_vid         = cpphy_ar_set_default_vid;
            cpphy->f->config_ports            = ar_config_ports;
            cpphy->mdio.switch_config.cpu_port             = 0;
            cpphy->mdio.switch_config.external_port_offset = 1;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.max_vid_groups       = 16;
            cpphy->mdio.switch_config.ports                = 6;
            break;
        case CPMAC_PHY_TYPE_AR8316:
            DEB_INFOTRC("[%s] Configure functions for AR8316\n", __FUNCTION__);
#           if !defined(CONFIG_FUSIV_VX180)
            cpphy->f->check_external_tagging = cpphy_if_check_external_tagging;
#           endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
            cpphy->f->ar_work_item           = ar8216_ar_work_item;
            cpphy->f->check_link             = ar_check_link_orig;
            cpphy->f->config_ports           = ar_config_ports;
            cpphy->f->config_vlan_group      = ar_config_vlan_group;
            cpphy->f->get_new_vid            = cpphy_ar_get_new_vid;
            cpphy->f->get_phy_port           = ar8216_get_phy_port;
            cpphy->f->get_switch_register    = ar8216_mdio_read32;
            cpphy->f->init_phy               = ar_ar8316_init;
            cpphy->f->mgmt_check_link        = cpphy_mgmt_check_link_orig;
            cpphy->f->print_mac_table        = ar8316_print_table;
            cpphy->f->set_default_vid        = cpphy_ar_set_default_vid;
            cpphy->f->set_switch_register    = ar8216_mdio_write32;
            cpphy->f->switch_dump            = switch_dump_atheros;
            cpphy->f->vlan_clear             = ar_vlan_clear;
            cpphy->f->vlan_config            = ar_vlan_config;
            cpphy->f->switch_port_power      = ar8316_switch_port_power;
            cpphy->mdio.switch_config.cpu_port             = 0;
            cpphy->mdio.switch_config.external_port_offset = 1;
            cpphy->mdio.switch_config.is_switch            = 1;
            cpphy->mdio.switch_config.max_vid_groups       = 32;
            cpphy->mdio.switch_config.ports                = 6;
            break;
        case CPMAC_PHY_TYPE_INTERNAL:
        case CPMAC_PHY_TYPE_ADM7001:
        case CPMAC_PHY_TYPE_VITESSE:
            DEB_INFOTRC("[%s] Configure functions for PHY\n", __FUNCTION__);
            cpphy->f->init_phy        = cpphy_mdio_init_phy;
            cpphy->f->mgmt_check_link = cpphy_mgmt_check_link_phy;
            cpphy->mdio.switch_config.external_port_offset = 0;
            break;
        default:
            cpphy->mdio.switch_config.external_port_offset = 0;
            break;
    }
    switch(config->phy[phy].config) {
        case CPMAC_PHY_MODE_7170:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_7170][0]);
            break;
        case CPMAC_PHY_MODE_VINAX5:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_VINAX5][0]);
            break;
        case CPMAC_PHY_MODE_VINAX7:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_VINAX7][0]);
#           if !defined(CONFIG_FUSIV_VX180)
            cpphy->f->set_mode_pppoa = adm_set_mode_pppoa;
#           endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
            break;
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
        case CPMAC_PHY_MODE_AR8216:
            mdio->switch_predefined_configs = &(switch_configuration[CPMAC_SWITCH_CONF_AR8216][0]);
            break;
        case CPMAC_PHY_MODE_PROFI1:
        case CPMAC_PHY_MODE_DEFAULT:
        case CPMAC_PHY_MODE_PASSIVE:
            return;
    }
    DEB_INFOTRC("[%s] Adjusting portsets to product specific portset\n", __FUNCTION__);
    for(mode = 0; mode < CPMAC_MODE_MAX_NO; mode++) {
        for(device = 0; device < mdio->switch_predefined_configs[mode].number_of_devices; device++) {
            DEB_TRC("[%s] Adjust Mode %#x, device %u: portset %#x\n", 
                    __FUNCTION__, 
                    mode, 
                    device, 
                    mdio->switch_predefined_configs[mode].device[device].target_mask);
            mdio->switch_predefined_configs[mode].device[device].target_mask &= mdio->switch_config.used_portset;
            DEB_TRC("[%s] Adjusted                    portset %#x\n", 
                    __FUNCTION__, 
                    mdio->switch_predefined_configs[mode].device[device].target_mask);
        }
    }

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int __init cpphy_entry_probe(void) {
    char *hwrev, buff[AVM_CPMAC_MAX_HWREV_LENGTH], *p;
    unsigned char instance = 0;
    unsigned char phy;
    cpmac_product_config_struct *config = NULL;

    /* Print driver version */
    DEB_ERR("Version: %s\n", AVM_CPMAC_VERSION);

    /* Initialize administrative array */
    memset(&cpmac_global, 0, sizeof(cpmac_global_t));
    for(instance = 0; instance < CPMAC_MAX_PHY; instance++) {
        memset(&cpmac_global.cpphy[instance], 0, sizeof(cpphy_global_t));
        cpmac_global.cpphy[instance].f = kzalloc(sizeof(cpmac_funcs_t), GFP_KERNEL);
        if(cpmac_global.cpphy[instance].f == NULL) {
            DEB_ERR("[%s] Out of memory!\n", __FUNCTION__);
            return -ENOMEM;
        }
        cpmac_global.cpphy[instance].mdio.f = cpmac_global.cpphy[instance].f;
        cpmac_global.cpphy[instance].cppi.f = cpmac_global.cpphy[instance].f;
    }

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
        *p++ = '\0';
    }

    cpmac_global.ports = 0;
    cpmac_global.phys = 0;
    for(cpmac_global.product_id = 0; cpmac_global.product_id < cpmac_global.products->number_of_products; cpmac_global.product_id++) {
        /*--- DEB_TEST("[%s] Compare '%s' - '%s'\n", __FUNCTION__, cpmac_global.products->product[cpmac_global.product_id].hwrev, buff); ---*/
        if(!strncmp(cpmac_global.products->product[cpmac_global.product_id].hwrev, buff, AVM_CPMAC_MAX_HWREV_LENGTH)) {
            config = &cpmac_global.products->product[cpmac_global.product_id];

            for(phy = 0; phy < config->phys; phy++) {
                if(config->phy[phy].type == CPMAC_PHY_TYPE_NONE) {
                    DEB_INFO("[%s]     PHY %u: none\n", __FUNCTION__, phy);
                } else {
                    cpmac_global.phys++;
                    switch(config->phy[phy].type) {
                        case CPMAC_PHY_TYPE_ADM6996L:
                        case CPMAC_PHY_TYPE_ADM6996FC:
                        case CPMAC_PHY_TYPE_TANTOS:
                        case CPMAC_PHY_TYPE_AR8216:
                        case CPMAC_PHY_TYPE_AR8316:
                            cpmac_global.ports += 4;
                            break;
                        case CPMAC_PHY_TYPE_ADM7001:
                        case CPMAC_PHY_TYPE_VITESSE:
                            cpmac_global.ports += 1;
                            break;
                        case CPMAC_PHY_TYPE_NONE:
                        default:
                            break;
                    }
                    DEB_INFO("[%s]     PHY %u: %s, reset %u, mode %s, ports %#x\n", __FUNCTION__,
                                phy,
                                (config->phy[phy].type == CPMAC_PHY_TYPE_ADM6996L)  ? "ADM6996L switch" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_ADM6996FC) ? "ADM6996LC/FC switch" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_TANTOS)    ? "Tantos switch" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_AR8216)    ? "AR8216 switch" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_AR8316)    ? "AR8316 switch" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_ADM7001)   ? "ADM7001 PHY" :
                                (config->phy[phy].type == CPMAC_PHY_TYPE_VITESSE)   ? "VITESSE PHY" 
                                                                                    : "unknown",
                                (config->phy[phy].reset_pin == 0xffff) ? 9999 : config->phy[phy].reset_pin,
                                (config->phy[phy].config == CPMAC_PHY_MODE_DEFAULT) ? "default" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_PASSIVE) ? "passive" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_7170)    ? "7170" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_VINAX5)  ? "VINAX5" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_VINAX7)  ? "VINAX7" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_PROFI1)  ? "PROFI1" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_PROFI2)  ? "PROFI2" :
                                (config->phy[phy].config == CPMAC_PHY_MODE_AR8216)  ? "AR8216" : "unknown",
                                config->phy[phy].ports);
                }
            }
            DEB_INFO("[%s] HWRev %s: This hardware has %u PHY%s (with %u external ports):\n", 
                     __FUNCTION__, hwrev, config->phys, (config->phys > 1) ? "s" : "", cpmac_global.ports);
            break; /* Product found */
        }
    }
    if(config == NULL) {
        cpphy_entry_invalid_product_warning();
        return -ENODEV;
    }

    instance = 0;
    for(phy = 0; phy < config->phys; phy++) {
        if(config->phy[phy].type == CPMAC_PHY_TYPE_NONE) {
            continue;
        }
        cpmac_global.cpphy[instance].is_used = 1;
        cpmac_global.cpphy[instance].instance = instance;
        /* Check, whether we need EMV handling for the W503V */
        if(!(strncmp( "136 ", hwrev, 3))) {
            cpmac_global.cpphy[instance].mdio.switch_config.use_EMV = cpphy_entry_check_for_emv() ? 1 : 0;
        }
        cpphy_entry_set_config(&cpmac_global.cpphy[instance], config, phy);
        cpmac_global.cpphy[instance].mdio.high_phy = (phy > 0) ? 1 : 0;
        instance++;
    }

    cpmac_global.workqueue = create_singlethread_workqueue("CPMAC");

#   if !defined(CONFIG_FUSIV_VX180)
    /* Register all instances */
    for(instance = 0; instance < config->phys; instance++) {
        if(cpmac_global.cpphy[instance].is_used) {
            if(CPMAC_ERR_NOERR != cpphy_main_register(&cpmac_global.cpphy[instance])) {
                return -ENODEV;
            }
        }
    }
    cpmac_main_probe();
#   endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/

    /* Continuation via callback in cpphy_if_init() */
    return 0;
}


/*----------------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------------*/
static void cpphy_entry_exit(void) {
    unsigned char instance;

    DEB_INFO("cpphy_entry_exit, init\n");
    for(instance = 0; instance < CPMAC_MAX_PHY; instance++) {
        cpmac_if_release(cpmac_global.cpphy[instance].cpmac_priv);
    }
    flush_workqueue(cpmac_global.workqueue);
    destroy_workqueue(cpmac_global.workqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpphy_entry_prepare_reboot(struct notifier_block *self, unsigned long kind, void *cmd) {
    unsigned char instance;

    /* The arguments are not really needed here, but prescribed by the function interface */
    self = self;
    kind = kind;
    cmd = cmd;

    /* We are neither interested in the kind of powerdown nor the command */

    for(instance = 0; instance < CPMAC_MAX_PHY; instance++) {
        if(cpmac_global.cpphy[instance].f->prepare_reboot) {
            DEB_INFO("System is going down. Resetting VLAN.\n");
            cpmac_global.cpphy[instance].f->prepare_reboot(&cpmac_global.cpphy[instance].mdio);
        }
    }

    return NOTIFY_DONE;
}


module_init(cpphy_entry_probe);
module_exit(cpphy_entry_exit);

