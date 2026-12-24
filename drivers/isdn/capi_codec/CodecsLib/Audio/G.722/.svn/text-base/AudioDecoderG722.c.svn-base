#include "stdafx.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioDecoderG722.h"
#include "g722.h"

/* Construction */

void SAudioDecoderG722_ctor(struct SAudioDecoderG722 * const this, enum G722Mode mode)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderG722_dtor;
    if(mode == G722ModeRouterTranspFormat1) {
        this->dec.Decode = SAudioDecoderG722_Transp;
    } else {
        this->dec.Decode = SAudioDecoderG722_DecodeH323;
    }
	this->mode=(Word16)(int)mode;

    g722_reset_decoder(&this->decoder);
}
          
void SAudioDecoderG722_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderG722 * const this = (struct SAudioDecoderG722 * const)this_;

	SAudioDecoder_dtor(&this->dec);
}

/* Operations */
void SAudioDecoderG722_DecodeH323(struct SAudioDecoder * const this_,
								   const unsigned char * pDataIn, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut)
{
    struct SAudioDecoderG722 * const this = (struct SAudioDecoderG722 * const)this_;

    if(2 * *rBytesIn > *rSamplesOut)
        *rBytesIn = *rSamplesOut / 2;
    *rSamplesOut = 2 * *rBytesIn;

    g722_decode(pDataIn, pDataOut, this->mode, *rBytesIn, &this->decoder);
}

#ifdef __BIG_ENDIAN
#define G722_ENDIAN_OFFSET 1
#else/*--- #ifdef __BIG_ENDIAN ---*/
#define G722_ENDIAN_OFFSET 0
#endif/*--- #else ---*//*--- #ifdef __BIG_ENDIAN ---*/

/*--------------------------------------------------------------------------------*\
* Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
void SAudioDecoderG722_Transp(struct SAudioDecoder * const this_,
								   const unsigned char * pDataIn, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut) {
    unsigned char *pdst, *psrc, *pend;

    pdst = (unsigned char *)pDataOut;
    psrc = (unsigned char *)pDataIn;

    if(*rBytesIn > *rSamplesOut) {
        *rBytesIn = *rSamplesOut;
    }
    *rSamplesOut = *rBytesIn;

    pend = psrc + *rBytesIn;
    while(psrc < pend) {
        pdst[0 ^ G722_ENDIAN_OFFSET] = pdst[2 ^ G722_ENDIAN_OFFSET] = *psrc++;
        pdst[1 ^ G722_ENDIAN_OFFSET] = pdst[3 ^ G722_ENDIAN_OFFSET] = *psrc++;

        /*--- pdst[0 ^ G722_ENDIAN_OFFSET] = pdst[2 ^ G722_ENDIAN_OFFSET] = 0xfe; ---*/
        /*--- pdst[1 ^ G722_ENDIAN_OFFSET] = pdst[3 ^ G722_ENDIAN_OFFSET] = 0xfe; ---*/
        pdst += 4;
    }
/*--- printk("<%s %d: %16B >\n", __func__, *rBytesIn, pDataOut); ---*/
}
