
#define EXPORT_MODULE
#include "listqueue.h"
#undef EXPORT_MODULE

//#include <stdlib.h>
//#include <assert.h>

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_InitList (lq_List *pList) {
    assert (pList != 0);
    pList->pFirst = pList->pLast = 0;
    pList->count  = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_InitItem (lq_Item *pItem) {
    assert (pItem != 0);
    pItem->pNext = 0;
    pItem->pPrev = 0;
    pItem->pList = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddFirst (lq_List *pList, lq_Item *pItem) {
    assert (pList != 0);
    assert (pItem != 0);
    assert (pItem->pNext == 0);
    assert (pItem->pPrev == 0);
    assert (pItem->pList == 0);
    pItem->pList = pList;
    if (pList->pFirst) {
        assert (pList->pFirst->pPrev == 0);
        pItem->pNext         = pList->pFirst;
        pList->pFirst->pPrev = pItem;
    } else {
        assert (pList->pLast == 0);
        pList->pLast = pItem;
    }
    pList->pFirst = pItem;
    pList->count++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddLast (lq_List *pList, lq_Item *pItem) {
    assert (pList != 0);
    assert (pItem != 0);
    assert (pItem->pNext == 0);
    assert (pItem->pPrev == 0);
    assert (pItem->pList == 0);
    pItem->pList = pList;
    if (pList->pLast) {
        assert (pList->pLast->pNext == 0);
        pItem->pPrev        = pList->pLast;
        pList->pLast->pNext = pItem;
    } else {
        assert (pList->pFirst == 0);
        pList->pFirst = pItem;
    }
    pList->pLast = pItem;
    pList->count++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddAfter (lq_Item *pListItem, lq_Item *pAddItem) {
    assert (pListItem != 0);
    assert (pAddItem != 0);
    assert (pAddItem->pNext == 0);
    assert (pAddItem->pPrev == 0);
    assert (pAddItem->pList == 0);
    pAddItem->pList  = pListItem->pList;
    pAddItem->pPrev  = pListItem;
    pAddItem->pNext  = pListItem->pNext;
    pListItem->pNext = pAddItem;
    if (pAddItem->pNext) {
        pAddItem->pNext->pPrev = pAddItem;
    }
    if (pListItem->pList->pLast == pListItem) {
        pListItem->pList->pLast = pAddItem;
    }
    pListItem->pList->count++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddBefore (lq_Item *pListItem, lq_Item *pAddItem) {
    assert (pListItem != 0);
    assert (pAddItem != 0);
    pAddItem->pList  = pListItem->pList;
    pAddItem->pNext  = pListItem;
    pAddItem->pPrev  = pListItem->pPrev;
    pListItem->pPrev = pAddItem;
    if (pAddItem->pPrev) {
        pAddItem->pPrev->pNext = pAddItem;
    }
    if (pListItem->pList->pFirst == pListItem) {
        pListItem->pList->pFirst = pAddItem;
    }
    pListItem->pList->count++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddListFirst (lq_List *pList, lq_List *pAddList) {
    assert (pList != 0);
    assert (pAddList != 0);
    if (pList->pFirst) {
        lq_AddListBefore (pList->pFirst, pAddList);
    } else {
        lq_Item *pLauf = pAddList->pFirst;
        assert (pList->pLast == 0);
        if (pLauf) {
            assert (pAddList->pLast != 0);
            for (; pLauf != 0; pLauf = lq_Next (pLauf)) {
                pLauf->pList = pList;
            }
            pList->pFirst    = pAddList->pFirst;
            pList->pLast     = pAddList->pLast;
            pList->count     = pAddList->count;
            pAddList->pFirst = 0;
            pAddList->pLast  = 0;
            pAddList->count  = 0;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddListLast (lq_List *pList, lq_List *pAddList) {
    assert (pList != 0);
    assert (pAddList != 0);
    if (pList->pLast) {
        lq_AddListAfter (pList->pLast, pAddList);
    } else {
        assert (pList->pFirst == 0);
        lq_AddListFirst (pList, pAddList);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddListAfter (lq_Item *pListItem, lq_List *pAddList) {
    lq_Item *pLauf = pAddList->pFirst;
    assert (pListItem != 0);
    if (pLauf) {
        assert (pAddList->pLast != 0);
        for (; pLauf != 0; pLauf = lq_Next (pLauf)) {
            pLauf->pList = pListItem->pList;
        }
        pAddList->pFirst->pPrev = pListItem;
        pAddList->pLast->pNext  = pListItem->pNext;
        pListItem->pNext        = pAddList->pFirst;
        if (pAddList->pLast->pNext) {
            pAddList->pLast->pNext->pPrev = pAddList->pLast;
        }
        if (pListItem->pList->pLast == pListItem) {
            pListItem->pList->pLast = pAddList->pLast;
        }
        pListItem->pList->count += pAddList->count;
        pAddList->pFirst         = 0;
        pAddList->pLast          = 0;
        pAddList->count          = 0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_AddListBefore (lq_Item *pListItem, lq_List *pAddList) {
    lq_Item *pLauf;
    assert (pListItem != 0);
    assert (pAddList != 0);
    pLauf = pAddList->pFirst;
    if (pLauf) {
        assert (pAddList->pLast != 0);
        for (; pLauf != 0; pLauf = lq_Next (pLauf)) {
            pLauf->pList = pListItem->pList;
        }
        pAddList->pLast->pNext  = pListItem;
        pAddList->pFirst->pPrev = pListItem->pPrev;
        pListItem->pPrev        = pAddList->pLast;
        if (pAddList->pFirst->pPrev) {
            pAddList->pFirst->pPrev->pNext = pAddList->pFirst;
        }
        if (pListItem->pList->pFirst == pListItem) {
            pListItem->pList->pFirst = pAddList->pFirst;
        }
        pListItem->pList->count += pAddList->count;
        pAddList->pFirst         = 0;
        pAddList->pLast          = 0;
        pAddList->count          = 0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_Remove (lq_Item *pItem) {
    assert (pItem != 0);
    if (pItem->pList != 0) {
        if (pItem->pPrev == 0) {
            assert (pItem->pList->pFirst == pItem);
            pItem->pList->pFirst = pItem->pNext;
            if (pItem->pNext == 0) {
                assert (pItem->pList->pLast == pItem);
                pItem->pList->pLast = 0;
            } else {
                pItem->pNext->pPrev = 0;
            }
        } else if (pItem->pNext == 0) {
            assert (pItem->pList->pLast == pItem);
            pItem->pList->pLast = pItem->pPrev;
            pItem->pPrev->pNext = 0;
        } else {
            pItem->pPrev->pNext = pItem->pNext;
            pItem->pNext->pPrev = pItem->pPrev;
        }
        assert (pItem->pList->count > 0);
        pItem->pList->count--;
    }
    pItem->pNext = 0;
    pItem->pPrev = 0;
    pItem->pList = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

lq_Item *lq_RemoveFirst (lq_List *pList) {
    lq_Item *pItem = lq_First (pList);
    if (pItem) {
        lq_Remove (pItem);
    }
    return pItem;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

lq_Item *lq_RemoveLast (lq_List *pList) {
    lq_Item *pItem = lq_Last (pList);
    if (pItem) {
        lq_Remove (pItem);
    }
    return pItem;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void lq_RemoveList (lq_List *pList) {
    lq_Item *pLauf = lq_First (pList);
    lq_Item *pDel;
    while (pLauf) {
        pDel  = pLauf;
        pLauf = lq_Next (pLauf);
        free (pDel);
    }
    pList->pFirst = pList->pLast = 0;
    pList->count  = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
