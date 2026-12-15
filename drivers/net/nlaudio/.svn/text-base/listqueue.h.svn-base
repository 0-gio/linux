
#ifndef _LISTQUEUE_H_
#define _LISTQUEUE_H_

#include <linux/types.h>
#include <linux/string.h>
#include <linux/slab.h>
#include <linux/jiffies.h>
#include <net/sock.h>

typedef void **handle_t;

#ifndef IMPORT
#define IMPORT              extern
#endif
#define HU_CAST(v)          (hunion_t)(v)

#define assert(x)
#define malloc(x)           kmalloc ((x), GFP_KERNEL)
#define calloc(x,y)         kzalloc ((x) * (y), GFP_KERNEL)
#define free(x)             kfree (x)
#define strdup(x)           kstrdup (x, GFP_KERNEL)

//#include <string.h>
//#include <stdint.h>
//#include <cbcontext.h>
//#include <csock.h>
//#include <time.h>
//#include <endian.h>

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef struct lq_Item {
    struct lq_Item *pNext;
    struct lq_Item *pPrev;
    struct lq_List *pList;
} lq_Item;

typedef struct lq_List {
    lq_Item *pFirst;
    lq_Item *pLast;
    unsigned count;
} lq_List;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define LQ_LIST_DECL(name)                      lq_List name = { 0, 0, 0 }
#define LQ_LIST_EACH(list, cur, entry)          for (cur = lq_First (list); cur != 0; cur = lq_Next (&(cur->entry)))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

IMPORT void     lq_InitList        (lq_List *pList);
IMPORT void     lq_InitItem        (lq_Item *pItem);

IMPORT void     lq_AddFirst        (lq_List *pList, lq_Item *pItem);
IMPORT void     lq_AddLast         (lq_List *pList, lq_Item *pItem);

IMPORT void     lq_AddAfter        (lq_Item *pListItem, lq_Item *pAddItem);
IMPORT void     lq_AddBefore       (lq_Item *pListItem, lq_Item *pAddItem);

IMPORT void     lq_AddListFirst    (lq_List *pList, lq_List *pAddList);
IMPORT void     lq_AddListLast     (lq_List *pList, lq_List *pAddList);

IMPORT void     lq_AddListAfter    (lq_Item *pListItem, lq_List *pAddList);
IMPORT void     lq_AddListBefore   (lq_Item *pListItem, lq_List *pAddList);

IMPORT void     lq_Remove          (lq_Item *pItem);
IMPORT lq_Item *lq_RemoveFirst     (lq_List *pList);
IMPORT lq_Item *lq_RemoveLast      (lq_List *pList);
IMPORT void     lq_RemoveList      (lq_List *pList);

static int      lq_Empty           (lq_List *pList);   // (return != 0) => Empty
static unsigned lq_Count           (lq_List *pList);

static void    *lq_First           (lq_List *pList);
static void    *lq_Last            (lq_List *pList);
static void    *lq_Next            (lq_Item *pItem);
static void    *lq_Prev            (lq_Item *pItem);
static void    *lq_GetList         (lq_Item *pItem);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

__inline__ int lq_Empty (lq_List *pList) {
    return (pList->pFirst == 0);
}

__inline__ unsigned lq_Count (lq_List *pList) {
    return pList->count;
}

__inline__ void *lq_First (lq_List *pList) {
    return pList->pFirst;
}

__inline__ void *lq_Last (lq_List *pList) {
    return pList->pLast;
}

__inline__ void *lq_Next (lq_Item *pItem) {
    return pItem->pNext;
}

__inline__ void *lq_Prev (lq_Item *pItem) {
    return pItem->pPrev;
}

__inline__ void *lq_GetList (lq_Item *pItem) {
    return pItem->pList;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif
