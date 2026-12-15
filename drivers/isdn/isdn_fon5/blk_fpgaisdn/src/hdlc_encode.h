/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc_encode.h 1.2 2003/06/11 11:31:05Z blabitzke Exp $

    $Id: hdlc_encode.h 1.2 2003/06/11 11:31:05Z blabitzke Exp $

    $Log: hdlc_encode.h $
    Revision 1.2  2003/06/11 11:31:05Z  blabitzke
    Entfernen ueberfluessiger Includes
    Revision 1.3  2003/06/11 11:25:06Z  blabitzke
    Ueberfluessige Includes entfernt
    Revision 1.2  2002/11/19 12:24:57Z  blabitzke
    - BL: Update der HDLC-Routinen
    Revision 1.2  2002/11/15 12:22:29Z  blabitzke
    Integration beendet
    Revision 1.1  2002/10/24 17:08:25Z  blabitzke
    Initial revision
    Revision 1.11  2002/10/22 11:51:29Z  blabitzke
    FCS-Handling korrigiert
    Revision 1.10  2002/10/17 14:28:13Z  blabitzke
    Abschliessende Korrekturen
    Revision 1.9  2002/10/17 12:39:30Z  blabitzke
    read_data_shift vor dem Aufruf der FCS-Berechnung korrigiert
    Revision 1.8  2002/10/16 12:11:06Z  blabitzke
    Bugfix: hdlc_rx - Vergleich des Oktetts mit 0x7E war falsch
    Revision 1.7  2002/10/16 11:58:48Z  blabitzke
    finished-Berechnung muss vor jedem neuen while()-Lauf stattfinden
    Revision 1.6  2002/10/15 18:18:38Z  blabitzke
    Ueberpruefen, ob Puffergroesse ueberschritten wird -> Abbruch
    Revision 1.5  2002/10/15 17:02:40Z  blabitzke
    - Falsche Speicheralloziierung aus hdlc_write korrigiert (Tipp von Karsten Linde)
    - Einige debug_asserts im Code verteilt
    Revision 1.4  2002/10/15 15:13:45Z  blabitzke
    Zustand vom 14.10. bzgl. der Lauffaehigkeit erreicht
    Revision 1.3  2002/10/15 14:16:54Z  blabitzke
    Entwicklung mit Cygwin und Studio moeglich gemacht
    Revision 1.2  2002/10/15 13:43:49Z  blabitzke
    - Neue Arbeitsumgebung
    - uebersetzbar
    Revision 1.1  2002/10/15 11:43:19Z  blabitzke
    Initial revision
    Revision 1.1  2002/10/15 11:11:18Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef HDLC_ENCODE_H
#define HDLC_ENCODE_H

#include "hdlc_intern.h"

#ifdef HDLC_PRESERVE_BUFFER
#define HDLC_COPY_BUFFER (*buf & (0xFF << bpb))
#else
#define HDLC_COPY_BUFFER (0xFF << bpb)
#endif

#endif /* ifndef HDLC_ENCODE_H */

