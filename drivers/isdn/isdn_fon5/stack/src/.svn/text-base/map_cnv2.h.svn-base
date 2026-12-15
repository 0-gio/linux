/*---------------------------------------------------------------------------*\

 * $Id: map_cnv2.h 1.2 2000/07/10 14:22:51Z HJOrtmann Exp $

 * $Log: map_cnv2.h $
 * Revision 1.2  2000/07/10 14:22:51Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.1  1996/03/08 16:21:57Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _conv20_h_
#define _conv20_h_

#ifdef __cplusplus
extern "C" {
#endif

#include "capi20.h"


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#define CA_MAP_Convert_m20_to_c20(msg20, c20)   \
{                                               \
    assert (msg20 != NULL);                     \
    assert (c20 != NULL);                       \
    CAPI_MESSAGE_2_CMSG((_cmsg *)c20, msg20);   \
}

/*--------------------------------------------------------------------------*\
    msg20 mu· auf einen genÅgend gro·en freien Speicherbereich zeigen.
    Die Maximalgrî·e einer Message ist laut CAPI20.h 2048 Byte.
\*--------------------------------------------------------------------------*/
#define CA_MAP_Convert_c20_to_m20(c20, msg20)   \
{                                               \
    assert (c20 != NULL);                       \
    assert (msg20 != NULL);                     \
    CAPI_CMSG_2_MESSAGE((_cmsg *)c20, msg20);   \
}


#ifdef __cplusplus
}
#endif

#endif	/* _conv20_h_ */
