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

/*--- #include "driver.h" ---*/
extern void os_trigger_scheduler(void);
extern void os_enable_scheduler(void);
extern void os_disable_scheduler(void);
/*-------------------------------------------------------------------------------------------------------------------*\
 * lokal
\*-------------------------------------------------------------------------------------------------------------------*/

#define FREE_BUFFER_COUNT 7
#define BUFFER_SIZE       4096

void* UBIK2UL_Handle[logic_chan_MaxChan];
struct _UBIK2UL_RxBuffer {
    unsigned int InUse;
    void*        Buffer;
};
struct _UBIK2UL_RxBuffer UBIK2UL_RxInfo[logic_chan_MaxChan][FREE_BUFFER_COUNT];

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal-Konvertierung
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int ChanToLChan(unsigned int Chan)
{
    switch (Chan)
    {
        case CHAN_MESSAGE:
            return logic_chan_Messages;
        case CHAN_B1:
            return logic_chan_Manhattan0_Data;
        case CHAN_B2:
            return logic_chan_Manhattan1_Data;
        case CHAN_B3:
            return logic_chan_Manhattan2_Data;
        case CHAN_D:
            return logic_chan_D_Kanal_TE;
        case CHAN_DNT:
            return logic_chan_D_Kanal_NT;
        case CHAN_ANALOGAB:
            return logic_chan_AnalogAB;
        default:
            return NO_CHAN;
    }
}

unsigned int LChanToChan(unsigned int LChan)
{
    switch (LChan)
    {
        case logic_chan_Messages:
            return CHAN_MESSAGE;
        case logic_chan_Manhattan0_Data:
            /*--- printk("-------- Manh0 >> CHAN_B1 -----\n"); ---*/
            return CHAN_B1;
        case logic_chan_Manhattan1_Data:
            /*--- printk("-------- Manh1 >> CHAN_B2 -----\n"); ---*/
            return CHAN_B2;
        case logic_chan_Manhattan2_Data:
            /*--- printk("-------- Manh1 >> CHAN_B3 -----\n"); ---*/
            return CHAN_B3;
        case logic_chan_D_Kanal_TE:
            return CHAN_D;
        case logic_chan_D_Kanal_NT:
            return CHAN_DNT;
        case logic_chan_AnalogAB:
            return CHAN_ANALOGAB;
        default:
            return NO_CHAN;
    }
}

enum _logic_chan_ul local_ubik2_ul_getchanfromhandle(void* Handle)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < logic_chan_MaxChan; Cnt++)
    {
        if (UBIK2UL_Handle[Cnt] == Handle)
            return (enum _logic_chan_ul)Cnt;
    }
    assert(0);
    return logic_chan_MaxChan;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * RxAllocBuffer-Callback
\*-------------------------------------------------------------------------------------------------------------------*/
void* UBIK2UL_RxAllocBuffer(void* ULHandle, unsigned char** Buffer)
{
    enum _logic_chan_ul LChan = ubik2_ul_getchanfromhandle(ULHandle);
    unsigned int Cnt;

    for (Cnt = 0; Cnt < FREE_BUFFER_COUNT; Cnt++)
    {
        EnterCritical();
        if (UBIK2UL_RxInfo[LChan][Cnt].InUse == FALSE)
        {
            UBIK2UL_RxInfo[LChan][Cnt].InUse = TRUE;
            LeaveCritical();
            *Buffer = UBIK2UL_RxInfo[LChan][Cnt].Buffer;
            return (void*)&UBIK2UL_RxInfo[LChan][Cnt];
        }
        LeaveCritical();
    }
    assert(0);
    return NULL;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * RxFreeBuffer
\*-------------------------------------------------------------------------------------------------------------------*/
void UBIK2UL_RxFreeBuffer(void* ULHandle, struct _UBIK2UL_RxBuffer* RxInfo)
{
    RxInfo->InUse = FALSE;
    ubik2_ul_rx_buffer_conf(ULHandle);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * RxPutBuffer-Callback
\*-------------------------------------------------------------------------------------------------------------------*/
void UBIK2UL_RxPutBuffer(void* ULHandle, void* RxInfo, int Length, unsigned int Flags)
{
    unsigned int Chan = LChanToChan(ubik2_ul_getchanfromhandle(ULHandle));

    /*  lock Scheduler-Task */
	os_disable_scheduler();
    assert(Chan != NO_CHAN);
    EnterCritical();
    switch (Chan)
    {
        case CHAN_MESSAGE:
            Block_RxMessage(((struct _UBIK2UL_RxBuffer*)RxInfo)->Buffer, Length);
            break;
        case CHAN_ANALOGAB:
            E1_ManuIndication(4, 0, ((struct _UBIK2UL_RxBuffer*)RxInfo)->Buffer, Length);
            break;
        default:
            Block_Rx(Chan, ((struct _UBIK2UL_RxBuffer*)RxInfo)->Buffer, Length, Flags);
            break;
    }
    LeaveCritical();

    /*  unlock Scheduler-Task und Scheduler triggern */
	os_enable_scheduler();
	os_trigger_scheduler();

    /* Rx-Buffer freigeben */
    UBIK2UL_RxFreeBuffer(ULHandle, (struct _UBIK2UL_RxBuffer*)RxInfo);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * TxGetBuffer-Callback
\*-------------------------------------------------------------------------------------------------------------------*/
int UBIK2UL_TxGetBuffer(void* ULHandle, char** Buffer, unsigned int* Flags)
{
    unsigned int Chan = LChanToChan(ubik2_ul_getchanfromhandle(ULHandle));
    unsigned int Length = 0;

    /*  lock Scheduler-Task */
	os_disable_scheduler();
    EnterCritical();
    assert(Chan != NO_CHAN);
    *Flags = 0;
    switch (Chan)
    {
        case CHAN_MESSAGE:
            Length = Block_TxMessage(Buffer);
            break;
        case CHAN_ANALOGAB:
            Length = Block_TxAnalogAB(Buffer);
            break;
        case CHAN_B1:
        case CHAN_B2:
        case CHAN_B3:
        case CHAN_D:
        case CHAN_DNT:
            Length = Block_Tx(Chan, Buffer, Flags);
            break;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                         ("BLK: ul TxGetBuffer: wrong ul-handle=%p/chan=%u! \n", ULHandle, Chan));
            break;
    }
    /*  unlock Scheduler-Task und Scheduler triggern */
    LeaveCritical();
	os_enable_scheduler();
	os_trigger_scheduler();
    /*--- printk("------- callback txgetbuffer chan=%d len=%d\n", Chan, Length); ---*/
    return Length;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialisierung
\*-------------------------------------------------------------------------------------------------------------------*/
int UBIK2UL_Init(void)
{
    unsigned int LChan;
    unsigned int Cnt;
    unsigned int WindowSize;

    for (LChan = logic_chan_Messages; LChan < logic_chan_MaxChan; LChan++)
    {
        if(
            /*--- nur fuer UBIK2 relevante Channel registrieren ---*/
            LChan != logic_chan_Messages            &&
            LChan != logic_chan_D_Kanal_TE          &&
            LChan != logic_chan_D_Kanal_NT          &&
            LChan != logic_chan_Manhattan0_Data     &&
            LChan != logic_chan_Manhattan1_Data     &&
            LChan != logic_chan_Manhattan2_Data     &&
            LChan != logic_chan_AnalogAB            &&  /*--- Steuerdaten für Codecs ---*/
            LChan != logic_chan_Transparent) {
            continue;
        }

        for (Cnt = 0; Cnt < FREE_BUFFER_COUNT; Cnt++)
        {
            UBIK2UL_RxInfo[LChan][Cnt].InUse = FALSE;
            UBIK2UL_RxInfo[LChan][Cnt].Buffer = (void*)CA_MALLOC(BUFFER_SIZE);
        }
        if (LChan == logic_chan_Manhattan0_Data
            || LChan == logic_chan_Manhattan1_Data
            || LChan == logic_chan_Manhattan2_Data)
        {
            WindowSize = 1;
        }
        else
        {
            WindowSize = FREE_BUFFER_COUNT;
        }
        UBIK2UL_Handle[LChan] = ubik2_ul_register(logic_chan_ubik2_through_data,
                                                  LChan,
                                                  FREE_BUFFER_COUNT,
                                                  WindowSize,
                                                  BUFFER_SIZE,
                                                  UBIK2UL_RxAllocBuffer,
                                                  UBIK2UL_RxPutBuffer,
                                                  UBIK2UL_TxGetBuffer);
        if(UBIK2UL_Handle[LChan] == NULL) {
            UBIK2UL_Deinit();
            return 1;
        }
    }
    /* Powerdown zulassen (bisher wird kein B-Kanal benutzt) */
    ubik2_ul_powerdown(logic_chan_ubik2_through_data, 1);
    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aufräumen
\*-------------------------------------------------------------------------------------------------------------------*/
void UBIK2UL_Deinit(void)
{
    unsigned int LChan;
    unsigned int Cnt;

    for (LChan = logic_chan_Messages; LChan < logic_chan_MaxChan; LChan++)
    {
        if (UBIK2UL_Handle[LChan])
        {
            ubik2_ul_release(UBIK2UL_Handle[LChan]);
        }
        for (Cnt = 0; Cnt < FREE_BUFFER_COUNT; Cnt++)
        {
            if (UBIK2UL_RxInfo[LChan][Cnt].Buffer)
            {
               CA_FREE(UBIK2UL_RxInfo[LChan][Cnt].Buffer);
            }
        }

    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Tx-Anforderung
\*-------------------------------------------------------------------------------------------------------------------*/
void UBIK2UL_TxTrigger(unsigned int Chan)
{
    unsigned int LChan = ChanToLChan(Chan);
    assert(LChan != NO_CHAN);

    /*--- if(read_critical()) printk("[T %s %x]", ubik2_get_call_context(), Chan); ---*/

    ubik2_ul_tx_trigger(UBIK2UL_Handle[LChan]);
/*--- printk(" ---------------TRIGGER UL lchan=%d\n", LChan); ---*/
}

