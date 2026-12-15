/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * Kommunikation mit dem DECT-Modul
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"

#if defined(DECT)

#include "blk_s0l1.h"
#include "critical.h"
#include "lower.h"
#include "debug.h"
#include "spi_ebene2.h"
#include <linux/version.h>
#include <asm/param.h>    /* HZ (Zeibasis für das Polling) */
extern int capi_oslib_dect_hw;    /* os/src/main.h */
extern int capi_oslib_dect_on;    /* os/src/main.h */

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include <asm/gpio.h>
void hardware_error_log(char *error_msg, unsigned int blink_code);
#else/*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
#include <asm/mips-boards/ohio_ssi.h>
#include <asm/mips-boards/hardware_error.h>
#endif/*--- #else ---*//*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
#include "blk_ssi.h"

void E1_ManuIndication(unsigned int Type, unsigned int Param, unsigned char* Data, unsigned int Len);

#define SPIPROTO_MAX_BLOCK_LEN 40
#define SPIPROTO_HS_SEND_CMD   0x00    /* handshake send command         */
#define SPIPROTO_HS_RECV_REQ   0xAA    /* handshake receive request      */
#define SPIPROTO_HS_RECV_REJ   0x5F    /* handshake receive reject       */
#define SPIPROTO_HS_RECV_CFM   0x0F    /* handshake receive confirmation */
#define SPIPROTO_HS_ID1        0x80    /* handshake identifier (byte 1)  */
#define SPIPROTO_HS_ID2        0x01    /* handshake identifier (byte 2)  */

#define UP_UPDATE_REQ            0x00
#define UP_UPDATE_CFM            0x01
#define UP_UPDATE_REJ            0x02
#define UP_ERASE_NORMAL_CODE_REQ 0x03
#define UP_ERASE_NORMAL_CODE_CFM 0x04
#define UP_ERASE_NORMAL_CODE_REJ 0x05
#define UP_PROGRAM_DATA_REQ      0x06
#define UP_PROGRAM_DATA_CFM      0x07
#define UP_PROGRAM_DATA_REJ      0x08
#define UP_CHECK_REQ             0x09
#define UP_CHECK_CFM             0x0A
#define UP_CHECK_REJ             0x0B
#define UP_NORMAL_REQ            0x0C
#define UP_NORMAL_CFM            0x0D
#define UP_NORMAL_REJ            0x0E

#define UPDATE_DATA_BLOCKSIZE    /* 24 */   256

#define STARTUP_TIMEOUT (60 * 1000)

#define POLL_FACTOR_NORMAL      2
#define POLL_FACTOR_SLOW        ((2 * HZ) / 10)    /* 200ms */
#define POLL_NORMAL_NO_TRAFFIC  5
#define POLL_SLOW_BEGIN_TIMEOUT (1000)

unsigned int   Block_DECTStartedUp;
unsigned int   Block_DECTStartUpTimerActive;
unsigned int   Block_DECTStartUpTimerOverflow;
unsigned long  Block_DECTStartUpTime;
unsigned long  Block_DECTStartUpTimeout;
unsigned char  Block_DECTFirmwareVersion[3];
unsigned int   Block_DECTPollFactor;
unsigned int   Block_DECTSkippedPolls;
unsigned int   Block_DECTNoTrafficPolls;
unsigned int   Block_DECTSlowBeginTimerActive;
unsigned int   Block_DECTSlowBeginTimerOverflow;
unsigned long  Block_DECTSlowBeginTime;
unsigned long  Block_DECTSlowBeginTimeout;
unsigned int   Block_DECTControlDECTActive;    /* anwendungs-kontrollierter DECT-an/aus-Status */

unsigned char  Block_SPIRxBuffer[100/*ToDo!!!!*/ * SPIPROTO_MAX_BLOCK_LEN];
unsigned int   Block_SPIRxLength;
unsigned char  Block_SPIRxOutstanding;

unsigned int   Block_SPITxBusy;
unsigned char* Block_SPITxBuffer;
unsigned int   Block_SPITxLength;
unsigned char  Block_SPITxOutstanding;
unsigned int   Block_SPITxReadPos;

unsigned int   Block_UpdateMode;              /* TRUE: Firmware-Update-Modus */
unsigned char  Block_UpdateData[1 + 2048];    /* zusätzlich 1 Byte für ein vorangestellten Header vorsehen */
unsigned int   Block_UpdateDataBusy;
unsigned int   Block_UpdateRest;
unsigned int   Block_UpdateReadPos;

#if !defined(NO_BLK_DEBUG)
unsigned char  DebugBuffer[SPIPROTO_MAX_BLOCK_LEN * 3 + 1];
#endif

/*-------------------------------------------------------------------------------------------------------------------*\
 * Polling auf normale Betriebsfrequenz setzen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_PollNormal(void)
{
    if (Block_DECTPollFactor != POLL_FACTOR_NORMAL)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: SPI polling frequency set to normal\n"));
    }
    Block_DECTPollFactor = POLL_FACTOR_NORMAL;
    Block_DECTNoTrafficPolls = 0;
    Block_DECTSlowBeginTimerActive = FALSE;
}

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
void Block_SPISend(void)
{
    unsigned char* Buffer;
    unsigned int   Length;
    unsigned int   AlignLength;
    unsigned char  Outstanding;
#if !defined(NO_BLK_DEBUG)
    unsigned int   Cnt;
    unsigned char* Dest;
#endif

    Block_SPIGetTx(&Buffer, &Length, &Outstanding);
    assert(Length <= SPIPROTO_MAX_BLOCK_LEN);
    if (Length == 0)
    {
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
                 ("BLK: SPI tx: outst:%d len:%d %s\n", Outstanding, Length, DebugBuffer));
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
    Block_PollNormal();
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
        if (Block_DECTExists == FALSE)
        {
            Block_DECTExists = TRUE;     /* DECT hardware autodetection: DECT rx => hw is present        */
            Block_DECTStartUpTimerActive = FALSE;
            /*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_TRACE, ("BLK: DECT-Hardware detected!\n")); ---*/
            CA_PRINTF("BLK: DECT-Hardware detected!\n");
            Block_Activate(getchan_inst(BCHAN_DNT));    /* D-Kanal aufbauen, damit anschließend die Rx-Daten durchgehen */
        }
#if !defined(NO_BLK_DEBUG)
        memset(DebugBuffer, 0, SPIPROTO_MAX_BLOCK_LEN * 3 + 1);
        for (Cnt = 4, Dest = DebugBuffer; Cnt < 44; Cnt++, Dest += 3)
        { 
            sprintf(Dest, " %02x", RxData[Cnt]);
        }
#endif
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_TRACE, ("BLK: SPI rx: outst:%d %s\n", RxData[1], DebugBuffer));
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
        Block_PollNormal();
        return TRUE;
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
void BLK_SPILink(void)
{
    unsigned long TimeNow = CA_MSEC();
    if (++Block_DECTSkippedPolls < Block_DECTPollFactor)
    {
        return;
    }
    Block_DECTSkippedPolls = 0;
    if (Block_DECTSlowBeginTimerActive == FALSE)
    {
        if ((Block_DECTPollFactor == POLL_FACTOR_NORMAL) && (++Block_DECTNoTrafficPolls > POLL_NORMAL_NO_TRAFFIC))
        {
            /* Poll-Slow-Begin-Timer starten */
            Block_DECTSlowBeginTimerActive = TRUE;
            Block_DECTSlowBeginTime = TimeNow;
            Block_DECTSlowBeginTimerOverflow = ((TimeNow + POLL_SLOW_BEGIN_TIMEOUT) < TimeNow) ? TRUE : FALSE;
            Block_DECTSlowBeginTimeout = TimeNow + POLL_SLOW_BEGIN_TIMEOUT;
        }
    }
    else
    {
        if (Block_DECTSlowBeginTimerOverflow == TRUE && TimeNow < Block_DECTSlowBeginTime)
        {
            Block_DECTSlowBeginTimerOverflow = FALSE;
        }
        Block_DECTSlowBeginTime = TimeNow;
        if (Block_DECTSlowBeginTimerOverflow == FALSE && TimeNow > Block_DECTSlowBeginTimeout)
        {
            Block_DECTSlowBeginTimerActive = FALSE;
            Block_DECTPollFactor = POLL_FACTOR_SLOW;
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: SPI polling frequency set to slow\n"));
        }
    }
    
    if (capi_oslib_dect_hw == 0 || Block_DECTControlDECTActive == FALSE)
    {
        /* Bei Nicht-DECT-Hardware sind keine Zugriffe auf SSI erlaubt! */
        return;
    }
/*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_TRACE, ("*?")); ---*/
    if (Block_SPIReceive() == FALSE && Block_DECTStartedUp == TRUE /*&& Block_SPITxBusy == TRUE*/)
    {
        Block_SPISend();
    }
    /* Timeout-Kontrolle, ob das DECT-Modul sich meldet */
    if (Block_DECTStartUpTimerActive == TRUE)
    {
        if (Block_DECTStartUpTimerOverflow == TRUE && TimeNow < Block_DECTStartUpTime)
        {
            Block_DECTStartUpTimerOverflow = FALSE;
        }
        if (Block_DECTStartUpTimerOverflow == FALSE && TimeNow > Block_DECTStartUpTimeout)
        {
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT-Hardware not present !!! \n"));
            Block_DECTStartUpTimerActive = FALSE;
            hardware_error_log("DECT-Hardware not present", 12);
        }
        Block_DECTStartUpTime = TimeNow;
    }
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * DECT-Chip scharf schalten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_DECTStart(void)
{
    Block_DECTControlDECTActive = TRUE;
    Block_DECTStartedUp = FALSE;
    if (capi_oslib_dect_hw > 0)  /* capi_oslib_dect_hw == 0 sind Geräte, die kein DECT benötigen -> dann keine Kontrolle */
    {
        Block_DECTStartUpTimerActive = TRUE;
        Block_DECTStartUpTime = CA_MSEC();
        Block_DECTStartUpTimerOverflow = ((Block_DECTStartUpTime + STARTUP_TIMEOUT) < Block_DECTStartUpTime)
                                         ? TRUE : FALSE;
        Block_DECTStartUpTimeout = Block_DECTStartUpTime + STARTUP_TIMEOUT;
    }
    Block_SPIRxLength = 0;
    Block_SPITxBusy = FALSE;
    Block_SPITxLength = 0;
    Block_SPITxOutstanding = 0;
    Block_SPITxReadPos = 0;
    Block_UpdateMode = FALSE;
    Block_PollNormal();
    memset(Block_DECTFirmwareVersion, 0x00, 3);
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: start DECT \n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * DECT-Chip resetten (mit FSC neu starten)
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_DECTRestartHardware(void)
{
    /* DECT in den Reset schicken, SDS einschalten, DECT neu starten, DCM neu starten */
    *((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) = S0_DECT_FSC;
    Block_Wait(100);
    *((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) = S0_DECT_FSC | S0_DECT_RESET;
    Block_Wait(50);
    *((volatile unsigned long*)(Block_PigletRegBase + S0REG_DECT_CONFIG)) = S0_DECT_FSC | S0_DECT_RESET | S0_DCM_RESET;
    Block_Wait(50);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Rx vom StartUp-Endpoint verarbeiten
 *   RETURN: 0: kein Acknowledge senden
 *           1: Acknowledge senden
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_DECTControlRx(unsigned char* Buffer, unsigned int Length __attribute__((unused)))
{
#if 0
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, 
                 ("BLK: SPI data endpoint 3: START_UP, mode: %d version: %d (%s), firmware %02x.%02x.%02x\n",
                  Buffer[0], Buffer[1],
                  (Buffer[1] == 0xFF) ? "UPDATE" : 
                  (Buffer[0] == 0) ? "NORMAL" : 
                  (Buffer[0] == 1) ? "WAIT" : 
                  (Buffer[0] == 2) ? "STAND ALONE" :
                  (Buffer[0] == 3) ? "MASTER INIT" : "UNKNOWN",
                  Buffer[2], Buffer[3], Buffer[4]));
#else 
    CA_PRINTF("BLK: DECT StartUp, mode = %s, firmware: %02x.%02x.%02x\n",
           (Buffer[1] == 0xFF) ? "UPDATE" : 
           (Buffer[0] == 0) ? "NORMAL" : 
           (Buffer[0] == 1) ? "WAIT" : 
           (Buffer[0] == 2) ? "STAND ALONE" :
           (Buffer[0] == 3) ? "MASTER INIT" : "UNKNOWN",
           Buffer[2], Buffer[3], Buffer[4]);
#endif
    Block_DECTFirmwareVersion[0] = Buffer[2];
    Block_DECTFirmwareVersion[1] = Buffer[3];
    Block_DECTFirmwareVersion[2] = Buffer[4];
    /* DECT-Firmware-Update */
    if (Buffer[1] == 0xFF)
    {
        unsigned char Command[1];
        Block_DECTStartedUp = TRUE;
        if (Block_UpdateMode == FALSE)
        {
            /* Update-Mode beim Hochfahren: Umschalten in den Normal-Modus */
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT udpate: detected update mode in DECT-Hardware\n"));
            /*--- Block_UpdateMode = TRUE; ---*/
            /*--- Command[0] = UP_NORMAL_REQ; ---*/
            /*--- BLK_DECTUpdateTx(Command, 1); ---*/
            return 1;
        }
        /* erase normal code request abschicken */
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT udpate: erase normal code request\n"));
        Command[0] = UP_ERASE_NORMAL_CODE_REQ;
        BLK_DECTUpdateTx(Command, 1);
        return 1;
    }
    /*--- assert(Buffer[1] == 0x01); ---*/    /* Protokoll-Version, muss 0x01 sein (ToDo: Protokollversion prüfen) */

    switch (Buffer[0])    /* Welcher Startup-Mode? */
    {
        case 0:    /* normal mode */
            Block_DECTStartedUp = TRUE;
            return 1;
        case 1:    /* wait mode */
            /* DECT resetten (in den Betriebsmode starten) und nächste Startup-Meldung abwarten */
            if (capi_oslib_dect_on == 0)
            {
                D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT is switched off, startup stopped\n"));
                Block_DECTControlDECTActive = FALSE;
                return 1;
            }
            Block_DECTRestartHardware();
            return 0;
        case 2:    /* stand alone mode */
            return 0;
        case 3:    /* master init mode */
            Block_DECTStartedUp = TRUE;
            Block_DECTStartupTx();    /* Master-Startup-Message und TAM-Status zurückschicken */
            return 1;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING, ("BLK: unknown startup mode!\n"));
            return 1;
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * nächstes Update-Teil runterschicken
\*-------------------------------------------------------------------------------------------------------------------*/
void UpdateSendNext(void)
{
    unsigned char Command[3];
    unsigned int  Len;

    if (Block_UpdateRest == 0)
    {
        Block_UpdateDataBusy = FALSE;
        /* Indication zur Bestätigung des Datenpaket (triggert Senden des nächsten Pakets) */
        Command[0] = 0x02;    /* Manu-Indication: subfunction 2, low byte */
        Command[1] = 0x00;    /* subfunction high byte */
        Command[2] = 0x00;    /* data struct length */
        E1_ManuIndication(6, 0, Command, 3);
        return;
    }
    Len = (Block_UpdateRest > UPDATE_DATA_BLOCKSIZE) ? UPDATE_DATA_BLOCKSIZE : Block_UpdateRest;
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO,
                 ("BLK: DECT update send next, rest: %d => len: %d\n", Block_UpdateRest, Len));
    Block_UpdateData[Block_UpdateReadPos - 1] = UP_PROGRAM_DATA_REQ;    /* Header vorne anfügen */
    BLK_DECTUpdateTx(&Block_UpdateData[Block_UpdateReadPos - 1], 1 + Len);
    Block_UpdateRest -= Len;
    Block_UpdateReadPos += Len;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Rx vom Update-Endpoint verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_DECTUpdate(unsigned char* Buffer, unsigned int Data __attribute__((unused)))
{
    unsigned char Command[3];

    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: SPI data endpoint 4: UPDATE\n"));
    if (Block_UpdateMode == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING, ("BLK: not in update mode -> update command ignored!\n"));
        return 1;
    }
    switch (Buffer[0])    /* Update-Kommando */
    {
        case UP_UPDATE_CFM:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO,
                         ("BLK: DECT update request is confirmed -> DECT reset\n"));
            Block_DECTRestartHardware();
            return 0;
        case UP_UPDATE_REJ:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_ERROR, ("BLK: DECT update request is rejected !!!\n"));
            return 1;
        case UP_ERASE_NORMAL_CODE_CFM:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, 
                         ("BLK: DECT update erase normal code request is confirmed -> start data \n"));
            /* Einleitung des Updates bestätigen, Übertragung der Daten starten */
            Command[0] = 0x01;    /* Manu-Indication: subfunction 1, low byte */
            Command[1] = 0x00;    /* subfunction high byte */
            Command[2] = 0x00;    /* data struct length */
            E1_ManuIndication(6, 0, Command, 3);
            return 1;
        case UP_ERASE_NORMAL_CODE_REJ:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_ERROR, 
                         ("BLK: DECT update erase normal code request is rejected !!!\n"));
            return 1;
        case UP_PROGRAM_DATA_CFM:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT update data confirmation\n"));
            /* tx next data block */
            UpdateSendNext();
            return 1;
        case UP_PROGRAM_DATA_REJ:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_ERROR, ("BLK: DECT update data request is rejected !!!\n"));
            return 1;
        case UP_CHECK_CFM:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO,
                         ("BLK: DECT update check is confirmed -> set normal mode\n"));
            /* normal request absetzen */
            Command[0] = UP_NORMAL_REQ;
            BLK_DECTUpdateTx(Command, 1);
            return 1;
        case UP_CHECK_REJ:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_ERROR, ("BLK: DECT update check request is rejected !!!\n"));
            return 1;
        case UP_NORMAL_CFM:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO,
                         ("BLK: DECT update normal request is confirmed -> DECT reset\n"));
            Block_UpdateMode = FALSE;
            /* Indication zur Bestätigung des Update-Abschlusses */
            Command[0] = 0x03;    /* Manu-Indication: subfunction 2, low byte */
            Command[1] = 0x00;    /* subfunction high byte */
            Command[2] = 0x00;    /* data struct length */
            E1_ManuIndication(6, 0, Command, 3);
            Block_DECTRestartHardware();
            return 0;
        case UP_NORMAL_REJ:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_ERROR, ("BLK: DECT update normal request is rejected !!!\n"));
            return 1;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING, ("BLK: unknown update command, ignored!\n"));
            return 1;
    }

}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Rx vom Update-Endpoint verarbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_DECTUpdateStoreTx(unsigned char* Buffer, unsigned int Length)
{
    if (Block_DECTExists == FALSE)
    {
        return 3;
    }
    if (Block_UpdateMode == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING,
                     ("BLK: DECT update data: not in update mode, ignored!\n"));
        return 3;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO,
                 ("BLK: DECT update: next data received from CAPI, len=%d\n", Length));
    assert(Length <= 2048);
    memcpy(Block_UpdateData + 1, Buffer, Length);    /* vorne 1 Byte Platz lassen im Zielbuffer für das Kommandobyte */
    Block_UpdateDataBusy = TRUE;
    Block_UpdateRest = Length;
    Block_UpdateReadPos = 1;
    UpdateSendNext();
    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Start des Updates einleiten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DECTUpdateStart(void)
{
    unsigned char Command[1] = {UP_UPDATE_REQ};
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT update start -> send UPDATE request\n"));
    /* PCM-Takt wird vom Dect-Modul abgeleitet, daher den UBIK2 abschalten, damit letzterer nicht noch */
    /* bei fehlendem Takt mit Watchdog die Anlage resettet.                                            */
    FPGA_Deinit();
    Block_UpdateMode = TRUE;
    BLK_DECTUpdateTx(Command, 1);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ende des Updates signalisieren
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DECTUpdateFinish(void)
{
    unsigned char Command[1] = {UP_CHECK_REQ};
    if (Block_UpdateMode == FALSE)
    {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_WARNING,
                     ("BLK: DECT update finish: not in update mode, ignored!\n"));
        return;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT update finish -> send CHECK request\n"));
    BLK_DECTUpdateTx(Command, 1);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Rückgabe der DECT-Firmware-Version (per Indication)
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DECTGetFirmwareVersion(void)
{
    unsigned char Command[6];
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT update get firmware version: %02x.%02x.%02x\n",
                Block_DECTFirmwareVersion[0], Block_DECTFirmwareVersion[1], Block_DECTFirmwareVersion[2]));
    Command[0] = 0x04;    /* Manu-Indication: subfunction 1, low byte */
    Command[1] = 0x00;    /* subfunction high byte */
    Command[2] = 0x03;    /* data struct length */
    Command[3] = Block_DECTFirmwareVersion[0];    /* data */
    Command[4] = Block_DECTFirmwareVersion[1];    /* data */
    Command[5] = Block_DECTFirmwareVersion[2];    /* data */
    E1_ManuIndication(6, 0, Command, 6);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Einschalten von DECT
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DECTControlActivate(void)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT on"));
    /*--- Block_DECTControlDECTActive = TRUE; ---*/
    /* Solange das DECT "off" ist, hängt die DECT-FW im "WAIT_MODE" und schickt */
    /* jede Sekunde die WAIT_MODE-Startup-Message. Durch Umsetzen der           */
    /* Block_DECTControlDECTActive-Variable wird bei der nächsten Message die   */
    /* Startup-Sequenz normal fortgesetzt und DECT dadurch gestartet.           */
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Abschalten von DECT
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DECTControlDeactivate(void)
{
    D_PRINTF_BLK(DEBUG_SUBID_BLK_SPI, DEBUG_LEVEL_INFO, ("BLK: DECT off"));
    /*--- Block_DECTControlDECTActive = FALSE; ---*/
    /* Hardware-Reset durchführen. */
    /* Die anschließende Startup-Sequenz wird im WAIT_MODE unterbrochen */
    /* bis zum nächsten BLK_DECTControlActive.                          */
    /* Der Neustart wird von der SPI automatisch erkannt.               */
    /*--- Block_DECTRestartHardware(); ---*/
}
#endif   /* defined(DECT) */
