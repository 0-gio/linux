#include "stdafx.h"
#include "basop.h"

#include <memory.h>
#ifdef BASOP_MIPS_OPTIMIZE
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/soundcard.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#endif

#include "AudioDecoderG7222.h"
#include "g722_2_main.h"
#include "g722_2_dtx.h"

/* Construction */

void SAudioDecoderG7222_ctor(struct SAudioDecoderG7222 * const this)
{
	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderG7222_dtor;
	this->dec.Decode = SAudioDecoderG7222_DecodeH323;

    Init_decoder(&this->st);
	Init_read_serial(&this->rx_state);

	SAudioFilterDecimation_Init(&this->filter);

#ifdef BASOP_MIPS_OPTIMIZE
	this->fd_usb_audio = open("/dev/dsp", O_WRONLY);
	if(this->fd_usb_audio < 0)
		perror("open /dev/dsp");
	else {
		int dummy = AFMT_S16_LE;
		if(ioctl(this->fd_usb_audio, SNDCTL_DSP_SETFMT, &dummy) < 0  ||  dummy != AFMT_S16_LE)
			perror("ioctl setfmt");
		dummy = 0;
		if(ioctl(this->fd_usb_audio, SNDCTL_DSP_STEREO, &dummy) < 0  ||  dummy != 0)
			perror("ioctl stereo");
		dummy = 48000;
		if(ioctl(this->fd_usb_audio, SNDCTL_DSP_SPEED, &dummy) < 0  ||  dummy != 48000)
			perror("ioctl speed");
	}
#endif
}

void SAudioDecoderG7222_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderG7222 * const this = (struct SAudioDecoderG7222 * const)this_;

    Close_decoder(this->st);
	Close_read_serial(this->rx_state);

	SAudioDecoder_dtor(&this->dec);

#ifdef BASOP_MIPS_OPTIMIZE
	if(this->fd_usb_audio >= 0)
		close(this->fd_usb_audio);
#endif
}

/* Operations */

void SAudioDecoderG7222_DecodeH323(struct SAudioDecoder * const this_,
								   const unsigned char * pData, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut)
{
	struct SAudioDecoderG7222 * const this = (struct SAudioDecoderG7222 * const)this_;
	const size_t maxBytesIn = *rBytesIn;
	const size_t maxSamplesOut = *rSamplesOut;
    Word16 reset_flag_old = 1;
    Word16 mode_old = 0;
	*rBytesIn = 0;
	*rSamplesOut = 0;

    while(*rBytesIn < maxBytesIn  &&
          (*rSamplesOut + L_FRAME16k / 2 <= maxSamplesOut)) {
        Word16 synth[L_FRAME16k], prms[NB_BITS_MAX];
        Word16 mode, frame_type, frame_length, reset_flag;
        size_t nBytesIn, nBytesOut;
        int i;

        nBytesIn = Read_serial2(pData, *rBytesIn, maxBytesIn, prms, &frame_type, &mode,
								this->rx_state, 2);
        if(nBytesIn == 0)
            return;
#ifdef WIN32
        assert(nBytesIn == 1  ||  (5 <= nBytesIn  &&  nBytesIn <= 60));
#endif

        if ((frame_type == RX_NO_DATA) | (frame_type == RX_SPEECH_LOST))
        {
           mode = mode_old;
           reset_flag = 0;
        }
        else
        {
           mode_old = mode;

           /* if homed: check if this frame is another homing frame */
           if (reset_flag_old == 1)
           {
               /* only check until end of first subframe */
               reset_flag = decoder_homing_frame_test_first(prms, mode);
           }
           else
               reset_flag = 0;
        }

        /* produce encoder homing frame if homed & input=g722_2_decoder homing frame */
        if ((reset_flag != 0) && (reset_flag_old != 0)) {
            for (i = 0; i < L_FRAME16k; i++)
                synth[i] = EHF_MASK;
        }
        else
            g722_2_decoder(mode, prms, synth, &frame_length, this->st, frame_type);

        for (i = 0; i < L_FRAME16k; i++)   /* Delete the 2 LSBs (14-bit output) */
            synth[i] = (Word16)(synth[i] & 0xfffC);
#ifdef BASOP_MIPS_OPTIMIZE
		if(this->fd_usb_audio >= 0) {
			__int16 buf48khz[3 * L_FRAME16k];
			size_t i;
			for(i = 0; i < L_FRAME16k; ++i)
				buf48khz[3 * i + 0] = 
				buf48khz[3 * i + 1] = 
				buf48khz[3 * i + 2] = synth[i];
			write(this->fd_usb_audio, buf48khz, sizeof buf48khz);
		}
#endif
		nBytesOut = SAudioFilterDecimation_Convert(&this->filter, synth, L_FRAME16k);
#ifdef WIN32
		assert(nBytesOut == L_FRAME16k / 2);
#endif
		memcpy(pDataOut, synth, L_FRAME16k);

        /* if not homed: check whether current frame is a homing frame */
        if (reset_flag_old == 0)
        {
            /* check whole frame */
            reset_flag = decoder_homing_frame_test(prms, mode);
        }

        /* reset g722_2_decoder if current frame is a homing frame */
        if (reset_flag != 0)
            Reset_decoder(this->st, 1);
        reset_flag_old = reset_flag;

		/* Adjust pointers. */
        *rBytesIn += nBytesIn;
        pData += nBytesIn;
        *rSamplesOut += L_FRAME16k / 2;
        pDataOut += L_FRAME16k / 2;
    }
}
