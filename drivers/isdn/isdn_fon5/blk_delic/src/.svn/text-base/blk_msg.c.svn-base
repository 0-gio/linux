/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/
#if 0
/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include <linux/ubik2_ul.h>
#include "debug.h"
#include "lower.h"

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
 * empfangene Messages verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
/*--- void Block_RxMessage(unsigned char* RxBuffer, unsigned int RxCount) ---*/
/*--- { ---*/
    /*--- struct _ar7ubik2_link_message_toar7* Message = (struct _ar7ubik2_link_message_toar7*)RxBuffer; ---*/
    /*--- unsigned int Chan; ---*/
        
    /*--- if (RxCount < sizeof(struct _ar7ubik2_link_message_toar7)) ---*/
    /*--- { ---*/
        /*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_ERROR, ("BLK: invalid message, too short, len=%d \n", RxCount)); ---*/
        /*--- return; ---*/
    /*--- } ---*/
    /*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_TRACE, ---*/ 
                 /*--- ("BLK: RxMessage, chan=%s cmd=%s param=%s reason=%s \n", ---*/
                  /*--- (Message->Channel == logic_chan_Messages) ? "messages" : ---*/  
                  /*--- (Message->Channel == logic_chan_D_Kanal_TE) ? "dchanTE" : ---*/  
                  /*--- (Message->Channel == logic_chan_D_Kanal_NT) ? "dchanNT" : ---*/  
                  /*--- (Message->Channel == logic_chan_Manhattan0_Data) ? "manh0" : ---*/  
                  /*--- (Message->Channel == logic_chan_Manhattan1_Data) ? "manh1" : ---*/  
                  /*--- (Message->Channel == logic_chan_Manhattan2_Data) ? "manh2" : ---*/  
                  /*--- (Message->Channel == logic_chan_Transparent) ? "transparent" : ---*/  
                  /*--- (Message->Channel == logic_chan_AnalogAB) ? "analogab" : "unknown" , ---*/
                  /*--- (Message->Command == link_command_open) ? "open" : ---*/ 
                  /*--- (Message->Command == link_command_close) ? "close" : ---*/ 
                  /*--- (Message->Command == link_command_flush) ? "flush" : "unknown", ---*/
                  /*--- (Message->Param == link_param_none) ? "none" : ---*/
                  /*--- (Message->Param == link_param_proto_hdlc) ? "protocol_hdlc" : ---*/
                  /*--- (Message->Param == link_param_proto_transp) ? "protocol_transparent" : ---*/
                  /*--- (Message->Param == link_param_tx) ? "tx" : ---*/
                  /*--- (Message->Param == link_param_rx) ? "rx" : ---*/
                  /*--- (Message->Param == link_param_tx_rx) ? "tx_rx" : ---*/
                  /*--- (Message->Param == link_param_extended) ? "extended_param" : "unknown", ---*/
                  /*--- (Message->Reason == link_reason_success) ? "success" : ---*/
                  /*--- (Message->Reason == link_reason_fail) ? "fail" : ---*/
                  /*--- (Message->Reason == link_reason_already_open) ? "already_open" : ---*/
                  /*--- (Message->Reason == link_reason_already_closed) ? "already_closed" : ---*/
                  /*--- (Message->Reason == link_reason_pending) ? "pending" : ---*/
                  /*--- (Message->Reason == link_reason_unknown_param) ? "unknown_parameter" : ---*/
                  /*--- (Message->Reason == link_reason_unknown_command) ? "unknown_command" : ---*/
                  /*--- (Message->Reason == link_reason_unknown_channel) ? "unknown_channel" : "unknown")); ---*/

    /*--- switch (Message->Command) ---*/
    /*--- { ---*/
        /*--- case link_command_open: ---*/
            /*--- if (Message->Reason == link_reason_success || Message->Reason == link_reason_already_open) ---*/
            /*--- { ---*/
                /*--- Chan = LChanToChan(Message->Channel); ---*/
/*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: RxMessage, open Chan=%x MsgChan=%d ========\n", Chan, Message->Channel)); ---*/
                /*--- Block_Activate(LChanToChan(Message->Channel)); ---*/
            /*--- } ---*/
            /*--- break; ---*/
                      
        /*--- case link_command_close: ---*/
            /*--- if (Message->Reason == link_reason_success || Message->Reason == link_reason_already_closed) ---*/
            /*--- { ---*/
                /*--- Chan = LChanToChan(Message->Channel); ---*/
/*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_MSG, DEBUG_LEVEL_INFO, ("BLK: RxMessage, close Chan=%x MsgChan=%d ========\n", Chan, Message->Channel)); ---*/
                /*--- Block_Deactivate(LChanToChan(Message->Channel), TRUE); ---*/
            /*--- } ---*/
            /*--- break; ---*/
                      
        /*--- case link_command_flush: ---*/
            /*--- break; ---*/
    /*--- } ---*/
/*--- } ---*/
#endif
