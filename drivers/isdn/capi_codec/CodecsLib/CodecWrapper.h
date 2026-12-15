#ifndef CODECWRAPPER_H_57EA5570_FC6B_48BD_8D4A_1346F5CF7732
#define CODECWRAPPER_H_57EA5570_FC6B_48BD_8D4A_1346F5CF7732

#ifdef __KERNEL__
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/delay.h>
extern spinlock_t capicodec_lock;
#define LOCAL_LOCKINIT()                spin_lock_init(&capicodec_lock)
#define LOCAL_LOCK()                    spin_lock_irqsave(&capicodec_lock, flags)
#define LOCAL_UNLOCK()                  spin_unlock_irqrestore(&capicodec_lock, flags)
#else
#define LOCAL_LOCKINIT()
#define LOCAL_LOCK()
#define LOCAL_UNLOCK()
#include <stdlib.h>
#endif

#include "Audio/typedef.h"

#ifdef __cplusplus
extern "C" {
#endif

enum e_Audio {
	AudioOff, AudioG711A, AudioG711u, AudioVAD, AudioCNG, AudioG729,
	AudioG722_64, AudioG722_56, AudioG722_48, AudioG7231,
	AudioGSM, AudioSpeex8, AudioSpeex16, Audio1015,
	AudioG726_16, AudioG726_24, AudioG726_32, AudioG726_40, AudioILBC_20, AudioILBC_30,
    AudioG7222, AudioLinear,
    AudioISDN,
    AudioG711A_16000, AudioG711u_16000, AudioLinear_16000,
    AudioClearMode,
    /* User by the answering machine. Fixed values for easier coding of the answering machine's
       persistant storage. */
	AudioSpeexNB3 = 30, AudioSpeexNB4 = 31, AudioSpeexNB5 = 32,
    /*--- fuer PCM-Router Fast G722-Transp: Format: G[0] G[1] G[0] G[1] G[2] G[3] G[2] G[3] ... (jedes 16 Bit Wort doppelt) ---*/ 
    AudioG722_64_Transp
};
/* Encoder stuff. */

struct SAudioEncoder
{
	void (*EncodeFrames)(struct SAudioEncoder * const,
						 __int16 * pData, size_t nSamplesIn,
						 void * pDataOut, size_t * /*&rBytesOut*/);

#ifdef __KERNEL__
    volatile int LinkCount;
    void *AsyncHandle;
    void *DSPHandle;
	void (*EncodeFramesAsync)(void *AsyncHandle,
						      __int16 * pData, size_t nSamplesIn,
						      void * pDataOut, size_t * /*&rBytesOut*/);
    unsigned int MaxInputSample;
    unsigned int MaxOutputBytes;
    const char *name;
#endif/*--- #ifdef __KERNEL__ ---*/
	void (*dtor)(struct SAudioEncoder * const);
};

void SAudioEncoder_ctor(struct SAudioEncoder * const This);
void SAudioEncoder_dtor(struct SAudioEncoder * const This);

/* Decoder stuff. */

struct SAudioDecoder
{
	void (*Decode)(struct SAudioDecoder * const,
				   const unsigned char * pData, size_t * /*&rBytesIn*/,
				   __int16 * pDataOut, size_t * /*&rSamplesOut*/);
#ifdef __KERNEL__
    volatile int LinkCount;
    void *AsyncHandle;
    void *DSPHandle;
	void (*DecodeAsync)(void *AsyncHandle,
				        const unsigned char * pData, size_t * /*&rBytesIn*/,
				        __int16 * pDataOut, size_t * /*&rSamplesOut*/);
    unsigned int MaxInputBytes;
    unsigned int MaxOutputSample;
    const char *name;
#endif/*--- #ifdef __KERNEL__ ---*/
	void (*dtor)(struct SAudioDecoder * const);
};

void SAudioDecoder_ctor(struct SAudioDecoder * const This);
void SAudioDecoder_dtor(struct SAudioDecoder * const This);

/* Information about a codec. */

struct SCodecInfo {
	enum e_Audio codec;
	unsigned outputFreq;	/* 8000 Hz (always 16 bit) */
	unsigned ms10;			/* frame size in tenth part of ms */
	unsigned minFrameSize;	/* of encoded buffer in bytes */
	unsigned maxFrameSize;	/* of encoded buffer in bytes */
	int bHasPLC;		/* Can do PLC (Decode with pData == NULL) */
};
/* Return 0 if codec not available. */
int CodecWrapper_GetCodecInfo(enum e_Audio codec, struct SCodecInfo *p);

/* Functions for creating/destroying codecs. */

struct SAudioEncoder *CodecWrapper_CreateEncoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode);
void CodecWrapper_DeleteEncoder(struct SAudioEncoder *pCodec);
struct SAudioDecoder *CodecWrapper_CreateDecoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode);
void CodecWrapper_DeleteDecoder(struct SAudioDecoder *pCodec);

#ifdef __KERNEL__
/*--- asynchrone Schnittstelle ---*/
void AsyncCodecGlobalInit(void);  /*--- setzt Thread auf, von dem die Codec-Threads gestartet werden  ---*/
void AsyncCodecGlobalExit(void);

void *CodecInitAsyncEncoder(struct SAudioEncoder *Encoder);
void CodecExitAsyncEncoder(void *handle);

void *CodecInitAsyncDecoder(struct SAudioDecoder *Decoder);
void CodecExitAsyncDecoder(void *handle);

void CodecEncodeFramesAsync(void *AsyncHandle, __int16 *pData, size_t nSamplesIn, void *pDataOut, size_t *rBytesOut);
void CodecDecodeAsync(void *AsyncHandle, const unsigned char * pData, size_t *rBytesIn, __int16 * pDataOut, size_t *rSamplesOut);

#endif

#ifdef __cplusplus
}
#endif

#endif
