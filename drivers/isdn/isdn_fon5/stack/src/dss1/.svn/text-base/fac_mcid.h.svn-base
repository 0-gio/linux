/*--------------------------------------------------------------------------*\
    Modul : fac_mcid.h  created at  Fri 27-Aug-1999 12:33:46 by klinde
    $Id: fac_mcid.h 1.3 2005/04/25 06:31:29Z strevisany Exp $
    $Log: fac_mcid.h $
    Revision 1.3  2005/04/25 06:31:29Z  strevisany
    Revision 1.2  1999/09/14 10:35:30Z  MPommerenke
    - MaPom/Klinde: MCID ergänzt
\*--------------------------------------------------------------------------*/
#ifndef _mcid_h_
#define _mcid_h_

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(MCID)
#define MCID_HandleRR(OperationValue, p, InvokeID)              {}
#define MCID_HandleError(OperationValue)                        {}
#define MCID_Request_Inv(TxBuffer, InvokeID )                   0
#else

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MCID_HandleRR(unsigned OperationValue, BYTE *p, int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MCID_HandleError(unsigned OperationValue);

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int MCID_Request_Inv(BYTE *TxBuffer, int InvokeID);


#endif  /* !MCID */

#ifdef __cplusplus
}
#endif

#endif  /* _mcid_h_ */
