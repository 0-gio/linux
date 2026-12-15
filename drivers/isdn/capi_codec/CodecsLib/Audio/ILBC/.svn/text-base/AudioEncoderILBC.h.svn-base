#if !defined(AFX_AUDIOENCODERILBC_H_INCLUDED_)
#define AFX_AUDIOENCODERILBC_H_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "Audio/../CodecWrapper.h"
#include "iLBC_define.h"

struct SAudioEncoderILBC
{
	struct SAudioEncoder enc;
	/* Coding scheme. */
    iLBC_Enc_Inst_t iLBCenc_inst; 
};

void SAudioEncoderILBC_ctor(struct SAudioEncoderILBC * const, int mode);   /* mode=20 || 30 */
void SHLIB_LOCAL_SYMBOL
SAudioEncoderILBC_dtor(struct SAudioEncoder * const);
void SHLIB_LOCAL_SYMBOL
SAudioEncoderILBC_EncodeFramesH323(struct SAudioEncoder * const,
								   __int16 * pData, size_t nSamplesIn,
								   void * pDataOut, size_t *rBytesOut);
#endif
