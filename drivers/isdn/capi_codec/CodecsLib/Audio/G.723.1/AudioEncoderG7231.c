#include "stdafx.h"

#include "AudioEncoderG7231.h"
#include "cst_lbc.h"
#include "coder.h"
#include "g7231_vad.h"
#include "cod_cng.h"
#include "exc_lbc.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioEncoderG7231_ctor(struct SAudioEncoderG7231 * const this, enum Crate WrkRate, Flag UseVx, Flag UseHp)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderG7231_dtor;
	this->enc.EncodeFrames = SAudioEncoderG7231_EncodeFramesH323;
	SAudioCodecG7231_ctor(&this->codec, WrkRate);

	this->UseVx = UseVx;
	this->UseHp = UseHp;
    Init_Coder(this);
    /* Init Comfort Noise Functions */
    if( UseVx ) {
        Init_Vad(this);
        Init_Cod_Cng(this);
    }
	if ( this->codec.WrkRate == Rate53) reset_max_time(this);
}

void SAudioEncoderG7231_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderG7231 * const this = (struct SAudioEncoderG7231 * const)this_;
	SAudioCodecG7231_dtor(&this->codec);
	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void setRate(struct SAudioEncoderG7231 * const this, enum Crate WrkRate)
{
	this->codec.WrkRate = WrkRate;
}

void SAudioEncoderG7231_EncodeFramesH323(struct SAudioEncoder * const this_,
										 __int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut)
{
	struct SAudioEncoderG7231 * const this = (struct SAudioEncoderG7231 * const)this_;
	unsigned char * pByteOut = (unsigned char*) pDataOut;

	// Input must be multiple of 30 ms frames.
#ifdef WIN32
	assert((nSamplesIn % (8000 * 30 / 1000)) == 0);
#endif

	*rBytesOut = 0;
	while(nSamplesIn>0) {
		size_t nBytes;
		if(this->codec.WrkRate == Rate53)
			reset_max_time(this);
		Coder(this, (Word16*)pData, (char*)pByteOut);
//TODO Should not generate slip frames!?
		nBytes = SAudioCodecG7231_framesizes[*pByteOut & 0x3];
		pData += 240;
		nSamplesIn -= 240;
		*rBytesOut += nBytes;
		pByteOut += nBytes;
	}
}
