/*--------------------------------------------------------------------------------*\
 * Achtung! Diese Datei muss ebenfalls im pcmlink-Treiber/VPE/DSP verwendet werden!
\*--------------------------------------------------------------------------------*/
#ifndef __fpga_memshared_h__
#define __fpga_memshared_h__

#include "c55_interface.h"

#ifndef _TYPEDEF_UINT32_
#define _TYPEDEF_UINT32_

#ifdef __TMS320C55X__
typedef unsigned long uint32;
typedef signed long sint32;
#else /*--- #ifdef __TMS320C55X__ ---*/
typedef unsigned int uint32;
typedef signed int sint32;
#endif
#endif

/*--- ISDN-Loesung: ---*/
#define VOIP_FIFO_SIZE              (64 * sizeof(short))

/*--- Anzahl der 16 Bit Timeslots in Abhengigkeit von Elementsize (nur 16 und 32 Bit Support) ---*/
#define VOIP_TIMESLOTS(slots, el_size)       ((el_size == 1) ? (slots) : \
                                              (el_size == 2) ? (slots + 0x3) & ~0x3 : 0) /*--- Anzahl der 16 Bit Timeslots in Abhengigkeit von Elementsize ---*/
#define VOIP_ELEMENTFRM(slots, el_size)      (VOIP_TIMESLOTS(slots, el_size) / (1 << ((el_size) - 1)))
#define VOIP_ELEMENTNMB(slots, el_size)      ((VOIP_ELEMENTFRM(slots, el_size) * VOIP_FIFO_SIZE) / sizeof(short))

#define BKANAL_FIFOSIZE     (64 * 2)
#define DKANAL_FIFOSIZE     (16)

/*--- Nachtlichrepeater: ---*/
#define LEDCTRL_XTIME           2
#define LEDCTRL_FIFO_SIZE       (LEDCTRL_XTIME * 64 * sizeof(short))        /*--- nur alle x * 8 msec ---*/
#define LEDCTRL_ELEMENTSIZE     1      /*--- 16 Bit ---*/
#define LEDCTRL_ELEMENTNMB(slots)   (((slots)  *  LEDCTRL_FIFO_SIZE ) / (1 << (sizeof(short) - LEDCTRL_ELEMENTSIZE)))
#define LEDCTRL_ELEMENTFRM(slots)   ((slots) / (2 - LEDCTRL_ELEMENTSIZE))
#define AUDIO_SLOTS             12

#define ADDRESS_SLOT            0 
#define DATA_SLOT0              1
#define DATA_SLOT1              2
#define DATA_ADDR_OFFSET        3

#define MAX_LOGICAL_CHAN       32
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _ulchan_codecchan {
#if 0
#if ENDIAN_SWAP == 1
    uint32 codec_chan:8;   /*--- 0xFF: keine CodecChan-Zuordnung ---*/
    uint32 fifo_size:8;
    uint32 fifo_index:16;  /*--- Position im FIFO (ByteZugriff) ---*/
#else/*--- #if ENDIAN_SWAP == 1 ---*/
    unsigned char  codec_chan   /*--- 0xFF: keine CodecChan-Zuordnung ---*/
    unsigned char  fifo_size;
    unsigned short fifo_index;  /*--- Position im FIFO (ByteZugriff) ---*/
#endif/*--- #else ---*//*--- #if ENDIAN_SWAP == 1 ---*/
#endif
    uint32 codec_chan;   /*--- 0xFF: keine CodecChan-Zuordnung ---*/
    uint32 fifo_size;
    uint32 fifo_index;  /*--- Position im FIFO (ByteZugriff) ---*/
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _fpgadma_bufferconfig {
    unsigned char *pDMASlots[2];   /*--- Load und Reload-Buffer ---*/
    volatile uint32 ActReloadIndex;   /*--- zu behandelnder Buffer ---*/    
};
/*--------------------------------------------------------------------------------*\
 * Notwendig fuer die No-EMIF-Loesung 
\*--------------------------------------------------------------------------------*/
#define MAX_TDMREGISTER_ADDR          0x64 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _fpga_registerentry {
    uint32         Value;
#if ENDIAN_SWAP == 1
    unsigned short TimeDiff;    /*--- Abstand zum letzten Registerwrite merken: dieser darf im DSP nicht unterschritten werden! ---*/
    unsigned short addr_idx;
#else/*--- #if ENDIAN_SWAP == 1 ---*/
    unsigned short addr_idx;
    unsigned short TimeDiff;    /*--- Abstand zum letzten Registerwrite merken: dieser darf im DSP nicht unterschritten werden! ---*/
#endif/*--- #else ---*//*--- #if ENDIAN_SWAP == 1 ---*/
};

#define REGISTER_QUEUESIZE          64
#define REGISTER_QUEUESIZEMASK      (REGISTER_QUEUESIZE - 1)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _fpga_register {
    struct _fpga_registerentry fpgareg[REGISTER_QUEUESIZE];
#if ENDIAN_SWAP == 1
    volatile unsigned short write_idx;
    volatile unsigned short read_idx;
#else/*--- #if ENDIAN_SWAP == 1 ---*/
    volatile unsigned short read_idx;
    volatile unsigned short write_idx;
#endif/*--- #else ---*//*--- #if ENDIAN_SWAP == 1 ---*/
    volatile uint32 Value[MAX_TDMREGISTER_ADDR / 4 + 1];
    volatile uint32 ReadMaskValid;
    volatile uint32 SlotFailure;
};

/*--- wird vom C55/VPE gesetzt ---*/
#define PCMBUS_SUPPORTFLAG(Dtmf, MaxEcChan, MaxCodecChan, MaxTEChan, MaxNTChan, MaxDectChan, MaxSlicChan, MaxPotsChan, Uk0, MaxAudio) (\
                                                                           ((uint32)(Dtmf)         << 28) | \
                                                                           ((uint32)(MaxAudio)     << 26) | \
                                                                           ((uint32)(MaxEcChan)    << 22) | \
                                                                           ((uint32)(MaxCodecChan) << 17) | \
                                                                           ((uint32)(MaxNTChan)    << 13) |\
                                                                           ((uint32)(MaxTEChan)    << 9)  |\
                                                                           ((uint32)(MaxDectChan)  << 5)  |\
                                                                           ((uint32)(MaxSlicChan)  << 2)  |\
                                                                           ((uint32)(MaxPotsChan)  << 1)  |\
                                                                           ((uint32)(Uk0)          << 0)  |\
                                                                           0)

/*------------------------------------------------------------------------------------------*\
 * Shared Memory Schnittstelle fuer DSP und/oder MIPS-Lösung
 * Achtung! Auf diese Struktur darf vom Host und DSP/VPE nur uncached zugegriffen werden!
\*------------------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips {
    struct _fpgadma_bufferconfig RxDMABuffer;           /*--- vom DSP: die Buffer, zum DSP: ActReloadIndex ---*/
    struct _fpgadma_bufferconfig TxDMABuffer;           /*--- vom DSP: die Buffer, zum DSP: ActReloadIndex ---*/    
    uint32 TimeSlots;                                   /*--- vom DSP: Anzahl der Timeslots pro Framesync ---*/
    uint32 SupportFlag;
    uint32 Version;
    struct _ulchan_codecchan *UlChanToCodecChan;        /*--- vom DSP: liefert MIPS zum ulChannel den Codec-Channel und die Position im FIFO-Buffer ---*/
    volatile void *MsgToMipsData;                       /*--- vom DSP: Pointer zur Signalisierung von DTMF, Fw-Version etc. ---*/
    volatile uint32 MsgToMipsDataLen;                   /*--- vom DSP: Pointer zur Signalisierung von DTMF, Fw-Version etc. ---*/
    volatile uint32 MsgReq;                             /*--- vom MIPS: (frueher Ctrl-Chan) ---*/
    volatile uint32 MsgResp;                            /*--- vom DSP:  (frueher Ctrl-Chan) ---*/
    void * volatile *TxData;                            /*--- vom DSP: Pointer auf Tx-Daten ---*/
    void * volatile *RxData;                            /*--- vom DSP: Pointer auf Rx-Daten ---*/
    uint32 TxOpenMask;                                  /*--- Bitmaske (vom MIPS gesetzt) welcher TxChannel offen ---*/
    uint32 RxOpenMask;                                  /*--- Bitmaske (vom MIPS gesetzt) welcher RxChannel offen ---*/
    uint32 EcMask;                                      /*--- Bitmaske (vom MIPS gesetzt) welche Fifo-Buffer EC verwenden sollte (nicht garantiert) ---*/
    uint32 DSP_OVR;
    uint32 DSP_XDU;
    volatile uint32 Reserved;
    volatile uint32 TxReadyChan;                        /*--- Bitmaske (vom MIPS gesetzt) welche Fifo-Buffer valid  ---*/
    volatile uint32 RxReadyChan;                        /*--- Bitmaske (vom DSP gesetzt) welche Fifo-Buffer valid ---*/ 
    struct _fpga_register PCMRegister;
};
/*--- implizit vorgegeben: Audiodaten hinter Fifodaten ---*/
#define AUDIO_DATA_POINTER(a) ((a)->RxData > (a)->TxData ? (unsigned long)(a)->RxData + ((unsigned int)(a)->RxData - (unsigned long)(a)->TxData) : \
                                                           (unsigned long)(a)->TxData + ((unsigned int)(a)->TxData - (unsigned long)(a)->RxData))

/*-------------------------------------------------------------------------------------*\
 * Control-Channel-Message
 *
 *     ...debug           - Debug-Informationen
 *     ...lifetime_req    - Lebenszeichen abfragen
 *     ...lifetime_resp   - Lebenszeichen senden
 *     ...activate_req    - Ctrl-Kanal-Aktivierung fordern   
 *     ...activate_resp   - Ctrl-Kanal-Aktivierung bestaetigen
 *     ...deactivate_req  - Ctrl-Kanal-Deaktivierung fordern
 *     ...deactivate_resp - Ctrl-Kanal-Deaktivierung bestaetigen
 *     ...powerdown_req   - vom MIPS: gehe für ca. 100 msec in den SUSPEND-Mode (DMA inaktiv!)
 *     ...powerup_req     - vom UBIK2: hebt den Powerdown-Modus wieder auf, erwartet neuen
 *                                     powerdown_req, falls weiterhin Powerdown
\*-------------------------------------------------------------------------------------*/
enum _pcmlink_ulctrlchan_msg {
    ulctrl_msg_debug = 0,
    ulctrl_msg_lifetime_req,
    ulctrl_msg_lifetime_resp,
    ulctrl_msg_activate_req,
    ulctrl_msg_activate_resp,
    ulctrl_msg_deactivate_req,
    ulctrl_msg_deactivate_resp,
    ulctrl_msg_powerdown_req,
    ulctrl_msg_powerup_req
};
#ifndef __KERNEL__
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _chan_message_dsptomips {
    uint32 TriggerCount;
    uint32 DSP_XDU;
    uint32 DSP_OVR;
    uint32 MIPS_OVR;
    uint32 ulRxMask;
    /*--- variable Anzahl _chan_dtmf; ---*/
};
/*-------------------------------------------------------------------------------------*\
 * als Alternative zu _chan_message_dsptomips (Config-Info beim Startup)
\*-------------------------------------------------------------------------------------*/
struct _chan_configmsg_dsptomips {
    uint32 SupportFlag;
    uint32 svnVersion;       
    uint32 Reserved1;
    uint32 Reserved2;
    uint32 Flag;         /*--- muss -1 sein, zur Erkennung, dass keine struct _chan_message_dsptomips ---*/
};
#endif/*--- #ifndef __KERNEL__ ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned fpgareg_queue_ovr(struct _fpga_register *p) {
    return ((p->write_idx + 1) & REGISTER_QUEUESIZEMASK) == p->read_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned fpgareg_queue_contents(struct _fpga_register *p) {
    return p->write_idx != p->read_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void fpgareg_queue_write(struct _fpga_register *p, uint32 Value, unsigned short addr_idx, unsigned short TimeDiff) {
    struct _fpga_registerentry *pfpgareg = &p->fpgareg[p->write_idx];
    register unsigned short tmp;
    pfpgareg->Value     = Value;
    pfpgareg->addr_idx  = addr_idx;
    pfpgareg->TimeDiff  = TimeDiff;
    tmp = (p->write_idx + 1) & REGISTER_QUEUESIZEMASK;
    /*--- avm_DebugPrintf("queue_write:  idx %d %d(%x)>", tmp, pfpgareg->TimeDiff, pfpgareg->addr_idx * 4); ---*/
    p->write_idx = tmp;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short fpgareg_queue_peektimediff(struct _fpga_register *p) {
    struct _fpga_registerentry *pfpgareg = &p->fpgareg[p->read_idx];
    return pfpgareg->TimeDiff;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline uint32 fpgareg_queue_read(struct _fpga_register *p, unsigned short *addr_idx) {
    struct _fpga_registerentry *pfpgareg = &p->fpgareg[p->read_idx];
    register unsigned int tmp;
    tmp         = (p->read_idx + 1) & REGISTER_QUEUESIZEMASK;
    *addr_idx   = pfpgareg->addr_idx;
    p->read_idx = tmp;
    return pfpgareg->Value;
}
#endif/*--- #ifndef __fpga_memshared_h__ ---*/
