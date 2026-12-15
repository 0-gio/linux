#ifdef __KERNEL__
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/codec_dsp.h>
#include <linux/capi_codec.h>
#else
#include <memory.h>
#endif
#ifdef WIN32
#include <assert.h>
#include <stdlib.h>
#endif

#include "CodecWrapper.h"
#include "RTPAudioEncoder.h"
#include "Audio/typedef.h"
#ifdef CONFIG_CAPI_CODEC_VAD
#include "Audio/VAD/VAD.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G726
#include "Audio/G.726/AudioEncoderG726.h"
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G726 ---*/
#undef ENC_TEST
//#define ENC_TEST

#define DBG_ERR(args...)     printk(args)
/*--- #define DBG_ERR(args...) ---*/
/*--- #define DBG_TRC(args...)     printk(args) ---*/
#define DBG_TRC(args...)

static size_t GetFramesPerRTPPacket(const struct SRTPAudioEncoder *pEnc);
static size_t GetInputSamplesPerRTPPacket(const struct SRTPAudioEncoder *pEnc);
static size_t GetInputSamplesPer10ms(const struct SRTPAudioEncoder *pEnc);
#ifdef CONFIG_CAPI_CODEC_VAD
static int doVAD(struct SRTPAudioEncoder *pThis, struct rtp_header *pPacket, unsigned char *payload);
#endif
struct SRTPAudioEncoder
{
    enum e_Audio codec;
    /* Current encoder and information about it. */
    struct SAudioEncoder *pEncoder;
    struct SCodecInfo codecInfo;

    /* Buffer for temporary storage of encoder input. Needed to gather up enough audio
       data for one RTP packet. */
    __int16 *pInput;			/* Buffer for input */
    size_t nLenInput,			/* len of buffer in samples */
           nLenInputTail,       /* Input len for tail of RTP-Packet (Rule: nLenInputTail * n = nLenInput) */
           nLenInputFilled;	    /* number of samples currently in buffer */
    size_t pPayloadPos,         /* Actual position of payload*/
           pInputPos;			/* Buffer for input actual position */


    /* Data for the RTP packet. */
    u32 timestamp;

#ifdef CONFIG_CAPI_CODEC_VAD
    /* VAD data */
    struct SVAD *pVAD;
    int bVAD, bCNG;
    int bInSilence;
#endif // CONFIG_CAPI_CODEC_VAD
    int             markbit;  /* value for markbit of next RTP packet */
    unsigned char   prevCNGpayload; /* last CNG payload sent */

    /* ms in one RTP packet. */
    size_t ms10PerRTPPacket;

    struct SAudioEncoderStat stat;
};

struct SRTPAudioEncoder *RTPAudioEncoder_new(struct SRTPAudioEncoder * p)
{
    p = malloc(sizeof(struct SRTPAudioEncoder));
    if(p == NULL)
        return NULL;

    /* Preinit */
    p->codec = AudioOff;
    p->pEncoder = NULL;
    p->pInput = NULL;
    p->nLenInput = 0;
    p->nLenInputTail = 0;
    p->nLenInputFilled = 0;
    p->pPayloadPos = 0;
    p->pInputPos = 0;
    p->timestamp = 0;
#ifdef CONFIG_CAPI_CODEC_VAD
    p->bVAD = 0;
    p->bCNG = 0;
    p->bInSilence = 0;
    p->pVAD = NULL;
#endif
    p->markbit = 1;
    p->stat.packetsVoice = p->stat.packetsCNG = p->stat.packetsSilence = 0;
    p->stat.octetsVoice = p->stat.octetsCNG = 0;
    p->stat.maskCodecs = 0;
#ifdef TEST
    printk("[codec] RTPEncoder open \n");
#endif
    return p;
}

void RTPAudioEncoder_delete(struct SRTPAudioEncoder *pThis)
{
    if(pThis != NULL) {
#ifdef TEST
        printk("sent: %u (%u) voice, %u (%u) CN, %u silence",
                pThis->stat.packetsVoice, pThis->stat.octetsVoice,
                pThis->stat.packetsCNG, pThis->stat.octetsCNG, pThis->stat.packetsSilence);
#endif

#ifdef CONFIG_CAPI_CODEC_VAD
        if(pThis->pVAD != NULL) {
            VAD_delete(pThis->pVAD);
        }
#endif        
        if(pThis->pInput != NULL)
            free(pThis->pInput);
        if(pThis->pEncoder != NULL)
            CodecWrapper_DeleteEncoder(pThis->pEncoder);
        free(pThis);
    }
}
/*--------------------------------------------------------------------------------*\
 * optimierte Version (siehe Wikipedia
 *
 1  k = 0
 2  solange a und b gerade Zahlen sind
 3      a = a/2
 4      b = b/2
 5      k = k + 1
 6  wenn a eine ungerade Zahl ist
 7      dann t = -b
 8      sonst t = a
 9  solange t ? 0
10      solange t eine gerade Zahl ist
11          t = t/2
12      wenn t > 0
13          dann a  =  t
14          sonst b = -t
15      t =  a - b
16  return a * 2^k
\*--------------------------------------------------------------------------------*/
unsigned int ggT_Stein(unsigned int a, unsigned int b) {
    unsigned int k = 0;
    int t;
    if(a == 0) {
        return 0;
    }
    while(((a & 1) == 0) && (b & 1) == 0) {
        a >>= 1, b >>= 1, k++;
        /*--- printf("\n#g:%d %d %d", a, b , k); ---*/
        continue;
    }
    if(a & 1) {
        t = -b;
    } else {
        t = a;
    }
    while(t) {
        while((t & 1) == 0) {
            /*--- printf("\n#t:%d %d %d", a, b, t); ---*/
            t >>= 1;
        }
        if(t > 0) {
            a = t;
        } else {
            b = -t;
        }
        t = a - b;
        /*--- printf("\n#t2:%d %d %d", a, b, t); ---*/
    }
    return a * (1 << k);
}       

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int RTPAudioEncoder_reinit(struct SRTPAudioEncoder *pThis, struct CtrlPacket *pCPacket, 
                            struct rtp_header *pPacket, unsigned char *payload) {
    int encLen=0;
    /* Delete old encoder */
    if(pThis->pEncoder != NULL) {
        CodecWrapper_DeleteEncoder(pThis->pEncoder);
        pThis->pEncoder = NULL;
    }
#ifdef CONFIG_CAPI_CODEC_VAD
    /* Delete VAD if it is switched off. */
    if(!pCPacket->bVAD  &&  pThis->pVAD != NULL) {
        VAD_delete(pThis->pVAD);
        pThis->pVAD = NULL;
        pThis->bVAD = 0;
    }
#endif 
    /* Get info about new codec */
    if(!CodecWrapper_GetCodecInfo(pCPacket->audio, &pThis->codecInfo)) {
        DBG_ERR("[codecs] encoder error 1 \n");        
        return -1;
    }
    if((pCPacket->msPerRTPPacket == 0) || (pCPacket->msPerRTPPacket > 40)) {
        DBG_ERR("[codecs] encoder invalid ms10PerRTPPacket %d !\n", pCPacket->msPerRTPPacket);        
        return -1;
    }
    /* Set RTP packet size. */
    pThis->ms10PerRTPPacket = pCPacket->msPerRTPPacket * 10;
    DBG_TRC("[codecs] encoder ms10PerRTPPacket %d\n", pThis->ms10PerRTPPacket);        
    /* Create new encoder */
    pThis->pEncoder = CodecWrapper_CreateEncoder(pCPacket->audio, (int)pCPacket->g726_via_rfc3551, (int)pCPacket->is_clearmode);
    if(pThis->pEncoder == NULL){
        DBG_ERR("[codecs] encoder error 2 \n");	
    return -1;
    }
#ifdef CONFIG_CAPI_CODEC_VAD
    /* Set VAD settings. If cannot create VAD, then silently deactivate VAD. */
    pThis->bVAD = pCPacket->bVAD;
    pThis->bCNG = pCPacket->bCNG;
    if(pThis->bVAD  &&  pThis->pVAD == NULL) {
        pThis->pVAD = VAD_new(pCPacket->nVADThreshold);
#ifdef ENC_TEST
        printk("[codecs] VAD");
#endif
        if(pThis->pVAD == NULL)
            pThis->bVAD = 0;
    }
#endif
    /* Create or adjust temporary buffer */
    pThis->nLenInput = GetInputSamplesPerRTPPacket(pThis);
    switch( pThis->codecInfo.codec) {
#ifdef CONFIG_CAPI_CODEC_G729
        case AudioG729:
            pThis->nLenInputTail = GetInputSamplesPer10ms(pThis); // Async-Codecs max. nur in 10 ms Paketen rechnen aus Latenzgruenden
            break;
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G729 ---*/
#ifdef CONFIG_CAPI_CODEC_G722
        case AudioG722_64:
            pThis->nLenInputTail = ggT_Stein(GetInputSamplesPer10ms(pThis), (GetInputSamplesPerRTPPacket(pThis)));
            if(pThis->nLenInputTail != GetInputSamplesPer10ms(pThis)) {
                DBG_ERR("[codecs] nLenInputTail reduced to %d\n", pThis->nLenInputTail);
            }
            break;
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G722 ---*/
#ifdef CONFIG_CAPI_CODEC_G726
        case AudioG726_16:
        case AudioG726_32:
            pThis->nLenInputTail = GetInputSamplesPer10ms(pThis); // Async-Codecs max. nur in 10 ms Paketen rechnen aus Latenzgruenden
            break;
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G726 ---*/
        default:
            pThis->nLenInputTail = pThis->nLenInput;
            break;
    }
    pThis->pPayloadPos = 0;
    if(pThis->pInput == NULL) {
        pThis->pInput = malloc((pThis->nLenInput)* sizeof *pThis->pInput);
    } else {
        void *new_p;

        /* Call encoder to allow the new encoder to consume input before we may discard
           it (buffer might get smaller). */
        encLen = RTPAudioEncoder_Encode(pThis, NULL, 0, pPacket, payload);

        new_p = malloc(pThis->nLenInput * sizeof *pThis->pInput);
        if (new_p != NULL) {
            if(pThis->nLenInputFilled  < pThis->nLenInput) { 
                memcpy(new_p, pThis->pInput + pThis->pInputPos, pThis->nLenInputFilled * sizeof *pThis->pInput);
            } else {
                DBG_ERR("[codecs] encoder supress overflow\n");
                pThis->nLenInputFilled = 0;
            }
        }
        free(pThis->pInput);
        pThis->pInput = new_p;
    }
    pThis->pInputPos = 0;
    DBG_TRC("%s: Codec: %d nLenInput %d nLenInputTail %d\n", __func__, pThis->codecInfo.codec, pThis->nLenInput, pThis->nLenInputTail);
    /* Buffer must exist. */
    if(pThis->pInput == NULL) {
        CodecWrapper_DeleteEncoder(pThis->pEncoder);
        DBG_ERR("[codecs] encoder error 3 \n");
        return -1;
    }
	pThis->codec   = pCPacket->audio;
    pThis->markbit = 1;
    return encLen;

}
/*--------------------------------------------------------------------------------*\
 * zu einem anderen Inputformat schalten (nur fuer G722 relevant)
 * ret: 0 ok 
\*--------------------------------------------------------------------------------*/
int RTPAudioEncoder_ChangeInParam(struct SRTPAudioEncoder *pThis, unsigned int inparam) {
    switch(pThis->codec) {
#ifdef CONFIG_CAPI_CODEC_G722
        case AudioG722_64:
            if(inparam == CAPICODEC_LIN16) {
                return 0;
            }
            if(inparam == CAPICODEC_G722) {
                if(pThis->pEncoder != NULL) {
                    CodecWrapper_DeleteEncoder(pThis->pEncoder);
                    pThis->pEncoder = CodecWrapper_CreateEncoder(AudioG722_64_Transp, 0, 0);
                    pThis->codec           = AudioG722_64_Transp;    
                    /*--- /2: nur halb soviel Samples im speziellen G722-Format statt LIN16 !! ---*/
                    pThis->nLenInput       = GetInputSamplesPerRTPPacket(pThis) / 2;
                    pThis->nLenInputTail   = pThis->nLenInput;
                    pThis->pInputPos       = 0;
                    pThis->nLenInputFilled = 0;
                    DBG_TRC("change encoder to AudioG722_64_Transp\n");
                    return 0;
                }
            }
            break;
        case AudioG722_64_Transp:
            if(inparam == CAPICODEC_G722) {
                return 0;
            }
            if(inparam == CAPICODEC_LIN16) {
                if(pThis->pEncoder != NULL) {
                    CodecWrapper_DeleteEncoder(pThis->pEncoder);
                    pThis->pEncoder = CodecWrapper_CreateEncoder(AudioG722_64, 0, 0);
                    pThis->codec           = AudioG722_64;    
                    pThis->nLenInput       = GetInputSamplesPerRTPPacket(pThis);
                    pThis->nLenInputTail = ggT_Stein(GetInputSamplesPer10ms(pThis), (GetInputSamplesPerRTPPacket(pThis)));
                    pThis->pInputPos       = 0;
                    pThis->nLenInputFilled = 0;
                    DBG_TRC("change encoder to AudioG722_64\n");
                    return 0;
                }
            }
            break;
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G722 ---*/
        default:
            break;
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int RTPAudioEncoder_Encode(struct SRTPAudioEncoder *pThis,
        const __int16 * pData, size_t nSamplesIn, struct rtp_header *pPacket, unsigned char *payload) {
    size_t payloadlenexp = 0; 
    int retVal = 0;  

    /* No encoder available? */
    if(pThis->pEncoder == NULL) {
        return -1;
    }
    /* While we have data. */
    do {
#ifdef CONFIG_CAPI_CODEC_VAD
        int bSilence = 0;
#endif
        if(pThis->nLenInputFilled < pThis->nLenInputTail) {
            /* Fill temporary buffer from input. */
            size_t nLen = nSamplesIn;
            if(nLen > pThis->nLenInputTail - pThis->nLenInputFilled) {
                nLen = pThis->nLenInputTail - pThis->nLenInputFilled;
            }
            /* Buffer might be full if RTPAudioEncoder_reinit calls us. */
            if(nLen > 0) {
                /*--- DBG_TRC("[codecs] copy %d IPos %d LenTail %d LenInput %d Filled %d\n", nLen, pThis->pInputPos, pThis->nLenInputTail, pThis->nLenInput, pThis->nLenInputFilled); ---*/
                if(pThis->pInputPos + pThis->nLenInputFilled + nLen > pThis->nLenInput) {
                    DBG_ERR("[codecs] error no copy IPos %d + Filled %d + nLen %d > nLenInput %d\n", pThis->pInputPos, pThis->nLenInputFilled, nLen, pThis->nLenInput);
                } else {
                    memcpy(pThis->pInput + pThis->pInputPos + pThis->nLenInputFilled, pData, nLen * sizeof *pData);
                    pData                  += nLen;
                    nSamplesIn             -= nLen;
                    pThis->nLenInputFilled += nLen;
                }
            }
            /* Is the buffer full? */
            if(pThis->nLenInputFilled < pThis->nLenInputTail) {
                if(nSamplesIn) DBG_ERR("[codecs] nSamplesIn %d != 0 \n", nSamplesIn);
                return retVal;   // 0 no buffer ready, else bufferlen
            }
        }
        /* The buffer is consumed. */
        pThis->nLenInputFilled -= pThis->nLenInputTail;
        pThis->timestamp       += pThis->nLenInputTail;

        /* Do VAD? */
#ifdef CONFIG_CAPI_CODEC_VAD
        if(pThis->bVAD && (pThis->pInputPos + pThis->nLenInputTail == pThis->nLenInput)) {
            /* Is this silence? */
            DBG_TRC("[codecs] VAD: Codec IPos %d LenTail %d LenInput %d\n", pThis->pInputPos, pThis->nLenInputTail, pThis->nLenInput);
            bSilence = VAD_Decide(pThis->pVAD, pThis->pInput, pThis->nLenInput);
        }
        /* Silence? */
        if(bSilence) {
            retVal = doVAD(pThis, pPacket, payload);
        } else { 
           /* No silence */
#endif // CONFIG_CAPI_CODEC_VAD
            /*--- DBG_TRC("[codecs]Encode: IPos %d LenTail %d LenInput %d\n", pThis->pInputPos, pThis->nLenInputTail, pThis->nLenInput); ---*/
            pPacket->timestamp = pThis->timestamp;

            pPacket->markbit = pThis->markbit;
            pThis->markbit = 0;

            /* Encode into the packet */
            if(pThis->pEncoder->DSPHandle) {
                int InLen = pThis->nLenInputTail;
                payloadlenexp = 10; /*--- fixme: maxsize nur entsprechend G729 ---*/
                codec_dsp_encoder(pThis->pEncoder->DSPHandle, pThis->pInput + pThis->pInputPos, &InLen,
                                                                              payload + pThis->pPayloadPos, &payloadlenexp);
            } else if(pThis->pEncoder->AsyncHandle) {
                pThis->pEncoder->EncodeFramesAsync(pThis->pEncoder->AsyncHandle, pThis->pInput + pThis->pInputPos , pThis->nLenInputTail,
                    payload + pThis->pPayloadPos, &payloadlenexp);
            } else {
                pThis->pEncoder->EncodeFrames(pThis->pEncoder, pThis->pInput + pThis->pInputPos, pThis->nLenInputTail,
                    payload + pThis->pPayloadPos, &payloadlenexp);
            }
            pThis->pPayloadPos += payloadlenexp;
            pThis->pInputPos   += pThis->nLenInputTail;

            if (pThis->pInputPos >= pThis->nLenInput) {
                if(pThis->pInputPos > pThis->nLenInput) DBG_ERR("[codecs] error: payloadsize to great: pInputPos %d nLenInput %d pPayloadPos %d\n", pThis->pInputPos, pThis->nLenInput, pThis->pPayloadPos);
                pThis->pInputPos = 0;
                retVal           = pThis->pPayloadPos;
            }
            ++pThis->stat.packetsVoice;
            pThis->stat.octetsVoice += payloadlenexp;
#ifdef CONFIG_CAPI_CODEC_VAD
            pThis->bInSilence = 0;
        }
#endif  // CONFIG_CAPI_CODEC_VAD
        if(retVal) {
            /*--- RTP-Packet aufgesammelt:  ---*/
            /*--- DBG_TRC("[%lu][codecs] sendpacket Payload %d IPos %d LenTail %d LenInput %d\n", jiffies, pThis->pPayloadPos, pThis->pInputPos, pThis->nLenInputTail, pThis->nLenInput); ---*/
            pThis->pPayloadPos = 0;
            if(nSamplesIn) {
                /*--- noch Restdaten ? fuer den naechsten Aufruf merken ---*/
                memcpy(pThis->pInput, pData, nSamplesIn * sizeof *pData);
                pThis->nLenInputFilled += nSamplesIn;
                /*--- DBG_ERR("[%lu][codecs] sendpacket rest Filled %d payload %d\n", jiffies, nSamplesIn, retVal); ---*/
            }
            break;
        }
    } while(nSamplesIn);
    return retVal;
}

#ifdef CONFIG_CAPI_CODEC_VAD
static int doVAD(struct SRTPAudioEncoder *pThis, struct rtp_header *pPacket, unsigned char *payload)
{
    size_t payloadlenexp=0; 

#ifdef ENC_TEST
    printk("[codecs] Silence \n");
#endif
    if(pThis->bInSilence) {
        /* Check if noise level changed. Otherwise nothing to do. */
        unsigned char newlevel = VAD_GetCNG(pThis->pVAD);
        if(newlevel <= pThis->prevCNGpayload + 000  &&  newlevel + 000 >= pThis->prevCNGpayload) {
            ++pThis->stat.packetsSilence;
        }
        else {
            /* Send one silence (CNG) packet. */

            pPacket->timestamp = pThis->timestamp;

#ifdef ENC_TEST
    printk("[codecs] bInSilence \n");
#endif
            /* Fill CNG packet. */
            pPacket->paytype =  13;
            payload[0] = pThis->prevCNGpayload = newlevel;
            payloadlenexp = 1;

            pThis->prevCNGpayload = newlevel;
            ++pThis->stat.packetsCNG;
            pThis->stat.octetsCNG += payloadlenexp;
        }
    } else {
        pThis->markbit = 1;

        if(pThis->bCNG) {
            /* Send one silence (CNG) packet. */

            pPacket->timestamp = pThis->timestamp;

#ifdef ENC_TEST
    printk("[codecs] bCNG \n");
#endif
            /* Fill CNG packet. */
            pPacket->paytype = 13;
            payload[0] = pThis->prevCNGpayload = VAD_GetCNG(pThis->pVAD);
            payloadlenexp = 1;

            pThis->bInSilence = -1;
            ++pThis->stat.packetsCNG;
            pThis->stat.octetsCNG += payloadlenexp;
        }
        else {
            ++pThis->stat.packetsSilence;
        }
    }
    pThis->pInputPos   = 0;
    return payloadlenexp;
}
#endif // CONFIG_CAPI_CODEC_VAD


unsigned long RTPAudioEncoder_GetTimeStamp(const struct SRTPAudioEncoder *pThis)
{
    return pThis->timestamp;
}

/* Fill Statistics */
void RTPAudioEncoder_GetStat(struct StatPacket *sPacket, struct SRTPAudioEncoder *pThis) {
    sPacket->packetsVoice = pThis->stat.packetsVoice;	    // Anzahl gesendeter RTP Pakete (mit kodierten Daten)
    sPacket->packetsCNG = pThis->stat.packetsCNG;	    	// Anzahl gesendeter CNG Pakete
    sPacket->packetsSilence = pThis->stat.packetsSilence;	// Anzahl Pakete Silence
    sPacket->octetsVoice = pThis->stat.octetsVoice;			// Gesamte Payloadlänge (mit kodierten Daten)
    sPacket->octetsCNG = pThis->stat.octetsCNG;		        // Gesamte Payloadlänge (mit Comfort Noise Daten)

}
enum e_Audio RTPAudioEncoder_GetCodec(struct SRTPAudioEncoder *pThis, unsigned int *flag) { 
    if(pThis == NULL) {
        return AudioOff;
    }
#ifdef CONFIG_CAPI_CODEC_G726
    switch(pThis->codec) {
        case AudioG726_16:
        case AudioG726_24:
        case AudioG726_32:
        case AudioG726_40:
            *flag = ((struct SAudioEncoderG726 *)pThis)->bitorder;
            break;
        default:
            *flag = 0;
    }
#else
    *flag = 0;
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G726 ---*/
    return pThis->codec;
}
/* ************************************* static functions ************************************* */

size_t GetFramesPerRTPPacket(const struct SRTPAudioEncoder *pEnc)
{
    /* How many frames are in 20 ms? */
    size_t nFrames = pEnc->ms10PerRTPPacket / pEnc->codecInfo.ms10;

    /* Must encode 1 frame minimum. */
    if(nFrames == 0)
        nFrames = 1;

    return nFrames;
}

size_t GetInputSamplesPerRTPPacket(const struct SRTPAudioEncoder *pEnc)
{
    /* Packet size in ms */
    size_t ms10 = GetFramesPerRTPPacket(pEnc) * pEnc->codecInfo.ms10;

    /* Number of samples. */
    /*--- printk("frm=%d ms10 %d %d = %d\n", GetFramesPerRTPPacket(pEnc), ms10, pEnc->codecInfo.outputFreq, pEnc->codecInfo.outputFreq * ms10 / 10000); ---*/
    return pEnc->codecInfo.outputFreq * ms10 / 10000;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static size_t GetInputSamplesPer10ms(const struct SRTPAudioEncoder *pEnc) {
    /* Number of samples. */
    return pEnc->codecInfo.outputFreq / 100;
}

size_t GetMaxOutputBytesPerRTPPacket(const struct SRTPAudioEncoder *pEnc)
{
    return GetFramesPerRTPPacket(pEnc) * pEnc->codecInfo.maxFrameSize;
}
