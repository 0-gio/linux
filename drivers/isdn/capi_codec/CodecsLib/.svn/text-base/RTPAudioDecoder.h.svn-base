#ifndef RTPAUDIODECODER_H_INCLUDED
#define RTPAUDIODECODER_H_INCLUDED

#include <import.h>
#include "Audio/typedef.h"
#include "CodecWrapper.h"
#include "import_rtp.h"

#ifdef _MSC_VER 
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct SAudioDecoderStat
{
   /* Bit mask of codecs used (1 << enum e_Audio) */
   unsigned long maskCodecs;
};

struct SRTPAudioDecoder;

/* Create the decoder.
   Takes a callback pCB that is called to map a payload type to an audio codec (enum).
   pCBData is passed to every call to pCB().
   bDecodeToG711 tells the decoder if encoding is to be done in a/b (/ISDN) compatible
   format (true) or in linear PCM format (false). */
typedef enum e_Audio (*RTPAudioDecoder_payloadmappercb)(void *p, unsigned int payloadtype);
NOEXPORT struct SRTPAudioDecoder *RTPAudioDecoder_new(struct SRTPAudioDecoder * p);
unsigned int RTPAudioDecoder_GetPLCCnt(struct SRTPAudioDecoder * pThis);


/* Delete the decoder */
void NOEXPORT RTPAudioDecoder_delete(struct SRTPAudioDecoder *pThis);

/* (Re)init to a payloadtype. Creates the necessary codec. */
void NOEXPORT RTPAudioDecoder_reinit(struct SRTPAudioDecoder *pThis, struct DataPacket *pDPacket,
                                     unsigned char g726_via_rfc3551, unsigned char is_clearmode); 

/* Decode up to *pBytesIn bytes given in *pData and put the decoded data into *pDataOut.
   Output can be up to *pSamplesOut samples. Returns the actual number of bytes read
   in *pBytesIn and the number of samples output in *pSamplesOut.
   Allways decodes the maximum number of input bytes.
   Returns < 0 if the packet cannot be decoded because no decoder can be created for the
   given payload type (permanent error). Returns 0 if a decoder is available.
   returns >= 1 if Codec-Change given
    */
int NOEXPORT RTPAudioDecoder_Decode(struct SRTPAudioDecoder *pThis,
                            struct DataPacket *pDPacket,
                           unsigned char g726_via_rfc3551, unsigned char is_clearmode, 
                           const unsigned char * pData, size_t *pBytesIn,
						   __int16 * pDataOut, size_t *pSamplesOut);

int NOEXPORT RTPAudioDecoder_ChangeOutParam(struct SRTPAudioDecoder *pThis, unsigned int outparam);

/* Generate up to *pSamplesOut Comfort Noise and store them in *pDataOut. Returns the
   actual number of samples output in *pSamplesOut. Returns -1 in case of a permanent error,
   >= 0 otherwise. *bExpected is always (even in case of error) set to 0 if the underrun
   was not expected (CNG is not active). */
int NOEXPORT RTPAudioDecoder_gen_noise(struct SRTPAudioDecoder *pThis,
		                      __int16 * pDataOut, size_t * pSamplesOut,
							  int cng_only, int *bExpected);

/* Get current statistic for the decoder. */
void NOEXPORT RTPAudioDecoder_GetStat(const struct SRTPAudioDecoder * pThis, struct SAudioDecoderStat *pStat);

/*--- get current codec ---*/
enum e_Audio RTPAudioDecoder_GetCodec(struct SRTPAudioDecoder *pThis, unsigned int *flag);
#ifdef __cplusplus
}
#endif

#endif
