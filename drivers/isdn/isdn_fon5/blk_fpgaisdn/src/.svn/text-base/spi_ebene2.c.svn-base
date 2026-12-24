/*-------------------------------------------------------------------------*\
 * $Id:$
\*-------------------------------------------------------------------------*/
#include <assert.h>
#include <memory.h>
#include <linux/kernel.h>
#include "basetype.h"
#include "lower.h"
#include "debug.h"
#include "spi_ebene2.h"
#include "blk_priv.h"

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif

#if defined(DECT)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CDebugSpi2
#if defined(CDebugSpi2)
//#define DBG(...)     prom_printf(__VA_ARGS__)
#define DBG(p)     D_PRINTF_BLK(DEBUG_SUBID_BLK_SPILAYER2, DEBUG_LEVEL_ERROR, p)
#else /* defined(CDebugSpi2) */
#define DBG(p)
#endif /* defined(CDebugSpi2) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void BLK_NTTx(unsigned char* Buffer, unsigned int* Length);
extern void BLK_NTRx(unsigned char* Buffer, unsigned int Length);
extern void BLK_SPILinkTxStart(void);
extern unsigned int BLK_DECTUpdate(unsigned char* Buffer, unsigned int Length);
void E1_ManuIndication(unsigned int Type, unsigned int Param, unsigned char* Data, unsigned int Len);
extern void Block_DECTUICPRx(unsigned char* Buffer, unsigned int Length);

/*-------------------------------------------------------------------------*\
 * 20Ms
\*-------------------------------------------------------------------------*/
#define CSpi2_Timeout              (700lu)
#define CSpi2_MAX_TX_RETRANSMIT    3
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define MSpi2_RingAdd(Value, Minimum, Maximum) ((Value) >= Maximum) ?  (Minimum) : ((Value) + 1)
#define MSpi2_ReadWord(Adresse) (((((unsigned char *) Adresse)[1]) << 8) | (((unsigned char *) Adresse)[0]))
#define MSpi2_SetWord(Adresse, Value) \
{ \
    ((unsigned char*) Adresse)[1] = (((Value) >> 8) & 0xff); \
    ((unsigned char*) Adresse)[0] = ((Value) & 0xff); \
}
/*-------------------------------------------------------------------------*\
 * endpoints
\*-------------------------------------------------------------------------*/
#define CSpi2_Endpoint_ISDN           0x00
#define CSpi2_Endpoint_Configuration  0x01
#define CSpi2_Endpoint_Test           0x02
#define CSpi2_Endpoint_Startup        0x03
#define CSpi2_Endpoint_FirmwareUpdate 0x04
#define CSpi2_Endpoint_TAMStatus      0x05
#define CSpi2_Endpoint_Phonebook      0x06
#define CSpi2_Endpoint_UICP           0x07
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CSpi2_MaxTxBuffer       4
typedef enum
{
    CSpi2_NoTimer,
    CSpi2_SetTimer
} TSpi2_TxBlockListeSendTimer;
typedef struct
{
    unsigned char*              Buffer;
    unsigned int                Length;
    TSpi2_TxBlockListeSendTimer SetTimer;
} TSpi2_TxBlockListe;
typedef struct
{
    unsigned int                Blocksize;
    unsigned int                TxBlockNumber;
    unsigned char*              TxBuffer;
    BOOL                        TxOutstanding;
    unsigned                    TxLowerCounter;
    unsigned                    TxNextFree;
    unsigned                    TxNextSend;
    TSpi2_TxBlockListe          TxBlockListe[CSpi2_MaxTxBuffer];
    unsigned int                TxRetransmitCount;
    unsigned int                RxBlockNumber;
    unsigned int                RxErrorCount;
    BOOL                        TimerActiv;
    unsigned long               TimerExpire;
    unsigned long               TimerLastCheck;
    unsigned int                TimerEvent;
    BOOL                        TimerOverflow;
} TSpi2_Machine;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static TSpi2_Machine            Spi2_Machine;
unsigned int                    Spi2_ECODECTFW_detected;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_Init
(   unsigned int                Blocksize
)
{
    memset(&Spi2_Machine, 0, sizeof(Spi2_Machine));
    Spi2_Machine.TxBlockNumber = 0x00;
    Spi2_Machine.RxBlockNumber = 0x80;
    Spi2_Machine.Blocksize = Blocksize;
    /* Size + SOH, BlockNumber, DataEndpoint, 2Byte Length, ETX + LRC */
    Spi2_Machine.TxBuffer = CA_MALLOC(Blocksize + (sizeof(char) * 8));
    assert(Spi2_Machine.TxBuffer != NULL);
    Spi2_ECODECTFW_detected = FALSE;
#if defined(CDebugSpi2)
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_SPILAYER2] = DEBUG_LEVEL_TRACE;
#endif
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_Deinit(void)
{
    if (Spi2_Machine.TxBuffer != NULL)
    {
        CA_FREE(Spi2_Machine.TxBuffer);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_Restart(void)
{
    Spi2_Deinit();
    Spi2_Init(Spi2_Machine.Blocksize);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void Spi2_AddTxBlock
(   unsigned char*              Buffer,
    unsigned int                Length,
    TSpi2_TxBlockListeSendTimer SetTimer
)
{
    if (Spi2_Machine.TxLowerCounter >= CSpi2_MaxTxBuffer)
    {
        DBG(("Spi2_AddTxBlock: Kein Platz mehr zum senden\n"));
        return;
    }
    Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextFree].Buffer = Buffer;
    Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextFree].Length = Length;
    Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextFree].SetTimer = SetTimer;
    Spi2_Machine.TxLowerCounter++;
    Spi2_Machine.TxNextFree = MSpi2_RingAdd(Spi2_Machine.TxNextFree, 0, CSpi2_MaxTxBuffer - 1);
    BLK_SPILinkTxStart();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_TxTimeoutCallback
(   unsigned int                BlockNumber
)
{
    if ((BlockNumber != Spi2_Machine.TxBlockNumber) || (! Spi2_Machine.TxOutstanding))
    {
        DBG
        (( "Spi2_TxTimeoutCallback: BlockNumber=%x==%x? Outstanding=%x\n", BlockNumber,
          Spi2_Machine.TxBlockNumber, Spi2_Machine.TxOutstanding
        ));
        return;
    }
    DBG
    (( "Spi2_TxTimeoutCallback: BlockNumber=%x Tx %d Bytes\n", Spi2_Machine.TxBlockNumber,
      MSpi2_ReadWord(&Spi2_Machine.TxBuffer[3]) + 7
    ));
    if (++Spi2_Machine.TxRetransmitCount > CSpi2_MAX_TX_RETRANSMIT)
    {
        DBG(("Spi2_TxTimeoutCallback: too many retransmissions -> reset DECT hardware!\n"));
        /*--- DBG(("=====================================================================\n")); ---*/
        /*--- DBG(("======================= PANIC =======================================\n")); ---*/
        /*--- DBG(("=====================================================================\n")); ---*/
        panic("no response from DECT\n");
    }
    Spi2_AddTxBlock(Spi2_Machine.TxBuffer, MSpi2_ReadWord(&Spi2_Machine.TxBuffer[3]) + 7, CSpi2_SetTimer);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_Poll(void)
{
    unsigned long CurrentTime = CA_MSEC();

    if (! Spi2_Machine.TimerActiv)
    {
        return;
    }
    if (Spi2_Machine.TimerOverflow && (CurrentTime < Spi2_Machine.TimerLastCheck))
    {
        Spi2_Machine.TimerOverflow = 0;
    }
    if (Spi2_Machine.TimerOverflow)
    {
        return;
    }
    if (CurrentTime >= Spi2_Machine.TimerExpire)
    {
        Spi2_Machine.TimerActiv = FALSE;
        DBG(("Spi2_Poll: Timer @ %ulms BlockNummer=%x\n", Spi2_Machine.TimerExpire, Spi2_Machine.TimerEvent));
        Spi2_TxTimeoutCallback(Spi2_Machine.TimerEvent);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_SPILinkTx
(   unsigned char**             Buffer,
    unsigned int*               Length
)
{
    unsigned long               CurrentTime;

    if (Spi2_Machine.TxLowerCounter == 0)
    {
        *Buffer = NULL;
        *Length = 0;
        return;
    }
    Spi2_Machine.TxLowerCounter--;
    *Buffer = Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextSend].Buffer;
    *Length = Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextSend].Length;
    DBG
    (( "Spi2_SPILinkTx: BufferAdr=%x Len=%x\n",
       Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextSend].Buffer,
       Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextSend].Length
     ));
    if (Spi2_Machine.TxBlockListe[Spi2_Machine.TxNextSend].SetTimer == CSpi2_SetTimer)
    {
        Spi2_Machine.TimerActiv = TRUE;
        Spi2_Machine.TimerEvent = Spi2_Machine.TxBlockNumber;
        CurrentTime = CA_MSEC();
        /* Overflow ? */
        Spi2_Machine.TimerExpire = CurrentTime + CSpi2_Timeout;
        Spi2_Machine.TimerLastCheck = CurrentTime;
        Spi2_Machine.TimerOverflow = Spi2_Machine.TimerExpire < CurrentTime;
        DBG
        (( "Spi2_SPILinkTx: Set TimerExpire @ %lums. Overflow=%x BlockNummer=%x\n", Spi2_Machine.TimerExpire,
           Spi2_Machine.TimerOverflow, Spi2_Machine.TimerEvent
         ));
    }
    Spi2_Machine.TxNextSend = MSpi2_RingAdd(Spi2_Machine.TxNextSend, 0, CSpi2_MaxTxBuffer - 1);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static unsigned char Spi2_GetLrc
(   unsigned char               *Buffer,
    unsigned int                Length
)
{
    unsigned char               Lrc;
    unsigned int                Index;

    Lrc = Buffer[0];
    for (Index = 1; Index < Length; Index++)
    {
        Lrc = Lrc ^ Buffer[Index];
    }
    return Lrc;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void Spi2_TxStart(void)
{
    unsigned int                Length;
    unsigned char               Endpoint;

    if (Spi2_Machine.TxOutstanding)
    {
        return;
    }
    /* Überlese SOH, BlockNr, DataEndpoint, 2-Byte-Len */
    Endpoint = CSpi2_Endpoint_Startup;
    Block_DECTStartupGetTx(&Spi2_Machine.TxBuffer[5], &Length);
    assert(Length <= Spi2_Machine.Blocksize);
    if (Length == 0)
    {
        Endpoint = CSpi2_Endpoint_ISDN;
        BLK_NTTx(&Spi2_Machine.TxBuffer[5], &Length);
        assert(Length <= Spi2_Machine.Blocksize);
        if (Length == 0)
        {
            Endpoint = CSpi2_Endpoint_Configuration;
            Block_DECTConfigGetTx(&Spi2_Machine.TxBuffer[5], &Length);
            assert(Length <= Spi2_Machine.Blocksize);
            if (Length == 0)
            {
                Endpoint = CSpi2_Endpoint_FirmwareUpdate;
                Block_DECTUpdateGetTx(&Spi2_Machine.TxBuffer[5], &Length);
                assert(Length <= Spi2_Machine.Blocksize);
                if (Length == 0)
                {
                    Endpoint = CSpi2_Endpoint_TAMStatus;
                    Block_DECTTAMStatusGetTx(&Spi2_Machine.TxBuffer[5], &Length);
                    assert(Length <= Spi2_Machine.Blocksize);
                    if (Length == 0)
                    {
                        Endpoint = CSpi2_Endpoint_Phonebook;
                        Block_DECTPhoneBookGetTx(&Spi2_Machine.TxBuffer[5], &Length);
                        assert(Length <= Spi2_Machine.Blocksize);
                        if (Length == 0)
                        {
                            Endpoint = CSpi2_Endpoint_UICP;
                            Block_DECTUICPGetTx(&Spi2_Machine.TxBuffer[5], &Length);
                            assert(Length <= Spi2_Machine.Blocksize);
                            if (Length == 0)
                            {
                                getchan_inst(BCHAN_DNT)->TxBusy = FALSE;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    Spi2_Machine.TxOutstanding = TRUE;
    Spi2_Machine.TxRetransmitCount = 0;
    Spi2_Machine.TxBuffer[0] = 0x01;
    Spi2_Machine.TxBuffer[1] = Spi2_Machine.TxBlockNumber;
    Spi2_Machine.TxBuffer[2] = Endpoint;
    MSpi2_SetWord(&Spi2_Machine.TxBuffer[3], Length);
    Spi2_Machine.TxBuffer[5 + Length] = 0x04;
    Spi2_Machine.TxBuffer[6 + Length] = Spi2_GetLrc(Spi2_Machine.TxBuffer, 6 + Length);
    DBG
    (( "Spi2_TxStart: BlockNumber=%x Tx %d Bytes\n", Spi2_Machine.TxBlockNumber,
       MSpi2_ReadWord(&Spi2_Machine.TxBuffer[3]) + 7
    ));
    Spi2_AddTxBlock(Spi2_Machine.TxBuffer, MSpi2_ReadWord(&Spi2_Machine.TxBuffer[3]) + 7, CSpi2_SetTimer);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void Spi2_ErrorFound(void)
{
    Spi2_Machine.RxErrorCount++;
    DBG(("Spi2_ErrorFound: Count=%x\n", Spi2_Machine.RxErrorCount));
    if (Spi2_Machine.RxErrorCount >= 3)
    {
        DBG(("Spi2_ErrorFound: Reset einleiten\n"));
        info(0);
        /* ToDo: Reset einleiten!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! */
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CSpi2_NakReasonLrc          1
#define CSpi2_NakReasonDataEndpoint 2
#define CSpi2_NakReasonDataEtx      3
static void Spi2_SendNak
(   unsigned int                BlockNumber,
    unsigned int                Reason
)
{
    static unsigned char        TxNakBuffer[2][4];
    static unsigned char        Next = 0;

    DBG(("Spi2_SendNak: BlockNumber=%x Reason=%x\n", BlockNumber, Reason));
    TxNakBuffer[Next][0] = 0x15;
    TxNakBuffer[Next][1] = BlockNumber;
    TxNakBuffer[Next][2] = Reason;
    TxNakBuffer[Next][3] = Spi2_GetLrc(&TxNakBuffer[Next][0], 3);
    Spi2_AddTxBlock(&TxNakBuffer[Next][0], sizeof(TxNakBuffer[Next]), CSpi2_NoTimer);
    Next = (Next + 1) & 0x01;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void Spi2_SendAck
(   unsigned int                BlockNumber,
    unsigned int                Endpoint
)
{
    static unsigned char        TxAckBuffer[2][4];
    static unsigned char        Next = 0;

    DBG(("Spi2_SendAck: BlockNumber=%x Endpoint=%x\n", BlockNumber, Endpoint));
    TxAckBuffer[Next][0] = 0x06;
    TxAckBuffer[Next][1] = BlockNumber;
    TxAckBuffer[Next][2] = Endpoint;
    TxAckBuffer[Next][3] = Spi2_GetLrc(&TxAckBuffer[Next][0], 3);
    Spi2_AddTxBlock(&TxAckBuffer[Next][0], sizeof(TxAckBuffer[Next]), CSpi2_NoTimer);
    Next = (Next + 1) & 0x01;
}
/*-------------------------------------------------------------------------*\
 * Length = 0 ---> Errorframe
\*-------------------------------------------------------------------------*/
void Spi2_SPILinkRx
(   unsigned char*              Buffer,
    unsigned int                Length
)
{
    unsigned int                DataLength;

    if (Length < 1)
    {
        DBG(("Spi2_SPILinkRx: Blocklänge(%x) < 1\n", Length));
        return;
    }
    switch (Buffer[0])
    {
        case 0x01 : /* Data */
            /* Minimum ist Kopf = 5 Byte sowie ETX+LRC */
            if (Length < 7)
            {
                DBG(("Spi2_SPILinkRx: Length(%x)<7\n", Length));
                /* Invalid Frame */
                Spi2_ErrorFound();
                return;
            }
            /* Korrektur der Länge ohne LRC & Füllbytes */
            DataLength = MSpi2_ReadWord(&Buffer[3]);
            Length = 5 + DataLength + 1;
            /* Lrc-Prüfung */
            if (Spi2_GetLrc(Buffer, Length) != Buffer[Length])
            {
                DBG(("Spi2_SPILinkRx: DATA Lrc-Error: Length=%x DataLength=%x\n", Length, DataLength));
                /* Invalid Frame */
                Spi2_ErrorFound();
                return;
            }
            /* DataEndpoint != 0..2 oder ETX-Byte falsch kodiert ? */
            if (/*(Buffer[2] > 2) ||*/ (Buffer[Length - 1] != 0x04))
            {
                DBG
                (( "Spi2_SPILinkRx: Inval Dataframe BlockNumber=%x DataEndpoint=%x DataLength=%x Etx=%x Length=%x\n",
                   Buffer[1], Buffer[2], DataLength, Buffer[Length - 1], Length
                 ));
                /* Invalid Frame */
                Spi2_SendNak
                ( Spi2_Machine.RxBlockNumber,
                  (Buffer[2] > 2) ? CSpi2_NakReasonDataEndpoint : CSpi2_NakReasonDataEtx
                );
                Spi2_ErrorFound();
                return;
            }
            /* Ist es der nächste Datenblock ? */
            if (Buffer[1] == Spi2_Machine.RxBlockNumber)
            {
                /* Errorkette unterbrochen */
                Spi2_Machine.RxErrorCount = 0;
                DBG
                (( "Spi2_SPILinkRx: Dataframe -> Spi3 BlockNumber=%x DataEndpoint=%x DataLength=%x\n", Buffer[1],
                   Buffer[2], DataLength
                ));
                switch (Buffer[2])    /* endpoint */
                {
                    case CSpi2_Endpoint_ISDN:    /* ISDN data endpoint */
                        BLK_NTRx(&Buffer[5], DataLength);
                        break;
                    case CSpi2_Endpoint_Configuration:    /* configuration services endpoint */
                        E1_ManuIndication(5, 0, &Buffer[5], DataLength);
                        break;
                    case CSpi2_Endpoint_Startup:    /* startup endpoint */
                        if ((Buffer[5] & 0x10) != 0)   /* oberstes Bit gesetzt -> Dann ECO DECT-FW vorhanden */
                        {
                            Spi2_ECODECTFW_detected = TRUE;
                            switch (Buffer[5])
                            {
                                case 0x10:    /* DECT_STARTUP_CMD_POWER_IND */
#ifdef CONFIG_AVM_POWERMETER
                                    /* Datenstruktur: Byte1 = Kommando, Byte2 = ECO-Mode, Byte3 = Charge */
                                    PowerManagmentRessourceInfo(powerdevice_dect, PM_DECT_STATUS(Buffer[6], 100));
                                    PowerManagmentRessourceInfo(powerdevice_charge, (Buffer[7] * 7) / 4);
#endif
                                    break; 
                            }
                            break;
                        }
                        if (Block_DECTControlRx(&Buffer[5], DataLength) == 0)
                        {
                            Spi2_Restart();
                            return;    /* DECT-Modul wurde resettet, kein Acknowledge mehr senden */
                        }
                        break;
                    case CSpi2_Endpoint_FirmwareUpdate:    /* update endpoint */
                        if (BLK_DECTUpdate(&Buffer[5], DataLength) == 0)
                        {
                            Spi2_Restart();
                            return;    /* DECT-Modul wurde resettet, kein Acknowledge mehr senden */
                        }
                        break;
                    case CSpi2_Endpoint_TAMStatus:    /* TAM status services endpoint */
                        E1_ManuIndication(7, 0, &Buffer[5], DataLength);
                        break;
                    case CSpi2_Endpoint_Phonebook:    /* phone book services endpoint */
                        E1_ManuIndication(8, 0, &Buffer[5], DataLength);
                        break;
                    case CSpi2_Endpoint_UICP:    /* user interface control protocol services endpoint */
                        Block_DECTUICPRx(&Buffer[5], DataLength);
                        break;
                    default:
                        info(0);
                        break;
                }
                /* Acknowledge */
                Spi2_SendAck(Buffer[1], Buffer[2]);
                Spi2_Machine.RxBlockNumber = MSpi2_RingAdd(Spi2_Machine.RxBlockNumber, 0x80, 0xff);
                return;
            }
            /* StartUp-Meldung wegen Reset des DECT-Moduls? (hat immer Block-Nr. 0x80) */
            if (Buffer[1] == 0x80 && Buffer[2] == 3)
            {
                DBG(("Spi2_SPILinkRx: DECT-Reset detected\n"));
                /* neue Aufsetzten */
                Spi2_Restart();    /* immer zurücksetzen, falls der Reset z.B. vom DECT-Modul ausging */
                if (Block_DECTControlRx(&Buffer[5], DataLength) == 0)
                {
                    Spi2_Restart();    /* nochmal zurücksetzen, weil z.B. bereits neuer Tx abgesetzt sein könnte */
                    return;            /* DECT-Modul wurde resettet, kein Acknowledge mehr senden */
                }
                /* Acknowledge */
                Spi2_SendAck(Buffer[1], Buffer[2]);
                Spi2_Machine.RxBlockNumber = MSpi2_RingAdd(Spi2_Machine.RxBlockNumber, 0x80, 0xff);
                return;
            }
            /* Retransmission? -> Alte BlockNummer+1 entspricht nächster erwarteter Blocknummer! */
            if (MSpi2_RingAdd(Buffer[1], 0x80, 0xff) == (int)Spi2_Machine.RxBlockNumber)
            {
                DBG
                (( "Spi2_SPILinkRx: RetransDataframe dropped BlockNumber=%x DataEndpoint=%x DataLength=%x\n",
                   Buffer[1], Buffer[2], DataLength
                ));
                /* Erneuter Ack */
                Spi2_SendAck(Buffer[1], Buffer[2]);
                return;
            }
            DBG
            (( "Spi2_SPILinkRx: Dataframe fehlerhaft BlockNumber=%x DataEndpoint=%x DataLength=%x\n",
               Buffer[1], Buffer[2], DataLength
            ));
            /* Fehler */
            break;
        case 0x06 : /* Acknowledge */
            /* Mindestens 4 Byte (ohne Füllbyte) */
            if (Length < 4)
            {
                DBG(("Spi2_SPILinkRx: ACK Length(%x)<4\n", Length));
                /* Invalid Frame */
                Spi2_ErrorFound();
                return;
            }
            if (Spi2_GetLrc(Buffer, 3) != Buffer[3])
            {
                DBG(("Spi2_SPILinkRx: ACK Lrc-Error\n"));
                /* Invalid Frame */
                Spi2_ErrorFound();
                return;
            }
            if (Buffer[2] != 0x00)
            {
                DBG(("Spi2_SPILinkRx: ACK BlockNumber=%x Buf[2]!=0\n", Buffer[1]));
                Spi2_ErrorFound();
                return;
            }
            if (Buffer[1] == Spi2_Machine.TxBlockNumber)
            {
                DBG(("Spi2_SPILinkRx: ACK BlockNumber=%x\n", Buffer[1]));
                Spi2_Machine.TxBlockNumber = MSpi2_RingAdd(Spi2_Machine.TxBlockNumber, 0x00, 0x7f);
                assert(Spi2_Machine.TxOutstanding);
                Spi2_Machine.TxOutstanding = FALSE;
                Spi2_Machine.TimerActiv = FALSE;
                Spi2_TxStart();
                return;
            }
            DBG(("Spi2_SPILinkRx: ACK fehlerhaft. BlockNumber=%x\n", Buffer[1]));
            /* Fehler */
            break;
        case 0x15 : /* Not Acknowledge */
            /* Mindestens 4 Byte (ohne Füllbyte) */
            if (Length < 4)
            {
                DBG(("Spi2_SPILinkRx: NAK InvalLen(%x)\n", Length));
                Spi2_ErrorFound();
                return;
            }
            if (Spi2_GetLrc(Buffer, 3) != Buffer[3])
            {
                DBG(("Spi2_SPILinkRx: NAK Lrc-Error\n"));
                /* Invalid Frame */
                Spi2_ErrorFound();
                return;
            }
            if (Spi2_Machine.TxOutstanding)
            {
                if (Buffer[1] == Spi2_Machine.TxBlockNumber)
                {
                    DBG(("Spi2_SPILinkRx: NAK BlockNumber=%x Reason=%x\n", Buffer[1], Buffer[2]));
                    /* Retransmission des Dataframes */
                    Spi2_Machine.TimerActiv = FALSE;
                    Spi2_AddTxBlock
                    (Spi2_Machine.TxBuffer, MSpi2_ReadWord(&Spi2_Machine.TxBuffer[3]) + 7, CSpi2_SetTimer);
                    return;
                }
            }
            DBG
            (( "Spi2_SPILinkRx: NAK fehlerhaft. BlockNumber=%x Reason=%x TxOutstanding=%x WaitTxBlockNumber=%x\n",
               Buffer[1], Buffer[2], Spi2_Machine.TxOutstanding, Spi2_Machine.TxBlockNumber
            ));
            /* Fehler */
            break;
    }
    Spi2_ErrorFound();
}
#endif   /* defined(DECT) */

