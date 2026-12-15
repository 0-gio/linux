/*--------------------------------------------------------------------------*\
    Modul : fac_mwi.h  created at  Fri 23-Jul-1999 14:08:49 by klinde
    $Id: fac_mwi.h 1.5 2005/11/01 14:37:13Z strevisany Exp $
    $Log: fac_mwi.h $
    Revision 1.5  2005/11/01 14:37:13Z  strevisany
    - MWI-Typen richtig
    Revision 1.4  2005/04/25 06:31:45Z  strevisany
    Revision 1.3  2001/01/04 10:48:19Z  klinde
    - KL/ST: MWI Endlosschleife gefixt
             MWI Called Party Number Erweiterung
    Revision 1.2  2000/02/15 10:40:28Z  HJOrtmann
    - KL: sichere ASN1 Decodierung 
    Revision 1.1  1999/08/02 14:57:49Z  HJOrtmann
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _mwi_h_
#define _mwi_h_

#include "basetype.h"
#include "d3data.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(MWI)
#define MWI_HandleInv(OperationValue, p, pD3Info)               {}
#define MWI_HandleRR(OperationValue, p, InvokeID)               {}
#define MWI_HandleError(OperationValue)                         {}
#define MWI_Activate_Inv(TxBuffer,                         \
                         InvokeID,                         \
                         ReceivingUserNumber,              \
                         BasicService,                     \
                         ControllingUserNumber,            \
                         NumberOfMessages,                 \
                         ControllingUserProvidedNumber,    \
                         GeneralizedTime,                  \
                         MessageReference,                 \
                         MessageStatus,                    \
                         InvocationMode )                       0
#define MWI_Deactivate_Inv(TxBuffer,                       \
                           InvokeID,                       \
                           ReceivingUserNumber,            \
                           BasicService,                   \
                           ControllingUserNumber,          \
                           InvocationMode )                     0
#else

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned MWI_HandleInv(unsigned OperationValue, BYTE *p, D3_INFO *pD3Info);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned MWI_HandleRR(unsigned OperationValue, BYTE *p, int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MWI_HandleError(unsigned OperationValue);

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int MWI_Activate_Inv(BYTE  *TxBuffer,
                     int    InvokeID,
                     BYTE  *ReceivingUserNumber,
                     _cword BasicService,
                     BYTE  *ControllingUserNumber,
                     long   NumberOfMessages,
                     BYTE  *ControllingUserProvidedNumber,
                     BYTE  *GeneralizedTime,
                     _cword MessageReference,
                     _cword MessageStatus,
                     _cword InvocationMode );

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int MWI_Deactivate_Inv(BYTE  *TxBuffer,
                       int    InvokeID,
                       BYTE  *ReceivingUserNumber,
                       _cword BasicService,
                       BYTE  *ControllingUserNumber,
                       _cword InvocationMode );


#endif  /* !MWI */

#ifdef __cplusplus
}
#endif

#endif  /* _mwi_h_ */
