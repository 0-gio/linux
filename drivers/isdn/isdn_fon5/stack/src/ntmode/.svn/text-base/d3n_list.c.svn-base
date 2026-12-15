/*--------------------------------------------------------------------------*\
    Modul : l2cap_liste.c  created at  Wed 14-Feb-2001 19:52:27 by KLinde
    $Id: d3n_list.c 1.4 2006/02/16 18:00:40Z strevisany Exp $
    $Log: d3n_list.c $
    Revision 1.4  2006/02/16 18:00:40Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.3  2005/07/04 09:45:02Z  strevisany
    Revision 1.2  2005/02/10 13:04:01Z  MPlein
    -MP. Warnings
    Revision 1.1  2005/02/08 14:42:57Z  MPlein
    Initial revision
    Revision 1.6  2002/08/23 10:45:23Z  mpommerenke
    - MaPom: TRACE_MALLOC erweiterung
    Revision 1.5  2001/09/25 08:51:39Z  klinde
    Überzähliges LeaveCritical() entfernt
    Revision 1.4  2001/09/24 13:14:30Z  klinde
    Revision 1.3  2001/09/06 11:38:27Z  klinde
    Liste geschützt mit Enter und LeaveCritical
    Revision 1.2  2001/08/31 13:26:36Z  klinde
    geändertes Verhalten des  List Moduls
    Revision 1.1  2001/08/03 14:43:17Z  ugillieron
    Initial revision
    Revision 1.1  2001/08/03 14:22:35Z  ugillieron
    Initial revision
    Revision 1.3  2001/03/12 12:52:24Z  klinde
    l2cap_debug -> l2cap_local_debug
    Revision 1.2  2001/02/22 12:25:42Z  klinde
    Revision 1.1  2001/02/14 18:55:33Z  klinde
    Initial revision
\*--------------------------------------------------------------------------*/

#include "basetype.h"
#include "d3n_debug.h"
#include "d3n_liste.h"

#include "lower.h"
#include "mem_sub.h"

#if !defined(NDEBUG)
#include "d3n_liste_debug.h"
#endif

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_LISTE, a, b)

/*---------------------------------------------------------------------------*/
static unsigned LI_CheckHandle(ListHandle list);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void LI_InitList(ListHandle list)
{
    TRC(DL_TRC, ("LI_InitList\n") );
    list->first.data = 0;
    list->last.data = 0;

    list->first.prev = &list->first;/*----- first zeigt auf sich selbst -----*/
    list->last.next = &list->last;	/*----- last  zeigt auf sich selbst -----*/
    list->first.next = &list->last;	/*----- first->next zeigt auf last -----*/
    list->last.prev = &list->first;	/*----- last->prev  zeigt auf first -----*/
    list->actual = &list->first;
    list->MagicValue = LISTE_MAGIC_VALUE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
ListHandle LI_CreateList(void)
{
    ListHandle list;

    TRC(DL_TRC, ("LI_CreateList\n") );
    list = (ListHandle)LISTE_MALLOC(sizeof(struct _listbase));       /*----- Neue Listenstruktur erzeugen -----*/
    if (list == 0) {
        TRC(DL_ERR, ("LI_CreateList: malloc error\n") );
        return 0;
    }
    LI_InitList(list);
    return (ListHandle)list;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_DeleteList(ListHandle list, unsigned FreeData)
{
    node *pnode;
    node *pnextnode;

    TRC(DL_TRC, ("LI_DeleteList: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 1;
    }
    /* mit null überschreiben, sonst könnte der Handle noch als gültig angesehen werden */
    list->MagicValue = 0;
    /* jetzt kommt niemand anderer mehr über die Handleüberprüfung hinweg */
    LeaveCritical();
    pnode = list->first.next;
    while (pnode != &list->last) {
	    pnextnode = pnode->next; /* Zeiger auf nächstes Element merken */
        if (FreeData && (pnode->data != 0)) {
            LISTE_FREE(pnode->data);
        }
	    LISTE_FREE(pnode); /* aktuelles Element löschen */
	    pnode = pnextnode;
    }
    LISTE_FREE(list);
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_ClearList(ListHandle list, unsigned FreeData)
{
    node *pnode;
    node *pnextnode;

    TRC(DL_TRC, ("LI_ClearList: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 1;
    }
    pnode = list->first.next;
    if (pnode == &list->last) {
        LeaveCritical();
        return 0; /* Liste ist leer */
    }
    do {
	    pnextnode = pnode->next;
        if (FreeData && (pnode->data != 0)) {
            LISTE_FREE(pnode->data);
        }
	    LISTE_FREE(pnode);
    	pnode = pnextnode;
    } while (pnextnode != &list->last);

    list->first.next = &list->last;
    list->last.prev = &list->first;
    LeaveCritical();
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_Add(ListHandle list, enum LI_Position position, void *data)
{
    node *pnewnode;
    node *pnode;

    TRC(DL_TRC, ("LI_Add: Handle(0x%08lx) position(%s) data(0x%08lx)\n",
                    list, Name_LI_Position(position), data) );
    if (data == 0) {
        TRC(DL_ERR, ("LI_Add: data == 0\n") );
        return 1;
    }
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 1;
    }
    /* pnode zeigt im folgenden immer auf den Knoten NACH dem eingefügt wird */
    switch (position) {
    case LI_START:
        pnode = &list->first;
	break;
    case LI_END:
        pnode = list->last.prev;
	break;
    case LI_BEFORE:
        /* falls actual auf first zeigt klappt es auch, denn first->prev == first */
        pnode = list->actual->prev;
	break;
    case LI_AFTER:
        pnode = list->actual;
	break;
    default:
        /* Fehler */
        TRC(DL_ERR, ("LI_Add: position ungültig\n") );
        LeaveCritical();
        return 1;
    }
    pnewnode = (node *)LISTE_MALLOC(sizeof(node));
    if (pnewnode == 0) {
        TRC(DL_ERR, ("LI_Add: malloc error\n") );
        LeaveCritical();
        return 1;
    }
    //TRC(DL_TRC, ("LI_Add: newnode(0x%08lx) nodesize(%u) totalsize(%u)\n",
    //                    pnewnode, sizeof(node), sizeof(node) + length) );
    pnewnode->next = pnode->next;
    pnewnode->prev = pnode;
    pnode->next->prev = pnewnode;
    pnode->next = pnewnode;
    pnewnode->data = data;

    if (list->actual == &list->first) {
        //TRC(DL_TRC, ("LI_Add: actual ptr umgesetzt\n") );
        list->actual = pnewnode;
    }
    LeaveCritical();
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_Remove(ListHandle list, enum LI_Position position)
{
    node *pnode;

    TRC(DL_TRC, ("LI_Remove: Handle(0x%08lx) position(%s)\n", list,
                                                Name_LI_Position(position)) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 1;
    }
    if (list->first.next == &list->last) {
        LeaveCritical();
        return 1; /* Liste ist leer */
    }
    switch (position) {
    case LI_FIRST:
	pnode = list->first.next;
	break;
    case LI_LAST:
	pnode = list->last.prev;
	break;
    case LI_ACTUAL:
	pnode = list->actual;
	break;
    default:
        /* Fehler */
        TRC(DL_ERR, ("LI_Remove: position ungültig\n") );
        LeaveCritical();
        return 1;
    }
    /* wenn Aktuelles Element entfernt wird muß der actual pointer umgesetzt werden */
    if (list->actual == pnode) {
        if (pnode->next == &list->last) {
            list->actual = pnode->prev;
        } else {
            list->actual = pnode->next;
        }
    }
    pnode->prev->next = pnode->next;
    pnode->next->prev = pnode->prev;
    LISTE_FREE(pnode);
    LeaveCritical();
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void *LI_Set(ListHandle list, enum LI_Position position)
{
    TRC(DL_TRC, ("LI_Set: Handle(0x%08lx) position(%s)\n", list,
                                            Name_LI_Position(position)) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 0;
    }
    if (list->first.next == &list->last) {
        LeaveCritical();
        return 0;
    }
    switch (position) {
    case LI_FIRST:
    case LI_START:
        list->actual = list->first.next;
        break;
    case LI_LAST:
    case LI_END:
        list->actual = list->last.prev;
        break;
    default:
        TRC(DL_ERR, ("LI_Set: position ungültig\n") );
        LeaveCritical();
        return 0;
    }
    LeaveCritical();
    return list->actual->data;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void *LI_Actual(ListHandle list)
{
    TRC(DL_TRC, ("LI_Actual: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 0;
    }
    if (list->first.next == &list->last) {
        /* Liste ist leer */
        LeaveCritical();
        return 0;
    }
    LeaveCritical();
    return list->actual->data;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void *LI_Next(ListHandle list)
{
    TRC(DL_TRC, ("LI_Next: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 0;
    }
    /* das letzte Element zeigt auf sich selbst */
    if (list->actual->next == &list->last) {
        LeaveCritical();
        return 0;
    }
    list->actual = list->actual->next;
    LeaveCritical();
    return list->actual->data;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void *LI_Prev(ListHandle list)
{
    TRC(DL_TRC, ("LI_Prev: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 0;
    }
    /* das erste Element zeigt auf sich selbst */
    if (list->actual->prev == list->actual->prev->prev) {
        LeaveCritical();
        return 0;
    }
    list->actual = list->actual->prev;
    LeaveCritical();
    return list->actual->data;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_Size(ListHandle list)
{
    unsigned count;
    node *pnode;

    TRC(DL_TRC, ("LI_Size: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 0;
    }
    count = 0;
    pnode = list->first.next;
    while (pnode != &list->last) {
	count++;
        pnode = pnode->next;
    }
    LeaveCritical();
    return count;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned LI_IsEmpty(ListHandle list)
{
    TRC(DL_TRC, ("LI_IsEmpty: Handle(0x%08lx)\n", list) );
    EnterCritical();
    if (LI_CheckHandle(list) != 0) {
        LeaveCritical();
        return 1; /* im Fehlerfalle als leer angeben */
    }
    if (list->first.next == &list->last) {
        LeaveCritical();
        return 1;
    }
    LeaveCritical();
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned LI_CheckHandle(ListHandle list)
{
    if (list == 0) {
        TRC(DL_ERR, ("LI_CheckHandle: Handle ungültig\n") );
        return 1;
    }
    if (list->MagicValue != LISTE_MAGIC_VALUE) {
        TRC(DL_ERR, ("LI_CheckHandle: Magic Value stimmt nicht\n") );
        return 1;
    }
    return 0;
}

#endif /* #if !defined(KILL_NT_MODE) */
