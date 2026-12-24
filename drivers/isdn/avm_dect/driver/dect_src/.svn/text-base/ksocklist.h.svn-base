#ifndef _KSOCKLIST_H_
#define _KSOCKLIST_H_

typedef struct _SLIST_ITEM  SLIST_ITEM, *PSLIST_ITEM;
struct _SLIST_ITEM
{
    PSLIST_ITEM                 Next;      /* next list item                       */
};

typedef struct _SLIST_HEAD  SLIST_HEAD, *PSLIST_HEAD;
struct _SLIST_HEAD
{
    PSLIST_ITEM   First;     /* first list item                      */
    PSLIST_ITEM   Last;      /* last list item                       */
    unsigned long Count;     /* number of items                      */
};

/* ---------- Function Prototypes ---------- */

typedef int ( *LISTITEM_CMPFUNC )( void *, void * );

void          ListInit( PSLIST_HEAD );
PSLIST_ITEM   ListAppend( PSLIST_HEAD, PSLIST_ITEM );
PSLIST_ITEM   ListDrop( PSLIST_HEAD );
PSLIST_ITEM   ListPush( PSLIST_HEAD, PSLIST_ITEM );
PSLIST_ITEM   ListPop( PSLIST_HEAD );
PSLIST_ITEM   ListDetach( PSLIST_HEAD, PSLIST_ITEM );
PSLIST_ITEM   ListSeek( PSLIST_HEAD, PVOID, LISTITEM_CMPFUNC );

unsigned long _ListItemPos( PSLIST_HEAD, PSLIST_ITEM );
PSLIST_ITEM   _ListSeekPos( PSLIST_HEAD, unsigned long );
PSLIST_ITEM   _ListPrev( PSLIST_HEAD, PSLIST_ITEM );

/* ---------- Macros ---------- */

/* PSLIST_ITEM ListFirst( PLIST_HEAD List ) */
/* - get first item                         */
#define ListFirst( List ) ((List)->First)

/* PSLIST_ITEM ListLast( PLIST_HEAD List ) */
/* - get last item                         */
#define ListLast( List )  ((List)->Last)

/* ULONG ListCount( PLIST_HEAD List ) */
/* - get item count                   */
#define ListCount( List ) ((List)->Count)

#endif /* _KSOCKLIST_H_ */
