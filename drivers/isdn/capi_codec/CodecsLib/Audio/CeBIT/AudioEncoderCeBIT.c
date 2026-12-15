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

#include "AudioEncoderCeBIT.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Construction

#include <stdio.h>
static FILE *f = NULL;
void SAudioEncoderCeBIT_ctor(struct SAudioEncoderCeBIT * const this)
{
	int dummy;

	SAudioEncoder_ctor(&this->enc);
	this->enc.dtor = SAudioEncoderCeBIT_dtor;
	this->enc.EncodeFrames = SAudioEncoderCeBIT_EncodeFramesH323;

#ifdef WIN32
#else
	this->fd = open("/dev/dsp", O_RDONLY | O_NONBLOCK);
	if(this->fd < 0) {
		errmsg("CeBIT-Encoder: open, error %d", errno);
		return;
	}
	if(ioctl(this->fd, SNDCTL_DSP_SETDUPLEX, NULL) < 0)
		errmsg("CeBIT-Decoder: ioctl setduplex, error %d", errno);
	dummy = AFMT_S16_LE;
	if(ioctl(this->fd, SNDCTL_DSP_SETFMT, &dummy) < 0  ||  dummy != AFMT_S16_LE)
		errmsg("CeBIT-Encoder: ioctl setfmt, error %d", errno);
	dummy = 0;
	if(ioctl(this->fd, SNDCTL_DSP_STEREO, &dummy) < 0  ||  dummy != 0)
		errmsg("CeBIT-Encoder: ioctl stereo, error %d", errno);
	dummy = 16000;
	if(ioctl(this->fd, SNDCTL_DSP_SPEED, &dummy) < 0  ||  dummy != 16000)
		errmsg("CeBIT-Encoder: ioctl speed, error %d", errno);
	if(ioctl(this->fd, SNDCTL_DSP_GETBLKSIZE, &dummy) < 0)
		errmsg("CeBIT-Encoder: ioctl getblksize, error %d", errno);
	else
		infomsg("CeBIT-Encoder: blksize %d", dummy);
	audio_buf_info abi;
	if(ioctl(this->fd, SNDCTL_DSP_GETISPACE, &abi) < 0)
		errmsg("CeBIT-Encoder: ioctl getispace, error %d", errno);
	else
		infomsg("CeBIT-Encoder: space: %d fragments with %d bytes each", abi.fragstotal, abi.fragsize);
//f = fopen("/var/tmp/sndin", "wb");
#endif
}

void SAudioEncoderCeBIT_dtor(struct SAudioEncoder * const this_)
{
	struct SAudioEncoderCeBIT * const this = (struct SAudioEncoderCeBIT * const)this_;

#ifdef WIN32
#else
	if(this->fd >= 0) {
		close(this->fd);
		this->fd = -1;
	}
#endif
if(f) fclose(f);

	SAudioEncoder_dtor(&this->enc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Operations

void SAudioEncoderCeBIT_EncodeFramesH323(struct SAudioEncoder * const this_,
									  	 __int16 * pData, size_t nSamplesIn,
										 void * pDataOut, size_t *rBytesOut)
{
	struct SAudioEncoderCeBIT * const this = (struct SAudioEncoderCeBIT * const)this_;
    *rBytesOut = nSamplesIn * 4;

#ifdef WIN32
#else
	audio_buf_info abi;
	if(ioctl(this->fd, SNDCTL_DSP_GETISPACE, &abi) < 0)
		errmsg("CeBIT-Encoder: ioctl getispace, error %d", errno);
	else if(abi.bytes > 3200) {
		char buf[128];
		infomsg("CeBIT-Encoder: %d/%d fragments free (each %d bytes), %d bytes avail", abi.fragments, abi.fragstotal, abi.fragsize, abi.bytes);
		while(abi.bytes >= *rBytesOut + sizeof buf) {
			ssize_t len = read(this->fd, buf, sizeof buf);
			if(len <= 0)
				break;
			abi.bytes -= len;
		}
	}

	if(this->fd >= 0) {
		size_t len = *rBytesOut;
		ssize_t lenRead = read(this->fd, pDataOut, len), i;
if(f) fwrite(pDataOut, 1, lenRead, f);
		for(i = 0; i < lenRead / 2; ++i)
			((__int16*)pDataOut)[i] *= 3;
		if(lenRead < 0)
			lenRead = 0;
		if(lenRead < len) {
			memset((char*)pDataOut + len, 0, len - lenRead);
			infomsg("EncoderCeBIT: did not read enough, filled %d bytes", len - lenRead);
		}
	}
	else
		memset(pDataOut, 0, *rBytesOut);
#endif
}
