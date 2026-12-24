#if !defined(AUDIO_DECODER_G726)
#define AUDIO_DECODER_G726

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"
#include "g726.h"
#include "AudioCodecG726.h"
#include "../G.711/AudioDecoderG711.h"

struct SAudioDecoderG726
{
	struct SAudioDecoder dec;
	G726_state state;
	short bReset;
	short bitsPerSample;
	struct SAudioDecoderG711 g711;
	enum G726BitOrder bitorder;
};

void SAudioDecoderG726_ctor(struct SAudioDecoderG726 * const, unsigned rateKbps, enum G726BitOrder bitorder);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderG726_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderG726_DecodeH323(struct SAudioDecoder * const,
							 const unsigned char * pData, size_t * /*&rBytesIn*/,
							 __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif
