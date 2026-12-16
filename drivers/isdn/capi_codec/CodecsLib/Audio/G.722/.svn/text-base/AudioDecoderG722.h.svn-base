#if !defined(AFX_AUDIODECODERG722_H_691E2FC2_928A_440C_B4D3_BC256019CB58_INCLUDED_)
#define AFX_AUDIODECODERG722_H_691E2FC2_928A_440C_B4D3_BC256019CB58_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"
#include "AudioCodecG722.h"
#include "g722.h"

struct SAudioDecoderG722
{
	struct SAudioDecoder dec;
	g722_state decoder;
	Word16 mode;
};

void SHLIB_LOCAL_SYMBOL
SAudioDecoderG722_ctor(struct SAudioDecoderG722 * const, enum G722Mode mode);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderG722_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderG722_DecodeH323(struct SAudioDecoder * const,
						     const unsigned char * pData, size_t * /*&rBytesIn*/,
						     __int16 * pDataOut, size_t * /*&rSamplesOut*/);

void SAudioDecoderG722_Transp(struct SAudioDecoder * const this_,
								   const unsigned char * pDataIn, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut);
#endif
