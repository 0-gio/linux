#include "stdafx.h"
#include "typedef.h"

#ifdef __KERNEL__
#include <linux/codec_dsp.h>
#endif
#include "CodecWrapper.h"
#ifdef CONFIG_CAPI_CODEC_G711
#include "G.711/AudioEncoderG711.h"
#include "G.711/AudioDecoderG711.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G7222
#include "G.722.2/AudioDecoderG7222.h"
#include "G.722.2/AudioEncoderG7222.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G723
#include "G.723.1/AudioDecoderG7231.h"
#include "G.723.1/AudioEncoderG7231.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G729
#include "G.729.a/AudioDecoderG729a.h"
#include "G.729.a/AudioEncoderG729a.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G726
#include "G.726/AudioDecoderG726.h"
#include "G.726/AudioEncoderG726.h"
#endif
#ifdef CONFIG_CAPI_CODEC_ILBC
#include "ILBC/AudioDecoderILBC.h"
#include "ILBC/AudioEncoderILBC.h"
#endif
/*--- #ifdef CONFIG_CAPI_CODEC_LINEAR ---*/
#include "Linear/AudioDecoderLinear.h"
#include "Linear/AudioEncoderLinear.h"
/*--- #endif ---*/
#ifdef CONFIG_CAPI_CODEC_SPEEX
#include "Speex/AudioDecoderSpeex.h"
#include "Speex/AudioEncoderSpeex.h"
#endif
#ifdef CONFIG_CAPI_CODEC_G722
#include "G.722/AudioDecoderG722.h"
#include "G.722/AudioEncoderG722.h"
#endif

#ifdef CONFIG_CAPI_CODEC_SPEEX
#include "loadcodex.h"
#endif

/* Functions for creating/destroying codecs. */

struct SAudioEncoder *CodecWrapperAR7_CreateEncoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode)
{
	struct SAudioEncoder *pEnc = NULL;

    if ((is_clearmode == 2) && (codec == AudioClearMode)) {  /* analog Daten */
       codec = AudioG711A;
    }

	switch(codec) {
#ifdef CONFIG_CAPI_CODEC_G711
	case AudioG711A:	/* flow through */
	case AudioG711A_16000:
    case AudioClearMode:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG711));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG711_ctor((struct SAudioEncoderG711*)pEnc, SAudioEncoderG711_ALaw);
        }
		break;
	case AudioG711u:	/* flow through */
	case AudioG711u_16000:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG711));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG711_ctor((struct SAudioEncoderG711*)pEnc, SAudioEncoderG711_yLaw);
        }
		break;
	case AudioISDN:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG711));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG711_ctor((struct SAudioEncoderG711*)pEnc, SAudioEncoderG711_ISDN);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G7222
	case AudioG7222:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG7222));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG7222_ctor((struct SAudioEncoderG7222*)pEnc, G7222Mode1585);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G723
	case AudioG7231:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG7231));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG7231_ctor((struct SAudioEncoderG7231*)pEnc, Rate63, 1, 1);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G729
	case AudioG729:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG729a));
        if (pEnc) {
            pEnc->MaxInputSample    = 80;   /*--- mario: fixme: feste Werte fuer 10 msec  ---*/
            pEnc->MaxOutputBytes    = 10;   /*--- mario: fixme: feste Werte fuer 10 msec  ---*/
            pEnc->name              = "G729_E";
            pEnc->EncodeFramesAsync = CodecEncodeFramesAsync;
            SAudioEncoderG729a_ctor((struct SAudioEncoderG729a*)pEnc);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G726        
	case AudioG726_16:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG726));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG726_ctor((struct SAudioEncoderG726*)pEnc, 16, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break; 
	case AudioG726_24:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG726));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG726_ctor((struct SAudioEncoderG726*)pEnc, 24, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
	case AudioG726_32:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG726));
        if (pEnc) {
            /*--- pEnc->MaxInputSample    = 80 * 2 * 1;        ---*//*--- max. 10 msec --*/
            /*--- pEnc->MaxOutputBytes    = 80 * 1; ---*/
            /*--- pEnc->name              = "G726_32_E"; ---*/
            /*--- pEnc->EncodeFramesAsync = CodecEncodeFramesAsync; ---*/
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG726_ctor((struct SAudioEncoderG726*)pEnc, 32, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
	case AudioG726_40:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG726));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG726_ctor((struct SAudioEncoderG726*)pEnc, 40, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_ILBC
	case AudioILBC_20:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderILBC));
        if (pEnc) {
            pEnc->MaxInputSample    = 80 * 2;   /*--- mario: fixme: feste Werte fuer 20 msec  ---*/
            pEnc->MaxOutputBytes    = 38;       /*--- mario: fixme: feste Werte fuer 20 msec  ---*/
            pEnc->name              = "ILBC20_E";
            pEnc->EncodeFramesAsync = CodecEncodeFramesAsync;
            SAudioEncoderILBC_ctor((struct SAudioEncoderILBC*)pEnc, 20);
        }
		break;
	case AudioILBC_30:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderILBC));
        if (pEnc) {
            pEnc->MaxInputSample    = 80 * 3;   /*--- mario: fixme: feste Werte fuer 30 msec  ---*/
            pEnc->MaxOutputBytes    = 50;       /*--- mario: fixme: feste Werte fuer 30 msec  ---*/
            pEnc->name              = "ILBC30_E";
            pEnc->EncodeFramesAsync = CodecEncodeFramesAsync;
            SAudioEncoderILBC_ctor((struct SAudioEncoderILBC*)pEnc, 30);
        }
		break;
#endif
/*--- #ifdef CONFIG_CAPI_CODEC_LINEAR ---*/
	case AudioLinear:	/* flow through */
	case AudioLinear_16000:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderLinear));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderLinear_ctor((struct SAudioEncoderLinear*)pEnc);
        }
		break;
/*--- #endif ---*/
#ifdef CONFIG_CAPI_CODEC_SPEEX
    case AudioSpeexNB3: /* flow through */
    case AudioSpeexNB4: /* flow through */
    case AudioSpeexNB5: /* flow through */
	case AudioSpeex8:
        if (codec_load(&SpeexLib) < 0)
           return NULL;
		{
        void (*ctor)(struct SAudioEncoderSpeex *, struct SAudioEncoderSpeexConfig *);
		struct SAudioEncoderSpeexConfig cfg;
		cfg.modeID = SPEEX_MODEID_NB;
		cfg.complexity = 1;
		cfg.rate = 8000;
		cfg.channels = 1;
		switch(codec) {
		case AudioSpeexNB3:	cfg.quality = 4;	break;
		case AudioSpeexNB4:	cfg.quality = 6;	break;
		case AudioSpeexNB5:	cfg.quality = 8;	break;
		case AudioSpeex8:	
        default:            cfg.quality = -1;   break; 
		}
		cfg.vbr_quality = -1;
		cfg.vbr_enabled = 0;
		cfg.abr_enabled = 0;
		cfg.vad_enabled = 0;
		cfg.dtx_enabled = 0;
		cfg.bitrate = 0;
#if	ACTIVATE_PREPROCESSOR
		cfg.denoise_enabled = 0;
		cfg.agc_enabled = 0;
#endif
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderSpeex));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            ctor = (void (*)(struct SAudioEncoderSpeex *, struct SAudioEncoderSpeexConfig *))SpeexLib.encoder_ctor;
            (*ctor)((struct SAudioEncoderSpeex*)pEnc, &cfg);
        }
		}
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G722
	case AudioG722_64:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG722));
        if (pEnc) {
            pEnc->MaxInputSample    = 80 * 2 * 1;       /*--- max. 10 msec --*/
            pEnc->MaxOutputBytes    = 80 * 1;
            pEnc->name              = "G722_E";
            pEnc->EncodeFramesAsync = CodecEncodeFramesAsync;
            SAudioEncoderG722_ctor((struct SAudioEncoderG722*)pEnc, G722Mode64 );
        }
		break;
	case AudioG722_64_Transp:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG722));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG722_ctor((struct SAudioEncoderG722*)pEnc, G722ModeRouterTranspFormat1);
        }
		break;
	case AudioG722_56:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG722));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG722_ctor((struct SAudioEncoderG722*)pEnc, G722Mode56);
        }
		break;
	case AudioG722_48:
		pEnc = (struct SAudioEncoder*)malloc(sizeof(struct SAudioEncoderG722));
        if (pEnc) {
            pEnc->EncodeFramesAsync = NULL;
            SAudioEncoderG722_ctor((struct SAudioEncoderG722*)pEnc, G722Mode48);
        }
		break;
#endif
	default:
		/*NODEFAULT;*/
		return NULL;
	}
    if (pEnc) {
        /*--- als Alternative DSP-Codec verwenden ---*/
        pEnc->DSPHandle = codec_dsp_encoder_init(codec);
        if(pEnc->DSPHandle) {
            return pEnc;
        }
        if(pEnc->EncodeFramesAsync) {
            pEnc->LinkCount = 2; /*--- da die Daten nun von 2 Prozessen (thread und pcmrouter-kontext) genutzt werden! ---*/
            pEnc->AsyncHandle = CodecInitAsyncEncoder(pEnc);
            /*--- printk("EncodeFramesAsync %p Handle %p\n",pEnc->EncodeFramesAsync, pEnc->AsyncHandle); ---*/
            if(pEnc->AsyncHandle == NULL) {
                pEnc->LinkCount--;
            }
        } else {
           pEnc->LinkCount   = 1;
           pEnc->AsyncHandle = NULL;
        }
    }
	return pEnc;
}

/*--------------------------------------------------------------------------------*\
 * wird im pcmrouter-Kontext aufgerufen
 * falls asynchroner Encoder: auch zusaetzlich beim Beenden der Encoder-Threads
 * (Loesung per LinkCount)
\*--------------------------------------------------------------------------------*/
void CodecWrapperAR7_DeleteEncoder(struct SAudioEncoder *pCodec)
{
    unsigned long flags;
    LOCAL_LOCK();
    /*--- printk("CodecWrapperAR7_DeleteEncoder: %d\n", pCodec->LinkCount); ---*/
    if(pCodec->LinkCount > 1) {
        /*--- noch haengen mehrere Prozesse an den Daten ---*/
        pCodec->LinkCount--;
        if(pCodec->AsyncHandle) {
            CodecExitAsyncEncoder(pCodec->AsyncHandle);
            pCodec->AsyncHandle = NULL;
        }
        LOCAL_UNLOCK();
        return;
    }
    if(pCodec->DSPHandle) {
        codec_dsp_encoder_exit(pCodec->DSPHandle);
        pCodec->DSPHandle = NULL;
    }
    pCodec->dtor(pCodec);
    free(pCodec);
    LOCAL_UNLOCK();
}

struct SAudioDecoder *CodecWrapperAR7_CreateDecoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode)
{
	struct SAudioDecoder *pDec = NULL;

    if ((is_clearmode == 2) && (codec == AudioClearMode))  /* analog Daten */
       codec = AudioG711A;

	switch(codec) {
#ifdef CONFIG_CAPI_CODEC_G711
	case AudioG711A:	/* flow through */
	case AudioG711A_16000:
    case AudioClearMode:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG711));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG711_ctor((struct SAudioDecoderG711*)pDec, SAudioDecoderG711_ALaw);
        }
		break;
	case AudioG711u:	/* flow through */
	case AudioG711u_16000:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG711));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG711_ctor((struct SAudioDecoderG711*)pDec, SAudioDecoderG711_yLaw);
        }
		break;
	case AudioISDN:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG711));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG711_ctor((struct SAudioDecoderG711*)pDec, SAudioDecoderG711_ISDN);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G7222
	case AudioG7222:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG7222));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG7222_ctor((struct SAudioDecoderG7222*)pDec);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G723
	case AudioG7231:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG7231));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG7231_ctor((struct SAudioDecoderG7231*)pDec, Rate63, 1);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G729
    case AudioG729:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG729a));
        if (pDec) {
            pDec->MaxInputBytes     = 10;   /*--- mario: feste Werte fuer 10 msec  ---*/
            pDec->MaxOutputSample   = 80;   /*--- mario: feste Werte fuer 10 msec  ---*/
            pDec->name              = "G729_D";
            pDec->DecodeAsync       = CodecDecodeAsync;
            /*--- pDec->DecodeAsync       = NULL; ---*/
            SAudioDecoderG729a_ctor((struct SAudioDecoderG729a*)pDec);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G726
    case AudioG726_16:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG726));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG726_ctor((struct SAudioDecoderG726*)pDec, 16, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
	case AudioG726_24:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG726));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG726_ctor((struct SAudioDecoderG726*)pDec, 24, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
	case AudioG726_32:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG726));
        if (pDec) {
            /*--- pDec->MaxInputBytes   = 80 * 1;        ---*//*--- max. 10 msec --*/
            /*--- pDec->MaxOutputSample = 80 * 1; ---*/
            /*--- pDec->name            = "G726_32_D"; ---*/
            /*--- pDec->DecodeAsync     = CodecDecodeAsync; ---*/
            pDec->DecodeAsync = NULL;
            SAudioDecoderG726_ctor((struct SAudioDecoderG726*)pDec, 32, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
	case AudioG726_40:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG726));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG726_ctor((struct SAudioDecoderG726*)pDec, 40, g726_via_rfc3551? G726BitOrderRFC3551 : G726BitOrderAAL2);
        }
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_ILBC
	case AudioILBC_20:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderILBC));
        if (pDec) {
            pDec->MaxOutputSample    = 80 * 2;   /*--- mario: fixme: feste Werte fuer 20 msec  ---*/
            pDec->MaxInputBytes    = 38;       /*--- mario: fixme: feste Werte fuer 20 msec  ---*/
            pDec->name              = "ILBC_20_D";
            pDec->DecodeAsync = CodecDecodeAsync;
            SAudioDecoderILBC_ctor((struct SAudioDecoderILBC*)pDec, 20);
        }
		break;
	case AudioILBC_30:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderILBC));
        if (pDec) {
            pDec->MaxInputBytes   = 50;       /*--- max. 30 msec --*/
            pDec->MaxOutputSample = 80 * 3;
            pDec->name            = "ILBC_30_D";
            pDec->DecodeAsync     = CodecDecodeAsync;
            SAudioDecoderILBC_ctor((struct SAudioDecoderILBC*)pDec, 30);
        }
		break;
#endif
/*--- #ifdef CONFIG_CAPI_CODEC_LINEAR ---*/
	case AudioLinear:	/* flow through */
	case AudioLinear_16000:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderLinear));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderLinear_ctor((struct SAudioDecoderLinear*)pDec);
        }
		break;
/*--- #endif ---*/
#ifdef CONFIG_CAPI_CODEC_SPEEX
    case AudioSpeexNB3: /* flow through */
    case AudioSpeexNB4: /* flow through */
    case AudioSpeexNB5: /* flow through */
	case AudioSpeex8:
        if (codec_load(&SpeexLib) < 0)
           return NULL;
		{
        void (*ctor)(struct SAudioDecoderSpeex *, struct SAudioDecoderSpeexConfig *);
		struct SAudioDecoderSpeexConfig cfg;
		cfg.modeID = SPEEX_MODEID_NB;
		cfg.rate = 8000;
		cfg.channels = 1;
		cfg.enh_enabled = 1;
		cfg.loss_percent = -1;
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderSpeex));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            ctor = (void (*)(struct SAudioDecoderSpeex *, struct SAudioDecoderSpeexConfig *))SpeexLib.decoder_ctor;
            (*ctor)((struct SAudioDecoderSpeex*)pDec, &cfg);
        }
		}
		break;
#endif
#ifdef CONFIG_CAPI_CODEC_G722
	case AudioG722_64:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG722));
        if (pDec) {
            pDec->MaxInputBytes   = 80 * 1;       /*--- max. 10 msec --*/
            pDec->MaxOutputSample = 80 * 2 * 1;
            pDec->name            = "G722_D";
            pDec->DecodeAsync     = CodecDecodeAsync;
            SAudioDecoderG722_ctor((struct SAudioDecoderG722*)pDec, G722Mode64);
        }
		break;
	case AudioG722_64_Transp:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG722));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG722_ctor((struct SAudioDecoderG722*)pDec, G722ModeRouterTranspFormat1);
        }
		break;
	case AudioG722_56:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG722));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG722_ctor((struct SAudioDecoderG722*)pDec, G722Mode56);
        }
		break;
	case AudioG722_48:
		pDec = (struct SAudioDecoder*)malloc(sizeof(struct SAudioDecoderG722));
        if (pDec) {
            pDec->DecodeAsync = NULL;
            SAudioDecoderG722_ctor((struct SAudioDecoderG722*)pDec, G722Mode48);
        }
		break;
#endif
    default:
		/*NODEFAULT;*/
		return NULL;
	}
    if (pDec) {
        /*--- als Alternative DSP-Codec verwenden ---*/
        pDec->DSPHandle = codec_dsp_decoder_init(codec);
        /*--- pDec->DSPHandle = NULL; ---*/
        if(pDec->DSPHandle) {
            return pDec;
        }
        if(pDec->DecodeAsync) {
            pDec->LinkCount = 2; /*--- da die Daten nun von 2 Prozessen (thread und pcmrouter-kontext) genutzt werden! ---*/
            pDec->AsyncHandle = CodecInitAsyncDecoder(pDec);
            if(pDec->AsyncHandle == NULL) {
                pDec->LinkCount--;
            }
        } else {
           pDec->LinkCount   = 1;
           pDec->AsyncHandle = NULL;
        }

    }
	return pDec;
}

void CodecWrapperAR7_DeleteDecoder(struct SAudioDecoder *pCodec)
{
    unsigned long flags;
    LOCAL_LOCK();
    if(pCodec->LinkCount > 1) {
        /*--- noch haengen mehrere Prozesse an den Daten ---*/
        pCodec->LinkCount--;
        if(pCodec->AsyncHandle) {
            CodecExitAsyncDecoder(pCodec->AsyncHandle);
            pCodec->AsyncHandle = NULL;
        }
        LOCAL_UNLOCK();
        return;
    }
    if(pCodec->DSPHandle) {
        codec_dsp_decoder_exit(pCodec->DSPHandle);
        pCodec->DSPHandle = NULL;
    }
    pCodec->dtor(pCodec);
    free(pCodec);
    LOCAL_UNLOCK();
}
