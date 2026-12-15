/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

#ifndef _BLK_PRIV_H
#define _BLK_PRIV_H
/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/ 
#include <linux/pcmlink_ul.h>
#include "basetype.h"
#include "bconsts.h"
#include "li.h"
#include "_nqueue.h"

extern volatile unsigned long E1_TimeBase;

#define PARAM_NOT_USED(p) ((p) = (p))

#define INIT_RESET 0
#define INIT_OK    1

/*-------------------------------------------------------------------------------------------------------------------*\
 * FPGA-Hw-Channel
\*-------------------------------------------------------------------------------------------------------------------*/ 
#define FPGA_SLIC1      logic_chan_AnalogAB1
#define FPGA_SLIC2      logic_chan_AnalogAB2 
#define FPGA_SLIC3      logic_chan_AnalogAB3     
#define FPGA_POTS       logic_chan_AnalogPOTS
#define FPGA_NTB1       logic_chan_B1_Kanal_NT     
#define FPGA_NTB2       logic_chan_B2_Kanal_NT     
#define FPGA_TEB1       logic_chan_B1_Kanal_TE     
#define FPGA_TEB2       logic_chan_B2_Kanal_TE     
#define FPGA_TED	    logic_chan_D_Kanal_TE
#define FPGA_NTD	    logic_chan_D_Kanal_NT
#define FPGA_DECT1	    logic_chan_DECT_Kanal_2
#define FPGA_DECT2	    logic_chan_DECT_Kanal_3
#define FPGA_DECT3	    logic_chan_DECT_Kanal_4
#define FPGA_DECT4	    logic_chan_MaxChan
#define FPGA_MAXCHAN	logic_chan_MaxChan
/*--- todo ---*/
#define FPGA_DECT5	    logic_chan_MaxChan
#define FPGA_DECT6	    logic_chan_MaxChan

#define FPGA_MINI1      (PCMLINK_FIRST_DYNHW_CHAN  + 0) 
#define FPGA_MINI2      (PCMLINK_FIRST_DYNHW_CHAN  + 1)
#define FPGA_MINI3      (PCMLINK_FIRST_DYNHW_CHAN  + 2)

/*--------------------------------------------------------------------------------*\
 * Die BChannel des Stacks
\*--------------------------------------------------------------------------------*/
#define BCHAN_B1     0x00
#define BCHAN_B2     0x01
#define BCHAN_B1_    0x02   /*--- Sonderfall: auf BCHAN_B1 abbilden ---*/
#define BCHAN_B2_    0x03   /*--- Sonderfall: auf BCHAN_B2 abbilden ---*/
#define BCHAN_B1NT   0x04
#define BCHAN_B2NT   0x05
#define BCHAN_POTS   0x06
#define BCHAN_TMP	 0x07
#define BCHAN_VOIP1  0x08
#define BCHAN_VOIP2  0x09
#define BCHAN_VOIP3  0x0A
#define BCHAN_VOIP4  0x0B
#define BCHAN_VOIP5  0x0C
#define BCHAN_VOIP1_ 0x0D
#define BCHAN_VOIP2_ 0x0E
#define BCHAN_VOIP3_ 0x0F
#define BCHAN_VOIP4_ 0x10
#define BCHAN_VOIP5_ 0x11
#define BCHAN_DECT1  0x12
#define BCHAN_DECT2  0x13
#define BCHAN_DECT3  0x14
#define BCHAN_DECT4  0x15
#define BCHAN_DECT5  0x16
#define BCHAN_DECT6  0x17

#define BCHAN_MINI1  0x18
#define BCHAN_MINI2  0x19
#define BCHAN_MINI3  0x1A

#define BCHAN_VIRTUAL_SIP_OFFSET  (BCHAN_VOIP1_ - BCHAN_VOIP1)
#if (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#error (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#endif
#define BCHAN_MAX  B_MAXCHANNEL
#if (B_MAXCHANNEL <= BCHAN_VOIP5_) 
#error (B_MAXCHANNEL <= BCHAN_VOIP5_) 
#endif
/*--- nur für Standleitungfunktionalitaet: ---*/ 
#define BCHAN_AB1  (BCHAN_VOIP1_ + 0)
#define BCHAN_AB2  (BCHAN_VOIP1_ + 1)
#define BCHAN_D     0x80
#define BCHAN_D_    0x81
#define BCHAN_DNT   0x82

#define NO_BCHAN   (unsigned int)-1

#if BCHAN_MAX >= PCMLINK_ACTIVITY_RESERVED_BITS 
#error BCHAN_MAX collision with PCMLINK_ACTIVITY_xxx
#endif/*--- #if BCHAN_MAX >= (64 - 7) ---*/

#define DCHAN_MAX               2

#define FRAME_START 0x01
#define FRAME_END   0x02
#define FRAME_ERROR 0x04
#define FRAME_PCM   0x08

#define DKANAL_TRANSFER_SIZE (16)

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ereignisse der Block-Ebene
\*-------------------------------------------------------------------------------------------------------------------*/ 
#define EVENT_OPEN_SUCCESS           0x0001
#define EVENT_ALREADY_OPEN           0x0002
#define EVENT_CLOSE_SUCCESS          0x0003
#define EVENT_DATA_OVERFLOW_UNDERRUN 0x0004
#define EVENT_CAPICODEC_ERROR        0x0005

/*-------------------------------------------------------------------------------------------------------------------*\
 * globale Variable
\*-------------------------------------------------------------------------------------------------------------------*/ 
extern unsigned int   Block_InitStatus;   
extern unsigned int   Block_BuffSize;            

struct _blockchan_inst {
    unsigned int   BChan;  
    unsigned int   Proto;  
    unsigned int   LocalProto;     /*--- lokale Codecs (z.B. Fax) ---*/
    unsigned int   ProgressProto;  /*--- Progresstoene ---*/
    unsigned int   Active;
    unsigned int   ClosePending;

    unsigned char* TxBuffer;
    int            TxLength;
    unsigned int   TxReadCount;
    void*          HDLCCodec;
    unsigned char  *hdlc_txbuffer; /*--- Sendebuffer fuer HDLC-Daten ---*/
    unsigned char  *txbuffer_prepared;
    unsigned int   txblocksize;     /*--- bei Codec-Paketen notwendig ! ---*/
    unsigned int   rxblocksize;     /*--- bei Codec-Paketen notwendig ! ---*/
    /*--- Codec Param ---*/
    unsigned char *codec_specificparam;
    unsigned char *codec_specificretparam;
    unsigned int   codec_error;
};

extern struct _blockchan_inst BlockBChan[BCHAN_MAX];
extern struct _blockchan_inst BlockDChan[DCHAN_MAX];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int BChan_is_DChan(unsigned int BChan) {
    if((BChan & 0x80) && (BChan != NO_BCHAN)) {
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _blockchan_inst *getchan_inst(unsigned int BChan) {
    if(BChan == BCHAN_D_) {
        BChan = BCHAN_D;
    }
    if(BChan == BCHAN_D) {
        assert(BChan == BlockDChan[0].BChan);
        return &BlockDChan[0];
    }
    if(BChan == BCHAN_DNT) {
        assert(BChan == BlockDChan[1].BChan);
        return &BlockDChan[1];
    }
    if(BChan >= BCHAN_MAX) {
        assert(BChan < BCHAN_MAX);
        return NULL;
    }
    assert(BChan == BlockBChan[BChan].BChan);
    return &BlockBChan[BChan];
}
extern void *         BlockLinkHandle;
extern char           BlockDTMF[FPGA_MAXCHAN];

/*-------------------------------------------------------------------------------------------------------------------*\
 * E1 Callback-Funktionen
\*-------------------------------------------------------------------------------------------------------------------*/ 
extern void           (*E1_OpenReadyFunc)(BCHAN);
extern void           (*E1_CloseReadyFunc)(BCHAN);
extern void           (*E1_RxFunc)(BCHAN, BYTE *, unsigned int, unsigned int);
extern unsigned int   (*E1_TxFunc)(BCHAN, BYTE **, unsigned int *);
extern void           (*E1_ErrFunc)(BCHAN, unsigned int);
extern void           (*E1_SetTimerFunc)(unsigned int, unsigned int);
extern void           (*E1_StopTimerFunc)(unsigned int);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_init.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc, unsigned char* RxSlot, unsigned char* TxFlag);
void Block_Wait(unsigned int MSec);

unsigned int BLK_DECTExists(void);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_act.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
void Block_Activate(struct _blockchan_inst *pchan_inst);
void Block_Deactivate(struct _blockchan_inst *pchan_inst, unsigned int E1Ind, unsigned int FromHold);
void Block_EventHandler(BCHAN BChan, unsigned int Event);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_rx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
void Block_Rx(unsigned int BChan, unsigned char* RxBuffer, unsigned int RxCount, unsigned int Flags);
void Block_RxHDLCFrame(unsigned int   BChan,
                       unsigned char* Buffer,
                       unsigned int   Length,
                       unsigned int   FrameError,
                       unsigned int   CRCError);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_tx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
int Block_Tx(unsigned int BChan, char** TxBuffer, unsigned int Len);
unsigned int Block_TxHDLCFrame(unsigned int BChan, unsigned char** Buffer);
unsigned int Block_TxHDLCFrameIdle(unsigned int BChan, unsigned char** Buffer);

unsigned int BLK_DECTConfigTx(unsigned char* Buffer, unsigned int Length);
void Block_DECTStartupTx(void);

/*-------------------------------------------------------------------------------------*\
 * blk_s0l1.c
\*-------------------------------------------------------------------------------------*/
void Block_S0Init(void);
void Block_S0Activate(struct _blockchan_inst *pchan_inst);
void Block_S0Deactivate(struct _blockchan_inst *pchan_inst);
void Block_S0CheckStates(void);
void Block_RestartNTDeactTimer(void);
void Block_S0NTState(void);

/*-------------------------------------------------------------------------------------*\
 * blk_link.c
\*-------------------------------------------------------------------------------------*/
unsigned int FPGA_Init(void);
void FPGA_Deinit(void);

/*--------------------------------------------------------------------------------*\
 * IA3222 anstelle Claire-Chip-Loesung
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_POTS_IA3222(void);

/*--------------------------------------------------------------------------------*\
 * Return Bit 0: Isdn   exist
 * Return Bit 1: Analog exist
 * Return Bit 2-3: Anzahl der Slics
 * Return Bit 0x10:  No EMIF Interface   
 *
 * Falls: 0 eine VoipOnly-Anlage!
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_HardwareSupport(void);

/*--------------------------------------------------------------------------------*\
 * slot_sink:       slot des Anrufers   PCMROUTE_NO_HANDLE: aus
 * slot_leasedline: slot der Standleitung
\*--------------------------------------------------------------------------------*/
void FPGA_SetCallthrough(unsigned char slot_sink, unsigned char slot_leasedline);

/*--------------------------------------------------------------------------------*\
 * ret: 0 kein Callthrough
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_GetCallthrough(unsigned char slot_sink, unsigned char *slot_leasedline);

/*--------------------------------------------------------------------------------*\
 * Oeffnet von der Blockebene einen BChan
 * LocalProtocol: B1-Protocol-Maske (z.B. Fax)
 * TxFlag: 1: BChan emfaengt Daten vom RxSlot (nur Mithoeren!)
 * TxFlag: 2: BChan emfaengt Daten vom RxSlot und der dazugehoerigen Verbindung ("Mithoerkonferenz") 
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_Open(unsigned int BChan, unsigned int RxSlot, unsigned int TxFlag, unsigned int Protocol, unsigned int LocalProtocol);

/*--------------------------------------------------------------------------------*\
  Schliesst von der Blockebene einen BChan
  FromHold: wird benoetigt für HOLD-Retrieve 
  es wird die Verbindung nicht komplett beendet sondern nur der Multislot entfernt
\*--------------------------------------------------------------------------------*/
void FPGA_Close(unsigned int BChan, unsigned int FromHold);

/*--------------------------------------------------------------------------------*\
 * Teste ob auf diesem slot_idx gerade Standleitung existiert
 * Wird benoetigt um nachfolgende SetTimeSlots zu ignorieren
\*--------------------------------------------------------------------------------*/
 unsigned int FPGA_CheckLeasedLine(unsigned int slot_idx);

/*--------------------------------------------------------------------------------*\
 * liefere DTMF als ASCII - nur SLICS
 * SlicNmb: 0 - 2: SLIC1 - SLIC3
 * 0: kein DTMF
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_GetSlicDTMF(unsigned char SlicNmb);

/*--------------------------------------------------------------------------------*\
 * liefere DTMF als ASCII - nur POTS
 * 0: kein DTMF
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_GetPotsDTMF(void);

/*--------------------------------------------------------------------------------*\
 * Ermittelt aus Rx/Tx-Slot-Notation PCM-Router-Slot-Idx fuer FPGA und BLK
 * Prinzipiell entspricht RxTxSlot dem BCHAN ausser bei SLICS und
 * es gibt keinen RxTxSlot fuer D-Kanal(Doppdeldeutig mit SLICS)
 * also RxTxSlot: 0x80 - 0x83 -> SLICs:  slot_idx_fpga = SLOTIDX_SLIC1 - SLOTIDX_SLIC3
 *                0x8<val>    -> aus:    slot_idx_fpga = PCMROUTE_OFF
 *                0xB         -> Ruhe:   slot_idx_fpga = PCMROUTE_OFF
 *                0x4, 0x5    -> NT:     slot_idx_fpga = SLOTIDX_NT_B1/2        slot_idx_blk = SLOTIDX_BCHAN_B1/2NT
 *                0x6         -> POTS:   slot_idx_fpga = SLOTIDX_POTS           slot_idx_blk= SLOTIDX_BCHAN_POTS 
 *                0x0, 0x1    -> TE      slot_idx_fpga = SLOTIDX_TE_B1/2        slot_idx_blk= SLOTIDX_TE_B1/2
\*--------------------------------------------------------------------------------*/
void FPGA_SlotIdxFromRxTxSlot(unsigned char RxTxSlot, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk);

/*--------------------------------------------------------------------------------*\
 * Ermittelt aus BChan PCM-Router-Slot-Idx fuer FPGA und BLK
 * (soweit moeglich)
\*--------------------------------------------------------------------------------*/
void FPGA_SlotIdxFromBChan(unsigned int BChan, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk);

/*--------------------------------------------------------------------------------*\
 * Ermittelt aus PCM-Router-Slot-Idx den dazugehoerigen BChan
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_BChanFromSlotIdx(unsigned int slot_idx);

/*--------------------------------------------------------------------------------*\
 * Ermittelt aus Rx/Tx-Slot-Notation den dazugehoerigen BChan
 * nicht gefunden: BCHAN_MAX 
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_BChanFromRxTxSlot(unsigned char RxTxSlot);

/*--------------------------------------------------------------------------------*\
 * Ermittelt SlotIdx (FPGA) anhand des codecslot 
 *  codecslot: 0 POTS
 *             1 - 3  SLIC1 - SLIC3
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromCodecSlot(unsigned int codecslot);

/*--------------------------------------------------------------------------------*\
 * Ermittelt SlotIdx (FPGA) anhand der ABSlots 
 *  ab_slot: 0 - 2
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromABSlot(unsigned int abslot);

/*--------------------------------------------------------------------------------*\
 * CodecTone 0: OFF
   CodecTone & (CODEC_TG1ON)                425 Hz
   CodecTone & (CODEC_TG2ON)                450 Hz
   CodecTone & (CODEC_TG1ON |CODEC_TG2ON)   425 Hz + 450 Hz
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_SlotIdxFromCodecTone(unsigned int CodecTone);

/*--------------------------------------------------------------------------------*\
 * Es handelt sich um ein external Tone
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_IsExternalSlotIdx(unsigned char slot_idx);

/*--------------------------------------------------------------------------------*\
 * Schaltet DTMF-Scanner an/aus: aber nur wenn DTMF's auf dem MIPS
 * geparst werden muessen
\*--------------------------------------------------------------------------------*/
void FPGA_DTMFListen(unsigned int slot_idx, unsigned int mode);

/*--------------------------------------------------------------------------------*\
 * Falls das Protokoll ein ... _TONE dann hier den Rx2 auf entsprechenden SLOT_MULTISRC schalten
 * sonst Rx2 ausschalten
\*--------------------------------------------------------------------------------*/
void FPGA_SetTimeslotbyProto(unsigned int sink_idx, unsigned int Protocol, unsigned int LocalProto, unsigned int RestoreDuplex);

/*--------------------------------------------------------------------------------*\
 * Falls das Protokoll ein ... _TONE dann hier den Rx2 auf entsprechenden SLOT_MULTISRC schalten
 * sonst Rx2 ausschalten
 * Suche dabei Senke anhand von src_idx
\*--------------------------------------------------------------------------------*/
void FPGA_ReplaceTimeslotbyProto(unsigned int src_idx, unsigned int Protocol);

/*--------------------------------------------------------------------------------*\
 * da es Echo-Probleme (POTS <-> TE/ISDN) geben kann, wird Hw-Cross je nach 
 * Konfiguration ausgeschaltet (und somit EC verwendet)
\*--------------------------------------------------------------------------------*/
void FPGA_Set_POTSEC_Config(unsigned int force_potsec);

/*--------------------------------------------------------------------------------*\
 * Nur sinnvoll fuer Hardwarechannel
 * Setzt den Wideband-Mode z.B. G722 over DECT bzw. G722 over ISDN
 * Mode: 0: aus
 * Mode: 1: an
\*--------------------------------------------------------------------------------*/
void FPGA_SetHwWidebandMode(unsigned char BChan, unsigned char Mode);

/*--------------------------------------------------------------------------------*\
 * CtrlData: NULL: Trigger setzen
 * Teilt BCHAN-Offset etc. fuer DECT, MINI und Standleitung mit 
 * CtrlData: [0] OffsetDECT       [1] FirstDECT       [2] MaxDECT 
 *           [3] OffsetMINI       [4] FirstMINI       [5] MaxMINI
 *           [6] OffsetLeasedLine [7] FirstLeasedLine [8] MaxLeasedLine
 * Returnwert: != 0 wenn Aenderung aufgetreten
\*--------------------------------------------------------------------------------*/
int FPGA_ChannelCtrl(unsigned char *CtrlData);

/*--- Achtung! Index muss mit gSlotTable uebereinstimmen ---*/
#define SLOTIDX_SLIC1           0x00
#define SLOTIDX_SLIC2           0x01
#define SLOTIDX_TE_B1           0x02
#define SLOTIDX_TE_B2           0x03
#define SLOTIDX_NT_B1           0x04
#define SLOTIDX_NT_B2           0x05
#define SLOTIDX_POTS            0x06
#define SLOTIDX_BCHAN_TMP       0x07
#define SLOTIDX_BCHAN_B1        0x08
#define SLOTIDX_BCHAN_B2        0x09
#define SLOTIDX_BCHAN_B1_       0x0A
#define SLOTIDX_BCHAN_B2_       0x0B
#define SLOTIDX_BCHAN_B1NT      0x0C
#define SLOTIDX_BCHAN_B2NT      0x0D
#define SLOTIDX_BCHAN_POTS      0x0E
#define SLOTIDX_BCHAN_VOIP1     0x0F
#define SLOTIDX_BCHAN_VOIP2     0x10
#define SLOTIDX_BCHAN_VOIP3     0x11
#define SLOTIDX_BCHAN_VOIP4     0x12
#define SLOTIDX_BCHAN_VOIP5     0x13
#define SLOTIDX_BCHAN_VOIP1_    0x14
#define SLOTIDX_BCHAN_VOIP2_    0x15
#define SLOTIDX_BCHAN_VOIP3_    0x16
#define SLOTIDX_BCHAN_VOIP4_    0x17
#define SLOTIDX_BCHAN_VOIP5_    0x18
#define SLOTIDX_D_TE            0x19
#define SLOTIDX_D_NT            0x1A    
#define SLOTIDX_BCHAN_D         0x1B
#define SLOTIDX_BCHAN_DNT       0x1C
#define SLOTIDX_DIALTONE        0x1D
#define SLOTIDX_ALERTTONE       0x1E
#define SLOTIDX_BUSYTONE        0x1F
#define SLOTIDX_FBBUSYTONE      0x20
#define SLOTIDX_TONE425         0x21
#define SLOTIDX_TONE450         0x22
#define SLOTIDX_TONEMIXED       0x23
#define SLOTIDX_SILENCE         0x24
#define SLOTIDX_MOH             0x25
#define SLOTIDX_SPECDIALTONE    0x26
#define SLOTIDX_WAKEUPTONE      0x27
#define SLOTIDX_FASTBUSYTONE    0x28
#define SLOTIDX_SITONE          0x29
#define SLOTIDX_POSQUIT_HN      0x2A
#define SLOTIDX_NEGQUIT_HN      0x2B
#define SLOTIDX_V23             0x2C
#define SLOTIDX_DECT1           0x2D
#define SLOTIDX_DECT2           0x2E
#define SLOTIDX_DECT3           0x2F
#define SLOTIDX_DECT4           0x30
#define SLOTIDX_DECT5           0x31
#define SLOTIDX_DECT6           0x32
#define SLOTIDX_MINI1           0x33
#define SLOTIDX_MINI2           0x34
#define SLOTIDX_MINI3           0x35
#define SLOTIDX_LOOP            0x36

#endif /* _BLK_PRIV_H */

