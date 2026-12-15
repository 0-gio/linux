#ifndef __IMPORT_H__
#define __IMPORT_H__


#if defined(__cplusplus)
extern "C" {
#endif

#ifndef USE_CODECS_IN_PCMROUTER
#include "rtpdef.h"
#include "CodecWrapper.h"
#endif

/* Control Packet Structure Decoder */
struct CtrlPacket
{
    unsigned char controlFlag;      // Control Packet: 1, Data Packet: 0
    unsigned char paytype;          // payloadtype --> return value encoder
    unsigned char is_outgoingcall;  // Decoder need: FaxToneDetection 
    unsigned char cng_only;         // Decoder need: plc der codecs oder des kernels verwenden
    enum e_Audio audio;             // codec type encoder
    size_t  msPerRTPPacket;         // ms per packet for encoder
    unsigned short samplerate;      // Decoder need: 8000 / 16000
    unsigned char stat_flag;        // 1: Anforderung eines Statistikpaketes 
    unsigned char fax_t38_flag;     // wenn t38, dann fax_t38_flag = 1
    unsigned bVAD:1;                // encoder need
    unsigned bCNG:1;                // encoder need
    unsigned g726_via_rfc3551:1;    // encoder
    unsigned is_clearmode:2;        // encoder is_clearmode
    unsigned int nVADThreshold;     // encoder need
};

/* Data Packet Structure */
struct DataPacket
{
    unsigned char controlFlag;    // Control Packet: 1, Data Packet: 0
    unsigned char fax_t38_flag;   // wenn t38, dann fax_t38_flag = 1
    struct rtp_header header;     // decoder +return value encoder
};

/* Statistikpaket für Encoder Werte */
struct StatPacket   
{
    unsigned char controlFlag;      // Encoder: 2 Statistikpaket
    size_t packetsVoice;			// Anzahl gesendeter RTP Pakete (mit kodierten Daten)
    size_t packetsCNG;				// Anzahl gesendeter CNG Pakete
    size_t packetsSilence;			// Anzahl Pakete Silence
    size_t octetsVoice;				// Gesamte Payloadlänge (mit kodierten Daten)
    size_t octetsCNG;				// Gesamte Payloadlänge (mit Comfort Noise Daten)
};


#if defined(__cplusplus)
}
#endif


#endif /* __IMPORT_H__ */
