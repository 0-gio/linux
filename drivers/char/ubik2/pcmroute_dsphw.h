/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef pcmroute_dsphw_h__
#define pcmroute_dsphw_h__

/*--- uVOIP: 7170 ---*/
#define VOIP_FIFO_SIZE       (64 * sizeof(short))

#define VOIP_TIMESLOTS       9
#define VOIP_ELEMENTSIZE     1      /*--- 16 Bit ---*/
#define VOIP_ELEMENTNMB      ((VOIP_TIMESLOTS  *  VOIP_FIFO_SIZE ) / (1 << (2 - VOIP_ELEMENTSIZE)))
#define VOIP_ELEMENTFRM      ((VOIP_TIMESLOTS) / (2 - VOIP_ELEMENTSIZE))

#define BKANAL_FIFOSIZE     (64 * sizeof(short))
#define DKANAL_FIFOSIZE     (16)

#define MAX_ANALOG_CHAN         4  
#define MAX_BCHAN               8      
#define MAX_DCHAN               2      
#define MAX_DECT_CHAN           0      
#define VOIP_CHECK_TIMESLOT     0 

#define MAX_CODEC_CHAN          (MAX_BCHAN + MAX_DCHAN + MAX_DECT_CHAN)

#define IS_DCHANNEL(CodecChan)  (((CodecChan) == MAX_BCHAN) || ((CodecChan) == MAX_BCHAN +1))
#define IS_DECTCHAN(CodecChan)  (((CodecChan) >= (MAX_BCHAN + MAX_DCHAN)))

#define FIFOSIZE_FROM_CHAN(CodecChan) IS_DCHANNEL(CodecChan) ? DKANAL_FIFOSIZE : BKANAL_FIFOSIZE

#define ADDRESS_SLOT            0 
#define DATA_SLOT0              1
#define DATA_SLOT1              2
#define DATA_ADDR_OFFSET        3

/*--- die SLOT-Zuordnung entsprechend PCM-Bus ---*/
#define FPGA_SLIC1      1
#define FPGA_SLIC2      2 
#define FPGA_SLIC3      3     
#define FPGA_POTS       0
#define FPGA_NTB1       6     
#define FPGA_NTB2       7     
#define FPGA_TEB1       4     
#define FPGA_TEB2       5     
#define FPGA_TED	    8
#define FPGA_NTD	    9
#define FPGA_MAX	   10 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _dspdma_bufferconfig {
    unsigned char DMASlots[2][VOIP_TIMESLOTS * VOIP_FIFO_SIZE];   /*--- Load und Reload-Buffer ---*/
    unsigned int ActReloadIndex;   /*--- zu behandelnder Buffer ---*/    
};


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _dspctrl_state { dspctrl_reset, 
                   dspctrl_initialized, 
                   dspctrl_exit, 
                   dspctrl_deactivate,
                   dspctrl_ready = 0x100,
                   dspctrl_deact_logicchan,
                   dspctrl_stop_dma,
                   dspctrl_init_dma,
                   dspctrl_checkslot = 0x1FD, /*--- versuche "Sync" durch Slotloopback ---*/
                   dspctrl_activ_sendversionmsg,
                   dspctrl_activ = 0x200      /*--- auf Ctrl-Chan etwas empfangen ---*/
};

/*--------------------------------------------------------------------------------*\
 * PCM-Rx-Buffer Tx braucht keinen Buffer, da nur einmailg aufgerufen:
 * gleich interleaven
\*--------------------------------------------------------------------------------*/
struct _fpga_rxbuffer {
    unsigned char rxbuf[VOIP_FIFO_SIZE];
    unsigned char deinterleaved;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _dspctrl {
    struct _pcmroute_memshared *SharedMemory;
    enum _dspctrl_state state;
    struct _dspdma_bufferconfig RxDMABuffer;
    struct _dspdma_bufferconfig TxDMABuffer;
    struct _fpga_rxbuffer fpga_rxbuffer[FPGA_MAX];
    unsigned char fpga_txbuffer[VOIP_FIFO_SIZE];
    uint32 SlotSync;
    uint32 DSP_XDUMask;
    uint32 MIPS_OVRMask;
};
/*--------------------------------------------------------------------------------*\
 * pcmroute_dsphw.c
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_MapRefChan2FPGAChan(unsigned int RefChan);    /*--- logic-Chan in FPGA-Chan ---*/
void *AllocRxDMA(void *RefData);                    /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
int  PutRxDMA(void *RefData, void *RcvdBuffer);    /*--- Rx Buffer steht zur Verfügung ---*/
void *GetTxDMA(void *RefData);                      /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
int  FreeTxDMA(void *RefData, void *FreeBuffer);   /*--- Tx Buffer steht wieder zur Verfügung ---*/
#endif/*--- #ifndef pcmroute_dsphw_h__ ---*/
