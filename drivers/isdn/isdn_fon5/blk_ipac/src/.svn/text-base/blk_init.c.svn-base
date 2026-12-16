/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_init.c 1.5 2004/04/21 12:40:53Z strevisany Exp $
 *
 * $Log: blk_init.c $
 * Revision 1.5  2004/04/21 12:40:53Z  strevisany
 * Revision 1.4  2004/02/24 11:46:11Z  NPansch
 * - NP: Bugfix: fehlender Rückgabewert
 * Revision 1.3  2004/02/23 09:45:25Z  strevisany
 * Revision 1.2  2004/02/20 10:42:44Z  strevisany
 * Revision 1.1.1.5  2004/02/12 11:05:43Z  NPansch
 * - NP: CAP_MVCommCtrlInd() ist im Stack implementiert
 * Revision 1.1.1.4  2004/02/12 10:57:33Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.13  2002/04/10 13:03:33Z  NPansch
 * - NP: Bugfix: PowerUp nach Hibernate / outgoing call
 * Revision 1.12  2001/07/23 08:45:42Z  NPansch
 * - NP: BugFix: Timer richtig anhalten/abschalten
 * Revision 1.11  2001/02/01 14:24:46Z  NPansch
 * - NP: ISAC-SX workaround für Synchronisierung
 * --- Added comments ---  NPansch [2001/02/01 14:27:44Z]
 * - NP: aktiven D-Kanal bei PowerUp an E1 melden
 * Revision 1.10  2000/08/04 09:16:48Z  NPansch
 * - NP: Definition von assert() jetzt in basetype.h;
 *       Umbau / Ergänzungen für F!C PCI II; Powermanagement
 * Revision 1.9  2000/07/20 08:48:34Z  NPansch
 * - NP: ProjectRevision-String eingeführt
 * Revision 1.8  2000/06/30 07:57:19Z  NPansch
 * - NP: nutzlose Leiche beseitigt
 * Revision 1.7  2000/06/30 07:32:07Z  NPansch
 * - NP: channel allocation (Festverbindung) vollständig implementiert
 * Revision 1.6  2000/06/29 08:19:21Z  NPansch
 * - NP: Block_Active-Flag initialisieren
 * Revision 1.5  1999/11/17 11:00:54Z  NPansch
 * - NP: Enter/LeaveCacheSensitiveCode() in OS-Lib implementiert
 * Revision 1.4  1999/10/08 14:20:10Z  NPansch
 * - NP: Scharfschalten der Interrupts verlegt
 * Revision 1.3  1999/09/16 15:54:07Z  NPansch
 * - NP: Initialisierung überarbeitet
 * Revision 1.2  1999/09/10 11:01:40Z  NPansch
 * - NP: BLK-Schnittstellenänderung für Auslesen des EEPROMs
 * Revision 1.1  1999/08/06 13:31:52Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/* Es muß ein Controller definiert sein, sonst fehlen wichtige Zeilen. */
#if !defined(__AR7__)
#error unkown controller
#endif

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include <linux/string.h>

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "lower.h"
#include "critical.h"
#include "transparent.h"
#include "blk_isac.h"
#include "echo.h"
#if defined(NT_MODE)
#include "spi_ebene2.h"
#include "debug.h"
#endif

static char* BLKProjectRevision = "[BLK_IPACX=$ProjectRevision: 1.43.1.5 $]";

static unsigned int BChannelMap[BCHAN_MAX]; /* Zuordnung zwischen Stack-Kanalnummer  */
                                    /* (BChan) und HW-Kanalnummer (Chan)     */
static unsigned int BChannelSIPLoop[BCHAN_MAX]; /* Zuordnung zwischen Stack-Kanalnummer  */
#if defined(NT_MODE)
static unsigned int FirstPoll;
#endif/*--- #if defined(NT_MODE) ---*/
/*---------------------------------------------------------------------------*\
 * global
\*---------------------------------------------------------------------------*/
#if defined(ISACSX_SYNC_WORKAROUND)
unsigned int        Block_ISACSXBugDetect;    /* 0 = inaktiv */
unsigned int        Block_TimerActive;
#endif

unsigned int        Block_InitStatus = INIT_RESET;    /* Initialisierung */
unsigned int        Block_BuffSize;             /* Maxgröße Rx/Tx-Puffer */

unsigned int        Block_FifoSize[CHAN_MAX];      /* 32 / 64 Byte B-Kanal-FIFOs      */
unsigned int        Block_RegBase[CHAN_MAX];    /* Basisadresse für Chipregister */
unsigned int        Block_FifoBase[CHAN_MAX];   /* Basisadresse der Daten-FIFOs  */
unsigned int        Block_Proto[CHAN_MAX];      /* Protokoll (HDLC / TRANSP) */
unsigned int        Block_EC[CHAN_MAX];      	/* EC on/off */
unsigned int        Block_Active[CHAN_MAX];
unsigned int        Block_ClosePending[CHAN_MAX];

unsigned char*      Block_RxBuffer[CHAN_MAX];
unsigned int        Block_RxLength[CHAN_MAX];
unsigned int        Block_RxError[CHAN_MAX];
unsigned int        Block_RxFlush[CHAN_MAX];

unsigned char*      Block_TxBuffer[CHAN_MAX];
unsigned int        Block_TxLength[CHAN_MAX];
unsigned int        Block_TxReadCount[CHAN_MAX];
unsigned int        Block_TxBusy[CHAN_MAX];

unsigned int		Block_SIPLoopBChan[CHAN_MAX];
unsigned int		Block_SIPLoopTxLength[CHAN_MAX];
unsigned char*		Block_SIPLoopTxBuffer[CHAN_MAX];

/*---------------------------------------------------------------------------*\
 * Abstraktionsschicht für D-Kanal-HardWare (DHW)
\*---------------------------------------------------------------------------*/
void          (*DHW_Init)(void);
void          (*DHW_ResetTransmitter)(unsigned int);
void          (*DHW_ResetReceiver)(unsigned int);
void          (*DHW_SendFifo)(unsigned int);
void          (*DHW_SendFifoFrameEnd)(unsigned int);
void          (*DHW_ReleaseRFifo)(unsigned int);
void          (*DHW_SendCICommand)(unsigned int);
unsigned char (*DHW_GetCIIndication)(void);
unsigned int  (*DHW_RxCount)(unsigned int);
unsigned int  (*DHW_FrameValid)(unsigned char);
unsigned char (*DHW_IRStatus)(unsigned int);
unsigned char DHW_CICommand[16];

/*---------------------------------------------------------------------------*\
 * Callback-Funktionen aus der Ebene 1
\*---------------------------------------------------------------------------*/
void         (*E1_OpenReadyFunc)(BCHAN);
void         (*E1_CloseReadyFunc)(BCHAN);
void         (*E1_RxFunc)(BCHAN, BYTE *, unsigned int, unsigned int);
unsigned int (*E1_TxFunc)(BCHAN, BYTE **, unsigned int *);
void         (*E1_ErrFunc)(BCHAN, unsigned int);
void         (*E1_SetTimerFunc)(unsigned int, unsigned int);
void         (*E1_StopTimerFunc)(unsigned int);


/*---------------------------------------------------------------------------*\
 * IC Callback-Funktionen
\*---------------------------------------------------------------------------*/
void           (*IC_RxFunc)(BCHAN, BYTE *, unsigned int);
unsigned int   (*IC_TxFunc)(BCHAN, BYTE **, unsigned int *);

/*---------------------------------------------------------------------------*\
 * Initialisierung
\*---------------------------------------------------------------------------*/
int BLK_IC_Init(void (*OnRx)(BCHAN, BYTE *, unsigned int),
                unsigned int(*OnTx)(BCHAN, BYTE **, unsigned int *)) {
    IC_RxFunc = OnRx;
    IC_TxFunc = OnTx;

    return 0; /* ToDo !!! */
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BLK_IC_Deinit(void) {
    IC_RxFunc = NULL;
    IC_TxFunc = NULL;
}

/*---------------------------------------------------------------------------*\
 * Wartenfunktion
\*---------------------------------------------------------------------------*/
void Block_Wait(unsigned int MSec)
{
    MSec = CA_MSEC() + ((MSec * MSEC_PER_SEC) / 1000);
    while (CA_MSEC() < MSec) {};
}

/*---------------------------------------------------------------------------*\
 * Hardware-Reset
\*---------------------------------------------------------------------------*/
static void Reset(void)
{
    Block_WriteISACSX(ISACSX_SRES, 0xFF);
    /* WICHTIG: nach Reset mindestens 1 ms lang kein Registerzugriff erlaubt */
    Block_Wait(10);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Free_BlockRxBuffer(void) {
    unsigned ChanCnt;
    for (ChanCnt = 0; ChanCnt < CHAN_MAX; ChanCnt++) {
        if(Block_RxBuffer[ChanCnt]) {
            CA_FREE(Block_RxBuffer[ChanCnt]);
            Block_RxBuffer[ChanCnt] = NULL;
        }
    }
}

/*---------------------------------------------------------------------------*\
 * Initialisierung
\*---------------------------------------------------------------------------*/
extern void CAP_MVCommCtrlInd(const unsigned char *buf, int len);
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
#if defined(NT_MODE)
    unsigned int BaseNT = Base - 0x02000000;
#endif

    PARAM_NOT_USED(BLKProjectRevision);

    PARAM_NOT_USED(Irq);    /* PCI: IRQ wird vom BS festgelegt */

    E1_OpenReadyFunc  = OnOpenReady;
    E1_CloseReadyFunc = OnCloseReady;
    E1_TxFunc         = OnTx;
    E1_RxFunc         = OnRx;
    E1_ErrFunc        = OnError;
    E1_SetTimerFunc   = SetTimer;
    E1_StopTimerFunc  = StopTimer;

	for (ChanCnt = 0; ChanCnt < BCHAN_MAX; ChanCnt++)  {
	    BChannelMap[ChanCnt] = NO_CHAN;
		BChannelSIPLoop[ChanCnt] = NO_CHAN;
	}


    /* Mapping:                    */
/* AR7: hier die ISAC-SX-Basis-Adresse merken */
    Block_RegBase[CHAN_B1]  = Base + ISACSX_ISTAB_A - ISACSX_ISTAD;
    Block_RegBase[CHAN_B2]  = Base + ISACSX_ISTAB_B - ISACSX_ISTAD;
    Block_RegBase[CHAN_D]   = Base;
    Block_FifoBase[CHAN_B1] = Base + ISACSX_BFIFO_A;
    Block_FifoBase[CHAN_B2] = Base + ISACSX_BFIFO_B;
    Block_FifoBase[CHAN_D]  = Base + ISACSX_DFIFO;
#if defined(NT_MODE)
    Block_RegBase[CHAN_B1NT]  = BaseNT + ISACSX_ISTAB_A - ISACSX_ISTAD;
    Block_RegBase[CHAN_B2NT]  = BaseNT + ISACSX_ISTAB_B - ISACSX_ISTAD;
    Block_RegBase[CHAN_DNT]   = BaseNT;
    Block_FifoBase[CHAN_B1NT] = BaseNT + ISACSX_BFIFO_A;
    Block_FifoBase[CHAN_B2NT] = BaseNT + ISACSX_BFIFO_B;
    Block_FifoBase[CHAN_DNT]  = BaseNT + ISACSX_DFIFO;
#endif


    E1_TimeBase = 0;

    Block_BuffSize = MaxBlockSize;
    for (ChanCnt = 0; ChanCnt < CHAN_MAX; ChanCnt++)
    {
        Block_RxBuffer[ChanCnt] = CA_MALLOC(Block_BuffSize);
	    if(Block_RxBuffer[ChanCnt] == NULL)
        {
            InitFailed = TRUE;
            break;
        }
        Block_Active[ChanCnt]       = FALSE;
		Block_EC[ChanCnt]       	= FALSE;
        Block_ClosePending[ChanCnt] = FALSE;

        Block_RxLength[ChanCnt]     = 0;
        Block_RxError[ChanCnt]      = FALSE;
        Block_TxBuffer[ChanCnt]     = NULL;
        Block_TxLength[ChanCnt]     = 0;
        Block_TxReadCount[ChanCnt]  = 0;
        Block_TxBusy[ChanCnt]       = FALSE;
        Block_FifoSize[ChanCnt]     = (ChanCnt == CHAN_D
#if defined(NT_MODE)
                                       || ChanCnt == CHAN_DNT
#endif
                                      ) ? ISACSX_DFIFO_SIZE : ISACSX_BFIFO_SIZE;

		Block_SIPLoopBChan[ChanCnt] = NO_CHAN;
		Block_SIPLoopTxLength[ChanCnt] = 0;
		Block_SIPLoopTxBuffer[ChanCnt] = NULL;
    }

#if defined(ISACSX_SYNC_WORKAROUND)
    Block_ISACSXBugDetect = 0;
    Block_TimerActive = FALSE;
#endif

    DHW_Init                    = ISACSX_Init;
    DHW_ResetTransmitter        = ISACSX_ResetTransmitter;
    DHW_ResetReceiver           = ISACSX_ResetReceiver;
    DHW_SendFifo                = ISACSX_SendFifo;
    DHW_SendFifoFrameEnd        = ISACSX_SendFifoFrameEnd;
    DHW_ReleaseRFifo            = ISACSX_ReleaseRFifo;
    DHW_SendCICommand           = ISACSX_SendCICommand;
    DHW_GetCIIndication         = ISACSX_GetCIIndication;
    DHW_RxCount                 = ISACSX_RxCount;
    DHW_FrameValid              = ISACSX_FrameValid;
    DHW_IRStatus                = ISACSX_IRStatus;
    DHW_CICommand[CIC_TIM_CMD]  = ISACSX_CIX0_TIM;
    DHW_CICommand[CIC_RS_CMD]   = ISACSX_CIX0_RS;
    DHW_CICommand[CIC_AR8_CMD]  = ISACSX_CIX0_AR8;
    DHW_CICommand[CIC_AR10_CMD] = ISACSX_CIX0_AR10;
    DHW_CICommand[CIC_ARL_CMD]  = ISACSX_CIX0_ARL;
    DHW_CICommand[CIC_DIU_CMD]  = ISACSX_CIX0_DIU;

    Reset();    /* Hardware reset */
#if defined(NT_MODE)
    Spi2_Init(MaxBlockSize);
    FirstPoll = TRUE;
#endif

    if (InitFailed == FALSE) {
		if (Transparent_Init(CAP_MVCommCtrlInd) == 0) {
            E1_SetTxBlockSize(BCHAN_B1, ISACSX_BFIFO_SIZE); /* setzt die Blocksize für alle B-Channel */
   	    	Block_InitStatus = INIT_OK;
		}
	}
#ifdef ECHO_CANCEL
    Echo_Init();
#endif
#if defined(NT_MODE)
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_SPI] = DEBUG_LEVEL_TRACE;
#endif
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: init %s, %s, Base:0x%x, IRQ:0x%x, %s %s FIFO[B1]=%d FIFO[B2]=%d FIFO[D]=%d\n",
              InitFailed ? "failed" : "done",
              "AR7",
              Base, Irq, __DATE__, __TIME__, Block_FifoSize[CHAN_B1], Block_FifoSize[CHAN_B2], Block_FifoSize[CHAN_D]);
#endif

    if(InitFailed) Free_BlockRxBuffer();
    return InitFailed;
}

/*---------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*---------------------------------------------------------------------------*/
void BLK_Deinit(void)
{

    /* Timer abschalten, um keine IRQ-Meldung im StatusReg0 mehr */
    /* zu erzeugen.                                              */
	Transparent_Deinit();

    Block_WriteISACSX(ISACSX_TIMR2, 0);

    Reset();              /* Hardware-Reset */
#if defined(NT_MODE)
    Spi2_Deinit();
#endif

    E1_OpenReadyFunc  = NULL;   /* Verknüpfung mit E1 lösen */
    E1_CloseReadyFunc = NULL;
    E1_TxFunc         = NULL;
    E1_RxFunc         = NULL;
    E1_ErrFunc        = NULL;
    E1_SetTimerFunc   = NULL;
    E1_StopTimerFunc  = NULL;

    Free_BlockRxBuffer();
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: exit done! ");
#endif
}

/*---------------------------------------------------------------------------*\
 * Hardware scharfschalten
\*---------------------------------------------------------------------------*/
void BLK_Start(void)
{
    DHW_Init();
#if defined(NT_MODE)
    /*--- Spi2_Start(); ---*/
    /*--- Block_DECTStart(); ---*/
    /* ToDo: SDS nach erstem Spi-Empfang */
#endif
    BLK_EnableTimer();
}

/*---------------------------------------------------------------------------*\
 * Gibt es noch unbenutzten B-Kanal Kontroller?
\*---------------------------------------------------------------------------*/
unsigned int BLK_TestForFreeHWChannel(unsigned int BChan) {
	if (ChanToBChan(CHAN_B1) == NO_CHAN) return TRUE;
	if (ChanToBChan(CHAN_B2) == NO_CHAN) return TRUE;
	if (BChannelMap[BChan] != NO_CHAN) return TRUE;

#if !defined(NO_BLK_DEBUG)
	CA_PRINTF("[%x]BLK: TestForFreeHWChannel (B1 used by %x; B2 used by %x;)\n",BChan,ChanToBChan(CHAN_B1),ChanToBChan(CHAN_B2));
#endif
	return FALSE;
}

/*---------------------------------------------------------------------------*\
 * Auswahl des HW-Channels anhand der channel-allocation-info
\*---------------------------------------------------------------------------*/
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc)
{
	unsigned int Chan;
	if ((BChan == BCHAN_D) || (BChan == (BCHAN_D + 1)))
        return CHAN_D;

#if defined(NT_MODE)
	if (BChan == BCHAN_DNT)
        return CHAN_DNT;

    if (BChan == BCHAN_B1NT || BChan == BCHAN_B2NT)
    {
        return NO_CHAN;
    }
#endif

    /* ChannelAlloc muß gesetzt sein (vird bei default in E1 gesetzt) */
    /*--- assert((((ChannelAlloc[1] & 0x7f) == 0x7f) && ChannelAlloc[2] == 0) || ---*/
           /*--- (((ChannelAlloc[2] & 0x7f) == 0x7f) && ChannelAlloc[1] == 0) ); ---*/
    /*--- assert((BChan >= BCHAN_B1) && (BChan < BCHAN_MAX)); ---*/
	if ((BChan < BCHAN_B1) || (BChan >= BCHAN_MAX)) {
#if !defined(NO_BLK_DEBUG)
	    CA_PRINTF("[%x]BLK: SelectChan wrong BChan\n",BChan);
#endif
		return NO_CHAN;
	}

	EnterCritical();
    if (ChannelAlloc == NULL) {
        Chan = BChannelMap[BChan];
        if (Chan <= CHAN_B2)
			Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(Chan), 28+Chan); /* auf Slot 28+Chan wegen CDA_Loops */

        BChannelMap[BChan] = NO_CHAN;
		/* SIP_LOOP */
		for (Chan = 0; Chan < BCHAN_MAX; Chan++)  {
			if (BChannelSIPLoop[Chan] == BChan) {
				BChannelSIPLoop[Chan] = NO_CHAN;
				break;
			}
		}
    	for (Chan = 0; Chan < CHAN_D; Chan++) {
			if (Block_SIPLoopBChan[Chan] == BChan) {
				Block_SIPLoopBChan[Chan] = NO_CHAN;
				Block_SIPLoopTxLength[Chan] = 0;
				Block_SIPLoopTxBuffer[Chan] = NULL;
				break;
			}
    	}
    } else {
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
#if defined(NT_MODE)
    		(ChannelAlloc[BCHAN_B1NT + 1] == 0) && (ChannelAlloc[BCHAN_B2NT + 1] == 0) &&
#endif
    		(ChannelAlloc[BCHAN_POTS + 1] == 0) && (ChannelAlloc[BCHAN_IC2 + 1] == 0)
    		) {
			/* SIP_LOOP */
    		/* Local Loop fuer SIP-Festverbindungs-Slots hier */
			BChannelMap[BChan] = NO_CHAN;
			if ((ChannelAlloc[BCHAN_VOIP1 + 1] & 0x07f) == 0x7f) {
				Chan = BChannelMap[BCHAN_VOIP1];
				BChannelSIPLoop[BCHAN_VOIP1] = BChan;
			} else if ((ChannelAlloc[BCHAN_VOIP2 + 1] & 0x07f) == 0x7f) {
				Chan = BChannelMap[BCHAN_VOIP2];
				BChannelSIPLoop[BCHAN_VOIP2] = BChan;
			} else {
				LeaveCritical();
        		return NO_CHAN; /* leider nix vernuenftiges */
			}
			if (Chan != NO_CHAN) { /* jetzt schon zuweisen */
				Block_SIPLoopTxLength[Chan] = 0;
				Block_SIPLoopTxBuffer[Chan] = NULL;
				Block_SIPLoopBChan[Chan] = BChan;
			}
			LeaveCritical();
			return CHAN_MAX;
    	} else if (Chan == NO_CHAN) { /* haben wir noch keinen B-Kanal-Controller */
            if (ChanToBChan(CHAN_B1) == NO_CHAN) {
                Chan = CHAN_B1;
            } else if (ChanToBChan(CHAN_B2) == NO_CHAN) {
                Chan = CHAN_B2;
            } else {
        		LeaveCritical();
        		return NO_CHAN; /* leider keinen freien B-Kanal-Controller gefunden */
			}
			/* SIP_LOOP */
			Block_SIPLoopBChan[Chan] = BChannelSIPLoop[BChan];
			Block_SIPLoopTxLength[Chan] = 0;
			Block_SIPLoopTxBuffer[Chan] = NULL;
        }
        if ((ChannelAlloc[BCHAN_B1 + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
            if (BChan <= BCHAN_B2_) {
                ISACSX_SelectSlot(Chan, 0x80);
            } else {
                ISACSX_SelectSlot(Chan, BChan);
#if defined(HACK)
    ISACSX_SelectSlot(Chan, BCHAN_POTS | 0x80);
    Block_WriteISACSX(ISACSX_CDA_TSDP20, 0x04);
    Block_WriteISACSX(ISACSX_CDA_TSDP21, 0x05);
    Block_WriteISACSX(ISACSX_CDA2_CR, ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_I0 | ISACSX_CDA2_CR_EN_O0 | ISACSX_CDA2_CR_SWAP);
#endif /* defined(HACK) */

            }
            return Chan;
        } else if ((ChannelAlloc[BCHAN_B2 + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
            if (BChan <= BCHAN_B2_) {
                ISACSX_SelectSlot(Chan, 0x81);
            } else {
                ISACSX_SelectSlot(Chan, BChan);
#if defined(HACK)
    ISACSX_SelectSlot(Chan, BCHAN_POTS | 0x80);
    Block_WriteISACSX(ISACSX_CDA_TSDP20, 0x04);
    Block_WriteISACSX(ISACSX_CDA_TSDP21, 0x05);
    Block_WriteISACSX(ISACSX_CDA2_CR, ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_I0 | ISACSX_CDA2_CR_EN_O0 | ISACSX_CDA2_CR_SWAP);
#endif /* defined(HACK) */
            }
            return Chan;
        } else if ((ChannelAlloc[BCHAN_B1_ + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, 0x80);
            return Chan;
        } else if ((ChannelAlloc[BCHAN_B2_ + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, 0x81);
            return Chan;
#if defined(NT_MODE)
        } else if ((ChannelAlloc[BCHAN_B1NT + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, BCHAN_B1NT | 0x80);
            return Chan;
        } else if ((ChannelAlloc[BCHAN_B2NT + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, BCHAN_B2NT | 0x80);
            return Chan;
#endif
        } else if ((ChannelAlloc[BCHAN_POTS + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, BCHAN_POTS);
            return Chan;
        } else if ((ChannelAlloc[BCHAN_IC2 + 1] & 0x07f) == 0x7f) {
			BChannelMap[BChan] = Chan;
        	LeaveCritical();
			ISACSX_SelectSlot(Chan, BCHAN_IC2);
            return Chan;
        } /* alles andere wird nicht unterstuetzt */
		BChannelMap[BChan] = NO_CHAN;
    }
	LeaveCritical();
	return NO_CHAN;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int Block_SwitchEC(unsigned int BChan, int onoff) {
	unsigned int Chan;
    switch (BChan)
    {
        case BCHAN_VOIP1:
        case BCHAN_VOIP2:
            Chan = BChannelMap[BChan];
            break;
        default:
            Chan = NO_CHAN;
            break;
    }
    if (Chan != NO_CHAN) {
		Block_EC[Chan] = (unsigned int)onoff;
		return onoff;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
 * Kanalnummern-Konvertierung
\*---------------------------------------------------------------------------*/
unsigned int BChanToChan(unsigned int BChan)
{
    switch (BChan)
    {
        case BCHAN_B1:
        case BCHAN_B2:
        case BCHAN_B1_:
        case BCHAN_B2_:
        case BCHAN_POTS:
        case BCHAN_IC2:
        case BCHAN_VOIP1:
        case BCHAN_VOIP2:
#if defined(NT_MODE)
        case BCHAN_B1NT:
        case BCHAN_B2NT:
#endif
            return BChannelMap[BChan];
        case BCHAN_D:
        case (BCHAN_D+1):
            return CHAN_D;
#if defined(NT_MODE)
        case BCHAN_DNT:
            return CHAN_DNT;
#endif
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
            if (BChannelMap[BCHAN_B1] == Chan)
                return BCHAN_B1;
            else if (BChannelMap[BCHAN_B2] == Chan)
                return BCHAN_B2;
            else if (BChannelMap[BCHAN_B1_] == Chan)
                return BCHAN_B1_;
            else if (BChannelMap[BCHAN_B2_] == Chan)
                return BCHAN_B2_;
            else if (BChannelMap[BCHAN_POTS] == Chan)
                return BCHAN_POTS;
            else if (BChannelMap[BCHAN_IC2] == Chan)
                return BCHAN_IC2;
            else if (BChannelMap[BCHAN_VOIP1] == Chan)
                return BCHAN_VOIP1;
            else if (BChannelMap[BCHAN_VOIP2] == Chan)
                return BCHAN_VOIP2;
            else
                return NO_CHAN;
        case CHAN_D:
            return BCHAN_D;
#if defined(NT_MODE)
        case CHAN_DNT:
            return BCHAN_DNT;
#endif
        default:
            return NO_CHAN;
    }
}

/*---------------------------------------------------------------------------*\
 * Einschalten des Timer-IRQ
\*---------------------------------------------------------------------------*/
void BLK_EnableTimer(void)
{
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: enable timer\n");
#endif
#if defined(ISACSX_SYNC_WORKAROUND)
    Block_TimerActive = TRUE;
    /* ISAC-SX timer #2: periodic, 4 ms */
    if (Block_ISACSXBugDetect == 0)
#endif
        Block_WriteISACSX(ISACSX_TIMR2, ISACSX_TIMR2_TMD | 4);
    return;
}

/*---------------------------------------------------------------------------*\
 * Ausschalten des Timer-IRQ
\*---------------------------------------------------------------------------*/
void BLK_DisableTimer(void)
{
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: disable timer\n");
#endif
#if defined(ISACSX_SYNC_WORKAROUND)
    Block_TimerActive = FALSE;
    if (Block_ISACSXBugDetect == 0)
#endif
        Block_WriteISACSX(ISACSX_TIMR2, 0);    /* 0 = abschalten */
        return;
}

/*---------------------------------------------------------------------------*\
 * Karten-Controller prüfen
\*---------------------------------------------------------------------------*/
unsigned int CheckController(unsigned int CardBase, unsigned int* CardInfo)
{

    /* Hardware reset */
/* AR7: diese Register gibt es hier nicht */
    WRITE_REG(CardBase + ISACSX_SRES, 0xFF);
    /*--- WICHTIG: nach Reset mindestens 1 ms lang kein Registerzugriff erlaubt ---*/
    Block_Wait(10);

    *CardInfo = 0;

    /* ISAC prüfen */
/* AR7: immer ISAC-SX */
/* AR7: Register direkt adressieren */
    if (((READ_REG(CardBase + ISACSX_STAR)) & 0xFD) != 0x40)
    {
        return 1;
    }

/* AR7: noch keine B-Kanäle */

    return 0;
}

/*---------------------------------------------------------------------------*\
 * EEPROM auslesen
\*---------------------------------------------------------------------------*/
unsigned int BLK_EepromReadBuffer(unsigned int   Controller,
                                  unsigned char* Buffer,
                                  unsigned int   ByteCount)
{
    PARAM_NOT_USED(Controller);
    PARAM_NOT_USED(Buffer);
    PARAM_NOT_USED(ByteCount);

    return 0;
}

/*---------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*---------------------------------------------------------------------------*/
void BLK_PowerDown()
{
    /* Timer abschalten, um keine IRQ-Meldung im StatusReg0 mehr */
    /* zu erzeugen.                                              */
    Block_WriteISACSX(ISACSX_TIMR2, 0);

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: power down\n");
#endif
}

/*---------------------------------------------------------------------------*\
 * Aufwachen aus "Power Down"
\*---------------------------------------------------------------------------*/
void BLK_PowerUp(unsigned int Initialize)
{
    if (Initialize == TRUE)
    {
        /* Hardware war tot und muß komplett neu gestartet werden */
        Reset();
        Block_Active[CHAN_D] = FALSE;
#if defined(NT_MODE)
        /*--- Spi2_Reset(); ---*/
        Block_Active[CHAN_DNT] = FALSE;
#endif
        BLK_Start();
        return;
    }

    /* Hardware hat alten Zustand -> synchronisieren und reaktivieren       */
    /* Timer-Interupt ausgeschaltet -> muß mit EnableTimer aktiviert werden */
    Block_ISACState(DHW_GetCIIndication());     /* HW synchronisieren */

    /* Falls E1 aktiv ist , E1 benachrichitigen und aktivieren (hat sich bei */
    /* PowerUp deaktiviert).                                                 */
    if (Block_Active[CHAN_D] == TRUE)
    {
        Block_EventHandler(BCHAN_D, EVENT_OPEN_SUCCESS);
    }

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: power up, interrupts are enabled !\n");
#endif
}

/*---------------------------------------------------------------------------*\
 * Poll für Timer
\*---------------------------------------------------------------------------*/
void BLK_Poll()
{
#if defined(NT_MODE)
    if (FirstPoll == TRUE)
    {
        Block_DECTStart();
        FirstPoll = FALSE;
    }
    Spi2_Poll();
    BLK_SPILink();
#endif /*--- #if defined(NT_MODE) ---*/
}

