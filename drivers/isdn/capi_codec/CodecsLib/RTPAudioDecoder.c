#ifdef __KERNEL__
#include <linux/string.h>
#include <linux/codec_dsp.h>
#include <linux/capi_codec.h>
#else
#include <stdlib.h>
#include <memory.h>
#endif

//#include "config.h"
#include "RTPAudioDecoder.h"
#include "CodecWrapper.h"
#include "Audio/typedef.h"
#ifdef CONFIG_CAPI_CODEC_CNG
#include "Audio/CNG/g711plc.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G726
#include "Audio/G.726/AudioDecoderG726.h"
#endif/*--- #ifdef CONFIG_CAPI_CODEC_G726 ---*/

#undef STATISTICS

#define TRACETOFILE
#undef TRACETOFILE

/*--- #define DBG_TRC(args...) printk(args) ---*/
#define DBG_TRC(args...)

#ifdef CONFIG_CAPI_CODEC_CNG
static int RTPAudioDecoder_PLC(struct SRTPAudioDecoder *pThis, __int16 * pDataOut, size_t * pSamplesOut);
#endif

/* Audio Decoder */
struct SRTPAudioDecoder
{
	/* Current decoder and information about it. */
	enum e_Audio codec;
	struct SAudioDecoder *pDecoder;
	struct SCodecInfo codecInfo;
#ifdef CONFIG_CAPI_CODEC_CNG
	struct SPLCState PLCState;
#endif
    unsigned int PLCCnt;
#ifdef STATISTICS /*statistics */
	struct SAudioDecoderStat stat;
#endif

#ifdef TRACETOFILE
	FILE *fin, *fout;
#endif
};

struct SRTPAudioDecoder *RTPAudioDecoder_new(struct SRTPAudioDecoder * p)
{
	p = malloc(sizeof(struct SRTPAudioDecoder));
	if(p == NULL)
		return NULL;

	p->codec= AudioOff;
	p->pDecoder = (struct SAudioDecoder*)NULL;
	p->PLCCnt   = 0;
#ifdef CONFIG_CAPI_CODEC_CNG
	PLCInit(&p->PLCState);
#endif
#ifdef STATISTICS
    p->stat.maskCodecs = 0;
#endif

#ifdef TRACETOFILE
	/* only works for one decoder instance */
	p->fin = fopen("/var/tmp/dec_in", "wb");
	p->fout = fopen("/var/tmp/dec_out", "wb");
#endif
	return p;
}

void RTPAudioDecoder_delete(struct SRTPAudioDecoder *pThis)
{
#ifdef TRACETOFILE
	if(pThis->fin)
		fclose(pThis->fin);
	if(pThis->fout)
		fclose(pThis->fout);
#endif

	if(pThis != NULL) {
		if(pThis->pDecoder != NULL)
			CodecWrapper_DeleteDecoder(pThis->pDecoder);
		free(pThis);
	}
}

void RTPAudioDecoder_reinit(struct SRTPAudioDecoder *pThis, struct DataPacket *pDPacket,
                            unsigned char g726_via_rfc3551, unsigned char is_clearmode) 
{

    enum e_Audio audio = pDPacket->header.paytype; 

	if(pThis->pDecoder != NULL) {
		CodecWrapper_DeleteDecoder(pThis->pDecoder);
		pThis->pDecoder = NULL;
	}

	pThis->codec = audio;
	if (CodecWrapper_GetCodecInfo(audio, &pThis->codecInfo))
		pThis->pDecoder = CodecWrapper_CreateDecoder(audio, (int)g726_via_rfc3551, (int)is_clearmode);
#ifdef STATISTICS
	pThis->stat.maskCodecs |= 1 << (int)audio;
#endif
}
/*--------------------------------------------------------------------------------*\
 * fuer Netzwerk nicht sichtbar: G722-Transp auf G722_64 abbilden
\*--------------------------------------------------------------------------------*/
enum e_Audio MapCodec(enum e_Audio codec) {
    return (codec == AudioG722_64_Transp) ? AudioG722_64 : codec ;
}
/*--------------------------------------------------------------------------------*\
 * zu einem anderen Outputformat schalten (nur fuer G722 relevant)
 * ret: 0 ok 
\*--------------------------------------------------------------------------------*/
int RTPAudioDecoder_ChangeOutParam(struct SRTPAudioDecoder *pThis, unsigned int outparam) {
    /*--- DBG_TRC("<%d: %d>", pThis->codec, outparam); ---*/
    switch( pThis->codec ) {
#ifdef CONFIG_CAPI_CODEC_G722
        case AudioG722_64:
            if(outparam == CAPICODEC_LIN16) {
                return 0;
            }
            if(outparam == CAPICODEC_G722) {
                if(pThis->pDecoder != NULL) {
                    CodecWrapper_DeleteDecoder(pThis->pDecoder);
                    pThis->pDecoder = CodecWrapper_CreateDecoder(AudioG722_64_Transp, 0, 0);
                    pThis->codec    = AudioG722_64_Transp;    
                    DBG_TRC("change decoder to AudioG722_64_Transp\n");
                    return 0;
                }
            }
            break;
        case AudioG722_64_Transp:
            if(outparam == CAPICODEC_G722) {
                return 0;
            }
            if(outparam == CAPICODEC_LIN16) {
                if(pThis->pDecoder != NULL) {
                    CodecWrapper_DeleteDecoder(pThis->pDecoder);
                    pThis->pDecoder = NULL;
                    pThis->pDecoder = CodecWrapper_CreateDecoder(AudioG722_64, 0, 0);
                    pThis->codec    = AudioG722_64;    
                    DBG_TRC("change decoder to AudioG722_64\n");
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
 * ret:   1 Codecchange
 *      < 0 Fehler
 *        2 ??
\*--------------------------------------------------------------------------------*/
int RTPAudioDecoder_Decode(struct SRTPAudioDecoder *pThis, struct DataPacket *pDPacket,
                           unsigned char g726_via_rfc3551, unsigned char is_clearmode, 
						   const unsigned char * pData, size_t *pBytesIn,
						   __int16 * pDataOut, size_t *pSamplesOut) 
{
    enum e_Audio codec = pDPacket->header.paytype; 
    int ret = 0;

#ifdef CONFIG_CAPI_CODEC_CNG 
	/* Comfort noise. */
/* Payload type 19 raus! Der ist nicht der richtige laut RFC. */
	if(codec == AudioCNG) {   // todo co || pRTPHeader->paytype == 19) {
		// Store CNG payload data.
		PLCCNGDecoderLoad( &pThis->PLCState, pData, *pBytesIn );
		*pSamplesOut = 0;
		return 2;
	}
#endif // CONFIG_CAPI_CODEC_CNG
    
	/* Codec change. */
	if(codec != MapCodec(pThis->codec)) {
		RTPAudioDecoder_reinit(pThis, pDPacket, g726_via_rfc3551, is_clearmode);
        ret = 1;
    }
	/* No codec available? */
	if(pThis->pDecoder == NULL) {
		*pBytesIn = 0;
		*pSamplesOut = 0;
		return -1;
	}

	/* Call decoder. */
    {
     /*--- int tmp_in = *pBytesIn; ---*/
     /*--- int tmp_out = *pSamplesOut; ---*/
    if(pThis->pDecoder->DSPHandle) {
        codec_dsp_decoder(pThis->pDecoder->DSPHandle, (unsigned char *)pData, pBytesIn, pDataOut, pSamplesOut);
/*--- printk("dec:%d: %d %d %d %d %d %d %d %d\n", *pSamplesOut, pDataOut[0], pDataOut[1], pDataOut[2], pDataOut[3], pDataOut[4], pDataOut[5], pDataOut[6], pDataOut[7]); ---*/
    } else if(pThis->pDecoder->AsyncHandle) {
        pThis->pDecoder->DecodeAsync(pThis->pDecoder->AsyncHandle, pData, pBytesIn, pDataOut, pSamplesOut);
    } else {
        pThis->pDecoder->Decode(pThis->pDecoder, pData, pBytesIn, pDataOut, pSamplesOut);
    }
/*--- printk("dec: in %d -> %d out: %d ->%d\n", tmp_in, *pBytesIn, tmp_out, *pSamplesOut); ---*/
    }
    if(pThis->codec == AudioG722_64_Transp) {
        /*--- kein PLC fuer G722-Daten ---*/
        return ret;
    }
#ifdef CONFIG_CAPI_CODEC_CNG
    PLCAddToHistory(&pThis->PLCState, pDataOut, *pSamplesOut);
#endif
#ifdef TRACETOFILE
	fwrite(pData, 1, *pBytesIn, pThis->fin);
	fwrite(tmpbuf, sizeof tmpbuf[0], *pSamplesOut, pThis->fout);
#endif

	return ret;
}

#ifdef CONFIG_CAPI_CODEC_CNG
int RTPAudioDecoder_gen_noise(struct SRTPAudioDecoder *pThis,
		                      __int16 * pDataOut, size_t * pSamplesOut,
                              int cng_only, int *bExpected)
{
	/* If cannot generate CNG, then do PLC. */
	*bExpected = PLCIsCNGActive(&pThis->PLCState);
	if(!*bExpected  &&  cng_only)
		return -1;
	return RTPAudioDecoder_PLC(pThis, pDataOut, pSamplesOut);
}
#endif // CONFIG_CAPI_CODEC_CNG

#ifdef STATISTICS
void RTPAudioDecoder_GetStat(const struct SRTPAudioDecoder * pThis, struct SAudioDecoderStat *pStat)
{
	*pStat = pThis->stat;
}
#endif
unsigned int RTPAudioDecoder_GetPLCCnt(struct SRTPAudioDecoder * pThis) {
    unsigned int plccnt = pThis->PLCCnt;
    pThis->PLCCnt = 0;
    return plccnt;
}
enum e_Audio RTPAudioDecoder_GetCodec(struct SRTPAudioDecoder *pThis, unsigned int *flag) { 
    if(pThis == NULL) {
        return AudioOff;
    }
#ifdef CONFIG_CAPI_CODEC_G726
    switch(pThis->codec) {
        case AudioG726_16:
        case AudioG726_24:
        case AudioG726_32:
        case AudioG726_40:
            *flag = ((struct SAudioDecoderG726 *)pThis)->bitorder;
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

#ifdef CONFIG_CAPI_CODEC_CNG
int RTPAudioDecoder_PLC(struct SRTPAudioDecoder *pThis, __int16 * pDataOut, size_t * pSamplesOut)
{
    if(!PLCIsCNGActive(&pThis->PLCState)) {
        /* Can the codec do PLC? */
        if(pThis->pDecoder != NULL  &&  pThis->codecInfo.bHasPLC) {
            /* Call decoder. */
            size_t nSamplesOut = *pSamplesOut;
            if(pThis->pDecoder->DSPHandle) {
                codec_dsp_decoder(pThis->pDecoder->DSPHandle, NULL, NULL, pDataOut, &nSamplesOut);
                /*--- printk("decplc:%d: %d %d %d %d %d %d %d %d\n", nSamplesOut, pDataOut[0], pDataOut[1], pDataOut[2], pDataOut[3], pDataOut[4], pDataOut[5], pDataOut[6], pDataOut[7]); ---*/
            } else if(pThis->pDecoder->AsyncHandle) {
                pThis->pDecoder->DecodeAsync(pThis->pDecoder->AsyncHandle, NULL, NULL, pDataOut, pSamplesOut);
            } else {
                pThis->pDecoder->Decode(pThis->pDecoder, NULL, NULL, pDataOut, &nSamplesOut);
            }
            /*--- printk("decplc: out: %d ->%d\n", *pSamplesOut, nSamplesOut); ---*/
            if(nSamplesOut != 0) {
                PLCAddToHistory(&pThis->PLCState, pDataOut, nSamplesOut);
                *pSamplesOut = nSamplesOut;
                return 0;
            }
        }
    }
    /* Silence. */
    pThis->PLCCnt += *pSamplesOut;
    PLCDoFe(&pThis->PLCState, pDataOut, pSamplesOut);
    return 0;
}
#endif // CONFIG_CAPI_CODEC_CNG
