/*---------------------------------------------------------------------------*\

 * $Id: potsd3_hdl.h 1.1 2005/02/02 13:03:42Z MPlein Exp $

 * $Log: potsd3_hdl.h $
 * Revision 1.1  2005/02/02 13:03:42Z  MPlein
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _POTSD3_HDL_H
#define _POTSD3_HDL_H

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(POTS_D_CHANNEL)
extern void HandlePots(PLCI plci);
#endif /* defined(POTS_D_CHANNEL) */

#ifdef __cplusplus
}
#endif

#endif		/* _POTSD3_HDL_H */
