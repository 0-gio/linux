/*--------------------------------------------------------------------------*\
    Modul : fac_ccnr.h  created at  Fri 27-Oct-2000 16:38:39 by klinde
    $Id: fac_ccnr.h 1.2 2001/03/16 15:49:10Z mbahr Exp $
    $Log: fac_ccnr.h $
    Revision 1.2  2001/03/16 15:49:10Z  mbahr
    mbahr: Copy-Paste-Fehler korrigiert
    Revision 1.1  2000/12/01 10:11:43Z  HJOrtmann
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _fac_ccnr_h_
#define _fac_ccnr_h_

#include "basetype.h"
#include "d3data.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (CCNR)
#define CCNR_HandleInv(OperationValue, p)                                   {}
#define CCNR_HandleRR(OperationValue, p, ende, InvokeID)                    {}
#define CCNR_HandleError(OperationValue)                                    {}
#define CCNR_SendRequest_Inv(TxBuffer, CallLinkageID)                       0
#define CCNR_SendInterrogate_Inv(TxBuffer, CCBSReference, TypeOfPartyNumber, Public, NumberDigits )  0
#else

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCNR_HandleInv(unsigned OperationValue, BYTE *p);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCNR_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CCNR_HandleError(unsigned OperationValue);

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCNR_SendRequest_Inv(BYTE *TxBuffer, BYTE CallLinkageID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCNR_SendInterrogate_Inv(BYTE *TxBuffer, BYTE CCBSReference,
                             BYTE TypeOfPartyNumber, BYTE PublicTypeOfNumber,
                             BYTE *NumberDigits );


#endif  /* !CCNR */

#ifdef __cplusplus
}
#endif

#endif  /* _fac_ccnr_h_ */
