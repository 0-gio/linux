/*---------------------------------------------------------------------------*\
 *
 * PEB3265 Implementierung
 *
 * $Id: peb3265.c 1.109 2007/02/23 08:57:02Z strevisany Exp $
 *
 * $Log: peb3265.c $
 * Revision 1.109  2007/02/23 08:57:02Z  strevisany
 * - Busyerkennung für Östereich und Spanien
 * - Klingelpause für D auf 7s wegenblöder Vst's
 * Revision 1.108  2006/10/17 13:09:19Z  strevisany
 * Revision 1.107  2006/07/27 06:10:29Z  strevisany
 * Revision 1.106  2005/05/19 06:46:07Z  strevisany
 * Revision 1.105  2005/03/14 14:01:53Z  strevisany
 * Revision 1.104  2005/03/14 12:57:43Z  strevisany
 * Revision 1.103  2005/03/14 12:49:27Z  strevisany
 * Revision 1.102  2005/03/07 10:20:45Z  strevisany
 * Revision 1.101  2005/03/04 12:47:42Z  strevisany
 * - POTS DTMF Ton/Pause von 50ms auf 70ms
 * - POTS DTMF-Pegel um 4db abgesenkt
 * Revision 1.100  2005/02/28 17:49:31Z  ugillieron
 * Revision 1.99  2005/02/25 12:11:27Z  strevisany
 * - POTS-CLIR nur fuer Deutschland
 * - POTS Bugfix: bei ausgehenden Verbindungen wird jetzt schon nach 300ms auf ein signal gehört
 * - Nach SendingComplete immer voll durchschalten
 * Revision 1.98  2005/02/24 13:47:23Z  strevisany
 * Revision 1.97  2005/02/14 09:37:58Z  strevisany
 * - EC immer an
 * Revision 1.96  2005/01/28 14:34:44Z  broesicke
 * NL: DTMF CLIP
 * Revision 1.95  2005/01/28 12:08:26Z  strevisany
 * - Bugfix: NoSlic-Port bleibt bis in alle Ewigkeit NoSlic, auch wenn der DuSlic mal spinnt
 * Revision 1.94  2005/01/20 13:16:58Z  strevisany
 * - POTS: CLIP-Erkennung komplett überarbeitet
 * - POTS: Ausgehende Verbindung wird schon nach 2. (früher3.) Ziffer connected
 * Revision 1.93  2005/01/14 12:55:29Z  strevisany
 * - BusyDetect bei POTS etwas besser (unepfindlicher)
 * Revision 1.92  2004/12/17 12:58:01Z  strevisany
 * - POTS OFFHOOK/ONHOOK/Dial-Timings relaxed
 * Revision 1.91  2004/10/22 13:32:34Z  strevisany
 * - 2. Geisterklingelfix
 * Revision 1.90  2004/10/21 13:51:20Z  strevisany
 * Revision 1.89  2004/10/21 12:45:15Z  strevisany
 * - Geisterklingelfix
 * Revision 1.88  2004/10/06 11:57:44Z  strevisany
 * - POTS gewählte DTMF nicht local zu hören
 * Revision 1.87  2004/09/24 09:26:12Z  strevisany
 * Revision 1.86  2004/09/22 09:22:51Z  strevisany
 * - Bei nicht diskreten SLIC's kein Spannungs-Ringtrip
 * Revision 1.85  2004/09/15 08:53:33Z  strevisany
 * - RingTrip bei Diskreten Slic's jetzt richtig
 * Revision 1.84  2004/09/13 15:26:09Z  strevisany
 * Revision 1.83  2004/09/13 12:41:14Z  strevisany
 * - RingTrip bei Diskreten SLIC's per Spannungsmessung IO4-IO3
 * Revision 1.82  2004/09/10 20:11:27Z  strevisany
 * - CLIP-Power-WA fuer Diskrete SLIC's nur bei ARM und Duslic
 * - POTS Klingel WA gegen Gleichtaktstörungen
 * Revision 1.81  2004/08/25 17:40:30Z  strevisany
 * - WA für  Klingel-WA für diskrete SLICS und Tarsis-C-CLIP-Problem
 * Revision 1.80  2004/08/20 11:13:22Z  strevisany
 * - Vorübergehender Hack gegen Pfeifen bei Diskreten SLIC's
 * Revision 1.79  2004/08/18 18:19:34Z  strevisany
 * - Anpassung an neueste Diskrete SLIC-Lsg.
 * Revision 1.78  2004/08/17 09:43:22Z  strevisany
 * Revision 1.77  2004/08/12 09:47:42Z  strevisany
 * - Clip Offhook und GB AlertTone schon einige ms früher mal kurz an, sonst gehts mit DuSlic irgend wie nicht sicher
 * Revision 1.76  2004/08/06 14:32:00Z  strevisany
 * Revision 1.75  2004/08/06 14:31:15Z  strevisany
 * - POTS komplett ueberarbeitet (Busy/Alert/CLIP detection)
 * Revision 1.74  2004/07/26 09:30:10Z  strevisany
 * Revision 1.73  2004/07/08 10:51:14Z  strevisany
 * Revision 1.72  2004/06/30 16:09:15Z  strevisany
 * Revision 1.71  2004/06/30 13:15:15Z  strevisany
 * - Diskrete Slic's jetzt ohne +6dB, dafuer Impedanz-match aus
 * Revision 1.70  2004/06/25 08:31:26Z  strevisany
 * - * oder # erhoehen signal ignore count um jeweil 2
 * Revision 1.69  2004/06/22 15:40:55Z  strevisany
 * - LEC bei linux mit 2100Hz detector 8ms aktiviert
 * Revision 1.68  2004/06/10 11:07:39Z  strevisany
 * Revision 1.67  2004/06/10 09:27:53Z  strevisany
 * Revision 1.66  2004/06/09 10:11:13Z  strevisany
 * Revision 1.65  2004/06/08 10:54:54Z  strevisany
 * - diskrete Slic's +6dB XGAIN
 * Revision 1.64  2004/06/07 12:50:34Z  ugillieron
 * Revision 1.63  2004/06/07 12:47:29Z  strevisany
 * Revision 1.61  2004/06/07 12:07:48Z  strevisany
 * Revision 1.59  2004/06/07 08:57:10Z  strevisany
 * Revision 1.58  2004/05/17 20:55:38Z  strevisany
 * Revision 1.57  2004/05/17 19:34:52Z  strevisany
 * Revision 1.56  2004/05/17 15:32:24Z  strevisany
 * Revision 1.55  2004/05/14 15:02:51Z  strevisany
 * Revision 1.54  2004/05/12 08:47:52Z  strevisany
 * Revision 1.53  2004/05/07 11:30:17Z  strevisany
 * Revision 1.52  2004/04/28 09:58:52Z  strevisany
 * - POTS-Slic dazu
 * Revision 1.51  2004/04/16 10:22:36Z  strevisany
 * Revision 1.50  2004/04/01 10:55:31Z  strevisany
 * Revision 1.49  2004/03/08 17:16:35Z  strevisany
 * Revision 1.48  2004/02/26 10:57:43Z  strevisany
 * Revision 1.47  2004/02/12 11:10:58Z  strevisany
 * Revision 1.46  2004/02/09 16:29:31Z  mpommerenke
 * Revision 1.45  2004/02/09 14:54:29Z  mpommerenke
 * Revision 1.44  2004/01/12 14:53:29Z  strevisany
 * - bei ARM wieder nur noch 500 Voltage_Test_Lopps
 * - WD-Trigger beim GetLM (StartDuslic)
 * Revision 1.43  2003/12/17 08:33:55Z  strevisany
 * - Umleitung über 3PTY,  wenn interner Slot dabei
 * Revision 1.42  2003/07/30 09:43:20Z  mpommerenke
 * Revision 1.41  2003/06/30 12:47:08Z  strevisany
 * - CLIP Offhook nacht ETS 300659-2 implementiert
 * Revision 1.40  2003/04/30 10:47:00Z  strevisany
 * Revision 1.39  2003/04/30 10:00:51Z  strevisany
 * Revision 1.38  2003/04/28 13:51:04Z  strevisany
 * - OHT CLIP jetzt mit SLIC_POWERDOWN_MODE
 * Revision 1.37  2003/04/16 15:09:19Z  strevisany
 * Revision 1.36  2003/04/10 11:13:55Z  strevisany
 * Revision 1.35  2003/04/04 14:07:54Z  strevisany
 * Revision 1.34  2003/04/04 09:07:27Z  strevisany
 * Revision 1.33  2003/04/03 22:05:16Z  strevisany
 * Revision 1.32  2003/04/03 17:37:48Z  strevisany
 * Revision 1.31  2003/03/07 14:24:22Z  strevisany
 * Revision 1.30  2003/03/06 18:22:29Z  strevisany
 * Revision 1.29  2002/12/03 12:25:08Z  strevisany
 * - kein Rauschen mehr bei Ruftongenerierung beim Umlegen
 * Revision 1.28  2002/11/26 16:01:35Z  strevisany
 * - V23 jetzt auch bei DuSlic von 'Hand'
 * Revision 1.27  2002/11/25 09:37:14Z  strevisany
 * Revision 1.26  2002/11/20 12:10:24Z  strevisany
 * - Workaround für BT-SP: Keine XSC's schalten!
 * Revision 1.25  2002/11/15 12:18:30Z  strevisany
 * Revision 1.24  2002/10/29 12:24:10Z  strevisany
 * Revision 1.23  2002/10/29 11:45:52Z  strevisany
 * Revision 1.22  2002/10/29 10:08:21Z  strevisany
 * Revision 1.21  2002/10/29 10:01:22Z  strevisany
 * Revision 1.20  2002/10/21 11:13:00Z  strevisany
 * Revision 1.19  2002/07/25 10:44:26Z  strevisany
 * Revision 1.18  2002/01/18 15:52:04Z  strevisany
 * Revision 1.17  2002/01/18 15:37:01Z  strevisany
 * - OVERTEMP-Problem gefixed
 * Revision 1.16  2001/10/25 12:22:23Z  strevisany
 * - Fix fuer Siemens Gigaset (Klingeln mit positiver Halbwelle beginnen)
 * - Fix fuer looptest bei sehr hochohmigen Telefonen
 * Revision 1.15  2001/10/22 15:17:43Z  strevisany
 * Revision 1.14  2001/10/16 16:32:28Z  strevisany
 * Revision 1.13  2001/09/19 16:55:58Z  strevisany
 * Revision 1.12  2001/09/18 16:22:40Z  strevisany
 * - NL Charge nun mit Polrev bis disconnect
 * Revision 1.11  2001/09/17 11:54:21Z  strevisany
 * Revision 1.10  2001/08/15 11:42:34Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.9  2001/01/22 10:13:17Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.8  2001/01/16 10:52:54Z  Strevisany
 * - interne 3PTY hinzugefügt
 * - 12KHz Geb.-Impuls fuer Oestereich
 * Revision 1.7  2001/01/04 13:47:29Z  Strevisany
 * Gebuehrenimpulse: 16kHz Impulse bei DUSLIC und nicht NL / Polrev bei NL
 * Revision 1.6  2000/12/08 14:48:18Z  Strevisany
 * - Koeffizienten fuer Oestereich und Frankreich dazu (inkl. 50Hz Klingeln)
 * Revision 1.5  2000/12/07 15:43:17Z  Strevisany
 * - fuer GB nur 80 Markbits
 * Revision 1.4  2000/11/27 09:33:54Z  Strevisany
 * - Initialisierung geaendert
 * - Syb´ncfail interupt nicht mehr aktivieren/behandeln
 * Revision 1.2  2000/11/16 11:49:11Z  Strevisany
 * Testfunktionen berichtigt
 * Revision 1.1  2000/11/07 13:37:47Z  Strevisany
 * Initial revision
\*---------------------------------------------------------------------------*/

#if defined(_M_I86)
#pragma warning(disable:4001)
#endif /*--- #if defined(_M_86) ---*/

#include "ab_cpu.h"
#include "ab_timer.h"
/*--- #include "monitor.h" ---*/

#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif

#include "capidef.h"
#include "analogab.h"
#include "peb3265.h"
#include "ssi_io.h"

/*==========================================================================*/
#if defined(_USE_DUSLIC_)
#if (maxSlots > 4)
#error PEB3265.C only for max. 4 Slots implemented!!!
#endif

/*==========================================================================*/
#if (defined(DEBUG) || !defined(NDEBUG)) && !defined(NO_ANALOG_DEBUG)
    #define DebugDUSLIC(a) DebugPrintf a
    #define InfoDUSLIC(a) DebugPrintf a
#else
    #define DebugDUSLIC(a)
    /*--- #define DebugDUSLIC(a) DebugPrintf a ---*/
    #if defined(__linux__)
        #define InfoDUSLIC(a) DebugPrintf a
/*--- #undef DebugPrintf ---*/
/*--- #include <linux/types.h> ---*/
/*--- #include <linux/kernel.h> ---*/
/*--- #include <linux/string.h> ---*/
/*--- extern int vsprintf( char *, const char *, ... ); ---*/
/*--- static void DebugPrintf( const char *String, ... ) { ---*/
    /*--- static char tmp_trc_buffer[128]; ---*/
    /*--- va_list marker; ---*/
    /*--- va_start(marker,String); ---*/
       /*--- SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, vsprintf(tmp_trc_buffer, String, marker)); ---*/
/*--- } ---*/
    #else
        /*--- #define InfoDUSLIC(a) DebugPrintf a ---*/
        #define InfoDUSLIC(a)
    #endif
#endif

#define _PFEIF_PROBLEM_
/*--- #if defined(__linux__) ---*/
    #define _ENABLE_EC_
/*--- #endif ---*/ /*--- #if defined(__linux__) ---*/
/*==========================================================================*/
/*==========================================================================*/
static unsigned int DUSLIC_State[maxSlots];
static unsigned char CS_ADRMask;
static unsigned int MaxCodecSlots = 0;
#if defined(_USE_POTS_)
static unsigned int FirstPotsCodecSlot = 0; 
static unsigned int MaxPotsCodecSlot = 0; 
static unsigned int POTS_LineState[maxSlots];
static char POTS_Map_Slot1[maxSlots];
static char POTS_Map_Slot2[maxSlots];
#endif /*--- #if defined(_USE_POTS_) ---*/
static unsigned int NoSLICSlots = (unsigned int)(-1);
static unsigned char SLIC_Error_[maxSlots+1];
static unsigned char DTMF_Value[maxSlots];
static unsigned char PCMR1_Change[maxSlots];
static unsigned char PCMX1_Change[maxSlots];
static unsigned char Activate_3Pty[maxSlots];
static unsigned int LED_Change;
#if defined(_USE_XSC_)
static char XSC_used_device[maxSlots]; /* wir nehmen mal an maximal maxSlots XSC's */
static char XSC_used_Slot1[maxSlots];
#if defined(_USE_POTS_)
static char XSC_used_Slot2[maxSlots];
#endif /*--- #if defined(_USE_POTS_) ---*/
static char XSC_PCMR[maxSlots];
static char XSC_PCMX[maxSlots];
static unsigned char XSC_PCMX_Change[maxSlots];
static unsigned int MaxUsableXSC = 0;
#endif /*#if defined(_USE_XSC_)*/
#if defined(_USE_DISCRET_SLIC_)
static int ringtoggle[maxSlots];
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
/*==========================================================================*/

#if defined(_M_I86)
#pragma data_seg("SICOFIDATA","FAR_DATA")
#endif /*--- #if defined(_M_I86) ---*/

#if !defined(ARM)
#pragma pack(1)
#endif /*--- #if !defined(ARM) ---*/
extern __packed struct _peb3265_sop SOP_Register_ROM;
__packed struct _peb3265_sop SOP_Register_ROM =
    #include "peb3265s.h"
;

extern __packed struct _peb3265_pop POP_Register_ROM;
__packed struct _peb3265_pop POP_Register_ROM =
    #include "peb3265p.h"
;

#if defined(_M_I86)
#pragma data_seg()
#endif /*--- #if defined(_M_I86) ---*/

extern __packed struct _peb3265_sop SOP_Register[maxSlots];
__packed struct _peb3265_sop SOP_Register[maxSlots];
extern __packed struct _peb3265_pop POP_Register[maxSlots];
__packed struct _peb3265_pop POP_Register[maxSlots];

#if !defined(ARM)
#pragma pack()
#endif /*--- #if !defined(ARM) ---*/

#include "peb3265c.h"

#if defined(_USE_XSC_)
static char GetNextXSC(int group) {
    int xsc;
    if (group == 0) { /* group > 0: POTS <-> NS loop over IOM */
    	xsc = group << 1;
    	if (xsc < (int)MaxUsableXSC) {
    	    if (XSC_used_device[xsc] == 0) {
    	        XSC_used_device[xsc] = TRUE; 
    	        return (char)xsc;
    	    }
    	    xsc++;
    	    if (XSC_used_device[xsc] == 0) {
    	        XSC_used_device[xsc] = TRUE; 
    	        return (char)xsc;
    	    }
    	}
	}
    return -1;
}

static void FreeXSC_Slot1(int Slot) {
    int xsc = XSC_used_Slot1[Slot];
    if (xsc >= 0) {
        XSC_used_Slot1[Slot] = -1;
        Analog_CPU_XSC_Off((char)xsc);
        XSC_used_device[xsc] = FALSE; 
    }
}

#if defined(_USE_POTS_)
static void FreeXSC_Slot2(int Slot) {
    int xsc = XSC_used_Slot2[Slot];
    if (xsc >= 0) {
        XSC_used_Slot2[Slot] = -1;
        Analog_CPU_XSC_Off((char)xsc);
        XSC_used_device[xsc] = FALSE; 
    }
}
#endif /*--- #if defined(_USE_POTS_) ---*/
#endif /*#if defined(_USE_XSC_)*/

/****************************************************************************
 * Sende Routine fuer DUSLIC
 * Eingabe: daten = Adresse von Datenarray
 * Eingabe: befehl = Befehlsbyte an DUSLIC
 * Eingabe: offset = offset zum Register im DUSLIC
 * Eingabe: len = Laenge der Daten(excl. Befehl und offset)
 ****************************************************************************/
static void Write_DUSLIC(const unsigned char _far *daten, unsigned char befehl, unsigned char offset, int len)
{
    PORTWORD out;
      
    befehl &= ~DUSLIC_READ; /* RW Bit = Write = 0 zur sicherheit */
    
    out=(PORTWORD)ReadPort(); 

    if (befehl & CS_ADRMask) {
        befehl &= ~CS_ADRMask; /* anderen CS benutzen ab dieser Addresse */
        out= (PORTWORD)(out & ~CS_SLI1);         /* CS1 DUSLIC auf 0          */
    } else {
        out= (PORTWORD)(out & ~CS_SLI0);         /* CS0 DUSLIC auf 0          */
    }
    
    SelectSSI(out);
    
    WriteSSIByte(out, befehl);

    if (len > 0) {
        WriteSSIByte(out, offset);
          
        while(len > 0)
        {
            WriteSSIByte(out, *daten);
            daten++;
            len--;
        };
    }

    DeselectSSI(out);  /* CS,DO,CLK ruecksetzen  */
}  
   
/****************************************************************************
 * Sende Routine fuer DUSLIC Commandows mit nur 1 Byte
 * Eingabe: befehl = Befehlsbyte an DUSLIC
 ****************************************************************************/
static void Write_DUSLIC_Command(unsigned char befehl)
{
    PORTWORD out;
      
    befehl &= ~DUSLIC_READ; /* RW Bit = Write = 0 zur sicherheit */
    
    out=(PORTWORD)ReadPort(); 

    if (befehl & CS_ADRMask) {
        befehl &= ~CS_ADRMask; /* anderen CS benutzen ab dieser Addresse */
        out= (PORTWORD)(out & ~CS_SLI1);         /* CS1 DUSLIC auf 0          */
    } else {
        out= (PORTWORD)(out & ~CS_SLI0);         /* CS0 DUSLIC auf 0          */
    }

    SelectSSI(out);
    
    WriteSSIByte(out, befehl);

    DeselectSSI(out);  /* CS,DO,CLK ruecksetzen  */
}  
   
/****************************************************************************
 * Lesen Routine fuer DUSLIC
 * Eingabe: befehl = Befehlsbyte an DUSLIC
 * Eingabe: offset = offset zum Register im DUSLIC
 * Eingabe: len = Datenbyteanzahl(ohne Ident.) vom DUSLIC
 * Rückgabe: poiner auf Array mit gelesenen Daten incl. Ident
 ****************************************************************************/
static unsigned char *Read_DUSLIC(unsigned char befehl, unsigned char offset, int len)
{
    static unsigned char DUSLICout[257]; /* statisches Array fuer eingelesene daten */
    PORTWORD out;
    int byte;
    
    befehl =(unsigned char) (befehl | DUSLIC_READ);  /* RW Bit setzen               */

    out=(PORTWORD)ReadPort(); 
    
    if (befehl & CS_ADRMask) {
        befehl &= ~CS_ADRMask; /* anderen CS benutzen ab dieser Addresse */
        out= (PORTWORD)(out & ~CS_SLI1);         /* CS1 DUSLIC auf 0          */
    } else {
        out= (PORTWORD)(out & ~CS_SLI0);         /* CS0 DUSLIC auf 0          */
    }
    
    SelectSSI(out);
    
    WriteSSIByte(out, befehl);

    if (len > 0) {
        WriteSSIByte(out, offset);

        SwitchToInput(out);
        /* ab hier Einlesen der DUSLIC daten                  */
        for (byte=0;(len >= 0); len--, byte++)
        {
            DUSLICout[byte] = ReadSSIByte(out);
        };
    }

    DeselectSSI(out);  /* CS,DO,CLK ruecksetzen  */

    SwitchToOutput();
    
    return (unsigned char *)(DUSLICout);  /* Rueckgabe der Addresse der */
                                 /* Daten vom DUSLIC          */
                                 /* Byte[0]= erstes Datenbyte */
}  

/****************************************************************************
 ****************************************************************************/
static int TestAvail_DUSLIC(void) {
    unsigned char *read;
    
    if (MaxCodecSlots == 0) {
    
        CS_ADRMask = (unsigned char)DUSLIC_ADR(maxSlots>>1); /* CS erst mal Aufteilen */

        /* Reset dauert vermutlich 1,5ms */
        for (MaxCodecSlots=0; MaxCodecSlots<1000; MaxCodecSlots++) { /* zur Sicherheit nur 1000 mal Durchlaufen */
            read = Read_DUSLIC(DUSLIC_SOP_READ(0), SOP_REVISION, 5);
            if ((read[1] != 0xff) && (read[1] != 0x00)) { /* warten bis REVISION != 0xff && != 0x00 */
                break;
            }
        }

#if 0
        read = Read_DUSLIC(DUSLIC_SOP_READ(maxSlots>>1), SOP_REVISION, 1);
        if (read[1] == 0xff) { /* Wenn 2. Duslic da -> sollte Byte==REVISON immer != 0xff sein */
            CS_ADRMask = 0x00;
        }
#endif

TestAgain:
        for (MaxCodecSlots = maxSlots-1; (int)MaxCodecSlots >= (int)0 ; MaxCodecSlots--) {
            unsigned char Data[2];
            Data[0] = (unsigned char)(0x50 | MaxCodecSlots);
            Data[1] = 0xAA;
            /* Schreiben auf Offsetregister, zum Testen, wieviele Slots da sind */
            Write_DUSLIC(Data, DUSLIC_SOP_WRITE(MaxCodecSlots), SOP_OFR1, 2);
        }
        for (MaxCodecSlots = 0; MaxCodecSlots < maxSlots; MaxCodecSlots++) {
            /* Lesen der Offsetregister, zum Testen, wieviele Slots da sind */
            read = Read_DUSLIC(DUSLIC_SOP_READ(MaxCodecSlots), SOP_OFR1, 2);
            if (read[0] != 0xff) { /* Fehler: es sollte unbedingt 0xff kommen unsonsten DUSLIC defekt */
                /*--- MaxCodecSlots = 0; ---*/
                break;
            }
            if ((read[1] != (unsigned char)(0x50 | MaxCodecSlots)) ||
                (read[2] != 0xAA)) break; 
                
        }
        switch (MaxCodecSlots) {
        case 0:
            break;
        case 1:
        case 2:
        case 4:
            if (CS_ADRMask == 0) {
                CS_ADRMask = (unsigned char)DUSLIC_ADR(MaxCodecSlots);
                goto TestAgain;
            }
            break;
        }
    }
    InfoDUSLIC(("%d DUSLIC_SlotsAvail\r\n", MaxCodecSlots));
    return MaxCodecSlots;
}

/****************************************************************************
 ****************************************************************************/
static unsigned short int Build_DUSLIC_CRAM_Chksum(unsigned char _far* cram_dat) {
    int cram_adr;
    unsigned short csum = 0;                                            // '&' means a concatenation, not the logic operation
    for (cram_adr = 0; cram_adr<160;cram_adr++) {                       // For (cram_adr = 0 to 159) do
        csum = (unsigned short)(                                        //     cram_dat = cram[cram_adr]
                 ((unsigned short)(csum<<1)) ^                          //     csum[14:0] = (csum[13:0] & ‘0’) xor
                 ((unsigned short)cram_dat[cram_adr]) ^                 //     (‘0000000’ & cram_dat[7:0]) xor
                 ((unsigned short)((csum & 0x4000) ? 0x0003 : 0x0000))  //     (‘0000000000000’ & csum[14] & csum[14])
               );                                                       //
    }                                                                   // End
    return (unsigned short int)(csum | 0x8000);                         // make 15 bits checksum + OK-Bit
}

/****************************************************************************
 * Init DUSLIC Pots
 ****************************************************************************/
#if defined(_USE_POTS_)
int Init_POTS_DUSLIC(void) {
    if (MaxPotsCodecSlot == 0) { 
        if (MaxCodecSlots == 0) {
            if (Init_DUSLIC() == 0) {
                return 0;
            }
        }
        if ((NoSLICSlots == (unsigned int)(-1))
#if defined(_USE_XSC_)
            && (MaxUsableXSC == 0)
#endif /*--- #if defined(_USE_XSC_) ---*/
            ) {
            Start_DUSLIC(); /* Startet Pots-Erkennung */
            Reset_DUSLIC();
        }
    }

    if (MaxPotsCodecSlot > FirstPotsCodecSlot) {
        unsigned int Slot;
        unsigned char *read;
        for (Slot = FirstPotsCodecSlot; Slot < MaxPotsCodecSlot; Slot++) {
            int i;
            unsigned char _far *coef;
            unsigned short int Chksum;

			POTS_LineState[Slot] = 0;
			
            /* Achtung Compilerfehler: (unsigned char _far *)(&SOP_Register_ROM) unbedingt casten, sonst wird falsch copiert */
            _fmemcpy((unsigned char _far *)(&(SOP_Register[Slot])), (unsigned char _far *)(&SOP_Register_ROM), sizeof(SOP_Register_ROM));
            
            /*--- SOP_Register[Slot].BCR1.Reg = (unsigned char)(0x00); ---*/
            /*--- SOP_Register[Slot].BCR2.Reg = (unsigned char)(0x20); ---*/

            SOP_Register[Slot].PCMX1.Reg = (unsigned char)(0x80 + Slot);
            SOP_Register[Slot].PCMX2.Reg = (unsigned char)(0x80 + Slot);
            SOP_Register[Slot].PCMX3.Reg = (unsigned char)(0x80 + maxSlots + Slot);
            SOP_Register[Slot].PCMX4.Reg = (unsigned char)(0x80 + (2*maxSlots) + Slot);
            SOP_Register[Slot].MASK.Reg = 0xff; /*--- mask all Int's ---*/
            SOP_Register[Slot].IOCTL1.Reg = 0x2d; /*--- IO2 input, enable only IO2 Int ---*/
            SOP_Register[Slot].IOCTL2.Reg = 0xdd; /*--- IO1/3/4 set to '1', IO1/3/4 output ---*/
            SOP_Register[Slot].IOCTL3.Reg = 0x00; /* 1/0,5 ms DUP*/
            SOP_Register[Slot].TSTR4.Bits.OPIM_AN = 1;
            SOP_Register[Slot].LMCR1.Bits.TEST_EN = 1;
            /* Achtung Compilerfehler: (unsigned char _far *)(&POP_Register_ROM) unbedingt casten, sonst wird falsch copiert */
            _fmemcpy((unsigned char _far *)(&(POP_Register[Slot])), (unsigned char _far *)(&POP_Register_ROM), sizeof(POP_Register_ROM));

            switch (*CountryAddrPtr) {
            default:
                coef = &(DUSLIC_German_POTS_coef[0]);
            }
            Write_DUSLIC(coef, DUSLIC_COP_WRITE(Slot), 0, sizeof(DUSLIC_German_POTS_coef));
            Chksum = Build_DUSLIC_CRAM_Chksum(coef);

            Write_DUSLIC(&(POP_Register[Slot].DTMF_LEV.Reg), DUSLIC_POP_WRITE(Slot), POP_DTMF_LEV, ((POP_UTD_ETIME - POP_DTMF_LEV) + 1));
            Write_DUSLIC(&(SOP_Register[Slot].MASK.Reg), DUSLIC_SOP_WRITE(Slot), SOP_MASK, ((SOP_TSTR5 - SOP_MASK) + 1));
            Write_DUSLIC_Command(DUSLIC_CIDD_PDH(Slot));
            for (i=0; i < 1000; i++) { /* zur Sicherheit nur 1000 mal Durchlaufen ca. 4 ms bei 8 MHz SPI-Takt */
                read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_CHKR1, 2);
                if ( (read[1] == (unsigned char)(Chksum >> 8)) &&
                     (read[2] == (unsigned char)(Chksum)) ) {
                     break;
                }
            }
            if (i >= 1000) {
                InfoDUSLIC(("Slot %d: ChecksumERROR %04x!=%02x%02x\r\n", Slot, Chksum,read[1],read[2]));
                MaxPotsCodecSlot = Slot;
                break;
            }

            InfoDUSLIC(("Slot %d: used as POTS_SLIC\r\n", Slot));
        }
    }
    return (MaxPotsCodecSlot - FirstPotsCodecSlot);
}

/****************************************************************************
 ****************************************************************************/
void Set_POTS_Timeslot_DUSLIC(int Slot, char R1_Timeslot, char X1_Timeslot) {
    Slot += FirstPotsCodecSlot;
    if (((unsigned)Slot) < MaxPotsCodecSlot) {
		if (OFFTIMESLOT == X1_Timeslot) X1_Timeslot = (unsigned char)(0x80 + Slot);
        DebugDUSLIC(("\r\nPOTS_Slot%d (Time: %d): SetTimeSlot rx %#02x -> %#02x; tx %#02x -> %#02x\r\n", Slot, clock(), SOP_Register[Slot].PCMR1.Reg, (unsigned char)R1_Timeslot, SOP_Register[Slot].PCMX1.Reg, (unsigned char)X1_Timeslot));
        if (R1_Timeslot != -1) {
            SOP_Register[Slot].PCMR1.Reg = R1_Timeslot;
            SOP_Register[Slot].PCMR2.Reg = R1_Timeslot;
            PCMR1_Change[Slot] = 1;
        }
        if (X1_Timeslot != -1) {
            SOP_Register[Slot].PCMX1.Reg = X1_Timeslot;
            SOP_Register[Slot].PCMX2.Reg = X1_Timeslot;
			PCMX1_Change[Slot] = 1;
        }
    }
}

/****************************************************************************
 ****************************************************************************/
#define POTS_VOICE_CALLINGTONE_LEVEL 2 /* Pegel für Sprach/Rufton Erkennung */
#define POTS_DIALTONE_LEVEL 3  /* Pegel nur für Waehlton Erkennung */
#define POTS_BUSYTONE_LEVEL 4  /* Pegel nur für Waehl-/Bestetztton Erkennung */
void Set_POTS_Line_DUSLIC(int Slot, int Linestate) {
    Slot += FirstPotsCodecSlot;
    if (((unsigned)Slot) >= MaxPotsCodecSlot) return;
	DebugDUSLIC(("\r\nPOTS_Slot%d (Time: %d): SetLine %#02x\r\n", Slot, clock(), Linestate));
    switch (Linestate) {
    case 0: /* ON-Hook */
        if ((SOP_Register[Slot].IOCTL2.Bits.IO_DD & 0x0c) != 0x0c) {
            SOP_Register[Slot].IOCTL2.Bits.IO_DD |= 0x0c;
            Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
            SOP_Register[Slot].LMCR1.Bits.LM_EN = 0;
            Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 1);
			SetDTMF_TGS_DUSLIC(Slot, 0); /* DTMF aus */
			if (SOP_Register[Slot].BCR3.Bits.PCMX_EN == 0) {
				SOP_Register[Slot].BCR3.Bits.PCMX_EN = 1;
				Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
			}
            Write_DUSLIC_Command(DUSLIC_CIDD_PDRx(Slot));
        }
		return;
	case 1: /* ON-Hook CLIP-Erkennung */
		SOP_Register[Slot].IOCTL2.Bits.IO_DD &= ~0x08;
		SOP_Register[Slot].IOCTL2.Bits.IO_DD |= 0x04;
        Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
        Write_DUSLIC_Command(DUSLIC_CIDD_ACTIVE(Slot));
		return;
	case 2: /* OFF-Hook Req */
		SOP_Register[Slot].IOCTL2.Bits.IO_DD &= ~0x0c;
		Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
		Write_DUSLIC_Command(DUSLIC_CIDD_ACTIVE(Slot));
		SOP_Register[Slot].LMCR1.Bits.LM_EN = 1;
		SOP_Register[Slot].LMCR1.Bits.LM_THM = 1;
		SOP_Register[Slot].LMCR1.Bits.LM_MASK = 1;
		SOP_Register[Slot].LMCR1.Bits.LM_ONCE = 0;
		SOP_Register[Slot].LMCR2.Bits.LM_SEL = 0;
		SOP_Register[Slot].LMCR2.Bits.LM_FILT = 0;
		Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 2);
		GetLMR_DUSLIC(Slot, POTS_VOICE_CALLINGTONE_LEVEL); /* Pegel für Sprach/Rufton Erkennung */
		return;
	case 3: /* OFF-Hook outgoing */
		/* Pegel für DTMF senden -4dB */
		Write_DUSLIC(DUSLIC_German_AR_DTMF_coef, DUSLIC_COP_WRITE(Slot), COP_AR, sizeof(DUSLIC_German_AR_DTMF_coef));
		return;
	case 4: /* OFF-Hook outgoing TX-OFF */
		if (SOP_Register[Slot].BCR3.Bits.PCMX_EN != 0) {
			SOP_Register[Slot].BCR3.Bits.PCMX_EN = 0;
			Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
		}
		return;
	case 5: /* OFF-Hook outgoing TX-ON */
		if (SOP_Register[Slot].BCR3.Bits.PCMX_EN == 0) {
			SOP_Register[Slot].BCR3.Bits.PCMX_EN = 1;
			Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
		}
		return;
	case 6: /* OFF-Hook incomming */
		GetLMR_DUSLIC(Slot, POTS_DIALTONE_LEVEL); /* Pegel nur für Waehlton Erkennung hoch */
		return;
	case 7: /* Connected */
		/* Sende Pegel wieder normal */
		if (SOP_Register[Slot].BCR3.Bits.PCMX_EN == 0) {
			SOP_Register[Slot].BCR3.Bits.PCMX_EN = 1;
			Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
		}
		Write_DUSLIC(&DUSLIC_German_POTS_coef[COP_AR], DUSLIC_COP_WRITE(Slot), COP_AR, sizeof(DUSLIC_German_AR_DTMF_coef));
		GetLMR_DUSLIC(Slot, POTS_BUSYTONE_LEVEL); /* Pegel nur für Busy Erkennung hoch */
		return;
    }
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 * Init DUSLIC
 ****************************************************************************/
int Init_DUSLIC(void) {

    unsigned int Slot;
    unsigned short int Chksum;

    if (TestAvail_DUSLIC() == 0) return 0;

    Reset_DUSLIC();
    
    Analog_CPU_LED(0x00); /* LED's an */
    for (Slot = 0; Slot < MaxCodecSlots; Slot++) {
        /* Achtung Compilerfehler: (unsigned char _far *)(&SOP_Register_ROM) unbedingt casten, sonst wird falsch copiert */
        _fmemcpy((unsigned char _far *)(&(SOP_Register[Slot])), (unsigned char _far *)(&SOP_Register_ROM), sizeof(SOP_Register_ROM));
        SOP_Register[Slot].PCMX1.Reg = (unsigned char)(0x80 + Slot);
        SOP_Register[Slot].PCMX2.Reg = (unsigned char)(0x80 + Slot);
        SOP_Register[Slot].PCMX3.Reg = (unsigned char)(0x80 + maxSlots + Slot);
        SOP_Register[Slot].PCMX4.Reg = (unsigned char)(0x80 + (2*maxSlots) + Slot);
        /* Achtung Compilerfehler: (unsigned char _far *)(&POP_Register_ROM) unbedingt casten, sonst wird falsch copiert */
        _fmemcpy((unsigned char _far *)(&(POP_Register[Slot])), (unsigned char _far *)(&POP_Register_ROM), sizeof(POP_Register_ROM));
    }

    for (Slot = 0; Slot < MaxCodecSlots; Slot++) {
        int i;
        unsigned char _far *coef;
        unsigned char *read;
        switch (*CountryAddrPtr) {
        case _COUNTRY_NL_:
            coef = &(DUSLIC_Nl_coef[0]);
            break;
        case _COUNTRY_OEST_:
            coef = &(DUSLIC_OEST_coef[0]);
            SOP_Register[Slot].BCR2.Bits.TTX_12K = 1;
            break;
        case _COUNTRY_FR_:
            coef = &(DUSLIC_FR_coef[0]);
            break;
        default:
            coef = &(DUSLIC_German_coef[0]);
        }
        Write_DUSLIC(coef, DUSLIC_COP_WRITE(Slot), 0, sizeof(DUSLIC_German_coef));
        Chksum = Build_DUSLIC_CRAM_Chksum(coef);
        /*--- Fix für Siemens Gigaset 4010: Klingeln mit positiver Halwelle beginnen (deutlicher Triggerpunkt) ---*/
        SOP_Register[Slot].XCR.Bits. ASYNCH_R = 1; /* Ausschalten des Rufsignales nicht bei Nulldurchgang, wegen Polarity-Reversal */

        Write_DUSLIC(&(POP_Register[Slot].DTMF_LEV.Reg), DUSLIC_POP_WRITE(Slot), POP_DTMF_LEV, ((POP_UTD_ETIME - POP_DTMF_LEV) + 1));
        Write_DUSLIC(&(SOP_Register[Slot].MASK.Reg), DUSLIC_SOP_WRITE(Slot), SOP_MASK, ((SOP_TSTR5 - SOP_MASK) + 1));
        Write_DUSLIC_Command(DUSLIC_CIDD_PDH(Slot));
        for (i=0; i < 1000; i++) { /* zur Sicherheit nur 1000 mal Durchlaufen ca. 4 ms bei 8 MHz SPI-Takt */
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_CHKR1, 2);
            if ( (read[1] == (unsigned char)(Chksum >> 8)) &&
                 (read[2] == (unsigned char)(Chksum)) ) {
                 break;
            }
        }
        if (i >= 1000) {
            InfoDUSLIC(("Slot %d: ChecksumERROR %04x!=%02x%02x\r\n", Slot, Chksum,read[1],read[2]));
            MaxCodecSlots = 0;
            return (int)MaxCodecSlots;
        }
    }
    
    Write_DUSLIC(&(SOP_Register[0].PCMC1.Reg), DUSLIC_SOP_WRITE(0), SOP_PCMC1, 2);
    if ((CS_ADRMask != 0x00) && (MaxCodecSlots > (unsigned int)(CS_ADRMask>>DUSLIC_ADR_SHIFT))) {
        Write_DUSLIC(&(SOP_Register[CS_ADRMask>>DUSLIC_ADR_SHIFT].PCMC1.Reg), DUSLIC_SOP_WRITE(CS_ADRMask>>DUSLIC_ADR_SHIFT), SOP_PCMC1, 2);
    }

    LED_Change = 0xff;
    Analog_CPU_LED(LED_Change); /* LED's aus */
    return (int)MaxCodecSlots;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_USE_DISCRET_SLIC_) && defined(ARM)
int CLIPPowerWA_DUSLIC(int Slot) {
    if ((MaxCodecSlots == 2) &&   /* nur bei 2 Ports SW-Workaround */ 
        (SOP_Register[Slot].BCR4.Bits.TH_DIS == 1)) return TRUE; 
    return FALSE;
}
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(ARM) ---*/

/****************************************************************************
 * GetLM
 * Zwischen Ausschalten und wieder Anschalten muessen  x ms liegen, sonst wird das nicht registriert 
 * deshalb warten bis sich ergebnisregister aendert
 ****************************************************************************/
#if defined(BLKFN) || defined(__linux__)
    #define TEST_VOLTAGE_LOOPS 5000
#else
    #define TEST_VOLTAGE_LOOPS 500
#endif
#define TEST_GOUNDKEY_LOOPS 500
unsigned char *GetLM(unsigned int Slot, unsigned int Value, int UseRect, unsigned char RingOffset, unsigned char LMSource) {
    int i;
    unsigned char *read = 0; /*--- wegen dem compiler ---*/
    unsigned short int tmpdata;
    Watchdog_Retrigger();

    if (SOP_Register[Slot].LMCR1.Bits.LM_EN != 0) {
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
        memcpy(&tmpdata, &(read[1]),2);
        i = 0;
    } else {
        i = TEST_VOLTAGE_LOOPS;
    }
    SOP_Register[Slot].LMCR1.Bits.LM_ONCE = 0;
    SOP_Register[Slot].LMCR1.Bits.LM_EN = 0;   /* stop integrieren */
    SOP_Register[Slot].LMCR2.Bits.LM_RECT = (unsigned char)(UseRect ? 1 : 0);   /* gleichrichter an/aus */
    SOP_Register[Slot].LMCR2.Bits.LM_SEL = (unsigned char)(LMSource & 0x0f); /* 0x05 IT, 0x0b IO4 */
    SOP_Register[Slot].LMCR3.Bits.RNG_OFFSET = (unsigned char)(RingOffset & 0x03); /* 0,1 == RO1(15V), 2 == RO2(30V), 3 == RO3(60V) einstellen */
    Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 3);
    for (; i < TEST_VOLTAGE_LOOPS; i++) {
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
        if (memcmp(&tmpdata, &(read[1]),2) != 0) { /* LM stooped */
            InfoDUSLIC(("\r\nSlot%d LMstopped 0x%x 0x%x (%d) ", Slot, read[1], read[2], i));
            break;
        }
    }
    if (Value == 0) {
        SOP_Register[Slot].LMCR1.Bits.LM_ONCE = 1; /* nur einmal integrieren */
        SOP_Register[Slot].LMCR1.Bits.LM_EN = 1;   /* start integrieren */
        Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 1);
        for (i=0; i < TEST_VOLTAGE_LOOPS; i++) {
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
            if ((read[2] & SOP_INTREG2_LM_OK) == 0) { /* LM OFF */
                Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
                break;
            }
            Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
        }
        for (i=0; i < TEST_VOLTAGE_LOOPS; i++) {
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
            if (read[2] & SOP_INTREG2_LM_OK) { /* LM OK */
                Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
                break;
            }
            Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
        }
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
        InfoDUSLIC(("\r\nSlot%d LM_INT=0x%x 0x%x (%d) ", Slot, read[1], read[2], i));
    } else {
        for (i=0; i < TEST_VOLTAGE_LOOPS; i++) {
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
            if ( (((char)read[1]) <= (char)Value) &&
                 (((char)read[1]) >= (char)(Value >> 8)) ) {
                break;
            }
        }
        InfoDUSLIC(("\r\nSlot%d LM=0x%x 0x%x (%d) ", Slot, read[1], read[2], i));
    }
    return &read[1];
}

/****************************************************************************
 * Start DUSLIC
 ****************************************************************************/
int Start_DUSLIC(void) {

    unsigned int Slot;
    unsigned char *read;
    unsigned char *SLIC_Error = &(SLIC_Error_[1]);

    NoSLICSlots = (unsigned int)(-1);
    
    for (Slot = 0; Slot < MaxCodecSlots; Slot++) {
        int i;
        DTMF_Value[Slot] = 0;
        DUSLIC_State[Slot] = CODEC_POWERDOWN;
        PCMR1_Change[Slot] = 0;
        PCMX1_Change[Slot] = 0;
        Activate_3Pty[Slot] = 0;
#if defined(_USE_POTS_)
		POTS_LineState[Slot] = 0;
        POTS_Map_Slot1[Slot] = -1;
        POTS_Map_Slot2[Slot] = -1;
#endif /*--- #if defined(_USE_POTS_) ---*/

        /* SLIC to Active VHR & VBAT1 with Tip High imp. */
        /* RING auf -15V, TIP HIMP */
        SLIC_Error[Slot] = SLIC_NOERROR;
        SOP_Register[Slot].BCR1.Bits.HIT = 1;
        SOP_Register[Slot].BCR1.Bits.HIR = 1;
        SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
        SOP_Register[Slot].BCR2.Bits.PDOT_DIS = 1;
        Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 2);

        Write_DUSLIC_Command(DUSLIC_CIDD_ACTIVE(Slot));
        for (i=0; i < TEST_GOUNDKEY_LOOPS; i++) { /* 500 mal Durchlaufen ca. 5,3 ms bei 8 MHz SPI-Takt */
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
            Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
            Watchdog_Retrigger();
        }
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
        if (read[1] & SOP_INTREG1_GNDK) { /* IL nach Masse oder VCC */
            SLIC_Error[Slot] = SLIC_ERROR_NOSLIC;
            InfoDUSLIC(("\r\nSlot%d Found %s_SLIC ", Slot, (((read[1] & SOP_INTREG1_HOOK)) ? "NO" : "POTS")));
#if defined(_USE_POTS_)
            if (!(read[1] & SOP_INTREG1_HOOK)) {
                /* wenn IT nach VCC und IL Eingang nach Masse gezogen wird -> POTS Slic vorhanden */
                SLIC_Error[Slot] = (SLIC_ERROR_NOCODEC | SLIC_ERROR_NOSLIC);
                if (MaxPotsCodecSlot == 0) {
                    FirstPotsCodecSlot = Slot; 
                    MaxPotsCodecSlot = MaxCodecSlots;
                }
            } else { /* wenn IT und IL Eingang nach Masse gezogen wird -> Kein Slic vorhanden */
                if ((Slot > FirstPotsCodecSlot) &&
                    (MaxPotsCodecSlot > FirstPotsCodecSlot)) MaxPotsCodecSlot = Slot;
            }
#endif /*--- #if defined(_USE_POTS_) ---*/
            Write_DUSLIC_Command(DUSLIC_CIDD_PDH(Slot));
        } else {
#if defined(_USE_DISCRET_SLIC_)
            SOP_Register[Slot].IOCTL2.Bits.IO_OEN = 0x03; /*--- IO1/2 set to output ---*/
            SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x00; /* IO1/2 auf low/low, normalpol a=GND b=GND bei diskreten Slic's */
            Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
            Write_DUSLIC_Command(DUSLIC_CIDD_RINGPAUSE(Slot));
            GetLM(Slot, 0, TRUE, 0x02, 0x09); /* wegen sporadischen Fehlern erste Messung 2 mal */
            read = GetLM(Slot, 0, TRUE, 0x02, 0x09); /* RO2(15V), IL messen, sollte 0 sein  */
            if (read[0] >= 0x20) {
                /* 0x7fff ist Vollausschlag ab ca. 20mA */
                /* ab 0x20(ca. 5mA) als Fehlerstrom werten */
                SLIC_Error[Slot] = SLIC_ERROR_RING_HIGHVOLTAGE | SLIC_ERROR_TIP_HIGHVOLTAGE;
                InfoDUSLIC(("RING_TIP_HIGHVOLTAGE "));
            } else {
#if defined(_USE_DISCRET_SLIC_)
                SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x03; /* IO1/2 auf high/high, a=VBAT b=VBAT bei diskreten Slic's */
                Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                read = GetLM(Slot, 0x80F5, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */
                if (((char)read[0]) <= (char)0xF5) { /* ca. 21V wollen wir sehen */
                    /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                    /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                    /* 0xF5 <= 21,4V; 0xF6 <= 19,6V; 0xF7 <= 17,8V; */
                    InfoDUSLIC(("Found DISCRETE_SLIC (VBATL=%dV)", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                    InitRingPWM();
                    read = Read_DUSLIC(DUSLIC_COP_READ(Slot), 0x8B, 2); /* Hook Threshold Ring  auf 80mA */
                    read[1] = (unsigned char)(0x07);                    /* 0x07 */
                    read[2] = (unsigned char)((read[2] & 0x0f) | 0x00); /* 0x.0 */
                    Write_DUSLIC(read + 1, DUSLIC_COP_WRITE(Slot), 0x8B, 2);
                    SOP_Register[Slot].TSTR4.Bits.OPIM_AN = 1; /* impedanz match aus */
                    SOP_Register[Slot].TSTR4.Bits.OPIM_4M = 1;
                    SOP_Register[Slot].LMCR1.Bits.TEST_EN = 1;
                    SOP_Register[Slot].BCR4.Bits.TH_DIS = 1;
                    SOP_Register[Slot].BCR4.Bits.IM_DIS = 1;
                    SOP_Register[Slot].BCR1.Bits.HIR = 1; /* Rinleitung aus lassen, falls doch echter SLIC */
                    SOP_Register[Slot].BCR1.Bits.HIT = 0;
                    SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
            		SOP_Register[Slot].IOCTL1.Reg = 0x3F; /*--- IO1/2 input, ints masked---*/
            		Write_DUSLIC(&(SOP_Register[Slot].IOCTL1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL1, 1);
                    Write_DUSLIC(&(SOP_Register[Slot].TSTR4.Reg), DUSLIC_SOP_WRITE(Slot), SOP_TSTR4, 1);
                    Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 1);
                    Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 4);
                    read = GetLM(Slot, 0x80ea, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */
                    if (((char)read[0]) <= (char)0xea) { /* ca. 40V wollen wir sehen */
                        /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                        /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                        /* 0xea <= 40,3V; 0xeb <= 39,5V; */
                        InfoDUSLIC(("VBATH=%dV)", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                    } else {
                        SLIC_Error[Slot] |= (SLIC_ERROR_TIP_VOLTAGETOLOW | SLIC_ERROR_RING_VOLTAGETOLOW);
                        InfoDUSLIC(("VBATH=%dV TO LOW)", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                    }

                    SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x00; /* IO1/2 auf low/low, a=GND b=GND bei diskreten Slic's */
                    Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                    read = GetLM(Slot, 0xfe01, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */
                    InfoDUSLIC(("TIP0V=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                    if ((((char)read[0]) > (char)0x01) || (((char)read[0]) < (char)((unsigned int)0xfe))) {
                        /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                        /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                        /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                        SLIC_Error[Slot] |= SLIC_ERROR_TIP_HIGHVOLTAGE;
                        InfoDUSLIC(("TIP_HIGHVOLTAGE "));
                    } else {
                        SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x01; /* IO1/2 auf high/low, normalpol a=GND b=VBAT bei diskreten Slic's */
                        Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                        read = GetLM(Slot, 0x80eb, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */    
                        InfoDUSLIC(("TIP=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                        if (((char)read[0]) > (char)0xeb) {
                            /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                            /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                            /* 0xeb <= 39,5V; 0xec <= 37,7V */
                            /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                            read = GetLM(Slot, 0xfc01, FALSE, 0x02, 0x0a); /* RO3(15V), IO3 messen */
                            if (((char)read[0]) > (char)((unsigned int)0xfd)) { 
                                /* 6,5 V muessen bei abgehobenen Telefon schon an Ring sein */
                                SLIC_Error[Slot] |= SLIC_ERROR_TIP_VOLTAGETOLOW;
                            }
                            else
                                InfoDUSLIC(("TIPLOOP OK (TELEFON OFFHOOK) ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0fc))/141)));

                        } else {
                            SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x03; /* IO1/2 auf high/high, a=VBAT b=VBAT bei diskreten Slic's */
                            Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);

                            read = GetLM(Slot, 0x80E0, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */
                            InfoDUSLIC(("TIPLOOP=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                            if (((char)read[0]) > (char)((unsigned int)0xe0)) {
                                /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                                /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                                /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                                SLIC_Error[Slot] |= SLIC_ERROR_NOLOOP;
                            }
                        }

                        SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x00; /* IO1/2 auf low/low, a=GND b=GND bei diskreten Slic's */
                        Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                        read = GetLM(Slot, 0xfe01, FALSE, 0x02, 0x0a); /* RO3(15V), IO3 messen */
                        InfoDUSLIC(("RING0V=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                        if ((((char)read[0]) > (char)0x01) || (((char)read[0]) < (char)((unsigned int)0xfe))) {
                            /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                            /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                            /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                            SLIC_Error[Slot] |= SLIC_ERROR_RING_HIGHVOLTAGE;
                            InfoDUSLIC(("RING_HIGHVOLTAGE "));
                        } else {
                            SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x02; /* IO1/2 auf low/high, revpol a=VBAT b=GND bei diskreten Slic's */
                            Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                            read = GetLM(Slot, 0x80eb, FALSE, 0x02, 0x0a); /* RO3(15V), IO3 messen */    
                            InfoDUSLIC(("RING=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                            if (((char)read[0]) > (char)0xeb) {
                                /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                                /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                                /* 0xeb <= 39,5V; 0xec <= 37,7V */
                                /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                                read = GetLM(Slot, 0xfc01, FALSE, 0x02, 0x0b); /* RO3(15V), IO4 messen */
                                if (((char)read[0]) > (char)((unsigned int)0xfd)) { 
                                    /* 6,5 V muessen bei abgehobenen Telefon schon an Tip sein */
                                    SLIC_Error[Slot] |= SLIC_ERROR_RING_VOLTAGETOLOW;
                                }
                                else
                                    InfoDUSLIC(("RINGLOOP OK (TELEFON OFFHOOK) ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0fc))/141)));
                            }

                            SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x01; /* IO1/2 auf high/low, normalpol a=GND b=VBAT bei diskreten Slic's */
                            Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                        }
                    }
                } else 
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
                {
                    SOP_Register[Slot].BCR1.Bits.HIT = 1;
                    SOP_Register[Slot].BCR1.Bits.HIR = 0;
                    SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
                    Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                    read = GetLM(Slot, 0, TRUE, 0x02, 0x05); /*  RO2(15V), IT messen, sollte 0 sein  */
                    if (read[0] >= 0x20) {
                        /* 0x7fff ist Vollausschlag ab ca. 20mA */
                        /* wenn Eingang nach Masse gezogen wird -> Kein Slic vorhanden */
                        /* andere Möglichkeit Ringleitung ist geerdet -> Strom > 5mA -> Slic deaktivieren */
                        /* ab 0x20(ca. 5mA) als Fehlerstrom werten */
                        SLIC_Error[Slot] |= SLIC_ERROR_RING_HIGHVOLTAGE;
                        InfoDUSLIC(("RING_HIGHVOLTAGE "));
                    } else {
                        InfoDUSLIC(("IT_RING_OK "));
                        /* TIP auf -15V, RING HIMP */
                        SOP_Register[Slot].BCR1.Bits.HIT = 0;
                        SOP_Register[Slot].BCR1.Bits.HIR = 1;
                        SOP_Register[Slot].BCR1.Bits.REVPOL = 1;
                        Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                        read = GetLM(Slot, 0, TRUE, 0x02, 0x05); /* RO2(15V), IT messen, sollte 0 sein  */
                        if (read[0] >= 0x20) {
                            /* 0x7fff ist Vollausschlag ab ca. 20mA */
                            /* wenn Eingang nach Masse gezogen wird -> Kein Slic vorhanden */
                            /* andere Möglichkeit Ringleitung ist geerdet -> Strom > 5mA -> Slic deaktivieren */
                            /* ab 0x20(ca. 5mA) als Fehlerstrom werten */
                            SLIC_Error[Slot] |= SLIC_ERROR_TIP_HIGHVOLTAGE;
                            InfoDUSLIC(("TIP_HIGHVOLTAGE "));
                        } else {
                            InfoDUSLIC(("IT_TIP_OK "));
                            /* TIP auf -60V, RING auf HIMP */
                            /* SOP_Register[Slot].BCR1.Bits.HIT = 0; */
                            /* SOP_Register[Slot].BCR1.Bits.HIR = 1; */
                            /* SOP_Register[Slot].BCR1.Bits.REVPOL = 1; */
                            /* Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1); */
                            read = GetLM(Slot, 0x80e4, FALSE, 0x03, 0x0b); /* RO3(60V), IO4 messen */    
                            InfoDUSLIC(("TIP=%dV ", (1 + ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                            if (((char)read[0]) > (char)((unsigned int)0xe4)) {
                                /* Die Spannung entspr. wegen REVPOL (1,5 + (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 + (LMRES1(H):LMRES2(L))/141)) */
                                /* ~ LMRES1(H) * (1,81V) + 1,5V */
                                /* 0xe9 >= -40,1V; 0xe8 >= -41,9V; 0xe7 >= -43,7V; 0xe6 >= -45,6V; 0xe4 >= -49,2V */
                                SLIC_Error[Slot] |= SLIC_ERROR_TIP_VOLTAGETOLOW;
                            }
                            /* TIP auf 0V, RING HIMP */
                            SOP_Register[Slot].BCR1.Bits.HIR = 1;
                            SOP_Register[Slot].BCR1.Bits.HIT = 0;
                            SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
                            Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                            read = GetLM(Slot, 0xfc05, FALSE, 0x03, 0x0b); /* RO3(60V), IO4 messen */
                            InfoDUSLIC(("TIP0V=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                            if ((((char)read[0]) > (char)0x05) || (((char)read[0]) < (char)((unsigned int)0xfc))) {
                                /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                                /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                                /* 0xfb <= 10,6V; 0xfc <= 8,7V; 0xfd <= 6,9V; 0x05 >= -7,5V; 0x09 >= -14,8V; 0x0a >= -16,6V */
                                SLIC_Error[Slot] |= SLIC_ERROR_TIP_HIGHVOLTAGE;
                            } else {
                                /* TIP auf HIMP, RING auf -60V */
                                SOP_Register[Slot].BCR1.Bits.HIT = 1;
                                SOP_Register[Slot].BCR1.Bits.HIR = 0;
                                SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
                                Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                                read = GetLM(Slot, 0x087f, FALSE, 0x03, 0x0b); /* RO3(60V), IO4 messen */    
                                InfoDUSLIC(("TIPLOOP=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                                if (((char)read[0]) < (char)0x08) {
                                    /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                                    /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                                    /* Wegen hochohmiger Telefone -12,9V genug: 0x08 =< -12,9V; 0x0c =< -20,2V; 0x11 =< -29,3V; 0x17 =< -40,1V */
                                    /* evt ist ein telefon angeschlossen, -> wegen geladener Kapazitaet mal mit Polrev testen */
                                    read = GetLM(Slot, 0x1c7f, FALSE, 0x03, 0x0a); /* RO3(60V), IO3 messen */    
                                    InfoDUSLIC(("RING=%dV ", (1 - ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                                    if (((char)read[0]) < (char)0x1c) {
                                        /* Die Spannung entspr. (1,5 - (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 - (LMRES1(H):LMRES2(L))/141)) */
                                        /* ~ LMRES1(H) * (-1,81V) + 1,5V */
                                        /* 0x17 >= -40,1V; 0x18 >= -41,9V; 0x19 >= -43,7V; 0x1a >= -45,6V; 0x1c >= -49,2V */
                                        SLIC_Error[Slot] |= SLIC_ERROR_RING_VOLTAGETOLOW;
                                    }
                                    /* TIP auf HIMP, RING 0V */
                                    SOP_Register[Slot].BCR1.Bits.HIR = 0;
                                    SOP_Register[Slot].BCR1.Bits.HIT = 1;
                                    SOP_Register[Slot].BCR1.Bits.REVPOL = 1;
                                    Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                                    read = GetLM(Slot, 0xfb03, FALSE, 0x03, 0x0a); /* RO3(60V), IO3 messen */
                                    InfoDUSLIC(("RING0V=%dV ", (1 + ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                                    if ((((char)read[0]) > (char)0x03) || (((char)read[0]) < (char)((unsigned int)0xfb))) {
                                        /* Die Spannung  entspr. wegen REVPOL (1,5 + (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 + (LMRES1(H):LMRES2(L))/141)) */
                                        /* ~ LMRES1(H) * (1,81V) + 1,5V */
                                        /* 0xfb >= -7,5V; 0xf7 >= -14,8V; 0xf6 >= -16,6V; 0x03 >= 6,9V; 0x04 >= 8,7V; 0x05 >= 10,5V */
                                        SLIC_Error[Slot] |= (SLIC_ERROR_RING_HIGHVOLTAGE | SLIC_ERROR_NOLOOP);
                                    } else {
                                        /* TIP auf -60V, RING auf HIMP */
                                        SOP_Register[Slot].BCR1.Bits.HIT = 0;
                                        SOP_Register[Slot].BCR1.Bits.HIR = 1;
                                        SOP_Register[Slot].BCR1.Bits.REVPOL = 1;
                                        Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 1);
                                        read = GetLM(Slot, 0x80f8, FALSE, 0x03, 0x0a); /* RO3(60V), IO3 messen */    
                                        InfoDUSLIC(("RINGLOOP=%dV ", (1 + ((((int)((char)read[0]))<<8) | (read[1] & 0x0ff))/141)));
                                        if (((char)read[0]) > (char)((unsigned int)0xf8)) {
                                            /* Die Spannung  entspr. wegen REVPOL (1,5 + (LMRES1(H):LMRES2(L))/141,5)) vereinfacht: (1 + (LMRES1(H):LMRES2(L))/141)) */
                                            /* ~ LMRES1(H) * (1,81V) + 1,5V */
                                            /* Wegen hochohmiger Telefone -12,9V genug 0xf8 >= -12,9V 0xef >= -29,3V; 0xe9 >= -40,1V; */
#if !defined(__linux__)
											/* wegen bloedem Sinus 700 (DETEWE) keine NOLOOP erkennung moeglich */
                                            SLIC_Error[Slot] |= SLIC_ERROR_NOLOOP;
#endif /*--- #if !defined(__linux__) ---*/
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (SLIC_Error[Slot] & (SLIC_ERROR_NOSLIC | SLIC_ERROR_RING_HIGHVOLTAGE | SLIC_ERROR_TIP_HIGHVOLTAGE)) {
                /* NOSLIC oder Fremdspannung */
                Write_DUSLIC_Command(DUSLIC_CIDD_PDH(Slot));
            } else {
                if (SLIC_Error[Slot] == SLIC_NOERROR) {
                    NoSLICSlots &= ~(1<<Slot);
                }
                Write_DUSLIC_Command(DUSLIC_CIDD_PDRx(Slot));
            }
            GetLM(Slot, 0x807f, FALSE, 0x00, 0x00); /* LM off */
        }
        SOP_Register[Slot].BCR1.Bits.HIR = 0;
        SOP_Register[Slot].BCR1.Bits.HIT = 0;
        SOP_Register[Slot].BCR1.Bits.REVPOL = 0;
        SOP_Register[Slot].BCR2.Bits.PDOT_DIS = 0;
        Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 2);
        SOP_Register[Slot].IOCTL3.Reg = 0x40; /* 5 / 0,5ms debounce */
        Write_DUSLIC(&(SOP_Register[Slot].IOCTL3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL3, 1);
        POP_Register[Slot].CIS_BRS = 0;
    } /* for (Slot = 0; Slot < MaxCodecSlots; Slot++) */
    for (; Slot < maxSlots; Slot++) {
        SLIC_Error[Slot] = (SLIC_ERROR_NOCODEC | SLIC_ERROR_NOSLIC);
    }
    SLIC_Error_[0] = maxSlots;
    InfoDUSLIC(("\r\n"));
#if defined(_USE_POTS_)
    if (MaxPotsCodecSlot > FirstPotsCodecSlot) {
        MaxCodecSlots = FirstPotsCodecSlot; 
    }
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(_USE_XSC_)
    for (Slot = 0; Slot < maxSlots; Slot++) {
        XSC_used_device[Slot] = 0;
        XSC_used_Slot1[Slot] = -1;
#if defined(_USE_POTS_)
        XSC_used_Slot2[Slot] = -1;
#endif /*--- #if defined(_USE_POTS_) ---*/
        XSC_PCMR[Slot] = OFFTIMESLOT;
        XSC_PCMX[Slot] = (char)(0x80 + Slot);
        XSC_PCMX_Change[Slot] = 0;
    }
    MaxUsableXSC = Analog_CPU_InitXSC(MaxCodecSlots);
    if (MaxUsableXSC > maxSlots) MaxUsableXSC = maxSlots;
    InfoDUSLIC(("Max_Usable_XSC: %d\r\n", MaxUsableXSC));
    if (MaxUsableXSC) {
        /* Slots von MaxCodecSlots bis (maxSlots-1) werden auch mit Bit=1 (NOSLIC) zuueckgemeldet */
        /* alle anderen mit Bit=0 (NOCODEC da index >= MaxCodecSlots) */
        return (NoSLICSlots & ((1<<maxSlots) - 1));
    } else
#endif /*#if defined(_USE_XSC_)*/
    {
        /* Slots ab MaxCodecSlots mit Bit=0 (NOCODEC da index >= MaxCodecSlots) */
        return (NoSLICSlots & ((1<<MaxCodecSlots) - 1));
    }
}

/****************************************************************************
 ****************************************************************************/
unsigned char __far *GetSlicError_DUSLIC(void) {
    return (unsigned char __far*)&(SLIC_Error_[0]);
}

/****************************************************************************
 * Reset DUSLIC
 ****************************************************************************/
void Reset_DUSLIC(void) {
    unsigned char *read;
    int i;

    for (i = MaxCodecSlots; i > 0 ; ) {
        i--;        
        Write_DUSLIC_Command(DUSLIC_CIDD_PDH(i));
        Write_DUSLIC_Command(DUSLIC_CMD_RESETx(0)); /* 1. DUSLIC zuletzt Reseten, da dieser auf Resetende getestet wird */
    }
    if (MaxCodecSlots) { 
        /* Reset dauert vermutlich 1,5ms */
        for (i=0; i<1000; i++)  /* zur Sicherheit nur 1000 mal Durchlaufen ca. 9 ms bei 8 MHz SPI-Takt */
        {
            /* Durch Reset wird INTREG1 auf 0x80 und INTREG2 auf 0x20 gesetzt */
            read = Read_DUSLIC(DUSLIC_SOP_READ(0), SOP_INTREG1, 4);
            if (((read[1] & SOP_INTREG1_INT_CH) == 0) && (read[2] & SOP_INTREG2_READY)) { /* warten bis INT-CH Bit==0 und READY Bit gesetzt */
                Read_DUSLIC(DUSLIC_SOP_READ(0), 0, 1); /* Dummy Read workaround */
                InfoDUSLIC(("DuSlic reseted\r\n"));
                break;
            }
            Read_DUSLIC(DUSLIC_SOP_READ(0), 0, 1); /* Dummy Read workaround */
        }
    }
}

/****************************************************************************
 ****************************************************************************/
unsigned int Handle_Ints_DUSLIC(int PendingInt) {
    unsigned char *read;
    int Slot;
    unsigned int HOOKState = 0;
    
    PendingInt = PendingInt;
    /*if (PendingInt) ist uns sch... egal */ 
    for (Slot = 0; Slot < (int)MaxCodecSlots; Slot++) {
#if defined(_USE_DISCRET_SLIC_)
		if ((SOP_Register[Slot].BCR4.Bits.TH_DIS == 1) && 
        	((DUSLIC_State[Slot] & (CODEC_POWERUP | CODEC_RING)) == (CODEC_POWERUP | CODEC_RING))) {
            switch (*CountryAddrPtr) { /*--- wir kommen alle 10 ms hier herein -> ---*/
            default: /*--- bei 25 Hz nur jedes 2. mal toglen (25 Hz == 40ms) ---*/
                if ((ringtoggle[Slot]++ & 1) == 0) {
                    if (ringtoggle[Slot] <= 4)  {
                        RingPulsePWM25Hz(0x00);
                    } else {
						read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
						if (((char)read[1]) < (char)0x0A) {
							/* Die Spannung entspr. (- (LMRES1(H):LMRES2(L))/141,5)) */
							/* ~ LMRES1(H) * (-1,81V) */
							/* 0x05 >= 7,5V; 0x09 >= 14,8V; 0x0a >= 16,6V */
							DebugDUSLIC(("\r\nSlot%d (Time: %d): 25Hz RingTrip=%dV [%02x %02x]\r\n", Slot, clock(),(((((int)((char)read[1]))<<8) | (read[0] & 0x0ff))/141), read[1], read[2]));
							HOOKState |= (1<<Slot);
						}
                    }
                    SOP_Register[Slot].IOCTL2.Bits.IO_OEN = SOP_Register[Slot].IOCTL2.Bits.IO_DD; /* IOx auf Input*/
                    Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                    break;
                }
                if (SOP_Register[Slot].IOCTL2.Bits.IO_DD & 0x01) {
                    SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x02; /* IO1/2 auf low/high, revpol a=VBAT b=GND bei diskreten Slic's */
                } else {
                    SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x01; /* IO1/2 auf high/low, normalpol a=GND b=VBAT bei diskreten Slic's */
                }
                SOP_Register[Slot].IOCTL2.Bits.IO_OEN = 0x03; /* IO1/2 auf Output */
                Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                break;
            case _COUNTRY_OEST_: /*--- bei 50 Hz jedes mal toglen (50 Hz == 20ms) ---*/
            case _COUNTRY_FR_:
                if (SOP_Register[Slot].IOCTL2.Bits.IO_DD & 0x01) {
                    SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x02; /* IO1/2 auf low/high, revpol a=VBAT b=GND bei diskreten Slic's */
                } else {
                    SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x01; /* IO1/2 auf high/low, normalpol a=GND b=VBAT bei diskreten Slic's */
                }
				if (ringtoggle[Slot]++ >= 4) {
					read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG2, 1);
					if ((read[1] & SOP_Register[Slot].IOCTL2.Bits.IO_DD) & 0x03) { /* externer TxD Pullup */
						read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
						if (((char)read[1]) < (char)0x04) {
							/* Die Spannung entspr. (- (LMRES1(H):LMRES2(L))/141,5)) */
							/* ~ LMRES1(H) * (-1,81V) */
							/* 0x05 >= 7,5V; 0x09 >= 14,8V; 0x0a >= 16,6V */
							DebugDUSLIC(("\r\nSlot%d (Time: %d): 50Hz RingTripold=%dV [%02x %02x]\r\n", Slot, clock(),(((((int)((char)read[1]))<<8) | (read[0] & 0x0ff))/141), read[1], read[2]));
							HOOKState |= (1<<Slot);
						}
					} else {/* kein externer(TxD) Pullup, sondern Pulldown */
						read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 2);
						if (((char)read[1]) < (char)0x0A) {
							/* Die Spannung entspr. (- (LMRES1(H):LMRES2(L))/141,5)) */
							/* ~ LMRES1(H) * (-1,81V) */
							/* 0x05 >= 7,5V; 0x09 >= 14,8V; 0x0a >= 16,6V */
							DebugDUSLIC(("\r\nSlot%d (Time: %d): 50Hz RingTripnew=%dV [%02x %02x]\r\n", Slot, clock(),(((((int)((char)read[1]))<<8) | (read[0] & 0x0ff))/141), read[1], read[2]));
							HOOKState |= (1<<Slot);
						}
					}
                    SOP_Register[Slot].IOCTL2.Bits.IO_OEN = SOP_Register[Slot].IOCTL2.Bits.IO_DD; /* IOx auf Input*/
				} else {
                	SOP_Register[Slot].IOCTL2.Bits.IO_OEN = 0x03; /* IO1/2 auf Output */
				}
                Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                RingPulsePWM50Hz(); 
            }
        }
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 1);
        if (read[1] & SOP_INTREG1_INT_CH) {
            read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
            DebugDUSLIC(("\r\nINT Slot%d (Time: %d): 0x%x 0x%x 0x%x 0x%x 0x%x\r\n", Slot, clock(), read[0], read[1], read[2], read[3], read[4]));
            /* HOOKState feststellen */
            if (read[1] & SOP_INTREG1_HOOK) {
                if ((SLIC_Error_[Slot+1] & SLIC_ERROR_NOSLIC) == 0) { /* der dumme Duslic meldet manchmal offhook für PDH-Ports */
	                NoSLICSlots &= ~(1<<Slot);
				}
                HOOKState |= (1<<Slot);
            }
            /* OTEM -> Port deaktivieren */
            if (read[1] & SOP_INTREG1_OTEMP) {
                Write_DUSLIC_Command(DUSLIC_CIDD_PDH(Slot));
                Write_DUSLIC_Command(DUSLIC_CIDD_PDRx(Slot));
            }
            /* PCM Sync-Fail -> try Resync */
            /* Das tun wir nicht, da wir uns sonst diesen Interrup immer wieder selbst erzeugen */
            /* if (read[1] & SOP_INTREG1_SYNC_FAIL) Write_DUSLIC_Command(DUSLIC_CMD_RESYNCPCM(Slot));*/
            if ((read[3] ^ DTMF_Value[Slot]) & SOP_INTREG3_DTMF_OK) {
                if (read[3] & SOP_INTREG3_DTMF_OK) {
                    DTMF_Value[Slot] = read[3];
                } else {
                    DTMF_Value[Slot] &= ~SOP_INTREG3_DTMF_OK;
                }
            }
#if defined(_ENABLE_EC_)
            if (read[3] & SOP_INTREG3_UTDX_OK) {
                if (SOP_Register[Slot].BCR5.Bits.LEC_OUT == 1) {
                    InfoDUSLIC(("\r\nSlot%d (Time: %ld): 2100 Hz detected -> EC off",Slot, clock()));
                    SOP_Register[Slot].BCR5.Bits.UTDX_EN = 0;
                    SOP_Register[Slot].BCR5.Bits.LEC_OUT =  0;
                    Write_DUSLIC(&(SOP_Register[Slot].BCR5.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR5, 1);
                }
            }
#endif /*--- #if defined(_ENABLE_EC_) ---*/
            if (read[4] & SOP_INTREG4_EDSP_FAIL) {
                SOP_Register[Slot].XCR.Bits.EDSP_EN = 0;
                Write_DUSLIC(&(SOP_Register[Slot].XCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_XCR, 1);
                SOP_Register[Slot].XCR.Bits.EDSP_EN = 1;
                Write_DUSLIC(&(SOP_Register[Slot].XCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_XCR, 1);
            }
            if (read[4] & SOP_INTREG4_CIS_ACT) { /* Caller ID active? */
                if (read[4] & (SOP_INTREG4_CIS_BUF | SOP_INTREG4_CIS_BOF)) { /* under/overflow Error */
                    V23Sendstop_DUSLIC(Slot);
                } else if (read[4] & SOP_INTREG4_CIS_REQ) { /* Datarequest */
                    if (POP_Register[Slot].CIS_BRS) {
                        DebugDUSLIC(("\r\nSlot%d (Time: %d): V23Preamblestart + %d bytes",Slot, clock(), POP_Register[Slot].CIS_BRS+2));
                        Write_DUSLIC(POP_Register[Slot].CIS_DAT, DUSLIC_POP_WRITE(Slot), POP_CIS_DAT, (POP_Register[Slot].CIS_BRS+2));
                        POP_Register[Slot].CIS_BRS = 0;
                    } else {
                        DebugDUSLIC(("\r\nSlot%d (Time: %d): V23Datastarted ",Slot, clock()));
                        /*--- EN-Bit darf nicht SOFORT geloescht werden, sonst startet die FSK u.U. gar nicht erst! ---*/
                        SOP_Register[Slot].BCR5.Bits.CIS_EN = 0;
                        Write_DUSLIC(&(SOP_Register[Slot].BCR5.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR5, 1);
                    }
                }
            }
        } else {
            /* HOOKState feststellen */
            if (read[1] & SOP_INTREG1_HOOK) {
                HOOKState |= (1<<Slot);
            }
        }
        Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
    }
#if defined(_USE_POTS_)
    for (Slot = FirstPotsCodecSlot; Slot < MaxPotsCodecSlot; Slot++) {
        read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 2);

        if (read[1] & SOP_INTREG1_HOOK) {
			POTS_LineState[Slot] |= 0x0100;  
		}
        if ((read[2] & SOP_INTREG2_IO2) == 0) {
			POTS_LineState[Slot] |= 0x01;
        }
        if (read[1] & SOP_INTREG1_INT_CH) {
            POTS_LineState[Slot] |= 0x02;
            Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG1, 4);
            Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
        }

        if (PCMR1_Change[Slot]) {
            DebugDUSLIC(("\r\nPOTS_Slot%d (Time: %d): rx %#02x (%#02x)\r\n", Slot, clock(), SOP_Register[Slot].PCMR1.Reg, SOP_Register[Slot].PCMR2.Reg));
            Write_DUSLIC(&(SOP_Register[Slot].PCMR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_PCMR1, PCMR1_Change[Slot]);
            SOP_Register[Slot].DSCR.Bits.COR8 = (SOP_Register[Slot].PCMR2.Reg == OFFTIMESLOT);
            Write_DUSLIC(&(SOP_Register[Slot].DSCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_DSCR, 1);
            PCMR1_Change[Slot] = 0;
        }
        if (PCMX1_Change[Slot]) {
            DebugDUSLIC(("\r\nPOTS_Slot%d (Time: %d): tx %#02x (%#02x)\r\n", Slot, clock(), SOP_Register[Slot].PCMX1.Reg, SOP_Register[Slot].PCMX2.Reg));
            Write_DUSLIC(&(SOP_Register[Slot].PCMX1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_PCMX1, PCMX1_Change[Slot]);
            PCMX1_Change[Slot] = 0;
        }
    }
#endif /*--- #if defined(_USE_POTS_) ---*/
    return (HOOKState | NoSLICSlots);
}

/****************************************************************************
 ****************************************************************************/
#if defined(_USE_POTS_)
unsigned int Get_POTS_LineState_DUSLIC(int Slot) {
	unsigned int i;
    Slot += FirstPotsCodecSlot;
    if (((unsigned)Slot) >= MaxPotsCodecSlot) return 0;
    i = POTS_LineState[Slot];
	POTS_LineState[Slot] = 0;
	return i;
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 ****************************************************************************/
unsigned int GetLMR_DUSLIC(int Slot, int DetectLevel) {
    unsigned char *read;
    if ((((unsigned)Slot) >= MaxCodecSlots)
#if defined(_USE_POTS_)
        && (((unsigned)Slot) >= MaxPotsCodecSlot)
#endif /*--- #if defined(_USE_POTS_) ---*/
    ) return 0;
    if (DetectLevel != -1) {
        read = Read_DUSLIC(DUSLIC_COP_READ(Slot), 0x34, 1); /* CG1/LM-AC */
        DetectLevel &= 0x07;
        if ((read[1] & 0x0f) != DetectLevel) {
            read[1] = (unsigned char)((read[1] & 0xf0) | DetectLevel);
            Write_DUSLIC(read + 1, DUSLIC_COP_WRITE(Slot), 0x34, 1);
        }
    }
    read = Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_LMRES1, 1);
    return (read[1] == 0x7f);
}

/****************************************************************************
 ****************************************************************************/
#if defined(_USE_POTS_)
unsigned int GetLMR_POTS_DUSLIC(int Slot) {
    Slot += FirstPotsCodecSlot;
    if (((unsigned)Slot) >= MaxPotsCodecSlot) return 0;
    return GetLMR_DUSLIC(Slot, -1);
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 ****************************************************************************/
unsigned char GetDTMF_DUSLIC(int Slot) {
    unsigned int ret;
    ret = ((DTMF_Value[Slot]>>2) & 0x1f);
    if (ret != 16) ret &= 0x0f;
    DTMF_Value[Slot] &= SOP_INTREG3_DTMF_OK;
    return (unsigned char)ret;
}

/****************************************************************************
 ****************************************************************************/
void V23Sendstart_DUSLIC(int Slot, unsigned char *data, int CLIP_OFFHOOK) {
    if (data[0] >= 2) { /* ID + Len + Checksum, in data[0] steht len-1 */
        POP_Register[Slot].CIS_BRS = (unsigned char)((data[0] <= 47) ? (data[0] - 1) : 46);
        Write_DUSLIC(&(POP_Register[Slot].CIS_BRS), DUSLIC_POP_WRITE(Slot), POP_CIS_BRS, 1);
        memcpy((unsigned char *)(&(POP_Register[Slot].CIS_DAT)), &(data[1]), POP_Register[Slot].CIS_BRS + 2);

        if (CLIP_OFFHOOK) {
            POP_Register[Slot].CIS_SEIZ_H = 0;  /* Kein Seizure 0101010... */
            POP_Register[Slot].CIS_SEIZ_L = 0;  /* Kein Seizure 0101010... */ 
            POP_Register[Slot].CIS_MARK_L = 80; /* 80 Markbits +-25*/
        } else {
            POP_Register[Slot].CIS_SEIZ_H = 1;  /* 300 Bit Seizure 0101010... (1  * 256 + 44) */
            POP_Register[Slot].CIS_SEIZ_L = 44; /* 300 Bit Seizure 0101010... (1  * 256 + 44) */
            POP_Register[Slot].CIS_MARK_L = (unsigned char)((*CountryAddrPtr == _COUNTRY_GB_) ? 80 : 180);
        }
        Write_DUSLIC(&(POP_Register[Slot].CIS_SEIZ_H), DUSLIC_POP_WRITE(Slot), POP_CIS_SEIZ_H, 4);
        /* CIS_AUTO hier schon auf 1, da wir nie mehr als 48 Bytes senden, sonst sendet der DuSlic zu viel */
        SOP_Register[Slot].BCR5.Bits.CIS_AUTO = 1;
        SOP_Register[Slot].BCR5.Bits.CIS_EN = 1;
        Write_DUSLIC(&(SOP_Register[Slot].BCR5.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR5, 1);
    }
}

/****************************************************************************
 ****************************************************************************/
int V23Sendrunning_DUSLIC(int Slot) {
    if (SOP_Register[Slot].BCR5.Bits.CIS_EN == 0) { /* Act-Bit wird erst nach ca. 0,5 ms gesetzt */
        unsigned int ret;
        ret = ((Read_DUSLIC(DUSLIC_SOP_READ(Slot), SOP_INTREG4, 1)[1] & SOP_INTREG4_CIS_ACT) != 0);
        Read_DUSLIC(DUSLIC_SOP_READ(Slot), 0, 1); /* Dummy Read workaround */
        if (ret == FALSE) {
            DebugDUSLIC(("\r\nSlot%d (Time: %d): V23Stoped",Slot, clock()));
            return FALSE;
        }
    }
    return TRUE;
}

/****************************************************************************
 ****************************************************************************/
void V23Sendstop_DUSLIC(int Slot) {
    SOP_Register[Slot].BCR5.Bits.CIS_AUTO = 0;
    SOP_Register[Slot].BCR5.Bits.CIS_EN = 0;
    Write_DUSLIC(&(SOP_Register[Slot].BCR5.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR5, 1);
    DebugDUSLIC(("\r\nSlot%d (Time: %d): V23Sendstop",Slot, clock()));
}

/****************************************************************************
 ****************************************************************************/
int SetDTMF_TGS_DUSLIC(int Slot, char DTMFTone) {
    if ((((unsigned)Slot) >= MaxCodecSlots)
#if defined(_USE_POTS_)
        && (((unsigned)Slot) >= MaxPotsCodecSlot)
#endif /*--- #if defined(_USE_POTS_) ---*/
    ) return DTMF_DONE;

    SOP_Register[Slot].DSCR.Bits.DG_KEY = 0;
    SOP_Register[Slot].DSCR.Bits.PTG = 0;
    SOP_Register[Slot].DSCR.Bits.TG1_EN = 0;
    SOP_Register[Slot].DSCR.Bits.TG2_EN = 0;
    Write_DUSLIC(&(SOP_Register[Slot].DSCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_DSCR, 1);

    if (DTMFTone == 'T') {
        Write_DUSLIC(&(DUSLIC_tongen_coef[TG_COEFS_ALERT_n6dB][0]), DUSLIC_COP_WRITE(Slot), COP_PTG1, sizeof(DUSLIC_tongen_coef[TG_COEFS_NORMAL_0dB]));
        SOP_Register[Slot].DSCR.Bits.PTG = 1;
        SOP_Register[Slot].DSCR.Bits.TG1_EN = 1;
        SOP_Register[Slot].DSCR.Bits.TG2_EN = 1;
    } else {
        if (DTMFTone == 0) {
            Write_DUSLIC(&(DUSLIC_tongen_coef[TG_COEFS_NORMAL_0dB][0]), DUSLIC_COP_WRITE(Slot), COP_PTG1, sizeof(DUSLIC_tongen_coef[TG_COEFS_NORMAL_0dB]));
            return DTMF_DONE;
        }
        if (DTMFTone == '0') { DTMFTone = 10; }
        else if (DTMFTone == '*') { DTMFTone = 11; }
        else if (DTMFTone == '#') { DTMFTone = 12; }
        else {
            DTMFTone ^= 0x30;
            if (((unsigned char)DTMFTone) > ((unsigned char)9)) {
                DTMFTone ^= 0x70;
                if (((unsigned char)DTMFTone) <= ((unsigned char)4)) {
                     DTMFTone += 12;
                } else {
                    return DTMF_DONE;
                }
            }
        }
        SOP_Register[Slot].DSCR.Bits.DG_KEY |= (unsigned char)(DTMFTone & 0x0f);
        SOP_Register[Slot].DSCR.Bits.TG1_EN = 1;
        SOP_Register[Slot].DSCR.Bits.TG2_EN = 1;
    }

    Write_DUSLIC(&(SOP_Register[Slot].DSCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_DSCR, 1);
    return DTMF_DONE;
}

/****************************************************************************
 ****************************************************************************/
#if defined(_USE_POTS_)
int SetDTMF_TGS_POTS_DUSLIC(int Slot, char DTMFTone) {
    Slot += FirstPotsCodecSlot;
    if (((unsigned)Slot) >= MaxPotsCodecSlot) return DTMF_DONE;
	return SetDTMF_TGS_DUSLIC(Slot, DTMFTone);
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 ****************************************************************************/
void ChangeState_DUSLIC(int Slot, unsigned int NewState) {
    unsigned int change;
    if (((unsigned)Slot) < MaxCodecSlots) {
        if ((change = (DUSLIC_State[Slot] ^ NewState)) != 0) {

            DUSLIC_State[Slot] = NewState;
            DebugDUSLIC(("\r\nSlot%d (Time: %d): %#04x ",Slot, clock(), NewState));

            if (change & (CODEC_POWERUP | CODEC_RING | CODEC_CLIP | CODEC_POLREV | CODEC_TGLOOP | CODEC_CHARGE)) {
                DebugDUSLIC(("SLIC_%s%s%s%s ", ((NewState & CODEC_POWERUP) ? ((NewState & CODEC_RING) ? "RING" : "PU") :
                                               ((NewState & CODEC_RING) ? "RINGPAUSE" : "PD")),
                                               ((NewState & CODEC_CLIP) ? "_OHT" : ""),
                                               ((NewState & CODEC_POLREV) ? "_POLREV" : ""),
                                               ((NewState & CODEC_CHARGE) ? "_CHARGE" : "")));
#if defined(_USE_DISCRET_SLIC_)
                if ((SOP_Register[Slot].BCR4.Bits.TH_DIS == 1) && 
                	(change & (CODEC_POWERUP | CODEC_POLREV | CODEC_RING))) {
                    if (NewState & CODEC_POLREV)
                        SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x02; /* IO1/2 auf low/high, revpol a=VBAT b=GND bei diskreten Slic's */
                    else
                        SOP_Register[Slot].IOCTL2.Bits.IO_DD = 0x01; /* IO1/2 auf high/low, normalpol a=GND b=VBAT bei diskreten Slic's */
                    SOP_Register[Slot].IOCTL2.Bits.IO_OEN = 0x03; /*--- IO1/2 set to output ---*/
                    Write_DUSLIC(&(SOP_Register[Slot].IOCTL2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_IOCTL2, 1);
                    if (change & (CODEC_POWERUP | CODEC_RING)) { /* nicht, wenn nur polrev */
                        ringtoggle[Slot] = 0;
                        SOP_Register[Slot].LMCR1.Bits.LM_ONCE = 0;
                        SOP_Register[Slot].LMCR1.Bits.LM_EN = 0;   /* stop integrieren */
                        SOP_Register[Slot].LMCR2.Bits.LM_RECT = 1;   /* gleichrichter an */
                        SOP_Register[Slot].LMCR2.Bits.LM_SEL = ((NewState & (CODEC_POWERUP | CODEC_RING)) == (CODEC_POWERUP | CODEC_RING)) ? 0x0f : 0; /* IO4-IO3 oder Normal */
                        Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 2);
                    }
 
                }
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
                SOP_Register[Slot].BCR1.Bits.REVPOL = (unsigned char)(((NewState & CODEC_POLREV)
                /*--- Fix für Siemens Gigaset 4010: Klingeln mit positiver Halwelle beginnen (deutlicher Triggerpunkt) ---*/
                                                                      || ((NewState & (CODEC_POWERUP | CODEC_RING)) == (CODEC_POWERUP | CODEC_RING))
                                                                       ) ? 1 : 0);
                SOP_Register[Slot].BCR1.Bits.ACTR = (unsigned char)(((NewState & CODEC_RING) ||
                                                                     (!(NewState & CODEC_POWERUP)
#if defined(OHT_AT_VBATL)
                                                                      && !(NewState & CODEC_CLIP)
                                                                      && !(change & CODEC_CLIP)
#else
#if defined(_USE_DISCRET_SLIC_)
                                                                      && ((SOP_Register[Slot].BCR4.Bits.TH_DIS == 0) ||
                                                                          (!(NewState & CODEC_CLIP) && !(change & CODEC_CLIP)))
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
#endif
                                                                      )
#if defined(_USE_DISCRET_SLIC_)
                                                                      || ((SOP_Register[Slot].BCR4.Bits.TH_DIS == 1) &&
                                                                          (NewState & CODEC_POWERUP))
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
                                                                     ) ? 1 : 0);
                SOP_Register[Slot].BCR2.Bits.TTX_DIS = (unsigned char)((NewState & CODEC_CHARGE) ? 0 : 1);

                if (((NewState & CODEC_PCMLOOP) == 0) && (Activate_3Pty[Slot] == FALSE)) { /* nur wenn weder PCMLOOP noch 3PTY */
                    SOP_Register[Slot].BCR3.Bits.PCMX_EN = (unsigned char)(((NewState & (CODEC_RING | CODEC_CLIP)) &&
                                                                            ((NewState & CODEC_TGLOOP) == 0)) ? 0 : 1);
                }

                if (((NewState & (CODEC_POWERUP | CODEC_RING)) == CODEC_POWERUP)
#if defined(_USE_DISCRET_SLIC_) && defined(_PFEIF_PROBLEM_)
                     || ((SOP_Register[Slot ^ 1].BCR4.Bits.TH_DIS == 1) && ((DUSLIC_State[Slot ^ 1] & (CODEC_POWERUP | CODEC_RING)) == CODEC_POWERUP))
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(_PFEIF_PROBLEM_) ---*/
                    ){
#if defined(_ENABLE_EC_)
                    SOP_Register[Slot].BCR5.Bits.UTDX_EN = 1;
                    SOP_Register[Slot].BCR5.Bits.LEC_OUT = 1;
#endif /*--- #if defined(_ENABLE_EC_) ---*/
                    SOP_Register[Slot].BCR5.Bits.LEC_EN =  1;
                    SOP_Register[Slot].BCR5.Bits.DTMF_EN = 1;
                } else {
#if defined(_ENABLE_EC_)
                    if ((POP_Register[Slot].CIS_LEC_MODE.Bits.LEC_ADAPT == 0) && (SOP_Register[Slot].BCR5.Bits.LEC_EN == 1)) {
                        POP_Register[Slot].CIS_LEC_MODE.Bits.LEC_ADAPT = 1; /*--- next start with old coeffizients ---*/
                        Write_DUSLIC(&(POP_Register[Slot].CIS_LEC_MODE.Reg), DUSLIC_POP_WRITE(Slot), POP_CIS_LEC_MODE, 1);
                    }
                    SOP_Register[Slot].BCR5.Bits.UTDX_EN = 0;
                    SOP_Register[Slot].BCR5.Bits.LEC_OUT = 0;
#endif /*--- #if defined(_ENABLE_EC_) ---*/
                    SOP_Register[Slot].BCR5.Bits.LEC_EN =  0;
                    SOP_Register[Slot].BCR5.Bits.DTMF_EN = 0;
                }

                Write_DUSLIC(&(SOP_Register[Slot].BCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR1, 5); /* und jetzt BCR1-5 raus */
                
                if (NewState & CODEC_POWERUP) {
                    Write_DUSLIC_Command((unsigned char)((NewState & CODEC_RING) ?
                                                         DUSLIC_CIDD_RING(Slot) :       /* Ringing State */
                                                         (NewState & CODEC_CHARGE) ?
                                                         DUSLIC_CIDD_ACT_METER(Slot) :  /* PU with metering State */
                                                         DUSLIC_CIDD_ACTIVE(Slot))      /* all other PU States */
                                         );
                } else { /* Powerdown */
                    Write_DUSLIC_Command((unsigned char)((NewState & (CODEC_RING | CODEC_CLIP | CODEC_POLREV | CODEC_TGLOOP)) ? 
                                                         DUSLIC_CIDD_ACTIVE(Slot) :     /* Ring Pause State / PD State / OHT CLIP with polarity reversed */
                                                         DUSLIC_CIDD_PDRx(Slot))        /* Powerdown State with normal polarity */
                                         );
                }
#if defined(_USE_DISCRET_SLIC_) && defined(_PFEIF_PROBLEM_)
                if ((SOP_Register[Slot].BCR4.Bits.TH_DIS == 1) && (DUSLIC_State[Slot ^ 1] == CODEC_POWERDOWN)) {
                    DebugDUSLIC(("PFEIF_WA_%s ", ((NewState & (CODEC_POWERUP | CODEC_RING)) == CODEC_POWERUP) ? "ON" : "OFF"));
                    if ((NewState & (CODEC_POWERUP | CODEC_RING)) == CODEC_POWERUP) {
                        SOP_Register[Slot ^ 1].BCR5.Bits.UTDX_EN = 1;
                        SOP_Register[Slot ^ 1].BCR5.Bits.LEC_EN =  1;
                        SOP_Register[Slot ^ 1].BCR5.Bits.DTMF_EN = 1;
                    } else {
                        SOP_Register[Slot ^ 1].BCR5.Bits.UTDX_EN = 0;
                        SOP_Register[Slot ^ 1].BCR5.Bits.LEC_EN =  0;
                        SOP_Register[Slot ^ 1].BCR5.Bits.DTMF_EN = 0;
                    }
                    Write_DUSLIC(&(SOP_Register[Slot ^ 1].BCR5.Reg), DUSLIC_SOP_WRITE(Slot ^ 1), SOP_BCR5, 1);
                }
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(_PFEIF_PROBLEM_) ---*/
            }
        
            /************************************************************************
             ************************************************************************/
            if (change & CODEC_LMR) {
                DebugDUSLIC(("%s ", ((NewState & CODEC_LMR) ? "LMR" : "LMROFF")));
                if (NewState & CODEC_LMR) {
                    SOP_Register[Slot].BCR2.Bits.AC_XGAIN = 1;
                    SOP_Register[Slot].LMCR1.Bits.LM_EN = 1;
                    SOP_Register[Slot].LMCR1.Bits.LM_THM = 1;
                    SOP_Register[Slot].LMCR1.Bits.LM_MASK = 1;
                    SOP_Register[Slot].LMCR1.Bits.LM_ONCE = 0;
                    SOP_Register[Slot].LMCR2.Bits.LM_SEL = 0;
                    SOP_Register[Slot].LMCR2.Bits.LM_FILT = 0;
                    //SOP_Register[Slot].LMCR3.Bits.LM_ITIME = 0; /* x * 16 ms integration */
                    Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 2);
                } else {
                    SOP_Register[Slot].BCR2.Bits.AC_XGAIN = 0;
                    SOP_Register[Slot].LMCR1.Bits.LM_EN = 0;
                    Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 1);
                }
                Write_DUSLIC(&(SOP_Register[Slot].BCR2.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR2, 1);
            }
            /************************************************************************
             ************************************************************************/
#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)
            if (change & (CODEC_CLIP | CODEC_V23)) {
                DebugDUSLIC(("%s ", ((NewState & CODEC_CLIP) ? (((NewState & CODEC_V23) ? "CLIP_V23" : "CLIP_DTMF")) : "CLIPOFF")));
                SOP_Register[Slot].PCMR1.Reg = (unsigned char)((NewState & CODEC_V23) ?  _V23_CLIP_SLOT_ : SOP_Register[Slot].PCMR2.Reg);
                PCMR1_Change[Slot] = 1;
                change |= (NewState & CODEC_RXOFF);    /* evt. entsprechend RXOFF setzen */
            };
#endif /*#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)*/
        
            /************************************************************************
             ************************************************************************/
            if (change & (CODEC_TGLOOP | CODEC_RXOFF)) {
                DebugDUSLIC(("%s ", (((NewState & CODEC_TGLOOP) ? "TGLOOP" : "TGLOOPOFF"))));
                if (NewState & CODEC_TGLOOP) { /* bei RING hinter dem TG loopen */
                    SOP_Register[Slot].TSTR3.Bits.AC_DLB_8K = 1;
                    SOP_Register[Slot].TSTR4.Bits.COR_64 = (unsigned char)((NewState & CODEC_RXOFF) ? 1 : 0);
                    SOP_Register[Slot].LMCR1.Bits.TEST_EN = 1;
                } else { /* Umleitung zuende -> 'Aufraeumen' */
                    SOP_Register[Slot].TSTR3.Bits.AC_DLB_8K = 0;
                    SOP_Register[Slot].TSTR4.Bits.COR_64 = 0;
#if defined(_USE_DISCRET_SLIC_)
                    if (SOP_Register[Slot].TSTR4.Bits.OPIM_AN == 0) /* Testmode bei diskreten Slic's nicht ausschalten */
#endif /*--- #if defined(_USE_DISCRET_SLIC_) ---*/
                        SOP_Register[Slot].LMCR1.Bits.TEST_EN = 0;
                }
                change |= (NewState & CODEC_RXOFF);    /* evt. entsprechend RXOFF setzen */
                Write_DUSLIC(&(SOP_Register[Slot].TSTR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_TSTR3, 2);
                Write_DUSLIC(&(SOP_Register[Slot].LMCR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_LMCR1, 1);
            }
        
            /************************************************************************
             RXOFF nach CODEC_TGLOOP behandlen, da dort evt. Bit CODEC_RXOFF im change
             veraendert wurde!
             ************************************************************************/
            if (change & (CODEC_TG1ON | CODEC_TG2ON | CODEC_RXOFF)) {
                DebugDUSLIC(("TG1%s_TG2%s %s ", ((NewState & CODEC_TG1ON) ? "ON" : "OFF"),
                                                ((NewState & CODEC_TG2ON) ? "ON" : "OFF"),
                                                (((NewState & CODEC_RXOFF) == 0) ? "RXON" :
                                                 ((NewState & CODEC_TGLOOP) ? "RXOFF" : "RXOFF_8K"))));
                /* RXOFF bei TGLOOP wird dort gemacht */
                SOP_Register[Slot].DSCR.Bits.COR8 = (unsigned char)(((NewState & CODEC_RXOFF) &&
                                                     ((NewState & (CODEC_TGLOOP | CODEC_V23 )) == 0)) ? 1 : 0);
                SOP_Register[Slot].DSCR.Bits.PTG = 1;
                SOP_Register[Slot].DSCR.Bits.TG1_EN = (unsigned char)((NewState & CODEC_TG1ON) ? 1 : 0);
                SOP_Register[Slot].DSCR.Bits.TG2_EN = (unsigned char)((NewState & CODEC_TG2ON) ? 1 : 0);
                Write_DUSLIC(&(SOP_Register[Slot].DSCR.Reg), DUSLIC_SOP_WRITE(Slot), SOP_DSCR, 1);
            }

            /************************************************************************
             ************************************************************************/
            if (change & CODEC_PCMLOOP) {
#if defined(_USE_XSC_)
                if (MaxUsableXSC) {
                    DebugDUSLIC(("%s ", ((NewState & CODEC_PCMLOOP) ? "XSC_PCMLOOP" : "XSC_PCMLOOPOFF")));
                    if (NewState & CODEC_PCMLOOP) {
                        /* switch on Slave B1 to B2 and back*/
                        FreeXSC_Slot1(Slot);
                        XSC_used_Slot1[Slot] = GetNextXSC(0);
                        SOP_Register[Slot].BCR3.Bits.PCMX_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONF_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONFX_EN = 0;
                    } else {
                        /* switch off Slave B1 to B2 and back*/
                        FreeXSC_Slot1(Slot);
                        SOP_Register[Slot].BCR3.Bits.PCMX_EN = 1;
                        SOP_Register[Slot].BCR3.Bits.CONF_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONFX_EN = 0;
                    }
                    PCMX1_Change[Slot] = 1;
                } else
#endif /*#if defined(_USE_XSC_)*/
                {
                    DebugDUSLIC(("%s ", ((NewState & CODEC_PCMLOOP) ? "PCMLOOP" : "PCMLOOPOFF")));
                    if (NewState & CODEC_PCMLOOP) {
                        SOP_Register[Slot].BCR3.Bits.PCMX_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONF_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONFX_EN = 1;
                    } else {
                        SOP_Register[Slot].BCR3.Bits.PCMX_EN = 1;
                        SOP_Register[Slot].BCR3.Bits.CONF_EN = 0;
                        SOP_Register[Slot].BCR3.Bits.CONFX_EN = 0;
                    }
                }
                Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
            }
        } /* if ((change = (DUSLIC_State[Slot] ^ NewState)) != 0) */
        /****************************************************************************
         ****************************************************************************/
        if (PCMR1_Change[Slot]) {
            DebugDUSLIC(("\r\nSlot%d (Time: %d): rx %#02x (%#02x)\r\n", Slot, clock(), SOP_Register[Slot].PCMR1.Reg, SOP_Register[Slot].PCMR2.Reg));
            Write_DUSLIC(&(SOP_Register[Slot].PCMR1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_PCMR1, PCMR1_Change[Slot]);
            PCMR1_Change[Slot] = 0;
        }
        if (PCMX1_Change[Slot]) {
            if (NewState & CODEC_PCMLOOP) {
#if defined(_USE_XSC_)
                if (MaxUsableXSC) {
                    if (XSC_used_Slot1[Slot] >= 0) {
                        /* switch on Slave B1 to B2 and back*/
                        if ((XSC_PCMX[Slot] & 0x80) || (XSC_PCMR[Slot] & 0x80)) {
                            Analog_CPU_XSC_Off(XSC_used_Slot1[Slot]);
                            SOP_Register[Slot].BCR3.Bits.CONFX_EN = 1;
                            Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
                            DebugDUSLIC(("\r\nSlot%d (Time: %d): confx tx %#02x (%#02x)\r\n", Slot, clock(), SOP_Register[Slot].PCMX1.Reg, SOP_Register[Slot].PCMX2.Reg));
                            Write_DUSLIC(&(SOP_Register[Slot].PCMX1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_PCMX1, 4);
                        } else {
                            if (SOP_Register[Slot].BCR3.Bits.CONFX_EN & 1) {
                                SOP_Register[Slot].BCR3.Bits.CONFX_EN = 0;
                                Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
                            }
                            Analog_CPU_XSC_Write(XSC_PCMR[Slot], XSC_PCMX[Slot], XSC_used_Slot1[Slot]);
                        }
                    }
                }
#endif /*#if defined(_USE_XSC_)*/
            } else {
                if ((Activate_3Pty[Slot] ^ SOP_Register[Slot].BCR3.Bits.CONF_EN) & 0x01) { 
                    SOP_Register[Slot].BCR3.Bits.PCMX_EN = (unsigned char)(Activate_3Pty[Slot] ? 0 : 1);
                    SOP_Register[Slot].BCR3.Bits.CONF_EN = (unsigned char)(Activate_3Pty[Slot] ? 1 : 0);
                    Write_DUSLIC(&(SOP_Register[Slot].BCR3.Reg), DUSLIC_SOP_WRITE(Slot), SOP_BCR3, 1);
                }
                DebugDUSLIC(("\r\nSlot%d (Time: %d): tx %#02x (%#02x)\r\n", Slot, clock(), SOP_Register[Slot].PCMX1.Reg, SOP_Register[Slot].PCMX2.Reg));
                Write_DUSLIC(&(SOP_Register[Slot].PCMX1.Reg), DUSLIC_SOP_WRITE(Slot), SOP_PCMX1, PCMX1_Change[Slot]);
            }
            PCMX1_Change[Slot] = 0;
        }
#if defined(_USE_XSC_)
    } else if (MaxUsableXSC) { /* if (((unsigned)Slot) < MaxCodecSlots) */
        if ((DUSLIC_State[Slot] ^ NewState) & CODEC_PCMLOOP) {
            DUSLIC_State[Slot] = NewState;
            DebugDUSLIC(("\r\nSlot%d: %x %s ",Slot, NewState, ((NewState & CODEC_PCMLOOP) ? "XSC_PCMLOOP" : "XSC_PCMLOOPOFF")));
            if (NewState & CODEC_PCMLOOP) {
                /* switch on Slave B1 to B2 and back*/
                FreeXSC_Slot1(Slot);
                XSC_used_Slot1[Slot] = GetNextXSC(0);
                XSC_PCMX_Change[Slot] = 1;
            } else {
                /* switch off Slave B1 to B2 and back*/
                FreeXSC_Slot1(Slot);
            }
        } 
        if (XSC_PCMX_Change[Slot]) {
            if (NewState & CODEC_PCMLOOP) {
                if (XSC_used_Slot1[Slot] >= 0) {
                    /* switch on Slave B1 to B2 and back*/
                    if (XSC_PCMX[Slot] & 0x80) {
                        Analog_CPU_XSC_Off(XSC_used_Slot1[Slot]);
                    } else {
                        Analog_CPU_XSC_Write(XSC_PCMR[Slot], XSC_PCMX[Slot], XSC_used_Slot1[Slot]);
                    }
                }
            }
            XSC_PCMX_Change[Slot] = 0;
       }
#endif /*#if defined(_USE_XSC_)*/
    } /* if (((unsigned)Slot) < MaxCodecSlots) {} else if (MaxUsableXSC) */
}

/****************************************************************************
 ****************************************************************************/
void Set_Timeslot_DUSLIC(int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot) {

#if defined(_USE_XSC_)
    if (((unsigned)Slot) >= MaxCodecSlots) {
        if (MaxUsableXSC) {
            if (R1_Timeslot != -1) XSC_PCMR[Slot] = R1_Timeslot;
            if (X1_Timeslot != -1) {
                XSC_PCMX[Slot] = X1_Timeslot;
                XSC_PCMX_Change[Slot] = 1;
            }
        }
        return;
    }
#endif /*--- #if defined(_USE_XSC_) ---*/
    if (R1_Timeslot != -1) {
#if defined(_USE_XSC_)
        XSC_PCMR[Slot] = R1_Timeslot;
#endif /*--- #if defined(_USE_XSC_) ---*/
#if defined(BT_ACCESS)
        if ((R1_Timeslot & 0x80) && ((R1_Timeslot & (maxSlots-1)) >= MaxCodecSlots)) {
            R1_Timeslot = BT_IOM_OFFSET + (R1_Timeslot & 0x7f);
            if (X1_Timeslot != -1) {
                X1_Timeslot = BT_IOM_OFFSET + (X1_Timeslot & 0x7f);
            }
        }
#endif /*--- #if defined(BT_ACCESS) ---*/
#if defined(_USE_POTS_)
        if ((R1_Timeslot & 0x40) && ((R1_Timeslot == X1_Timeslot) || (X1_Timeslot == -1)))  {
            int i;
            if (POTS_Map_Slot1[Slot] != -1) {
                i = POTS_Map_Slot1[Slot];
                SOP_Register[i].PCMR1.Reg = SOP_Register[i].PCMR2.Reg; 
                PCMR1_Change[i] = 1;
                SOP_Register[i].PCMX1.Reg = SOP_Register[i].PCMX2.Reg; 
                PCMX1_Change[i] = 1;
                POTS_Map_Slot1[Slot] = -1;
#if defined(_USE_XSC_)
                FreeXSC_Slot1(Slot);
#endif /*#if defined(_USE_XSC_)*/
            }
            R1_Timeslot &= ~0x40;
            for (i = FirstPotsCodecSlot; i < MaxPotsCodecSlot; i++) {
                if (SOP_Register[i].PCMX1.Reg == R1_Timeslot) {
                    POTS_Map_Slot1[Slot] = i;
                    SOP_Register[i].PCMR1.Reg = (unsigned char)(0x80 | Slot);
                    PCMR1_Change[i] = 1;
#if defined(_USE_XSC_)
                    if (MaxUsableXSC) {
                        FreeXSC_Slot1(Slot);
                        XSC_used_Slot1[Slot] = GetNextXSC(1);
                        if (XSC_used_Slot1[Slot] >= 0) {
                            DebugDUSLIC(("\r\nSlot%d: POTS1_PCMLOOP ", Slot));
                            Analog_CPU_XSC_Write((unsigned char)(0x40 | R1_Timeslot), (unsigned char)(0x40 | R1_Timeslot), XSC_used_Slot1[Slot]);
                            break;
                        }
                    }
#endif /*#if defined(_USE_XSC_)*/
					SOP_Register[i].PCMX1.Reg = (unsigned char)(0x80 | i); 
					PCMX1_Change[i] = 1;
					R1_Timeslot = (unsigned char)(0x80 | i);
                    break;
                }
            }
        } else {
            if (R1_Timeslot & 0x40) R1_Timeslot &= ~0x40;
            if (POTS_Map_Slot1[Slot] != -1) {
                int i;
                i = POTS_Map_Slot1[Slot];
                SOP_Register[i].PCMR1.Reg = SOP_Register[i].PCMR2.Reg; 
                PCMR1_Change[i] = 1;
                SOP_Register[i].PCMX1.Reg = SOP_Register[i].PCMX2.Reg; 
                PCMX1_Change[i] = 1;
                POTS_Map_Slot1[Slot] = -1;
#if defined(_USE_XSC_)
                FreeXSC_Slot1(Slot);
#endif /*#if defined(_USE_XSC_)*/
                DebugDUSLIC(("\r\nSlot%d: POTS1_PCMLOOPOFF ", Slot));
            }
        }
#endif /*--- #if defined(_USE_POTS_) ---*/
        if ((DUSLIC_State[Slot] & CODEC_V23) == 0) {
            SOP_Register[Slot].PCMR1.Reg = R1_Timeslot;
        }
        SOP_Register[Slot].PCMR2.Reg = R1_Timeslot;
        if (R2_Timeslot == -1) {
            SOP_Register[Slot].PCMR3.Reg = R1_Timeslot;
#if defined(_USE_POTS_)
            if (POTS_Map_Slot2[Slot] != -1) {
                int i;
                i = POTS_Map_Slot2[Slot];
                SOP_Register[i].PCMR1.Reg = SOP_Register[i].PCMR2.Reg; 
                PCMR1_Change[i] = 1;
                SOP_Register[i].PCMX1.Reg = SOP_Register[i].PCMX2.Reg; 
                PCMX1_Change[i] = 1;
                POTS_Map_Slot2[Slot] = -1;
#if defined(_USE_XSC_)
                FreeXSC_Slot2(Slot);
#endif /*#if defined(_USE_XSC_)*/
                DebugDUSLIC(("\r\nSlot%d: POTS2_PCMLOOPOFF ", Slot));
            }
#endif /*--- #if defined(_USE_POTS_) ---*/
        } else {
#if defined(BT_ACCESS)
            if ((R2_Timeslot & 0x80) && ((R2_Timeslot & (maxSlots-1)) >= MaxCodecSlots)) {
                R2_Timeslot = BT_IOM_OFFSET + (R2_Timeslot & 0x7f);
                if (X2_Timeslot != -1) {
                    X2_Timeslot = BT_IOM_OFFSET + (X2_Timeslot & 0x7f);
                }
            }
#endif /*--- #if defined(BT_ACCESS) ---*/
#if defined(_USE_POTS_)
            if ((R2_Timeslot & 0x40) && (R2_Timeslot == X2_Timeslot))  {
                int i;
                if (POTS_Map_Slot2[Slot] != -1) {
                    i = POTS_Map_Slot2[Slot];
                    SOP_Register[i].PCMR1.Reg = SOP_Register[i].PCMR2.Reg; 
                    PCMR1_Change[i] = 1;
                    SOP_Register[i].PCMX1.Reg = SOP_Register[i].PCMX2.Reg; 
                    PCMX1_Change[i] = 1;
                    POTS_Map_Slot2[Slot] = -1;
#if defined(_USE_XSC_)
                    FreeXSC_Slot2(Slot);
#endif /*#if defined(_USE_XSC_)*/
                }
                R2_Timeslot &= ~0x40;
                for (i = FirstPotsCodecSlot; i < MaxPotsCodecSlot; i++) {
                    if ((SOP_Register[i].PCMX1.Reg == R2_Timeslot) &&
                        (POTS_Map_Slot1[Slot] != i)) {
                        POTS_Map_Slot2[Slot] = i;
                        SOP_Register[i].PCMR1.Reg = (unsigned char)(0x80 + maxSlots + Slot);
                        PCMR1_Change[i] = 1;
#if defined(_USE_XSC_)
                        if (MaxUsableXSC) {
                            XSC_used_Slot2[Slot] = GetNextXSC(1);
                            if (XSC_used_Slot2[Slot] >= 0) {
                                DebugDUSLIC(("\r\nSlot%d: POTS2_PCMLOOP ", Slot));
                                Analog_CPU_XSC_Write((unsigned char)(0x40 | R2_Timeslot), (unsigned char)(0x40 | R2_Timeslot), XSC_used_Slot2[Slot]);
								break;
                            }
                        }
#endif /*#if defined(_USE_XSC_)*/
						SOP_Register[i].PCMX1.Reg = (unsigned char)(0x80 | i); 
						PCMX1_Change[i] = 1;
						R2_Timeslot = (unsigned char)(0x80 | i);
                        break;
                    }
                }
            } else {
                if (R2_Timeslot & 0x40) R2_Timeslot &= ~0x40;
                if (POTS_Map_Slot2[Slot] != -1) {
                    int i;
                    i = POTS_Map_Slot2[Slot];
                    SOP_Register[i].PCMR1.Reg = SOP_Register[i].PCMR2.Reg; 
                    PCMR1_Change[i] = 1;
                    SOP_Register[i].PCMX1.Reg = SOP_Register[i].PCMX2.Reg; 
                    PCMX1_Change[i] = 1;
                    POTS_Map_Slot2[Slot] = -1;
#if defined(_USE_XSC_)
                    FreeXSC_Slot2(Slot);
#endif /*#if defined(_USE_XSC_)*/
                    DebugDUSLIC(("\r\nSlot%d: POTS2_PCMLOOPOFF ", Slot));
                }
            }
#endif /*--- #if defined(_USE_POTS_) ---*/
            SOP_Register[Slot].PCMR3.Reg = R2_Timeslot;
        }
        SOP_Register[Slot].PCMR4.Reg = OFFTIMESLOT;
        PCMR1_Change[Slot] = 4;
    };
    if (X1_Timeslot != -1) {
#if defined(_USE_XSC_)
        XSC_PCMX[Slot] = X1_Timeslot;
#endif /*--- #if defined(_USE_XSC_) ---*/
#if defined(_USE_POTS_)
        if (X1_Timeslot & 0x40) X1_Timeslot = (unsigned char)(0x80 | Slot);
        if ((X2_Timeslot != -1) && (X2_Timeslot & 0x40)) X2_Timeslot = (0x80 + maxSlots + Slot);
#endif /*--- #if defined(_USE_POTS_) ---*/
        SOP_Register[Slot].PCMX1.Reg = X1_Timeslot;
        SOP_Register[Slot].PCMX2.Reg = X1_Timeslot;
        SOP_Register[Slot].PCMX3.Reg = (unsigned char)((X2_Timeslot == -1) ? (0x80 + maxSlots + Slot) : X2_Timeslot);
        SOP_Register[Slot].PCMX4.Reg = (unsigned char)(0x80 + (2*maxSlots) + Slot);
        PCMX1_Change[Slot] = 4;
    };
    Activate_3Pty[Slot] = (unsigned char)(((R2_Timeslot == -1) && (X2_Timeslot == -1)) ? FALSE : TRUE);
}

/****************************************************************************
 ****************************************************************************/
void SetStatusLED_DUSLIC(unsigned int StatusLED, char OnOff) {

    if (OnOff) {
        /* LED an */
        LED_Change &= ~StatusLED;
    } else {
        /* LED aus */
        LED_Change |= StatusLED;
    }
    Analog_CPU_LED(LED_Change);
}

/****************************************************************************
 ****************************************************************************/
#ifdef AnalogDEBUG
char *ReadRegister_DUSLIC(void) {

    return "\0";
}
#endif /*#ifdef AnalogDEBUG */

#endif /*#if defined(_USE_DUSLIC_)*/
