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
#include <linux/string.h>

#include "blk_priv.h"
#include "blk.h"
#include <linux/ubik2_ul.h>
#include "critical.h"
#include "lower.h"
#include "debug.h"
#include "e1.h"
#include "blk_priv.h"
#include "blk_pcm.h"

/*--- #include "driver.h" ---*/
extern void os_trigger_scheduler(void);
extern void os_enable_scheduler(void);
extern void os_disable_scheduler(void);

    
/*-------------------------------------------------------------------------------------------------------------------*\
 * Dummy-Fkt. 5010
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_DECTExists(void) {
    return 0;
}
    
/*-------------------------------------------------------------------------------------------------------------------*\
 * lokal
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * Callback für ISDN-Link
\*-------------------------------------------------------------------------------------*/
void BLK_TO_ISDN_RxPutBuffer(unsigned int Chan,  unsigned char *Buffer, unsigned int Length) {
    /*  lock Scheduler-Task */
    char PCMLoopBuf[PCM_TRANSFER_SIZE];
	os_disable_scheduler();
    assert(Chan != NO_CHAN);
    EnterCritical();
    switch (Chan) {
        case CHAN_B1:
        case CHAN_B2:
            if (Block_Proto[Chan] == BLK_PROTO_TRANSP) {
                /*--- 16 Bit linear in PCM wandeln ---*/
                /*--- ASSERT (Length == UL_VOIP_TRANSFERSIZE); ---*/
                Length = Block_PCM16to8(PCMLoopBuf, (signed short *)Buffer, UL_VOIP_TRANSFERSIZE);
                Buffer = PCMLoopBuf;
            }
/*--- printk("receive: %u %u\n", Chan, Length); ---*/
            Block_Rx(Chan, Buffer, Length, 0);
            break;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("BLK: ul RxPutBuffer: wrong chan=%u! \n", Chan));
            break;
    }
    LeaveCritical();

    /*  unlock Scheduler-Task und Scheduler triggern */
	os_enable_scheduler();
	os_trigger_scheduler();
}

/*-------------------------------------------------------------------------------------*\
 * Callback für ISDN-Link
\*-------------------------------------------------------------------------------------*/
unsigned int BLK_TO_ISDN_TxGetBuffer(unsigned int Chan, unsigned char **Buffer){
    unsigned int Length = 0, Flag;
    static unsigned char BChanData[UL_VOIP_TRANSFERSIZE]; 

    /*  lock Scheduler-Task */
	os_disable_scheduler();
    EnterCritical();
    assert(Chan != NO_CHAN);

    switch (Chan) {
        case CHAN_B1:
        case CHAN_B2:
            Length = Block_Tx(Chan, (char **)Buffer, &Flag);
            if(Length && (Flag & FRAME_PCM)) {
                /*--- PCM -> 16 Bit signed linear - Achtung Buffer muss doppelt so gross sein! ---*/
                Length =  Block_PCM8to16((signed short *)BChanData, *Buffer, Length);
                *Buffer = BChanData;
            }
            assert(Length <= UL_VOIP_TRANSFERSIZE);  
            break;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("BLK: ul TxGetBuffer: wrong chan=%u! \n", Chan));
            break;
    }
    /*  unlock Scheduler-Task und Scheduler triggern */
    LeaveCritical();
	os_enable_scheduler();
	os_trigger_scheduler();
    /*--- printk("------- callback txgetbuffer chan=%d len=%d\n", BChan, Length); ---*/
    return Length;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialisierung
\*-------------------------------------------------------------------------------------------------------------------*/
int UBIK2UL_Init(void) {
    /*--- Funktionen einhängen für die Codecs (Routing erfolgt über ISDN-Link!) ---*/
    return BLK_TO_ISDN_Register(UL_VOIP_TRANSFERSIZE, 
                         BLK_TO_ISDN_RxPutBuffer, 
                         BLK_TO_ISDN_TxGetBuffer);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aufräumen
\*-------------------------------------------------------------------------------------------------------------------*/
void UBIK2UL_Deinit(void) {
    BLK_TO_ISDNRelease();
}
