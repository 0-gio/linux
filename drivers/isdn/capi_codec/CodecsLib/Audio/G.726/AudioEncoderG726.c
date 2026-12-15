#include "stdafx.h"
#ifdef WIN32
#include <assert.h>
#endif

#include "AudioEncoderG726.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioEncoderG726_ctor(struct SAudioEncoderG726 * const this, unsigned rateKbps, enum G726BitOrder bitorder)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderG726_dtor;
	this->enc.EncodeFrames = SAudioEncoderG726_EncodeFramesH323;
	this->bReset = 1;
#ifdef WIN32
	assert(rateKbps == 16 ||  rateKbps == 24  ||  rateKbps == 32  ||
		   rateKbps == 40);
#endif
    this->bitsPerSample = (short)(rateKbps / 8);
    this->state.tab_reconst = G726_tab_reconst[rateKbps / 8 - 2];
    this->state.tab_functw = G726_tab_functw[rateKbps / 8 - 2];
    this->state.tab_functf = G726_tab_functf[rateKbps / 8 - 2];
	SAudioEncoderG711_ctor(&this->g711, SAudioEncoderG711_ALaw);
	this->bitorder = bitorder;
}

void SAudioEncoderG726_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderG726 * const this = (struct SAudioEncoderG726 * const)this_;
	this->g711.enc.dtor(&this->g711.enc);
	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

static void SAudioEncoderG726_Encoder(struct SAudioEncoderG726 * const this,
									  __int16 * pDataIn, unsigned char *pDataOut)
{
	short buf[8];
	unsigned char bufG711[8];
	size_t nSamples = arraysize_(bufG711);
	this->g711.enc.EncodeFrames(&this->g711.enc, pDataIn, 8, bufG711, &nSamples);
#ifdef WIN32
	assert(nSamples == arraysize_(bufG711));
#endif
	G726_encode(bufG711, buf, 8, this->bitsPerSample, this->bReset, &this->state);
	this->bReset = 0;
	if(this->bitorder == G726BitOrderRFC3551) {
		switch(this->bitsPerSample) {
		case 2:
			*pDataOut++ = (unsigned char)(buf[3] << 6 | buf[2] << 4 | buf[1] << 2 | buf[0]);
			*pDataOut   = (unsigned char)(buf[7] << 6 | buf[6] << 4 | buf[5] << 2 | buf[4]);
			break;
		case 3:
			*pDataOut++ = (unsigned char)(buf[2] << 6 | buf[2] << 3 | buf[0]);
			*pDataOut++ = (unsigned char)(buf[5] << 7 | buf[4] << 4 | buf[3] << 1 | buf[2] >> 2);
			*pDataOut   = (unsigned char)(buf[7] << 5 | buf[6] << 2 | buf[5] >> 1);
			break;
		case 4:
			*pDataOut++ = (unsigned char)(buf[1] << 4 | buf[0]);
			*pDataOut++ = (unsigned char)(buf[3] << 4 | buf[2]);
			*pDataOut++ = (unsigned char)(buf[5] << 4 | buf[4]);
			*pDataOut   = (unsigned char)(buf[7] << 4 | buf[6]);
			break;
		case 5:
			*pDataOut++ = (unsigned char)(buf[1] << 5 | buf[0]);
			*pDataOut++ = (unsigned char)(buf[3] << 7 | buf[2] << 2 | buf[1] >> 3);
			*pDataOut++ = (unsigned char)(buf[4] << 4 | buf[3] >> 4);
			*pDataOut++ = (unsigned char)(buf[6] << 6 | buf[5] << 1 | buf[4] >> 4);
			*pDataOut   = (unsigned char)(buf[7] << 3 | buf[6] >> 2);
			break;
		default:
			NODEFAULT;
			break;
		}
	}
	else {
		switch(this->bitsPerSample) {
		case 2:
			*pDataOut++ = (unsigned char)(buf[0] << 6 | buf[1] << 4 | buf[2] << 2 | buf[3]);
			*pDataOut   = (unsigned char)(buf[4] << 6 | buf[5] << 4 | buf[6] << 2 | buf[7]);
			break;
		case 3:
			*pDataOut++ = (unsigned char)(buf[0] << 5 | buf[1] << 2 | buf[2] >> 1);
			*pDataOut++ = (unsigned char)(buf[2] << 7 | buf[3] << 4 | buf[4] << 1 | buf[5] >> 2);
			*pDataOut   = (unsigned char)(buf[5] << 6 | buf[6] << 3 | buf[7]);
			break;
		case 4:
			*pDataOut++ = (unsigned char)(buf[0] << 4 | buf[1]);
			*pDataOut++ = (unsigned char)(buf[2] << 4 | buf[3]);
			*pDataOut++ = (unsigned char)(buf[4] << 4 | buf[5]);
			*pDataOut   = (unsigned char)(buf[6] << 4 | buf[7]);
			break;
		case 5:
			*pDataOut++ = (unsigned char)(buf[0] << 3 | buf[1] >> 2);
			*pDataOut++ = (unsigned char)(buf[1] << 6 | buf[2] << 1 | buf[3] >> 4);
			*pDataOut++ = (unsigned char)(buf[3] << 4 | buf[4] >> 1);
			*pDataOut++ = (unsigned char)(buf[4] << 7 | buf[5] << 2 | buf[6] >> 3);
			*pDataOut   = (unsigned char)(buf[6] << 5 | buf[7]);
			break;
		default:
			NODEFAULT;
			break;
		}
	}
}

void SAudioEncoderG726_EncodeFramesH323(struct SAudioEncoder * const this_,
										__int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut_, size_t *rBytesOut)
{
	struct SAudioEncoderG726 * const this = (struct SAudioEncoderG726 * const)this_;
	unsigned char * pDataOut = (unsigned char*)pDataOut_;

#ifdef WIN32
	assert((nSamplesIn % (8000 * 1 / 1000)) == 0);
#endif
	*rBytesOut = 0;
	while(nSamplesIn>0) {
		SAudioEncoderG726_Encoder(this, pDataIn, pDataOut);
		pDataIn += 8;
		nSamplesIn -= 8;
		*rBytesOut += this->bitsPerSample;
		pDataOut += this->bitsPerSample;
	}
}
