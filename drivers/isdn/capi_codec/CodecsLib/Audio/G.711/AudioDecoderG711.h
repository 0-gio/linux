#if !defined(AFX_AUDIODECODERG711_H_6BA54E17_B500_11D2_A588_008029129F61_INCLUDED_)
#define AFX_AUDIODECODERG711_H_6BA54E17_B500_11D2_A588_008029129F61_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "CodecWrapper.h"

enum SAudioDecoderG711_eLaw { SAudioDecoderG711_ALaw, SAudioDecoderG711_yLaw, SAudioDecoderG711_ISDN };

struct SAudioDecoderG711
{
	struct SAudioDecoder dec;
	/* Die aktuell gültige Tabelle. */
	const __int16 *m_act2pcm;

	/* Kodierungsschema. */
	enum SAudioDecoderG711_eLaw m_law;
};

void SAudioDecoderG711_ctor(struct SAudioDecoderG711 * const, enum SAudioDecoderG711_eLaw law);
void SHLIB_LOCAL_SYMBOL
SAudioDecoderG711_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderG711_DecodeH323(struct SAudioDecoder * const,
							 const unsigned char * pData, size_t * /*&rBytesIn*/,
							 __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#ifdef WIN32
#include "import.h"
IMPORTVAR extern const __int16 SAudioDecoderG711_c_alaw2pcm[256];
#else
extern const __int16 SAudioDecoderG711_c_alaw2pcm[256];
#endif

#endif
