/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2008,2009,2010 AVM GmbH <fritzbox_info@avm.de>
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
#include "cpmac_puma_if.h"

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
    unsigned int  access_count;
    unsigned long last_access;  /*--- in jiffies ---*/
};

static unsigned int resort_wait = CPMAC_AR_RESORT_WAIT;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
volatile struct _address_resolution_table *ar_table_first = NULL;
volatile struct _address_resolution_table *ar_table_last  = NULL;
volatile unsigned int ar_table_entries = 0;

static spinlock_t ar8216_spinlock = SPIN_LOCK_UNLOCKED;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long ar8216_lock(void) {
    unsigned long flags;
    spin_lock_irqsave(&ar8216_spinlock, flags);
    return flags;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_unlock(unsigned long flags) {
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
            A->last_access = jiffies;
            return A;
        }
        A = (struct _address_resolution_table *) A->next;
    }
    return NULL;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_free_ar_entry(struct _address_resolution_table *A) {
    long flags;

    flags = ar8216_lock();
    ar_table_entries--;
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
    DEB_TRC("[%s] erase %02x:%02x:%02x:%02x:%02x:%02x (%u entries left)\n", __FUNCTION__,
            A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5],
            ar_table_entries);
    kfree(A);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ar8216_ar_enqueue_mac(struct _address_resolution_table *A) {
    long flags = ar8216_lock();
    ar_table_entries++;
    A->next = ar_table_first;
    A->prev = NULL;
    if(ar_table_first == NULL) {
        ar_table_last = A;
    } else {
        ar_table_first->prev = A;
    }
    ar_table_first = A;
    ar8216_unlock(flags);
    if(ar_table_entries > CPMAC_ARL_MAX_AR_ENTRIES) {
        DEB_TRC("[%s] Too many AR entries. Deleting the oldest.\n", __FUNCTION__);
        ar8216_free_ar_entry((struct _address_resolution_table *) ar_table_last);
    }
}


/*------------------------------------------------------------------------------------------*\
 * Check the port associated with the MAC address of the skb.                               *
 * Return the port number on success.                                                       *
 * Return 100 on failure and enqueue the packet for later delivery, when the MAC address is *
 * known.                                                                                   *
\*------------------------------------------------------------------------------------------*/
unsigned int ar8216_get_phy_port(cpphy_mdio_t *mdio, struct sk_buff *skb) {
    struct _address_resolution_table *A;
#   if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE)
    unsigned char *src_mac = (skb_mac_header_was_set(skb) ? skb_mac_header(skb) : skb->data) + ETH_ALEN;
#   else /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
    unsigned char *src_mac = (skb->mac.raw ? skb->mac.raw : skb->data) + ETH_ALEN;
#   endif /*--- #else ---*/ /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
    
    A = ar8216_get_ar_entry(src_mac);
    if(A == NULL) {
        if(skb_queue_len(&mdio->ar_waiting_list) >= CPMAC_ARL_MAX_QUEUE_LENGTH) {
            DEB_INFO("[%s] would have enqueued %02x:%02x:%02x:%02x:%02x:%02x. Max queue length reached, dropping packet!\n", __FUNCTION__,
                     src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
            dev_kfree_skb_any(skb);
            return 100;
        }
            
        if(!is_valid_ether_addr(src_mac)) {
            DEB_WARN("[%s] Illegal source address %02x:%02x:%02x:%02x:%02x:%02x\n", __FUNCTION__,
                     src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
            dev_kfree_skb_any(skb);
            return 100;
        }
        DEB_TRC("[%s] must enqueue %02x:%02x:%02x:%02x:%02x:%02x (items %u)\n", __FUNCTION__,
                src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5], skb_queue_len(&mdio->ar_waiting_list));
        
        skb_queue_tail(&mdio->ar_waiting_list, skb);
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
    struct sk_buff *queue;
    struct sk_buff *skb;

    queue = skb_peek(&mdio->ar_waiting_list);

    while(queue) {
        unsigned char *src_mac;
        struct _address_resolution_table *A;

        skb = queue;
        queue =   (skb_queue_empty(&mdio->ar_waiting_list))
                ? NULL
                : (  (queue == skb_peek_tail(&mdio->ar_waiting_list))
                   ? NULL
                   : queue->next);
#       if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE)
        src_mac = (skb_mac_header_was_set(skb) ? skb_mac_header(skb) : skb->data) + ETH_ALEN;
#       else /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
        src_mac = (skb->mac.raw ? skb->mac.raw : skb->data) + ETH_ALEN;
#       endif /*--- #else ---*/ /*--- #if (KERNEL_VERSION(2,6,28) <= LINUX_VERSION_CODE) ---*/
        DEB_TRC("[%s] %02x:%02x:%02x:%02x:%02x:%02x (queue_len = %u)\n", __FUNCTION__,
                src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5],
                skb_queue_len(&mdio->ar_waiting_list));
        A = ar8216_get_ar_entry(src_mac);
        if((A == NULL) && (mdio->ar_waiting_list_count_at_update > 0)) {
            A = kzalloc(sizeof(struct _address_resolution_table), GFP_KERNEL);
            if(A == NULL) {
                DEB_ERR("[%s] Out of memory!\n", __FUNCTION__);
                return;
            }
            memcpy(A->mac, src_mac, ETH_ALEN);
            DEB_TRC("[%s] create %02x:%02x:%02x:%02x:%02x:%02x fake\n", __FUNCTION__,
                    A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5]);
            A->port = 0;
            A->last_access = jiffies;

            ar8216_ar_enqueue_mac(A);
        }

        if(A != NULL) {
            A->last_access = jiffies;
            skb->uniq_id &= ~(0xFF << 24);
            skb->uniq_id |= (A->port) << 24;
            skb_unlink(skb, &mdio->ar_waiting_list);
#           if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8)
            cpmac_if_data_from_phy(mdio->cpmac_priv, skb, skb->len);
#           elif defined(CONFIG_FUSIV_VX180) /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_OHIO) || defined(CONFIG_MIPS_UR8) ---*/
            cpmac_fusiv_if_rx(skb);
#           elif defined(CONFIG_ARCH_PUMA5) /*--- #elif defined(CONFIG_FUSIV_VX180) ---*/
            cpmac_puma_if_rx(skb);
#           elif defined(CONFIG_AR9) /*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/
            /* FIXME Need function to receive packets */
#           else /*--- #elif defined(CONFIG_AR9) ---*/
            /* TODO Restart receiving */
#           endif /*--- #else ---*/
        }
        mdio->ar_waiting_list_count_at_update--;

    }

    if(!skb_queue_empty(&mdio->ar_waiting_list)) {
        cpphy_mgmt_work_schedule(mdio, CPMAC_WORK_UPDATE_MAC_TABLE, 0);
    }
#   if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5))
    cpphy_cppi_rx_dma_restart(mdio->cpmac_priv->cppi);
#   else /*--- #if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)) ---*/
#   endif /*--- #else ---*/ /*--- #if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)) ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_print_table(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    struct _address_resolution_table *A = (struct _address_resolution_table *) ar_table_first;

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
void ar8316_print_table(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    struct _address_resolution_table *A = (struct _address_resolution_table *) ar_table_first;

    DEB_SUPPORT("MAC table: (jiffies now: %lu)\n", jiffies);
    while(A) {
        DEB_SUPPORT("    %02x:%02x:%02x:%02x:%02x:%02x port %#x; %u x accessed (last at %lu)\n",
                    A->mac[0], A->mac[1], A->mac[2], A->mac[3], A->mac[4], A->mac[5], 
                    A->port, 
                    A->access_count,
                    A->last_access);

        A = (struct _address_resolution_table *) A->next;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar8216_ar_resort_entries(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    struct _address_resolution_table *A, *B;
    long flags;
#   if (CPMAC_USE_DEBUG_LEVEL_TRACE)
    long start = jiffies;
#   endif /*--- #if (CPMAC_USE_DEBUG_LEVEL_TRACE) ---*/

    /* Move through the list from the end to the front, to allow entries with big access */
    /* counts to move fast to the front.                                                 */
    A = (struct _address_resolution_table *) ar_table_last;
    flags = ar8216_lock();
    while(A) {
        if(A->prev) {
            if(A->access_count > A->prev->access_count) {
                B = (struct _address_resolution_table *) A->prev;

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
            }
        } else {
            ar_table_first = A;
        }
        A->access_count >>= 1;
        A = (struct _address_resolution_table *) A->prev;
    }
    ar8216_unlock(flags);
    DEB_TRC("[%s] ran over %u entries in %lu jiffies\n", __FUNCTION__, ar_table_entries, jiffies - start);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long ar8216_ar_work_item(cpphy_mdio_t *mdio) {
    int new;
    unsigned int AR1 = 0, AR2, AR3;
    unsigned char mac[6];
    struct _address_resolution_table *A;
    long flags;

    if(cpmac_global.global_power != CPPHY_POWER_GLOBAL_NONE) {
        DEB_INFOTRC("[%s] Waiting for global power settings to settle.\n", __FUNCTION__);
        return CPMAC_ARL_UPDATE_INTERVAL;
    }

    DEB_TRC("[%s]\n", __FUNCTION__);
    mdio->ar_waiting_list_count_at_update = skb_queue_len(&mdio->ar_waiting_list);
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

        switch((AR3 & AR_3_DES_PORT_MASK) >> AR_3_DES_PORT_SHIFT) {
            case 0x01: A->port = 0; break;
            case 0x02: A->port = 1; break;
            case 0x04: A->port = 2; break;
            case 0x08: A->port = 3; break;
            case 0x10: A->port = 4; break;
            case 0x20: A->port = 5; break;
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
        if(time_after(jiffies, last->last_access + CPMAC_ARL_REMOVE_TIMER)) {
            ar8216_free_ar_entry(last);
        }
    }

    /* Check inside locking context whether we have waiting packets. If so, disable rx DMA interrupts *\
    \* and process the waiting packets.                                                               */
    flags = ar8216_lock();
    if(!skb_queue_empty(&mdio->ar_waiting_list)) {
#       if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5))
        cpphy_cppi_rx_dma_pause(mdio->cpmac_priv->cppi);
#       else /*--- #if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)) ---*/
        /* FIXME Stop receiving while processing the queue! */
#       endif /*--- #else ---*/ /*--- #if !(defined(CONFIG_FUSIV_VX180) || defined(CONFIG_ARCH_PUMA5)) ---*/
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

