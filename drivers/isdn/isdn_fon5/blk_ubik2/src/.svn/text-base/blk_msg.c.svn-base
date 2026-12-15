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
#include "blk_priv.h"
#include "blk.h"
#include <linux/ubik2_ul.h>
#include "ubik2_lmp.h"
#include "debug.h"
#include "lower.h"
#include "trace.h"

void*            MsgQueue;
void*            AnalogABQueue;
struct _MsgNode* MsgQueueCurrentNode;
struct _MsgNode* AnalogABQueueCurrentNode;

/*-------------------------------------------------------------------------------------------------------------------*\
 * einzelen Queue-Eintrage allozieren
\*-------------------------------------------------------------------------------------------------------------------*/
struct _MsgNode* Block_QueueAllocNode(unsigned int Length)
{
    struct _MsgNode* Node = (struct _MsgNode*)CA_MALLOC(sizeof(struct _MsgNode));
    if (Node)
    {
        Node->Data = (unsigned char*)CA_MALLOC(Length);
        if (Node->Data == NULL)
        {
            CA_FREE(Node);
            return NULL;
        }
        Node->Length = 0;
    }
    return Node;
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * einzelen Queue-Eintrage freigeben
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_QueueRemoveNode(struct _MsgNode* Node)
{
    assert(Node != NULL);
    if (Node->Data != NULL)
    {
        CA_FREE(Node->Data);
    }
    CA_FREE(Node);        
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Message Queue komplett entleeren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_QueueClear(void* Queue)
{
    while (!QU_IsEmpty(Queue))
    {
        Block_QueueRemoveNode(QU_Dequeue(Queue));
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Message Queue initialisieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_QueueInit(void)
{
    QU_Init(MsgQueue);
    Block_QueueClear(MsgQueue);
    MsgQueueCurrentNode = NULL;
    Block_QueueClear(AnalogABQueue);
    AnalogABQueueCurrentNode = NULL;
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: Message/AnalogAB queue init done"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Message Queue initialisieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_QueueDeinit(void)
{
    Block_QueueClear(MsgQueue);
    if (MsgQueueCurrentNode != NULL)
    {
        Block_QueueRemoveNode(MsgQueueCurrentNode);
        MsgQueueCurrentNode = NULL;
    }
    Block_QueueClear(AnalogABQueue);
    if (AnalogABQueueCurrentNode != NULL)
    {
        Block_QueueRemoveNode(AnalogABQueueCurrentNode);
        AnalogABQueueCurrentNode = NULL;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: Message/AnalogAB queue deinit done"));
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * Message senden
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_SendMessage(unsigned char* Message, unsigned int Length)
{
    struct _MsgNode* Node = NULL;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_TRACE, ("BLK: send message, len=%d ", Length));
    if (Length == 0)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_WARNING, ("BLK: send message: len=0, rejected!\n"));
        return;
    }
    Node = Block_QueueAllocNode(Length);
    if (Node == NULL)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_ERROR, ("BLK: send message: out of memory\n"));
        return;
    }
    memcpy(Node->Data, Message, Length);
    Node->Length = (int)Length;
    QU_Enqueue(MsgQueue, Node);
    UBIK2UL_TxTrigger(CHAN_MESSAGE);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Tx-Callback für Messages
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_TxMessage(char** TxBuffer)
{
    /* fertige Message aus vorherigem Aufruf entfernen */
    if (MsgQueueCurrentNode != NULL)
    {
        Block_QueueRemoveNode(MsgQueueCurrentNode);
        MsgQueueCurrentNode = NULL;
    }
    /* nächste Message abschicken */
    if (QU_IsEmpty(MsgQueue))
    {
        return 0;
    }
    MsgQueueCurrentNode = QU_Dequeue(MsgQueue);
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_TRACE, 
                 ("BLK: UL TxMessage, len=%x ========\n", MsgQueueCurrentNode->Length));
    *TxBuffer = (char*)MsgQueueCurrentNode->Data;
    return MsgQueueCurrentNode->Length;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * empfangene Messages verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_RxMessage(unsigned char* RxBuffer, unsigned int RxCount)
{
    struct _ar7ubik2_link_message_toar7* Message = (struct _ar7ubik2_link_message_toar7*)RxBuffer;
    unsigned int Chan;
     
    if (RxCount < sizeof(struct _ar7ubik2_link_message_toar7))
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_ERROR, ("BLK: invalid message, too short, len=%d \n", RxCount));
        return;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_TRACE, 
                 ("BLK: RxMessage, chan=%s cmd=%s param=%s reason=%s \n",
                  (Message->Channel == logic_chan_Messages) ? "messages" :  
                  (Message->Channel == logic_chan_D_Kanal_TE) ? "dchanTE" :  
                  (Message->Channel == logic_chan_D_Kanal_NT) ? "dchanNT" :  
                  (Message->Channel == logic_chan_Manhattan0_Data) ? "manh0" :  
                  (Message->Channel == logic_chan_Manhattan1_Data) ? "manh1" :  
                  (Message->Channel == logic_chan_Manhattan2_Data) ? "manh2" :  
                  (Message->Channel == logic_chan_Transparent) ? "transparent" :  
                  (Message->Channel == logic_chan_AnalogAB) ? "analogab" : "unknown" ,
                  (Message->Command == link_command_open) ? "open" : 
                  (Message->Command == link_command_close) ? "close" : 
                  (Message->Command == link_command_flush) ? "flush" : "unknown",
                  (Message->Param == link_param_none) ? "none" :
                  (Message->Param == link_param_proto_hdlc) ? "protocol_hdlc" :
                  (Message->Param == link_param_proto_transp) ? "protocol_transparent" :
                  (Message->Param == link_param_tx) ? "tx" :
                  (Message->Param == link_param_rx) ? "rx" :
                  (Message->Param == link_param_tx_rx) ? "tx_rx" :
                  (Message->Param == link_param_extended) ? "extended_param" : "unknown",
                  (Message->Reason == link_reason_success) ? "success" :
                  (Message->Reason == link_reason_fail) ? "fail" :
                  (Message->Reason == link_reason_already_open) ? "already_open" :
                  (Message->Reason == link_reason_already_closed) ? "already_closed" :
                  (Message->Reason == link_reason_pending) ? "pending" :
                  (Message->Reason == link_reason_unknown_param) ? "unknown_parameter" :
                  (Message->Reason == link_reason_unknown_command) ? "unknown_command" :
                  (Message->Reason == link_reason_unknown_channel) ? "unknown_channel" : "unknown"));

    switch (Message->Command)
    {
        case link_command_open:
            if (Message->Reason == link_reason_success || Message->Reason == link_reason_already_open)
            {
                Chan = LChanToChan(Message->Channel);
D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: RxMessage, open Chan=%x MsgChan=%d ========\n", Chan, Message->Channel));
                Block_Activate(LChanToChan(Message->Channel));
            }
            break;
            
        case link_command_close:
            if (Message->Reason == link_reason_success || Message->Reason == link_reason_already_closed)
            {
                Chan = LChanToChan(Message->Channel);
D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: RxMessage, close Chan=%x MsgChan=%d ========\n", Chan, Message->Channel));
                Block_Deactivate(LChanToChan(Message->Channel), TRUE);
            }
            break;
            
        case link_command_flush:
            break;

        case link_command_trace:
        {
            /* Aufbau Trace-Message: Byte0-3 Header, Byte4-5 Länge(LO/HI), Byte6 Chan, Byte7+ Trace-TextString */
            unsigned char Buff[32];
            unsigned int Len = (RxBuffer[4] > 28) ? 28 : RxBuffer[4];
            unsigned int Cnt;
            Buff[0] = 0xFE;
            Buff[1] = 0xFF;
            Buff[2] = 0xFC;
            Buff[3 + Len] = 0x00;
            Cnt = Len;
            while (Cnt--)
            {
                Buff[Cnt + 3] = RxBuffer[Cnt + 7];
            }
            TraceRxIRQ(RxBuffer[6], Buff, Len + 4);
            break;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * AnalogAB-Daten senden
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_SendAnalogAB(unsigned short Function, unsigned char* Data, unsigned int Length)
{
    struct _MsgNode* Node = NULL;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_ANALOGAB, DEBUG_LEVEL_TRACE,
                 ("BLK: send AnalogAB, function=%d, len=%d", Function, Length));
    Node = Block_QueueAllocNode(Length + 2);
    if (Node == NULL)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_ANALOGAB, DEBUG_LEVEL_ERROR, ("BLK: send AnalogAB: out of memory\n"));
        return;
    }
    *(unsigned short*)(Node->Data) = Function;
    if (Length)
    {
        memcpy(Node->Data + 2, Data, Length);
    }
    Node->Length = (int)(Length + 2);
    QU_Enqueue(AnalogABQueue, Node);
    UBIK2UL_TxTrigger(CHAN_ANALOGAB);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Tx-Callback für AnalogAB
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_TxAnalogAB(char** TxBuffer)
{
    /* fertige Message aus vorherigem Aufruf entfernen */
    if (AnalogABQueueCurrentNode != NULL)
    {
        Block_QueueRemoveNode(AnalogABQueueCurrentNode);
        AnalogABQueueCurrentNode = NULL;
    }
    /* nächste Message abschicken */
    if (QU_IsEmpty(AnalogABQueue))
    {
        return 0;
    }
    AnalogABQueueCurrentNode = QU_Dequeue(AnalogABQueue);
    *TxBuffer = (char*)AnalogABQueueCurrentNode->Data;
    return AnalogABQueueCurrentNode->Length;
}

