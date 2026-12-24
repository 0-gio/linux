#include "stdafx.h"

#include "AudioDecoderG726.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioDecoderG726_ctor(struct SAudioDecoderG726 * const this, unsigned rateKbps, enum G726BitOrder bitorder)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderG726_dtor;
	this->dec.Decode = SAudioDecoderG726_DecodeH323;
	this->bReset = 1;
#ifdef WIN32
	assert(rateKbps == 16 ||  rateKbps == 24  ||  rateKbps == 32  ||
		   rateKbps == 40);
#endif
    this->bitsPerSample = (short)(rateKbps / 8);
    this->state.tab_reconst = G726_tab_reconst[rateKbps / 8 - 2];
    this->state.tab_functw = G726_tab_functw[rateKbps / 8 - 2];
    this->state.tab_functf = G726_tab_functf[rateKbps / 8 - 2];
	SAudioDecoderG711_ctor(&this->g711, SAudioDecoderG711_ALaw);
	this->bitorder = bitorder;
}

void SAudioDecoderG726_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderG726 * const this = (struct SAudioDecoderG726 * const)this_;
	this->g711.dec.dtor(&this->g711.dec);
	SAudioDecoder_dtor(&this->dec);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

static void SAudioDecoderG726_Decoder(struct SAudioDecoderG726 * const this,
									  const unsigned char * pDataIn,
									  __int16 * pDataOut)
{
	short buf[8];
	unsigned char bufG711[8];
	size_t nBytesIn = sizeof bufG711;
	size_t nSamplesOut = sizeof bufG711;

	if(this->bitorder == G726BitOrderRFC3551) {
		switch(this->bitsPerSample) {
		case 2:
			buf[0] = *pDataIn        & 3;
			buf[1] = *pDataIn   >> 2 & 3;
			buf[2] = *pDataIn   >> 4 & 3;
			buf[3] = *pDataIn++ >> 6 & 3;
			buf[4] = *pDataIn        & 3;
			buf[5] = *pDataIn   >> 2 & 3;
			buf[6] = *pDataIn   >> 4 & 3;
			buf[7] = *pDataIn   >> 6 & 3;
			break;
		case 3:
			buf[0] = *pDataIn & 7;
			buf[1] = *pDataIn >> 3 & 7;
			buf[2] = (*pDataIn >> 6 | *(pDataIn + 1) << 2) & 7;
			++pDataIn;
			buf[3] = *pDataIn >> 1 & 7;
			buf[4] = *pDataIn >> 4 & 7;
			buf[5] = (*pDataIn >> 7 | *(pDataIn + 1) << 1) & 7;
			++pDataIn;
			buf[6] = *pDataIn >> 2 & 7;
			buf[7] = *pDataIn >> 5 & 7;
			break;
		case 4:
			buf[0] = *pDataIn & 0x0f;
			buf[1] = *pDataIn++ >> 4;
			buf[2] = *pDataIn & 0x0f;
			buf[3] = *pDataIn++ >> 4;
			buf[4] = *pDataIn & 0x0f;
			buf[5] = *pDataIn++ >> 4;
			buf[6] = *pDataIn & 0x0f;
			buf[7] = *pDataIn   >> 4;
			break;
		case 5:
			buf[0] = *pDataIn & 0x1f;
			buf[1] = (*pDataIn >> 5 | *(pDataIn + 1) << 3) & 0x1f;
			++pDataIn;
			buf[2] = *pDataIn >> 2 & 0x1f;
			buf[3] = (*pDataIn >> 7 | *(pDataIn + 1) << 4) & 0x1f;
			++pDataIn;
			buf[4] = (*pDataIn >> 4 | *(pDataIn + 1) << 4) & 0x1f;
			++pDataIn;
			buf[5] = *pDataIn >> 1 & 0x1f;
			buf[6] = (*pDataIn >> 6 | *(pDataIn + 1) << 2) & 0x1f;
			++pDataIn;
			buf[7] = *pDataIn >> 3 & 0x1f;
			break;
		default:
			NODEFAULT;
			break;
		}
	}
	else {
		switch(this->bitsPerSample) {
		case 2:
			buf[0] = *pDataIn >> 6;
			buf[1] = *pDataIn >> 4 & 3;
			buf[2] = *pDataIn >> 2 & 3;
			buf[3] = *pDataIn++ & 3;
			buf[4] = *pDataIn >> 6;
			buf[5] = *pDataIn >> 4 & 3;
			buf[6] = *pDataIn >> 2 & 3;
			buf[7] = *pDataIn & 3;
			break;
		case 3:
			buf[0] = *pDataIn >> 5;
			buf[1] = *pDataIn >> 2 & 7;
			buf[2] = (*pDataIn << 1 | *(pDataIn + 1) >> 7) & 7;
			++pDataIn;
			buf[3] = *pDataIn >> 4 & 7;
			buf[4] = *pDataIn >> 1 & 7;
			buf[5] = (*pDataIn << 2 | *(pDataIn + 1) >> 6) & 7;
			++pDataIn;
			buf[6] = *pDataIn >> 3 & 7;
			buf[7] = *pDataIn & 7;
			break;
		case 4:
			buf[0] = *pDataIn >> 4;
			buf[1] = *pDataIn++ & 0x0f;
			buf[2] = *pDataIn >> 4;
			buf[3] = *pDataIn++ & 0x0f;
			buf[4] = *pDataIn >> 4;
			buf[5] = *pDataIn++ & 0x0f;
			buf[6] = *pDataIn >> 4;
			buf[7] = *pDataIn   & 0x0f;
			break;
		case 5:
			buf[0] = *pDataIn >> 3 & 0x1f;
			buf[1] = (*pDataIn << 2 | *(pDataIn + 1) >> 6) & 0x1f;
			++pDataIn;
			buf[2] = *pDataIn >> 1 & 0x1f;
			buf[3] = (*pDataIn << 4 | *(pDataIn + 1) >> 4) & 0x1f;
			++pDataIn;
			buf[4] = (*pDataIn << 1 | *(pDataIn + 1) >> 7) & 0x1f;
			++pDataIn;
			buf[5] = *pDataIn >> 2 & 0x1f;
			buf[6] = (*pDataIn << 3 | *(pDataIn + 1) >> 5) & 0x1f;
			++pDataIn;
			buf[7] = *pDataIn & 0x1f;
			break;
		default:
			NODEFAULT;
			break;
		}
	}
	G726_decode(buf, bufG711, 8, this->bitsPerSample, this->bReset, &this->state);
	this->g711.dec.Decode(&this->g711.dec, bufG711, &nBytesIn, pDataOut, &nSamplesOut);
#ifdef WIN32
	assert(nBytesIn == sizeof bufG711);
	assert(nSamplesOut == sizeof bufG711);
#endif
	this->bReset = 0;
}

void SAudioDecoderG726_DecodeH323(struct SAudioDecoder * const this_,
								  const unsigned char * pDataIn, size_t *rBytesIn,
								  __int16 * pDataOut, size_t *rSamplesOut)
{
	struct SAudioDecoderG726 * const this = (struct SAudioDecoderG726 * const)this_;

	// For all complete frames.
	const size_t maxBytesIn = *rBytesIn;
	const size_t maxSamplesOut = *rSamplesOut;
	*rBytesIn = 0;
	*rSamplesOut = 0;

	while((*rBytesIn + this->bitsPerSample <= maxBytesIn)  &&
		  (*rSamplesOut + 8 <= maxSamplesOut)) {

		// Decode.
		SAudioDecoderG726_Decoder(this, pDataIn, pDataOut);

		// Adjust pointers.
		*rBytesIn += this->bitsPerSample;
		pDataIn += this->bitsPerSample;
		*rSamplesOut += 8;
		pDataOut += 8;
	}
}
