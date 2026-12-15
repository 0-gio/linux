/*---------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu12.h 1.4 2003/08/06 08:18:14Z NPansch Exp $

    $Id: manu12.h 1.4 2003/08/06 08:18:14Z NPansch Exp $

    $Log: manu12.h $
    Revision 1.4  2003/08/06 08:18:14Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.3  2003/07/16 09:20:41Z  mpommerenke
    Revision 1.2  2003/07/09 10:35:53Z  NPansch
    - NP: Release der Anwendung wird berücksichtigt
    Revision 1.1  2003/07/01 10:38:05Z  NPansch
    Initial revision

\*---------------------------------------------------------------------------*/
#ifndef MANU12_H
#define MANU12_H

#include "manuint.h"

#if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))

#define DSLATM_SERVICE_MODEMSTATUS  0x0001
#define DSLATM_SERVICE_IDVERSION    0x0002
#define DSLATM_SERVICE_IDPARAMS     0x0004
#define DSLATM_SERVICE_CARRIERS     0x0008
#define DSLATM_SERVICE_STATISTIC    0x0010
#define DSLATM_SERVICE_DEBUG        0x0020
#define DSLATM_SERVICE_ATMSTATISTIC 0x0040
#define DSLATM_SERVICE_VCCSTATISTIC 0x0080

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
enum _manu_12_function {
    manu_12_modem_status   = DSLATM_SERVICE_MODEMSTATUS,
    manu_12_id_version     = DSLATM_SERVICE_IDVERSION,
    manu_12_id_params      = DSLATM_SERVICE_IDPARAMS,
    manu_12_carriers       = DSLATM_SERVICE_CARRIERS,
    manu_12_line_statistic = DSLATM_SERVICE_STATISTIC,
    manu_12_debug          = DSLATM_SERVICE_DEBUG,
    manu_12_atm_statistic  = DSLATM_SERVICE_ATMSTATISTIC,
    manu_12_vcc_statistic  = DSLATM_SERVICE_VCCSTATISTIC 
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_DSLATM(void);
void CAP_MRelease_DSLATM(_cword ApplId);
void ManuREQHandler_DSLATM(_cmsg *cmsg);
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
void CAP_MPowerUp_DSLATM(void);
unsigned int DSLATM_ConfCheck(_cmsg *cmsg, _cword Service);
#endif

#endif /* #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) */

#endif /* #ifndef MANU12_H */

