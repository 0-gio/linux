/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2008,2009 AVM GmbH <fritzbox_info@avm.de>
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

#include <linux/interrupt.h>
#include <linux/timer.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/skbuff.h>
#include <asm/atomic.h>
#include <asm/mach_avm.h>

#if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE)
#include <linux/avm_led_event.h>
#endif /*--- #if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE) ---*/
#if defined(CONFIG_AVM_LED)
#include <linux/avm_led.h>
#endif /*--- #if defined(CONFIG_AVM_LED) ---*/

#include <linux/jiffies.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif /*--- #if defined(CONFIG_AVM_POWER) ---*/

#if !defined(CONFIG_NETCHIP_ADM69961)
#define CONFIG_NETCHIP_ADM69961
#endif

#include <asm/mips-boards/prom.h>
#include <linux/avm_event.h>
#include <linux/avm_cpmac.h>
#include <linux/adm_reg.h>
#include "cpmac_if.h"
#include "cpmac_const.h"
#include "cpmac_debug.h"
#include "cpphy_const.h"
#include "cpphy_types.h"
#include "cpphy_mdio.h"
#include "adm6996.h"
#include "tantos.h"
#include "cpphy_adm6996.h"
#include "cpphy_ar8216.h"
#include "cpphy_mgmt.h"
#include <linux/ar_reg.h>
#include <asm/mach-ur8/hw_nwss.h>
#include "cpphy_if_g.h"
#include "cpmac_eth.h"


static cpphy_mdio_t *power_mdio; /* FIXME Is there a cleaner solution? */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power_init(cpphy_mdio_t *mdio) {
    unsigned int port;

    power_mdio = mdio;
    /* Prepare a default timeout */
    mdio->adm_power.timeout = CPMAC_TICK_LENGTH;
    if(!(mdio->Mode & CPPHY_SWITCH_MODE_READ)) {
        /* The switch is not accessible (e.g. ProfiVoIP CPU 2) */
        return;
    }

    /* Initialize the power management for the PHYs */
    mdio->adm_power.setup.time_on  = CPMAC_ADM_PHY_PUP_TO;
    mdio->adm_power.setup.time_off = CPMAC_ADM_PHY_PDN_TO;
    assert(mdio->switch_config.ports <= AVM_CPMAC_MAX_PORTS);
    if(mdio->switch_config.use_EMV) {
        for(port = 0; port < mdio->switch_config.ports; port++) {
            if(port < 4) {
                mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_ON;
            } else {
                mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_OFF;
            }
            mdio->adm_power.port_mode[port] = CPPHY_POWER_MODE_LINK_LOST;
        }
        mdio->adm_power.linked_ports = 0xf;
        cpphy_mgmt_power(mdio);
    } else {
        for(port = 0; port < mdio->switch_config.ports; port++) {
            mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_ON;
            mdio->adm_power.port_on[port] = 0;
        }
    }
    adm_switch_port_power_config(mdio, &mdio->adm_power.setup, 1);
    cpphy_mgmt_power(mdio);
    /* There is no handle from the power management, therefor use it like this. */
#   if defined(CONFIG_AVM_POWER)
    mdio->power_handle = PowerManagmentRegister("ethernet", adm_power_config);
#   endif /*--- #if defined(CONFIG_AVM_POWER) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_set_led_state(cpphy_mdio_t *mdio, unsigned char port, unsigned char led_on) {
    if(port < CPMAC_MAX_LED_HANDLES) {
        if(led_on != mdio->cpmac_priv->led[port].on) {
            mdio->cpmac_priv->led[port].on = led_on;
            DEB_INFOTRC("Set LAN LED %u to '%s'\n",
                    port,
                    led_on ? "on" : "off");
#           if defined(CONFIG_AVM_LED)
            if(mdio->cpmac_priv->led[port].handle != 0) {
                avm_led_action_with_handle(mdio->cpmac_priv->led[port].handle,
                        led_on ? avm_led_on : avm_led_off);
            }
#           endif /*--- #if defined(CONFIG_AVM_LED) ---*/
#           if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE)
            if(led_event_action) {
                (*led_event_action)(LEDCTL_VERSION, event_lan1_active + (port << 1) + (led_on ? 0 : 1), 1);
            }
#           endif /*--- #if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE) ---*/
        }
    }
}


/*------------------------------------------------------------------------------------------*\
 * Globally switch the PHYs or the switch on or off                                         *
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_global_power(cpphy_mdio_t *mdio, unsigned int power_on) {
    unsigned char port;

    DEB_INFOTRC("[%s] Changing PHY/switch power to %s\n", __FUNCTION__, power_on ? "on" : "off");
    /* Get switch out of reset */
#   if defined(CONFIG_FUSIV_VX180)
    ikan_gpio_out_bit(mdio->reset_bit, power_on ? 1 : 0);
#   else /*--- #if defined(CONFIG_FUSIV_VX180) ---*/

    if(power_on) {
        avm_take_device_out_of_reset(mdio->reset_bit);
    } else {
        avm_put_device_into_reset(mdio->reset_bit);
    }

#   if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO)
    MDIO_CR = MDIO_CR_ENABLE | MDIO_CR_CLKDIV((avm_get_clock(avm_clock_id_vbus) / CPPHY_CLK_FREQ) - 1);
    DEB_INFO("[%s], vbus clk: %u\n", __FUNCTION__, avm_get_clock(avm_clock_id_vbus));
#   endif /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) ---*/
#   endif /*--- #else ---*/ /*--- #if defined(CONFIG_FUSIV_VX180) ---*/

    ssleep(1);
    if(power_on) {
        /* Initialize switch */
        if(mdio->f->init_phy) {
            mdio->f->init_phy(mdio);
        }
    }
    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        mdio->adm_power.port_on[port] = power_on;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_global_power_set(cpphy_mdio_t *mdio, cpphy_power_mode_t mode) {
    DEB_TRC("[%s] Setting global power to %s\n",
            __FUNCTION__,
            (mode == CPPHY_POWER_GLOBAL_NONE)    ? "none" :
            (mode == CPPHY_POWER_GLOBAL_SET_OFF) ? "set off" :
            (mode == CPPHY_POWER_GLOBAL_OFF)     ? "off" :
            (mode == CPPHY_POWER_GLOBAL_ON)      ? "on" : "unknown");
    mdio->global_power = mode;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_phy(cpphy_mdio_t *mdio) {
    return mdio->linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_orig(cpphy_mdio_t *mdio) {
    unsigned int device, port;
#   if defined(CONFIG_AVM_POWERMETER)
    unsigned int portset = 0, powervalue = 100;
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    assert(mdio->f->check_link != NULL);
    mdio->f->check_link(mdio);

    if(mdio->event_update_needed) {
        cpphy_mgmt_event_dataupdate(mdio); /* Linked ports could have changed */
    }

    for(port = 0; port < TANTOS_MAX_PORTS ; port++) {
        unsigned int port_linked = (mdio->linked & (1 << (port + mdio->switch_config.external_port_offset))) ? 1 : 0;
        cpphy_mgmt_set_led_state(mdio, port, port_linked);
#       if defined(CONFIG_AVM_POWERMETER)
        if((port < mdio->switch_config.ports) && (mdio->adm_power.port_on)) {
            powervalue += 10; /* Port is powered */
            if(port_linked) {
                /* Port is linked */
                portset |= (1 << port);
                powervalue += cpmac_global.event_data.port[port].speed100 ? 57 : 90; /* 100 MBit/s? */
            }
        }
#       endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    }
    cpphy_mgmt_power(mdio);
#   if defined(CONFIG_AVM_POWERMETER)
    PowerManagmentRessourceInfo(powerdevice_ethernet, PM_ETHERNET_PARAM(portset, powervalue));
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    for(device = 0; device < mdio->switch_config.devices; device++) {
        /*--- unsigned int carrier = netif_carrier_ok(mdio->switch_config.device[device].net_device); ---*/
        unsigned int carrier;

        carrier = netif_carrier_ok(mdio->switch_config.device[device].net_device);

        /*--- DEB_TEST("[cpphy_mgmt_check_link] '%s' carrier %s linked = %#x   %#x = ports\n", ---*/
                 /*--- mdio->switch_config.device[device].net_device->name, ---*/ 
                 /*--- carrier ? "on " : "off", ---*/
                 /*--- mdio->linked, mdio->switch_config.device[device].portset); ---*/
        if(mdio->linked & mdio->switch_config.device[device].portset) {
            if(!carrier) {
                netif_carrier_on(mdio->switch_config.device[device].net_device);
                DEB_INFOTRC("Switching carrier on for device %s\n", mdio->switch_config.device[device].net_device->name);
            }
        } else if(carrier) {
            netif_carrier_off(mdio->switch_config.device[device].net_device);
            DEB_INFOTRC("Switching carrier off for device %s\n", mdio->switch_config.device[device].net_device->name);
        }
    }

    return mdio->linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_emv(cpphy_mdio_t *mdio) {
    unsigned int device, port;
#   if defined(CONFIG_AVM_POWERMETER)
    unsigned int portset = 0, powervalue = 100;
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    assert(mdio->f->check_link != NULL);
    mdio->f->check_link(mdio);

    if(mdio->event_update_needed) {
        cpphy_mgmt_event_dataupdate(mdio); /* Linked ports could have changed */
    }

    for(port = 0; port < TANTOS_MAX_PORTS ; port++) {
        unsigned int port_linked = (mdio->linked & (1 << (port + mdio->switch_config.external_port_offset))) ? 1 : 0;
        if(port < CPMAC_MAX_LED_HANDLES) {
            if(port_linked != mdio->cpmac_priv->led[port].on) {
                mdio->cpmac_priv->led[port].on = port_linked;
                DEB_INFOTRC("Set LAN LED %u to '%s'\n",
                            port,
                            port_linked ? "on" : "off");
#               if defined(CONFIG_AVM_LED)
                if(mdio->cpmac_priv->led[port].handle != 0) {
                    avm_led_action_with_handle(mdio->cpmac_priv->led[port].handle,
                                               port_linked ? avm_led_on : avm_led_off);
                }
#               endif /*--- #if defined(CONFIG_AVM_LED) ---*/
#               if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE)
                if(led_event_action) {
                    (*led_event_action)(LEDCTL_VERSION, event_lan1_active + (port << 1) + (port_linked ? 0 : 1), 1);
                }
#               endif /*--- #if defined(CONFIG_AVM_LED_EVENTS) || defined(CONFIG_AVM_LED_EVENTS_MODULE) ---*/
            }
        }
#       if defined(CONFIG_AVM_POWERMETER)
        if((port < mdio->switch_config.ports) && (mdio->adm_power.current_mode == CPPHY_POWER_MODE_ON)) {
            powervalue += 10; /* Port is powered */
            if(port_linked) {
                /* Port is linked */
                portset |= (1 << port);
                powervalue += cpmac_global.event_data.port[port].speed100 ? 57 : 90; /* 100 MBit/s? */
            }
        }
#       endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    }
    cpphy_mgmt_power(mdio);
#   if defined(CONFIG_AVM_POWERMETER)
    PowerManagmentRessourceInfo(powerdevice_ethernet, PM_ETHERNET_PARAM(portset, powervalue));
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    for(device = 0; device < mdio->switch_config.devices; device++) {
        unsigned int carrier = netif_carrier_ok(mdio->switch_config.device[device].net_device);

        /*--- DEB_TEST("[cpphy_mgmt_check_link] '%s' carrier %s linked = %#x   %#x = ports\n", ---*/
                 /*--- mdio->switch_config.device[device].net_device->name, ---*/ 
                 /*--- carrier ? "on " : "off", ---*/
                 /*--- mdio->linked, mdio->switch_config.device[device].portset); ---*/
        if(mdio->linked & mdio->switch_config.device[device].portset) {
            if(!carrier) {
                netif_carrier_on(mdio->switch_config.device[device].net_device);
                DEB_INFOTRC("Switching carrier on for device %s\n", mdio->switch_config.device[device].net_device->name);
            }
        } else if(carrier) {
            netif_carrier_off(mdio->switch_config.device[device].net_device);
            DEB_INFOTRC("Switching carrier off for device %s\n", mdio->switch_config.device[device].net_device->name);
        }
    }

    return mdio->linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link(cpphy_mdio_t *mdio) {
    assert(mdio->f->mgmt_check_link != NULL);
    return mdio->f->mgmt_check_link(mdio);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_event_dataupdate(cpphy_mdio_t *mdio) {
#   define DEBUG_BUFFER_LENGTH 512u
    unsigned int port, written = 0;
    unsigned char output[DEBUG_BUFFER_LENGTH + 1];

    mdio->event_update_needed = 0;

    written += snprintf(output + written, DEBUG_BUFFER_LENGTH - written, "[%s] Port stati: ", __FUNCTION__);
    for(port = 0; port < cpmac_global.ports; port++) {
        written += snprintf(output + written,
                            DEBUG_BUFFER_LENGTH - written,
                            "%u %s%s%s  ", 
                            port,
                            cpmac_global.event_data.port[port].link ? "up" : "down",
                            cpmac_global.event_data.port[port].link ? (cpmac_global.event_data.port[port].speed100 ? " 100" : " 10") : "",
                            cpmac_global.event_data.port[port].link ? (cpmac_global.event_data.port[port].fullduplex ? " FD" : " HD") : "");
    }
    written += snprintf(output + written, DEBUG_BUFFER_LENGTH - written, "\n");

    cpmac_main_event_update();
}


/*------------------------------------------------------------------------------------------*\
 * Switch port power, assume link status is uptodate
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power_orig(cpphy_mdio_t *mdio) {
    unsigned int port, from = 0, to = mdio->switch_config.ports - 1;
    unsigned int portset = 0;

    /* There is no power saving without write access */
    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE)) {
        mdio->adm_power.timeout = CPMAC_TICK_LENGTH;
        return;
    }

    /* Switch to different state than last run and use correct timeout*/
    mdio->adm_power.current_on = !mdio->adm_power.current_on;
    /* If global powerdown is needed, disable roundrobin for this run */
    if(mdio->global_power) {
        mdio->adm_power.global_portset = 0;
        if(mdio->global_power == CPPHY_POWER_GLOBAL_ON) {
            DEB_INFOTRC("Global powerup active\n");
            mdio->adm_power.current_on = 1;
        } else if(mdio->global_power == CPPHY_POWER_GLOBAL_SET_OFF) {
            DEB_INFOTRC("Global powerdown activating\n");
            cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_OFF);
            cpphy_mgmt_global_power(mdio, 0);
            for(port = from; port <= to; port++) {
                cpphy_mgmt_set_led_state(mdio, port, 0);
            }
            mdio->adm_power.current_on = 0;
            return;
        } else if(mdio->global_power == CPPHY_POWER_GLOBAL_OFF) {
            DEB_INFOTRC("Global powerdown active\n");
            mdio->adm_power.current_on = 0;
            return;
        } else {
            DEB_ERR("[cpphy_mgmt_power] Internal error: Global power with unknown value %u\n",
                    mdio->global_power);
        }
    } else if(mdio->adm_power.roundrobin) {
        /* If we are going to activate a port, it should be the next one */
        if(mdio->adm_power.current_on) {
            mdio->adm_power.current_port = (mdio->adm_power.current_port == 4)
                                           ? 0
                                           : (mdio->adm_power.current_port + 1);
        }
        from = to = mdio->adm_power.current_port;
    }

    mdio->adm_power.timeout =   (mdio->global_power == CPPHY_POWER_GLOBAL_OFF)
                              ? CPMAC_TICK_LENGTH
                              : (mdio->adm_power.current_on) ? mdio->adm_power.setup.time_on
                                                             : mdio->adm_power.setup.time_off;

    for(port = from; port <= to; port++) {
        if(   !mdio->adm_power.port_on[port]            /* If the port is turned off,  */
           || !cpmac_global.event_data.port[port].link  /* without link                */
           || mdio->global_power) {                     /* or a global power requested */
            unsigned int turn_on = 0;
            if(   ((mdio->adm_power.setup.mode[port] == ADM_PHY_POWER_SAVE) && mdio->adm_power.current_on)
               || (mdio->adm_power.setup.mode[port] == ADM_PHY_POWER_ON)) {
                turn_on = 1;
            } else { /*--- (mdio->adm_power.setup.mode[port] == ADM_PHY_POWER_OFF) ---*/
                turn_on = 0;
            }
            if(   (mdio->global_power == CPPHY_POWER_GLOBAL_ON)
               && (   (mdio->adm_power.setup.mode[port] == ADM_PHY_POWER_SAVE)
                   || (mdio->adm_power.setup.mode[port] == ADM_PHY_POWER_ON))) {
                turn_on = 1;
                mdio->adm_power.global_portset |= 1 << port;
            } else if(mdio->adm_power.port_on[port] != turn_on) {
                if(mdio->f->switch_port_power) {
                    DEB_TEST("Power %s PHY %u\n", turn_on ? "up" : "down", port);
                    mdio->f->switch_port_power(mdio, port, turn_on);
                    mdio->adm_power.port_on[port] = turn_on;
                }
            }
        }
    }
    if(mdio->global_power == CPPHY_POWER_GLOBAL_ON) {
        cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_NONE);
        cpphy_mgmt_global_power(mdio, 1);
        if(mdio->f->power_on_boot != NULL) {
            mdio->f->power_on_boot(mdio, portset);
        }
    }
}


#define NEXT_PORT { mdio->adm_power.current_port = (port >= to) ? from : (port + 1); }
/*------------------------------------------------------------------------------------------*\
 * Switch port power, assume link status is uptodate
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power_emv(cpphy_mdio_t *mdio) {
    unsigned int port, from = 0, to = mdio->switch_config.ports - 1;

    /* There is no power saving without write access */
    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE)) {
        mdio->adm_power.timeout = CPMAC_TICK_LENGTH;
        return;
    }

    /* Global power modes */
    if(mdio->global_power) {
        DEB_TEST("Global power%s active\n", 
                 (mdio->global_power == CPPHY_POWER_GLOBAL_OFF) ? "off" : "on");
        if(mdio->global_power == CPPHY_POWER_GLOBAL_OFF) {
            /* Driver startup */
            mdio->adm_power.timeout = CPMAC_TICK_LENGTH;
            /*--- ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_ON_IDLE_MDI); ---*/
            ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 1, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 2, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 3, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 4, CPPHY_POWER_MODE_ON_IDLE_MDI);
        } else {
            /* Driver activation */
            mdio->adm_power.timeout = CPMAC_ADM_PHY_PUP_TEST_10_TO;
            cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_NONE);
            ar_boot_power_on_emv(mdio);
            ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_LINK_LOST);
            mdio->adm_power.time_to_wait_to[0] = jiffies;
            ar_switch_port_power_emv(mdio, 1, CPPHY_POWER_MODE_LINK_LOST);
            mdio->adm_power.time_to_wait_to[1] = jiffies + 1 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((2 * HZ) / 10);
            ar_switch_port_power_emv(mdio, 2, CPPHY_POWER_MODE_LINK_LOST);
            mdio->adm_power.time_to_wait_to[2] = jiffies + 2 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((4 * HZ) / 10);
            ar_switch_port_power_emv(mdio, 3, CPPHY_POWER_MODE_LINK_LOST);
            mdio->adm_power.time_to_wait_to[3] = jiffies + 3 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((6 * HZ) / 10);
            mdio->adm_power.current_port = 0;
            mdio->linked = 0xf;
        }
        return;
    }

    /* Normal sequence for all relevant ports */
    from = 0;
    to = 3;
    port = mdio->adm_power.current_port;

    /* Switch to different state than last run and use correct timeout*/
    mdio->adm_power.timeout = CPMAC_ADM_PHY_PUP_TEST_10_TO / 5;
    switch(mdio->adm_power.port_mode[port]) {
        case CPPHY_POWER_MODE_ON:
            if(ar_switch_test_link(mdio, port)) {
                NEXT_PORT;
                break; /* Do not change state as there is a link */
            }
            /* Wait at least CPMAC_ADM_PHY_PUP_LINKLOSS_TO */
            mdio->adm_power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_LINKLOSS_TO;
            mdio->adm_power.port_mode[port] = CPPHY_POWER_MODE_LINK_LOST;
            NEXT_PORT;
            break;

        case CPPHY_POWER_MODE_LINK_LOST:
            if(time_after(mdio->adm_power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            mdio->linked &= ~(1 << port);
            /* If there is a link, it will be checked in the ON_MDIX function */
            ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDIX);
            mdio->adm_power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            DEB_TEST("[cpphy_mgmt_power] ports linked: %#x\n", mdio->linked);
            break;

        case CPPHY_POWER_MODE_ON_MDIX:
            if(time_after(mdio->adm_power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            /* Do not toggle port 0 if at least one port is linked */
            if((port != 0) || (mdio->linked == 0)) {
                ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDI_MLT3);
                mdio->adm_power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_IDLE_MDI;
            } else {
                if(ar_switch_test_link(mdio, port)) {
                    ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON);
                }
                mdio->adm_power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            }
            NEXT_PORT;
            break;

        case CPPHY_POWER_MODE_ON_MDI_MLT3:
            if(time_after(mdio->adm_power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDIX);
            mdio->adm_power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            NEXT_PORT;
            break;

        default:
            DEB_ERR("[cpphy_mgmt_power] Illegal power mode encountered! (%u)\n", mdio->adm_power.current_mode);
            return;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power(cpphy_mdio_t *mdio) {
    if(mdio->switch_config.use_EMV) {
        cpphy_mgmt_power_emv(mdio);
    } else {
        cpphy_mgmt_power_orig(mdio);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_switch_port_power_config_orig(cpphy_mdio_t          *mdio,
                                              adm_phy_power_setup_t *setup,
                                              unsigned char          set) {
    unsigned int i;

    if(!set) {
        setup->time_on  = mdio->adm_power.setup.time_on;
        setup->time_off = mdio->adm_power.roundrobin ? (4 * (  mdio->adm_power.setup.time_on
                                                             + mdio->adm_power.setup.time_off))
                                                     : mdio->adm_power.setup.time_off;
        for(i = 0; i < 5; i++) {
            setup->mode[i] = mdio->adm_power.setup.mode[i];
        }
    } else {

        mdio->adm_power.timeout = 0;
        mdio->adm_power.current_on = 1;
        mdio->adm_power.current_port = 0;

        mdio->adm_power.roundrobin = ((setup->time_on * 4) < setup->time_off);
        mdio->adm_power.setup.time_on  = setup->time_on;
        mdio->adm_power.setup.time_off =   mdio->adm_power.roundrobin
                                         ? ((setup->time_off - (4 * setup->time_on)) / 4)
                                         : setup->time_off;
        DEB_INFOTRC("[adm_switch_port_power_config] Power setup: %s with %u on and %u off\n", 
                    mdio->adm_power.roundrobin ? "roundrobin" : "normal",
                    mdio->adm_power.setup.time_on,
                    mdio->adm_power.setup.time_off);
        for(i = 0; i < 5; i++) {
            DEB_INFOTRC("[adm_switch_port_power_config]              Port %u in mode %s\n", 
                        i, (setup->mode[i] == ADM_PHY_POWER_OFF)  ? "ADM_PHY_POWER_OFF" :
                           (setup->mode[i] == ADM_PHY_POWER_SAVE) ? "ADM_PHY_POWER_SAVE" :
                           (setup->mode[i] == ADM_PHY_POWER_ON)   ? "ADM_PHY_POWER_ON" : "unknown");
            mdio->adm_power.setup.mode[i] = setup->mode[i];
        }
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_switch_port_power_config_emv(cpphy_mdio_t          *mdio,
                                             adm_phy_power_setup_t *setup,
                                             unsigned char          set) {
    unsigned int i;

    if(!set) {
        setup->time_on  = mdio->adm_power.setup.time_on;
        setup->time_off = mdio->adm_power.roundrobin ? (4 * (  mdio->adm_power.setup.time_on
                                                             + mdio->adm_power.setup.time_off))
                                                     : mdio->adm_power.setup.time_off;
        for(i = 0; i < 5; i++) {
            setup->mode[i] = mdio->adm_power.setup.mode[i];
        }
    } else {

        mdio->adm_power.timeout = 0;
        mdio->adm_power.current_mode = CPPHY_POWER_MODE_ON;
        mdio->adm_power.current_port = 0;

        mdio->adm_power.setup.time_on  = setup->time_on;
        mdio->adm_power.roundrobin = (((CPMAC_ADM_PHY_PUP_MDI_TO + CPMAC_ADM_PHY_PUP_MDIX_TO) * 4) < CPMAC_ADM_PHY_PUP_MUTE_TO);
        mdio->adm_power.setup.time_off =   mdio->adm_power.roundrobin
                                         ? ((CPMAC_ADM_PHY_PUP_MUTE_TO - (4 * (CPMAC_ADM_PHY_PUP_MDI_TO + CPMAC_ADM_PHY_PUP_MDIX_TO))) / 4)
                                         : CPMAC_ADM_PHY_PUP_MUTE_TO;
        DEB_INFOTRC("Power setup: %s with %u on and %u off\n", mdio->adm_power.roundrobin ? "roundrobin" : "normal",
                                                               mdio->adm_power.setup.time_on,
                                                               mdio->adm_power.setup.time_off);
        for(i = 0; i < 5; i++) {
            mdio->adm_power.setup.mode[i] = setup->mode[i];
        }
        cpphy_mgmt_power(mdio);
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_switch_port_power_config(cpphy_mdio_t          *mdio,
                                         adm_phy_power_setup_t *setup,
                                         unsigned char          set) {
    if(mdio->switch_config.use_EMV) {
        return adm_switch_port_power_config_emv(mdio, setup, set);
    } else {
        return adm_switch_port_power_config_orig(mdio, setup, set);
    }
}


#if defined(CONFIG_AVM_POWER)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int adm_power_config(int state) {
    union _powermanagment_ethernet_state pstate;

    if(power_mdio->switch_config.use_EMV) {
        return 0;
    }

    pstate.Register = state;
    if(pstate.Bits.port > 4) {
        DEB_ERR("adm_power_config tried to set mode for port %u\n", pstate.Bits.port);
        return -1;
    }
    power_mdio->adm_power.setup.mode[pstate.Bits.port] = pstate.Bits.status;
    DEB_TRC("[adm_power_config] sets port %u to mode %s\n", 
            pstate.Bits.port, 
            (pstate.Bits.status == ADM_PHY_POWER_OFF)  ? "ADM_PHY_POWER_OFF" :
            (pstate.Bits.status == ADM_PHY_POWER_SAVE) ? "ADM_PHY_POWER_SAVE" :
            (pstate.Bits.status == ADM_PHY_POWER_ON)   ? "ADM_PHY_POWER_ON" : "unknown");
    return 0;
}
#endif /*--- #if defined(CONFIG_AVM_POWER) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void cpmac_work(void *data) {
    cpphy_mdio_t *mdio = (cpphy_mdio_t *) data;
    unsigned long next_run;
    unsigned long next_wait;
    unsigned int something_done, i;

    assert(mdio != NULL);
    do {
        mdio->work_to_do = 0;
        if(mdio->stop_work) {
            DEB_TRC("[%s] Stop work\n", __FUNCTION__);
            break;
        }
        something_done = 0;
        next_run = jiffies + 100000; /* Waiting should be a lot shorter than this */
        for(i = 0; i < CPMAC_WORK_MAX_ITEMS; i++) {
            if(mdio->work[i].active) {
                if(time_after_eq(jiffies, mdio->work[i].next_run)) { 
                    /* It is time to run this item */
                    if(mdio->work[i].item == NULL) {
                        DEB_ERR("[cpmac_work] item %u active, but without function!\n", i);
                        continue;
                    }
                    assert(mdio->work[i].item);
                    /*--- DEB_TEST("[cpmac_work] Running item %u\n", i); ---*/
                    mdio->work[i].next_run = jiffies + mdio->work[i].item(mdio);
                    /*--- DEB_TEST("[cpmac_work] Finished item %u\n", i); ---*/
                    something_done = 1;
                    break; /* Restart queue checking */
                }
                if(time_after(next_run, mdio->work[i].next_run)) {
                    next_run = mdio->work[i].next_run;
                }
            }
        }
        if(!something_done) {
            next_wait = next_run - jiffies;
            if(time_after(next_run, jiffies)) {
                /*--- DEB_TEST("[cpmac_work] Waiting for %u\n", next_wait); ---*/
                wait_event_interruptible_timeout(mdio->waitqueue, mdio->work_to_do, next_wait);
            } else {
                DEB_TEST("[cpmac_work] Not waiting\n");
            }
        }
    } while(1);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_start(cpphy_mdio_t *mdio) {
    mdio->stop_work = 0;
    INIT_WORK(&mdio->cpmac_work, cpmac_work, (void *) mdio);
    cancel_delayed_work(&mdio->cpmac_work);
    flush_workqueue(cpmac_global.workqueue);
    queue_delayed_work(cpmac_global.workqueue, &mdio->cpmac_work, 0);
    DEB_TRC("[%s] Start work\n", __FUNCTION__);
}


/*------------------------------------------------------------------------------------------*\
 * Add a function to be managed
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_work_add(cpphy_mdio_t        *mdio, 
                                cpmac_work_ident_t   ident,
                                cpmac_work_function  function,
                                unsigned long        initial_timeout) {
    DEB_INFOTRC("[cpphy_mgmt_work_add] Function for ID %u with timeout %lu added!\n", 
                ident,
                initial_timeout);
    if((mdio->work[ident].item != NULL) && (mdio->work[ident].item != function)) {
        DEB_ERR("[cpphy_mgmt_work_add] Different function for ID %u already added!\n", ident);
        return CPMAC_ERR_INTERNAL;
    }
    mdio->work[ident].item = function;
    if(time_after(mdio->work[ident].next_run, jiffies + initial_timeout)) {
        mdio->work[ident].next_run = jiffies + initial_timeout;
    }
    mdio->work[ident].active = 1;
    mdio->work_to_do = 1;
    wake_up_interruptible_sync(&mdio->waitqueue);
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
 * Remove a function to be managed
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_work_del(cpphy_mdio_t       *mdio, 
                                cpmac_work_ident_t  ident) {
    if(mdio->work[ident].active == 0) {
        DEB_WARN("[cpphy_mgmt_work_del] Function for ID %u is not set!\n", ident);
        return CPMAC_ERR_INTERNAL;
    }
    mdio->work[ident].active = 0;
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
 * Schedule the work item after the given timeout; 0 means as soon as possible
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_schedule(cpphy_mdio_t *mdio, 
                              cpmac_work_ident_t ident, 
                              unsigned long timeout) {
    if(mdio->work[ident].item == NULL) {
        DEB_INFO("[cpphy_mgmt_work_schedule] Item %u has no function set. Not scheduled!\n", ident);
        return;
    }
    mdio->work[ident].next_run = jiffies + timeout;
    mdio->work[ident].active = 1;
    mdio->work_to_do = 1;
    wake_up_interruptible_sync(&mdio->waitqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_stop(cpphy_mdio_t *mdio) {
    mdio->stop_work = 1;
    mdio->work_to_do = 1;
    wake_up(&mdio->waitqueue);
    flush_workqueue(cpmac_global.workqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_init(cpphy_mdio_t *mdio) {
    unsigned int i;

    init_waitqueue_head(&mdio->waitqueue);
    mdio->work_to_do = 1;
    for(i = 0; i < CPMAC_MAX_WORK_ITEMS; i++) {
        mdio->work[i].active = 0;
        mdio->work[i].item = NULL;
        mdio->work[i].next_run = 0;
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_deinit(cpphy_mdio_t *mdio) {
    cpphy_mgmt_work_stop(mdio);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_support_data(cpphy_mdio_t *mdio) {
    cpphy_cppi_t *cppi = mdio->cpmac_priv->cppi;
    unsigned int i;
    cpphy_tcb_t *tcb;

    local_irq_disable();

    switch_dump(mdio);

    DEB_SUPPORT("tcb management normal : %u alloced, %u freed\n", 
                cppi->support.tcbs_alloced, 
                cppi->support.tcbs_freed);
    DEB_SUPPORT("tcb management dynamic: %u alloced, %u freed\n", 
                cppi->support.tcbs_alloced_dynamic,
                cppi->support.tcbs_freed_dynamic);
    for(i = 0; i < CPPHY_PRIO_QUEUES; i++) {
        unsigned int count = 0;
        DEB_SUPPORT("tx priority queue %u:\n", i);
        DEB_SUPPORT("    MaxSize       = %u\n", cppi->TxPrioQueues.q[i].MaxSize);
        DEB_SUPPORT("    Free          = %u\n", cppi->TxPrioQueues.q[i].Free);
        for(tcb = (cpphy_tcb_t *) cppi->TxPrioQueues.q[i].First; tcb != NULL; tcb = (cpphy_tcb_t *) tcb->Next, count++)
            ;
        DEB_SUPPORT("      Counted     = %u\n", count);
        DEB_SUPPORT("    MaxDMAFree    = %u\n", cppi->TxPrioQueues.q[i].MaxDMAFree);
        DEB_SUPPORT("    DMAFree       = %u\n", atomic_read(&cppi->TxPrioQueues.q[i].DMAFree));
        DEB_SUPPORT("    Pause         = %u\n", cppi->TxPrioQueues.q[i].Pause);
        DEB_SUPPORT("    PauseInit     = %u\n", cppi->TxPrioQueues.q[i].PauseInit);
        DEB_SUPPORT("    BytesEnqueued = %u\n", cppi->TxPrioQueues.q[i].BytesEnqueued);
        DEB_SUPPORT("    BytesDequeued = %u\n", cppi->TxPrioQueues.q[i].BytesDequeued);
        DEB_SUPPORT("    First         = %p\n", cppi->TxPrioQueues.q[i].First);
        DEB_SUPPORT("    Last          = %p\n", cppi->TxPrioQueues.q[i].Last);
        DEB_SUPPORT("\n");
    }
    DEB_SUPPORT("\n");
    
    local_irq_enable();
    tasklet_schedule(&mdio->cpmac_priv->tasklet);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_debug(cpphy_mdio_t *mdio, unsigned int value) {
    VARIABLE_NOT_NEEDED(mdio);
    VARIABLE_NOT_NEEDED(value);

    /*--- DEB_TEST("[%s] Putting device %u into reset \n", __FUNCTION__, value); ---*/

    /*--- avm_register_reset_gpio(value, HIGH_ACTIVE); ---*/
    /*--- avm_put_device_into_reset(value); ---*/
}

