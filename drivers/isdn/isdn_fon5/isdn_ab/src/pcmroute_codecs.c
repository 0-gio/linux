/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
\*--------------------------------------------------------------------------------*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

#if !defined(NDEBUG)
#define DEBUG_PCMROUTE_CODECS
#endif/*--- #if !defined(NDEBUG) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS) 
#if defined(DEBUG_PCMROUTE_CODECS)
#define DBG_TRC     DBG_ERR
#else/*--- #if defined(DEBUG_PCMROUTE_CODECS) ---*/
#define DBG_TRC(arg)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_CODECS) ---*/

#define lcompare(new, old, a) DBG_TRC(("[%s]%s:0x%x 0x%x\n", __func__, #a, (new)->a, (old)->a)); if((new)->a != (old)->a) return 1;

static unsigned int gCodec_postprocess_mask;

/*--- #define NO_G722_TRANSP_DECODER ---*/
/*--- #define NO_G722_TRANSP_ENCODER ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int compare_codec_param(struct _capicodec_openparam *new, struct _capicodec_openparam *old) {
    lcompare(new, old, FromSrc_MaxInDataSize);
    lcompare(new, old, FromSrc_MaxOutDataSize);
    lcompare(new, old, FromSrc_InSlotParam);
    lcompare(new, old, FromSrc_OutSlotParam);
    lcompare(new, old, ToSink_MaxInDataSize);
    lcompare(new, old, ToSink_MaxOutDataSize);
    lcompare(new, old, ToSink_InSlotParam);
    lcompare(new, old, ToSink_OutSlotParam);
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * CODEC allozieren und reseten
 * Returnwert: Handle (!= 0)
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_codecalloc(struct _capicodec_ctrlstruct *codeccallbacktab, struct _pcmroute_codec *codectab, unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param) {
    struct _pcmroute_codec *savecodectab = NULL;
    unsigned int i, re_use = 0;
    int idx = -1; 

    for(i = 0; i < PCMROUTE_SUPPORT_CODECS; i++) {
        if(codectab->used == 0) {
            if(idx == -1) {
                savecodectab = codectab;
                idx = i;
            }
        } else if(codectab->slot == slot) {
            DBG_ERR(("%s: re-use\n", __func__));
            re_use       = 1;
            savecodectab = codectab;
            idx = i;
            break;
        }
        codectab++;
    }
    if(savecodectab == NULL) {
        DBG_ERR(("%s: failed\n", __func__));
        return 0;
    }
    assert(codec_id < capicodec_max);
    if(re_use == 1) {
        if((savecodectab->handle) && 
           (savecodectab->codec_id == codec_id) && 
           (compare_codec_param(param, &savecodectab->param) == 0)){
            DBG_TRC(("%s: re-use without close %p slot=%x\n", __func__, savecodectab->handle, savecodectab->slot));
            return idx + 1;
        }
    }
    if(savecodectab->handle) {
        if(codeccallbacktab[savecodectab->codec_id].capicodec_close) {
            DBG_TRC(("%s: close %p slot=%x\n", __func__, savecodectab->handle, savecodectab->slot));
            codeccallbacktab[savecodectab->codec_id].capicodec_close(savecodectab->handle, 0);
        }
        savecodectab->handle = NULL;
    }
    savecodectab->pcapicodec_ctrlstructtab = &codeccallbacktab[codec_id];
    savecodectab->used         = 1;
    savecodectab->codec_id     = codec_id;
    savecodectab->slot         = slot;
    savecodectab->CodecParam   = (uint32)-1;
    savecodectab->datastop     = 0;

    if(codec_id == capicodec_flexible) {
        savecodectab->get_codec =  codeccallbacktab[codec_id].capicodec_get_codec;
    } else {
        savecodectab->get_codec =  NULL;
    }
    memcpy(&savecodectab->param, param, sizeof(savecodectab->param));
    DBG_TRC(("[%s]slot=%x FromSrc_InSlotParam %x FromSrc_OutSlotParam %x ToSink_InSlotParam %x ToSink_OutSlotParam %x\n ", __func__, 
                                                                                                               slot,  
                                                                                                               savecodectab->param.FromSrc_InSlotParam,
                                                                                                               savecodectab->param.FromSrc_OutSlotParam,
                                                                                                               savecodectab->param.ToSink_InSlotParam,
                                                                                                               savecodectab->param.ToSink_OutSlotParam));
    return idx + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_codecsignalize(struct _pcmroute_codec *codec, unsigned int param) {
    if(codec->pcapicodec_ctrlstructtab && codec->pcapicodec_ctrlstructtab->capicodec_close && codec->handle){
        DBG_TRC(("%s: %p slot=%x param=%x\n", __func__, codec->handle, codec->slot, param));
        codec->pcapicodec_ctrlstructtab->capicodec_close(codec->handle, param);
        if(param == 0) {
            codec->handle = NULL;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_setcodecslot_g722transp(struct _pcmroute_codec *codec, unsigned g722transp) {
#if !defined(NO_G722_TRANSP_DECODER)
    codec->g722transp_decoder = g722transp;
#endif
}
/*--------------------------------------------------------------------------------*\
 * ret: Slot
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_getcodecslot(struct _pcmroute_codec *codec) {
    if(codec->used == 0) {
        return PCMROUTE_NO_HANDLE;
    }
    return codec->slot;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_codecfree(struct _pcmroute_codec *codec) {
    assert(codec);
    if(codec->handle) {
        if(codec->pcapicodec_ctrlstructtab && codec->pcapicodec_ctrlstructtab->capicodec_close){
            int ret;
            DBG_TRC(("%s: close %p slot=%x\n", __func__, codec->handle, codec->slot));
            ret = codec->pcapicodec_ctrlstructtab->capicodec_close(codec->handle, 0);
            if(ret) {
                /*--- Abbaureturnwert an Blockebene ---*/
                pcmroute_signalize_codec_disconnectind(codec->slot, codec->codec_id, ret, codec->param.codec_specificparam);
            }
            pcmroute_free_cstruct(codec->param.codec_specificparam);
            codec->param.codec_specificparam = NULL;
        }
        codec->handle = NULL;
    }
    codec->pcapicodec_ctrlstructtab = NULL;
    codec->used = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
uint32 pcmroute_codecdecodefromsrc(struct _pcmroute_codec *inst,  unsigned int *slotparam, unsigned char **inoutbuf, unsigned short *inoutlen, unsigned char **param){
    uint32 tmp_slotparam = *slotparam & SLOT_PARAM_CODEC_MASK;
    uint32 ret = 0;
    
    if((inst->pcapicodec_ctrlstructtab == NULL) || (inst->pcapicodec_ctrlstructtab->capicodec_decodefromsrc == NULL)) {
        DBG_ERR(("%s: %x no decoder installed %p\n", __func__, inst->slot, inst->pcapicodec_ctrlstructtab));
        *inoutlen = 0;
        *inoutbuf = NULL;
        *slotparam = SLOT_LIN;
        return ret;
    }
    if((inst->CodecParam) != (tmp_slotparam)) {
        inst->CodecParam = tmp_slotparam;
        if(inst->handle) {
            if(inst->pcapicodec_ctrlstructtab->capicodec_close){
                DBG_TRC(("%s: close %p slot=%x\n", __func__, inst->handle, inst->slot));
                inst->pcapicodec_ctrlstructtab->capicodec_close(inst->handle, 0);
            }
            inst->handle = NULL;
        }
        if(inst->CodecParam != inst->param.FromSrc_InSlotParam) {
            DBG_ERR(("%s: false InSlotParam: slot %x %x != %x\n", __func__, inst->slot, inst->CodecParam, inst->param.FromSrc_InSlotParam, slotparam));
            return 1;
        }
        assert(inst->codec_id < capicodec_max);
        if(inst->pcapicodec_ctrlstructtab->capicodec_open){
            inst->handle = inst->pcapicodec_ctrlstructtab->capicodec_open(&inst->param);
            pcmroute_free_cstruct(inst->param.codec_specificparam);
            inst->param.codec_specificparam = NULL;
            if(inst->handle == NULL) {
                ret = 0x1008; /*--- CapiRegOSResourceErr ---*/
            }
        }
    }
    if(inst->handle) {
        uint32 linoutlen = *inoutlen;
        gCodec_postprocess_mask |= 0x1 << inst->codec_id;
        *slotparam &= ~SLOT_PARAM_CODEC_MASK;
        if(inst->g722transp_decoder) {
            *slotparam |= SLOT_G722;
        } else {
            *slotparam |= inst->param.FromSrc_OutSlotParam;
        }
        ret = inst->pcapicodec_ctrlstructtab->capicodec_decodefromsrc(inst->handle, inoutbuf, &linoutlen, slotparam);
        *inoutlen = (unsigned short)linoutlen;
        if(ret & ~CAPICODEC_STOPDATA) {
            if(((inst->codec_id == capicodec_T30_to_sff) || (inst->codec_id == capicodec_sff_to_T30)) && inst->pcapicodec_ctrlstructtab->capicodec_get_codec) {
                *param = (unsigned char *)inst->pcapicodec_ctrlstructtab->capicodec_get_codec(inst->handle);
            }
        }
        /*--- DBG_ERR(("<src param=%d len=%d>", *slotparam, *inoutlen)); ---*/
    } else {
        DBG_ERR(("%s: no handle\n", __func__));
        *inoutlen = 0;
        *inoutbuf = NULL;
        *slotparam = SLOT_LIN;
    }
    inst->datastop = (ret & CAPICODEC_STOPDATA) ? 1 : 0;
    return ret & ~CAPICODEC_STOPDATA;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short pcmroute_codecencodetosink(struct _pcmroute_codec *inst,  uint32 slotparam, unsigned char *inoutbuf, unsigned short inlen){
    uint32 tmp_slotparam = slotparam & SLOT_PARAM_CODEC_MASK;

    if((inst->pcapicodec_ctrlstructtab == NULL) || inst->pcapicodec_ctrlstructtab->capicodec_encodetosink == NULL) {
        return 0;
    }
    if(inst->pcapicodec_ctrlstructtab->capicodec_decodefromsrc == NULL) {
        if((inst->CodecParam) != (tmp_slotparam)) {
            inst->CodecParam = slotparam & SLOT_PARAM_CODEC_MASK;
            if(inst->handle) {
                if(inst->pcapicodec_ctrlstructtab->capicodec_close){
                    DBG_TRC(("%s: close %p slot=%x\n", __func__, inst->handle, inst->slot));
                    inst->pcapicodec_ctrlstructtab->capicodec_close(inst->handle, 0);
                }
                inst->handle = NULL;
            }
            if(inst->CodecParam != inst->param.ToSink_InSlotParam) {
                DBG_ERR(("%s: false InSlotParam: %x != %x\n", __func__, inst->CodecParam, inst->param.ToSink_InSlotParam));
                return inlen;
            }
            assert(inst->codec_id < capicodec_max);
            if(inst->pcapicodec_ctrlstructtab->capicodec_decodefromsrc) {
                if(inst->pcapicodec_ctrlstructtab->capicodec_open){
                    inst->handle = inst->pcapicodec_ctrlstructtab->capicodec_open(&inst->param);
                    pcmroute_free_cstruct(inst->param.codec_specificparam);
                    inst->param.codec_specificparam = NULL;
                }
            }
        }
    }
    if(inst->handle) {
        unsigned short len;
        gCodec_postprocess_mask |= 0x1 << inst->codec_id;
        len = (unsigned short)inst->pcapicodec_ctrlstructtab->capicodec_encodetosink(inst->handle, inoutbuf, (uint32)inlen, &slotparam);
        if((slotparam & SLOT_PARAM_CODEC_MASK) != tmp_slotparam) {
            DBG_ERR(("%s: slot=%x error slot_param %x != %x\n", __func__, inst->slot, slotparam & SLOT_PARAM_CODEC_MASK, tmp_slotparam));
            /*--- inst->g722transp_decoder = 0; ---*/
        }
#if !defined(NDEBUG)
        if((inst->param.ToSink_OutSlotParam != SLOT_CODEC) && (len != inlen)) {
            DBG_ERR(("%s: error newlen %d != %d\n", __func__, inlen, len));
        }
#endif/*--- #if !defined(NDEBUG) ---*/
        inlen = len;
    } else {
        inlen = 0;
    }
    return inlen;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int pcmroute_codec_is_g722_encoder(struct _pcmroute_codec *inst){
    if(inst->get_codec) {
        enum e_Audio audio = (inst->get_codec(inst->handle) >> 16) & ~0x8000;
        if((audio == AudioG722_64) || (audio == AudioG722_64_Transp))  {
#if !defined(NO_G722_TRANSP_ENCODER)
            return 1;
#endif/*--- #if !defined(NO_G722_TRANSP_ENCODER) ---*/
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_codec_postprocess(struct _capicodec_ctrlstruct *codeccallbacktab) {
    unsigned int i = 0;
    
    while(gCodec_postprocess_mask) {
        if(gCodec_postprocess_mask & 0x1) {
            /*--- printk("<%x %d, %p>", gCodec_postprocess_mask, i, codeccallbacktab[i].capicodec_postprocess); ---*/
            if(codeccallbacktab[i].capicodec_postprocess) {
                codeccallbacktab[i].capicodec_postprocess(i, 0);
            }
        }
        gCodec_postprocess_mask >>= 1, i++;
    }
}
#endif /*--- #if defined(PCMROUTE_SUPPORT_CODEC)  ---*/
