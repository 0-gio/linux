/*--------------------------------------------------------------------------*\
    Modul : l2cap_liste.h  created at  Wed 14-Feb-2001 19:54:08 by KLinde
    $Id: d3n_liste.h 1.2 2005/07/04 09:45:02Z strevisany Exp $
    $Log: d3n_liste.h $
    Revision 1.2  2005/07/04 09:45:02Z  strevisany
    Revision 1.1  2005/02/08 14:42:58Z  MPlein
    Initial revision
    Revision 1.2  2001/08/31 13:26:36Z  klinde
    geändertes Verhalten des  List Moduls
    Revision 1.1  2001/08/03 14:43:17Z  ugillieron
    Initial revision
    Revision 1.1  2001/08/03 14:22:35Z  ugillieron
    Initial revision
    Revision 1.1  2001/02/14 18:55:33Z  klinde
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _d3n_liste_h_
#define _d3n_liste_h_

/*--------------------------------------------------------------------------*/
#define LISTE_MALLOC(a)    MEM_SubAlloc(NULL, a)
#define LISTE_FREE(a)      MEM_SubFree(NULL, a)
#define EnterCritical()
#define LeaveCritical()

/*--------------------------------------------------------------------------*/
/* mögliche Positionen */
enum LI_Position {
    LI_START,
    LI_END,
    LI_BEFORE,
    LI_AFTER,
    LI_FIRST,
    LI_LAST,
    LI_ACTUAL
};

#define LISTE_MAGIC_VALUE   0xabbabaabul

typedef struct _node {	    /*----- Knoten für doppelt verkettete Liste -----*/
    struct _node *next;
    struct _node *prev;
    void *data;
} node;

struct _listbase {
    unsigned long MagicValue;
    node first;
    node last;
    node *actual;  /*----- Zeiger auf aktuelles Element der Liste -----*/
};

typedef struct _listbase *ListHandle;

/*--------------------------------------------------------------------------*\
    LI_InitList: Initialisiert vorhandene Liste
\*--------------------------------------------------------------------------*/
void LI_InitList(ListHandle list);

/*--------------------------------------------------------------------------*\
    LI_CreateList: Erzeugt neue Liste (listbase wird gemalloct)
    Rückgabe: Handle für Liste (Zeiger auf Listenstruktur)
\*--------------------------------------------------------------------------*/
ListHandle LI_CreateList(void);

/*--------------------------------------------------------------------------*\
    LI_DeleteList: Löscht eine Liste (free listbase)
    Handle: Listenhandle
    FreeData: boolean, ist FreeData gesetzt, werden alle Datenpointer != 0
              freigegeben
\*--------------------------------------------------------------------------*/
unsigned LI_DeleteList(ListHandle Handle, unsigned FreeData);

/*--------------------------------------------------------------------------*\
    LI_ClearList: löscht den Inhalt einer Liste
    Handle: Listenhandle
    FreeData: boolean, ist FreeData gesetzt, werden alle Datenpointer != 0
              freigegeben
\*--------------------------------------------------------------------------*/
unsigned LI_ClearList(ListHandle Handle, unsigned FreeData);

/*--------------------------------------------------------------------------*\
    LI_Add: Erzeugt neues Element
    Handle: Listenhandle
    position: LI_START LI_END LI_BEFORE LI_AFTER
    data: Zeiger auf Daten
    Rückgabe: Datenpointer, 0 wenn Fehler
\*--------------------------------------------------------------------------*/
unsigned LI_Add(ListHandle Handle, enum LI_Position position, void *data);

/*--------------------------------------------------------------------------*\
    LI_Remove: löscht Element
    Handle: Listenhandle
    position: LI_FIRST LI_LAST LI_ACTUAL
\*--------------------------------------------------------------------------*/
unsigned LI_Remove(ListHandle Handle, enum LI_Position position);

/*--------------------------------------------------------------------------*\
    LI_Set: Setzt aktuellen Zeiger auf Anfang oder Ende
    Handle: Listenhandle
    position: LI_FIRST LI_LAST
    Rückgabe: Datenpointer des Elementes
\*--------------------------------------------------------------------------*/
void *LI_Set(ListHandle Handle, enum LI_Position position);

/*--------------------------------------------------------------------------*\
    LI_Actual: liefert aktuellen Zeiger
    Handle: Listenhandle
    Rückgabe: Datenpointer des Elementes
\*--------------------------------------------------------------------------*/
void *LI_Actual(ListHandle Handle);

/*--------------------------------------------------------------------------*\
    LI_Next:  liefert nächsten Zeiger
    Handle:   Listenhandle
    Rückgabe: Datenpointer des nächsten Elementes, 0 wenn kein nächstes Element
              existiert
\*--------------------------------------------------------------------------*/
void *LI_Next(ListHandle Handle);

/*--------------------------------------------------------------------------*\
    LI_Prev:  liefert vorherigen Zeiger
    Handle:   Listenhandle
    Rückgabe: Datenpointer des vorigen Elements, 0 wenn kein voriges Element 
              existiert
\*--------------------------------------------------------------------------*/
void *LI_Prev(ListHandle Handle);

/*--------------------------------------------------------------------------*\
    LI_Size: liefert Anzahl der Elemente
    Handle: Listenhandle
    Rückgabe: Anzahl der Listenelemente
\*--------------------------------------------------------------------------*/
unsigned LI_Size(ListHandle Handle);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_IsEmpty(ListHandle Handle);

#endif /*ifndef _d3n_liste_h_ */
