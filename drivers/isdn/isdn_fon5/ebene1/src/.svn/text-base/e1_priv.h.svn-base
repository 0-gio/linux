/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_priv.h 1.1 2004/01/26 12:22:52Z mpommerenke Exp $
 *
 *  $Log: e1_priv.h $
 *  Revision 1.1  2004/01/26 12:22:52Z  mpommerenke
 *  Initial revision
 *  Revision 1.23  2003/06/16 11:06:11Z  NPansch
 *  - NP: Bugfix: PH_MANU_IND künftig für alle Karten verfügbar
 *  Revision 1.22  2003/05/27 09:17:18Z  NPansch
 *  - NP: E1_ManuIndication() umgebaut zur Weitergabe vollständiger CAPI-Messages
 *  Revision 1.21  2003/02/13 15:05:59Z  NPansch
 *  - NP: neues Fax-Modell: Daten hoch-/runterreichen innerhalb der Fax-Lib
 *  Revision 1.20  2003/01/17 10:08:59Z  NPansch
 *  - NP: ATM: Tx-Encode-Buffer vom Stack in den Heap verlagert
 *  Revision 1.19  2003/01/16 15:49:37Z  NPansch
 *  - NP: ManuIndication-Verarbeitung verallgemeinert
 *  Revision 1.18  2002/10/15 14:19:17Z  NPansch
 *  - NP: ATM für USB-Controller integriert (F!C DSL USB)
 *  Revision 1.17  2001/06/01 11:39:44Z  NPansch
 *  - NP/MB/RS: Ergänzung für M3
 *  Revision 1.16  2001/05/31 13:55:10Z  NPansch
 *  - NP: ATM: "WAZ control channel" eingeführt;
 *        ADSL/ATM auf den zweiten Controller verschoben
 *  Revision 1.15  2001/05/11 09:24:42Z  NPansch
 *  - NP: ATM: Meldung von Ebene1-Close-Fehlerwerten an Ebene 2
 *  Revision 1.14  2001/04/05 14:45:43Z  NPansch
 *  - NP: Umbau der ATM/ADSL-Manufacturer-Funktionen
 *  Revision 1.13  2001/03/14 15:17:46Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.12  2000/04/04 07:41:34Z  NPansch
 *  - NP: Dekodierungspuffer für Analog statisch (wg. Call-Stack auf B1)
 *  Revision 1.11  2000/02/08 09:29:05Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert;
 *        Verhalten ISO 3309 Rx bei fehlenden B2-Handles korrigiert
 *  Revision 1.10  1999/11/30 13:26:54Z  NPansch
 *  - NP: Analog-Rx-Blockgröße merken für Öffnen ohne Protokollinfo
 *  Revision 1.9  1999/10/28 12:19:39Z  NPansch
 *  - NP: kein E1_CloseReady() im Interrupt-Kontext
 *  Revision 1.8  1999/10/21 13:34:48Z  NPansch
 *  - NP: B-Kanal Rx-Überlauf-Behandlung eingefügt (Fax)
 *  Revision 1.7  1999/09/16 15:54:39Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.6  1999/09/10 11:28:34Z  NPansch
 *  - NP: Anpassung für Analog-Schnittstellenänderung
 *  Revision 1.5  1999/08/06 13:38:14Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.3  1999/04/22 14:10:35  NPansch
 *  - NP: "Füße hoch/runter" in Block-Ebene verlagert
 *  Revision 1.2  1999/03/18 13:22:37  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.1  1999/01/22 12:08:35  NPANSCH
 *  Initial revision
 *  Revision 1.3  1998/12/22 13:03:52  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

#ifndef _E1_PRIV_H
#define _E1_PRIV_H

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "debug.h"
#ifndef __linux__
#include <stdio.h>
#endif /*--- #ifndef __linux__ ---*/

#include "bconsts.h"
#include "dconsts.h"
#include "channel.h"
#include "b2_irq.h"
#include "queues.h"

#if defined(ATM)
#include "atm.h"
#include "capi20.h"
#endif

#if defined(PLC)              
#include "g711plc.h"
#endif/*--- #if defined(PLC) ---*/              

#if defined(NT_D_CHANNEL)
#define NT_MODE
#define IsDChanNT(BChan) (((unsigned)BChan >= (unsigned)ChM_CreateChanId(ChC_DChanId, NT_D_CHANNEL)) && ((unsigned)BChan <= (unsigned)ChM_CreateChanId(ChC_DChanId, NT_D_CHANNEL_MAX)))
#endif
#if !defined(KILL_NT_MODE)
#define DECT
#endif

#define PARAM_NOT_USED(p) ((p) = (p))
/*--- #define E1_DEBUG ---*/

/*---------------------------------------------------------------------------*\
 * explizite Vorgaben, Überarbeitung notwendig !!! (ToDo)
\*---------------------------------------------------------------------------*/
#define FORMAT_BLOCK_SIZE  32    /* Blockgröße der Protokoll-DeFormat-Funkt. */
#define BLOCK_SIZE       2048    /* empfohlene Blockgröße Tx/Rx              */
#define MAX_BLOCK_SIZE   (4096+6)    /* maximale Blockgröße                      */
#define DATAIND_CNT_V110   1024  /* V110 Timeout -> PH_DATA_IND              */
#define DATAIND_CNT_MODEM  1024  /* Modem Timeout -> PH_DATA_IND             */
#define I33_BUFF_SIZE      32    /* Sammelpuffer für ISO3309-Empfang         */
#define FAX_MAX_BLOCK_SIZE 512   /* Max.-Blockgröße des Fax-(De)Formatierers */
#define TRANSP_MIN_BLKSIZE 32    /* Mindestblockgröße bei Transparent        */
#define TRANSP_MAX_BLKSIZE 512   /* Maximalblockgröße bei Transparent        */

#define INIT_RESET         0     /* E1 nicht initialisiert                   */
#define INIT_READY         1     /* initialiserte, aber nicht aktiviert      */
#define INIT_ACTIVE        2     /* initialisiert und aktiviert              */

/*---------------------------------------------------------------------------*\
 * Betriebsmodus
\*---------------------------------------------------------------------------*/
#define E1_MODE            unsigned int

#define MODE_BASE_MASK     0x01     /* Bit0: Base-Mode */
#define MODE_BASE_TRANSP   0x00
#define MODE_BASE_HDLC     0x01

#define MODE_PROTO_MASK    0x0e     /* Bit1, Bit2, Bit3: Protokoll */
#define MODE_PROTO_TRANSP  0x00
#define MODE_PROTO_V110    0x02
#define MODE_PROTO_ISO3309 0x04
#define MODE_PROTO_FAX	   0x06
#define MODE_PROTO_MODEM   0x08
#define MODE_PROTO_ATM     0x0A

#define MODE_DTMF          0x10     /* Bit4: DTMF an(1) / aus(0) */

#define MODE_MAIN_MASK     0x0f     /* Bit0 - Bit3: Main-Mode (Base+Proto) */
#define MODE_MAIN_HDLC     (MODE_BASE_HDLC   | MODE_PROTO_TRANSP)
#define MODE_MAIN_ATM      (MODE_BASE_HDLC   | MODE_PROTO_ATM)
#define MODE_MAIN_TRANSP   (MODE_BASE_TRANSP | MODE_PROTO_TRANSP)
#define MODE_MAIN_V110     (MODE_BASE_TRANSP | MODE_PROTO_V110)
#define MODE_MAIN_ISO3309  (MODE_BASE_TRANSP | MODE_PROTO_ISO3309)
#define MODE_MAIN_FAX      (MODE_BASE_TRANSP | MODE_PROTO_FAX)
#define MODE_MAIN_MODEM    (MODE_BASE_TRANSP | MODE_PROTO_MODEM)

#define GET_MODE_BASE(m)   ((m) & MODE_BASE_MASK)
#define GET_MODE_MAIN(m)   ((m) & MODE_MAIN_MASK)
#define GET_MODE_PROTO(m)  ((m) & MODE_PROTO_MASK)
#define GET_MODE_DTMF(m)   ((m) & MODE_DTMF)
#define SET_DTMF(m)        ((m) |= MODE_DTMF)
#define RESET_DTMF(m)      ((m) &= ~((E1_MODE)MODE_DTMF))

/*---------------------------------------------------------------------------*\
 * Kontrolldatenstruktur & Zugriffsmechanismen
\*---------------------------------------------------------------------------*/
typedef struct
{
    BOOL                       Active;         /* Kanal in Betrieb ?         */
    _cap20_B1Protocol          B1Protocol;     /* B1-Protokollinformation    */
    _cap20_protoB1Params       B1ProtoParams;  /* Parameter für B1-Protokoll */
    _cap20_B3Protocol          B3Protocol;     /* B3-Protokollinformation    */
    _cap20_protoB3Params       B3ProtoParams;  /* Parameter für B3-Protokoll */
    _cap20_BChannelInformation BChannelInfo;   /* Kanalbelegung              */
    unsigned long              RemoteProtocol;
    BOOL                       Initiator;      /* für MODEM                  */
    BOOL                       ALaw;           /* für FAX, MODEM, DTMF       */
    unsigned  int              BLKProto;       /* Modus für BLK-Ebene        */
    unsigned int               ProgressProto;  /* sind gerade im Progresstone-Mode */
    BOOL                       B1ProtoChanged; /* neu Öffnen mit and. Prot.? */
    E1_MODE                    Mode;           /* Betriebsmodus (HDLC, ...)  */
    unsigned int               CurrentBlkSize; /* zur Durchsatz-Angleichung  */
    BOOL                       WaitForBLKOpen; /* Öffnen der BLOCK-Ebene     */
    BOOL                       WaitForBLKClose; /* Schließend der BLOCK-Ebene     */

    B2DATA                     B2TxDataHandle; /* Handle für zu send. Dat.   */
    E1_TXDATA                  TxInfo;         /* Aufnahme von B2-Datenbl.   */
    BYTE*                      TxFormatBuff;   /* Format.-Puffer Sendedaten  */
    unsigned int               TxBlockSize;    /* Mindestgröße f. Transparent*/

    B2DATA                     B2RxDataHandle; /* Handle für empf. Datenbl.  */
    BOOL                       RxDropBlock;    /* Rest des Blocks verwerfen  */
    E1_RX_INFO                 RxInfo;         /* Kontrollinfo für Empfang   */
    unsigned int               RxTimeoutCnt;   /* Timeout für DATA_IND       */
    unsigned int               RxBlockSize;    /* Maximalgröße f. Transparent*/
    BYTE                       RxDecodeBuff[TRANSP_MAX_BLKSIZE];
#if defined(GSM) || defined(M3)
    unsigned int               RxI33BuffCnt;
    BYTE                       RxI33Buffer[I33_BUFF_SIZE];
    BOOL                       RxI33B2Fail;    /* B2-Handle nicht verfügbar  */
#endif
#if defined(PLC)              
    struct SPLCState plc; 
    unsigned int plcmode;
#endif/*--- #if defined(PLC) ---*/              
    unsigned int (*TxIrqHandler)(unsigned int, E1_TXDATA);
} E1_DATA;

#define E1_Active          (E1DataPtr->Active)
#define E1_B1Protocol      (E1DataPtr->B1Protocol)
#define E1_B1ProtoParams   (E1DataPtr->B1ProtoParams)
#define E1_B3Protocol      (E1DataPtr->B3Protocol)
#define E1_B3ProtoParams   (E1DataPtr->B3ProtoParams)
#define E1_BChannelInfo    (E1DataPtr->BChannelInfo)
#define E1_RemoteProtocol  (E1DataPtr->RemoteProtocol)
#define E1_ChannelMask     (E1DataPtr->ChannelMask)
#define E1_Initiator       (E1DataPtr->Initiator)
#define E1_ALaw            (E1DataPtr->ALaw)
#define E1_BLKProto        (E1DataPtr->BLKProto)
#define E1_ProgressProto   (E1DataPtr->ProgressProto)
#define E1_B1ProtoChanged  (E1DataPtr->B1ProtoChanged)
#define E1_Mode            (E1DataPtr->Mode)
#define E1_CurrentBlkSize  (E1DataPtr->CurrentBlkSize)
#define E1_WaitForBLKOpen  (E1DataPtr->WaitForBLKOpen)
#define E1_WaitForBLKClose (E1DataPtr->WaitForBLKClose)
#define E1_B2TxDataHandle  (E1DataPtr->B2TxDataHandle)
#define E1_TxInfo          (E1DataPtr->TxInfo)
#define E1_TxFormatBuff    (E1DataPtr->TxFormatBuff)
#define E1_TxBlockSize     (E1DataPtr->TxBlockSize)
#define E1_B2RxDataHandle  (E1DataPtr->B2RxDataHandle)
#define E1_RxDropBlock     (E1DataPtr->RxDropBlock)
#define E1_RxInfo          (E1DataPtr->RxInfo)
#define E1_RestByteLimitRx (E1DataPtr->RxInfo.RestByteLimitRx)
#define E1_NextRxAddress   (E1DataPtr->RxInfo.NextRxAddress)
#define E1_RealRxLength    (E1DataPtr->RxInfo.RealRxLength)
#define E1_TotalRxLength   (E1DataPtr->RxInfo.TotalRxLength)
#define E1_RxTimeoutCnt    (E1DataPtr->RxTimeoutCnt)
#define E1_RxBlockSize     (E1DataPtr->RxBlockSize)
#define E1_RxDecodeBuff    (E1DataPtr->RxDecodeBuff)
#define E1_RxI33BuffCnt    (E1DataPtr->RxI33BuffCnt)
#define E1_RxI33Buffer     (E1DataPtr->RxI33Buffer)
#define E1_RxI33B2Fail     (E1DataPtr->RxI33B2Fail)
#define E1_TxIrqHandler    (E1DataPtr->TxIrqHandler)
#define E1_plc             (E1DataPtr->plc)
#define E1_plcmode         (E1DataPtr->plcmode)

extern E1_DATA*            _E1_ACCESS(BCHAN Chan);
#define E1_ACCESS(Chan)    (E1DataPtr = _E1_ACCESS(Chan))

/*---------------------------------------------------------------------------*\
 * gemeinsame Variable innerhalb E1
\*---------------------------------------------------------------------------*/
extern unsigned int  E1_InitStatus;
extern unsigned int  E1_MaxBlockSize;
#if defined(ATM)
/*--- #define WAZ_ON ---*/
#define ATM_BCHAN             0x02 /* B-Kanal-Nummer für ATM */
#define ATM_BLOCKSIZE_ALIGNED 56   /* ATM-Blocksize = 53, auf 4 Byte aligned */
extern ATM_VCC*       E1_ATMVcc;
unsigned int          E1_ATMControlChannelState;
BCHAN                 E1_ATMControlChannel;
extern unsigned char* E1_ATMEncodeBuffer;
#define ATM_CCSTATE_CLOSED       0    /* WAZ control channel geschlossen     */
#define ATM_CCSTATE_OPENPENDING  1    /* WAZ cc im Aufbau                    */
#define ATM_CCSTATE_ACTIVE       2    /* WAZ cc offen                        */
#endif

#define E1_TraceAktReqMsgSize 14
extern BYTE E1_TraceAktReqMsg[E1_TraceAktReqMsgSize];
#define E1_TraceDeaktReqMsgSize 16
extern BYTE E1_TraceDeaktReqMsg[E1_TraceDeaktReqMsgSize];
#define E1_TraceAktIndMsgSize 14
extern BYTE E1_TraceAktIndMsg[E1_TraceAktIndMsgSize];
#define E1_TraceDeaktIndMsgSize 16
extern BYTE E1_TraceDeaktIndMsg[E1_TraceDeaktIndMsgSize];
extern void os_trigger_scheduler(void);
/*---------------------------------------------------------------------------*\
 * Queues
\*---------------------------------------------------------------------------*/
#define E1_ENQUEUE32(M,P1,P2,C)  if (ChM_IsDChan(C))  \
                                 { \
                                     D1_Enqueue32(M,P1,P2,C); \
                                 } \
                                 else \
                                 { \
                                     B1_Enqueue32(M,P1,P2,C); \
                                 }

#define E2_ENQUEUE32(M,P1,P2,C)  if (ChM_IsDChan(C))  \
                                 { \
                                     D2_Enqueue32(M,P1,P2,C); \
                                     os_trigger_scheduler();  \
                                 } \
                                 else \
                                 { \
                                     B2_Enqueue32(M,P1,P2,C); \
                                     os_trigger_scheduler();  \
                                 }

#define PH_CLOSE_ILVL_IND 0x1234

#define PH_MANU_IND        ((1 << 5 ) | 0x3A)    /* Typ: IND ; 3A für MANU */

/*---------------------------------------------------------------------------*\
 * Stoppen des Sendens
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1_Flush(BCHAN BChan);
extern void E1_FlushTx(BCHAN BChan);
extern void E1_FlushRx(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * Aufbau eines Kanals
 * EINGABE - Kanal-Kennung
 *         - B1-Protokoll
 *         - B1-Protokoll-Parameter
 *         - B3-Protokoll
 *         - B3-Protokoll-Parameter
 *         - Kanal-Info
 *         - Initiator
 *         - ALaw (Wert für Analog-Libs)
 *         - empfohlene Blockgröße Rx
 *         - empfohlene Blockgröße Tx
\*---------------------------------------------------------------------------*/
extern void E1_Open(BCHAN                       BChan,
                    _cap20_B1Protocol           B1Protocol,
                    _cap20_protoB1Params*       B1ProtoParams,
                    _cap20_B3Protocol           B3Protocol,
                    _cap20_protoB3Params*       B3ProtoParams,
                    _cap20_BChannelInformation* BChannelInfo,
                    BOOL                        Initiator,
                    BOOL                        ALaw,
                    unsigned int                RxBlockSize,
                    unsigned int                TxBlockSize);

/*---------------------------------------------------------------------------*\
 * Callback-Funktion für Öffnen
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1_OpenReady(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * Callback-Funktion für Schießen
 * EINGABE - Kanal-Kennung
\*---------------------------------------------------------------------------*/
extern void E1_Close(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * Callback-Funktion für Schließen
 *   Schließ-Maßnahmen nach Schließen der BLOCK-Ebene
 * EINGABE - Kanal-Kennung
 *         - Fehlernummer
\*---------------------------------------------------------------------------*/
#if defined(ATM)
extern void E1_CloseReady(BCHAN BChan, unsigned int Error);
#else
extern void E1_CloseReady(BCHAN BChan);
#endif

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Empfang
 * EINGABE - Kanal-Kennung
 *         - Zeiger auf den Puffer der empfangenen Daten
 *         - Größe der empfangenen Daten
 *         - BlockStatus: BLK_BS_CONT: Block wird fortgesetzt (kein Blockende)
 *                        BLK_BS_END:  Blockende
 *                        BLK_BS_ERR:  Fehlermeldung (implizit Blockende)
\*---------------------------------------------------------------------------*/
extern void E1_RxData(BCHAN        BChan,
                      BYTE*        Buffer,
                      unsigned int Size,
                      unsigned int Status);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Senden
 * EINGABE - Kanal-Kennung
 *         - Referenz für einen Zeiger auf den nächsten zu sendenden Datenblock
 *         - Referenz für die Größe des zu sendenden Datenblocks
 * AUSGABE - RETURN == 0  keine weiteren Daten mehr, Senden beenden
 *                  != 0  senden, übergebene Parameter enthalten Datenblock
\*---------------------------------------------------------------------------*/
#if defined(C4) || (defined(ATM) && !defined(ATM_USB))
extern unsigned int E1_TxData(BCHAN BChan, BYTE* Buffer);
#else
extern unsigned int E1_TxData(BCHAN BChan, BYTE** Buffer, unsigned int* Size);
#endif

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Behandlung von Fehlermeldungen
 * EINGABE - Kanal-Kennung
 *         - Fehlernummer
\*---------------------------------------------------------------------------*/
extern void E1_ErrorHandler(BCHAN BChan, unsigned int Error);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Empfang von TRANSPARENT-Daten (z.B. bei V24)
 * EINGABE - Referenz auf Datenblock
 *         - Länge des Datenblocks
\*---------------------------------------------------------------------------*/
extern void E1Tx_ReceiveTransparent(unsigned char* msg, unsigned int len);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Start des D1-Stack-Timers
 * EINGABE - S0-Interface-Kennung (C4: 0 - 3, sonst immer 0)
 *         - Dauer des Timeouts
\*---------------------------------------------------------------------------*/
extern void E1_SetTimer(unsigned int Interface, unsigned int Time);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für Stop des D1-Stack-Timers
 * EINGABE - S0-Interface-Kennung
\*---------------------------------------------------------------------------*/
extern void E1_StopTimer(unsigned int Interface);

#if defined(ATM)
/*---------------------------------------------------------------------------*\
 * Callbackfunktion für dekodierte ATM Rx-Datenpackete
 *     - wird wie E1_RxData() im IRQ-Kontext aufgerufen
 * EINGABE - Vcc (Verbindungskennung)
 *         - Datenpuffer
 *         - Datenmenge
\*---------------------------------------------------------------------------*/
void E1_ATMDataInd(ATM_VCC* Vcc, BYTE* Buffer, unsigned int Size);

/*---------------------------------------------------------------------------*\
 * Callbackfunktion für TxStart bei von ATM selbst generierten Tx-Daten
\*---------------------------------------------------------------------------*/
void E1_ATMTxStart(void);
#endif /* ATM */

#endif /* _E1_PRIV_H */
