/*---------------------------------------------------------------------------*\

 * $Id: _nqueue.h 1.2 1999/06/09 14:35:31Z MPommerenke Exp $

 * $Log: _nqueue.h $
 * Revision 1.2  1999/06/09 14:35:31Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.1  1996/03/08 16:21:17  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _NQUEUE_H_
#define _NQUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
    Listenstruktur und Prototypen
\*---------------------------------------------------------------------------*/
typedef LI  QU;

/*---------------------------------------------------------------------------*\
    Initialisieren einer Queue, wobei Q_Head ein void-pointer sein kann
\*---------------------------------------------------------------------------*/
#define QU_Init(QU_Head)  QU_Head = NULL;

/*---------------------------------------------------------------------------*\
    Aufgabe:	Element in Queue einschieben
    Parameter:	Zeiger auf den Anfang der Queue bzw. NULL-Zeiger,
		sowie einen Zeiger auf das neu eizufÅgende Objekt, wobei
		am Anfang dieses Objektes eine "QU"-Struktur enthalten
		sein mu·.
    Return:	keine
\*---------------------------------------------------------------------------*/
#define QU_Enqueue(QU_Head, obj)  (void) _LI_Append((LI**)(&(QU_Head)), (LI*)(obj))

/*---------------------------------------------------------------------------*\
    Aufgabe:	Element aus Queue auslesen
    Parameter:	Zeiger auf den Anfang der Queue
    Return:	void-Zeiger auf angefordertes Element bzw.
		NULL, falls Queue leer
\*---------------------------------------------------------------------------*/
#define QU_Dequeue(QU_Head)	      (void*) _LI_RemoveFirst((LI**)(&(QU_Head)))

/*---------------------------------------------------------------------------*\
    Aufgabe:	gelesenes Element wieder in die Queue zurÅckschieben
    Parameter:	Zeiger auf den Anfang der Queue bzw. NULL-Zeiger,
		falls Queue leer und Zeiger auf einzulesendes Element das
		am Anfang eine "QU"-Struktur enthlaten mu·.
    Return:	keine
\*---------------------------------------------------------------------------*/
#define QU_UnDequeue(QU_Head, obj)  (void) _LI_AddTop((LI**)(&(QU_Head)), (LI*)(obj))

/*---------------------------------------------------------------------------*\
    Aufgabe:	Feststellen ob Queue leer ist
    Parameter:	Zeiger auf die Queue
    Return:	keine
\*---------------------------------------------------------------------------*/
#define QU_IsEmpty(QU_Head) (QU_Head == NULL)

/*---------------------------------------------------------------------------*\
    Aufgabe:	Feststellen wieviele Elemente in der Queue vorhanden sind
    Parameter:	Zeiger auf die Queue
    Return:	Anzahl der Elemente
\*---------------------------------------------------------------------------*/
#define QU_Size(QU_Head)    (int  )_LI_Size((LI *) (QU_Head))


#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef _NQUEUE_H_ ---*/
