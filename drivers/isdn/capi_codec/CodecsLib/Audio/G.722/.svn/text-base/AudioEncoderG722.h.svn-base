#if !defined(AFX_AUDIOENCODERG722_H_FC3B1A38_2208_4810_8330_2985A006B9EE_INCLUDED_)
#define AFX_AUDIOENCODERG722_H_FC3B1A38_2208_4810_8330_2985A006B9EE_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"
#include "AudioCodecG722.h"
#include "g722.h"

struct SAudioEncoderG722
{
	struct SAudioEncoder enc;
	g722_state encoder;
	int mode;
};

void SHLIB_LOCAL_SYMBOL
SAudioEncoderG722_ctor(struct SAudioEncoderG722 * const, enum G722Mode mode);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG722_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG722_EncodeFramesH323(struct SAudioEncoder * const,
								   __int16 * pData, size_t nSamplesIn,
								   void * pDataOut, size_t *rBytesOut);


void SAudioEncoderG722_EncodeG722_Transp(struct SAudioEncoder * const this_,
										 __int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut_, size_t *rBytesOut);
#endif
