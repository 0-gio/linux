/*---------------------------------------------------------------------------*\

 * $Id: li.h 1.4 1998/02/26 10:27:05Z HJOrtmann Rel $

 * $Log: li.h $
 * Revision 1.4  1998/02/26 10:27:05Z  HJOrtmann
 * - HJO: DEBUG neue Konsistenz
 * Revision 1.3  1997/03/14 14:48:45  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.2  1996/04/22 10:22:13  HJORTMANN
 * -HJO/Diego: NDEBUG Version ohne Overhead
 * Revision 1.1  1996/03/08 16:21:52  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _LI_H
#define _LI_H

#ifdef __cplusplus
extern "C" {
#endif


typedef struct _LI {
#   if !defined (NDEBUG)
    unsigned LI1Kennung;
#   endif
    struct _LI *Nachfolger;
    struct _LI *Vorgaenger;
#   if !defined (NDEBUG)
    unsigned Identifier;
    unsigned LI2Kennung;
#   endif
} LI;

#if defined(NDEBUG)

extern	void	_LI_Append(LI *(*Anchor), LI *NewElement);
extern	LI *	_LI_RemoveFirst (LI *(*Anchor));
extern	LI *	_LI_RemoveLast(LI *(*Anchor));
extern	LI *	_LI_SelectRemove(LI *(*Anchor), LI *Element);
#define 	_LI_SelectFirst(Anchor)     (Anchor)
extern	LI *	_LI_SelectNext(LI *Anchor);
extern	int	_LI_Size( LI *Anchor);
extern void	_LI_AddTop( LI *(*Anchor), LI* Element);

#else

extern void __LI_Append(LI *(*Anchor), LI *NewElement, char *File, int line);
extern LI * __LI_RemoveFirst (LI *(*Anchor), char *file, int line);
extern LI * __LI_RemoveLast(LI *(*Anchor), char *File, int line);
extern LI * __LI_SelectRemove(LI *(*Anchor), LI *Element, char *File, int line);
extern LI * __LI_SelectFirst (LI *Anker, char *File, int line);
extern LI * __LI_SelectNext(LI *Anchor, char *File, int line);
extern int  __LI_Size( LI *Anchor, char *File, int line);
extern void __LI_AddTop( LI *(*Anchor), LI* Element, char *File, int line);
extern int  _LI_Check (LI *A, char *name, int line);

#define _LI_Append(A,N)     	__LI_Append(A,N,__FILE__,__LINE__)
#define _LI_RemoveFirst(A)  	__LI_RemoveFirst(A,__FILE__,__LINE__)
#define _LI_RemoveLast(A)   	__LI_RemoveLast(A,__FILE__,__LINE__)
#define _LI_SelectRemove(A,E)	__LI_SelectRemove(A,E,__FILE__,__LINE__)
#define _LI_SelectFirst(A)	__LI_SelectFirst(A,__FILE__,__LINE__)
#define _LI_SelectNext(A)	__LI_SelectNext(A,__FILE__,__LINE__)
#define _LI_Size(A)		__LI_Size(A,__FILE__,__LINE__)
#define _LI_AddTop(A,E)     	__LI_AddTop(A,E,__FILE__,__LINE__)

#endif	/*----- NDEBUG -----*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define LI_IsNotEmpty(Anker)	 ((Anker) != NULL)
#define LI_Init(Anker)           { (Anker) = NULL ; }

#define LI_Append(Anker, Obj)	 (void)_LI_Append((LI **) (Anker), (LI *) (Obj))
#define LI_Remove(Anker, Obj)	 (void*)_LI_SelectRemove((LI **) (Anker), (LI *) (Obj))
#define LI_RemoveFirst(Anker)	 (void*)_LI_RemoveFirst((LI **) (Anker))
#define LI_RemoveLast(Anker)	 (void*)_LI_RemoveLast((LI **) (Anker))
#define LI_SelectFirst(Anker)	 (void*)_LI_SelectFirst((LI *) Anker)
#define LI_SelectNext(Anker)	 (void*)_LI_SelectNext((LI *) (Anker))
#define LI_AddTop(Anker, Obj)	 (void)_LI_AddTop((LI **) (Anker), (LI *) (Obj))
#define LI_Size(Anker)		 (int)_LI_Size((LI *) (Anker))

#ifdef __cplusplus
}
#endif

#endif /* _LI_H */
