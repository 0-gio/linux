/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu.c 1.125 2006/03/15 10:27:52Z strevisany Exp $

    $Id: manu.c 1.125 2006/03/15 10:27:52Z strevisany Exp $

    $Log: manu.c $
    Revision 1.125  2006/03/15 10:27:52Z  strevisany
    Revision 1.124  2006/02/24 12:18:40Z  strevisany
    Revision 1.123  2006/02/16 18:00:27Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.122  2004/05/27 10:41:36Z  ugillieron
    Revision 1.121  2004/05/26 08:13:51Z  broesicke
    Revision 1.120  2003/12/15 11:34:59Z  strevisany
    Revision 1.119  2003/12/09 15:32:43Z  strevisany
    Revision 1.118  2003/12/02 11:37:02Z  klinde
    Debugarray doppelt vorhanden auf Accesspoint
    Revision 1.117  2003/11/17 09:27:48Z  NPansch
    - NP: BT_DebugLevel
    Revision 1.116  2003/07/01 10:37:15Z  NPansch
    - NP: Manufacturer #12 und #13 implementiert
    Revision 1.115  2003/05/27 08:18:37Z  NPansch
    - NP: neues Manu-Modul für Hardware-Funktionen
    Revision 1.114  2003/02/06 10:46:12Z  Mplein
    -MP: Lokale includes
    Revision 1.113  2003/01/29 08:26:36Z  blabitzke
    Umstrukturierung der Implementierung

\*-------------------------------------------------------------------------------------*/

#include "manumain.c"
#include "manuatm.c"
#include "manufx.c"
#include "manusup.c"
#include "manutro.c"
#include "manuusa.c"
#include "manuvcom.c"
#include "manuhard.c"
#include "manu12.c"
#include "manu13.c"
#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
#include "manudect.c"
#include "manudeup.c"
#include "manudepb.c"
#include "manudets.c"
#endif

#if !defined(BT_ACCESS) && !defined(ARM)
unsigned char BT_DebugLevel[MAX_DEBUG_ID][MAX_DEBUG_SUBID];
#endif

