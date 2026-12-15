#include "stdafx.h"
#include "basop.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioEncoderG711.h"
#define EXPORT_MODULE
#include "RevByte.h"

#include "AudioDecoderG711.h"

static unsigned char SAudioEncoderG711_PCMgeny(__int16 iVal);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioEncoderG711_ctor(struct SAudioEncoderG711 * const this, enum SAudioEncoderG711_eLaw law)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderG711_dtor;
	this->enc.EncodeFrames = SAudioEncoderG711_EncodeFramesH323;

	this->m_law = law;

	switch(this->m_law) {
	case SAudioEncoderG711_ALaw:
    case SAudioEncoderG711_ISDN:
		this->m_PCMgen = SAudioEncoderG711_PCMgenA;
		break;
	case SAudioEncoderG711_yLaw:
		this->m_PCMgen = SAudioEncoderG711_PCMgeny;
		break;
	default:
		NODEFAULT;
		break;
	}
}

void SAudioEncoderG711_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderG711 * const this = (struct SAudioEncoderG711 * const)this_;
	this->m_PCMgen = NULL;

	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioEncoderG711_EncodeFramesH323(struct SAudioEncoder * const this_,
										__int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut)
{
	struct SAudioEncoderG711 * const this = (struct SAudioEncoderG711 * const)this_;
	unsigned char * pOut = (unsigned char*)pDataOut;
	size_t i;
    if (this->m_law == SAudioEncoderG711_ISDN) {
      	for(i = 0; i < nSamplesIn; ++i, ++pOut)
      		*pOut = gc_revbyte[this->m_PCMgen(pData[i])];
    } else {
      	for(i = 0; i < nSamplesIn; ++i, ++pOut)
      		*pOut = this->m_PCMgen(pData[i]);
    }
	*rBytesOut = nSamplesIn;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Implementation

unsigned char SAudioEncoderG711_PCMgenA(__int16 iVal)
{
#ifndef BASOP_MIPS_OPTIMIZE
    unsigned char sign, seg, off;

	iVal >>= 3;

	if(iVal < 0)
	{
		sign = 0;
		iVal = (__int16)~iVal;
	}
	else {
		sign = 0x80;
	}

		   if(iVal >= 2048)
	{ seg = 7; off = (unsigned char)((iVal >> 7) & 0x0f);
	} else if(iVal >= 1024)
	{ seg = 6; off = (unsigned char)((iVal >> 6) & 0x0f);
	} else if(iVal >=  512)
	{ seg = 5; off = (unsigned char)((iVal >> 5) & 0x0f);
	} else if(iVal >=  256)
	{ seg = 4; off = (unsigned char)((iVal >> 4) & 0x0f);
	} else if(iVal >=  128)
	{ seg = 3; off = (unsigned char)((iVal >> 3) & 0x0f);
	} else if(iVal >=   64)
	{ seg = 2; off = (unsigned char)((iVal >> 2) & 0x0f);
	} else if(iVal >=   32)
	{ seg = 1; off = (unsigned char)((iVal >> 1) & 0x0f);
	} else
	{ seg = 0; off = (unsigned char)((iVal >> 1) & 0x0f);
	}
	return (unsigned char)((sign | (seg << 4) | off) ^ 0x55);
#else
    unsigned char sign, seg, off;
    int lval, nlz;

    if(iVal < 0) {
        sign = 0;
        iVal = (__int16)~iVal;
    }
    else
        sign = 0x80;

    lval = iVal;
    asm("CLZ %0, %1" : "=r" (nlz) : "r" (lval));
    if(nlz < 24) {
        seg = 24 - nlz;
        iVal >>= seg + 3;
        seg <<= 4;
    }
    else {
        seg = 0;
        iVal >>= 4;
    }
    off = iVal & 0xf;

	return (unsigned char)((sign | seg | off) ^ 0x55);
#endif
}

static unsigned char SAudioEncoderG711_PCMgeny(__int16 iVal)
{
	unsigned char sign, seg, off;
#ifdef BASOP_MIPS_OPTIMIZE
    int lval, nlz;
#endif

	iVal >>= 2;

	if(iVal < 0)
	{
		sign = 0x80;
		iVal = (__int16)~iVal;
	}
	else
		sign = 0;

	iVal += 33;
	if(iVal > 8192 - 1)
		iVal = 8192 - 1;

#ifdef BASOP_MIPS_OPTIMIZE
    lval = iVal;
    asm("CLZ %0, %1" : "=r" (nlz) : "r" (lval));
    if(nlz > 26)
        nlz = 26;
    seg = 26 - nlz;
    off = (iVal - (32 << seg)) >> (seg + 1);
#else
		   if(iVal >= 4096)
	{ seg = 7; off = (unsigned char)((iVal - 4096) >> 8);
	} else if(iVal >= 2048)
	{ seg = 6; off = (unsigned char)((iVal - 2048) >> 7);
	} else if(iVal >= 1024)
	{ seg = 5; off = (unsigned char)((iVal - 1024) >> 6);
	} else if(iVal >=  512)
	{ seg = 4; off = (unsigned char)((iVal -  512) >> 5);
	} else if(iVal >=  256)
	{ seg = 3; off = (unsigned char)((iVal -  256) >> 4);
	} else if(iVal >=  128)
	{ seg = 2; off = (unsigned char)((iVal -  128) >> 3);
	} else if(iVal >=   64)
	{ seg = 1; off = (unsigned char)((iVal -   64) >> 2);
	} else
	{ seg = 0; off = (unsigned char)((iVal -   32) >> 1);
	}
#endif

    return (unsigned char)((sign | (seg << 4) | off) ^ 0xff);
}
