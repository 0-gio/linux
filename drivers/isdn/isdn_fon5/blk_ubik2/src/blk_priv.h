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
#include "basetype.h"
#include "bconsts.h"
#include "li.h"
#include "_nqueue.h"

extern volatile unsigned long E1_TimeBase;

#define PARAM_NOT_USED(p) ((p) = (p))

#define INIT_RESET 0
#define INIT_OK    1

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanalnummern
\*-------------------------------------------------------------------------------------------------------------------*/ 
#define NO_CHAN   (unsigned int)-1

#define CHAN_B1       0
#define CHAN_B2       1
#define CHAN_B3       2
#define CHAN_D        3
#define CHAN_DNT      4
#define CHAN_MESSAGE  5
#define CHAN_ANALOGAB 6
#define CHAN_MAX      7

#define BCHAN_B1     0x00
#define BCHAN_B2     0x01
#define BCHAN_B1_    0x02
#define BCHAN_B2_    0x03
#define BCHAN_B1NT   0x04
#define BCHAN_B2NT   0x05
#define BCHAN_POTS   0x06
#define BCHAN_VOIP1  0x07
#define BCHAN_VOIP2  0x08
#define BCHAN_VOIP3  0x09
#define BCHAN_TMP	 0x0A
#define BCHAN_VOIP1_ 0x0B
#define BCHAN_VOIP2_ 0x0C
#define BCHAN_VOIP3_ 0x0D
#define BCHAN_VIRTUAL_SIP_OFFSET  (BCHAN_VOIP1_ - BCHAN_VOIP1)
#if (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#error (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#endif
#define BCHAN_MAX  B_MAXCHANNEL
#if (B_MAXCHANNEL <= BCHAN_VOIP3) 
#error (B_MAXCHANNEL <= BCHAN_VOIP3) 
#endif
/*--- nur für Standleitungfunktionalitaet: ---*/ 
#define BCHAN_AB1  (BCHAN_TMP + 0)
#define BCHAN_AB2  (BCHAN_TMP + 1)
#define BCHAN_AB3  (BCHAN_TMP + 2)
#define BCHAN_D    0x80
#define BCHAN_DNT  0x82

#define FRAME_START 0x01
#define FRAME_END   0x02
#define FRAME_ERROR 0x04

#define UL_TRANSFER_SIZE 128

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ereignisse der Block-Ebene
\*-------------------------------------------------------------------------------------------------------------------*/ 
#define EVENT_OPEN_SUCCESS           0x0001
#define EVENT_ALREADY_OPEN           0x0002
#define EVENT_CLOSE_SUCCESS          0x0003
#define EVENT_DATA_OVERFLOW_UNDERRUN 0x0004

/*-------------------------------------------------------------------------------------------------------------------*\
 * globale Variable
\*-------------------------------------------------------------------------------------------------------------------*/ 
extern unsigned int   Block_InitStatus;   
extern unsigned int   Block_BuffSize;            

extern unsigned int   Block_Proto[CHAN_MAX];  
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
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc, unsigned char* RxSlot, unsigned char* TxSlot);
unsigned int BChanToChan(unsigned int BChan);
unsigned int ChanToBChan(unsigned int Chan);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_act.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
void Block_Activate(unsigned int Chan);
void Block_Deactivate(unsigned int Chan, unsigned int E1Ind);
void Block_EventHandler(BCHAN BChan, unsigned int Event);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_rx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
void Block_Rx(unsigned int Chan, unsigned char* RxBuffer, unsigned int RxCount, unsigned int Flags);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_tx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
int Block_Tx(unsigned int Chan, char** TxBuffer, unsigned int* Flags);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_msg.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
struct _MsgNode {
    QU             Control;
    unsigned char* Data;
    int            Length;
};
void Block_QueueInit(void);
void Block_QueueDeinit(void);
void Block_SendMessage(unsigned char* Message, unsigned int Length);
void Block_RxMessage(unsigned char* RxBuffer, unsigned int RxCount);
int Block_TxMessage(char** TxBuffer);
int Block_TxAnalogAB(char** TxBuffer);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_link.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
int UBIK2UL_Init(void);
void UBIK2UL_Deinit(void);
void UBIK2UL_TxTrigger(unsigned int Chan);
unsigned int ChanToLChan(unsigned int Chan);
unsigned int LChanToChan(unsigned int LChan);

#endif /* _BLK_PRIV_H */

