/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * matrix for sample-convert: lin, lin16, pcm, pcm16, g729 
 * include up/downsampling with butterworth-filter (4-th order)
 * and equalizer
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/kernel.h>
#include <linux/string.h>
#endif/*--- #if defined(__KERNEL__) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

#include "basop.h"

/*--- #define DBG_EQ         STD_PRINTF ---*/
/*-------------------------------------------------------------------------------------*\
 * Wandelt 8 Bit PCM direkt in 16 Bit - kein revbyte Zugriff notwendig
\*-------------------------------------------------------------------------------------*/
const signed short pcmrouter_convpcm_8to16[256] = {
	  -5504,   5504,   -344,    344, -22016,  22016,  -1376,   1376,
	  -2752,   2752,    -88,     88, -11008,  11008,   -688,    688,
	  -7552,   7552,   -472,    472, -30208,  30208,  -1888,   1888,
	  -3776,   3776,   -216,    216, -15104,  15104,   -944,    944,
	  -4480,   4480,   -280,    280, -17920,  17920,  -1120,   1120,
	  -2240,   2240,    -24,     24,  -8960,   8960,   -560,    560,
	  -6528,   6528,   -408,    408, -26112,  26112,  -1632,   1632,
	  -3264,   3264,   -152,    152, -13056,  13056,   -816,    816,
	  -6016,   6016,   -376,    376, -24064,  24064,  -1504,   1504,
	  -3008,   3008,   -120,    120, -12032,  12032,   -752,    752,
	  -8064,   8064,   -504,    504, -32256,  32256,  -2016,   2016,
	  -4032,   4032,   -248,    248, -16128,  16128,  -1008,   1008,
	  -4992,   4992,   -312,    312, -19968,  19968,  -1248,   1248,
	  -2496,   2496,    -56,     56,  -9984,   9984,   -624,    624,
	  -7040,   7040,   -440,    440, -28160,  28160,  -1760,   1760,
	  -3520,   3520,   -184,    184, -14080,  14080,   -880,    880,
	  -5248,   5248,   -328,    328, -20992,  20992,  -1312,   1312,
	  -2624,   2624,    -72,     72, -10496,  10496,   -656,    656,
	  -7296,   7296,   -456,    456, -29184,  29184,  -1824,   1824,
	  -3648,   3648,   -200,    200, -14592,  14592,   -912,    912,
	  -4224,   4224,   -264,    264, -16896,  16896,  -1056,   1056,
	  -2112,   2112,     -8,      8,  -8448,   8448,   -528,    528,
	  -6272,   6272,   -392,    392, -25088,  25088,  -1568,   1568,
	  -3136,   3136,   -136,    136, -12544,  12544,   -784,    784,
	  -5760,   5760,   -360,    360, -23040,  23040,  -1440,   1440,
	  -2880,   2880,   -104,    104, -11520,  11520,   -720,    720,
	  -7808,   7808,   -488,    488, -31232,  31232,  -1952,   1952,
	  -3904,   3904,   -232,    232, -15616,  15616,   -976,    976,
	  -4736,   4736,   -296,    296, -18944,  18944,  -1184,   1184,
	  -2368,   2368,    -40,     40,  -9472,   9472,   -592,    592,
	  -6784,   6784,   -424,    424, -27136,  27136,  -1696,   1696,
	  -3392,   3392,   -168,    168, -13568,  13568,   -848,    848
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const unsigned char ALawSeg[128] = {
	0,	1,	2,	2,	3,	3,	3,	3,	4,	4,	4,	4,	4,	4,	4,	4,
	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,
	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,
	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const unsigned char revbyte[256] =
{
	0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0,
	0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
	0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8,
	0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
	0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4,
	0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
	0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec,
	0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
	0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2,
	0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
	0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea,
	0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
	0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6,
	0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
	0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee,
	0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
	0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1,
	0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
	0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9,
	0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
	0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5,
	0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
	0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed,
	0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
	0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3,
	0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
	0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb,
	0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
	0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7,
	0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
	0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef,
	0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};

#if defined(PCMROUTE_SUPPORT_16KHZ)
static short downsample(struct _smp_downupsample *pf, short smp1, short smp2);
static short upsample(struct _smp_downupsample *pf, short *smp);
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

#if defined(PCMROUTE_SUPPORT_G722_64)
static unsigned short _lin16_to_g722(struct _smp_convparam *param);
static unsigned short _lin16_to_i722(struct _smp_convparam *param);
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _linear_cpy(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        short *dst = (short *)param->dst;
        short *src = (short *)param->src;
        short *end;
        /*--- DBG_EQ(("%s eqtest %p %d\n", __func__, param->inst_eq, param->len)); ---*/
        end = dst + param->len / sizeof(short);
        while(dst < end) {
            *dst++ =  equalize_do(param->inst_eq, *src++);
        }
        equalize_norm(param->inst_eq);
        return param->len;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    memcpy(param->dst, param->src, param->len);
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short linear_cpy(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    if(param->inst_dectfilter) {
        param->src = (unsigned char *)dectfilter_lin(param->inst_dectfilter, (short *)param->src, param->len);
        if(param->dst == NULL) {
            return param->len;
        }
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    return _linear_cpy(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm_cpy(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        unsigned char *dst = param->dst;
        unsigned char *src = param->src;
        unsigned char *end;

        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        end = dst + param->len;
        while(dst < end) {
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, pcmrouter_convpcm_8to16[*src++]));
        }
        equalize_norm(param->inst_eq);
        return param->len;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    memcpy(param->dst, param->src, param->len);
    return param->len;
}
#if defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short g722_cpy(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        );
        param->len = LIN16KHZ_TRANSFER_SIZE;
        return _lin16_to_g722(param);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    /*--- memcpy(param->dst, param->src, param->len); ---*/
    {
		short *end;
		short *dst = (short *)param->dst;
		short *src = (short *)param->src;
		int nullcount = 0;
		end = dst + (param->len / (sizeof(short)));
		while(dst < end) {
			if (*src == 0) nullcount+=2;
			else nullcount = 0;
			if (nullcount > PCMROUTE_FILTER_G722_MAX_NULL_BYTES) {
				*dst++ = 0xFEFE;
				*dst++ = 0xFEFE;/*--- jedes 2. Wort ignorieren ---*/
				src+=2;
			} else {
				*dst++ = *src++;
				*dst++ = *src++;/*--- jedes 2. Wort ignorieren ---*/
			}
		}
    }
    return param->len;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short i722_cpy(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722);
        param->len = LIN16KHZ_TRANSFER_SIZE;
        return _lin16_to_i722(param);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    memcpy(param->dst, param->src, param->len);
    return param->len;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _lin_to_pcm(struct _smp_convparam *param){
    unsigned char *end;
    unsigned char *dst = param->dst;
    short *src         = (short *)param->src;
    assert((param->len == LIN_TRANSFER_SIZE) 
#if defined(PCMROUTE_SUPPORT_16KHZ)
            || (param->len == LIN16KHZ_TRANSFER_SIZE)
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
            );
    end = dst + (param->len / 2);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, *src++));
        }
        equalize_norm(param->inst_eq);
        return param->len / 2;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        short lin_smp   = *src++;
        *dst++ = pcm4ALaw(lin_smp);
    }
    return param->len / 2;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin_to_pcm(struct _smp_convparam *param){
    return _lin_to_pcm(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm_to_lin(struct _smp_convparam *param){
    short *dst         = (short *)param->dst;
    unsigned char *src = param->src;
    short *end;

    assert((param->len == PCM_TRANSFER_SIZE) 
#if defined(PCMROUTE_SUPPORT_16KHZ)
            || (param->len == PCM16KHZ_TRANSFER_SIZE)
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
            );
    end = dst + param->len * (2 / sizeof(short));
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            *dst++ =  equalize_do(param->inst_eq, pcmrouter_convpcm_8to16[*src++]);
        }
        equalize_norm(param->inst_eq);
        return param->len * 2;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        *dst++ = pcmrouter_convpcm_8to16[*src++];
    }
    return param->len * 2;
}
#if defined(PCMROUTE_SUPPORT_16KHZ)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _lin_to_lin16(struct _smp_convparam *param){
    /*--- primitiv verdoppelt - verbesserungswuerdig ! ---*/
    short *dst = (short *)param->dst;
    short *src = (short *)param->src;
    short *end;

    assert(param->len == LIN_TRANSFER_SIZE);
    end = dst + param->len * (2 / sizeof(short));

    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            short lin_smp1   = *src++;
            short lin_smp2   = upsample(&param->filter, &lin_smp1);
            *dst++ =  equalize_do(param->inst_eq, lin_smp1);
            *dst++ =  equalize_do(param->inst_eq, lin_smp2);
        }
        equalize_norm(param->inst_eq);
        return param->len * 2;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        dst[0] = *src++;
        dst[1] = upsample(&param->filter, dst);
        dst += 2;
    }
    return param->len * 2;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin_to_lin16(struct _smp_convparam *param){
    return _lin_to_lin16(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _lin_to_pcm16(struct _smp_convparam *param){
    /*--- primitiv verdoppelt - verbesserungswuerdig !? ---*/
    unsigned char *dst  = param->dst;
    short *src          = (short *)param->src;
    unsigned char *end;

    assert(param->len == LIN_TRANSFER_SIZE);
    end = dst + param->len;
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            short lin_smp1   = *src++;
            short lin_smp2   = upsample(&param->filter, &lin_smp1);
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, lin_smp1));
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, lin_smp2));
        }
        equalize_norm(param->inst_eq);
        return param->len;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        short lin_smp1   = *src++;
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
        *dst++  = pcm4ALaw(lin_smp1);
        *dst++  = pcm4ALaw(lin_smp2);
    }
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin_to_pcm16(struct _smp_convparam *param){
    return _lin_to_pcm16(param);
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm_to_lin16(struct _smp_convparam *param){
    /*--- primitiv verdoppelt - verbesserungswuerdig ! ---*/
    short *dst          = (short *)param->dst;
    unsigned char *src  = param->src;
    short *end;

    assert(param->len == PCM_TRANSFER_SIZE);
    /*--- CA_PRINTF("<PCM->LIN16: %d>", param->len);  ---*/
    end = dst + param->len * (4 / sizeof(short));
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
            short lin_smp2   = upsample(&param->filter, &lin_smp1);
            *dst++ =  equalize_do(param->inst_eq, lin_smp1);
            *dst++ =  equalize_do(param->inst_eq, lin_smp2);
        }
        equalize_norm(param->inst_eq);
        return param->len * 4;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
        *dst++  = lin_smp1;
        *dst++  = lin_smp2;
    }
    return param->len * 4;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm_to_pcm16(struct _smp_convparam *param){
    /*--- primitiv verdoppelt - verbesserungswuerdig ! ---*/
    unsigned char *dst  = param->dst;
    unsigned char *src  = param->src;
    unsigned char *end;

    assert(param->len == PCM_TRANSFER_SIZE);
    end = dst + param->len * 2;
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        while(dst < end) {
            short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
            short lin_smp2   = upsample(&param->filter, &lin_smp1);
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, lin_smp1));
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, lin_smp2));
        }
        equalize_norm(param->inst_eq);
        return param->len * 2;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
        *dst++ =  pcm4ALaw(lin_smp1);
        *dst++ =  pcm4ALaw(lin_smp2);
    }
    return param->len * 2;
}
/*--------------------------------------------------------------------------------*\
    http://www.musicdsp.org/showArchiveComment.php?ArchiveID=214
    Fast Downsampling With Antialiasing
\*--------------------------------------------------------------------------------*/
inline short fast_downsample(short in1, short in2, short *filter_state) {
    sint32 out_smp;
    out_smp       = (((sint32)*filter_state + (sint32)in1) >> 1);
    *filter_state = (short)(out_smp + (sint32)in2) >> 1;        
    return (short)out_smp;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _lin16_to_lin(struct _smp_convparam *param){
    /*--- primitiv linear interpolieren - verbesserungswuerdig ! ---*/
    short *dst = (short *)param->dst;
    short *src = (short *)param->src;
    short *end;

    assert(param->len == LIN16KHZ_TRANSFER_SIZE);
    end = dst + param->len / sizeof(short) / 2;
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = *src++;
        short lin_smp2   = *src++;
        short dst_smp = downsample(&param->filter, lin_smp1, lin_smp2);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            *dst++ =  equalize_do(param->inst_eq, dst_smp);
            continue;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
       *dst++            = dst_smp; 
       /*--- printf("[%02d]%p: %d %d = %d(%d, %p)\n", idx++, param->src, lin_smp1, lin_smp2, dst_smp, filter_state, &filter_state); ---*/
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len / 2;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin16_to_lin(struct _smp_convparam *param){
    return _lin16_to_lin(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned short _lin16_to_pcm(struct _smp_convparam *param){
    /*--- primitiv linear interpolieren - verbesserungswuerdig ! ---*/
    unsigned char *dst   = param->dst;
    short *src           = (short *)param->src;
    unsigned char *end;

    assert(param->len == LIN16KHZ_TRANSFER_SIZE);
    end = dst + param->len / 4;
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = *src++;
        short lin_smp2   = *src++;
        short dst_smp = downsample(&param->filter, lin_smp1, lin_smp2);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, dst_smp));
            continue;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
       *dst++            = pcm4ALaw(dst_smp); 
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len / 4;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin16_to_pcm(struct _smp_convparam *param){
    return _lin16_to_pcm(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm16_to_lin(struct _smp_convparam *param){
    short *dst           = (short *)param->dst;
    unsigned char *src   = param->src;
    short *end;

    assert(param->len == PCM16KHZ_TRANSFER_SIZE);
    end = dst + param->len / sizeof(short);
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = pcmrouter_convpcm_8to16[*src++];
        short dst_smp    = downsample(&param->filter, lin_smp1, lin_smp2);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            *dst++ =  equalize_do(param->inst_eq, dst_smp);
            continue;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
       *dst++            = dst_smp; 
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcm16_to_pcm(struct _smp_convparam *param){
    unsigned char *dst   = param->dst;
    unsigned char *src   = param->src;
    unsigned char *end;
    assert(param->len == PCM16KHZ_TRANSFER_SIZE);
    end = dst + param->len / 2;
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = pcmrouter_convpcm_8to16[*src++];
        short dst_smp    = downsample(&param->filter, lin_smp1, lin_smp2);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            *dst++ =  pcm4ALaw(equalize_do(param->inst_eq, dst_smp));
            continue;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
       *dst++            = pcm4ALaw(dst_smp); 
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len / 2;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#if !defined(TESTG722)
/*--------------------------------------------------------------------------------*\
    Adder - Bedingung: QuellParameter == ZielParameter
\*--------------------------------------------------------------------------------*/
unsigned short pcm_addbuffer(short *dst, short *add1, short *add2, uint32 CodecParam, void *eqinst
#if !defined(PCMROUTE_SUPPORT_EQUALIZE)
        __attribute__((unused))
#endif/*--- #if !defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        ) {
    unsigned short len;
    unsigned char pcm;
    sint32 acc;

    len = pcmroute_getlenbycodecparam(CodecParam, &pcm, NULL);
    if(pcm) {
        unsigned char *add1_8 = (unsigned char *)add1;
        unsigned char *add2_8 = (unsigned char *)add2;
        unsigned char *dst_8 = (unsigned char *)dst;
        unsigned char *end;
        end  = dst_8 + len;
        while(end > dst_8) {
            acc = add(pcmrouter_convpcm_8to16[*add1_8++], pcmrouter_convpcm_8to16[*add2_8++]);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
            if(eqinst) {
                *dst_8++ =  pcm4ALaw(equalize_do(eqinst, acc));
                continue;
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
            *dst_8++ = pcm4ALaw(acc);
        }
    } else {
        short *end;
        end   = dst + len / sizeof(short);
        while(end > dst) {
            acc    = (add((*add1++), (*add2++)));
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
            if(eqinst) {
                *dst++ =  equalize_do(eqinst, acc);
                continue;
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
            *dst++ = acc;
        }
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(eqinst) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(eqinst);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return len;
}
#endif/*--- #if !defined(TESTG722) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
static unsigned short _lin_to_g722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    unsigned char *end;
    unsigned char *dst = param->dst;
    short *src         = (short *)param->src;
    assert(param->len == LIN_TRANSFER_SIZE);
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len);
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = *src++;
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[0 ^ G722_ENDIAN_OFFSET] = dst[2 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);

        lin_smp1  = *src++;
        lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[1 ^ G722_ENDIAN_OFFSET] = dst[3 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);
        dst += 4;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s eqtest\n", __func__)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin_to_g722(struct _smp_convparam *param){
    return _lin_to_g722(param);
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
unsigned short pcm_to_g722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    unsigned char *end;
    unsigned char *dst = param->dst;
    unsigned char *src = param->src;
    assert(param->len == PCM_TRANSFER_SIZE);
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len * 2);
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1=  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[0 ^ G722_ENDIAN_OFFSET] = dst[2 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);

        lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[1 ^ G722_ENDIAN_OFFSET] = dst[3 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);
        dst += 4;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s:%p eqtest\n", __func__, param->inst_eq)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len * 2;
}

/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
static unsigned short _lin16_to_g722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    unsigned char *end;
    unsigned char *dst = param->dst;
    short *src         = (short *)param->src;
    assert(param->len == LIN16KHZ_TRANSFER_SIZE);
    /*--- DBG_ERR(("lin16_to_g722[%p]:%d\n", param->inst_g722, param->len)); ---*/
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len / 2);
    while(dst < end) {
        short lin_smp1   = *src++;
        short lin_smp2   = *src++;
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[0 ^ G722_ENDIAN_OFFSET] = dst[2 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);

        lin_smp1   = *src++;
        lin_smp2   = *src++;
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[1 ^ G722_ENDIAN_OFFSET] = dst[3 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);
        dst += 4;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s:%p eqtest\n", __func__, param->inst_eq)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len / 2;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin16_to_g722(struct _smp_convparam *param){
    return _lin16_to_g722(param);
}
/*--------------------------------------------------------------------------------*\
 * Achtung - kein echter G722-Datenstrom (jedes ungerade Byte nicht beachten!)
\*--------------------------------------------------------------------------------*/
unsigned short pcm16_to_g722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    unsigned char *end;
    unsigned char *dst = param->dst;
    unsigned char *src = param->src;
    assert(param->len == PCM16KHZ_TRANSFER_SIZE);
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len);
    while(dst < end) {
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = pcmrouter_convpcm_8to16[*src++];
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[0 ^ G722_ENDIAN_OFFSET] = dst[2 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);

        lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        lin_smp2   = pcmrouter_convpcm_8to16[*src++];
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        dst[1 ^ G722_ENDIAN_OFFSET] = dst[3 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);
        dst += 4;
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        /*--- DBG_EQ(("%s:%p eqtest\n", __func__, param->inst_eq)); ---*/
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len;
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
 * Hier wird auch der DECT-Filter - falls aktiv aufgerufen
\*--------------------------------------------------------------------------------*/
unsigned short g722_to_lin16(struct _smp_convparam *param){
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                       );

    /*--- DBG_EQ(("g722_to_lin16: s:%p d:%p g:%p e:%p \n", param->src, param->dst, param->inst_g722, param->inst_eq)); ---*/
    param->len = LIN16KHZ_TRANSFER_SIZE;
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    if(param->dst == NULL) {
        return param->len;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    return _linear_cpy(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short g722_to_pcm16(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        );
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _lin_to_pcm(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short g722_to_lin(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        );
    param->len = LIN16KHZ_TRANSFER_SIZE;
    /*--- DBG_EQ(("g722_to_lin: s:%p d:%p g:%p e:%p \n", param->src, param->dst, param->inst_g722, param->inst_eq)); ---*/
    return _lin16_to_lin(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short g722_to_pcm(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        );
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _lin16_to_pcm(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short g722_to_i722(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        param->src = (unsigned char *)g722_decode_lin16(param->src, param->len, param->inst_g722, 
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                                                        param->inst_dectfilter
#else/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        NULL
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                                        );
        param->len = LIN16KHZ_TRANSFER_SIZE;
        return _lin16_to_i722(param);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    {
    short *end;
    short *dst = (short *)param->dst;
    unsigned char *src = param->src;
    int nullcount = 0;
    assert(param->len == LIN_TRANSFER_SIZE);
    /*--- DBG_ERR(("g722_to_i722:%d\n", param->len)); ---*/
    end = dst + (param->len / (sizeof(short)));
    while(dst < end) {
    	if ((src[0] == 0) && (src[1] == 0)) nullcount+=2;
    	else nullcount = 0;
    	if (nullcount > PCMROUTE_FILTER_G722_MAX_NULL_BYTES) {
        	*dst++ = -848; /* entspricht 0xFE */
        	*dst++ = -848; /* entspricht 0xFE */
			src+=4;
    	} else {
        	*dst++ = pcmrouter_convpcm_8to16[*src++];
        	*dst++ = pcmrouter_convpcm_8to16[*src++];
        	src += 2;   /*--- jedes 2. Wort ignorieren ---*/
		}
    }
    }
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short i722_to_g722(struct _smp_convparam *param){
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722);
        param->len = LIN16KHZ_TRANSFER_SIZE;
        return _lin16_to_g722(param);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    {
    unsigned char *end;
    unsigned char *dst = param->dst;
    short *src = (short *)param->src;
    assert(param->len == LIN_TRANSFER_SIZE);
    /*--- DBG_ERR(("i722_to_g722:%d\n", param->len)); ---*/
    end = dst + (param->len);
    while(dst < end) {
        dst[0] = dst[2] = pcm4ALaw(*src++);
        dst[1] = dst[3] = pcm4ALaw(*src++);
        dst += 4;
    }
    return param->len;
    }
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes werden fuer FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
static unsigned short _lin16_to_i722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    short *end;
    short *dst  = (short *)param->dst;
    short *src  = (short *)param->src;
    assert(param->len == LIN16KHZ_TRANSFER_SIZE);
    /*--- DBG_ERR(("lin16_to_i722:%d %p\n", param->len, src)); ---*/
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len / 2 / sizeof(short));
    while(dst < end) {
        unsigned char result;
        short lin_smp1   = *src++;
        short lin_smp2   = *src++;
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        result = (unsigned char)((ih << 6) + il);
        *dst++ = pcmrouter_convpcm_8to16[result];
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len / 2;
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes werden fuer FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
unsigned short lin16_to_i722(struct _smp_convparam *param){
    return _lin16_to_i722(param);
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes werden fuer FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
unsigned short pcm16_to_i722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    short *end;
    short *dst  = (short *)param->dst;
    unsigned char *src  = param->src;
    assert(param->len == PCM16KHZ_TRANSFER_SIZE);
    DBG_ERR(("pcm16_to_i722:%d\n", param->len));
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len / sizeof(short));
    while(dst < end) {
        unsigned char result;
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = pcmrouter_convpcm_8to16[*src++];
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        result = (unsigned char)((ih << 6) + il);
        *dst++ = pcmrouter_convpcm_8to16[result];
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len;
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes werden fuer FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
static unsigned short _lin_to_i722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    short *end;
    short *dst  = (short *)param->dst;
    short *src  = (short *)param->src;
    assert(param->len == LIN_TRANSFER_SIZE);
    /*--- DBG_ERR(("lin_to_i722:%d\n", param->len)); ---*/
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len / sizeof(short));
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
            /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        unsigned char result;
        short lin_smp1   = *src++;
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        result = (unsigned char)((ih << 6) + il);
        *dst++ = pcmrouter_convpcm_8to16[result];
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short lin_to_i722(struct _smp_convparam *param){
    return _lin_to_i722(param);
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes werden fuer FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
unsigned short pcm_to_i722(struct _smp_convparam *param){
    signed short          xl, il;
    signed short          xh, ih;
    short *end;
    short *dst  = (short *)param->dst;
    unsigned char *src  = param->src;
    assert(param->len == PCM_TRANSFER_SIZE);
    /*--- DBG_ERR(("pcm_to_i722:%d\n", param->len)); ---*/
#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    end = dst + (param->len * 2 / sizeof(short));
    if(param->use_saved) {
        if((param->use_saved & USE_SAVED_MASK) != 0) {
        /*--- das ist schon der 2. Filterdurchlauf: Parameter aus saved nutzen ---*/
            memcpy(&param->filter, &param->saved, sizeof(struct _smp_downupsample));
        }
        param->use_saved++;
    }
    while(dst < end) {
        unsigned char result;
        short lin_smp1   = pcmrouter_convpcm_8to16[*src++];
        short lin_smp2   = upsample(&param->filter, &lin_smp1);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        if(param->inst_eq) {
            lin_smp1 =  equalize_do(param->inst_eq, lin_smp1);
            lin_smp2 =  equalize_do(param->inst_eq, lin_smp2);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(lin_smp2, lin_smp1, &xl, &xh, param->inst_g722);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, param->inst_g722);
        ih = g722_hsbcod(xh, param->inst_g722);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
        result = (unsigned char)((ih << 6) + il);
        *dst++ = pcmrouter_convpcm_8to16[result];
    }
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    if(param->inst_eq) {
        equalize_norm(param->inst_eq);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    return param->len * 2;
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes sind vom FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
unsigned short i722_to_lin16(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722); 
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _linear_cpy(param);
}
/*--------------------------------------------------------------------------------*\
 * Achtung! kein echter G722-Bytestrom die Bytes sind vom FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
unsigned short i722_to_pcm16(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722);
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _lin_to_pcm(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short i722_to_lin(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722);
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _lin16_to_lin(param);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short i722_to_pcm(struct _smp_convparam *param){

#if !defined(NDEBUG)
    if(param->inst_g722 == NULL) {
        assert(param->inst_g722 != NULL);
        return 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    param->src = (unsigned char *)i722_decode_lin16((short *)param->src, param->len, param->inst_g722);
    param->len = LIN16KHZ_TRANSFER_SIZE;
    return _lin16_to_pcm(param);
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/

#if defined(PCMROUTE_SUPPORT_16KHZ)
/*--------------------------------------------------------------------------------*\
 *Generated by:   http://www-users.cs.york.ac.uk/~fisher/mkfilter

    Summary
    You specified the following parameters:

          filtertype 	= 	Butterworth
          passtype 	    = 	Lowpass
          order 	    = 	4
          samplerate 	= 	16000
          corner1 	    = 	3500 
y[n] = (  1 * x[n- 4])
     + (  4 * x[n- 3])
     + (  6 * x[n- 2])
     + (  4 * x[n- 1])
     + (  1 * x[n- 0])

     + ( -0.0223681543 * y[n- 4])
     + (  0.1069446609 * y[n- 3])
     + ( -0.5615167033 * y[n- 2])
     + (  0.4883976841 * y[n- 1])

\*--------------------------------------------------------------------------------*/
#define FRACTION_SHIFT32     13
#include "math_fixplc.h"

/*--- #define GAIN   (real)(1.618544453e+01 * 2.2) ---*/
#define GAIN   (real)(16 * 2)       /*--- Skalierung bei hohen Pegeln notwendig ---*/

/*--- #define GAIN_UP   (real)(8) ---*/
#define GAIN_UP   (real)(8 * 1.2)
/*--- #define GAIN   (real)(16) ---*/

#define CONST_C0   CONST(-0.0223681543)
#define CONST_C1   CONST( 0.1069446609)
#define CONST_C2   CONST(-0.5615167033)
#define CONST_C3   CONST( 0.4883976841)

/*--------------------------------------------------------------------------------*\
 * last_in-Wert extra als Parameter: falls wie beim Upscale Konstante 0
 * -> inline Funktion optimiert unoetige Aufrufe weg
        pf->xv[0] = pf->xv[1]; pf->xv[1] = pf->xv[2]; pf->xv[2] = pf->xv[3];
        pf->xv[3] = pf->in;
        pf->in    = LONG_TO_REAL(get_sample()) / GAIN;
        pf->yv[0] = pf->yv[1]; pf->yv[1] = pf->yv[2]; pf->yv[2] = pf->yv[3];

        pf->yv[3] = pf->out; 
        pf->out   =   (pf->xv[0] + pf->in) + 4 * (pf->xv[1] + pf->xv[3]) + 6 * pf->xv[2]
                    + ( CONST_C0 * pf->yv[0]) + ( CONST_C1 * pf->yv[1])
                    + ( CONST_C2 * pf->yv[2]) + ( CONST_C3 * pf->yv[3]);
\*--------------------------------------------------------------------------------*/
#define IDX_P(idx, offset)  (((idx) + (offset)) & (NZEROS -1))
static inline sint32 CALC_SAMPLE(struct _smp_downupsample *pf, short sample, real last_in, int gain) {
        sint32 acc;
        register real var1, var2, var3;
        pf->xv[IDX_P(pf->idx, 3)] = last_in;
        pf->yv[IDX_P(pf->idx, 3)] = pf->out;
        pf->in  = LONG_TO_REAL(sample) / gain;
        var1    = ADD(pf->xv[IDX_P(pf->idx, 0)], pf->in);
        var2    = MUL_LR(ADD(pf->xv[IDX_P(pf->idx, 1)], last_in), 4);
        var3    = MUL_LR(pf->xv[IDX_P(pf->idx, 2)], 6);
        pf->out = ADD3(var1, var2, var3);
        var1    = MUL(pf->yv[IDX_P(pf->idx, 0)], CONST_C0);
        var2    = MUL(pf->yv[IDX_P(pf->idx, 1)], CONST_C1);
        pf->out = ADD3(pf->out, var1, var2);
        var1    = MUL(pf->yv[IDX_P(pf->idx, 2)], CONST_C2);
        var2    = MUL(pf->yv[IDX_P(pf->idx, 3)], CONST_C3);
        pf->out = ADD3(pf->out, var1, var2);
        pf->idx++; 
#if defined(RESAMPLE_TEST)
        {
        sint32 acc = CONVERT_TOSAMPLE(pf->out);
        if(acc > 32767 || acc < -32768){
            printf("<overflow: %d>", acc);
        }
        }
#endif/*--- #if defined(RESAMPLE_TEST) ---*/
        acc = CONVERT_TOSAMPLE(pf->out);
        if(acc > 32767 ){
            acc = 32767;
        } else if( acc < -32768) {
            acc = -32768;
        }
        return acc;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static short downsample(struct _smp_downupsample *pf, short smp1, short smp2) {
    smp1 = CALC_SAMPLE(pf, smp1, pf->in, GAIN);
    smp2 = CALC_SAMPLE(pf, smp2, pf->in, GAIN);
    return fast_downsample(smp1, smp2, &pf->filter_state);
}
/*--------------------------------------------------------------------------------*\
 * ret: smp2 
 * *smp: 8 KHz-Sample + Output fuer Sample 1
\*--------------------------------------------------------------------------------*/
static short upsample(struct _smp_downupsample *pf, short *smp) {
    *smp = CALC_SAMPLE(pf, *smp, 0, GAIN_UP);
    return CALC_SAMPLE(pf, 0, pf->in, GAIN_UP);
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

#if defined(RESAMPLE_TEST)
#include <stdio.h>
#include <sys/time.h>
/*--------------------------------------------------------------------------------*\
 * time in msec
\*--------------------------------------------------------------------------------*/
char *human_time(char *buf, double time) {
    if(time < 1e-6) {
        sprintf(buf, "%lf psec", time * 1e9);
    } else if(time < 1e-3) {
        sprintf(buf, "%lf nsec", time * 1e6);
    } else if(time < 1e-0) {
        sprintf(buf, "%lf usec", time * 1e3);
    } else if(time < 1e3) {
        sprintf(buf, "%lf msec", time * 1e0);
    } else {
        sprintf(buf, "%lf sec", time / 1e3);
    }
    return buf;
}
/*--------------------------------------------------------------------------------*\
 * One pole, one zero LP
 * http:/www.musicdsp.org
 * CAPITERM:
fCut 	= 3000
fSampling = 16000

w = 2.0 * fSampling;
fCut = fCut * 2.0 * PI;
Norm = 1.0 / (fCut + w);
b1 = (w - fCut) * Norm;
a0 = a1 = fCut * Norm;

Scal = 65536
a0 * Scal 
b1 * Scal

Where
out[n] = in[n]*a0 + in[n-1]*a1 + out[n-1]*b1;
\*--------------------------------------------------------------------------------*/
/*--- CutOff: 3,4 KHz bei 16 KHz ---*/
#define INT_A0  13118
#define INT_B1  6531

/*--- CutOff: 3 KHz bei 16 KHz ---*/
/*--- #define INT_A0  12146 ---*/
/*--- #define INT_B1  8474 ---*/

#define INT_A1  INT_A0
#define INT_SCALE    8
#define LAST_SCALE   7

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline short fast_tf_filter(short in, short *last_in, short *last_out) {
    /*--- out[n] = in[n] * INT_A0 + in[n-1]* INT_A1 + out[n-1] * INT_B1; ---*/
    sint32 out   = ((((sint32)in * INT_A0) >> INT_SCALE) + (((sint32)*last_in * INT_A1) >> INT_SCALE) + (((sint32)*last_out * INT_B1) >> INT_SCALE)) >> LAST_SCALE;
    *last_in  = in;
    *last_out = (short)out;
    return (short)out;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int testdownsample(char *infile, char *outfile) {
    long tta, tte, smp_cnt, gsmp_cnt = 0, i;
    struct timeval ta, te;
    FILE *fr, *fw_d;
    struct _smp_downupsample filter;
    short in[128], out[128];

    fr = fopen(infile, "rb");
    if(fr == NULL) {
        return 1;
    }
    memset(&filter, 0, sizeof(filter));
    fw_d  = fopen(outfile, "wb");
    gettimeofday(&ta, NULL);  
    gsmp_cnt = 0;
    tta = (ta.tv_sec * 1000) + ta.tv_usec / 1000;
    for(;;) {
        smp_cnt = fread(in, 2, sizeof(in) / 2, fr);
        if(smp_cnt == 0) {
            break;
        }
        gsmp_cnt += smp_cnt;
        for(i = 0; i < smp_cnt; i+=2) {
            out[i/2] = downsample(&filter, in[i], in[i+1]);
        }
        if(fw_d)fwrite(out, 2, sizeof(out) / 4, fw_d);
    }
    gettimeofday(&te, NULL);  
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("Downsample(%s): %ld time %ld msec - %s per sample\n", outfile, gsmp_cnt, tte - tta, human_time((char *)in, (double)(tte - tta) / (double)(gsmp_cnt + 1)));
    fclose(fr);
    if(fw_d) fclose(fw_d);
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int testupsample(char *infile, char *outfile) {
    long tta, tte, smp_cnt, gsmp_cnt = 0, i;
    struct timeval ta, te;
    FILE *fr, *fw_u;
    struct _smp_downupsample filter;
    short in[128], out[128];

    /*--- UpSamplen ---*/
    fr  = fopen(infile, "rb");
    if((fr == NULL)) {
        return 1;
    }
    fw_u  = fopen(outfile, "wb");
    memset(&filter, 0, sizeof(filter));
    gettimeofday(&ta, NULL);  
    gsmp_cnt = 0;
    tta = (ta.tv_sec * 1000) + ta.tv_usec / 1000;
    for(;;) {
        smp_cnt = fread(in, 2, sizeof(in) / 4, fr);
        if(smp_cnt == 0) {
            break;
        }
        gsmp_cnt += smp_cnt;
        for(i = 0; i < smp_cnt; i++) {
            out[i*2] = in[i];
            out[(i*2)+1] = upsample(&filter, &out[i*2]);
        }
        if(fw_u)fwrite(out, 2, sizeof(out) / 2, fw_u);
    }
    gettimeofday(&te, NULL);  
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("UpSample(%s): %ld time %ld msec - %s per sample\n", outfile, gsmp_cnt, tte - tta, human_time((char *)in, (double)(tte - tta) / (double)(gsmp_cnt + 1)));
    fclose(fr);
    if(fw_u) fclose(fw_u);
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int pcmtolin(char *infile, char *outfile) {
    long smp_cnt, i;
    FILE *fr, *fw_l;
    short out[128];
    unsigned char pcm[128];
    /*--- PCM to Linear ---*/
    fr = fopen(infile, "rb");
    if(fr == NULL) {
        return 1;
    }
    fw_l = fopen(outfile, "wb");
    if(fw_l == NULL) {
        return 1;
    }
    for(;;) {
        smp_cnt  = fread(pcm, 1, sizeof(pcm), fr);
        if(smp_cnt == 0) {
            break;
        }
        for(i = 0; i < smp_cnt; i++) {
            out[i] = pcmrouter_convpcm_8to16[pcm[i]];
        }
        fwrite(out, 2, sizeof(out) / 2, fw_l);
    }
    fclose(fw_l);
    return 0;
}
/*--------------------------------------------------------------------------------*\
gcc pcmroute_smpconv.c -Wall -DMAINTEST -DPCMROUTE_SUPPORT_16KHZ -DRESAMPLE_TEST -Wall -ggdb -O0 -o resample
 Erst TP-Filter - dann Downsampling, anschliessend wieder UpSampling
 mit MOS-Tester: resample_out_ref.pcm mit resample_out.pcm vergleichbar
\*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]){
    int downupmode = 1;
    char *infile  = NULL;
    char *outfile = NULL;
    int idx = 1, err = 0;
    argc--;
    while(argc && (err == 0)) {
        char *p = argv[idx];
        /*--- printf("argv[%d]=%s\n", idx, argv[idx]); ---*/
        switch(*p) {
            case '-':
                if((*(p+1)) == 'u') { 
                    downupmode = 0;
                } else if((*(p+1)) == 'd') {
                    downupmode = 1;
                } else {
                    err = 1;
                }
                break;
            default:
                if(infile == NULL) {
                    infile = p;
                } else if(outfile == NULL) {
                    outfile = p;
                } else {
                    err = 1;
                }
                break;
        }
        argc--;
        idx++;
    }
    if(err || infile == NULL) {
        printf("resample 16 KHz down and up:  %s [-d] <16khz.pcm> - Output: resample-files\n", argv[0]);
        printf("resample 8 KHz up and down:  %s -u <8Khz.pcm> - Output: resample-files\n", argv[0]);
        printf("convert avm-pcm to lin: %s <avmpcm.cut> <lin.pcm>\n", argv[0]);
        return 0;
    }
    if(infile && outfile) {
        /*--- PCM to Linear ---*/
        printf("%s:convert pcm '%s' to linear '%s'\n", argv[0], infile, outfile);
        return pcmtolin(infile, outfile);
    }
    if(downupmode == 1) {
        /*--- DownSamplen + UpSample ---*/
#define DOWN16SAMPLE_FILE  "resample16_down.pcm"
#define UP16SAMPLE_FILE  "resample16_up.pcm"
        printf("%s:resample 16 KHz '%s' to 8 kHz '%s' and up to '%s'\n", argv[0], infile, DOWN16SAMPLE_FILE, UP16SAMPLE_FILE);
        testdownsample(infile, DOWN16SAMPLE_FILE  );
        testupsample(DOWN16SAMPLE_FILE, UP16SAMPLE_FILE);
    } else {
        /*--- UpSamplen + DownSample ---*/
#define DOWN8SAMPLE_FILE  "resample8_down.pcm"
#define UP8SAMPLE_FILE  "resample8_up.pcm"
        printf("%s:resample 8 KHz '%s' to 16 kHz '%s' and down to '%s'\n", argv[0], infile, UP8SAMPLE_FILE, DOWN8SAMPLE_FILE);
        testupsample(infile, UP8SAMPLE_FILE);
        testdownsample(UP8SAMPLE_FILE, DOWN8SAMPLE_FILE);
    }
    return 0;
}
#endif/*--- #if defined(RESAMPLE_TEST) ---*/
