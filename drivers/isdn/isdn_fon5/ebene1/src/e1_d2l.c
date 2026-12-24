/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

/*
 * Funktionen zur Anbindung von D1 an D2L
 * siehe d1_d2l.h
*/


#include "basetype.h"
#include "e1.h"
#include "e1_priv.h"
#if defined(NT_MODE)
#include "lower.h"
#include "channel.h"
#include "queues.h"
#include "messages.h"
#include "critical.h"
#include "mem_sub.h"
#include "schedule.h"
#include "li.h"
#include "_nqueue.h"
#include "d2l_d3.h"
#include "d2l_d1.h"
#include "d2l_sysi.h"
#include "e1_d2l.h"
#include "e1_wrap.h"
#include "blk.h"
#include "trace.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D1_TxData( BCHAN BChan, struct _kanal_transfer *p_transfer )
{
    struct _TxWaitNode* Node = (struct _TxWaitNode*)MEM_SubAlloc(0, sizeof(struct _TxWaitNode));

    if (Node == NULL)
    {
        Transfer_Unlink(p_transfer);
        return FALSE;
    }

    Node->Data = p_transfer;
    QU_Enqueue(TxWaitQueues[BCHAN_TO_QUEUEINDEX(BChan)].Queue, Node);
#if (CONFIG_FBOX_UBIK2 == 3) && defined(DECT)
    if (BLK_DECTExists() == TRUE)
    {
        /* Kopie für DECT erstellen */
        Node = (struct _TxWaitNode*)MEM_SubAlloc(0, sizeof(struct _TxWaitNode));
        if (Node == NULL)
        {
            Transfer_Unlink(p_transfer);
            return FALSE;
        }
        Transfer_Link(p_transfer); /* das Transfer-Element wird an einer weiteren Stelle genutzt und freigegeben */
        Node->Data = p_transfer;
        QU_Enqueue(TxWaitQueues[1].Queue, Node);
    }
#endif
    if ( !ChM_IsDChan( BChan ))
    {
        CA_PRINTF("ERROR: invalid BChan: %#x\n", BChan );
        return FALSE;
    }
    D1_Enqueue32(PH_DATA_REQ, 0, 0, BChan );
    CM_CheckedTriggerTimerIrq();
    return TRUE;
}
/*---------------------------------------------------------------------------*\
 * Rückgabe: TRUE == ist schon offen
\*---------------------------------------------------------------------------*/
unsigned int D1_Open(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS( BChan );
    if (E1_Active == TRUE)
    {
        return TRUE;
    }
    /*CA_PRINTF("E1: wrapper: D1_Open()\n");*/
    if (E1_WaitForBLKOpen == FALSE)
    {
        /* D1_Open wird von Ebene2 bei jedem Tx aufgerufen. Beim ersten Mal muss die TxWaitQueue initialisiert    */
        /* werden, aber wenn dann ein weiterer E2-Tx folgt, bevor der Aufbau abgeschlossen ist (also solange      */
        /* !E1_Active), darf die TxQueue nicht nochmal gelöscht werden, sonst gehen die Daten vom 1. Tx verloren. */
        TxWaitQueueClear(&TxWaitQueues[BCHAN_TO_QUEUEINDEX(BChan)]);
#if CONFIG_FBOX_UBIK2 == 3 && defined(DECT)
        if (BLK_DECTExists() == TRUE)
        {
            TxWaitQueueClear(&TxWaitQueues[1]);
        }
#endif
    }
	TraceRxIRQ( BChan, E1_TraceAktReqMsg, E1_TraceAktReqMsgSize);
    E1_Open( BChan,
            CAP20_B1_HDLC64,
            NULL,
            CAP20_B3_Nul,
            NULL,
            NULL,
            FALSE,
            FALSE,
            BLOCK_SIZE,
            BLOCK_SIZE);
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D1_Close(BCHAN BChan)
{
    TxWaitQueueClear(&TxWaitQueues[BCHAN_TO_QUEUEINDEX(BChan)]);
#if CONFIG_FBOX_UBIK2 == 3 && defined(DECT)
    if (BLK_DECTExists() == TRUE)
    {
        TxWaitQueueClear(&TxWaitQueues[1]);
    }
    if (BLK_DECTExists() == FALSE)  /* bei DECT: kein E1_Close, Ebene 1 ist daueraktiv */
#endif
    {
	    TraceRxIRQ( BChan, E1_TraceDeaktReqMsg, E1_TraceDeaktReqMsgSize);
        E1_Close( BChan );
    }
}

#endif /* NT_MODE */

