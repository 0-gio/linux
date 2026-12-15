#ifndef WIN32
#include <linux/autoconf.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/capi_codec.h>

#if defined(CONFIG_CAPI_CODEC_FAX)
#include "T30Codec.h"
#endif/*--- #if defined(CONFIG_CAPI_CODEC_FAX) ---*/

#include "CodecsMod.h"
#include "codec_init.h"

MODULE_DESCRIPTION("CAPICODEC support by AVM");
MODULE_LICENSE("\n(C) Copyright 2008 - 2010 by AVM\n");
MODULE_AUTHOR("AVM GmbH");

struct module *this_capicodec_module;
#define DBG_TRC(args...)     printk(args)   /*--- printk ist wenn ubik2-Treiber geladen standardgemaess umgebogen (cat /dev/debug) ---*/
/*--- #define TEST ---*/
#if defined(TEST)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int Test_Decoder(void *handle, unsigned char **inoutbuf, unsigned int *inoutlen){
    struct _capicodec_openparam *pparam = (struct _capicodec_openparam *)handle;
#if 0 
    if(pparam->FromSrc_InSlotParam == CAPICODEC_CODEC) {
        DBG_TRC("RX(CODEC:%d -> %s)", *inoutlen, pparam->FromSrc_OutSlotParam == CAPICODEC_LIN ? "LIN" :
                                                 pparam->FromSrc_OutSlotParam == CAPICODEC_LIN16 ? "LIN16" : 
                                                 pparam->FromSrc_OutSlotParam == CAPICODEC_CODEC ? "CODEC" :       
                                                 "?");
        *inoutlen = 0; /*--- use PLC ---*/
        return 0;
    }
   *inoutlen = 0;
#endif
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int Test_Encoder( void *handle, unsigned char *inoutbuf, unsigned int inlen){
    struct _capicodec_openparam *pparam = (struct _capicodec_openparam *)handle;
    static int count, bla;
#if 0
    if(pparam->FromSrc_OutSlotParam == CAPICODEC_CODEC) {
        if(count++ >= 1250) {
            unsigned int len = 300 + (bla & 0xFF);
            DBG_TRC("%s -> TX-P(%d)", pparam->FromSrc_InSlotParam == CAPICODEC_LIN ? "LIN" :
                                      pparam->FromSrc_InSlotParam  == CAPICODEC_LIN16 ? "LIN16" : "?",
                                      len);
            count = 0;
            memset(inoutbuf, bla++, len);
            return len;
        }
    }
#else
    return inlen;
#endif
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *Test_Open	(struct _capicodec_openparam *param){
    struct _capicodec_openparam *pparam = malloc(sizeof(struct _capicodec_openparam));
    if(pparam) {
        DBG_TRC("Test_Open(%p) MaxIn %d/%d, MaxOut %d/%d, InSlotParam %x/%x OutSlotParam %x/%x\n", 
                pparam,
                param->FromSrc_MaxInDataSize,
                param->ToSink_MaxInDataSize,
                param->ToSink_MaxOutDataSize,
                param->FromSrc_MaxOutDataSize,
                param->FromSrc_InSlotParam,
                param->ToSink_InSlotParam,
                param->FromSrc_OutSlotParam,
                param->ToSink_OutSlotParam
                );
        memcpy(pparam, param, sizeof(struct _capicodec_openparam));
    }
    capicodec_module_get();
    return pparam;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int Test_Close( void *handle, param){
    DBG_TRC("Test_Close(%p)\n", handle);
    if(param == 0) {
        free(handle);
        capicodec_module_put();
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int Test_Supported(void){
    DBG_TRC("capicodec_supported_codecs()\n");
    return (unsigned int)-1;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _capicodec_ctrlstruct Testctrl = {
    codec_id:                       capicodec_flexible,    
    capicodec_open:                 Test_Open,    
    capicodec_close:                Test_Close,    
    capicodec_decodefromsrc:        Test_Decoder,    
    capicodec_encodetosink:         Test_Encoder,
    capicodec_supported_codecs:     Test_Supported 
};
#endif/*--- #if defined(TEST) ---*/

#if defined(CONFIG_CAPI_CODEC_FAX)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _capicodec_ctrlstruct T30_Rcv_Faxctrl = {
    codec_id:                       capicodec_T30_to_sff,    
    capicodec_open:                 T30_Rcv_Open,    
    capicodec_close:                T30_Rcv_Close,    
    capicodec_decodefromsrc:        T30_Rcv_TxFunk,    
    capicodec_encodetosink:         T30_Rcv_RxFunc,
    capicodec_supported_codecs:     NULL, 
    capicodec_get_codec:            T30_Rcv_NCPI,
    capicodec_postprocess:          NULL,
    capicodec_statistic:            NULL
};

static struct _capicodec_ctrlstruct T30_Caller_Faxctrl = {
    codec_id:                       capicodec_sff_to_T30,    
    capicodec_open:                 T30_Caller_Open,    
    capicodec_close:                T30_Caller_Close,    
    capicodec_decodefromsrc:        T30_Caller_TxFunc,    
    capicodec_encodetosink:         T30_Caller_RxFunc,
    capicodec_supported_codecs:     NULL, 
    capicodec_get_codec:            NULL,
    capicodec_postprocess:          NULL,
    capicodec_statistic:            NULL
};

#endif/*--- #if defined(CONFIG_CAPI_CODEC_FAX) ---*/


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _capicodec_ctrlstruct CodecCtrl = {
    codec_id:                       capicodec_flexible,    
    capicodec_open:                 Codecs_Open,    
    capicodec_close:                Codecs_Close,    
    capicodec_decodefromsrc:        Codecs_Decode,
    capicodec_encodetosink:         Codecs_Encode,
    capicodec_supported_codecs:     Codecs_Support,
    capicodec_get_codec:            Codecs_ActualCodec,
    capicodec_postprocess:          Codecs_PostProcess,
    capicodec_statistic:            Codecs_Statistic
};
/*--- #define DBG_TRC(args...) ---*/
/*-------------------------------------------------------------------------------------*\
 * Modul initialisieren                                                                *
\*-------------------------------------------------------------------------------------*/
int __init capicodec_init(void){

    this_capicodec_module = THIS_MODULE;
    DBG_TRC("capicodec_init()\n");
#if defined(TEST)
    DBG_TRC("[capi_codec] support test\n");
    PCMRoute_RegisterCODEC(&Testctrl);
#endif/*--- #if defined(TEST) ---*/
#if defined(CONFIG_CAPI_CODEC_FAX)
    DBG_TRC("[capi_codec] support fax\n");
	T30_Init();
    PCMRoute_RegisterCODEC(&T30_Rcv_Faxctrl);
    PCMRoute_RegisterCODEC(&T30_Caller_Faxctrl);

#endif/*--- #if defined(CONFIG_CAPI_CODEC_FAX) ---*/

    DBG_TRC("[capi_codec] support Codecs\n");
    Codecs_Init();
    PCMRoute_RegisterCODEC(&CodecCtrl);

    return 0;
}
module_init(capicodec_init);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void capicodec_module_get(void) {
    try_module_get(this_capicodec_module);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void capicodec_module_put(void) {
    module_put(this_capicodec_module);
}
/*-------------------------------------------------------------------------------------*\
 * Modul beenden                                                                       *
\*-------------------------------------------------------------------------------------*/
void __exit capicodec_exit(void){
    DBG_TRC("capicodec_exit()\n");
#if defined(TEST)
    PCMRoute_ReleaseCODEC(Testctrl.codec_id);
#endif/*--- #if defined(TEST) ---*/
#if defined(CONFIG_CAPI_CODEC_FAX)
    PCMRoute_ReleaseCODEC(T30_Rcv_Faxctrl.codec_id);
    PCMRoute_ReleaseCODEC(T30_Caller_Faxctrl.codec_id);
	T30_Release();
#endif/*--- #if defined(CONFIG_CAPI_CODEC_FAX) ---*/

    PCMRoute_ReleaseCODEC(CodecCtrl.codec_id);
    Codecs_Release();
    DBG_TRC("capicodec_exit() done\n");
}
	module_exit(capicodec_exit);
#endif
