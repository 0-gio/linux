/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
\*--------------------------------------------------------------------------------*/
#if !defined(__pcm_route_intern_h__)
#define __pcm_route_intern_h__

#if defined(__KERNEL__)
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/sched.h>
#include <linux/init.h>
#if !defined(PCM_LINK)
#include <linux/ubik2_debug.h>
#define  STD_PRINTF(arg)  ubik2_DebugPrintf arg 
#define  EC_PRINTF(arg)  ubik2_DebugPrintf arg 
#define  SYNC_PRINTF(arg) __printk arg 
#else/*--- #if !defined(PCM_LINK) ---*/
#include <linux/avm_debug.h>
#define  STD_PRINTF(arg)  avm_DebugPrintf arg
#define  EC_PRINTF(arg)  printk arg
/*--- #define  STD_PRINTF(arg)  __printk arg ---*/
#define  SYNC_PRINTF(arg)  __printk arg
#endif/*--- #else ---*//*--- #if !defined(PCM_LINK) ---*/

#if defined(PCMLINK_NO_VOICE_DSP)
#define DSP_TO_MIPS_ADDR(x)     (void *)(x)
#else/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
/*--- Fixme OHIO-DSP ---*/
#define DSP_TO_MIPS_ADDR(x)     (void *)((x) == NULL ? NULL : ((unsigned int)(x) & 0x000FFFFF) | 0xA1C00000)
#endif/*--- #else ---*//*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/

#endif/*--- #if defined(__KERNEL__) ---*/

#if defined(__DSP__)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern void DebugPrintf(const char *format, ...);
#define  STD_PRINTF(arg)  DebugPrintf arg 
#define  EC_PRINTF(arg)  DebugPrintf arg 
#define  SYNC_PRINTF(arg) DebugPrintf arg 

#endif/*--- #if defined(__DSP__) ---*/

#if defined(MAINTEST)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define STD_PRINTF(arg)  printf arg
#define EC_PRINTF(arg)  printf arg
#define SYNC_PRINTF(arg) printf arg 

#if defined(__BIG_ENDIAN) && defined(__LITTLE_ENDIAN)
#if __BYTE_ORDER == __BIG_ENDIAN
#undef __LITTLE_ENDIAN
#else
#undef __BIG_ENDIAN
#endif
#endif

#define LOCK()
#define UNLOCK()

#define DSP_TO_MIPS_ADDR(x)     (void *)(x)
static inline	unsigned short 	 GetUnkownCodecChannel_MIPS( void ){return 0;}
#endif/*--- #if defined(MAINTEST) ---*/

#if !defined(NDEBUG)
#define DBG_ERR          STD_PRINTF
#ifndef assert
#define assert(a)        if(!(a)) SYNC_PRINTF(("assert(%s) %s:%u\n", #a,  __FILE__, __LINE__))
#endif/*--- #ifndef assert ---*/
#else/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg)
#ifndef assert
#define assert(a) 
#endif/*--- #ifndef assert ---*/
#endif

#ifndef NULL
#define NULL    ((void *)0)
#endif/*--- #ifndef NULL ---*/

#if !defined(PCMROUTE_MAXSLOTENTRIES)
#define MAX_SLOTENTRIES       (45U)
#else/*--- #ifndef(PCMROUTE_MAXSLOTENTRIES) ---*/
#define MAX_SLOTENTRIES       PCMROUTE_MAXSLOTENTRIES
#endif/*--- #ifndef(MAX_SLOTENTRIES) ---*/

#define MAX_LISTENTRIES       (MAX_SLOTENTRIES * 2U)
#define MAX_SLOTQUEUEENTRIES  (128U)
#define MAX_CSTRUCTENTRIES    (4U)

#define MAX_TXBLKBUFFERSIZE   ((unsigned) \
                              ((2 * 16) +      /*--- 2 D-Kanaele ---*/\
                              (8 * 128) +      /*---  alle Hw-Kanaele ---*/\
                              (3 * 256)        /*--- Durchwahl etc. und 16 KHz-Reserve ---*/ \
                              ))
#define MAX_RXBLKBUFFERSIZE   ((unsigned) \
                              ((2 * 16) +      /*--- 2 D-Kanaele ---*/\
                              (8 * 128) +      /*---  alle Hw-Kanaele ---*/\
                              (8 * 64) +       /*--- jedem HwKanal sein MultiSlot ---*/\
                              (3 * 256)        /*--- Durchwahl etc. und 16 KHz-Reserve ---*/ \
                              ))
#define PCMROUTER_INITPART_SLOTLIST       0x8000U
/*--------------------------------------------------------------------------------*\
 * diese Liste wird immer durchgearbeitet
\*--------------------------------------------------------------------------------*/
struct _slotlistentry {
    unsigned char SourceIdx[2];  
    unsigned char SinkIdx;
    unsigned char SaveSourceIdx[2];       /*--- wenn SLOT_MULTISRC: hier den SourceIdx sichern (weiterhin diesen ChanRef verwenden!) ---*/
    struct _slotlistentry *next;
};

/*--------------------------------------------------------------------------------*\
 * pcmroute_ced.c
\*--------------------------------------------------------------------------------*/

typedef struct faxtone {
    unsigned int Cnt2100; // in ms
    unsigned int Cnt;
    unsigned int CntANSam;
    sint32 DetOut;
    sint32 TDL[4];
    sint32 DL[4];
    uint32 ymean[2];
    uint32 power[2];
    uint32 Ampl;
    unsigned short startfreq;
    unsigned char ANSam_ampl;
    unsigned char Is2100Hz;
    unsigned char IsANSam;
    unsigned char buf[LIN_TRANSFER_SIZE]; 
} FAX_TONE;

#if !defined(NDEBUG)
extern sint32 _pcmroute_ced(unsigned char slot_idx, enum _slotparameter CodecParam, FAX_TONE *CED_Handle, unsigned char **buf, unsigned short *plen);
#define pcmroute_ced(slot_idx, CodecParam, Vars, buf, plen) _pcmroute_ced(slot_idx, CodecParam, Vars, buf, plen) 
#else/*--- #if !defined(NDEBUG) ---*/
extern sint32 _pcmroute_ced(enum _slotparameter CodecParam, FAX_TONE *CED_Handle, unsigned char **buf, unsigned short *plen);
#define pcmroute_ced(dummy, CodecParam, Vars, buf, plen) _pcmroute_ced(CodecParam, Vars, buf, plen) 
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

#if defined(PCMROUTE_SUPPORT_LMR)
/*--------------------------------------------------------------------------------*\
 * pcmroute_lmr.c
\*--------------------------------------------------------------------------------*/
struct _pcmroute_lmr {
    unsigned char used;
    unsigned char slot;
    short level; 
    short thresh; 
    short res; 
    short max;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_lmralloc(struct _pcmroute_lmr *lmrtab, unsigned char slot);
void pcmroute_lmrfree(struct _pcmroute_lmr *lmr);
void pcmroute_lmr(struct _pcmroute_lmr *lmr, uint32 RxCodecParam, unsigned char *rxbuf, unsigned short rxlen);
short pcmroute_lmrsetgetlevel(struct _pcmroute_lmr *lmr, sint32 level);
void pcmroute_lmrreset(struct _pcmroute_lmr *lmr);

#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotconnection_list {
    struct _slotlistentry  *Anker;
    unsigned short SlotTabEntries;     /*--- gleichzeitig init-Flag - vom Kernel-Part setzen ---*/
    struct _slotentry_priv *pSlotTab;
    unsigned short MaxListEntries;
    struct _slotlistentrymem *pSlotList;
    int signalize;
};
/*--------------------------------------------------------------------------------*\
 * pcmroute_slotlist.c
\*--------------------------------------------------------------------------------*/
void pcmroute_slotconnectionlist_init(struct _slotconnection_list *pscl, 
                                      unsigned short SlotTabEntries, 
                                      struct _slotentry_priv *pSlotTab,
                                      unsigned short MaxListEntries,
                                      struct _slotlistentrymem *pSlotList,
                                      int signalize
                                      );
void pcmroute_slotconnectionlist_exit(struct _slotconnection_list *pscl);
struct _slotlistentry *pcmroute_findslot_by_sink(struct _slotconnection_list *pscl, struct _slotlistentry **last, unsigned int slot);
void pcmroute_resetimeslot_duplex(struct _slotconnection_list *pscl, unsigned char slot);
void pcmroute_restoretimeslot_duplex(struct _slotconnection_list *pscl, unsigned char sinkslot);
void pcmroute_settimeslot(struct _slotconnection_list *pscl, unsigned char sinkslot, unsigned char Rx, unsigned char Rx2);
void pcmroute_resetmultislot(struct _slotconnection_list *pscl, unsigned char slot);
void pcmroute_setrxtimeslot(struct _slotconnection_list *pscl, unsigned char OldRx, unsigned char NewRx);
unsigned char pcmroute_get_realsource_idx(struct _slotconnection_list *pscl, struct _slotlistentry *pslotlist, unsigned char idx);
unsigned char pcmroute_findslot_as_source(struct _slotconnection_list *pscl, unsigned char sinkslot, unsigned int flag);
unsigned char pcmroute_checkduplex_connection(struct _slotconnection_list *pscl, unsigned char slot);
unsigned int pcmroute_numconnectedwithsrc(struct _slotconnection_list *pscl, unsigned char src_idx, unsigned char num);
void pcmroute_userset(struct _slotconnection_list *pscl, unsigned int sink_idx, unsigned int rx1_idx, unsigned int rx2_idx);
int pcmroute_ismultisrcslot(struct _slotconnection_list *pscl, unsigned int slot_idx);
unsigned int pcmroute_is_slot_activ(struct _slotconnection_list *pscl, unsigned int slot, unsigned int fast);


#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
/*--------------------------------------------------------------------------------*\
 * pcmroute_dtmfscan.c
\*--------------------------------------------------------------------------------*/
struct _pcmroute_dtmfscan {
    unsigned char used;
    unsigned char slot;
    unsigned char bkanal;
    unsigned char deleteSample;
    unsigned int  delay_idx;
    unsigned char delaybuf[2][MAX_ROUTING_BUFFERSIZE]; /*--- falls deleteSample gesetzt muss DTMF-Buffer um 8 Mswec verzoegert werden ---*/
    uint32 CodecParam;
};
void pcmroute_dtmfscan_init(void);
unsigned char pcmroute_dtmfscanalloc(struct _pcmroute_dtmfscan *dtmfscantab, unsigned char slot, unsigned char deleteSample);
void pcmroute_dtmfscanfree(struct _pcmroute_dtmfscan *dtmfscan);
void pcmroute_dtmfscan(struct _pcmroute_dtmfscan *dtmfscan, uint32 RxCodecParam, unsigned char **rxbuf, unsigned short *rxlen);
/*--------------------------------------------------------------------------------*\
 * ret: 1 DTMF-Scanner filtert DTMF's
\*--------------------------------------------------------------------------------*/
inline static int pcmroute_dtmfscan_filtermode(struct _pcmroute_dtmfscan *dtmfscan) {
    return dtmfscan->deleteSample;
}
unsigned char pcmroute_dtmffind_slotidx(struct _pcmroute_dtmfscan *dtmfscantab, unsigned char bkanal);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/

#if defined(PCMROUTE_SUPPORT_DTMFGEN)
#define PCMROUTE_DTMFGENTAB_SAMPLECOUNT 800
/*--------------------------------------------------------------------------------*\
 * pcmroute_dtmfgen.c
\*--------------------------------------------------------------------------------*/
struct _pcmroute_dtmfgen {
    unsigned char ToneIdx;
    unsigned char gain:7;
    unsigned char ignore_rxoff:1;
    unsigned short SampleIdx;
    unsigned short StartFreq1;
    unsigned short StartFreq2;
};
unsigned char *pcmroute_dtmfgen(struct _pcmroute_dtmfgen *dtmfgen, unsigned short length);
char pcmroute_dtmf_getchar(unsigned char dtmf_id);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/

void pcmroute_sintone(unsigned short tonefreq, unsigned short *startfreq, short *buffer, unsigned short amp, unsigned int smp_offset, unsigned int smp_cnt);
short pcmroute_sin(unsigned short freq, unsigned short smp_freq);
unsigned short pcmroute_tonefreq(unsigned short freq, unsigned short smp_freq);

extern const signed short pcmrouter_convpcm_8to16[256];

/*--------------------------------------------------------------------------------*\
 * intecho.c, fft.c, echok.c
\*--------------------------------------------------------------------------------*/
#if defined(PCMROUTE_SUPPORT_EC)
struct _pcmroute_eccancel {
    unsigned char used;
    unsigned char slot;
    unsigned char bkanal;
    unsigned char retrain;
    uint32  oldparam;
    uint32  TimerCount;
    uint32  CodecParam;
    short EcRxCount, EcTxCount;
    short dstbuf[MAX_ROUTING_BUFFERSIZE / sizeof(short)];
};
void pcmroute_ecinit(struct _pcmroute_eccancel *eccanceltab);
unsigned char pcmroute_ecalloc(struct _pcmroute_eccancel *eccanceltab, unsigned char slot, uint32 slotparam, unsigned short force_retrain);
void pcmroute_ecfree(struct _pcmroute_eccancel *eccancel);
void pcmroute_ectx(struct _pcmroute_eccancel *peccancel, uint32 rxtxCodecParam, unsigned char *txbuf, unsigned short txlen);
void pcmroute_ecrx(struct _pcmroute_eccancel *peccancel, uint32 rxtxCodecParam, unsigned char **rxbuf, unsigned short rxlen);
void pcmroute_ecviolation(struct _pcmroute_eccancel *peccancel, unsigned int violation);
#define NUM_EC_INSTANCES    PCMROUTE_SUPPORT_EC

#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/

/*--------------------------------------------------------------------------------*\
 * pcmroute_plc.c
\*--------------------------------------------------------------------------------*/
#if defined(PCMROUTE_SUPPORT_PLC)
struct _pcmroute_plc {
    unsigned char used;
    unsigned char slot;
    unsigned char bkanal;
    uint32        CodecParam;
    uint32        plc_count;
    uint32        ts_count;
    unsigned short plc_block;
    signed short outbuf[MAX_ROUTING_BUFFERSIZE / sizeof(short)];
};
void pcmroute_plcfree(struct _pcmroute_plc *plc);
unsigned char pcmroute_plcalloc(struct _pcmroute_plc *plctab, unsigned char slot);
void pcmroute_plc(struct _pcmroute_plc *plc, enum _slotparameter *RxCodecParam, unsigned char **rxbuf, unsigned short *rxlen);
void plc_stat(void);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/

#if defined(PCMROUTE_SUPPORT_DECTFILTER)
/*--- pointerbasierend -> smp_conv, g722 ---*/
void dectfilter_modify_two_samples(void *_dectfilter, short *samples);
void dectfilter_epilog(void *_dectfilter, short *buf);
short *dectfilter_getbuffer(void *_dectfilter);
short *dectfilter_lin(void *_dectfilter, short *src, unsigned int len);
void dectfilter_onoff(unsigned int on);
void dectfilter_freeprepared(void);
void dectfilter_modify_two_samples(void *_dectfilter, short *samples);

void pcmroute_dectfilterinit(unsigned char firstslot);

/*--- handlebasierend: pcmroute ---*/
unsigned char pcmroute_getdectfilterslot(unsigned char handle);
unsigned int pcmroute_dectfiltercount(unsigned char handle, unsigned short *gainfiltercnt, unsigned short *dectfilter_cnt);
void *pcmroute_dectfilterinstance(unsigned char handle);
unsigned char pcmroute_dectfilteralloc(unsigned char slot);
void pcmroute_dectfilterfree(unsigned char slot);
unsigned int pcmroute_dectfilterframefailed(unsigned char slot);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned pcmroute_dectfilteractive(unsigned char handle) {
    if(handle == 0) {
        return 0;
    }
#if defined(CONFIG_MIPS_UR8)
    return pcmroute_dectfilterframefailed(handle - 1);
#else/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    /*--- kein DECT-Filter nutzen! ---*/
    return 0;    
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/

#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_codec {
    unsigned char used;
    unsigned char slot;
    unsigned char datastop;           /*--- keine Daten mehr von der Quelle ---*/
    unsigned char g722transp_decoder; /*--- fuer Quelle: G722  transparent vom Decoder bekommen ---*/
    enum _capicodec_id codec_id;
    uint32 CodecParam;
    void *handle;
    struct _capicodec_openparam param;
    struct _capicodec_ctrlstruct *pcapicodec_ctrlstructtab;
    unsigned int (*get_codec)(void *handle);  /*--- nur fuer codec_id_flexible ---*/
};
unsigned char pcmroute_codecalloc(struct _capicodec_ctrlstruct *codeccallbacktab, struct _pcmroute_codec *codectab, unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param);
void pcmroute_codecfree(struct _pcmroute_codec *codec);
uint32 pcmroute_codecdecodefromsrc(struct _pcmroute_codec *inst, uint32 *slotparam, unsigned char **inoutbuf, unsigned short *inoutlen, unsigned char **param);
unsigned short pcmroute_codecencodetosink(struct _pcmroute_codec *inst, uint32 slotparam, unsigned char *inoutbuf, unsigned short inlen);
void pcmroute_codecsignalize(struct _pcmroute_codec *codec, unsigned int param);
void pcmroute_codec_postprocess(struct _capicodec_ctrlstruct *codeccallbacktab);
unsigned int pcmroute_codec_is_g722_encoder(struct _pcmroute_codec *inst);
unsigned char pcmroute_getcodecslot(struct _pcmroute_codec *codectab);
void pcmroute_setcodecslot_g722transp(struct _pcmroute_codec *codectab, unsigned g722transp);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int pcmroute_codecfilter_datastopped(struct _pcmroute_codec *inst) {
    return inst->datastop;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_entry_timeslot {
    unsigned char SourceIdx[2];  
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_entry_dtmftone {
    unsigned char toneidx;  
    char gain;  
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_entry_slotparam {
    enum _slotparameter txCodecParam;
    enum _slotparameter rxCodecParam;
    enum _slotparameter rxtxCodecParamMask;  /*--- nur fuer die Feature-Bits SLOT_NO_EC, SLOT_CED_NO_ANSam ---*/    
    unsigned short context;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_entry_userparam {
    unsigned char UserData[16];
};
#if defined(PCMROUTE_SUPPORT_CODECS)
struct _slotqueue_entry_codecparam {
    enum _capicodec_id codec_id;
    struct _capicodec_openparam param;
};
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_contents_to_router {
    enum { set_timeslot       = 0,
           set_slotparam      = 1,
           set_slotparam_feat = 2,
           set_userparam      = 3,
           set_txrxonoff      = 4, 
           set_rxtimeslot     = 5,
           reset_multislot    = 6,
           set_dtmftone       = 7,
           set_codec          = 8,
           set_plc            = 9,
           set_ec             = 10,
           set_dtmfscan       = 11,
           set_lmr            = 12,
           set_eq             = 13,
           unset_eq           = 14,
           reset_timeslot_duplex   = 15,
           restore_timeslot_duplex = 16,
           refresh_timeslot = 17,
    } typ;
    unsigned char slot;
    union _typedata {
        struct _slotqueue_entry_timeslot timeslot;
        struct _slotqueue_entry_slotparam slotparam;
        struct _slotqueue_entry_userparam userparam;
        struct _slotqueue_entry_dtmftone dtmftone;
        struct _pcmroute_eq eq;
#if defined(PCMROUTE_SUPPORT_CODECS)
        struct _slotqueue_entry_codecparam codecparam;
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
        uint32 MiscParam;
    } typstruct;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_to_router {
    volatile unsigned char read_idx;
    volatile unsigned char write_idx;
    struct _slotqueue_contents_to_router queue[MAX_SLOTQUEUEENTRIES];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_contents_from_router {
    enum { dtmf_ind             = 0,
           usersettimeslot_ind  = 1
    } typ;
    unsigned char slot;
    union {
        unsigned char dtmf;
        struct _user_settimeslotparam user_settimeslotparam;
    } typstruct;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotqueue_from_router {
    volatile unsigned char read_idx;
    volatile unsigned char write_idx;
    struct _slotqueue_contents_from_router queue[MAX_SLOTQUEUEENTRIES];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _rxtmp_param {
    unsigned char *buf;
    enum _slotparameter CodecParam;                 /*--- falls SLOT_CODEC, so steht im oberen Highword die Laenge ---*/
    void (*rxfree_slotdata)(unsigned char slot_idx, uint32 RefChan);  /*--- Callback zum Freigeben der Daten ---*/
    unsigned short len;                             /*---- nur fuer SLOT_CODEC ---*/
    uint32 RefChan;                                 /*--- wichtig fuer MULTI_SLOT: RefChan von der Senke ---*/
    unsigned char slot_idx;                         /*--- wichtig fuer MULTI_SLOT: die Senke ---*/   
};
#if defined(PCMROUTE_SUPPORT_PLC)
#define xxx_PCMROUTE_SUPPORT_PLC (PCMROUTE_SUPPORT_PLC << 0)    
#else/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#define xxx_PCMROUTE_SUPPORT_PLC 0  
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
#define xxx_PCMROUTE_SUPPORT_LMR (PCMROUTE_SUPPORT_LMR << 4)    
#else/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#define xxx_PCMROUTE_SUPPORT_LMR 0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
#define xxx_PCMROUTE_SUPPORT_EC (PCMROUTE_SUPPORT_EC << 8)
#else/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#define xxx_PCMROUTE_SUPPORT_EC 0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
#define xxx_PCMROUTE_SUPPORT_DTMFSCAN (PCMROUTE_SUPPORT_DTMFSCAN << 12)
#else/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#define xxx_PCMROUTE_SUPPORT_DTMFSCAN 0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
#define xxx_PCMROUTE_SUPPORT_G722_64 (PCMROUTE_SUPPORT_G722_64 << 16)
#else/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#define xxx_PCMROUTE_SUPPORT_G722_64 0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
#define xxx_PCMROUTE_SUPPORT_CODECS (PCMROUTE_SUPPORT_CODECS << 20)
#else/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#define xxx_PCMROUTE_SUPPORT_CODECS 0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
#define xxx_PCMROUTE_SUPPORT_DTMFGEN (1 << 30)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define xxx_PCMROUTE_SUPPORT_DTMFGEN  0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#if defined(PCMROUTE_SUPPORT_16KHZ)
#define xxx_PCMROUTE_SUPPORT_16KHZ  (1 << 31)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define xxx_PCMROUTE_SUPPORT_16KHZ  0
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotcstructmem {
    unsigned char cstructbuf[63];
    unsigned char used;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotlistentrymem {
    struct _slotlistentry SlotEntry;
    unsigned char used;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _smp_downsample {
    short filter_state;
    short last_outsample;
    short last_insample;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define NZEROS 4
#define NPOLES 4
struct _smp_downupsample {
    sint32 xv[NZEROS];    /*--- Butterworth-Filter 4-ter Ordnung ---*/
    sint32 yv[NPOLES];
    sint32 in;
    sint32 out;
    short filter_state; /*--- extra antialiasing beim downsampling ---*/
    unsigned char idx;
};
/*--------------------------------------------------------------------------------*\
 * private
\*--------------------------------------------------------------------------------*/
struct _smp_convparam {
#define USE_SAVED_FLAG  0x8000
#define USE_SAVED_MASK  0x7FFF
    short use_saved;
    struct _smp_downupsample saved;
    struct _smp_downupsample filter; /*--- "Gedaechtnis fuer naechsten Aufruf" ---*/
    unsigned char *dst;
    unsigned char *src;
    unsigned short len;                 /*--- Source ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
    void *inst_g722;
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    void *inst_eq;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    void *inst_dectfilter;             /*--- nur wirksam bei lin -> lin und g722/i22 -> lin16  ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
};
#if defined(PCMROUTE_SUPPORT_16KHZ)
#if !defined(PCMROUTE_SUPPORT_G722_64)
#define SAMPLE_CONV_DIM        4 
#else/*--- #if !defined(PCMROUTE_SUPPORT_G722_64) ---*/
#define SAMPLE_CONV_DIM        6
#endif/*--- #else ---*//*--- #if !defined(PCMROUTE_SUPPORT_G722_64) ---*/
#else /*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define SAMPLE_CONV_DIM        2 
#endif/*--- #else  ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

#define SAMPLEMATRIX_MASK 0x7

#if defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
 * pcmroute_g722.c
\*--------------------------------------------------------------------------------*/
void *g722_newinst(void);
void g722_freeallinst(void);
int g722_allocsize(void);
void g722_encoderinit(void *_s);
void g722_decoderinit(void *_s);
void g722_qmf_tx(short xin0, short xin1, short *xl, short *xh, void *s);
short g722_lsbcod(short xl, void *s);
short g722_hsbcod(short xh,  void *s);
signed short *g722_decode_lin16(unsigned char *src, unsigned short inlen, void *_s, void *_dectfilter);
signed short *i722_decode_lin16(short *src, unsigned short inlen, void *_s);
void g722_freeprepared(void);
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotentry_priv {
    uint32 RefChan;                    /*--- RefHandle ---*/   
    enum _slotparameter rxCodecParam;  /*--- Quellparameter ---*/
    enum _slotparameter txCodecParam;  /*--- Senke-Parameter ---*/
    void (*rxfree_slotdata)(unsigned char slot_idx, uint32 RefChan);   /*--- Callback zum Freigeben der Daten  ---*/
    unsigned short (*rxget_slotdata)(unsigned char slot_idx, uint32 RefChan, unsigned char **buf); /*--- Callback zum Abholen Daten waehrend des ganzen Tasklet-Aufrufs sind/muessen die Daten gültig sein! ---*/
    unsigned char *(*txalloc_slotdata)(unsigned char slot_idx, uint32 RefChan); /*--- Buffer aus Senke holen: NULL Senke gibt es nicht (z.B. bei Generatoren) ---*/
    void (*txput_slotdata)(unsigned char slot_idx, uint32 RefChan, unsigned short len); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param ! ---*/
    /*--- Callback fuer Userfilter: speziell in erster Linie fuer tuut_filter von POTS ---*/
    void (*userfilter)(unsigned char slot_idx, uint32 RefChan, uint32 RxCodecParam, unsigned char *buf, unsigned short len);
    void (*user_slotparam)(unsigned char slot_idx, uint32 RefChan, unsigned char *userdata); /*--- Callback: setze userparams ---*/
    /*--- private ---*/
    unsigned char PLC_Handle;          /*--- 0x0: PLC aus ---*/
    unsigned char DTMFScan_Handle;     /*--- 0x0: DTMF-Scan aus ---*/
    unsigned char DTMFSinkScan_Handle; /*--- 0x0: Sink-DTMF-Scan aus ---*/
    unsigned char LMR_Handle;          /*--- 0x0: LMR aus ---*/
    unsigned char EC_Handle;           /*--- 0x0: EC-Pfad aus ---*/
    unsigned char CODEC_Handle;        /*--- 0x0: Codecs aus ---*/
    unsigned char DECTFilter_Handle;   /*--- 0x0: Dectfilter aus ---*/
    unsigned char FilterOn;            /*--- eine von oberen Filtern oder userfilter an ---*/
    unsigned char RxOff;               /*--- globaler Schalter um Daten von diesem Slot komplett auszuschalten ---*/   
    unsigned char TxOff;               /*--- globaler Schalter um Daten zu diesem Slot komplett auszuschalten ---*/   
    unsigned char CEDDetect;           /*--- fuer den PLC und Clearmode - nach CED-Detection Fax-PLC fahren ---*/   
    FAX_TONE CED_Handle;               /*--- struct fuer CED-Detektor ---*/
    struct _smp_convparam smp_srcparam;
    struct _smp_convparam smp_sinkparam;
    void   *inst_eq;
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
    struct _pcmroute_dtmfgen dtmfgen;
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
};

#if !defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * Daten von der Blockebene
 * auf Kernel: actsize gesetzt und demandsize == 0: keinen Buffer mehr fuellen !
 * Offset ist dann auch ungueltig!!!!
\*--------------------------------------------------------------------------------*/
struct _pcmrouter_rxbuffer_blk {
    unsigned short actsize;        /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
    unsigned short demandsize;     /*--- wird vom Router gesetzt, auf 0 wenn "gefuellt" vom Kernel ---*/
    unsigned short offset;
};
/*--------------------------------------------------------------------------------*\
 * Daten zur Blockebene
\*--------------------------------------------------------------------------------*/
struct _pcmrouter_txbuffer_blk {
    unsigned short actsize;     /*--- wird vom Router gesetzt, auf 0 bei Freigabe vom Kernel ---*/
    unsigned short offset;
};

/*--------------------------------------------------------------------------------*\
 * Userfilter zur Blockebene (POTS)
\*--------------------------------------------------------------------------------*/
struct _pcmrouter_txbuffer_userfilter {
    /*--- uint32  RefChan;                ---*//*--- der RefChan der eigentlichen Quelle, wegen Zuordnung notwendig ---*/
    unsigned short actsize;        /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
    unsigned short offset;         
    /*--- unsigned char  slot_idx; ---*/
};
/*--------------------------------------------------------------------------------*\
 * Multislotdaten von der Blockebene
 * auf Kernel: actsize gesetzt und demandsize == 0: keinen Buffer mehr fuellen !
 * Offset ist dann auch ungueltig!!!!
\*--------------------------------------------------------------------------------*/
struct _pcmrouter_rxbuffer_multislot {
    uint32  RefChan;               /*--- der RefChan der eigentlichen Quelle, wegen Zuordnung notwendig ---*/
    unsigned short actsize;        /*--- wird vom Kernel gesetzt, auf 0 bei Freigabe vom Router ---*/
    unsigned short demandsize;     /*--- wird vom Router gesetzt, auf 0 wenn "gefuellt" vom Kernel ---*/
    unsigned short offset;         
    unsigned char  slot_idx;
};
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
struct _pcmrouter_convlentable  {
    unsigned short len;
    unsigned char pcm;
    unsigned char b16khz;
};
extern const struct _pcmrouter_convlentable pcmrouter_convtable[SAMPLE_CONV_DIM];
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pcmroute_getlenbycodecparam(enum _slotparameter CodecParam, unsigned char *pcm, unsigned char *b16khz) {
#if !defined(RESAMPLE_TEST) && !defined(CEBIT09_TEST)
    CodecParam &= SLOT_PARAM_CODEC_MASK;
    if(CodecParam >= SAMPLE_CONV_DIM) {
        assert(CodecParam >= SAMPLE_CONV_DIM);
        if(pcm) *pcm = 0;
        if(b16khz) *b16khz = 0;
        return 0;
    }
    if(pcm)    *pcm    = pcmrouter_convtable[CodecParam].pcm;
    if(b16khz) *b16khz = pcmrouter_convtable[CodecParam].b16khz;
    return pcmrouter_convtable[CodecParam].len;
#else/*--- #if !defined(RESAMPLE_TEST) ---*/
    return 0;
#endif/*--- #else ---*//*--- #if !defined(RESAMPLE_TEST) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pcmroute_getsmpcntbycodecparam(enum _slotparameter CodecParam) {
    unsigned char pcm;
    unsigned short len;
    len = pcmroute_getlenbycodecparam(CodecParam, &pcm, NULL);
    return len >> (1 - pcm);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_memshared {
    uint32 signature_a;             /*--- vom DSP zu setzen - im Kernel vergleichen mit define SIGNATURE_A (nur bei Uebereinstimmung starten!) ---*/
    uint32 signature_b;             /*--- vom DSP zu setzen - im Kernel vergleichen mit define SIGNATURE_B (nur bei Uebereinstimmung starten!) ---*/    
    struct _slotqueue_to_router   SlotQueueToRouter;
    struct _slotcstructmem        CStructToRouter[MAX_CSTRUCTENTRIES];  
    struct _slotconnection_list   SlotConnectionList;
    struct _slotlistentrymem      SlotList[MAX_LISTENTRIES];        /*--- als Pointer in _slotconnection_list-Struct ---*/
    struct _slotentry_priv        SlotTab[MAX_SLOTENTRIES];         /*--- als Pointer in _slotconnection_list-Struct ---*/
#if !defined(PCMLINK_NO_VOICE_DSP)
    struct _slotqueue_from_router SlotQueueFromRouter;
    struct _pcmrouter_rxbuffer_blk rx_blk[MAX_SLOTENTRIES];
    struct _pcmrouter_rxbuffer_multislot rx_multislot[MAX_SLOTENTRIES];
    struct _pcmrouter_txbuffer_blk tx_blk[MAX_SLOTENTRIES];
    unsigned char rxbuffer[MAX_RXBLKBUFFERSIZE]; /*-- der rx-Buffer fuer alle Blockebenen Zugriff per offset ---*/
    unsigned short rx_offset;                    /*-- der rx-offset-Value ---*/
    unsigned char txbuffer[MAX_TXBLKBUFFERSIZE]; /*-- der tx-Buffer fuer alle Blockebenen Zugriff per offset ---*/
    unsigned short tx_offset;                    /*-- der tx-offset-Value ---*/
    struct _pcmrouter_txbuffer_userfilter tx_userfilter[1];  /*--- userfilter - wird nur fuer POTS gebraucht ---*/
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
    struct _pcmroute_lmr lmrinstance[PCMROUTE_SUPPORT_LMR];
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
    struct _pcmroute_dtmfscan dtmfscaninstance[PCMROUTE_SUPPORT_DTMFSCAN];
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
    struct _pcmroute_eccancel ecinstance[PCMROUTE_SUPPORT_EC];
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
    struct _pcmroute_plc plcinstance[PCMROUTE_SUPPORT_PLC];
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
    struct _capicodec_ctrlstruct capicodec_ctrlstructtab[capicodec_max];
    struct _pcmroute_codec codecinstance[PCMROUTE_SUPPORT_CODECS]; 
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    unsigned short context;
};
#define MULTI_SLOT_ENTRIES(pmc)   (sizeof((pmc)->rx_multislot) / sizeof(struct _pcmrouter_rxbuffer_multislot))  

#define SIGNATURE_A() ((uint32)(xxx_PCMROUTE_SUPPORT_PLC |          \
                               xxx_PCMROUTE_SUPPORT_LMR |          \
                               xxx_PCMROUTE_SUPPORT_EC  |          \
                               xxx_PCMROUTE_SUPPORT_DTMFSCAN |     \
                               xxx_PCMROUTE_SUPPORT_G722_64  |     \
                               xxx_PCMROUTE_SUPPORT_CODECS   |     \
                               xxx_PCMROUTE_SUPPORT_DTMFGEN  |     \
                               xxx_PCMROUTE_SUPPORT_16KHZ    |     \
                               0))
#define SIGNATURE_B()  ((MAX_SLOTQUEUEENTRIES << 0) | \
                        (MAX_SLOTENTRIES      << 8) | \
                        ((unsigned short)sizeof(struct _pcmroute_memshared) << 16) |\
                       0)
/*--------------------------------------------------------------------------------*\
 * pcmroute.c
\*--------------------------------------------------------------------------------*/
struct _pcmroute_memshared *pcmroute_getsharedmem(void);

/*--------------------------------------------------------------------------------*\
 * pcmroute_shared.c
\*--------------------------------------------------------------------------------*/
void pcmroute_enqueue_fromrouter(struct _pcmroute_memshared *spcm, unsigned char slot, unsigned int typ, void *param, unsigned int paramlen);
void pcmroute_enqueue_torouter(struct _pcmroute_memshared *spcm, unsigned char slot, unsigned int typ, void *param, unsigned int paramlen);
const char *name_queueexectype(unsigned short typ);
const char *name_slot_codecparam(unsigned int CodecParam);
void *pcmroute_alloc_cstruct(struct _pcmroute_memshared *SharedMem, unsigned char *cstruct);
void pcmroute_free_cstruct(void *cstruct);
void pcmroute_memshared_routerinit(void);

/*--------------------------------------------------------------------------------*\
 * pcmroute_kernel.c /pcmroute_dsp.c
\*--------------------------------------------------------------------------------*/
void pcmroute_signalize_usersettimeslot(struct _user_settimeslotparam *usersettimeslotparam);
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
void pcmroute_dtmf_indication(unsigned char slot_idx, unsigned char dtmf);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
void pcmroute_signalize_codec_disconnectind(unsigned char slot, enum _capicodec_id codec_id, unsigned int error, unsigned char *param);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum e_Audio {
	AudioOff, AudioG711A, AudioG711u, AudioVAD, AudioCNG, AudioG729,
	AudioG722_64, AudioG722_56, AudioG722_48, AudioG7231,
	AudioGSM, AudioSpeex8, AudioSpeex16, Audio1015,
	AudioG726_16, AudioG726_24, AudioG726_32, AudioG726_40, AudioILBC_20, AudioILBC_30,
    AudioG7222, AudioLinear,
    AudioISDN,
    AudioG711A_16000, AudioG711u_16000, AudioLinear_16000,
    AudioClearMode,
    /* User by the answering machine. Fixed values for easier coding of the answering machine's
       persistant storage. */
	AudioSpeexNB3 = 30, AudioSpeexNB4 = 31, AudioSpeexNB5 = 32,
    AudioG722_64_Transp
};
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned char pcmroute_inc_idx(unsigned char idx, unsigned char max_idx) {
    idx++;
    if(idx >= max_idx) {
        return 0;
    }
    return idx;
}
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
/*--------------------------------------------------------------------------------*\
 * pcmroute_band3eq.c
\*--------------------------------------------------------------------------------*/
void *equalize_init(short lowfreq, short highfreq, short wb);
void equalize_change_wb(void *_es, short wb);
void equalize_setgain(void *_es, char lowgain, char midgain, char highgain);
short equalize_do(void *eq, short sample);
void equalize_norm(void *eq);
void equalize_freeinst(void *eq);
void equalize_freeall(void);
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/

/*--------------------------------------------------------------------------------*\
 * pcmroute_smpconv.c
\*--------------------------------------------------------------------------------*/
/*--- fuer Sample-Konvertierungsmatrix  ---*/
unsigned short lin_to_pcm(struct _smp_convparam *param);
unsigned short lin_to_lin16(struct _smp_convparam *param);
unsigned short lin_to_pcm16(struct _smp_convparam *param);
unsigned short lin_to_g722(struct _smp_convparam *param);
unsigned short pcm_to_lin(struct _smp_convparam *param);
unsigned short pcm_to_lin16(struct _smp_convparam *param);
unsigned short pcm_to_pcm16(struct _smp_convparam *param);
unsigned short pcm_to_g722(struct _smp_convparam *param);
unsigned short lin16_to_lin(struct _smp_convparam *param);
unsigned short lin16_to_pcm(struct _smp_convparam *param);
unsigned short lin16_to_g722(struct _smp_convparam *param);
unsigned short pcm16_to_lin(struct _smp_convparam *param);
unsigned short pcm16_to_pcm(struct _smp_convparam *param);
unsigned short pcm16_to_g722(struct _smp_convparam *param);
unsigned short g722_to_pcm(struct _smp_convparam *param);
unsigned short g722_to_lin(struct _smp_convparam *param);
unsigned short g722_to_lin16(struct _smp_convparam *param);
unsigned short g722_to_pcm16(struct _smp_convparam *param);
unsigned short linear_cpy(struct _smp_convparam *param);
unsigned short pcm_cpy(struct _smp_convparam *param);
unsigned short g722_cpy(struct _smp_convparam *param);
unsigned short i722_cpy(struct _smp_convparam *param);

unsigned short i722_to_g722(struct _smp_convparam *param);
unsigned short g722_to_i722(struct _smp_convparam *param);
unsigned short lin16_to_i722(struct _smp_convparam *param);
unsigned short i722_to_lin16(struct _smp_convparam *param);
unsigned short i722_to_pcm16(struct _smp_convparam *param);
unsigned short pcm16_to_i722(struct _smp_convparam *param);
unsigned short i722_to_lin(struct _smp_convparam *param);
unsigned short i722_to_pcm(struct _smp_convparam *param);
unsigned short lin_to_i722(struct _smp_convparam *param);
unsigned short pcm_to_i722(struct _smp_convparam *param);
unsigned short nosupport(struct _smp_convparam *param);

extern const unsigned char ALawSeg[128];
extern const unsigned char revbyte[256];
/*-------------------------------------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------------------------------------*/
static inline unsigned char _pcm4ALaw(short iVal) {
	unsigned char sign, seg;

	if(iVal < 0) {
		iVal = (short)~iVal;
        sign = 0x55;
	} else {
        sign = 0xD5;
    }

	if( iVal>>8 ) {
        seg = ALawSeg[iVal>>8];
        return (unsigned char)(((seg << 4) | ((iVal >> (seg+3)) & 0x0f)) ^ sign);
    } else {
        return (unsigned char)(((iVal >> (1+3)) & 0x0f) ^ sign);
    }
}
#define pcm4ALaw(a)  (revbyte[_pcm4ALaw(a)])
/*--- Adder - Bedingung: QuellParameter == ZielParameter ---*/
unsigned short pcm_addbuffer(short *dst, short *add1, short *add2, uint32 CodecParam, void *eqinst);

#ifdef __BIG_ENDIAN
#define G722_ENDIAN_OFFSET 1
#else/*--- #ifdef __BIG_ENDIAN ---*/
#define G722_ENDIAN_OFFSET 0
#endif/*--- #else ---*//*--- #ifdef __BIG_ENDIAN ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_hwchanviolation(unsigned int RefChan, unsigned int violation);

/*--------------------------------------------------------------------------------*\
 * pcmroute_dsp.c
\*--------------------------------------------------------------------------------*/
#if defined(__DSP__) || defined(MAINTEST)
void pcmroute_rxfree_fpga(unsigned char slot_idx, uint32 RefChan);              /*--- Callback zum Freigeben der Daten  ---*/
void pcmroute_rxfree_blk(unsigned char slot_idx, uint32 RefChan);
void pcmroute_rxfree_multislot(unsigned char slot_idx, uint32 RefChan);
unsigned short pcmroute_rxget_fpga(unsigned char slot_idx, uint32 RefChan, unsigned char **buf); /*--- Callback zum Abholen Daten waehrend des ganzen Tasklet-Aufrufs sind/muessen die Daten gültig sein! ---*/
unsigned short pcmroute_rxget_fpga(unsigned char slot_idx, uint32 RefChan, unsigned char **buf); /*--- Callback zum Abholen Daten waehrend des ganzen Tasklet-Aufrufs sind/muessen die Daten gültig sein! ---*/
unsigned short pcmroute_rxget_multislot(unsigned char slot_idx, uint32 RefChan, unsigned char **buf);
unsigned short pcmroute_rxget_blk(unsigned char slot_idx, uint32 RefChan, unsigned char **buf);  /*--- Callback zum Abholen Daten waehrend des ganzen Tasklet-Aufrufs sind/muessen die Daten gültig sein! ---*/
unsigned char *pcmroute_txalloc_fpga(unsigned char slot_idx);            /*--- Buffer aus Senke holen: NULL Senke gibt es nicht (z.B. bei Generatoren) ---*/
unsigned char *pcmroute_txalloc_blk(unsigned char slot_idx);             /*--- Buffer aus Senke holen: NULL Senke gibt es nicht (z.B. bei Generatoren) ---*/
void pcmroute_txput_fpga(unsigned char slot_idx, uint32 RefChan, unsigned short len);            /* Buffer in Senke gueltig (alles ws=1 - also ohne Param ! ---*/
void pcmroute_txput_blk(unsigned char slot_idx, uint32 RefChan, unsigned short len);             /* Buffer in Senke gueltig (alles ws=1 - also ohne Param ! ---*/
/*--- Callback fuer Userfilter: speziell in erster Linie fuer tuut_filter von POTS ---*/
void pcmroute_userfilter(unsigned char slot_idx, uint32 RxCodecParam, unsigned char *buf, unsigned short len);
void pcmroute_dspnewirq(void);
#endif/*--- #if defined(__DSP__) || defined(MAINTEST) ---*/
#endif/*--- #if !defined(__pcm_route_intern_h__) ---*/
