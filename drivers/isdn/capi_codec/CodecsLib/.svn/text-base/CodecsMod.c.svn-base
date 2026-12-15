/*================================================================================*\
 * Schnittstelle  zum RTPEncoder.c und RTPDecoder.c
 * CEstel 31.09.07
 \*================================================================================*/


#include "RTPAudioDecoder.h"
#include "RTPAudioEncoder.h"
#include "import_rtp.h"
#include "FreqDrift.h"
#ifdef __KERNEL__
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/capi_codec.h>
#include <codec_init.h>
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
#include <linux/byteorder/generic.h>
#endif
#include "typedef.h"
#include "basop.h"
// Debug einschalten
#undef TEST
/*--- #define TEST ---*/

#ifdef TEST
//#define DBG_TRC(args...)     printk(args)   /*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
#define DBG_DEC(args...)     //printk(args)   /*--- Debug Decoder ---*/
#define DBG_ENC(args...)     //printk(args)   /*--- Debug Encoder ---*/
#define DBG_ERR(args...)     printk(args)   /*--- Debug Error -----*/
#define DBG_INF(args...)     printk(args)   /*--- Debug INfo ------*/
#define infomsg(args...)     printk(args)   /*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
#define assert(a)     if(!(a)) __printk(KERN_ERR"assert: %s:%d\n", __FILE__, __LINE__)   /*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
#else   //#ifdef TEST
#define DBG_DEC(args...)
#define DBG_ENC(args...)
#define DBG_ERR(args...)
#define DBG_INF(args...)
#define infomsg(args...)
#define assert(a)
/*--- #define DBG_TRC(args...) ---*/
#endif  //#ifdef TEST
#else
#include <malloc.h>
#include <memory.h>
#define DBG_TRC	     printf
#define infomsg		 printf
#endif


#if 0
struct _capicodec_openparam {
    /*--------------------------------------------------------------------------------*\
      falls FromSrc_MaxOutDataSize nicht CAPICODEC_CODEC: so entspricht die Size 
      der Laenge die wirklich zurueckgegeben werden sollte. Kleinere Laengen sind
      nur erlaubt, wenn der im Router integrierte PLC genutzt werden soll.
      \*--------------------------------------------------------------------------------*/
    unsigned short FromSrc_MaxInDataSize;
    unsigned short FromSrc_MaxOutDataSize;
    unsigned int FromSrc_InSlotParam;
    unsigned int FromSrc_OutSlotParam;

    /*--------------------------------------------------------------------------------*\
      falls ToSink_OutSlotParam nicht CAPICODEC_CODEC, so entspricht die Size 
      der Laenge die wirklich zurueckgegeben werden muss!
      \*--------------------------------------------------------------------------------*/
    unsigned short ToSink_MaxInDataSize;
    unsigned short ToSink_MaxOutDataSize;
    unsigned int ToSink_InSlotParam;
    unsigned int ToSink_OutSlotParam;
};
#endif

struct faxtonedetector
{
    int bTimestampFirst;	/* Boolean flag if timestampFirst is valid. */
    u32 timestampFirst;		/* First timestamp received. */
    struct {
        /* Info for the detector. */
        long Rxbuf[6];
        int Carrier;
        u32 timestampCarrier;	/* Timestamp at last Carrier change. */
        unsigned nTimes;		/* Number of times this tone has been detected previously. */
    } tones[2];
};

struct CodecsHandle
{
    struct SRTPAudioEncoder     *pAudioEnc;
    struct SRTPAudioDecoder     *pAudioDec;
    struct DataPacket           *pEPacket;              // Encoder Return Packet
    size_t                      nBytesPerPacket;
    size_t                      headerSize;             // size of DataPacket and rtpheader used for encoder
    int                         encReinitFilled;        // have we filled a buffer during reinit ?
    unsigned char               *pDecData;              // buffer for decoded data
    unsigned char               *pEncData[2];
    unsigned short              decBufSize;             // size of buffer for decoded data
    size_t                      acWritePos;             // actual write position for decoder of pDecData
    size_t                      acReadPos;              // actual read position for decoder data output
    struct _capicodec_openparam openParam;
    unsigned                    ActToSinkInParam;       // Senke: alternatives InParam-Format
    unsigned                    ActFromSrcOutParam;     // Quelle: alternatives OutParam-Format
    unsigned                    ActFromSrc_MaxOutSize;
    unsigned                    ts_step1;               // counter for drop mechanism
    unsigned                    ts_step2;               // counter for drop mechanism
    struct faxtonedetector      *pFaxToneDetector;              
    int                         samplerate;             // Decoder need: 8000 / 16000
    unsigned char               cng_only;               // Decoder need: plc der codecs oder des kernels verwenden
    unsigned char               is_outgoingcall;        // Decoder need: FaxToneDetection 
    unsigned char               statFlag;               // Statistik Paket wurde angefordert
    unsigned char               paytype;                // save paytype for encoder
    void                        *pBuf;
    unsigned int                retval;
    unsigned char               faxordataDecoder;         // set the Flag for PutFax/AudioData, functions are also called if no Packet was received
    unsigned char               faxFlagEncoder;         // sent with ControlPacket, not used, just give it back
    unsigned char               faxG711Flag;
    unsigned char               g726_via_rfc3551;       // decoder
    unsigned char               is_clearmode;           // decoder
    unsigned char               lastCNG;                // decoder
};

static unsigned int Decode_Queue(struct DataPacket *pDPacket, struct CodecsHandle *pCodecsHandle, size_t nBytesIn, size_t headerSize); 
static void DropSamples(unsigned char *pData, struct CodecsHandle *pCodecsHandle, size_t *outsamples, unsigned short bufSize); 
static int is_silence(__int16 *buf, size_t samples, unsigned long threshold);
static int remove_silence(unsigned char *buf, size_t *pbytes, unsigned max_bytes_drop, int sampleRate);
static void setNewReadPos(struct CodecsHandle *pCodecsHandle, unsigned short maxOutDataSize);
static void nextBufCheckOverflow(struct CodecsHandle *pCodecsHandle, size_t outsamples);
static void checkfaxtone(struct CodecsHandle *pCodecsHandle, const __int16 *buf, size_t samples, u32 timestamp);
static void InitDecoder(struct CodecsHandle *pCodecsHandle); 
static int initCodecsMod(struct _capicodec_openparam *param, struct CodecsHandle *pCodecsHandle); 
static void releaseCodecsMod(struct CodecsHandle *pCodecsHandle);
static size_t rtpgetheadersize(const void *hdr);
static unsigned int packetCheck(struct CodecsHandle *pCodecsHandle, struct CtrlPacket *packet); 
#if 0
static void PutFaxData(struct CodecsHandle *pCodecsHandle, unsigned char **inoutbuf, unsigned int *inoutlen);
#endif
static void PutAudioData(struct CodecsHandle *pCodecsHandle, unsigned char **inoutbuf, unsigned int *inoutlen);
#ifdef CONFIG_CAPI_CODEC_CNG 
static void generateNoise(struct CodecsHandle *pCodecsHandle, size_t *pOutput);
#endif
spinlock_t capicodec_lock;
/*================================================================================*\
  Initialisieren
  \*================================================================================*/
void   Codecs_Init(void) {
    LOCAL_LOCKINIT();
    AsyncCodecGlobalInit();
}

/*================================================================================*\
  Aufräumen
  \*================================================================================*/
void   Codecs_Release(void) {
    AsyncCodecGlobalExit();
}

#define DECODED_BUF_LEN 10  // 80 ms 
#define DECODED_BUF_BLOCK 320   // 20 ms bei 8kHz

/*================================================================================*\
  Encoder + Decoder in einem Aufruf
  \*================================================================================*/
void *Codecs_Open(struct _capicodec_openparam *param)
{
    struct CodecsHandle *pCodecsHandle;

    if (param == NULL)
        return NULL;
    pCodecsHandle = (struct CodecsHandle*)malloc(sizeof(struct CodecsHandle));
    if (pCodecsHandle == NULL)
        return NULL;
    memset(pCodecsHandle, 0, sizeof(struct CodecsHandle));
    if (initCodecsMod(param, pCodecsHandle))
    {
        // error during initialization
        releaseCodecsMod(pCodecsHandle);
        return NULL;
    }

    capicodec_module_get();
    infomsg( "[codecs] CodecsLib open \n");
    return pCodecsHandle;
}

static int initCodecsMod(struct _capicodec_openparam *param, struct CodecsHandle *pCodecsHandle) 
{
    int i;
    size_t bufPos, bufLen =
        + (sizeof(struct DataPacket))                                                   // pEPacket
        + param->FromSrc_MaxOutDataSize * DECODED_BUF_LEN + DECODED_BUF_BLOCK     // pDecData
        + 2*param->ToSink_MaxOutDataSize                                          // pEncData
        + sizeof(struct faxtonedetector);

    pCodecsHandle->pBuf = malloc(bufLen);
    if (pCodecsHandle->pBuf == NULL){
        return 1;
    }
    DBG_INF("[codecs] BufLen: %u \n", bufLen);
    bufPos = 0;
    pCodecsHandle->openParam.ToSink_MaxOutDataSize  = param->ToSink_MaxOutDataSize;
    pCodecsHandle->openParam.FromSrc_MaxOutDataSize = param->FromSrc_MaxOutDataSize;
    pCodecsHandle->openParam.ToSink_InSlotParam     = param->ToSink_InSlotParam;
    pCodecsHandle->openParam.FromSrc_OutSlotParam   = param->FromSrc_OutSlotParam;
    pCodecsHandle->ActFromSrc_MaxOutSize            = param->FromSrc_MaxOutDataSize;
    pCodecsHandle->ActFromSrcOutParam               = param->FromSrc_OutSlotParam;
    DBG_INF("[codecs] Open Param ToSink_MaxInDataSize : %u \n", param->ToSink_MaxInDataSize);
    DBG_INF("[codecs] Open Param FromSrc_MaxOutDataSize : %u \n", param->FromSrc_MaxOutDataSize);
    DBG_INF("[codecs] Open Param ToSink_InSlotParam: %u \n", param->ToSink_InSlotParam);
    DBG_INF("[codecs] Open Param FromSrc_OutSlotParam: %u \n", param->FromSrc_OutSlotParam);

    pCodecsHandle->pEPacket = (struct DataPacket*) ((char *)pCodecsHandle->pBuf + bufPos);
    memset(pCodecsHandle->pEPacket, 0, sizeof(struct DataPacket));
    bufPos += (sizeof(struct DataPacket));

    pCodecsHandle->pDecData = (unsigned char*) ((char *)pCodecsHandle->pBuf + bufPos); 
    pCodecsHandle->decBufSize = param->FromSrc_MaxOutDataSize * DECODED_BUF_LEN;
    bufPos += pCodecsHandle->decBufSize + DECODED_BUF_BLOCK;
    DBG_DEC("[codecs] DecBufLen: %u \n",pCodecsHandle->decBufSize + DECODED_BUF_BLOCK);

    for (i=0; i<2; i++) {
        pCodecsHandle->pEncData[i] = (unsigned char*) ((char *)pCodecsHandle->pBuf + bufPos);
        bufPos += param->ToSink_MaxOutDataSize;
    }

    pCodecsHandle->pFaxToneDetector = (struct faxtonedetector*) ((char *)pCodecsHandle->pBuf + bufPos);
    memset(pCodecsHandle->pFaxToneDetector, 0, sizeof(struct faxtonedetector));

    pCodecsHandle->pAudioEnc=RTPAudioEncoder_new(pCodecsHandle->pAudioEnc); 
    if (pCodecsHandle->pAudioEnc == NULL){
        return 1;
    }
    pCodecsHandle->pAudioDec=RTPAudioDecoder_new(pCodecsHandle->pAudioDec);
    if (pCodecsHandle->pAudioDec == NULL){
        return 1;
    }
    InitDecoder(pCodecsHandle);
    pCodecsHandle->statFlag = 0;
    return 0;
}

/*================================================================================*\
 * param: 0 freigeben, sonst Abbauwunsch aktiv von Codectreiber signalisieren
 * und noch nichts freigeben!
\*================================================================================*/
int Codecs_Close(void *handle, unsigned int param )
{
    if(handle) {
        capicodec_module_put();
    }
    if(param && handle) {
        struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * ) handle;
        pCodecsHandle->retval = 0x3301; /*--- aktiven Abbau signalisieren vom Codec-Treiber ---*/
        infomsg( "[codecs] CodecsLib close async %x\n", pCodecsHandle->retval);
        return 0;
    }
    if (handle) {
        struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * ) handle;
        releaseCodecsMod(pCodecsHandle);
    }
    infomsg( "[codecs] CodecsLib close \n");
    return 0;
}

static void releaseCodecsMod(struct CodecsHandle *pCodecsHandle)
{
    RTPAudioEncoder_delete(pCodecsHandle->pAudioEnc);
    RTPAudioDecoder_delete(pCodecsHandle->pAudioDec);

    free(pCodecsHandle->pBuf);
    memset(pCodecsHandle, 0, sizeof(struct CodecsHandle));
    free(pCodecsHandle);
}

/*================================================================================*\
\*================================================================================*/
unsigned int Codecs_Support(void) {
    unsigned int supported=0;
#ifdef CONFIG_CAPI_CODEC_G711
    supported|=1<<(unsigned int)AudioG711A;
    supported|=1<<(unsigned int)AudioG711u;
    supported|=1<<(unsigned int)AudioG711u_16000;
    supported|=1<<(unsigned int)AudioG711A_16000;
    supported|=1<<(unsigned int)AudioISDN;
    supported|=1<<(unsigned int)AudioClearMode;
#endif
#ifdef CONFIG_CAPI_CODEC_G722
    supported|=1<<(unsigned int)AudioG722_64;
    //    supported|=1<<(unsigned int)AudioG722_56;    // todo co kein G722 encoder 
    //    supported|=1<<(unsigned int)AudioG722_48;
#endif
#ifdef CONFIG_CAPI_CODEC_G729
    supported|=1<<(unsigned int)AudioG729;
#endif
#ifdef CONFIG_CAPI_CODEC_G726
    supported|=1<<(unsigned int)AudioG726_16;
    supported|=1<<(unsigned int)AudioG726_24;
    supported|=1<<(unsigned int)AudioG726_32;
    supported|=1<<(unsigned int)AudioG726_40;
#endif
#ifdef CONFIG_CAPI_CODEC_ILBC
    supported|=1<<(unsigned int)AudioILBC_20;
    supported|=1<<(unsigned int)AudioILBC_30;
#endif
#ifdef CONFIG_CAPI_CODEC_CNG
    supported|=1<<(unsigned int)AudioCNG;
#endif
#ifdef CONFIG_CAPI_CODEC_VAD
    supported|=1<<(unsigned int)AudioVAD;
#endif
    DBG_INF( "[codecs] codecs support %x \n", supported );
    return supported;
}
/*================================================================================*\
\*================================================================================*/
unsigned int Codecs_ActualCodec(void *handle){
    struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * ) handle;
    unsigned int val, flag;
    if(handle == NULL) {
        return 0;
    }
    val  = RTPAudioEncoder_GetCodec(pCodecsHandle->pAudioEnc, &flag) << 16;
    val |= flag ? (0x8000 << 16) : 0;
    val |= RTPAudioDecoder_GetCodec(pCodecsHandle->pAudioDec, &flag);
    val |= flag ? 0x8000 : 0;
    /*--- printk("Codecs_ActualCodec: %p %p val=%x\n", pCodecsHandle->pAudioEnc, pCodecsHandle->pAudioDec, val); ---*/
    return val;
}
/* Decoder initialisieren */
static void InitDecoder(struct CodecsHandle *pCodecsHandle) 
{
    pCodecsHandle->samplerate = 8000; // todo co Werte lassen oder warten bis decoder initialisiert
    pCodecsHandle->cng_only = 1;
    pCodecsHandle->is_outgoingcall = 1;
}

static size_t rtpgetheadersize(const void *hdr)
{
   const struct rtp_header *rtphdr = ((const struct rtp_header*)hdr);
#define RTP_HEADER_MINSIZE    (sizeof(struct rtp_header) - RTP_HDR_MAX_CSRC * sizeof (u32))
   size_t size = RTP_HEADER_MINSIZE + rtphdr->cc * sizeof (u32);
   if (rtphdr->extbit) {
      /*
       * RFC 3550 5.3.1 RTP Header Extension
       *
       * 0                   1                   2                   3
       * 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       * |      defined by profile       |           length              |
       * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       * |                        header extension                       |
       * |                             ....                              |
       *
       * If the X bit in the RTP header is one, a variable-length header
       * extension MUST be appended to the RTP header, following the CSRC list
       * if present.  The header extension contains a 16-bit length field that
       * counts the number of 32-bit words in the extension, excluding the
       * four-octet extension header (therefore zero is a valid length).  Only
       * a single extension can be appended to the RTP data header.  To allow
       * multiple interoperating implementations to each experiment
       * independently with different header extensions, or to allow a
       * particular implementation to experiment with more than one type of
       * header extension, the first 16 bits of the header extension are left
       * open for distinguishing identifiers or parameters.  The format of
       * these 16 bits is to be defined by the profile specification under
       * which the implementations are operating.  This RTP specification does
       * not define any header extensions itself.
       */
      u16 *hdrextp = (u16 *)(((u8 *)hdr)+size);
      size += sizeof(u32) + ntohs(hdrextp[1]) * sizeof(u32);
   }
   return size;
}

static size_t rtpgetpadsize(const void *hdr, size_t size)
{
   const struct rtp_header *rtphdr = ((const struct rtp_header*)hdr);
   /*
    * RFC 3550 5.1 RTP Fixed Header Fields
    *
    * padding (P): 1 bit
    *    If the padding bit is set, the packet contains one or more
    *    additional padding octets at the end which are not part of the
    *    payload.  The last octet of the padding contains a count of how
    *    many padding octets should be ignored, including itself.  Padding
    *    may be needed by some encryption algorithms with fixed block sizes
    *    or for carrying several RTP packets in a lower-layer protocol data
    *    unit.
    */
   if (rtphdr->padbit) {
      u8 *p = (u8 *)hdr;
      return p[size-1];
   }
   return 0;
}

/* Siehe analog\Fax\rxtone.c */
static void SingleTone(__int16 x, long * Var, const int *coefs)
{
    /*--------------------------------------------------------- BiQuad -----*/
    long y =  Var[0] - Var[2] + (- coefs[0] * Var[3] - coefs[1] * Var[4]) / 1024l;
    Var[2] = Var[1];
    Var[1] = Var[0];
    Var[4] = Var[3];
    Var[3] = y;
    Var[0] = x;

    /*---------------------------------------------------- Signalfilter -----*/
    Var[5] = (63* Var[5]) / 64 +  labs(y) - labs(coefs[2]*Var[1] - y) ;
}

/* Siehe analog\Fax\rxtone.c */ /* todo keine FaxToneErkennung bei 16kHz */
static void checkfaxtone(struct CodecsHandle *pCodecsHandle, const __int16 *buf, size_t samples,
        u32 timestamp)
{
    static const struct faxtoneinfo {
        int coefs[3];
        int thresholds[2];
        size_t nTimesNeeded, nMinMsTone, nMinMsPause;
    } sc_toneinfo[2] = {
#define _THRES_TONE (64 * 40)
        {	/* CNG */
            { -1310, 995, 64 },
            { _THRES_TONE * 64, _THRES_TONE * 32 },
            2, 400, 2600
        },
        {	/* CED */
            { 159, 1008, 128 },
            { _THRES_TONE * 128, _THRES_TONE * 64 },
            1, 400, 0 /* 2000  wegen CED Erkennung bei V.34 auf 400 runtegesetzt */
        }
    };
    struct faxtonedetector *ftd = pCodecsHandle->pFaxToneDetector;

    /* Werner:  Keine CNG Detection mehr. */
    if (!pCodecsHandle->is_outgoingcall)
       return;

    /* First check? */
    if(!ftd->bTimestampFirst) {;

        ftd->timestampFirst = timestamp;
        ftd->bTimestampFirst = 1;
        ftd->tones[0].timestampCarrier = timestamp;
        ftd->tones[1].timestampCarrier = timestamp;
    }

    /* We only do fax tone detection during the first 10 seconds of a call. */
    if((timestamp - ftd->timestampFirst) >= 10000 * 8)
        return;

    /* We only do fax tone detection once. */
    if(ftd->tones[0].nTimes == sc_toneinfo[0].nTimesNeeded  ||
            ftd->tones[1].nTimes == sc_toneinfo[1].nTimesNeeded)
        return;

    /* Do the detection. */
    while(samples--) {
        /* Check this sample. */
        size_t i = 1;   /* Test auf CNG bei eingehenden Rufen fällt weg */
        /*--- for(i = pCodecsHandle->is_outgoingcall ? 1 : 0; i < 2; ++i) { ---*/
            const struct faxtoneinfo *fti = &sc_toneinfo[i];
            SingleTone(*buf++ >> 3, ftd->tones[i].Rxbuf, fti->coefs);
            /* Evaluate result. */
            if(ftd->tones[i].Rxbuf[5] > fti->thresholds[0]) {
                /* Fax tone detected. Start of tone? */
                if(!ftd->tones[i].Carrier) {
                    DBG_DEC("%s detected, tones %u, ms %u \n", i == 0 ? "CNG" : "CED", ftd->tones[i].nTimes, (timestamp - ftd->tones[i].timestampCarrier) / 8);
                    ftd->tones[i].Carrier = 1;
                    /* Pause since previous tone was too short? Then reset. */
                    if(timestamp - ftd->tones[i].timestampCarrier < fti->nMinMsPause * 8){
                        ftd->tones[i].nTimes = 0;
                    }
                    ftd->tones[i].timestampCarrier = timestamp;
                }
            }
            else if(ftd->tones[i].Rxbuf[5] < fti->thresholds[1]) {
                /* No fax tone. End of tone? */
                if(ftd->tones[i].Carrier) {
                    DBG_DEC("%s off, tones %u, ms %u \n", i == 0 ? "CNG" : "CED", ftd->tones[i].nTimes, (timestamp - ftd->tones[i].timestampCarrier) / 8);
                    ftd->tones[i].Carrier = 0;
                    /* If tone was too short reset. */
                    if(timestamp - ftd->tones[i].timestampCarrier < fti->nMinMsTone * 8){
                        ftd->tones[i].nTimes = 0;
                    }
                    else {
                        /* Enough fax tones to switch to T.38? */
                        ftd->tones[i].nTimes++;
                        if(ftd->tones[i].nTimes == fti->nTimesNeeded) {
                            DBG_DEC("[codecs] fax detected\n");
                            //fax_event(rtp, RTPSESSION_FAXEVENT_SWITCH_TO_T38);
                            //pCodecsHandle->pEPacket->controlFlag = 1;   // todo co noch zu klären
                            pCodecsHandle->faxG711Flag = 1;
                            return;
                        }
                    }
                    ftd->tones[i].timestampCarrier = timestamp;
                }
            }
        /*--- } ---*/

        timestamp++;
    }
}

static int is_silence(__int16 *buf, size_t samples, unsigned long threshold)
{
    while(samples > 0) {
        const unsigned long ener = *buf * *buf;
        if(ener > threshold){
            return 0;
        }
        threshold -= ener;
        ++buf;
        --samples;
    }
    return 1;
}

static int remove_silence(unsigned char *buf, size_t *pbytes, unsigned max_bytes_drop, int samplerate)
{
    size_t src = 0, dst = 0;
    int ret = 0;
    while(src < *pbytes) {
        const int bytes_per_ms = 2 * samplerate / 1000;
        const size_t window = 5 * bytes_per_ms; /* 5 ms, 16 bytes per ms */
        const size_t len = *pbytes - src <= window ? *pbytes - src : window;
        const unsigned long threshold = 1000 * len / bytes_per_ms; /* 1000 pro ms, also 10000 pro 10 ms */
        if(max_bytes_drop >= len  &&  is_silence((__int16*)(buf + src), len / 2, threshold)) {
#if 0
            op->txstats.drop_chunk_count++;
            op->txstats.drop_chunk_samples += len / 2;
#endif     
            max_bytes_drop -= len;
            ret = 1;
        }
        else {
            if(src != dst)
                memcpy(buf + dst, buf + src, len);
            dst += len;
        }
        src += len;
    }
    *pbytes = dst;
    return ret;
}

/* Remove silence or drop single samples if buffer runs full */
static void DropSamples(unsigned char *pData, struct CodecsHandle *pCodecsHandle, size_t *outsamples, unsigned short bufSize) {

    unsigned bytes_to_drop, ovfSize;
    size_t size = (*outsamples)<<1;     // size in Bytes
    unsigned samplerate = pCodecsHandle->samplerate;

    /* Drop only if more than 20 ms in ring buffer */
    if(pCodecsHandle->acWritePos >= pCodecsHandle->acReadPos)
        ovfSize = pCodecsHandle->acWritePos - pCodecsHandle->acReadPos;
    else
        ovfSize = bufSize - pCodecsHandle->acReadPos + pCodecsHandle->acWritePos;
    if(ovfSize > 20 * samplerate / 500)
        bytes_to_drop = ovfSize - 20 * samplerate / 500;
    else
        bytes_to_drop = 0;

    DBG_INF("[codecs] ovfSize %u bytes_to_drop %u ts_step1 %u ts_step2 %u\n", ovfSize, bytes_to_drop, 
            pCodecsHandle->ts_step1, pCodecsHandle->ts_step2);

    if(bytes_to_drop) {
        /* After 2 seconds start to drop. */
        if(pCodecsHandle->ts_step1 >= 2 * 2 * samplerate) {    // todo co Werte überprüfen
            /* Try to remove silence from the buffer. */
            if(remove_silence(pData, &size, bytes_to_drop, samplerate)) {
                pCodecsHandle->ts_step2 = 0;
                DBG_DEC("[codecs] silence %u \n", ((*outsamples)<<1)-size);
            }
            /* After 1 second without dropping a chunk force dropping of single samples. */
            else if(pCodecsHandle->ts_step2 >= 1 * 2 * samplerate) {
                size = FreqDrift_DropSample((__int16*)pData, (__int16*)pData, size / sizeof(__int16)) * sizeof(__int16);
                //                op->txstats.drop_samples_count++;  // todo co
                DBG_DEC("[codecs] sample dropped \n");
            }
        }
        else
            pCodecsHandle->ts_step2 = 0;
    }
    else {
        pCodecsHandle->ts_step1 = 0;
        pCodecsHandle->ts_step2 = 0;
    }

    *outsamples = size>>1;
}

/* move to next Buffer for writing, check buffer overflow ? */
static void nextBufCheckOverflow(struct CodecsHandle *pCodecsHandle, size_t outsamples) {
    pCodecsHandle->acWritePos += outsamples << 1;
    DBG_DEC("[codecs]  WritePos %u %u \n ", pCodecsHandle->acWritePos, pCodecsHandle->decBufSize);
    if (pCodecsHandle->acWritePos >=  pCodecsHandle->decBufSize) {
        if (pCodecsHandle->acReadPos == 0) {  // we cannot copy data
            pCodecsHandle->acWritePos = pCodecsHandle->decBufSize - 2;
            DBG_DEC("[codecs] readPos = 0 \n");
        }
        else {
            size_t ov_len = pCodecsHandle->acWritePos - pCodecsHandle->decBufSize; 
            if (ov_len >= pCodecsHandle->acReadPos){
                ov_len = pCodecsHandle->acReadPos - 2;
            }
            DBG_DEC("[codecs] ov_len %u \n ", ov_len);
            memcpy(pCodecsHandle->pDecData, pCodecsHandle->pDecData + pCodecsHandle->decBufSize, ov_len);
            pCodecsHandle->acWritePos = ov_len;
        } 
    }
}

/* RTP Paket Decodieren */
static unsigned int Decode_Queue(struct DataPacket *pDPacket, struct CodecsHandle *pCodecsHandle, size_t nBytesIn, size_t headerSize)
{
    unsigned char *payload=(unsigned char*)(pDPacket) + headerSize;           // payload
    size_t bytesRead, inbytes = nBytesIn;
    int erg; 
    DBG_DEC( " [codecs] Decode Data %u \n", nBytesIn);
    do {
        size_t outsamples;
        unsigned char *pWriteData = pCodecsHandle->pDecData + pCodecsHandle->acWritePos ;              // buffer for decoded data
   
        bytesRead = inbytes;
        if (pCodecsHandle->acWritePos >= pCodecsHandle->acReadPos){
            outsamples = DECODED_BUF_BLOCK >> 1;
        }
        else
            outsamples = (pCodecsHandle->acReadPos - pCodecsHandle->acWritePos - 1) >> 1; 
        //DBG_DEC("[codecs]  paytype %u\n",pDPacket->header.paytype);
        /*--- DBG_DEC("[codecs] outsamples: %u %d %d - %d\n", outsamples, pCodecsHandle->acWritePos, pCodecsHandle->acReadPos, DECODED_BUF_BLOCK); ---*/
        if ((erg = RTPAudioDecoder_Decode (pCodecsHandle->pAudioDec, pDPacket, pCodecsHandle->g726_via_rfc3551,
                     pCodecsHandle->is_clearmode, (const unsigned char *) payload,  &bytesRead,
                    (__int16 *) pWriteData, &outsamples)) < 0) {
	        // rtpinfo->sesstypedata.audio.stat.decoder.calls_failed++; 
            return 1;       // error while decoding
        }
        if(erg == 1) {
            DBG_INF("[codecs]reinit codec to default act=%x AudioDec=%p\n", pCodecsHandle->ActFromSrcOutParam, pCodecsHandle->pAudioDec);
            pCodecsHandle->ActFromSrcOutParam    = pCodecsHandle->openParam.FromSrc_OutSlotParam; /*--- G722T resetet ---*/
            pCodecsHandle->ActFromSrc_MaxOutSize = pCodecsHandle->openParam.FromSrc_MaxOutDataSize;
        }
       /* Nothing read? Exit to prevent endless loop. */
        if(bytesRead == 0) {            
            DBG_DEC("[codecs] break \n");
            break;
        }
        DBG_DEC("[codecs] outsamples %u \n",outsamples);
            /* Try to detect fax tone. */
        if (!pCodecsHandle->faxordataDecoder)    {
            if(pCodecsHandle->ActFromSrcOutParam != CAPICODEC_G722) {
                checkfaxtone(pCodecsHandle, (__int16 *) pWriteData, outsamples, ntohl(pDPacket->header.timestamp)); 
            }
            /* Drop Mechanism */
            if(pCodecsHandle->ActFromSrcOutParam != CAPICODEC_G722) {
                DropSamples(pWriteData,  pCodecsHandle, &outsamples, pCodecsHandle->decBufSize);
            } else {
                /*--- todo: drop fuer g722-transp ---*/
            }
        }
        /* set next buffer for writing, check overflow */
        nextBufCheckOverflow(pCodecsHandle, outsamples);

        payload += bytesRead;
        inbytes -= bytesRead;
        DBG_DEC("[codecs] inbytes %u \n ", inbytes);
        // timestamp += outsamples;
    } while (inbytes);
    return 0;
}

#ifdef CONFIG_CAPI_CODEC_CNG 
/* Generate comfort noise */
static void generateNoise(struct CodecsHandle *pCodecsHandle, size_t *pOutput) { 
    /* comfort noise generation */
    if (*pOutput < pCodecsHandle->ActFromSrc_MaxOutSize) {
        // try cng
        size_t outsamples = pCodecsHandle->samplerate / 100;
        int expected;
        DBG_DEC("[codecs] cng %u \n", *pOutput);
        if (RTPAudioDecoder_gen_noise(pCodecsHandle->pAudioDec, (__int16 *)(pCodecsHandle->pDecData + pCodecsHandle->acWritePos),
                    &outsamples, (int)pCodecsHandle->cng_only, &expected) == 0) {
            nextBufCheckOverflow(pCodecsHandle, outsamples);    // set next buffer for writing and check overflow
            *pOutput += outsamples << 1;
            pCodecsHandle->lastCNG = 1;     // --> CNG-Buffer löschen wenn wieder Daten kommen
            DBG_DEC("[codecs] cng %u %u\n", *pOutput, outsamples);
        }
    }
}
#endif

/* after sending data, set the new position for reading */
static void setNewReadPos(struct CodecsHandle *pCodecsHandle, unsigned short maxOutDataSize) {
    pCodecsHandle->acReadPos += maxOutDataSize;
    if (pCodecsHandle->acReadPos >= pCodecsHandle->decBufSize) 
        pCodecsHandle->acReadPos = 0;
}

/* output size */
static size_t getOutput(struct CodecsHandle *pCodecsHandle) {
    if (pCodecsHandle->acWritePos < pCodecsHandle->acReadPos) 
        return pCodecsHandle->ActFromSrc_MaxOutSize;
    else 
        return pCodecsHandle->acWritePos - pCodecsHandle->acReadPos;
}

/* Data output and comfort noise generation for decoder */
static void PutAudioData(struct CodecsHandle *pCodecsHandle, unsigned char **inoutbuf, unsigned int *inoutlen)
{
    size_t outsamples;
    size_t output = getOutput(pCodecsHandle);

    //DBG_INF("Audio \n");
#ifdef CONFIG_CAPI_CODEC_CNG 
    if (!pCodecsHandle->faxordataDecoder)    {
        if(pCodecsHandle->ActFromSrcOutParam != CAPICODEC_G722) {
            generateNoise(pCodecsHandle, &output);
        }
    }
#endif

    if (output > pCodecsHandle->ActFromSrc_MaxOutSize){
        output = pCodecsHandle->ActFromSrc_MaxOutSize;
    }
    /* Datenausgabe */
    *inoutlen = output;
    if (output == pCodecsHandle->ActFromSrc_MaxOutSize) {
        // Ausgabe eines vollständigen Datenblockes
        *inoutbuf = pCodecsHandle->pDecData + pCodecsHandle->acReadPos;
        setNewReadPos(pCodecsHandle, pCodecsHandle->ActFromSrc_MaxOutSize);
        DBG_DEC("[codecs] Decode Data Block:  %u %u \n", pCodecsHandle->acWritePos,  pCodecsHandle->acReadPos);
    }
    else {
        if (output == 0)    { // we have no data at all 
            *inoutbuf = NULL;
            DBG_DEC("[codecs] No Data \n");
        }
        else   {      // kein vollständiger Block fertig
            *inoutbuf = pCodecsHandle->pDecData + pCodecsHandle->acReadPos;
            setNewReadPos(pCodecsHandle, pCodecsHandle->ActFromSrc_MaxOutSize);
            pCodecsHandle->acWritePos = pCodecsHandle->acReadPos;    
            DBG_DEC("[codecs] Decode PLC %u %u \n", pCodecsHandle->acWritePos, pCodecsHandle->acReadPos);
        }
    }
    pCodecsHandle->ts_step1 += *inoutlen;
    pCodecsHandle->ts_step2 += *inoutlen;
    /*--- Return Value ---*/
    if (pCodecsHandle->acWritePos >  pCodecsHandle->acReadPos) {
        outsamples = pCodecsHandle->decBufSize + pCodecsHandle->acReadPos - pCodecsHandle->acWritePos; 
    } 
    else {
        outsamples = pCodecsHandle->acReadPos - pCodecsHandle->acWritePos; 
    }
    DBG_INF("CAPICODEC_STOPDATA %d %d \n", outsamples, 2 * pCodecsHandle->samplerate/25);
    if (outsamples && (outsamples < 2 * pCodecsHandle->samplerate / 25)) { // Begrenzt auf 40ms
        DBG_INF("CAPICODEC_STOPDATA \n");
        pCodecsHandle->retval = CAPICODEC_STOPDATA;
    }
}
#if 0
/* Data output for decoder for Fax */
static void PutFaxData(struct CodecsHandle *pCodecsHandle, unsigned char **inoutbuf, unsigned int *inoutlen)
{
    size_t output = getOutput(pCodecsHandle);

    //DBG_INF("Fax \n");
    if (output > pCodecsHandle->ActFromSrc_MaxOutSize)  {
        output = pCodecsHandle->ActFromSrc_MaxOutSize;
    }
    /* Datenausgabe */
    *inoutlen = output;
    if (output == pCodecsHandle->ActFromSrc_MaxOutSize) {
        // Ausgabe eines vollständigen Datenblockes
        *inoutbuf = pCodecsHandle->pDecData+pCodecsHandle->acReadPos;
        setNewReadPos(pCodecsHandle, pCodecsHandle->ActFromSrc_MaxOutSize);
        DBG_DEC("[codecs] Decode Fax Block:  %u %u \n", pCodecsHandle->acWritePos,  pCodecsHandle->acReadPos);
    }
    else {
        memset(pCodecsHandle->pDecData + pCodecsHandle->acReadPos + output, 0, pCodecsHandle->ActFromSrc_MaxOutSize - output);
        *inoutlen = pCodecsHandle->ActFromSrc_MaxOutSize;
        *inoutbuf=pCodecsHandle->pDecData + pCodecsHandle->acReadPos;
        setNewReadPos(pCodecsHandle, pCodecsHandle->ActFromSrc_MaxOutSize);
        pCodecsHandle->acWritePos = pCodecsHandle->acReadPos;    
        DBG_DEC("[codecs] Decode Fax PLC %u %u \n", pCodecsHandle->acWritePos, pCodecsHandle->acReadPos);
    }
}
#endif
/* Fill Flags sent by ControlPacket */
static void getCtrlFlagsfromCtrlPacket(struct CodecsHandle *pCodecsHandle, struct CtrlPacket *pCPacket){
                pCodecsHandle->paytype = pCPacket->paytype; // payloadtype umkopieren
                pCodecsHandle->cng_only = pCPacket->cng_only;
                DBG_INF("cng_only = %d \n", pCPacket->cng_only);
                pCodecsHandle->is_outgoingcall = pCPacket->is_outgoingcall;
                pCodecsHandle->faxFlagEncoder = pCPacket->fax_t38_flag;
                pCodecsHandle->g726_via_rfc3551 = pCPacket->g726_via_rfc3551;
                pCodecsHandle->is_clearmode = pCPacket->is_clearmode;
                pCodecsHandle->faxordataDecoder = pCPacket->is_clearmode;
}

/* check the transmitted values of control packets */
static unsigned int packetCheck(struct CodecsHandle *pCodecsHandle, struct CtrlPacket *packet) {
    struct rtp_header * mHeader = &pCodecsHandle->pEPacket->header;

    mHeader->cc = 0;        // todo co sollte übertragen werden
    mHeader->extbit = 0;    // todo co sollte übertragen werden
    mHeader->padbit = 0;    // todo co sollte übertragen werden
    pCodecsHandle->headerSize = sizeof(struct DataPacket) - sizeof(struct rtp_header) + rtpgetheadersize((const void *) mHeader);
    /*--- DBG_INF("[codecs] %d %d %d\n", pCodecsHandle->headerSize, pCodecsHandle->nBytesPerPacket, pCodecsHandle->openParam.ToSink_MaxOutDataSize); ---*/
    if ((pCodecsHandle->headerSize + pCodecsHandle->nBytesPerPacket) > pCodecsHandle->openParam.ToSink_MaxOutDataSize) {
        DBG_ERR("[codecs] not enough memory %d %d %d ??\n", pCodecsHandle->headerSize, pCodecsHandle->nBytesPerPacket, pCodecsHandle->openParam.ToSink_MaxOutDataSize);
        return 1; // bereitgestellter Speicherbereich zu klein
    }
    if ((packet->msPerRTPPacket < 10 || packet->msPerRTPPacket > 40)) {
        DBG_ERR( " [codecs] msPerRTPPacket %d\n", packet->msPerRTPPacket);
        return 1; // msPerRTPPacket wrong value
    }

    if ((pCodecsHandle->samplerate != 8000) && (pCodecsHandle->samplerate != 16000)) {
        DBG_ERR( " [codecs] sample rate %d\n", pCodecsHandle->samplerate);
        return 1; // samplerate wrong
    }
    return 0;
}


/*---  Control Packet, Set Encoder Values, switch encoder audio codec ---*/
static int handleCtrlPacket(unsigned char **inoutbuf, struct CodecsHandle *pCodecsHandle ) {
    struct CtrlPacket *pCPacket = (struct CtrlPacket *) *inoutbuf;
    if (pCPacket->stat_flag == 1){
        pCodecsHandle->statFlag = 1;
    }
    else if (pCPacket->stat_flag == 0) {
        pCodecsHandle->pEPacket->header.paytype = pCPacket->paytype; 
        pCodecsHandle->encReinitFilled = RTPAudioEncoder_reinit(pCodecsHandle->pAudioEnc, pCPacket,  
                &pCodecsHandle->pEPacket->header, pCodecsHandle->pEncData[0]);
        pCodecsHandle->ActToSinkInParam = pCodecsHandle->openParam.ToSink_InSlotParam; /*--- G722T resetet ---*/
        if (pCodecsHandle->encReinitFilled == -1) {
            DBG_ERR("[codecs]: error control packet \n");
            return 1; // Fehlerfall
        }
        pCodecsHandle->nBytesPerPacket = GetMaxOutputBytesPerRTPPacket(pCodecsHandle->pAudioEnc);
        DBG_DEC( " [codecs] ControlPaket BytesPerPacket %d, MaxOutDataSize %d\n", pCodecsHandle->nBytesPerPacket, pCodecsHandle->openParam.ToSink_MaxOutDataSize);
        DBG_DEC( " [codecs] ControlPaket statFlag %d, eAudio %d\n", pCPacket->stat_flag, pCPacket->audio);
        pCodecsHandle->samplerate = pCPacket->samplerate;

        if (packetCheck(pCodecsHandle, pCPacket)) {
            DBG_ERR("[codecs]: transmitted values outside the range\n");
            return 1; // transmitted values outside the range !
        }
        getCtrlFlagsfromCtrlPacket(pCodecsHandle, pCPacket);
    }
    return 0;
}

/*--- Handle Data Packet ---*/
static void handleDataPacket(struct CodecsHandle *pCodecsHandle, unsigned int *inoutlen, struct DataPacket *pDPacket) {
    size_t headerSize = sizeof(struct DataPacket) - sizeof(struct rtp_header) + rtpgetheadersize((const void *) &pDPacket->header);
    size_t overhead = headerSize + rtpgetpadsize((const void *) &pDPacket->header, *inoutlen);
    size_t nBytesIn = (*inoutlen) - overhead; 
    DBG_DEC( "[codecs] inoutlen %u %u \n", *inoutlen, nBytesIn);

    pCodecsHandle->faxordataDecoder |= pDPacket->fax_t38_flag;

    if (pCodecsHandle->lastCNG) {
        DBG_DEC("lastCNG %d\n", pCodecsHandle->lastCNG);
        pCodecsHandle->lastCNG = 0;
        pCodecsHandle->acReadPos = 0;
        pCodecsHandle->acWritePos = 0;
    }

    if (overhead <= *inoutlen) {
        Decode_Queue(pDPacket, pCodecsHandle, nBytesIn, headerSize);      // Decode Data Packet
    }
    pCodecsHandle->faxordataDecoder |= pCodecsHandle->faxG711Flag;
} 

/*================================================================================*\
 * ret: != 0 Fehlerwert der zum Abbau fuehrt
 \*================================================================================*/
/*--------------------------------------------------------------------------------*\
 * Als Decoder eingesetzt also Codec -> Linearformat
 * Codec durchlaufen mit Quelldaten mit FromSrc_InSlotParam und Daten entsprechend FromSrc_OutSlotParam zurueck
 * wird periodisch getriggert (z.Z. alle 8 msec)
 * (*inoutbuf):  NULL keine Daten (in und/oder out)
 * (*outparam): abweichendes FromSrc_OutSlotParam ( z.B. G722 nicht decoden)
 *              falls dies nicht erwuenscht muss *outparam auf den Standard FromSrc_OutSlotParam zurueckgesetzt werden!
 *              desweiteren kann damit FromSrc_OutSlotParam manipuliert werden (z.B. Clearchat werdennnel schaltet EC aus)
 * Inbuffer darf NICHT manipuliert werden!
 * Returnwert: 0 ok sonst Fehlerwert, der zum Abbau fuehrt
 \*--------------------------------------------------------------------------------*/
unsigned int Codecs_Decode	( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *outparam) {
    struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * ) handle;
    struct DataPacket *pDPacket = (struct DataPacket *) *inoutbuf;
    unsigned int outparam_flags = *outparam & ~CAPICODEC_MASK, dummy;

    pCodecsHandle->retval = 0;
    if(pCodecsHandle->ActFromSrcOutParam != (*outparam & CAPICODEC_MASK)){
        if(pCodecsHandle->pAudioDec && RTPAudioDecoder_ChangeOutParam(pCodecsHandle->pAudioDec, *outparam & CAPICODEC_MASK) == 0) {
            pCodecsHandle->ActFromSrcOutParam = *outparam & CAPICODEC_MASK;
            if(pCodecsHandle->ActFromSrcOutParam == CAPICODEC_G722) {
                pCodecsHandle->ActFromSrc_MaxOutSize = pCodecsHandle->openParam.FromSrc_MaxOutDataSize / 2;
            } else {
                pCodecsHandle->ActFromSrc_MaxOutSize = pCodecsHandle->openParam.FromSrc_MaxOutDataSize;
            }
            pCodecsHandle->acWritePos = pCodecsHandle->acReadPos = 0;  /*--- outbuffer leeren! ---*/
            DBG_INF("[codecs][%p] decode: new outparam %x\n", handle, *outparam);
        } else {
            /*--- DBG_INF("[codecs][%p] no supported outparam %x act=%x AudioDec=%p\n", handle, *outparam, pCodecsHandle->ActFromSrcOutParam, pCodecsHandle->pAudioDec); ---*/
            pCodecsHandle->ActFromSrcOutParam    = pCodecsHandle->openParam.FromSrc_OutSlotParam;
            pCodecsHandle->ActFromSrc_MaxOutSize = pCodecsHandle->openParam.FromSrc_MaxOutDataSize;
        }
    }
    if ((*inoutbuf)!=NULL) {
        if (pDPacket->controlFlag == 1) {
            if (handleCtrlPacket(inoutbuf, pCodecsHandle)){
                return 1;
            }
        }
        else if  (pDPacket->controlFlag == 0) { // Decoder Data Packet
            handleDataPacket(pCodecsHandle, inoutlen, pDPacket);
        }
    }
    *outparam = pCodecsHandle->ActFromSrcOutParam | outparam_flags;

    PutAudioData(pCodecsHandle, inoutbuf, inoutlen);

    if(RTPAudioDecoder_GetCodec(pCodecsHandle->pAudioDec, &dummy) == AudioClearMode) {
        *outparam |= CAPICODEC_NO_EC;
    }
#if 0
{
    static int lastjiffies;
    if(jiffies - lastjiffies > 10 * HZ) {
        lastjiffies = jiffies;
        printk("[codecs][%p] decode: outparam %x\n", handle, *outparam);
    }
}
#endif
    return pCodecsHandle->retval;
}

/*================================================================================*\
 * es ist gewaehrleistet, dass immer ein Buffer uebergeben wird
 \*================================================================================*/
/*
 * Als Encoder eingesetzt also Linearformat -> Codec
 * wird periodisch getriggert (z.Z. alle 8 msec)
 * der inoutbuf kann entsprechend manipuliert werden, ohne Manipulation wird der Inhalt transparent
 * weitergereicht. Dies muss allerdings mit dem OutSlotParam-Format uebereinstimmen!
 * inparam: von ToSink_InSlotParam abweichender Param (z.B. G722) 
 * ret: Laenge der Daten
 */
unsigned int Codecs_Encode ( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *inparam)
{
    struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * ) handle;
    struct DataPacket *mPacket;
    struct DataPacket *pEPacket=pCodecsHandle->pEPacket;
    struct rtp_header *pEHeader=&pEPacket->header;
    struct rtp_header *mHeader;
    unsigned char *payload;
    int encReturn;
    assert(handle);
    assert(pEPacket);
    if (inoutbuf == NULL) {
        return 0;
    }
    mPacket = (struct DataPacket *) inoutbuf; 
    mHeader = &mPacket->header;
#if 0   // todo co noch zu klären 
    if (pEPacket->controlFlag == 1) {   // Fax detected
        pEPacket->controlFlag = 0;
        mPacket->controlFlag = 1;
        return sizeof(* mPacket);
    }
#endif
    if (pCodecsHandle->encReinitFilled > 0) 
    {
        mHeader->markbit = pEHeader->markbit;     
        mHeader->timestamp = pEHeader->timestamp;  
        mHeader->paytype = pEHeader->paytype;
    }
    pEHeader->paytype = pCodecsHandle->paytype;

    /*--- DBG_INF("[codecs] inparam %x %x %d\n", *inparam, pCodecsHandle->ActToSinkInParam, inlen); ---*/
    if(pCodecsHandle->ActToSinkInParam != (*inparam & CAPICODEC_MASK)){
        if(RTPAudioEncoder_ChangeInParam(pCodecsHandle->pAudioEnc, *inparam & CAPICODEC_MASK) == 0) {
            pCodecsHandle->ActToSinkInParam = *inparam & CAPICODEC_MASK;
        } else {
            if(*inparam == CAPICODEC_G722) {
                DBG_INF("[codecs] g722 in not supported\n");
            }
        }
    }
    encReturn = RTPAudioEncoder_Encode(pCodecsHandle->pAudioEnc, (__int16 *) inoutbuf, inlen>>1, pEHeader, pCodecsHandle->pEncData[1]);
    if ((encReturn <= 0) && (pCodecsHandle->encReinitFilled <= 0)) {
        if ((encReturn == 0) && (pCodecsHandle->encReinitFilled == 0)) {
            DBG_ENC( " [codecs]  Encoder no data \n" );             // no data
        }
        else    {
            DBG_ENC( " [codecs]  Encoder not initialized \n" );     // Fehler
        }
        pCodecsHandle->encReinitFilled = 0; 
        if (pCodecsHandle->statFlag && (encReturn == 0)) { // Statistikpaket
            struct StatPacket *sPacket = (struct StatPacket *) inoutbuf;
            sPacket->controlFlag = 2;
            RTPAudioEncoder_GetStat(sPacket, pCodecsHandle->pAudioEnc);
            pCodecsHandle->statFlag = 0;
            return sizeof(* sPacket);
        } else {
            return 0;
        }
    }
    /* Paket umkopieren, entweder aus RTPAudioEncoder_reinit oder aus RTPAudioEncoder_Encode    */
    /* Es wird davon ausgegangen, dass keine zwei Pakete gleichzeitig fertig kodiert sind     */
    mPacket->controlFlag = 0;   // Data packet
    mPacket->fax_t38_flag = pCodecsHandle->faxFlagEncoder;

    payload = (unsigned char*)(mPacket) + pCodecsHandle->headerSize;

    if (pCodecsHandle->encReinitFilled > 0) {           // Datenpaket wurde beim reinit gefüllt
        pCodecsHandle->encReinitFilled = 0; 
        memcpy(payload,pCodecsHandle->pEncData[0], pCodecsHandle->encReinitFilled * sizeof *payload);
        DBG_ENC( " [codecs]  Encoder reinit filled \n");
        DBG_ENC( " [codecs] return size %u paytype %u \n", pCodecsHandle->encReinitFilled, mHeader->paytype);
        return (pCodecsHandle->encReinitFilled + pCodecsHandle->headerSize);        // todo co padding bits ergaenzen
    }  
    else {
        mHeader->markbit = pEHeader->markbit;
        mHeader->timestamp = pEHeader->timestamp;
        mHeader->paytype = pEHeader->paytype;
        memcpy(payload,pCodecsHandle->pEncData[1], encReturn * sizeof *payload);
        DBG_ENC( " [codecs] timestamp %u paytype %u\n", mHeader->timestamp,  mHeader->paytype);
        DBG_ENC( " [codecs] return size %u \n", encReturn);
        return (encReturn + pCodecsHandle->headerSize);                            // todo co padding bits ergaenzen
    }
} 
/*--------------------------------------------------------------------------------*\
  \*--------------------------------------------------------------------------------*/
void Codecs_Statistic(void *handle, struct _capicodec_statistic *pstat){
    struct CodecsHandle *pCodecsHandle = ( struct CodecsHandle * )handle;
    /*--- struct SRTPAudioEncoder pEncoder; ---*/
    struct SRTPAudioDecoder *pDecoder;
    memset(pstat, 0, sizeof(*pstat));
    if(pCodecsHandle == NULL) {
        return;
    }
    pDecoder = pCodecsHandle->pAudioDec;
    if(pDecoder) {
        pstat->PLC       = RTPAudioDecoder_GetPLCCnt(pDecoder);
    }
}
