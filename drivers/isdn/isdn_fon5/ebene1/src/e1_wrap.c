/*---------------------------------------------------------------------------*\
 *
 *  $Id$
 * 
 *  $Log$
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "e1_priv.h"
#if defined(NT_MODE)
#include "e1_wrap.h"
#include "lower.h"
#include "channel.h"
#include "queues.h"
#include "messages.h"
/*--- #include "d3_intf.h" ---*/
#include "critical.h"
#include "mem_sub.h"
#include "li.h"
#include "_nqueue.h"
#include "d2l_d3.h"
#include "trace.h"

struct _TxWaitQueue TxWaitQueues[TX_WAIT_QUEUE_MAX];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TxWaitQueueRemoveNode(struct _TxWaitNode* Node)
{
    assert(Node != NULL);
    Transfer_Unlink(Node->Data);
    MEM_SubFree(0, Node);        
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TxWaitQueueClear(struct _TxWaitQueue* TxWaitQueue)
{
    while (!QU_IsEmpty(TxWaitQueue->Queue))
    {
        TxWaitQueueRemoveNode(QU_Dequeue(TxWaitQueue->Queue));
    }
    TxWaitQueue->CurrentNode = NULL;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TxWaitQueueInit(void)
{
    unsigned int Cnt;
    for (Cnt = 0; Cnt < TX_WAIT_QUEUE_MAX; Cnt++)
    {
        QU_Init(TxWaitQueues[Cnt].Queue);
        TxWaitQueueClear(&TxWaitQueues[Cnt]);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int D1_GetTxData(BCHAN BChan, E1_TXDATA TxBuffer)
{
    struct _TxWaitQueue* TxWaitQueue = &TxWaitQueues[BCHAN_TO_QUEUEINDEX(BChan)];

    if (TxWaitQueue->CurrentNode != NULL)
    {
        TxWaitQueueRemoveNode(TxWaitQueue->CurrentNode);
        TxWaitQueue->CurrentNode = NULL;
    }

    if (QU_IsEmpty(TxWaitQueue->Queue))
    {
        return UNDEF_B2DATA;
    }
    TxWaitQueue->CurrentNode = QU_Dequeue(TxWaitQueue->Queue);
    assert(TxWaitQueue->CurrentNode != NULL);
    
    TxBuffer[0].Bufferlen = 0;
    TxBuffer[0].pBuffer = NULL;
    TxBuffer[1].Bufferlen = 0;
    TxBuffer[1].pBuffer = NULL;
    TxBuffer[2].Bufferlen = TxWaitQueue->CurrentNode->Data->Header.DataLength;
    TxBuffer[2].pBuffer = TxWaitQueue->CurrentNode->Data->Data;
#if defined(TRACE)
	TraceTxIRQ( BChan, TxBuffer);
#endif /* defined(TRACE) */

    return 0x1234;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if CONFIG_FBOX_UBIK2 == 3
void D1_GetTxDataDECT(unsigned char* Buffer, unsigned int* Length)
{
    if (TxWaitQueues[1].CurrentNode != NULL)
    {
        TxWaitQueueRemoveNode(TxWaitQueues[1].CurrentNode);
        TxWaitQueues[1].CurrentNode = NULL;
    }

    if (QU_IsEmpty(TxWaitQueues[1].Queue))
    {
        *Length = 0;
        return;
    }
    TxWaitQueues[1].CurrentNode = QU_Dequeue(TxWaitQueues[1].Queue);
    assert(TxWaitQueues[1].CurrentNode != NULL);
    
    *Length = TxWaitQueues[1].CurrentNode->Data->Header.DataLength;
    memcpy(Buffer, TxWaitQueues[1].CurrentNode->Data->Data, *Length);
#if defined(TRACE) && 0 /* eigentlich wird immer D1_GetTxData mit entsprechendem Trace aufgerufen */
	{
    	E1_TXDATA IrqTxInfo;
    	/* Trace mit alter Schnittstelle - Anfang */
    	memset(&IrqTxInfo, 0, sizeof(IrqTxInfo));
    	IrqTxInfo[0].Bufferlen = Length;
    	IrqTxInfo[0].pBuffer = Buffer;
    	Buffer[0] |= 0x04; /* Trace zum DECT kennzeichnen */
    	TraceTxIRQ( 0x82/* BCHAN_DNT */, IrqTxInfo);
    	Buffer[0] = TxWaitQueues[1].CurrentNode->Data->Data[0];
    }
#endif
}
#endif

#endif /* NT_MODE */

