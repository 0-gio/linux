/*---------------------------------------------------------------------------*\

 * $Id: listen.h 1.1 1996/03/08 16:21:53Z HJORTMANN Rel $

 * $Log: listen.h $
 * Revision 1.1  1996/03/08 16:21:53Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* LISTEN steht fÅr Listen fÅr variable Inhalte. Der Buffer stellt dabei */
/* den Platz fÅr die Listenverwaltungs-Informationen */

#ifndef _LISTEN_H
#define _LISTEN_H

#include "li.h"
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
#define Liste_IsNotEmpty(Anker)  (LI_IsNotEmpty(Anker))
/*-------------------------------------------------------------------------*/
#define Liste_Init(Anker)        LI_Init(Anker)
/*-------------------------------------------------------------------------*/
#define Liste_SelectFirst(Anker) LI_SelectFirst(Anker)
/*-------------------------------------------------------------------------*/
#define Liste_Append(Anker, Obj)\
        (void) _LI_Append((LI **) (Anker), (LI *) (Obj))
/*-------------------------------------------------------------------------*/
#define Liste_RemoveFirst(Anker) \
        (void *) _LI_RemoveFirst((LI **) (Anker))
/*-------------------------------------------------------------------------*/
#define Liste_RemoveLast(Anker) \
        (void *) _LI_RemoveLast((LI **) (Anker))
/*-------------------------------------------------------------------------*/
#define Liste_Remove(Anker, Obj) \
        (void *) _LI_SelectRemove((LI **) (Anker), (LI *) (Obj))
/*-------------------------------------------------------------------------*/
#define Liste_SelectNext(Anker) \
        (void *) _LI_SelectNext((LI *) (Anker))
/*-------------------------------------------------------------------------*/

#endif /* _LISTEN_H */
