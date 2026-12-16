#include "stdafx.h"

#ifdef __KERNEL__
#include "linux/string.h"
#else
#include <memory.h>
#endif

#ifdef WIN32
#include <stdio.h>
#endif

#include "AudioDecoderSpeex.h"
#include "speex_stereo.h"
#include "speex_callbacks.h"

/* Construction */

void SAudioDecoderSpeex_ctor(struct SAudioDecoderSpeex * const this,
							 struct SAudioDecoderSpeexConfig *cfg)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderSpeex_dtor;
	this->dec.Decode = SAudioDecoderSpeex_DecodeH323;

	this->mode = speex_lib_get_mode(cfg->modeID);
#ifdef WIN32
	assert(this->mode != NULL);
#endif
	this->st = speex_decoder_init(this->mode);
#ifdef WIN32
	assert(this->st != NULL);
#endif

	speex_decoder_ctl(this->st, SPEEX_SET_ENH, &cfg->enh_enabled);

#if SPEEX_ENABLE_STEREO
	if(cfg->channels != 1) {
		SpeexCallback callback;
		SpeexStereoState init = SPEEX_STEREO_STATE_INIT;
		this->stereo = init;
		callback.callback_id = SPEEX_INBAND_STEREO;
		callback.func = speex_std_stereo_request_handler;
		callback.data = &this->stereo;
		speex_decoder_ctl(this->st, SPEEX_SET_HANDLER, &callback);
	}
#endif

	speex_decoder_ctl(this->st, SPEEX_SET_SAMPLING_RATE, &cfg->rate);

	this->channels = cfg->channels;
	this->loss_percent = cfg->loss_percent;
}

void SAudioDecoderSpeex_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderSpeex * const this = (struct SAudioDecoderSpeex * const)this_;

	speex_decoder_destroy(this->st);

	SAudioDecoder_dtor(&this->dec);
}

/* Operations */

void SAudioDecoderSpeex_DecodeH323(struct SAudioDecoder * const this_,
								   const unsigned char * pDataIn, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut)
{
	struct SAudioDecoderSpeex * const this = (struct SAudioDecoderSpeex * const)this_;
	const size_t maxBytesIn = *rBytesIn;
	const size_t maxSamplesOut = *rSamplesOut;
	int frame_size;
	SpeexBits bits;

	speex_decoder_ctl(this->st, SPEEX_GET_FRAME_SIZE, &frame_size);

	speex_bits_init_read_buffer(&bits, pDataIn, *rBytesIn);

	*rBytesIn = 0;
	*rSamplesOut = 0;

	while(*rBytesIn < maxBytesIn  &&
		  (*rSamplesOut + frame_size <= maxSamplesOut)) {
		int lost, j, nframes;

		/* Decode. */
		/*Extract all available packets*/
		lost = this->loss_percent>0 && 100*((float)rand())/RAND_MAX<this->loss_percent;

		/*Copy Ogg packet to Speex bitstream*/
nframes = 1;
		for (j=0;j!=nframes;j++)
		{
			int ret;
			/*Decode frame*/
			if (!lost)
				ret = speex_decode_int(this->st, &bits, pDataOut);
			else
				ret = speex_decode_int(this->st, NULL, pDataOut);

			if (ret==-1)
				break;
			if (ret==-2)
			{
#ifdef WIN32                
				fprintf (stderr, "Decoding error: corrupted stream?\n");
#endif
                break;
			}
			if (speex_bits_remaining(&bits)<0)
			{
#ifdef WIN32
                fprintf (stderr, "Decoding overflow: corrupted stream?\n");
#endif
                break;
			}
#if SPEEX_ENABLE_STEREO
			if (this->channels==2)
				speex_decode_stereo_int(pDataOut, frame_size, &this->stereo);
#endif
		}

		/* Byte align bits reader. */
		speex_bits_skip_terminator(&bits);

		/* If no input consumed, then exit. */
		if(bits.charPtr == *rBytesIn)
			break;

		/* Adjust pointers. */
		*rBytesIn = bits.charPtr;
		pDataIn	  = bits.chars + *rBytesIn;
		*rSamplesOut += frame_size;
		pDataOut     += frame_size;
	}
}
