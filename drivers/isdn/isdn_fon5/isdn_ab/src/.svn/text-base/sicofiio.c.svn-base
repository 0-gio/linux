/****************************************************************************
 * sicofiio.c                                                               *                   
 * Ein und Ausgabe fuer SICOFI uC                                           * 
 ****************************************************************************
 * $Id: sicofiio.c 1.23 2005/01/28 14:34:45Z broesicke Draft $
 *
 * $Log: sicofiio.c $
 * Revision 1.23  2005/01/28 14:34:45Z  broesicke
 * NL: DTMF CLIP
 * Revision 1.22  2003/06/30 12:40:46Z  strevisany
 * Revision 1.21  2003/04/28 13:36:34Z  strevisany
 * - OHT CLIP jetzt mit SLIC_POWERDOWN_MODE
 * Revision 1.20  2003/04/01 09:22:19Z  jpluschke
 * - SwitchToInput(out); parameter vergessen
 * Revision 1.19  2003/03/06 18:21:55Z  strevisany
 * Revision 1.18  2002/11/26 15:53:34Z  strevisany
 * - V23 Init/Deinit nach Analogab
 * Revision 1.17  2001/09/18 16:22:40Z  strevisany
 * - NL Charge nun mit Polrev bis disconnect
 * Revision 1.16  2001/09/04 08:33:58Z  Strevisany
 * Revision 1.15  2001/08/15 11:42:36Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.14  2001/01/22 10:52:18Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.13  2001/01/16 10:40:03Z  Strevisany
 * Mithˆren bei Settimeslot (3PTY)
 * Revision 1.12  2001/01/04 13:47:30Z  Strevisany
 * Gebuehrenimpulse: 16kHz Impulse bei DUSLIC und nicht NL / Polrev bei NL
 * Revision 1.11  2000/11/27 09:30:43Z  Strevisany
 * Revision 1.10  2000/11/07 14:16:39Z  Strevisany
 * Revision 1.9  2000/11/07 13:44:19Z  Strevisany
 * DUSLIC Unterst¸tzung
 * Revision 1.8  2000/03/02 13:31:45Z  Strevisany
 * CLIP fuer GB und Time fuer alle V23-Versionen
 * Revision 1.7  2000/02/24 15:26:04Z  Strevisany
 * Allert Tone f¸r CLIP mit 'T'  bei SetDTMF dazu
 * Revision 1.6  1999/08/03 09:25:39Z  Strevisany
 * Revision 1.5  1999/06/09 14:37:24Z  Strevisany
 * Revision 1.4  1998/07/22 14:07:14  ooseven
 * _80188_ def's entfernt
 * Revision 1.3  1998/07/13 12:00:35  ooseven
 * Init Fehler bei abhehobenen Hoerer behoben
 * Revision 1.2  1998/06/11 15:11:07  ooseven
 * Versions ID's eingefuehrt
 ****************************************************************************/
#pragma warning(disable:4001)
#pragma function(_fmemcmp) /* no inline of _fmemcmp */
#include "ab_cpu.h"
#include "capidef.h"
#include "sicofiio.h"
#include "ssi_io.h"
#include "analogab.h"
#include "v23pcm.h"

#include <string.h>

#if defined(_USE_SICOFI_uC_)
#if (maxSlots != 4)
#error SICOFIIO.C only for 4 Slots implemented!!!
#endif

/*==========================================================================*/
#if defined(DEBUG) || !defined(NDEBUG)
    #define DebugSICOFI(a) DebugPrintf a
#else
    #define DebugSICOFI(a)
#endif
/*==========================================================================*/
#define XOPR3 ((BYTE)0x3b)
#define XOPR0 ((BYTE)0x38)

#define XOPR8 ((BYTE)0x3f)
#define SOP1R ((BYTE)0x35)
#define SOP2R ((BYTE)0x75)
#define SOP3R ((BYTE)0xb5)
#define SOP4R ((BYTE)0xf5)

#define SOP0R2 ((BYTE)0x32)

#define SICOFI_POWERDOWN    ((BYTE)0x00)
#define SICOFI_POWERUP      ((BYTE)0x31)
#define SICOFI_TG1ON        ((BYTE)0x50)
#define SICOFI_TG2ON        ((BYTE)0xa0)
#define SICOFI_PU_TG1ON     ((BYTE)(SICOFI_POWERUP | SICOFI_TG1ON))
#define SICOFI_PU_TG2ON     ((BYTE)(SICOFI_POWERUP | SICOFI_TG2ON))
#define SICOFI_PU_TG1TG2ON  ((BYTE)(SICOFI_POWERUP | SICOFI_TG1ON | SICOFI_TG2ON))

#define CR2_COTR            ((BYTE)0xe0)
#define CR2_TRANSMITOFFPCM  ((BYTE)0x40) // Transmit off  at PCM compresion
#define CR2_RECEIVEOFF4M    ((BYTE)0xa0) // Receive off at 4 MHz (POFI) CR2-Register
#define CR2_RECEIVEOFF64KHZ ((BYTE)0xc0) // Receive off at 64 KHz (IM) CR2-Register
#define CR2_NORMAL          ((BYTE)0x01) // CR2 - Register Normal
#define CR2_VOICEORTON      ((BYTE)0x00) // CR2 - Register Voice or Ton
#define CR2_LMR             ((BYTE)0x04) // CR2 - LM on

/*==========================================================================*/
/*==========================================================================*/
static BYTE SLICOHT[4] = {0x03,0x0c,0x30,0xc0};           /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICOHT[4] = {0x02,0x08,0x20,0x80};      /* SBx_0 & SBx_1 im XR1 Register */
static BYTE SLICOHTPOLR[4] = {0x03,0x0c,0x30,0xc0};           /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICOHTPOLR[4] = {0x03,0x0c,0x30,0xc0};      /* SBx_0 & SBx_1 im XR1 Register */
#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)
    static BYTE XSLICOHTPOLR1[4] = {0x01,0x04,0x10,0x40};     /* SBx_0 & SBx_1 im XR1 Register */
#endif /*#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)*/
static BYTE SLICRING[4] = {0x01,0x04,0x10,0x40};          /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICRING[4] = {0x02,0x08,0x20,0x80};     /* SBx_0 & SBx_1 im XR1 Register */
static BYTE SLICSTANDBY[4] = {0x01,0x04,0x10,0x40};       /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICSTANDBY[4] = {0x03,0x0c,0x30,0xc0};      /* SBx_0 & SBx_1 im XR1 Register */
static BYTE SLICACTIV[4] = {0x02,0x08,0x20,0x80};     /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICACTIV[4] = {0x00,0x00,0x00,0x00};        /* SBx_0 & SBx_1 im XR1 Register */
static BYTE SLICACTIVPOLR[4] = {0x02,0x08,0x20,0x80};     /* SOx_0 & SOx_1 im XR0 Register */
static BYTE XSLICACTIVPOLR[4] = {0x01,0x04,0x10,0x40};        /* SBx_0 & SBx_1 im XR1 Register */
static BYTE SLICMASK[4] = {0xfc,0xf3,0xcf,0x3f};          /* Maske fuer die Bits im XR0 und XR1 Register */

#define selectDTMF( a ) OutPortWord( PDATA0 , (InPortWord( PDATA0 ) & ~(DTMFBitMask)) | (a & DTMFBitMask) )
#define InportDTMF_SICOFI() (BYTE)((InPortByte(PDATA1)>>4) & 0x0f)
#ifdef _CPU_ED_
    static UWORD DTMFBit[4] = {0x0800,0x1000,0x2000,0x4000};  /* DTMF Chip Select Pin */
    static unsigned short DTMFBitMask = 0x7800;                                             /* DTMF Chip Select Pin Maske aller Pins */
    #define DTMFLEDBitMask 0x6000                                                           /* LED Pins f¸r Aladin1 */
    #define switchLED( a ) \
        if (!(DTMFBitMask & DTMFLEDBitMask)) { \
            OutPortWord( PDATA0, ((InPortWord( PDATA0 ) & (~DTMFLEDBitMask)) | ((((unsigned short)a) << 7) & DTMFLEDBitMask)) ); \
        } 
#else /*#ifdef _CPU_ED_*/
    static UWORD DTMFBit[4] = {0x1000,0x2000,0x4000,0x8000};  /* DTMF Chip Select Pin */
    #define DTMFBitMask 0xf000                                                              /* DTMF Chip Select Pin Maske aller Pins */
    #define switchLED( a )
#endif /*#ifdef _CPU_ED_*/

static BYTE DETBit[4] = {0x01,0x04,0x10,0x40};            /* SIx0 im XR0 Register */
static BYTE DTMFDETBit[4] = {0x02,0x08,0x20,0x80};        /* SIx1 im XR0 Register */
/*==========================================================================*/
static BYTE DTMF[maxSlots];

static BYTE XR0;
static BYTE XOPW0_3[5];
static BYTE SOPW0_1[maxSlots][3];
static BYTE SOPW2_5[maxSlots][5];

static char SOP2_5_Change[maxSlots];
static char XOP_Change;

static unsigned char RX_Slot[maxSlots];

static unsigned int SICOFI_State[maxSlots];
static unsigned char SLIC_Error_[maxSlots+1];
static unsigned char *SLIC_Error;
/*==========================================================================*/
#include "sicoef.h"

/****************************************************************************
 * Nur f¸r QVOX1
 ****************************************************************************/
#ifdef PTT_NL_RELAIS
    #define RELAIS1 ((unsigned int)0x0100)
    #define RELAIS2 ((unsigned int)0x0200)
    #define RELAIS3 ((unsigned int)0x0400)
    #define RELAIS4 ((unsigned int)0x2000)
    static unsigned int RINGRELAY[4] = {RELAIS1,RELAIS2,RELAIS3,RELAIS4}; /* Relaybits f¸r PDATA1 Register */

    #define RelaisXOFF(Slot) OutPortWord(PDATA1,InPortWord(PDATA1) | RINGRELAY[Slot])
    #define RelaisXON(Slot) OutPortWord(PDATA1,InPortWord(PDATA1) & (~RINGRELAY[Slot]))
#else
    #define RelaisXOFF(Slot)
    #define RelaisXON(Slot)
#endif
/*==========================================================================*/
#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)
void UBto24V(int Slot) { /*Polrev OHT aber Spannung auf 24V*/
    OutPortWord( I1CON,0x001f); /* Disable Int1, only level sens for version detect */
    if ((InPortByte(REQST) & 0x20)==0) { /*Alte Anlage (Int1 = 0) */
        XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICOHTPOLR1[Slot]);
        XOP_Change = TRUE;
    }
};
#endif /*#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)*/

/****************************************************************************
 * Sende Routine fuer SICOFI uC
 * Eingabe: daten = Adresse von Datenarray
 *          len = Laenge der Daten(incl. Befehl)
 ****************************************************************************/
static void Write_SICOFI(const BYTE _far *daten,int len)
{
    PORTWORD out;
  
    if (daten[0] & 0x20){ /* RW Bit = Write = 0 ? */
        return;
    };

    out=(PORTWORD)(ReadPort() & ~CS_SLI0);         /* CS0 SICOFI auf 0 */

    SelectSSI(out);
      
    while(len > 0)
    {
        WriteSSIByte(out, *daten);
        daten++;
        len--;
    };  
    DeselectSSI(out);  /* CS,DO,CLK ruecksetzen  */
};  

/****************************************************************************
 * Lesen Routine fuer SICOFI uC
 * Eingabe: befehl= Befehlsbyte an SICOFI uC
 * Eingabe: len= Datenbyteanzahl(ohne Ident.) vom SICOFI
 * Rueckgabe: poiner auf Array mit Ident (Datenlen = len+1)!!!!
 ****************************************************************************/
static BYTE *Read_SICOFI(BYTE befehl,int len)
{
    static BYTE sicofiout[9]; /* statisches Array fuer eingelesene daten */
    PORTWORD out;
    int byte;

    befehl =(BYTE) (befehl | 0x20);  /* RW Bit setzen */

    out=(PORTWORD)(ReadPort() & ~CS_SLI0);         /* CS0 SICOFI auf 0 */
    
    SelectSSI(out);

    WriteSSIByte(out, befehl);

    SwitchToInput(out);
    /* ab hier Einlesen der SICOFI daten                  */
    for (byte=0;(len >= 0); len--, byte++)  /* bei len ==0 wird nur Ident eingelesen */
    {
        sicofiout[byte] = ReadSSIByte(out);
    };

    DeselectSSI(out);  /* CS,DO,CLK ruecksetzen  */

    SwitchToOutput();
    return (BYTE *)(sicofiout); /* Rueckgabe der Addresse der */
                                 /* Daten vom SICOFI          */
                                 /* Byte[0]=ident. =%10000001 */
};  

/****************************************************************************
 * Initialisierung SICOFI                                                   * 
 ****************************************************************************/
int Init_SICOFI(void)
{

    BYTE *read;
    _COEF8 _far *Coef8PTR;
    _COEF4 _far *Coef4PTR;
    int initfail = 0;
    int Slot;
        
    if ((*(Read_SICOFI(0x20, 0)) != 0x81) || /* 1 Byte (Ident) lesen, Sicofi: COP-Read TH-Filter1/DUSLIC: Write Chip-softreset (ADR=100) */
        (*(Read_SICOFI(0x20, 0)) != 0x81)) { /* Sicherheitshalber nochmal Testen */
        return 0;                            /* kein Codec */
    }
    DebugSICOFI(("4 SICOFI_SlotsAvail\r\n"));

#ifdef _CPU_ED_
    if (*ClassAddrPtr == 0x28 /* ALADIN1 */) {
        DTMFBitMask &= ~DTMFLEDBitMask;
    };
#endif /*#ifdef _CPU_ED_*/

    /* Grundwerte fÅr SICOFI*/ 
#ifdef PTT_NL_RELAIS
    OutPortWord(PDATA1,InPortWord(PDATA1) | RELAIS1 | RELAIS2 | RELAIS3 | RELAIS4);
#endif

    Reset_SICOFI();
    Write_SICOFI(XOPW,sizeof XOPW); /* I/O Pins und PCM initialisieren */
    XOPW0_3[0] = (BYTE)((XOPW[0] & 0xf8) | 0x03);
    XOPW0_3[1] = (BYTE) (XOPW[5] & 0x0f);
    
    Write_SICOFI(XOPW0_3,2);      /* LED's an */
    switchLED(XOPW0_3[1]);

    SLIC_Error = &(SLIC_Error_[1]);
    /* Filterkoeffizienten fuer alle Kanaele*/
#if defined(QVOX1)
    Coef8PTR = &COEF8_NL;
    Coef4PTR = &COEF4_NL;
#else /*#if defined(QVOX1)*/
    if (*CountryAddrPtr == _COUNTRY_NL_) {
        Coef8PTR = &COEF8_NL;
        Coef4PTR = &COEF4_NL;
    } else {
        Coef8PTR = &COEF8;
        Coef4PTR = &COEF4;
    }
#endif /*#if defined(QVOX1)*/
    for (Slot = 0; Slot < 28; Slot++) {
        Write_SICOFI((*Coef8PTR)[Slot],sizeof (__COEF8));  /* Kanal 1-4 mit 8 Byte CoefRegs Initialisieren */
        read = Read_SICOFI((*Coef8PTR)[Slot][0], (sizeof (__COEF8))-1);
        if ( _fmemcmp((*Coef8PTR)[Slot]+1, read+1, (sizeof (__COEF8))-1) != 0) initfail++;
    };
    for (Slot = 0; Slot < 8; Slot++) {
        Write_SICOFI((*Coef4PTR)[Slot],sizeof (__COEF4));  /* Kanal 1-4 mit 4 Byte CoefRegs Initialisieren */
        read = Read_SICOFI((*Coef4PTR)[Slot][0], (sizeof (__COEF4))-1);
        if ( _fmemcmp((*Coef4PTR)[Slot]+1, read+1, (sizeof (__COEF4))-1) != 0) initfail++;
    };
    /* SOP-Register fuer alle Kanaele*/
    for (Slot = 0; Slot < 4; Slot++) {
        Write_SICOFI(SOP[Slot],sizeof (SOP[0]));  /* Kanal 1-4 Initialisieren */
        read = Read_SICOFI(SOP[Slot][0], (sizeof (SOP[0]))-1);
        read[4] = (BYTE)(read[4] & (~0x02));
        if ( _fmemcmp(SOP[Slot]+1, read+1, (sizeof (SOP[0]))-1) != 0) initfail++;
        SetDTMF_TGS_SICOFI(Slot, 0);
    };
    
    Write_SICOFI(XOPW, sizeof XOPW);  /* LED¥s aus */
    switchLED(XOPW[5]);

    read = Read_SICOFI(XOPR0, 1);

#ifdef _CPU_ED_
    if (/*(*ClassAddrPtr == 0x28 ) && */ /* eigentlich nur bei ALADIN1 notwendig */
        (read[1] & (DETBit[2] | DETBit[3]))
        ) {
        DTMFBitMask |= DTMFLEDBitMask;
    };
#endif /*#ifdef _CPU_ED_*/
    
    if (initfail) return 0;
    return 4; /* 4 Codec-Slots */
}
/****************************************************************************
 * Start SICOFI                                                   * 
 ****************************************************************************/
int Start_SICOFI(void)
{
    BYTE *read;
    int NoSLICS = 0;
    int Slot;
    read = Read_SICOFI(XOPR0, 1);

    XR0 = read[1] ;
    for(Slot = 0; Slot < maxSlots; Slot++) {
        SICOFI_State[Slot] = CODEC_POWERDOWN;
        DTMF[Slot] = 0;
        SOP2_5_Change[Slot] = 0;
        if ((XR0 & DETBit[Slot]) == 0) {
            NoSLICS |= (1<<Slot);
            SLIC_Error[Slot] = SLIC_ERROR_NOSLIC;
        } else {
            SLIC_Error[Slot] = SLIC_NOERROR;
        }
        SOPW0_1[Slot][0] = (BYTE) ((SOP[Slot][0] & 0xf8) | 0x01);
        SOPW0_1[Slot][1] = SOP[Slot][5];
        SOPW0_1[Slot][2] = SOP[Slot][6]; 
        SOPW2_5[Slot][0] = SOP[Slot][0];
        SOPW2_5[Slot][1] = SOP[Slot][1];
        SOPW2_5[Slot][2] = SOP[Slot][2]; 
        RX_Slot[Slot]    = SOP[Slot][2]; /* RXSlot wegen CLIP merken*/
        SOPW2_5[Slot][3] = SOP[Slot][3]; 
        SOPW2_5[Slot][4] = SOP[Slot][4];
        selectDTMF(DTMFBit[Slot]);  /* DTMF Slot enabled */
    }
    SLIC_Error_[0] = maxSlots;

    selectDTMF(0);  /* no DTMF enabled */
    XOP_Change = FALSE;
    XOPW0_3[0] = (BYTE)((XOPW[0] & 0xf8) | 0x03);
    XOPW0_3[1] = XOPW[5]; 
    XOPW0_3[2] = XOPW[6]; 
    XOPW0_3[3] = (BYTE)(XSLICSTANDBY[0] | XSLICSTANDBY[1] | XSLICSTANDBY[2] | XSLICSTANDBY[3]); 
    XOPW0_3[4] = (BYTE)(SLICSTANDBY[0] | SLICSTANDBY[1] | SLICSTANDBY[2] | SLICSTANDBY[3]);
    Write_SICOFI(XOPW0_3,sizeof XOPW0_3);
    read = Read_SICOFI(XOPR3,4);
    XR0 = read[4];
    read[0] = (BYTE)((XOPW[0] & 0xf8) | 0x04);
    read[1] = (BYTE)(XOPW[4] | 0x10); /* debounce 2 ms on erst jetzt, sonst wird Offhook waehrend start nicht erkannt */
    Write_SICOFI(read,2);

    return NoSLICS;    
};

/****************************************************************************
 ****************************************************************************/
unsigned char __far *GetSlicError_SICOFI(void) {
    return (unsigned char __far*)&(SLIC_Error_[0]);
}

/****************************************************************************
 * Reset SICOFI
 ****************************************************************************/
void Reset_SICOFI(void) {

    BYTE XOPW_R;
#ifdef PTT_NL_RELAIS
    OutPortWord(PDATA1,InPortWord(PDATA1) | RELAIS1 | RELAIS2 | RELAIS3 | RELAIS4);
#endif

    XOPW_R = (BYTE) (XOPW[0] | 0x80);
    Write_SICOFI(&XOPW_R,1);
    Write_SICOFI(XOPW,1);
}

/****************************************************************************
 ****************************************************************************/
unsigned int Handle_Ints_SICOFI(int PendingInt) {
    BYTE *read;
    BYTE ChangeXR0;
    unsigned int HOOKState = 0;
    int Slot;

    ChangeXR0 = XR0;
    if (PendingInt) {
        read = Read_SICOFI(XOPR3,4);
        XR0 = read[4];
    }
    else {
        read = Read_SICOFI(XOPR0,1);
        XR0 = read[1];
    }
    ChangeXR0 = (BYTE) ((XR0 ^ ChangeXR0) & XR0);

    for (Slot=0; Slot<maxSlots; Slot++) {
        if (ChangeXR0 & DTMFDETBit[Slot]) {
            selectDTMF(DTMFBit[Slot]);
            DTMF[Slot] = (InportDTMF_SICOFI());
            if (DTMF[Slot] == 0) DTMF[Slot] = 16;
            selectDTMF(0);
        }
        if ((XR0 & DETBit[Slot]) == 0) HOOKState |= (1<<Slot);

    }
    return HOOKState;
};

/****************************************************************************
 ****************************************************************************/
unsigned int GetLMR_SICOFI(int Slot, int DetectLevel) {
    if (DetectLevel != -1) {
        BYTE XOPW7[2];
        XOPW7[0] = 0x1f;
        XOPW7[1] = (BYTE)(1<<DetectLevel);
        Write_SICOFI(XOPW7,2);
    }
    return ((Read_SICOFI((BYTE)(SOP0R2 | (Slot<<6)),1)[1] & 0x02) != 0);
}

/****************************************************************************
 ****************************************************************************/
unsigned char GetDTMF_SICOFI(int Slot) {
    unsigned ret;
    ret = DTMF[Slot];
    DTMF[Slot] = 0;
    return (unsigned char)ret;
};

/****************************************************************************
 * Setzt die TG's auf entsprechende Freq's                                  *
 * 0 = Standart 425Hz/450Hz                                                 *
 ****************************************************************************/
int SetDTMF_TGS_SICOFI(int Slot, char DTMFTone) {

    BYTE TempData[5];

    SOPW0_1[Slot][1] = SICOFI_POWERUP;
    Write_SICOFI(SOPW0_1[Slot],2);

    switch (DTMFTone) {
    case '1':
    case '2':
    case '3':
    case 'A':
        _fmemcpy(TempData,TG1_DTMF[0],5);
        break;
    case '4':
    case '5':
    case '6':
    case 'B':
        _fmemcpy(TempData,TG1_DTMF[1],5);
        break;
    case '7':
    case '8':
    case '9':
    case 'C':
        _fmemcpy(TempData,TG1_DTMF[2],5);
        break;
    case '*':
    case '0':
    case '#':
    case 'D':
        _fmemcpy(TempData,TG1_DTMF[3],5);
        break;
    case 'T':
        _fmemcpy(TempData,TG1_2130,5);
        break;
    case 0:
    default:
        _fmemcpy(TempData,TG1_425,5);
        break;
    };
    TempData[0] = (BYTE) (TempData[0] | (BYTE) (Slot << 6));
    Write_SICOFI(TempData,5);
    switch (DTMFTone) {
    case '1':
    case '4':
    case '7':
    case '*':
        _fmemcpy(TempData,TG2_DTMF[0],5);
        break;
    case '2':
    case '5':
    case '8':
    case '0':
        _fmemcpy(TempData,TG2_DTMF[1],5);
        break;
    case '3':
    case '6':
    case '9':
    case '#':
        _fmemcpy(TempData,TG2_DTMF[2],5);
        break;
    case 'A':
    case 'B':
    case 'C':
    case 'D':
        _fmemcpy(TempData,TG2_DTMF[3],5);
        break;
    case 'T':
        _fmemcpy(TempData,TG2_2750,5);
        break;
    case 0:
    default:
        _fmemcpy(TempData,TG2_450,5);
        break;
    };
    TempData[0] = (BYTE) (TempData[0] | (BYTE) (Slot << 6));
    Write_SICOFI(TempData,5);

    if (DTMFTone != 0) {
        SOPW0_1[Slot][1] = SICOFI_PU_TG1TG2ON;
        Write_SICOFI(SOPW0_1[Slot],2);
    }
    return DTMF_DONE;
};

/****************************************************************************
 ****************************************************************************/
void ChangeState_SICOFI(int Slot, unsigned int NewState) {
    unsigned int change;
    if (((unsigned)Slot) < maxSlots) {
        if ((change = (SICOFI_State[Slot] ^ NewState)) != 0) {

            SICOFI_State[Slot] = NewState;
            DebugSICOFI(("\r\nSlot%d: %x ",Slot, NewState));

            if (change & (CODEC_POWERUP | CODEC_RING | CODEC_CLIP | CODEC_POLREV)) {
                DebugSICOFI(("SLIC_%s%s%s ",   ((NewState & CODEC_POWERUP) ? ((NewState & CODEC_RING) ? "RING" : "PU") :
                                               ((NewState & CODEC_RING) ? "RINGPAUSE" : "PD")),
                                               ((NewState & CODEC_CLIP) ? "_OHT" : ""),
                                               ((NewState & CODEC_POLREV) ? "_POLREV" : "")));
                if (NewState & CODEC_POWERUP) {
                    if (NewState & CODEC_RING) { /* Ring State */
                        /* Ring State with normal polarity */
                        /* Ring State with polarity reversed is not supported */
                        XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICRING[Slot]);
                        XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICRING[Slot]);
                        RelaisXON(Slot);
                    } else { /* Normal Powerup (Call State) */
                        RelaisXOFF(Slot);
                        if ((NewState & CODEC_POLREV) != 0) { /* polarity reversed if CODEC_POLREV */
                            XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICACTIVPOLR[Slot]);
                            XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICACTIVPOLR[Slot]);
                        } else { /* Powerup State with normal polarity */
                            XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICACTIV[Slot]);
                            XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICACTIV[Slot]);
                        }
                    }
                } else { /* OHT CLIP, Powerdown and Ring Pause State */
                    RelaisXOFF(Slot);
                    if (NewState & CODEC_POLREV) { /* PD or OHT CLIP with polarity reversed */
                        XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICOHTPOLR[Slot]);
                        XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICOHTPOLR[Slot]);
                    } else if (NewState & CODEC_CLIP) { /* OHT CLIP State with normal polarity */
                        XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICOHT[Slot]);
                        XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICOHT[Slot]);
                    } else { /* normal PD with normal polarity */ 
                        XOPW0_3[4] = (BYTE) ((XOPW0_3[4] & SLICMASK[Slot]) | SLICSTANDBY[Slot]);
                        XOPW0_3[3] = (BYTE) ((XOPW0_3[3] & SLICMASK[Slot]) | XSLICSTANDBY[Slot]);
                    }
                }
                XOP_Change = TRUE;
            }
    
            /************************************************************************
             xLOOP vor CODEC_POWERUP, da evt. CODEC_POWERUP ge‰ndert werden muss
             ************************************************************************/
            if (change & (CODEC_PCMLOOP | CODEC_TGLOOP)) {
                DebugSICOFI(("%s ",  ((NewState & CODEC_PCMLOOP) ? "PCMLOOP" : 
                                      (((NewState & CODEC_TGLOOP) ? "TGLOOP" : "LOOPOFF")))));
                if (NewState & CODEC_PCMLOOP) {
                    SOPW2_5[Slot][3] = (BYTE) (SOPW2_5[Slot][3] | 0xf0);    /* Digital Loop PCM */
                } else if (NewState & CODEC_TGLOOP) { /* bei RING hinter dem TG loopen */
                    SOPW2_5[Slot][3] = (BYTE) ((SOPW2_5[Slot][3] & 0x0f) | 0xd0 ) ; /* Digital Loop 64K on */
                } else { /* Umleitung zuende -> 'Aufraeumen' */
                    SOPW2_5[Slot][3] = (BYTE) (SOPW2_5[Slot][3] & 0x0f);    /* Digital Loop's off */
                }
                /* evt. PU/PD fuer SICOFI wird bei POWERUP gemacht */
                /* if (SOP2_5_Change[Slot] < 2) */ SOP2_5_Change[Slot] = 4; /* SOP + CR5 + CR4 + CR3 */
            }
    
            /************************************************************************
             ************************************************************************/
#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)
            if (change & (CODEC_CLIP | CODEC_V23)) {
                DebugSICOFI(("%s ",  ((NewState & CODEC_CLIP) ? (((NewState & CODEC_V23) ? "CLIP_V23" : "CLIP_DTMF")) :
                                                                "CLIPOFF")));
                if (NewState & CODEC_CLIP) {
                    if (NewState & CODEC_V23) {/* V23 CLIP */
                        SOPW2_5[Slot][3] = (BYTE) (SOPW2_5[Slot][3] & ~0x04 ); /*AGR off no -6,02 dB*/
                        SOPW2_5[Slot][2] = _V23_CLIP_SLOT_; /*mon1 chan*/
                    } else { /* DTMF CLIP */
                        SOPW2_5[Slot][3] = (BYTE) (SOPW2_5[Slot][3] | 0x04 ); /*AGR on -6,02 dB*/
                        SOPW2_5[Slot][2] = OFFTIMESLOT; /*Recieve off*/
                    }
                    SOPW2_5[Slot][4] = CR2_TRANSMITOFFPCM;
                } else { /* 'Aufraeumen' nach CLIP */
                    SOPW2_5[Slot][3] = (BYTE) (SOPW2_5[Slot][3] & ~0x04 ); /*AGR off no -6,02 dB*/
                    SOPW2_5[Slot][2] = RX_Slot[Slot]; /*alten RX Slot regenerieren */
                    change |= CODEC_RXOFF;    /* CR2 entsprechend RXOFF setzen */
                }
                SOP2_5_Change[Slot] = 5; /* SOP + CR5 + CR4 + CR3 + CR2 */
            };
#endif /*#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)*/
    
            /************************************************************************
             nach xLOOP behandlen, da dort evt. Bit CODEC_POWERUP im change
             veraendert wurde!
             ************************************************************************/
            if (change & (CODEC_POWERUP | CODEC_CLIP | CODEC_TG1ON | CODEC_TG2ON | CODEC_PCMLOOP | CODEC_TGLOOP | CODEC_LMR)) {
                DebugSICOFI(("%s%s%s ", ((NewState & CODEC_POWERUP) ? "PU" : "PD"),
                                        ((NewState & CODEC_TG1ON) ? "_TG1ON" : ""),
                                        ((NewState & CODEC_TG2ON) ? "_TG2ON" : "")));

                if ((change & CODEC_LMR) && (Slot & 0x01)) { /* Slot 0 (2) muss bei LMR von Slot 1 (3) PU geschalten werden */
                    SICOFI_State[Slot & ~0x01] |= CODEC_POWERUP;
                }
                if (NewState & (CODEC_POWERUP | CODEC_CLIP | CODEC_PCMLOOP | CODEC_TGLOOP | CODEC_LMR)) {
                    change |= (NewState & CODEC_RXOFF); /* CR2 evt. entsprechend RXOFF setzen */

                    SOPW0_1[Slot][1] = (BYTE)( SICOFI_POWERUP |
                                               ((NewState & CODEC_TG1ON) ? SICOFI_TG1ON : 0) |
                                               ((NewState & CODEC_TG2ON) ? SICOFI_TG2ON : 0)
                                               );
                } else {
                    /* Slot 0 (2) muss bei LMR von Slot 1 (3) PU geschalten werden */
                    SOPW0_1[Slot][1] = (BYTE)((SICOFI_State[Slot | 0x01] & CODEC_LMR) ? SICOFI_POWERUP : SICOFI_POWERDOWN);
                }
                Write_SICOFI(SOPW0_1[Slot], 2);
            }

            /************************************************************************
             RXOFF nach CLIP und POWERUP behandlen, da dort evt. Bit CODEC_RXOFF im change
             veraendert wurde!
             ************************************************************************/
            if (change & (CODEC_RXOFF | CODEC_LMR)) {
                if ((NewState & CODEC_CLIP) == 0) {
                    DebugSICOFI(("%s ", (((NewState & CODEC_RXOFF) == 0) ? ((NewState & CODEC_LMR) ? "RXON_LMR" : "RXON") :
                                        (((NewState & (CODEC_TG1ON | CODEC_TG2ON)) ? "RXOFF_V/T" : "RXOFF")))));
                    if (NewState & CODEC_RXOFF) {
                        if ((NewState & (CODEC_TG1ON | CODEC_TG2ON)) && (NewState & CODEC_PCMLOOP)) {
                            SOPW2_5[Slot][4] = CR2_VOICEORTON;
                        } else {
                            SOPW2_5[Slot][4] = CR2_RECEIVEOFF64KHZ;
                        }
                    } else {
                        /* Receive on & LMR on/off */
                        if (NewState & CODEC_LMR) {
                            SOPW2_5[Slot][3] = (BYTE)(SOPW2_5[Slot][3] | 0x08 ); /*AGX on +6,02 dB*/
                            SOPW2_5[Slot][4] = (BYTE)(CR2_LMR);
                        } else {
                            SOPW2_5[Slot][3] = (BYTE)(SOPW2_5[Slot][3] & ~0x08 ); /*AGX off no +6,02 dB*/
                            SOPW2_5[Slot][4] = (BYTE)(CR2_NORMAL);
                        }
                    }
                    SOP2_5_Change[Slot] = 5; /* SOP + CR5 + CR4 + CR3 + CR2 */
                }
            }

        } /* if ((change = (SICOFI_State[Slot] ^ NewState)) != 0) */
        /****************************************************************************
         ****************************************************************************/
        if (SOP2_5_Change[Slot]) {
            Write_SICOFI(SOPW2_5[Slot],SOP2_5_Change[Slot]);
            SOP2_5_Change[Slot] = 0;
        };
    
    } /* if (((unsigned)Slot) < maxSlots) */
    /****************************************************************************
     ****************************************************************************/
    if (XOP_Change) {
        Write_SICOFI(XOPW0_3,sizeof XOPW0_3);
        XOP_Change = FALSE;
        switchLED(XOPW0_3[1]);
    };

}

/****************************************************************************
 ****************************************************************************/
void Set_Timeslot_SICOFI(int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot) {
    X2_Timeslot=X2_Timeslot;
    
    if (X1_Timeslot != -1) {
        _disable();
        SOPW2_5[Slot][1] = (BYTE)X1_Timeslot;
        if (SOP2_5_Change[Slot] < 2) SOP2_5_Change[Slot] = 2 ; /* SOP + CR5 */
        _enable();
    };
    if (R1_Timeslot != -1) {
        RX_Slot[Slot] = (BYTE)R1_Timeslot; 
        _disable();
        if ((SICOFI_State[Slot] & CODEC_CLIP) == 0) {
            SOPW2_5[Slot][2] = R1_Timeslot;
            if (SOP2_5_Change[Slot] < 3) SOP2_5_Change[Slot] = 3 ; /* SOP + CR5 + CR4 */
        };
        if (R2_Timeslot != -1) {
            R2_Timeslot = (char)(R2_Timeslot ^ 0x80);
            if (((unsigned)R2_Timeslot) < (unsigned)maxSlots) {
                SOPW2_5[R2_Timeslot][2] = R1_Timeslot;
                if (SOP2_5_Change[R2_Timeslot] < 3) SOP2_5_Change[R2_Timeslot] = 3 ; /* SOP + CR5 + CR4 */
            }
        }
        _enable();
    };
};

/****************************************************************************
 * SetStatusLED_SICOFI
 ****************************************************************************/
void SetStatusLED_SICOFI(unsigned int StatusLED, char OnOff) {

    if (OnOff) {
        XOPW0_3[1] &= ~(StatusLED<<4);
    } else {
        XOPW0_3[1] |= (StatusLED<<4);
    }
    XOP_Change = TRUE;
};

#ifdef AnalogDEBUG
/****************************************************************************
 * Read and Print SICOF Register     
 ****************************************************************************/
char *ReadRegister_SICOFI(void)
{
    #define SICOFIRegLen 39
    BYTE *read;
    static char buffer[SICOFIRegLen+1];

    buffer[0] = SICOFIRegLen;
    *((int *)(&(buffer[1]))) = InportSICOFIINT();
    _disable();
    read=Read_SICOFI(XOPR8,8);
    _enable();
    _fmemcpy(&(buffer[3]),read,9);

    _disable();
    read=Read_SICOFI(SOP1R,6);
    _enable();
    _fmemcpy(&(buffer[12]),read,7);

    _disable();
    read=Read_SICOFI(SOP2R,6);
    _enable();
    _fmemcpy(&(buffer[19]),read,7);

    _disable();
    read=Read_SICOFI(SOP3R,6);
    _enable();
    _fmemcpy(&(buffer[26]),read,7);

    _disable();
    read=Read_SICOFI(SOP4R,6);
    _enable();
    _fmemcpy(&(buffer[33]),read,7);
                          
    return buffer;
};
#endif

#endif /*#if defined(_USE_SICOFI_uC_)*/
