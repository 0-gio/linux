/*---------------------------------------------------------------------------*\

 * $Id: cip.h 1.4 2004/08/04 13:06:12Z strevisany Exp $

 * $Log: cip.h $
 * Revision 1.4  2004/08/04 13:06:12Z  strevisany
 * Revision 1.3  2004/04/15 15:35:12Z  strevisany
 * Revision 1.2  1999/06/09 14:35:33Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.1  1997/03/24 09:20:09  HJORTMANN
 * Initial revision
 * Revision 1.1  1996/03/08 16:22:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _INC_CIP
#define _INC_CIP

#ifdef __cplusplus
extern "C" {
#endif

#include "capi20.h"

#if defined(SIP)
#define CIPVALUE_SPEECH                 1
#define CIPVALUE_UNRESTRICTED           2
#define CIPVALUE_3_1_KHZ                4
#define CIPVALUE_SIP_NT_SPEECH         10
#define CIPVALUE_SIP_NT_3_1_KHZ        11
#define CIPVALUE_SIP_NT_UNRESTRICTED   12
#define CIPVALUE_TELEPHONY             16
#endif

extern void CIP_Init(void);
extern BOOL CIP2Message (_cword CIP, _cstruct BC, _cstruct HLC);
extern int  Message2CIP  (_cstruct BC, _cstruct HLC, _cdword Inmask, _cdword *Outmask);

#ifdef __cplusplus
}
#endif

#endif
