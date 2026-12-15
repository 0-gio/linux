#include "stdafx.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioEncoderLinear.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioEncoderLinear_ctor(struct SAudioEncoderLinear * const this)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderLinear_dtor;
	this->enc.EncodeFrames = SAudioEncoderLinear_EncodeFramesH323;
}

void SAudioEncoderLinear_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderLinear * const this = (struct SAudioEncoderLinear * const)this_;

	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioEncoderLinear_EncodeFramesH323(struct SAudioEncoder * const this_ __attribute__((unused)),
									  	  __int16 * pData, size_t nSamplesIn,
										  void * pDataOut, size_t *rBytesOut)
{
	//struct SAudioEncoderLinear * const this = (struct SAudioEncoderLinear * const)this_;
    *rBytesOut = nSamplesIn * sizeof(*pData);
    memcpy(pDataOut, pData, *rBytesOut);
}
