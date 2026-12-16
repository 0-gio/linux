/*-------------------------------------------------------------------------------------------------------------------*\
 * Prinzipielle Loesung fuer Profi-VOIP:
 *                         PCM-Bus                                                                      Blockebene
 *            +---------+   TE (0-7)                  +----------+ FPGA_TE   +-------------+     BCHAN_TE 
 *    TE 8/4  |         |<--------------------------->|          |<--------->|  PCMRouter  |<---->   
 *   <---/--->|         |   NT (8-0xF)                |   DSP    | FPGA_NT   |             |     BCHAN_NT
 *    NT 8/4  |  DELIC  |<--------------------------->| (8 EC's) |<--------->|   PLC,      |<---->  
 *   <---/--->|         |  VOIP (0x10-0x17)           |          | FPGA_VOIP | CAPI-Codecs |     BCHAN_VOIP
 *            |         |<--------------------------->|          |<--------->|   G722      |<---->  
 *            |         |  External Tone (0x18-0x1B)  |          |           |   ...       |     BCHAN_VOIP_
 *            |         |<----------------------------|          |           |             |<---->  
 *            +---------+  (400 Hz,425 Hz,            +----------+           |             |     Tones (MOH, External)
 *                          400+425 Hz, 950 Hz)                              |             |<-----
 *                                                                           +-------------+
 *
 *  Konferenz wird im DELIC gemacht
 *  SIP-Loops laufen direkt ueber PCM-Router (BCHAN_VOIP_ <-> BCHAN_VOIP)
 *  Calltrough (Adder notwendig: Zielkanal + Telefonapplikation) wird im PCMRouter augefuehrt
 *  Der Lesbarkeit halber sind die Slotidx's der Blockebene identisch mit den der Bchans 
 *  (muesste nicht, da Konvertierungsfunktionen existieren)
 *  Die Slotidx zwischen 0x20 bis 0x38 sind nur die Outputs des PCMRouters zum DSP
\*-------------------------------------------------------------------------------------------------------------------*/

#ifndef _BLK_PRIV_H
#define _BLK_PRIV_H

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/ 
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>

#include <linux/ubik2_ul.h>
#include <linux/ubik2_debug.h>
#include "basetype.h"
#include "bconsts.h"
#include "channel.h"


#define _USE_3PTY_
#define _USE_CONF_ 
#define _USE_DYN_CONF_                  /* subscriber table is setup dynamically because of mem. resource reasons */ 
#define _USE_ISDN_PASS_THROUGH_         /* ISDN-Data is looped direcly to co-controller, no upper layer handling  */ 
/* #define _VERIFY_TELEFONE_TONES_         [+ listen on incomming pcm slot in order to verify the tones  +] */
#define _USE_X31_D_                     /* X.31 Pakete werden transparent zum Partner-S0 geroutet */ 
#define _USE_TEST_MODES_                /* ISDN-loops for testing  */ 
/* #define _USE_IOM_2000_MIRROR_           [+ IOM-2000 data stream is copied to IOM-2: TX -> DD0, RX -> DD1 +]  */
/* #define _USE_IMPUSLE_GEN_ */
#if defined(CONFIG_PROC_FS)
#define _USE_PROC_FS_
#define USE_SUPPORT_DATA
#endif
#if defined(_USE_PROC_FS_)
#define PROCFS_PRINT_CONN_STAT          /* connection statistics as open connections, connections at all and so on .. */ 
#define PROCFS_PRINT_IOM_2000_STAT
#if !defined(NDEBUG)                    /* nur im Debug-Fall */ 
/* #define PROCFS_WRITE */
#endif
#if defined(PROCFS_WRITE)
#define PROCFS_PRINT_SWITCHING_TABLE
#endif
#endif

#if defined(_USE_X31_D_)                    
#define SAPI_X31 (( unsigned char ) 16 )
#define N_X31_BLOCK_SIZE (260 +4 + 2)      /* FIXME: max. Blocklänge einer X.31 Message, stimmt das auch für X.31 */ 
#define N_X31_QUEUE_NODES  8               /* Anzahl der Queue-Einträge je Controller */ 
#define N_X31_BUFFER       16              /* Anzahl der max. für alle Controller speicherbaren X.31-Blöcke */ 
#endif

#define EXPIRE_JIFFIES( ms ) ( jiffies + ms * HZ / 1000 )

#if defined(EOT)
#if (EOT != -1)
#error conflicting definition of EOT
#endif
#endif
#undef EOT
#define EOT -1           /* end of table */ 
#define _ON_  1
#define _OFF_ 0

#if ( CONFIG_FBOX_UBIK2 != 5 )
#error invalid configuration
#endif

#define PARAM_NOT_USED(p) ((p) = (p))

#define INIT_RESET 0
#define INIT_OK    1

#if defined(NDEBUG)
#define _USE_PRINTK_
#endif

/* #define _USE_PRINTK_ */
#if defined( _USE_PRINTK_ )
#define BLK_PRINTF printk
#define BPRINT_F "%s"           /* printk ohne %*B */ 
#define BPRINT_A( n, p )   p == NULL ? "NULL" : " != NULL"
#else
#define BLK_PRINTF ubik2_DebugPrintf
#define BPRINT_F "%*B"
#define BPRINT_A( n, p ) n, p
#endif

/*--------------------------------------------------------------------------------*\
    returns 1 if expr is false 
\*--------------------------------------------------------------------------------*/
static inline int localASSERT(unsigned int expr, char *exp_str, char *file, unsigned int line) {
    if(!(expr)) {
        BLK_PRINTF("%s(%d): assert (%s) failed\n", file, line, exp_str);
        return 1;
    }
    return 0;
}
#define _ASSERT(expr)  localASSERT((unsigned int)(expr), #expr, __FILE__, __LINE__)

/* controller: physical ISDN (D/B1/B2), VOIP (B) is logic only  */ 
#define N_TE_CTRLR   4
#define N_NT_CTRLR   4
#define N_VOIP_CTRLR 8          
#define N_S0_CTRLR   ( N_TE_CTRLR + N_NT_CTRLR )

/* physical controller numbers as used in delic */ 
typedef enum 
{
    CTRL_NT_0 = 0,    /* don't change: index */ 
    CTRL_TE_0 = CTRL_NT_0 + N_NT_CTRLR,
    CTRL_VOIP_0 = CTRL_TE_0 + N_TE_CTRLR,
    N_BLK_CTRLR = CTRL_VOIP_0 + N_VOIP_CTRLR,
} ctrl_numbers_t;

/* blk channel  */ 
#define MAX_PCM_CHNS        ( 2 * N_VOIP_CTRLR )                   /* number of used physical channels on DELIC-PCM */ 
#define MAX_BCHANS          ( 2 * N_BLK_CTRLR )                    /*  */ 

#define N_CHANS_B           ( N_S0_CTRLR*2 + N_VOIP_CTRLR*1 )   /* number of available B-chans */ 
#define N_CHANS_D           ( N_S0_CTRLR + 1 )                   /* number of available D-chans, 1 for all VOIP */ 

#if ( N_CHANS_D != D_MAXCHANNEL )
#error invalid configuration  
#endif

#define CHAN_B_TE_FIRST     0
#define CHAN_B_TE_LAST      ( CHAN_B_TE_FIRST + N_TE_CTRLR * D_MAX_CHANs - 1 )
#define CHAN_B_NT_FIRST     ( CHAN_B_TE_LAST + 1 )
#define CHAN_B_NT_LAST      ( CHAN_B_NT_FIRST + N_NT_CTRLR * D_MAX_CHANs - 1 )
#define CHAN_B_VOIP_FIRST   ( CHAN_B_NT_LAST + 1 )
#define CHAN_B_VOIP_LAST    ( CHAN_B_VOIP_FIRST + N_VOIP_CTRLR - 1 )

#define CHAN_D_TE_FIRST     ( CHAN_B_VOIP_LAST + 1 )
#define CHAN_D_NT_FIRST     ( CHAN_D_TE_FIRST + N_TE_CTRLR * 1 )
#define CHAN_D_VOIP         ( CHAN_D_TE_FIRST + N_NT_CTRLR * 1 )

#define CHAN_B_FIRST        CHAN_B_TE_FIRST 
#define CHAN_B_LAST         ( CHAN_B_FIRST + N_CHANS_B - 1 )
#define CHAN_D_FIRST        ( CHAN_B_LAST + 1 )
#define CHAN_D_LAST         ( CHAN_D_FIRST + D_MAXCHANNEL - 1 )
#define N_CHANS             ( N_CHANS_B + N_CHANS_D )

#define CHAN_MAX            N_CHANS
#define BCHAN_MAX           B_MAXCHANNEL                           /* number of overall handled channels */ 
#define CHAN_INVALID        -1

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define NO_CHAN   ((unsigned int)-1)

#define CHAN_IS_DCHAN( chan ) ((( chan ) >= CHAN_D_FIRST ) && ( chan < ( CHAN_D_FIRST + N_CHANS_D )))
#define CHAN_IS_BCHAN( chan ) ((( chan ) >= 0 ) && (( chan ) < CHAN_D_FIRST ))
#define CHAN_IS_VIRTUAL( chan ) ((( chan ) >  CHAN_B_LAST ) && (( chan ) < ( CHAN_B_LAST + 1 + N_VOIP_CTRLR*1 )))

/* BChans aus dem Stack 4*TE/4*NT/1*VOIP */ 
#define BCHAN_D_TE_FIRST     0x80
#define BCHAN_D_TE_LAST      ( BCHAN_D_TE_FIRST + N_TE_CTRLR - 1 )
#define BCHAN_D_NT_FIRST     ( BCHAN_D_TE_LAST + 1 )
#define BCHAN_D_NT_LAST      ( BCHAN_D_NT_FIRST + N_NT_CTRLR - 1 )
#define BCHAN_D_VOIP_FIRST   ( BCHAN_B_NT_LAST + 1 )

#define BCHAN_B_FIRST        0

#define BCHAN_B_TE_FIRST     BCHAN_B_FIRST
#define BCHAN_B_TE_LAST      ( BCHAN_B_TE_FIRST + N_TE_CTRLR * D_MAX_CHANs - 1 )
#define BCHAN_B_NT_FIRST     ( BCHAN_B_TE_LAST + 1 )
#define BCHAN_B_NT_LAST      ( BCHAN_B_NT_FIRST + N_NT_CTRLR * D_MAX_CHANs - 1 )
#define BCHAN_B_VOIP_FIRST   ( BCHAN_B_NT_LAST + 1 )
#define BCHAN_B_VOIP_LAST    ( BCHAN_B_VOIP_FIRST + N_VOIP_CTRLR - 1 )
#define BCHAN_B_VOIP_FIRST_  ( BCHAN_B_VOIP_LAST + 1 )                      /* virtual channels for SIP_LOOP */ 
#define BCHAN_B_VOIP_LAST_   ( BCHAN_B_VOIP_FIRST_ + N_VOIP_CTRLR - 1 )

#define BCHAN_CTRLR_TE_FIRST  0
#define BCHAN_CTRLR_TE_LAST   3
#define BCHAN_CTRLR_NT_FIRST  4
#define BCHAN_CTRLR_NT_LAST   7

#define PRINT_BLK_CFG( header ) \
    BLK_PRINTF( \
    "%s: "\
    "BCHAN_MAX: %d," \
    "CHAN_D_FIRST: %d," \
    "TE_FIRST: %d," \
    "NT_FIRST: %d," \
    "VOIP_FIRST: %d," \
    "VOIP_FIRST_: %d\n", \
    header == NULL ? "???" : header, BCHAN_MAX, CHAN_D_FIRST, BCHAN_B_TE_FIRST, BCHAN_B_NT_FIRST, BCHAN_B_VOIP_FIRST, BCHAN_B_VOIP_FIRST_ )

#define BCHAN_VIRTUAL_SIP_OFFSET  (BCHAN_B_VOIP_FIRST_ - BCHAN_B_VOIP_FIRST)
#if (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#error (BCHAN_VIRTUAL_SIP_OFFSET != VIRTUAL_SIP_BCHANNEL) 
#endif
#define FRAME_START 0x01
#define FRAME_END   0x02
#define FRAME_ERROR 0x04

/* chan == ul_chan - logic_chan_delic_Data, pcm_slot == chan  */ 
#define CHAN_TO_PCMSLOT( chan )     (( chan ) + (( CFG_USED_PCM_PORT ) * 32 ))   /* chan == timeslot on PCM */ 
#define PCMSLOT_TO_CHAN( slot )     (( slot ) % 32 )
#define CHAN_TO_ULCHAN( chan )      (( chan ) + logic_chan_delic_Data )
#define ULCHAN_TO_CHAN( ulchan )    (( ulchan ) - logic_chan_delic_Data )
#define ULCHAN_TO_PCMSLOT( ulchan ) ( CHAN_TO_PCMSLOT(( ULCHAN_TO_CHAN( ulchan ))))

/*-------------------------------------------------------------------------------------------------------------------*\
 * Ereignisse der Block-Ebene
\*-------------------------------------------------------------------------------------------------------------------*/ 
#define EVENT_OPEN_SUCCESS           0x0001
#define EVENT_ALREADY_OPEN           0x0002
#define EVENT_CLOSE_SUCCESS          0x0003
#define EVENT_DATA_OVERFLOW_UNDERRUN 0x0004
#define EVENT_CAPICODEC_ERROR        0x0005

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _blockinst {
    unsigned int   BChan;  
    unsigned int   Proto;  
    unsigned int   LocalProto;     /*--- lokale Codecs (z.B. Fax) ---*/
    unsigned int   ProgressProto;  /*--- Progresstoene ---*/
    unsigned int   Active;
    unsigned int   ClosePending;

    unsigned char* TxBuffer;
    unsigned int   TxLength;
    unsigned int   TxReadCount;

    void*          HDLCCodec;
    unsigned char  RxSlot;         /*--- der Delic-Hw-Slot (nur bei Standleitung ungleich BChan) ---*/ 
    unsigned char  *hdlc_txbuffer; /*--- Sendebuffer fuer HDLC-Daten ---*/
    unsigned char  *txbuffer_prepared;
    unsigned int   txbuffer_len;
    unsigned int   txblocksize;     /*--- bei Codec-Paketen notwendig ! ---*/
    unsigned int   rxblocksize;     /*--- bei Codec-Paketen notwendig ! ---*/
    /*--- Codec Param ---*/
    unsigned char *codec_specificparam;
    unsigned char *codec_specificretparam;
    unsigned int   codec_error;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _blockhandler {
    unsigned int BuffSize;            
    struct _blockinst inst[BCHAN_MAX];
    /*---------------------------------------------------------------------------*\
     * E1 Callback-Funktionen
    \*---------------------------------------------------------------------------*/ 
    void           (*E1_OpenReadyFunc)(BCHAN);
    void           (*E1_CloseReadyFunc)(BCHAN);
    void           (*E1_RxFunc)(BCHAN, BYTE *, unsigned int, unsigned int);
    unsigned int   (*E1_TxFunc)(BCHAN, BYTE **, unsigned int *);
    void           (*E1_ErrFunc)(BCHAN, unsigned int);
    void           (*E1_SetTimerFunc)(unsigned int, unsigned int);
    void           (*E1_StopTimerFunc)(unsigned int);

    unsigned int   B1_Protocol;          /*--- fuer add/del der capi_codecs ---*/
    unsigned int   B2_Protocol;          /*--- fuer add/del der capi_codecs ---*/
    unsigned int   B3_Protocol;          /*--- fuer add/del der capi_codecs ---*/
    /*--- Es ist gewaehrleistet, das nach dem alloc sofort das zugehoerige txput kommt - also ein Buffer ausreichend ---*/
    unsigned char  RxBuffer[4096 + 256];
};

extern struct _blockhandler BlockLayer;

/*-------------------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------------------*/
unsigned int SelectChan(unsigned int BChan, unsigned char* ChannelAlloc, unsigned char* RxSlot, unsigned char* TxSlot);
BCHAN DChanToBChan(int Chan);
unsigned int BChanToDChan(unsigned int BChan);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_rx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
void Block_Rx(unsigned int Chan, unsigned char* RxBuffer, unsigned int RxCount);
void Block_RxHDLCFrame(unsigned int   CodecChan,
                       unsigned char* Buffer,
                       unsigned int   Length,
                       unsigned int   FrameError,
                       unsigned int   CRCError);

/*-------------------------------------------------------------------------------------------------------------------*\
 * blk_tx.c
\*-------------------------------------------------------------------------------------------------------------------*/ 
int Block_Tx(unsigned int BChan, char** TxBuffer, unsigned int Len);
unsigned int Block_TxHDLCFrame(unsigned int CodecChan, unsigned char** Buffer);
unsigned int Block_TxHDLCFrameIdle(unsigned int CodecChan, unsigned char** Buffer);

/*--------------------------------------------------------------------------------*\
 * blk_link.c
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_Init(void);
void FPGA_Deinit(void);
/*--------------------------------------------------------------------------------*\
 * Oeffnet von der Blockebene einen BChan
 * LocalProtocol: B1-Protocol-Maske (z.B. Fax)
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_Open(unsigned int BChan, unsigned int RxSlot, unsigned int TxSlot, unsigned int Protocol, unsigned int LocalProtocol);

/*--------------------------------------------------------------------------------*\
  Schliesst von der Blockebene einen BChan
  FromHold: wird benoetigt für HOLD-Retrieve 
  es wird die Verbindung nicht komplett beendet sondern nur der Multislot entfernt
\*--------------------------------------------------------------------------------*/
void FPGA_Close(unsigned int BChan, unsigned int FromHold);
void FPGA_SlotIdxFromBChan(unsigned int BChan, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk);
void FPGA_SetTimeslotbyProto(unsigned int sink_idx, unsigned int Protocol, unsigned int LocalProto, unsigned int RestoreDuplex);
void FPGA_SetTimeslots(unsigned int slot, unsigned char Tx, unsigned char Rx1, unsigned char Rx2);
unsigned int FPGA_BChanFromSlotIdx(unsigned char slot_idx);

/*--------------------------------------------------------------------------------*\
 * Nur sinnvoll fuer Hardwarechannel
 * Setzt den Wideband-Mode z.B. G722 over DECT bzw. G722 over ISDN
 * Mode: 0: aus
 * Mode: 1: an
\*--------------------------------------------------------------------------------*/
void FPGA_SetHwWidebandMode(unsigned int BChan, unsigned char Mode);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void Block_EventHandler(struct _blockhandler *pblk, BCHAN BChan, unsigned int Event);

#include "lower.h"
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline unsigned long _clock(void){
    return CA_MSEC();
}
#define CLOCK() _clock()

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int BChan_is_DChan(unsigned int BChan) {
    
    if(ChM_IsDChan(BChan)) {
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _blockinst *getchan_inst(unsigned int Chan){
    struct _blockhandler *pblk = &BlockLayer;
    if(Chan < sizeof(pblk->inst) / sizeof(pblk->inst[0])){
        return &pblk->inst[Chan]; 
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
    die PCM-Bus-Channels
\*--------------------------------------------------------------------------------*/
#define FPGA_TE1B1      (logic_chan_delic_Data + 0)
#define FPGA_TE1B2      (logic_chan_delic_Data + 1)
#define FPGA_TE2B1      (logic_chan_delic_Data + 2)
#define FPGA_TE2B2      (logic_chan_delic_Data + 3)
#define FPGA_TE3B1      (logic_chan_delic_Data + 4)
#define FPGA_TE3B2      (logic_chan_delic_Data + 5)
#define FPGA_TE4B1      (logic_chan_delic_Data + 6)
#define FPGA_TE4B2      (logic_chan_delic_Data + 7)
#define FPGA_NT1B1      (logic_chan_delic_Data + 8)
#define FPGA_NT1B2      (logic_chan_delic_Data + 9)
#define FPGA_NT2B1      (logic_chan_delic_Data + 0x0a)
#define FPGA_NT2B2      (logic_chan_delic_Data + 0x0b)
#define FPGA_NT3B1      (logic_chan_delic_Data + 0x0c)
#define FPGA_NT3B2      (logic_chan_delic_Data + 0x0d)
#define FPGA_NT4B1      (logic_chan_delic_Data + 0x0e)
#define FPGA_NT4B2      (logic_chan_delic_Data + 0x0f)
#define FPGA_VOIP1      (logic_chan_delic_Data + 0x10)
#define FPGA_VOIP2      (logic_chan_delic_Data + 0x11)
#define FPGA_VOIP3      (logic_chan_delic_Data + 0x12)
#define FPGA_VOIP4      (logic_chan_delic_Data + 0x13)
#define FPGA_VOIP5      (logic_chan_delic_Data + 0x14)
#define FPGA_VOIP6      (logic_chan_delic_Data + 0x15)
#define FPGA_VOIP7      (logic_chan_delic_Data + 0x16)
#define FPGA_VOIP8      (logic_chan_delic_Data + 0x17)

/*--------------------------------------------------------------------------------*\
 * Die BChannel des Stacks
\*--------------------------------------------------------------------------------*/
#define BCHAN_TE1B1   (CHAN_B_TE_FIRST  + 0)     
#define BCHAN_TE1B2   (CHAN_B_TE_FIRST  + 1)
#define BCHAN_TE2B1   (CHAN_B_TE_FIRST  + 2)
#define BCHAN_TE2B2   (CHAN_B_TE_FIRST  + 3)
#define BCHAN_TE3B1   (CHAN_B_TE_FIRST  + 4)
#define BCHAN_TE3B2   (CHAN_B_TE_FIRST  + 5)
#define BCHAN_TE4B1   (CHAN_B_TE_FIRST  + 6)
#define BCHAN_TE4B2   (CHAN_B_TE_FIRST  + 7)
#define BCHAN_NT1B1   (CHAN_B_NT_FIRST  + 0)   
#define BCHAN_NT1B2   (CHAN_B_NT_FIRST  + 1)
#define BCHAN_NT2B1   (CHAN_B_NT_FIRST  + 2)
#define BCHAN_NT2B2   (CHAN_B_NT_FIRST  + 3)
#define BCHAN_NT3B1   (CHAN_B_NT_FIRST  + 4)
#define BCHAN_NT3B2   (CHAN_B_NT_FIRST  + 5)
#define BCHAN_NT4B1   (CHAN_B_NT_FIRST  + 6)
#define BCHAN_NT4B2   (CHAN_B_NT_FIRST  + 7)

#define BCHAN_VOIP1   (BCHAN_B_VOIP_FIRST + 0)  
#define BCHAN_VOIP2   (BCHAN_B_VOIP_FIRST + 1)  
#define BCHAN_VOIP3   (BCHAN_B_VOIP_FIRST + 2)  
#define BCHAN_VOIP4   (BCHAN_B_VOIP_FIRST + 3)  
#define BCHAN_VOIP5   (BCHAN_B_VOIP_FIRST + 4)  
#define BCHAN_VOIP6   (BCHAN_B_VOIP_FIRST + 5)  
#define BCHAN_VOIP7   (BCHAN_B_VOIP_FIRST + 6)  
#define BCHAN_VOIP8   (BCHAN_B_VOIP_FIRST + 7)  

#define BCHAN_VOIP1_  (BCHAN_B_VOIP_FIRST_ + 0)
#define BCHAN_VOIP2_  (BCHAN_B_VOIP_FIRST_ + 1)
#define BCHAN_VOIP3_  (BCHAN_B_VOIP_FIRST_ + 2)
#define BCHAN_VOIP4_  (BCHAN_B_VOIP_FIRST_ + 3)
#define BCHAN_VOIP5_  (BCHAN_B_VOIP_FIRST_ + 4)
#define BCHAN_VOIP6_  (BCHAN_B_VOIP_FIRST_ + 5)
#define BCHAN_VOIP7_  (BCHAN_B_VOIP_FIRST_ + 6)
#define BCHAN_VOIP8_  (BCHAN_B_VOIP_FIRST_ + 7)

/*--- Achtung! genaues Abbild der gSlotTable ---*/
#define  SLOT_IDX_FPGA_TE_FIRST        0x20
#define  SLOT_IDX_FPGA_TE_LAST         0x27
#define  SLOT_IDX_FPGA_NT_FIRST        0x28
#define  SLOT_IDX_FPGA_NT_LAST         0x2F
#define  SLOT_IDX_FPGA_VOIP_FIRST      0x30
#define  SLOT_IDX_FPGA_VOIP_LAST       0x37

#define  SLOT_IDX_BCHAN_TE_FIRST       0x00
#define  SLOT_IDX_BCHAN_TE_LAST        0x07
#define  SLOT_IDX_BCHAN_NT_FIRST       0x08
#define  SLOT_IDX_BCHAN_NT_LAST        0x0F
#define  SLOT_IDX_BCHAN_VOIP_FIRST     0x10
#define  SLOT_IDX_BCHAN_VOIP_LAST      0x17
#define  SLOT_IDX_BCHAN_VOIP_FIRST_    0x18
#define  SLOT_IDX_BCHAN_VOIP_LAST_     0x1F

#define  SLOTIDX_DIALTONE              0x38
#define  SLOTIDX_ALERTTONE             0x39
#define  SLOTIDX_BUSYTONE              0x3A
#define  SLOTIDX_FBBUSYTONE            0x3B
#define  SLOTIDX_TONE425               0x3C
#define  SLOTIDX_TONE450               0x3D
#define  SLOTIDX_TONEMIXED             0x3E
#define  SLOTIDX_SILENCE               0x3F
#define  SLOTIDX_MOH                   0x40
#define  SLOTIDX_SPECDIALTONE          0x41

#endif /* _BLK_PRIV_H */
