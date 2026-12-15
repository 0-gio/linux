/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * Kommunikation mit dem DECT-Modul
 *
\*-------------------------------------------------------------------------------------------------------------------*/

#if defined(NT_MODE)

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "critical.h"
#include "lower.h"
#include "debug.h"
#include "blk_isac.h"
#include "spi_ebene2.h"

#include "mips_ssi.h"
#include "blk_ssi.h"

#define SPIPROTO_MAX_BLOCK_LEN 40
#define SPIPROTO_HS_SEND_CMD   0x00    /* handshake send command         */
#define SPIPROTO_HS_RECV_REQ   0xAA    /* handshake receive request      */
#define SPIPROTO_HS_RECV_REJ   0x5F    /* handshake receive reject       */
#define SPIPROTO_HS_RECV_CFM   0x0F    /* handshake receive confirmation */
#define SPIPROTO_HS_ID1        0x80    /* handshake identifier (byte 1)  */
#define SPIPROTO_HS_ID2        0x01    /* handshake identifier (byte 2)  */

unsigned int   Block_DECTStartedUp;

unsigned char  Block_SPIRxBuffer[100/*ToDo!!!!*/ * SPIPROTO_MAX_BLOCK_LEN];
unsigned int   Block_SPIRxLength;
unsigned char  Block_SPIRxOutstanding;

unsigned int   Block_SPITxBusy;
unsigned char* Block_SPITxBuffer;
unsigned int   Block_SPITxLength;
unsigned char  Block_SPITxOutstanding;
unsigned int   Block_SPITxReadPos;

#if !defined(NO_BLK_DEBUG)
unsigned char  DebugBuffer[SPIPROTO_MAX_BLOCK_LEN * 3 + 1];
#endif

#if defined(SPI_LOOPBACK)
/* provisorische Loop-Queue */
#include "mem_sub.h"
#include "li.h"
#include "_nqueue.h"
void* LoopQueue;
struct _LoopNode* LoopCurrentNode;
void LoopQueueRemoveNode(struct _LoopNode* Node)
{
    assert(Node != NULL);
    MEM_SubFree(0, Node);        
}
void LoopQueueClear(void)
{
    while (!QU_IsEmpty(LoopQueue))
    {
        LoopQueueRemoveNode(QU_Dequeue(LoopQueue));
    }
    LoopCurrentNode = NULL;
}
void LoopQueueInit(void)
{
    QU_Init(LoopQueue);
    LoopQueueClear();
}
int LoopPutTxData(unsigned char* Buffer, unsigned int Length, unsigned char Outstanding)
{
    struct _LoopNode* Node = (struct _LoopNode*)MEM_SubAlloc(0, sizeof(struct _LoopNode));

    if (Node == NULL)
    {
        return FALSE;
    }

    if (Length > 40)
    {
        Length = 40;
    }
    memcpy(Node->Data, Buffer, Length);
    Node->DataLength = Length;
    Node->Outstanding = Outstanding;
    QU_Enqueue(LoopQueue, Node);
    return TRUE;
}
void LoopGetTxData(unsigned char** Buffer, unsigned int* Length, unsigned char* Outstanding)
{
    if (LoopCurrentNode != NULL)
    {
        LoopQueueRemoveNode(LoopCurrentNode);
        LoopCurrentNode = NULL;
    }
    if (QU_IsEmpty(LoopQueue))
    {
        *Length = 0;
        return;
    }
    LoopCurrentNode = QU_Dequeue(LoopQueue);
    assert(LoopCurrentNode != NULL);
    
    *Buffer = LoopCurrentNode->Data;
    *Length = LoopCurrentNode->DataLength;
    *Outstanding = LoopCurrentNode->Outstanding;
}
#endif /* SPI_LOOPBACK */

/*-------------------------------------------------------------------------------------------------------------------*\
 * Tx-Trigger
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_SPILinkTxStart(void)
{
    Block_SPITxBusy = TRUE;    /* trigger lower SPI-Tx */
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Senden über SPI
 * - aufteilen in SPI-Blöcke
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_SPIGetTx(unsigned char** Buffer, unsigned int* Length, unsigned char* Outstanding)
{
    unsigned int Cnt;

    if (Block_SPITxLength == 0)
    {
        Spi2_SPILinkTx(&Block_SPITxBuffer, &Block_SPITxLength);
        info(Block_SPITxLength <= 256 * SPIPROTO_MAX_BLOCK_LEN);    /* Das Protokoll kennt nur max. 256 Blöcke. */
        if (Block_SPITxLength == 0)
        {
            /* nichts da zum Senden */
            *Length = 0;
            *Outstanding = 0;
            return;
        }
        Block_SPITxReadPos = 0;
        Block_SPITxOutstanding = 1;    /* ein Block muss mindestens verschickt werden */
        /* Anzahl der zusätzlichen Blöcke berechnen */
        for (Cnt = Block_SPITxLength; Cnt > SPIPROTO_MAX_BLOCK_LEN; Cnt -= SPIPROTO_MAX_BLOCK_LEN)
        {
            Block_SPITxOutstanding++;
        }
    }
    *Outstanding = --Block_SPITxOutstanding;
    *Length = (Block_SPITxLength > SPIPROTO_MAX_BLOCK_LEN) ? SPIPROTO_MAX_BLOCK_LEN : Block_SPITxLength;
    *Buffer = &Block_SPITxBuffer[Block_SPITxReadPos];
    Block_SPITxReadPos += *Length;
    Block_SPITxLength -= *Length;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Senden eines Blocks über SPI
\*-------------------------------------------------------------------------------------------------------------------*/
/*--- unsigned int FirstBlock; ---*/
void Block_SPISend(void)
{
/*--- static unsigned char DummyData[40]; ---*/
    unsigned char* Buffer;
    unsigned int   Length;
    unsigned int   AlignLength;
    unsigned char  Outstanding;
#if !defined(NO_BLK_DEBUG)
    unsigned int   Cnt;
    unsigned char* Dest;
#endif

#if defined(SPI_LOOPBACK)
    LoopGetTxData(&Buffer, &Length, &Outstanding);
#else   
    Block_SPIGetTx(&Buffer, &Length, &Outstanding);
#endif
    assert(Length <= SPIPROTO_MAX_BLOCK_LEN);
    if (Length == 0)
    {
/*--- if (FirstBlock == TRUE) ---*/
/*--- { ---*/
/*--- printk("--- first tx block !!!\n"); ---*/
/*--- for (Length = 0; Length < 40; Length++) DummyData[Length] = Length; ---*/
/*--- Buffer = DummyData; ---*/
/*--- Length = 40; ---*/
/*--- Outstanding = 0; ---*/
/*--- FirstBlock = FALSE; ---*/
/*--- } ---*/
        /*--- Block_SPITxBusy = FALSE; ---*/
        return;    /* nichts zu senden */
    }
    AlignLength = (4 - (Length & 3)) & 3;

#if !defined(NO_BLK_DEBUG)
    memset(DebugBuffer, 0, SPIPROTO_MAX_BLOCK_LEN * 3 + 1);
    for (Cnt = 0, Dest = DebugBuffer; Cnt < Length; Cnt++, Dest += 3)
    { 
        sprintf(Dest, " %02x", Buffer[Cnt]);
    }
#endif
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_TRACE, 
                 ("BLK: SPI tx: outst:%d len:%d %s", Outstanding, Length, DebugBuffer));
    SelectSSI(CS_SLI2);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_SEND_CMD);           /* Send_Cmd-Header */
    WriteSSIByte(CS_SLI2, Outstanding);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_ID1);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_ID2);
    while (Length--)
    {
        WriteSSIByte(CS_SLI2, *Buffer++);
    }
    while (AlignLength--)
    {
        WriteSSIByte(CS_SLI2, 0xFF);
    }
    DeselectSSI(CS_SLI2);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Empfang anfordern über SPI
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_SPIReceive(void)
{
    static unsigned char RxData[4 + SPIPROTO_MAX_BLOCK_LEN];
    unsigned char        Cnt;
    unsigned int         ProtoError = FALSE;
#if !defined(NO_BLK_DEBUG)
    unsigned char*       Dest;
#endif

    SelectSSI(CS_SLI2);
    /* Leseanfrage rausschicken */
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_RECV_REQ);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_RECV_REQ);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_ID1);
    WriteSSIByte(CS_SLI2, SPIPROTO_HS_ID2);
    /* Antwort einlesen */
    Detect0ReadSSIByte(RxData);
    DeselectSSI(CS_SLI2);
    /* Antwort auswerten */
    if (RxData[0] == SPIPROTO_HS_RECV_CFM)
    {
#if !defined(NO_BLK_DEBUG)
        memset(DebugBuffer, 0, SPIPROTO_MAX_BLOCK_LEN * 3 + 1);
        for (Cnt = 4, Dest = DebugBuffer; Cnt < 44; Cnt++, Dest += 3)
        { 
            sprintf(Dest, " %02x", RxData[Cnt]);
        }
#endif
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_TRACE, ("BLK: SPI rx: outst:%d %s", RxData[1], DebugBuffer));
#if defined(SPI_LOOPBACK)
        LoopPutTxData(&RxData[4], 40, RxData[1]);
        return TRUE;
#else
        /* Outstanding auswerten */
        if (Block_SPIRxLength == 0)
        {
            Block_SPIRxOutstanding = RxData[1];
        }
        else
        {
            if (--Block_SPIRxOutstanding != RxData[1])
            {
                ProtoError = TRUE;
            }
        }
        /* einen ganzen Block einlesen */
        for (Cnt = 0; Cnt < SPIPROTO_MAX_BLOCK_LEN; Cnt++)
        {
            Block_SPIRxBuffer[Block_SPIRxLength++] = RxData[4 + Cnt];
        }
        /* Meldung an obere Ebenen bei fertigem Block oder Fehler */
        if (Block_SPIRxOutstanding == 0 || ProtoError == TRUE)
        {
            Spi2_SPILinkRx(Block_SPIRxBuffer,
                           (ProtoError == TRUE) ? 0 : Block_SPIRxLength);    /* bei Fehler 0-Länge übergeben */
            Block_SPIRxLength = 0;
        }
        return TRUE;
#endif /* SPI_LOOPBACK */
    }
    if (RxData[0] == SPIPROTO_HS_RECV_REJ && Block_SPIRxLength > 0)
    {
        /* angefangenes Packet ist fehlerhaft, abbrechen */
        Spi2_SPILinkRx(Block_SPIRxBuffer, 0);
        Block_SPIRxLength = 0;
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING,
                     ("BLK: SPI receive warning: receive-reject, but %d outstanding blocks\n", Block_SPIRxOutstanding));
    }
    return FALSE;
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * Rx/Tx-Zyklus für einen Block durchführen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned PollInterval;
unsigned int StartedUp;
void BLK_SPILink(void)
{
if (++PollInterval < 2)
{
    return;
}
PollInterval = 0;

    if ((Block_SPIReceive() == FALSE) && Block_DECTStartedUp /*&& Block_SPITxBusy == TRUE*/)
    {
        Block_SPISend();
    }
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * DECT-Chip scharf schalten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_DECTStart(void)
{
#if defined(SPI_LOOPBACK)
    LoopQueueInit();
#endif
/*--- FirstBlock = TRUE; ---*/
    Block_DECTStartedUp = FALSE;
    Block_SPIRxLength = 0;
    Block_SPITxBusy = FALSE;
    Block_SPITxLength = 0;
    Block_SPITxOutstanding = 0;
    Block_SPITxReadPos = 0;
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: start DECT \n"));
    Block_WriteISACSX(ISACSX_ATX, 0x01);    /* AUX0 = 1: DECT-Reset aus */
}

#endif /* defined(NT_MODE) */

/*-------------------------------------------------------------------------------------------------------------------*\
 * Rx vom StartUp-Endpoint verarbeiten
 *   RETURN: 0: kein Acknowledge senden
 *           1: Acknowledge senden
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_DECTControlRx(unsigned char* Buffer, unsigned int Length)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, 
                 ("BLK: SPI data endpoint 3: START_UP (startup_mode=%d)\n", Buffer[0]));
    switch (Buffer[0])    /* Welcher Startup-Mode? */
    {
        case 0:    /* normal mode */
            /* DECT ist bereit: normalen Betrieb freigeben */
            Block_DECTStartedUp = TRUE;
            return 1;
        case 1:    /* wait mode */
            /* SDS einschalten, DECT resetten und nächste Startup-Meldung abwarten */
            ISACSX_SetDataStrobe();
            return 0;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING, ("BLK: unknown startup mode!\n"));
            return 1;
    }
}

