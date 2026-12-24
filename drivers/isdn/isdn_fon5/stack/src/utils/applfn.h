/*---------------------------------------------------------------------------*\

 * $Id: applfn.h 1.1 1996/03/08 16:22:36Z HJORTMANN Rel $

 * $Log: applfn.h $
 * Revision 1.1  1996/03/08 16:22:36Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _APPLFN_H
#define _APPLFN_H

typedef struct {
    word Nr;
    void *Buffer;
    } __ApplsFirstNext;

typedef __ApplsFirstNext *_ApplsFirstNext;

#endif
