/*--------------------------------------------------------------------------------*\
 * Vom Aufbau des PCM-Buses abhaengige Behandlung der Slots
 * Loesung ohne VOICE-DSP
 * OS-unabhaengig !
 * PCMBUS (16 Bit-Slots): 
 * <dect1><dect2><dect3><dect4><slic-pcma|0><ctrl>
 *
 * Leider gibt es auch bei Atheros Slotverrutscher
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/time.h>
#include <linux/avm_debug.h>
#include <asm/io.h>
#include <asm/mach_avm.h>
#define PRINTK avm_DebugPrintf
#include "pcmlink_main.h"
#endif/*--- #if defined(__KERNEL__) ---*/

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"
#include "pcmlink_ll.h"
#include "fpga_link.h"
#include "fpga_memshared.h"
#include "dectsync.h"

#define LOOPBACK_SYNC_WORD_1      0x8B8C
#define LOOPBACK_SYNC_WORD_2      0x8D8E
#define LOOPBACK_SYNC_WORD_3      0x8081

/*--- #define DBG_TRC(arg...) avm_DebugPrintf(arg) ---*/
#define DBG_TRC(arg...) 

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _slot_sync_state {
    sync_init,
    sync_rx_ready, 
    sync_txoffset_set_1,
    sync_txoffset_set_2,
    sync_tx_ready,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotsync {
    enum _slot_sync_state syncstate;
    unsigned short syncoffset;
    unsigned short synccountdown;
    unsigned short txoffset;
    unsigned int txsynccount;
    unsigned int dmadescriptor_cnt;
    unsigned char lastrxtimeslots[12];
    unsigned int countdown;
} gRegSync;

volatile unsigned int dectslotsync;

/*--------------------------------------------------------------------------------*\
 * Anzahl der Descriporen wird benoetigt um zu ermittlen, wann sich ein dma-reoffset auswirkt
 * dmadescriptor_cnt: 0 -> uebenehme alten Wert
\*--------------------------------------------------------------------------------*/
void dectsync_init(unsigned int dmadescriptor_cnt) {
    dectslotsync           = 0;
    if(dmadescriptor_cnt == 0) {
        dmadescriptor_cnt = gRegSync.dmadescriptor_cnt;
    }
    memset(&gRegSync, 0, sizeof(gRegSync));
    gRegSync.dmadescriptor_cnt = dmadescriptor_cnt;
    gRegSync.countdown = 4 /* sec */ * 125;
}
/*--------------------------------------------------------------------------------*\
    evtl. Resynchronisierung der TimeSlots notwendig (Rx UND Tx)
    p: rx-Buffer
    Rueckgabewert: dma_reoffset fuer rx oder -1 (fuer reinit dma) 
\*--------------------------------------------------------------------------------*/
int dectsync_checksyncmode(struct _pcmlink_dsp_mips *pmemshared, short *p) {
    struct _slotsync *psync = &gRegSync;
    unsigned int timeslots = pmemshared->TimeSlots;
    unsigned short ctrlval;
    short *end, *start;

    if(psync->countdown) {
        /*--- falls nach 4 Sekunden immer noch kein Sync moeglich: DMA reinitialisieren ---*/
        psync->countdown--;
        if(psync->countdown == 0) {
            return -1;
        }
    }
    psync->txsynccount++;
    if(psync->synccountdown) {
        psync->synccountdown--;
        if(psync->synccountdown) {
            return 0;
        }
    }
    end = p + timeslots;
    start = p;
    memcpy(&psync->lastrxtimeslots[0], p, sizeof(psync->lastrxtimeslots));
    while(p < end) {
        switch(psync->syncstate)  {
            case sync_init:
                if((*GETADDR(p + 0) != 0xFEFE) && (*GETADDR(p + 1) == 0xFEFE) && (*GETADDR(p + 2) == 0xFEFE) && (*GETADDR(p + 3) == 0xFEFE)) {
                    psync->syncoffset  = (unsigned int)(p - start) % timeslots;
                    DBG_TRC("[%lx]sync_init: sync_offset=%d: %p %128\n", mcsptdm_linkrxirqcount(), psync->syncoffset, start, start);
                    if(psync->syncoffset) {
                        psync->synccountdown  = psync->dmadescriptor_cnt + 4; /*--- Anzahl der Vorlauf-DMA-Deskriptoren ---*/
                        return psync->syncoffset * sizeof(short);
                    }
                    psync->synccountdown  = 4; /*--- bis Loopbackwert gueltig---*/
                    psync->syncstate = sync_rx_ready;
                    break;
                }
                if((*GETADDR(p) == 0xFFFE)) {
                    /*--- Rx nur um einen 8 Bit-Slot verrutscht: bisher aber noch nicht beobachtet ---*/
                    DEB_ERR("[%lx]sync_init: 1 slot-offset \n", mcsptdm_linkrxirqcount());
                    if(psync->syncoffset) {
                        return 1;
                    }
                }
                p++;
                break;
            case sync_rx_ready:
            case sync_txoffset_set_1:
                if((*GETADDR(p + 0) != 0xFEFE) && (*GETADDR(p + 1) == 0xFEFE) && (*GETADDR(p + 2) == 0xFEFE) && (*GETADDR(p + 3) == 0xFEFE)) {
                    if(*GETADDR(p + CTRL_SLOT) == LOOPBACK_SYNC_WORD_1) {
                        DBG_TRC("[%lx]rx_ready: slots phase 1 ok %p %24B!\n",  mcsptdm_linkrxirqcount(), p, p);
                        psync->synccountdown = 4;
                        psync->syncstate = sync_txoffset_set_2;
                        return 0;
                    }
                    DBG_TRC("[%lx]rx_ready(%x): txoffset check %p, %24B !\n", mcsptdm_linkrxirqcount(), *GETADDR(p + CTRL_SLOT), start, start);
                    psync->synccountdown = psync->dmadescriptor_cnt + 4; /*--- Anzahl der Vorlauf-DMA-Deskriptoren ---*/
                    psync->syncstate     = sync_txoffset_set_1;
                    /*--- psync->txoffset      = 1; ---*/
                    ctrlval =  *GETADDR(p + CTRL_SLOT);
                    if((ctrlval & 0xF0F0) == 0xF0F0) {
                        psync->txoffset      = ctrlval & 0xF;
                        if((ctrlval >> 8) != (ctrlval & 0xFF)) {
                            psync->txoffset      = 1;
                        }
                    } else if((ctrlval & 0xF080) == 0xF080) {
                        psync->txoffset      = 11;
                    } else if((ctrlval & 0x80F0) == 0x80F0) {
                        psync->txoffset      = 1;
                    }
                    return 0;
                }
                break;
            case sync_txoffset_set_2:
                if((*GETADDR(p + 0) != 0xFEFE) && (*GETADDR(p + 1) == 0xFEFE) && (*GETADDR(p + 2) == 0xFEFE) && (*GETADDR(p + 3) == 0xFEFE)) {
                    if(*GETADDR(p + CTRL_SLOT) == LOOPBACK_SYNC_WORD_2) {
                        DBG_TRC("[%lx]rx_ready: slots ok!\n",  mcsptdm_linkrxirqcount());
                        psync->syncstate = sync_tx_ready;
                        psync->synccountdown = psync->dmadescriptor_cnt + 4; /*--- Anzahl der Vorlauf-DMA-Deskriptoren ---*/
                        return 0;
                    }
                    DBG_TRC("[%lx]sync_txoffset_set_2: check %p %24B !\n", mcsptdm_linkrxirqcount(), start, start);
                    psync->syncstate     = sync_txoffset_set_1;
                    ctrlval =  *GETADDR(p + CTRL_SLOT);
                    if((ctrlval & 0xF0F0) == 0xF0F0) {
                        psync->synccountdown = psync->dmadescriptor_cnt + 4; /*--- Anzahl der Vorlauf-DMA-Deskriptoren ---*/
                        psync->txoffset      = ctrlval & 0xF;
                    }
                    return 0;
                }
                /*--- rx-resync ---*/
                DBG_TRC("[%lx]rx_ready: slot reinit %p %24B !\n", mcsptdm_linkrxirqcount(), p, p);
                psync->syncstate = sync_init;
                break;
            case sync_tx_ready:
                if((*GETADDR(p + 0) != 0xFEFE) && (*GETADDR(p + 1) == 0xFEFE) && (*GETADDR(p + 2) == 0xFEFE) && (*GETADDR(p + 3) == 0xFEFE) && (*GETADDR(p + CTRL_SLOT) == LOOPBACK_SYNC_WORD_3)) {
                    DBG_TRC("[%lx]sync_tx_ready: %p %128B !\n", mcsptdm_linkrxirqcount(), start, start);
                    dectslotsync = 1;
                    return 0;
                }
                DBG_TRC("[%lx]tx_ready: slot reinit %p %24B !\n", mcsptdm_linkrxirqcount(), p, p);
                psync->syncstate = sync_init;
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void dectsync_memset(unsigned short *p, unsigned int timeslots, struct _slotsync *psync) {
    unsigned short *end = p + VOIP_FIFO_SIZE / sizeof(short) * timeslots; 
    while(p < end) {
        *GETADDR_ATH_TX(p+0)  = 0xFAFA, \
        *GETADDR_ATH_TX(p+1)  = 0xF8F8, \
        *GETADDR_ATH_TX(p+2)  = 0xF6F6, \
        *GETADDR_ATH_TX(p+3)  = 0xF4F4, \
        *GETADDR_ATH_TX(p+4)  = 0xF2F2;
        if(psync->syncstate == sync_txoffset_set_1) {
            *GETADDR_ATH_TX(p + CTRL_SLOT)  = LOOPBACK_SYNC_WORD_1;
        } else if(psync->syncstate == sync_txoffset_set_2) {
            *GETADDR_ATH_TX(p + CTRL_SLOT)  = LOOPBACK_SYNC_WORD_2;
        } else {
            *GETADDR_ATH_TX(p + CTRL_SLOT)  = LOOPBACK_SYNC_WORD_3;
        }
        p   += timeslots;
    }
}
/*--------------------------------------------------------------------------------*\
 * Rückgabewert: dma_reoffset fuer Tx
\*--------------------------------------------------------------------------------*/
int dectsync_preparesyncmode(void *p, unsigned int timeslots) {
    struct _slotsync *psync = &gRegSync;
    int ret = 0;

    if(psync->syncstate == sync_txoffset_set_1) {
        if(psync->txoffset) {
            DBG_TRC("[%lx]tx_offset %d\n", mcsptdm_linkrxirqcount(), psync->txoffset);
            ret = psync->txoffset;
            psync->txoffset = 0;
        }
    }
    dectsync_memset(p, timeslots, psync);
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
char *dectsync_status(char *buf, int size) {
    struct _slotsync *psync = &gRegSync;
    if(dectslotsync) {
        snprintf(buf, size, "[tdm_link] slot-synced in %d msec\n",  psync->txsynccount * 8);
        return buf;
    }
    snprintf(buf, size, "[tdm_link] no slot-syncing: %s %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",  psync->syncstate == sync_init ? "rx-slot-failed" : "tx-slot-failed",
            psync->lastrxtimeslots[0], psync->lastrxtimeslots[1], psync->lastrxtimeslots[2], psync->lastrxtimeslots[3], psync->lastrxtimeslots[4], psync->lastrxtimeslots[5], 
            psync->lastrxtimeslots[6], psync->lastrxtimeslots[7], psync->lastrxtimeslots[8], psync->lastrxtimeslots[9], psync->lastrxtimeslots[10], psync->lastrxtimeslots[11]
            );
    return buf;
}
