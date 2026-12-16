/*-------------------------------------------------------------------------------------*\

    $Id: dsl_atm_statistic.h 1.2 2003/08/06 07:37:38Z NPansch Exp $

    $Log: dsl_atm_statistic.h $
    Revision 1.2  2003/08/06 07:37:38Z  NPansch
    - NP: Abgleich mit AP
    Revision 1.1  2003/07/01 11:32:42Z  NPansch
    Initial revision
    Revision 1.1  2003/06/26 13:31:15Z  mpommerenke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _dsl_atm_statistic_h_
#define _dsl_atm_statistic_h_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "adsllinemanagement.h"

/*-------------------------------------------------------------------------------------*\
    Returnwerte:

    0   Success
\*-------------------------------------------------------------------------------------*/
unsigned int DSL_ATM_Read_DSL_Version(unsigned int *);
unsigned int DSL_ATM_Read_Modem_Status(struct _LmState **);
unsigned int DSL_ATM_Read_Identification(unsigned char **);
unsigned int DSL_ATM_Read_Line_Parameters(struct _LmParameters **);
unsigned int DSL_ATM_Read_Carriers(struct _LmCarriers **);
unsigned int DSL_ATM_Read_DSL_Statistic(unsigned char **);
unsigned int DSL_ATM_Read_Debug(struct _LmDebug **);
unsigned int DSL_ATM_Read_ATM_Statistic(struct ATM_Statistic **);
unsigned int DSL_ATM_Read_VCC_Statistic(struct VCC_Statistic **);

unsigned int DSL_ATM_Register_Notify(void (*Notify_Modem_Status)(void), void (*Notify_Debug)(void));


#endif /*--- #ifndef _dsl_atm_statistic_h_ ---*/
