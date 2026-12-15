#if !defined(AUDIO_ENCODER_G726)
#define AUDIO_ENCODER_G726

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"
#include "g726.h"
#include "AudioCodecG726.h"
#include "../G.711/AudioEncoderG711.h"

struct SAudioEncoderG726
{
	struct SAudioEncoder enc;
	G726_state state;
	short bReset;
	short bitsPerSample;
	struct SAudioEncoderG711 g711;
	enum G726BitOrder bitorder;
};

void SAudioEncoderG726_ctor(struct SAudioEncoderG726 * const, unsigned rateKbps, enum G726BitOrder bitorder);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG726_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG726_EncodeFramesH323(struct SAudioEncoder * const,
								   __int16 * pData, size_t nSamplesIn,
								   void * pDataOut, size_t *rBytesOut);

#endif
