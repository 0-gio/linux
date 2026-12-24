/*---------------------------------------------------------------------------*\

 * $Id: mem_sub.c 1.25 2006/02/16 18:00:31Z strevisany Exp $

 * $Log: mem_sub.c $
 * Revision 1.25  2006/02/16 18:00:31Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.24  2005/10/28 09:16:38Z  strevisany
 * - limits.h nicht mehr f¸r linux, f¸r alle anderen auch nicht?
 * Revision 1.23  2005/02/23 10:11:02Z  strevisany
 * Revision 1.22  2005/02/08 15:13:57Z  MPlein
 * -MP: Debugf‰hige Alloc/Free
 * Revision 1.21  2004/08/06 10:57:41Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.20  2004/02/10 12:28:39Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.19  2002/01/17 12:16:01Z  mplein
 * -MP: Mˆglichkeit die alloziierten Blˆcke auszugeben (Debugfall)
 * Revision 1.18  2001/10/24 12:06:47Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.17  2000/07/10 14:22:54Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.16  1999/06/11 09:21:13Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.15  1999/03/02 13:02:12  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.14  1998/11/11 16:14:20  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.13  1998/08/17 11:48:20  HJOrtmann
 * - HJO/KL: Testausgabe erweitert
 * Revision 1.12  1997/04/23 15:21:39  HJORTMANN
 * - HJO/JOSH/MP: Fehler bei SubMemAlloc entfernt
 *                Verwaltung der Statistik nur im !NDEBUG Fall
 * Revision 1.11  1996/12/10 12:07:44  DFRIEDEL
 * - Diego: Datentyp "bool" ersetzt durch "BOOL"
 * Revision 1.10  1996/11/01 12:32:30  HJORTMANN
 * - HJO/MP: Free(NULL) kein Fehler, deswegen auch keine Statistics
 * Revision 1.9  1996/10/10 18:22:09  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.8  1996/10/07 12:16:34  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.7  1996/09/17 17:25:01  HJORTMANN
 * - HJO/MP: wesentliche Verbesserung: Bei mehrfachem Alloziieren derselben
 *           Groessen Wiederbenutzung desselben Blockes
 * Revision 1.6  1996/09/09 15:09:31  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.5  1996/09/09 10:48:46  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.4  1996/06/20 14:05:15  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.3  1996/06/17 17:39:15  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/03/22 12:49:26  HJORTMANN
 * - MP: fÅr DEBUG-Version falsche öberprÅfung korrigiert
 * Revision 1.1  1996/03/08 16:22:00  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <limits.h> ---*/
#include "basetype.h"
#include "critical.h"
#include "debug.h"

#include "mem_sub.h"


#if !defined(NDEBUG)
#define MEM_DEBUG
#ifndef UINT_MAX
#define UINT_MAX ((unsigned int)-1)
#endif
#endif



#define CIsUsed     0xaffa   /*----- Speicherblock ist belegt -----*/
#define CIsFree     0xa7fe   /*----- Speicherblock ist frei -----*/

typedef struct _BlockHeader {
    unsigned             Info;
    unsigned             Laenge;
#   if CMEM_ShowAllocedBlocks
    char                 *FileName;
    int                  FileLine;
#   endif
    struct _BlockHeader  *Prev;
    struct _BlockHeader  *Next;
} BlockHeader;

typedef struct _MemBlock {
    BlockHeader  Dummy;
    BYTE         Data[1];
} MemBlock;

typedef struct _MasterHeader {
    unsigned     Size;
#   if defined(MEM_DEBUG)
    unsigned     FreeError;
    unsigned     AllocError;
    unsigned     UsedMax;
    unsigned     UsedNow;
#   endif
    BOOL         CriticalFlag;
    BlockHeader  *FirstFreeBlock;
    BlockHeader  Block1;
} MasterHeader;


static void *InternalBaseMem=NULL;

/*---------------------------------------------------------------------------*\
 * initialisation of memory to be used as a pool for allocation
 *
 * input:   - memoryblock to be used as base memory
 *          - size of base memory (must be greater than sizeof(MasterHeader))
 *            MEM_ will use a part of this memory for it's own management
 *          - Flag if Enter/LeaveCritical shall be used
 * output:  handle to be used in following operations
\*---------------------------------------------------------------------------*/
extern void *MEM_SubInit(void *BaseMemory, unsigned Size, BOOL CriticalFlag) {
    MasterHeader  *Master;  /*----- Zeiger auf Basememory -----*/
    BlockHeader   *Block;   /*----- Zeiger auf Speicherblock im Basememory -----*/

    if (BaseMemory==NULL)
        return NULL;
    Master=(MasterHeader *)BaseMemory;
    Block=&(Master->Block1);

    Master->Size=Size;     /*----- Grî·e des Basememory -----*/
    Master->FirstFreeBlock=&(Master->Block1); /*----- Bei Init immer direkt hinter MasterHeader -----*/
    Master->CriticalFlag=CriticalFlag;
#   if defined(MEM_DEBUG)
    Master->FreeError=0;
    Master->AllocError=0;
    Master->UsedMax=0;
    Master->UsedNow=0;
#   endif
    Block->Prev=NULL;      /*----- kein VorgÑnger -----*/
    Block->Next=NULL;      /*----- kein Nachfolger -----*/
    Block->Laenge=Size-sizeof(MasterHeader);   /*----- freie BlocklÑnge=Basemem-MasterHeader(incl.BlockHeader) -----*/
    Block->Info=CIsFree;   /*----- Block als frei kennzeichnen -----*/
    return BaseMemory;      /*----- Zeiger auf Basemem als Handle zurÅck -----*/
}


/*---------------------------------------------------------------------------*\
 * initialisation of global basememory to be used as a pool for allocation
 *
 * input:   - memoryblock to be used as global base memory
 *          - size of base memory (must be greater than sizeof(MasterHeader))
 *            MEM_ will use a part of this memory for it's own management
 *          - Flag if Enter/LeaveCritical shall be used
 * output:  handle to be used in following operations
\*---------------------------------------------------------------------------*/
extern void *MEM_SubGlobalInit(void *BaseMemory, unsigned Size, BOOL CriticalFlag) {
    if (BaseMemory==NULL)
        return NULL;
    InternalBaseMem=BaseMemory;
    return MEM_SubInit(BaseMemory,Size,CriticalFlag);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
BYTE *MEM_SubResetAllRessourcen(void)
{
    BYTE                     *CurrentInternalBaseMem;

    CurrentInternalBaseMem = InternalBaseMem;
    InternalBaseMem = NULL;
    return CurrentInternalBaseMem;
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__)) */
/*---------------------------------------------------------------------------*\
 * allocating memory from a given pool
 *
 * input:   - handle received from MEM_SubInit
 *            if handle == NULL, an internal BaseMemory will be used
 *          - size to be allocated
 * output:  pointer to allocated area
\*---------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks
extern void *_MEM_SubAlloc(void *SubMem, unsigned Size, char *FileName, int FileLine) {
#else
extern void *MEM_SubAlloc(void *SubMem, unsigned Size) {
#endif
    MasterHeader *Master;
    BlockHeader  *Block;
    BlockHeader  *NewBlock;

    if (SubMem == NULL)                    /* Handle == NULL ? */
    {
        if (InternalBaseMem == NULL)
        {
            return NULL;  /* InternalBaseMem noch nicht initialisiert */
        }
        SubMem = InternalBaseMem;  /* Handle = InternalBaseMem */
    }
    Master = (MasterHeader *) SubMem;
    /* Size wird auf ganzzahliges Vielfaches eines Integers aufgerundet */
    Size = (Size + sizeof(int)-1) & (~ (sizeof(int)-1));
    if (Master->CriticalFlag)
    {
        EnterCritical();
    }
    /* Block auf ersten freien Block setzen */
    Block = Master->FirstFreeBlock;
    /* Alle Block der Freispeicherliste untersuchen, bis Ende oder */
    /* freier Platz gefunden. */
    while (Block != NULL)
    {
        /* Ein freier Block wird gesplittet, indem zwei Header und ein */
        /* Datenraum erzeugt werden. Ein Header ist durch die selektierte */
        /* Struktur vorhanden (Platz braucht also nicht abgefragt werden). */
        /* Aktion: Selektiere nÑchste Struktur wenn Block plus */
        /*         Nachfolgeheader nicht in die LÅcke passt. */
        if (Block->Laenge < (Size + sizeof(BlockHeader)))
        {
            /* Datenraum zu klein, fÅr Anforderung + Header. Ggf. ist der */
            /* Header aber nicht notwendig. Selektieren Nachfolger, wenn */
            /* eine der folgenden Bedingungen gilt: */
            /* -1-  Selbst ohne den zweiten Header ist der Blockplatz zu */
            /*      klein. Durch -2- erkannt. */
            /* -2-  Der Datenraum passt nicht exakt in die durch den Header */
            /*      definierte LÅcke. */
            /* -3-  Freiraum-Block ist der letzte Block. Hier mu· noch ein */
            /*      Header erzeugt werden kînnen, da letzter Block immer */
            /*      ein leerer Block ist. */
            if ((Block->Laenge != Size) || (Block->Next == NULL))
            {
                assert(Block->Info == CIsFree);
                Block = Block->Next;
                continue;
            }
        }
        /* Mu· ein neuer Leerblock erzeugt werden ? */
        if (Block->Laenge != Size)
        {
            /* Adresse des neue Header fÅr Freiraum berechnen */
            NewBlock = (BlockHeader *) (&((MemBlock *) Block)->Data[Size]);
            /* Verkettung Åbertragen */
            NewBlock->Next = Block->Next;
            NewBlock->Prev = Block->Prev;
            NewBlock->Laenge = Block->Laenge - Size - sizeof(BlockHeader);
            /* Neuen Block als frei kennzeichnen */
            NewBlock->Info = CIsFree;
            /* Wenn nÑchster Block existiert */
            if (NewBlock->Next != NULL)
            {
                /* Prev-Zeiger setzen */
                NewBlock->Next->Prev = NewBlock;
            }
            /* Wenn vorheriger Block existiert */
            if (NewBlock->Prev != NULL)
            {
                /* Next-Zeiger setzen */
                NewBlock->Prev->Next = NewBlock;
            }
            /* War Block erster in Liste ? */
            if (Master->FirstFreeBlock == Block)
            {
                /* Neuer Block ist erster freier Block */
                Master->FirstFreeBlock = NewBlock;
            }
        }
        else
        {
            /* NÑchster Block mu· existieren. Vorher abgefragt. */
            assert(Block->Next != NULL);
            /* Prev-Zeiger setzen */
            Block->Next->Prev = Block->Prev;
            /* Wenn vorheriger Block existiert */
            if (Block->Prev != NULL)
            {
                /* Next-Zeiger setzen */
                Block->Prev->Next = Block->Next;
            }
            /* War Block erster in Liste ? */
            if (Master->FirstFreeBlock == Block)
            {
                /* Neuer Block ist erster freier Block */
                Master->FirstFreeBlock = Block->Next;
            }
        }
        /* Block als belegt kennzeichnen */
        Block->Info = CIsUsed;
        Block->Laenge = Size;
#       if CMEM_ShowAllocedBlocks
        Block->FileName = FileName;
        Block->FileLine = FileLine;
#       endif

        if (Master->CriticalFlag)
        {
            LeaveCritical();
        }

#       if defined(MEM_DEBUG)
        Master->UsedNow += Size;
        if (Master->UsedNow > Master->UsedMax)
        {
            Master->UsedMax = Master->UsedNow;
        }
#       endif

        /* Zeiger auf gerade belegten Datenbereich zurÅck */
#if CMEM_ShowAllocedBlocks
        CA_PRINTF("MEM_SubAlloc(%p): %s @ %d\n", ((MemBlock *)Block)->Data, FileName, FileLine);
#endif
        return (((MemBlock *)Block)->Data);
    }
    if (Master->CriticalFlag)
    {
        LeaveCritical();
    }

#   if defined(MEM_DEBUG)
    (Master->AllocError)++;
#   endif

#if (!defined(NDEBUG))
{
    CA_PRINTF ("MEM_SubAlloc (%d) scheitert %s: ",
        Size,
        (char *) (SubMem == InternalBaseMem ? "global" : "lokal"));
            
    MEM_SubStatus(SubMem);
    CA_PRINTF (", Check=%d, ", MEM_SubCheck (SubMem));
#   if CMEM_ShowAllocedBlocks
    MEM_SubPrintUsed(SubMem, FileName, FileLine);
#   endif /* CMEM_ShowAllocedBlocks */
}
#endif

    return NULL;    /*-- keinen Platz gefunden --*/
}
/*-------------------------------------------------------------------------*\
 * Ebene 1 wird nicht mit dem Debug-Macro Åbersetzt und erwartet die
 * Funktion ohne Debug-Werte
\*-------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks
#undef MEM_SubAlloc
extern void *MEM_SubAlloc(void *SubMem, unsigned Size);
void *MEM_SubAlloc(void *SubMem, unsigned Size)
{
    return _MEM_SubAlloc(SubMem, Size, __FILE__, __LINE__);
}
#endif
/*---------------------------------------------------------------------------*\
 * releasing allocated memory
 *
 * input:   - handle received from MEM_SubInit
 *            if handle == NULL, an internal BaseMemory will be used
 *          - pointer received from MEM_SubAlloc
\*---------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks
extern void _MEM_SubFree(void *SubMem, const void *ToBeFreed, char *FileName, int FileLine) {
#else
extern void MEM_SubFree(void *SubMem, const void *ToBeFreed) {
#endif
    MasterHeader *Master;
    BlockHeader  *Block;
    BlockHeader  *PrevFree;
    BlockHeader  *NextFree;

#if CMEM_ShowAllocedBlocks
    CA_PRINTF("MEM_SubFree(%p): %s @ %d\n", ToBeFreed, FileName, FileLine);
#endif
    if (ToBeFreed==NULL) return;

    if (SubMem==NULL) {                  /*-- Handle == NULL ? --*/
        if (InternalBaseMem==NULL) {
            return;            /*-- InternalBaseMem noch nicht initialisiert --*/
        }
        SubMem=InternalBaseMem;  /*-- Handle = InternalBaseMem --*/
    }

    Master=(MasterHeader *)SubMem;
    Block=(BlockHeader *)((BYTE *)ToBeFreed - sizeof(BlockHeader));

    if (Master->CriticalFlag)
        EnterCritical();

    if ( (Block->Info!=CIsUsed) || ((void *)Block < SubMem) ||
         ((BYTE *)Block > (BYTE *)Master + Master->Size)) {
        if (Master->CriticalFlag)
            LeaveCritical();
#       if defined(MEM_DEBUG)
        (Master->FreeError)++;
#       endif
#       if !defined (NDEBUG)
        CA_PRINTF ("Free failed, Check %d\n", MEM_SubCheck (SubMem));
#       endif
        return;
    }
#   if defined(MEM_DEBUG)
    Master->UsedNow -= Block->Laenge;
#   endif
    PrevFree=NULL;
    NextFree=Master->FirstFreeBlock;
    while (NextFree < Block) {  /*-- NextFree mu· auf den freien Block hinter dem aktuellen zeigen --*/
        assert (NextFree->Info == CIsFree);
        PrevFree=NextFree;
        NextFree=NextFree->Next;
    }
    Block->Info=CIsFree;        /*-- Block als frei Kennzeichnen --*/
    NextFree->Prev=Block;       /*-- Verkettungen herstellen --*/
    if (PrevFree!=NULL)
        PrevFree->Next=Block;
    Block->Next=NextFree;
    Block->Prev=PrevFree;

/*-- Kann der aktuelle Block mit dem nÑchsten freien zusammengefa·t werden ? --*/

    if ((BYTE *)NextFree==(BYTE *)ToBeFreed + Block->Laenge) {
        Block->Laenge += sizeof(BlockHeader) + NextFree->Laenge;  /*-- LÑngen werden addiert --*/
        Block->Next=NextFree->Next;
        if (Block->Next!=NULL)
            Block->Next->Prev=Block;
    }

/*-- Kann der aktuelle Block mit dem vorigen freien zusammengefa·t werden ? --*/

    if ((PrevFree!=NULL) &&
            (((BYTE *)PrevFree + PrevFree->Laenge + sizeof(BlockHeader))==(BYTE *)Block)) {
        PrevFree->Laenge += Block->Laenge + sizeof(BlockHeader);
        PrevFree->Next=Block->Next;
        if (Block->Next!=NULL)
            Block->Next->Prev=PrevFree;
    }
    if (Master->FirstFreeBlock > Block)
        Master->FirstFreeBlock=Block;
    if (Master->CriticalFlag)
        LeaveCritical();
}
#if (!defined(NDEBUG))
/*--------------------------------------------------------------------------*\
    Infos about BaseMemory

    input:  - handle received from MEM_SubInit
              if handle == NULL, an internal BaseMemory will be used
            - pointer to MEM_SubInfo structure
\*--------------------------------------------------------------------------*/
static void MEM_SubGetAndPrintInfo
       ( void                *SubMem,
         MEM_SubInfo         *Info,
         BOOL                PrintInfo,
         char                *FileName,
         int                 FileLine
       )
{
    MasterHeader *mh;
    BlockHeader  *bh;
#   if CMEM_ShowAllocedBlocks
    int          First = 1;
#   endif

    if (SubMem==NULL) {                  /*-- Handle == NULL ? --*/
        if (InternalBaseMem==NULL) {
            return;            /*-- InternalBaseMem noch nicht initialisiert --*/
        }
        SubMem=InternalBaseMem;  /*-- Handle = InternalBaseMem --*/
    }
    mh=(MasterHeader *)SubMem;
    bh=&mh->Block1;

    Info->FreeCount=0;
    Info->FreeSize=0;
    Info->FreeBiggest=0;
    Info->FreeSmallest=UINT_MAX;
    Info->UsedCount=0;
    Info->UsedSize=0;
    Info->UsedBiggest=0;
    Info->UsedSmallest=UINT_MAX;
#   if defined(MEM_DEBUG)
    Info->UsedMax=mh->UsedMax;
#   endif

    do {
        if (bh->Info == CIsFree) {  /*----- Block ist frei -----*/
            Info->FreeCount++;
            Info->FreeSize+=bh->Laenge;
            if (Info->FreeBiggest < bh->Laenge)
                Info->FreeBiggest=bh->Laenge;
            if (Info->FreeSmallest > bh->Laenge)
                Info->FreeSmallest=bh->Laenge;
        }
        else {                      /*----- Block ist benutzt -----*/
#            if CMEM_ShowAllocedBlocks
             if (PrintInfo)
             {
                 if (First)
                 {
                     First = 0;
                     CA_PRINTF
                     ( "MemSubAlloced liefert NULL an Caller %s @ %d weil:\n",
                       FileName, FileLine
                     );
                 }
                 CA_PRINTF
                 ( "MemSub(Len=%x) von %s @ %d nicht freigegeben\n",
                   bh->Laenge, bh->FileName, bh->FileLine
                 );
             }
#            endif
            Info->UsedCount++;
            Info->UsedSize+=bh->Laenge;
            if (Info->UsedBiggest < bh->Laenge)
                Info->UsedBiggest=bh->Laenge;
            if (Info->UsedSmallest > bh->Laenge)
                Info->UsedSmallest=bh->Laenge;
        }
        bh = (BlockHeader *)(&((MemBlock *)bh)->Data[bh->Laenge]);
    } while ((BYTE *)bh < (BYTE *)mh+mh->Size);
    Info->SystemUsedSize=(Info->UsedCount+Info->FreeCount-1)*sizeof(BlockHeader)+sizeof(MasterHeader);
#   if defined(MEM_DEBUG)
    Info->FreeError=mh->FreeError;
    Info->AllocError=mh->AllocError;
#   endif
#   if (! CMEM_ShowAllocedBlocks)
    FileName = FileName;
    FileLine = FileLine;
    PrintInfo = PrintInfo;
#   endif
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks
void MEM_SubPrintUsed(void *SubMem, char *FileName, int FileLine)
{
    MEM_SubInfo Info;

    MEM_SubGetAndPrintInfo(SubMem, &Info, TRUE, FileName, FileLine);
}
#endif /* CMEM_ShowAllocedBlocks */
/*--------------------------------------------------------------------------*\
    Infos about BaseMemory

    input:  - handle received from MEM_SubInit
              if handle == NULL, an internal BaseMemory will be used
            - pointer to MEM_SubInfo structure
\*--------------------------------------------------------------------------*/
extern void MEM_SubGetInfo(void *SubMem, MEM_SubInfo *Info) {
     MEM_SubGetAndPrintInfo(SubMem, Info, FALSE, __FILE__, __LINE__);
}

/*--------------------------------------------------------------------------*\

    GÅltigkeits-Check aller Speicherblîcke innerhalb eines BaseMems.

    input:  - handle received from MEM_SubInit
               if handle == NULL, an internal BaseMemory will be used
    output: 0 if valid,  else != 0

\*--------------------------------------------------------------------------*/
extern int MEM_SubCheck(void *SubMem) {
    MasterHeader *mh;
    BlockHeader  *bh;
    BlockHeader  *LastFree=NULL;
    unsigned     Free=0;
    unsigned     Used=0;

    if (SubMem==NULL) {                  /*-- Handle == NULL ? --*/
        if (InternalBaseMem==NULL) {
            return 12;            /*-- InternalBaseMem noch nicht initialisiert --*/
        }
        SubMem=InternalBaseMem;  /*-- Handle = InternalBaseMem --*/
    }
    mh=(MasterHeader *)SubMem;
    bh=mh->FirstFreeBlock;
    if (((MasterHeader *)bh < mh) || ((BYTE *)bh > ((BYTE *)mh+mh->Size)))
        return 1; /*-- FirstFreeBlock zeigt au·erhalb des gÅltigen Bereichs ! --*/

    bh=&(mh->Block1);

    while ((BYTE *)bh < (BYTE *)mh+mh->Size) {
        switch (bh->Info) {
            case CIsFree: {
                Free+=bh->Laenge+sizeof(BlockHeader);
                if (bh->Laenge > mh->Size-sizeof(MasterHeader))
                    return 2;  /*-- Blockgrî·e ungÅltig --*/

                if (bh < mh->FirstFreeBlock)
                    return 3;  /*-- Aktueller Block liegt vor FirstFreeBlock ! --*/

                if (bh->Prev != NULL) {
                    if (bh->Prev->Info != CIsFree)
                        return 4;  /*-- Block->Prev ungÅltig ! --*/

                    if (bh->Prev != LastFree)
                        return 5;  /*-- Aktueller freier Block zeigt nicht auf vorigen ! --*/
                }
                if (bh->Next != NULL)
                    if (bh->Next->Info != CIsFree)
                        return 6;  /*-- Block->Next ungÅltig ! --*/

                if (LastFree!=NULL) {
                    if (LastFree->Next != bh)
                        return 7;  /*-- Vorheriger freier Block zeigt nicht auf aktuellen ! --*/

                    if ((BYTE *)LastFree+LastFree->Laenge == (BYTE *)bh)
                        return 8;  /*-- 2 freie Blîcke direkt hintereinander ! --*/
                }
                LastFree=bh;
                break;
            }
            case CIsUsed: {
                Used+=bh->Laenge+sizeof(BlockHeader);
                if (bh->Laenge > mh->Size-sizeof(MasterHeader))
                    return 9;  /*-- Blockgrî·e ungÅltig --*/
                break;
            }
            default:
#               if !defined (NDEBUG)
                CA_PRINTF ("MemErrorAddr: %p\n", &(bh->Info));
#               endif
                return 10; /*-- Info-Flag ungÅltig --*/
        }
        bh = (BlockHeader *)(&((MemBlock *)bh)->Data[bh->Laenge]);
    }
    if ((Free + Used + sizeof(MasterHeader) - sizeof(BlockHeader)) != mh->Size)
        return 11;  /*-- berechnete und eingetragene BaseMemgrî·e stimmen nicht Åberein ! --*/
    return 0;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void MEM_SubStatus(void *SubMem)
{
    MEM_SubInfo Master[1];
    
    if (SubMem == NULL) {
        if (InternalBaseMem == NULL) return;
        SubMem = InternalBaseMem;  /* Handle = InternalBaseMem */
    }
    MEM_SubGetInfo(SubMem, Master);
    CA_PRINTF ("mem_sub_status: ");
    CA_PRINTF ("Free (%d:%d) ", Master->FreeCount, Master->FreeSize);
    CA_PRINTF ("Used (%d:%d) ", Master->UsedCount, Master->UsedSize);
#   if defined(MEM_DEBUG)
    if (Master->AllocError) CA_PRINTF ("AllocError %d\n", Master->AllocError);
    if (Master->FreeError)  CA_PRINTF ("FreeError %d ", Master->FreeError);
    CA_PRINTF ("UsedMax %d ", Master->UsedMax);
#   endif
    CA_PRINTF ("SystemUsedSize %d ", Master->SystemUsedSize);
    CA_PRINTF ("FreeBiggest %d ", Master->FreeBiggest);
    CA_PRINTF ("FreeSmallest %d ", Master->FreeSmallest);
    CA_PRINTF ("UsedBiggest %d ", Master->UsedBiggest);
    CA_PRINTF ("UsedSmallest %d ", Master->UsedSmallest);
}

#endif /* if !defined(NDEBUG) */
