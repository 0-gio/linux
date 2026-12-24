/*---------------------------------------------------------------------------*\

 * $Id: b3_hdl.h 1.6 2004/06/02 07:57:28Z MPlein Exp $

 * $Log: b3_hdl.h $
 * Revision 1.6  2004/06/02 07:57:28Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.5  1999/09/06 13:10:45Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.4  1999/06/11 09:21:04  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.3  1998/03/02 17:15:17  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.2  1997/03/14 14:48:32  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.1  1996/03/08 16:21:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef B3_HDL_H
#define B3_HDL_H

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

#ifdef __cplusplus
extern "C" {
#endif

#include "b3_data.h"

extern void B3_Handler (void);

#if defined(X31) || defined(DTRANSP_OVER_B)
B3_DATA *B3_Access(BCHAN BChan);
#endif

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(T90)
extern BOOL B3_FreeT90PendingDataReqs
     ( B3_T90PendingDataB3ReqParams *Anker,
       USHORT                       Message,
       BOOL                         IsFirstPendingFrame
     );
#endif
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(T90)
extern void B3_RememberT90PendingReq
       ( int32               Param1,
         int32               Param2
       );
#endif

#ifdef __cplusplus
}
#endif

#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

#endif /*--- #ifndef B3_HDL_H ---*/
