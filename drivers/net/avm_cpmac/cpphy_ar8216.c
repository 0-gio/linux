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
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif /*--- #if defined(CONFIG_AVM_POWER) ---*/

#if !defined(CONFIG_NETCHIP_AR8216)
#define CONFIG_NETCHIP_AR8216
#endif
#include <asm/mips-boards/prom.h>
#include <asm/mach-ur8/hw_mdio.h>
#include <linux/avm_event.h>
#include <linux/avm_cpmac.h>
#include <linux/ar_reg.h>
#include <linux/adm_reg.h>

#include "cpmac_if.h"
#include "cpmac_const.h"
#include "cpmac_debug.h"
#include "cpphy_const.h"
#include "cpphy_types.h"
#include "cpphy_mdio.h"
#include "cpphy_adm6996.h"
#include "cpphy_ar8216.h"
#include "cpphy_mgmt.h"
#include "cpmac_fusiv_if.h"
#include "cpmac_eth.h"

/*------------------------------------------------------------------------------------------*\
 * The configuration is defined in cpphy_adm6996.c                                          *
\*------------------------------------------------------------------------------------------*/
extern cpmac_switch_configuration_t switch_configuration[CPMAC_SWITCH_CONF_MAX_PRODUCTS][CPMAC_MODE_MAX_NO];
extern spinlock_t ar8216_lock;

void test_phy0(cpphy_mdio_t *mdio, char *file, unsigned int line); /* FIXME */

/*------------------------------------------------------------------------------------------*\
 * die MDIO-Register des AR8216 sind 32bit gross, MDIO kann nur 16bit Zugriffe, d.h.
 * es muessen 2 Zugriffe stattfinden
 * zuerst wird die Registerpage ausgewaehlt, da die Registeradressen des AR8216 groesser als
 * der MDIO-Adressraum ist
\*------------------------------------------------------------------------------------------*/
unsigned int ar8216_mdio_read32(cpphy_mdio_t *mdio, unsigned short address) {
    unsigned int tmp, tmp1;
    unsigned short reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(mdio, 0x18, 0, (reg_addr >> 9) & 0x1ff);
    tmp = mdio_read(mdio, 0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F);
    /*--- DebugPrintf("[%s]: low16bit 0x%x\n", __FUNCTION__, tmp); ---*/
    tmp1 = mdio_read(mdio, 0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1);
    /*--- DebugPrintf("[%s]: high16bit 0x%x\n", __FUNCTION__, tmp1); ---*/
    return (tmp | (tmp1 << 16));
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short ar8216_mdio_read16(cpphy_mdio_t *mdio, unsigned short regadr) {
    unsigned short register_address, phy_address;

    register_address = (regadr & 0xFFFFFFFC) >> 1;
    phy_address = 0x10 | ((register_address >> 5) & 0x7);

    return mdio_read(mdio, phy_address, register_address & 0x1F);
}


/*------------------------------------------------------------------------------------------*\
 * zuerst die oberen 16bit schreiben
\*------------------------------------------------------------------------------------------*/
int ar8216_mdio_write32(cpphy_mdio_t *mdio, unsigned short address, unsigned int data) {
    unsigned short reg_addr;

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE)) {
        return -1;
    }

    reg_addr = (address & 0xfffffffc);
    mdio_write(mdio, 0x18, 0, (reg_addr >> 9) & 0x1ff);
    mdio_write(mdio, 0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1, data >> 16);
    mdio_write(mdio, 0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F, data & 0xFFFF);

    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_mdio_write16(cpphy_mdio_t *mdio, unsigned short regadr, unsigned short data) {
    unsigned short register_address, phy_address;

    register_address = (regadr & 0xFFFFFFFC) >> 1;
    phy_address = 0x10 | ((register_address >> 5) & 0x7);

    mdio_write(mdio, phy_address, register_address & 0x1F, data & 0xFFFF);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void display_ath_regs(cpphy_mdio_t *mdio, enum ath_display_regs control) {
    int regs[] = {0, 0x8, 0x10, 0x14, 0x20, 0x24, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 
                  0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x74, 0x78, 0x80, 
                  0x94, 0x98, 0xb0, 0xb4, 0xb8, 0xbc, -1}; 
    int i = 0, port, control_reg;
#   define LENGTH 256
    char string[LENGTH];

    switch(control) {
        case ATH_PORT_CONTROL:
            DEB_TEST("Port control registers (all values in hex)\n");
            DEB_TEST("          CPU port    Port 1    Port 2    Port 3    Port 4    Port 5\n");
            DEB_TEST("             0x100     0x200     0x300     0x400     0x500     0x600\n");
            for(control_reg = 0; control_reg < 0x20; control_reg += 4) {
                unsigned int length = 0;

                length += snprintf(string, LENGTH, "  (0x%02x)  ", control_reg);

                for(port = 0x100; port < 0x700; port += 0x100) {
                    length += snprintf(string + length, LENGTH - length, "%8.x  ", ar8216_mdio_read32(mdio, port + control_reg));
                }
                DEB_TEST("%s\n", string);
            }
            DEB_TEST("\n");
            break;
        case ATH_CONTROL:
            DEB_TEST("Global control registers (all values in hex)\n");
            while (regs[i] != -1) {
                DEB_TEST("  0x%2.x  %8.x\n", regs[i], ar8216_mdio_read32(mdio, regs[i]));
                i++;
            }
            DEB_TEST("\n");
            break;
        case ATH_MII:
            DEB_TEST("MII registers (all values in hex)\n");
            DEB_TEST("                      Port 1    Port 2    Port 3    Port 4    Port 5\n");
            for(i = 0; i <= 0x1D; i++) {
                if(((i > 6) && (i < 0x10)) || ((i > 0x19) && (i < 0x1C)) || (i == 0x17))
                    continue;
                DEB_TEST("  (0x%02x)            %8.x  %8.x  %8.x  %8.x  %8.x\n", 
                         i,
                         cpphy_mdio_user_access_read(mdio, i, 0),
                         cpphy_mdio_user_access_read(mdio, i, 1),
                         cpphy_mdio_user_access_read(mdio, i, 2),
                         cpphy_mdio_user_access_read(mdio, i, 3),
                         cpphy_mdio_user_access_read(mdio, i, 4)
                        );
            }
            DEB_TEST("\n");
            DEB_TEST("MDIO Debug registers\n");
            DEB_TEST("                      Port 1    Port 2    Port 3    Port 4    Port 5\n");
            for(i = 0; i < 0x13; i++) {
                if(i == 0x11)
                    continue;
                for(port = 0; port < 5; port++) {
                    cpphy_mdio_user_access_write(mdio, 0x1d, port, i);
                }
                DEB_TEST("  (0x%02x)            %8.x  %8.x  %8.x  %8.x  %8.x\n", 
                         i,
                         cpphy_mdio_user_access_read(mdio, 0x1e, 0),
                         cpphy_mdio_user_access_read(mdio, 0x1e, 1),
                         cpphy_mdio_user_access_read(mdio, 0x1e, 2),
                         cpphy_mdio_user_access_read(mdio, 0x1e, 3),
                         cpphy_mdio_user_access_read(mdio, 0x1e, 4)
                        );
                if(i == 3)
                    i = 0x10 - 1;
            }
              break;
    }
#   undef LENGTH
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void switch_dump_atheros(cpphy_mdio_t *mdio) {
    display_ath_regs(mdio, ATH_PORT_CONTROL);
    display_ath_regs(mdio, ATH_CONTROL);
    display_ath_regs(mdio, ATH_MII);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_softreset(cpphy_mdio_t *mdio) {
    unsigned int tmp = (1<<31);

    DEB_TRC("[%s] softreset switch\n", __FUNCTION__);
    ar8216_mdio_write32(mdio, AR8216_GLOBAL_DEVICE_ID, tmp);
    mdelay(200);

    while (tmp & (1<<31)) {
        tmp = ar8216_mdio_read32(mdio, AR8216_GLOBAL_DEVICE_ID);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_read_address_resolution_table(cpphy_mdio_t *mdio) {
    int this;
    int count = -1;
    int status, status1;

    status = ar8216_mdio_read16(mdio, 0x15);
    DEB_TRC("[%s] rxerrors %d\n", __FUNCTION__, status);
    status1 = 0;

    for(  ; ; ) {
        count++;
        do {
            status = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_1) & AR_1_AT_BUSY;
            if(status) printk("[%s]", __FUNCTION__);
        } while(status);
        ar8216_mdio_write16(mdio, 
                            AR8216_GLOBAL_AR_1,
                            0 | AR_1_AT_BUSY 
                              | AR_1_AT_FUNC_VALUE(6)
                              | AR_1_AT_PORT_NUM_VALUE(0)
                           );

        status1 = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_1);
        this = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_2);
        status = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_3);

        if(this == 0) {
            DEB_TRC("[%s] index %d: empty\n", __FUNCTION__, count);
            break;
        }
        /*--- break; ---*/

        DEB_INFOTRC("[%s] index %d: %02x:%02x:",
                    __FUNCTION__,
                    count,
                    (this >> 24) & 0xFF,
                    (this >> 16) & 0xFF);
        DEB_INFOTRC("[%s] %02x:%02x:%02x:%02x ",
                    __FUNCTION__,
                    (this >> 8) & 0xFF,
                    (this >> 0) & 0xFF,
                    (status1 >> AR_1_AT_ADDR_BYTE4_SHIFT) & 0xFF,
                    (status1 >> AR_1_AT_ADDR_BYTE5_SHIFT) & 0xFF);
        DEB_INFOTRC("[%s] %s%s%s%s%s \n\tStatus: %s DES 0x%x\n" , 
                    __FUNCTION__,
                    status & AR_3_AT_PRIORITY_EN ? " AT_PRIORITY_EN" : "",
                    status & AR_3_AT_MIRROR_EN ? " AT_MIRROR_EN" : "",
                    status & AR_3_SA_DROP_EN ? " SA_DROP_EN" : "",
                    status & AR_3_REDIRECT_TO_CPU ? " REDIRECT_TO_CPU" : "",
                    status & AR_3_COPY_TO_CPU  ? " COPY_TO_CPU " : "",
                    (status & AR_3_AT_STATUS_MASK) == AR_3_AT_STATUS_VALUE(0) ? "entry is empty" :
                    (status & AR_3_AT_STATUS_MASK) == AR_3_AT_STATUS_VALUE(1) ? "entry is static und valid" :
                    (status & AR_3_AT_STATUS_MASK) == AR_3_AT_STATUS_VALUE(2) ? "entry is valid and has been accessed since the last aging process" :
                    (status & AR_3_AT_STATUS_MASK) == AR_3_AT_STATUS_VALUE(3) ? "entry is valid and has not been accessed since the last aging process" : "unknown",
                    (status & AR_3_DES_PORT_MASK) >> AR_3_DES_PORT_SHIFT);
    } 
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void add_port_to_vlan_vid(cpphy_mdio_t *mdio,
                          unsigned int port, 
                          unsigned int vid, 
                          unsigned int mem_mask) {
    /*--- unsigned int cpu_port = port == 0 ? 1 : 0; ---*/
    mem_mask &= ~(1 << port);
    port++; port *= AR8216_PORT0_CONTROL_BASIS;

    ar8216_mdio_write32(mdio, port + AR8216_PORT_CONTROL_OFFSET,  0
            | ATH_PORT_CTRL_LEARN_EN
            /*--- | ATH_PORT_CTRL_IGMP_MLD_EN ---*/
            /*--- | (cpu_port ? ATH_PORT_CTRL_HEAD_EN : 0) ---*/
            | ATH_PORT_CTRL_EG_VLAN_MODE(1)
             /*--- | (cpu_port ? ATH_PORT_CTRL_EG_VLAN_MODE(2) : ATH_PORT_CTRL_EG_VLAN_MODE(1)) ---*/
            /*--- | (cpu_port ? 0 : ATH_PORT_CTRL_SINGLE_VLAN_EN) ---*/
            | ATH_PORT_CTRL_PORTSTATE_FORWARD
            );

    ar8216_mdio_write32(mdio, port + AR8216_PORT_VLAN_OFFSET, 0
            | ATH_PORT_VLAN_VID_VALUE(vid)
            | ATH_PORT_VLAN_VID_MEM_VALUE(mem_mask) 
            | ATH_PORT_VLAN_8021_QMODE_VALUE(1)
            );
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_reset_vlans(cpphy_mdio_t *mdio) {
    unsigned int status;

    do {
        status = ar8216_mdio_read32(mdio, AR8216_GLOBAL_VLAN_TABLE_1);
        if(status & VLAN_TABLE_1_VT_BUSY) {
            printk(KERN_ERR "VLAN_TABLE_1_VT_BUSY !\n");
            schedule();
        }
    } while(status & VLAN_TABLE_1_VT_BUSY);

    ar8216_mdio_write32(mdio, AR8216_GLOBAL_VLAN_TABLE_1, 0 /*--- 0x0001000a); ---*/
            | VLAN_TABLE_1_VT_FUNC_VALUE(0x1)  /*--- flush all entries ---*/
            | VLAN_TABLE_1_VT_BUSY
            /*--- | VLAN_TABLE_1_VT_FULL_VIO ---*/
            /*--- | VLAN_TABLE_1_VT_PORT_NUM_VALUE(0) ---*/
            /*--- | VLAN_TABLE_1_VID_VALUE(vid) ---*/
            /*--- | VLAN_TABLE_1_VT_PRI_VALUE(0) ---*/
            /*--- | VLAN_TABLE_1_VT_PRI_EN ---*/
            );
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void add_vlan_vid(cpphy_mdio_t *mdio, unsigned int vid, unsigned int mem_mask) {
    unsigned int status;

    do {
        status = ar8216_mdio_read32(mdio, AR8216_GLOBAL_VLAN_TABLE_1);
        if(status & VLAN_TABLE_1_VT_FULL_VIO) {
            printk(KERN_ERR "VLAN_TABLE_1_VT_FULL_VIO !\n");
            return;
        }
        if(status & VLAN_TABLE_1_VT_BUSY) {
            printk(KERN_ERR "VLAN_TABLE_1_VT_BUSY !\n");
            schedule();
        }
    } while(status & VLAN_TABLE_1_VT_BUSY);

    ar8216_mdio_write32(mdio, AR8216_GLOBAL_VLAN_TABLE_2, 0 /*--- 0x0000081f); ---*/   
            | VLAN_TABLE_2_VID_MEM_VALUE(mem_mask)
            | VLAN_TABLE_2_VT_VALID           
            );

    ar8216_mdio_write32(mdio, AR8216_GLOBAL_VLAN_TABLE_1, 0 /*--- 0x0001000a); ---*/
            | VLAN_TABLE_1_VT_FUNC_VALUE(0x2)  /*--- load entry ---*/
            | VLAN_TABLE_1_VT_BUSY
            /*--- | VLAN_TABLE_1_VT_FULL_VIO ---*/
            /*--- | VLAN_TABLE_1_VT_PORT_NUM_VALUE(0) ---*/
            | VLAN_TABLE_1_VID_VALUE(vid)
            /*--- | VLAN_TABLE_1_VT_PRI_VALUE(0) ---*/
            /*--- | VLAN_TABLE_1_VT_PRI_EN ---*/
            );
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ar_generic_init(cpphy_mdio_t *mdio) {
    unsigned int port, tmp;

    DEB_INFOTRC("[%s]\n", __FUNCTION__);

    spin_lock_init(&ar8216_lock);

    mdio->run_ar_queue_without_removal_counter = 0;

    for(port = 0; port < 5; port++) {
        cpphy_mdio_user_access_write(mdio, 
                                     AR8216_MII_AUTO_NEG_ADV, 
                                     port, 
                                     ATHR_ADVERTISE_ALL);
        cpphy_mdio_user_access_write(mdio, 
                                     AR8216_MII_CONTROL, 
                                     port, 
                                     AR8216_PHYCTRL_SW_RESET | AR8216_PHYCTRL_AUTONEG_EN);
    }

    mdelay(200);
    for(port = 1; port < 5; port++) {
        ar8216_mdio_write32(mdio, 
                            (port + 1) * 0x100 + AR8216_PORT_STATUS_OFFSET, 
                            /*--- ATH_PORT_STATUS_SPEED_100M ---*/
                            /*--- | ATH_PORT_STATUS_TXMACEN ---*/
                            /*--- | ATH_PORT_STATUS_RXMACEN ---*/
                            /*--- | ATH_PORT_STATUS_TXFLOWEN ---*/
                            /*--- | ATH_PORT_STATUS_RXFLOWEN ---*/
                            /*--- | ATH_PORT_STATUS_FULLDUPLEX ---*/
                            ATH_PORT_STATUS_LINKEN);
        ar8216_mdio_write32(mdio, 
                            (port + 1) * 0x100 + AR8216_PORT_CONTROL_OFFSET,
                            ATH_PORT_CTRL_LEARN_EN
                            | ATH_PORT_CTRL_EG_VLAN_MODE(1)
                            | ATH_PORT_CTRL_PORTSTATE_FORWARD
                            );
        /* Default VID 1, port member only CPU port */
        ar8216_mdio_write32(mdio, 
                            (port + 1) * 0x100 + AR8216_PORT_VLAN_OFFSET, 
                              ATH_PORT_VLAN_VID_VALUE(1)
                            | ATH_PORT_VLAN_VID_MEM_VALUE(1)
                           );
    }

    ar8216_mdio_write32(mdio, 0x78, 0xf0);
    ar8216_mdio_write32(mdio, 0x104, 0x6004);

    /* Disable port 5 as far as possible */
    ar8216_mdio_write32(mdio, 
                        AR8216_PORT5_CONTROL_BASIS + AR8216_PORT_STATUS_OFFSET, 
                        0);
    ar8216_mdio_write32(mdio, 
                        AR8216_PORT5_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET, 
                        ATH_PORT_CTRL_PORTSTATE_DISABLE);
    ar8216_mdio_write32(mdio, 
                        AR8216_PORT5_CONTROL_BASIS + AR8216_PORT_VLAN_OFFSET, 
                        ATH_PORT_CTRL_PORTSTATE_DISABLE);
    cpphy_mdio_user_access_write(mdio, 0x0, 4, 0xc00);

    /* Allow bigger packet size: 1526 bytes for double tagged packets */
    tmp = ar8216_mdio_read32(mdio, AR8216_GLOBAL_CONTROL);
    tmp &= 0xfffffc00;
    tmp |= 0x5f6;
    ar8216_mdio_write32(mdio, AR8216_GLOBAL_CONTROL, tmp);

    mdio->state = CPPHY_MDIO_ST_LINKED;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_ar8216_init(cpphy_mdio_t *mdio) {
    unsigned int tmp;

    ar8216_softreset(mdio);

    tmp = ar8216_mdio_read32(mdio, AR8216_GLOBAL_DEVICE_ID);
    tmp |= 0x500000;
    ar8216_mdio_write32(mdio, AR8216_GLOBAL_DEVICE_ID, (1 << 24) | tmp);  /*--- change MII-Clockphase by 180 ---*/

    ar_generic_init(mdio);

    ar8216_mdio_write32(mdio, 0x38, 0xc000050e);      /*--- undefined lt. Datenblatt ---*/

    /*--- ar8216_mdio_write32(mdio, 0x60, 0xffffffff); ---*/
    ar8216_mdio_write32(mdio, 0x60, 0x0);
    ar8216_mdio_write32(mdio, 0x64, 0xaaaaaaaa);
    ar8216_mdio_write32(mdio, 0x68, 0x55555555);    
    /*--- ar8216_mdio_write32(mdio, 0x6c, 0x0); ---*/    
    ar8216_mdio_write32(mdio, 0x6c, 0xffffffff);    
    /*--- ar8216_mdio_write32(mdio, 0x70, 0x41af); ---*/
    ar8216_mdio_write32(mdio, 0x70, 0xfa41);

    /*--- ar8216_mdio_write32(mdio, 0x78, (1 << 8)); ---*/
    
    /* Enable address table entry aging (18 * 17 seconds) */
    ar8216_mdio_write32(mdio, AR8216_GLOBAL_AR_CONTROL, AR_CONTROL_AGE_EN | AR_CONTROL_AGE_TIME(CPMAC_AR_AGE_TIME));

    /* Enable CPU port */
    ar8216_mdio_write32(mdio, 
                        AR8216_PORT0_CONTROL_BASIS,
                          ATH_PORT_STATUS_SPEED_100M
                        | ATH_PORT_STATUS_TXMACEN
                        | ATH_PORT_STATUS_RXMACEN
                        | ATH_PORT_STATUS_TXFLOWEN
                        | ATH_PORT_STATUS_RXFLOWEN
                        | ATH_PORT_STATUS_FULLDUPLEX
                        | ATH_PORT_STATUS_PHY_LINKUP
                        | ATH_PORT_STATUS_LINK_PAUSE
                        | ATH_PORT_STATUS_ASYNC_PAUSE
                       );

    ar8216_read_address_resolution_table(mdio);

    if(mdio->f->ar_work_item) {
        cpphy_mgmt_work_add(mdio, CPMAC_WORK_UPDATE_MAC_TABLE, mdio->f->ar_work_item, CPMAC_ARL_UPDATE_INTERVAL);
    } else {
        DEB_ERR("[%s] No ar_work_item found!\n", __FUNCTION__);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_ar8316_init(cpphy_mdio_t *mdio) {
    unsigned int tmp;

    ar8216_softreset(mdio);

    ar_generic_init(mdio);

    tmp = ar8216_mdio_read32(mdio, 0x108);
    tmp |= ((1<<24)|(1<<2));
    ar8216_mdio_write32(mdio, 0x108, tmp);

    /* Enable CPU port */
    ar8216_mdio_write32(mdio, 
                        AR8216_PORT0_CONTROL_BASIS,
                        ATH_PORT_STATUS_SPEED_1000M
                        | ATH_PORT_STATUS_TXMACEN
                        | ATH_PORT_STATUS_RXMACEN
                        | ATH_PORT_STATUS_TXFLOWEN
                        | ATH_PORT_STATUS_RXFLOWEN
                        | ATH_PORT_STATUS_FULLDUPLEX
                       );

    ar8216_mdio_write32(mdio, 0x2c, 0x3f003f);
    ar8216_mdio_write32(mdio, 0x8,  0x010E5B71); /*--- GMII-PHY mode ---*/

    if(mdio->f->ar_work_item) {
        cpphy_mgmt_work_add(mdio, CPMAC_WORK_UPDATE_MAC_TABLE, mdio->f->ar_work_item, CPMAC_ARL_UPDATE_INTERVAL);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ar_switch_test_link(cpphy_mdio_t *mdio, unsigned int port) {
    unsigned short status = 0, link = 0;

    if(!mdio->adm_power.port_on[port]) {
        /* Without power, the link information would be wrong */
        link = 0;
    } else {
        /* Check real time link information */
        status = cpphy_mdio_user_access_read(mdio, 0x11, port);
        link = (status & ATHR_PHY_STATUS_LINK) ? 1 : 0;
    }
    if(cpmac_global.event_data.port[port].link != link) {
        /* Link changed. Update link status */
        cpmac_global.event_data.port[port].speed100 = (((status & ATHR_PHY_STATUS_SPEED_MASK) >> ATHR_PHY_STATUS_SPEED_SHIFT) == 1) ? 1 : 0;
        cpmac_global.event_data.port[port].fullduplex = (status & ATHR_PHY_STATUS_DUPLEX) ? 1 : 0;
        mdio->event_update_needed++;
    }
    cpmac_global.event_data.port[port].link = link;

    return link;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ar_check_link_orig(cpphy_mdio_t *mdio) {
    unsigned int link_status = 0;
    unsigned int phy;

    for(phy = 0; phy < AR8216_MAX_PHYS; phy++) {
        link_status |= ar_switch_test_link(mdio, phy) << (phy + 1);
    }

    mdio->linked = link_status;

    return mdio->linked;
}

 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ar_check_link_emv(cpphy_mdio_t *mdio) {
    return mdio->linked;
}

 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_switch_port_power_on_boot_orig(cpphy_mdio_t *mdio, unsigned int portset) {
    unsigned int port;

    DEB_WARN("[%s] This will take approx. 12 seconds!\n", __FUNCTION__);
    for(port = 0; port < 5; port++) {
        if((1 << port) & portset) {
            cpphy_mdio_user_access_write(mdio, 0x0,  port, 0x3100);
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x3);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x11);
        }
    }
    /*--- ssleep(4); ---*/
    for(port = 0; port < 5; port++) {
        if((1 << port) & portset) {
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x2);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x3200);
        }
    }
    /*--- ssleep(4); ---*/
    for(port = 0; port < 5; port++) {
        if((1 << port) & portset) {
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x1);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x1d0);
        }
    }
    /*--- ssleep(4); ---*/
    for(port = 0; port < 5; port++) {
        if((1 << port) & portset) {
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x024e);
        }
    }
    ssleep(4);
    for(port = 0; port < 5; port++) {
        if((1 << port) & portset) {
            cpphy_mdio_user_access_write(mdio, 0x0,  port, 0xffff);
        }
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ar_switch_test_duplex(cpphy_mdio_t *mdio, unsigned int port) {
    unsigned short temp;

    /* Check real time duplex resolved information */
    temp = cpphy_mdio_user_access_read(mdio, 0x11, port);
    return (temp & ATHR_PHY_STATUS_SPEED_DUPLEX);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8316_switch_port_power(cpphy_mdio_t *mdio, 
                              unsigned int port, 
                              unsigned int power_on) {
    unsigned short RegData;

    DEB_TEST("[%s] %lu Port %u %s\n", __FUNCTION__, jiffies, port, power_on ? "on" : "off"); 

    RegData = cpphy_mdio_user_access_read(mdio, AR8216_MII_CONTROL, port);
    if(power_on) {
        RegData &= ~AR8216_PHYCTRL_POWERDOWN;
    } else {
        RegData |= AR8216_PHYCTRL_POWERDOWN;
    }
    cpphy_mdio_user_access_write(mdio, AR8216_MII_CONTROL, port, RegData);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_switch_port_power_orig(cpphy_mdio_t *mdio, 
                               unsigned int port, 
                               unsigned int power_on) {
    /*--- DEB_TEST("[%s] %lu Port %u %s\n", __FUNCTION__, jiffies, port, power_on ? "on" : "off"); ---*/ 
    if(power_on) {
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x124e);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x3);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x11);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x2);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x3220);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x1);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x1d0);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x024e);
        cpphy_mdio_user_access_write(mdio, 0x0,  port, 0xffff);
    } else {
        cpphy_mdio_user_access_write(mdio, 0x0,  port, 0x1200);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x124e);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x1);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x10);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x2);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x3000);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x3);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x0000);
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_boot_power_on_emv(cpphy_mdio_t *mdio) {
    unsigned int port;

    for(port = 0; port < 4; port++) {
        /* Switch on port again */
        DEB_INFOTRC("[%s] port %u: restart after CPPHY_POWER_MODE_OFF\n", __FUNCTION__, port);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x124e);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x3);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x11);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x2);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x3220);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x1);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x1d0);
        cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
        cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x024e);
        cpphy_mdio_user_access_write(mdio, 0x0,  port, 0x3100);
    }
    ssleep(4);

    for(port = 0; port < 4; port++) {
        /* Force port into CPPHY_POWER_MODE_ON_MDI_MLT3 to prevent initial 10 MBit/s links */
        DEB_INFOTRC("[%s] port %u: reset as MDI/MLT3\n", __FUNCTION__, port);
        cpphy_mdio_user_access_write(mdio, 0x14, port, 0x2c);
        cpphy_mdio_user_access_write(mdio, 0x10, port, 0x800);
        cpphy_mdio_user_access_write(mdio, 0x0, port, 0xa100);
        mdio->adm_power.port_mode[port] = CPPHY_POWER_MODE_ON_MDI_MLT3;
    }
    ssleep(2);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_switch_port_power_emv(cpphy_mdio_t *mdio, 
                              unsigned int port, 
                              cpphy_switch_powermodes_t mode) {
    unsigned short temp;

    mdio->adm_power.time_to_wait_to[port] = jiffies;

    if(mode == mdio->adm_power.port_mode[port]) {
        DEB_TEST("[%s] Mode %u already set for port %u\n", __FUNCTION__, mode, port);
        return;
    }

    switch(mode) {
        case CPPHY_POWER_MODE_OFF:
            /* TODO Check, whether this sequence works in all contexts (even in mute mode?) */
            DEB_INFOTRC("[%s] port %u: CPPHY_POWER_MODE_OFF\n", __FUNCTION__, port);
            cpphy_mdio_user_access_write(mdio, 0x0,  port, 0x1200);
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x0);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x124e);
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x1);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x10);
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x2);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x3000);
            cpphy_mdio_user_access_write(mdio, 0x1d, port, 0x3);
            cpphy_mdio_user_access_write(mdio, 0x1e, port, 0x0000);
            break;

        case CPPHY_POWER_MODE_ON_IDLE_MDI:
            DEB_INFOTRC("[%s] port %u: CPPHY_POWER_MODE_ON_IDLE_MDI\n", __FUNCTION__, port);
            cpphy_mdio_user_access_write(mdio, 0x10, port, 0x800);
            cpphy_mdio_user_access_write(mdio, 0x00, port, 0xa100);
            break;

        case CPPHY_POWER_MODE_ON:
            temp = cpphy_mdio_user_access_read(mdio, 0x11, port);
            DEB_INFO("[%s] port %u: CPPHY_POWER_MODE_ON %u MBit/s, %s duplex, MDI%s\n", __FUNCTION__, 
                     port,
                     (temp & ATHR_PHY_STATUS_SPEED_MASK) ? 100 : 10,
                     (temp & ATHR_PHY_STATUS_DUPLEX) ? "full" : "half",
                     (temp & ATHR_PHY_STATUS_MDI_CROSSOVER) ? "X" : ""
                    );
            /* If this is the first linked port, lock port 0 to MDIX */
            if(mdio->linked == 0) {
                if(port != 0) {
                    ar_switch_port_power_emv(mdio, 0, CPPHY_POWER_MODE_ON_MDIX);
                }
            }
            mdio->linked |= (1 << port);
            DEB_TEST("[%s] ports linked: %#x\n", __FUNCTION__, mdio->linked);
            if((port != 0) || (mdio->linked != (1 << 0))) {
                if(mdio->adm_power.port_mode[port] == CPPHY_POWER_MODE_ON_MDI_MLT3) {
                    cpphy_mdio_user_access_write(mdio, 0x10, port, 0x860);
                    cpphy_mdio_user_access_write(mdio, 0x0, port, 0xffff);
                }
            }
            break;

        case CPPHY_POWER_MODE_ON_MDI_MLT3:
            if(ar_switch_test_link(mdio, port)) {
                ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON);
                return;
            }
            DEB_INFOTRC("[%s] port %u: CPPHY_POWER_MODE_ON_MDI_MLT3\n", __FUNCTION__, port);
            cpphy_mdio_user_access_write(mdio, 0x14, port, 0x2c);
            cpphy_mdio_user_access_write(mdio, 0x10, port, 0x800);
            cpphy_mdio_user_access_write(mdio, 0x0, port, 0xa100);
            break;

        case CPPHY_POWER_MODE_ON_MDIX:
            if(ar_switch_test_link(mdio, port)) {
                ar_switch_port_power_emv(mdio, port, CPPHY_POWER_MODE_ON);
                return;
            }
            DEB_INFOTRC("[%s] port %u: CPPHY_POWER_MODE_ON_MDIX\n", __FUNCTION__, port);
            cpphy_mdio_user_access_write(mdio, 0x14, port, 0x2c);
            cpphy_mdio_user_access_write(mdio, 0x10, port, 0x820);
            cpphy_mdio_user_access_write(mdio, 0x0, port, 0xffff);
            break;

        case CPPHY_POWER_MODE_LINK_LOST:
            /* Do nothing */
            break;

        default:
            DEB_ERR("[%s] port %u: Illegal mode (%u)\n", __FUNCTION__, port, mode);
            return;
    }
    mdio->adm_power.port_mode[port] = mode;
}


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN on the switch                                                             *
\*------------------------------------------------------------------------------------------*/
void ar_vlan_config(cpphy_mdio_t *mdio) {
    VARIABLE_NOT_NEEDED(mdio);
#if 0 /* TODO switch configuration rewrite */
    unsigned int port, group;

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    while(VLAN_TABLE_1_VT_BUSY & ar8216_mdio_read32(mdio, AR8216_GLOBAL_VLAN_TABLE_1)) {
        DEB_TRC("[%s] VLAN table busy\n", __FUNCTION__);
        schedule();
    }
    ar8216_mdio_write32(mdio, 
                        AR8216_GLOBAL_VLAN_TABLE_1, 
                          VLAN_TABLE_1_VT_FUNC_VALUE(VLAN_TABLE_FUNC_FLUSH_ALL)
                        | VLAN_TABLE_1_VT_BUSY
                       );

    for(port = 0; port <= 5; port++) {
        unsigned int RegData;
        DEB_INFOTRC("[%s] Configure port %u with port mask %#x, vid %#x, tagging %sabled\n", __FUNCTION__,
                    port,
                    mdio->switch_status.port[port].port_vlan_mask,
                    mdio->switch_status.port[port].vid,
                    mdio->switch_status.port[port].keep_tag_outgoing ? "en" : "dis");
        ar8216_mdio_write32(mdio, 
                            0x100 * (port + 1) + AR8216_PORT_VLAN_OFFSET,
                              ((ATH_PORT_VLAN_8021_QMODE_FALLBACK << ATH_PORT_VLAN_8021_QMODE_SHIFT) & ATH_PORT_VLAN_8021_QMODE_MASK)
                            | ((mdio->switch_status.port[port].port_vlan_mask << ATH_PORT_VLAN_VID_MEM_SHIFT) & ATH_PORT_VLAN_VID_MEM_MASK)
                            | ((mdio->switch_status.port[port].vid << ATH_PORT_VLAN_VID_SHIFT) & ATH_PORT_VLAN_VID_MASK));

        RegData = ar8216_mdio_read32(mdio, (port + 1) * AR8216_PORT0_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET);
        RegData &= ~(3u << 8); /* Delete VLAN status */
        if(!mdio->switch_status.port[port].keep_tag_outgoing) {
            RegData |= ATH_PORT_CTRL_EG_VLAN_MODE(1);
        }
        ar8216_mdio_write32(mdio, (port + 1) * AR8216_PORT0_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET, RegData);
        RegData = ar8216_mdio_read32(mdio, (port + 1) * AR8216_PORT0_CONTROL_BASIS + AR8216_PORT_CONTROL_OFFSET);
        DEB_TEST("[%s] Control port %u: %#x\n", __FUNCTION__, port, RegData);
    }

    for(group = 0; group < AVM_CPMAC_MAX_VLAN_GROUPS; group++) {
        if(mdio->switch_status.vlan[group].active) {
            DEB_INFOTRC("[%s] Setting VID %#x with portmask %#x\n", __FUNCTION__, 
                        mdio->switch_status.vlan[group].VFL.Bits.VID, 
                        mdio->switch_status.vlan[group].VFH.Bits.M);
            add_vlan_vid(mdio, mdio->switch_status.vlan[group].VFL.Bits.VID, mdio->switch_status.vlan[group].VFH.Bits.M);
        }
        mdio->switch_status.vlan[group].written = 1;
    }
#endif /*--- #if 0 TODO switch configuration rewrite ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0 /*--- TODO switch configuration rewrite ---*/
static void ar_vlan_reset(cpphy_mdio_t *mdio) {
    unsigned int group, port;

    for(group = 0; group < AVM_CPMAC_MAX_VLAN_GROUPS; group++) {
        mdio->switch_status.vlan[group].written = 0;
        mdio->switch_status.vlan[group].active = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VV = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VP = 0;
        mdio->switch_status.vlan[group].VFL.Bits.VID = group + 16;
        mdio->switch_status.vlan[group].VFH.Bits.FID = 0;
        mdio->switch_status.vlan[group].VFH.Bits.TM = 0;
        mdio->switch_status.vlan[group].VFH.Bits.M = 0x3F;
    }
    for(port = 0; port <= 5; port++) {
        mdio->switch_status.port[port].written = 0;
        mdio->switch_status.port[port].vid = port + 16;
        mdio->switch_status.port[port].keep_tag_outgoing = 0;
        mdio->switch_status.port[port].port_vlan_mask = 0x3f ^ (1 << port);
        mdio->cpmac_priv->map_port_out[port] = mdio->switch_status.port[port].vid;
    }
}
#endif /*--- #if 0 TODO switch configuration rewrite ---*/

/*------------------------------------------------------------------------------------------*\
 * Reset the VLAN settings of the switch                                                    *
\*------------------------------------------------------------------------------------------*/
void ar_vlan_fbox_reset(cpphy_mdio_t *mdio) {
    VARIABLE_NOT_NEEDED(mdio);
    /* switch off VLAN */
    /* FIXME */
    /*--- ar_vlan_reset(mdio); ---*/
    /*--- ar_vlan_config(mdio); ---*/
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
    new_vid = (1 << 2); \
    for( ; ; ) { \
        new_vid += (1 << 2); \
        new_vid &= 0xfff; /* To make Klockworks happy */ \
        if(mdio->cpmac_priv->map_in[new_vid].used) \
            continue; \
        DEB_TRC("[%s] new_vid = %#x\n", __FUNCTION__, new_vid); \
        break; \
    }


#if !defined(CONFIG_FUSIV_VX180)
#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
cpmac_err_t ar_configure_cpmac(cpphy_mdio_t *mdio, struct avm_cpmac_config_struct *config) {
    unsigned short used_vid_mask = 0;
    unsigned char port, device, vid_group, used_ports = 0;
    unsigned int i, vid, devices_old;
    unsigned short new_vid; /*--- = (1 << (4 + ADM_6996_TAGSHIFT)); ---*/
    struct avm_switch_struct *status = &(mdio->switch_status);

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE)) {
        DEB_ERR("[%s] Illegal configuration for this hardware!\n", __FUNCTION__);
        return CPMAC_ERR_NO_VLAN_POSSIBLE;
    }

    /* Check plausibility */
    /* For AR8216 allow only normal and ATA mode */
    if(config->cpmac_mode > CPMAC_MODE_ATA) {
        DEB_ERR("[%s] Unknown cpmac_configuration %u\n", __FUNCTION__, config->cpmac_mode);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    assert(mdio->switch_config.cpu_port < AVM_CPMAC_MAX_PORTS);

    /* Make sure, that nothing works in parallel */
    cpphy_mgmt_work_stop(mdio);
    tasklet_disable(&mdio->cpmac_priv->tasklet);

    /* Backup device entries */
    for(i = 0; i < AVM_CPMAC_MAX_DEVS; i++) {
        mdio->switch_config.olddevs[i] = mdio->switch_config.device[i].net_device;
        mdio->switch_config.device[i].net_device = 0;
    }

    devices_old = mdio->switch_config.devices;
    mdio->switch_config.devices = mdio->switch_predefined_configs[config->cpmac_mode].number_of_devices;
    if(mdio->switch_config.devices > AVM_CPMAC_MAX_DEVS) {
        mdio->switch_config.devices = devices_old;
        DEB_ERR("[%s] Too many devices in configuration!\n", __FUNCTION__);
        tasklet_enable(&mdio->cpmac_priv->tasklet);
        cpphy_mgmt_work_start(mdio);
        return CPMAC_ERR_EXCEEDS_LIMIT;
    }
    DEB_INFO("Configure cpmac to mode %u with %u devices:\n",
             config->cpmac_mode, mdio->cpmac_priv->devices);
    for(i = 0; i < mdio->cpmac_priv->devices; i++) {
        DEB_INFO("Configure cpmac device '%s' with target_mask 0x%x\n",
                 mdio->switch_config[config->cpmac_mode].device[i].name,
                 mdio->switch_config[config->cpmac_mode].device[i].target_mask);
    }

    switch(config->cpmac_mode) {
        case CPMAC_MODE_NORMAL:
            break;
        case CPMAC_MODE_ATA:
            break;
        default:
            tasklet_enable(&mdio->cpmac_priv->tasklet);
            cpphy_mgmt_work_start(mdio);
            return CPMAC_ERR_ILL_CONTROL;
    }

    memcpy(&mdio->cpmac_config, config, sizeof(struct avm_cpmac_config_struct));

    /* More than four devices might mean problems with port addressing */
    if(mdio->cpmac_priv->devices > 4) {
        DEB_WARN("[%s] Warning: Too many devices (%u). This might cause packet loss!\n", __FUNCTION__,
                 mdio->cpmac_priv->devices);
    }

    ar_vlan_reset(mdio);

    /* Determine which ports are used and therefor need a VLAN ID */
    for(device = 0; device < mdio->cpmac_priv->devices; device++) {
        used_ports |= mdio->switch_config[config->cpmac_mode].device[device].target_mask;
    }

    /* 1: Map all VIDs to port 0
     * 2: ATA: Map port 0 to wan, ports 1-4 to eth0
     *    normal: Map port 0-4 to eth0
     * 3: ATA: Define needed VLANs for wan, define default VID for wan
     * 4: Make port VLAN maps: ATA: port 0 -> 0x1e
     *                              port 1 -> 0x01
     *                              port 2 -> 0x1d
     *                              port 3 -> 0x15
     *                              port 4 -> 0x0d
     *                         normal: port 0 -> 0x1e
     *                                 port 1 -> 0x1d
     *                                 port 2 -> 0x1b
     *                                 port 3 -> 0x17
     *                                 port 4 -> 0x0f
     */


    /* Reset VID->Port mapping */
    for(vid = 0; vid < 4096; vid++) {
        mdio->cpmac_priv->map_in[vid].port = status->cpu_port;
        mdio->cpmac_priv->map_in[vid].used = 0;
    }
    /* Normal: Map all ports to device 0 */
    /* ATA   : Map 0, 1 to device 0, 2-5 to device 1 */
    for(port = 0; port < AVM_CPMAC_MAX_PORTS; port++) {
        mdio->cpmac_priv->map_in_port_dev[port].used = (port <= 4) ? 1 : 0;
        mdio->cpmac_priv->map_in_port_dev[port].dev = 0;
        if(   (config->cpmac_mode == CPMAC_MODE_ATA)
           && (port > 1)) {
            mdio->cpmac_priv->map_in_port_dev[port].dev = 1;
        }
    }

    /* Do we have predefined VLAN IDs? */
    if(config->wan_vlan_number) {
        device = 0; /* Hardcode wan device for the moment */
        for(i = 0; i < config->wan_vlan_number; i++) {
            vid = config->wan_vlan_id[i];
            find_unused_vlan_old(); /* sets vid_group */

            status->vlan[vid_group].VFL.Bits.VID = vid;
            mdio->cpmac_priv->map_in[vid].used = 1;
            mdio->cpmac_priv->map_in[vid].port = mdio->switch_config[config->cpmac_mode].wanport;
            status->vlan[vid_group].VFH.Bits.M = mdio->switch_config[config->cpmac_mode].device[device].target_mask;
            status->vlan[vid_group].written = 0;
            status->vlan[vid_group].active = 1;
        }
    }

    /* Tag incoming data with individual tags and deliver it to all interested ports */
    for(port = 0; port <= 4; port++) {
        if(config->cpmac_mode == CPMAC_MODE_ATA) {
            if(port == 1) {
                mdio->switch_status.port[port].port_vlan_mask = 0x3 ^ (1 << port);
            } else {
                mdio->switch_status.port[port].port_vlan_mask = 0x1d ^ (1 << port);
            }
        } else {
            mdio->switch_status.port[port].port_vlan_mask = 0x1f ^ (1 << port);
        }

        if(port < 1) { /* No outgoing tag needed */
            continue;
        }

        /* Create VLANs for port specific outgoing traffic */
        find_unused_vlan_old();
        adm_get_new_vid();
        mdio->cpmac_priv->map_in[new_vid].used = 1; /* To mark VID as used */
        status->port[port].vid = new_vid;
        status->port[port].written = 0;
        status->vlan[vid_group].VFL.Bits.VID = new_vid;
        status->vlan[vid_group].VFH.Bits.M = (1 << port);
        status->vlan[vid_group].active = 1;
        status->vlan[vid_group].written = 0;
        mdio->cpmac_priv->map_port_out[port] = status->vlan[vid_group].VFL.Bits.VID;
        DEB_INFOTRC("Configure outgoing port %u: group %u, VID %#x\n", port, vid_group, new_vid);
    }

    status->port[status->cpu_port].keep_tag_outgoing = 0;
    status->port[status->cpu_port].written = 0;

    mdio->cpmac_priv->wanport = mdio->switch_config[config->cpmac_mode].wanport;
    mdio->cpmac_priv->wanport_keeptags = 0;
    mdio->wan_tagging_enable = 0;
    if(config->wan_vlan_number) {
        assert(mdio->cpmac_priv->wanport < AVM_CPMAC_MAX_PORTS);
        status->port[mdio->cpmac_priv->wanport].keep_tag_outgoing = 1;
        status->port[status->cpu_port].keep_tag_outgoing = 1;
        mdio->cpmac_priv->wanport_keeptags = 1;
        mdio->wan_tagging_enable = 1;
        DEB_INFOTRC("[%s] Configure: Keep tags on wanport\n", __FUNCTION__);
    }

#   ifdef CONFIG_IP_MULTICAST_FASTFORWARD
    for(vid_group = 0; vid_group < AVM_CPMAC_MAX_VLAN_GROUPS; vid_group++) {
        mcfw_portset *setp = &mdio->cpmac_priv->map_vid_portset[vid_group];
        mcfw_portset_reset(setp);
        for(port = 0; port < 4; port++) {
            if(port == mdio->cpmac_priv->wanport) {
                continue;
            }
            if((1 << port) & status->vlan[vid_group].VFH.Bits.M) {
                mcfw_portset_port_add(setp, port);
            }
        }
    }
#   endif

    /* Now register the devices with the corresponding VIDs */
    /* Register eth0 */
    device = (config->cpmac_mode == CPMAC_MODE_ATA) ? 1 : 0;
    mdio->cpmac_priv->devs[device] = find_or_register_device(
            mdio->switch_config[config->cpmac_mode].device[device].name,
            mdio->cpmac_priv,
            0);
    mdio->cpmac_priv->dev_ports[device] = mdio->switch_config[config->cpmac_mode].device[device].target_mask;

    /* Register wan, if necessary */
    if(config->cpmac_mode == CPMAC_MODE_ATA) {
        device = 0;
        find_unused_vlan_old();
        adm_get_new_vid();
        mdio->cpmac_priv->map_in[new_vid].used = 1; /* To mark VID as used */
        status->vlan[vid_group].VFL.Bits.VID = new_vid;
        status->vlan[vid_group].active = 1;
        status->vlan[vid_group].written = 0;
        status->vlan[vid_group].VFH.Bits.M = mdio->switch_config[config->cpmac_mode].device[device].target_mask;
        mdio->cpmac_priv->devs[device] = find_or_register_device(
                mdio->switch_config[config->cpmac_mode].device[device].name,
                mdio->cpmac_priv,
                new_vid);
        assert(mdio->cpmac_priv->devs[device] != NULL);
        mdio->cpmac_priv->dev_ports[device] = mdio->switch_config[config->cpmac_mode].device[device].target_mask;
    }

    for(i = 0; i < AVM_CPMAC_MAX_DEVS; i++) {
        struct net_device *dev = mdio->cpmac_priv->olddevs[i];
        if(dev) {
            DEB_INFO("Unregister %s\n", dev->name);
            mdio->cpmac_priv->olddevs[i] = 0;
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
        port = mdio->cpmac_priv->map_in[vid].port;
        assert(port < AVM_CPMAC_MAX_PORTS);
        devoffset = mdio->cpmac_priv->map_in_port_dev[port].dev;
        assert(devoffset < AVM_CPMAC_MAX_DEVS); /* To ease Klocwork checking */
        dev = mdio->cpmac_priv->map_in_port_dev[port].used ? mdio->cpmac_priv->devs[devoffset]
                                                 : NULL;
        dev = dev; /* Avoid warning, if DEB_TRC is defined to an empty command */
        DEB_INFOTRC("Configure: VID group %#x with VID %#x mapped to port %u attached to %s\n",
                    vid_group,
                    vid,
                    mdio->cpmac_priv->map_in[vid].port,
                    dev ? dev->name : "no device");
    }

    ar_vlan_config(mdio);
    /*--- switch_dump(mdio); ---*/

    /* Special treatment for fifth to seventh port */ /* TODO Is there a cleaner way for this? */
    assert(mdio->switch_ports <= AVM_CPMAC_MAX_PORTS);
    for(port = 4; port < mdio->switch_ports; port++) {
        if(used_ports & (1 << port)) {
            mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_ON;
        } else {
            mdio->adm_power.setup.mode[port] = ADM_PHY_POWER_OFF;
        }
    }
    tasklet_enable(&mdio->cpmac_priv->tasklet);
    cpphy_mgmt_work_start(mdio);
    cpphy_mgmt_global_power_set(mdio, CPPHY_POWER_GLOBAL_ON);

    return CPMAC_ERR_NOERR;
}
#endif /*--- #if 0 ---*/
#endif /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_vlan_table_wait(cpphy_mdio_t *mdio) {
    while(VLAN_TABLE_1_VT_BUSY & ar8216_mdio_read32(mdio, AR8216_GLOBAL_VLAN_TABLE_1)) {
        DEB_TRC("[%s] VLAN table busy\n", __FUNCTION__);
        schedule();
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_vlan_clear(cpphy_mdio_t *mdio) {
    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    ar_vlan_table_wait(mdio);
    ar8216_mdio_write32(mdio, 
                        AR8216_GLOBAL_VLAN_TABLE_1, 
                          VLAN_TABLE_1_VT_FUNC_VALUE(VLAN_TABLE_FUNC_FLUSH_ALL)
                        | VLAN_TABLE_1_VT_BUSY
                       );
}


/*------------------------------------------------------------------------------------------*\
 * Configure VLAN on the switch                                                             *
\*------------------------------------------------------------------------------------------*/
void ar_config_vlan_group(cpphy_mdio_t   *mdio,
                          unsigned short  vid,
                          unsigned short  portset,
                          unsigned short  port,
                          unsigned int    use_as_default) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid_group;
    VARIABLE_NOT_NEEDED(use_as_default);

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    vid_group = cpphy_ar_get_vid_group(mdio);

    /*--- switch_config->map_vid_to_port[vid] = port; ---*/
    switch_config->map_vid_to_group[vid] = vid_group;
    assert(vid_group < 4097);
    switch_config->vidgroup[vid_group].port_in = port;
    switch_config->vidgroup[vid_group].vid = vid;
    switch_config->vidgroup[vid_group].portset = portset;
    add_vlan_vid(mdio, vid, portset);
    switch_config->map_portset_out[portset] = vid;

    DEB_INFOTRC("[%s] Setting VID %#x with portmask %#x\n", __FUNCTION__, vid, portset);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cpphy_ar_get_vid_group(cpphy_mdio_t *mdio) {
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


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cpphy_ar_get_new_vid(cpphy_mdio_t   *mdio,
                                    unsigned short  device) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid;

    VARIABLE_NOT_NEEDED(device);

    for(vid = 4; vid < 4096; vid++) {
        if(!cpphy_switch_check_assigned_vid(mdio, vid)) {
            switch_config->assigned_vids[switch_config->assigned_vids_count++] = vid;
            return vid;
        }
    }
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_ar_set_default_vid(cpphy_mdio_t   *mdio, 
                               unsigned short  device, 
                               unsigned short  portset) {
    t_cpphy_switch_config *switch_config  = &mdio->switch_config;
    unsigned short vid = 0, port, first_port;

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
            vid = cpphy_ar_get_new_vid(mdio, device);
            if(vid == 0) {
                DEB_ERR("[%s] Error! No unassigned VID (for default) available!\n", __FUNCTION__);
                return;
            }
            assert(mdio->f->config_vlan_group);
            DEB_INFOTRC("[%s] Setting default VID %#x for '%s' (portset %#x)\n",
                        __FUNCTION__, vid, mdio->switch_config.device[device].name, portset);
            mdio->f->config_vlan_group(mdio, vid, portset, port, first_port);
            switch_config->port[switch_config->cpu_port].vid = vid;
            switch_config->device[device].vid = vid;
        }
        switch_config->port[port].vid = vid;
        switch_config->port[port].keep_tag_outgoing = 0;
        first_port = 0;
    }
    switch_config->port[switch_config->cpu_port].keep_tag_outgoing = 1;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar_config_ports(cpphy_mdio_t *mdio) {
    t_cpphy_switch_config *switch_config = &mdio->switch_config;
    unsigned int port, RegData;

    if(!(mdio->Mode & CPPHY_SWITCH_MODE_WRITE))
        return; /*--- CPMAC_ERR_NO_VLAN_POSSIBLE; ---*/

    for(port = 0; port < switch_config->ports; port++) {
        if(!(switch_config->used_portset & (1 << port)))
            continue;
        assert(port < 7);
        if(port != switch_config->cpu_port) {
            ar8216_mdio_write32(mdio, 
                                (port + 1) * 0x100 + AR8216_PORT_STATUS_OFFSET, 
                                0
                                | ATH_PORT_STATUS_TXMACEN
                                | ATH_PORT_STATUS_RXMACEN
                                | ATH_PORT_STATUS_TXFLOWEN
                                | ATH_PORT_STATUS_RXFLOWEN
                                | ATH_PORT_STATUS_FULLDUPLEX
                                | ATH_PORT_STATUS_LINKEN);
        }
        ar8216_mdio_write32(mdio, 
                            (port + 1) * 0x100 + AR8216_PORT_CONTROL_OFFSET,
                            ATH_PORT_CTRL_LEARN_EN
                            | ATH_PORT_CTRL_EG_VLAN_MODE((switch_config->port[port].keep_tag_outgoing) ? 0 : 1)
                            | ATH_PORT_CTRL_PORTSTATE_FORWARD
                            );
        /* Current port should not be in port VLAN mask for Atheros switches */
        /* Stay clear of changing reserved bits! */
        switch_config->port[port].port_vlan_mask &= ~(1 << port);
        RegData = ar8216_mdio_read32(mdio, (port + 1) * 0x100 + AR8216_PORT_VLAN_OFFSET);
        RegData &= ~(ATH_PORT_VLAN_VID_MASK | ATH_PORT_VLAN_VID_MEM_MASK | ATH_PORT_VLAN_8021_QMODE_MASK);
        RegData |=   ATH_PORT_VLAN_VID_VALUE(switch_config->port[port].vid)
                   | ATH_PORT_VLAN_VID_MEM_VALUE(switch_config->port[port].port_vlan_mask)
                   | ATH_PORT_VLAN_8021_QMODE_VALUE(ATH_PORT_VLAN_8021_QMODE_FALLBACK);
        ar8216_mdio_write32(mdio, (port + 1) * 0x100 + AR8216_PORT_VLAN_OFFSET, RegData);
        DEB_TRC("[%s] Set port %u: %s tagging, VID %#x (%u), portset %#x\n",
                __FUNCTION__,
                port,
                switch_config->port[port].keep_tag_outgoing ? "keep" : "remove",
                switch_config->port[port].vid,
                switch_config->port[port].vid,
                switch_config->port[port].port_vlan_mask);
        DEB_TRC("[%s] Port VLAN register port %u: %#x\n",
                __FUNCTION__,
                port,
                ar8216_mdio_read32(mdio, 
                                   (port + 1) * 0x100 + AR8216_PORT_VLAN_OFFSET));
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/* FIXME */
void test_phy0(cpphy_mdio_t *mdio, char *file, unsigned int line) {
    VARIABLE_NOT_NEEDED(mdio);
    VARIABLE_NOT_NEEDED(file);
    VARIABLE_NOT_NEEDED(line);
    /*--- unsigned short value = cpphy_mdio_user_access_read(mdio, 4, 0); ---*/

    /*--- DEB_TEST("[%s] %s (%u) %#x\n", __FUNCTION__, file, line, value); ---*/
}

