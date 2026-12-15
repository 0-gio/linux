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
#include <linux/ioctl.h>
#include <linux/skbuff.h>
#include <asm/atomic.h>
#include <asm/mach_avm.h>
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
#include "cpphy_mgmt.h"
#include "cpphy_if.h"
#include "cpphy_if_g.h"
#include "adm6996.h"
#include "tantos.h"
#include "cpphy_adm6996.h"
#include "cpphy_ar8216.h"
#include "cpmac_eth.h"
#include "cpmac_interface.h"
#include <linux/ar_reg.h>
#if defined(CONFIG_AR9)
#include <asm/mach-infineon/ifx_regs.h>
#include "ifx_ar9/ifxmips_3port_sw_reg.h"
#endif /*--- #if defined(CONFIG_AR9) ---*/

#if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
/*------------------------------------------------------------------------------------------*\
 * Register cache
\*------------------------------------------------------------------------------------------*/
#define ADM_TANTOS_GET(phy_number, addr) tantos_read((phy_number), (unsigned short *) &(addr))
#define ADM_TANTOS_PUT(phy_number, addr, dat) tantos_write((phy_number), (unsigned short *) &(addr), (dat))
#define ADM_TANTOS_SYNC(phy_number, addr) tantos_write((phy_number), (unsigned short *) &(addr), *((unsigned short *) &(addr)))

#define ADM_TANTOS_PHY_GET(phy_number, phy, addr) tantos_phy_access((phy_number), TANTOS_MIIAC_READ, (unsigned short *) &(addr), (phy), 0)
#define ADM_TANTOS_PHY_PUT(phy_number, phy, addr, data) tantos_phy_access((phy_number), TANTOS_MIIAC_WRITE, (unsigned short *) &(addr), (phy), (data))
#define ADM_TANTOS_PHY_SYNC(phy_number, phy, addr) tantos_phy_access((phy_number), TANTOS_MIIAC_SYNC, (unsigned short *) &(addr), (phy), 0)

#define PRINT_REGISTER(x) DEB_SUPPORT("Reg %#3x = %#4x\n", x, ADM_GET_EEPROM_REG(phy_number, (x)));
#define PRINT_TANTOS_REGISTER(x) DEB_SUPPORT("Reg %#3x = %#4x\n", x, ADM_TANTOS_GET(phy_number, (x)));
#define NUMBER_OF_SERIAL_REGISTERS (0x3c + 1)
/* alle 200ms Register aktualisieren */
#define MAX_SERIAL_REGISTER_AGE (HZ / 4)
struct adm_struct adm_serial_register;
static unsigned int *serial_register = (unsigned int *) &adm_serial_register;
#define ADM_SERIAL_SIZE 42
static unsigned short adm_serial_registers[ADM_SERIAL_SIZE] = {
/* 3 */  REG_ADM_LC_ID, REG_ADM_LC_STATUS0, REG_ADM_LC_STATUS2,
/* 6 */  REG_ADM_LC_RXPKTCNT0, REG_ADM_LC_RXPKTCNT1, REG_ADM_LC_RXPKTCNT2, REG_ADM_LC_RXPKTCNT3, REG_ADM_LC_RXPKTCNT4, REG_ADM_LC_RXPKTCNT5,
/* 6 */  REG_ADM_LC_RXPKTBYTECNT0, REG_ADM_LC_RXPKTBYTECNT1, REG_ADM_LC_RXPKTBYTECNT2, REG_ADM_LC_RXPKTBYTECNT3, REG_ADM_LC_RXPKTBYTECNT4, REG_ADM_LC_RXPKTBYTECNT5,
/* 6 */  REG_ADM_LC_TXPKTCNT0, REG_ADM_LC_TXPKTCNT1, REG_ADM_LC_TXPKTCNT2, REG_ADM_LC_TXPKTCNT3, REG_ADM_LC_TXPKTCNT4, REG_ADM_LC_TXPKTCNT5,
/* 6 */  REG_ADM_LC_TXPKTBYTECNT0, REG_ADM_LC_TXPKTBYTECNT1, REG_ADM_LC_TXPKTBYTECNT2, REG_ADM_LC_TXPKTBYTECNT3, REG_ADM_LC_TXPKTBYTECNT4, REG_ADM_LC_TXPKTBYTECNT5,
/* 6 */  REG_ADM_LC_COLLISIONCNT0, REG_ADM_LC_COLLISIONCNT1, REG_ADM_LC_COLLISIONCNT2, REG_ADM_LC_COLLISIONCNT3, REG_ADM_LC_COLLISIONCNT4, REG_ADM_LC_COLLISIONCNT5,
/* 6 */  REG_ADM_LC_ERRCNT0, REG_ADM_LC_ERRCNT1, REG_ADM_LC_ERRCNT2, REG_ADM_LC_ERRCNT3, REG_ADM_LC_ERRCNT4, REG_ADM_LC_ERRCNT5,
/* 3 */  REG_ADM_LC_OVERFLOWFLAG0, REG_ADM_LC_OVERFLOWFLAG2, REG_ADM_LC_OVERFLOWFLAG4
/* => 42 */
};

static const unsigned short adm_port_registers[] = {
    REG_ADM_LC_PORT0_CONF, REG_ADM_LC_PORT1_CONF, REG_ADM_LC_PORT2_CONF,
    REG_ADM_LC_PORT3_CONF, REG_ADM_LC_PORT4_CONF, REG_ADM_LC_PORT5_CONF
};

static const unsigned int adm_port_link_bits[] = {
    ADM_STATUS0_PORT0_LINKUP, ADM_STATUS0_PORT1_LINKUP, ADM_STATUS0_PORT2_LINKUP,
    ADM_STATUS0_PORT3_LINKUP, ADM_STATUS0_PORT4_LINKUP, 0, 0
};

static const unsigned int adm_vlan_port_map[] = {
    (1 << 0), (1 << 2), (1 << 4), (1 << 6), (1 << 7), (1 << 8)
};

static tantos_switch_struct tantos_switch_memory;
tantos_ports_struct *tantos_ports = (tantos_ports_struct *) &tantos_switch_memory;
static tantos_switch_struct *tantos_switch = &tantos_switch_memory;
static tantos_phy_struct tantos_phy_memory[7];
static tantos_phy_struct *tantos_phys = tantos_phy_memory;
static tantos_counter_struct tantos_counter_memory[7];


/*------------------------------------------------------------------------------------------*\
 * The configuration is defined in cpphy_switch.c                                           *
\*------------------------------------------------------------------------------------------*/
extern cpmac_switch_configuration_t switch_configuration[CPMAC_SWITCH_CONF_MAX_PRODUCTS][CPMAC_MODE_MAX_NO];

/*------------------------------------------------------------------------------------------*\
 * initialize GPIO pins.  output mode, low
\*------------------------------------------------------------------------------------------*/
#   if defined(CONFIG_MIPS_OHIO)
static void adm_gpio_finit(void) {
    avm_gpio_ctrl(GPIO_BIT_FSER_CLK, FUNCTION_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_ctrl(GPIO_BIT_MII_DIO, FUNCTION_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_ctrl(GPIO_BIT_MII_DCLK, FUNCTION_PIN, GPIO_OUTPUT_PIN);
}
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int adm_read_32Bit_cached(phy_number_t phy_number, unsigned int addr) {
    unsigned int address, data;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ))
        return 0;

    /* Counter Register lesen */
    address = (addr - 0xa0) >> 1;
    data =   mdio_read((unsigned short) (addr >> 5), addr & 0x1f) 
          + (mdio_read((unsigned short) ((addr + 1)) >> 5, (addr + 1) & 0x1f) << 16);
    if(address >= sizeof(adm_serial_register) / sizeof(serial_register[0])) {
        panic("read: serial_register[%x] out of index (max 0x%x)\n", address, sizeof(adm_serial_register) / sizeof(serial_register[0]));
    }
    serial_register[address] = data;
    return data;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short adm_read(phy_number_t phy_number, unsigned short addr) {
    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ)) {
        DEB_INFO("adm_read called without being allowed to read!\n");
        return 0;
    }

    return mdio_read((unsigned short) (addr >> 5), addr & 0x1f);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int adm_read_32(phy_number_t phy_number, unsigned int addr) {
    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ)) {
        DEB_INFO("[%s] called without being allowed to read!\n", __FUNCTION__);
        return 0;
    }
    if(addr >= (1u << 16)) {
        DEB_WARN("[%s] No 32 bit reads possible\n", __FUNCTION__);
        return 0;
    }

    return mdio_read((unsigned short) (addr >> 5), addr & 0x1f);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
static unsigned int adm_safe_read(cpphy_mdio_t *mdio, unsigned short addr) {
    unsigned int count = 0, first, second;

    first = adm_read(mdio, addr);
    do {
        count++;
        second = adm_read(mdio, addr);
        if(first == second) {
            if(count > 1) {
                DEB_TEST("Value correct for register %#x on read number %u\n", addr, count);
            }
            return first;
        } else {
            DEB_TEST("Addr %#x: %#x != %#x\n", addr, first, second);
        }
        first = second;
    } while(count < 5);
    DEB_ERR("Could not read correct value for register %#x\n", addr);
    return 0;
}
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short tantos_read(phy_number_t phy_number, unsigned short *ptr) {
    unsigned short addr    = (unsigned short) (ptr - (unsigned short *) tantos_switch);
    unsigned short value = adm_read(phy_number, addr);

    /*--- DEB_TEST("tantos_read: ptr = %p, tantos_switch = %p\n", ptr, tantos_switch); ---*/
    /*--- DEB_TEST("tantos_read: addr = %x, value = %x\n", addr, value); ---*/
    if(addr > sizeof(tantos_switch_memory) / sizeof(unsigned short))
        panic("[%s] addr %x out of range (max %x)\n", __FUNCTION__, addr, sizeof(tantos_switch_memory) / sizeof(unsigned short));
    ((unsigned short *) tantos_switch)[addr] = value;
    return value;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_update_error_status(phy_number_t phy_number, unsigned char port) {
    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ))
        return;

    switch(port) {
        case 0:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT0);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT0);
            break;
        case 1:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT1);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT1);
            break;
        case 2:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT2);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT2);
            break;
        case 3:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT3);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT3);
            break;
        case 4:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT4);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT4);
            break;
        case 5:
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT5);
            ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT5);
            break;
        default:
            DEB_ERR("adm_update_error_status, unhandled port %u\n", port);
            break;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_update_cache(phy_number_t phy_number) {
    unsigned short i = 0;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ))
        return;

    for(i = 0; i < ADM_SERIAL_SIZE; i++) {
        ADM_GET_SERIAL_REG(phy_number, adm_serial_registers[i]);
        PRINT_REGISTER(adm_serial_registers[i]);
    }
}


/*------------------------------------------------------------------------------------------*\
 * write register to ADM6996 eeprom registers
\*------------------------------------------------------------------------------------------*/
int adm_write(phy_number_t phy_number, unsigned short addr, unsigned short dat) {
    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE)) {
        return -1;
    }

    /*--- DEB_TEST("[%s] Write reg %#x: %#x -> %#x\n", __FUNCTION__, addr, cpphy_mdio_user_access_read(mdio, addr & 0x1f, addr >> 5), dat); ---*/
    mdio_write((unsigned short) (addr >> 5), addr & 0x1f, dat);
    /*--- cpphy_mdio_user_access_write(mdio, addr & 0x1f, addr >> 5, dat); ---*/
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int adm_write_32(phy_number_t phy_number, unsigned int addr, unsigned int dat) {
    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE)) {
        DEB_INFO("[%s] called without being allowed to write!\n", __FUNCTION__);
        return 0;
    }
    if((addr >= (1u << 16)) || (dat >= (1u << 16))) {
        DEB_WARN("[%s] No 32 bit writes possible\n", __FUNCTION__);
        return 0;
    }

    return mdio_write((unsigned short) (addr >> 5), addr & 0x1f, (unsigned short) dat);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short tantos_write(phy_number_t phy_number, unsigned short *ptr, unsigned short value) {
    unsigned short addr = (unsigned short) (ptr - (unsigned short *) tantos_switch);

    if(addr > sizeof(tantos_switch_memory) / sizeof(unsigned short))
        panic("[%s] addr %x out of range (max %x)\n", __FUNCTION__, addr, sizeof(tantos_switch_memory) / sizeof(unsigned short));
    ((unsigned short *) tantos_switch)[addr] = value;
    return adm_write(phy_number, addr, value);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void tantos_wait_for_access_complete(phy_number_t phy_number) {
    for( ;; ) {
        ADM_TANTOS_GET(phy_number, tantos_switch->MIIAC);
        if(tantos_switch->MIIAC.MBUSY == 0)
            break;
        schedule();
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int tantos_phy_access(phy_number_t    phy_number,
                                      unsigned char   method,
                                      unsigned short *regadr,
                                      unsigned short  phyadr,
                                      unsigned short  data) {
    unsigned short value = 0;
    unsigned short addr  = (unsigned short) (regadr - (unsigned short *) tantos_phys);
    cpmac_phy_t *phy = &cpmac_global.phy[phy_number];

    if(phyadr >= sizeof(tantos_phy_memory) / sizeof(tantos_phy_memory[0])) {
        panic("[%s] illegal phyadr %x (max 0x%x)\n", __FUNCTION__, phyadr, sizeof(tantos_phy_memory) / sizeof(tantos_phy_memory[0]));
    }
    if(addr >= sizeof(tantos_phy_memory[0]) / sizeof(unsigned short)) {
        panic("[%s] illegal addr %x (max 0x%x)\n", __FUNCTION__, addr, sizeof(tantos_phy_memory[0]) / sizeof(unsigned short));
    }

    if(method == TANTOS_MIIAC_SYNC) {
        data = ((unsigned short *) &(tantos_phy_memory[phyadr]))[addr];
        method = TANTOS_MIIAC_WRITE;
    }
    value = data;
    if(down_interruptible(&phy->semaphore_switch) != 0) {
        DEB_WARN("[%s] Semaphore interrupted!\n", __FUNCTION__);
        return 0;
    }
    tantos_wait_for_access_complete(phy_number);  /* Wait until UserAccess ready */
    tantos_switch->MIIAC.OP    = method;
    tantos_switch->MIIAC.PHYAD = phyadr;
    tantos_switch->MIIAC.REGAD = addr;
    if(method == TANTOS_MIIAC_WRITE) {
        ((unsigned short *) &(tantos_phy_memory[phyadr]))[addr] = data;
        ADM_TANTOS_PUT(phy_number, tantos_switch->MIIWD, data);
    }
    ADM_TANTOS_SYNC(phy_number, tantos_switch->MIIAC);
    tantos_wait_for_access_complete(phy_number);  /* Wait for Read to complete */

    if(method == TANTOS_MIIAC_READ) {
        value = ADM_TANTOS_GET(phy_number, tantos_switch->MIIRD);
        ((unsigned short *) &(tantos_phy_memory[phyadr]))[addr] = value;
    }
    /*--- DEB_TRC("[%s] %s phy %u, reg %#x = %#x\n", __FUNCTION__, ---*/
            /*--- (method == TANTOS_MIIAC_WRITE) ? "Writing" : "Reading", ---*/
            /*--- phyadr, ---*/
            /*--- addr, ---*/
            /*--- value); ---*/
    up(&phy->semaphore_switch);
    return value;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void tantos_wait_for_counter_access_complete(phy_number_t phy_number) {
    for( ;; ) {
        ADM_TANTOS_GET(phy_number, tantos_switch->RCC);
        if(tantos_switch->RCC.BAS == 0)
            break;
        schedule();
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int tantos_counter_access(phy_number_t    phy_number,
                                          unsigned short  method,
                                          unsigned short  phy_adr,
                                          unsigned short  offset) {
    unsigned int value = 0;
    cpmac_phy_t *phy = &cpmac_global.phy[phy_number];
    /*--- unsigned int addr  = (unsigned int) (regadr - (unsigned short *) tantos_phys); ---*/

    /*--- if(phyadr >= sizeof(tantos_phy_memory) / sizeof(tantos_phy_memory[0])) { ---*/
        /*--- panic("[%s] illegal phyadr %x (max 0x%x)\n", __FUNCTION__, phyadr, sizeof(tantos_phy_memory) / sizeof(tantos_phy_memory[0])); ---*/
    /*--- } ---*/
    /*--- if(addr >= sizeof(tantos_phy_memory[0]) / sizeof(unsigned short)) { ---*/
        /*--- panic("[%s] illegal addr %x (max 0x%x)\n", __FUNCTION__, addr, sizeof(tantos_phy_memory[0]) / sizeof(unsigned short)); ---*/
    /*--- } ---*/

    if(phy_adr >= 7) {
        panic("[%s] Illegal PHY number %u\n", __FUNCTION__, phy_adr);
    }
    if(offset > 27) {
        panic("[%s] Illegal offset %u\n", __FUNCTION__, offset);
    }

    switch(method) {
        case TANTOS_COUNTER_READ:
            if(down_interruptible(&phy->semaphore_switch) != 0) {
                DEB_WARN("[%s] Semaphore interrupted!\n", __FUNCTION__);
                return 0;
            }
            tantos_wait_for_counter_access_complete(phy_number);
            tantos_switch->RCC.CAC = method;
            tantos_switch->RCC.PORTC = phy_adr;
            tantos_switch->RCC.OFFSET = offset;
            tantos_switch->RCC.BAS = 1;
            ADM_TANTOS_SYNC(phy_number, tantos_switch->RCC);
            tantos_wait_for_counter_access_complete(phy_number);
            value =    ADM_TANTOS_GET(phy_number, tantos_switch->RCSL)
                    + (ADM_TANTOS_GET(phy_number, tantos_switch->RCSH) << 16);
            up(&phy->semaphore_switch);
            return value;
        case TANTOS_COUNTER_READ_ALL:
            if(down_interruptible(&phy->semaphore_switch) != 0) {
                DEB_WARN("[%s] Semaphore interrupted!\n", __FUNCTION__);
                return 0;
            }
            tantos_wait_for_counter_access_complete(phy_number);
            tantos_switch->RCC.CAC = method;
            tantos_switch->RCC.PORTC = phy_adr;
            tantos_switch->RCC.OFFSET = 0;
            tantos_switch->RCC.BAS = 1;
            ADM_TANTOS_SYNC(phy_number, tantos_switch->RCC);
            tantos_counter_memory[phy_adr].RxGoodByte = 0;
            tantos_counter_memory[phy_adr].RxBadByte = 0;
            tantos_counter_memory[phy_adr].TxGoodByte = 0;
            for(offset = 0; offset <= 0x27; offset++) {
                tantos_wait_for_counter_access_complete(phy_number);
                value =   ADM_TANTOS_GET(phy_number, tantos_switch->RCSL)
                        + (ADM_TANTOS_GET(phy_number, tantos_switch->RCSH) << 16);
                ((unsigned int *) &(tantos_counter_memory[phy_adr]))[offset] = value;
            }
            tantos_counter_memory[phy_adr].RxGoodByte =   ((unsigned long long) (((unsigned int *) &(tantos_counter_memory[phy_adr]))[23]) << 32)
                                                        + ((unsigned long long)  ((unsigned int *) &(tantos_counter_memory[phy_adr]))[22]);
            tantos_counter_memory[phy_adr].RxBadByte  =   ((unsigned long long) (((unsigned int *) &(tantos_counter_memory[phy_adr]))[25]) << 32)
                                                        + ((unsigned long long)  ((unsigned int *) &(tantos_counter_memory[phy_adr]))[24]);
            tantos_counter_memory[phy_adr].TxGoodByte =   ((unsigned long long) (((unsigned int *) &(tantos_counter_memory[phy_adr]))[27]) << 32)
                                                        + ((unsigned long long)  ((unsigned int *) &(tantos_counter_memory[phy_adr]))[26]);
            up(&phy->semaphore_switch);
            return 0;
        case TANTOS_COUNTER_RENEW_PORT_COUNTERS:
        case TANTOS_COUNTER_RENEW_ALL_COUNTERS:
            printk("[%s] Method %u not yet implemented\n", __FUNCTION__, method);
            return 0;
            break;
        default:
            printk("[%s] Illegal method %u\n", __FUNCTION__, method);
            break;
    }
    return value;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_prepare_reboot(phy_number_t phy_number) {
    unsigned int i;

    adm_vlan_fbox_reset(phy_number);
    adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) & 0xffcf);
    cpmac_global.instance[cpmac_global.phy[phy_number].instance].mdio.switch_config.enable_vlan = 0; /* TODO Cleaner solution? */
    cpmac_global.power.roundrobin = 0;
    for(i = 0; i < 5; i++) {
        cpmac_global.power.setup.mode[i] = ADM_PHY_POWER_ON;
    }
    cpphy_mgmt_power();
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
#if defined(CONFIG_MIPS_OHIO)
static irqreturn_t adm_interrupt(int irq, void *p_param, struct pt_regs *regs) {
    cpphy_mdio_t *mdio = (cpphy_mdio_t *) p_param;
    unsigned short status = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_IS);

    DEB_TRC("adm_interrupt: %#x\n", status);
    /* Reset time stamp to ensure that the just changed value is requested */
    serial_register_timestamp[(REG_ADM_LC_STATUS0 - 0xa0) >> 1] = 0;

    return IRQ_HANDLED;
}
#endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void switch_dump_adm6996(phy_number_t phy_number) {
    unsigned short i;

    DEB_SUPPORT("Registerdump ADM6996: All values are hexadecimal!\n");
    PRINT_REGISTER(0x000);
    DEB_SUPPORT("Port control:\n");
    PRINT_REGISTER(0x001);
    PRINT_REGISTER(0x003);
    PRINT_REGISTER(0x005);
    PRINT_REGISTER(0x007);
    PRINT_REGISTER(0x008);
    PRINT_REGISTER(0x009);
    DEB_SUPPORT("\n");
    for(i = 0x00a; i <= 0x027; i++) PRINT_REGISTER(i);
    DEB_SUPPORT("Additional VID info\n");
    for(i = 0x028; i <= 0x02c; i++) PRINT_REGISTER(i);
    DEB_SUPPORT("\n");
    for(i = 0x02d; i <= 0x03f; i++) PRINT_REGISTER(i);
    DEB_SUPPORT("VLAN Filters:\n");
    for(i = 0x040; i <= 0x05f; i+=2) {
        unsigned short vfl = ADM_GET_EEPROM_REG(phy_number, (i));
        unsigned short vfh = ADM_GET_EEPROM_REG(phy_number, (i + 1));
        DEB_SUPPORT("  Filter %u: VFL = %#4x    VFH = %#4x\n", (i - 0x40) / 2, vfl, vfh);
    }
    DEB_SUPPORT("\n");
    for(i = 0x060; i <= 0x09c; i++) PRINT_REGISTER(i);
    for(i = 0x0a0; i <= 0x0ad; i++) PRINT_REGISTER(i);
    for(i = 0x0b0; i <= 0x0b1; i++) PRINT_REGISTER(i);
    for(i = 0x0b4; i <= 0x0bb; i++) PRINT_REGISTER(i);
    for(i = 0x0be; i <= 0x0bf; i++) PRINT_REGISTER(i);
    for(i = 0x0c2; i <= 0x0c3; i++) PRINT_REGISTER(i);
    for(i = 0x0c6; i <= 0x0cd; i++) PRINT_REGISTER(i);
    for(i = 0x0d0; i <= 0x0d1; i++) PRINT_REGISTER(i);
    for(i = 0x0d4; i <= 0x0d5; i++) PRINT_REGISTER(i);
    for(i = 0x0d8; i <= 0x0df; i++) PRINT_REGISTER(i);
    for(i = 0x0e2; i <= 0x0e3; i++) PRINT_REGISTER(i);
    for(i = 0x0e6; i <= 0x0e7; i++) PRINT_REGISTER(i);
    for(i = 0x0ea; i <= 0x0f1; i++) PRINT_REGISTER(i);
    for(i = 0x0f4; i <= 0x0f5; i++) PRINT_REGISTER(i);
    for(i = 0x0f8; i <= 0x0f9; i++) PRINT_REGISTER(i);
    for(i = 0x0fc; i <= 0x103; i++) PRINT_REGISTER(i);
    for(i = 0x106; i <= 0x107; i++) PRINT_REGISTER(i);
    for(i = 0x10a; i <= 0x10b; i++) PRINT_REGISTER(i);
    for(i = 0x10e; i <= 0x119; i++) PRINT_REGISTER(i);
    for(i = 0x130; i <= 0x143; i++) PRINT_REGISTER(i);
    for(i = 0x200; i <= 0x208; i++) PRINT_REGISTER(i);
    for(i = 0x220; i <= 0x228; i++) PRINT_REGISTER(i);
    for(i = 0x240; i <= 0x248; i++) PRINT_REGISTER(i);
    for(i = 0x260; i <= 0x268; i++) PRINT_REGISTER(i);
    for(i = 0x280; i <= 0x288; i++) PRINT_REGISTER(i);

#if 0
    down_interruptible(&phy->semaphore_switch);
    for(i = 0; i < 4; i++) { /* Search through all four possible FIDs */
        unsigned short ATS5;

        DEB_SUPPORT("MAC table entries for FID = %u\n", i);
        do { ; } while(ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS5) & ADM_ATS5_BUSY_MASK);

        DEB_SUPPORT("Initialize search\n"); /* FIXME */
        /* Initialize the MAC table access engine */
        adm_write(phy_number, REG_ADM_LC_ATC5, TANTOS_MACTABLE_INITIAL_FIRST << ADM_ATC5_AC_CMD_SHIFT);
        do { ; } while(ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS5) & ADM_ATS5_BUSY_MASK);

        do {
            DEB_SUPPORT("Search initialize start\n"); /* FIXME */
            /* Enter search criteria and start the search, then wait until it finished */
            adm_write(phy_number, REG_ADM_LC_ATC3, i << ADM_ATC3_PMAP_SHIFT);
            adm_write(phy_number, REG_ADM_LC_ATC5, TANTOS_MACTABLE_SEARCH_FID << ADM_ATC5_AC_CMD_SHIFT);
            DEB_SUPPORT("Search start\n"); /* FIXME */
            do { 
                ATS5 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS5);
            } while(   (ATS5 & ADM_ATS5_BUSY_MASK)
                    || (((ATS5 & ADM_ATS5_RSLT_MASK) >> ADM_ATS5_RSLT_SHIFT) == TANTOS_MACTABLE_RESULT_TEMPORARY_STATE));

            DEB_SUPPORT("Result (ATS5 = %#x)('ATS6' = %#x)\n", ATS5, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS5 + 1)); /* FIXME */
            if(((ATS5 & ADM_ATS5_RSLT_MASK) >> ADM_ATS5_RSLT_SHIFT) == TANTOS_MACTABLE_RESULT_OK) {
                unsigned short ATS0, ATS1, ATS2, ATS3, ATS4;
                ATS4 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS4);
                if(!(ATS4 & ADM_ATS4_OCP_MASK)) { /* Unoccupied entries are not interesting */
                    continue;
                }
                ATS0 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS4);
                ATS1 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS4);
                ATS2 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS4);
                ATS3 = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ATS4);
                if(ATS4 & ADM_ATS4_INFOTS_MASK) {
                    DEB_SUPPORT("  static : FID %#x, ports %#2x, %04x%04x%04x, no details yet\n",
                            (ATS3 & ADM_ATS3_FIDS_MASK) >> ADM_ATS3_FIDS_SHIFT,
                            (ATS3 & ADM_ATS3_PMAPS_MASK) >> ADM_ATS3_PMAPS_SHIFT,
                            ATS2, ATS1, ATS0);
                } else {
                    DEB_SUPPORT("  dynamic: FID %#x, ports %#2x, %04x%04x%04x, age %u\n",
                            (ATS3 & ADM_ATS3_FIDS_MASK) >> ADM_ATS3_FIDS_SHIFT,
                            (ATS3 & ADM_ATS3_PMAPS_MASK) >> ADM_ATS3_PMAPS_SHIFT,
                            ATS2, ATS1, ATS0,
                            (ATS4 & ADM_ATS4_INFOTS_MASK) >> ADM_ATS4_INFOTS_SHIFT);
                }
            }
        } while(((ATS5 & ADM_ATS5_RSLT_MASK) >> ADM_ATS5_RSLT_SHIFT) == TANTOS_MACTABLE_RESULT_OK);
    }
    up(&phy->semaphore_switch);
#endif /*--- #if 0 ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void switch_dump_tantos(phy_number_t phy_number) {
    unsigned char phy_adr;
    cpmac_phy_t *phy = &cpmac_global.phy[0]; /* FIXME */

    if(cpmac_global.switch_dump_value == 1) { /* Register dump */
        unsigned short reg;
        DEB_SUPPORT("Registerdump Tantos: All values are hexadecimal!\n");
        for(reg = 0x00; reg < 0x20; reg++) {
            DEB_SUPPORT("Reg %3x = %4x   %3x = %4x   %3x = %4x   %3x = %4x   %3x = %4x   %3x = %4x   %3x = %4x\n",
                    0x00 + reg, ADM_GET_EEPROM_REG(phy_number, 0x00 + reg),
                    0x20 + reg, ADM_GET_EEPROM_REG(phy_number, 0x20 + reg),
                    0x40 + reg, ADM_GET_EEPROM_REG(phy_number, 0x40 + reg),
                    0x60 + reg, ADM_GET_EEPROM_REG(phy_number, 0x60 + reg),
                    0x80 + reg, ADM_GET_EEPROM_REG(phy_number, 0x80 + reg),
                    0xa0 + reg, ADM_GET_EEPROM_REG(phy_number, 0xa0 + reg),
                    0xc0 + reg, ADM_GET_EEPROM_REG(phy_number, 0xc0 + reg));
        }
        for(reg = 0xe0; reg <= 0x122; reg++) PRINT_REGISTER(reg);
        DEB_SUPPORT("Additional register dump:\n");
        for(phy_adr = 0; phy_adr < 7; phy_adr++) {
            DEB_SUPPORT("  For PHY %u\n", phy_adr);
            for(reg = 0x00; reg < 0x18; reg++) {
                DEB_SUPPORT("    Reg %3x = %4x\n", reg, tantos_phy_access(phy_number, TANTOS_MIIAC_READ, ((unsigned short *) tantos_phys) + reg, (phy_adr), 0));
            }
            tantos_counter_access(phy_number, TANTOS_COUNTER_READ_ALL, phy_adr, 0);
            for(reg = 0x00; reg <= 0x27; reg++) {
                DEB_SUPPORT("    Counter %3x = %4x\n", reg, ((unsigned int *) &(tantos_counter_memory[phy_adr]))[reg]);
            }
        }
    } else if(cpmac_global.switch_dump_value == 2) { /* MAC Hash table */
        unsigned char FID;
        if(down_interruptible(&phy->semaphore_switch) != 0) {
            DEB_WARN("[%s] Semaphore interrupted!\n", __FUNCTION__);
            return;
        }
        for(FID = 0; FID < 4; FID++) { /* Search through all four possible FIDs */
            DEB_SUPPORT("MAC table entries for FID = %u\n", FID);
            do { ADM_TANTOS_GET(phy_number, tantos_switch->ATS5); } while(tantos_switch->ATS5.BUSY);

            tantos_switch->ATC5.AC_CMD = TANTOS_MACTABLE_INITIAL_FIRST;
            ADM_TANTOS_SYNC(phy_number, tantos_switch->ATC5);
            do { ADM_TANTOS_GET(phy_number, tantos_switch->ATS5); } while(tantos_switch->ATS5.BUSY);

            do {
                tantos_switch->ATC3.FID = FID;
                tantos_switch->ATC5.AC_CMD = TANTOS_MACTABLE_SEARCH_FID;
                ADM_TANTOS_SYNC(phy_number, tantos_switch->ATC3);
                ADM_TANTOS_SYNC(phy_number, tantos_switch->ATC5);
                do { ADM_TANTOS_GET(phy_number, tantos_switch->ATS5); } while(   tantos_switch->ATS5.BUSY
                        || (tantos_switch->ATS5.RSLT == TANTOS_MACTABLE_RESULT_TEMPORARY_STATE));
                if(tantos_switch->ATS5.RSLT == TANTOS_MACTABLE_RESULT_OK) {
                    ADM_TANTOS_GET(phy_number, tantos_switch->ATS4);
                    if(!tantos_switch->ATS4.OCP) { /* Unoccupied entries are not interesting */
                        continue;
                    }
                    ADM_TANTOS_GET(phy_number, tantos_switch->ATS0);
                    ADM_TANTOS_GET(phy_number, tantos_switch->ATS1);
                    ADM_TANTOS_GET(phy_number, tantos_switch->ATS2);
                    ADM_TANTOS_GET(phy_number, tantos_switch->ATS3);
                    if(tantos_switch->ATS4.INFOTS) {
                        DEB_SUPPORT("  static : FID %#x, ports %#2x, %04x%04x%04x, no details yet\n",
                                tantos_switch->ATS3.FIDS,
                                tantos_switch->ATS3.PMAPS,
                                tantos_switch->ATS2.ADDR47_32,
                                tantos_switch->ATS1.ADDR31_16,
                                tantos_switch->ATS0.ADDR15_0);
                    } else {
                        DEB_SUPPORT("  dynamic: FID %#x, ports %#2x, %04x%04x%04x, age %u\n",
                                tantos_switch->ATS3.FIDS,
                                tantos_switch->ATS3.PMAPS,
                                tantos_switch->ATS2.ADDR47_32,
                                tantos_switch->ATS1.ADDR31_16,
                                tantos_switch->ATS0.ADDR15_0,
                                tantos_switch->ATS4.ITATS);
                    }
                }
            } while(tantos_switch->ATS5.RSLT == TANTOS_MACTABLE_RESULT_OK);
        }
        up(&phy->semaphore_switch);
    } else if(cpmac_global.switch_dump_value == 3) { /* Counter dump */
        /* TODO */
    } else { /* Unknown, probably everything */
        unsigned char i;
        for(i = 1; i < 4; i++) {
            cpmac_global.switch_dump_value = i;
            switch_dump_tantos(phy_number);
        }
    }
}
#endif /*--- #if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_AR9)
void switch_dump_tantos_ar9(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    unsigned int i;

    DEB_SUPPORT("Registerdump AR9 Tantos\n");
    for(i = 0; i <= 0x1b4; i += 4) {
        DEB_SUPPORT("    Register %#x = %#08x\n", 
                    i,
                    IFX_REG_R32((volatile unsigned int *) (IFX_AR9_ETH_REG_BASE + i)));
    }
}
#endif /*--- #if defined(CONFIG_AR9) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long switch_dump(void) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
#   if defined(CONFIG_MIPS_OHIO)
    unsigned int i;

    DEB_SUPPORT("Registerdump CPMAC SANGAM/OHIO\n");
    for(i = 0; i <= 0x28c; i += 4) {
        DEB_SUPPORT("CPMAC Register 0x%x = 0x%x\n", i, *((volatile unsigned int *) (mdio->cpmac_priv->owner->base_addr + i)));
    }
#   elif defined(CONFIG_MIPS_UR8) /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
    DEB_SUPPORT("Registerdump CPMAC UR8\n");
    DEB_SUPPORT("    ID_VER             = %#x\n", mdio->cpmac_priv->CPGMAC_F->ID_VER);
    DEB_SUPPORT("    MAC_IN_VECTOR      = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_IN_VECTOR);
    DEB_SUPPORT("    MAC_EOI_VECTOR     = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_EOI_VECTOR);
    DEB_SUPPORT("    MAC_INT_STATRAW    = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_INT_STATRAW);
    DEB_SUPPORT("    MAC_INT_STATMASKED = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_INT_STATMASKED);
    DEB_SUPPORT("    MAC_INT_MASKSET    = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_INT_MASKSET);
    DEB_SUPPORT("    MAC_INT_MASKCLEAR  = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_INT_MASKCLEAR);
    DEB_SUPPORT("    RX_MBP_ENABLE      = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_MBP_ENABLE.Reg);
    DEB_SUPPORT("    RX_UNICAST_SET     = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_UNICAST_SET.Reg);
    DEB_SUPPORT("    RX_UNICAST_CLEAR   = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_UNICAST_CLEAR.Reg);
    DEB_SUPPORT("    RX_MAX_LEN         = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_MAX_LEN.Reg);
    DEB_SUPPORT("    MAC_CONTROL        = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_CONTROL.Reg);
    DEB_SUPPORT("    MAC_STATUS         = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_STATUS.Reg);
    DEB_SUPPORT("    FIFO_CONTROL       = %#x\n", mdio->cpmac_priv->CPGMAC_F->FIFO_CONTROL);
    DEB_SUPPORT("    SOFT_RESET         = %#x\n", mdio->cpmac_priv->CPGMAC_F->SOFT_RESET);
    DEB_SUPPORT("    MAC_SRC_ADDR_LOW   = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_SRC_ADDR_LOW.Reg);
    DEB_SUPPORT("    MAC_SRC_ADDR_HIGH  = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_SRC_ADDR_HIGH.Reg);
    DEB_SUPPORT("    MAC_HASH1          = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_HASH1);
    DEB_SUPPORT("    MAC_HASH2          = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_HASH2);
    DEB_SUPPORT("    BOFF_TEST          = %#x\n", mdio->cpmac_priv->CPGMAC_F->BOFF_TEST.Reg);
    DEB_SUPPORT("    TPACE_TEST         = %#x\n", mdio->cpmac_priv->CPGMAC_F->TPACE_TEST);
    DEB_SUPPORT("    RX_PAUSE           = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_PAUSE);
    DEB_SUPPORT("    TX_PAUSE           = %#x\n", mdio->cpmac_priv->CPGMAC_F->TX_PAUSE);
    DEB_SUPPORT("    PORT_VLAN          = %#x\n", mdio->cpmac_priv->CPGMAC_F->PORT_VLAN);
    DEB_SUPPORT("    RX_FLOW_THRESH     = %#x\n", mdio->cpmac_priv->CPGMAC_F->RX_FLOW_THRESH);
    DEB_SUPPORT("    MAC_ADDR_LOW       = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_ADDR_LOW.Reg);
    DEB_SUPPORT("    MAC_ADDR_HIGH      = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_ADDR_HIGH.Reg);
    DEB_SUPPORT("    MAC_INDEX          = %#x\n", mdio->cpmac_priv->CPGMAC_F->MAC_INDEX);
    DEB_SUPPORT("    STATISTICS:\n");
    DEB_SUPPORT("        RxGoodFrames          = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxGoodFrames);
    DEB_SUPPORT("        RxBroadcastFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxBroadcastFrames);
    DEB_SUPPORT("        RxMulticastFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxMulticastFrames);
    DEB_SUPPORT("        RxPauseFrames         = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxPauseFrames);
    DEB_SUPPORT("        RxCRCErrors           = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxCRCErrors);
    DEB_SUPPORT("        RxAlignCodeErrors     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxAlignCodeErrors);
    DEB_SUPPORT("        RxOversizedFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxOversizedFrames);
    DEB_SUPPORT("        RxJabberFrames        = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxJabberFrames);
    DEB_SUPPORT("        RxUndersizedFrames    = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxUndersizedFrames);
    DEB_SUPPORT("        RxFragments           = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxFragments);
    DEB_SUPPORT("        RxFilteredFrames      = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxFilteredFrames);
    DEB_SUPPORT("        RxQOSFilteredFrames   = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxQOSFilteredFrames);
    DEB_SUPPORT("        RxOctets              = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxOctets);
    DEB_SUPPORT("        TxGoodFrames          = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxGoodFrames);
    DEB_SUPPORT("        TxBroadcastFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxBroadcastFrames);
    DEB_SUPPORT("        TxMulticastFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxMulticastFrames);
    DEB_SUPPORT("        TxPauseFrames         = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxPauseFrames);
    DEB_SUPPORT("        TxDeferredFrames      = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxDeferredFrames);
    DEB_SUPPORT("        TxCollisionFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxCollisionFrames);
    DEB_SUPPORT("        TxSingleCollFrames    = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxSingleCollFrames);
    DEB_SUPPORT("        TxMultiCollFrames     = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxMultiCollFrames);
    DEB_SUPPORT("        TxExcessiveCollisions = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxExcessiveCollisions);
    DEB_SUPPORT("        TxLateCollisions      = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxLateCollisions);
    DEB_SUPPORT("        TxUnderrun            = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxUnderrun);
    DEB_SUPPORT("        TxCarrierSenseErrors  = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxCarrierSenseErrors);
    DEB_SUPPORT("        TxOctets              = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.TxOctets);
    DEB_SUPPORT("        Tx64octetFrames       = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx64octetFrames);
    DEB_SUPPORT("        Tx65t127octetFrames   = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx65t127octetFrames);
    DEB_SUPPORT("        Tx128t255octetFrames  = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx128t255octetFrames);
    DEB_SUPPORT("        Tx256t511octetFrames  = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx256t511octetFrames);
    DEB_SUPPORT("        Tx512t1023octetFrames = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx512t1023octetFrames);
    DEB_SUPPORT("        Tx1024tUoctetFrames   = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.Tx1024tUoctetFrames);
    DEB_SUPPORT("        NetOctets             = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.NetOctets);
    DEB_SUPPORT("        RxSofOverruns         = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxSofOverruns);
    DEB_SUPPORT("        RxMofOverruns         = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxMofOverruns);
    DEB_SUPPORT("        RxDmaOverruns         = %u\n", mdio->cpmac_priv->CPGMAC_F->STATISTIC.RxDmaOverruns);

    DEB_SUPPORT("NWSS registers\n");
    DEB_SUPPORT("    MAC0 Tx Channel tx_A = %#x, tx_B = %#x\n", 
                mdio->cpmac_priv->UR8_NWSS->Channel_Cfg[UR8_TX_MAC0].tx_A.Register,
                mdio->cpmac_priv->UR8_NWSS->Channel_Cfg[UR8_TX_MAC0].tx_B.Register);
    DEB_SUPPORT("    MAC0 Rx Channel rx_A = %#x, rx_B = %#x\n", 
                mdio->cpmac_priv->UR8_NWSS->Channel_Cfg[UR8_TX_MAC0].rx_A.Register,
                mdio->cpmac_priv->UR8_NWSS->Channel_Cfg[UR8_TX_MAC0].rx_B.Register);
    DEB_SUPPORT("    Queue tx_int_enable       = %#x\n", mdio->cpmac_priv->UR8_QUEUE->tx_int_enable_set.Register);
    DEB_SUPPORT("    Queue tx_int_end          = %#x\n", mdio->cpmac_priv->UR8_QUEUE->tx_int_end.Register);
    DEB_SUPPORT("    Queue rx_int_enable       = %#x\n", mdio->cpmac_priv->UR8_QUEUE->rx_int_enable_set.Register);
    DEB_SUPPORT("    Queue rx_int_end          = %#x\n", mdio->cpmac_priv->UR8_QUEUE->rx_int_end.Register);
    DEB_SUPPORT("    Queue rx starvation count = %#x\n", mdio->cpmac_priv->UR8_QUEUE->queue_starvation_count.Register);
#   elif defined(CONFIG_ARCH_PUMA5) /*--- #elif defined(CONFIG_MIPS_UR8) ---*/
        /*--- printk("Registerdump CPMAC Puma\n"); ---*/
        /*--- printk("IdVer                  = %#x\n", hDDA->hDDC->regs->IdVer); ---*/
        /*--- printk("Mac_In_Vector          = %#x\n", hDDA->hDDC->regs->Mac_In_Vector); ---*/
        /*--- printk("Mac_EOI_Vector         = %#x\n", hDDA->hDDC->regs->Mac_EOI_Vector); ---*/
        /*--- printk("Mac_IntStat_Raw        = %#x\n", hDDA->hDDC->regs->Mac_IntStat_Raw); ---*/
        /*--- printk("Mac_IntStat_Masked     = %#x\n", hDDA->hDDC->regs->Mac_IntStat_Masked); ---*/
        /*--- printk("Mac_IntMask_Set        = %#x\n", hDDA->hDDC->regs->Mac_IntMask_Set); ---*/
        /*--- printk("Mac_IntMask_Clear      = %#x\n", hDDA->hDDC->regs->Mac_IntMask_Clear); ---*/
        /*--- printk("Rx_MBP_Enable          = %#x\n", hDDA->hDDC->regs->Rx_MBP_Enable); ---*/
        /*--- printk("Rx_Unicast_Set         = %#x\n", hDDA->hDDC->regs->Rx_Unicast_Set); ---*/
        /*--- printk("Rx_Unicast_Clear       = %#x\n", hDDA->hDDC->regs->Rx_Unicast_Clear); ---*/
        /*--- printk("Rx_Maxlen              = %#x\n", hDDA->hDDC->regs->Rx_Maxlen); ---*/
        /*--- printk("MacControl             = %#x\n", hDDA->hDDC->regs->MacControl); ---*/
        /*--- printk("MacStatus              = %#x\n", hDDA->hDDC->regs->MacStatus); ---*/
        /*--- printk("EMControl              = %#x\n", hDDA->hDDC->regs->EMControl); ---*/
        /*--- printk("FifoControl            = %#x\n", hDDA->hDDC->regs->FifoControl); ---*/
        /*--- printk("Mac_Cfig               = %#x\n", hDDA->hDDC->regs->Mac_Cfig); ---*/
        /*--- printk("Soft_Reset             = %#x\n", hDDA->hDDC->regs->Soft_Reset); ---*/
        /*--- printk("MacSrcAddr_Lo          = %#x\n", hDDA->hDDC->regs->MacSrcAddr_Lo); ---*/
        /*--- printk("MacSrcAddr_Hi          = %#x\n", hDDA->hDDC->regs->MacSrcAddr_Hi); ---*/
        /*--- printk("MacHash1               = %#x\n", hDDA->hDDC->regs->MacHash1); ---*/
        /*--- printk("MacHash2               = %#x\n", hDDA->hDDC->regs->MacHash2); ---*/
        /*--- printk("BoffTest               = %#x\n", hDDA->hDDC->regs->BoffTest); ---*/
        /*--- printk("Tpace_Test             = %#x\n", hDDA->hDDC->regs->Tpace_Test); ---*/
        /*--- printk("Rx_Pause               = %#x\n", hDDA->hDDC->regs->Rx_Pause); ---*/
        /*--- printk("Tx_Pause               = %#x\n", hDDA->hDDC->regs->Tx_Pause); ---*/
        /*--- printk("Port_VLAN              = %#x\n", hDDA->hDDC->regs->Port_VLAN); ---*/
        /*--- printk("Rx_Flowthresh          = %#x\n", hDDA->hDDC->regs->Rx_Flowthresh); ---*/
        /*--- printk("RxGoodFrames           = %#x\n", hDDA->hDDC->regs->RxGoodFrames); ---*/
        /*--- printk("RxBroadcastFrames      = %#x\n", hDDA->hDDC->regs->RxBroadcastFrames); ---*/
        /*--- printk("RxMulticastFrames      = %#x\n", hDDA->hDDC->regs->RxMulticastFrames); ---*/
        /*--- printk("RxPauseFrames          = %#x\n", hDDA->hDDC->regs->RxPauseFrames); ---*/
        /*--- printk("RxCRCErrors            = %#x\n", hDDA->hDDC->regs->RxCRCErrors); ---*/
        /*--- printk("RxAlignCodeErrors      = %#x\n", hDDA->hDDC->regs->RxAlignCodeErrors); ---*/
        /*--- printk("RxOversizedFrames      = %#x\n", hDDA->hDDC->regs->RxOversizedFrames); ---*/
        /*--- printk("RxJabberFrames         = %#x\n", hDDA->hDDC->regs->RxJabberFrames); ---*/
        /*--- printk("RxUndersizedFrames     = %#x\n", hDDA->hDDC->regs->RxUndersizedFrames); ---*/
        /*--- printk("RxFragments            = %#x\n", hDDA->hDDC->regs->RxFragments); ---*/
        /*--- printk("RxFilteredFrames       = %#x\n", hDDA->hDDC->regs->RxFilteredFrames); ---*/
        /*--- printk("RxOctets               = %#x\n", hDDA->hDDC->regs->RxOctets); ---*/
        /*--- printk("TxGoodFrames           = %#x\n", hDDA->hDDC->regs->TxGoodFrames); ---*/
        /*--- printk("TxBroadcastFrames      = %#x\n", hDDA->hDDC->regs->TxBroadcastFrames); ---*/
        /*--- printk("TxMulticastFrames      = %#x\n", hDDA->hDDC->regs->TxMulticastFrames); ---*/
        /*--- printk("TxPauseFrames          = %#x\n", hDDA->hDDC->regs->TxPauseFrames); ---*/
        /*--- printk("TxDeferredFrames       = %#x\n", hDDA->hDDC->regs->TxDeferredFrames); ---*/
        /*--- printk("TxCollisionFrames      = %#x\n", hDDA->hDDC->regs->TxCollisionFrames); ---*/
        /*--- printk("TxSingleCollFrames     = %#x\n", hDDA->hDDC->regs->TxSingleCollFrames); ---*/
        /*--- printk("TxMultCollFrames       = %#x\n", hDDA->hDDC->regs->TxMultCollFrames); ---*/
        /*--- printk("TxExcessiveCollisions  = %#x\n", hDDA->hDDC->regs->TxExcessiveCollisions); ---*/
        /*--- printk("TxLateCollisions       = %#x\n", hDDA->hDDC->regs->TxLateCollisions); ---*/
        /*--- printk("TxUnderrun             = %#x\n", hDDA->hDDC->regs->TxUnderrun); ---*/
        /*--- printk("TxCarrierSenseErrors   = %#x\n", hDDA->hDDC->regs->TxCarrierSenseErrors); ---*/
        /*--- printk("TxOctets               = %#x\n", hDDA->hDDC->regs->TxOctets); ---*/
        /*--- printk("Reg64octetFrames       = %#x\n", hDDA->hDDC->regs->Reg64octetFrames); ---*/
        /*--- printk("Reg65t127octetFrames   = %#x\n", hDDA->hDDC->regs->Reg65t127octetFrames); ---*/
        /*--- printk("Reg128t255octetFrames  = %#x\n", hDDA->hDDC->regs->Reg128t255octetFrames); ---*/
        /*--- printk("Reg256t511octetFrames  = %#x\n", hDDA->hDDC->regs->Reg256t511octetFrames); ---*/
        /*--- printk("Reg512t1023octetFrames = %#x\n", hDDA->hDDC->regs->Reg512t1023octetFrames); ---*/
        /*--- printk("Reg1024tUPoctetFrames  = %#x\n", hDDA->hDDC->regs->Reg1024tUPoctetFrames); ---*/
        /*--- printk("NetOctets              = %#x\n", hDDA->hDDC->regs->NetOctets); ---*/
        /*--- printk("RxSofOverruns          = %#x\n", hDDA->hDDC->regs->RxSofOverruns); ---*/
        /*--- printk("RxMofOverruns          = %#x\n", hDDA->hDDC->regs->RxMofOverruns); ---*/
        /*--- printk("RxDmaOverruns          = %#x\n", hDDA->hDDC->regs->RxDmaOverruns); ---*/
        /*--- printk("MacAddr_Lo             = %#x\n", hDDA->hDDC->regs->MacAddr_Lo); ---*/
        /*--- printk("MacAddr_Hi             = %#x\n", hDDA->hDDC->regs->MacAddr_Hi); ---*/
        /*--- printk("QueueInfo              = %#x\n", hDDA->hDDC->regs->QueueInfo); ---*/
        /*--- printk("MacIndex               = %#x\n", hDDA->hDDC->regs->MacIndex); ---*/
#   endif /*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/
    DEB_SUPPORT("\n");

    if(cpmac_global.power.global == CPPHY_POWER_GLOBAL_NONE) {
        cpphy_switch_status(mdio);

        if(mdio->f->switch_dump != NULL) {
            mdio->f->switch_dump(mdio);
        } else {
            DEB_SUPPORT("Switch dump requested, but no known switch is connected.\n");
        }
        if(mdio->f->print_mac_table != NULL) {
            mdio->f->print_mac_table(mdio);
        }
    } else {
        DEB_SUPPORT("Global power setting used. Doing no switch dump.\n");
    }
    cpmac_global.switch_dump_value = 0;
    cpphy_mgmt_work_del(CPMAC_WORK_SWITCH_DUMP);
    return 0;
}


/*------------------------------------------------------------------------------------------*\
 * hbl
 *   .habe ich aus dem ifdef verschoben, da diese Klammerung im Tag:
 *    '1.108.1.32.1.10-r1203-AR9-PHY11G_GBit_Link_Verbesserung/'
 *    noch nicht existierte
\*------------------------------------------------------------------------------------------*/
static unsigned short cpphy_tantos_get_vid_group(cpphy_mdio_t *mdio) __attribute__((unused));
static unsigned short cpphy_tantos_get_vid_group(cpphy_mdio_t *mdio) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid_group;

    for(vid_group = 0; vid_group < switch_config->max_vid_groups; vid_group++) {
        if(!switch_config->vidgroup[vid_group].used) {
            break;
        }
    }
    if(vid_group >= switch_config->max_vid_groups) {
        DEB_ERR("[%s] Error! No free VLAN groups! Using 0 anyway!\n", __FUNCTION__);
        vid_group = 0;
    }
    switch_config->vidgroup[vid_group].used = 1;
    return vid_group;
}

#if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void adm_generic_init(phy_number_t phy_number) {
    unsigned int i;
    cpmac_phy_t *phy = &cpmac_global.phy[phy_number];

    for(i = 0; i < NUMBER_OF_SERIAL_REGISTERS; i++) {
        serial_register[i] = 0;
    }
    init_MUTEX(&cpmac_global.phy[phy_number].semaphore_switch);
    cpmac_global.instance[0].mdio.state = CPPHY_MDIO_ST_LINKED; /* FIXME */
    if(phy->f->check_link)
        phy->f->check_link(phy_number);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_adm6996xc_init(phy_number_t phy_number) {
    DEB_INFOTRC("[%s]\n", __FUNCTION__);

#   if defined(CONFIG_MIPS_OHIO)
    adm_gpio_finit();
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/

    adm_generic_init(phy_number);

    /* TODO: Would we benefit? Or is this workqueue variant better anyway? */
#   if 0
#   if defined(CONFIG_MIPS_OHIO)
    /* Check, if we can use the interrupt */
    if(hwrev && !(strncmp("94", hwrev, 2)) && (strlen(hwrev) > 2)) {
        /* We need write access to configure the switch */
        if(mdio->Mode | CPPHY_SWITCH_MODE_WRITE) {
            if(request_irq(OHIOINT_EXT_1, adm_interrupt, SA_INTERRUPT | SA_SHIRQ, "ADM6996 Driver", mdio)) {
                DEB_ERR("adm_init, failed to register the irq %u\n", OHIOINT_EXT_1);
                return;
            }
            adm_write(phy_number, REG_ADM_LC_IE, ADM_IE_PStatIE);
            adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) | 0x0004);
            /* Make sure, that all values are zero by reading the register */
            ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_IS);
            mdio->cpmac_irq = 1;
        }
    }
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#   endif /*--- #if 0 ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_tantos_init(phy_number_t phy_number) {
    unsigned short i;
    cpphy_mdio_t *mdio = &cpmac_global.instance[cpmac_global.phy[phy_number].instance].mdio; /* FIXME */

    DEB_INFOTRC("[%s]\n", __FUNCTION__);

    /* "Normal" switch with 16 bit access and hardware mdio */
#   if defined(CONFIG_MIPS_OHIO)
    adm_gpio_finit();
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/

    adm_generic_init(phy_number);

    adm_write(phy_number, 0xa1, 0x4);
    adm_write(phy_number, 0xf5, 0x777);
    for(i = 0; i < 5; i++) {
        ADM_TANTOS_PHY_GET(phy_number, i, tantos_phys->PHY_CR);
        tantos_phy_memory[i].PHY_CR.DISPMG = 1;
        ADM_TANTOS_PHY_SYNC(phy_number, i, tantos_phys->PHY_CR);
    }
    ADM_TANTOS_GET(phy_number, tantos_switch->MIICR);
    *((unsigned short *)&tantos_switch->MIICR) = 0x777; /* MIIs: 100MBits/FD/FC */
    ADM_TANTOS_SYNC(phy_number, tantos_switch->MIICR);
    for(i = 5; i <= 6; i++) {
        if(!(mdio->switch_config.used_portset & (1 << i)))
            continue;
        ADM_TANTOS_GET(phy_number, tantos_ports->port[i].PBC);
        tantos_ports->port[i].PBC.FLP = 1; /* Force link up for MIIs */
        ADM_TANTOS_SYNC(phy_number, tantos_ports->port[i].PBC);
    }

}


#if 0
/*------------------------------------------------------------------------------------------*\
 * default VLAN setting
 * port 0~3 as untag port and PVID = 1
 * VLAN1: port 0~3 and port 5 (MII)
\*------------------------------------------------------------------------------------------*/
void adm_init(cpphy_mdio_t *mdio) {
    unsigned int i;
    char *hwrev, *cpu_nr;

    for(i = 0; i < NUMBER_OF_SERIAL_REGISTERS; i++) {
        serial_register[i] = 0;
        write_serial_register_timestamp(i, 0);
    }

    mdio->mode_pppoa = 0;

    hwrev = prom_getenv("HWRevision");
    if(hwrev && (   (!(strncmp( "94", hwrev, 2)) && (strlen(hwrev) < 4)) /* First 7170 revision */
                 || (!(strncmp( "95", hwrev, 2)) && (strlen(hwrev) < 4)) /* First 7140 revision */
                 || (!(strncmp("107", hwrev, 3)) && (strlen(hwrev) < 5)) /* First 7140 Annex A revision */
      )         ) {
        DEB_INFO("switch works in read only 32 bit mode\n");
        mdio->Mode &= ~CPPHY_SWITCH_MODE_WRITE;
#       if defined(CONFIG_MIPS_OHIO)
        adm_gpio_init();
#       endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
        if(mdio->f->check_link)
            mdio->f->check_link(mdio);
        return;
    }

    if(hwrev && (   !(strncmp("79", hwrev, 2)) /* 3070 with ADM6996L */
                 || !(strncmp("84", hwrev, 2)) /* 2070 with ADM6996L */
                )
      ) {
        DEB_INFO("switch works in read/write 32 bit mode\n");
#       if defined(CONFIG_MIPS_OHIO)
        adm_gpio_init();
#       endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
    } else {
        /* "Normal" switch with 16 bit access and hardware mdio */
#       if defined(CONFIG_MIPS_OHIO)
        adm_gpio_finit();
#       endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
        mdio->Mode |= CPPHY_SWITCH_MODE_16BIT;
        DEB_INFO("switch is in 16bit Mode\n");
    }

    /* Check the kind of switch */
    init_MUTEX(&phy->semaphore_switch);
    if(   (ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ID2) == 0x0007) 
       && (ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ID)  == 0x1022)) {
        DEB_INFOTRC("Identified ADM6996LC switch\n");
        mdio->cpmac_switch = AVM_CPMAC_SWITCH_ADM6996;
    } else if(   (ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ID2) == 0x0007) 
              && (ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_ID)  == 0x1023)) {
        DEB_INFOTRC("Identified ADM6996FC switch\n");
        mdio->cpmac_switch = AVM_CPMAC_SWITCH_ADM6996;
    } else if(   (   (ADM_TANTOS_GET(phy_number, tantos_switch->CI0) == 0x1)  /* Tantos 1.2 */
                  || (ADM_TANTOS_GET(phy_number, tantos_switch->CI0) == 0x2)) /* Tantos 1.3 */
              && (ADM_TANTOS_GET(phy_number, tantos_switch->CI1) == 0x2599)) {
        DEB_INFOTRC("Identified TANTOS switch family\n");
        mdio->cpmac_switch = AVM_CPMAC_SWITCH_TANTOS;
        adm_write(phy_number, 0xa1, 0x4);
        adm_write(phy_number, 0xf5, 0x777);
        for(i = 0; i < 5; i++) {
            ADM_TANTOS_PHY_GET(mdio, i, tantos_phys->PHY_CR);
            tantos_phy_memory[i].PHY_CR.DISPMG = 1;
            ADM_TANTOS_PHY_SYNC(mdio, i, tantos_phys->PHY_CR);
        }
        ADM_TANTOS_GET(phy_number, tantos_switch->MIICR);
        *((unsigned short *)&tantos_switch->MIICR) = 0x777; /* MIIs: 100MBits/FD/FC */
        ADM_TANTOS_SYNC(phy_number, tantos_switch->MIICR);
        for(i = 5; i <= 6; i++) {
            if((i == 6) && !(mdio->is_vinax))
                continue;
            ADM_TANTOS_GET(phy_number, tantos_ports->port[i].PBC);
            tantos_ports->port[i].PBC.FLP = 1; /* Force link up for MIIs */
            ADM_TANTOS_SYNC(phy_number, tantos_ports->port[i].PBC);
        }

#if 0
        /* FIXME Test mirror option */
        ADM_TANTOS_GET(phy_number, tantos_switch->CMH);
        DEB_TEST("[%s] before CMH = %#x\n", __FUNCTION__, *((unsigned int *) &tantos_switch->CMH));
        /*--- tantos_switch->CMH.CPN = 0x5; ---*/ /* CPU port is number 5     */
        tantos_switch->CMH.MSA = 0x1; /* Mirror short packets     */
        tantos_switch->CMH.MPA = 0x1; /* Mirror pause packets     */
        tantos_switch->CMH.SPN = 0x5; /* Mirror to the CPU port 5 */
        ADM_TANTOS_SYNC(phy_number, tantos_switch->CMH);
        DEB_TEST("[%s] after CMH = %#x\n", __FUNCTION__, *((unsigned int *) &tantos_switch->CMH));
        ADM_TANTOS_GET(phy_number, tantos_ports->port[6].PEC);
        tantos_ports->port[6].PEC.IPMO = 0x1; /* Enable receive mirroring */
        ADM_TANTOS_SYNC(phy_number, tantos_ports->port[6].PEC);
#endif /*--- #if 0 ---*/
    } else {
        DEB_INFOTRC("Could not identify switch. Assuming ADM6996 family\n");
        mdio->cpmac_switch = AVM_CPMAC_SWITCH_ADM6996;
        mdio->switch_ports = 6;
    }

    /* TODO: Would we benefit? Or is this workqueue variant better anyway? */
#   if 0
#   if defined(CONFIG_MIPS_OHIO)
    /* Check, if we can use the interrupt */
    if(hwrev && !(strncmp("94", hwrev, 2)) && (strlen(hwrev) > 2)) {
        /* We need write access to configure the switch */
        if(mdio->Mode | CPPHY_SWITCH_MODE_WRITE) {
            if(request_irq(OHIOINT_EXT_1, adm_interrupt, SA_INTERRUPT | SA_SHIRQ, "ADM6996 Driver", mdio)) {
                DEB_ERR("adm_init, failed to register the irq %u\n", OHIOINT_EXT_1);
                return;
            }
            adm_write(phy_number, REG_ADM_LC_IE, ADM_IE_PStatIE);
            adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) | 0x0004);
            /* Make sure, that all values are zero by reading the register */
            ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_IS);
            mdio->cpmac_irq = 1;
        }
    }
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#   endif /*--- #if 0 ---*/
    if(mdio->f->check_link)
        mdio->f->check_link(mdio);
}
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int adm_6996xc_check_link(phy_number_t phy_number) {
    unsigned int adm_status = 0;
    unsigned int linked = 0;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ))
        return 0xff;

    adm_status = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_STATUS0);
    linked |= ((adm_status & ADM_LC_STATUS0_PORT0_LINKUP) ? 1 : 0) << 0;
    linked |= ((adm_status & ADM_LC_STATUS0_PORT1_LINKUP) ? 1 : 0) << 1;
    cpmac_global.event_data.port[0].link       = ((adm_status & ADM_LC_STATUS0_PORT0_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[0].speed100   = ((adm_status & ADM_LC_STATUS0_PORT0_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[0].fullduplex = ((adm_status & ADM_LC_STATUS0_PORT0_DUPLEX) ? 1 : 0);
    cpmac_global.event_data.port[1].link       = ((adm_status & ADM_LC_STATUS0_PORT1_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[1].speed100   = ((adm_status & ADM_LC_STATUS0_PORT1_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[1].fullduplex = ((adm_status & ADM_LC_STATUS0_PORT1_DUPLEX) ? 1 : 0);
    adm_status = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_STATUS1);
    linked |= ((adm_status & ADM_LC_STATUS1_PORT2_LINKUP) ? 1 : 0) << 2;
    linked |= ((adm_status & ADM_LC_STATUS1_PORT3_LINKUP) ? 1 : 0) << 3;
    linked |= ((adm_status & ADM_LC_STATUS1_PORT4_LINKUP) ? 1 : 0) << 4;
    cpmac_global.event_data.port[2].link       = ((adm_status & ADM_LC_STATUS1_PORT2_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[2].speed100   = ((adm_status & ADM_LC_STATUS1_PORT2_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[2].fullduplex = ((adm_status & ADM_LC_STATUS1_PORT2_DUPLEX) ? 1 : 0);
    cpmac_global.event_data.port[3].link       = ((adm_status & ADM_LC_STATUS1_PORT3_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[3].speed100   = ((adm_status & ADM_LC_STATUS1_PORT3_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[3].fullduplex = ((adm_status & ADM_LC_STATUS1_PORT3_DUPLEX) ? 1 : 0);
    cpmac_global.event_data.port[4].link       = ((adm_status & ADM_LC_STATUS1_PORT4_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[4].speed100   = ((adm_status & ADM_LC_STATUS1_PORT4_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[4].fullduplex = ((adm_status & ADM_LC_STATUS1_PORT4_DUPLEX) ? 1 : 0);
    adm_status = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_STATUS2);
    linked |= ((adm_status & ADM_LC_STATUS2_PORT5_LINKUP) ? 1 : 0) << 5;
    cpmac_global.event_data.port[5].link       = ((adm_status & ADM_LC_STATUS2_PORT5_LINKUP) ? 1 : 0);
    cpmac_global.event_data.port[5].speed100   = ((adm_status & ADM_LC_STATUS2_PORT5_SPEED) ? 1 : 0);
    cpmac_global.event_data.port[5].fullduplex = ((adm_status & ADM_LC_STATUS2_PORT5_DUPLEX) ? 1 : 0);

    if(cpmac_global.linked != linked) {
        cpmac_global.linked = linked;
        cpmac_interface_event_update();
    }

    cpmac_global.linked = linked;

    return cpmac_global.linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int adm_tantos_check_link(phy_number_t phy_number) {
    unsigned int port;
    unsigned int linked = 0;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_READ))
        return 0xff;

    for(port = 0; port < TANTOS_MAX_PORTS ; port++) {
        ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PS);
        if(tantos_ports->port[port].PS.link) {
            linked |= 1 << port;
        }
        if(port < 5) {
            cpmac_global.event_data.port[port].link = tantos_ports->port[port].PS.link;
            cpmac_global.event_data.port[port].speed100 = tantos_ports->port[port].PS.speed;
            cpmac_global.event_data.port[port].fullduplex = tantos_ports->port[port].PS.duplex;
        }
    }
    /* All ports except the CPU port */
    linked &= 0x05f;

    if(cpmac_global.linked != linked) {
        cpmac_global.linked = linked;
        cpmac_interface_event_update();
    }

    cpmac_global.linked = linked;

    return cpmac_global.linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_switch_port_power_6996(phy_number_t phy_number,
                                unsigned char port, 
                                unsigned char power_on) {
    unsigned short value;

    assert(port < AVM_CPMAC_MAX_PORTS); /* To ease Klocwork checking */

    value =   ADM_PHY_CONTROL_DPLX
            | ADM_PHY_CONTROL_ANEN
            | ADM_PHY_CONTROL_SPEED_LSB
            | (power_on ? ADM_PHY_CONTROL_RST : ADM_PHY_CONTROL_PDN);
    adm_write(phy_number, REG_ADM_LC_PHY_CONTROL_PORT0 + (0x20 * port), value);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_switch_port_power_tantos(phy_number_t phy_number,
                                  unsigned char port, 
                                  unsigned char power_on) {
    unsigned short value;

    assert(port < AVM_CPMAC_MAX_PORTS); /* To ease Klocwork checking */

    value =   ADM_PHY_CONTROL_DPLX
            | ADM_PHY_CONTROL_ANEN
            | ADM_PHY_CONTROL_SPEED_LSB
            | (power_on ? ADM_PHY_CONTROL_RST : ADM_PHY_CONTROL_PDN);
    ADM_TANTOS_PHY_PUT(phy_number, port, tantos_phys->CR, value);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
static void adm_vlan_reset(cpphy_mdio_t *mdio) {
    unsigned int group, port;

    mdio->switch_config.enable_vlan = 0;
    for(group = 0; group < AVM_CPMAC_MAX_VLAN_GROUPS; group++) {
        mdio->switch_status.vlan[group].written = 0;
        mdio->switch_status.vlan[group].active = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VV = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VP = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VID = group + 16;
        mdio->switch_status.vlan[group].VFH.Bits.FID = 0;
        mdio->switch_status.vlan[group].VFH.Bits.TM = 0;
        mdio->switch_status.vlan[group].VFH.Bits.M = (mdio->cpmac_switch == AVM_CPMAC_SWITCH_TANTOS) ? 0x7F : 0x3F;
    }
    for(port = 0; port <= 5; port++) {
        mdio->switch_status.port[port].written = 0;
        mdio->switch_status.port[port].vid = port + 16;
        mdio->switch_status.port[port].keep_tag_outgoing = 0;
        mdio->cpmac_priv->map_port_out[port] = port + 16;
    }
};
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_switch_wan_keep_tagging_adm6996(phy_number_t phy_number, unsigned char port) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    unsigned short RegData;

    RegData = ADM_GET_EEPROM_REG(phy_number, adm_port_registers[port]);
    if(mdio->switch_status.port[port].keep_tag_outgoing)
        RegData |= ADM_SW_PORT_TAG;
    else
        RegData &= ~ADM_SW_PORT_TAG;
    adm_write(phy_number, adm_port_registers[port], RegData);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_switch_wan_keep_tagging_ar8x16(phy_number_t phy_number __attribute__ ((unused)), unsigned char port) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    unsigned int RegData;

    RegData = ar8216_mdio_read32((port + 1) * AR8216_PORT0_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET);
    RegData &= ~(3u << 8); /* Delete VLAN status */
    if(!mdio->switch_status.port[port].keep_tag_outgoing)
        RegData |= ATH_PORT_CTRL_EG_VLAN_MODE(1);
    ar8216_mdio_write32((port + 1) * AR8216_PORT0_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET, RegData);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long adm_set_wan_keep_tagging(cpphy_mdio_t *mdio) {
    struct avm_switch_struct *status = &(mdio->switch_status);
    unsigned char port;

    assert(mdio != NULL);
    port = mdio->switch_config.wanport;
    assert(port < 6); /* The ADM6996xC have a maximum of six ports */
    cpphy_mgmt_work_del(CPMAC_WORK_TOGGLE_VLAN);
    if(status->port[port].keep_tag_outgoing == mdio->wan_tagging_enable) {
        DEB_WARN("[%s] Already correct setting: %stagged\n", __FUNCTION__,
                 mdio->wan_tagging_enable ? "" : "un");
    } else {
        tasklet_disable(&mdio->cpmac_priv->tasklet);

        status->port[port].keep_tag_outgoing = mdio->wan_tagging_enable;
        assert(mdio->f->switch_wan_keep_tagging);
        mdio->f->switch_wan_keep_tagging(mdio, port);

        tasklet_enable(&mdio->cpmac_priv->tasklet);

        DEB_INFO("Configured wan keep_tagging to %d\n", mdio->wan_tagging_enable);
    }

#   if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
    cpphy_if_data_from_queues(mdio->cpmac_priv->cppi);
#   endif /*--- #if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned long adm_set_mode_pppoa_work(void) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    phy_number_t phy_number = 0; /* FIXME */
    t_cpphy_switch_config *config = &(mdio->switch_config);
    unsigned char wanport = mdio->switch_predefined_configs[config->user_given_config.cpmac_mode].wanport;

    cpphy_mgmt_work_del(CPMAC_WORK_TOGGLE_PPPOA);
    tasklet_disable(&mdio->cpmac_priv->tasklet);

    DEB_INFOTRC("[%s] %sabling PPPoA\n", __FUNCTION__, mdio->mode_pppoa ? "En" : "Dis");
    
    /* Asserts, to make Klocwork happy */
    assert(config->cpu_port < AVM_CPMAC_MAX_PORTS);
    assert(wanport < AVM_CPMAC_MAX_PORTS);
    /* Change MAC learning off for PPPoA, on otherwise */
    ADM_TANTOS_GET(phy_number, tantos_ports->port[config->cpu_port].PEC);
    tantos_ports->port[config->cpu_port].PEC.LD = mdio->mode_pppoa;
    ADM_TANTOS_SYNC(phy_number, tantos_ports->port[config->cpu_port].PEC);
    ADM_TANTOS_GET(phy_number, tantos_ports->port[wanport].PEC);
    tantos_ports->port[wanport].PEC.LD = mdio->mode_pppoa;
    ADM_TANTOS_SYNC(phy_number, tantos_ports->port[wanport].PEC);

    /* Switch flow control off for PPPoA, on otherwise */
    ADM_TANTOS_GET(phy_number, tantos_ports->port[wanport].PS);
    tantos_ports->port[wanport].PS.flowcontrol = mdio->mode_pppoa ? 0 : 1;
    ADM_TANTOS_SYNC(phy_number, tantos_ports->port[wanport].PS);

    tasklet_enable(&mdio->cpmac_priv->tasklet);

    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_set_mode_pppoa(cpphy_mdio_t *mdio, unsigned int enable_pppoa) {
    if(mdio->switch_predefined_configs[mdio->switch_config.user_given_config.cpmac_mode].wanport > AVM_CPMAC_MAX_PORTS) {
        DEB_ERR("[%s] There seems to be no WAN port for PPPoA!?\n", __FUNCTION__);
        return CPMAC_ERR_ILL_CONTROL;
    }

    mdio->mode_pppoa = enable_pppoa ? 1 : 0;
    DEB_INFOTRC("[%s] Enqueue %sabling PPPoA\n", __FUNCTION__, mdio->mode_pppoa ? "en" : "dis");
    cpphy_mgmt_work_add(CPMAC_WORK_TOGGLE_PPPOA, adm_set_mode_pppoa_work, 0);

    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN on the switch                                                             *
\*------------------------------------------------------------------------------------------*/
#if 0
static void adm_vlan_config(cpphy_mdio_t *mdio) {
    unsigned int vlan_mapping, group, port, RegData;

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    if(mdio->cpmac_switch == AVM_CPMAC_SWITCH_TANTOS) {
        for(port = 0; port < mdio->switch_ports; port++) {
            ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PBVM);
            tantos_ports->port[port].PBVM.TBVE = mdio->cpmac_priv->enable_vlan;
            ADM_TANTOS_SYNC(phy_number, tantos_ports->port[port].PBVM);
        }

        for(port = 0; port < mdio->switch_ports; port++) {
            DEB_INFOTRC("Configure port %u with VLAN group %#x %stagged %s\n",
                        port,
                        mdio->switch_status.port[port].vid,
                        mdio->switch_status.port[port].keep_tag_outgoing ? "" : "un",
                        mdio->switch_status.port[port].written ? "" : "(new)");

            if(mdio->switch_status.port[port].written)
                continue;
            mdio->switch_status.port[port].written = 1;
            /* Set the default VID */
            ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PDVID);
            tantos_ports->port[port].PDVID.PVID = mdio->switch_status.port[port].vid;
            ADM_TANTOS_SYNC(phy_number, tantos_ports->port[port].PDVID);
        }

        for(group = 0; group < AVM_CPMAC_MAX_VLAN_GROUPS; group++) {
            DEB_INFOTRC("Configure VLAN group %#x (%s): FID %#x VID %#x target 0x%x tagged 0x%x %s\n",
                        group,
                        mdio->switch_status.vlan[group].VFL.Bits.VV ? "  active" : "inactive",
                        mdio->switch_status.vlan[group].VFH.Bits.FID,
                        mdio->switch_status.vlan[group].VFL.Bits.VID,
                        mdio->switch_status.vlan[group].VFH.Bits.M,
                        mdio->switch_status.vlan[group].VFH.Bits.TM,
                        mdio->switch_status.vlan[group].written ? "" : "(new)");

            if(mdio->switch_status.vlan[group].written)
                continue;
            mdio->switch_status.vlan[group].written = 1;

            if(group < 8) {
                ADM_TANTOS_PUT(phy_number, tantos_switch->VF0[group].VFH, mdio->switch_status.vlan[group].VFH.Register);
                ADM_TANTOS_PUT(phy_number, tantos_switch->VF0[group].VFL, mdio->switch_status.vlan[group].VFL.Register);
            } else {
                ADM_TANTOS_PUT(phy_number, tantos_switch->VF8[group - 8].VFH, mdio->switch_status.vlan[group].VFH.Register);
                ADM_TANTOS_PUT(phy_number, tantos_switch->VF8[group - 8].VFL, mdio->switch_status.vlan[group].VFL.Register);
            }
        }
    } else {
        /*--- Select two bits MAC Clone, when cloning (for VLANs) is enabled ---*/
        RegData = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_MISC_CONF);
        RegData |= ADM_CONF_MISC_MCEB;
        adm_write(phy_number, REG_ADM_LC_MISC_CONF, RegData);
        if(mdio->cpmac_priv->enable_vlan == 1) {
            /* MAC clone, 802.1q based VLAN */
            adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) | 0x0030);
            /* MAC clone, 802.1q based VLAN, address aging timer 1 second */
            /*--- adm_write(phy_number, REG_ADM_LC_VLAN_MODE, 0xff33); ---*/
        } else {
            /* MAC clone, Port based by-pass mode */
            adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) & 0xffcf);
        }

        for(port = 0; port < mdio->switch_ports; port++) {
            assert(port < 6); /* The ADM6996xC have a maximum of six ports */
            DEB_INFOTRC("Configure port 0x%x with VID 0x%x %stagged %s\n",
                        port,
                        mdio->switch_status.port[port].vid,
                        mdio->switch_status.port[port].keep_tag_outgoing ? "" : "un",
                        mdio->switch_status.port[port].written ? "" : "(new)");

            if(mdio->switch_status.port[port].written)
                continue;
            mdio->switch_status.port[port].written = 1;
            RegData = ADM_GET_EEPROM_REG(phy_number, adm_port_registers[port]);
            RegData &= ~(ADM_CONF_OUTPUT_PKT_TAG | ADM_CONF_PORT_VLAN_ID);
            if(mdio->switch_status.port[port].keep_tag_outgoing)
                RegData |= ADM_SW_PORT_TAG;
            RegData |= (mdio->switch_status.port[port].vid & 0xf) << ADM_SW_PORT_PVID_SHIFT;
            adm_write(phy_number, adm_port_registers[port], RegData);
            if(port == 5) {
                RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_RACP) & 0xff00;
                RegData |= (mdio->switch_status.port[port].vid & 0xff0) >> 4;
                adm_write(phy_number, REG_ADM_LC_RACP, RegData);
            } else if(port == 4) {
                RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_PORT34_PVID) & 0x00ff;
                RegData |= (mdio->switch_status.port[port].vid & 0xff0) << 4;
                adm_write(phy_number, REG_ADM_LC_PORT34_PVID, RegData);
            } else {
                RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_PORT0_PVID + port) & 0xff00;
                RegData |= (mdio->switch_status.port[port].vid & 0xff0) >> 4;
                adm_write(phy_number, REG_ADM_LC_PORT0_PVID + port, RegData);
            }
        }

        for(group = 0; group < AVM_CPMAC_MAX_VLAN_GROUPS; group++) {
            unsigned short target_register;
            DEB_INFOTRC("Configure VLAN group %#x (%s): VID 0x%x target 0x%x %s\n",
                        group,
                        mdio->switch_status.vlan[group].active ? "  active" : "inactive",
                        mdio->switch_status.vlan[group].vid,
                        mdio->switch_status.vlan[group].VFH.Bits.M,
                        mdio->switch_status.vlan[group].written ? "" : "(new)");

            if(mdio->switch_status.vlan[group].written)
                continue;
            mdio->switch_status.vlan[group].written = 1;

            vlan_mapping  = mdio->switch_status.vlan[group].VFH.Bits.M;
            vlan_mapping |= ADM_GET_TAG_GROUP(mdio->switch_status.vlan[group].vid) << 12;
            target_register = REG_ADM_LC_VLAN_FILTER0_LOW + 2 * group;
            adm_write(phy_number, target_register, vlan_mapping);
            DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
            vlan_mapping = (mdio->switch_status.vlan[group].active << 15) | mdio->switch_status.vlan[group].vid;
            target_register = REG_ADM_LC_VLAN_FILTER0_HIGH + 2 * group;
            adm_write(phy_number, target_register, vlan_mapping);
            DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
        }
    }
}
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
 * Reset the VLAN settings of the switch                                                    *
\*------------------------------------------------------------------------------------------*/
void adm_vlan_fbox_reset(phy_number_t phy_number __attribute__ ((unused))) {
    /* switch off VLAN */
#   if 0
    adm_vlan_reset(mdio);
    adm_vlan_config(mdio);
#   endif /*--- #if 0 ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/* Find unused VLAN ID group */
#define find_unused_vlan_old() \
    for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) { \
        if(!(used_vid_mask & (1 << vid_group))) { \
            break; \
        } \
    } \
    if(vid_group == AVM_CPMAC_MAX_VLAN_GROUPS) { \
        DEB_ERR("Error! I need more VLAN groups!\n"); \
        return CPMAC_ERR_NO_VLAN_POSSIBLE; \
    } \
    used_vid_mask |= 1 << vid_group;

#define adm_get_new_vid() \
    /* Do not use VIDs < 2; ensure it by adding 4, that does not change the lower two bits */ \
    new_vid = (((vid_group << ADM_6996_TAGSHIFT) + bit_combination) & 0xfff); \
    for( ; ; ) { \
        new_vid += (1 << 2); \
        new_vid &= 0xfff; /* To make Klockworks happy */ \
        if(mdio->cpmac_priv->map_in[new_vid].used) \
            continue; \
        if(((new_vid >> ADM_6996_TAGSHIFT) & 0xf) != vid_group) { \
            DEB_ERR("Internal VLAN configuration error! Too many VIDs for this device %u?\n", device); \
        } \
        DEB_TRC("[%s] new_vid = %#x\n", __FUNCTION__, new_vid); \
        break; \
    }


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
cpmac_err_t adm_configure_cpmac(cpphy_mdio_t *mdio, struct avm_cpmac_config_struct *config) {
    unsigned short used_vid_mask = 0, bit_combination;
    unsigned char port, device, vid_group, used_ports = 0, roundrobin;
    unsigned int i, create_port_specific_vlan, vid, devices_old;
    unsigned short new_vid; /*--- = (1 << (4 + ADM_6996_TAGSHIFT)); ---*/
    struct avm_new_switch_struct *status = &(mdio->switch_status);

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE)) {
        DEB_ERR("[%s] Illegal configuration for this hardware!\n", __FUNCTION__);
        return CPMAC_ERR_NO_VLAN_POSSIBLE;
    }

    /* Check plausibility */
    if(config->cpmac_mode >= CPMAC_MODE_MAX_NO) {
        DEB_ERR("[%s] Unknown cpmac_configuration %u\n", __FUNCTION__, config->cpmac_mode);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    assert(status->cpu_port < AVM_CPMAC_MAX_PORTS);

    /* Make sure, that nothing works in parallel */
    cpphy_mgmt_work_stop(mdio);
    tasklet_disable(&mdio->cpmac_priv->tasklet);

    /* Backup device entries */
    for(i = 0; i < AVM_CPMAC_MAX_DEVS; i++) {
        mdio->cpmac_priv->switch_config.olddevs[i] = mdio->cpmac_priv->devs[i];
        mdio->cpmac_priv->devs[i] = 0;
    }

    devices_old = mdio->cpmac_priv->devices;
    mdio->cpmac_priv->devices = mdio->switch_predefined_configs[config->cpmac_mode].number_of_devices;
    if(mdio->cpmac_priv->devices > AVM_CPMAC_MAX_DEVS) {
        mdio->cpmac_priv->devices = devices_old;
        DEB_ERR("[%s] Too many devices in configuration!\n", __FUNCTION__);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    DEB_INFO("Configure cpmac to mode %u with %u devices:\n",
             config->cpmac_mode, mdio->cpmac_priv->devices);
    for(i = 0; i < mdio->cpmac_priv->devices; i++) {
        DEB_INFO("Configure cpmac device '%s' with target_mask 0x%x\n",
                 mdio->switch_predefined_configs[config->cpmac_mode].device[i].name,
                 mdio->switch_predefined_configs[config->cpmac_mode].device[i].target_mask);
    }

    memcpy(&mdio->cpmac_config, config, sizeof(struct avm_cpmac_config_struct));

    /* More than four devices might mean problems with port addressing */
    if(   (   (mdio->cpmac_switch == AVM_CPMAC_SWITCH_ADM6996L)
           || (mdio->cpmac_switch == AVM_CPMAC_SWITCH_ADM6996))
       && (mdio->cpmac_priv->devices > 4)) {
        DEB_WARN("[%s] Warning: Too many devices (%u). This might cause packet loss!\n", __FUNCTION__,
                 mdio->cpmac_priv->devices);
    }

    adm_vlan_reset(mdio);

    if(mdio->cpmac_config.cpmac_mode == CPMAC_MODE_ALL_PORTS) {
        DEB_INFOTRC("Configure: Disable VLAN\n");
        mdio->cpmac_priv->enable_vlan = 0;
    } else {
        DEB_INFOTRC("Configure: Enable VLAN\n");
        mdio->cpmac_priv->enable_vlan = 1;
    }

    /* Determine which ports are used and therefor need a VLAN ID */
    for(device = 0; device < mdio->cpmac_priv->devices; device++) {
        used_ports |= mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
    }
    /* Reset VID->Port mapping */
    for(vid = 0; vid < 4096; vid++) {
        /*--- set_map_in(mdio, vid, 0, status->cpu_port); ---*/
        mdio->cpmac_priv->switch_config.map_in[vid].port = status->cpu_port;
        mdio->cpmac_priv->switch_config.map_in[vid].used = 0;
    }

    /* Reset PPPoA mode */
    mdio->mode_pppoa = 0;

    if(mdio->cpmac_switch == AVM_CPMAC_SWITCH_TANTOS) {
        /* Do we have predefined VLAN IDs? */
        if(config->wan_vlan_number) {
            for(device = 0; device < mdio->cpmac_priv->devices; device++) {
                if(strncmp(mdio->switch_predefined_configs[config->cpmac_mode].device[device].name, "wan", 3) == 0) {
                    for(i = 0; i < config->wan_vlan_number; i++) {
                        vid = config->wan_vlan_id[i];
                        find_unused_vlan_old(); /* sets vid_group */

                        /* Make all ports that belong to the same VLAN group receive the data of the port */
                        status->vlan[vid_group].VFL.Bits.VV = 1;
                        status->vlan[vid_group].VFL.Bits.VID = vid;
                        status->vlan[vid_group].VFH.Bits.M = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
                        status->vlan[vid_group].VFH.Bits.TM = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
                        /*--- DEB_TEST("-- %u -- VID_group %#x = %#x\n", __LINE__, vid & 0xf, status->vlan[vid & 0xf].VFH.Register); ---*/ /* FIXME */
                        status->vlan[vid_group].written = 0;
                        for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
                            if(mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask & (1 << port)) {
                                if(port != status->cpu_port) {
                                    set_map_in(mdio, vid, device, port);
                                }
                            }
                        }
                    }
                }
            }
        }

        /* Tag incoming data with individual tags and deliver it to all interested ports */
        for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
            /* Do not tag incoming data from the CPU port */
            if(port == status->cpu_port)
                continue;

            /* If port is unused, it needs no VLAN tag */
            if(!(used_ports & (1 << port))) {
                continue;
            }

            /* Find unused VLAN ID group */
            find_unused_vlan_old();
            bit_combination = 0; /* Does not really matter for the Tantos */
            adm_get_new_vid();
            status->port[port].vid = new_vid;
            status->port[port].written = 0;

            if(port != mdio->switch_predefined_configs[config->cpmac_mode].wanport) {
                status->port[status->cpu_port].vid = status->port[port].vid;
                status->port[status->cpu_port].written = 0;
                DEB_INFO("Setting VID of CPU-port to %#x\n", status->port[status->cpu_port].vid);
            }

            DEB_INFOTRC("Configure: Setting VLAN tagging on port %u with tag %#x\n", port, new_vid);
            /* Make all ports that belong to the same VLAN group receive the data of the port */
            create_port_specific_vlan = 0;
            for(device = 0; device < mdio->cpmac_priv->devices; device++) {
                if(mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask & (1 << port)) {
                    set_map_in(mdio, status->port[port].vid, device, port);
                    status->vlan[vid_group].VFL.Bits.VV = 1;
                    status->vlan[vid_group].VFL.Bits.VID = new_vid;
                    status->vlan[vid_group].VFH.Bits.M = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
                    status->vlan[vid_group].VFH.Bits.TM = 0x1 << status->cpu_port;
                    status->vlan[vid_group].written = 0;
                    set_map_in(mdio, status->vlan[vid_group].VFL.Bits.VID, device, port);
                    if(mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask & (1 << status->cpu_port)) {
                        create_port_specific_vlan = 1;
                    }
                }
            }

            /* Create VLANs for port specific outgoing traffic */
            if(create_port_specific_vlan == 1) {
                find_unused_vlan_old();
                bit_combination = 0; /* Does not really matter for the Tantos */
                adm_get_new_vid();
                status->vlan[vid_group].VFL.Bits.VV = 1;
                status->vlan[vid_group].VFL.Bits.VID = new_vid;
                status->vlan[vid_group].VFH.Bits.M = (0x1 << status->cpu_port) | (0x1 << port);
                status->vlan[vid_group].VFH.Bits.TM = 0x1 << status->cpu_port;
                status->vlan[vid_group].written = 0;
                /* This VID is not intended for incoming traffic. It is *\
                 * defined here to make checking for used VIDs possible */
                set_map_in(mdio, new_vid, 0, port);
                mdio->cpmac_priv->map_port_out[port] = status->vlan[vid_group].VFL.Bits.VID;
                DEB_INFOTRC("Configure: Setting outgoing VLAN ID for port %u to %#x\n", port, new_vid);
            }
        }
        for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) {
            for(device = 0; device < mdio->cpmac_priv->devices; device++) {
                /* Are all target ports in the device target mask? Do they belong together? */
                if(   (  mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask
                       & status->vlan[vid_group].VFH.Bits.M)
                   == status->vlan[vid_group].VFH.Bits.M) {
                    if(device >= 4) {
                        DEB_ERR("Attention! More than four devices might produce packet forwarding errors!\n");
                    }
                    status->vlan[vid_group].VFH.Bits.FID = device & 0x3;
                }
            }
        }
    } else {
        /* We need to treat the WAN case special, because of limitations of the *\
         * ADM6996 switches:                                                    *
         *   - Four consecutive bits of the VID are used as VID group           *
         *   - The MAC hash table uses only the lower two bits of the VID to    *
         *     distinguish VLANs                                                *
         *                                                                      *
         * This code assumes provided VIDs below 256 and at most three of the   *
         * four two bit combinations for the lower two bits of the VID taken.   *
         * This range is now expected and summarized in group 0. Further it is  *
         * expected, that the WAN device connects only the CPU port and the WAN *
        \* port.                                                                */
        int bit_combinations_used[4] = {-1, -1, -1, -1};

        if(4 < (mdio->cpmac_priv->devices + (config->wan_vlan_number ? (config->wan_vlan_number - 1) : 0))) {
            DEB_WARN("[%s] Warning: Too many devices (%u) and/or predefined VLAN IDs (%u). This might cause packet loss!\n", __FUNCTION__,
                     mdio->cpmac_priv->devices, config->wan_vlan_number);
        }

        for(device = 0; device < mdio->cpmac_priv->devices; device++) {
            if(strncmp(mdio->switch_predefined_configs[config->cpmac_mode].device[device].name, "wan", 3) == 0) {
                bit_combination = 0;

                /* There is no need to configure the switch for each provided VID, because *\
                 * there will be one configured group. The criterion to be considered is   *
                \* the VID group, which will be 0 for the provided and the default VID.    */
                for(i = 0; i < config->wan_vlan_number; i++) {
                    vid = config->wan_vlan_id[i];
                    set_map_in(mdio, vid, device, mdio->switch_predefined_configs[config->cpmac_mode].wanport);
                    bit_combinations_used[vid & 0x3] = (int) device;
                    bit_combination = vid & 0x3;
                }
                vid_group = 0; /* Used by adm_get_new_vid */
                adm_get_new_vid();
                used_vid_mask |= 1 << vid_group;
                status->vlan[vid_group].vid = new_vid;
                status->vlan[vid_group].VFH.Bits.M = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
                status->vlan[vid_group].active = 1;
                status->vlan[vid_group].written = 0;
                status->port[mdio->switch_predefined_configs[config->cpmac_mode].wanport].vid = new_vid;
                status->port[mdio->switch_predefined_configs[config->cpmac_mode].wanport].written = 0;
                set_map_in(mdio, new_vid, device, mdio->switch_predefined_configs[config->cpmac_mode].wanport);
                DEB_INFOTRC("[%s] Create WAN info: group %#x, VID %#x, mask %#x\n", __FUNCTION__,
                            vid_group,
                            new_vid,
                            mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask);
            }
        }

        for(device = 0; device < mdio->cpmac_priv->devices; device++) {
            unsigned short device_vid_group;

            if(strncmp(mdio->switch_predefined_configs[config->cpmac_mode].device[device].name, "wan", 3) == 0) {
                continue;
            }

            for(bit_combination = 0; bit_combination < 4; bit_combination++) {
                if(bit_combinations_used[bit_combination] != -1)
                    continue;
                break;
            }
            if(bit_combination == 4) {
                DEB_ERR("[%s] Out of bit combinations for VIDs! Using 3, expect problems!\n", __FUNCTION__);
                bit_combination = 3;
            }
            bit_combinations_used[bit_combination] = device;

            find_unused_vlan_old();
            device_vid_group = vid_group;

            for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
                /* Skip unused ports */
                if(!((1 << port) & mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask))
                    continue;

                /* Do not tag incoming data from the CPU port */
                if(port == status->cpu_port)
                    continue;

                /* Find unused VLAN ID group */
                /* (port + 1), because it needs to be different to the outgoing VID */
                vid_group = device_vid_group;
                adm_get_new_vid();
                status->vlan[vid_group].vid = new_vid;
                status->vlan[vid_group].VFH.Bits.M = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
                status->vlan[vid_group].active = 1;
                status->vlan[vid_group].written = 0;
                status->port[port].vid = new_vid;
                status->port[port].written = 0;
                set_map_in(mdio, new_vid, device, port);
                DEB_INFOTRC("Configure: Setting incoming VLAN ID for port %u to %#x, target mask %#x\n",
                            port,
                            new_vid,
                            status->vlan[vid_group].VFH.Bits.M);
                /* Set the default VID for the CPU port to that of the last configured incoming port */
                /* This is done to enable untagged packets from the CPU to reach the ethernet */
                if(port < 4) { /* Only for ethernet ports */
                    DEB_INFO("Setting VID of CPU-port to %#x\n", new_vid);
                    status->port[status->cpu_port].vid = new_vid;
                    status->port[status->cpu_port].written = 0;
                }

                /* Create VLANs for port specific outgoing traffic */
                find_unused_vlan_old();
                adm_get_new_vid();
                status->vlan[vid_group].vid = new_vid;
                status->vlan[vid_group].VFH.Bits.M = (1 << status->cpu_port) | (1 << port);
                status->vlan[vid_group].active = 1;
                status->vlan[vid_group].written = 0;
                set_map_in(mdio, new_vid, device, port);
                mdio->cpmac_priv->map_port_out[port] = new_vid;
                DEB_INFOTRC("Configure: Setting outgoing VLAN ID for port %u to %#x, target mask %#x\n",
                            port,
                            new_vid,
                            status->vlan[vid_group].VFH.Bits.M);
            }
        }
    }

    status->port[status->cpu_port].keep_tag_outgoing = 1;
    status->port[status->cpu_port].written = 0;

    mdio->cpmac_priv->wanport = mdio->switch_predefined_configs[config->cpmac_mode].wanport;
    mdio->cpmac_priv->wanport_keeptags = 0;
    if(config->wan_vlan_number) {
        assert(mdio->cpmac_priv->wanport < AVM_CPMAC_MAX_PORTS);
        status->port[mdio->cpmac_priv->wanport].keep_tag_outgoing = 1;
        mdio->wan_tagging_enable = 1;
        mdio->cpmac_priv->wanport_keeptags = 1;
        DEB_INFOTRC("[%s] Configure: Keep tags on wanport\n", __FUNCTION__);
    }

    if(mdio->cpmac_switch == AVM_CPMAC_SWITCH_ADM6996) {
        /* Configure tag shift */
        unsigned short RegData = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_RACP);
        RegData &= ~ADM_CONF_RACP_TAG_SHIFT;
        RegData |= (ADM_6996_TAGSHIFT << ADM_CONF_RACP_TAG_SHIFT_SHIFT);
        adm_write(phy_number, REG_ADM_LC_RACP, RegData);
    }

#   ifdef CONFIG_IP_MULTICAST_FASTFORWARD
    for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) {
        mcfw_portset *setp = &mdio->cpmac_priv->map_vid_portset[vid_group];
        mcfw_portset_reset(setp);
        for(port = 0; port < 4; port++) {
            if(port == mdio->cpmac_priv->wanport)
                continue;
            if(mdio->cpmac_switch == AVM_CPMAC_SWITCH_TANTOS) {
                if((1 << port) & status->vlan[vid_group].VFH.Bits.M)
                    mcfw_portset_port_add(setp, port);
            } else {
                if((1 << port) & status->vlan[vid_group].VFH.Bits.M)
                    mcfw_portset_port_add(setp, port);
            }
        }
    }
#   endif

    /* Now register the devices with the corresponding VIDs */
    for(device = 0; device < mdio->cpmac_priv->devices; device++) {
        for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) {
            if(mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask == status->vlan[vid_group].VFH.Bits.M) {
                unsigned int predefined_vid = 0;

                if(mdio->cpmac_priv->devs[device])
                    continue;

                if(mdio->cpmac_switch == AVM_CPMAC_SWITCH_TANTOS) {
                    vid = status->vlan[vid_group].VFL.Bits.VID;
                } else {
                    vid = status->vlan[vid_group].vid;
                }

                for(i = 0; i < config->wan_vlan_number; i++) {
                    if(vid == config->wan_vlan_id[i]) {
                        predefined_vid = 1;
                    }
                }
                if(predefined_vid) {
                    continue; /* Next vid_group */
                }

                if(vid == status->port[status->cpu_port].vid) {
                    /* Default VID of CPU port, no tagging needed */
                    DEB_INFOTRC("[%s] No extra tagging needed for device '%s'\n", __FUNCTION__,
                                mdio->switch_predefined_configs[config->cpmac_mode].device[device].name);
                    
                    vid = 0;
                }
                mdio->cpmac_priv->devs[device] = find_or_register_device(
                        mdio->switch_predefined_configs[config->cpmac_mode].device[device].name,
                        mdio->cpmac_priv,
                        vid);
                assert(mdio->cpmac_priv->devs[device] != NULL);
            }
        }

        /* Calculate mask for LINKUP bits in status register */
        mdio->cpmac_priv->dev_ports[device] = mdio->switch_predefined_configs[config->cpmac_mode].device[device].target_mask;
    }
    for(i = 0; i < AVM_CPMAC_MAX_DEVS; i++) {
        struct net_device *dev = mdio->cpmac_priv->switch_config.olddevs[i];
        if(dev) {
            DEB_INFO("Unregister %s\n", dev->name);
            mdio->cpmac_priv->switch_config.olddevs[i] = 0;
            cpmac_unregister_device(dev);
        }
    }
    DEB_TRC("Possible unregister done\n");

    for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) {
        unsigned short vid;
        unsigned char port, devoffset;
        struct net_device *dev;

        if(!status->vlan[vid_group].active) {
            DEB_INFOTRC("Configure: VID group %#x inactive\n", vid_group);
            continue;
        }
        vid = status->vlan[vid_group].VFL.Bits.VID;
        assert(vid < 4096); /* To ease Klocwork checking */
        port = mdio->cpmac_priv->switch_config.map_in[vid].port;
        assert(port < AVM_CPMAC_MAX_PORTS);
        devoffset = mdio->cpmac_priv->switch_config.map_in_port_dev[port].dev;
        assert(devoffset < AVM_CPMAC_MAX_DEVS); /* To ease Klocwork checking */
        dev = mdio->cpmac_priv->switch_config.map_in[vid].used ? mdio->cpmac_priv->devs[devoffset]
                                                 : NULL;
        dev = dev; /* Avoid warning, if DEB_TRC is defined to an empty command */
        DEB_INFOTRC("Configure: VID group %#x with VID %#x mapped to port %u attached to %s\n",
                    vid_group,
                    vid,
                    mdio->cpmac_priv->switch_config.map_in[vid].port,
                    dev ? dev->name : "no device");
    }

    adm_vlan_config(mdio);
    /*--- switch_dump(mdio); ---*/
#   if 0
    {
        unsigned int i;
        for(i = 0x01; i < 0x01 + 9; i++) PRINT_REGISTER(i);
        for(i = 0x13; i < 0x13 + 16; i++) PRINT_REGISTER(i);
        for(i = 0x28; i <= 0x2c; i++) PRINT_REGISTER(i);
        for(i = 0x40; i < 0x40 + 32; i++) PRINT_REGISTER(i);
    }
#   endif /* #if 0 */

    /* Special treatment for fifth to seventh port */ /* TODO Is there a cleaner way for this? */
    assert(mdio->switch_ports <= AVM_CPMAC_MAX_PORTS);
    for(port = 4; port < mdio->switch_ports; port++) {
        if(used_ports & (1 << port)) {
            mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_ON;
        } else {
            mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_OFF;
        }
    }
    roundrobin = mdio->adm_power.roundrobin;
    mdio->adm_power.roundrobin = 0;
    cpphy_mgmt_power(mdio);
    adm_switch_port_power_config(mdio, &mdio->adm_power.setup, 1);
    mdio->adm_power.roundrobin = roundrobin;

    if(mdio->f->check_link)
        mdio->f->check_link(mdio); /* Make sure that the sub devices have the correct link status */
    tasklet_enable(&mdio->cpmac_priv->tasklet);
    cpphy_mgmt_work_start(mdio);
    cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_ON);

    return CPMAC_ERR_NOERR;
}
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
 * Try to find a bit shift that allows to minimize the numbers of VID groups to use for the *
 * WAN device. This means finding four consecutive bits that match as good as possible      *
 * between as many VID as possible. Prefer higher bitshifts, to prevent problems between    *
 * vid_group and the lower two bits.                                                        *
\*------------------------------------------------------------------------------------------*/
void adm_set_good_vid_bitshift(phy_number_t phy_number, struct avm_cpmac_config_struct *config) {
    unsigned int needed_groups, optimal_needed_groups = CPMAC_MAX_VLAN_GROUPS;
    unsigned short i, j, bits_A, bits_B, RegData;
    unsigned char bitshift, optimal_bitshift = 8;
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */

    mdio->switch_config.adm_bitshift = 8;
    for(bitshift = 0; bitshift <= 8; bitshift++) {
        needed_groups = 0;
        for(i = 0; i < config->wan_vlan_number; i++) {
            bits_A = config->wan_vlan_id[i] & (0xf << bitshift);
            for(j = 0; j < config->wan_vlan_number; j++) {
                bits_B = config->wan_vlan_id[j] & (0xf << bitshift);

                if(bits_A != bits_B) {
                    needed_groups++;
                }
            }
        }
        needed_groups /= 2;
        needed_groups++;
        DEB_TRC("[%s] Bitshift %u -> %u needed groups\n", __FUNCTION__, bitshift, needed_groups);
        if(needed_groups <= optimal_needed_groups) {
            optimal_needed_groups = needed_groups;
            optimal_bitshift = bitshift;
        }
    }
    mdio->switch_config.adm_bitshift = optimal_bitshift;
    DEB_INFOTRC("[%s] Setting bitshift to %u (bitmask %#x)\n", 
                __FUNCTION__, optimal_bitshift, 0xf << optimal_bitshift);
    RegData = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_RACP);
    RegData &= ~ADM_CONF_RACP_TAG_SHIFT;
    RegData |= (optimal_bitshift << ADM_CONF_RACP_TAG_SHIFT_SHIFT);
    adm_write(phy_number, REG_ADM_LC_RACP, RegData);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char cpphy_adm_get_bitcombination(cpphy_mdio_t *mdio, unsigned char device) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned char bitcombination;

    DEB_INFOTRC("[%s] Checking device bit combinations: %#x\n", __FUNCTION__,
                cpmac_global.virtual_device[device].adm_used_bit_combinations);
    for(bitcombination = 0; bitcombination < 4; bitcombination++) {
        if(cpmac_global.virtual_device[device].adm_used_bit_combinations & (1 << bitcombination)) {
            goto use_bitcombination;
        }
    }
    /* Need to find a free bit combination */
    DEB_INFOTRC("[%s] Checking for free bit combination: %#x\n", __FUNCTION__,
                switch_config->adm_used_bit_combinations);
    for(bitcombination = 0; bitcombination < 4; bitcombination++) {
        if(!(switch_config->adm_used_bit_combinations & (1 << bitcombination))) {
            goto use_bitcombination;
        }
    }
    DEB_ERR("[%s] Error! There is no usable bit combination for this device! Using 0 anyway.\n", __FUNCTION__);
    bitcombination = 0;

use_bitcombination:
    cpmac_global.virtual_device[device].adm_used_bit_combinations |= (1 << bitcombination);
    switch_config->adm_used_bit_combinations                |= (1 << bitcombination);
    DEB_INFOTRC("[%s] Returning bit combination %u\n", __FUNCTION__, bitcombination);
    return bitcombination;
}


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN group for ADM6996                                                         *
\*------------------------------------------------------------------------------------------*/
void adm_adm6996_config_vlan_group(phy_number_t    phy_number,
                                   unsigned short  vid,
                                   unsigned short  portset,
                                   unsigned short  tagged_portset __attribute__ ((unused)),
                                   unsigned char   port,
                                   unsigned char   FID __attribute__ ((unused)),
                                   unsigned char   use_as_default) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vlan_mapping, target_register, vid_mask, vid_compare, pseudovid, group;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    /* Because the ADM6996 family uses four consecutive bits of  *\
     * the VID as vidgroup to define VLAN behaviour, assignment  *
     * of a single VID is not possible and affects a range of    *
     * VID. Therefor the mapping should reflect all affected     *
     * VID. And it follows, that just one VID needs to be in     *
    \* the vidgroup.                                             */
    group = (vid >> switch_config->adm_bitshift) & 0xf;
    /*--- switch_config->used_vidgroup_mask |= (1 << group); ---*/
    /*--- switch_config->map_vid_to_port[vid] = port; ---*/
    /*--- DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, ---*/ 
                /*--- vid, vid, switch_config->map_vid_to_port[vid]); ---*/
    switch_config->vidgroup[group].used = 1;
    switch_config->vidgroup[group].vid = vid;
    switch_config->vidgroup[group].portset = portset;
    switch_config->vidgroup[group].port_in = port;
    switch_config->map_vid_to_group[vid] = group;
    DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, vid, vid, port);

    if(use_as_default) {
        DEB_INFOTRC("[%s] Mapping all similar VID->port mappings with group %#x and bitshift %u\n", __FUNCTION__,
                    group, switch_config->adm_bitshift);
        vid_mask = 0xf << switch_config->adm_bitshift;
        vid_compare = group << switch_config->adm_bitshift;
        for(pseudovid = vid_compare; pseudovid < 4096; pseudovid++) {
            if((pseudovid & vid_mask) == vid_compare) {
                /*--- switch_config->map_vid_to_port[pseudovid] = port; ---*/
                switch_config->map_vid_to_group[pseudovid] = group;
            }
        }
    }

    DEB_INFOTRC("[%s] Assign VLAN group %#x: VID %#x (%u) target 0x%x\n", __FUNCTION__,
                group, vid, vid, portset);

    vlan_mapping  = portset;
    vlan_mapping |= (1 << switch_config->cpu_port) << 6;
    vlan_mapping |= group << 12;
    target_register = REG_ADM_LC_VLAN_FILTER0_LOW + 2 * group;
    adm_write(phy_number, target_register, vlan_mapping);
    DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
    vlan_mapping =   (1 << 15) /* active bit */
                   | vid;
    target_register = REG_ADM_LC_VLAN_FILTER0_HIGH + 2 * group;
    adm_write(phy_number, target_register, vlan_mapping);
    DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short cpphy_adm6996_get_vid_group(cpphy_mdio_t *mdio, unsigned char bitcombination) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid_group;

    bitcombination >>= switch_config->adm_bitshift;
    for(vid_group = 0; vid_group < switch_config->max_vid_groups; vid_group++) {
        /*--- if(   ((switch_config->used_vidgroup_mask & (1 << vid_group)) == 0) ---*/
        if(   (!switch_config->vidgroup[vid_group].used)
           && (   (switch_config->adm_bitshift >= 2)
               || ((vid_group & (0x3 >> switch_config->adm_bitshift)) == bitcombination))) {
            break;
        }
    }
    if(vid_group >= switch_config->max_vid_groups) {
        DEB_ERR("[%s] Error! No free VLAN groups! Using 0 anyway!\n", __FUNCTION__);
        vid_group = 0;
    }
    /*--- switch_config->used_vidgroup_mask |= (1 << vid_group); ---*/
    switch_config->vidgroup[vid_group].used = 1;
    return vid_group;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short cpphy_adm_get_new_vid_for_group(cpphy_mdio_t   *mdio,
                                                      unsigned char   device,
                                                      unsigned short  vid_group) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid, vid_mask, vid_compare;
    unsigned char bitcombination;

    bitcombination = cpphy_adm_get_bitcombination(mdio, device);
    vid_mask = 0xf << switch_config->adm_bitshift;
    vid_compare = vid_group << switch_config->adm_bitshift;

    for(vid = 4; vid < 4096; vid++) {
        if((   (vid & vid_mask) == vid_compare)
                && ((vid & 0x3) == bitcombination)
                && !cpphy_switch_check_assigned_vid(mdio, vid)) {
            switch_config->assigned_vids[switch_config->assigned_vids_count++] = vid;
            return vid;
        }
    }
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cpphy_adm_get_new_vid(cpphy_mdio_t  *mdio,
                                     unsigned char  device) {
    unsigned short vid_group;
    unsigned char bitcombination;

    bitcombination = cpphy_adm_get_bitcombination(mdio, device);
    vid_group = cpphy_adm6996_get_vid_group(mdio, bitcombination);
    return cpphy_adm_get_new_vid_for_group(mdio, device, vid_group);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_adm_set_default_vid(phy_number_t    phy_number,
                               unsigned char   device, 
                               unsigned short  portset) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid, vid_group = 0;
    unsigned char port, first_port;

    first_port = 1;
    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        if((portset & (1 << port)) == 0) {
            continue; /* Port is not in portset */
        }
        switch_config->port[port].port_vlan_mask = portset;
        if(port == switch_config->cpu_port)  {
            continue; /* No tag for the CPU port needed */
        }
        if(first_port) {
            vid = cpphy_adm_get_new_vid(mdio, device);
            vid_group = (vid >> switch_config->adm_bitshift) & 0xf;
        } else {
            vid = cpphy_adm_get_new_vid_for_group(mdio, device, vid_group);
        }
        if(vid == 0) {
            DEB_ERR("[%s] Error! No unassigned VID (for default) available!\n", __FUNCTION__);
            return;
        }
        assert(mdio->f->config_vlan_group);
        DEB_INFOTRC("[%s] Setting default VID %#x for '%s' (portset %#x)\n",
                    __FUNCTION__, vid, cpmac_global.virtual_device[device].name, portset);
        mdio->f->config_vlan_group(phy_number, vid, portset, 0, port, vid & 0x3, first_port);
        if(first_port) {
            switch_config->port[switch_config->cpu_port].vid = vid;
            cpmac_global.virtual_device[device].vid = vid;
        }
        switch_config->port[port].vid = vid;
        switch_config->port[port].keep_tag_outgoing = 0;
        /*--- switch_config->map_vid_to_port[vid] = port; ---*/
        /*--- DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, ---*/ 
                    /*--- vid, vid, switch_config->map_vid_to_port[vid]); ---*/
        first_port = 0;
    }
    switch_config->port[switch_config->cpu_port].keep_tag_outgoing = 1;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t cpphy_adm_set_port_vid_mapping(phy_number_t  phy_number,
                                           unsigned char device,
                                           unsigned char port) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid;

    vid = cpphy_adm_get_new_vid(mdio, device);
    if(vid == 0) {
        DEB_ERR("[%s] Error! No unassigned VID (for portout) available!\n", __FUNCTION__);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    assert(mdio->f->config_vlan_group);
    mdio->f->config_vlan_group(phy_number, 
                               vid,
                               (1 << switch_config->cpu_port) | (1 << port),
                               0,
                               port,
                               vid & 0x3,
                               0);
    /*--- switch_config->map_vid_to_port[vid] = port; ---*/
    /*--- switch_config->map_port_out[port] = vid; ---*/
    /*--- DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u (for outgoing)\n", __FUNCTION__, ---*/ 
                /*--- vid, vid, switch_config->map_vid_to_port[vid]); ---*/
    return CPMAC_ERR_NOERR;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_vlan_clear(phy_number_t phy_number) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    unsigned short group;

    mdio->switch_config.enable_vlan = 0;
    for(group = 0; group < mdio->switch_config.max_vid_groups; group++) {
        unsigned short vlan_mapping, target_register;
        vlan_mapping  = 0x3f;
        vlan_mapping |= group << 12;
        target_register = REG_ADM_LC_VLAN_FILTER0_LOW + 2 * group;
        adm_write(phy_number, target_register, vlan_mapping);
        DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
        vlan_mapping = (group + 16);
        target_register = REG_ADM_LC_VLAN_FILTER0_HIGH + 2 * group;
        adm_write(phy_number, target_register, vlan_mapping);
        DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, target_register, vlan_mapping);
    }
};


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void adm_vlan_reset(phy_number_t phy_number) {
    adm_vlan_clear(phy_number);
    adm_write(phy_number, REG_ADM_LC_VLAN_FILTER0_HIGH, (1 << 15) | 16);
    DEB_INFOTRC("[%s] Writing register %#x = %#x\n", __FUNCTION__, REG_ADM_LC_VLAN_FILTER0_HIGH, (1 << 15) | 16);
};


/*------------------------------------------------------------------------------------------*\
 * Configure ports on the ADM6996 switch                                                    *
\*------------------------------------------------------------------------------------------*/
void adm_config_ports(phy_number_t phy_number) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config = &mdio->switch_config;
    unsigned char port;
    unsigned short RegData;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    /*--- Select two bits MAC Clone, when cloning (for VLANs) is enabled ---*/
    RegData = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_MISC_CONF);
    RegData |= ADM_CONF_MISC_MCEB;
    adm_write(phy_number, REG_ADM_LC_MISC_CONF, RegData);
    /* MAC clone, 802.1q based VLAN */
    adm_write(phy_number, REG_ADM_LC_VLAN_MODE, ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_VLAN_MODE) | 0x0030);

    for(port = 0; port < switch_config->ports; port++) {
        if(!(switch_config->used_portset & (1 << port)))
            continue;
        assert(port < 6); /* The ADM6996xC have a maximum of six ports */
        DEB_INFOTRC("[%s] Configure port 0x%x with VID 0x%x %stagged\n",
                    __FUNCTION__,
                    port,
                    switch_config->port[port].vid,
                    switch_config->port[port].keep_tag_outgoing ? "" : "un");
        RegData = ADM_GET_EEPROM_REG(phy_number, adm_port_registers[port]);
        RegData &= ~(ADM_CONF_OUTPUT_PKT_TAG | ADM_CONF_PORT_VLAN_ID);
        if(switch_config->port[port].keep_tag_outgoing)
            RegData |= ADM_SW_PORT_TAG;
        RegData |= (switch_config->port[port].vid & 0xf) << ADM_SW_PORT_PVID_SHIFT;
        adm_write(phy_number, adm_port_registers[port], RegData);
        if(port == 5) {
            RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_RACP) & 0xff00;
            RegData |= (switch_config->port[port].vid & 0xff0) >> 4;
            adm_write(phy_number, REG_ADM_LC_RACP, RegData);
        } else if(port == 4) {
            RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_PORT34_PVID) & 0x00ff;
            RegData |= (switch_config->port[port].vid & 0xff0) << 4;
            adm_write(phy_number, REG_ADM_LC_PORT34_PVID, RegData);
        } else {
            RegData  = ADM_GET_EEPROM_REG(phy_number, REG_ADM_LC_PORT0_PVID + port) & 0xff00;
            RegData |= (switch_config->port[port].vid & 0xff0) >> 4;
            adm_write(phy_number, REG_ADM_LC_PORT0_PVID + port, RegData);
        }
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cpphy_tantos_get_new_vid(cpphy_mdio_t  *mdio,
                                        unsigned char  device __attribute__ ((unused))) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid;

    for(vid = 4; vid < 4096; vid++) {
        if(!cpphy_switch_check_assigned_vid(mdio, vid)) {
            switch_config->assigned_vids[switch_config->assigned_vids_count++] = vid;
            return vid;
        }
    }
    return 0;
}


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN group for TANTOS                                                          *
\*------------------------------------------------------------------------------------------*/
void adm_tantos_config_vlan_group(phy_number_t    phy_number,
                                  unsigned short  vid,
                                  unsigned short  portset,
                                  unsigned short  tagged_portset,
                                  unsigned char   port,
                                  unsigned char   FID,
                                  unsigned char   use_as_default) {
    unsigned short group;
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    tantos_vlan_filter filter;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    group = cpphy_tantos_get_vid_group(mdio);
    assert(group < 16); /* Tantos has 16 VID groups */
    switch_config->vidgroup[group].vid = vid;
    switch_config->vidgroup[group].portset = portset;
    switch_config->vidgroup[group].port_in = port;
    switch_config->vidgroup[group].FID = FID;
    switch_config->map_vid_to_group[vid] = group;

    filter.VFL.Bits.VV = 1;
    filter.VFH.Bits.FID = FID;
    filter.VFL.Bits.VID = vid;
    filter.VFH.Bits.M = portset;
    filter.VFH.Bits.TM = tagged_portset;

    if(group < 8) {
        ADM_TANTOS_PUT(phy_number, tantos_switch->VF0[group].VFH, filter.VFH.Register);
        ADM_TANTOS_PUT(phy_number, tantos_switch->VF0[group].VFL, filter.VFL.Register);
    } else {
        ADM_TANTOS_PUT(phy_number, tantos_switch->VF8[group - 8].VFH, filter.VFH.Register);
        ADM_TANTOS_PUT(phy_number, tantos_switch->VF8[group - 8].VFL, filter.VFL.Register);
    }

    DEB_INFOTRC("[%s] Assign VLAN group %#x: VID %#x (%u) FID %u target %#x tagged %#x port_in %u\n", 
                __FUNCTION__,
                group, vid, vid, FID, portset, tagged_portset, port);

    /* Set the default VID */
    if(use_as_default) {
        ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PDVID);
        tantos_ports->port[port].PDVID.PVID = mdio->switch_status.port[port].vid;
        ADM_TANTOS_SYNC(phy_number, tantos_ports->port[port].PDVID);
        DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, vid, vid, port);
    }
}


/*------------------------------------------------------------------------------------------*\
 * Configure ports on the Tantos switch                                                     *
\*------------------------------------------------------------------------------------------*/
void adm_tantos_config_ports(phy_number_t phy_number) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config = &mdio->switch_config;
    unsigned int port;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    for(port = 0; port < switch_config->ports; port++) {
        ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PBVM);
        tantos_ports->port[port].PBVM.TBVE = switch_config->enable_vlan;
        ADM_TANTOS_SYNC(phy_number, tantos_ports->port[port].PBVM);
    }

    for(port = 0; port < switch_config->ports; port++) {
        DEB_INFOTRC("Configure port %u with VID %#x %stagged\n",
                port,
                mdio->switch_config.port[port].vid,
                mdio->switch_config.port[port].keep_tag_outgoing ? "" : "un");

        /*--- Set the default VID ---*/
        ADM_TANTOS_GET(phy_number, tantos_ports->port[port].PDVID);
        tantos_ports->port[port].PDVID.PVID = mdio->switch_config.port[port].vid;
        ADM_TANTOS_SYNC(phy_number, tantos_ports->port[port].PDVID);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_tantos_set_default_vid(phy_number_t   phy_number,
                                  unsigned char  device, 
                                  unsigned short portset) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid, tagged_portset;
    unsigned char port, first_port;

    first_port = 1;
    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        if((portset & (1 << port)) == 0) {
            continue; /* Port is not in portset */
        }
        DEB_TEST("[%s] port %u\n", __FUNCTION__, port);
        switch_config->port[port].port_vlan_mask = portset;
        if(port == switch_config->cpu_port)  {
            continue; /* No tag for the CPU port needed */
        }
        vid = cpphy_tantos_get_new_vid(mdio, 0);
        if(vid == 0) {
            DEB_ERR("[%s] Error! No unassigned VID (for default) available!\n", __FUNCTION__);
            return;
        }
        tagged_portset = portset & (  (1 << switch_config->cpu_port)
                                    | (switch_config->wanport_keeptags ? (1 << switch_config->wanport) : 0));
        assert(mdio->f->config_vlan_group);
        mdio->f->config_vlan_group(phy_number, vid, portset, tagged_portset,
                                   port, cpmac_global.virtual_device[device].FID, first_port);
        if(first_port) {
            DEB_INFOTRC("[%s] Setting default VID %#x for '%s' (portset %#x)\n",
                        __FUNCTION__, vid, cpmac_global.virtual_device[device].name, portset);
            switch_config->port[switch_config->cpu_port].vid = vid;
            cpmac_global.virtual_device[device].vid = vid;
        }
        switch_config->port[port].vid = vid;
        switch_config->port[port].keep_tag_outgoing = 0;
        /*--- DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, ---*/ 
                    /*--- vid, vid, switch_config->map_vid_to_port[vid]); ---*/
        first_port = 0;
    }
    switch_config->port[switch_config->cpu_port].keep_tag_outgoing = 1;
}


/*------------------------------------------------------------------------------------------*\
 * Statistics for ADM6996 switches                                                          *
\*------------------------------------------------------------------------------------------*/
void cpphy_adm_update_hw_status(phy_number_t phy_number, struct net_device_stats *stats) {
    stats->collisions +=   ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT0)
                         + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT1)
                         + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT2)
                         + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT3)
                         + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT4)
                         + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_COLLISIONCNT5);
    stats->rx_errors +=   ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT0)
                        + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT1)
                        + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT2)
                        + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT3)
                        + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT4)
                        + ADM_GET_SERIAL_REG(phy_number, REG_ADM_LC_ERRCNT5);
    /* unfortunately switch has no distinction for rx/tx errors */
    stats->tx_errors = stats->rx_errors;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t adm_add_port_to_wan(phy_number_t   phy_number, 
                                unsigned char  port, 
                                unsigned short vid) {
    unsigned int group, found = 12345;
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config = &mdio->switch_config;
    unsigned char wanport = switch_config->wanport;
    unsigned short tagged_portset;

    /* Check port */
    if(port > 3) {
        DEB_ERR("[%s] Illegal port %u given\n", __FUNCTION__, port);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    /* This function is only intended for a kind of ATA mode */
    if(wanport == 0xff) {
        DEB_ERR("[%s] No WAN port defined!\n", __FUNCTION__);
        return CPMAC_ERR_ILL_CONTROL;
    }
    /* Find group for this VID */
    for(group = 0; group < switch_config->max_vid_groups; group++) {
        if(!switch_config->vidgroup[group].used) 
            continue;
        /* VID == 0 => Use first VLAN group that includes the WAN port */
        if((vid == 0) && (switch_config->vidgroup[group].portset & (1 << wanport))) {
            vid = switch_config->vidgroup[group].vid & 0xfff; /* & 0xfff for Klocwork */
        }
        if(switch_config->vidgroup[group].vid != vid) 
            continue;
        found = group;
        DEB_TRC("[%s] Found group %u for VID %u\n", __FUNCTION__, group, vid);
        break;
    }
    if(found == 12345) {
        DEB_ERR("[%s] Unknown VID %u given!\n", __FUNCTION__, vid);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }

    assert(mdio->f->config_vlan_group);
    /* Remove port from generic ethernet VLAN */
    for(group = 0; group < switch_config->max_vid_groups; group++) {
        unsigned int bit, count = 0;

        /* Only valid groups are interesting */
        if(!switch_config->vidgroup[group].used) 
            continue;

        /* Group should include port and exclude wanport */
        if(   !(switch_config->vidgroup[group].portset & (1 << port))
           ||  (switch_config->vidgroup[group].portset & (1 << wanport))) {
            continue;
        }

        /* Group should include more than two ports */
        for(bit = 0; bit < 16; bit++) {
            if(switch_config->vidgroup[group].portset & (1 << port))
                count++;
        }
        if(count < 3)
            continue;

        /* Remove port from portmasks */
        switch_config->vidgroup[group].portset  &= ~(1 << port);
        tagged_portset =   switch_config->vidgroup[group].portset 
                         & (  (1 << switch_config->cpu_port)
                            | (switch_config->wanport_keeptags ? (1 << switch_config->wanport) : 0));
        mdio->f->config_vlan_group(phy_number, switch_config->vidgroup[group].vid,
                                   switch_config->vidgroup[group].portset, 
                                   tagged_portset,
                                   switch_config->vidgroup[group].port_in, 
                                   switch_config->vidgroup[group].FID, 0);
    }

    /* Add port to given VID */
    switch_config->vidgroup[found].portset |= 1 << port;
    tagged_portset =   switch_config->vidgroup[found].portset 
                     & (  (1 << switch_config->cpu_port)
                        | (switch_config->wanport_keeptags ? (1 << switch_config->wanport) : 0));
    mdio->f->config_vlan_group(phy_number, switch_config->vidgroup[found].vid,
                               switch_config->vidgroup[found].portset, 
                               tagged_portset,
                               switch_config->vidgroup[found].port_in, 
                               switch_config->vidgroup[found].FID, 0);

    /* Change default VID for the given port */
    switch_config->port[port].vid = vid;
    switch_config->port[port].keep_tag_outgoing = 0;
    DEB_TRC("[%s] Setting default VID %u for port %u\n", __FUNCTION__, vid, port);
    adm_tantos_config_ports(phy_number);

    return CPMAC_ERR_NOERR;
}
#endif /*--- #if defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_AR9)
void adm_tantos_ar9_vlan_clear(phy_number_t phy_number __attribute__ ((unused))) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    unsigned short group;
    ifx_ar9_eth_vlan_fltx_t filter;

    filter.Register = 0;
    filter.Bits.M = 0x7;
    filter.Bits.VID = 1;

    mdio->switch_config.enable_vlan = 0;
    for(group = 0; group < mdio->switch_config.max_vid_groups; group++) {
        IFX_REG_W32(filter.Register, IFX_AR9_ETH_VLAN_FLT0 + group);
        DEB_INFOTRC("[%s] Clearing group %u\n", __FUNCTION__, group);
    }
};


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN group for TANTOS AR9                                                      *
\*------------------------------------------------------------------------------------------*/
void adm_tantos_ar9_config_vlan_group(phy_number_t    phy_number,
                                      unsigned short  vid,
                                      unsigned short  portset,
                                      unsigned short  tagged_portset,
                                      unsigned char   port,
                                      unsigned char   FID,
                                      unsigned char   use_as_default) {
    unsigned short group;
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    ifx_ar9_eth_vlan_fltx_t filter;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    group = cpphy_tantos_get_vid_group(mdio);
    assert(group < 16); /* Tantos has 16 VID groups */
    switch_config->vidgroup[group].vid = vid;
    switch_config->vidgroup[group].portset = portset;
    switch_config->vidgroup[group].port_in = port;
    switch_config->vidgroup[group].FID = FID;
    switch_config->map_vid_to_group[vid] = group;

    filter.Bits.VV = 1;
    filter.Bits.FID = FID;
    filter.Bits.VID = vid;
    filter.Bits.M = portset;
    filter.Bits.TM = tagged_portset;

    IFX_REG_W32(filter.Register, IFX_AR9_ETH_VLAN_FLT0 + group);

    DEB_INFOTRC("[%s] Assign VLAN group %#x: VID %#x (%u) FID %u target %#x tagged %#x port_in %u\n", 
                __FUNCTION__,
                group, vid, vid, FID, portset, tagged_portset, port);

    /* Set the default VID */
    if(use_as_default) {
        ifx_ar9_eth_px_vlan_t reg;
        reg.Register = IFX_REG_R32(IFX_AR9_ETH_P0_VLAN + port);
        reg.Bits.PVID = mdio->switch_status.port[port].vid;
        IFX_REG_W32(reg.Register, IFX_AR9_ETH_P0_VLAN + port);
        DEB_INFOTRC("[%s] Mapping VID %#x (%u) to port %u\n", __FUNCTION__, vid, vid, port);
    }
}


/*------------------------------------------------------------------------------------------*\
 * Configure ports on the AR9 Tantos switch                                                 *
\*------------------------------------------------------------------------------------------*/
void adm_tantos_ar9_config_ports(phy_number_t phy_number) {
    cpphy_mdio_t *mdio = &cpmac_global.instance[0].mdio; /* FIXME */
    t_cpphy_switch_config *switch_config = &mdio->switch_config;
    unsigned int port;
    ifx_ar9_eth_px_vlan_t reg;

    if(!(cpmac_global.phy[phy_number].Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    for(port = 0; port < switch_config->ports; port++) {
        reg.Register = IFX_REG_R32(IFX_AR9_ETH_P0_CTL + port);
        reg.Register &= ~PX_CTL_BYPASS;
        IFX_REG_W32(reg.Register, IFX_AR9_ETH_P0_CTL + port);

        /* Set the default VID */
        reg.Register = IFX_REG_R32(IFX_AR9_ETH_P0_VLAN + port);
        reg.Bits.TBVE = 1;
        reg.Bits.PVID = mdio->switch_config.port[port].vid;
        reg.Bits.DVPM = mdio->switch_config.port[port].port_vlan_mask;
        IFX_REG_W32(reg.Register, IFX_AR9_ETH_P0_VLAN + port);
        DEB_INFOTRC("Configure port %u with VID %#x %stagged\n",
                    port,
                    mdio->switch_config.port[port].vid,
                    mdio->switch_config.port[port].keep_tag_outgoing ? "" : "un");
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
void adm_switch_port_power_tantos_ar9(cpphy_mdio_t *mdio, 
                                      unsigned char port, 
                                      unsigned char power_on) {
    unsigned short value;

    assert(port < AVM_CPMAC_MAX_PORTS); /* To ease Klocwork checking */

    /* TODO Power down Tantos ports */
    /*--- value =   ADM_PHY_CONTROL_DPLX ---*/
            /*--- | ADM_PHY_CONTROL_ANEN ---*/
            /*--- | ADM_PHY_CONTROL_SPEED_LSB ---*/
            /*--- | (power_on ? ADM_PHY_CONTROL_RST : ADM_PHY_CONTROL_PDN); ---*/
    /*--- ADM_TANTOS_PHY_PUT(mdio, port, tantos_phys->CR, value); ---*/
}
#endif /*--- #if 0 ---*/
#endif /*--- #if defined(CONFIG_AR9) ---*/


