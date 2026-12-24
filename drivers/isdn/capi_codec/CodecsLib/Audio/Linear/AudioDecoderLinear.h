#if !defined(AFX_AUDIODECODERLINEAR_H_04E78F15_9DE7_46C0_931F_8211136AFB84_INCLUDED_)
#define AFX_AUDIODECODERLINEAR_H_04E78F15_9DE7_46C0_931F_8211136AFB84_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

struct SAudioDecoderLinear
{
	struct SAudioDecoder dec;
};

void SAudioDecoderLinear_ctor(struct SAudioDecoderLinear * const);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderLinear_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderLinear_DecodeH323(struct SAudioDecoder * const,
							   const unsigned char * pData, size_t * /*&rBytesIn*/,
							   __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif
