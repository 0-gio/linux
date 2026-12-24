#include "stdafx.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioDecoderLinear.h"

/* Construction */

void SAudioDecoderLinear_ctor(struct SAudioDecoderLinear * const this)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderLinear_dtor;
	this->dec.Decode = SAudioDecoderLinear_DecodeH323;
}

void SAudioDecoderLinear_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderLinear * const this = (struct SAudioDecoderLinear * const)this_;

	SAudioDecoder_dtor(&this->dec);
}

/* Operations */

void SAudioDecoderLinear_DecodeH323(struct SAudioDecoder * const this_ __attribute__((unused)),
								    const unsigned char * pData, size_t *rBytesIn,
								    __int16 * pDataOut, size_t *rSamplesOut)
{
	//struct SAudioDecoderLinear * const this = (struct SAudioDecoderLinear * const)this_;
    if(*rBytesIn < *rSamplesOut * sizeof(*pDataOut)) {
        *rSamplesOut = *rBytesIn / sizeof(*pDataOut);
    }
    *rBytesIn = *rSamplesOut * sizeof(*pDataOut);
    memcpy(pDataOut, pData, *rBytesIn);
}

