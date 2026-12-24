#if !defined(AFX_AUDIODECODERILBC_H_INCLUDED_)
#define AFX_AUDIODECODERILBC_H_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif


#include "CodecWrapper.h"
#include "iLBC_define.h"


struct SAudioDecoderILBC
{
	struct SAudioDecoder dec;
    iLBC_Dec_Inst_t iLBCdec_inst;  /* (i/o) Decoder instance */

};

void SAudioDecoderILBC_ctor(struct SAudioDecoderILBC * const, int mode);	/* mode=20 || 30 */
void SHLIB_LOCAL_SYMBOL
SAudioDecoderILBC_dtor(struct SAudioDecoder * const);

void SHLIB_LOCAL_SYMBOL
SAudioDecoderILBC_DecodeH323(struct SAudioDecoder * const,
							 const unsigned char * pData, size_t * /*&rBytesIn*/,
							 __int16 * pDataOut, size_t * /*&rSamplesOut*/);

#endif
