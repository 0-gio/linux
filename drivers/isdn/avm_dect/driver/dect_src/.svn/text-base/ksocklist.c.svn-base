#include "driver/dect_src/ksocktypes.h"
#include "driver/dect_src/ksocklist.h"

void ListInit( PSLIST_HEAD List )
/* - initialize the list                */
{
    List->Count = 0;
    List->First = NULL;
    List->Last = NULL;
}

unsigned long _ListItemPos( PSLIST_HEAD List, PSLIST_ITEM Item )
/* - return 1-based position of item or */
/*   0 if item not found                */
{
    PSLIST_ITEM Curr  = List->First;
    ULONG       Pos   = 1;
    while( Curr && ( Curr != Item ) )
    {
        Curr = Curr->Next;
        Pos++;
    }
    return Curr ? Pos : 0;
}

PSLIST_ITEM _ListSeekPos( PSLIST_HEAD List, unsigned long Pos )
/* - return item at 1-based position or */
/*   NULL if no item at pos             */
{
    PSLIST_ITEM Curr;

    if( !Pos )
        return NULL;

    Curr = List->First;
    while( Curr && --Pos )
        Curr = Curr->Next;

    return Curr;
}

PSLIST_ITEM _ListPrev( PSLIST_HEAD List, PSLIST_ITEM Item )
/* - return previous item or NULL       */
/*   if Item was first or not found     */
{
    PSLIST_ITEM Prev  = List->First;

    if( Prev == Item )
        return NULL;

    while( Prev )
    {
        if( Prev->Next == Item )
            return Prev;
        Prev = Prev->Next;
    }

    return NULL;
}

PSLIST_ITEM ListAppend( PSLIST_HEAD List, PSLIST_ITEM New )
/* - add item to list tail              */
/* - return new item or NULL if failed  */
{
    if( New )                         /* append only non NULL    */
    {
        New->Next = NULL;                 /* init new item        */
        if( List->Last )                  /* list not empty       */
            List->Last->Next = New;        /*   append new item    */
        else                              /* list is empty        */
            List->First = New;             /*   adjust list head   */
        List->Last = New;                 /* adjust list tail     */
        List->Count++;                    /* adjust item count    */
    }
    return New;
}

PSLIST_ITEM ListPush( PSLIST_HEAD List, PSLIST_ITEM New )
/* - add item to list head              */
/* - return new item or NULL if failed  */
{
    if( New )                         /* append only non NULL    */
    {
        New->Next = List->First;        /* init new item        */
        List->First = New;                /* adjust list head     */
        List->Count++;                    /* adjust item count    */
        if( !List->Last )                 /* list was empty       */
            List->Last = New;              /*    adjust list tail  */
    }
    return New;
}

PSLIST_ITEM ListDrop( PSLIST_HEAD List )
/* - detach tail item from list         */
/* - returns detached item or           */
/*   NULL if list was empty             */
{
    PSLIST_ITEM Item;

    Item = List->Last;                   /* get tail item        */
    if( Item )                           /* list is not empty    */
    {
        List->Last = _ListPrev( List, Item );           /* adjust tail          */
        if( !List->Last )                 /* list is now empty    */
            List->First = NULL;            /*    adjust head       */

        List->Count--;                    /* adjust item count    */
    }

    return Item;
}

PSLIST_ITEM ListPop( PSLIST_HEAD List )
/* - detach head item from list         */
/* - returns detached item or           */
/*   NULL if list was empty             */
{
    PSLIST_ITEM Item;

    Item = List->First;                  /* get head item        */
    if( Item )                           /* list is not empty    */
    {
        List->First = Item->Next;         /* adjust list head     */
        if( !List->First )                /* list is now empty    */
            List->Last = NULL;             /*    adjust tail       */

        Item->Next = NULL;                /* release list link    */

        List->Count--;                    /* adjust item count    */
    }

    return Item;
}

PSLIST_ITEM ListDetach( PSLIST_HEAD List, PSLIST_ITEM Item )
/* - search for item and remove it      */
/* - return item or NULL if failed      */
{
    PSLIST_ITEM Next;
    PSLIST_ITEM Prev;
    ULONG       Pos;

    Pos = _ListItemPos( List, Item );
    if( Pos == 0 )
        return NULL;

    Next = Item->Next;
    Prev = _ListSeekPos( List, Pos - 1 );

    if( !Next )                              /* last item to remove       */
        List->Last = Prev;                    /* -> adjust last            */
    if( !Prev )                              /* first item to remove      */
        List->First = Next;                   /* -> adjust first           */
    else                                     /* middle item to remove     */
        Prev->Next = Next;                   /* -> adjust item link       */

    List->Count--;

    return Item;
}

PSLIST_ITEM ListSeek( PSLIST_HEAD List, PVOID Seek, LISTITEM_CMPFUNC Func )
/* - search list for data using         */
/*   external compare func              */
/* - returns item matches seek          */
/*   or NULL if no matching item        */
{
    PSLIST_ITEM Item;

    Item = List->First;
    while( Item )
    {
        if( !Func( Item, Seek ) )
            return Item;
        Item = Item->Next;
    }
    return NULL;
}
