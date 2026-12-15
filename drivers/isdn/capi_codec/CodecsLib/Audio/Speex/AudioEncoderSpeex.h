#if !defined(AFX_AUDIOENCODERSPEEX_H_70752EA0_6C37_4072_AE17_382A87C85896_INCLUDED_)
#define AFX_AUDIOENCODERSPEEX_H_70752EA0_6C37_4072_AE17_382A87C85896_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif
#include "CodecWrapper.h"

#include "config.h"
#include "speex.h"

struct SAudioEncoderSpeexConfig
{
	int modeID;
	int complexity;
	int rate;
	int channels;
	int quality;
	float vbr_quality;
	int vbr_enabled;
	int abr_enabled;
	int vad_enabled;
	int dtx_enabled;
	int bitrate;
#if	ACTIVATE_PREPROCESSOR
	int denoise_enabled;
	int agc_enabled;
#endif
};

struct SAudioEncoderSpeex
{
	struct SAudioEncoder enc;

	const SpeexMode *mode;
	void *st;
#if	ACTIVATE_PREPROCESSOR
	struct SpeexPreprocessState *preprocess;
#endif
	SpeexBits bits;
	int channels;
};

void SAudioEncoderSpeex_ctor(struct SAudioEncoderSpeex * const,
							 struct SAudioEncoderSpeexConfig *cfg);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderSpeex_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderSpeex_EncodeFramesH323(struct SAudioEncoder * const,
									__int16 * pData, size_t nSamplesIn,
									void * pDataOut, size_t *rBytesOut);

#endif
