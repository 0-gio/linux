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

/*------------------------------------------------------------------------------------------*\
 * Address Resolution
\*------------------------------------------------------------------------------------------*/

#include <linux/skbuff.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif /*--- #if defined(CONFIG_AVM_POWER) ---*/

#if !defined(CONFIG_NETCHIP_AR8216)
#define CONFIG_NETCHIP_AR8216
#endif
#include <linux/avm_event.h>
#include <linux/ar_reg.h>
#include <linux/etherdevice.h>

#include "cpmac_if.h"
#include "cpmac_const.h"
#include "cpmac_debug.h"
#include "cpmac_main.h"
#include "cpphy_types.h"
#include "cpphy_ar8216.h"
#include "cpphy_mdio.h"
#include "cpphy_mgmt.h"
#include "cpphy_cppi.h"
#include "cpmac_fusiv_if.h"

#if defined(CONFIG_IP_MULTICAST_FASTFORWARD)
extern struct mcfw_netdriver *cpmac_mcfw_netdrv;
extern int cpmac_mcfw_sourceid;
#endif /*--- #if defined(CONFIG_IP_MULTICAST_FASTFORWARD) ---*/

struct _address_resolution_table {
    volatile struct _address_resolution_table *prev;
    volatile struct _address_resolution_table *next;
    unsigned char mac[ETH_ALEN];
    unsigned char port;   /*--- 0 CPU, 1-4 PHY Port ---*/
    unsigned char status; /*--- AR entry status */
    unsigned char update;
    unsigned int  access_count;
    unsigned long last_access;  /*--- in jiffies ---*/
};

static unsigned int resort_wait = CPMAC_AR_RESORT_WAIT;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
volatile struct _address_resolution_table *ar_table_first = NULL;
volatile struct _address_resolution_table *ar_table_last  = NULL;

volatile struct sk_buff *ar_waiting_skb_first = NULL;
volatile struct sk_buff *ar_waiting_skb_last  = NULL;

spinlock_t ar8216_spinlock;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
long ar8216_lock(void) {
    long flags;
    spin_lock_irqsave(&ar8216_spinlock, flags);
    return flags;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_unlock(long flags) {
	spin_unlock_irqrestore(&ar8216_spinlock, flags);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _address_resolution_table *ar8216_get_ar_entry(unsigned char *mac) {
    struct _address_resolution_table *A = (struct _address_resolution_table *) ar_table_first;

    /*--- DEB_TRC("[%s] Find %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__, ---*/
            /*--- mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]); ---*/

    while(A) {
        /*--- DEB_TRC("[%s]     compare to %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__, ---*/
                /*--- A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5]); ---*/
        if(!memcmp(A->mac, mac, ETH_ALEN)) {
            /*--- DEB_TRC("[%s]        found.\n", __FUNCTION__); ---*/
            A->access_count++;
            return A;
        }
        A = (struct _address_resolution_table *) A->next;
    }
    return NULL;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ar8216_ar_enqueue_mac(struct _address_resolution_table *A) {
    long flags = ar8216_lock();
    A->prev = ar_table_last;
    if(ar_table_last == NULL) {
        ar_table_first = A;
    } else {
        ar_table_last->next = A;
    }
    ar_table_last = A;
    ar8216_unlock(flags);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_free_ar_entry(struct _address_resolution_table *A) {
    long flags;

    DEB_TEST("[%s] erase %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
             A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5]);
    flags = ar8216_lock();
    if(A->prev) {
        A->prev->next = A->next;
    } else {
        ar_table_first = A->next;
    }

    if(A->next) {
        A->next->prev = A->prev;
    } else {
        ar_table_last = A->prev;
    }
    ar8216_unlock(flags);
    kfree(A);
}


/*------------------------------------------------------------------------------------------*\
 * Check the port associated with the MAC address of the skb.                               *
 * Return the port number on success.                                                       *
 * Return 100 on failure and enqueue the packet for later delivery, when the MAC address is *
 * known.                                                                                   *
\*------------------------------------------------------------------------------------------*/
unsigned int ar8216_get_phy_port(cpphy_mdio_t *mdio, struct sk_buff *skb) {
    struct _address_resolution_table *A;
    unsigned char *src_mac = (skb->mac.raw ? skb->mac.raw : skb->data) + ETH_ALEN;
    
    A = ar8216_get_ar_entry(src_mac);
    if(A == NULL) {
        DEB_TEST("[%s] must enqueue %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
                 src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
        if(!is_valid_ether_addr(src_mac)) {
            DEB_WARN("[%s] Illegal source address %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
                     src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
            dev_kfree_skb_any(skb);
            return 100;
        }
        skb->next = NULL;
        skb->prev = (struct sk_buff *) ar_waiting_skb_last;
        if(ar_waiting_skb_last == NULL) {
            ar_waiting_skb_first = skb;
        }
        ar_waiting_skb_last = skb;

        cpphy_mgmt_work_schedule(mdio, CPMAC_WORK_UPDATE_MAC_TABLE, 0);

        return 100;
    }
    A->last_access = jiffies;
    skb->uniq_id &= ~(0xFF << 24);
    skb->uniq_id |= (A->port) << 24;
    return (unsigned int) A->port;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_process_queue(cpphy_mdio_t *mdio) {
    struct sk_buff *queue = (struct sk_buff *) ar_waiting_skb_first;
    struct sk_buff *skb = NULL;
    unsigned int port;

    ar_waiting_skb_first = NULL;
    ar_waiting_skb_last = NULL;

    mdio->run_ar_queue_without_removal_counter++;
    while(queue) {
        unsigned char *src_mac;
        skb = queue;
        src_mac = (skb->mac.raw ? skb->mac.raw : skb->data) + ETH_ALEN;
        queue = queue->next;
        DEB_INFOTRC("[%s] %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
                    src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
        assert(mdio->f->get_phy_port);
        port = mdio->f->get_phy_port(mdio, skb);
        if(port != 100) {
            mdio->run_ar_queue_without_removal_counter = 0;
#           if !defined(CONFIG_FUSIV_VX180)
            cpmac_if_data_from_phy(mdio->cpmac_priv, skb, skb->len);
#           else /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
            /*--- cpmac_fusiv_rx_final(skb); ---*/
            cpmac_fusiv_if_rx(skb);
#           endif /*--- #else ---*/ /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
        }
    }
    /* Check, whether the queue gets run too often without packet removal */
    if((ar_waiting_skb_first != NULL) && (mdio->run_ar_queue_without_removal_counter > 2)) {
        struct _address_resolution_table *A;
        unsigned char *src_mac = (ar_waiting_skb_first->mac.raw ? ar_waiting_skb_first->mac.raw : ar_waiting_skb_first->data) + ETH_ALEN;
        DEB_ERR("[%s] Got run %u times without packet removal! (First MAC %02x:%02x:%02x:%02x:%02x:%02x)\n", __FUNCTION__,
                mdio->run_ar_queue_without_removal_counter,
                src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
        A = kzalloc(sizeof(struct _address_resolution_table), GFP_KERNEL);
        if(A != NULL) {
            memcpy(A->mac, src_mac, ETH_ALEN);
            DEB_INFOTRC("[%s] create %02x:%02x:%02x:%02x:%02x:%02x fake\n", __FUNCTION__,
                        A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5]);
            A->update = CPMAC_ARL_UPDATE_COUNTER;
            A->port = 0;
            A->last_access = jiffies;

            ar8216_ar_enqueue_mac(A);
            ar8216_process_queue(mdio);
        }
    }

#   if !defined(CONFIG_FUSIV_VX180)
    cpphy_cppi_rx_dma_restart(mdio->cpmac_priv->cppi);
#   else /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
#   endif /*--- #else ---*/ /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_print_table(cpphy_mdio_t *mdio) {
    struct _address_resolution_table *A = (struct _address_resolution_table *) ar_table_first;

    VARIABLE_NOT_NEEDED(mdio);

    while(A) {
        DEB_TRC("[%s] %02x:%02x:%02x:%02x:%02x:%02x port %#x; %u x accessed\n", __FUNCTION__,
                A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5], 
                A->port, A->access_count);

        /*--- DEB_TRC("[%s]     %s\n", __FUNCTION__ , ---*/
                /*--- (A->status == 0) ? "Entry empty" : ---*/
                /*--- (A->status == 1) ? "Entry valid + static" : ---*/
                /*--- (A->status == 2) ? "Entry valid + access since last learning/aging: yes" : ---*/
                /*--- (A->status == 3) ? "Entry valid + access since last learning/aging: no" : "unknown" ---*/
               /*--- ); ---*/
        A = (struct _address_resolution_table *) A->next;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8316_print_table(cpphy_mdio_t *mdio) {
    struct _address_resolution_table *A = (struct _address_resolution_table *) ar_table_first;

    VARIABLE_NOT_NEEDED(mdio);

    DEB_SUPPORT("MAC table: (jiffies now: %lu)\n", jiffies);
    while(A) {
        DEB_SUPPORT("    %02x:%02x:%02x:%02x:%02x:%02x port %#x; %u x accessed (last at %lu); update = %u\n",
                    A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5], 
                    A->port, 
                    A->access_count,
                    A->last_access,
                    A->update);

        A = (struct _address_resolution_table *) A->next;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_ar_resort_entries(cpphy_mdio_t *mdio) {
    struct _address_resolution_table *A, *B;
    long flags;

    VARIABLE_NOT_NEEDED(mdio); /* TODO This should be made local */

    /* Move through the list from the end to the front, to allow entries with big access */
    /* counts to move fast to the front.                                                 */
    A = (struct _address_resolution_table *) ar_table_last;
    while(A) {
        if(A->prev) {
            if(A->access_count > A->prev->access_count) {
                B = (struct _address_resolution_table *) A->prev;

                flags = ar8216_lock();
                A->prev = B->prev;
                if(A->prev)
                    A->prev->next = A;

                B->next = A->next;
                if(B->next)
                    B->next->prev = B;

                B->prev = A;
                A->next = B;

                if(A == (struct _address_resolution_table *) ar_table_last) {
                    ar_table_last = B;
                }
                A = B;
                ar8216_unlock(flags);
            }
        } else {
            ar_table_first = A;
        }
        if(A->access_count) {
            /* If the entry got accessed, assure its prolonged existence */
            A->update = CPMAC_ARL_UPDATE_COUNTER;
            A->access_count >>= 1;
        }
        A = (struct _address_resolution_table *) A->prev;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long ar8216_ar_work_item(cpphy_mdio_t *mdio) {
    int new;
    unsigned int AR1 = 0, AR2, AR3;
    unsigned char mac[6];
    struct _address_resolution_table *A;
    long flags;

    if(mdio->global_power != CPPHY_POWER_GLOBAL_NONE) {
        DEB_INFOTRC("[%s] Waiting for global power settings to settle.\n", __FUNCTION__);
        return CPMAC_ARL_UPDATE_INTERVAL;
    }

    for( ; ; ) {
        do {
            AR1 = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_1) & AR_1_AT_BUSY;
        } while(AR1);

        ar8216_mdio_write16(mdio, AR8216_GLOBAL_AR_1, 0
            | AR_1_AT_BUSY 
            | AR_1_AT_FUNC_VALUE(6)
            | AR_1_AT_PORT_NUM_VALUE(0)
            );

        AR1 = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_1);
        AR2 = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_2);
        AR3 = ar8216_mdio_read32(mdio, AR8216_GLOBAL_AR_3);
        
        /* No more entries? */
        if((AR2 == 0) && (((AR1 >> AR_1_AT_ADDR_BYTE5_SHIFT) & 0xffff) == 0) && (AR3 == 0)) {
            break;
        }
        /*--- if((AR3 & AR_3_AT_STATUS_MASK) == AR_3_AT_STATUS_VALUE(0)) { ---*/
            /* Emtpy entry */
            /*--- continue; ---*/
        /*--- } ---*/
        mac[0] = (AR2 & AR_2_AT_ADDR_BYTE0_MASK) >> AR_2_AT_ADDR_BYTE0_SHIFT;
        mac[1] = (AR2 & AR_2_AT_ADDR_BYTE1_MASK) >> AR_2_AT_ADDR_BYTE1_SHIFT;
        mac[2] = (AR2 & AR_2_AT_ADDR_BYTE2_MASK) >> AR_2_AT_ADDR_BYTE2_SHIFT;
        mac[3] = (AR2 & AR_2_AT_ADDR_BYTE3_MASK) >> AR_2_AT_ADDR_BYTE3_SHIFT;
        mac[4] = (AR1 & AR_1_AT_ADDR_BYTE4_MASK) >> AR_1_AT_ADDR_BYTE4_SHIFT;
        mac[5] = (AR1 & AR_1_AT_ADDR_BYTE5_MASK) >> AR_1_AT_ADDR_BYTE5_SHIFT;

        /*--- DEB_TEST("[%s] %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__, ---*/
				 /*--- mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]); ---*/

        new = 0;
        A = ar8216_get_ar_entry(mac);
        if(!A) {
            new = 1;
            A = kzalloc(sizeof(struct _address_resolution_table), GFP_KERNEL);
            if(A == NULL) {
                continue;
            }

            memcpy(A->mac, mac, ETH_ALEN);
            DEB_TEST("[%s] create %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
                     A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5]);
        }

        A->update = CPMAC_ARL_UPDATE_COUNTER;
        switch((AR3 & AR_3_DES_PORT_MASK) >> AR_3_DES_PORT_SHIFT) {
            case 0x01: A->port = 0; break;
            case 0x02: A->port = 1; break;
            case 0x04: A->port = 2; break;
            case 0x08: A->port = 3; break;
            case 0x10: A->port = 4; break;
            default:
                DEB_ERR("[%s] Error! Unknown port %#x (assuming CPU)\n", __FUNCTION__,
                        (AR3 & AR_3_DES_PORT_MASK) >> AR_3_DES_PORT_SHIFT);
                break;
        }
        /*--- A->status = (AR3 & AR_3_AT_STATUS_MASK) >> AR_3_AT_STATUS_SHIFT; ---*/
        /*--- if(A->status == 3) { ---*/
        A->last_access = jiffies;
        /*--- } ---*/

        if(new) {
            ar8216_ar_enqueue_mac(A);
        }

        /* Only correct for AR8216 */
        /*--- DEB_TRC("[%s] %s%s%s%s%s  \t%s\n", __FUNCTION__ , ---*/
                /*--- status & AR_3_AT_PRIORITY_EN ? " AT_PRIORITY_EN" : "", ---*/
                /*--- status & AR_3_AT_MIRROR_EN ? " AT_MIRROR_EN" : "", ---*/
                /*--- status & AR_3_SA_DROP_EN ? " SA_DROP_EN" : "", ---*/
                /*--- status & AR_3_REDIRECT_TO_CPU ? " REDIRECT_TO_CPU" : "", ---*/
                /*--- status & AR_3_COPY_TO_CPU  ? " COPY_TO_CPU " : "", ---*/
                /*--- (A->status == 0) ? "Entry empty" : ---*/
                /*--- (A->status == 1) ? "Entry valid + static" : ---*/
                /*--- (A->status == 2) ? "Entry valid + access since last learning/aging: yes" : ---*/
                /*--- (A->status == 3) ? "Entry valid + access since last learning/aging: no" : "unknown" ---*/
               /*--- ); ---*/
    } 
    A = (struct _address_resolution_table *) ar_table_first;
    while(A) {
        struct _address_resolution_table *last = A;
        /* Did an update happen? */
        A = (struct _address_resolution_table *) A->next;
        if(last->update) {
            last->update--;
        } else {
            ar8216_free_ar_entry(last);
        }
    }

    /* Check inside locking context whether we have waiting packets. If so, disable rx DMA interrupts *\
    \* and process the waiting packets.                                                               */
    flags = ar8216_lock();
    if(ar_waiting_skb_first) {
#       if !defined(CONFIG_FUSIV_VX180)
        cpphy_cppi_rx_dma_pause(mdio->cpmac_priv->cppi);
#       else /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
#       endif /*--- #else ---*/ /*--- #if !defined(CONFIG_FUSIV_VX180) ---*/
        ar8216_unlock(flags);
        ar8216_process_queue(mdio);
    } else {
        ar8216_unlock(flags);
    }

    if(resort_wait-- == 0) {
        resort_wait = CPMAC_AR_RESORT_WAIT;
        ar8216_ar_resort_entries(mdio);
    }
    return CPMAC_ARL_UPDATE_INTERVAL;
}

