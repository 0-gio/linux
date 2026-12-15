/*--------------------------------------------------------------------------*\
    Modul : fac_3pty.h  created at  Fri 30-Jan-1998 10:49:21 by KLINDE
    $Id: fac_3pty.h 1.3 1999/06/29 14:47:45Z MPommerenke Exp $
    $Log: fac_3pty.h $
    Revision 1.3  1999/06/29 14:47:45Z  MPommerenke
    - MaPom/Klinde: signed/unsigned probleme korrigiert
    Revision 1.2  1998/02/24 10:02:13  HJOrtmann
    - HJO: bei PICO nur Gebühren, keine SupplServices
    Revision 1.1  1998/02/23 10:45:27  HJOrtmann
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _3pty_h_
#define _3pty_h_

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (PTY3)
#define PTY3_HandleInv(OperationValue, p, ende)			{}
#define PTY3_HandleRR(OperationValue, p, ende, InvokeID)	{}
#define PTY3_HandleError(OperationValue, p, ende, InvokeID)	{}
#define PTY3_SendBegin3PTY_Inv(TxBuffer) 			0
#define PTY3_SendEnd3PTY_Inv(TxBuffer)				0
#else


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void PTY3_HandleError(unsigned OperationValue, BYTE *p, BYTE *ende, int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int PTY3_SendBegin3PTY_Inv(BYTE *TxBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int PTY3_SendEnd3PTY_Inv(BYTE *TxBuffer);

#endif	/* !PTY3 */

#ifdef __cplusplus
}
#endif

#endif  /* _3pty_h_ */
