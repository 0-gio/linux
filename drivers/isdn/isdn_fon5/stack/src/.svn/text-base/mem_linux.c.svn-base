
#include <linux/autoconf.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <asm/atomic.h>
/*--- #include <limits.h> ---*/

#define BOOL    int
#define BYTE    unsigned char
#include "mem_sub.h"


#if !defined(NDEBUG)
#define MEM_DEBUG
#ifndef UINT_MAX
#define UINT_MAX ((unsigned int)-1)
#endif
#endif


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
struct _MEM_SubAlloc_Debug {
    char *File;
    int Line;
    int Size;
    struct _MEM_SubAlloc_Debug *prev;
    struct _MEM_SubAlloc_Debug *next;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static volatile struct _MEM_SubAlloc_Debug *first_alloc = NULL, *last_alloc = NULL;
static atomic_t MEM_SubAllocCount;
#endif /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void *MEM_SubInit(void *BaseMemory, unsigned Size __attribute__((unused)), BOOL CriticalFlag __attribute__((unused))) {
    return BaseMemory;      /*----- Zeiger auf Basemem als Handle zurck -----*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void *MEM_SubGlobalInit(void *BaseMemory, unsigned Size, BOOL CriticalFlag) {
    return MEM_SubInit(BaseMemory,Size,CriticalFlag);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
BYTE *MEM_SubResetAllRessourcen(void) {
    /*--- while(first_alloc) { ---*/
        /*--- MEM_SubFree(NULL, (unsigned long)first_alloc + sizeof(struct _MEM_SubAlloc_Debug)); ---*/
    /*--- } ---*/
    return NULL;
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__)) */

#define SET_MAGIC(buf) buf[0] =0x12,buf[1] = 0x05, buf[2] = 0x19, buf[3] = 0x72;
#define MAGIC_VALID(buf) (((unsigned char *)(buf))[0] == 0x12 && ((unsigned char *)(buf))[1] == 0x05 && ((unsigned char *)(buf))[2] == 0x19 && ((unsigned char *)buf)[3] == 0x72)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern int MEM_SubCheck(void *SubMem __attribute__((unused))) {
#if CMEM_ShowAllocedBlocks == 1
    volatile struct _MEM_SubAlloc_Debug *D = first_alloc;
    while(D) {
        if(MAGIC_VALID(D->Size) == 0){
            __printk("MemSubCheck: ERROR Buffer-Violation: %p - %s(%d)\n", D + 1, D->File, D->Line); 
        }
        D = D->next;
    }
#endif/*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
void *_MEM_SubAlloc(void *SubMem, unsigned Size, char *FileName, int FileLine) {
    unsigned long ptr   = (unsigned long)kmalloc(Size + sizeof(struct _MEM_SubAlloc_Debug) + sizeof(unsigned int), GFP_ATOMIC);
    if(ptr) {
        unsigned char *magic;
        struct _MEM_SubAlloc_Debug *D = (struct _MEM_SubAlloc_Debug *)ptr;
        D->File = FileName;
        D->Line = FileLine;
        D->Size = Size;
        D->next = NULL;
        D->prev = last_alloc;
        if(last_alloc)
            last_alloc->next = D;
        last_alloc = D;
        if(first_alloc == NULL)
            first_alloc = D;
        ptr += sizeof(struct _MEM_SubAlloc_Debug);
        atomic_add(D->Size, &MEM_SubAllocCount);
        magic = (unsigned char *)ptr + Size;
        SET_MAGIC(magic);
    }
    return (void *)ptr;
}

#else /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void *MEM_SubAlloc(void *SubMem __attribute__((unused)), unsigned Size) {
    return kmalloc(Size, GFP_ATOMIC);
}
#endif /*--- #else ---*/ /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*------------------------------------------------------------------------------------------*\
 * Ebene 1 wird nicht mit dem Debug-Macro bersetzt und erwartet die
 * Funktion ohne Debug-Werte
\*------------------------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
#undef MEM_SubAlloc
void *MEM_SubAlloc(void *SubMem, unsigned Size) {
    return _MEM_SubAlloc(SubMem, Size, __FILE__, __LINE__);
}
#endif /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*------------------------------------------------------------------------------------------*\
 * releasing allocated memory
 *
 * input:   - handle received from MEM_SubInit
 *            if handle == NULL, an internal BaseMemory will be used
 *          - pointer received from MEM_SubAlloc
\*------------------------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
void _MEM_SubFree(void *SubMem, const void *ToBeFreed, char *FileName, int FileLine) {
    if(ToBeFreed) {
        struct _MEM_SubAlloc_Debug *D = (struct _MEM_SubAlloc_Debug *)((unsigned long)ToBeFreed - sizeof(struct _MEM_SubAlloc_Debug));
        atomic_sub(D->Size, &MEM_SubAllocCount);
        if(D->next)
            D->next->prev = D->prev;
        else
            last_alloc = D->prev;

        if(D->prev)
            D->prev->next = D->next;
        else
            first_alloc = D->next;

        if(MAGIC_VALID(ToBeFreed + D->Size) == 0){
            __printk("MemSubFree: ERROR Buffer-Violation: %p - %s(%d)\n", ToBeFreed, D->File, D->Line); 
        } 
        kfree(D);
    }
}

#else /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void MEM_SubFree(void *SubMem __attribute__((unused)), const void *ToBeFreed) {
    if(ToBeFreed)
        kfree(ToBeFreed);
}
#endif /*--- #else ---*/ /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if CMEM_ShowAllocedBlocks == 1
void MEM_SubPrintUsed(void *SubMem, char *FileName, int FileLine) {
    printk("[MEM_SubPrintUsed] %u bytes used\n", atomic_read(&MEM_SubAllocCount));
}
#endif /*--- #if CMEM_ShowAllocedBlocks == 1 ---*/
