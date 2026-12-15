#if !defined(AFX_AUDIODECODERSPEEX_H_1C689984_2779_48ed_8A35_16A89D7C9CE5_INCLUDED_)
#define AFX_AUDIODECODERSPEEX_H_1C689984_2779_48ed_8A35_16A89D7C9CE5_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

#include "speex.h"
#include "config.h"
#if SPEEX_ENABLE_STEREO
#include "speex_stereo.h"
#endif

struct SAudioDecoderSpeexConfig
{
	int modeID;
	int rate;
	int channels;
	int enh_enabled;
	float loss_percent;
};

struct SAudioDecoderSpeex
{
	struct SAudioDecoder dec;

	const SpeexMode *mode;
	void *st;
#if SPEEX_ENABLE_STEREO
	SpeexStereoState stereo;
#endif
	int channels;
	float loss_percent;
};

void SAudioDecoderSpeex_ctor(struct SAudioDecoderSpeex * const,
							 struct SAudioDecoderSpeexConfig *cfg);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderSpeex_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderSpeex_DecodeH323(struct SAudioDecoder * const,
							  const unsigned char * pDataIn, size_t * /*&rBytesIn*/,
							  __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif
