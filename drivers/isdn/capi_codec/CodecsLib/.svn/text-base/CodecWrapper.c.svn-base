#include "CodecWrapper.h"

#undef _WIN32

#ifdef _WIN32
#include "CodecWrapperAlice.h"
#else
#include "Audio/CodecWrappAR7.h"
#endif

#ifdef CONFIG_CAPI_CODEC_SPEEX
#include "loadcodex.h"
#endif

/* Information about a codec. */

int CodecWrapper_GetCodecInfo(enum e_Audio codec, struct SCodecInfo *p)
{
	p->codec = codec;
	switch(codec) {
#ifdef CONFIG_CAPI_CODEC_G711
	case AudioG711A:	/* flow through */
	case AudioG711u:	/* flow through */
	case AudioISDN:
    case AudioClearMode:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 8;
		p->maxFrameSize = 8;
		p->bHasPLC = 0;
		return 1;
	case AudioG711A_16000:	/* flow through */
	case AudioG711u_16000:
		p->outputFreq = 16000;
		p->ms10 = 10;
		p->minFrameSize = 16;
		p->maxFrameSize = 16;
		p->bHasPLC = 0;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_G7222
    case AudioG7222:
		p->outputFreq = 8000;
		p->ms10 = 200;
		p->minFrameSize = 5;
		p->maxFrameSize = 60;
		p->bHasPLC = 0;  /* 1 */
		return 1;
#endif
#ifdef _WIN32
	case AudioG728:
		p->outputFreq = 8000;
		p->ms10 = 25;
		p->minFrameSize = 5;
		p->maxFrameSize = 5;
		p->bHasPLC = 0;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_G723
	case AudioG7231:
		p->outputFreq = 8000;
		p->ms10 = 300;
		p->minFrameSize = 4;
		p->maxFrameSize = 24;
		p->bHasPLC = 1;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_G729
    case AudioG729:
		p->outputFreq = 8000;
		p->ms10 = 100;
		p->minFrameSize = 10;
		p->maxFrameSize = 10;
		p->bHasPLC = 1;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_G726
	case AudioG726_16:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 2;
		p->maxFrameSize = 2;
		p->bHasPLC = 0;
		return 1;
	case AudioG726_24:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 3;
		p->maxFrameSize = 3;
		p->bHasPLC = 0;
		return 1;
	case AudioG726_32:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 4;
		p->maxFrameSize = 4;
		p->bHasPLC = 0;
		return 1;
	case AudioG726_40:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 5;
		p->maxFrameSize = 5;
		p->bHasPLC = 0;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_ILBC
	case  AudioILBC_20:
		p->outputFreq = 8000;
		p->ms10 = 200;
		p->minFrameSize = 38;
		p->maxFrameSize = 38;
		p->bHasPLC = 0;
		return 1;
	case  AudioILBC_30:
		p->outputFreq = 8000;
		p->ms10 = 300;
		p->minFrameSize = 50;
		p->maxFrameSize = 50;
		p->bHasPLC = 0;
		return 1;
#endif
/*--- #ifdef CONFIG_CAPI_CODEC_LINEAR ---*/
    case AudioLinear:
		p->outputFreq = 8000;
		p->ms10 = 10;
		p->minFrameSize = 16;
		p->maxFrameSize = 16;
		p->bHasPLC = 0;
		return 1;
    case AudioLinear_16000:
		p->outputFreq = 16000;
		p->ms10 = 10;
		p->minFrameSize = 32;
		p->maxFrameSize = 32;
		p->bHasPLC = 0;
		return 1;
/*--- #endif ---*/
#ifdef CONFIG_CAPI_CODEC_SPEEX
    case AudioSpeexNB3: /* flow through */
    case AudioSpeexNB4: /* flow through */
    case AudioSpeexNB5: /* flow through */
    case AudioSpeex8:
        if(codec_load(&SpeexLib) < 0)
           return 0;

		p->outputFreq = 8000;
		p->ms10 = 200;
		switch(codec) {
		case AudioSpeexNB3:	p->minFrameSize = 20; p->maxFrameSize = 20;	break;
		case AudioSpeexNB4:	p->minFrameSize = 27; p->maxFrameSize = 28;	break;
		case AudioSpeexNB5:	p->minFrameSize = 37; p->maxFrameSize = 38;	break;
		case AudioSpeex8:	p->minFrameSize = 10; p->maxFrameSize = 62;	break;
        default: 	p->minFrameSize = 10; p->maxFrameSize = 62;	break;
        }
		p->bHasPLC = 0;
		return 1;
#endif
#ifdef CONFIG_CAPI_CODEC_G722
	case  AudioG722_64:
		p->outputFreq = 16000;
		p->ms10 = 10;				
		p->minFrameSize = 8;
		p->maxFrameSize = 8;
		p->bHasPLC = 0;				
		return 1;
#if 0        
	case  AudioG722_56:
		p->outputFreq = 16000;
		p->ms10 = 10;				
		p->minFrameSize = 7;
		p->maxFrameSize = 7;
		p->bHasPLC = 0;				
		return 1;
	case  AudioG722_48:
		p->outputFreq = 16000;
		p->ms10 = 10;				
		p->minFrameSize = 6;
		p->maxFrameSize = 6;
		p->bHasPLC = 0;				
		return 1;
#endif
#endif
    default:
		return 0;
	}
}

/* Functions for creating/destroying codecs. */

struct SAudioEncoder *CodecWrapper_CreateEncoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode)
{
#ifdef _WIN32
	return CodecWrapperAlice_CreateEncoder(codec);
#else
	return CodecWrapperAR7_CreateEncoder(codec, g726_via_rfc3551, is_clearmode);
#endif
}

void CodecWrapper_DeleteEncoder(struct SAudioEncoder *pCodec)
{
#ifdef _WIN32
	CodecWrapperAlice_DeleteEncoder(pCodec);
#else
	CodecWrapperAR7_DeleteEncoder(pCodec);
#endif
}

struct SAudioDecoder *CodecWrapper_CreateDecoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode)
{
#ifdef _WIN32
	return CodecWrapperAlice_CreateDecoder(codec);
#else
	return CodecWrapperAR7_CreateDecoder(codec, g726_via_rfc3551, is_clearmode);
#endif
}

void CodecWrapper_DeleteDecoder(struct SAudioDecoder *pCodec)
{
#ifdef _WIN32
	CodecWrapperAlice_DeleteDecoder(pCodec);
#else
	CodecWrapperAR7_DeleteDecoder(pCodec);
#endif
}
