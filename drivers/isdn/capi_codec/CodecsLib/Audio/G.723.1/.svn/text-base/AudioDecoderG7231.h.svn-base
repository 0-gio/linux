#if !defined(AFX_AUDIODECODERG7231_H_6BA54E17_B500_11D2_A588_008029129F61_INCLUDED_)
#define AFX_AUDIODECODERG7231_H_6BA54E17_B500_11D2_A588_008029129F61_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#endif

#include "CodecWrapper.h"
#include "AudioCodecG7231.h"
#include "../typedef.h"

struct SAudioDecoderG7231
{
	struct SAudioDecoder dec;
	struct SAudioCodecG7231 codec;

	/*
	The following structure contains all the static decoder
		variables.
	*/
	DECSTATDEF  DecStat;

	/* Global Variable */
	DECCNGDEF DecCng;

	Flag UsePf;
};

void SAudioDecoderG7231_ctor(struct SAudioDecoderG7231 * const, enum Crate WrkRate, Flag usePf);
void SAudioDecoderG7231_dtor(struct SAudioDecoder * const);

void SAudioDecoderG7231_DecodeH323(struct SAudioDecoder * const,
								   const unsigned char * pData, size_t * /*&rBytesIn*/,
								   __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif // AFX_AUDIODECODERG7231_H_6BA54E17_B500_11D2_A588_008029129F61_INCLUDED_
