/*--------------------------------------------------------------------------------*\
 * zur Zeit nur Dummy, damit Capi-Code die Symbole kennt 
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <linux/ar7wdt.h>
#include <linux/time.h>

#include <linux/version.h>

#include <linux/avm_debug.h>
#include <linux/codec_dsp.h>

#define MAX_DECODER 0
#define MAX_ENCODER 0
#define DSP_TO_MIPS_ADDR(a)             (a) 

#include "codec_memshared.h"
/*--- #define DEBUG_CODEC ---*/

#define DBG_ERR(args...) printk(args)

#if defined(DEBUG_CODEC)
#include "codectest.h"
#define DBG_TRC(args...) printk(args)
#define ASSERT(a)            if(!(a)) printk("assert(%s) %s:%u\n", #a,  __FILE__, __LINE__)
#else/*--- #if defined(DEBUG_CODEC) ---*/
#define DBG_TRC(args...)
#define ASSERT(a)
#endif/*--- #else ---*//*--- #if defined(DEBUG_CODEC) ---*/

#if 0
signed short Sample[] = {
       3121,  13303,  15692,   8889,  -3121, -13303, -15692,  -8889,   3121,  13303,  15692,   8889,  -3121, -13303, -15692,  -8889
};
unsigned char SampleG729[] = {
    0xd7,0xc1,0x01,0x81,0xb6,0x24,0x8f,0xd9,0x78,0xd6,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void smp_cpy(short *p, int smp_cnt) {
    static int idx;
    while (smp_cnt--) {
        *p++ = Sample[((idx++) % (sizeof(Sample) / sizeof(short)))];
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void g729_cpy(unsigned char *p, int smp_cnt) {
    static int idx;
    while (smp_cnt--) {
        *p++ = SampleG729[((idx++) % (sizeof(SampleG729) / sizeof(char)))];
    }
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _codec_priv {
    struct _codec_memshared *SharedMem;
    unsigned int encoder_mask;
    unsigned int decoder_mask;
#if defined(DEBUG_CODEC)
#if MAX_ENCODER > 0
    unsigned int encoder_ovr[MAX_ENCODER];
#endif/*--- #if MAX_ENCODER > 0 ---*/
#if MAX_DECODER > 0
    unsigned int decoder_ovr[MAX_DECODER];
#endif/*--- #if MAX_DECODER > 0 ---*/
#endif/*--- #if defined(DEBUG_CODEC) ---*/
} gCodecpriv;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void codec_setSharedMemStruct(void *SharedMem) {
    struct _codec_memshared *_SharedMem =  DSP_TO_MIPS_ADDR(SharedMem);
    if(_SharedMem->signature != CODEC_SIGNATURE()) {
        DBG_ERR("[codec_dsp]ERROR: incompatible Codec-DSP-Firmware: no support for codecs\n");
        return;
    }
    gCodecpriv.SharedMem = _SharedMem;
}
/*--------------------------------------------------------------------------------*\
 * ret: 0 ok - sonst Fehler 
 * OutLen muss auf die Anzahl der zu kopierenden Bytes gesetzt werden!
\*--------------------------------------------------------------------------------*/
int codec_dsp_encoder(void *handle, short *pIn, int *pSmpCnt, unsigned char *pOut, unsigned int *pOutLen) {
#if MAX_ENCODER > 0
    struct _encoderpipe *penc;
    unsigned int mh = (unsigned int)handle - 1;
#if defined(DEBUG_CODEC)
    unsigned int codecfill, samplefill, tmp_insmp = 0, tmp_outlen = 0;
#endif/*--- #if defined(DEBUG_CODEC) ---*/

    if(mh >= MAX_ENCODER) {
        return -1;
    }
    ASSERT(gCodecpriv.SharedMem != NULL);
    penc = &gCodecpriv.SharedMem->encpipe[mh];

#if defined(DEBUG_CODEC)
    samplefill = pipe_samplefill(&penc->in);
#endif/*--- #if defined(DEBUG_CODEC) ---*/
    /*--- erst auslesen, d.h. Platz schaffen! ---*/
    if(pOut) {
#if defined(DEBUG_CODEC)
        tmp_outlen = *pOutLen;
#endif/*--- #if defined(DEBUG_CODEC) ---*/
        *pOutLen = pipe_codecdequeue(&penc->out, pOut, *pOutLen);
    }
#if defined(DEBUG_CODEC)
    codecfill  = pipe_codecfill(&penc->out);
#endif/*--- #if defined(DEBUG_CODEC) ---*/
    if(pIn) {
        int SmpCnt = *pSmpCnt;
#if defined(DEBUG_CODEC)
        tmp_insmp  = SmpCnt;
#endif/*--- #if defined(DEBUG_CODEC) ---*/
/*--- f32lin_cpy(pIn, SmpCnt, mh); ---*/
        SmpCnt = pipe_sampleenqueue(&penc->in, pIn, SmpCnt);
        if(SmpCnt != *pSmpCnt) {
            *pSmpCnt = SmpCnt;
#if defined(DEBUG_CODEC)
            gCodecpriv.encoder_ovr[mh]++;
            if(gCodecpriv.encoder_ovr[mh] >= 100) { 
                DBG_ERR("[codec_dsp]pipe-encoder-ovr(%d): %d\n", mh, gCodecpriv.encoder_ovr[mh]);
                gCodecpriv.encoder_ovr[mh] = 0;
            }
#endif/*--- #if defined(DEBUG_CODEC) ---*/
        }
    }
    /*--- DBG_ERR("[codec_dsp]pipe-encoder(%d): in %d(%d)->%d  out %d(%d)->%d\n", mh, tmp_insmp, samplefill, pSmpCnt ? *pSmpCnt : 0, tmp_outlen, codecfill, pOutLen ? *pOutLen : 0); ---*/
#else/*--- #if MAX_ENCODER > 0 ---*/
    handle = handle, pIn = pIn, pSmpCnt = pSmpCnt, pOut = pOut, pOutLen = pOutLen;
    return -1;
#endif/*--- #else ---*//*--- #if MAX_ENCODER > 0 ---*/
    return 0;
}
EXPORT_SYMBOL(codec_dsp_encoder);
/*--------------------------------------------------------------------------------*\
 * ret: 0 ok - sonst Fehler 
 * pOutSmp muss auf die Anzahl der zu kopierenden Bytes gesetzt werden!
\*--------------------------------------------------------------------------------*/
int codec_dsp_decoder(void *handle, unsigned char *pIn, int *pInLen, short *pOut, int *pOutSmp) {
#if MAX_DECODER > 0 
    struct _decoderpipe *pdec;
    unsigned int mh = (unsigned int)handle - 1;
#if defined(DEBUG_CODEC)
    unsigned int codecfill, samplefill, tmp_inlen = 0, tmp_outsmp = 0;
#endif/*--- #if defined(DEBUG_CODEC) ---*/

    if(mh >= MAX_DECODER) {
        return -1;
    }
    ASSERT(gCodecpriv.SharedMem != NULL);
    pdec = &gCodecpriv.SharedMem->decpipe[mh];

#if defined(DEBUG_CODEC)
    samplefill = pipe_samplefill(&pdec->out);
#endif/*--- #if defined(DEBUG_CODEC) ---*/
    if(pOut) {
#if defined(DEBUG_CODEC)
        tmp_outsmp = *pOutSmp;
#endif/*--- #if defined(DEBUG_CODEC) ---*/
        *pOutSmp = pipe_sampledequeue(&pdec->out, pOut, *pOutSmp, 0);
    }
    if(pIn) {
        int InLen = *pInLen;
#if defined(DEBUG_CODEC)
        tmp_inlen = InLen;
#endif/*--- #if defined(DEBUG_CODEC) ---*/
/*--- f32g729_cpy(pIn, InLen, mh); ---*/
        InLen = pipe_codecenqueue(&pdec->in, pIn, InLen);
        if(InLen != *pInLen) {
            *pInLen = InLen;
#if defined(DEBUG_CODEC)
            gCodecpriv.decoder_ovr[mh]++;
            if(gCodecpriv.decoder_ovr[mh] >= 100) { 
                DBG_ERR("[codec_dsp]pipe-decoder-ovr(%d) %d\n", mh, gCodecpriv.decoder_ovr[mh]);
                gCodecpriv.decoder_ovr[mh] = 0;
            }
#endif/*--- #if defined(DEBUG_CODEC) ---*/
        }
    }
#if defined(DEBUG_CODEC)
    codecfill  = pipe_codecfill(&pdec->in);
#endif/*--- #if defined(DEBUG_CODEC) ---*/
    /*--- DBG_TRC("[codec_dsp]pipe-decoder(%d): in %d(%d)->%d  out %d(%d)->%d\n", mh, tmp_inlen, codecfill, pInLen ? *pInLen : 0, tmp_outsmp, samplefill, pOutSmp ? *pOutSmp : 0); ---*/
#else/*--- #if MAX_DECODER > 0  ---*/
    handle = handle, pIn = pIn, pInLen = pInLen, pOut = pOut, pOutSmp = pOutSmp;
    return -1;
#endif/*--- #if MAX_DECODER > 0  ---*/
    return 0;
}
EXPORT_SYMBOL(codec_dsp_decoder);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *codec_dsp_encoder_init(unsigned int AudioCodec) {
#if MAX_ENCODER > 0
    unsigned int i;
    if(gCodecpriv.SharedMem == NULL) {
        DBG_ERR("[codec_dsp]encoder_init(%d):no Shared Mem\n", AudioCodec);
        return NULL;
    }
    if((gCodecpriv.SharedMem->supported_encodermask & (1 << AudioCodec)) == 0){
        DBG_ERR("[codec_dsp]encoder_init(%d):no supported AudioCodec\n", AudioCodec);
        return NULL;
    }
    for(i = 0 ; i < MAX_ENCODER; i++) {
        if((gCodecpriv.encoder_mask & (1 << i)) == 0) {
            gCodecpriv.encoder_mask |= (1 << i);
            gCodecpriv.SharedMem->encpipe[i].AudioState = AudioCodec;
            DBG_TRC("[codec_dsp]encoder_init(%d): %d\n", AudioCodec, i);
            return (void *)(i+1);
        }
    }
#else
    AudioCodec = AudioCodec;
#endif/*--- #if MAX_ENCODER > 0 ---*/
    return NULL;
}
EXPORT_SYMBOL(codec_dsp_encoder_init);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *codec_dsp_decoder_init(unsigned int AudioCodec) {
#if MAX_DECODER > 0
    unsigned int i;
    if(gCodecpriv.SharedMem == NULL) {
        DBG_ERR("[codec_dsp]decoder_init(%d):no Shared Mem\n", AudioCodec);
        return NULL;
    }
    if((gCodecpriv.SharedMem->supported_decodermask & (1 << AudioCodec)) == 0){
        DBG_ERR("[codec_dsp]decoder_init(%d): no supported AudioCodec\n", AudioCodec);
        return NULL;
    }
    for(i = 0 ; i < MAX_DECODER; i++) {
        if((gCodecpriv.decoder_mask & (1 << i)) == 0) {
            gCodecpriv.decoder_mask |= (1 << i);
            gCodecpriv.SharedMem->decpipe[i].AudioState = AudioCodec;
            DBG_TRC("[codec_dsp]decoder_init(%d): %d\n", AudioCodec, i);
            return (void *)(i+1);
        }
    }
#else
    AudioCodec = AudioCodec;
#endif/*--- #if MAX_DECODER > 0 ---*/
    return NULL;
}
EXPORT_SYMBOL(codec_dsp_decoder_init);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void codec_dsp_encoder_exit(void *handle) {
#if MAX_ENCODER > 0
    unsigned int mh = (unsigned int)handle - 1;
    if(mh >= MAX_ENCODER) {
        return;
    }
    ASSERT(gCodecpriv.SharedMem != NULL);
    if(gCodecpriv.encoder_mask & (1 << mh)) {
        gCodecpriv.encoder_mask &= ~(1 << mh);
        gCodecpriv.SharedMem->encpipe[mh].AudioState = 0;
        DBG_TRC("[codec_dsp]encoder_exit: %d\n", mh);
    }
#else
    handle = handle;
#endif/*--- #if MAX_ENCODER > 0 ---*/
}
EXPORT_SYMBOL(codec_dsp_encoder_exit);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void codec_dsp_decoder_exit(void *handle) {
#if MAX_DECODER > 0
    unsigned int mh = (unsigned int)handle - 1;
    if(mh >= MAX_DECODER) {
        return;
    }
    ASSERT(gCodecpriv.SharedMem != NULL);
    if(gCodecpriv.decoder_mask & (1 << mh)) {
        gCodecpriv.decoder_mask &= ~(1 << mh);
        gCodecpriv.SharedMem->decpipe[mh].AudioState = 0;
        DBG_TRC("[codec_dsp]decoder_exit: %d\n", mh);
    }
#else
    handle = handle;
#endif/*--- #if MAX_DECODER > 0 ---*/
}
EXPORT_SYMBOL(codec_dsp_decoder_exit);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int codec_dsp_supported_encoder(void) {
    if(gCodecpriv.SharedMem == NULL) {
        return 0;
    }
    return gCodecpriv.SharedMem->supported_encodermask;
}
EXPORT_SYMBOL(codec_dsp_supported_encoder);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int codec_dsp_supported_decoder(void) {
    if(gCodecpriv.SharedMem == NULL) {
        return 0;
    }
    return gCodecpriv.SharedMem->supported_decodermask;
}
EXPORT_SYMBOL(codec_dsp_supported_decoder);
