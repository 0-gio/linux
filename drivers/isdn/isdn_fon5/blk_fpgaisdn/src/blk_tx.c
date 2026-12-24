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
#include <linux/ubik2_ul.h>
#include "blk_priv.h"
#include "blk_pcm.h"
#include "blk.h"
#include "critical.h"
#include "debug.h"
#include "e1_wrap.h"
#include "spi_ebene2.h"
#include "mem_sub.h"
#include "capi20.h"
#include "manufx.h"
#include "hdlc.h"
extern int capi_oslib_dect_hw;    /* os/src/main.h */

#include "pcmroute.h"
/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg)      ---*/
#define DBG_TRC(arg...)    

/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendevorgang anstoßen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: TxStart", BChan));

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }    
#if defined(DECT)
    EnterCritical();
	if ((pchan_inst->TxBusy == FALSE) && (pchan_inst->ClosePending == 0)) {
        pchan_inst->TxBusy = TRUE;
        LeaveCritical();
        if ((BChan == BCHAN_DNT) && (Block_DECTExists == TRUE)) {
            Spi2_TxStart();
        }
        return;
    }
    LeaveCritical();
#endif
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Daten senden
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_Tx(unsigned int BChan, char** TxBuffer, unsigned int Len) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    unsigned int TxCount = 0;
    unsigned int FrameFlags = 0;
    unsigned int LimitBlockSize;

    *TxBuffer = NULL;
#if !defined(NDEBUG)
    if(E1_TxFunc == NULL) {
        return 0;
    }
    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    LimitBlockSize = Len;
    if (pchan_inst->ClosePending == 0) {
    } else if (pchan_inst->Proto > BLK_PROTO_TRANSP) {
        pchan_inst->TxLength = 0;
    }
    if (pchan_inst->TxLength <= 0) {
        /* neuen Block aus E1 holen */
        pchan_inst->TxReadCount = 0;
        if (pchan_inst->Proto == BLK_PROTO_HDLC) {
            FrameFlags |= FRAME_START;
        }
        if (BChan == BCHAN_D) {
            E1_TxFunc(BCHAN_D_, &pchan_inst->TxBuffer, &pchan_inst->TxLength); /* 2. Controller priorisiert */
            if (pchan_inst->TxLength == 0) { /* neue Tx-Daten von E1 1. Controller holen ? */
                E1_TxFunc(BChan, &pchan_inst->TxBuffer, &pchan_inst->TxLength);
            }
        } else {
            E1_TxFunc(BChan, &pchan_inst->TxBuffer, &pchan_inst->TxLength);
        }
    }
    if (pchan_inst->TxLength == 0) {
#if defined(DECT)
        /* nichts da zum Senden */
        pchan_inst->TxBusy = FALSE;
#endif/*--- #if defined(DECT) ---*/
        return 0;
    }
    TxCount = pchan_inst->TxLength;
    if (TxCount > LimitBlockSize) {
        TxCount = LimitBlockSize;
    }
    *TxBuffer                = &pchan_inst->TxBuffer[pchan_inst->TxReadCount];
    pchan_inst->TxLength    -= TxCount;
    pchan_inst->TxReadCount += TxCount;
    /* Tx-Kommando schreiben */
    if (pchan_inst->Proto == BLK_PROTO_HDLC) {
        if (pchan_inst->TxLength == 0) {
            FrameFlags |= FRAME_END;
        }
    }
    DBG_TRC("[%x]BLK(%x): tx[%d, left:%d], START=%d END=%d ERROR=%d\n",
                 BChan, pchan_inst->Proto, TxCount, pchan_inst->TxLength, (FrameFlags & FRAME_START) ? 1 : 0,
                                                                   (FrameFlags & FRAME_END) ? 1 : 0,
                                                                   (FrameFlags & FRAME_ERROR) ? 1 : 0);
    return TxCount;
}
#if defined(DECT)
/*---------------------------------------------------------------------------*\
 * Sendedaten für DECT vom DNT-Kanal holen (Weiterleitung an E1)
\*---------------------------------------------------------------------------*/
void BLK_NTTx(unsigned char* Buffer, unsigned int* Length)
{
    D1_GetTxDataDECT(Buffer, Length);
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (Update-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTUpdateTx(unsigned char* Buffer, unsigned int Length)
{
    struct _DECTTxNode* Node;
    unsigned char*      Data;

    if (Block_DECTExists == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: no DECT existing -> DECT-Update-Request ignored!\n"));
        /* DECT nicht vorhanden: Daten verwerfen */
        return 4;
    }
    if (Block_DECTControlDECTActive == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: DECT is switched off -> DECT-Update-Request ignored!\n"));
        /* DECT nicht eingeschaltet: Daten verwerfen */
        return 5;
    }
    Node = (struct _DECTTxNode*)MEM_SubAlloc(0, sizeof(struct _DECTTxNode));
    if (Node == NULL)
    {
        return 6;
    }
    Data = (unsigned char*)MEM_SubAlloc(0, Length);
    if (Data == NULL)
    {
        MEM_SubFree(0, Node);
        return 6;
    }
    memcpy(Data, Buffer, Length);
    Node->Data = Data;
    Node->Length = Length;
    QU_Enqueue(Block_DECTUpdateTxQueue.Queue, Node);
    Spi2_TxStart();
    return 0;
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (Update-Endpoint) für DECT holen
\*---------------------------------------------------------------------------*/
void Block_DECTUpdateGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTUpdateTxQueue.CurrentNode != NULL)
    {
        MEM_SubFree(0, Block_DECTUpdateTxQueue.CurrentNode->Data);
        MEM_SubFree(0, Block_DECTUpdateTxQueue.CurrentNode);
        Block_DECTUpdateTxQueue.CurrentNode = NULL;
    }
    if (QU_IsEmpty(Block_DECTUpdateTxQueue.Queue))
    {
        *Length = 0;
        return;
    }
    Block_DECTUpdateTxQueue.CurrentNode = QU_Dequeue(Block_DECTUpdateTxQueue.Queue);
    assert(Block_DECTUpdateTxQueue.CurrentNode != NULL);
    *Length = Block_DECTUpdateTxQueue.CurrentNode->Length;
    memcpy(Buffer, Block_DECTUpdateTxQueue.CurrentNode->Data, *Length);
}


/*---------------------------------------------------------------------------*\
 * Sendedaten (Config-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTConfigTx(unsigned char* Buffer, unsigned int Length)
{
    struct _DECTTxNode* Node;
    unsigned char*      Data;

    if (Block_DECTExists == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: no DECT existing -> DECT-Config-Request ignored!\n"));
        /* DECT nicht vorhanden: Daten verwerfen */
        return 4;
    }
    if (Block_DECTControlDECTActive == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: DECT is switched off -> DECT-Config-Request ignored!\n"));
        /* DECT nicht eingeschaltet: Daten verwerfen */
        return 5;
    }
    Node = (struct _DECTTxNode*)MEM_SubAlloc(0, sizeof(struct _DECTTxNode));
    if (Node == NULL)
    {
        return 6;
    }
    Data = (unsigned char*)MEM_SubAlloc(0, Length);
    if (Data == NULL)
    {
        MEM_SubFree(0, Node);
        return 6;
    }
    memcpy(Data, Buffer, Length);
    Node->Data = Data;
    Node->Length = Length;
    QU_Enqueue(Block_DECTConfigTxQueue.Queue, Node);
    Spi2_TxStart();
    return 0;
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (TAMStatus-Endpoint) für DECT holen
\*---------------------------------------------------------------------------*/
void Block_DECTTAMStatusGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTTAMStatusTxQueue.CurrentNode != NULL)
    {
        MEM_SubFree(0, Block_DECTTAMStatusTxQueue.CurrentNode->Data);
        MEM_SubFree(0, Block_DECTTAMStatusTxQueue.CurrentNode);
        Block_DECTTAMStatusTxQueue.CurrentNode = NULL;
    }
    if (QU_IsEmpty(Block_DECTTAMStatusTxQueue.Queue))
    {
        *Length = 0;
        return;
    }
    Block_DECTTAMStatusTxQueue.CurrentNode = QU_Dequeue(Block_DECTTAMStatusTxQueue.Queue);
    assert(Block_DECTTAMStatusTxQueue.CurrentNode != NULL);
    *Length = Block_DECTTAMStatusTxQueue.CurrentNode->Length;
    memcpy(Buffer, Block_DECTTAMStatusTxQueue.CurrentNode->Data, *Length);
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (TAMStatus-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTTAMStatusTx(unsigned char* Buffer, unsigned int Length)
{
    struct _DECTTxNode* Node;
    unsigned char*      Data;

    if (Block_DECTExists == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: no DECT existing -> DECT-TAMStatus-Request ignored!\n"));
        /* DECT nicht vorhanden: Daten verwerfen */
        return 4;
    }
    if (Block_DECTControlDECTActive == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: DECT is switched off -> DECT-TAMStatus-Request ignored!\n"));
        /* DECT nicht eingeschaltet: Daten verwerfen */
        return 5;
    }
    Node = (struct _DECTTxNode*)MEM_SubAlloc(0, sizeof(struct _DECTTxNode));
    if (Node == NULL)
    {
        return 6;
    }
    Data = (unsigned char*)MEM_SubAlloc(0, Length);
    if (Data == NULL)
    {
        MEM_SubFree(0, Node);
        return 6;
    }
    memcpy(Data, Buffer, Length);
    Node->Data = Data;
    Node->Length = Length;
    QU_Enqueue(Block_DECTTAMStatusTxQueue.Queue, Node);
    /* falls TAM-Status neu ist, merken für einen möglichen DECT-Reset */
    if (Buffer != Block_LastTAMStatusData)
    {
        if (Block_DECTWaitforTAMStatus == TRUE)
        {
            /* Master-Startup-Message rausschicken */
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: DECT startup: phone activated!\n"));
            Block_DECTWaitforTAMStatus = FALSE;
            Block_DECTSendStartupMessage = TRUE;
            Spi2_TxStart();
        }
        /* TAM-Status-Message merken */
        memcpy(Block_LastTAMStatusData, Buffer, Length);
        Block_LastTAMStatusLength = Length;
    }
    Spi2_TxStart();
    return 0;
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (PhoneBook-Endpoint) für DECT holen
\*---------------------------------------------------------------------------*/
void Block_DECTPhoneBookGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTPhoneBookTxQueue.CurrentNode != NULL)
    {
        MEM_SubFree(0, Block_DECTPhoneBookTxQueue.CurrentNode->Data);
        MEM_SubFree(0, Block_DECTPhoneBookTxQueue.CurrentNode);
        Block_DECTPhoneBookTxQueue.CurrentNode = NULL;
    }
    if (QU_IsEmpty(Block_DECTPhoneBookTxQueue.Queue))
    {
        *Length = 0;
        return;
    }
    Block_DECTPhoneBookTxQueue.CurrentNode = QU_Dequeue(Block_DECTPhoneBookTxQueue.Queue);
    assert(Block_DECTPhoneBookTxQueue.CurrentNode != NULL);
    *Length = Block_DECTPhoneBookTxQueue.CurrentNode->Length;
    memcpy(Buffer, Block_DECTPhoneBookTxQueue.CurrentNode->Data, *Length);
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (PhoneBook-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTPhoneBookTx(unsigned char* Buffer, unsigned int Length)
{
    struct _DECTTxNode* Node;
    unsigned char*      Data;

    if (Block_DECTExists == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: no DECT existing -> DECT-PhoneBook-Request ignored!\n"));
        /* DECT nicht vorhanden: Daten verwerfen */
        return 4;
    }
    if (Block_DECTControlDECTActive == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: DECT is switched off -> DECT-PhoneBook-Request ignored!\n"));
        /* DECT nicht eingeschaltet: Daten verwerfen */
        return 5;
    }
    Node = (struct _DECTTxNode*)MEM_SubAlloc(0, sizeof(struct _DECTTxNode));
    if (Node == NULL)
    {
        return 6;
    }
    Data = (unsigned char*)MEM_SubAlloc(0, Length);
    if (Data == NULL)
    {
        MEM_SubFree(0, Node);
        return 6;
    }
    memcpy(Data, Buffer, Length);
    Node->Data = Data;
    Node->Length = Length;
    QU_Enqueue(Block_DECTPhoneBookTxQueue.Queue, Node);
    Spi2_TxStart();
    return 0;
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (UICP-Endpoint) für DECT holen
\*---------------------------------------------------------------------------*/
void Block_DECTUICPGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTUICPTxQueue.CurrentNode != NULL)
    {
        MEM_SubFree(0, Block_DECTUICPTxQueue.CurrentNode->Data);
        MEM_SubFree(0, Block_DECTUICPTxQueue.CurrentNode);
        Block_DECTUICPTxQueue.CurrentNode = NULL;
    }
    if (QU_IsEmpty(Block_DECTUICPTxQueue.Queue))
    {
        *Length = 0;
        return;
    }
    Block_DECTUICPTxQueue.CurrentNode = QU_Dequeue(Block_DECTUICPTxQueue.Queue);
    assert(Block_DECTUICPTxQueue.CurrentNode != NULL);
    *Length = Block_DECTUICPTxQueue.CurrentNode->Length;
    memcpy(Buffer, Block_DECTUICPTxQueue.CurrentNode->Data, *Length);
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (UICP-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int BLK_DECTUICPTx(unsigned char* Buffer, unsigned int Length)
{
    struct _DECTTxNode* Node;
    unsigned char*      Data;

    if (Block_DECTExists == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_WARNING, ("[%x]BLK: no DECT existing -> DECT-UICP-Request ignored!\n"));
        /* DECT nicht vorhanden: Daten verwerfen */
        return FALSE;
    }
    Node = (struct _DECTTxNode*)MEM_SubAlloc(0, sizeof(struct _DECTTxNode));
    if (Node == NULL)
    {
        return FALSE;
    }
    Data = (unsigned char*)MEM_SubAlloc(0, Length);
    if (Data == NULL)
    {
        MEM_SubFree(0, Node);
        return FALSE;
    }
    memcpy(Data, Buffer, Length);
    Node->Data = Data;
    Node->Length = Length;
    QU_Enqueue(Block_DECTUICPTxQueue.Queue, Node);
    Spi2_TxStart();
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (UICP-Endpoint) für DECT abschicken
\*---------------------------------------------------------------------------*/
unsigned int UICP_Tx(unsigned char* Buffer, unsigned int Length)
{
    if (BLK_DECTUICPTx(Buffer, Length) == FALSE)
    {
        return 1;    /* failed */
    }
    return 0;    /* succes */
}

/*---------------------------------------------------------------------------*\
 * Sendedaten (Config-Endpoint) für DECT holen
\*---------------------------------------------------------------------------*/
void Block_DECTConfigGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTConfigTxQueue.CurrentNode != NULL)
    {
        MEM_SubFree(0, Block_DECTConfigTxQueue.CurrentNode->Data);
        MEM_SubFree(0, Block_DECTConfigTxQueue.CurrentNode);
        Block_DECTConfigTxQueue.CurrentNode = NULL;
    }
    if (QU_IsEmpty(Block_DECTConfigTxQueue.Queue))
    {
        *Length = 0;
        return;
    }
    Block_DECTConfigTxQueue.CurrentNode = QU_Dequeue(Block_DECTConfigTxQueue.Queue);
    assert(Block_DECTConfigTxQueue.CurrentNode != NULL);
    *Length = Block_DECTConfigTxQueue.CurrentNode->Length;
    memcpy(Buffer, Block_DECTConfigTxQueue.CurrentNode->Data, *Length);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Startup-Message senden:
 *   falls TAM-Status bekannt, sofort senden Startup-Message senden, und TAM-Status hinterherschicken
 *   sonst warten, bis TAM-Status kommt, und dann senden
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_DECTStartupTx(void)
{
    if (Block_LastTAMStatusLength > 0)
    {
        Block_DECTSendStartupMessage = TRUE;
        Spi2_TxStart();
        BLK_DECTTAMStatusTx(Block_LastTAMStatusData, Block_LastTAMStatusLength);
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: DECT: retransmit TAM status\n"));
        return;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: DECT startup: waiting for phone activation\n"));
    Block_DECTWaitforTAMStatus = TRUE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * ggfs. Sendedaten für Startup-Message liefern
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_DECTStartupGetTx(unsigned char* Buffer, unsigned int* Length)
{
    if (Block_DECTSendStartupMessage == FALSE)
    {
        *Length = 0;
        return;
    }
    Block_DECTSendStartupMessage = FALSE;    /* hat sich hiermit erledigt */
    Buffer[0] = 0;    /* firmware version (nullterminierter String, z.Zt. leer) */
    Buffer[1] = 0;    /* urlader version (nullterminierter String, z.Zt. leer) */
    switch (capi_oslib_dect_hw)  /* F!Box Hardware-Version */
    {
        case 1:
            Buffer[2] = 0;    /* Sinus W500V */
            break;
        case 2:
            Buffer[2] = 1;    /* Speedport W900V */
            break;
       case 3:
            Buffer[2] = 2;    /* FRITZ!Fon 7150 */
            break;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                         ("BLK: DECT: sending startup message: 'capi_oslib_dect_hw' value illegal! (using Sinus W500V as default)\n"));
            Buffer[2] = 0;    /* UNKNOWN !!! (als default: Sinus W500V setzen) */
            break;
    }
    *Length = 3;
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: DECT: sending startup message: firmware_version='%s' urlader_version='%s'\n",
                 &Buffer[0], &Buffer[1]));
}
#endif   /* defined(DECT) */

/*-------------------------------------------------------------------------------------------------------------------*\
 * Datenpfade (Rx,Tx) neu initialisieren
 * EINGABE - Abort == FALSE  Flush mit Reset der Hdlc-Statemachine (wird nUr mit Open und Close gemacht)
 *                 == TRUE   muss bei FPGA-Loesung ignoriert werden !
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: flush (abort=%d)", BChan, Abort));

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }    
    if ((Abort == FALSE) && (pchan_inst->Proto == BLK_PROTO_HDLC)) {
        /* Bei HDLC: aktueller Rx-Block wird ungültig, also hdlc-Machine reseten */
        int flag =  BChan_is_DChan(BChan) ? HDLC_INTERFRAME_ONES : 0;
        hdlc_reset(pchan_inst->HDLCCodec, flag, 8);
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendedaten für den HDLC-Codec besorgen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrame(unsigned int BChan, unsigned char** Buffer) {

    return (unsigned int)Block_Tx(BChan, (char**)Buffer, Block_BuffSize);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Idle-Sendedaten für den HDLC-Codec generieren
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_TxHDLCFrameIdle(unsigned int BChan, unsigned char** Buffer)
{
    unsigned int Len;
    static unsigned char IdleData[] = { 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
                                        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
                                      };
    Len = (BChan == BCHAN_D || BChan == BCHAN_DNT) ? DKANAL_TRANSFER_SIZE : PCM_TRANSFER_SIZE;
    *Buffer = IdleData;
    return Len;
}
