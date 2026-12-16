#if !defined(AFX_AUDIOFILTERINTERPOLATION_H_1551F4B3_B2CA_11D3_9960_0050043D6463_INCLUDED_)
#define AFX_AUDIOFILTERINTERPOLATION_H_1551F4B3_B2CA_11D3_9960_0050043D6463_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "typedef.h"
#include "AudioFilter.h"

struct SAudioFilterInterpolation
{
	__int16 m_samples[(DEZIMATION_FILTER_LEN / 2) + 1];
};

/* Setzt den Filter zurück. */
void SHLIB_LOCAL_SYMBOL
	 SAudioFilterInterpolation_Init(struct SAudioFilterInterpolation *pThis);

/* Konvertiert nSamples Samples im Format 8kHz-Mono-WAV aus *pData nach 16kHz-Mono-WAV und
   legt diese in *pOut ab. */
void SHLIB_LOCAL_SYMBOL
	 SAudioFilterInterpolation_Convert(struct SAudioFilterInterpolation *pThis,
									   __int16 * pData, size_t nSamples, __int16 * pOut);

#endif
