/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/ab_cpu.h 1.49 2006/07/12 07:32:55Z strevisany Exp $

    $Id: ab_cpu.h 1.49 2006/07/12 07:32:55Z strevisany Exp $

    $Log: ab_cpu.h $
    Revision 1.49  2006/07/12 07:32:55Z  strevisany
    Revision 1.48  2006/05/31 10:04:26Z  strevisany
    Revision 1.47  2006/03/09 17:11:03Z  strevisany
    Revision 1.46  2006/03/09 16:53:52Z  strevisany
    Revision 1.45  2005/10/05 14:08:03Z  strevisany
    Revision 1.44  2005/07/22 07:10:38Z  strevisany
    Revision 1.43  2005/07/19 11:29:40Z  strevisany
    Revision 1.42  2005/07/14 13:07:28Z  strevisany
    - NLP fuer POTS und erste x050 HW
    Revision 1.41  2005/07/11 12:01:45Z  strevisany
    Revision 1.40  2005/07/01 09:41:50Z  strevisany
    Revision 1.39  2005/06/27 15:53:49Z  strevisany
    - POTS-Trace eingebaut
    Revision 1.38  2005/06/27 13:34:10Z  strevisany
    Revision 1.37  2005/06/10 12:02:31Z  strevisany
    Revision 1.36  2005/05/30 13:48:01Z  strevisany
    Revision 1.35  2005/05/30 13:33:20Z  strevisany
    Revision 1.34  2005/05/19 06:45:17Z  strevisany
    Revision 1.33  2005/05/18 13:41:07Z  strevisany
    Revision 1.32  2005/03/14 12:49:24Z  strevisany
    Revision 1.31  2005/03/07 12:02:36Z  strevisany
    Revision 1.30  2005/03/03 07:54:57Z  strevisany
    Revision 1.29  2005/03/01 10:35:03Z  strevisany
    - defines verschoben
    Revision 1.28  2005/02/28 17:49:30Z  ugillieron
    Revision 1.27  2005/02/24 13:44:38Z  strevisany
    Revision 1.26  2005/01/28 16:10:29Z  strevisany
    - Clip per SW-Workaround auch bei Linux
    Revision 1.25  2004/11/23 13:54:36Z  broesicke
    Revision 1.24  2004/11/17 12:29:58Z  strevisany
    Revision 1.23  2004/10/01 13:54:48Z  strevisany
    Revision 1.22  2004/08/25 17:40:37Z  strevisany
    - WA für  Klingel-WA für diskrete SLICS und Tarsis-C-CLIP-Problem
    Revision 1.21  2004/08/18 18:18:50Z  strevisany
    Revision 1.20  2004/07/05 09:14:09Z  ugillieron
    Revision 1.19  2004/06/07 12:56:52Z  ugillieron
    Revision 1.18  2004/05/03 14:17:58Z  strevisany
    Revision 1.17  2004/03/03 15:58:09Z  strevisany
    Revision 1.16  2004/02/11 15:36:54Z  strevisany
    Revision 1.15  2004/02/10 16:04:24Z  strevisany
    Revision 1.14  2004/02/10 14:49:46Z  strevisany
    Revision 1.13.1.6  2004/02/10 11:22:48Z  strevisany
    Revision 1.13.1.5  2004/02/09 16:29:30Z  mpommerenke
    Revision 1.13.1.4  2004/02/09 14:54:29Z  mpommerenke
    Revision 1.13.1.3  2004/02/02 09:56:12Z  strevisany
    Revision 1.13.1.2  2004/01/27 15:41:44Z  mpommerenke
    Revision 1.13  2004/01/12 14:53:28Z  strevisany
    - bei ARM wieder nur noch 500 Voltage_Test_Lopps
    - WD-Trigger beim GetLM (StartDuslic)
    Revision 1.12  2003/05/12 10:00:33Z  strevisany
    Revision 1.11  2003/05/12 08:02:48Z  strevisany
    Revision 1.10  2003/03/10 10:49:15Z  strevisany
    Revision 1.9  2003/03/06 18:18:27Z  strevisany
    Revision 1.8  2003/03/06 12:46:57Z  strevisany
    Revision 1.7  2002/11/27 11:52:44Z  strevisany
    Revision 1.6  2002/11/26 15:59:00Z  strevisany
    - V23 jetzt auch bei DuSlic von 'Hand'
    Revision 1.5  2002/11/20 12:10:23Z  strevisany
    - Workaround für BT-SP: Keine XSC's schalten!
    Revision 1.4  2002/11/15 15:28:51Z  mpommerenke
    Revision 1.3  2002/10/21 11:12:58Z  strevisany
    Revision 1.2  2001/09/04 08:33:49Z  Strevisany
    Revision 1.1  2001/08/15 11:17:07Z  Strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _AB_CPU_H_ 
#define _AB_CPU_H_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/*--- #define NO_ANALOG_DEBUG ---*/
#if defined(ARM)

#if defined(_UBIK2_)
    #define _USE_UBIK2_AB_
    #define _USE_TTX_
    #define _USE_LMR_
	#define _V23_CLIP_SLOT_ 0x0A 
	#if defined(AR7_FON2)
		#define _USE_POTS_
	#endif
#else
    #define _USE_DUSLIC_
	#define _V23_CLIP_SLOT_ 0x02 
#endif
#define _DTMF_CLIP_
#define _V23CLIP_

#define _USE_XSC_
#include "debug.h"
#include "nucleus.h"
#include "system.h"
#if defined(_USE_UBIK2_AB_)
#include "ubik2.h"
#include "ab_ubik2.h"
#if defined(AR7_FON2)
#include "clock.h"
#include "gpio.h"
#include "isac.h"
#include "clip_rx.h"
#include "transfer.h"
#include "ar7_link.h"
#endif /*--- #if defined(AR7_FON2) ---*/
#else /*--- #if defined(_USE_UBIK2_AB_) ---*/
#include "card.h"
#include "ubik.h"
#include "gpio.h"
#include "serial1.h"
#include "ipacx.h"
#define InitRingPWM() { \
    *UBIK_UART_IER(0) = 0; Serial1_Init(3000); /* == 1000 Baud => 1Bit == 1ms */ \
    }
#define InitRingPWM1() { \
	*UBIK_UART_IER(0) = 0; Serial1_Init(2727); /* == 1100 Baud => 1Bit == 0,909ms */ \
	*UBIK_UART_LCR(0) = UBIK_UART_LCR_PARITY_SEL0 | UBIK_UART_LCR_PARITY_SEL1 | UBIK_UART_LCR_PAR_EN | UBIK_UART_LCR_WORD_LEN1 | UBIK_UART_LCR_WORD_LEN0; \
	}
#define RingPulsePWM25Hz(a) { \
    while((*UBIK_UART_LSR(0) & (UBIK_UART_LSR_THRE | UBIK_UART_LSR_TEMPT)) != (UBIK_UART_LSR_THRE | UBIK_UART_LSR_TEMPT)); \
	*UBIK_UART_THR(0) = (unsigned char)(a); \
	while((*UBIK_UART_LSR(0) & (UBIK_UART_LSR_THRE)) == 0); \
	}
#define RingPulsePWM50Hz() { \
    while((*UBIK_UART_LSR(0) & (UBIK_UART_LSR_THRE | UBIK_UART_LSR_TEMPT)) != (UBIK_UART_LSR_THRE | UBIK_UART_LSR_TEMPT)); \
	*UBIK_UART_THR(0) = 0xF0; \
	while((*UBIK_UART_LSR(0) & (UBIK_UART_LSR_THRE)) == 0); \
	}
#define _USE_DISCRET_SLIC_
#endif
#include "hardtest.h"
#include "watchdog.h"

#if defined(BT_ACCESS)
#include "BT_tcs.h"
#endif /*--- #if defined(BT_ACCESS) ---*/

extern unsigned char *CountryAddrPtr;

#define Analog_CPU_LED( a )
#define Analog_CPU_Test_Codec_Int() 0

#if defined(AR7_FON2)
#define SetExternalDeviceRxSlot(Device, RxSlot) ISACSX_SelectSlot(Device, RxSlot)
#else
#define SetExternalDeviceRxSlot(Device, RxSlot)
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#elif defined(BLKFN)

#define _USE_DUSLIC_
#define _DTMF_CLIP_
#define _V23CLIP_
#define _USE_XSC_
#define _V23_CLIP_SLOT_ 0x02 

#include "nucleus.h"
#include "system.h"
#include "card.h"
#include "bf.h"
#include "spi.h"
#include "hardtest.h"
#include "debug.h"
#include "watchdog.h"

#if defined(BT_ACCESS)
#include "BT_tcs.h"
#endif /*--- #if defined(BT_ACCESS) ---*/

#include "ipac.h"
#include "sport.h"

extern unsigned char *CountryAddrPtr;

#define Analog_CPU_LED( a )
#define Analog_CPU_Test_Codec_Int() 0

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#elif defined(__linux__)

#if defined(_FPGA_)
#define _USE_FPGA_
/*--- #define CODECS_ALWAYS_ON ---*/
#define MIPS_DTMFSCAN          /*--- sonst wird DTMF wird auf dem RAPTOR gemacht ! ---*/
#define _V23CLIP_
#define _USE_LMR_
#define _USE_3PTY_
#define _USE_FAX_WEICHE_
#if CONFIG_FBOX_UBIK2 == 4 
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include <linux/ubik2_ul.h>
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#define _V23_CLIP_SLOT_ 0xD /* wenn SW-Workaround muss das 0x09 bleiben, da nur dort der D-Kanal-Kontroller senden kann */
#elif defined(_DELIC_)
#define _USE_DELIC_
#define DebugPrintf CA_PRINTF
#else
#define DebugPrintf printk  
#define _USE_DUSLIC_
#define _V23CLIP_
#define _V23_CLIP_SLOT_ 0x09 /* wenn SW-Workaround muss das 0x09 bleiben, da nur dort der D-Kanal-Kontroller senden kann */
#endif
#define _DTMF_CLIP_
#define _USE_XSC_
#if !defined(_DELIC_)
#define _USE_POTS_
#endif

#include "mips_ssi.h"
#if !defined(_FPGA_) && !defined(_DELIC_)
#include "blk_isac.h"
#endif
/*--- #include "e1.h" ---*/
extern void SendDTraceMessage(unsigned char Channel, unsigned char* TraceMsg, unsigned int Length);

#define far
#define _far
#define __far
#define __cdecl
#define _fmemcpy    memcpy
#define _fstrncpy   strncpy
#ifndef _BYTE_T_
#define _BYTE_T_
typedef unsigned char           BYTE;
#endif /*--- #ifndef _BYTE_T_ ---*/

#define TRUE    1
#define FALSE   0
#define NULL    ((void *)0)

#define section(a)

extern unsigned char *CountryAddrPtr;

#define Analog_CPU_LED( a )
#define Analog_CPU_Test_Codec_Int() 0

#define Watchdog_Retrigger()
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#else /*--- #if defined(ARM) ---*/

/*--- Achtung: Conftype.h muss immer includet werden ---*/

#include "..\isdn\conftype.h"

#include "..\amd\emconst.h"
#include "..\amd\sd186em.h"
#include "..\capi\e1\isac.h"

#define Watchdog_Retrigger() ResetWD()

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/*--- #define DEBUG ---*/
#if defined(DEBUG)
#define DEBUG_OUT_0xFA
/* #define DEBUG_SERIAL0 */
/* #define DEBUG_SERIAL1 */
#endif
#if defined(DEBUG_OUT_0xFA) || defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1)
void DebugPuts(char *DebugString);
void DebugPrintf(char *format, ...);
#endif /*--- #if defined(DEBUG_OUT_0xFA) || defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#if defined(_USE_PINK_DEVIL_)
#define _USE_XSC_
#endif /*--- #if defined(_USE_PINK_DEVIL_) ---*/
#define _V23_CLIP_SLOT_ 0x06 

void Analog_CPU_LED(unsigned int Led);
int Analog_CPU_Test_Codec_Int(void);

#define section(a)

#endif /*--- #else ---*/ /*--- #if defined(ARM) ---*/


void Analog_CPU_Init(void);
void Analog_CPU_Activate(void);

unsigned int Analog_CPU_InitXSC(unsigned int Codec_Slots);
void Analog_CPU_XSC_Off(char XSC_Slot);
void Analog_CPU_XSC_Write(unsigned char Rx, unsigned char Tx, char XSC_Slot);


#endif /*--- #ifndef _AB_CPU_H_ ---*/

