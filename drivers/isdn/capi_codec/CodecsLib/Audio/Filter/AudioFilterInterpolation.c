#include <memory.h>
#include <limits.h>

#include "AudioFilterInterpolation.h"

/* Konstruktion/Destruktion */

void SAudioFilterInterpolation_Init(struct SAudioFilterInterpolation *pThis)
{
	memset(pThis, 0, sizeof *pThis);
}


/*---------------------------------------------------------------------------*\
	func:	filtert Daten von fs:fg 2:1  ==> 8 kHz --->  16 kHz
			Filter: FIR, 64 float-Koeffizienten
	note:	gefilterte Daten werden den OutputBuffer geschrieben
\*---------------------------------------------------------------------------*/
void SAudioFilterInterpolation_Convert(struct SAudioFilterInterpolation *pThis,
									   __int16 * pData, size_t nSamples, __int16 * pOut)
{
	while(nSamples-- > 0)
	{
		int i;
		__int64 sam1=0, sam2=0;
		__int16 x8k;
		for(i = 0; i < (sizeof pThis->m_samples / sizeof pThis->m_samples[0] - 1); ++i)
		{
			const __int16 x8k = pThis->m_samples[i] = pThis->m_samples[i + 1];
			sam1 += x8k * c_AudioFilter_koeffizienten[DEZIMATION_FILTER_LEN - 2*i -2 ];
			sam2 += x8k * c_AudioFilter_koeffizienten[DEZIMATION_FILTER_LEN - 2*i -1 ];
		}
		x8k = pThis->m_samples[sizeof pThis->m_samples / sizeof pThis->m_samples[0] - 1] = *pData++;
		sam1 += x8k * c_AudioFilter_koeffizienten[0];
		sam2 += x8k * c_AudioFilter_koeffizienten[1];

		sam1 >>= 44;
		if(sam1 < SHRT_MIN)
			*pOut++ = SHRT_MIN;
		else if(sam1 > SHRT_MAX)
			*pOut++ = SHRT_MAX;
		else
			*pOut++ = sam1;
		sam2 >>= 44;
		if(sam2 < SHRT_MIN)
			*pOut++ = SHRT_MIN;
		else if(sam2 > SHRT_MAX)
			*pOut++ = SHRT_MAX;
		else
			*pOut++ = sam2;
	}
}
