/*--------------------------------------------------------------------------------*\
 * Vom Aufbau des PCM-Buses abhaengige Behandlung der Slots
 * Loesung ohne VOICE-DSP
 * OS-unabhaengig !
 * PCMBUS (16 Bit-Slots): 
 * <addr><data0><data1><pots><slic1><slic2><te1><te2><nt1><nt2><dte|dnt><dect1><dect2><dect3><dect4>
 *
 * Export-Fkt. nur für fpga_link.c:
 *
 *   void fpgadata_init(struct _pcmlink_dsp_mips **pmemshared, struct _mcsptdm_definitions **pmcspdma, abmode);
 *   void fpgadata_exit(void);
 *   void fpgadata_restart(dmadescriptorcount);
 *   int fpgadata_synced(void);
 *   int fpgadata_handler(void);
 *   void fpgadata_status(void);
 *  
 *       +------------+       +--------------+             +----------------+ 
 *  TDM  |tdm_link.c  |       | fpga_link.c  |-------------|                | 
 *       |   ODER     |  <->  |             | shared memory | pcmlink_ul.c  |  <-> PCMRouter
 *  McSP |mcsp_link.c |       | isdnanalog.c |-------------|                | 
 *       +------------+       +--------------+             +----------------+ 
 *                            | pcmlink_ll.c |
 *                            +--------------+
 *
\*--------------------------------------------------------------------------------*/

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/time.h>
#include <linux/avm_debug.h>
#include <asm/io.h>
#include <asm/mach_avm.h>
#define PRINTK avm_DebugPrintf
#include "pcmlink_main.h"
#endif/*--- #if defined(__KERNEL__) ---*/

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"
#include "pcmlink_ll.h"
#include "fpga_link.h"
#include "fpga_memshared.h"

#if defined(PCMBUS_ON_HOSTCPU)
/*--- #define DBG_TRC(arg...)         PRINTK(arg) ---*/
#define DBG_TRC(arg...)
#define DBG_ERR(arg...)         PRINTK(arg)


#define MAX_ANALOG_CHAN         3  
#define MAX_BCHAN               7      /*--- Pots, Slics, Te, Nt ---*/
#define MAX_DCHAN               2      
#define MAX_DECT_CHAN           4      
#define MAX_CODEC_CHAN          (MAX_BCHAN + MAX_DCHAN + MAX_DECT_CHAN)
#define IS_POTSCHAN(a)          (a == 0)

#define IS_DCHANNEL(CodecChan)  (((CodecChan) == MAX_BCHAN) || ((CodecChan) == MAX_BCHAN +1))
#define IS_DECTCHAN(CodecChan)  (((CodecChan) >= (MAX_BCHAN + MAX_DCHAN)))

/*--- #define FPGA_DMAMEMCHECK   0 ---*/
#define FPGA_DMAMEMCHECK   16       /*--- cacheline-size ---*/
#if FPGA_DMAMEMCHECK != 0
#define FPGA_DMAMAGIC      0x12051972
#define FPGA_DMAOVERFLOWCHECK(buf, timeslots)    { \
                                         unsigned int *t = ((unsigned int *)buf + (VOIP_FIFO_SIZE * timeslots)/ sizeof(int));\
                                         if(*t != FPGA_DMAMAGIC) avm_DebugPrintf("ERROR DMA:Buff overflow: %p(%p) %x line: %d\n", buf, t, *t, __LINE__); \
                                      }
#else/*--- #if FPGA_DMAMEMCHECK != 0 ---*/
#define FPGA_DMAOVERFLOWCHECK(buf, timeslots)
#endif
/*--- Timeslots 16 Bit breit  ---*/
#if defined(CONFIG_ARCH_PUMA5)
#define VOIP_ELEMENTSIZE        2 /*--- 1= 16 Bit 2 = 32 Bit ---*/ 
#else
#define VOIP_ELEMENTSIZE        1 /*--- 1= 16 Bit 2 = 32 Bit ---*/ 
#endif
#define _VOIP_TIMESLOTS        15 /*--- der Defaultwert fuer MIPS-Loesung: Anzahl der genutzten 16 Bit Timeslots ---*/


struct _tdmdata_priv {
    unsigned short FlatData[2][ALIGN_16((MAX_BCHAN * BKANAL_FIFOSIZE / 2) + (DKANAL_FIFOSIZE / 2 * MAX_DCHAN) + (MAX_DECT_CHAN * BKANAL_FIFOSIZE / 2))];
    unsigned char MsgToMipsData[sizeof(struct _chan_message_dsptomips) + ((MAX_ANALOG_CHAN * sizeof(struct _chan_dtmf)))];
    unsigned short CodecChanToTabIndex[MAX_CODEC_CHAN];
    volatile unsigned short txready;
    volatile unsigned short rxready;
    unsigned int SampleCount;
    struct _pcmlink_dsp_mips FPGAMemShared;
    void *DMABuffer;
} TDMPriv;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ulchan_codecchan Const_ulChanToCodecChan[32] = {
    {0xFF, 0, 0},	                                                       /*--- logic_chan_controlchan = 0, ---*/
    {0xFF, 0, 0},                                                          /*--- logic_chan_Messages, ---*/
	{0x7, DKANAL_FIFOSIZE, 0},                                             /*--- logic_chan_D_Kanal_TE, ---*/
	{0x8, DKANAL_FIFOSIZE, DKANAL_FIFOSIZE},                               /*--- logic_chan_D_Kanal_NT, ---*/
	{0x0, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 0},   /*--- logic_chan_AnalogPOTS, ---*/
	{0x1, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 1},   /*--- logic_chan_AnalogAB1, ---*/
	{0x2, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 2},   /*--- logic_chan_AnalogAB2 ---*/ 
	{0xFF, 0, 0},                                                          /*--- logic_chan_AnalogAB3 ---*/ 
	{0x3, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 3},   /*--- logic_chan_B1_Kanal_TE, ---*/
	{0x4, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 4},   /*--- logic_chan_B2_Kanal_TE, ---*/
	{0x5, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 5},   /*--- logic_chan_B1_Kanal_NT, ---*/
	{0x6, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 6},   /*--- logic_chan_B2_Kanal_NT, ---*/
    {0x9, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 7},   /*--- logic_chan_DECT_Kanal_1 ---*/
    {0xA, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 8},   /*--- logic_chan_DECT_Kanal_2 ---*/
    {0xB, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 9},   /*--- logic_chan_DECT_Kanal_3 ---*/
    {0xC, BKANAL_FIFOSIZE, (2 * DKANAL_FIFOSIZE) + BKANAL_FIFOSIZE * 10},  /*--- logic_chan_DECT_Kanal_4 ---*/
    {0xFF, 0, 0}, 
    {0xFF, 0, 0}, 
    {0xFF, 0, 0}, 
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0}
};

/*--------------------------------------------------------------------------------*\
 * die Callbacks
\*--------------------------------------------------------------------------------*/
static void *AllocRxDMA(void *_ptdmctrl);
static int PutRxDMA(void *_ptdmctrl, void *p);
static int FreeTxDMA(void *_ptdmctrl, void *FreeBuffer);
static void *GetTxDMA(void *_ptdmctrl);

/*--------------------------------------------------------------------------------*\
 * States zuruecksetzen
\*--------------------------------------------------------------------------------*/
static void pcmreg_init(struct _pcmlink_dsp_mips *pmemshared);

/*--------------------------------------------------------------------------------*\
    evtl. Resynchronisierung der TimeSlots notwendig (Rx)
    Orientierung am LOOPBACK_SYNC_REG-Register
    p: rx-Buffer
    Rueckgabewert: dma_reoffset fuer rx
\*--------------------------------------------------------------------------------*/
static int pcmreg_checksyncmode(struct _pcmlink_dsp_mips *pmemshared, short *p, unsigned int rxtimeslots);

/*--------------------------------------------------------------------------------*\
   evtl. Resynchronisierung der TimeSlots notwendig (Tx)
   Orientierung am LOOPBACK_SYNC_REG-Register
   p: tx-Buffer
   Rueckgabewert: dma_reoffset fuer tx
\*--------------------------------------------------------------------------------*/
static int pcmreg_preparesyncmode(void *p, unsigned int txtimeslots);

volatile unsigned int pcmslotsync;
/*--------------------------------------------------------------------------------*\
 * wir sind synchronisiert
\*--------------------------------------------------------------------------------*/
static inline int pcmreg_slotsync(void) {
    return pcmslotsync;
}
#define LOOPBACK_SYNC_WORD       0x5AF5
#define LOOPBACK_SYNC_REG        0x30
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _slot_sync_state {
    sync_init,
    sync_rxaddrslotfound, 
    sync_rxoffset_check,
    sync_rxoffset_ok,
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotsync {
    enum _slot_sync_state syncstate;
    union {
        unsigned short syncwrap;
        unsigned short cntsyncreg;
    } v1;
    union {
        unsigned short syncoffset;
        unsigned short cnttimeout;
    } v2;
    unsigned short txoffset;
} gRegSync;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _regread {
    unsigned short RngState;
    unsigned short RngCount;
} gRegRead;
static void pcmreg_readfpgaregister(struct _pcmlink_dsp_mips *pmemshared, short *p, unsigned int rxtimeslots);
static uint32 lfpgaset_ia_register(struct _regread *pregread, uint32 Value);
static void sync_memset(unsigned short *p, unsigned int txtimeslots);
static void linear_memset(struct _tdmdata_priv *ptdmdata_priv, unsigned short *p);
static void lfpgactrl_slotinterleave(struct _pcmlink_dsp_mips *pmem, signed short *DestSlot, signed short *Src, unsigned int Chan);
static void lfpgactrl_interleaveall(struct _tdmdata_priv *ptdm, unsigned short *TxDMABuffer);
static void lfpgactrl_slotdeinterleave(struct _pcmlink_dsp_mips *pmem, signed short *Dest, signed short *SrcSlot, unsigned int Chan);
static void lfpgactrl_deinterleaveall(struct _tdmdata_priv *ptdm, unsigned short *RxDMABuffer);

/*--------------------------------------------------------------------------------*\
 * Struktur fuer mcsptdm_linkinit(...)
\*--------------------------------------------------------------------------------*/
static struct _mcsptdm_definitions mcspdma = {
    &TDMPriv,
    VOIP_ELEMENTNMB(_VOIP_TIMESLOTS, VOIP_ELEMENTSIZE),    /*--- Anzahl der Elemente pro DMA ---*/   
    VOIP_ELEMENTSIZE,                                      /*--- DMA: 2: 32 Bit, 1: 16 Bit, 0: 8 Bit ---*/  
    VOIP_ELEMENTFRM(_VOIP_TIMESLOTS, VOIP_ELEMENTSIZE),    /*--- Elemente pro Framesync ---*/       
    AllocRxDMA,                                            /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
    PutRxDMA,                                              /*--- Rx Buffer steht zur Verfügung ---*/
    GetTxDMA,                                              /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
    FreeTxDMA                                              /*--- Tx Buffer steht wieder zur Verfügung ---*/
};
/*-------------------------------------------------------------------------------------*\
 * nur für Rx-DMA: empfangene Daten bearbeiten
 * Returnwert_ > 0 DMA-Verschiebwert
 *             < 0 Irq ignorieren 
 *            == 0 normaler Betrieb
\*-------------------------------------------------------------------------------------*/
static int PutRxDMA(void *_ptdmdata_ctrl, void *p) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    unsigned int timeslots = pmemshared->TimeSlots;

    /*--- DBG_TRC("[%lx %p]%15B\n", mcsptdm_linkrxirqcount(), p, p); ---*/
    dma_cache_inv((unsigned int)(p), timeslots * VOIP_FIFO_SIZE); 
    FPGA_DMAOVERFLOWCHECK(p, timeslots);
    if(pcmreg_slotsync() == 0) {
        return pcmreg_checksyncmode(pmemshared, (short *)p, timeslots);
    }
    lfpgactrl_deinterleaveall(ptdmdata_priv, (unsigned short *)p);
    pcmreg_readfpgaregister(pmemshared, (short *)p, timeslots);
    ptdmdata_priv->rxready = 1;
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * holt sich einen Buffer für Slots im Rx-DMA
 * nur verwendet in  Rx-DMA
\*-------------------------------------------------------------------------------------*/
static void *AllocRxDMA(void *_ptdmdata_ctrl) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    void *Buffer;

    pmemshared->RxDMABuffer.ActReloadIndex = !pmemshared->RxDMABuffer.ActReloadIndex;
    Buffer = (void *)((unsigned long)pmemshared->RxDMABuffer.pDMASlots[pmemshared->RxDMABuffer.ActReloadIndex]); /*--- einfach aktuellen Buffer als Reload aufsetzen ---*/
    FPGA_DMAOVERFLOWCHECK(Buffer, pmemshared->TimeSlots);
    return Buffer;
}
/*-------------------------------------------------------------------------------------*\
 * Nur fuer Tx-DMA relevant gebe Buffer frei
\*-------------------------------------------------------------------------------------*/
static int FreeTxDMA(void *_ptdmdata_ctrl, void *FreeBuffer) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;

    if(pcmreg_slotsync() == 0) {
        return pcmreg_preparesyncmode(FreeBuffer, pmemshared->TimeSlots);
    }
    FPGA_DMAOVERFLOWCHECK(FreeBuffer, pmemshared->TimeSlots);
    linear_memset(ptdmdata_priv, FreeBuffer);
    FPGA_DMAOVERFLOWCHECK(FreeBuffer, pmemshared->TimeSlots);
    dma_cache_wback((unsigned int)FreeBuffer, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant!
\*-------------------------------------------------------------------------------------*/
static void *GetTxDMA(void *_ptdmdata_ctrl) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    void *Buffer;

    pmemshared->TxDMABuffer.ActReloadIndex = !pmemshared->TxDMABuffer.ActReloadIndex;
    Buffer =  (void *)((unsigned long)pmemshared->TxDMABuffer.pDMASlots[pmemshared->TxDMABuffer.ActReloadIndex]); /*---- aktuell bearbeiteter Buffer als Reload ---*/
    FPGA_DMAOVERFLOWCHECK(Buffer, pmemshared->TimeSlots);
    lfpgactrl_interleaveall(ptdmdata_priv, (unsigned short *)Buffer);
    FPGA_DMAOVERFLOWCHECK(Buffer, pmemshared->TimeSlots);
    dma_cache_wback((unsigned int)Buffer, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
    ptdmdata_priv->txready = 1;
    return Buffer;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_init(struct _pcmlink_dsp_mips **pmemshared, struct _mcsptdm_definitions **pmcspdma, unsigned int abmode __attribute__((unused))){
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    unsigned char *buf;
    int i, ii;

    memset(ptdmdata_priv, 0, sizeof(struct _tdmdata_priv));
    *pmemshared = &ptdmdata_priv->FPGAMemShared;
    *pmcspdma   = &mcspdma;

    memset(&ptdmdata_priv->FPGAMemShared, 0, sizeof(ptdmdata_priv->FPGAMemShared));
    ptdmdata_priv->FPGAMemShared.TimeSlots                = VOIP_TIMESLOTS(_VOIP_TIMESLOTS, VOIP_ELEMENTSIZE); /*--- sagt dem TDM-DMA, wieviel 16 Bit-Slots  verwendet werden ---*/
    ptdmdata_priv->FPGAMemShared.UlChanToCodecChan        = Const_ulChanToCodecChan;

    /*--- alle zu exportierenden Pointer auf Cacheline alignen! ---*/
    ptdmdata_priv->FPGAMemShared.MsgToMipsData            = (void *)ALIGN_16(ptdmdata_priv->MsgToMipsData);
    ptdmdata_priv->FPGAMemShared.TxData                   = (void *)ALIGN_16(ptdmdata_priv->FlatData[0]);
    ptdmdata_priv->FPGAMemShared.RxData                   = (void *)ALIGN_16(ptdmdata_priv->FlatData[1]);

    buf = Os_Allocdmabuffer((ptdmdata_priv->FPGAMemShared.TimeSlots * VOIP_FIFO_SIZE + FPGA_DMAMEMCHECK) * 4);
    if(buf == NULL) {
        DBG_ERR("Cant' alloc DMA-Buffer\n");
        return;
    }
    ptdmdata_priv->DMABuffer = buf;
    for(i = 0; i < 2; i++) {
        ptdmdata_priv->FPGAMemShared.TxDMABuffer.pDMASlots[i] = buf;
        buf += ptdmdata_priv->FPGAMemShared.TimeSlots * VOIP_FIFO_SIZE;
#if FPGA_DMAMEMCHECK != 0
        *((unsigned int *)buf) = FPGA_DMAMAGIC;
        dma_cache_wback((unsigned int)buf, 4);
        buf += FPGA_DMAMEMCHECK;
#endif/*--- #if FPGA_DMAMEMCHECK != 0 ---*/
        ptdmdata_priv->FPGAMemShared.RxDMABuffer.pDMASlots[i] = buf;
        buf += ptdmdata_priv->FPGAMemShared.TimeSlots * VOIP_FIFO_SIZE;
#if FPGA_DMAMEMCHECK != 0
        *((unsigned int *)buf) = FPGA_DMAMAGIC;
        dma_cache_wback((unsigned int)buf, 4);
        buf += FPGA_DMAMEMCHECK;
#endif/*--- #if FPGA_DMAMEMCHECK != 0 ---*/
    }
    DBG_TRC("%s: %p %p %p %p\n", __func__,
            ptdmdata_priv->FPGAMemShared.RxDMABuffer.pDMASlots[0], ptdmdata_priv->FPGAMemShared.RxDMABuffer.pDMASlots[1],
            ptdmdata_priv->FPGAMemShared.TxDMABuffer.pDMASlots[0], ptdmdata_priv->FPGAMemShared.TxDMABuffer.pDMASlots[1]
            );
    for(i = 0; i < MAX_CODEC_CHAN; i++) {
        ptdmdata_priv->CodecChanToTabIndex[i] = 0xFF;
        for(ii = 0; ii < MAX_LOGICAL_CHAN; ii++) {
            if(Const_ulChanToCodecChan[ii].codec_chan == i)  {
                ptdmdata_priv->CodecChanToTabIndex[i] = ii;   /*----  CodecChan -> Const_ulChanToCodecChan-TabIndex ---*/
                DBG_TRC("C[%u] = %u\n", i, ii);
                break;
            }
        }
        DBG_TRC("%p %u C[%u] = %u\n", &ptdmdata_priv->CodecChanToTabIndex[i], MAX_CODEC_CHAN, i, ii);
    }
    ptdmdata_priv->FPGAMemShared.SupportFlag = PCMBUS_SUPPORTFLAG(0, 0, MAX_CODEC_CHAN, 2, 2 , MAX_DECT_CHAN, MAX_ANALOG_CHAN - 1, 1, 0, 0);
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_status(char *prefix __attribute__((unused))){
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int fpgadata_synced(void) {
    if(pcmreg_slotsync()) {
        DBG_TRC("<sync>");
    }
    return pcmreg_slotsync();
}
#if defined(CONFIG_ARCH_PUMA5)
#define DKANAL_ENDIAN_SWAP 1
#else
#define DKANAL_ENDIAN_SWAP 0
#endif
/*-------------------------------------------------------------------------------------*\
 *  DMA->MIPS
    Dest wird linear (16 bittig) hochgezählt 
    Slot wird per TIMESLOTS hochgezählt 
    2 8 Bit-Slots ergeben einen Wert!
    Sonderfall ist D-Kanal, da jeweils nur 8 Bit breit
    Dest muss Platz für  VOIP_FIFO_SIZE haben !!!
\*-------------------------------------------------------------------------------------*/
static void lfpgactrl_slotdeinterleave(struct _pcmlink_dsp_mips *pmem, signed short *Dest, signed short *SrcSlot, unsigned int Chan) {
    register unsigned int timeslots = pmem->TimeSlots;
    signed short *End;
    SrcSlot += DATA_ADDR_OFFSET;

    if(IS_DCHANNEL(Chan)) {
        unsigned char *DDest = (unsigned char *)Dest;
        unsigned char *DEnd = DDest + DKANAL_FIFOSIZE;
        unsigned int  Index;
        /*--- Korrektiv da nur 8 Bit ---*/
        if(Chan == MAX_BCHAN) {
            Index = 1;
        } else {
            Index = 0;
            SrcSlot--; /*--- SrcSlot korrigieren (steht auf ersten D-Kanal) ---*/
        }
        /*--- D-Kanäle ---*/
        while(DDest < DEnd) {
            *DDest++ = ((unsigned char *)SrcSlot)[Index ^ DKANAL_ENDIAN_SWAP];
            SrcSlot +=  (timeslots * 4); /*--- nur jeden 4. Sample - insgesamt 16 Byte ---*/ 
        }
        return;
    }
    if(IS_DECTCHAN(Chan)) {
        /*--- da liegen die D-Chans dazwischen ---*/
        SrcSlot--;
    }
    End = Dest + VOIP_FIFO_SIZE / sizeof(short);
    while(Dest < End) {
        *Dest++   = *SrcSlot;
         SrcSlot +=  timeslots; 
    }
}
/*-------------------------------------------------------------------------------------*\
 *  MIPS->DMA
    Src wir linear (16 bittig) hochgezählt 
    DestSlot wird per TIMESLOTS hochgezählt 
    Sonderfall ist D-Kanal, da jeweils nur 8 Bit breit
\*-------------------------------------------------------------------------------------*/
static void lfpgactrl_slotinterleave(struct _pcmlink_dsp_mips *pmem, signed short *DestSlot, signed short *Src, unsigned int Chan) {
    register unsigned int timeslots = pmem->TimeSlots;
    signed short *End;
    DestSlot += DATA_ADDR_OFFSET;

    if(IS_DCHANNEL(Chan)) {
        /*--- D-Kanäle ---*/
        unsigned char *DSrc = (unsigned char *)Src;
        unsigned char *DEnd = DSrc + DKANAL_FIFOSIZE;
        unsigned char *DestSlot8;
        unsigned int i;
        DestSlot8 = (unsigned char *)DestSlot;
        if(Chan == MAX_BCHAN) {
            /*--- 2. DKanal steht ein Byte zu weit da short ---*/
            DestSlot8++;
        } else {
            DestSlot8 -= 2;
        }
        while(DSrc < DEnd) {
            /*--- vervierfachen ! ---*/
            for(i = 0 ; i < 4; i++) {
                *DestSlot8 = *((unsigned char *)((unsigned int)DSrc ^ DKANAL_ENDIAN_SWAP));
                DestSlot8 += timeslots * sizeof(short);
            }
            DSrc++;
        }
        return;
    }
    if(IS_DECTCHAN(Chan)) {
        /*--- da liegen die D-Chans dazwischen ---*/
        DestSlot--;
    }
    End = Src + VOIP_FIFO_SIZE / sizeof(short);
    while(Src < End) {
        *DestSlot = *Src++;
        DestSlot += timeslots;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lfpgactrl_interleaveall(struct _tdmdata_priv *ptdm, unsigned short *TxDMABuffer) {
    struct _pcmlink_dsp_mips *pmem = &ptdm->FPGAMemShared;
    unsigned int CodecChan;
    uint32 CodecChanMask = pmem->TxReadyChan & pmem->TxOpenMask; /*--- folgende Fifo-Buffer noch zu fuellen ---*/
    short *ptx = (short *)pmem->TxData;
    uint32 TxNoCompleteChan   = ((1UL << MAX_CODEC_CHAN) -1) & pmem->TxOpenMask;   /*--- alle Fifo-Buffer noch zu fuellen ---*/
#if !defined(NDEBUG)
    {
        static uint32 Mask = 0;
        if(Mask != pmem->TxOpenMask) {
            DBG_TRC("TxOpenMask: %lx -> %lx\n", Mask, pmem->TxOpenMask);
            Mask = pmem->TxOpenMask;
        }
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    CodecChan = 0;
    while(CodecChanMask) {
        unsigned int TabIndex =  ptdm->CodecChanToTabIndex[CodecChan];
        if((CodecChanMask & 1) && (TabIndex != 0xFF)) {
            lfpgactrl_slotinterleave(pmem,
                                   TxDMABuffer + CodecChan, ptx + (Const_ulChanToCodecChan[TabIndex].fifo_index / 2),
                                   CodecChan);
            TxNoCompleteChan &= ~(1UL << CodecChan);
        }
        CodecChanMask >>= 1;
        CodecChan++;
    }
    if(TxNoCompleteChan) {
        pmem->DSP_XDU++;
        pmem->DSP_XDU |= TxNoCompleteChan << 16;
    }
    pmem->TxReadyChan        = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lfpgactrl_deinterleaveall(struct _tdmdata_priv *ptdm, unsigned short *RxDMABuffer) {
    struct _pcmlink_dsp_mips *pmem = &ptdm->FPGAMemShared;
    uint32 CodecChanMask = pmem->RxOpenMask;   /*--- folgende Fifo-Buffer noch zu fuellen ---*/
    short *prx = (short *)pmem->RxData;
    unsigned int CodecChan;
	   //DBG_TRC("tdmdata_deinterleaveall()");
    if(pmem->RxReadyChan) {
        /*--- Daten sind vom MIPS nicht rechtzeitig abgeholt worden ---*/
        pmem->DSP_OVR++;
    }
#if !defined(NDEBUG)
    {
        static uint32 Mask = 0;
        if(Mask != pmem->RxOpenMask) {
            DBG_TRC("RxOpenMask: %lx -> %lx\n", Mask, pmem->RxOpenMask);
            Mask = pmem->RxOpenMask;
        }
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    CodecChan = 0;
    while(CodecChanMask) {
       unsigned int TabIndex =  ptdm->CodecChanToTabIndex[CodecChan];
       if((CodecChanMask & 1) && (TabIndex != 0xFF)) {
           lfpgactrl_slotdeinterleave(pmem,
                                     (signed short *)(prx + (Const_ulChanToCodecChan[TabIndex].fifo_index / 2)),
                                     (signed short *)RxDMABuffer + CodecChan, CodecChan);
       }
       CodecChanMask = CodecChanMask >> 1;
       CodecChan++;
    }
    pmem->RxReadyChan = pmem->RxOpenMask; 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_restart(unsigned int dmadescriptor_cnt __attribute__((unused))) {
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    struct _pcmlink_dsp_mips *pmem = &ptdmdata_priv->FPGAMemShared;
    pcmreg_init(pmem);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_exit(void) {
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    if(ptdmdata_priv->DMABuffer) {
        Os_Freedmabuffer(ptdmdata_priv->DMABuffer);
        ptdmdata_priv->DMABuffer = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int fpgadata_handler(void) {
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    
    if((ptdmdata_priv->rxready & ptdmdata_priv->txready) == 0) {
        return 1;
    }
    ptdmdata_priv->rxready = ptdmdata_priv->txready = 0;
    return 0;
}
/*--- #define DEBUG_WRITEREGISTER ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void linear_memset(struct _tdmdata_priv *ptdmdata_priv, unsigned short *p){
#if defined(DEBUG_WRITEREGISTER)
    static int reg_count;
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    unsigned short addr_idx;
    unsigned int timeslots = pmemshared->TimeSlots;
    unsigned short *end = p + VOIP_FIFO_SIZE / sizeof(short) * timeslots; 
    register unsigned int offset = 0, Timediff;
    struct _fpga_register *pfpga_reg = &pmemshared->PCMRegister;
    unsigned int queue_valid = fpgareg_queue_contents(pfpga_reg);
    uint32 data;
    while(p < end) {
#if defined(DEBUG_WRITEREGISTER)
        reg_count++;
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
        ptdmdata_priv->SampleCount++;
        *GETADDR(p+3)  = 0x0, \
        *GETADDR(p+4)  = 0x0, \
        *GETADDR(p+5)  = 0x0, \
        *GETADDR(p+6)  = 0x350, \
        *GETADDR(p+7)  = 0x350, \
        *GETADDR(p+8)  = 0x350, \
        *GETADDR(p+9)  = 0x350, \
        *GETADDR(p+10) = 0xFFFF, \
        *GETADDR(p+11) = 0x0, \
        *GETADDR(p+12) = 0xFEFE, \
        *GETADDR(p+13) = 0xFEFE, \
        *GETADDR(p+14) = 0xFEFE;

        if(queue_valid == 0) {
            *GETADDR(p + ADDRESS_SLOT) = 0x30, \
            *GETADDR(p + DATA_SLOT0)   = 0x0, \
            *GETADDR(p + DATA_SLOT1)   = 0x0;
            p   += timeslots; 
            offset++;
            continue;
        }
        Timediff = fpgareg_queue_peektimediff(pfpga_reg);
        if((Timediff * 8) > ptdmdata_priv->SampleCount) {    /*--- 8 Sample pro Msec, TimeDiff in Msec ---*/
            *GETADDR(p + ADDRESS_SLOT) = 0xFFFF, \
            *GETADDR(p + DATA_SLOT0)   = 0xFFFF, \
            *GETADDR(p + DATA_SLOT1)   = 0xFFFF;
            p   += timeslots; 
            offset++;
            continue;
        }
        data = fpgareg_queue_read(pfpga_reg, &addr_idx);

        *GETADDR(p + ADDRESS_SLOT) = addr_idx << 2, \
        *GETADDR(p + DATA_SLOT0)   = data >> 16, \
        *GETADDR(p + DATA_SLOT1)   = data;
#if defined(DEBUG_WRITEREGISTER)
        /*--- if((addr_idx == (0x40 >> 2)) || (addr_idx == (0x48 >> 2))) { ---*/
            DBG_TRC("linear_memset: %d %x(%x): %x %lx read: %lx\n", reg_count, offset, ptdmdata_priv->SampleCount, *GETADDR(p+ADDRESS_SLOT), data, pmemshared->PCMRegister.Value[addr_idx]);
            reg_count = 0;
        /*--- } ---*/
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
        ptdmdata_priv->SampleCount = 0;   /*--- SampleCount reseten ---*/
        queue_valid = fpgareg_queue_contents(pfpga_reg);
        p   += timeslots;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void pcmreg_init(struct _pcmlink_dsp_mips *pmemshared){
    unsigned int addr_idx;

    pcmslotsync = 0;
    gRegSync.syncstate = sync_init;
    for(addr_idx = 0; addr_idx < MAX_TDMREGISTER_ADDR / 4; addr_idx++){
        pmemshared->PCMRegister.Value[addr_idx] = 0;
    }
}
/*--------------------------------------------------------------------------------*\
    evtl. Resynchronisierung der TimeSlots notwendig (Rx UND Tx)
    Orientierung am LOOPBACK_SYNC_REG-Register
    p: rx-Buffer
    Rueckgabewert: dma_reoffset fuer rx
\*--------------------------------------------------------------------------------*/
static int pcmreg_checksyncmode(struct _pcmlink_dsp_mips *pmemshared, short *p, unsigned int rxtimeslots) {
    struct _slotsync *psync = &gRegSync;
    short *end = p + (rxtimeslots * VOIP_FIFO_SIZE) / sizeof(short) - rxtimeslots;
    short *start = p;

    while(p < end) {
        switch(psync->syncstate)  {
            case sync_init:
                if(*GETADDR(p) == LOOPBACK_SYNC_REG) {
                    psync->syncstate  = sync_rxaddrslotfound;
                    psync->v2.syncoffset = (unsigned int)(p - start) % rxtimeslots;
                    DBG_TRC("[%lx]sync_init: %lx %lx %d %d: %15B\n", mcsptdm_linkrxirqcount(), p, start, psync->v2.syncoffset, psync->v1.syncwrap, start);
                    p += rxtimeslots;
                    if(p > end) {
                        psync->v1.syncwrap = rxtimeslots - (p - end);
                    } else {
                        psync->v1.syncwrap = 0;
                    }
                    break;
                }
                p++;
                break;
            case sync_rxaddrslotfound:
                p += psync->v1.syncwrap;
                if(*GETADDR(p) > MAX_TDMREGISTER_ADDR || (*GETADDR(p) & 0x3)) {
                    /*--- wohl doch keine Adresse ---*/
                    psync->syncstate = sync_init;
                    break;
                }
                if(*GETADDR(p) == LOOPBACK_SYNC_REG) {
                    unsigned int offset;
                    offset = (rxtimeslots - psync->v2.syncoffset) % rxtimeslots;
                    DBG_TRC("[%lx]sync_rxaddrslotfound: sync offset = %d\n", mcsptdm_linkrxirqcount(), offset);
                    psync->syncstate     = sync_rxoffset_check;
                    psync->v2.cnttimeout = MAX_TDMREGISTER_ADDR / 4 * 2;
                    return offset ? 1 : 0;
                }
                p += rxtimeslots;
                if(p > end) {
                    psync->v1.syncwrap = rxtimeslots - (p - end);
                } else {
                    psync->v1.syncwrap = 0;
                }
                break;
            case sync_rxoffset_check:
                if(psync->v2.cnttimeout) {
                    psync->v2.cnttimeout--;
                    if(*GETADDR(p + ADDRESS_SLOT) == LOOPBACK_SYNC_REG) {
                        DBG_TRC("[%lx]sync_rxaddrslotcheck: %lx %x: %x %x\n", mcsptdm_linkrxirqcount(), p, *GETADDR(p + ADDRESS_SLOT), *GETADDR(p + DATA_SLOT0), *GETADDR(p + DATA_SLOT1));
                        psync->v2.cnttimeout  = MAX_TDMREGISTER_ADDR / 4  * 2;
                        psync->v1.cntsyncreg++;
                        if(psync->v1.cntsyncreg > 5) {

                            psync->v2.cnttimeout = 1000;
                            psync->txoffset      = 0;
                            psync->syncstate = sync_rxoffset_ok;
                            return 0;
                        }
                    }
                } else {
                    psync->syncstate = sync_init;
                    break;
                }
                p += rxtimeslots;
                break;
            case sync_rxoffset_ok:
                if(psync->v2.cnttimeout) {
                    psync->v2.cnttimeout--;
                    if(*GETADDR(p + ADDRESS_SLOT) == LOOPBACK_SYNC_REG) {
                        if(*GETADDR(p + DATA_SLOT1) == LOOPBACK_SYNC_WORD) {
                            DBG_TRC("[%lx]sync_rxoffset_ok: sync ready\n", mcsptdm_linkrxirqcount());
                            /*--- nun noch schnell die Variablen uebernehmen, damit rechtzeitig gueltig ---*/
                            pcmreg_readfpgaregister(pmemshared, (short *)start, rxtimeslots);
                            pcmslotsync = 1;
                            return 0;
                        }
                    }
                } else {
                    psync->syncstate = sync_init;
                    break;
                }
                p += rxtimeslots;
                break;
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void sync_memset(unsigned short *p, unsigned int txtimeslots) {
    struct _slotsync *psync = &gRegSync;
    unsigned short *end = p + VOIP_FIFO_SIZE / sizeof(short) * txtimeslots; 
    while(p < end) {
        *GETADDR(p+0)  = LOOPBACK_SYNC_REG, \
        *GETADDR(p+1)  = 0x0;

        if(psync->syncstate >= sync_rxoffset_ok) {
            *GETADDR(p+2)  = LOOPBACK_SYNC_WORD;
        }  else {
            *GETADDR(p+2)  = 0x0;
        }
        *GETADDR(p+3)  = 0x0, \
        *GETADDR(p+4)  = 0x0, \
        *GETADDR(p+5)  = 0x0, \
        *GETADDR(p+6)  = 0x350, \
        *GETADDR(p+7)  = 0x350, \
        *GETADDR(p+8)  = 0x350, \
        *GETADDR(p+9)  = 0x350, \
        *GETADDR(p+10) = 0xFFFF, \
        *GETADDR(p+11) = 0x0, \
        *GETADDR(p+12) = 0x0, \
        *GETADDR(p+13) = 0x0, \
        *GETADDR(p+14) = 0x0, \
        p   += txtimeslots;
    }
}
/*--------------------------------------------------------------------------------*\
 * Rückgabewert: dma_reoffset fuer Tx
\*--------------------------------------------------------------------------------*/
static int pcmreg_preparesyncmode(void *p, unsigned int txtimeslots) {
    struct _slotsync *psync = &gRegSync;
    int ret = 0;

    if(psync->syncstate == sync_rxoffset_ok) {
        if(psync->txoffset++ > 20) {
            DBG_TRC("[%lx]txreslot\n", mcsptdm_linkrxirqcount());
            psync->txoffset = 0;
            ret = 1;
        }
    }
    FPGA_DMAOVERFLOWCHECK(p, txtimeslots);
    sync_memset(p, txtimeslots);
    FPGA_DMAOVERFLOWCHECK(p, txtimeslots);
    return ret;
}
/*--------------------------------------------------------------------------------*\
    Hack fuer IA332-Register: RNG-Frequenz messen
\*--------------------------------------------------------------------------------*/
static uint32 lfpgaset_ia_register(struct _regread *pregread, uint32 Value) {

    /*--- Value &= ~0x10000; ---*/
    if((Value & 0x80000UL) == 0) {
        pregread->RngState = 0;
        return Value;
    }
    switch(pregread->RngState) {
        case 0:
            /*--- Klingelfrequenz: 20 - 55 Hz: ---*/
            if((pregread->RngCount > (8 * 66))) {
                /*--- hier untere Frequenz auf 15 Hz begrenzen ---*/
                pregread->RngCount = 0;
                pregread->RngState = 1; /*--- Highlevel bis Flankenwechsel ignorieren ---*/
                Value &= ~0x80000UL;
                break;
                /*--- obere Frequenz ignorieren: ---*/
            }
            /*--- DBG_ERR("RNG: %d\n", pregread->RngCount);  ---*/
            break;
        case 1:
            Value &= ~0x80000UL;
            break;
    }
    return Value;
}
/*--- #define DEBUG_READREGISTER ---*/
/*--------------------------------------------------------------------------------*\
 * liest die Registerwerte aus dem Rx-DMA-Buffer
 * inklusive Spezialhack fuer IA332
\*--------------------------------------------------------------------------------*/
static void pcmreg_readfpgaregister(struct _pcmlink_dsp_mips *pmemshared, short *p, unsigned int rxtimeslots){
    struct _regread *pregread = &gRegRead;
    short *end = p + (rxtimeslots * VOIP_FIFO_SIZE) / sizeof(short);
    short *start = p;
    uint32 Value = 0,  ReadMaskValid = 0;
#if defined(DEBUG_READREGISTER)
    unsigned int offset = 0;
    uint32 old;
#endif/*--- #if 0 ---*/

    while(p < end) {
        /*--- Uebertrage die Registerinhalte ---*/
        register unsigned int addr_idx, data1;
        register uint32 data0;
        addr_idx  = *GETADDR(p + ADDRESS_SLOT) / 4,\
        data0     = (uint32)*GETADDR(p + DATA_SLOT0) << 16, \
        data1     = *GETADDR(p + DATA_SLOT1);
        if((addr_idx <= MAX_TDMREGISTER_ADDR / 4)){
#if defined(DEBUG_READREGISTER)
            old =  pmemshared->PCMRegister.Value[addr_idx];
#endif/*--- #if 0 ---*/
            if(addr_idx == (0x3C / 4)) {
                /*--- Hack fuer IA332-Register: falls mehrfach geschrieben, gesetzte Werte halten !  ---*/
                Value |= lfpgaset_ia_register(pregread, data0 | data1);
            } else {
                pmemshared->PCMRegister.Value[addr_idx] = data0 | data1;
            }
            ReadMaskValid |= (1UL << addr_idx);
#if defined(DEBUG_READREGISTER)
            if(old != (data0 | data1)) {
                DBG_TRC("register: (%lx - %x): %x %lx -> %lx %s\n", mcsptdm_linkrxirqcount(),
                                                              addr_idx * 4,
                                                              offset,
                                                              old,
                                                              pmemshared->PCMRegister.Value[addr_idx], 
                                                              ReadMaskValid & (1UL << addr_idx) ? "v" : ""
                                                              );
                offset++;
            }
#endif/*--- #if 0 ---*/
        } else {
            if(mcsptdm_linkrxirqcount() > 20) {
                DBG_ERR("<SLOT_FAILURE %ld(%lx):%x %x %x>", mcsptdm_linkrxirqcount(), p - start , *GETADDR(p + ADDRESS_SLOT), *GETADDR(p + DATA_SLOT0), *GETADDR(p + DATA_SLOT1));
                pmemshared->PCMRegister.SlotFailure = 1;   /*--- ein Weile nur aus ShadowValue bedienen/pruefen ob korrekt geschrieben ---*/ 
                mcsptdm_linkrxirqcountreset();
                return;
            }
        }
        pregread->RngCount++;
        p += rxtimeslots;
    }
    /*--- wir gehen strict davon aus, das alle Register empfangen wurden! ---*/
    pmemshared->PCMRegister.ReadMaskValid  = ReadMaskValid;
    /*--- Hack fuer IA332-Register: falls mehrfach geschrieben, gesetzte Werte halten!  ---*/
    pmemshared->PCMRegister.Value[0x3C / 4] = Value;
}
#endif/*--- #if defined(PCMBUS_ON_HOSTCPU) ---*/
