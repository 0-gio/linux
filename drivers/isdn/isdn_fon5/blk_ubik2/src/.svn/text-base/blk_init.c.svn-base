/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/* Es muß ein Controller definiert sein, sonst fehlen wichtige Zeilen. */
#if !defined(__AR7__)
#error unkown controller
#endif

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/string.h>

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "lower.h"
#include "debug.h"
#include "critical.h"
#include "transparent.h"
#include <linux/ubik2_ul.h>
#include "ubik2_lmp.h"

extern void CAP_MVCommCtrlInd(const unsigned char *buf, int len);

static char* BLKProjectRevision = "[BLK_UBIK2=$ProjectRevision$]";

static unsigned int BChannelMap[BCHAN_MAX]; /* Zuordnung zwischen Stack-Kanalnummer  */
                                            /* (BChan) und HW-Kanalnummer (Chan)     */
static unsigned int BChannelSIPLoop[BCHAN_MAX]; /* Zuordnung zwischen Stack-Kanalnummer  */
/*-------------------------------------------------------------------------------------------------------------------*\
 * global
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int   Block_InitStatus = INIT_RESET;    /* Initialisierung */
unsigned int   Block_BuffSize;             /* Maxgröße Rx/Tx-Puffer */

unsigned int   Block_Proto[CHAN_MAX];      /* Protokoll (HDLC / TRANSP) */
unsigned int   Block_Active[CHAN_MAX];     
unsigned int   Block_ClosePending[CHAN_MAX];     

unsigned char* Block_RxBuffer[CHAN_MAX];
unsigned int   Block_RxLength[CHAN_MAX];
unsigned int   Block_RxError[CHAN_MAX];    
unsigned int   Block_RxFlush[CHAN_MAX];

unsigned char* Block_TxBuffer[CHAN_MAX];
unsigned int   Block_TxLength[CHAN_MAX];
unsigned int   Block_TxReadCount[CHAN_MAX];
unsigned int   Block_TxBusy[CHAN_MAX];

unsigned int   Block_SIPLoopBChan[CHAN_MAX];
unsigned int   Block_SIPLoopTxLength[CHAN_MAX];
unsigned char* Block_SIPLoopTxBuffer[CHAN_MAX];

/*-------------------------------------------------------------------------------------------------------------------*\
 * Callback-Funktionen aus der Ebene 1
\*-------------------------------------------------------------------------------------------------------------------*/
void         (*E1_OpenReadyFunc)(BCHAN);
void         (*E1_CloseReadyFunc)(BCHAN);
void         (*E1_RxFunc)(BCHAN, BYTE *, unsigned int, unsigned int);
unsigned int (*E1_TxFunc)(BCHAN, BYTE **, unsigned int *);
void         (*E1_ErrFunc)(BCHAN, unsigned int);
void         (*E1_SetTimerFunc)(unsigned int, unsigned int);
void         (*E1_StopTimerFunc)(unsigned int);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Free_BlockRxBuffer(void) {
    unsigned ChanCnt;
    for (ChanCnt = 0; ChanCnt < CHAN_MAX; ChanCnt++) {
        if (ChanCnt != CHAN_MESSAGE && ChanCnt != CHAN_ANALOGAB) {
            if(Block_RxBuffer[ChanCnt]) {
                CA_FREE(Block_RxBuffer[ChanCnt]);
                Block_RxBuffer[ChanCnt] = NULL;
            }
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialisierung
\*-------------------------------------------------------------------------------------------------------------------*/ 
int BLK_Init(unsigned int Base,
              unsigned int Irq,
              void (*OnOpenReady)(BCHAN),
              void (*OnCloseReady)(BCHAN),
              void (*OnRx)(BCHAN, BYTE *, unsigned int, unsigned int),
              unsigned int (*OnTx)(BCHAN, BYTE **, unsigned int *),
              void (*OnError)(BCHAN, unsigned int),
              void (*SetTimer)(unsigned int, unsigned int),
              void (*StopTimer)(unsigned int),
              unsigned int MaxBlockSize)
{
    int InitFailed = FALSE; 
    unsigned int ChanCnt;

    PARAM_NOT_USED(BLKProjectRevision);

    PARAM_NOT_USED(Irq);    /* PCI: IRQ wird vom BS festgelegt */
    
    E1_OpenReadyFunc  = OnOpenReady;   
    E1_CloseReadyFunc = OnCloseReady;
    E1_TxFunc         = OnTx;
    E1_RxFunc         = OnRx;
    E1_ErrFunc        = OnError;
    E1_SetTimerFunc   = SetTimer;
    E1_StopTimerFunc  = StopTimer;

	for (ChanCnt = 0; ChanCnt < BCHAN_MAX; ChanCnt++)
    {
	    BChannelMap[ChanCnt] = NO_CHAN;
		BChannelSIPLoop[ChanCnt] = NO_CHAN;
	}

    E1_TimeBase = 0;

    Block_BuffSize = MaxBlockSize;
    for (ChanCnt = 0; ChanCnt < CHAN_MAX; ChanCnt++)
    {
        if (ChanCnt == CHAN_MESSAGE || ChanCnt == CHAN_ANALOGAB)
        {
            Block_RxBuffer[ChanCnt] = NULL;
        }
        else
        {
            Block_RxBuffer[ChanCnt] = CA_MALLOC(Block_BuffSize);
            if (Block_RxBuffer[ChanCnt] == NULL)
            {
                InitFailed = TRUE;
            }
        }
        Block_Active[ChanCnt]       = FALSE;
        Block_ClosePending[ChanCnt] = FALSE;

        Block_RxLength[ChanCnt]     = 0;
        Block_RxError[ChanCnt]      = FALSE;
        Block_TxBuffer[ChanCnt]     = NULL;
        Block_TxLength[ChanCnt]     = 0;
        Block_TxReadCount[ChanCnt]  = 0;

		Block_SIPLoopBChan[ChanCnt] = NO_CHAN;
		Block_SIPLoopTxLength[ChanCnt] = 0;
		Block_SIPLoopTxBuffer[ChanCnt] = NULL;
    }

    Block_QueueInit();
    if (InitFailed == FALSE) {
        InitFailed = UBIK2UL_Init();
    }
    if (InitFailed == FALSE)
    {
		if (Transparent_Init(CAP_MVCommCtrlInd) == 0) {
            E1_SetTxBlockSize(BCHAN_B1, UL_TRANSFER_SIZE); /* setzt die Blocksize für alle B-Channel */
   	    	Block_InitStatus = INIT_OK;
		}
	}

    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MAIN] = DEBUG_LEVEL_INFO;
    /*--- BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MSG] = DEBUG_LEVEL_INFO; ---*/
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MSG] = DEBUG_LEVEL_TRACE;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: init %s, %s, %s %s \n", InitFailed ? "failed" : "done", "AR7", __DATE__, __TIME__));

    if(InitFailed) Free_BlockRxBuffer();
    return InitFailed;
} 

/*-------------------------------------------------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deinit(void)
{
    
	Transparent_Deinit();
    UBIK2UL_Deinit();
    Block_QueueDeinit();

    E1_OpenReadyFunc  = NULL;   /* Verknüpfung mit E1 lösen */  
    E1_CloseReadyFunc = NULL;
    E1_TxFunc         = NULL;
    E1_RxFunc         = NULL;
    E1_ErrFunc        = NULL;
    E1_SetTimerFunc   = NULL;
    E1_StopTimerFunc  = NULL;

    Free_BlockRxBuffer();
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: exit done! "));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Hardware scharfschalten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Start(void)
{
    struct _ar7ubik2_link_message_toubik2 Message;
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: start\n"));
    Message.Channel = logic_chan_Messages;
    Message.Command = link_command_global_start;
    Message.Param = link_param_none;
    Block_SendMessage((unsigned char*)&Message, sizeof(Message));
}

/*---------------------------------------------------------------------------*\
 * Gibt es noch unbenutzten B-Kanal Kontroller?
\*---------------------------------------------------------------------------*/
unsigned int BLK_TestForFreeHWChannel(unsigned int BChan)
{
	if (ChanToBChan(CHAN_B1) == NO_CHAN) return TRUE;
	if (ChanToBChan(CHAN_B2) == NO_CHAN) return TRUE;
	if (ChanToBChan(CHAN_B3) == NO_CHAN) return TRUE;
	if (BChannelMap[BChan] != NO_CHAN) return TRUE;

	return FALSE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Auswahl des HW-Channels anhand der channel-allocation-info
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc, unsigned char* RxSlot, unsigned char* TxSlot)
{
	unsigned int Chan;

    /* die einfachen Fälle: */
    switch (BChan)
    {
        case BCHAN_D:
        case (BCHAN_D + 1):
            return CHAN_D;
        case BCHAN_DNT:
            return CHAN_DNT;
        default:
            /* alle andere Fälle weiter unten behandeln */
            break;
    }

    /* ab hier bitte nur noch B-Kanäle */
	if ((BChan < BCHAN_B1) || (BChan >= BCHAN_MAX))
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                     ("[%x]BLK: SelectChan: wrong BChan\n", BChan));
		return NO_CHAN;
	}

	EnterCritical();
    if (ChannelAlloc == NULL)
    {
        BChannelMap[BChan] = NO_CHAN;
		/* SIP_LOOP */
		for (Chan = 0; Chan < BCHAN_MAX; Chan++)
        {
			if (BChannelSIPLoop[Chan] == BChan)
            {
				BChannelSIPLoop[Chan] = NO_CHAN;
				break;
			}
		}
    	for (Chan = 0; Chan < CHAN_D; Chan++)
        {
			if (Block_SIPLoopBChan[Chan] == BChan)
            {
				Block_SIPLoopBChan[Chan] = NO_CHAN;
				Block_SIPLoopTxLength[Chan] = 0;
				Block_SIPLoopTxBuffer[Chan] = NULL;
				break;
			}
    	}
	    LeaveCritical();
	    return NO_CHAN;
    }

    Chan = BChannelMap[BChan];
    if (BChan >= BCHAN_VOIP1_) {
    	if (((ChannelAlloc[BCHAN_B1 + 1] & 0x07f) == 0x7f) ||
			((ChannelAlloc[BCHAN_B2 + 1] & 0x07f) == 0x7f))
		{
			/* SIP_LOOP */
			/* Local Loop fuer SIP-Normalverbindungs-Slots hier */
			BChannelMap[BChan] = NO_CHAN;
			if (BChan == (BCHAN_VOIP1 + BCHAN_VIRTUAL_SIP_OFFSET))
			{
				Chan = BChannelMap[BCHAN_VOIP1];
				BChannelSIPLoop[BCHAN_VOIP1] = BChan;
			}
			else if (BChan == (BCHAN_VOIP2 + BCHAN_VIRTUAL_SIP_OFFSET))
			{
				Chan = BChannelMap[BCHAN_VOIP2];
				BChannelSIPLoop[BCHAN_VOIP2] = BChan;
			}
			else if (BChan == (BCHAN_VOIP3 + BCHAN_VIRTUAL_SIP_OFFSET))
			{
				Chan = BChannelMap[BCHAN_VOIP3];
				BChannelSIPLoop[BCHAN_VOIP3] = BChan;
			}
			else
			{
				LeaveCritical();
				return NO_CHAN; /* leider nix vernuenftiges */
			}
			if (Chan != NO_CHAN) /* jetzt schon zuweisen */
			{
				Block_SIPLoopTxLength[Chan] = 0;
				Block_SIPLoopTxBuffer[Chan] = NULL;
				Block_SIPLoopBChan[Chan] = BChan;
			}
			LeaveCritical();
			return CHAN_MAX;
		}
	}
    if ((ChannelAlloc[BCHAN_B1 + 1] == 0) && (ChannelAlloc[BCHAN_B2 + 1] == 0) &&
        (ChannelAlloc[BCHAN_B1_ + 1] == 0) && (ChannelAlloc[BCHAN_B2_ + 1] == 0) &&
        (ChannelAlloc[BCHAN_B1NT + 1] == 0) && (ChannelAlloc[BCHAN_B2NT + 1] == 0) &&
        (ChannelAlloc[BCHAN_POTS + 1] == 0))
    {
        /* SIP_LOOP */
        /* Local Loop fuer SIP-Festverbindungs-Slots hier */
        BChannelMap[BChan] = NO_CHAN;
        if ((ChannelAlloc[BCHAN_VOIP1 + 1] & 0x07f) == 0x7f)
        {
            Chan = BChannelMap[BCHAN_VOIP1];
            BChannelSIPLoop[BCHAN_VOIP1] = BChan;
        }
        else if ((ChannelAlloc[BCHAN_VOIP2 + 1] & 0x07f) == 0x7f)
        {
            Chan = BChannelMap[BCHAN_VOIP2];
            BChannelSIPLoop[BCHAN_VOIP2] = BChan;
        }
        else if ((ChannelAlloc[BCHAN_VOIP3 + 1] & 0x07f) == 0x7f)
        {
            Chan = BChannelMap[BCHAN_VOIP3];
            BChannelSIPLoop[BCHAN_VOIP3] = BChan;
        }
        else
        {
            LeaveCritical();
            return NO_CHAN; /* leider nix vernuenftiges */
        }
        if (Chan != NO_CHAN) /* jetzt schon zuweisen */
        {
            Block_SIPLoopTxLength[Chan] = 0;
            Block_SIPLoopTxBuffer[Chan] = NULL;
            Block_SIPLoopBChan[Chan] = BChan;
        }
        LeaveCritical();
        return CHAN_MAX;
    }

    /* B-Kanal-Controller festlegen, falls wir noch keinen haben */
    if (Chan == NO_CHAN) 
    { 
        if ((BChan < BCHAN_VOIP1) && (ChanToBChan(CHAN_B3) == NO_CHAN)) /* alle nicht VOIP erst 3. MH versuchen */
        {
            Chan = CHAN_B3;
        }
        else if (ChanToBChan(CHAN_B1) == NO_CHAN) /* CHAN_B1 schon belegt? */
        {
            Chan = CHAN_B1;
        }
        else if (ChanToBChan(CHAN_B2) == NO_CHAN) /* CHAN_B2 schon belegt? */
        {
            Chan = CHAN_B2;
        }
        else if (ChanToBChan(CHAN_B3) == NO_CHAN) /* CHAN_B3 schon belegt? */
        {
            Chan = CHAN_B3;
        }
        else
        {
            /* leider keinen freien B-Kanal-Controller gefunden */
            LeaveCritical();
            return NO_CHAN; 
        }
        /* SIP_LOOP */
        Block_SIPLoopBChan[Chan] = BChannelSIPLoop[BChan];
        Block_SIPLoopTxLength[Chan] = 0;
        Block_SIPLoopTxBuffer[Chan] = NULL;
    }

    if ((ChannelAlloc[BCHAN_B1 + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
        if (BChan <= BCHAN_B2_) {
           *RxSlot = BCHAN_B1; 
           *TxSlot = BCHAN_B1; 
        } else {
           *RxSlot = BChan; 
           *TxSlot = BChan; 
        }
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_B2 + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
        if (BChan <= BCHAN_B2_) {
	    	*RxSlot = BCHAN_B2; 
	    	*TxSlot = BCHAN_B2; 
        } else {
           *RxSlot = BChan; 
           *TxSlot = BChan; 
        }
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_B1_ + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
	    *RxSlot = BCHAN_B1; 
	    *TxSlot = BCHAN_B1; 
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_B2_ + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
	    *RxSlot = BCHAN_B2; 
	    *TxSlot = BCHAN_B2; 
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_B1NT + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
        *RxSlot = BCHAN_B1NT; 
        *TxSlot = BCHAN_B1NT; 
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_B2NT + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
        *RxSlot = BCHAN_B2NT; 
        *TxSlot = BCHAN_B2NT; 
        LeaveCritical();
        return Chan;
    }
    else if ((ChannelAlloc[BCHAN_POTS + 1] & 0x07f) == 0x7f)
    {
        BChannelMap[BChan] = Chan;
        *RxSlot = BCHAN_POTS; 
        *TxSlot = BCHAN_POTS; 
        LeaveCritical();
        return Chan;
    } /* alles andere wird nicht unterstuetzt */
    BChannelMap[BChan] = NO_CHAN;

	LeaveCritical();
	return NO_CHAN;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanalnummern-Konvertierung
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BChanToChan(unsigned int BChan)
{
    switch (BChan)
    {
        case BCHAN_B1:
        case BCHAN_B2:
        case BCHAN_B1_:
        case BCHAN_B2_:
        case BCHAN_B1NT:
        case BCHAN_B2NT:
        case BCHAN_POTS:
        case BCHAN_VOIP1:
        case BCHAN_VOIP2:
        case BCHAN_VOIP3:
            return BChannelMap[BChan];
        case BCHAN_D:
        case (BCHAN_D + 1):
            return CHAN_D;
        case BCHAN_DNT:
            return CHAN_DNT;
        default:
            return NO_CHAN;
    }
}

unsigned int ChanToBChan(unsigned int Chan)
{
    switch (Chan)
    {
        case CHAN_B1:
        case CHAN_B2:
        case CHAN_B3:
            if (BChannelMap[BCHAN_B1] == Chan)
                return BCHAN_B1;
            else if (BChannelMap[BCHAN_B2] == Chan)
                return BCHAN_B2;
            else if (BChannelMap[BCHAN_B1_] == Chan)
                return BCHAN_B1_;
            else if (BChannelMap[BCHAN_B2_] == Chan)
                return BCHAN_B2_;
            else if (BChannelMap[BCHAN_B1NT] == Chan)
                return BCHAN_B1NT;
            else if (BChannelMap[BCHAN_B2NT] == Chan)
                return BCHAN_B2NT;
            else if (BChannelMap[BCHAN_POTS] == Chan)
                return BCHAN_POTS;
            else if (BChannelMap[BCHAN_VOIP1] == Chan)
                return BCHAN_VOIP1;
            else if (BChannelMap[BCHAN_VOIP2] == Chan)
                return BCHAN_VOIP2;
            else if (BChannelMap[BCHAN_VOIP3] == Chan)
                return BCHAN_VOIP3;
            else 
                return NO_CHAN;
        case CHAN_D:
            return BCHAN_D;
        case CHAN_DNT:
            return BCHAN_DNT;
        default:
            return NO_CHAN;
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Einschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_EnableTimer(void) 
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("BLK: enable timer (not supported)\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ausschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DisableTimer(void) 
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("BLK: disable timer (not suppoerted)\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Karten-Controller prüfen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int CheckController(unsigned int CardBase, unsigned int* CardInfo)
{
    PARAM_NOT_USED(CardBase);
    PARAM_NOT_USED(CardInfo);

    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * EEPROM auslesen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_EepromReadBuffer(unsigned int Controller, unsigned char* Buffer, unsigned int ByteCount)
{
    PARAM_NOT_USED(Controller);
    PARAM_NOT_USED(Buffer);
    PARAM_NOT_USED(ByteCount);

    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerDown(void)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: PowerDown() not supported\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aufwachen aus "Power Down"
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerUp(unsigned int Initialize)
{
    PARAM_NOT_USED(Initialize);
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: BLK_PowerUp() not supported!\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Scheduler-Poll
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Poll(void)
{
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * IRQ-Handler, wird nicht verwendet -> statt dessen ubik2_ul-Schnittstelle
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int _cdecl CM_HandleEvents(void)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: CM_HandleEvents() not supported, should not be used!\n"));
    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * E1-Timer-Handler, wird nicht verwendet
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HandleTimer(void)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: BLK_HandleTimer() not supported\n"));
}

