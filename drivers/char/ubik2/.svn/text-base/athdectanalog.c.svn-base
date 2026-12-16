/*--------------------------------------------------------------------------------*\
 * Vom Aufbau des PCM-Buses abhaengige Behandlung der Slots
 * Loesung ohne VOICE-DSP
 * OS-unabhaengig !
 * PCMBUS (16 Bit-Slots): 
 * <dect1><dect2><dect3><dect4><slic-pcma|free><ctrl>
 *
 * Export-Fkt. nur für fpga_link.c:
 *
 *   void fpgadata_init(struct _pcmlink_dsp_mips **pmemshared, struct _mcsptdm_definitions **pmcspdma, abmode);
 *   void fpgadata_exit(void);
 *   void fpgadata_restart(dmadescriptor_cnt);
 *   int fpgadata_synced(void);
 *   int fpgadata_handler(void);
 *  
 *       +------------+       +---------------+             +----------------+ 
 *  TDM  |tdm_link.c  |       | fpga_link.c   |-------------|                | 
 *       |   ODER     |  <->  |              | shared memory | pcmlink_ul.c  |  <-> PCMRouter
 *  McSP |mcsp_link.c |       |athdectanalog.c|-------------|                | 
 *       +------------+       +---------------+             +----------------+ 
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

#include "dectsync.h"
#include "pcma.h"

/*--- #define ATHEROS_CHECK_FIRMWARE ---*/
/*--- #define CHECK_DECTCTRL_SLOT ---*/

#if defined(PCMBUS_ON_HOSTCPU)
#define DBG_ERR(arg...)         PRINTK(arg)
/*--- #define DBG_TRC(arg...)         PRINTK(arg) ---*/
#define DBG_TRC(arg...)


#define MAX_ANALOG_CHAN         1  
#define MAX_BCHAN               1      /*--- Pots, Slics, Te, Nt ---*/
#define MAX_DCHAN               0      
#define MAX_DECT_CHAN           4      
#define MAX_CODEC_CHAN          (MAX_BCHAN + MAX_DCHAN + MAX_DECT_CHAN)
#define SLOT_FIRST_BCHAN        4      /*--- Slics ---*/

#define FPGA_DMAMEMCHECK   0
/*--- #define FPGA_DMAMEMCHECK   32        ---*//*--- cacheline-size ---*/
#if FPGA_DMAMEMCHECK != 0
#define FPGA_DMAMAGIC      0x12051972
#define FPGA_DMAOVERFLOWCHECK(buf, timeslots)    { \
                                         unsigned int *t = ((unsigned int *)buf + (VOIP_FIFO_SIZE * timeslots)/ sizeof(int));\
                                         if(*t != FPGA_DMAMAGIC) avm_DebugPrintf("ERROR DMA:Buff overflow: %p(%p) %x line: %d\n", buf, t, *t, __LINE__); \
                                      }
#else/*--- #if FPGA_DMAMEMCHECK != 0 ---*/
#define FPGA_DMAOVERFLOWCHECK(buf, timeslots)
#endif

#define VOIP_ELEMENTSIZE        1 /*--- 1= 16 Bit 2 = 32 Bit ---*/ 
#define _VOIP_TIMESLOTS      (MAX_DECT_CHAN+MAX_ANALOG_CHAN+1)

struct _tdmdata_priv {
    unsigned short FlatData[2][ALIGN_16((MAX_BCHAN * BKANAL_FIFOSIZE / 2) + (DKANAL_FIFOSIZE / 2 * MAX_DCHAN) + (MAX_DECT_CHAN * BKANAL_FIFOSIZE / 2))] __attribute__((aligned(ALIGN_16(1))));
    unsigned char MsgToMipsData[sizeof(struct _chan_message_dsptomips) + ((MAX_ANALOG_CHAN * sizeof(struct _chan_dtmf)))]__attribute__((aligned(ALIGN_16(1))));
    struct _pcmlink_dsp_mips FPGAMemShared __attribute__((aligned(ALIGN_16(1))));
    unsigned short CodecChanToTabIndex[MAX_CODEC_CHAN];
    volatile unsigned short txready;
    volatile unsigned short rxready;
    unsigned short loopback;
    unsigned short loopback_cnt;
    unsigned int SampleCount;
    unsigned int mask, val;
    void *DMABuffer;
} TDMPriv;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ulchan_codecchan Const_ulChanToCodecChan[32] = {
    {0xFF, 0, 0},	                                                       /*--- logic_chan_controlchan = 0, ---*/
    {0xFF, 0, 0},                                                          /*--- logic_chan_Messages, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_D_Kanal_TE, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_D_Kanal_NT, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_AnalogPOTS, ---*/
	{0x4, BKANAL_FIFOSIZE, BKANAL_FIFOSIZE * 0},                           /*--- logic_chan_AnalogAB1, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_AnalogAB2 ---*/ 
	{0xFF, 0, 0},                                                          /*--- logic_chan_AnalogAB3 ---*/ 
	{0xFF, 0, 0},                                                          /*--- logic_chan_B1_Kanal_TE, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_B2_Kanal_TE, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_B1_Kanal_NT, ---*/
	{0xFF, 0, 0},                                                          /*--- logic_chan_B2_Kanal_NT, ---*/
    {0x0, BKANAL_FIFOSIZE, BKANAL_FIFOSIZE * 1},                           /*--- logic_chan_DECT_Kanal_1 ---*/
    {0x1, BKANAL_FIFOSIZE, BKANAL_FIFOSIZE * 2},                           /*--- logic_chan_DECT_Kanal_2 ---*/
    {0x2, BKANAL_FIFOSIZE, BKANAL_FIFOSIZE * 3},                           /*--- logic_chan_DECT_Kanal_3 ---*/
    {0x3, BKANAL_FIFOSIZE, BKANAL_FIFOSIZE * 4},                           /*--- logic_chan_DECT_Kanal_4 ---*/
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
\*--------------------------------------------------------------------------------*/
static void dectreg_readfpgaregister(struct _pcmlink_dsp_mips *pmemshared, unsigned short *p, unsigned int rxtimeslots);
static void linear_memset(struct _tdmdata_priv *ptdmdata_priv, unsigned short *p);
static void lfpgactrl_slotinterleave(struct _pcmlink_dsp_mips *pmem, unsigned int CodecChan, unsigned short *DestSlot, unsigned short *Src);
static void lfpgactrl_interleaveall(struct _tdmdata_priv *ptdm, unsigned short *TxDMABuffer);
static void lfpgactrl_slotdeinterleave(struct _pcmlink_dsp_mips *pmem, unsigned int CodecChan, unsigned short *Dest, unsigned short *SrcSlot);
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
/*--------------------------------------------------------------------------------*\
 * nach dem Starten gibt es ab und an immer noch Slotverrutscher
\*--------------------------------------------------------------------------------*/
void slot_workarround(struct _tdmdata_priv *ptdmdata_priv) {
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    struct _fpga_register *pfpga_reg = &pmemshared->PCMRegister;

    if((ptdmdata_priv->loopback == 0) && pfpga_reg->Value[0x30 / sizeof(uint32)]) {
        if(ptdmdata_priv->loopback_cnt) {
            ptdmdata_priv->loopback_cnt--;
        }
        if(ptdmdata_priv->loopback_cnt == 0) {
            DBG_ERR("[pcmlink]error: workarround: strange ctrl-slot-value %x -> resync\n", pfpga_reg->Value[0x30 / sizeof(uint32)]);
            dectsync_init(0);
        }
    }
}
/*-------------------------------------------------------------------------------------*\
 * nur für Rx-DMA: empfangene Daten bearbeiten
 * Returnwert_ > 0 DMA-Verschiebwert
 *             < 0 fataler Fehler
 *            == 0 normaler Betrieb
\*-------------------------------------------------------------------------------------*/
static int PutRxDMA(void *_ptdmdata_ctrl, void *p) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    unsigned int timeslots = pmemshared->TimeSlots;

    if(dectsync_synced() == 0) {
        /*--------------------------------------------------------------------------------*\
         * Slotverutscher reparieren
        \*--------------------------------------------------------------------------------*/
        return dectsync_checksyncmode(pmemshared, p);
    }
#if defined(ATHEROS_CHECK_FIRMWARE)
    {
        static unsigned short count; 
        static int error, error2;
        static unsigned short cnt;
        short *end = p + VOIP_FIFO_SIZE / sizeof(short) * pmemshared->TimeSlots; 
        short *_p = p;
        if(count++ >= 1250) {
            count = 0;
            PRINTK("[rx:%lx %p error=%d/%d]%15B\n", mcsptdm_linkrxirqcount(), p, error, error2, p);
            error = 0;
            error2 = 0;
        }
        while(_p < end) {
            if(*GETADDR(_p + 5) == 0x8123) {
                if(*GETADDR(_p + 0) != (cnt)) {
                    if(error == 100) {
                        PRINTK("[%d][%x][%x %x] %p: %15B\n", pmemshared->TimeSlots, _p - (short *)p, *GETADDR(_p + 0), cnt, p, p);
                    }
                    error++;
                }
                cnt = *GETADDR(_p + 0) + 3;
            } else {
                error2++;
            }
            _p += pmemshared->TimeSlots;
        }
        memset(p, 0x0, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
        dma_cache_wback((unsigned int)p, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
        return 0;
    }
#endif/*--- #if defined(ATHEROS_CHECK_FIRMWARE) ---*/
    FPGA_DMAOVERFLOWCHECK(p, timeslots);
    lfpgactrl_deinterleaveall(ptdmdata_priv, p);
    dectreg_readfpgaregister(pmemshared, p, timeslots);
    slot_workarround(ptdmdata_priv);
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
    dma_cache_inv((unsigned int)(Buffer), pmemshared->TimeSlots * VOIP_FIFO_SIZE); 
    /*--- memset(Buffer, 0x34, pmemshared->TimeSlots * VOIP_FIFO_SIZE); ---*/
    /*--- dma_cache_wback_inv((unsigned int)(Buffer), pmemshared->TimeSlots * VOIP_FIFO_SIZE);  ---*/
    FPGA_DMAOVERFLOWCHECK(Buffer, pmemshared->TimeSlots);
    return Buffer;
}
/*-------------------------------------------------------------------------------------*\
 * Nur fuer Tx-DMA relevant gebe Buffer frei
\*-------------------------------------------------------------------------------------*/
static int FreeTxDMA(void *_ptdmdata_ctrl, void *FreeBuffer) {
    struct _tdmdata_priv *ptdmdata_priv = (struct _tdmdata_priv *)_ptdmdata_ctrl;
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    int ret = 0;
    FPGA_DMAOVERFLOWCHECK(FreeBuffer, pmemshared->TimeSlots);

    if(dectsync_synced() == 0) {
        ptdmdata_priv->loopback_cnt = 125;
        ret = dectsync_preparesyncmode(FreeBuffer, pmemshared->TimeSlots);
    } else {
        linear_memset(ptdmdata_priv, FreeBuffer);
    }
#if defined(ATHEROS_CHECK_FIRMWARE)
    if(dectsync_synced()) {
        static int count;
        short *p = FreeBuffer;
        short *end = p + VOIP_FIFO_SIZE / sizeof(short) * pmemshared->TimeSlots; 
        static unsigned short cnt;
        while(p < end) {
            *GETADDR_ATH_TX(p + 0) = cnt, \
            *GETADDR_ATH_TX(p + 1) = 0xaabb, \
            *GETADDR_ATH_TX(p + 2) = 0xccdd, \
            *GETADDR_ATH_TX(p + 3) = 0xeeff, \
            *GETADDR_ATH_TX(p + 4) = 0x8abc, \
            *GETADDR_ATH_TX(p + 5) = 0x8123;
            p += pmemshared->TimeSlots;
            cnt += 3;
        }
        if(count++ >= 1250) {
            count = 0;
            p = FreeBuffer;
            PRINTK("[tx: %lx %p]%15B\n", mcsptdm_linkrxirqcount(), p, p);
        }
        dma_cache_wback((unsigned int)FreeBuffer, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
        return 0;
    }
#endif
#if defined(CHECK_DECTCTRL_SLOT)
    {
        static int count;
        if(count++ >= 1250) {
            count = 0;
            PRINTK("[tx: %lx %p]%15B\n", mcsptdm_linkrxirqcount(), FreeBuffer, FreeBuffer);
        }
    }
#endif
    FPGA_DMAOVERFLOWCHECK(FreeBuffer, pmemshared->TimeSlots);
    dma_cache_wback((unsigned int)FreeBuffer, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
    return ret;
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
    lfpgactrl_interleaveall(ptdmdata_priv, Buffer);
    FPGA_DMAOVERFLOWCHECK(Buffer, pmemshared->TimeSlots);
    dma_cache_wback((unsigned int)Buffer, pmemshared->TimeSlots * VOIP_FIFO_SIZE);
    ptdmdata_priv->txready = 1;
    return Buffer;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_init(struct _pcmlink_dsp_mips **pmemshared, struct _mcsptdm_definitions **pmcspdma, unsigned int abmode){
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    unsigned char *buf;
    unsigned int i, ii;

    memset(ptdmdata_priv, 0, sizeof(struct _tdmdata_priv));
    *pmemshared = &ptdmdata_priv->FPGAMemShared;
    *pmcspdma   = &mcspdma;

    memset(&ptdmdata_priv->FPGAMemShared, 0, sizeof(ptdmdata_priv->FPGAMemShared));
    ptdmdata_priv->FPGAMemShared.TimeSlots                = VOIP_TIMESLOTS(_VOIP_TIMESLOTS, VOIP_ELEMENTSIZE); /*--- sagt dem TDM-DMA, wieviel 16 Bit-Slots  verwendet werden ---*/
    ptdmdata_priv->FPGAMemShared.UlChanToCodecChan        = Const_ulChanToCodecChan;

    /*--- alle zu exportierenden Pointer sind per attribute auf Cachelinesize aligned! ---*/
    ptdmdata_priv->FPGAMemShared.MsgToMipsData            = (void *)ptdmdata_priv->MsgToMipsData;
    ptdmdata_priv->FPGAMemShared.TxData                   = (void *)ptdmdata_priv->FlatData[0];
    ptdmdata_priv->FPGAMemShared.RxData                   = (void *)ptdmdata_priv->FlatData[1];

    buf = (void *) ALIGN_16(Os_Allocdmabuffer((ALIGN_16(ptdmdata_priv->FPGAMemShared.TimeSlots * VOIP_FIFO_SIZE + FPGA_DMAMEMCHECK) * 4)));
    if(buf == NULL) {
        PANIC("[pcmlink]Can't alloc DMA-Buffer\n");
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
    ptdmdata_priv->FPGAMemShared.SupportFlag = PCMBUS_SUPPORTFLAG(0, 0, MAX_CODEC_CHAN, 0, 0 , MAX_DECT_CHAN, 
                                               (abmode & 1) ? MAX_ANALOG_CHAN : 0 , 0, 0, 0);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_status(char *prefix){
    char buf[128];
    printk(KERN_ERR"%s%s", prefix ? prefix : "", dectsync_status(buf, sizeof(buf)));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int fpgadata_synced(void) {
    return dectsync_synced();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lfpgactrl_slotdeinterleave(struct _pcmlink_dsp_mips *pmem, unsigned int CodecChan, unsigned short *Dest, unsigned short *SrcSlot) {
    register unsigned int timeslots = pmem->TimeSlots;
    unsigned short *End = Dest + (VOIP_FIFO_SIZE / sizeof(short));
#if defined(CHECK_DECTCTRL_SLOT)
    {
        static int count;
        if(count++ > 1250) {
            unsigned short *s = SrcSlot;
            printk("rx %p: %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x\n", SrcSlot, s[0],s[1],s[2],s[3],s[4],s[5],s[6],s[7],s[8], s[9], s[10], s[11], s[12], s[13], s[14]);
            count = 0;
        }
    }
#endif
    if(CodecChan == SLOT_FIRST_BCHAN) {
        /*--- G711 ---*/
        while(Dest < End){
            unsigned short pcmaval = *GETADDR(SrcSlot) & 0xFF;
            *Dest++ = convpcm_8to16[pcmaval];
            SrcSlot += timeslots; 
        }
        return;
    }
    while(Dest < End) {
        *Dest++ = *GETADDR(SrcSlot);
        SrcSlot += timeslots; 
    }
#if defined(CHECK_DECTCTRL_SLOT)
    if(CodecChan == 0) {
        unsigned short *p = End - VOIP_FIFO_SIZE / sizeof(short);
        int flag = 0;
        while(p < End) {
            if(*p != 0xFFFF && *p != 0) flag++;
            if(flag == 1) printk("\n[rx:%lx][%04x ", mcsptdm_linkrxirqcount(), *p);
            else if(flag)  printk("%04x ", *p);
            p++;
            if(flag && *p == 0xFFFF){
                break;
            }
        }
        if(flag) printk("]\n");
    }
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lfpgactrl_slotinterleave(struct _pcmlink_dsp_mips *pmem, unsigned int CodecChan, unsigned short *DestSlot, unsigned short *Src) {
    register unsigned int timeslots = pmem->TimeSlots;
    unsigned short *End;

    End = Src + VOIP_FIFO_SIZE / sizeof(short);
    if(CodecChan == SLOT_FIRST_BCHAN) {
        while(Src < End) {
            unsigned short pcmaval = pcm4ALaw(*Src);
            *GETADDR(DestSlot) = pcmaval;
            Src++, DestSlot += timeslots;
        }
        return;
    }
#if defined(CHECK_DECTCTRL_SLOT) 
    if(CodecChan == 0) {
        unsigned short *p = Src;
        int flag = 0;
        /*--- printk("<addr=%p>", Src); ---*/
        while(p < End) {
            if(*p != 0xFFFF && *p != 0) flag++;
            if(flag == 1) printk("\n[tx:%lx][%04x ", mcsptdm_linkrxirqcount(), *p);
            else if(flag)  printk("%04x ", *p);
            p++;
            if(flag && *p == 0xFFFF){
                break;
            }
        }
        if(flag) printk("]\n");
    }
#endif
    while(Src < End) {
        *GETADDR_ATH_TX(DestSlot) = *Src;
        Src++, DestSlot += timeslots;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lfpgactrl_interleaveall(struct _tdmdata_priv *ptdm, unsigned short *TxDMABuffer) {
    struct _pcmlink_dsp_mips *pmem = &ptdm->FPGAMemShared;
    unsigned int CodecChan;
    uint32 CodecChanMask = pmem->TxReadyChan & pmem->TxOpenMask; /*--- folgende Fifo-Buffer noch zu fuellen ---*/
    unsigned short *ptx = (short *)pmem->TxData;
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
            lfpgactrl_slotinterleave(pmem, CodecChan,
                                   TxDMABuffer + CodecChan, ptx + (Const_ulChanToCodecChan[TabIndex].fifo_index / sizeof(short)));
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
    unsigned short *prx = (unsigned short *)pmem->RxData;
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
           lfpgactrl_slotdeinterleave(pmem, CodecChan,
                                     (prx + (Const_ulChanToCodecChan[TabIndex].fifo_index / sizeof(short))),
                                     RxDMABuffer + CodecChan);
       }
       CodecChanMask = CodecChanMask >> 1;
       CodecChan++;
    }
    pmem->RxReadyChan = pmem->RxOpenMask; 
}
/*--------------------------------------------------------------------------------*\
 * Bit0-Bit3: like GPIO_OUT (Bit4-Bit7)
 * Bit4:      Slic1_En aus GLOBAL_MISC  
 * wenn Loopback gesetzt: nehme Loopbackwert (verodert mit 0x8000)
\*--------------------------------------------------------------------------------*/
static inline unsigned short build_slic_ctrl(struct _fpga_register *pfpga_reg, unsigned short loopback) {
    unsigned short slic_ctrl;
    if(loopback) { /*--- LOOPBACK ---*/
        slic_ctrl = ((loopback) | 0x8000);
    } else {
        slic_ctrl = ((unsigned short)(pfpga_reg->Value[0x48 >> 2] >> 4) & 0xF); /*--- GPIO_OUT ---*/
        if(pfpga_reg->Value[0x2C >> 2] & (0x1UL << 17)) { /*--- GLOBAL_MISC ---*/
            slic_ctrl |= 0x1 << 4; /*--- slic1_RingVoltEn ---*/
        }            
    }
    return slic_ctrl;
}
/*--------------------------------------------------------------------------------*\
 * Anzahl der Descriporen wird benoetigt um zu ermittlen, wann sich ein dma-reoffset auswirkt
\*--------------------------------------------------------------------------------*/
void fpgadata_restart(unsigned int dmadescriptor_cnt) {
    dectsync_init(dmadescriptor_cnt);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fpgadata_mask(unsigned int mask, unsigned int val){
    struct _tdmdata_priv *ptdmdata_priv = &TDMPriv;
    ptdmdata_priv->mask = (mask == -1) ? 0 : mask;
    ptdmdata_priv->val  = val;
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
    static unsigned int reg_count, old;
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
    struct _pcmlink_dsp_mips *pmemshared = &ptdmdata_priv->FPGAMemShared;
    unsigned short addr_idx;
    uint32 ReadMaskValid = 0;
    unsigned int timeslots = pmemshared->TimeSlots;
    unsigned short *end = p + VOIP_FIFO_SIZE / sizeof(short) * timeslots; 
    register unsigned int offset = 0, Timediff;
    struct _fpga_register *pfpga_reg = &pmemshared->PCMRegister;
    unsigned int queue_valid = fpgareg_queue_contents(pfpga_reg);
    unsigned short slic_ctrl;
    uint32 data;

    slic_ctrl = build_slic_ctrl(pfpga_reg, ptdmdata_priv->loopback);
    while(p < end) {
#if defined(DEBUG_WRITEREGISTER)
        reg_count++;
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
        ptdmdata_priv->SampleCount++;

        *GETADDR_ATH_TX(p + 0) = 0x0, \
        *GETADDR_ATH_TX(p + 1) = 0xFEFE, \
        *GETADDR_ATH_TX(p + 2) = 0xFEFE, \
        *GETADDR_ATH_TX(p + 3) = 0xFEFE, \
        *GETADDR_ATH_TX(p + 4) = 0x0055;

        if(ptdmdata_priv->mask) {
            if(ptdmdata_priv->mask & 0x01) *GETADDR_ATH_TX(p+0) = ptdmdata_priv->val;
            if(ptdmdata_priv->mask & 0x02) *GETADDR_ATH_TX(p+1) = ptdmdata_priv->val;
            if(ptdmdata_priv->mask & 0x04) *GETADDR_ATH_TX(p+2) = ptdmdata_priv->val;
            if(ptdmdata_priv->mask & 0x08) *GETADDR_ATH_TX(p+3) = ptdmdata_priv->val;
            if(ptdmdata_priv->mask & 0x10) *GETADDR_ATH_TX(p+4) = ptdmdata_priv->val;
            if(ptdmdata_priv->mask & 0x20) slic_ctrl            = ptdmdata_priv->val;
        }
        if(queue_valid == 0) {
            *GETADDR_ATH_TX(p + CTRL_SLOT) = slic_ctrl;
            p   += timeslots; 
            offset++;
            continue;
        }
        Timediff = fpgareg_queue_peektimediff(pfpga_reg);
        if((Timediff * 8) > ptdmdata_priv->SampleCount) {    /*--- 8 Sample pro Msec, TimeDiff in Msec ---*/
            *GETADDR_ATH_TX(p + CTRL_SLOT) = slic_ctrl;
            p   += timeslots; 
            offset++;
            continue;
        }
        data = fpgareg_queue_read(pfpga_reg, &addr_idx);
        switch(addr_idx) {
            case (0x2C >> 2): /*--- GLOBAL_MISC ---*/
            case (0x40 >> 2): /*--- GPIO_DIR ---*/
            case (0x48 >> 2): /*--- GPIO_OUT ---*/
                pfpga_reg->Value[addr_idx] = data;
                slic_ctrl = build_slic_ctrl(pfpga_reg, ptdmdata_priv->loopback);
                ReadMaskValid |= 1UL << addr_idx;
                break;
            case (0x30 >> 2): /*--- Loopback ---*/
                ptdmdata_priv->loopback_cnt = 5;
                ptdmdata_priv->loopback = (unsigned short)data;
                slic_ctrl = build_slic_ctrl(pfpga_reg, ptdmdata_priv->loopback);
                break;
        }
        *GETADDR_ATH_TX(p + CTRL_SLOT) = slic_ctrl;
#if defined(DEBUG_WRITEREGISTER)
        if(slic_ctrl != old) {
            DBG_TRC("[%u] new after %u msec: set ctrl-slot: %x -> %x\n", mcsptdm_linkrxirqcount(), reg_count / 64, old, slic_ctrl);
            old = slic_ctrl;
            reg_count = 0;
        }
#endif/*--- #if defined(DEBUG_WRITEREGISTER) ---*/
        ptdmdata_priv->SampleCount = 0;   /*--- SampleCount reseten ---*/
        queue_valid = fpgareg_queue_contents(pfpga_reg);
        p   += timeslots;
    }
    pfpga_reg->ReadMaskValid |= ReadMaskValid;
}
/*--- #define DEBUG_READREGISTER ---*/
/*--------------------------------------------------------------------------------*\
 * liest die Registerwerte aus dem Rx-DMA-Buffer
\*--------------------------------------------------------------------------------*/
void dectreg_readfpgaregister(struct _pcmlink_dsp_mips *pmemshared, unsigned short *p, unsigned int timeslots){
    struct _fpga_register *pfpga_reg = &pmemshared->PCMRegister;
    unsigned short *end = p + (timeslots * VOIP_FIFO_SIZE) / sizeof(short);
    uint32 ReadMaskValid = 0;
#if defined(DEBUG_READREGISTER)
    unsigned short *_p = p;
    int flag = 0;
    static uint32 old;
#endif/*--- #if 0 ---*/

    while(p < end) {
        /*--- Uebertrage GPIO_IN Registerinhalt ---*/
        if((*GETADDR(p + CTRL_SLOT) & 0x8000) == 0) {
#if defined(DEBUG_READREGISTER)
            if(old !=  *GETADDR(p + CTRL_SLOT)) {
                if(flag == 0) DBG_ERR("[%u][%u]read ctrl-slot: %x -> %x\n", mcsptdm_linkrxirqcount(), (p - _p) / sizeof(short), old, *GETADDR(p + CTRL_SLOT));
                old = *GETADDR(p + CTRL_SLOT);
                flag++;
            }
#endif/*--- #if defined(DEBUG_READREGISTER) ---*/
            pfpga_reg->Value[0x44 / sizeof(uint32)] = (*GETADDR(p + CTRL_SLOT) << 4) | 0x8;  /*--- GPIO_IN - POTS-RX- wegen Timeout setzen ---*/
            ReadMaskValid |= (1UL << (0x44 / sizeof(uint32)));
            pfpga_reg->Value[0x30 / sizeof(uint32)] = 0;
            ReadMaskValid |= (1UL << (0x30 / sizeof(uint32)));
        } else {
            pfpga_reg->Value[0x30 / sizeof(uint32)] = *GETADDR(p + CTRL_SLOT);
            ReadMaskValid |= (1UL << (0x30 / sizeof(uint32)));
        }
        p += timeslots;
    }
    pfpga_reg->ReadMaskValid |= ReadMaskValid;
}
#endif/*--- #if defined(PCMBUS_ON_HOSTCPU) ---*/
