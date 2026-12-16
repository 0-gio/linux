/*--------------------------------------------------------------------------------*\
 * Enthaelt die DSP-spezifischen Fkt. fuer die DMA-Buffer
\*--------------------------------------------------------------------------------*/
#include "pcmroute.h"
#include "pcmroute_intern.h"
#include "pcmroute_dsphw.h"
#include "linux_pcmlink_ul.h"

#define DBG_TRC DBG_ERR

/*--------------------------------------------------------------------------------*\
 * Mappe RefChans nach FPGA-Chans initial
\*--------------------------------------------------------------------------------*/
struct _pcmrouter_mapref2fpgachan {
    unsigned char refchan;
    unsigned char hw_chan;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _pcmrouter_mapref2fpgachan pcmrouter_maprefchan[] =  {
    { logic_chan_D_Kanal_TE,   FPGA_TED   },
    { logic_chan_D_Kanal_NT,   FPGA_NTD   },
    { logic_chan_AnalogPOTS,   FPGA_POTS  },
    { logic_chan_AnalogAB1,    FPGA_SLIC1 },
    { logic_chan_AnalogAB2,    FPGA_SLIC2 },
    { logic_chan_AnalogAB3,    FPGA_SLIC3 },
    { logic_chan_B1_Kanal_TE,  FPGA_TEB1  },
    { logic_chan_B2_Kanal_TE,  FPGA_TEB2  },
    { logic_chan_B1_Kanal_NT,  FPGA_NTB1  },
    { logic_chan_B2_Kanal_NT,  FPGA_NTB2  },
    /*--- { logic_chan_DECT_Kanal_1, }, ---*/
    /*--- { logic_chan_DECT_Kanal_2, }, ---*/
    /*--- { logic_chan_DECT_Kanal_3, }, ---*/
    /*--- { logic_chan_DECT_Kanal_4, }, ---*/
    { logic_chan_MaxChan,   FPGA_MAX }
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_MapRefChan2FPGAChan(unsigned int RefChan) {
    struct _pcmrouter_mapref2fpgachan *ptab = pcmrouter_maprefchan;
    while(ptab->refchan != logic_chan_MaxChan) {
        if(ptab->refchan == RefChan) {
            return ptab->hw_chan;
        }
        ptab++;
    }
    assert(0);
    return 0;   
}
/*-------------------------------------------------------------------------------------*\
 * so leeren, das nach dem pcm-gen auch für bchan alles 0xFF 
\*-------------------------------------------------------------------------------------*/
inline void linear_memset(unsigned char *Buffer, unsigned int len){
    unsigned short *p   = (unsigned short *)Buffer;
    unsigned short *end = p + len /sizeof(short); 

    while(p < end) {
        p[0] = 0x0, \
        p[1] = 0x0, \
        p[2] = 0x0, \
        p[3] = 0x0, \
        p[4] = 0x340, \
        p[5] = 0x340, \
        p[6] = 0x340, \
        p[7] = 0x340, \
        p[8] = 0xFFFF;
        p   += VOIP_TIMESLOTS; 
    }
}
#define LOOPBACK_SYNC_WORD       0xABCD
/*-------------------------------------------------------------------------------------*\
 * so leeren, das Check-Timeslot definierten Wert 
 * (dieser Slot wird initial als Loopback geschaltet!)
\*-------------------------------------------------------------------------------------*/
void sync_memset(unsigned char *Buffer, unsigned int len){
    unsigned short *p   = (unsigned short *)Buffer;
    unsigned short *end = p + len /sizeof(short); 

    while(p < end) {
        p[0] = LOOPBACK_SYNC_WORD, \
        p[1] = 0x0, \
        p[2] = 0x0, \
        p[3] = 0x0, \
        p[4] = 0x340, \
        p[5] = 0x340, \
        p[6] = 0x340, \
        p[7] = 0x340, \
        p[8] = 0xFFFF;
        p   += VOIP_TIMESLOTS; 
    }
}
/*--------------------------------------------------------------------------------*\
 * Rückgabewert: dma_reoffset
\*--------------------------------------------------------------------------------*/
int PrepareSyncMode(void *FreeBuffer, struct _dspctrl *pdspctrl) {
    int ret = 0;

    if(pdspctrl->SlotSync & 0x8000) {
        if((pdspctrl->SlotSync & 0xFF) != 0xFF) {
            DBG_TRC(("Slot found <get RX(%u)\n", pdspctrl->SlotSync & 0xFF));
            pdspctrl->SlotSync = (VOIP_TIMESLOTS - VOIP_CHECK_TIMESLOT) | 0x10000;
        } else {
            ret = 1;
            pdspctrl->SlotSync = 0;
        }
        DBG_TRC(("Tx Slot(%u)\n", pdspctrl->SlotSync & 0xFF));
    }
    sync_memset(FreeBuffer, sizeof(pdspctrl->TxDMABuffer.DMASlots[0]) / sizeof(short));
    return ret;
}

/*--------------------------------------------------------------------------------*\
    evtl. Resynchronisierung der TimeSlots notwendig
\*--------------------------------------------------------------------------------*/
void CheckSyncMode(void *p, struct _dspctrl *pdspctrl) {
    int i;
    unsigned short *p1 = (unsigned short *)p;
    int Index = VOIP_CHECK_TIMESLOT / sizeof(short);

    if(pdspctrl->SlotSync & 0x10000) {
        mcsptdm_linkrxirqcountreset();
        pdspctrl->SlotSync = 0;
    } else if(p1[Index] != LOOPBACK_SYNC_WORD) {
        DBG_TRC(("!++ reinit DMA <RX(%u):%x>\n", Index, p1[Index]));
        mcsptdm_linkrxirqcountreset();
        pdspctrl->SlotSync = 0x80FF;
        for(i = 0; i < VOIP_TIMESLOTS / sizeof(short);i++) {
            if(p1[i] == LOOPBACK_SYNC_WORD) {
                pdspctrl->SlotSync = 0x8000 | i;
                DBG_TRC(("<RX(%u):%x>", i, p1[i]));
            }
        }
    } else {
        DBG_TRC(("init DMA ok <RX(%u):%x>\n", Index, p1[Index]));
        pdspctrl->SlotSync = 0;
        pdspctrl->state    = dspctrl_activ;
    }
}
/*-------------------------------------------------------------------------------------*\
    Dest wird linear (16 bittig) hochgezählt 
    Slot wird per VOIP_TIMESLOTS hochgezählt 
    2 8 Bit-Slots ergeben einen Wert!
    Sonderfall ist D-Kanal, da jeweils nur 8 Bit breit
    Dest muss Platz für  VOIP_FIFO_SIZE haben !!!
\*-------------------------------------------------------------------------------------*/
void FPGA_SlotDeInterleave(struct _dspctrl *pdspctrl, signed short *Dest, signed short *SrcSlot, unsigned int Chan) {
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
            *DDest++  = ((unsigned char *)SrcSlot)[Index];
            SrcSlot +=  (VOIP_TIMESLOTS * 4); /*--- nur jeden 4. Sample - insgesamt 20 Byte ---*/ 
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
         SrcSlot +=  VOIP_TIMESLOTS; 
    }
}
/*-------------------------------------------------------------------------------------*\
    Src wir linear (16 bittig) hochgezählt 
    DestSlot wird per VOIP_TIMESLOTS hochgezählt 
    Sonderfall ist D-Kanal, da jeweils nur 8 Bit breit
\*-------------------------------------------------------------------------------------*/
void FPGA_SlotInterleave(struct _dspctrl *pdspctrl, signed short *DestSlot, signed short *Src, unsigned int Chan)  {
    signed short *End;
    DestSlot += DATA_ADDR_OFFSET;

    if(pdspctrl->state <= dspctrl_checkslot) {
        return;
    }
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
                *DestSlot8 = *DSrc;
                DestSlot8 += VOIP_TIMESLOTS * sizeof(short);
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
        DestSlot += VOIP_TIMESLOTS;
    }
}
#if 0
/*--- #define DEBUG_READREGISTER ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void lfpgareadregister(struct _dspctrl *pdspctrl, short *p){
    short *end = p + (VOIP_TIMESLOTS * VOIP_FIFO_SIZE) / sizeof(short);
    short *start = p;
#if defined(DEBUG_READREGISTER)
    unsigned int offset = 0, old;
#endif/*--- #if 0 ---*/

    /*--- wir gehen strict davon aus, das alle Register empfangen wurden! ---*/
    pdspctrl->SharedMem->PCMRegister.ReadMaskValid  = 0;
    while(p < end) {
        /*--- Uebertrage die Registerinhalte ---*/
        register unsigned int addr_idx, data0, data1;
        addr_idx  = p[ADDRESS_SLOT] / sizeof(unsigned int),\
        data0 = p[DATA_SLOT0] << 16, \
        data1 = p[DATA_SLOT1];
        if((addr_idx <= MAX_TDMREGISTER_ADDR / sizeof(unsigned int))){
#if defined(DEBUG_READREGISTER)
            old =  pdspctrl->SharedMem->PCMRegister.Value[addr_idx];
#endif/*--- #if 0 ---*/
            pdspctrl->SharedMem->PCMRegister.Value[addr_idx] = data0 | data1;
            pdspctrl->SharedMem->PCMRegister.ReadMaskValid  |= (1 << addr_idx);
#if defined(DEBUG_READREGISTER)
            if(old != (data0 | data1)) {
                DBG_TRC("register: (%x - %x): %x %x -> %x %s\n", mcsptdm_linkrxirqcount(),
                                                              addr_idx * sizeof(unsigned int),
                                                              offset,
                                                              old,
                                                              pdspctrl->SharedMem->PCMRegister.Value[addr_idx], 
                                                              pdspctrl->SharedMem->PCMRegister.ReadMaskValid & (1 << addr_idx) ? "v" : ""
                                                              );
                offset++;
            }
#endif/*--- #if 0 ---*/
        } else {
            DBG_ERR("<SLOT_FAILURE %d(%x):%x %x %x>", mcsptdm_linkrxirqcount(), p - start , (unsigned short)p[ADDRESS_SLOT], (unsigned short)p[DATA_SLOT0], (unsigned short)p[DATA_SLOT1]);
            pdspctrl->SharedMem->PCMRegister.SlotFailure = 1;   /*--- ein Weile nur aus ShadowValue bedienen/pruefen ob korrekt geschrieben ---*/ 
        }
        p += VOIP_TIMESLOTS;
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
 * nur für Rx-DMA: empfangene Daten bearbeiten
\*-------------------------------------------------------------------------------------*/
int PutRxDMA(void *_pdspctrl, void *p) {
    struct _dspctrl *pdspctrl = (struct _dspctrl *)_pdspctrl;
#if 0
    {
    unsigned short *s = p;
    DBG_TRC("rx %p: %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x - %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x\n", 
            s, s[0],s[1],s[2],s[3],s[4],s[5],s[6],s[7],s[8], s[9], s[10], s[11], s[12], s[13], s[14], s[15],
               s[16],s[17],s[18],s[19],s[20],s[21],s[22],s[23],s[24], s[25], s[26], s[27], s[28], s[29], s[30], s[31]);
    }
#endif
    /*--- lfpgareadregister(pdspctrl, p); ---*/

    if((pdspctrl->state == dspctrl_checkslot) && (mcsptdm_linkrxirqcount() > 20)) {
        CheckSyncMode(p, pdspctrl);
    }
    /*--- FPGA_DeinterleaveAllDMABuffer(pdspctrl, p); ---*/
    /* linear_memset(pdspctrl, p, VOIP_TIMESLOTS * VOIP_FIFO_SIZE);   */
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant gebe Buffer frei
\*-------------------------------------------------------------------------------------*/
int FreeTxDMA(void *_pdspctrl, void *FreeBuffer) {
struct _dspctrl *pdspctrl = (struct _dspctrl *)_pdspctrl;

    if(pdspctrl->state <= dspctrl_checkslot) {
        return PrepareSyncMode(FreeBuffer, pdspctrl);
    }
    /*--- Buffer unbedingt leeren und mit fälligen Addressen belegen, falls andere Slots nicht benutzt ---*/
    linear_memset(FreeBuffer, VOIP_TIMESLOTS * VOIP_FIFO_SIZE);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant!
\*-------------------------------------------------------------------------------------*/
void *GetTxDMA(void *_pdspctrl) {
    struct _dspctrl *pdspctrl = (struct _dspctrl *)_pdspctrl;
    void *Buffer;

    pdspctrl->TxDMABuffer.ActReloadIndex = !pdspctrl->TxDMABuffer.ActReloadIndex; 
    Buffer =  pdspctrl->TxDMABuffer.DMASlots[pdspctrl->TxDMABuffer.ActReloadIndex]; /*---- aktuell bearbeiteter Buffer als Reload ---*/
/*--- DBG_TRC("<%u>", pdspctrl->TxDMABuffer.ActReloadIndex); ---*/
#if 0
    FPGA_InterleaveAllDMABuffer(pdspctrl, Buffer);
    if(pdspctrl->TxNoCompleteChan) {
        pdspctrl->DSP_XDU++;
        pdspctrl->DSP_XDU |= pdspctrl->TxNoCompleteChan << 16;
    }
    pdspctrl->TxNoCompleteChan           = ((1 << MAX_CODEC_CHAN) -1) & pdspctrl->LastTxOpenMask;   /*--- alle Fifo-Buffer noch zu füllen ---*/
    pdspctrl->SharedMem->TxReadyChan     = 0;
    dma_cache_wback((unsigned int)Buffer, VOIP_TIMESLOTS * VOIP_FIFO_SIZE);
#endif
    return Buffer;
}
/*-------------------------------------------------------------------------------------*\
 * holt sich einen Buffer für Slots im Rx-DMA
 * nur verwendet in  Rx-DMA
\*-------------------------------------------------------------------------------------*/
void *AllocRxDMA(void *_pdspctrl) {
    struct _dspctrl *pdspctrl = (struct _dspctrl *)_pdspctrl;
    void *Buffer;
    pdspctrl->RxDMABuffer.ActReloadIndex = !pdspctrl->RxDMABuffer.ActReloadIndex; 
    Buffer = pdspctrl->RxDMABuffer.DMASlots[pdspctrl->RxDMABuffer.ActReloadIndex]; /*--- einfach aktuellen Buffer als Reload aufsetzen ---*/
    return Buffer;
}
