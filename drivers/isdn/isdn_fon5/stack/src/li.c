/*---------------------------------------------------------------------------*\

 * $Id: li.c 1.13 2004/08/06 10:48:31Z MPlein Exp $

 * $Log: li.c $
 * Revision 1.13  2004/08/06 10:48:31Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.12  2001/10/24 12:06:47Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.11  2000/07/10 14:22:49Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.10  1998/02/26 11:40:27Z  HJOrtmann
 * - HJO: next version for debug
 * Revision 1.9  1998/02/26 10:27:00  HJOrtmann
 * - HJO: DEBUG neue Konsistenz
 * Revision 1.8  1998/02/05 14:58:47  HJOrtmann
 * - HJO/MP: (Fataler?) Listenfehler beseitigt
 * Revision 1.7  1997/03/27 09:31:45  HJORTMANN
 * - HJO: Anchor->Vorgaenger ist Zeiger auf letztes Element; damit schnelleres
 *        Anh„ngen/L”schen des letzten Elementes ohne lineares Suchen
 *        Achtung: Anchor muá immer der 'echte' Anchor sein !
 * Revision 1.6  1997/03/14 14:48:44  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen nderungen)
 * Revision 1.5  1997/01/28 16:26:26  HJORTMANN
 * - HJO: fr !NDEBUG und 16-bit: CheckValues 16bit
 * Revision 1.4  1996/10/28 15:59:12  HJORTMANN
 * - HJO: Testausgaben verfeinert
 * Revision 1.3  1996/09/09 15:09:21  HJORTMANN
 *  -HJO: Warninglevel auch fr DEBUG Version
 * Revision 1.2  1996/04/22 10:21:55  HJORTMANN
 * -HJO/Diego: NDEBUG Version ohne Overhead
 * Revision 1.1  1996/03/08 16:21:52  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "li.h"
#include "critical.h"
#include "debug.h"

#if !defined(NDEBUG)
# if defined(TARGET_32BIT) || defined (C_PLATFORM_64)
#  define LI_CONST_1	      0x12345678
#  define LI_CONST_2	      0x87654321
# else
#  define LI_CONST_1	      0x1234
#  define LI_CONST_2	      0x8765
# endif
#endif

#if !defined(NDEBUG)
#define LIAssert(p) { \
	if (!(p)) CA_PRINTF ("ListenASSERT: called in %s at line %d, by %s %d ", \
			    __FILE__, __LINE__, name, line); \
}
#else
#define LIAssert(p)
#endif


#if !defined(NDEBUG)
static unsigned LI_Randomize = 1;
#endif

/*-------------------------------------------------------------------------*\
 * H„ngt an das Ende einer verketteten Liste ein neues Listenelement an.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
void _LI_Append( LI *(*ppAnchor), LI *NewElement)
#else
void __LI_Append( LI *(*ppAnchor), LI *NewElement, char *name, int line)
#endif
{
    LI *LastElem;
    LI *Anchor;

    LIAssert (ppAnchor != NULL);
    LIAssert (NewElement != NULL);

#   if !defined(NDEBUG)
    NewElement->LI1Kennung  = LI_CONST_1;
    NewElement->LI2Kennung  = LI_CONST_2;
#   endif

    EnterCritical();

    if (*ppAnchor == NULL) {
	NewElement->Nachfolger	= NULL;
	NewElement->Vorgaenger	= NewElement;
#	if !defined(NDEBUG)
	NewElement->Identifier	= LI_Randomize++;
#	endif
	*ppAnchor		= NewElement;
    }
    else
    {
	Anchor = *ppAnchor;
	LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	LIAssert (Anchor->LI2Kennung == LI_CONST_2);

	LastElem = Anchor->Vorgaenger;
	LIAssert (LastElem != NULL);
	LIAssert (LastElem->LI1Kennung == LI_CONST_1);
	LIAssert (LastElem->LI2Kennung == LI_CONST_2);

	NewElement->Vorgaenger = LastElem;
	NewElement->Nachfolger = NULL;
#	if !defined(NDEBUG)
	NewElement->Identifier = Anchor->Identifier;
#	endif
	LastElem->Nachfolger = NewElement;
	Anchor->Vorgaenger= NewElement;
    }

    LeaveCritical();
}

/*-------------------------------------------------------------------------*\
 * H„ngt an den Anfang einer verketteten Liste ein neues Listenelement an.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
void _LI_AddTop( LI* (*ppAnchor), LI* NewElement) {
#else
void __LI_AddTop( LI* (*ppAnchor), LI* NewElement, char *name, int line) {
#endif

    LI *Anchor;

    LIAssert (ppAnchor != NULL);
    LIAssert (NewElement != NULL);

#   if !defined(NDEBUG)
    NewElement->LI1Kennung  = LI_CONST_1;
    NewElement->LI2Kennung  = LI_CONST_2;
#   endif

    EnterCritical();

    if (*ppAnchor == NULL) {
	NewElement->Nachfolger = NULL;
	NewElement->Vorgaenger = NewElement;
#	if !defined(NDEBUG)
	NewElement->Identifier	= LI_Randomize++;
#	endif
    }
    else
    {
	Anchor = *ppAnchor;
	LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	LIAssert (Anchor->LI2Kennung == LI_CONST_2);

	NewElement->Vorgaenger = Anchor->Vorgaenger;
	NewElement->Nachfolger = Anchor;
#	if !defined(NDEBUG)
	NewElement->Identifier = Anchor->Identifier;
#	endif
	Anchor->Vorgaenger  = NewElement;
    }
    *ppAnchor = NewElement;

    LeaveCritical();
}

/*-------------------------------------------------------------------------*\
 * Liefert das erste Listenelement zurck, nachdem es aus der Liste entfernt
 * wurde. Liefert NULL, wenn Liste leer war.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
LI *_LI_RemoveFirst( LI *(*ppAnchor)) {
#else
LI *__LI_RemoveFirst( LI *(*ppAnchor), char *name, int line) {
#endif

    LI *FirstElem;
    LI *NewAnchor;

    LIAssert (ppAnchor != NULL);

    EnterCritical();

    if (*ppAnchor == NULL) {
	LeaveCritical();
	return NULL;
    }

    FirstElem = *ppAnchor;
    LIAssert (FirstElem->LI1Kennung == LI_CONST_1);
    LIAssert (FirstElem->LI2Kennung == LI_CONST_2);

    NewAnchor = FirstElem->Nachfolger;
    if (NewAnchor) {
	LIAssert (NewAnchor->LI1Kennung == LI_CONST_1);
	LIAssert (NewAnchor->LI2Kennung == LI_CONST_2);
	LIAssert (NewAnchor->Identifier == FirstElem->Identifier);
	NewAnchor->Vorgaenger = FirstElem->Vorgaenger;
    }
    *ppAnchor = NewAnchor;

    LeaveCritical();

    return FirstElem;
}

/*-------------------------------------------------------------------------*\
 * Liefert das letzte Listenelement zurck, nachdem es aus der Liste
 * entfernt wurde. Liefert NULL, wenn Liste war.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
LI *_LI_RemoveLast( LI *(*ppAnchor)){
#else
LI *__LI_RemoveLast( LI *(*ppAnchor), char *name, int line){
#endif
    LI *LastElem;
    LI *Anchor;

    LIAssert (ppAnchor != NULL);

    EnterCritical ();

    if (*ppAnchor == NULL) {
	LeaveCritical();
	return NULL;
    }

    Anchor = *ppAnchor;
    LIAssert (Anchor->LI1Kennung == LI_CONST_1);
    LIAssert (Anchor->LI2Kennung == LI_CONST_2);

    LastElem = Anchor->Vorgaenger;
    LIAssert (LastElem != NULL);
    LIAssert (LastElem->Nachfolger == NULL);
    LIAssert (LastElem->Identifier == Anchor->Identifier);

    if (LastElem == Anchor) {
	*ppAnchor = NULL;
    }
    else {
	Anchor->Vorgaenger = LastElem->Vorgaenger;
	LIAssert (LastElem->Vorgaenger != NULL);
	LastElem->Vorgaenger->Nachfolger = NULL;
    }

    LeaveCritical ();

    return LastElem;
}

/*-------------------------------------------------------------------------*\
 * Liefert das gesuchte Listenelement zurck, nachdem es aus der Liste
 * entfernt wurde. Liefert NULL, wenn das Element nicht in der Liste war.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
LI *_LI_SelectRemove( LI *(*ppAnchor), LI *Elem){
#else
LI *__LI_SelectRemove( LI *(*ppAnchor), LI *Elem, char *name, int line){
#endif

    LI *Anchor;

    LIAssert (ppAnchor != NULL);
    LIAssert (Elem != NULL);
    LIAssert (Elem->LI1Kennung == LI_CONST_1);
    LIAssert (Elem->LI2Kennung == LI_CONST_2);

    EnterCritical();

    if (*ppAnchor == NULL) {
	LeaveCritical();
	return NULL;
    }

    Anchor = *ppAnchor;
    LIAssert (Anchor->LI1Kennung == LI_CONST_1);
    LIAssert (Anchor->LI2Kennung == LI_CONST_2);
    LIAssert (Anchor->Identifier == Elem->Identifier);
#   if !defined(NDEBUG)
    if (Anchor->Identifier != Elem->Identifier)
    {
	/*----- Element ist nicht in der Liste !!! -----*/
	return NULL;
    }
#   endif

    if (Elem == Anchor) {
	/*----- RemoveFirst -----*/
	Anchor = Anchor->Nachfolger;
	if (Anchor) {
	    LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	    LIAssert (Anchor->LI2Kennung == LI_CONST_2);
	    Anchor->Vorgaenger = Elem->Vorgaenger;
	}
	*ppAnchor = Anchor;
    }
    else if (Elem->Nachfolger == NULL) {
	/*----- RemoveLast -----*/
	LIAssert (Elem == Anchor->Vorgaenger);
	LIAssert (Elem->Vorgaenger != NULL);
	Anchor->Vorgaenger = Elem->Vorgaenger;
	Elem->Vorgaenger->Nachfolger = NULL;
    }
    else {
	/*----- Remove 'mittendrin' -----*/
	LIAssert (Elem->Vorgaenger != NULL);
	Elem->Vorgaenger->Nachfolger = Elem->Nachfolger;
	Elem->Nachfolger->Vorgaenger = Elem->Vorgaenger;
    }

    LeaveCritical();
    return Elem;
}

/*-------------------------------------------------------------------------*\
 * Sucht das n„chste in der Liste eingetragenen Listenelement O H N E es
 * aus der Liste zu entfernen.
 * Das gefundene ListenElement wird an den Caller als Returnwert geliefert.
 * Es wird NULL returned, falls es kein Listenelement mehr gegeben hat.
 * Als "Anker" kann der Caller beim ersten Mal den realen Anker mitgegeben.
 * Bei jedem weiteren Aufruf kann der Caller den Rckgabewert des vorherigen
 * Aufrufes als neuen "Anker" bergeben.
\*-------------------------------------------------------------------------*/
#if (defined(NDEBUG))
LI *_LI_SelectNext( LI *Element) {
#else
LI *__LI_SelectNext( LI *Element, char *name, int line) {
#endif

    LIAssert (Element);
    LIAssert (Element->LI1Kennung == LI_CONST_1);
    LIAssert (Element->LI2Kennung == LI_CONST_2);
#   if !defined(NDEBUG)
    if (Element->Nachfolger)
        LIAssert (Element->Identifier == Element->Nachfolger->Identifier);
#   endif

    return Element->Nachfolger;
}


/*---------------------------------------------------------------------------*\
    Bestimmt die Anzahl der in der Liste enthaltenen Elemente und liefert
    sie an den Caller zurck.
\*---------------------------------------------------------------------------*/
#if (defined(NDEBUG))
int _LI_Size( LI *Anchor) {
#else
int __LI_Size( LI *Anchor, char *name, int line) {
#endif
    int n = 0;

    EnterCritical();

#   if (!defined(NDEBUG))
    if (Anchor != NULL) {
	LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	LIAssert (Anchor->LI2Kennung == LI_CONST_2);
    }
#   endif

    while (Anchor != NULL) {
	LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	LIAssert (Anchor->LI2Kennung == LI_CONST_2);
#       if !defined(NDEBUG)
        if (Anchor->Nachfolger)
            LIAssert (Anchor->Identifier == Anchor->Nachfolger->Identifier);
#       endif
	Anchor = Anchor->Nachfolger;
	n++;
    }
    LeaveCritical();
    return n;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (!defined(NDEBUG))
LI *__LI_SelectFirst (LI *Anchor, char *name, int line) {
    if (Anchor != NULL) {
	LIAssert (Anchor->LI1Kennung == LI_CONST_1);
	LIAssert (Anchor->LI2Kennung == LI_CONST_2);
	LIAssert (Anchor->Vorgaenger);
    }
    return Anchor;
}
#endif

#if !defined(NDEBUG)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int _LI_Check (LI *A, char *name, int line) {
    LI *_A = A;
    int ret = FALSE;
    int i = 0;
    while (A != NULL) {
	if (A->LI1Kennung != LI_CONST_1) {
	    CA_PRINTF ("LIChk1(%p:%p) failed %s, %d\n", _A, A, name, line);
	    ret = TRUE;
	}
	if (A->LI2Kennung != LI_CONST_2) {
	    CA_PRINTF ("LIChk2(%p:%p) failed %s, %d\n", _A, A, name, line);
	    ret = TRUE;
	}
	if (A->Nachfolger != NULL) {
	    if (A->Nachfolger->Vorgaenger != A) {
		CA_PRINTF ("LIChk3(%p:%p) failed %s, %d\n", _A, A, name, line);
		ret = TRUE;
	    }
	    if (A->Identifier != A->Nachfolger->Identifier) {
		CA_PRINTF ("LIChk4(%p:%p) failed %s, %d\n", _A, A, name, line);
		ret = TRUE;
	    }
	}
	A = A->Nachfolger;
	if (++i > 50) return TRUE;
    }
    return ret;
}
#endif
