#include "stdafx.h"

#include <memory.h>

#include "AudioEncoderG7222.h"
#include "g722_2_main.h"

/* Construction */

void SAudioEncoderG7222_ctor(struct SAudioEncoderG7222 * const this, enum G7222Mode mode)
{
	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderG7222_dtor;
	this->enc.EncodeFrames = SAudioEncoderG7222_EncodeFramesH323;

    this->bAllowDtx = 1;    /* discontinuous transmission (VAD/CN) */
    this->mode = mode;

    Init_coder(&this->st);                       /* Initialize the coder */
    Init_write_serial(&this->tx_state);

#ifndef __KERNEL__
#ifdef WIN32
	this->f = fopen("G.722.2-e", "rb");
#else
	this->f = fopen("/var/tmp/G.722.2-e", "rb");
#endif
#endif

	SAudioFilterInterpolation_Init(&this->filter);
}

void SAudioEncoderG7222_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderG7222 * const this = (struct SAudioEncoderG7222 * const)this_;

    Close_coder(this->st);
    Close_write_serial(this->tx_state);

#ifndef __KERNEL__
	if(this->f != NULL)
		fclose(this->f);
#endif

	SAudioEncoder_dtor(&this->enc);
}

/* Operations */

void SAudioEncoderG7222_EncodeFramesH323(struct SAudioEncoder * const this_,
										 __int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut)
{
	struct SAudioEncoderG7222 * const this = (struct SAudioEncoderG7222 * const)this_;
	unsigned char * pByteOut = (unsigned char*) pDataOut;

    /* Input must be multiple of 20 ms frames. */
#ifdef WIN32
	assert((nSamplesIn % (8000 * 20 / 1000)) == 0);
#endif

	*rBytesOut = 0;
	while(nSamplesIn > 0) {
		size_t nBytes;
#ifndef __KERNEL__
		if(this->f == NULL) {
#endif
			Word16 nb_bits, reset_flag, coding_mode, prms[NB_BITS_MAX], frame[L_FRAME16k];
			int i;

			SAudioFilterInterpolation_Convert(&this->filter, pData, L_FRAME16k / 2, frame);

			/* check for homing frame */
			reset_flag = encoder_homing_frame_test(frame);

			for (i = 0; i < L_FRAME16k; i++)   /* Delete the 2 LSBs (14-bit input) */
				frame[i] = (Word16) (frame[i] & 0xfffC);

			coding_mode = this->mode;
			nb_bits = nb_of_bits[coding_mode];
			coder(&coding_mode, frame, prms, &nb_bits, this->st, this->bAllowDtx);

			nBytes = Write_serial(pByteOut, prms, coding_mode, this->mode, this->tx_state, 2);
#ifdef WIN32
			assert(nBytes == 1  ||  (5 <= nBytes  &&  nBytes <= 60));
#endif

			/* perform homing if homing frame was detected at encoder input */
			if (reset_flag)
				Reset_encoder(this->st, 1);
#ifndef __KERNEL__
		}
		else {
			nBytes = Read_serial3(this->f, pByteOut);
#ifdef WIN32
			assert(nBytes == 1  ||  (5 <= nBytes  &&  nBytes <= 60));
#endif
		}
#endif

        pData += L_FRAME16k / 2;
		nSamplesIn -= L_FRAME16k / 2;
		*rBytesOut += nBytes;
		pByteOut += nBytes;
    }
}
