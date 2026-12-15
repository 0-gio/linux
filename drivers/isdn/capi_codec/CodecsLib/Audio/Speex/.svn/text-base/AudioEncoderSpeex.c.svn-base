#include "stdafx.h"
#include "config.h"

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

#include "AudioEncoderSpeex.h"
#include "config.h"
#if SPEEX_ENABLE_STEREO
#include "speex_stereo.h"
#endif
#if	ACTIVATE_PREPROCESSOR
#include "speex_preprocess.h"
#endif

/**************************************************************************************/
/* Construction */

void SAudioEncoderSpeex_ctor(struct SAudioEncoderSpeex * const this,
							 struct SAudioEncoderSpeexConfig *cfg)
{
	int frame_size;

	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderSpeex_dtor;
	this->enc.EncodeFrames = SAudioEncoderSpeex_EncodeFramesH323;

	this->mode = speex_lib_get_mode(cfg->modeID);
#ifdef WIN32
	assert(this->mode != NULL);
#endif
	this->st = speex_encoder_init(this->mode);
#ifdef WIN32
	assert(this->st != NULL);
#endif
	speex_encoder_ctl(this->st, SPEEX_SET_COMPLEXITY, &cfg->complexity);
	speex_encoder_ctl(this->st, SPEEX_SET_SAMPLING_RATE, &cfg->rate);
	if(cfg->quality >= 0) {
#if SPEEX_ENABLE_VBR
		if (cfg->vbr_enabled)
			speex_encoder_ctl(this->st, SPEEX_SET_VBR_QUALITY, &cfg->vbr_quality);
		else
#endif
			speex_encoder_ctl(this->st, SPEEX_SET_QUALITY, &cfg->quality);
	}
	if (cfg->bitrate)
		speex_encoder_ctl(this->st, SPEEX_SET_BITRATE, &cfg->bitrate);
#if SPEEX_ENABLE_VBR
	if(cfg->vbr_enabled)
		speex_encoder_ctl(this->st, SPEEX_SET_VBR, &cfg->vbr_enabled);
#if SPEEX_ENABLE_VAD
	else
#endif
#endif
#if SPEEX_ENABLE_VAD
		if(cfg->vad_enabled)
			speex_encoder_ctl(this->st, SPEEX_SET_VAD, &cfg->vad_enabled);
#endif
	if(cfg->dtx_enabled)
		speex_encoder_ctl(this->st, SPEEX_SET_DTX, &cfg->dtx_enabled);
#if SPEEX_ENABLE_ABR
	if(cfg->abr_enabled)
		speex_encoder_ctl(this->st, SPEEX_SET_ABR, &cfg->abr_enabled);
#endif
	speex_encoder_ctl(this->st, SPEEX_GET_FRAME_SIZE, &frame_size);
#if	ACTIVATE_PREPROCESSOR
	if(cfg->denoise_enabled || cfg->agc_enabled) {
		this->preprocess = speex_preprocess_state_init(frame_size, cfg->rate);
		speex_preprocess_ctl(this->preprocess, SPEEX_PREPROCESS_SET_DENOISE, &cfg->denoise_enabled);
		speex_preprocess_ctl(this->preprocess, SPEEX_PREPROCESS_SET_AGC, &cfg->agc_enabled);
	}
	else
		this->preprocess = NULL;
#endif
	speex_bits_init(&this->bits);
	this->channels = cfg->channels;
}

void SAudioEncoderSpeex_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderSpeex * const this = (struct SAudioEncoderSpeex * const)this_;

	speex_bits_destroy(&this->bits);
	speex_encoder_destroy(this->st);

	SAudioEncoder_dtor(&this->enc);
}

/**************************************************************************************/
/* Operations */

void SAudioEncoderSpeex_EncodeFramesH323(struct SAudioEncoder * const this_,
										 __int16 * pDataIn, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut)
{
	struct SAudioEncoderSpeex * const this = (struct SAudioEncoderSpeex * const)this_;
	char * pByteOut = (char*)pDataOut;
	int frame_size;

	speex_encoder_ctl(this->st, SPEEX_GET_FRAME_SIZE, &frame_size);

#ifdef WIN32
	assert((nSamplesIn % frame_size) == 0);
#endif

	*rBytesOut = 0;
	while(nSamplesIn > 0) {
		int nbBytes;

		/*Encode current frame*/
#if SPEEX_ENABLE_STEREO
		if(this->channels == 2)
			speex_encode_stereo_int(pDataIn, frame_size, &this->bits);
#endif

#if ACTIVATE_PREPROCESSOR
		if (this->preprocess)
			speex_preprocess(this->preprocess, pDataIn, NULL);
#endif
		speex_encode_int(this->st, pDataIn, &this->bits);

		speex_bits_insert_terminator(&this->bits);
		nbBytes = speex_bits_write(&this->bits, pByteOut, INT_MAX);
		speex_bits_reset(&this->bits);

		pDataIn    += frame_size;
		nSamplesIn -= frame_size;
		pByteOut   += nbBytes;
		*rBytesOut += nbBytes;
	}
}
