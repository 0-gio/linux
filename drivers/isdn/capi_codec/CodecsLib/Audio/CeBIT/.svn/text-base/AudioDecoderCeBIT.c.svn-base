#include "stdafx.h"

#ifdef WIN32
#else
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/soundcard.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include "utillib.h"
#endif
#include <memory.h>

#include "AudioDecoderCeBIT.h"

enum eCeBIT_Ausgabe g_CeBIT_Ausgabe;

/* Construction */

#include <stdio.h>
static FILE *f = NULL;
void SAudioDecoderCeBIT_ctor(struct SAudioDecoderCeBIT * const this)
{
	int dummy;

	SAudioDecoder_ctor(&this->dec);
	this->dec.dtor = SAudioDecoderCeBIT_dtor;
	this->dec.Decode = SAudioDecoderCeBIT_DecodeH323;

	SAudioFilterDecimation_Init(&this->filterDec);
	SAudioFilterInterpolation_Init(&this->filterInt);
	g_CeBIT_Ausgabe = CeBIT_SOUNDCARD_16;

#ifdef WIN32
#else
	this->fd = open("/dev/dsp", O_WRONLY | O_NONBLOCK);
	if(this->fd < 0) {
		errmsg("CeBIT-Decoder: open, error %d", errno);
		return;
	}
	if(ioctl(this->fd, SNDCTL_DSP_SETDUPLEX, NULL) < 0)
		errmsg("CeBIT-Decoder: ioctl setduplex, error %d", errno);
	dummy = AFMT_S16_LE;
	if(ioctl(this->fd, SNDCTL_DSP_SETFMT, &dummy) < 0  ||  dummy != AFMT_S16_LE)
		errmsg("CeBIT-Decoder: ioctl setfmt, error %d", errno);
	dummy = 0;
	if(ioctl(this->fd, SNDCTL_DSP_STEREO, &dummy) < 0  ||  dummy != 0)
		errmsg("CeBIT-Decoder: ioctl stereo, error %d", errno);
	dummy = 16000;
	if(ioctl(this->fd, SNDCTL_DSP_SPEED, &dummy) < 0  ||  dummy != 16000)
		errmsg("CeBIT-Decoder: ioctl speed, error %d", errno);
	if(ioctl(this->fd, SNDCTL_DSP_GETBLKSIZE, &dummy) < 0)
		errmsg("CeBIT-Decoder: ioctl getblksize, error %d", errno);
	else
		infomsg("CeBIT-Decoder: blksize %d", dummy);
	audio_buf_info abi;
	if(ioctl(this->fd, SNDCTL_DSP_GETOSPACE, &abi) < 0)
		errmsg("CeBIT-Decoder: ioctl getospace, error %d", errno);
	else
		infomsg("CeBIT-Decoder: space: %d fragments with %d bytes each", abi.fragstotal, abi.fragsize);
//f = fopen("/var/tmp/sndout", "wb");
#endif
}

void SAudioDecoderCeBIT_dtor(struct SAudioDecoder * const this_)
{
	struct SAudioDecoderCeBIT * const this = (struct SAudioDecoderCeBIT * const)this_;

#ifdef WIN32
#else
	if(this->fd >= 0) {
		close(this->fd);
		this->fd = -1;
	}
#endif
if(f) fclose(f);

	SAudioDecoder_dtor(&this->dec);
}

/* Operations */

void SAudioDecoderCeBIT_DecodeH323(struct SAudioDecoder * const this_,
								   const unsigned char * pData, size_t *rBytesIn,
								   __int16 * pDataOut, size_t *rSamplesOut)
{
	struct SAudioDecoderCeBIT * const this = (struct SAudioDecoderCeBIT * const)this_;

    if(*rBytesIn / 4 < *rSamplesOut) {
        *rSamplesOut = *rBytesIn / 4;
    }
    *rBytesIn = *rSamplesOut * 4;

#ifdef WIN32
#else
	if(g_CeBIT_Ausgabe == CeBIT_SOUNDCARD_8  ||  g_CeBIT_Ausgabe == CeBIT_CAPI) {
		SAudioFilterDecimation_Convert(&this->filterDec, pData, *rBytesIn / 2);
		memcpy(pDataOut, pData, *rSamplesOut * 2);
	}
	if(g_CeBIT_Ausgabe == CeBIT_SOUNDCARD_8) {
		SAudioFilterInterpolation_Convert(&this->filterInt, pDataOut, *rSamplesOut, pData);
	}
	if(g_CeBIT_Ausgabe == CeBIT_SOUNDCARD_8  ||  g_CeBIT_Ausgabe == CeBIT_SOUNDCARD_16) {
		if(this->fd >= 0) {
			ssize_t written = write(this->fd, pData, *rBytesIn);
			if(written != *rBytesIn)
				errmsg("DecoderCeBIT: write(%d)=%d failed, errno=%d", *rBytesIn, written, errno);
		}
		memset(pDataOut, 0, *rSamplesOut * sizeof *pDataOut);
	}
if(f) fwrite(pData, 2, *rSamplesOut, f);
#endif
}
