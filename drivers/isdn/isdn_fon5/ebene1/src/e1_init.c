/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_init.c 1.1 2004/01/26 12:22:48Z mpommerenke Exp $
 * 
 *  $Log: e1_init.c $
 *  Revision 1.1  2004/01/26 12:22:48Z  mpommerenke
 *  Initial revision
 *  Revision 1.25  2003/02/13 15:05:58Z  NPansch
 *  - NP: neues Fax-Modell: Daten hoch-/runterreichen innerhalb der Fax-Lib
 *  Revision 1.24  2003/01/17 10:08:59Z  NPansch
 *  - NP: ATM: Tx-Encode-Buffer vom Stack in den Heap verlagert
 *  Revision 1.23  2003/01/16 15:49:37Z  NPansch
 *  - NP: ManuIndication-Verarbeitung verallgemeinert
 *  Revision 1.22  2002/10/15 14:19:16Z  NPansch
 *  - NP: ATM für USB-Controller integriert (F!C DSL USB)
 *  Revision 1.21  2001/06/01 11:38:48Z  NPansch
 *  - NP/MB/RS: Ergänzung für M3
 *  Revision 1.20  2001/05/31 14:07:07Z  NPansch
 *  - NP: ATM: Timer aktiviert;
 *        ATM: "WAZ control channel" eingeführt
 *  Revision 1.19  2001/04/05 14:45:12Z  NPansch
 *  - NP: Umbau der ATM/ADSL-Manufacturer-Funktionen
 *  Revision 1.18  2001/03/14 15:17:45Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.17  2001/02/01 14:13:00Z  NPansch
 *  - NP: bei PowerUp inaktiven D-Kanal annehmen
 *  Revision 1.16  2000/09/29 12:43:19Z  NPansch
 *  - NP: Annahme bei PowerUp: Ebene1 ist sauber abgebaut
 *  Revision 1.15  2000/07/31 08:52:55Z  NPansch
 *  - NP: Definition von assert() jetzt in basetype.h;
 *        PowerDown-Funktionalität
 *  Revision 1.14  2000/07/20 08:30:31Z  NPansch
 *  - NP: ProjectRevision-String zum Auslesen gekennzeichnet
 *  Revision 1.13  2000/02/08 09:19:43Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert
 *  Revision 1.12  1999/10/21 13:34:48Z  NPansch
 *  - NP: B-Kanal Rx-Überlauf-Behandlung eingefügt (Fax)
 *  Revision 1.11  1999/10/08 14:23:43Z  NPansch
 *  - NP: Scharfschalten der Interrupts verlegt
 *  Revision 1.10  1999/09/16 15:54:39Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.9  1999/09/10 11:46:03Z  NPansch
 *  - NP: Auslesung Seriennummer / EEPROM geändert
 *  Revision 1.8  1999/09/01 10:54:58Z  NPansch
 *  - NP: Projekt-Revision eingefügt
 *  Revision 1.7  1999/08/06 13:38:14Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.6  1999/04/22 14:10:35  NPansch
 *  - NP: "Füße hoch/runter" in Block-Ebene verlagert
 *  Revision 1.5  1999/03/18 13:22:37  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.4  1999/01/22 12:19:03  NPANSCH
 *  - NP: Aufteilung E1-Header
 *  Revision 1.3  1998/12/22 13:03:53  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "e1_priv.h"

#include "blk.h"
#include "lower.h"
#include "debug.h"
#include "analog.h"
#include "i33.h"

#if defined(ATM)
#include "mem_sub.h"
#include "atm.h"
#include "mytimer.h"
#endif

#if defined(NT_MODE)
#include "e1_wrap.h"
#endif

static char* E1ProjectRevision = "[E1=$ProjectRevision: 1.43.1.4 $]";

#if defined(ATM)
/*---------------------------------------------------------------------------*\
 * Alloc-Callbackfunktion für ATM-Lib
\*---------------------------------------------------------------------------*/
static void* E1_ATMMalloc(size_t Size)
{
    return MEM_SubAlloc(0, Size);
}

/*---------------------------------------------------------------------------*\
 * Free-Callbackfunktion für ATM-Lib
\*---------------------------------------------------------------------------*/
static void E1_ATMFree(void* Ptr)
{
    MEM_SubFree(0, Ptr);
}

/*---------------------------------------------------------------------------*\
 * SetTimer-Callbackfunktion für ATM-Lib
\*---------------------------------------------------------------------------*/
static void E1_ATMSetTimer(unsigned Time, unsigned char Context)
{
    /* Interface = 0: Eigentlich läuft ADSL/ATM im Controller 2             */
    /* (Interface 1), aber das ist in E1 unbekannt, daher den Timer nehmen, */
    /* der immer vorhanden ist.                                             */
    B1_SetTimer(Time, 1, Context, 0);
}

/*---------------------------------------------------------------------------*\
 * StopTimer-Callbackfunktion für ATM-Lib
\*---------------------------------------------------------------------------*/
static void E1_ATMStopTimer(void)
{
    B1_StopTimer(0);
}
#endif /* ATM */

/*---------------------------------------------------------------------------*\
 * Datenfeld für E1-Kontrollinformationen
 * je ein eigenes Exemplar pro Kanal
\*---------------------------------------------------------------------------*/
static E1_DATA  _E1_Data[D_MAXCHANNEL + B_MAXCHANNEL];
static E1_DATA* _pE1_Data[D_MAXCHANNEL + B_MAXCHANNEL];
unsigned int    E1_InitStatus = INIT_RESET;     /* Initialisierung           */
unsigned int    E1_MaxBlockSize;                /* maximal Blockgröße Rx/Tx  */
#if defined(ATM)
ATM_VCC*        E1_ATMVcc;
unsigned int    E1_ATMControlChannelState;
BCHAN           E1_ATMControlChannel;
unsigned char*  E1_ATMEncodeBuffer;
#endif

/*---------------------------------------------------------------------------*\
 * fixe Trace-Messages
\*---------------------------------------------------------------------------*/
BYTE E1_TraceAktReqMsg[] = {0xFE, 0xFF, 0xFC, 
                            'E', '1', ':', 'A', 'K', 'T', '_', 'R','E','Q',
                            0x00};
BYTE E1_TraceDeaktReqMsg[] = {0xFE, 0xFF, 0xFC, 
                              'E', '1', ':',
                              'D', 'E', 'A', 'K', 'T', '_', 'R','E','Q',
                              0x00};
BYTE E1_TraceAktIndMsg[] = {0xFE, 0xFF, 0xFC, 
                            'E', '1', ':', 'A', 'K', 'T', '_', 'I','N','D',
                            0x00};
BYTE E1_TraceDeaktIndMsg[] = {0xFE, 0xFF, 0xFC, 
                              'E', '1', ':',
                              'D', 'E', 'A', 'K', 'T', '_', 'I','N','D',
                              0x00};

/*---------------------------------------------------------------------------*\
 * Zugriff auf E1-Daten
\*---------------------------------------------------------------------------*/
E1_DATA* _E1_ACCESS(BCHAN BChan)
{
    /* Mapping in _pE1_Data[] :                                          */
    /* ab Index 0 aufwärts:            D-Kanäle  (0 bis D_MAXCHANNEL-1)  */
    /* ab Index D_MAXCHANNEL aufwärts: B-Kanäle                          */
    assert((ChM_IsBChan(BChan) && ChM_GetChannelNr(BChan) < B_MAXCHANNEL) ||
           (ChM_IsDChan(BChan) && ChM_GetChannelNr(BChan) < D_MAXCHANNEL));

    return _pE1_Data[ChM_GetChannelNr(BChan) + (ChM_IsBChan(BChan) ? D_MAXCHANNEL : 0)];
}

/*---------------------------------------------------------------------------*\
 * Initialisierung
\*---------------------------------------------------------------------------*/
int E1_Init(unsigned int Base, unsigned int Irq)
{
    unsigned int Cnt;

    PARAM_NOT_USED(E1ProjectRevision);
#if defined(E1_DEBUG)
    CA_PRINTF("E1: E1_Init()\n");
#endif

    E1_InitStatus = INIT_RESET;          /* zunächst nicht initialisiert     */
    E1_MaxBlockSize = MAX_BLOCK_SIZE;    /* Kontrollstruktur initialisieren  */
    for (Cnt = 0; Cnt < (D_MAXCHANNEL + B_MAXCHANNEL); Cnt++)
    {
        _pE1_Data[Cnt] = &_E1_Data[Cnt];
        memset(&_E1_Data[Cnt], 0, sizeof(E1_DATA));
#if (!defined(C4) && !defined(ATM)) || defined(ATM_USB)
        _E1_Data[Cnt].TxFormatBuff = (BYTE*)CA_MALLOC(MAX_BLOCK_SIZE);
        assert(_E1_Data[Cnt].TxFormatBuff != NULL);
        if (_E1_Data[Cnt].TxFormatBuff == NULL)
            return 1;
#endif /*--- #if !defined(C4) && !defined(ATM) ---*/

        _E1_Data[Cnt].Active          = FALSE;
        _E1_Data[Cnt].B1Protocol      = CAP20_B1_HDLC64;
        _E1_Data[Cnt].Initiator       = FALSE;
        _E1_Data[Cnt].BLKProto        = BLK_PROTO_HDLC;
        _E1_Data[Cnt].Mode            = MODE_MAIN_HDLC;
        _E1_Data[Cnt].CurrentBlkSize  = BLOCK_SIZE;
        _E1_Data[Cnt].WaitForBLKOpen  = FALSE;
        _E1_Data[Cnt].WaitForBLKClose = FALSE;
        _E1_Data[Cnt].B2TxDataHandle  = UNDEF_B2DATA;
        _E1_Data[Cnt].TxBlockSize     = TRANSP_MAX_BLKSIZE;
        _E1_Data[Cnt].B2RxDataHandle  = UNDEF_B2DATA;
        _E1_Data[Cnt].TxIrqHandler    = B2Tx_IrqHandler;
    }

#if defined(V110)
    V110_Init();               /* Initialisierung des V110-Protokoll-Moduls  */
#endif

#if defined(ATM)
CA_PRINTF("E1: atm_init()\n");
    E1_ATMVcc = NULL;
    E1_ATMControlChannelState = ATM_CCSTATE_CLOSED;
    E1_ATMControlChannel = (BCHAN)-1;             /* ungültig initialisieren */

    E1_ATMEncodeBuffer = (unsigned char*)CA_MALLOC(MAX_BLOCK_SIZE);
    assert(E1_ATMEncodeBuffer);
    if (E1_ATMEncodeBuffer == NULL)
        return 1;

    ATM_Init(&E1_ATMMalloc,
             &E1_ATMFree,
             &E1_ATMTxStart,
             &E1_ATMSetTimer,
             &E1_ATMStopTimer 
            );
#endif

#if defined(GSM)  || defined(M3)             
    I33_Init();                /* Initialisierung des ISO3309-Moduls         */
#endif

#if defined(MODEM)
    MODEM_Init();              /* Initialisierung des Modem-Protokoll-Moduls */
#endif

#if defined(FAX)
    FAX_Init();                /* Initialisierung des Fax-Protokoll-Moduls   */
#endif

#if defined(DTMF)              
    DTMF_Init();               /* Initialisierung des DTMF-Moduls            */
#endif

    E1_InitStatus = INIT_READY;
#if defined(NT_MODE)
    TxWaitQueueInit();
#endif
    
# if defined (__linux__)
    return 
#endif/*--- # if defined (__linux__) ---*/
        BLK_Init(
            Base, Irq, &E1_OpenReady, &E1_CloseReady, &E1_RxData, &E1_TxData,
             &E1_ErrorHandler, &E1_SetTimer, &E1_StopTimer,
#if defined(ATM)
             &E1_ManuIndication,
#endif
             MAX_BLOCK_SIZE);
# if !defined (__linux__)
    return 0;
#endif/*--- # if !defined (__linux__) ---*/
}

/*---------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*---------------------------------------------------------------------------*/
void E1_Exit(void)
{
    unsigned int Cnt;

#if defined(E1_DEBUG)
    CA_PRINTF("E1: E1_Exit()\n");
#endif

    if (E1_InitStatus == INIT_RESET)
        return;
    E1_InitStatus = INIT_RESET;

    BLK_Deinit();                                   /* BLK_Ebene abschließen */

#if defined(V110)
    V110_DeInit();             
#endif

#if defined(ATM)
    ATM_DeInit();
    CA_FREE(E1_ATMEncodeBuffer);
#endif

#if defined(MODEM)
    MODEM_DeInit();           
#endif

#if defined(FAX)
    FAX_DeInit();            
#endif

#if defined(DTMF)              
    DTMF_DeInit();          
#endif

    for (Cnt = 0; Cnt < (D_MAXCHANNEL + B_MAXCHANNEL); Cnt++)
    {
#if (!defined(C4) && !defined(ATM)) || defined(ATM_USB)
        CA_FREE(_E1_Data[Cnt].TxFormatBuff);
#endif /*--- #if !defined(C4) ---*/
    }
}

/*---------------------------------------------------------------------------*\
 * Betriebsbereitschaft vorbereiten
\*---------------------------------------------------------------------------*/
int E1_Activate(void)
{
#if defined(E1_DEBUG)
    CA_PRINTF("E1: E1_Activate()\n");
#endif
    E1_InitStatus = INIT_ACTIVE;      /* ab hier IRQ-Callbacks an E2 erlaubt */
    BLK_Start();
    return 0;
}

/*---------------------------------------------------------------------------*\
 * B-Kanal sofort abbauen
\*---------------------------------------------------------------------------*/
void E1B_Deactivate(BCHAN BChan)
{
#if defined(E1_DEBUG) && 0
    CA_PRINTF("[%x]E1: E1B_Deactivate()\n", BChan);
#endif

    if (E1_InitStatus == INIT_RESET)
        return;

    E1_Close(BChan);
}

/*---------------------------------------------------------------------------*\
 * Auslesen der Seriennummer
 * EINGABE - Controller bzw. BaseAdr.
 *           Wert <  D_MAXCHANNEL  ->  zu interpretieren als Controller-Nr.
 *           Wert >= D_MAXCHANNEL  ->  zu interpretieren als BaseAdr.
\*---------------------------------------------------------------------------*/
unsigned char* GetEEPROMData(unsigned int Controller, unsigned char SerialNr[9])
{
    static unsigned char  EEPROMBuf[D_MAXCHANNEL][2+32];
    int                   Position;
    int                   Index;
    unsigned char        *Adresse;

    if (Controller >= D_MAXCHANNEL)
    { 
        strcpy((char*)SerialNr, "1000001a");    /* passive Karten */
        return (unsigned char*)"\x01\x00";
    }

    EEPROMBuf[Controller][0] = '\0';
    EEPROMBuf[Controller][1] = (unsigned char)BLK_EepromReadBuffer(Controller, &EEPROMBuf[Controller][2], (sizeof(EEPROMBuf) / D_MAXCHANNEL) - 2);

    strcpy((char*) (SerialNr), "00000000");
    Position = 7;
    Adresse = &EEPROMBuf[Controller][2] + 10;
    for (Index = 0; Index < 8; Index++)
    {
        if (*Adresse != '\0')
        {
            SerialNr[Position--] = *Adresse;
            Adresse--;
        }
    }

    return EEPROMBuf[Controller];
}

#if defined(C_PASSIV)
/*---------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*---------------------------------------------------------------------------*/
void E1_PowerDown(void)
{
    BLK_PowerDown();
#if defined(E1_DEBUG)
    CA_PRINTF("E1: power down \n");
#endif
}

/*---------------------------------------------------------------------------*\
 * Resynchronisation nach "Power Down"-Zustand
\*---------------------------------------------------------------------------*/
void E1_PowerUp(unsigned int Initialize)
{
    E1_DATA* E1DataPtr;

#if defined(E1_DEBUG)
    CA_PRINTF("E1: power up, initialize:%d \n", Initialize);
#endif

    /* D-Kanal E1 ist nach PowerUp nicht verbunden. Falls Layer 1 im         */
    /* D-Kanal bereits steht, wird anschließend von der Block-Ebene eine     */
    /* entsprechende Indication kommen.                                      */ 
    /* (B-Kanäle müssen vor PowerDown sowieso schon geschlossen sein!)       */
    E1_ACCESS(0x80);
    E1_Active = FALSE;

    BLK_PowerUp(Initialize);
}
#endif
