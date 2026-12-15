#ifndef RTPAUDIOENCODER_H_INCLUDED
#define RTPAUDIOENCODER_H_INCLUDED

#include <import.h>

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#include "import_rtp.h"

#ifdef __cplusplus
extern "C" {
#endif

    
/* Statistics */
struct SAudioEncoderStat
{
   size_t packetsVoice, packetsCNG, packetsSilence;
   size_t octetsVoice, octetsCNG;

   /* Bit mask of codecs used (1 << enum e_Audio) */
   unsigned long maskCodecs;
};

struct SRTPAudioEncoder;

/* Create the encoder.
   bInputIsG711 tells the encoder if encoding is to be done from a/b (/ISDN) compatible
   format (true) or from linear PCM format (false). */
NOEXPORT struct SRTPAudioEncoder *RTPAudioEncoder_new(struct SRTPAudioEncoder * const p);

/* Delete the encoder */
void NOEXPORT RTPAudioEncoder_delete(struct SRTPAudioEncoder *pThis);

/* (Re)init to a codec. Creates the necessary codec.
   Returns -1 if the encoder cannot be created. Returns 0 in case of success. */
int NOEXPORT RTPAudioEncoder_reinit(struct SRTPAudioEncoder *pThis, struct CtrlPacket *pCPacket, struct rtp_header *pPacket, unsigned char *payload);

/* Consume nSamplesIn from *pData.
   Returns -1 if no encoder is available (permanent error) or the send callback returned
   -1. Returns >= 0 if an encoder is available. */
int NOEXPORT RTPAudioEncoder_Encode(struct SRTPAudioEncoder *pThis,
                           const __int16 * pData, size_t nSamplesIn, struct rtp_header *pPacket, unsigned char *payload);

unsigned long NOEXPORT RTPAudioEncoder_GetTimeStamp(const struct SRTPAudioEncoder *pThis);

int NOEXPORT RTPAudioEncoder_ChangeInParam(struct SRTPAudioEncoder *pThis, unsigned int inparam);

/* Get current statistic for the encoder. */
void RTPAudioEncoder_GetStat(struct StatPacket *sPacket, struct SRTPAudioEncoder *pThis); 

/*--- get current codec ---*/
enum e_Audio RTPAudioEncoder_GetCodec(struct SRTPAudioEncoder *pThis, unsigned int *flag);

size_t GetMaxOutputBytesPerRTPPacket(const struct SRTPAudioEncoder *pEnc);

#ifdef __cplusplus
}
#endif

#endif
