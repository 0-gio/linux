/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/pcmlink_ul.h>
#include "blk_priv.h"
#include "blk_pcm.h"
#include "blk.h"
#include "critical.h"
#include "debug.h"
#include "e1_wrap.h"
#include "mem_sub.h"
#include "capi20.h"
#include "manufx.h"
#include "hdlc.h"
extern int capi_oslib_dect_hw;    /* os/src/main.h */

#include <linux/pcmroute.h>
/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg)      ---*/
#define DBG_TRC(arg...)    

/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendevorgang anstoßen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: TxStart", BChan));

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }    
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Daten senden
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_Tx(unsigned int BChan, char** TxBuffer, unsigned int Len) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    unsigned int TxCount = 0;
    unsigned int FrameFlags = 0;
    unsigned int LimitBlockSize;

    *TxBuffer = NULL;
#if !defined(NDEBUG)
    if(E1_TxFunc == NULL) {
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
        if (BChan == BCHAN_D) {
            E1_TxFunc(BCHAN_D_, &pchan_inst->TxBuffer, &pchan_inst->TxLength); /* 2. Controller priorisiert */
            if (pchan_inst->TxLength == 0) { /* neue Tx-Daten von E1 1. Controller holen ? */
                E1_TxFunc(BChan, &pchan_inst->TxBuffer, &pchan_inst->TxLength);
            }
        } else {
            E1_TxFunc(BChan, &pchan_inst->TxBuffer, &pchan_inst->TxLength);
        }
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
 * EINGABE - Abort == FALSE  Flush mit Reset der Hdlc-Statemachine (wird nUr mit Open und Close gemacht)
 *                 == TRUE   muss bei FPGA-Loesung ignoriert werden !
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: flush (abort=%d)", BChan, Abort));

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }    
    if ((Abort == FALSE) && (pchan_inst->Proto == BLK_PROTO_HDLC)) {
        /* Bei HDLC: aktueller Rx-Block wird ungültig, also hdlc-Machine reseten */
        int flag =  BChan_is_DChan(BChan) ? HDLC_INTERFRAME_ONES : 0;
        /*--- CA_PRINTF("hdlc_reset(%d, %d)\n", BChan, flag); ---*/
        hdlc_reset(pchan_inst->HDLCCodec, flag, 8);
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendedaten für den HDLC-Codec besorgen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrame(unsigned int BChan, unsigned char** Buffer) {

    return (unsigned int)Block_Tx(BChan, (char**)Buffer, Block_BuffSize);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Idle-Sendedaten für den HDLC-Codec generieren
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrameIdle(unsigned int BChan, unsigned char** Buffer)
{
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
    Len = (BChan == BCHAN_D || BChan == BCHAN_DNT) ? DKANAL_TRANSFER_SIZE : PCM_TRANSFER_SIZE;
    *Buffer = IdleData;
    return Len;
}
