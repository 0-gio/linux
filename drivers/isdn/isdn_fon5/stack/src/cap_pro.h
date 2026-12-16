/*---------------------------------------------------------------------------*\

 * $Id: cap_pro.h 1.4 1999/06/09 14:35:33Z MPommerenke Exp $

 * $Log: cap_pro.h $
 * Revision 1.4  1999/06/09 14:35:33Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.3  1998/09/01 10:39:02  HJOrtmann
 * - HJO: CAPI_ProtocolSetParameter neue Schnittstelle
 *        SELECT_B_PROTOCOL ignoriert CAPI Parameter
 *        BChannelInformation wg. Festverbindungen und CAPI 1.1
 * Revision 1.2  1996/10/24 12:24:25  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.1  1996/03/08 16:21:40  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _CAP_PRO_H_
#define _CAP_PRO_H_

#ifdef __cplusplus
extern "C" {
#endif

extern _cword CAPI_ProtocolSetParameter (_cmsg *cmsg, PLCI p, int Index, BOOL ChannelAlloc);
extern void CAPI_ProtocolActivate(PLCI p);

#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef _CAP_PRO_H_ ---*/
