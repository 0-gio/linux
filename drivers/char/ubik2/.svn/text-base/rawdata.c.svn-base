/*--------------------------------------------------------------------------------*\
 * TDM-Bus-Nutzung fuer WLAN-Repeater (nlrmode=1)
 *
 *       +------------+       +--------------+
 *  TDM  |tdm_link.c  |       | rawdata.c    |  
 *       |   ODER     |  <->  |              | 
 *  McSP |mcsp_link.c |       |              |
 *       +------------+       +--------------+
 *
 *  McSP obsolet
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/file.h>
#include <linux/mm.h>
#include <linux/highmem.h>
#include <linux/avm_debug.h>

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include <linux/pcmlink_audio.h>

#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_link.h"
#include "rawdata.h"

#if defined(PCMLINK_DUMP)
#define DBG_TRC(args...) avm_DebugPrintf(args)
/*--- #define DBG_TRC(args...) ---*/

#define RAWDATA_TIMESLOTS       1
#define RAWDATA_FIFO_SIZE       (4800 * sizeof(short)) /*--- alle 10 msec ein Irq ---*/
#define RAWDATA_ELEMENTSIZE     1      /*--- 16 Bit ---*/
#define RAWDATA_ELEMENTNMB      ((RAWDATA_TIMESLOTS  *  RAWDATA_FIFO_SIZE ) / (1 << (2 - RAWDATA_ELEMENTSIZE)))
#define RAWDATA_ELEMENTFRM      ((RAWDATA_TIMESLOTS) / (2 - RAWDATA_ELEMENTSIZE))

static spinlock_t gLock;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _rawdatadma_bufferconfig {
    unsigned char *pDMASlots[2];   /*--- Load und Reload-Buffer ---*/
    unsigned int ActReloadIndex;   /*--- zu behandelnder Buffer ---*/    
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _rawdata_priv {
    enum { rawdatastate_reset, rawdatastate_initialized, rawdatastate_init_dma, rawdatastate_stop_dma, rawdatastate_deactivate, rawdatastate_exit, rawdatastate_ready} State;
    struct _rawdatadma_bufferconfig RxDMABuffer;
    struct _rawdatadma_bufferconfig TxDMABuffer;
    void *ll_handle;
    void *DbgHandle;
    unsigned int dump;
    unsigned int (*rxtxcomplete)(void);
} gRawData;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *RawDataGetTxDMA(void *_prawdata);
void *RawDataAllocRxDMA(void *_prawdata);
int RawDataPutRxDMA(void *_prawdata, void *p);
int RawDataFreeTxDMA(void *_prawdata, void *FreeBuffer);

/*--------------------------------------------------------------------------------*\
 * Struktur fuer mcsptdm_linkinit(...)
\*--------------------------------------------------------------------------------*/
static struct _mcsptdm_definitions mcspdma = {
    &gRawData,
    RAWDATA_ELEMENTNMB,         /*--- Anzahl der Elemente pro DMA ---*/   
    RAWDATA_ELEMENTSIZE,        /*--- DMA: 0: 32 Bit, 1: 16 Bit, 2: 8 Bit ---*/  
    RAWDATA_ELEMENTFRM,         /*--- Elemente pro Framesync ---*/       
    RawDataAllocRxDMA,      /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
    RawDataPutRxDMA,        /*--- Rx Buffer steht zur Verfügung ---*/
    RawDataGetTxDMA,        /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
    RawDataFreeTxDMA,       /*--- Tx Buffer steht wieder zur Verfügung ---*/
};
/*-------------------------------------------------------------------------------------*\
 * so leeren, das nach dem pcm-gen auch für bchan alles 0xFF 
 * Füllt das Schreibregister
\*-------------------------------------------------------------------------------------*/
#if 0
static void linear_memset(struct _rawdata_priv *prawdata, unsigned char *Buffer, unsigned int len){
    unsigned short *p   = (unsigned short *)Buffer;
    unsigned short *end = p + len /sizeof(short); 

    while(p < end) {
        p   += RAWDATA_TIMESLOTS; 
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
 * nur für Rx-DMA: empfangene Daten bearbeiten
\*-------------------------------------------------------------------------------------*/
int RawDataPutRxDMA(void *_prawdata __attribute__((unused)), void *p) {
    /*--- struct _rawdata_priv *prawdata = (struct _rawdata_priv *)_prawdata; ---*/
    /*--- unsigned short *End, *SrcSlot; ---*/
    /*--- unsigned short *Dest   = (unsigned short *)prawdata->RxData; ---*/
    dma_cache_inv((unsigned int)(p), RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE); 
#if 0
    {
    unsigned short *Buffer = p;
    DBG_TRC("rx_src %p: %04x %04x %04x %04x - %04x %04x %04x %04x\n", Buffer, Buffer[0], Buffer[1], Buffer[2], Buffer[3],  Buffer[0 + RAWDATA_TIMESLOTS], Buffer[1 + RAWDATA_TIMESLOTS], Buffer[2+ RAWDATA_TIMESLOTS], Buffer[3+ RAWDATA_TIMESLOTS]);
    }
#endif
#if 0
    End     = Dest + RAWDATA_FIFO_SIZE / sizeof(short);
    while(LedDest < End) {
        /*--- deinterleave LedChannel ---*/
        *Dest++ = *SrcSlot;
        SrcSlot += RAWDATA_TIMESLOTS;
    }
#endif
    pcmlinkfile_getdata(p, RAWDATA_FIFO_SIZE, 2);
#if 0
    {
    unsigned short *LedDest = (unsigned short *)prawdata->LedRxData;
    DBG_TRC("rx_get %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", prawdata->LedRxData, LedDest[0], LedDest[1], LedDest[2], LedDest[3], LedDest[4], LedDest[5], LedDest[6], LedDest[7]);
    }
#endif
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant gebe Buffer frei
\*-------------------------------------------------------------------------------------*/
int RawDataFreeTxDMA(void *_prawdata __attribute__((unused)), void *FreeBuffer __attribute__((unused))) {
    /*--- struct _rawdata_priv *prawdata = (struct _rawdata_priv *)_prawdata; ---*/

    /*--- Buffer leeren ---*/
    /*--- linear_memset(prawdata, FreeBuffer, RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE); ---*/
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant!
\*-------------------------------------------------------------------------------------*/
void *RawDataGetTxDMA(void *_prawdata) {
    struct _rawdata_priv *prawdata = (struct _rawdata_priv *)_prawdata;
    /*--- unsigned short *End; ---*/
    unsigned short *Buffer;
    /*--- unsigned short *Src = (unsigned short *)prawdata->TxData; ---*/
    /*--- DBG_TRC("tx_put %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", LedSrc, LedSrc[0], LedSrc[1], LedSrc[2], LedSrc[3], LedSrc[4], LedSrc[5],LedSrc[6], LedSrc[7]); ---*/

    prawdata->TxDMABuffer.ActReloadIndex = !prawdata->TxDMABuffer.ActReloadIndex; 
    Buffer =  (unsigned short *)(prawdata->TxDMABuffer.pDMASlots[prawdata->TxDMABuffer.ActReloadIndex]); /*---- aktuell bearbeiteter Buffer als Reload ---*/
#if 0
    DestSlot = &Buffer[LED_SLOT];

    End = LedSrc + RAWDATA_FIFO_SIZE / sizeof(short);
    /*--- interleave LedChannel ---*/
    while(LedSrc < End) {
        *DestSlot = Src++;
        DestSlot += RAWDATA_TIMESLOTS;
    }
    /*--- DBG_TRC("tx_dst %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", Buffer, Buffer[3], Buffer[4], Buffer[5], Buffer[6], Buffer[7], Buffer[8],Buffer[9], Buffer[10]); ---*/
#endif
    dma_cache_wback((unsigned int)Buffer, RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE);
    return Buffer;
}
/*-------------------------------------------------------------------------------------*\
 * holt sich einen Buffer für Slots im Rx-DMA
 * nur verwendet in  Rx-DMA
\*-------------------------------------------------------------------------------------*/
void *RawDataAllocRxDMA(void *_prawdata) {
    struct _rawdata_priv *prawdata = (struct _rawdata_priv *)_prawdata;
    void *Buffer;
    prawdata->RxDMABuffer.ActReloadIndex = !prawdata->RxDMABuffer.ActReloadIndex; 
    Buffer = prawdata->RxDMABuffer.pDMASlots[prawdata->RxDMABuffer.ActReloadIndex]; /*--- einfach aktuellen Buffer als Reload aufsetzen ---*/
    return Buffer;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void RawDataLink_Init(void) {
    struct _rawdata_priv *prawdata = (struct _rawdata_priv *)&gRawData;
    unsigned int i;
    unsigned char *buf = Os_Allocdmabuffer((RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE) * 4);
    if(buf == NULL) {
        DBG_ERR(("Cant' alloc DMA-Buffer\n"));
        return;
    }
    LOCK_INIT();
    for(i = 0; i < 2; i++) {
        prawdata->TxDMABuffer.pDMASlots[i] = buf;
        buf += RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE;
        prawdata->RxDMABuffer.pDMASlots[i] = buf;
        buf += RAWDATA_TIMESLOTS * RAWDATA_FIFO_SIZE;
    }
    DBG_TRC("RawDataLink_Init done\n");
    prawdata->State = rawdatastate_initialized;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void RawDataLink_Activate(unsigned int (*rxtxcomplete)(void)) {
    struct _rawdata_priv *prawdata = &gRawData;

    if(prawdata->State != rawdatastate_initialized) {
        DBG_ERR(("RawDataLink_Activate: false state\n"));
        return;
    }
    DBG_TRC("RawDataLink_Activate done\n");
    prawdata->State        = rawdatastate_init_dma;
    prawdata->rxtxcomplete = rxtxcomplete; 
}
/*-------------------------------------------------------------------------------------*\
 * darf aus mehreren Kontexten getriggert werden
 * context == 0: Aufruf aus Timerkontext (nicht vom Irq getriggert!)
 * context == 1: aus tasklet
\*-------------------------------------------------------------------------------------*/
void RawDataLink_Poll(unsigned context __attribute__((unused))) {
    struct _rawdata_priv *prawdata = &gRawData;
    LOCK();

    if(prawdata->State < rawdatastate_initialized) {
        UNLOCK();
        return;
    }
    switch(prawdata->State) {
        case rawdatastate_exit:
            mcsptdm_linkexit();
            Os_Freedmabuffer(prawdata->TxDMABuffer.pDMASlots[0]);
            prawdata->State = rawdatastate_reset;
            break;
        case rawdatastate_stop_dma:
            mcsptdm_linkdeactivate();
            prawdata->rxtxcomplete = NULL; 
            prawdata->State        = rawdatastate_deactivate;
            break;
        case rawdatastate_init_dma:
            mcsptdm_linkinit(&mcspdma);
            mcsptdm_linkactivate(prawdata->rxtxcomplete);
            prawdata->State = rawdatastate_ready;
            break;
        case rawdatastate_ready:
            break;
        case rawdatastate_initialized:
        case rawdatastate_deactivate:
        case rawdatastate_reset:
            break;
    }
    UNLOCK();
    return;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void RawDataLink_Deactivate(void) {
    struct _rawdata_priv *prawdata = &gRawData;

    if(prawdata->State < rawdatastate_ready) {
        DBG_ERR(("RawDataLink_Deactivate: false state\n"));
        return;
    }
    DBG_TRC("RawDataLink_Deactivate done\n");
    prawdata->State        = rawdatastate_stop_dma;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void RawDataLink_Exit(void) {
    struct _rawdata_priv *prawdata = &gRawData;

    DBG_TRC("RawDataLink_Exit(State=%u)\n", prawdata->State);
    if(prawdata->State == rawdatastate_reset) {
        DBG_ERR(("RawDataLink_Exit never opened\n"));
        return;
    }
    prawdata->State = rawdatastate_exit;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int  RawDataLink_SuspendResume(unsigned int resume __attribute__((unused))){
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int RawData_Handler(void *ll_handle __attribute__((unused))) {
    /*--- struct _rawdata_priv *prawdata = &gRawData; ---*/
    return 0;
}

#define DBG_MCSPDMA    "dma"  
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++ 
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++ 

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *_prawdata __attribute__((unused))) {
    char *p = cmdline; 

    if(strstr(p, DBG_MCSPDMA)) {
        mcsptdm_debug("MCSPDMA:");
    } else {
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int RawDataLink_PreInit(unsigned int flag __attribute__((unused))) {
    struct _rawdata_priv *prawdata = &gRawData;

    DBG_TRC("use RAWDATA-Interface\n");
    memset(prawdata, 0, sizeof(struct _rawdata_priv));

    prawdata->ll_handle = pcmlink_ll_init(pcmlink_getlinktype());
    if(prawdata->ll_handle == NULL) {
        RawDataLink_PostExit();
        return -1;
    }
    prawdata->DbgHandle = avm_DebugCallRegister("pcmlink_", cmdlineparse, prawdata);
    pcmlink_ll_activate(prawdata->ll_handle); /*--- gleich starten ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void RawDataLink_PostExit(void) {
    struct _rawdata_priv *prawdata = &gRawData;

    if(prawdata->ll_handle) {
        DBG_TRC("[pcmlink]rawdata_exit\n"); 
        pcmlink_ll_exit(prawdata->ll_handle);
    }
    if(prawdata->DbgHandle) {
        avm_DebugCallUnRegister(prawdata->DbgHandle);
        prawdata->DbgHandle = NULL;
    }
    memset(prawdata, 0, sizeof(struct _rawdata_priv));
}
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
