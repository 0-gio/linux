#if !defined(AFX_AUDIOENCODERCEBIT_H_9A1CBF03_22B8_4D5B_A2FC_499C5FA67329_INCLUDED_)
#define AFX_AUDIOENCODERCEBIT_H_9A1CBF03_22B8_4D5B_A2FC_499C5FA67329_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

struct SAudioEncoderCeBIT
{
	struct SAudioEncoder enc;

#ifdef WIN32
#else
	int fd;
#endif
};

void SAudioEncoderCeBIT_ctor(struct SAudioEncoderCeBIT * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderCeBIT_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderCeBIT_EncodeFramesH323(struct SAudioEncoder * const,
									__int16 * pData, size_t nSamplesIn,
									void * pDataOut, size_t *rBytesOut);

#endif
