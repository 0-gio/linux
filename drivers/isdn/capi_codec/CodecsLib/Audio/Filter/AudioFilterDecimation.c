#include <memory.h>
#include <limits.h>

#ifdef WIN32
#include <assert.h>
#endif

#include "AudioFilterDecimation.h"

void SAudioFilterDecimation_Init(struct SAudioFilterDecimation *pThis)
{
	memset(pThis, 0, sizeof *pThis);
}

/*---------------------------------------------------------------------------*\
	FIR-Filter mit 64 float-Koeffizienten
	input:	inputlen	Audiosamples			(16 kHz)
	output:	inputlen/2	gefilterte Audiosamples	( 8 kHz)
\*---------------------------------------------------------------------------*/
size_t SAudioFilterDecimation_Convert(struct SAudioFilterDecimation *pThis,
									  __int16 * pData, size_t nSamples)
{
	size_t nOut, i;

#ifdef WIN32
	assert(nSamples % 2 == 0);
#endif

	nOut = 0;
	for(i = 0; i < nSamples; i += 2) {
		__int64 res;
		const short * pBuf;
		size_t k;

		/*-------------------- 2 Samples rein ----*/
		pThis->m_buf[pThis->m_count] = pThis->m_buf[pThis->m_count + DEZIMATION_FILTER_LEN] = pData[i];
		if(++(pThis->m_count) >= DEZIMATION_FILTER_LEN)
			pThis->m_count = 0;
		pThis->m_buf[pThis->m_count] = pThis->m_buf[pThis->m_count + DEZIMATION_FILTER_LEN] = pData[i + 1];
		if(++(pThis->m_count) >= DEZIMATION_FILTER_LEN)
			pThis->m_count = 0;

		/*-------------------- FIR-Filter --------*/
		res = 0;
		pBuf = &pThis->m_buf[pThis->m_count];
		for(k = 0; k < DEZIMATION_FILTER_LEN; ++k, ++pBuf)
			res += c_AudioFilter_koeffizienten[k] * *pBuf;
		res /= 2;

		res >>= 44;
		if(res < SHRT_MIN)
			pData[i>>1] = SHRT_MIN;
		else if(res > SHRT_MAX)
			pData[i>>1] = SHRT_MAX;
		else
			pData[i>>1] = res;
		++nOut;
	}

	return nOut;
}
