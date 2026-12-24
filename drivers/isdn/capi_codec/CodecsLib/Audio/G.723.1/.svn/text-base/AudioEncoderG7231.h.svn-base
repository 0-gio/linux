#if !defined(AFX_AUDIOENCODERG7231_H_6BA54E15_B500_11D2_A588_008029129F61_INCLUDED_)
#define AFX_AUDIOENCODERG7231_H_6BA54E15_B500_11D2_A588_008029129F61_INCLUDED_

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#endif

#include "CodecWrapper.h"
#include "AudioCodecG7231.h"
#include "../typedef.h"

#define MAX(_A_, _B_)		( ((_A_) < (_B_)) ? (_B_) : (_A_) )

struct SAudioEncoderG7231
{
	struct SAudioEncoder enc;
	struct SAudioCodecG7231 codec;

	/*
	This file includes the coder main functions
	*/
	CODSTATDEF  CodStat  ;

	/* Global Variables */
	CODCNGDEF CodCng;

	VADSTATDEF  VadStat ;

	Flag UseVx;
	Flag UseHp;

	Word16 extra;

	Word16 DpntBuffer[PitchMax+Frame];

	Word16 TempBuffer[MAX(Frame + 2*LpcOrder, 2*SubFrLen + 2*LpcOrder + PitchMax)];
	//used for iir and iir filter. size = 285 Word16 = 570 Bytes;
};

void SAudioEncoderG7231_ctor(struct SAudioEncoderG7231 * const this, enum Crate WrkRate, Flag UseVx, Flag UseHp);
void SAudioEncoderG7231_dtor(struct SAudioEncoder * const);

void setRate(struct SAudioEncoderG7231 * const this, enum Crate WrkRate);

void SAudioEncoderG7231_EncodeFramesH323(struct SAudioEncoder * const,
										 __int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut);

#endif // AFX_AUDIOENCODERG7231_H_6BA54E15_B500_11D2_A588_008029129F61_INCLUDED_
