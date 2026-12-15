#if !defined(AFX_AUDIOENCODERLINEAR_H_8FB8FC75_D891_488C_B86B_62621B02C2FF_INCLUDED_)
#define AFX_AUDIOENCODERLINEAR_H_8FB8FC75_D891_488C_B86B_62621B02C2FF_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

struct SAudioEncoderLinear
{
	struct SAudioEncoder enc;
};

void SAudioEncoderLinear_ctor(struct SAudioEncoderLinear * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderLinear_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderLinear_EncodeFramesH323(struct SAudioEncoder * const,
									 __int16 * pData, size_t nSamplesIn,
									 void * pDataOut, size_t *rBytesOut);

#endif
