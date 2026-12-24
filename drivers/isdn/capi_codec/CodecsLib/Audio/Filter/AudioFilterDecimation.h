#if !defined(AFX_AUDIOFILTERDECIMATION_H_1551F4B4_B2CA_11D3_9960_0050043D6463_INCLUDED_)
#define AFX_AUDIOFILTERDECIMATION_H_1551F4B4_B2CA_11D3_9960_0050043D6463_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "typedef.h"
#include "AudioFilter.h"

struct SAudioFilterDecimation
{
	short m_buf[2 * DEZIMATION_FILTER_LEN];
	unsigned m_count;
};

/* Setzt den Filter zurück. */
void SHLIB_LOCAL_SYMBOL
	 SAudioFilterDecimation_Init(struct SAudioFilterDecimation *pThis);

/* Konvertiert nSamples Samples im Format 16kHz-Mono-WAV aus *pData nach 8kHz-Mono-WAV und
   legt diese in *pData ab. Es wird die Anzahl der abgelegten Samples zurückgegeben.
   PRE: nSamples % 2 == 0 */
size_t SHLIB_LOCAL_SYMBOL
	   SAudioFilterDecimation_Convert(struct SAudioFilterDecimation *pThis,
									  __int16 * pData, size_t nSamples);

#endif
