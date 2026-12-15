#include "CodecWrapper.h"

// Encoder stuff.

void SAudioEncoder_ctor(struct SAudioEncoder * const This)
{
	This->EncodeFrames = NULL;
	This->dtor = SAudioEncoder_dtor;
}

void SAudioEncoder_dtor(struct SAudioEncoder * const This)
{
	This->EncodeFrames = NULL;
	This->dtor = NULL;
}

// Decoder stuff.

void SAudioDecoder_ctor(struct SAudioDecoder * const This)
{
	This->Decode = NULL;
	This->dtor = SAudioDecoder_dtor;
}

void SAudioDecoder_dtor(struct SAudioDecoder * const This)
{
	This->Decode = NULL;
	This->dtor = NULL;
}
