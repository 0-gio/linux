#include "stdafx.h"

#include "AudioEncoderILBC.h"
#include "iLBC_encode.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioEncoderILBC_ctor(struct SAudioEncoderILBC * const this, int mode) /* mode=20 || 30 */
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderILBC_dtor;
	this->enc.EncodeFrames = SAudioEncoderILBC_EncodeFramesH323;
    initEncode(&this->iLBCenc_inst, mode);
}

void SAudioEncoderILBC_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderILBC * const this = (struct SAudioEncoderILBC * const)this_;

	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioEncoderILBC_EncodeFramesH323(struct SAudioEncoder * const this_,
										__int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut_, size_t *rBytesOut)
{
	struct SAudioEncoderILBC * const this = (struct SAudioEncoderILBC * const)this_;
	unsigned char *pDataOut = (unsigned char*)pDataOut_;

#ifdef WIN32
	assert((nSamplesIn % (8000 * 1 / 1000)) == 0);
#endif
	*rBytesOut = 0;
	while(nSamplesIn>0) {
       iLBC_encode(pDataOut, pDataIn, &this->iLBCenc_inst);
		pDataIn += this->iLBCenc_inst.blockl;
		nSamplesIn -= this->iLBCenc_inst.blockl;
		*rBytesOut += this->iLBCenc_inst.no_of_bytes;
		pDataOut += this->iLBCenc_inst.no_of_bytes;
	}
}
