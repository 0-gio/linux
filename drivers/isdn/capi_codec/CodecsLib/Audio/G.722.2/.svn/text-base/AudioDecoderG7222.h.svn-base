#if !defined(AFX_AUDIODECODERG7222_H_691E2FC2_928A_440C_B4D3_BC256019CB58_INCLUDED_)
#define AFX_AUDIODECODERG7222_H_691E2FC2_928A_440C_B4D3_BC256019CB58_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "basop.h"
#include "CodecWrapper.h"
#include "AudioCodecG7222.h"
#include "g722_2_bits.h"
#include "Filter/AudioFilterDecimation.h"

struct SAudioDecoderG7222
{
	struct SAudioDecoder dec;

    void *st;
	RX_State *rx_state;

	struct SAudioFilterDecimation filter;

#ifdef BASOP_MIPS_OPTIMIZE
	int fd_usb_audio;
#endif
};

void SAudioDecoderG7222_ctor(struct SAudioDecoderG7222 * const);
void SAudioDecoderG7222_dtor(struct SAudioDecoder * const);

void SAudioDecoderG7222_DecodeH323(struct SAudioDecoder * const,
								   const unsigned char * pData, size_t * /*&rBytesIn*/,
								   __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif
