#include "stdafx.h"

#include "AudioCodecG7231.h"

const size_t SAudioCodecG7231_framesizes[4] = { 24, 20, 4, 0 };

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

void SAudioCodecG7231_ctor(struct SAudioCodecG7231 * const this, enum Crate WrkRate)
{
	this->WrkRate = WrkRate;
}

void SAudioCodecG7231_dtor(struct SAudioCodecG7231 * const this)
{
}
