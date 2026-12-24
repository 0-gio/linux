#if !defined(AFX_AUDIOENCODERG711_H_6BA54E15_B500_11D2_A588_008029129F61_INCLUDED_)
#define AFX_AUDIOENCODERG711_H_6BA54E15_B500_11D2_A588_008029129F61_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

enum SAudioEncoderG711_eLaw { SAudioEncoderG711_ALaw, SAudioEncoderG711_yLaw, SAudioEncoderG711_ISDN };

struct SAudioEncoderG711
{
	struct SAudioEncoder enc;

	/* Coding scheme. */
	enum SAudioEncoderG711_eLaw m_law;

	/* Current encoder function. */
	unsigned char (*m_PCMgen)(__int16 iVal);
};

void SAudioEncoderG711_ctor(struct SAudioEncoderG711 * const, enum SAudioEncoderG711_eLaw law);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG711_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderG711_EncodeFramesH323(struct SAudioEncoder * const,
								   __int16 * pData, size_t nSamplesIn,
								   void * pDataOut, size_t *rBytesOut);
#ifdef __cplusplus
extern "C"
#endif
unsigned char SAudioEncoderG711_PCMgenA(__int16 iVal);

#endif
