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
#include <linux/kernel.h>
#include "blk_priv.h"
#include "blk.h"
#include "blk_pcm.h"
#include "debug.h"
#include "hdlc.h"

#include "pcmroute.h"
/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg)      ---*/
#define DBG_TRC(arg...)    
/*-------------------------------------------------------------------------------------------------------------------*\
 * empfangene Non-HDLC-Daten verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Rx(unsigned int BChan, unsigned char *RxBuffer, unsigned int RxCount, unsigned int Flags __attribute__((unused))) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
#if !defined(NDEBUG)
    if (E1_RxFunc == NULL) {
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if((pchan_inst == NULL) || (pchan_inst->Active == 0)) {
        DBG_TRC("[%x]BLK-Rx: Active=%d Len=%d\n", BChan, pchan_inst->Active, RxCount);
        assert(pchan_inst != NULL);
        return;
    }
    /*--- DBG_TRC("[%x]BLK-Rx: Proto=%d Len=%d bytes\n", (BChan), pchan_inst->Proto, RxCount); ---*/
    E1_RxFunc((BChan), RxBuffer, RxCount, 0);
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Empfang von vollständigen HDLC-Blöcken vom HDLC-Codec
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_RxHDLCFrame(unsigned int   BChan,
                       unsigned char* Buffer,
                       unsigned int   Length,
                       unsigned int   FrameError __attribute__((unused)),
                       unsigned int   CRCError) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    if ((BChan == BCHAN_DNT) && (getchan_inst(BCHAN_DNT)->Active == 0)) {
        /* Da L1-State nur alle 10ms gepollt wird, kann es sein, dass wir bereits      */
        /* aktiv sind, ohne es zu wissen. Bei empfangenem Rx (wenn inaktiv) daher      */
        /* den State prüfen (führt ggfs. implizit zum Aufbau), bevor(!) von Block_Rx() */
        /* entschieden wird, ob empfangene Daten tatsächlich verworfen werden.         */
        Block_S0NTState();
    }
#if !defined(NDEBUG)
    if (E1_RxFunc == NULL) {
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if((pchan_inst == NULL) || (pchan_inst->Active == 0)) {
        DBG_TRC("[%x]BLK-Rx: Active=%d Len=%d\n", BChan, pchan_inst->Active, RxCount);
        assert(pchan_inst != NULL);
        return;
    }
    assert(pchan_inst->Proto == BLK_PROTO_HDLC);
    E1_RxFunc(BChan, Buffer, Length, CRCError ? BLK_BS_ERROR : BLK_BS_END);
    if (BChan == BCHAN_D) {
        E1_RxFunc(BCHAN_D_, Buffer, Length, CRCError ? BLK_BS_ERROR : BLK_BS_END);
    } else if(BChan == BCHAN_DNT) {
        Block_RestartNTDeactTimer();  /* Timeout von 30 Sekunden aufsetzen */
    }
}
#if defined(DECT)
/*---------------------------------------------------------------------------*\
 * Emfangsdaten vom DECT in den DNT-Kanal weiterleiten
\*---------------------------------------------------------------------------*/
void BLK_NTRx(unsigned char* Buffer, unsigned int Length)
{
    if (E1_RxFunc != NULL)
    {
D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("<rx>"));
        E1_RxFunc(BCHAN_DNT, Buffer, Length, BLK_BS_END);
    }
}

/*---------------------------------------------------------------------------*\
 * Empfangsdaten für UICP-Protokoll (Kernel-IO-Service)
\*---------------------------------------------------------------------------*/
void Block_DECTUICPRx(unsigned char* Buffer, unsigned int Length)
{
    if (Block_UICPRx)
    {
        Block_UICPRx(Buffer, Length);
    }   
    else
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("no UICP-rx-callback known, UICP data lost!\n"));
    }
}
#endif

