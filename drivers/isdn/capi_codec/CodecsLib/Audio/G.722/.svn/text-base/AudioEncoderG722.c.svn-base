#include "stdafx.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioEncoderG722.h"

/* Construction */

void SAudioEncoderG722_ctor(struct SAudioEncoderG722 * const this, enum G722Mode mode)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderG722_dtor;
    if(mode == G722ModeRouterTranspFormat1) {
        this->enc.EncodeFrames = SAudioEncoderG722_EncodeG722_Transp;
    } else { 
        this->enc.EncodeFrames = SAudioEncoderG722_EncodeFramesH323;
    }

    this->mode = mode;

    g722_reset_encoder(&this->encoder);                       /* Initialize the coder */
}

void SAudioEncoderG722_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderG722 * const this = (struct SAudioEncoderG722 * const)this_;
	SAudioEncoder_dtor(&this->enc);
}

/* Operations */

void SAudioEncoderG722_EncodeFramesH323(struct SAudioEncoder * const this_,
										 __int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut_, size_t *rBytesOut)
{
	struct SAudioEncoderG722 * const this = (struct SAudioEncoderG722 * const)this_;
	unsigned char *pDataOut = (unsigned char*)pDataOut_;
#ifdef WIN32
	assert((nSamplesIn % (16000 * 1 / 1000)) == 0);
#endif
    g722_encode(pDataIn, pDataOut, nSamplesIn, &this->encoder);
	*rBytesOut = nSamplesIn / 2;
}

#ifdef __BIG_ENDIAN
#define G722_ENDIAN_OFFSET 1
#else/*--- #ifdef __BIG_ENDIAN ---*/
#define G722_ENDIAN_OFFSET 0
#endif/*--- #else ---*//*--- #ifdef __BIG_ENDIAN ---*/

/*--------------------------------------------------------------------------------*\
* Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
void SAudioEncoderG722_EncodeG722_Transp(struct SAudioEncoder * const this_,
										 __int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut_, size_t *rBytesOut) {
    unsigned char *pdst, *psrc, *pend;
    pdst = (unsigned char *)pDataOut_;
    psrc = (unsigned char *)pDataIn;

	*rBytesOut = nSamplesIn;
    pend = pdst + nSamplesIn;
    while(pdst < pend) {
        *pdst++ = psrc[0 ^ G722_ENDIAN_OFFSET];
        *pdst++ = psrc[1 ^ G722_ENDIAN_OFFSET];
        psrc += 4;
    }
}
