/*---------------------------------------------------------------------------*\
   V.23 Sender ( Linear Phasen Codierung )     1200 baud
   fuer ONHOOK senden
   created by mb
 * $Id: v23pcm.c 1.57 2005/10/19 15:29:06Z strevisany Exp $

 * $Log: v23pcm.c $
 * Revision 1.57  2005/10/19 15:29:06Z  strevisany
 * Revision 1.56  2005/07/18 09:26:04Z  strevisany
 * Revision 1.55  2005/07/13 16:02:50Z  strevisany
 * Revision 1.54  2005/07/01 09:41:55Z  strevisany
 * Revision 1.53  2005/06/28 13:01:02Z  strevisany
 * Revision 1.52  2005/03/01 10:44:48Z  strevisany
 * Revision 1.51  2005/02/28 17:49:32Z  ugillieron
 * Revision 1.50  2005/02/28 17:39:38Z  ugillieron
 * Revision 1.49  2005/01/28 16:10:13Z  strevisany
 * - Clip per SW-Workaround auch bei Linux
 * Revision 1.48  2004/11/25 10:46:52Z  broesicke
 * Revision 1.47  2004/11/23 18:32:52Z  strevisany
 * Revision 1.46  2004/11/23 18:16:10Z  strevisany
 * Revision 1.45  2004/11/18 16:27:36Z  strevisany
 * Revision 1.44  2004/10/08 10:06:27Z  strevisany
 * Revision 1.43  2004/10/05 12:37:46Z  strevisany
 * Revision 1.42  2004/10/01 13:54:47Z  strevisany
 * Revision 1.41  2004/10/01 11:36:27Z  broesicke
 * Revision 1.40  2004/10/01 08:58:10Z  strevisany
 * Revision 1.39  2004/09/30 15:43:07Z  broesicke
 * Revision 1.38  2004/02/10 14:50:45Z  strevisany
 * Revision 1.37  2004/01/05 11:55:06Z  strevisany
 * Revision 1.36  2003/10/21 11:13:11Z  strevisany
 * - V23 von 'Hand' für blöde Philips Telefone wenn IPAC-BKanal-Controller erkannt wird
 * Revision 1.35  2003/07/11 13:46:34Z  strevisany
 * Revision 1.34  2003/06/30 12:47:09Z  strevisany
 * - CLIP Offhook nacht ETS 300659-2 implementiert
 * Revision 1.33  2003/06/10 12:45:24Z  strevisany
 * - IPAC Errata: kein disablen des MON-Chanel
 * Revision 1.32  2003/05/12 14:38:54Z  strevisany
 * Revision 1.31  2003/05/12 11:41:08Z  strevisany
 * Revision 1.30  2003/05/12 11:36:13Z  strevisany
 * Revision 1.29  2003/05/12 10:00:34Z  strevisany
 * Revision 1.28  2003/05/12 08:08:04Z  strevisany
 * - FSK Workaround Wahlweise mit B- oder D-Kanalkontroler be Blackfin
 * Revision 1.27  2003/05/08 16:20:45Z  strevisany
 * Revision 1.26  2003/05/05 12:51:50Z  strevisany
 * Revision 1.25  2003/05/05 07:32:41Z  strevisany
 * Revision 1.24  2003/04/16 15:10:14Z  strevisany
 * Revision 1.23  2003/03/10 10:49:03Z  strevisany
 * - Blackfin unterstützung
 * Revision 1.22  2002/11/28 16:09:13Z  strevisany
 * - V23 jetzt auch für ARM, da DuSlic da muell macht
 * Revision 1.21  2002/11/26 16:31:43Z  strevisany
 * Revision 1.20  2002/11/26 16:03:02Z  strevisany
 * - V23 jetzt auch bei DuSlic von 'Hand' (Noch nicht für ARM)
 * Revision 1.19  2001/08/15 11:42:38Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.18  2000/12/07 15:41:49Z  Strevisany
 * - fuer GB nur 80 Markbits
 * Revision 1.17  2000/11/07 13:44:21Z  Strevisany
 * DUSLIC Unterstützung
 * Revision 1.16  2000/03/02 13:09:51Z  Strevisany
 * CLIP mit Uhrzeit
 * Revision 1.12  1999/06/28 10:41:40  Strevisany
 * Aenderungen für Aladin1
 * Revision 1.11  1999/03/10 12:52:27  ooseven
 * Synchronisation mit ST0 und Korrektur für 40,5504 MHz dazu
 * Revision 1.10  1999/02/09 16:19:29  ooseven
 * Initialisierung des Timers jetzt im Hauptmodul
 * Revision 1.8  1998/11/09 09:54:33  ooseven
 * Statusausgabe weg
 * Revision 1.7  1998/11/06 17:10:05  ooseven
 * CLIP V23 jetzt besser
 * Revision 1.2  1998/06/11 15:11:10  ooseven
 * Versions ID's eingefuehrt
\*---------------------------------------------------------------------------*/
#include "ab_cpu.h"
#if defined(_USE_FPGA_)
#include "debug.h"
#if CONFIG_FBOX_UBIK2 == 4 
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include <linux/ubik2_ul.h>
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include "basetype.h" 
#endif
#include "capidef.h"
#include "v23pcm.h"
#include "ab_timer.h"

#if defined(_USE_FPGA_)
#if CONFIG_FBOX_UBIK2 == 4 
#include <linux/pcmroute.h>
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include "pcmroute.h"
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#endif

#if defined(_V23CLIP_)
#if (defined(DEBUG) || !defined(NDEBUG)) && !defined(NO_ANALOG_DEBUG)
    /*--- #define DebugFSK(a) DebugPrintf a ---*/
    #define DebugFSK(a...)
#else
    /*--- #define DebugFSK(a) CA_PRINTF a ---*/
    #define DebugFSK(a...)
#endif

#if defined(BLKFN) && !defined(FSK_WORKAROUND_B) && !defined(FSK_WORKAROUND_D)
    #define section(a)
#endif /*--- #if defined(BLKFN) && !defined(FSK_WORKAROUND_B) && !defined(FSK_WORKAROUND_D) ---*/

/*--- #define BIT_NULL 21 ---*/                                     /*----- 2100 Hz -----*/
/*--- #define BIT_EINS 13 ---*/                                     /*----- 1300 Hz -----*/
/*--- #define PHASENSTEP 4 ---*/                                    /*--- ((BIT_NULL - BIT_EINS) / 2)) ---*/

#define BIT_NULL ((*CountryAddrPtr == _COUNTRY_AUS_) ? 22 : 21)     /*----- 2100 Hz -----*/
#define BIT_EINS ((*CountryAddrPtr == _COUNTRY_AUS_) ? 12 : 13)     /*----- 1300 Hz -----*/

#define PHASENSTEP ((*CountryAddrPtr == _COUNTRY_AUS_) ? 5 : 4)     /*--- ((BIT_NULL - BIT_EINS) / 2)) ---*/
//#define _V23CLIP_TIME_OUTPUT_

static struct V23vars {
     int i;
     unsigned char phase;
     char stepcount;
     signed char usedslot;
     unsigned char count;
     char bitcount;
     unsigned char *pdata;
     unsigned char len;
#ifdef PHASENSTEP
     unsigned char Lastfreq;
#endif
#if defined(_USE_FPGA_) 
     signed short routerbuf[LIN_TRANSFER_SIZE / sizeof(short)];              
     unsigned boost;
     unsigned routeridx;
     unsigned int routerprepared;   /*--- wenn Quelle ein mehrfaches Ziel - eigentlich nicht nötig ---*/
#endif/*--- #if defined(_USE_FPGA_)  ---*/
} section("data1_fast") V23;

#if defined(_USE_FPGA_) 
/*--------------------------------------------------------------------------------*\
 * Patch fuer 504: im On-Hook-Fall muessen die FSK-Daten verstaerkt werden
\*--------------------------------------------------------------------------------*/
void PCMRoute_v23_boost(unsigned int boost) {
    /*--- printk("%s:%d\n", __func__, boost); ---*/
    V23.boost = boost ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
  CLIP V23 Callback in der Routertabelle 
  Der Wechsel von Silence zu den FSK-Werten 
  erfolgt erst mit V23Sendstart() das aus analog_ab getriggert wird
  Es wird nur ein CLIP gemacht, deshalb reicht eine Instanz

    FSK: Übertragung mit 1200 Baud
    Clip braucht 400ms(GB: 317ms) für Preambel + max. 400ms für Daten / 1 Byte dauert 8,333ms, 12 Byte 100ms
    Clip dauert max. 608ms (20 Ziffern), min. 459ms(Reason for misssing) ohne Uhrzeit  (25 Zeichen)
    Clip dauert max. 692ms (20 Ziffern), min. 542ms(Reason for misssing) mit Uhrzeit (35 Zeichen)

\*--------------------------------------------------------------------------------*/
unsigned short PCMRoute_v23_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    unsigned int i;
    if(V23.usedslot  == -1) {
        *buf = NULL;
        /*--- nur Ruhe zurück! (Router füllt automatisch mit Silence) ---*/
        return 0;
    }
    if(V23.routerprepared) {
        *buf = (unsigned char *)V23.routerbuf;
        return LIN_TRANSFER_SIZE;
    }
    V23.routeridx = 0;
    for (i = 0; i < LIN_TRANSFER_SIZE / sizeof(short); i++ ) {
        /* every call a 8 kHz FSK sample  */ 
        if (V23sendFSK() == _END_V23_) {
            DebugFSK("V23sendFSK-End idx=%d\n", V23.routeridx);
            break;
        }
    }
    while(V23.routeridx < sizeof(V23.routerbuf)/ sizeof(short)) {
        /* Rest mit Ruhe auffüllen */ 
        V23.routerbuf[V23.routeridx++] = 0;
    }
    *buf = (unsigned char *)V23.routerbuf;
    V23.routerprepared = 1;
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
  wenn Quelle ein mehrfaches Ziel - eigentlich nicht nötig
\*--------------------------------------------------------------------------------*/
void PCMRoute_v23_rxfree_slotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    V23.routerprepared = 0;
}
#endif/*--- #if defined(_USE_FPGA_)  ---*/

#if defined(BLKFN)
static unsigned int section("data1_fast") V23_Workaround_Mode;
#endif /*--- #if defined(BLKFN) ---*/ 

#if defined(_M_I86)
  static unsigned int RIUFlag;
  #if defined( _USE_IPAC_ )
    static unsigned int CLIP_Time_Correction;
  #endif /*#if defined( _USE_IPAC_ )*/
#else
  #ifndef _near
    #define _near
  #endif
  #ifndef _fastcall 
    #define _fastcall 
  #endif 
#endif /*--- #else ---*//*--- #if defined(_M_I86) ---*/

#if defined(_M_I86) || (defined(ARM) && (!defined(_USE_UBIK2_AB_) || defined(USE_PCM_SYNTH)))
static const unsigned char SinPCMrevtab80[80] = {
    0x55,  0x76,  0x66,  0x68,  0x16,  0x1d,  0x19,  0x05,  0x07,  0x01,
    0x03,  0x0d,  0x0c,  0x0f,  0x09,  0x08,  0x0b,  0x0b,  0x0a,  0x0a,
    0x0a,  0x0a,  0x0a,  0x0b,  0x0b,  0x08,  0x09,  0x0f,  0x0c,  0x0d,
    0x03,  0x01,  0x07,  0x05,  0x19,  0x1d,  0x16,  0x68,  0x66,  0x76,
    0x55,  0xf6,  0xe6,  0xe8,  0x96,  0x9d,  0x99,  0x85,  0x87,  0x81,
    0x83,  0x8d,  0x8c,  0x8f,  0x89,  0x88,  0x8b,  0x8b,  0x8a,  0x8a,
    0x8a,  0x8a,  0x8a,  0x8b,  0x8b,  0x88,  0x89,  0x8f,  0x8c,  0x8d,
    0x83,  0x81,  0x87,  0x85,  0x99,  0x9d,  0x96,  0xe8,  0xe6,  0xf6,
};
#endif /*--- #if defined(_M_I86) || defined(ARM) ---*/

#if (defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)) || (defined(_USE_UBIK2_AB_) && !defined(USE_PCM_SYNTH))
static const unsigned char section("data1_fast") SinPCMtab80[80] = {
    0xaa,  0x6e,  0x66,  0x16,  0x68,  0xb8,  0x98,  0xa0,  0xe0,  0x80,
    0xc0,  0xb0,  0x30,  0xf0,  0x90,  0x10,  0xd0,  0xd0,  0x50,  0x50,
    0x50,  0x50,  0x50,  0xd0,  0xd0,  0x10,  0x90,  0xf0,  0x30,  0xb0,
    0xc0,  0x80,  0xe0,  0xa0,  0x98,  0xb8,  0x68,  0x16,  0x66,  0x6e,
    0xaa,  0x6f,  0x67,  0x17,  0x69,  0xb9,  0x99,  0xa1,  0xe1,  0x81,
    0xc1,  0xb1,  0x31,  0xf1,  0x91,  0x11,  0xd1,  0xd1,  0x51,  0x51,
    0x51,  0x51,  0x51,  0xd1,  0xd1,  0x11,  0x91,  0xf1,  0x31,  0xb1,
    0xc1,  0x81,  0xe1,  0xa1,  0x99,  0xb9,  0x69,  0x17,  0x67,  0x6f,
};
#endif
#if defined(_USE_FPGA_) 
/* sinus: linear, not bitreverse, 1000 Hz */ 
static const short section("data1_fast") SinLin80[80] =
{
	   -1,   -78,  -156,  -236,  -312,  -392,  -456,  -528,  -592,  -656,  -720,  -784,  -816,  -848,  -912,  -944, 
	 -976,  -976, -1008, -1008, -1008, -1008, -1008,  -976,  -976,  -944,  -912,  -848,  -816,  -784,  -720,  -656, 
	 -592,  -528,  -456,  -392,  -312,  -236,  -156,   -78,    -1,    78,   156,   236,   312,   392,   456,   528, 
	  592,   656,   720,   784,   816,   848,   912,   944,   976,   976,  1008,  1008,  1008,  1008,  1008,   976, 
	  976,   944,   912,   848,   816,   784,   720,   656,   592,   528,   456,   392,   312,   236,   156,    78, 
};

#endif
#if 0
static const unsigned char REVBYTE[256]  =
{
    0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0,
    0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
    0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8,
    0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
    0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4,
    0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
    0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec,
    0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
    0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2,
    0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
    0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea,
    0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
    0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6,
    0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
    0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee,
    0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
    0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1,
    0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
    0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9,
    0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
    0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5,
    0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
    0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed,
    0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
    0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3,
    0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
    0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb,
    0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
    0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7,
    0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
    0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef,
    0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};
#endif
/*---------------------------------------------------------------------------*\
                  sende ein bit
\*---------------------------------------------------------------------------*/
static unsigned char section("program_fast") _fastcall _near bitraus(unsigned freq) {
#ifdef PHASENSTEP
#if 1 /*--- (PHASENSTEP == ((BIT_NULL - BIT_EINS) / 2)) || (PHASENSTEP == ((BIT_EINS - BIT_NULL) / 2)) ---*/
    if (V23.Lastfreq != (unsigned char)freq) {      /*------ letzte Freq != neue Freq ------*/
        V23.Lastfreq = (unsigned char)freq;         /*- neue Freq in der mitte von beiden --*/
        freq = ((BIT_NULL + BIT_EINS) / 2);
    }                                               /*---- else letzte Freq == neue Freq ---*/
#else
    {
        register unsigned j;
        j = V23.Lastfreq;
        if (j != freq) {
            if ((j + PHASENSTEP) < freq) {          /*- letzte Freq < neue Freq-Phasenstep -*/
                freq = j + PHASENSTEP;              /*-- letzte Freq um Phasenstep erhöhen -*/
            } else if ((j - PHASENSTEP) > freq) {   /*- letzte Freq > neue Freq+Phasenstep -*/
                freq = j - PHASENSTEP;              /* letzte Freq um Phasenstep verringern */
            }                                       /*---- else letzte Freq == neue Freq ---*/
            V23.Lastfreq = (unsigned char)freq;
        }
    }
#endif
#endif /*PHASENSTEP*/
    freq = V23.phase + freq;
    freq = ((freq>=80) ? (freq - 80) : freq);
    V23.phase = (unsigned char)freq;
#if defined(_M_I86)
    OutPortByte(ISAC_MOX1, SinPCMrevtab80[freq]);
#endif /*--- #if defined(_M_I86) ---*/
#if defined(ARM)
#if defined(_USE_UBIK2_AB_)
#if defined(USE_PCM_SYNTH) 
    FIXVAL_REG_SHADOW.b.V23 = SinPCMrevtab80[freq];
#else
    FIXVAL_REG_SHADOW.b.V23 = SinPCMtab80[freq];
#endif
#else /*--- #if defined(_USE_UBIK2_AB_) ---*/
    if (*(IPACX_STI(0)) & STI_STOV10) {
        /*--- *UBIK_UART_THR(1) = '@'; ---*/
        V23sendFSK();
    } else {
        *(IPACX_CDA10(0)) = SinPCMrevtab80[freq];
        *(IPACX_ASTI(0)) = ASTI_ACK10; 
    }
#endif /*--- #else ---*/ /*--- #if defined(_USE_UBIK2_AB_) ---*/
#endif /*--- #if defined(ARM) ---*/
#if defined(__linux__)
#if defined(_USE_FPGA_)
    assert(V23.routeridx < sizeof(V23.routerbuf)/ sizeof(short));
    V23.routerbuf[V23.routeridx++] = SinLin80[freq] << (3 + V23.boost);
#else
#if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)
	Write_V23Byte((unsigned char)(SinPCMtab80[freq]));
#endif /*--- #if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D) ---*/
#endif
#endif /*--- #if defined(__linux__) ---*/
#if defined(BLKFN)
    switch(V23_Workaround_Mode) { 
#if defined(FSK_WORKAROUND_D)
    case IPAC_V23_MODE_D:
        IPAC_WRITE(IPAC_XFIFOD(0), (unsigned char)(SinPCMtab80[freq]));
        break;
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
#if defined(FSK_WORKAROUND_B)
    case IPAC_V23_MODE_B:
        IPAC_WRITE(IPAC_XFIFOB(0, 0), (unsigned char)(SinPCMtab80[freq]));
        break;
#endif /*--- #if defined(FSK_WORKAROUND_B) ---*/
    }
#endif /*--- #if defined(BLKFN) ---*/

    switch (++V23.count) {          /*------- 1200 bps bei 8kHz Takt -------*/
    case 20:                        /*----- 7er ,7er ,6er Schrittfolge -----*/
        V23.count = 0;
    case 7:
    case 14:
        return 0;
    }
    return 1;
    //return (unsigned char)((V23.count)%(unsigned char)7);
}

/*-----------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------*/
#if defined(_M_I86)
static _V23_RET_ _near  V23sendFSK(void) {
#else /*--- #if defined(_M_I86) ---*/
_V23_RET_ section("program_fast") V23sendFSK(void) {
#endif /*--- #else ---*/ /*--- #if defined(_M_I86) ---*/
    
    switch (V23.stepcount) {
    /*-------------------------------------------------------------------------------*\
               Anfangssynchronisation fr V.23 OFFHOOK (010101...)
    \*-------------------------------------------------------------------------------*/
    case 0:
        if ( bitraus( ((V23.i & 0x01) ? BIT_EINS : BIT_NULL) ) ) return _NOTEND_V23_;
        if (V23.i < 299) { /*300 '0' und '1' Bits*/
            V23.i++;
            return _NOTEND_V23_;
        };
        V23.i = ((*CountryAddrPtr == _COUNTRY_GB_) ? 80 : 180); /* GB: 80 Markbits, sonst 180 Markbits, jeweils +-25*/
        break;
    /*-------------------------------------------------------------------------------*\
              Mark Signal (1-Bits)
    \*-------------------------------------------------------------------------------*/
    case 1:
        if (bitraus(BIT_EINS)) return _NOTEND_V23_;
        if (V23.i > 0) {
            V23.i--;
            return _NOTEND_V23_;
        };
        V23.i = V23.pdata[0];
        break;
    /*-------------------------------------------------------------------------------*\
              Daten
    \*-------------------------------------------------------------------------------*/
    case 2:
        /*---------------------------------------------------------------------------*\
                 1 byte raus    StartBit, D0,D1,.... D7, (1)StopBit
        \*---------------------------------------------------------------------------*/
        switch ((signed char)V23.bitcount) {
        case -1:
            /*----- 1 startbit -----*/
            if (bitraus(BIT_NULL)) return _NOTEND_V23_;
            V23.bitcount = 1;
            V23.pdata++;
            return _NOTEND_V23_;
        default:
            /*----- 8 datenbits -----*/
            if ( bitraus(((*V23.pdata & (unsigned char)V23.bitcount) ?
                                         BIT_EINS : BIT_NULL)
                        ) == 0
               )
            {
                V23.bitcount = (char)(V23.bitcount<<1);
            }
            return _NOTEND_V23_;
        case 0:
            /*----- 1 stopbit -----*/
            if (bitraus(BIT_EINS)) return _NOTEND_V23_;
            V23.bitcount = -1;
        }
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        if (V23.i) {
            V23.i--;
            return _NOTEND_V23_;
        }
        /* V23.i=0; ist hier 0 */
        break;
    case 3:
        if (bitraus(BIT_EINS)) return _NOTEND_V23_;
        //if (V23.i<9) {        /* nach ETS 300659-1 reicht 1 zus. Stopbit */
        //    V23.i++;
        //    return _NOTEND_V23_;
        //};
        //V23.i=0;
        break;
#if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)
    case 4:
    	V23.stepcount++;
        return _END_V23_;
#if defined(BLKFN)
    case 10:
    case 11:
        switch(V23_Workaround_Mode) { 
#if defined(FSK_WORKAROUND_D)
        case IPAC_V23_MODE_D:
            IPAC_WRITE(IPAC_XFIFOD(0), (unsigned char)V23.phase);
            break;
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
#if defined(FSK_WORKAROUND_B)
        case IPAC_V23_MODE_B:
            IPAC_WRITE(IPAC_XFIFOB(0, 0), (unsigned char)V23.phase);
            break;
#endif /*--- #if defined(FSK_WORKAROUND_B) ---*/
        }
        return _NOTEND_V23_;
#endif /*--- #if defined(BLKFN) ---*/
#endif /*--- #if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)  ---*/ 
    default:
#if defined(_USE_FPGA_)
        while ( ++V23.stepcount <  (3+5)) /* -> Ruhe senden in route_tx_get_clip */ 
            return _END_V23_;
#endif
        V23Sendstop(V23.usedslot);
        return _END_V23_;
    };
    V23.stepcount++;
    return _NOTEND_V23_;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(_M_I86)
static void __interrupt __far V23Interupt(void) {

#if defined(_V23CLIP_TIME_OUTPUT_)
    #pragma message(__FILE__"(287) :  warning SVEN: _V23CLIP_TIME_OUTPUT_!")
    static unsigned int _far * tmpptr = (unsigned int _far *)0x50000000UL;      
    *tmpptr = InPortWord(T0CNT);
    tmpptr++;
#endif /*#ifdef _V23CLIP_TIME_OUTPUT_*/

Restart:
    V23sendFSK();
    
    RIUFlag = RIUFlag ^ MSK_TCON_RIU;
    if (RIUFlag != (InPortWord(T0CON)&MSK_TCON_RIU)) {
        if (V23.usedslot != -1) {
            goto Restart;
        };
    };

#if defined( _USE_IPAC_ )
    switch( CLIP_Time_Correction ) {
    case 0x0: /* correction only for FXV2 with 40,5504 MHz Osz. and ALADIN with 33,1776 MHz Osz.*/
        break;
    case 0x1:
        OutPortWord( T0CMPA , InPortWord( T0CMPB ) + 1);
        CLIP_Time_Correction++;
        break;
    case 0x3:
    case 0x8:
    default:
        OutPortWord( T0CMPA , InPortWord( T0CMPB ) );
    case 0x2:
    case 0x4:
    case 0x7:
    case 0x9:
        CLIP_Time_Correction++;
        break;
    case 0x5:
        CLIP_Time_Correction = 0x01;
        break;
    case 0x6:
        OutPortWord( T0CMPA , InPortWord( T0CMPB ) - 1);
        CLIP_Time_Correction++;
        break;
    case 0x0A:
        CLIP_Time_Correction = 0x06;
        break;
    };
#endif /*#if defined( _USE_IPAC_ )*/

    OutPortWord(EOI,T0Int);/*all timer use the same EOI-Bit*/

#if defined(_V23CLIP_TIME_OUTPUT_)
    #pragma message(__FILE__"(340) :  warning SVEN: _V23CLIP_TIME_OUTPUT_!")
    *tmpptr = InPortWord(T0CNT);
    tmpptr++;
#endif /*#ifdef _V23CLIP_TIME_OUTPUT_*/

};
#endif /*--- #if defined(_M_I86) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Sendstart(int Slotindex, unsigned char *data, int CLIP_OFFHOOK) {
    if (V23.usedslot != -1) {
        DebugFSK(("\r\nSlot%d (Time: %d): V23Sendstart Reject\n", Slotindex, clock()));
        return;
    }
    DebugFSK(("\r\nSlot%d (Time: %d): V23Sendstart\n", Slotindex, clock()));
    /*--- CA_PRINTF("\r\nSlot%d (Time: %d): V23Sendstart:%s\n", Slotindex, clock(), data); ---*/
    if (CLIP_OFFHOOK) {
        V23.i = 80; /* 80 Markbits +-25*/
        V23.stepcount = 1; /* Kein Seizure 0101010.. */
    } else {
        V23.i=0;
        V23.stepcount = 0;
    }
    V23.phase = 0;
    V23.count = 0;
    V23.bitcount = -1;
#ifdef PHASENSTEP
    V23.Lastfreq = BIT_NULL;
#endif
    V23.pdata = data;
    V23.usedslot = (char)Slotindex; /* als letztes machen, wegen UBIK2 */
#if defined(ARM)
#if defined(_USE_UBIK2_AB_)
	g_dtmf_clip[FIX_V23_IDX].ctr = (unsigned) -1;
	g_dtmf_clip[FIX_V23_IDX].p_buf = NULL;
#else /*--- #if defined(_USE_UBIK2_AB_) ---*/
    /*--- *(IPACX_CDA10(0)) = SinPCMrevtab80[0]; ---*/
    *(IPACX_ASTI(0)) = (ASTI_ACK21 | ASTI_ACK20 | ASTI_ACK11 | ASTI_ACK10); 
    *(IPACX_MSTI(0)) = (unsigned char)(~(MSTI_STI10 | MSTI_STOV10)); /* STI10 als trigger */
#endif /*--- #if defined(_USE_UBIK2_AB_) ---*/
#endif /*--- #if defined(ARM) ---*/
#if defined(__linux__)
#if !defined(_USE_FPGA_)
#if defined(FSK_WORKAROUND_B)
	SwitchIPAC_toV23(IPAC_V23_MODE_B);
#elif defined(FSK_WORKAROUND_D)/*--- #if defined(FSK_WORKAROUND_B) ---*/
	SwitchIPAC_toV23(IPAC_V23_MODE_D);
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
#endif
#endif /*--- #if defined(__linux__) ---*/
#if defined(BLKFN) && (defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D))
    {
        unsigned int oldirq;
        oldirq = EnableIPAC_Irq(FALSE);
        SwitchIPAC_toV23(V23_Workaround_Mode);
        EnableIPAC_Irq(oldirq);
    }
#endif /*--- #if defined(BLKFN) && (defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)) ---*/
#if defined(_M_I86)
    /*--- OutPortByte(ISAC_MOX1,SinPCMrevtab80[0]); ---*/
    OutPortWord( T0CON, MSK_TCON_INH | MSK_TCON_INT | MSK_TCON_ALT | MSK_TCON_CONT );
    OutPortWord( T0CNT , 0); /* clear T0*/
#if defined( _USE_IPAC_ )
    {
        unsigned i;
        i = InPortWord(T0CMPB);
        OutPortWord(T0CMPA, i + (i/32)); /* ersten Takt um ca. 3,9µs verlaengern*/
        switch (i) {
        case 0x04f3: /*40,5504 MHz CLASS: 0x18 FXV2 */
            //CLIP_Time_Correction = 0x01;
            CLIP_Time_Correction = 0x03;
            break;
        case 0x040d: /*33,1776 MHz CLASS: 0x28 ALADIN */
            //CLIP_Time_Correction = 0x06;
            CLIP_Time_Correction = 0x08;
            break;
        default:/*40,0 MHz 0x04e2 CLASS: 0x20 FXUSB */
            //CLIP_Time_Correction = 0x00;
            CLIP_Time_Correction = (unsigned int)-1;
            break;
        };
    }
#endif /*#if defined( _USE_IPAC_ )*/
    RIUFlag = (InPortWord(T0CON)&MSK_TCON_RIU);
    OutPortByte(ISAC_STCR, TIC_ADDR | STCR_ST0);
#endif /*--- #if defined(_M_I86) ---*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(_M_I86)
void V23SendstartTimer(void) {
    if (V23.usedslot == -1) return;
    OutPortWord( T0CON, InPortWord(T0CON) | MSK_TCON_EN | MSK_TCON_INH );
}
#endif /*--- #if defined(_M_I86) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V23Sendrunning(int Slotindex) {
    if (V23.usedslot == (char)Slotindex) return TRUE;
    DebugFSK(("\r\nSlot%d (Time: %d): V23Stoped\n",Slotindex, clock()));
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Sendstop(int Slotindex) {
    if (V23.usedslot == Slotindex) { 
        DebugFSK(("\r\nSlot%d (Time: %d): V23SendStop\n",Slotindex, clock()));
#if defined(ARM)
#if defined(_USE_UBIK2_AB_)
		g_dtmf_clip[FIX_V23_IDX].ctr = 0;
#if defined(USE_PCM_SYNTH) 
	    FIXVAL_REG_SHADOW.b.V23 = SinPCMrevtab80[0];
#else
		FIXVAL_REG_SHADOW.b.V23 = SinPCMtab80[0];
#endif
#else /*--- #if defined(_USE_UBIK2_AB_) ---*/
        *(IPACX_MSTI(0)) = 0xFF;
        *(IPACX_CDA10(0)) = SinPCMrevtab80[0];
#endif /*--- #if defined(_USE_UBIK2_AB_) ---*/
#endif /*--- #if defined(ARM) ---*/
#if defined(__linux__)
#if !defined(_USE_FPGA_)
#if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)
        SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
#endif /*--- #if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D) ---*/
#endif
#endif /*--- #if defined(__linux__) ---*/
#if defined(BLKFN) && (defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D))
        unsigned int oldirq;
        oldirq = EnableIPAC_Irq(FALSE);

        SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
        EnableIPAC_Irq(oldirq);
#endif /*--- #if defined(BLKFN) && (defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D)) ---*/
#if defined(_M_I86)
        OutPortWord( T0CON, MSK_TCON_EN | MSK_TCON_INH | MSK_TCON_ALT | MSK_TCON_CONT );
        OutPortByte(ISAC_MOX1,SinPCMrevtab80[0]);
#endif /*--- #if defined(_M_I86) ---*/
        V23.usedslot = -1;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int V23Init(void) {
    V23.usedslot = -1;
#if defined(ARM)
#if defined(_USE_UBIK2_AB_)
	g_dtmf_clip[FIX_V23_IDX].ctr = 0;
#if defined(USE_PCM_SYNTH) 
    FIXVAL_REG_SHADOW.b.V23 = SinPCMrevtab80[0];
#else
	FIXVAL_REG_SHADOW.b.V23 = SinPCMtab80[0];
#endif
#else /*--- #if defined(_USE_UBIK2_AB_) ---*/
    /*--- *(IPACX_MON_CR(0)) = 0; ---*/ /* disable MON0, lieber nicht, wegen IPAC-Fehler */
    *(IPACX_CDA10(0)) = SinPCMrevtab80[0];
    *(IPACX_CDA_TSDP10(0))  = _V23_CLIP_SLOT_;
    *(IPACX_CDA_TSDP11(0))  = 0x80 | _V23_CLIP_SLOT_;
    *(IPACX_CDA1_CR(0)) = (CDA1_CR_EN_I1 | CDA1_CR_EN_O0 | CDA1_CR_EN_SWAP); /* CDA10 wird nicht veraendert! */
#endif /*--- #if defined(_USE_UBIK2_AB_) ---*/
    return 0;
#endif /*--- #if defined(ARM) ---*/
#if defined(__linux__)
#if defined(_USE_FPGA_)
	return 0;
#else
#if defined(FSK_WORKAROUND_B)
#if !defined(NO_PRINTF)
	DebugPrintf("\nV23 FSK SW-Workaround_B!\n");
#endif /*--- #if !defined(NO_PRINTF) ---*/
	return 0;
#elif defined(FSK_WORKAROUND_D)/*--- #if defined(FSK_WORKAROUND_B) ---*/
#if !defined(NO_PRINTF)
	DebugPrintf("\nV23 FSK SW-Workaround_D!\n");
#endif /*--- #if !defined(NO_PRINTF) ---*/
	return 0;
#else /*--- #if defined(FSK_WORKAROUND_D) ---*/
    return 1; /* erst mal nur per DuSlic*/
#endif
#endif
#endif /*--- #if defined(__linux__) ---*/
#if defined(BLKFN)
#if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D) 
#if defined(FSK_WORKAROUND_B)
        V23_Workaround_Mode = IPAC_V23_MODE_B;
#elif defined(FSK_WORKAROUND_D)/*--- #if defined(FSK_WORKAROUND_B) ---*/
        V23_Workaround_Mode = IPAC_V23_MODE_D;
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
    for (;;) {
        unsigned int oldirq, i;
#if defined(FSK_WORKAROUND_D)
        if (V23_Workaround_Mode == IPAC_V23_MODE_D) Sport_IOM_Init(TRUE); 
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/

        V23.stepcount = 10;
        V23.usedslot = 111;
        V23.phase = (unsigned char)0xAA;
        oldirq = EnableIPAC_Irq(FALSE);
        IPAC_WRITE(IPAC_MON_CR(0), 0x47); /* set MON to TS 30, disable MON0, lieber nicht, wegen IPAC-Fehler */
        IPAC_WRITE(IPAC_CDA10(0), 0xFF);
        SwitchIPAC_toV23(V23_Workaround_Mode);
        EnableIPAC_Irq(oldirq);
        i = CYCLES();
        while(V23.stepcount == 10) {
            unsigned int invalue;
            oldirq = EnableIPAC_Irq(FALSE);
            invalue = IPAC_READ(IPAC_CDA10(0));
            if (invalue == 0x55) {
                V23.phase = (unsigned char)0x55;
                V23.stepcount++;
            } else if ((invalue != 0xFF) || ((CYCLES() - i) >  4 * Get_BF_CCLK_MS())) {
                V23.stepcount = 5;
                SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
            }
            EnableIPAC_Irq(oldirq);
        }
        i = CYCLES();
        while(V23.stepcount == 11) {
            unsigned int invalue;
            oldirq = EnableIPAC_Irq(FALSE);
            invalue = IPAC_READ(IPAC_CDA10(0));
            if (invalue == 0xAA) {
                V23.stepcount++;
            } else if ((invalue != 0x55) || ((CYCLES() - i) >  16 * Get_BF_CCLK_MS())) {
                V23.stepcount = 5;
                SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
            }
            EnableIPAC_Irq(oldirq);
        }
        i = CYCLES();
        while(V23.stepcount == 12) {
            unsigned int invalue;
            oldirq = EnableIPAC_Irq(FALSE);
            invalue = IPAC_READ(IPAC_CDA10(0));
            if (V23Sendrunning(111) == FALSE) {
                V23.stepcount++;
            } else if (((invalue != 0xFF) && (invalue != 0xAA)) || ((CYCLES() - i) >  16 * Get_BF_CCLK_MS())) {
                V23.stepcount = 5;
                SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
            }
            EnableIPAC_Irq(oldirq);
        }
#if defined(FSK_WORKAROUND_D)
        if (V23_Workaround_Mode == IPAC_V23_MODE_D) Sport_IOM_Deinit();
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
        if (V23.stepcount == 13) {
#if !defined(NO_PRINTF)
            DebugPrintf("\nV23 FSK SW-Workaround_%c!\n", (V23_Workaround_Mode == IPAC_V23_MODE_D) ? 'D' : 'B');
#endif /*--- #if !defined(NO_PRINTF) ---*/
            return 0;
        }
#if !defined(NO_PRINTF)
        DebugPrintf("\nERROR: V23 FSK SW-Workaround_%c not possible!\n", (V23_Workaround_Mode == IPAC_V23_MODE_D) ? 'D' : 'B');
#endif /*--- #if !defined(NO_PRINTF) ---*/
#if defined(FSK_WORKAROUND_B) && defined(FSK_WORKAROUND_D)
        if (V23_Workaround_Mode == IPAC_V23_MODE_B) V23_Workaround_Mode = IPAC_V23_MODE_D;
        else
#endif /*--- #if defined(FSK_WORKAROUND_B) && defined(FSK_WORKAROUND_D) ---*/
        break;
    }
    V23_Workaround_Mode = IPAC_V23_MODE_OFF;
#endif /*--- #if defined(FSK_WORKAROUND_B) || defined(FSK_WORKAROUND_D) ---*/
    return 1;
#endif /*--- #if defined(BLKFN) ---*/
#if defined(_M_I86)
    OutPortWord( T0CON, MSK_TCON_INH );
    *((ULONG far *) T0IntVec) = (ULONG)V23Interupt;
    OutPortWord( T0CON, MSK_TCON_EN | MSK_TCON_INH | MSK_TCON_ALT | MSK_TCON_CONT );
    OutPortByte( ISAC_MOCR, MOCR_MXC1 ); /*MON1 als sender */
    OutPortByte(ISAC_MOX1,SinPCMrevtab80[0]);
    #if (_V23_CLIP_SLOT_ != 0x06)
        #error Only ClipSlot 0x06 supported!!!!
    #endif
    return 0;
#endif /*--- #if defined(_M_I86) ---*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Deinit(void) {
    if (V23.usedslot != -1) V23Sendstop(V23.usedslot);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif /*#if defined(_V23CLIP_) */
