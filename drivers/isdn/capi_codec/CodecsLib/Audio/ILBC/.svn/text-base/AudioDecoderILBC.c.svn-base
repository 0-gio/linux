#include "stdafx.h"

#include "AudioDecoderILBC.h"
#include "iLBC_decode.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioDecoderILBC_ctor(struct SAudioDecoderILBC * const this, int mode) /* mode=20 || 30 */
{
    SAudioDecoder_ctor(&this->dec);
    this->dec.dtor = SAudioDecoderILBC_dtor;
    this->dec.Decode = SAudioDecoderILBC_DecodeH323;
    initDecode(&this->iLBCdec_inst, mode, 1);
}

void SAudioDecoderILBC_dtor(struct SAudioDecoder * const this_)
{
    struct SAudioDecoderILBC * const this = (struct SAudioDecoderILBC * const)this_;

    SAudioDecoder_dtor(&this->dec);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioDecoderILBC_DecodeH323(struct SAudioDecoder * const this_,
								  const unsigned char * pDataIn, size_t *rBytesIn,
								  __int16 * pDataOut, size_t *rSamplesOut)
{
    struct SAudioDecoderILBC * const this = (struct SAudioDecoderILBC * const)this_;
    size_t maxBytesIn;
    size_t maxSamplesOut = *rSamplesOut;

    // For all complete frames.
    *rSamplesOut = 0;
    if(pDataIn == NULL) {
        while(*rSamplesOut + this->iLBCdec_inst.blockl <= maxSamplesOut) {
            iLBC_decode(pDataOut, pDataIn, &this->iLBCdec_inst, 0);
            *rSamplesOut += this->iLBCdec_inst.blockl;
            pDataOut     += this->iLBCdec_inst.blockl;
        }
        return;
    }

    maxBytesIn = *rBytesIn;
    *rBytesIn = 0;
    *rSamplesOut = 0;
    while(*rBytesIn + this->iLBCdec_inst.no_of_bytes <= maxBytesIn  &&
          *rSamplesOut + this->iLBCdec_inst.blockl <= maxSamplesOut) {
        iLBC_decode(pDataOut, pDataIn, &this->iLBCdec_inst, 1);

        // Adjust pointers.
        *rBytesIn += this->iLBCdec_inst.no_of_bytes;
        pDataIn += this->iLBCdec_inst.no_of_bytes;
        *rSamplesOut += this->iLBCdec_inst.blockl;
        pDataOut += this->iLBCdec_inst.blockl;
    }
}
