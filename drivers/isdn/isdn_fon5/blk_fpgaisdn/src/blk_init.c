/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/* Es muss ein Controller definiert sein, sonst fehlen wichtige Zeilen. */
#if !defined(__AR7__)
#error unkown controller
#endif

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/string.h>
#include <linux/module.h>

#include <linux/ubik2_ul.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "blk_s0l1.h"
#include "lower.h"
#include "debug.h"
#include "critical.h"
#include "transparent.h"
#include "hdlc.h"
#include "spi_ebene2.h"
#include "zugriff.h"
#include <linux/version.h>
extern int capi_oslib_dect_hw;    /* os/src/main.h */

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include <asm/gpio.h>
#else/*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
#include <asm/mips-boards/ohio_ssi.h>
#endif/*--- #else ---*//*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/

#include "blk_ssi.h"

#if defined(DECT)
#include "dectuicp.h"
#endif
#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif

#include "pcmroute.h"

#if !defined(NDEBUG)
#define DBG_ERR(arg...)  CA_PRINTF(arg)   
#else/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg...)
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

extern void CAP_MVCommCtrlInd(const unsigned char *buf, int len);

/*-------------------------------------------------------------------------------------------------------------------*\
 * global
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int   Block_InitStatus = INIT_RESET;   /* Initialisierung */
unsigned int   Block_BuffSize;             /* Maxgröße Rx/Tx-Puffer */
unsigned int   Block_PigletRegBase;        /* Basisadresse der Piglet-Register */
unsigned int   Block_DECTExists;           /* DECT was detected */
unsigned int   Block_B1_Protocol;          /*--- fuer add/del der capi_codecs ---*/
unsigned int   Block_B2_Protocol;          /*--- fuer add/del der capi_codecs ---*/
unsigned int   Block_B3_Protocol;          /*--- fuer add/del der capi_codecs ---*/

struct _blockchan_inst BlockBChan[BCHAN_MAX];
struct _blockchan_inst BlockDChan[DCHAN_MAX];

#if defined(DECT)
static unsigned int FirstPoll;

unsigned char  Block_LastTAMStatusData[4096];
unsigned int   Block_LastTAMStatusLength;
unsigned int   Block_DECTWaitforTAMStatus;
unsigned int   Block_DECTSendStartupMessage;

struct _DECTTxQueue Block_DECTConfigTxQueue;
struct _DECTTxQueue Block_DECTUpdateTxQueue;
struct _DECTTxQueue Block_DECTTAMStatusTxQueue;
struct _DECTTxQueue Block_DECTPhoneBookTxQueue;
struct _DECTTxQueue Block_DECTUICPTxQueue;

UICP_RxRoutine Block_UICPRx;

EXPORT_SYMBOL(UICP_Init);
EXPORT_SYMBOL(UICP_Deinit);
EXPORT_SYMBOL(UICP_Tx);
#endif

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

#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void capicodec_availstatus(enum _capicodec_id codec_id, unsigned int on){
    unsigned int BitVal = 0;
    DBG_ERR("capicodec_availstatus: codec_id %d %d\n", codec_id, on);
    switch(codec_id) {
        case capicodec_T30_to_sff:
            BitVal = 1 << CAP20_B1_T30;
            /*--- bei Fax muessen auch B2 und B3 auf T30 gesetzt werden ---*/
            if(on) {
                Block_B2_Protocol |= 1 << CAP20_B2_T30;
                Block_B3_Protocol |= 1 << CAP20_B3_T30;
                Block_B3_Protocol |= 1 << CAP20_B3_T30Ext;
            } else {
                Block_B2_Protocol &= ~(1 << CAP20_B2_T30);
                Block_B3_Protocol &= ~(1 << CAP20_B3_T30);
                Block_B3_Protocol &= ~(1 << CAP20_B3_T30Ext);
            }
            break;
        case capicodec_flexible:
            BitVal = (1 << CAP20_B1_CAPICODEC) |
#if defined(PCMROUTE_SUPPORT_16KHZ) 
                (1 << CAP20_B1_CAPICODEC16KHZ) |
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ)  ---*/
                0;
            break;
        default:
            break;
    }
    if(on) {
        Block_B1_Protocol |= BitVal;
    } else {
        Block_B1_Protocol &= ~BitVal;
    }
    CAPI_Add_GlobalOption(0);   /*--- triggere "Neubau" von CAPI_GetProfile ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void capicodec_disconnectind(unsigned char slot_idx, enum _capicodec_id codec_id __attribute__((unused)), unsigned int error, unsigned char *param) {
    unsigned int BChan = FPGA_BChanFromSlotIdx(slot_idx);
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    if(pchan_inst) {
        EnterCritical();
        if(pchan_inst->codec_specificretparam) {
            CA_FREE(pchan_inst->codec_specificretparam);
            pchan_inst->codec_specificretparam = NULL;
        }
        if(param) {
            /*--- cstruct  ---*/
            unsigned int cstruct_len;
            unsigned char *p;
            p = extract_length(param, &cstruct_len);
            pchan_inst->codec_specificretparam = CA_MALLOC(cstruct_len + p - param);
            if(pchan_inst->codec_specificretparam) {
                memcpy(pchan_inst->codec_specificretparam, param, cstruct_len + p - param);
            }
        }
		LeaveCritical();
        if(pchan_inst->codec_error == 0) {
            DBG_ERR("capicodec_disconnectind: slot_idx %x -> BChan %d id=%x error =%x\n", slot_idx, BChan, codec_id, error);
            pchan_inst->codec_error = error;
            Block_EventHandler(BChan, EVENT_CAPICODEC_ERROR);
        }
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * Busy-Waiting
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Wait(unsigned int MSec) {
    MSec = CA_MSEC() + ((MSec * MSEC_PER_SEC) / 1000);
    while (CA_MSEC() < MSec) {};
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Free_BlockRxBuffer(void) {
    unsigned ChanCnt;
    for (ChanCnt = 0; ChanCnt < BCHAN_MAX; ChanCnt++) {
        if(BlockBChan[ChanCnt].HDLCCodec) {
            hdlc_deactivate(BlockBChan[ChanCnt].HDLCCodec);
            BlockBChan[ChanCnt].HDLCCodec = NULL;
        }
        if(BlockBChan[ChanCnt].hdlc_txbuffer) {
            CA_FREE(BlockBChan[ChanCnt].hdlc_txbuffer);
            BlockBChan[ChanCnt].hdlc_txbuffer = NULL;
        }
        if(BlockBChan[ChanCnt].codec_specificparam) {
            CA_FREE(BlockBChan[ChanCnt].codec_specificparam);
            BlockBChan[ChanCnt].codec_specificparam = NULL;
        }
        if(BlockBChan[ChanCnt].codec_specificretparam) {
            CA_FREE(BlockBChan[ChanCnt].codec_specificretparam);
            BlockBChan[ChanCnt].codec_specificretparam = NULL;
        }
    }
    for (ChanCnt = 0; ChanCnt < DCHAN_MAX; ChanCnt++) {
        if(BlockDChan[ChanCnt].HDLCCodec) {
            hdlc_deactivate(BlockDChan[ChanCnt].HDLCCodec);
            BlockDChan[ChanCnt].HDLCCodec = NULL;
        }
        if(BlockDChan[ChanCnt].hdlc_txbuffer) {
            CA_FREE(BlockDChan[ChanCnt].hdlc_txbuffer);
            BlockDChan[ChanCnt].hdlc_txbuffer = NULL;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialisierung
\*-------------------------------------------------------------------------------------------------------------------*/ 
int BLK_Init(unsigned int Base __attribute__((unused)),
              unsigned int Irq,
              void (*OnOpenReady)(BCHAN),
              void (*OnCloseReady)(BCHAN),
              void (*OnRx)(BCHAN, BYTE *, unsigned int, unsigned int),
              unsigned int (*OnTx)(BCHAN, BYTE **, unsigned int *),
              void (*OnError)(BCHAN, unsigned int),
              void (*SetTimer)(unsigned int, unsigned int),
              void (*StopTimer)(unsigned int),
              unsigned int MaxBlockSize) {
    int InitFailed = FALSE; 
    unsigned int ChanCnt;

    PARAM_NOT_USED(Irq);    /* PCI: IRQ wird vom BS festgelegt */
    
    E1_OpenReadyFunc  = OnOpenReady;   
    E1_CloseReadyFunc = OnCloseReady;
    E1_TxFunc         = OnTx;
    E1_RxFunc         = OnRx;
    E1_ErrFunc        = OnError;
    E1_SetTimerFunc   = SetTimer;
    E1_StopTimerFunc  = StopTimer;

    Block_PigletRegBase = 0xBE000000;

    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MAIN] = DEBUG_LEVEL_INFO;
    /*--- BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MSG] = DEBUG_LEVEL_INFO; ---*/
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MSG] = DEBUG_LEVEL_TRACE;
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_LAYER1] = DEBUG_LEVEL_ERROR;
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_SPI] = DEBUG_LEVEL_TRACE;
 
    E1_TimeBase = 0;

    Block_BuffSize = MaxBlockSize;
    hdlc_init();
    for (ChanCnt = 0; ChanCnt < BCHAN_MAX; ChanCnt++) {
        struct _blockchan_inst *pblkchan = &BlockBChan[ChanCnt];
        pblkchan->hdlc_txbuffer  = CA_MALLOC(PCM_TRANSFER_SIZE);
        if(pblkchan->hdlc_txbuffer == NULL) {
            InitFailed = TRUE;
        }
        pblkchan->BChan        = ChanCnt;
        pblkchan->Active       = 0;
        pblkchan->ClosePending = 0;

        pblkchan->TxBuffer     = NULL;
        pblkchan->TxLength     = 0;
        pblkchan->TxReadCount  = 0;
        pblkchan->HDLCCodec = hdlc_activate(pblkchan->BChan,
                                            Block_TxHDLCFrame,
                                            Block_TxHDLCFrameIdle,
                                            Block_RxHDLCFrame,
                                                        0,
                                                        8, 
                                                        MaxBlockSize);
    }
    for (ChanCnt = 0; ChanCnt < DCHAN_MAX; ChanCnt++) {
        struct _blockchan_inst *pblkchan = &BlockDChan[ChanCnt];
        pblkchan->hdlc_txbuffer  = CA_MALLOC(DKANAL_TRANSFER_SIZE);
        if(pblkchan->hdlc_txbuffer == NULL) {
            InitFailed = TRUE;
        }
        pblkchan->BChan        = ChanCnt == 0 ? BCHAN_D : BCHAN_DNT;
        pblkchan->Active       = 0;
        pblkchan->ClosePending = 0;

        pblkchan->TxBuffer     = NULL;
        pblkchan->TxLength     = 0;
        pblkchan->TxReadCount  = 0;

        pblkchan->HDLCCodec = hdlc_activate(pblkchan->BChan,
                                            Block_TxHDLCFrame,
                                            Block_TxHDLCFrameIdle,
                                            Block_RxHDLCFrame,
                                            HDLC_INTERFRAME_ONES,
                                                        8, 
                                                        MaxBlockSize);
    }
    /* Initialisierungen für den DECT-Teil */
    Block_DECTExists = FALSE;
#if defined(DECT)
    QU_Init(Block_DECTConfigTxQueue.Queue);
    Block_DECTConfigTxQueue.CurrentNode = NULL;
    QU_Init(Block_DECTUpdateTxQueue.Queue);
    Block_DECTUpdateTxQueue.CurrentNode = NULL;
    QU_Init(Block_DECTTAMStatusTxQueue.Queue);
    Block_DECTTAMStatusTxQueue.CurrentNode = NULL;
    QU_Init(Block_DECTPhoneBookTxQueue.Queue);
    Block_DECTPhoneBookTxQueue.CurrentNode = NULL;
    QU_Init(Block_DECTUICPTxQueue.Queue);
    Block_DECTUICPTxQueue.CurrentNode = NULL;
    if (capi_oslib_dect_hw > 0)    /* Bei capi_oslib_dect_hw == 0 sind SSI-Zugriffe explizit nicht erlaubt! */
    {
        InitSSI(); 
    }
    Spi2_Init(MaxBlockSize);
    FirstPoll = TRUE;
    Block_LastTAMStatusLength = 0;
    Block_DECTWaitforTAMStatus = FALSE;
    Block_DECTSendStartupMessage = FALSE;
    Block_UICPRx = NULL;
#endif   /* defined(DECT) */
#ifdef CONFIG_AVM_POWERMETER
    PowerManagmentRessourceInfo(powerdevice_dect, PM_DECT_STATUS(0, 0));
#endif

    if(InitFailed == FALSE) {
        Block_S0Init();
        /*--- erst NACH aufsetzen der HDLC-Coder Callbacks registrieren ---*/
        InitFailed = FPGA_Init();
	}
    if ((InitFailed == FALSE) && Transparent_Init(CAP_MVCommCtrlInd) == 0) {
        E1_SetTxBlockSize(BCHAN_B1, MAX_ROUTING_BUFFERSIZE); /* setzt die Blocksize für alle B-Channel */
        Block_InitStatus = INIT_OK;
    }

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: init %s, %s, %s %s \n", InitFailed ? "failed": "done", "blk_fpgaisdn", __DATE__, __TIME__));
#    if 0
    {
        unsigned int Block_PigletRegBase = 0xBE000000;
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: S0-TE-revision: 0x%08x \n", *((volatile unsigned long*)Block_PigletRegBase)));
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: S0-NT-revision: 0x%08x \n", *((volatile unsigned long*)Block_PigletRegBase)));

        /*--- *((volatile unsigned long*)(Block_PigletRegBase + S0REG_TE_TRANSMIT_CTRL)) = S0_LOOP_BACK; ---*/
        /*--- *((volatile unsigned long*)(Block_PigletRegBase + S0REG_NT_TRANSMIT_CTRL)) = S0_LOOP_BACK; ---*/

        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: S0-TE-TransmitControl: 0x%08x \n", *((volatile unsigned long*)(Block_PigletRegBase + S0REG_TE_TRANSMIT_CTRL))));
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: S0-NT-TransmitControl: 0x%08x \n", *((volatile unsigned long*)(Block_PigletRegBase + S0REG_NT_TRANSMIT_CTRL))));
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: DECT-Control: 0x%08x \n", *((volatile unsigned long*)(Block_PigletRegBase + S0REG_PCM_NT_CTRL))));
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                ("BLK: POTS-Config: 0x%08x \n", *((volatile unsigned long*)(Block_PigletRegBase + S0REG_POTS_CONFIG))));
    }
#endif
#if defined(PCMROUTE_SUPPORT_16KHZ) 
     Block_B1_Protocol = (1 << CAP20_B1_Bit64Linear16KHZ);
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ)  ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
    PCMRoute_CODECCallbackIndications(capicodec_availstatus, capicodec_disconnectind);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    if(InitFailed) Free_BlockRxBuffer();
    return InitFailed;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B1Protocol(_cap20_B1Protocol CAPI20_B1Proto){
    /*--- DBG_ERR("BLK_Support_B1Protocol: %x %d\n", Block_B1_Protocol, CAPI20_B1Proto); ---*/
    return (Block_B1_Protocol & (1 << CAPI20_B1Proto)) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B2Protocol(_cap20_B2Protocol CAPI20_B2Proto){
    /*--- DBG_ERR("BLK_Support_B2Protocol: %x %d\n", Block_B2_Protocol, CAPI20_B2Proto); ---*/
    return (Block_B2_Protocol & (1 << CAPI20_B2Proto)) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B3Protocol(_cap20_B3Protocol CAPI20_B3Proto){
    /*--- DBG_ERR("BLK_Support_B2Protocol: %x %d\n", Block_B3_Protocol, CAPI20_B3Proto); ---*/
    return (Block_B3_Protocol & (1 << CAPI20_B3Proto)) ? 1 : 0;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_InternalCODECS(_cap20_B1Protocol CAPI20_B1Proto){
#if defined(PCMROUTE_SUPPORT_CODECS)
    if((CAPI20_B1Proto == CAP20_B1_CAPICODEC) || (CAPI20_B1Proto == CAP20_B1_CAPICODEC16KHZ)) {
        return PCMRoute_InternalCODEC(capicodec_flexible);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    return 0;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deinit(void) {
	Transparent_Deinit();
    FPGA_Deinit();
#if defined(DECT)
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
    hdlc_deinit();
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: exit done! "));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Hardware scharfschalten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Start(void) {
    unsigned int LoopTerminator = 0;
    if((FPGA_HardwareSupport() & 0x10) == 0x10) {
        /*--- No-EMIF-Interface kein Zugriff auf EMIF-Register erlaubt! ---*/
        return;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: start\n"));
    /* DECT-Modul ohne FSC-Signal starten; FSC erst nach der STARTUP-Meldung einschalten */
    *((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) = S0_DECT_RESET;
    Block_Wait(50);
    *((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) = S0_DECT_RESET | S0_DCM_RESET;
    while (((*((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) & S0_DCM_LOCKED) == 0) &&
           LoopTerminator < 100)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, 
             ("BLK: DECT-CONFIG(%p): %08x\n", ((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)),(*((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)))));
        LoopTerminator++;
    }
}

/*---------------------------------------------------------------------------*\
 * Gibt es noch unbenutzten B-Kanal Kontroller?
\*---------------------------------------------------------------------------*/
unsigned int BLK_TestForFreeHWChannel(unsigned int BChan __attribute__((unused))) {
    return TRUE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Auswahl des HW-Channels anhand der channel-allocation-info
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc, unsigned char* RxSlot, unsigned char* TxFlag) {
    unsigned int Ret_BChan;
    switch (BChan) {
        case BCHAN_D:
        /*--- DKanal: Controller 2 wird auf Controller 1 gemappt ---*/
        case (BCHAN_D_):
            return BCHAN_D;
        case BCHAN_DNT:
            return BCHAN_DNT;
    }
    Ret_BChan = BChan;
    /* ab hier bitte nur noch B-Kanäle */
	if (BChan >= BCHAN_MAX) {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                     ("[%x]BLK: SelectChan: wrong BChan\n", BChan));
		return NO_BCHAN;
	}
    if (ChannelAlloc == NULL) {
	    return NO_BCHAN;
    }

	switch (ChannelAlloc[0]) {
		case 1:
			*TxFlag = 1; /* nur Mithören auf RxSlot */ 
			break;
		case 2:
			*TxFlag = 2; /* Mithören auf RxSlot und implizit zu ermitelnden RxSlot der aktuell verschalteten Gegenseite */ 
			break;
		default:
			*TxFlag = 0; /* Defaulbehandlung incl. Senden auf impliziten TxSlot */ 
			break;
	}
	EnterCritical();
    if (BChan >= BCHAN_VOIP1_) {
		/* SIP_LOOP */
		/* Local Loop fuer SIP-Normalverbindungs-Slots hier */
    	if (((ChannelAlloc[BCHAN_B1 + 1] & 0x07f) == 0x7f) ||
			((ChannelAlloc[BCHAN_B2 + 1] & 0x07f) == 0x7f)) {
            if (BChan == BCHAN_VOIP1_) {
               *RxSlot = BCHAN_VOIP1; 
            } else if (BChan == BCHAN_VOIP2_) {
               *RxSlot = BCHAN_VOIP2; 
            } else if (BChan == BCHAN_VOIP3_) {
               *RxSlot = BCHAN_VOIP3; 
            }
			LeaveCritical();
			return Ret_BChan ;
		}
	}
    if ((ChannelAlloc[BCHAN_B1 + 1] == 0) && (ChannelAlloc[BCHAN_B2 + 1] == 0) &&
        (ChannelAlloc[BCHAN_B1_ + 1] == 0) && (ChannelAlloc[BCHAN_B2_ + 1] == 0) &&
        (ChannelAlloc[BCHAN_B1NT + 1] == 0) && (ChannelAlloc[BCHAN_B2NT + 1] == 0) &&
        (ChannelAlloc[BCHAN_POTS + 1] == 0) &&
        (ChannelAlloc[BCHAN_AB1 + 1] == 0) && (ChannelAlloc[BCHAN_AB2 + 1] == 0) && (ChannelAlloc[BCHAN_AB3 + 1] == 0) && 
        (ChannelAlloc[BCHAN_MINI1 + 1] == 0) && (ChannelAlloc[BCHAN_MINI2 + 1] == 0) &&
        (ChannelAlloc[BCHAN_MINI3 + 1] == 0)) {
        /* SIP_LOOP */
        /* Local Loop fuer SIP-Festverbindungs-Slots hier */
        if ((ChannelAlloc[BCHAN_VOIP1 + 1] & 0x07f) == 0x7f) {
               *RxSlot = BCHAN_VOIP1;
        } else if ((ChannelAlloc[BCHAN_VOIP2 + 1] & 0x07f) == 0x7f) {
               *RxSlot = BCHAN_VOIP2;
        } else if ((ChannelAlloc[BCHAN_VOIP3 + 1] & 0x07f) == 0x7f) {
               *RxSlot = BCHAN_VOIP3;
        } else {
            LeaveCritical();
            return NO_BCHAN; /* leider nix vernuenftiges */
        }
        LeaveCritical();
        return Ret_BChan;
    }
    if ((ChannelAlloc[BCHAN_B1 + 1] & 0x07f) == 0x7f) {
        if (BChan <= BCHAN_B2_) {
           *RxSlot = BCHAN_B1; 
        } else {
           *RxSlot = BChan; 
        }
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_B2 + 1] & 0x07f) == 0x7f) {
        if (BChan <= BCHAN_B2_) {
	    	*RxSlot = BCHAN_B2; 
        } else {
           *RxSlot = BChan; 
        }
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_B1_ + 1] & 0x07f) == 0x7f) {
	    *RxSlot = BCHAN_B1; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_B2_ + 1] & 0x07f) == 0x7f) {
	    *RxSlot = BCHAN_B2; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_B1NT + 1] & 0x07f) == 0x7f) {
        *RxSlot = BCHAN_B1NT; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_B2NT + 1] & 0x07f) == 0x7f) {
        *RxSlot = BCHAN_B2NT; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_POTS + 1] & 0x07f) == 0x7f) {
        /*--- Standleitung POTS: 6 ---*/
        *RxSlot = BCHAN_POTS; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_AB1 + 1] & 0x07f) == 0x7f) {
        /*--- Standleitung Nebenstelle 1: 10 ---*/
        *RxSlot = 0x80; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_AB2 + 1] & 0x07f) == 0x7f) {
        /*--- Standleitung Nebenstelle 2: 11 ---*/
        *RxSlot = 0x81; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_AB3 + 1] & 0x07f) == 0x7f) {
        /*--- Standleitung Nebenstelle 3: 12 ---*/
        *RxSlot = 0x82; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_MINI1 + 1] & 0x07f) == 0x7f) {
        *RxSlot = BCHAN_MINI1; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_MINI2 + 1] & 0x07f) == 0x7f) {
        *RxSlot = BCHAN_MINI2; 
        LeaveCritical();
        return Ret_BChan;
    } else if ((ChannelAlloc[BCHAN_MINI3 + 1] & 0x07f) == 0x7f) {
        *RxSlot = BCHAN_MINI3; 
        LeaveCritical();
        return Ret_BChan;
    } /* alles andere wird nicht unterstuetzt */
	LeaveCritical();
	return NO_BCHAN;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Einschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_EnableTimer(void) {
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("BLK: enable timer (not supported)\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ausschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DisableTimer(void) {
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("BLK: disable timer (not suppoerted)\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Karten-Controller prüfen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int CheckController(unsigned int CardBase, unsigned int* CardInfo) {
    PARAM_NOT_USED(CardBase);
    PARAM_NOT_USED(CardInfo);

    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * EEPROM auslesen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_EepromReadBuffer(unsigned int Controller, unsigned char* Buffer, unsigned int ByteCount) {
    PARAM_NOT_USED(Controller);
    PARAM_NOT_USED(Buffer);
    PARAM_NOT_USED(ByteCount);

    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerDown(void) {
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: PowerDown() not supported\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aufwachen aus "Power Down"
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerUp(unsigned int Initialize) {
    PARAM_NOT_USED(Initialize);
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: BLK_PowerUp() not supported!\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Scheduler-Poll
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Poll(void) {
    Block_S0CheckStates();
#if defined(DECT)
    if (FirstPoll == TRUE)
    {
        Block_DECTStart();
        FirstPoll = FALSE;
    }
    Spi2_Poll();
    BLK_SPILink();
#endif
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * IRQ-Handler, wird nicht verwendet -> statt dessen ubik2_ul-Schnittstelle
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int _cdecl CM_HandleEvents(void) {
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: CM_HandleEvents() not supported, should not be used!\n"));
    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * E1-Timer-Handler, wird nicht verwendet
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HandleTimer(void) {
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: BLK_HandleTimer() not supported\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Dummys fuer ISDN_AB-Modul
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int LastSBC_Indication;
void Write_V23Byte(unsigned char pcm) { 
    PARAM_NOT_USED(pcm);
}
void SwitchIPAC_toV23(unsigned int V23_Mode) {
    PARAM_NOT_USED(V23_Mode);
}
unsigned char Block_ReadISACSX(unsigned int Device, unsigned int Reg) {
    PARAM_NOT_USED(Device);
    PARAM_NOT_USED(Reg);
    return 0;
}
void Block_WriteISACSX(unsigned int Device, unsigned int Reg, unsigned int Data) {
    PARAM_NOT_USED(Device);
    PARAM_NOT_USED(Reg);
    PARAM_NOT_USED(Data);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * DECT-Status für E1
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_DECTExists(void) {
    return Block_DECTExists;
}

#if defined(DECT)
/*-------------------------------------------------------------------------------------------------------------------*\
 * Anmeldung UICP
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int UICP_Init(UICP_RxRoutine RxCallback)
{
    if (Block_UICPRx != NULL)
        return 1;
    Block_UICPRx = RxCallback;
    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Abmeldung UICP
\*-------------------------------------------------------------------------------------------------------------------*/
void UICP_Deinit(void)
{
    Block_UICPRx = NULL;
}
#endif
