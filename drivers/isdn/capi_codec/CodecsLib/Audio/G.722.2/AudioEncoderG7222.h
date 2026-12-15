#if !defined(AFX_AUDIOENCODERG7222_H_FC3B1A38_2208_4810_8330_2985A006B9EE_INCLUDED_)
#define AFX_AUDIOENCODERG7222_H_FC3B1A38_2208_4810_8330_2985A006B9EE_INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "CodecWrapper.h"
#include "AudioCodecG7222.h"
#include "g722_2_bits.h"
#include "Filter/AudioFilterInterpolation.h"

struct SAudioEncoderG7222
{
	struct SAudioEncoder enc;

    Word16 bAllowDtx;
    enum G7222Mode mode;
    void *st;
    TX_State *tx_state;

	struct SAudioFilterInterpolation filter;

#ifndef __KERNEL__
	FILE *f;
#endif
};

void SAudioEncoderG7222_ctor(struct SAudioEncoderG7222 * const, enum G7222Mode mode);
void SAudioEncoderG7222_dtor(struct SAudioEncoder * const);
void SAudioEncoderG7222_EncodeFramesH323(struct SAudioEncoder * const,
										 __int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut);

#endif
