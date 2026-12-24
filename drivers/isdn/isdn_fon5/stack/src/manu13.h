/*---------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu13.h 1.6 2003/08/28 12:31:25Z mpommerenke Exp $

    $Id: manu13.h 1.6 2003/08/28 12:31:25Z mpommerenke Exp $

    $Log: manu13.h $
    Revision 1.6  2003/08/28 12:31:25Z  mpommerenke
    Revision 1.10  2003/08/27 09:36:47  udo
    - Neu: Packet-Capture über CAPI-Manu-13-Msgs
    - BUGIFX: Keine Schleife mehr, die mehrere Manu-Ind verschickt.
      Der CAPI-Client muss nun jede Ind über einen neuen Req anfordern (More-Param)

    Revision 1.9  2003/08/22 08:51:41  udo
    - Updates von SvenT/MaPom
      U.a. Dun-Einwahl mit IPAQ

    Revision 1.5  2003/08/12 13:34:55Z  mpommerenke
    Revision 1.7  2003/08/08 08:03:43  udo
    - Update von Mapom

    Revision 1.4  2003/08/06 08:18:15Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.3  2003/07/16 09:20:42Z  mpommerenke
    Revision 1.2  2003/07/09 10:35:54Z  NPansch
    - NP: Release der Anwendung wird berücksichtigt
    Revision 1.1  2003/07/01 10:38:03Z  NPansch
    Initial revision

\*---------------------------------------------------------------------------*/
#ifndef MANU13_H
#define MANU13_H

#include "manuint.h"

#if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
enum _manu_13_function {
    manu_13_register             = 0,
    manu_13_release              = 1,
    manu_13_write_config_data    = 2,
    manu_13_read_config_data     = 3,
    manu_13_read_statistic_data  = 4,
    manu_13_read_journal         = 5,
    manu_13_clear_statistic_data = 6,
    manu_13_clear_journal        = 7,
    manu_13_read_mac             = 8,
    manu_13_read_status          = 9,

    manu_13_start_capture        = 10,
    manu_13_read_capture_status  = 11,
    manu_13_read_capture         = 12
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_DSLCFG(void);
void CAP_MRelease_DSLCFG(_cword ApplId);
void ManuREQHandler_DSLConfig(_cmsg *cmsg);
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
void CAP_MPowerUp_DSLCFG(void);
unsigned int DSLCFG_ConfCheck(_cmsg *cmsg);
#endif
#endif /* #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) */

#endif /* #ifndef MANU13_H */

