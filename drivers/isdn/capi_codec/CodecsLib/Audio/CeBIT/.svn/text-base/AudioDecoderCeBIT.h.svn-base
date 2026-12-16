#if !defined(AFX_AUDIODECODERCEBIT_H_7EBD2074_A814_42AA_8A45_4B51FF30CA09_INCLUDED_)
#define AFX_AUDIODECODERCEBIT_H_7EBD2074_A814_42AA_8A45_4B51FF30CA09_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"
#include "Filter/AudioFilterDecimation.h"
#include "Filter/AudioFilterInterpolation.h"

struct SAudioDecoderCeBIT
{
	struct SAudioDecoder dec;

#ifdef WIN32
#else
	int fd;
#endif

	struct SAudioFilterDecimation filterDec;
	struct SAudioFilterInterpolation filterInt;
};

void SAudioDecoderCeBIT_ctor(struct SAudioDecoderCeBIT * const);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderCeBIT_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderCeBIT_DecodeH323(struct SAudioDecoder * const,
							  const unsigned char * pData, size_t * /*&rBytesIn*/,
							  __int16 * pDataOut, size_t * /*&rSamplesOut*/);

enum eCeBIT_Ausgabe { CeBIT_SOUNDCARD_16, CeBIT_SOUNDCARD_8, CeBIT_CAPI };
extern enum eCeBIT_Ausgabe g_CeBIT_Ausgabe;

#endif
