/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/ubik2_ul.h>
#include <linux/ubik2_debug.h>
#include "blk_priv.h"
#include "blk.h"
#include "critical.h"
#include "debug.h"
#include "capi20.h"
#include "manufx.h"
#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"
#include "hdlc.h"

#include "pcmroute.h"
/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg)      ---*/
#define DBG_TRC(arg...)    
#define DBG_ERR(arg...)     CA_PRINTF(arg)     

/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendevorgang anstoßen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan) {
    unsigned int DChan;

    DChan = BChanToDChan(BChan);
    if(DChan != NO_CHAN) {
        /*--- D-Kanal-Handling ---*/
        DBG_TRC("[%x]BLK: TxStart DChan=%x\n", BChan, DChan);
        dchn_trigger_tx(DChan);
		return;
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Daten senden (nur B-Kanal!)
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_Tx(unsigned int BChan, char** TxBuffer, unsigned int Len) {
    struct _blockhandler *pblk = &BlockLayer; 
    struct _blockinst *pchan_inst = getchan_inst(BChan);
    unsigned int TxCount = 0;
    unsigned int FrameFlags = 0;
    unsigned int LimitBlockSize;

    *TxBuffer = NULL;
#if !defined(NDEBUG)
    if (pblk->E1_TxFunc == NULL) {
        assert(pblk->E1_TxFunc != NULL);
        return 0;
    }
    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return 0;
    }    
#endif/*--- #if !defined(NDEBUG) ---*/
    LimitBlockSize = Len;
    if (pchan_inst->ClosePending == 0) {
    } else if (pchan_inst->Proto > BLK_PROTO_TRANSP) {
        pchan_inst->TxLength = 0;
    }
    if (pchan_inst->TxLength <= 0) {
        /* neuen Block aus E1 holen */
        pchan_inst->TxReadCount = 0;
        if (pchan_inst->Proto == BLK_PROTO_HDLC) {
            FrameFlags |= FRAME_START;
        }
        EnterCritical();
        pblk->E1_TxFunc(BChan, &pchan_inst->TxBuffer, &pchan_inst->TxLength);
        LeaveCritical();
    }
    if (pchan_inst->TxLength == 0) {
        /* nichts da zum Senden */
        return 0;
    }
    TxCount = pchan_inst->TxLength;
    if (TxCount > LimitBlockSize) {
        TxCount = LimitBlockSize;
    }
    *TxBuffer                = &pchan_inst->TxBuffer[pchan_inst->TxReadCount];
    pchan_inst->TxLength    -= TxCount;
    pchan_inst->TxReadCount += TxCount;
    /* Tx-Kommando schreiben */
    if (pchan_inst->Proto == BLK_PROTO_HDLC) {
        if (pchan_inst->TxLength == 0) {
            FrameFlags |= FRAME_END;
        }
    }
    DBG_TRC("[%x]BLK(%x): tx[%d, left:%d], START=%d END=%d ERROR=%d\n",
                 BChan, pchan_inst->Proto, TxCount, pchan_inst->TxLength, (FrameFlags & FRAME_START) ? 1 : 0,
                                                                   (FrameFlags & FRAME_END) ? 1 : 0,
                                                                   (FrameFlags & FRAME_ERROR) ? 1 : 0);
    return TxCount;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Datenpfade (Rx,Tx) neu initialisieren
 * EINGABE - Abort == TRUE  Flush mit Hardware-Tx-Reset
 *                 == FALSE nur BLK-interne Rx/Tx-Verwaltung zurücksetzen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort) {
    unsigned int DChan;
    struct _blockinst *pchan_inst = getchan_inst(BChan);

    DBG_TRC("[%x]BLK: flush (abort=%d)\n", BChan, Abort);
    DChan = BChanToDChan(BChan);
    if(DChan != NO_CHAN) {
        /*--- D-Kanal-Handling ---*/
        if (Abort == TRUE) {  /* Tx-Pfad im Chip neu initialisieren? */
            if(CHAN_IS_DCHAN(DChan)){
                dchn_flush_tx(DChan);
            }
        }
        return;
    }
    if(pchan_inst && (pchan_inst->Proto == BLK_PROTO_HDLC)) {
        /* Bei HDLC: aktueller Rx-Block wird ungültig, also hdlc-Machine reseten */
        int flag =  BChan_is_DChan(BChan) ? HDLC_INTERFRAME_ONES : 0;
        hdlc_reset(pchan_inst->HDLCCodec, flag, 8);
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendedaten für den HDLC-Codec besorgen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrame(unsigned int BChan, unsigned char** Buffer) {
    struct _blockhandler *pblk = &BlockLayer; 
    return (unsigned int)Block_Tx(BChan, (char**)Buffer, pblk->BuffSize);
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Idle-Sendedaten für den HDLC-Codec generieren
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrameIdle(unsigned int BChan, unsigned char** Buffer) {
    unsigned int Len;
    static unsigned char IdleData[] = { 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
                                      };
    Len = PCM_TRANSFER_SIZE;
    *Buffer = IdleData;
    return Len;
}
