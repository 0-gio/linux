#include "stdafx.h"

#include "AudioDecoderG7231.h"
#include "cst_lbc.h"
#include "decod.h"
#include "dec_cng.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioDecoderG7231_ctor(struct SAudioDecoderG7231 * const this, enum Crate WrkRate, Flag usePf)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderG7231_dtor;
	this->dec.Decode = SAudioDecoderG7231_DecodeH323;
	SAudioCodecG7231_ctor(&this->codec, WrkRate);

	this->UsePf = usePf;
    Init_Decod(this);
    Init_Dec_Cng(this);
}

void SAudioDecoderG7231_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderG7231 * const this = (struct SAudioDecoderG7231 * const)this_;
	SAudioCodecG7231_dtor(&this->codec);
	SAudioDecoder_dtor(&this->dec);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioDecoderG7231_DecodeH323(struct SAudioDecoder * const this_,
								   const unsigned char * pData, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut)
{
	struct SAudioDecoderG7231 * const this = (struct SAudioDecoderG7231 * const)this_;
	char *pDataIn = (char*)pData;

	// For all complete frames.
	size_t maxBytesIn;
	size_t maxSamplesOut = *rSamplesOut;
	*rSamplesOut = 0;

	if(pDataIn == NULL) {
		while(*rSamplesOut + 240 <= maxSamplesOut) {
			Decod(this, pDataOut, NULL, 1);
			*rSamplesOut += 240;
			pDataOut    += 240;
		}
		return;
	}

	maxBytesIn = *rBytesIn;
	*rBytesIn = 0;

#ifdef WIN32
	assert(pDataIn!=NULL);
#endif
    while(*rBytesIn < maxBytesIn  &&
		  (*rBytesIn + SAudioCodecG7231_framesizes[*pDataIn & 0x3] <= maxBytesIn)  &&
		  (*rSamplesOut + 240 <= maxSamplesOut)) {
#ifdef WIN32
		assert(SAudioCodecG7231_framesizes[*pDataIn & 0x3] > 0);
#endif
		// Decode.
		Decod(this, pDataOut, pDataIn, 0);

		// Adjust pointers.
		*rBytesIn += SAudioCodecG7231_framesizes[*pDataIn & 0x3];
		pDataIn  += SAudioCodecG7231_framesizes[*pDataIn & 0x3];
		*rSamplesOut += 240;
		pDataOut    += 240;
	}
}
