/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2006,2007, ... ,2011 AVM GmbH <fritzbox_info@avm.de>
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
#include <linux/sched.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <linux/init.h>
#include <linux/skbuff.h>
#include <asm/atomic.h>
#include <asm/mach_avm.h>
#if defined(CONFIG_ARCH_PUMA5)
#include <mach/hw_gpio.h>
#endif /*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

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
#if defined(CONFIG_MIPS_UR8)
#include <asm/mach-ur8/hw_nwss.h>
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/
#include "cpphy_if_g.h"
#include "cpmac_eth.h"
#include "cpmac_puma_if.h"
#include "cpmac_ar9_if.h"
#include "cpmac_interface.h"
#if defined(CONFIG_VR9)
#include <ifx_gpio.h>
#endif /*--- #if defined(CONFIG_VR9) ---*/

#if CPMAC_DEBUG_LEVEL & (CPMAC_DEBUG_LEVEL_ERROR | CPMAC_DEBUG_LEVEL_WARNING | CPMAC_DEBUG_LEVEL_INFOTRACE)
static const char *cpmac_work_names[] = {
                                         "TICK",
                                         "LINK_TICK",
                                         "LINK_CHECK",
                                         "POWERMGMT",
                                         "UPDATE_MAC_TABLE",
                                         "SWITCH_DUMP",
                                         "TOGGLE_PPPOA",
                                         "TOGGLE_VLAN"
};
#endif /*--- #if CPMAC_DEBUG_LEVEL & (CPMAC_DEBUG_LEVEL_ERROR | CPMAC_DEBUG_LEVEL_WARNING | CPMAC_DEBUG_LEVEL_INFOTRACE) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void cpphy_mgmt_check_powersave_settings(void) {
    unsigned int i;

    cpmac_global.power.powersaving_on_any_port = 0;
    for(i = 0; i < cpmac_global.ports; i++) {
        if(cpmac_global.power.setup.mode[i] == ADM_PHY_POWER_SAVE) {
            cpmac_global.power.powersaving_on_any_port = 1;
        }
    }
    DEB_INFOTRC("[%s] Powersaving on any port: %s\n", 
                __FUNCTION__, cpmac_global.power.powersaving_on_any_port ? "yes" : "no");
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_AVM_POWER)
static int adm_power_config(int state) {
    union _powermanagment_ethernet_state pstate;

    if(cpmac_global.power.use_EMV) {
        return 0;
    }

    pstate.Register = state;
    if(pstate.Bits.port >= cpmac_global.ports) {
        DEB_ERR("[%s] tried to set mode for port %u\n", __FUNCTION__, pstate.Bits.port);
        return -1;
    }
    if(pstate.Bits.status >= ADM_PHY_POWER_NUMBER_OF_MODES) {
        DEB_ERR("[%s] tried to set an illegal mode %u\n", __FUNCTION__, pstate.Bits.status);
        return -1;
    }
    if(!(cpmac_global.power.port_modes_possible[pstate.Bits.port] & (1 << pstate.Bits.status))) {
        switch(pstate.Bits.status) {
            case ADM_PHY_POWER_SAVE:
            case ADM_PHY_POWER_OFF:
                DEB_WARN("[%s] Could not set mode %s for port %u, setting ON instead\n",
                         __FUNCTION__, 
                         (pstate.Bits.status == ADM_PHY_POWER_SAVE) ? "SAVE" : "OFF",
                         pstate.Bits.port);
                pstate.Bits.status = ADM_PHY_POWER_ON;
                break;
            default:
                DEB_ERR("[%s] tried to set a mode %u that is not possible for this port %u.\n",
                        __FUNCTION__, pstate.Bits.status, pstate.Bits.port);
                return -1;
        }
    }
    cpmac_global.power.setup.mode[pstate.Bits.port] = pstate.Bits.status;
    /* Do not change the speed of an existing link, when POWER_OFF is requested */
    if(pstate.Bits.status != ADM_PHY_POWER_OFF) {
        cpmac_global.power.port_throttle_req[pstate.Bits.port] = pstate.Bits.throttle_eth ? 1 : 0;
    }
    DEB_TRC("[%s] sets port %u to mode %s %s\n", 
            __FUNCTION__,
            pstate.Bits.port, 
            (pstate.Bits.status == ADM_PHY_POWER_OFF)  ? "ADM_PHY_POWER_OFF" :
            (pstate.Bits.status == ADM_PHY_POWER_SAVE) ? "ADM_PHY_POWER_SAVE" :
            (pstate.Bits.status == ADM_PHY_POWER_ON)   ? "ADM_PHY_POWER_ON" : "unknown",
            pstate.Bits.throttle_eth ? "throttled" : "");

    cpphy_mgmt_check_powersave_settings();
    cpphy_mgmt_work_schedule(CPMAC_WORK_TICK, 0);
    return 0;
}
#endif /*--- #if defined(CONFIG_AVM_POWER) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power_init(void) {
    unsigned int port;

    /* Prepare a default timeout */
    cpmac_global.power.timeout = CPMAC_TICK_LENGTH;

    /* Initialize the power management for the PHYs */
    cpmac_global.power.setup.time_on  = CPMAC_ADM_PHY_PUP_TO;
    cpmac_global.power.setup.time_off = CPMAC_ADM_PHY_PDN_TO;
    assert(cpmac_global.ports <= AVM_CPMAC_MAX_PORTS);
    if(cpmac_global.power.use_EMV) {
        for(port = 0; port < cpmac_global.ports; port++) {
            if(port < 4) {
                cpmac_global.power.setup.mode[port] = ADM_PHY_POWER_ON;
            } else {
                cpmac_global.power.setup.mode[port] = ADM_PHY_POWER_OFF;
            }
            cpmac_global.power.port_mode[port] = CPPHY_POWER_MODE_LINK_LOST;
        }
        cpmac_global.power.linked_ports = 0xf;
    } else {
        for(port = 0; port < cpmac_global.ports; port++) {
            cpmac_global.power.port_on[port] = 0;
            if(cpmac_global.power.port_modes_possible[port] & (1 << ADM_PHY_POWER_OFF)) {
                cpmac_global.power.setup.mode[port] = ADM_PHY_POWER_OFF;
            } else if(cpmac_global.power.port_modes_possible[port] & (1 << ADM_PHY_POWER_ON)) {
                cpmac_global.power.setup.mode[port] = ADM_PHY_POWER_ON;
            }
        }
    }
    adm_switch_port_power_config(&cpmac_global.power.setup, 1);
    /* There is no handle from the power management, therefor use it like this. */
#   if defined(CONFIG_AVM_POWER)
    cpmac_global.power.power_module_handle = PowerManagmentRegister("ethernet", adm_power_config);
#   endif /*--- #if defined(CONFIG_AVM_POWER) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void cpphy_mgmt_set_led_state(unsigned char port, unsigned char led_on) {
    if(port < CPMAC_MAX_LED_HANDLES) {
        if(led_on != cpmac_global.led[port].on) {
            cpmac_global.led[port].on = led_on;
            DEB_INFOTRC("Set LAN LED %u to '%s'\n",
                        port,
                        led_on ? "on" : "off");
#           if defined(CONFIG_AVM_LED)
            if(cpmac_global.led[port].handle != 0) {
                avm_led_action_with_handle(cpmac_global.led[port].handle,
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
\*------------------------------------------------------------------------------------------*/
signed int cpphy_mgmt_reset_hw_init(unsigned short reset_bit __attribute__ ((unused))) {
#   if defined(CONFIG_VR9)
    static unsigned int gpio_module_registered = 0;
    if(!gpio_module_registered) {
        ifx_gpio_register(IFX_GPIO_MODULE_EXTPHY_RESET); 
        gpio_module_registered = 1;
    }
    cpphy_mgmt_reset_hw(reset_bit, 1);
    return reset_bit;
#   else
    return -1;
#   endif /*--- #if defined(CONFIG_VR9) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_reset_hw(signed int reset_bit, 
                         unsigned char reset_on __attribute__ ((unused))) {
    /* Get switch out of reset */
    if(reset_bit == 0xffff) {
        return;
    }
    DEB_TRC("[%s] Reset %s GPIO %d\n", __FUNCTION__, reset_on ? "on" : "off", reset_bit);
#   if defined(CONFIG_FUSIV_VX180)
    ikan_gpio_out_bit(reset_bit, reset_on ? 0 : 1);
#   elif defined(CONFIG_ARCH_PUMA5) /*--- #if defined(CONFIG_FUSIV_VX180) ---*/
    avm_gpio_ctrl(reset_bit, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(reset_bit, reset_on ? 0 : 1);
#   elif defined(CONFIG_AR9) /*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/
    if(reset_on) {
        ifx_gpio_output_clear(reset_bit, IFX_GPIO_MODULE_INTERNAL_SWITCH);
    } else {
        ifx_gpio_output_set(reset_bit, IFX_GPIO_MODULE_INTERNAL_SWITCH);
    }
#   elif defined(CONFIG_VR9) /*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/
    if(reset_on) {
        ifx_gpio_output_clear(reset_bit, IFX_GPIO_MODULE_EXTPHY_RESET);
    } else {
        ifx_gpio_output_set(reset_bit, IFX_GPIO_MODULE_EXTPHY_RESET);
    }
#   elif defined(CONFIG_MACH_AR724x) || defined(CONFIG_MACH_AR7240) || \
         defined(CONFIG_MACH_AR934x) /*--- #elif defined(CONFIG_VR9) ---*/
    /* FIXME */
#   else /*--- #elif defined(CONFIG_VR9) || defined(CONFIG_MACH_AR724x) ---*/
    if(reset_on) {
        avm_put_device_into_reset(reset_bit);
    } else {
        avm_take_device_out_of_reset(reset_bit);
    }
#   endif /*--- #else ---*/ /*--- #elif defined(CONFIG_VR9) || defined(CONFIG_VIRIAN) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_reset_port(phy_number_t phy_number, unsigned char reset_on) {
    signed int reset_bit = cpmac_global.phy[phy_number].reset_bit;
    if(reset_bit == 0xffff) {
        DEB_INFOTRC("[%s] No reset bit for phy %u\n", __FUNCTION__, phy_number);
        return;
    }
    cpphy_mgmt_reset_hw(reset_bit, reset_on);
}


/*------------------------------------------------------------------------------------------*\
 * Globally switch the PHYs or the switch on or off                                         *
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_global_power(unsigned char power_on) {
    unsigned char port, wait_needed = 0;
    phy_number_t phy_number;

    power_on = power_on ? 1 : 0;

#if !defined(CONFIG_VR9)    /*--- in cpphy_mgmt_reset_port liefert cpmac_global.phy[phy_number].reset_bit == 0 ---*/
    for(phy_number = 0; phy_number < cpmac_global.phys; phy_number++) {
        cpmac_phy_t *phy = &cpmac_global.phy[phy_number];
        unsigned char instance_number = phy->instance;
        cpmac_instance_t *instance = &cpmac_global.instance[instance_number];

        /* Is a change necessary? */
        if(phy->is_out_of_reset == power_on) {
            continue;
        }

        /* Change the reset state only if */
        if(   !power_on                          /* the HW is to be put into reset */
           || (power_on && instance->is_open)) { /* or the corresponding device is opened */
            /* Adjust reset value of HW */
            DEB_INFOTRC("[%s] PHY %u: Changing power to %s\n", 
                        __FUNCTION__, phy_number, power_on ? "on" : "off");

            cpphy_mgmt_reset_port(phy_number, power_on ? 0 : 1);
            phy->is_out_of_reset = power_on;

            if(phy->is_out_of_reset == 1) {
                wait_needed = 1;
            }
#           if defined(CONFIG_MIPS_OHIO)
            if(phy->is_out_of_reset) { /* TODO Does this work like this? */
                MDIO_CR = MDIO_CR_ENABLE | MDIO_CR_CLKDIV((avm_get_clock(avm_clock_id_vbus) / CPPHY_CLK_FREQ) - 1);
                DEB_INFO("[%s], vbus clk: %u\n", __FUNCTION__, avm_get_clock(avm_clock_id_vbus));
            }
#           endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
        }
    }
#endif /*--- #if !defined(CONFIG_VR9) ---*/

    if(wait_needed) {
        ssleep(1);
    }

    for(phy_number = 0; phy_number < cpmac_global.phys; phy_number++) {
        cpmac_phy_t *phy = &cpmac_global.phy[phy_number];
        /* Initialize instance */
        if(   power_on 
           && phy->is_out_of_reset
           && !phy->init_ran 
           && phy->f->init_phy) {
            phy->f->init_phy(phy_number);
        }
        phy->init_ran = phy->is_out_of_reset;
        /* Power down "disabled" ports */
        for(port = 0; port < cpmac_global.ports; port++) {
            if(   (cpmac_global.map_port_to_phy[port] != phy_number)
               || !phy->init_ran) {
                continue;
            }

            cpmac_global.power.port_on[port] = 1;
            if(   (power_on) 
               && (cpmac_global.power.setup.mode[port] == ADM_PHY_POWER_OFF)
               && phy->f->switch_port_power) {
                DEB_TRC("[%s] deactivate port %u\n", __FUNCTION__, port);
                phy->f->switch_port_power(port, 0);
                cpmac_global.power.port_on[port] = 0;
            }
        }
    }
    wake_up_interruptible(&cpmac_global.power.waitqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_global_power_set(cpmac_power_mode_t mode) {
    DEB_TRC("[%s] Setting global power to %s\n",
            __FUNCTION__,
            (mode == CPPHY_POWER_GLOBAL_NONE)    ? "none" :
            (mode == CPPHY_POWER_GLOBAL_SET_OFF) ? "set off" :
            (mode == CPPHY_POWER_GLOBAL_OFF)     ? "off" :
            (mode == CPPHY_POWER_GLOBAL_ON)      ? "on" : "unknown");
    cpmac_global.power.global = mode;
}


/*------------------------------------------------------------------------------------------*\
 * Return: 0 - continue power management routine
 *         1 - abort further handling
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_process_global_power(void) {
    unsigned char port;

    cpmac_global.power.global_portset = 0;
    switch(cpmac_global.power.global) {
        case CPPHY_POWER_GLOBAL_ON:
            DEB_INFOTRC("[%s] Global powerup active\n", __FUNCTION__);
            cpphy_mgmt_global_power_set(CPPHY_POWER_GLOBAL_NONE);
            cpphy_mgmt_global_power(1);
            cpmac_global.power.current_on = 1;
            return 1;
        case CPPHY_POWER_GLOBAL_SET_OFF:
            DEB_INFOTRC("[%s] Global powerdown activating\n", __FUNCTION__);
            cpphy_mgmt_global_power_set(CPPHY_POWER_GLOBAL_OFF);
            cpphy_mgmt_global_power(0);
            for(port = 0; port < cpmac_global.ports; port++) {
                cpphy_mgmt_set_led_state(port, 0);
            }
            cpmac_global.power.current_on = 0;
            return 1;
        case CPPHY_POWER_GLOBAL_OFF:
            DEB_INFOTRC("[%s] Global powerdown active\n", __FUNCTION__);
            cpmac_global.power.current_on = 0;
            return 1;
        case CPPHY_POWER_GLOBAL_NONE:
            break;
        default:
            DEB_ERR("[%s] Internal error: Global power with unknown value %u\n",
                    __FUNCTION__, cpmac_global.power.global);
            break;
    }
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_phy(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    return cpmac_global.linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_orig(cpphy_mdio_t *mdio) {
    unsigned char device, port;
#   if defined(CONFIG_AVM_POWERMETER)
    unsigned int portset = 0, powervalue = 100;
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    phy_number_t phy_number = (container_of(mdio, cpmac_instance_t, mdio))->phy; /* FIXME */

    assert(mdio->f->check_link != NULL);
    mdio->f->check_link(phy_number);

    cpmac_global.linked |= mdio->switch_config.mii_portmask;

    if(cpmac_global.event_update_needed) {
        cpmac_interface_event_update(); /* Linked ports could have changed */
    }

    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        unsigned char port_linked = (cpmac_global.linked & (1 << (port + mdio->switch_config.external_port_offset))) ? 1 : 0;
        cpphy_mgmt_set_led_state(port, port_linked);
#       if defined(CONFIG_AVM_POWERMETER)
        if((port < mdio->switch_config.ports) && (cpmac_global.power.port_on)) {
            powervalue += 10; /* Port is powered */
            if(port_linked) {
                /* Port is linked */
                portset |= (1 << port);
                powervalue += cpmac_global.event_data.port[port].speed100 ? 57 : 90; /* 100 MBit/s? */
            }
        }
#       endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    }
    cpphy_mgmt_power();
#   if defined(CONFIG_AVM_POWERMETER)
    PowerManagmentRessourceInfo(powerdevice_ethernet, PM_ETHERNET_PARAM(portset, powervalue));
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    for(device = 0; device < cpmac_global.virtual_devices; device++) {
        /*--- unsigned int carrier = netif_carrier_ok(cpmac_global.virtual_device[device].net_device); ---*/
        unsigned int carrier;

        carrier = netif_carrier_ok(cpmac_global.virtual_device[device].net_device);

        /*--- DEB_TEST("[cpphy_mgmt_check_link] '%s' carrier %s linked = %#x   %#x = ports\n", ---*/
                 /*--- cpmac_global.virtual_device[device].net_device->name, ---*/ 
                 /*--- carrier ? "on " : "off", ---*/
                 /*--- cpmac_global.linked, cpmac_global.virtual_device[device].portset); ---*/
        if(cpmac_global.linked & cpmac_global.virtual_device[device].portset) {
            if(!carrier) {
                netif_carrier_on(cpmac_global.virtual_device[device].net_device);
                DEB_INFOTRC("Switching carrier on for device %s\n", cpmac_global.virtual_device[device].net_device->name);
            }
        } else if(carrier) {
            netif_carrier_off(cpmac_global.virtual_device[device].net_device);
            DEB_INFOTRC("Switching carrier off for device %s\n", cpmac_global.virtual_device[device].net_device->name);
        }
    }

    return cpmac_global.linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_emv(cpphy_mdio_t *mdio) {
    unsigned int device, port;
#   if defined(CONFIG_AVM_POWERMETER)
    unsigned int portset = 0, powervalue = 100;
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    phy_number_t phy_number = (container_of(mdio, cpmac_instance_t, mdio))->phy; /* FIXME */

    assert(mdio->f->check_link != NULL);
    mdio->f->check_link(phy_number);

    if(cpmac_global.event_update_needed) {
        cpmac_interface_event_update(); /* Linked ports could have changed */
    }

    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        unsigned char port_linked = (cpmac_global.linked & (1 << (port + mdio->switch_config.external_port_offset))) ? 1 : 0;
        if(port < CPMAC_MAX_LED_HANDLES) {
            if(port_linked != cpmac_global.led[port].on) {
                cpmac_global.led[port].on = port_linked;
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
        if((port < mdio->switch_config.ports) && (cpmac_global.power.current_mode == CPPHY_POWER_MODE_ON)) {
            powervalue += 10; /* Port is powered */
            if(port_linked) {
                /* Port is linked */
                portset |= (1 << port);
                powervalue += cpmac_global.event_data.port[port].speed100 ? 57 : 90; /* 100 MBit/s? */
            }
        }
#       endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    }
    cpphy_mgmt_power();
#   if defined(CONFIG_AVM_POWERMETER)
    PowerManagmentRessourceInfo(powerdevice_ethernet, PM_ETHERNET_PARAM(portset, powervalue));
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    for(device = 0; device < cpmac_global.virtual_devices; device++) {
        unsigned int carrier = netif_carrier_ok(cpmac_global.virtual_device[device].net_device);

        /*--- DEB_TEST("[cpphy_mgmt_check_link] '%s' carrier %s linked = %#x   %#x = ports\n", ---*/
                 /*--- cpmac_global.virtual_device[device].net_device->name, ---*/ 
                 /*--- carrier ? "on " : "off", ---*/
                 /*--- cpmac_global.linked, cpmac_global.virtual_device[device].portset); ---*/
        if(cpmac_global.linked & cpmac_global.virtual_device[device].portset) {
            if(!carrier) {
                netif_carrier_on(cpmac_global.virtual_device[device].net_device);
                DEB_INFOTRC("Switching carrier on for device %s\n", cpmac_global.virtual_device[device].net_device->name);
            }
        } else if(carrier) {
            netif_carrier_off(cpmac_global.virtual_device[device].net_device);
            DEB_INFOTRC("Switching carrier off for device %s\n", cpmac_global.virtual_device[device].net_device->name);
        }
    }

    return cpmac_global.linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mgmt_check_link_old(cpphy_mdio_t *mdio) {
    if(mdio->f->mgmt_check_link != NULL)
        return mdio->f->mgmt_check_link(mdio);
    else {
        DEB_WARN("[%s] no mgmt_check_link defined!\n", __FUNCTION__);
        return 0;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_link_changed(void) {
    unsigned char port, device;
    unsigned int new_linked = 0;
#   if defined(CONFIG_AVM_POWERMETER)
    unsigned int powervalue = 100;
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

#   if (CPMAC_DEBUG_LEVEL & CPMAC_DEBUG_LEVEL_TRACE)
    cpmac_interface_print_link_state();
#   endif /*--- #if (CPMAC_DEBUG_LEVEL & CPMAC_DEBUG_LEVEL_TRACE) ---*/

    for(port = 0; port < cpmac_global.ports; port++) {
        unsigned char port_linked = cpmac_global.event_data.port[port].link;
        new_linked |= port_linked << port;
        cpphy_mgmt_set_led_state(port, port_linked);
#       if defined(CONFIG_AVM_POWERMETER)
        if(cpmac_global.power.port_on[port]) {
            /*--- powervalue += 10; ---*/ /* Port is powered */
            powervalue += cpmac_global.power.usage_percentage[cpmac_global.event_data.port[port].speed];
        }
#       endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/
    }
    cpmac_global.linked = new_linked;

#   if defined(CONFIG_AVM_POWERMETER)
    PowerManagmentRessourceInfo(powerdevice_ethernet, PM_ETHERNET_PARAM(cpmac_global.linked, powervalue));
#   endif /*--- #if defined(CONFIG_AVM_POWERMETER) ---*/

    for(device = 0; device < cpmac_global.virtual_devices; device++) {
        unsigned int carrier;

        carrier = netif_carrier_ok(cpmac_global.virtual_device[device].net_device);

        /*--- DEB_TEST("[cpphy_mgmt_check_link] '%s' carrier %s linked = %#x   %#x = ports\n", ---*/
                 /*--- cpmac_global.virtual_device[device].net_device->name, ---*/ 
                 /*--- carrier ? "on " : "off", ---*/
                 /*--- cpmac_global.linked, cpmac_global.virtual_device[device].external_portset); ---*/
        if(cpmac_global.linked & cpmac_global.virtual_device[device].external_portset) {
            if(!carrier) {
                netif_carrier_on(cpmac_global.virtual_device[device].net_device);
                DEB_INFOTRC("[%s] Switching carrier on for device %s\n", __FUNCTION__, cpmac_global.virtual_device[device].net_device->name);
            }
        } else if(carrier) {
            netif_carrier_off(cpmac_global.virtual_device[device].net_device);
            DEB_INFOTRC("[%s] Switching carrier off for device %s\n", __FUNCTION__, cpmac_global.virtual_device[device].net_device->name);
        }
    }

    cpmac_interface_event_update();
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_check_link(void) {
    phy_number_t phy_number;

    for(phy_number = 0; phy_number < cpmac_global.phys; phy_number++) {
        cpmac_phy_t *phy = &cpmac_global.phy[phy_number];
        if(phy->f->check_link != NULL) {
            phy->f->check_link(phy_number);
        }
    }

    if(!cpmac_global.event_update_needed) { /* No link changes? */
        return;
    }

    cpmac_global.event_update_needed = 0;
    cpphy_mgmt_link_changed();
}


/*------------------------------------------------------------------------------------------*\
 * Switch port power, assume link status is uptodate
\*------------------------------------------------------------------------------------------*/
static void cpphy_mgmt_power_orig(void) {
    unsigned int port, from = 0, to = cpmac_global.ports - 1;

    cpmac_global.power.timeout = CPMAC_TICK_LENGTH;

    /* Switch to different state than last run and use correct timeout*/
    cpmac_global.power.current_on = !cpmac_global.power.current_on;
    /* If global powerdown is needed, disable roundrobin for this run */
    if(cpmac_global.power.global) {
        if(cpphy_mgmt_process_global_power()) {
            /* Abort processing in power off cases */
            return;
        }
    } else if(cpmac_global.power.roundrobin) {
        /* If we are going to activate a port, it should be the next one */
        if(cpmac_global.power.current_on) {
            cpmac_global.power.current_port = (cpmac_global.power.current_port == 4)
                                              ? 0
                                              : (cpmac_global.power.current_port + 1);
        }
        from = to = cpmac_global.power.current_port;
    }

    /* There is no power saving without write access */
    if(!(cpmac_global.phy[0].Mode & CPPHY_SWITCH_MODE_WRITE)) { /* TODO No fixed phy! */
        return;
    }

    if(cpmac_global.power.powersaving_on_any_port == 0) {
        cpmac_global.power.timeout = CPMAC_TICK_LENGTH;
    } else {
        cpmac_global.power.timeout = (cpmac_global.power.current_on) ? cpmac_global.power.setup.time_on
                                                                     : cpmac_global.power.setup.time_off;
    }

    if(to >= cpmac_global.ports) {
        return;
    }

    for(port = from; port <= to; port++) {
        phy_number_t phy_number = cpmac_global.map_port_to_phy[port];
        unsigned char turn_on = 1;
        switch(cpmac_global.power.setup.mode[port]) {
            case ADM_PHY_POWER_ON:
                turn_on = 1;
                break;
            case ADM_PHY_POWER_OFF:
                turn_on = 0;
                break;
            case ADM_PHY_POWER_SAVE:
                turn_on = cpmac_global.power.current_on;
                break;
            case ADM_PHY_POWER_NUMBER_OF_MODES:
            default:
                DEB_ERR("[%s] Illegal port (%u) power state (%#x)!\n", 
                        __FUNCTION__, port, cpmac_global.power.setup.mode[port]);
                break;
        }
        if((turn_on == 0) && cpmac_global.event_data.port[port].link) { /* with link */
            turn_on = 1;
        }

        if(cpmac_global.power.port_on[port] != turn_on) {
            if(cpmac_global.phy[phy_number].f->switch_port_power) {
                DEB_TEST("[%s] Power %s PHY %u\n", __FUNCTION__, turn_on ? "up" : "down", port);
                cpmac_global.phy[phy_number].f->switch_port_power(port, turn_on);
                cpmac_global.power.port_on[port] = turn_on;
            }
        }

#       if defined(POWERMANAGEMENT_THROTTLE_ETH)
        if(turn_on == 1) {
            if(cpmac_global.power.port_throttle[port] != cpmac_global.power.port_throttle_req[port]) {
                cpmac_global.power.port_throttle[port] = cpmac_global.power.port_throttle_req[port];
                if(cpmac_global.phy[phy_number].f->switch_port_speed_throttle != NULL) {
                    cpmac_global.phy[phy_number].f->switch_port_speed_throttle(port, cpmac_global.power.port_throttle[port]);
                }
            }
        }
#       endif /*--- #if defined(POWERMANAGEMENT_THROTTLE_ETH) ---*/
    }
}


#define NEXT_PORT { cpmac_global.power.current_port = (port >= to) ? from : (port + 1); }
/*------------------------------------------------------------------------------------------*\
 * Switch port power, assume link status is uptodate
\*------------------------------------------------------------------------------------------*/
static void cpphy_mgmt_power_emv(cpphy_mdio_t *mdio) {
    unsigned char port, from = 0, to;

    /* There is no power saving without write access */
    if(!(cpmac_global.phy[0].Mode & CPPHY_SWITCH_MODE_WRITE)) { /* TODO No fixed PHY! */
        cpmac_global.power.timeout = CPMAC_TICK_LENGTH;
        return;
    }

    /* Global power modes */
    if(cpmac_global.power.global) {
        DEB_TEST("Global power%s active\n", 
                 (cpmac_global.power.global == CPPHY_POWER_GLOBAL_OFF) ? "off" : "on");
        if(cpmac_global.power.global == CPPHY_POWER_GLOBAL_OFF) {
            /* Driver startup */
            cpmac_global.power.timeout = CPMAC_TICK_LENGTH;
            /*--- ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_ON_IDLE_MDI); ---*/
            ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 1, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 2, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 3, CPPHY_POWER_MODE_OFF);
            ar_switch_port_power_emv(mdio, 4, CPPHY_POWER_MODE_ON_IDLE_MDI);
        } else {
            /* Driver activation */
            cpmac_global.power.timeout = CPMAC_ADM_PHY_PUP_TEST_10_TO;
            cpphy_mgmt_global_power_set(CPPHY_POWER_GLOBAL_NONE);
            ar_boot_power_on_emv();
            ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_LINK_LOST);
            cpmac_global.power.time_to_wait_to[0] = jiffies;
            ar_switch_port_power_emv(mdio, 1, CPPHY_POWER_MODE_LINK_LOST);
            cpmac_global.power.time_to_wait_to[1] = jiffies + 1 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((2 * HZ) / 10);
            ar_switch_port_power_emv(mdio, 2, CPPHY_POWER_MODE_LINK_LOST);
            cpmac_global.power.time_to_wait_to[2] = jiffies + 2 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((4 * HZ) / 10);
            ar_switch_port_power_emv(mdio, 3, CPPHY_POWER_MODE_LINK_LOST);
            cpmac_global.power.time_to_wait_to[3] = jiffies + 3 * CPMAC_ADM_PHY_PUP_IDLE_MDI + ((6 * HZ) / 10);
            cpmac_global.power.current_port = 0;
            cpmac_global.linked = 0xf;
        }
        return;
    }

    /* Normal sequence for all relevant ports */
    from = 0;
    to = 3;
    port = cpmac_global.power.current_port;

    /* Switch to different state than last run and use correct timeout*/
    cpmac_global.power.timeout = CPMAC_ADM_PHY_PUP_TEST_10_TO / 5;
    switch(cpmac_global.power.port_mode[port]) {
        case CPPHY_POWER_MODE_ON:
            if(ar_switch_test_link(port)) {
                NEXT_PORT;
                break; /* Do not change state as there is a link */
            }
            /* Wait at least CPMAC_ADM_PHY_PUP_LINKLOSS_TO */
            cpmac_global.power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_LINKLOSS_TO;
            cpmac_global.power.port_mode[port] = CPPHY_POWER_MODE_LINK_LOST;
            NEXT_PORT;
            break;

        case CPPHY_POWER_MODE_LINK_LOST:
            if(time_after(cpmac_global.power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            cpmac_global.linked &= ~(1 << port);
            /* If there is a link, it will be checked in the ON_MDIX function */
            ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDIX);
            cpmac_global.power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            DEB_TEST("[cpphy_mgmt_power] ports linked: %#x\n", cpmac_global.linked);
            break;

        case CPPHY_POWER_MODE_ON_MDIX:
            if(time_after(cpmac_global.power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            /* Do not toggle port 0 if at least one port is linked */
            if((port != 0) || (cpmac_global.linked == 0)) {
                ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDI_MLT3);
                cpmac_global.power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_IDLE_MDI;
            } else {
                if(ar_switch_test_link(port)) {
                    ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON);
                }
                cpmac_global.power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            }
            NEXT_PORT;
            break;

        case CPPHY_POWER_MODE_ON_MDI_MLT3:
            if(time_after(cpmac_global.power.time_to_wait_to[port], jiffies)) {
                NEXT_PORT;
                break;
            }
            ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON_MDIX);
            cpmac_global.power.time_to_wait_to[port] = jiffies + CPMAC_ADM_PHY_PUP_NORMAL_MDIX;
            NEXT_PORT;
            break;

        case CPPHY_POWER_MODE_OFF:
        case CPPHY_POWER_MODE_ON_IDLE_MDI:
        case CPPHY_POWER_MODE_ON_IDLE_MDIX:
        case CPPHY_POWER_MODE_ON_REDUCE_EMI:
        case CPPHY_POWER_MODE_ON_TESTMODE_10:
        case CPPHY_POWER_MODE_ON_TESTMODE_100:
        case CPPHY_POWER_MODE_ON_STOP_XOVER:
        case CPPHY_POWER_MODE_ON_MDI:
        case CPPHY_POWER_MODE_ON_MDI_NLP:
        case CPPHY_POWER_MODES:
        default:
            DEB_ERR("[cpphy_mgmt_power] Illegal power mode encountered! (%u)\n", cpmac_global.power.current_mode);
            return;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_power(void) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    if(cpmac_global.power.use_EMV) {
        cpphy_mgmt_power_emv(mdio);
    } else {
        cpphy_mgmt_power_orig();
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static cpmac_err_t cpphy_mgmt_port_power_config_orig(adm_phy_power_setup_t *setup,
                                                     unsigned char          set) {
    unsigned int i;

    if(!set) {
        setup->time_on  = cpmac_global.power.setup.time_on;
        setup->time_off = cpmac_global.power.roundrobin ? (4 * (  cpmac_global.power.setup.time_on
                                                                + cpmac_global.power.setup.time_off))
                                                        : cpmac_global.power.setup.time_off;
        for(i = 0; i < cpmac_global.ports; i++) {
            setup->mode[i] = cpmac_global.power.setup.mode[i];
        }
    } else {

        cpmac_global.power.timeout = 0;
        cpmac_global.power.current_on = 1;
        cpmac_global.power.current_port = 0;

        /*--- cpmac_global.power.roundrobin = ((setup->time_on * 4) < setup->time_off); ---*/
        cpmac_global.power.roundrobin = 0;
        cpmac_global.power.setup.time_on  = setup->time_on;
        cpmac_global.power.setup.time_off =   cpmac_global.power.roundrobin
                                            ? ((setup->time_off - (4 * setup->time_on)) / 4)
                                            : setup->time_off;
        DEB_INFOTRC("[adm_switch_port_power_config] Power setup: %s with %u on and %u off\n", 
                    cpmac_global.power.roundrobin ? "roundrobin" : "normal",
                    cpmac_global.power.setup.time_on,
                    cpmac_global.power.setup.time_off);
        for(i = 0; i < cpmac_global.ports; i++) {
            DEB_INFOTRC("[adm_switch_port_power_config]              Port %u in mode %s\n", 
                        i, (setup->mode[i] == ADM_PHY_POWER_OFF)  ? "ADM_PHY_POWER_OFF" :
                           (setup->mode[i] == ADM_PHY_POWER_SAVE) ? "ADM_PHY_POWER_SAVE" :
                           (setup->mode[i] == ADM_PHY_POWER_ON)   ? "ADM_PHY_POWER_ON" : "unknown");
            cpmac_global.power.setup.mode[i] = setup->mode[i];
        }
        cpphy_mgmt_check_powersave_settings();
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static cpmac_err_t adm_switch_port_power_config_emv(cpphy_mdio_t          *mdio __attribute__ ((unused)),
                                                    adm_phy_power_setup_t *setup,
                                                    unsigned char          set) {
    unsigned int i;

    if(!set) {
        setup->time_on  = cpmac_global.power.setup.time_on;
        setup->time_off = cpmac_global.power.roundrobin ? (4 * (  cpmac_global.power.setup.time_on
                                                                + cpmac_global.power.setup.time_off))
                                                        : cpmac_global.power.setup.time_off;
        for(i = 0; i < cpmac_global.ports; i++) {
            setup->mode[i] = cpmac_global.power.setup.mode[i];
        }
    } else {

        cpmac_global.power.timeout = 0;
        cpmac_global.power.current_mode = CPPHY_POWER_MODE_ON;
        cpmac_global.power.current_port = 0;

        cpmac_global.power.setup.time_on  = setup->time_on;
        cpmac_global.power.roundrobin = (((CPMAC_ADM_PHY_PUP_MDI_TO + CPMAC_ADM_PHY_PUP_MDIX_TO) * 4) < CPMAC_ADM_PHY_PUP_MUTE_TO);
        cpmac_global.power.setup.time_off =   cpmac_global.power.roundrobin
                                            ? ((CPMAC_ADM_PHY_PUP_MUTE_TO - (4 * (CPMAC_ADM_PHY_PUP_MDI_TO + CPMAC_ADM_PHY_PUP_MDIX_TO))) / 4)
                                            : CPMAC_ADM_PHY_PUP_MUTE_TO;
        DEB_INFOTRC("Power setup: %s with %u on and %u off\n", cpmac_global.power.roundrobin ? "roundrobin" : "normal",
                                                               cpmac_global.power.setup.time_on,
                                                               cpmac_global.power.setup.time_off);
        for(i = 0; i < cpmac_global.ports; i++) {
            cpmac_global.power.setup.mode[i] = setup->mode[i];
        }
        cpphy_mgmt_check_powersave_settings();
        cpphy_mgmt_power();
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_switch_port_power_config(adm_phy_power_setup_t *setup,
                                         unsigned char          set) {
    if(cpmac_global.power.use_EMV) {
        cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
        return adm_switch_port_power_config_emv(mdio, setup, set);
    } else {
        return cpphy_mgmt_port_power_config_orig(setup, set);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#   if (LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19))
static void cpmac_work(void *data) {
    /*--- cpphy_mdio_t *mdio = (cpphy_mdio_t *) data; ---*/
#   else /*--- #if (LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)) ---*/
static void cpmac_work(struct work_struct *workstruct __attribute__ ((unused))) {
    /*--- cpphy_mdio_t *mdio = container_of((struct delayed_work *) workstruct, cpphy_mdio_t, cpmac_work); ---*/
#   endif /*--- #else ---*/ /*--- #if (LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)) ---*/
    unsigned long next_run;
    unsigned long next_wait;
    unsigned int something_done, i;
    cpmac_work_t *work = &cpmac_global.work;

    DEB_TRC("[%s]\n", __FUNCTION__);
    do {
        work->work_to_do = 0;
        if(work->stop_work) {
            DEB_TRC("[%s] Stop work\n", __FUNCTION__);
            break;
        }
        something_done = 0;
        next_run = jiffies + 100000; /* Waiting should be a lot shorter than this */
        for(i = 0; i < CPMAC_WORK_MAX_ITEMS; i++) {
            if(work->item[i].active) {
                if(time_after_eq(jiffies, work->item[i].next_run)) { 
                    /* It is time to run this item */
                    if(work->item[i].function == NULL) {
                        DEB_ERR("[%s] item '%s' (%u) active, but without function!\n", 
                                __FUNCTION__, cpmac_work_names[i], i);
                        continue;
                    }
                    assert(work->item[i].function);
                    /*--- DEB_TEST("[%s] Running item %u\n", __FUNCTION__, i); ---*/
#                   if (CPMAC_DEBUG_LEVEL & CPMAC_DEBUG_LEVEL_TRACE)
                    work->item[i].number_of_calls++;
                    if(time_after(jiffies, work->item[i].last_dump + HZ)) {
                        DEB_TRC("[%s] Running item '%s' (%u) totaling %u times\n",
                                __FUNCTION__, cpmac_work_names[i], i, work->item[i].number_of_calls);
                        work->item[i].last_dump = jiffies;
                    }
#                   endif /*--- #if (CPMAC_DEBUG_LEVEL & CPMAC_DEBUG_LEVEL_TRACE) ---*/
                    work->item[i].next_run = jiffies + work->item[i].function();
                    /*--- DEB_TEST("[%s] Finished item %u\n", __FUNCTION__, i); ---*/
                    something_done = 1;
                    break; /* Restart queue checking */
                }
                if(time_after(next_run, work->item[i].next_run)) {
                    next_run = work->item[i].next_run;
                }
            }
        }
        if(!something_done) {
            next_wait = next_run - jiffies;
            if(time_after(next_run, jiffies)) {
                /*--- DEB_TEST("[%s] Waiting for %lu\n", __FUNCTION__, next_wait); ---*/
                wait_event_interruptible_timeout(work->waitqueue, work->work_to_do, next_wait);
            } else {
                DEB_TEST("[%s] Not waiting\n", __FUNCTION__);
            }
        }
    } while(1);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_start(void) {
    cpmac_work_t *work = &cpmac_global.work;
    DEB_TRC("[%s]\n", __FUNCTION__);
    work->stop_work = 0;
#   if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE)
    INIT_DELAYED_WORK(&work->cpmac_work, cpmac_work);
#   else /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
    INIT_WORK(&work->cpmac_work, cpmac_work, NULL);
#   endif /*--- #else ---*/ /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
    cancel_delayed_work(&work->cpmac_work);
    flush_workqueue(work->workqueue);
    queue_delayed_work(work->workqueue, &work->cpmac_work, 0);
    DEB_TRC("[%s] Start work\n", __FUNCTION__);
}


/*------------------------------------------------------------------------------------------*\
 * Add a function to be managed
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_work_add(cpmac_work_ident_t   ident,
                                cpmac_work_function  function,
                                unsigned long        initial_timeout) {
    cpmac_work_t *work = &cpmac_global.work;

    if(ident >= CPMAC_WORK_MAX_ITEMS) {
        DEB_WARN("[%s] Can not add work %u!\n", __FUNCTION__, ident);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    DEB_INFOTRC("[%s] Function %p for '%s' (%u) with timeout %lu added!\n", 
                __FUNCTION__,
                function,
                cpmac_work_names[ident],
                ident,
                initial_timeout);
    if((work->item[ident].function != NULL) && (work->item[ident].function != function)) {
        DEB_ERR("[%s] Different function for '%s' (%u) already added!\n",
                __FUNCTION__, cpmac_work_names[ident], ident);
        return CPMAC_ERR_INTERNAL;
    }
    work->item[ident].function = function;
    if(time_after(work->item[ident].next_run, jiffies + initial_timeout)) {
        work->item[ident].next_run = jiffies + initial_timeout;
    }
    work->item[ident].active = 1;
    work->item[ident].last_dump = jiffies;
    work->item[ident].number_of_calls = 0;
    work->work_to_do = 1;
    wake_up_interruptible_sync(&work->waitqueue);
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
 * Remove a function to be managed
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_work_del(cpmac_work_ident_t ident) {
    cpmac_work_t *work = &cpmac_global.work;

    if(ident >= CPMAC_WORK_MAX_ITEMS) {
        DEB_WARN("[%s] Can not add work %u!\n", __FUNCTION__, ident);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    DEB_TRC("[%s]\n", __FUNCTION__);
    if(work->item[ident].active == 0) {
        DEB_WARN("[%s] Function for '%s' (%u) is not set!\n", 
                 __FUNCTION__, cpmac_work_names[ident], ident);
        return CPMAC_ERR_INTERNAL;
    }
    work->item[ident].active = 0;
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
 * Schedule the work item after the given timeout; 0 means as soon as possible
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_schedule(cpmac_work_ident_t ident, unsigned long timeout) {
    cpmac_work_t *work = &cpmac_global.work;

    if(ident >= CPMAC_WORK_MAX_ITEMS) {
        DEB_WARN("[%s] Can not add work %u!\n", __FUNCTION__, ident);
        return;
    }
    DEB_TRC("[%s]\n", __FUNCTION__);
    if(work->item[ident].function == NULL) {
        DEB_INFO("[%s] Item %u has no function set. Not scheduled!\n", __FUNCTION__, ident);
        return;
    }
    work->item[ident].next_run = jiffies + timeout;
    work->item[ident].active = 1;
    work->work_to_do = 1;
    wake_up_interruptible_sync(&work->waitqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_work_stop(void) {
    cpmac_work_t *work = &cpmac_global.work;
    DEB_TRC("[%s]\n", __FUNCTION__);
    work->stop_work = 1;
    work->work_to_do = 1;
    wake_up(&work->waitqueue);
    flush_workqueue(work->workqueue);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_init(void) {
    cpmac_work_t *work = &cpmac_global.work;
    unsigned int i;

    work->workqueue = create_singlethread_workqueue("CPMAC workqueue");
    init_waitqueue_head(&work->waitqueue);
    work->work_to_do = 1;
    for(i = 0; i < CPMAC_WORK_MAX_ITEMS; i++) {
        work->item[i].active = 0;
        work->item[i].function = NULL;
        work->item[i].next_run = 0;
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_deinit(void) {
    cpmac_work_t *work = &cpmac_global.work;
    cpphy_mgmt_work_stop();
    flush_workqueue(work->workqueue);
    destroy_workqueue(work->workqueue);
    /* FIXME Correct handling of PHY deinit */
    /*--- if(mdio->f->deinit_phy) { ---*/
	   /*--- mdio->f->deinit_phy(mdio); ---*/
    /*--- } ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_support_data(void) {
#   if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO)
#   cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    cpphy_cppi_t *cppi = mdio->cpmac_priv->cppi;
    unsigned int i;
    cpphy_tcb_t *tcb;
#   endif /*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO) ---*/

    local_irq_disable();

    switch_dump();

#   if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO)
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
#   endif /*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO) ---*/
    DEB_SUPPORT("\n");
    
    local_irq_enable();
#   if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO)
    tasklet_schedule(&mdio->cpmac_priv->tasklet);
#   endif /*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO) ---*/
}


/*------------------------------------------------------------------------------------------*\
 * Dump the given memory location                                                           *
 * Arguments: ptr    - Memory location                                                      *
 *            size   - size of items to output (1, 2, 4 bytes)                              *
 *            length - number of items to output                                            *
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_debug_peek(void *ptr, unsigned int size, unsigned int length) {
#   define PEEK_BUFFER_SIZE 256
    char *buffer;
    unsigned int bufptr, i;

    if(ptr == NULL) {
        DEB_ERR("[%s] NULL pointer!\n", __FUNCTION__);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    buffer = kmalloc(PEEK_BUFFER_SIZE, GFP_KERNEL);
    if(buffer == NULL) {
        DEB_ERR("[%s] Out of memory!\n", __FUNCTION__);
        return CPMAC_ERR_NOMEM;
    }
    bufptr = 0;
    for(i = 1; i <= length; i++) {
        switch(size) {
            case 1:
                bufptr += snprintf(buffer + bufptr, PEEK_BUFFER_SIZE - bufptr, "%02x ", *(((unsigned char *) ptr) + i - 1));
                break;
            case 2:
                bufptr += snprintf(buffer + bufptr, PEEK_BUFFER_SIZE - bufptr, "%04x ", *(((unsigned short *) ptr) + i - 1));
                break;
            case 4:
                bufptr += snprintf(buffer + bufptr, PEEK_BUFFER_SIZE - bufptr, "%08x ", *(((unsigned int *) ptr) + i - 1));
                break;
            default:
                DEB_ERR("[%s] Illegal size (%u) given!\n", __FUNCTION__, size);
                kfree(buffer);
                return CPMAC_ERR_EXCEEDS_LIMIT;
        }
        if(!(i & 0x7)) {
            DEB_SUPPORT("  %s\n", buffer);
            bufptr = 0;
        }
    }
    if(bufptr != 0) {
        DEB_SUPPORT("  %s\n", buffer);
    }
    DEB_SUPPORT("\n");
    kfree(buffer);

    return CPMAC_ERR_NOERR;
#   undef PEEK_BUFFER_SIZE
}


/*------------------------------------------------------------------------------------------*\
 * Dump the given memory location                                                           *
 * Arguments: ptr   - Memory location                                                       *
 *            size  - size of items to write (1, 2, 4 bytes)                                *
 *            value - Value to write                                                        *
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_mgmt_debug_poke(void *ptr, unsigned int size, unsigned int value) {
    if(ptr == NULL) {
        DEB_ERR("[%s] NULL pointer!\n", __FUNCTION__);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    switch(size) {
        case 1:
            *((unsigned char *) ptr) = (unsigned char) value;
            break;
        case 2:
            *((unsigned short *) ptr) = (unsigned short) value;
            break;
        case 4:
            *((unsigned int *) ptr) = value;
            break;
        default:
            DEB_ERR("[%s] Illegal size (%u) given!\n", __FUNCTION__, size);
            return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mgmt_debug(cpphy_mdio_t *mdio __attribute__ ((unused)),
                      unsigned int value __attribute__ ((unused))) {
    /*--- DEB_TEST("[%s] Putting device %u into reset \n", __FUNCTION__, value); ---*/

    /*--- avm_register_reset_gpio(value, HIGH_ACTIVE); ---*/
    /*--- avm_put_device_into_reset(value); ---*/
}

