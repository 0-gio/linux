/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_ccbs.h 1.5 2000/02/15 10:40:28Z HJOrtmann Exp $
 *
 * $Log: fac_ccbs.h $
 * Revision 1.5  2000/02/15 10:40:28Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.4  1999/06/29 14:49:09Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.3  1999/06/11 09:21:18  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.2  1999/06/02 10:48:30  HJOrtmann
 * - HJO/KL: ?!
 *
\*--------------------------------------------------------------------------*/
#ifndef _fac_ccbs_h_
#define _fac_ccbs_h_

#include "basetype.h"
#include "d3data.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (CCBS)
#define CCBS_HandleInv(OperationValue, p, ende, InvokeID, pD3Info)         {}
#define CCBS_HandleRR(OperationValue, p, ende, InvokeID)                   {}
#define CCBS_HandleError(OperationValue, p, ende, InvokeID)                {}
#define CCBS_SendRequest_Inv(TxBuffer, CallLinkageID)                       0
#define CCBS_SendDeactivate_Inv(TxBuffer, CCBSReference)                    0
#define CCBS_SendInterrogate_Inv(TxBuffer, CCBSReference, TypeOfPartyNumber, Public, NumberDigits )  0
#define CCBS_SendCall_Inv(TxBuffer, CCBSReference)                          0
#define CCBS_SendStatusRequest_RR(TxBuffer, InvokeID, StatusReport)         0
#else

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCBS_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende,
                    int InvokeID, D3_INFO *pD3Info);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CCBS_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende,
                   int InvokeID);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CCBS_HandleError(unsigned OperationValue, BYTE *p, BYTE *ende,
                      int InvokeID);

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCBS_SendRequest_Inv(BYTE *TxBuffer, BYTE CallLinkageID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCBS_SendDeactivate_Inv(BYTE *TxBuffer, BYTE CCBSReference);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCBS_SendInterrogate_Inv(BYTE *TxBuffer, BYTE CCBSReference,
                             BYTE TypeOfPartyNumber, BYTE PublicTypeOfNumber,
                             BYTE *NumberDigits );

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CCBS_SendCall_Inv(BYTE *TxBuffer, BYTE CCBSReference);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CCBS_SendStatusRequest_RR(BYTE *TxBuffer, int InvokeID,
                               BYTE StatusReport);


int CCBS_SendCallInfoRetain_Inv(BYTE *TxBuffer, BYTE CallLinkageId);
int CCBS_SendEraseCallLinkageId_Inv(BYTE *TxBuffer, BYTE CallLinkageId);
int CCBS_SendRequest_RR(BYTE *TxBuffer, BYTE CCBSReference);
int CCBS_SendStatusRequest_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, 
							   BYTE *BC, BYTE *HLC, BYTE *LLC);
int CCBS_SendRemoteUserFree_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, 
							    BYTE *AddressOfB, BYTE *SubaddressOfB, BYTE *BC, BYTE *HLC, BYTE *LLC);
int CCBS_SendErase_Inv(BYTE *TxBuffer, BYTE RecallMode, BYTE CCBSReference, BYTE EraseReason,
							    BYTE *AddressOfB, BYTE *SubaddressOfB, BYTE *BC, BYTE *HLC, BYTE *LLC);

#endif  /* !CCBS */

#ifdef __cplusplus
}
#endif

#endif  /* _fac_ccbs_h_ */
