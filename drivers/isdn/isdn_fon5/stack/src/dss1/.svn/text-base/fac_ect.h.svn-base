/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_ect.h 1.8 2006/07/18 10:30:13Z strevisany Exp $
 *
 * $Log: fac_ect.h $
 * Revision 1.8  2006/07/18 10:30:13Z  strevisany
 * - Bugfix ExplizitECT
 * - Zusatzfunktionen für SIP-DTrace
 * Revision 1.7  2000/02/15 10:40:28Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.6  1999/06/29 14:50:51Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.5  1999/06/09 13:22:41  MPommerenke
 * - KLinde: explicit ECT Execute korrigiert
 * Revision 1.4  1998/02/24 10:02:15  HJOrtmann
 * - HJO: bei PICO nur Gebühren, keine SupplServices
 * Revision 1.3  1998/02/13 13:44:00  HJOrtmann
 * - HJO: Ausgaben nur über DEBUG
 * Revision 1.2  1998/02/13 10:29:00  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:34  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
#ifndef _ect_h_
#define _ect_h_

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (ECT)
#define ECT_HandleInv(OperationValue, p, ende)			{}
#define ECT_HandleRR(OperationValue, p, ende, InvokeID)		{}
#define ECT_HandleError(OperationValue, p, ende, InvokeID)	{}
#define ECT_SendLinkIDRequest_Inv(TxBuffer)			0
#define ECT_SendExecute_Inv(TxBuffer)				0
#define ECT_SendExplicitExecute_Inv(TxBuffer, LinkID)		0
#else

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void ECT_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned ECT_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende,
                  int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void ECT_HandleError(unsigned OperationValue, BYTE *p, BYTE *ende,
                     int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ECT_SendLinkIDRequest_Inv(BYTE *TxBuffer);

#if defined(SIP)
int ECT_SendLinkIDRequest_RR(BYTE *TxBuffer, int InvokeID);
int ECT_SendExplicitExecute_RE(BYTE *TxBuffer, int InvokeID, int Error);
#endif
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ECT_SendExecute_Inv(BYTE *TxBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ECT_SendExplicitExecute_Inv(BYTE *TxBuffer, int LinkID);

#endif	/* !ECT */

#ifdef __cplusplus
}
#endif

#endif  /* _ect_h_ */
