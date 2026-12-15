/*---------------------------------------------------------------------------*\

 * $Id: sipd3_hdl.h 1.1 2005/02/02 13:03:40Z MPlein Exp $

 * $Log: sipd3_hdl.h $
 * Revision 1.1  2005/02/02 13:03:40Z  MPlein
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _SIPD3_HDL_H
#define _SIPD3_HDL_H

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(SIP)
extern BOOL CheckForSip(PLCI plci);
#endif /* defined(SIP) */

#ifdef __cplusplus
}
#endif

#endif		/* _SIPD3_HDL_H */
