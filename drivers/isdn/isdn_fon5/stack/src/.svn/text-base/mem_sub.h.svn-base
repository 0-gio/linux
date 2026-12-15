/*---------------------------------------------------------------------------*\

 * $Id: mem_sub.h 1.10 2006/10/16 17:09:39Z strevisany Exp $

 * $Log: mem_sub.h $
 * Revision 1.10  2006/10/16 17:09:39Z  strevisany
 * Revision 1.9  2006/02/16 18:00:31Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.8  2005/02/08 15:13:58Z  MPlein
 * -MP: Debugf‰hige Alloc/Free
 * Revision 1.7  2002/01/17 12:16:01Z  mplein
 * -MP: Mˆglichkeit die alloziierten Blˆcke auszugeben (Debugfall)
 * Revision 1.6  1999/03/02 13:02:12Z  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.5  1998/11/11 16:14:20  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.4  1996/12/10 12:07:53  DFRIEDEL
 * - Diego: Datentyp "bool" ersetzt durch "BOOL"
 * Revision 1.3  1996/10/07 12:16:34  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.2  1996/03/13 15:53:41  Diego
 * - Diego: gegen multiples Includen geschÅtzt
 * Revision 1.1  1996/03/08 16:22:01  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _MEM_SUB_H_
#define _MEM_SUB_H_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define CMEM_ShowAllocedBlocks       (0 && (! defined(NDEBUG)))
/*--- #define CMEM_ShowAllocedBlocks 1 ---*/       
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _MEM_SubInfo {
    unsigned FreeCount;     /*----- Anzahl der freien Blîcke -----*/
    unsigned FreeSize;      /*----- Summe der Grî·e aller freien Blîcke -----*/
    unsigned FreeBiggest;   /*----- grî·ter freier Block -----*/
    unsigned FreeSmallest;  /*----- kleinster freier Block -----*/
    unsigned UsedCount;     /*----- Anzahl der belegten Blîcke -----*/
    unsigned UsedSize;      /*----- Summe der Grî·e aller belegten Blîcke -----*/
    unsigned UsedBiggest;   /*----- grî·ter belegter Block -----*/
    unsigned UsedSmallest;  /*----- kleinster belegter Block -----*/
    unsigned UsedMax;       /*----- Summe der Grî·e aller Blîcke bei bisher
                                    grî·ter Auslastung -----*/
    unsigned SystemUsedSize;/*----- Summe aller zur Verwaltung belegten Bereiche -----*/
    unsigned FreeError;     /*----- Anzahl registrierter Fehler bei MEM_SubFree -----*/
    unsigned AllocError;    /*----- AllocError gibt an, wie oft MEM_SubAlloc
                                    gescheitert ist weil nicht genug Speicher
                                    zur VerfÅgung stand -----*/
} MEM_SubInfo;

/*---------------------------------------------------------------------------*\
 * initialisation of global basememory to be used as a pool for allocation
 *
 * input:   - memoryblock to be used as global base memory
 *          - size of base memory (must be greater than sizeof(MasterHeader))
 *            MEM_ will use a part of this memory for it's own management
 * output:  handle to be used in following operations
\*---------------------------------------------------------------------------*/
extern void * MEM_SubGlobalInit(void *BaseMemory, unsigned Size, BOOL CriticalFlag);

/*---------------------------------------------------------------------------*\
 * initialisation of memory to be used as a pool for allocation
 *
 * input:   - memoryblock to be used as base memory
 *          - size of base memory
 *            MEM_ will use a part of this memory for it's own management
 * output:  handle to be used in following operations
\*---------------------------------------------------------------------------*/
extern void * MEM_SubInit(void *BaseMemory, unsigned Size, BOOL CriticalFlag);

/*---------------------------------------------------------------------------*\
 * allocating memory from a given pool
 *
 * input:   - handle received from MEM_SubInit
 *            if handle == NULL, an internal BaseMemory will be used
 *          - size to be allocated
 * output:  pointer to allocated area
\*---------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
extern void *_MEM_SubAlloc(void *SubMem, unsigned Size, char *FileName, int FileLine);
#define MEM_SubAlloc(SubMem, Size) \
        _MEM_SubAlloc(SubMem, Size, __FILE__, __LINE__)
#else /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
extern void *MEM_SubAlloc(void *SubMem, unsigned Size);
#endif /*--- #else ---*/ /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
extern void MEM_SubPrintUsed(void *SubMem, char *FileName, int FileLine);
#endif /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*---------------------------------------------------------------------------*\
 * releasing allocated memory
 *
 * input:   - handle received from MEM_SubInit
 *            if handle == NULL, an internal BaseMemory will be used
 *          - pointer received from MEM_SubAlloc
\*---------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
extern void _MEM_SubFree(void *SubMem, const void *ToBeFreed, char *FileName, int FileLine);
#define MEM_SubFree(SubMem, ToBeFreed) \
        _MEM_SubFree(SubMem, ToBeFreed, __FILE__, __LINE__)
#else /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
extern void MEM_SubFree(void *SubMem, const void *ToBeFreed);
#endif /*--- #else ---*/ /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*--------------------------------------------------------------------------*\
    Infos about BaseMemory

    input:  - handle received from MEM_SubInit
              if handle == NULL, an internal BaseMemory will be used
            - pointer to MEM_SubInfo structure
\*--------------------------------------------------------------------------*/
extern void MEM_SubGetInfo(void *SubMem, MEM_SubInfo *Info);

/*--------------------------------------------------------------------------*\

    GÅltigkeits-Check aller Speicherblîcke innerhalb eines BaseMems.

    input:  - handle received from MEM_SubInit
               if handle == NULL, an internal BaseMemory will be used
    output: 0 if valid, else !=0

\*--------------------------------------------------------------------------*/
extern int MEM_SubCheck(void *SubMem);
/*--------------------------------------------------------------------------*\
    Gibt Infos ¸ber die aktuelle Belegung des SubMems aus
\*--------------------------------------------------------------------------*/
extern void MEM_SubStatus(void *SubMem);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern BYTE *MEM_SubResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */


#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif  /* _MEM_SUB_H_ */
