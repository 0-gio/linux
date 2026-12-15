/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_priv.h 1.5 2004/03/16 16:55:30Z strevisany Exp $
 *
 * $Log: blk_priv.h $
 * Revision 1.5  2004/03/16 16:55:30Z  strevisany
 * Revision 1.4  2004/02/23 11:18:08Z  NPansch
 * - NP: Makro SET_DEVICE_WINDOW() entfernt
 * Revision 1.3  2004/02/20 10:42:46Z  strevisany
 * Revision 1.2  2004/02/12 10:57:34Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.7  2001/02/01 14:19:29Z  NPansch
 * - NP: ISAC-SX workaround für Synchronisierung
 * Revision 1.6  2000/08/04 09:23:57Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.5  2000/06/30 07:32:07Z  NPansch
 * - NP: channel allocation (Festverbindung) vollständig implementiert
 * Revision 1.4  2000/04/06 08:01:20Z  NPansch
 * - NP: Einführung der Port-IO-Schnittstelle
 * Revision 1.3  1999/11/25 08:14:32Z  NPansch
 * - NP: mehrfaches Öffnen im B-Kanal ermöglicht
 * Revision 1.2  1999/09/16 15:54:07Z  NPansch
 * - NP: Initialisierung überarbeitet
 * Revision 1.1  1999/08/06 13:31:53Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

#ifndef _BLK_PRIV_H
#define _BLK_PRIV_H
/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bconsts.h"
#include "port_io.h"

extern volatile unsigned long E1_TimeBase;

#define PARAM_NOT_USED(p) ((p) = (p))

#define INIT_RESET 0
#define INIT_OK    1

#define ISACSX_SYNC_WORKAROUND

/*---------------------------------------------------------------------------*\
 * Kanalnummern
\*---------------------------------------------------------------------------*/
#define NO_CHAN   (unsigned int)-1

#define CHAN_B1   0
#define CHAN_B2   1
#define CHAN_D    2
#if defined(NT_MODE)
#define CHAN_B1NT 3
#define CHAN_B2NT 4
#define CHAN_DNT  5
#define CHAN_MAX  6
#else
#define CHAN_MAX  3
#endif

#define BCHAN_B1     0x00
#define BCHAN_B2     0x01
#define BCHAN_B1_    0x02
#define BCHAN_B2_    0x03
#define BCHAN_D      0x80
#if defined(NT_MODE)
#define BCHAN_B1NT   0x04
#define BCHAN_B2NT   0x05
#define BCHAN_POTS   0x06
#define BCHAN_IC2    0x07
#define BCHAN_VOIP1  0x08
#define BCHAN_VOIP2  0x09
#define BCHAN_VOIP1_ 0x0A
#define BCHAN_VOIP2_ 0x0B
#define BCHAN_DNT    0x82
#else
#define BCHAN_POTS   0x04
#define BCHAN_IC2    0x05
#define BCHAN_VOIP1  0x06
#define BCHAN_VOIP2  0x07
#define BCHAN_VOIP1_ 0x08
#define BCHAN_VOIP2_ 0x09
#endif
#define BCHAN_VIRTUAL_SIP_OFFSET  (BCHAN_VOIP1_ - BCHAN_VOIP1)
#if (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#error (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#endif
#define BCHAN_MAX  B_MAXCHANNEL
#if (B_MAXCHANNEL <= BCHAN_VOIP2) 
#error (B_MAXCHANNEL <= BCHAN_VOIP2) 
#endif

#define IRQ_STATUS_RME  0x80
#define IRQ_STATUS_RPF  0x40
#define IRQ_STATUS_XPR  0x20
#define IRQ_STATUS_TIM  0x10    /* nur FCPCI II: Timer */
#define IRQ_STATUS_XMR  0x08
#define IRQ_STATUS_XDU  0x04
#define IRQ_STATUS_RFO  0x02
#define IRQ_STATUS_CIC  0x01

#define DEV_TE 0
#if defined(NT_MODE)
#define DEV_NT 1
#endif

/*---------------------------------------------------------------------------*\
 * Ereignisse der Block-Ebene
\*---------------------------------------------------------------------------*/
#define EVENT_OPEN_SUCCESS           0x0001
#define EVENT_ALREADY_OPEN           0x0002
#define EVENT_CLOSE_SUCCESS          0x0003
#define EVENT_DATA_OVERFLOW_UNDERRUN 0x0004

/*---------------------------------------------------------------------------*\
 * Hardware-Schnittstelle
\*---------------------------------------------------------------------------*/
        /* Solange CHAN_B1 == DEV_MANH_CHAN1 und CHAN_B2 == DEV_MANH_CHAN2   */
        /* definiert sind, ist hier kein Mapping nötig, ansonsten ACHTUNG !  */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static inline unsigned char inline_InpByte (unsigned port) {
#if !defined (NDEBUG)
	unsigned char	byte;

	byte = *((unsigned char *) port);
	return byte;
#else
	return *((unsigned char *) port);
#endif
} /* InpByte */

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void inline_OutpByte (unsigned port, unsigned char data) { 

	*((unsigned char *) port) = data;
} /* OutpByte */

#define READ_REG(r)           inline_InpByte(r)
#define WRITE_REG(r,v)        inline_OutpByte((r), (unsigned char)(v))

/*---------------------------------------------------------------------------*\
 * globale Variable
\*---------------------------------------------------------------------------*/
extern unsigned int   Block_InitStatus;
extern unsigned int   Block_BuffSize;
extern unsigned int   Block_FifoSize[CHAN_MAX];
#if defined(ISACSX_SYNC_WORKAROUND)
extern unsigned int   Block_ISACSXBugDetect;
extern unsigned int   Block_TimerActive;
#endif

extern unsigned int   Block_RegBase[CHAN_MAX];
extern unsigned int   Block_FifoBase[CHAN_MAX];
extern unsigned int   Block_Proto[CHAN_MAX];
extern unsigned int   Block_EC[CHAN_MAX];
extern unsigned int   Block_Active[CHAN_MAX];
extern unsigned int   Block_ClosePending[CHAN_MAX];

extern unsigned char* Block_RxBuffer[CHAN_MAX];
extern unsigned int   Block_RxLength[CHAN_MAX];
extern unsigned int   Block_RxError[CHAN_MAX];
extern unsigned int   Block_RxFlush[CHAN_MAX];

extern unsigned char* Block_TxBuffer[CHAN_MAX];
extern unsigned int   Block_TxLength[CHAN_MAX];
extern unsigned int   Block_TxReadCount[CHAN_MAX];
extern unsigned int   Block_TxBusy[CHAN_MAX];

extern unsigned int   Block_SIPLoopBChan[CHAN_MAX];
extern unsigned int   Block_SIPLoopTxLength[CHAN_MAX];
extern unsigned char* Block_SIPLoopTxBuffer[CHAN_MAX];

/*---------------------------------------------------------------------------*\
 * Abstraktionsschicht für D-Kanal_Hardware
\*---------------------------------------------------------------------------*/
extern void                  (*DHW_Init)(void);
extern void                  (*DHW_ResetTransmitter)(unsigned int);
extern void                  (*DHW_ResetReceiver)(unsigned int);
extern void                  (*DHW_SendFifo)(unsigned int);
extern void                  (*DHW_SendFifoFrameEnd)(unsigned int);
extern void                  (*DHW_ReleaseRFifo)(unsigned int);
extern void                  (*DHW_SendCICommand)(unsigned int);
extern unsigned char         (*DHW_GetCIIndication)(void);
extern unsigned int          (*DHW_RxCount)(unsigned int);
extern unsigned int          (*DHW_FrameValid)(unsigned char);
extern unsigned char         (*DHW_IRStatus)(unsigned int);
extern unsigned char  DHW_CICommand[16];


#define BHW_Activate(Chan, Protocol) ISACSX_Setmode(Chan, Protocol, TRUE)
#define BHW_Deactivate(Chan) ISACSX_Setmode(Chan, BLK_PROTO_HDLC, FALSE)

/*---------------------------------------------------------------------------*\
 * E1 Callback-Funktionen
\*---------------------------------------------------------------------------*/
extern void           (*E1_OpenReadyFunc)(BCHAN);
extern void           (*E1_CloseReadyFunc)(BCHAN);
extern void           (*E1_RxFunc)(BCHAN, BYTE *, unsigned int, unsigned int);
extern unsigned int   (*E1_TxFunc)(BCHAN, BYTE **, unsigned int *);
extern void           (*E1_ErrFunc)(BCHAN, unsigned int);
extern void           (*E1_SetTimerFunc)(unsigned int, unsigned int);
extern void           (*E1_StopTimerFunc)(unsigned int);

/*---------------------------------------------------------------------------*\
 * IC Callback-Funktionen
\*---------------------------------------------------------------------------*/
extern void           (*IC_RxFunc)(BCHAN, BYTE *, unsigned int);
extern unsigned int   (*IC_TxFunc)(BCHAN, BYTE **, unsigned int *);
extern int BLK_IC_Init(void (*OnRx)(BCHAN, BYTE *, unsigned int),
                unsigned int(*OnTx)(BCHAN, BYTE **, unsigned int *));
extern void BLK_IC_Deinit(void);

/*---------------------------------------------------------------------------*\
 * blk_init.c
\*---------------------------------------------------------------------------*/
extern unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc);
extern unsigned int BChanToChan(unsigned int BChan);
extern unsigned int ChanToBChan(unsigned int Chan);
extern void Block_Wait(unsigned int MSec);

/*---------------------------------------------------------------------------*\
 * blk_act.c
\*---------------------------------------------------------------------------*/
extern void Block_Activate(unsigned int Chan);
extern void Block_Deactivate(unsigned int Chan, unsigned int E1Ind);

/*---------------------------------------------------------------------------*\
 * blk_irq.c
\*---------------------------------------------------------------------------*/
extern void Block_EventHandler(BCHAN BChan, unsigned int Event);

/*---------------------------------------------------------------------------*\
 * blk_rx.c
\*---------------------------------------------------------------------------*/
extern void Block_DRx(unsigned int Chan, unsigned int RxCount, unsigned int EndOfFrame);
extern void Block_BRx(unsigned int Chan,
                      unsigned int RxCount,
                      unsigned int EndOfFrame);

/*---------------------------------------------------------------------------*\
 * blk_tx.c
\*---------------------------------------------------------------------------*/
extern void Block_DTx(unsigned int Chan);
extern void Block_BTx(unsigned int Chan);

/*---------------------------------------------------------------------------*\
 * blk_isac.c
\*---------------------------------------------------------------------------*/
extern void Block_ISACActivate(unsigned int Chan);
extern void Block_ISACDeactivate(unsigned int Chan);
extern void Block_ISACState(unsigned char Indication);
#if defined(ISACSX_SYNC_WORKAROUND)
extern void ISACSX_EnableLevelDetect(void);
extern void ISACSX_DisableLevelDetect(void);
extern void ISACSX_HandleTrStatus(void);
#endif

/*---------------------------------------------------------------------------*\
 * blk_dect.c
\*---------------------------------------------------------------------------*/

/*--- #define SPI_LOOPBACK ---*/

#if defined(NT_MODE)
void Block_DECTStart(void);
void BLK_SPILink(void);

#if defined(SPI_LOOPBACK)
/* provisorische Loop-Queue */
#include "li.h"
#include "_nqueue.h"
extern void* LoopQueue;
struct _LoopNode {
    QU                      Control;
    unsigned char Outstanding;
    unsigned char Data[40];
    unsigned int  DataLength;
};
#endif /* SPI_LOOPBACK */
#endif

#endif /* _BLK_PRIV_H */

