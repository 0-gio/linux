/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/ubik2_debug.h>
#include "blk_priv.h"
#include "critical.h"
#include "blk.h"
#include "blk_pcm.h"
#include "debug.h"
#include "hdlc.h"

#include "pcmroute.h"
/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg)      ---*/
#define DBG_TRC(arg...)    
/*-------------------------------------------------------------------------------------------------------------------*\
 * empfangene Daten verarbeiten (Non-HDLC)
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Rx(unsigned int BChan, unsigned char *RxBuffer, unsigned int RxCount) {
    struct _blockhandler *pblk = &BlockLayer; 
    struct _blockinst *pchan_inst = getchan_inst(BChan);
#if !defined(NDEBUG)
    if (pblk->E1_RxFunc == NULL) {
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if((pchan_inst == NULL) || (pchan_inst->Active == 0)) {
        DBG_TRC("[%x]Block_Rx: Active=%d Len=%d\n", BChan, pchan_inst->Active, RxCount);
        assert(pchan_inst != NULL);
        return;
    }
    /*--- DBG_TRC("[%x]Block_Rx: Proto=%d Len=%d bytes\n", (BChan), pchan_inst->Proto, RxCount); ---*/
    /*--- Pakete einfach transparent nach oben -> UMKOPIEREN sparen !!! ---*/
    EnterCritical();
    pblk->E1_RxFunc((BChan), RxBuffer, RxCount, 0);
    LeaveCritical();
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Empfang von vollstaendigen HDLC-Bloecken vom HDLC-Codec
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_RxHDLCFrame(unsigned int   BChan,
                       unsigned char* Buffer,
                       unsigned int   Length,
                       unsigned int   FrameError,
                       unsigned int   CRCError) {
    struct _blockhandler *pblk = &BlockLayer; 
    struct _blockinst *pchan_inst = getchan_inst(BChan);
#if !defined(NDEBUG)
    if (pblk->E1_RxFunc == NULL) {
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if((pchan_inst == NULL) || (pchan_inst->Active == 0)) {
        DBG_TRC("[%x]Block_RxHDLCFrame: Active=%d Len=%d\n", BChan, pchan_inst->Active, RxCount);
        assert(pchan_inst != NULL);
        return;
    }
    EnterCritical();
    pblk->E1_RxFunc(BChan, Buffer, Length, CRCError ? BLK_BS_ERROR : BLK_BS_END);
    LeaveCritical();
}
