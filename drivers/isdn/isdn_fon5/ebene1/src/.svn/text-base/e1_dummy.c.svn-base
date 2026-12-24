/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_dummy.c 1.1 2004/01/26 12:22:45Z mpommerenke Exp $
 * 
 *  $Log: e1_dummy.c $
 *  Revision 1.1  2004/01/26 12:22:45Z  mpommerenke
 *  Initial revision
 *  Revision 1.9  1999/09/16 15:54:39Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.8  1999/09/10 11:43:55Z  NPansch
 *  - NP: Kosmetik
 *  Revision 1.7  1999/08/06 13:38:13Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/03/18 13:22:36  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.4  1999/01/22 12:18:35  NPANSCH
 *  - NP: Aufteilung E1-Header
 *  Revision 1.3  1998/12/22 13:03:53  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1_priv.h"
#include "blk.h"

unsigned long E1_TimeBase;                 /* nur für Windows95 VXD-Treiber  */

/*---------------------------------------------------------------------------*\
 * Polling der BLK-Ebene 
\*---------------------------------------------------------------------------*/
void E1_Handler(void)
{
    if (E1_InitStatus != INIT_RESET)
        BLK_Poll();
}

/*---------------------------------------------------------------------------*\
 * Einschalten des Timer-IRQ
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void E1_EnableTimer(void) 
{
    if (E1_InitStatus != INIT_RESET)
        BLK_EnableTimer();
}
#endif

/*---------------------------------------------------------------------------*\
 * Ausschalten des Timer-IRQ
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void E1_DisableTimer(void) 
{
    if (E1_InitStatus != INIT_RESET)
        BLK_DisableTimer();
}
#endif

