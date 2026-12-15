/*---------------------------------------------------------------------------*\
 *
 * Definitionen der Funktionen und Klassen der Analog-Manufacturing-Messages
 *
 * $Id: capidef.h 1.25 2006/10/18 07:10:07Z strevisany Exp $

 * $Log: capidef.h $
 * Revision 1.25  2006/10/18 07:10:07Z  strevisany
 * Revision 1.24  2006/07/28 11:09:27Z  strevisany
 * - max Routing Slots auf 12 bei normalen Anlagen ab VAG2 und auf 24 fuer Profivoip
 * Revision 1.23  2006/07/27 07:12:45Z  strevisany
 * Revision 1.22  2005/10/05 12:47:01Z  strevisany
 * - #99*95* fuer maximale F!Box-Kompatibilität
 * Revision 1.21  2005/03/22 16:58:02Z  strevisany
 * Revision 1.20  2005/03/17 12:43:49Z  strevisany
 * Revision 1.19  2005/03/17 10:00:19Z  strevisany
 * Revision 1.18  2005/03/16 15:24:51Z  strevisany
 * Revision 1.17  2005/03/01 10:35:03Z  strevisany
 * - defines verschoben
 * Revision 1.16  2005/02/24 13:45:15Z  strevisany
 * Revision 1.15  2004/12/09 07:00:14Z  strevisany
 * Revision 1.14  2004/11/25 10:07:05Z  strevisany
 * Revision 1.13  2002/11/28 16:04:34Z  strevisany
 * Revision 1.12  2002/11/26 16:21:19Z  strevisany
 * - Bei DuSlic kann Offtimeslot auserhalb des gueltigen Bereichs sein!
 *  0x02 wird für V23 Clip benötigt!
 * Revision 1.11  2002/11/14 14:06:08Z  strevisany
 * - MOH dazu
 * Revision 1.10  2002/10/29 11:45:52Z  strevisany
 * Revision 1.9  2002/10/29 10:00:36Z  strevisany
 * Revision 1.8  2002/10/21 11:13:00Z  strevisany
 * Revision 1.7  2001/01/22 09:51:40Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.6  2001/01/04 13:47:29Z  Strevisany
 * Gebuehrenimpulse: 16kHz Impulse bei DUSLIC und nicht NL / Polrev bei NL
 * Revision 1.5  2000/11/16 11:47:50Z  Strevisany
 * Revision 1.4  2000/11/07 13:44:17Z  Strevisany
 * DUSLIC Unterstützung
 * Revision 1.3  2000/08/22 13:36:34Z  Strevisany
 * Auf fehlenden Codec vorbereitet
 * Revision 1.2  1998/06/11 15:11:05Z  ooseven
 * Versions ID's eingefuehrt
\*---------------------------------------------------------------------------*/

#ifndef _capidef_h_
#define _capidef_h_
/*#define AnalogDEBUG*/
#undef GOERZEL              /* Goerzel- Algorythmus nicht implementiert*/

#define AVM_ID 0x214D5641

#define CLASSab 256
#define							FunctionAB 0x8000
#define AnalogInit				FunctionAB+0
#define AnalogReset				FunctionAB+1
#define AnalogRingSlot			FunctionAB+2
#define AnalogTon				FunctionAB+4
#define AnalogSetFLASHTime		FunctionAB+5
#define AnalogChargeSlot		FunctionAB+6
#define AnalogSet_Timeslot		FunctionAB+11
#ifdef GOERZEL
#define AnalogSet_DTMF			FunctionAB+12
#define AnalogFree_DTMF			FunctionAB+13
#endif
#define AnalogStatusLED			FunctionAB+14
#define AnalogSetMOH			FunctionAB+15
#define AnalogSet_Adder 		FunctionAB+16

#define AnalogReadRegister		FunctionAB+32

#define							INDAB 0x8100
#define AnalogINDHookStatus		INDAB+0
#define AnalogINDTonStatus		INDAB+1
#define AnalogINDDTMFStatus		INDAB+2
#define AnalogINDIWFStatus		INDAB+3
#define AnalogINDFlashStatus	INDAB+4
#define AnalogINDRingStatus		INDAB+5

#define							FunctionPOTS 0x8200
#define POTSSet_OHState 		FunctionPOTS+0
#define POTSSet_Timeslot		FunctionPOTS+1
#define POTSDial				FunctionPOTS+2

#define							INDPOTS 0x8300
#define POTSEstablishConf 		INDPOTS+0
#define POTSIncomingInd			INDPOTS+1
#define POTSIncomingCLID		INDPOTS+2

#define							FunctionNTTones 0x8400
#define NT_TONE_OFF        		FunctionNTTones+0
#define NT_TONE_DIAL       		FunctionNTTones+1
#define NT_TONE_ALERT     		FunctionNTTones+2
#define NT_TONE_BUSY       		FunctionNTTones+3
#define NT_TONE_OK       		FunctionNTTones+4
#define NT_TONE_CW       		FunctionNTTones+5
#define NT_TONE_DTMF       		FunctionNTTones+6
#define NT_TONE_WAKEUP       	FunctionNTTones+7

#define WIDEBAND       		    0x8500
#define EQUALIZER      		    0x8501
#define ChannelControlInd       0x8502

#define maxSlots 4
#if defined(CONFIG_FBOX_UBIK2)
	#if (CONFIG_FBOX_UBIK2 == 5)
		#define maxRoutingSlots 24
	#elif (CONFIG_FBOX_UBIK2 == 4)
		#define maxRoutingSlots 24 /* 7270 min: 4SlotsTE + 2SlotsNT + 1POTS + 1AB_TMP+ 5SlotsVoip + 5SlotsVoip_ + 6 DECT*/
	#else
		#define maxRoutingSlots 12 /* maximal werden 6 (== 12 Slots) Routings moeglich sein: 4* (NT<->TE) + 1* (VOIP<->VOIP) + 1* (VOIP<->POTS) */
	#endif
#else
	#if defined(AR7_FON2)
		#define maxRoutingSlots 12 /* maximal werden 6 (== 12 Slots) Routings moeglich sein: 4* (NT<->TE) + 1* (VOIP<->VOIP) + 1* (VOIP<->POTS) */
	#else /* fuer telefon maximalwert von oben eintragen */
		#define maxRoutingSlots 24
	#endif
#endif

#if defined(_USE_UBIK2_AB_)
	#define BT_IOM_OFFSET 0
#else
	#define BT_IOM_OFFSET 4
#endif
#define max_Int_BT_Slots 2 /* 2^x */

#define ONHOOK                                  0x00
#define OFFHOOK                                 0x01
#define NOSLIC                                  0x02
#define NOCODEC                                 (0x04 | NOSLIC)
#define BT_CODEC_ONHOOK                         (0x08 | ONHOOK)
#define BT_CODEC_OFFHOOK                        (0x08 | OFFHOOK)

#define SLIC_NOERROR                            0x00
#define SLIC_ERROR_NOSLIC                       0x01 /* kein Slic */
#define SLIC_ERROR_NOCODEC                      0x02 /* kein CODEC */
#define SLIC_ERROR_NOLOOP                       0x04
#define SLIC_ERROR_RING_HIGHVOLTAGE             0x10 /* Fremdspannnung an RING */
#define SLIC_ERROR_TIP_HIGHVOLTAGE              0x20 /* Fremdspannnung an TIP */
#define SLIC_ERROR_RING_VOLTAGETOLOW            0x40
#define SLIC_ERROR_TIP_VOLTAGETOLOW             0x80

#if defined(CONFIG_FBOX_UBIK2)
#if CONFIG_FBOX_UBIK2 == 4 
    #define OFFTIMESLOT 0x1F /* Slot 31 sonst Kollision mit VOIP4-Channel */
#endif/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#endif/*--- #if defined(CONFIG_FBOX_UBIK2) ---*/

#ifndef OFFTIMESLOT
  #define OFFTIMESLOT 0x0B /* Slot 11 */
#endif

enum SlotTon_Value{ OFF=0, FREI, BESETZT, TIMEOUT, TONON, ANKLOPFEN, UMLEITUNG, POSQUIT, NEGQUIT, CWONCE, CWINT, UMLEITUNGINT, RINGTONE,
                    LEVELMETER0, LEVELMETER1, LEVELMETER2, LEVELMETER3, LEVELMETER4, LEVELMETER5, LEVELMETER6, LEVELMETER7, LEVELMETER8,
                    MOH_TONE, WAKEUP_TONE, POSQUIT_HN, NEGQUIT_HN};

#define SLOTTON_VALUE_VERSION 2

#define _COUNTRY_DEFAULT_        0
#define _COUNTRY_AVM_DEFAULT_   -1
#define _COUNTRY_NL_             1
#define _COUNTRY_ESPAN_          2
#define _COUNTRY_DK_             3
#define _COUNTRY_OEST_           4
#define _COUNTRY_GB_             5
#define _COUNTRY_FR_             6
#define _COUNTRY_ARG_            7
#define _COUNTRY_HUN_            8
#define _COUNTRY_LET_            9
#define _COUNTRY_IT_            10 
#define _COUNTRY_NAM_           11 
#define _COUNTRY_CZ_            12 
#define _COUNTRY_FIN_           13 
#define _COUNTRY_MAZ_           14 
#define _COUNTRY_GR_            15
#define _COUNTRY_SA_            16
#define _COUNTRY_AUS_           17
#define _COUNTRY_BRD_           31 /* nicht Telekom OEM */
#define _COUNTRY_NL_OEM_        (32 + _COUNTRY_NL_)
#define _COUNTRY_OEST_OEM_      (32 + _COUNTRY_OEST_)
#define _COUNTRY_MASK_          (32-1) 
#define _COUNTRY_OTHER_OEM_     (64 + 32 + _COUNTRY_DK_) /* 99 -> Deanemark macht unten FSK und DTMF-CLIP und Klingelerkennungspause bei POTS auf 10s */
#define _COUNTRY_FBOX_SUPPORT_  64 /* default zb. 95 fuer BRD + FBOX */

#endif


