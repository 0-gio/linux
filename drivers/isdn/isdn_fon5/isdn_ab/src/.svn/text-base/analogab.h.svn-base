/****************************************************************************
 * analog.h                                                               *                   
 * FÅr alle Module benîtigte Konstanten und Datentypen                      * 
 ****************************************************************************
 * Autor: Sven Trevisany                                                    *
 * Datum: 2.3.96                                                            *
 * $Id: analogab.h 1.17 2005/07/06 10:59:59Z strevisany Exp $

 * $Log: analogab.h $
 * Revision 1.17  2005/07/06 10:59:59Z  strevisany
 * - CLIP-Erkennung f¸r Microvoip
 * Revision 1.16  2005/03/16 11:37:53Z  ugillieron
 * Revision 1.15  2005/03/16 11:22:54Z  strevisany
 * Revision 1.14  2005/03/15 11:39:05Z  strevisany
 * Revision 1.13  2005/03/14 12:49:27Z  strevisany
 * Revision 1.12  2005/02/24 19:09:47Z  strevisany
 * - Analog_ab_Ind _Handler verschoben
 * Revision 1.11  2005/01/28 14:34:44Z  broesicke
 * NL: DTMF CLIP
 * Revision 1.10  2004/03/02 09:44:43Z  strevisany
 * Revision 1.9  2003/06/11 11:10:32Z  strevisany
 * - CLIP Offhook dazu
 * Revision 1.8  2001/09/07 10:25:46Z  Strevisany
 * - Namensaenderung fuer a/b-Funktionen wegen Doppelten Auftreten bei  Aladin3
 * Revision 1.7  2001/08/15 11:42:34Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.6  2001/01/22 09:51:39Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.5  2001/01/04 13:47:28Z  Strevisany
 * Gebuehrenimpulse: 16kHz Impulse bei DUSLIC und nicht NL / Polrev bei NL
 * Revision 1.3  2000/11/07 13:44:17Z  Strevisany
 * DUSLIC Unterst¸tzung
 * Revision 1.2  2000/03/02 13:14:07Z  Strevisany
 * CLIP mit Uhrzeit
 * Revision 1.1  1999/08/03 09:15:48Z  Strevisany
 * Initial revision
 * Revision 1.4  1998/07/23 09:47:34  ooseven
 * defines geaendert
 * Revision 1.3  1998/07/22 14:02:41  ooseven
 * _80188_ def's entfernt
 * Revision 1.2  1998/06/11 15:11:04  ooseven
 * Versions ID's eingefuehrt
 ****************************************************************************/

#ifndef _analogab_h_
#define _analogab_h_

#ifdef __cplusplus
extern "C" {
#endif
/*=========================Konstanten=======================================*/
/*=========================Datentypen=======================================*/
/*==========================================================================*/

/*=========================Exporte==========================================*/
extern signed char StateSL_Analog[maxSlots];
extern signed char RingFaktor_Analog[maxSlots];

/*==========================================================================*/
#define CODEC_POWERDOWN                                 0x0000

#define CODEC_POWERUP                                   0x0001
#define CODEC_RING                                      0x0002
#define CODEC_CLIP                                      0x0004
#define CODEC_POLREV                                    0x0008

#define CODEC_TG1ON                                     0x0010
#define CODEC_TG2ON                                     0x0020
#define CODEC_V23                                       0x0040
#define CODEC_LEDON                                     0x0080
#define CODEC_PCMLOOP                                   0x0100
#define CODEC_TGLOOP                                    0x0200
#define CODEC_RXOFF                                     0x0400
#define CODEC_CHARGE                                    0x0800
#define CODEC_LMR                                       0x1000
/*--- Alternative zu diversen TG1ON/TG2ON-Usages: ---*/
#if defined(_USE_FPGA_)
#define CODEC_TONE_ALERT                                0x2000
#define CODEC_TONE_BUSY                                 0x4000
#define CODEC_TONE_MOH                                  0x8000
#define CODEC_TONE_WAKEUP                               0x10000
#define CODEC_TONE_POSQUIT_HN                           0x20000
#define CODEC_TONE_NEGQUIT_HN                           0x40000
#endif /*--- #if defined(_USE_FPGA_) ---*/

#define CODEC_TG_MASK   (CODEC_TG1ON | CODEC_TG2ON | CODEC_TONE_ALERT | CODEC_TONE_BUSY | CODEC_TONE_MOH | CODEC_TONE_WAKEUP | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN)

#define CODEC_TG1ON_TG2ON                               (CODEC_TG1ON | CODEC_TG2ON)

/* Ergebnis von SetDTMF_TGS... */ 
#define DTMF_DONE 0
#define DTMF_BUSY 1

/*=========================Funktionspointer=================================*/

/*=========================Funktionen=======================================*/
extern int InitAnalog(void);
extern int StartAnalog(unsigned char);
extern void ResetAnalog(void);
extern unsigned int AnalogCodecReq(unsigned int Function, unsigned char __far **manudata); 
extern void AnalogCodecInd(void (*ManuINDCodec)(unsigned int Function, unsigned char* Data)); 
extern void HandleAnalog(void);
extern void RingSlotAnalog(char Slot, unsigned char Faktor, char _far *Number, char _far *Date, char _far *Name);
extern void SetSlotTonAnalog(char Slot, char Value, char _far *Number, char _far *Date, char _far *Name);
extern void Set_TimeslotAnalog(char,char,char,char,char);
extern void ChargeSlotAnalog(char Slot, unsigned short chargesum);
extern void SetFLASHTimeAnalog(char, unsigned short);
#if defined(_USE_POTS_)
	#if defined(AR7_FON2)
	extern void Test_POTS_CLIP(int Slot);
	#elif defined(_USE_FPGA_)
	extern void Test_POTS_CLIP_And_Busy(int Slot, unsigned int Chan, unsigned char *fifo, int len);
	#endif
#endif
#ifdef _STATUS_LED_
    extern void SetStatusLEDAnalog(unsigned int, char);
#endif /*_STATUS_LED_*/
#ifdef GOERZEL
    extern unsigned int Set_DTMFAnalog(char);
    extern void Free_DTMFAnalog(char);
#endif
extern unsigned char __far *GetSlicErrorAnalog(void);
#ifdef AnalogDEBUG
    extern char __far *ReadRegisterAnalog(void);
#endif


/*==========================================================================*/


/*==========================================================================*/
#ifdef __cplusplus
}
#endif
#endif
