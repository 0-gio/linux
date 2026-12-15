/*---------------------------------------------------------------------------*\
 *
 *  $Id$
 * 
 *  $Log$
 *
\*---------------------------------------------------------------------------*/

#ifndef _E1_WRAP_H_
#define _E1_WRAP_H_

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "li.h"
#include "_nqueue.h"
#include "dconsts.h"

#if CONFIG_FBOX_UBIK2 == 3
#define TX_WAIT_QUEUE_MAX 2            /* ISDN / DECT */
#define BCHAN_TO_QUEUEINDEX(Bchan) 0
#elif CONFIG_FBOX_UBIK2 == 5
#define TX_WAIT_QUEUE_MAX (NT_D_CHANNEL_MAX - NT_D_CHANNEL + 1)    /* D-NT channels */
#define BCHAN_TO_QUEUEINDEX(Bchan) (BChan - 0x80 - NT_D_CHANNEL)
#else
#define TX_WAIT_QUEUE_MAX 1
#define BCHAN_TO_QUEUEINDEX(Bchan) 0
#endif

struct _TxWaitNode {
    QU                      Control;
    struct _kanal_transfer* Data;
};

struct _TxWaitQueue {
    void*               Queue;
    struct _TxWaitNode* CurrentNode;
};

extern struct _TxWaitQueue TxWaitQueues[TX_WAIT_QUEUE_MAX];

unsigned int D1_GetTxData(BCHAN BChan, E1_TXDATA TxBuffer);
#if CONFIG_FBOX_UBIK2 == 3
void D1_GetTxDataDECT(unsigned char* Buffer, unsigned int* Length);
#endif

void TxWaitQueueInit(void);
void TxWaitQueueRemoveNode(struct _TxWaitNode* Node);
void TxWaitQueueClear(struct _TxWaitQueue* TxWaitQueue);

#endif

