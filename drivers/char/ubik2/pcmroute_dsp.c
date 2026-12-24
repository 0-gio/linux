/*--------------------------------------------------------------------------------*\
 * die PCMRouter-Loesung auf dem C62-DSP
 *
 * nie umgesetzt: -> obsolet!!!!!
 *
\*--------------------------------------------------------------------------------*/
#include "pcmroute.h"
#include "pcmroute_intern.h"
#include "pcmroute_dsphw.h"
#include "mcsptdm_link.h"
#include "mcsptdm_os.h"

#include "svnversion.h"

/*--- #define DEBUG_PCMROUTE_DSP ---*/

#if defined(DEBUG_PCMROUTE_DSP)
#define DBG_TRC     DBG_ERR
#else/*--- #if defined(DEBUG_PCMROUTE_DSP) ---*/
#define DBG_TRC(a)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_DSP) ---*/

static __far struct _dspctrl DSP_Ctrl;
#if !defined(MAINTEST)
/*--------------------------------------------------------------------------------*\
 * Struktur fuer mcsptdm_linkinit(...)
\*--------------------------------------------------------------------------------*/
static struct _mcsptdm_definitions mcspdma = {
    &DSP_Ctrl,
    VOIP_ELEMENTNMB,     /*--- Anzahl der Elemente pro DMA ---*/   
    VOIP_ELEMENTSIZE,    /*--- DMA: 0: 32 Bit, 1: 16 Bit, 2: 8 Bit ---*/  
    VOIP_ELEMENTFRM,      /*--- Elemente pro Framesync ---*/       
    AllocRxDMA,          /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
    PutRxDMA,            /*--- Rx Buffer steht zur Verfügung ---*/
    GetTxDMA,            /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
    FreeTxDMA,           /*--- Tx Buffer steht wieder zur Verfügung ---*/
};
#endif/*--- #if !defined(MAINTEST) ---*/

/*-------------------------------------------------------------------------------------*\
 * Aufruf aus DSL-Part fuer Mailbox-Msg
\*-------------------------------------------------------------------------------------*/
void UBIK2_Cmd(unsigned char tag, unsigned char param1, unsigned char param2){
    switch (tag) {
        case 0: 
            /*--- UBIK2McBSP_Init((unsigned char *)UBIK2_Buf, sizeof(UBIK2_Buf));  ---*/
            break;
        case 1:
            /*--- UBIK2McBSP_Exit(); ---*/
            break;
        case 2:
            /*--- UBIK2McBSP_Activate(); ---*/
            break;
        case 3:
            /*--- UBIK2McBSP_Deactivate(); ---*/
            break;
        case 9:
            /*--- UBIK2McBSP_Reactivate();  ---*/
            break;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline unsigned short l_pcmroute_allocrxmem(struct _pcmroute_memshared *pmc, unsigned short size) {
    unsigned short offset;
    assert(size);
    if((pmc->rx_offset + size) >  sizeof(pmc->rxbuffer)) {
        DBG_ERR(("[dsp]l_pcmroute_allocrxmem: cant alloc %d (max=%lx)\n", size, sizeof(pmc->rxbuffer)));
        return 0;
    }
    /*--- if(pmc->rx_offset == 0) pmc->rx_offset +=2; ---*/
    offset = pmc->rx_offset;
    pmc->rx_offset += size;
    DBG_TRC(("[dsp]l_pcmroute_allocrxmem: %x offset=%x (max=%lx)\n", size, pmc->rx_offset, sizeof(pmc->rxbuffer)));
    return offset;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline unsigned short l_pcmroute_alloctxmem(struct _pcmroute_memshared *pmc, unsigned short size) {
    unsigned short offset;
    assert(size);
    if((pmc->tx_offset + size) >  sizeof(pmc->txbuffer)) {
        DBG_ERR(("[dsp]l_pcmroute_alloctxmem: can't alloc % d(max=%lx)\n", size, sizeof(pmc->txbuffer)));
        return 0;
    }
    /*--- if(pmc->tx_offset == 0) pmc->tx_offset +=2; ---*/
    offset = pmc->tx_offset;
    pmc->tx_offset += size;
    DBG_TRC(("[dsp]l_pcmroute_alloctxmem: %x offset=%x (max=%lx)\n", size, pmc->tx_offset,  sizeof(pmc->txbuffer)));
    return offset;
}
/*--------------------------------------------------------------------------------*\
    Callback zum Abholen Daten von Blockebene
\*--------------------------------------------------------------------------------*/
unsigned short pcmroute_rxget_multislot(unsigned char slot_idx, uint32 RefChan, unsigned char **buf) {
    unsigned int i;
    struct _pcmroute_memshared *pmc         = DSP_Ctrl.SharedMemory;
    struct _pcmrouter_rxbuffer_multislot *prx_multislot = pmc->rx_multislot;
    struct _slotentry_priv *pslot;
    DBG_TRC(("[dsp]pcmroute_rxget_multislot: %x RefChan=%d\n", slot_idx, RefChan));
    for(i = 0; i < MULTI_SLOT_ENTRIES(pmc); i++)  {
        if((RefChan == prx_multislot->RefChan) && (slot_idx == prx_multislot->slot_idx)) {
            break;
        }
        prx_multislot++;
    }
    if(i == MULTI_SLOT_ENTRIES(pmc)) {
        prx_multislot = pmc->rx_multislot;
        for(i = 0; i < MULTI_SLOT_ENTRIES(pmc); i++)  {
            if(prx_multislot->slot_idx == PCMROUTE_NO_HANDLE) {
                /*--- unbenutzter Eintrag: initialisieren ---*/
                DBG_TRC(("[dsp]pcmroute_rxget_multislot[%d]: %x RefChan=%d new entry\n",i, slot_idx, RefChan));
                prx_multislot->RefChan     = RefChan;
                prx_multislot->slot_idx    = slot_idx;
                pslot                      = pmc->SlotTab + slot_idx;
                prx_multislot->demandsize  = pcmroute_getlenbycodecparam(pslot->rxCodecParam, NULL, NULL); /*--- wird vom Router gesetzt, auf 0 wenn "gefuellt" vom Kernel ---*/
                return 0;
            }
            prx_multislot++;
        }
        DBG_ERR(("[dsp]pcmroute_rxget_multislot: can't alloc entry\n"));
        return 0;
    }
    if(prx_multislot->demandsize) {
        DBG_ERR(("<MULTISLOT-XDU: %d>", slot_idx));
        DSP_Ctrl.DSP_XDUMask |= 1 << slot_idx;
    }
    DBG_TRC(("[dsp]pcmroute_rxget_multislot: %x offset=%x RefChan=%d len=%d\n", slot_idx, prx_multislot->offset, RefChan, prx_multislot->actsize));
    *buf = pmc->rxbuffer + prx_multislot->offset;
    pslot                      = pmc->SlotTab + slot_idx;
    prx_multislot->demandsize  = pcmroute_getlenbycodecparam(pslot->rxCodecParam, NULL, NULL); /*--- wird vom Router gesetzt, auf 0 wenn "gefuellt" vom Kernel ---*/
    return prx_multislot->actsize;   /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
}
/*--------------------------------------------------------------------------------*\
 *    Callback zum Freigeben der Daten von der Blockebene 
\*--------------------------------------------------------------------------------*/
void pcmroute_rxfree_multislot(unsigned char slot_idx, uint32 RefChan) {
    unsigned int i = 0;
    unsigned short size;
    struct _pcmroute_memshared *pmc                     = DSP_Ctrl.SharedMemory;
    struct _pcmrouter_rxbuffer_multislot *prx_multislot = pmc->rx_multislot;
    struct _slotentry_priv *pslot                       = pmc->SlotTab + slot_idx;
    assert(slot_idx != PCMROUTE_NO_HANDLE);

    do {
        for(; i < MULTI_SLOT_ENTRIES(pmc); i++)  {
            if((slot_idx == prx_multislot->slot_idx)) {
                break;
            }
            prx_multislot++;
        }
        if(i == MULTI_SLOT_ENTRIES(pmc)) {
            /*--- DBG_ERR(("[dsp]pcmroute_rxfree_multislot: %x not found\n", slot_idx)); ---*/
            return;
        }
        size = pcmroute_getlenbycodecparam(pslot->rxCodecParam, NULL, NULL);
        prx_multislot->offset = l_pcmroute_allocrxmem(pmc, size);
        if(prx_multislot->offset) {
            prx_multislot->actsize    = 0;    /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
        }
        DBG_TRC(("[dsp]pcmroute_rxfree_multislot[%d]: %x offset=%x RefChan=%d\n", i, prx_multislot->slot_idx, prx_multislot->offset, prx_multislot->RefChan));
        prx_multislot++, i++;
        /*--- alle Eintraege durchgehen, wenn "echtes rxfree" ---*/
    } while(slot_idx == RefChan); 
}
/*--------------------------------------------------------------------------------*\
    Callback zum Abholen von Daten von der Blockebene
\*--------------------------------------------------------------------------------*/
unsigned short pcmroute_rxget_blk(unsigned char slot_idx, uint32 RefChan, unsigned char **buf) {
    struct _pcmroute_memshared *pmc         = DSP_Ctrl.SharedMemory;
    struct _pcmrouter_rxbuffer_blk *prx_blk = pmc->rx_blk + slot_idx;
    assert(slot_idx != PCMROUTE_NO_HANDLE);

    if(prx_blk->demandsize) {
        DBG_ERR(("<XDU: %d>", slot_idx));
        DSP_Ctrl.DSP_XDUMask |= 1 << slot_idx;
    }
    *buf = pmc->rxbuffer + prx_blk->offset;
    DBG_TRC(("[dsp]pcmroute_rxget_blk: %x RefChan=%d len=%d, %x %x %x %x\n", slot_idx, RefChan,  prx_blk->actsize, 
                                                                      (*buf)[0], (*buf)[1], (*buf)[2], (*buf)[3]));
    return prx_blk->actsize;   /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
}
/*--------------------------------------------------------------------------------*\
 *    Callback zum Freigeben der Daten von der Blockebene 
\*--------------------------------------------------------------------------------*/
void pcmroute_rxfree_blk(unsigned char slot_idx, uint32 RefChan){
    unsigned short size;
    struct _pcmroute_memshared *pmc         = DSP_Ctrl.SharedMemory;
    struct _slotentry_priv *pslot           = pmc->SlotTab + slot_idx;
    struct _pcmrouter_rxbuffer_blk *prx_blk = pmc->rx_blk + slot_idx;
    assert(slot_idx != PCMROUTE_NO_HANDLE);

   DBG_TRC(("[dsp]pcmroute_rxfree_blk: %x RefChan=%d\n", slot_idx, RefChan));

    if((pslot->rxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP) {
        size = DKANAL_FIFOSIZE; /*--- implizites Wissen ! ---*/
    } else {
        size = pcmroute_getlenbycodecparam(pslot->rxCodecParam, NULL, NULL);
    }
    prx_blk->offset = l_pcmroute_allocrxmem(pmc, size);
    if(prx_blk->offset) {
        prx_blk->actsize    = 0;    /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
        prx_blk->demandsize = size; /*--- wird vom Router gesetzt, auf 0 wenn "gefuellt" vom Kernel ---*/
    }
}
/*--------------------------------------------------------------------------------*\
 * FPGA-Seite: ein Buffer ausreichend
\*--------------------------------------------------------------------------------*/
unsigned char *pcmroute_txalloc_fpga(unsigned char slot_idx) {
    struct _dspctrl *pdspctrl = &DSP_Ctrl;
    DBG_TRC(("[dsp]pcmroute_txalloc_fpga: %x\n", slot_idx));
    return pdspctrl->fpga_txbuffer;
}
/*--------------------------------------------------------------------------------*\
 * Nun noch an die richtige Stelle interleaven
\*--------------------------------------------------------------------------------*/
void pcmroute_txput_fpga(unsigned char slot_idx, uint32 RefChan, unsigned short len) {
    struct _dspctrl *pdspctrl = &DSP_Ctrl;
    short *act_dmatxbuf = (short *)pdspctrl->TxDMABuffer.DMASlots[pdspctrl->TxDMABuffer.ActReloadIndex];
    DBG_TRC(("[dsp]pcmroute_txput_fpga: %x len=%d %x %x %x %x\n", slot_idx, len,
                pdspctrl->fpga_txbuffer[0], pdspctrl->fpga_txbuffer[1], pdspctrl->fpga_txbuffer[2], pdspctrl->fpga_txbuffer[3]));
    FPGA_SlotInterleave(pdspctrl, act_dmatxbuf + RefChan, pdspctrl->fpga_txbuffer, RefChan);
}
/*--------------------------------------------------------------------------------*\
    Callback zum Abholen der Daten vom PCM-Bus
\*--------------------------------------------------------------------------------*/
unsigned short pcmroute_rxget_fpga(unsigned char slot_idx, uint32 FPGA_Chan, unsigned char **buf) {
   struct _dspctrl *pdspctrl = &DSP_Ctrl;
   DBG_TRC(("[dsp]pcmroute_rxget_fpga: %x FPGA_Chan=%d\n", slot_idx, FPGA_Chan));
   *buf = pdspctrl->fpga_rxbuffer[FPGA_Chan].rxbuf;
   if(pdspctrl->fpga_rxbuffer[FPGA_Chan].deinterleaved == 0) {
       short *act_dmarxbuf =  (short *)pdspctrl->RxDMABuffer.DMASlots[pdspctrl->RxDMABuffer.ActReloadIndex];
       FPGA_SlotDeInterleave(pdspctrl, (signed short *)pdspctrl->fpga_rxbuffer[FPGA_Chan].rxbuf, 
                             (signed short *)act_dmarxbuf + FPGA_Chan, FPGA_Chan);
       pdspctrl->fpga_rxbuffer[FPGA_Chan].deinterleaved = 1;
    }
    return FIFOSIZE_FROM_CHAN(FPGA_Chan);
}
/*--------------------------------------------------------------------------------*\
 *    Callback zum Freigeben der Daten vom PCM-Bus 
\*--------------------------------------------------------------------------------*/
void pcmroute_rxfree_fpga(unsigned char slot_idx, uint32 FPGA_Chan){
   struct _dspctrl *pdspctrl = &DSP_Ctrl;
   DBG_TRC(("[dsp]pcmroute_rxfree_fpga: %x FPGA_Chan=%d\n", slot_idx, FPGA_Chan));
   pdspctrl->fpga_rxbuffer[FPGA_Chan].deinterleaved = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *pcmroute_txalloc_blk(unsigned char slot_idx) {
    unsigned short size;
    struct _pcmroute_memshared *pmc         = DSP_Ctrl.SharedMemory;
    struct _slotentry_priv *pslot           = pmc->SlotTab + slot_idx;
    struct _pcmrouter_txbuffer_blk *ptx_blk = pmc->tx_blk + slot_idx;
    assert(slot_idx != PCMROUTE_NO_HANDLE);

    DBG_TRC(("[dsp]pcmroute_txalloc_blk: %x\n", slot_idx));
    if(ptx_blk->actsize) {     /*--- wird vom Router gesetzt, auf 0 bei Freigabe vom Kernel ---*/
        DBG_ERR(("<OVR: %d>", slot_idx));
        DSP_Ctrl.MIPS_OVRMask |= 1 << slot_idx;
    }
    if((pslot->txCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP) {
        size = DKANAL_FIFOSIZE; /*--- implizites Wissen ! ---*/
    } else {
        size = pcmroute_getlenbycodecparam(pslot->txCodecParam, NULL, NULL);
    }
    ptx_blk->offset = l_pcmroute_alloctxmem(pmc, size);
    if(ptx_blk->offset == 0) {
        return NULL;
    }
    return pmc->txbuffer + ptx_blk->offset;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_txput_blk(unsigned char slot_idx, uint32 RefChan, unsigned short len) {
    struct _pcmroute_memshared *pmc         = DSP_Ctrl.SharedMemory;
    struct _pcmrouter_txbuffer_blk *ptx_blk = pmc->tx_blk + slot_idx;
    assert(slot_idx != PCMROUTE_NO_HANDLE);
    DBG_TRC(("[dsp]pcmroute_txput_blk: %x len=%d\n", slot_idx, len));
    ptx_blk->actsize = len;     /*--- wird vom Router gesetzt, auf 0 bei Freigabe vom Kernel ---*/
}
/*--------------------------------------------------------------------------------*\
    Callback fuer Userfilter: speziell in erster Linie fuer tuut_filter von POTS
\*--------------------------------------------------------------------------------*/
void pcmroute_userfilter(unsigned char slot_idx, uint32 RxCodecParam, unsigned char *buf, unsigned short len) {
    struct _pcmroute_memshared *pmc                    = DSP_Ctrl.SharedMemory;
    struct _pcmrouter_txbuffer_userfilter *puserfilter = pmc->tx_userfilter;  /*--- userfilter - wird nur fuer POTS gebraucht ---*/
    assert(slot_idx != PCMROUTE_NO_HANDLE);
    assert(sizeof(pmc->tx_userfilter) / sizeof(struct _pcmrouter_txbuffer_userfilter) == 1) ;  /*--- userfilter - wird nur fuer POTS gebraucht ---*/
    DBG_TRC(("[dsp]pcmroute_userfilter: %x len=%d\n", slot_idx, len));
    if(puserfilter->actsize) {     /*--- wird vom Router gesetzt, auf 0 bei Freigabe vom Kernel ---*/
        DBG_ERR(("<OVR: %d>", slot_idx));
        DSP_Ctrl.MIPS_OVRMask |= 1 << slot_idx;
    }
    puserfilter->offset = l_pcmroute_alloctxmem(pmc, len);
    if(puserfilter->offset) {
        memcpy(pmc->txbuffer + puserfilter->offset, buf, len);
        puserfilter->actsize = len;     /*--- wird vom Router gesetzt, auf 0 bei Freigabe vom Kernel ---*/
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_signalize_usersettimeslot(struct _user_settimeslotparam *usersettimeslotparam){
    struct _dspctrl *pdspctrl = &DSP_Ctrl;
    DBG_TRC(("[dsp]pcmroute_signalize_usersettimeslot %x\n", usersettimeslotparam->sink_idx));
    pcmroute_enqueue_fromrouter(pdspctrl->SharedMemory, usersettimeslotparam->sink_idx, usersettimeslot_ind, usersettimeslotparam, sizeof(struct _user_settimeslotparam));
}
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmf_indication(unsigned char slot_idx, unsigned char dtmf){
    struct _pcmroute_memshared *pm = DSP_Ctrl.SharedMemory;
    pcmroute_enqueue_fromrouter(pm, slot_idx, dtmf_ind, &dtmf, sizeof(dtmf));
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dspnewirq(void){
    struct _dspctrl *pdspctrl = &DSP_Ctrl;

    pdspctrl->DSP_XDUMask  = 0;
    pdspctrl->MIPS_OVRMask = 0;
    pdspctrl->SharedMemory->rx_offset = 2;
    pdspctrl->SharedMemory->tx_offset = 2;
    pdspctrl->RxDMABuffer.ActReloadIndex = !pdspctrl->RxDMABuffer.ActReloadIndex; 
    pdspctrl->TxDMABuffer.ActReloadIndex = !pdspctrl->TxDMABuffer.ActReloadIndex; 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *pcmroute_dspinit(void) {
    unsigned int i;
    struct _dspctrl *pdspctrl = &DSP_Ctrl;
    struct _pcmroute_memshared *pmc;
    struct _pcmrouter_rxbuffer_multislot *prx_multislot;

    pdspctrl->SharedMemory = pcmroute_getsharedmem(); 
    pcmroute_memshared_routerinit();

    pmc           = pdspctrl->SharedMemory;
    prx_multislot = pmc->rx_multislot;
    for(i = 0; i < MULTI_SLOT_ENTRIES(pmc); i++)  {
        prx_multislot->slot_idx = PCMROUTE_NO_HANDLE;
        prx_multislot++;
    }
    return (void *)pmc; 
}
/*-------------------------------------------------------------------------------------*\
 * Startup
 * Rückgabewert: Linkspeicher (NULL -> kein Link)
\*-------------------------------------------------------------------------------------*/
void *UBIK2_Init(void){
    return pcmroute_dspinit();
}
#if !defined(MAINTEST)
/*-------------------------------------------------------------------------------------*\
 * periodischer Aufruf aus DSL-Part
\*-------------------------------------------------------------------------------------*/
unsigned int UBIK2_Poll(void){
    struct _dspctrl *pdspctrl = &DSP_Ctrl;
    LOCK();

    if(pdspctrl->state < dspctrl_initialized) {
        UNLOCK();
        return 0;
    }
    switch(pdspctrl->state) {
        case dspctrl_exit:
            mcsptdm_linkexit();
            pdspctrl->state = dspctrl_reset;
            break;
        case dspctrl_stop_dma:
            mcsptdm_linkdeactivate();
            pdspctrl->state = dspctrl_deactivate;
            break;
        case dspctrl_init_dma:
            mcsptdm_linkinit(&mcspdma);
            mcsptdm_linkactivate();
            pdspctrl->state = dspctrl_ready;
            break;
        case dspctrl_ready:
        case dspctrl_deact_logicchan:
        case dspctrl_activ:
            PCMRoute();
            /*--- lfpgalink_SharedMemoryStatusMessage(pdsp_ctrl, context ? 1 : 0);  ---*/
            /*--- kein break; ---*/
        case dspctrl_checkslot:
#if 0
            {
            static int poll;
            if(poll++ == 125 * 5) {
                mcsptdm_debug("poll");
                poll =0;
            }
            }
#endif
            break;
        case dspctrl_activ_sendversionmsg:{
#if 0
            /*--- Aktiviere DMA ---*/
            struct _chan_configmessage_dsptomips *ConfigToMips = (struct _chan_configmessage_dsptomips *)pdsp_ctrl->MsgToMipsData;
            const char *p = AVM_Ubik2_Version;

            /*--- Fw-Version liefern ---*/ 
            ConfigToMips->Flag          = (unsigned int)(-1);   /*--- Kennung, dass Config gesendet wird ---*/
            ConfigToMips->MaxEcChan     = pdspctrl->MaxEcChans;
            ConfigToMips->MaxDTMFChan   = pdspctrl->MaxDTMFChans;
            ConfigToMips->MaxCodecChan  = MAX_CODEC_CHAN;
            ConfigToMips->MaxBChan      = MAX_BCHAN + MAX_DECT_CHAN;
            ConfigToMips->MaxAnalogChan = MAX_ANALOG_CHAN;
            ConfigToMips->FifoSize      = VOIP_FIFO_SIZE;
            ConfigToMips->svnVersion    = (p[0]  << 24) | (p[1] << 16) | (p[2] << 8) | (p[3] << 0),       
            ConfigToMips->Reserved2     = 0;

            pdspctrl->SharedMem->MsgReq           = ulctrl_msg_debug;
            pdspctrl->SharedMem->MsgResp          = ulctrl_msg_activate_resp;
            pdspctrl->SharedMem->MsgToMipsDataLen = sizeof(struct _chan_configmessage_dsptomips);
#endif
            pdspctrl->state = dspctrl_activ;
            break;
        }
        case dspctrl_initialized:
        case dspctrl_reset:
        case dspctrl_deactivate:
            break;
    }
    UNLOCK();
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Aufruf aus DSL-Part zwecks Hochtaktung
\*-------------------------------------------------------------------------------------*/
void UBIK2_DMA_Change(unsigned int mode) {
    DSL_UBIK2_DMA_Change_Done(mode);
}
#endif/*--- #if !defined(MAINTEST) ---*/


