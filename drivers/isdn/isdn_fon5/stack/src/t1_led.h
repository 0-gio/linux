/*---------------------------------------------------------------------------*\

$Id: t1_led.h 1.8 1999/06/09 14:35:35Z MPommerenke Exp $

$Log: t1_led.h $
Revision 1.8  1999/06/09 14:35:35Z  MPommerenke
- MaPom: "Header file not guarded against multiple inclusion" 
Revision 1.7  1999/03/01 16:36:55  HJOrtmann
- HJO: guard against multiple inclusion
Revision 1.6  1997/04/22 15:21:42  HJORTMANN
- HJO: immer deklarieren
Revision 1.5  1997/04/09 13:43:01  JSchieberlein.sw.avm
- JOSH: Switch_Led -> CM_Switch_Led
Revision 1.4  1996/10/30 18:45:15  HJORTMANN
- HJO: T1 Anpassungen wg. 1TR6
Revision 1.3  1996/10/18 16:01:59  HJORTMANN
- HJO: BOOL aus basetype.h nutzen
Revision 1.2  1996/10/15 18:00:53  HJORTMANN
- HJO/JOSH: T1 Leds vorbereiten
Revision 1.1  1996/10/11 17:32:09  HJORTMANN
Initial revision

\*---------------------------------------------------------------------------*/
#ifndef T1_LED_INC
#define T1_LED_INC

/*---------------------------------------------------------------------------*\
   Initialise and enable led display
\*---------------------------------------------------------------------------*/
void InitLeds(void);

/*---------------------------------------------------------------------------*\
     Switch_BchanLed :
	on = TRUE to switch led on, FALSE to switch off.
	Bchan = in range 0 to 29 inclusive
\*---------------------------------------------------------------------------*/
void Switch_BchanLed( BOOL on, unsigned int Bchan);

/*---------------------------------------------------------------------------*\
     CM_Switch_Led : Switches host and e2 led on or off :
     e.g. Switch_Led(TRUE, E2_LED) switches e2 led on. All led bits
     not defined here correspond to b channel leds. They may be accessed
     using the function above.
	 LSB		is b-channel 0 led
	 Bit 0x20000000 is bchannel 29 led
\*---------------------------------------------------------------------------*/
#define HOST_LED	   0x40000000
#define E2_LED		   0x80000000
void CM_Switch_Led( BOOL on, unsigned int Led );

#endif /* T1_LED_INC */

