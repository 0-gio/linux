# auto generated file ./Makefile

CAPI_CODEC_TOP=/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/capi_codec

#
EXTRA_CFLAGS	                        += -I${src} -I${src}/CodecsLib -I${src}/CodecsLib/Audio -I${src}/FaxLib 

obj-$(CONFIG_CAPI_CODEC)				:= capi_codec.o
#obj-$(CONFIG_CAPI_CODEC)        		+= CodecsLib/Audio/

capi_codec-objs	:= \
			   codec_init.o FaxLib/comfilt.o FaxLib/comutil.o FaxLib/combclk.o FaxLib/comrxtab.o FaxLib/comtrell.o \
			   FaxLib/dataq.o  FaxLib/eqlz.o FaxLib/globals.o FaxLib/hufman.o FaxLib/ccitt.o \
			   FaxLib/revByte.o FaxLib/rcvfax.o FaxLib/sendfax.o FaxLib/txsff.o FaxLib/txecm.o FaxLib/statemach.o FaxLib/pps_statemach.o FaxLib/retval_statemach.o FaxLib/txv17.o FaxLib/txtables.o FaxLib/rxHDLC.o FaxLib/rxv17.o \
			   FaxLib/modemprot.o FaxLib/txv27.o FaxLib/txv29.o FaxLib/rxv29.o FaxLib/rxv27.o FaxLib/rx_tabs.o FaxLib/rxfilter.o \
			   FaxLib/sff.o \
			   FaxLib/T30mod.o FaxLib/txHDLC.o FaxLib/t30crc.o FaxLib/t30cmd.o \
			   FaxLib/v17decod.o FaxLib/v17trell.o \
			   CodecsLib/CodecWrapper.o \
			   CodecsLib/CodecsMod.o \
			   CodecsLib/RTPAudioEncoder.o \
			   CodecsLib/RTPAudioDecoder.o \
			   CodecsLib/AudioCodec.o \
			   CodecsLib/FreqDrift.o \
			   CodecsLib/RevByte.o \
			   CodecsLib/CodecsAsync.o \
			   CodecsLib/Audio/CodecWrappAR7.o \
         	   CodecsLib/Audio/basop.o \
			   CodecsLib/Audio/oper_32b.o

ifeq ($(CONFIG_CAPI_CODEC_SPEEX),y)
capi_codec-objs         				+= \
										   CodecsLib/Audio/Speex/speex_exc_10_32_table.o \
										   CodecsLib/Audio/Speex/speex_stereo.o \
										   CodecsLib/Audio/Speex/speex_misc.o \
										   CodecsLib/Audio/Speex/speex_exc_20_32_table.o \
										   CodecsLib/Audio/Speex/speex_lsp.o \
										   CodecsLib/Audio/Speex/speex.o \
										   CodecsLib/Audio/Speex/speex_exc_10_16_table.o \
										   CodecsLib/Audio/Speex/speex_nb_celp.o \
										   CodecsLib/Audio/Speex/speex_bits.o \
										   CodecsLib/Audio/Speex/speex_sb_celp.o \
										   CodecsLib/Audio/Speex/speex_exc_8_128_table.o \
										   CodecsLib/Audio/Speex/speex_quant_lsp.o \
										   CodecsLib/Audio/Speex/speex_cb_search.o \
										   CodecsLib/Audio/Speex/speex_lpc.o \
										   CodecsLib/Audio/Speex/speex_gain_table_lbr.o \
										   CodecsLib/Audio/Speex/speex_callbacks.o \
										   CodecsLib/Audio/Speex/speex_math_approx.o \
										   CodecsLib/Audio/Speex/speex_vbr.o \
										   CodecsLib/Audio/Speex/speex_gain_table.o \
										   CodecsLib/Audio/Speex/speex_hexc_table.o \
										   CodecsLib/Audio/Speex/speex_ltp.o \
										   CodecsLib/Audio/Speex/speex_hexc_10_32_table.o \
										   CodecsLib/Audio/Speex/speex_smallft.o \
										   CodecsLib/Audio/Speex/AudioEncoderSpeex.o \
										   CodecsLib/Audio/Speex/speex_exc_5_256_table.o \
										   CodecsLib/Audio/Speex/speex_lsp_tables_nb.o \
										   CodecsLib/Audio/Speex/speex_modes.o \
										   CodecsLib/Audio/Speex/speex_filters.o \
										   CodecsLib/Audio/Speex/speex_exc_5_64_table.o \
										   CodecsLib/Audio/Speex/speex_preprocess.o \
										   CodecsLib/Audio/Speex/speex_vq.o \
										   CodecsLib/Audio/Speex/speex_high_lsp_tables.o \
										   CodecsLib/Audio/Speex/AudioDecoderSpeex.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G729),y)
capi_codec-objs                    		+= \
										   CodecsLib/Audio/G.729.a/cor_func.o \
										   CodecsLib/Audio/G.729.a/bits.o \
										   CodecsLib/Audio/G.729.a/filter.o \
										   CodecsLib/Audio/G.729.a/AudioDecoderG729a.o \
										   CodecsLib/Audio/G.729.a/dec_ld8a.o \
										   CodecsLib/Audio/G.729.a/postfilt.o \
										   CodecsLib/Audio/G.729.a/qua_lsp.o \
										   CodecsLib/Audio/G.729.a/post_pro.o \
										   CodecsLib/Audio/G.729.a/pitch_a.o \
										   CodecsLib/Audio/G.729.a/pre_proc.o \
										   CodecsLib/Audio/G.729.a/pred_lt3.o \
										   CodecsLib/Audio/G.729.a/AudioCodecG729a.o \
										   CodecsLib/Audio/G.729.a/AudioEncoderG729a.o \
										   CodecsLib/Audio/G.729.a/cod_ld8a.o \
										   CodecsLib/Audio/G.729.a/tab_ld8a.o \
										   CodecsLib/Audio/G.729.a/qua_gain.o \
										   CodecsLib/Audio/G.729.a/acelp_ca.o \
										   CodecsLib/Audio/G.729.a/p_parity.o \
										   CodecsLib/Audio/G.729.a/lpcG729a.o \
										   CodecsLib/Audio/G.729.a/gainpred.o \
										   CodecsLib/Audio/G.729.a/lpcfunc.o
endif

ifeq ($(CONFIG_CAPI_CODEC_FILTER),y)
capi_codec-objs                    		+= \
										   CodecsLib/Audio/Filter/AudioFilterInterpolation.o \
										   CodecsLib/Audio/Filter/AudioFilterDecimation.o \
										   CodecsLib/Audio/Filter/AudioFilter.o
endif

ifeq ($(CONFIG_CAPI_CODEC_CEBIT),y)
capi_codec-objs                    		+= \
										   CodecsLib/Audio/CeBIT/AudioDecoderCeBIT.o \
										   CodecsLib/Audio/CeBIT/AudioEncoderCeBIT.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G711),y)
capi_codec-objs                     	+= \
										   CodecsLib/Audio/G.711/AudioEncoderG711.o \
										   CodecsLib/Audio/G.711/AudioDecoderG711.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G7222),y)
capi_codec-objs                    		 += \
										   CodecsLib/Audio/G.722.2/g722_2_pred_lt4.o \
										   CodecsLib/Audio/G.722.2/g722_2_gpclip.o \
										   CodecsLib/Audio/G.722.2/g722_2_voicefac.o \
										   CodecsLib/Audio/G.722.2/g722_2_homing.o \
										   CodecsLib/Audio/G.722.2/g722_2_az_isp.o \
										   CodecsLib/Audio/G.722.2/AudioDecoderG7222.o \
										   CodecsLib/Audio/G.722.2/g722_2_convolve.o \
										   CodecsLib/Audio/G.722.2/g722_2_hp6k.o \
										   CodecsLib/Audio/G.722.2/g722_2_g_pitch.o \
										   CodecsLib/Audio/G.722.2/g722_2_p_med_ol.o \
										   CodecsLib/Audio/G.722.2/g722_2_isp_az.o \
										   CodecsLib/Audio/G.722.2/g722_2_ph_disp.o \
										   CodecsLib/Audio/G.722.2/g722_2_syn_filt.o \
										   CodecsLib/Audio/G.722.2/g722_2_int_lpc.o \
										   CodecsLib/Audio/G.722.2/g722_2_dtx.o \
										   CodecsLib/Audio/G.722.2/g722_2_dec_main.o \
										   CodecsLib/Audio/G.722.2/g722_2_pitch_f4.o \
										   CodecsLib/Audio/G.722.2/g722_2_hp_wsp.o \
										   CodecsLib/Audio/G.722.2/g722_2_qisf_ns.o \
										   CodecsLib/Audio/G.722.2/g722_2_c4t64fx.o \
										   CodecsLib/Audio/G.722.2/AudioEncoderG7222.o \
										   CodecsLib/Audio/G.722.2/g722_2_d4t64fx.o \
										   CodecsLib/Audio/G.722.2/g722_2_d_gain2.o \
										   CodecsLib/Audio/G.722.2/g722_2_lagconc.o \
										   CodecsLib/Audio/G.722.2/g722_2_hp50.o \
										   CodecsLib/Audio/G.722.2/g722_2_random.o \
										   CodecsLib/Audio/G.722.2/g722_2_q_gain2.o \
										   CodecsLib/Audio/G.722.2/g722_2_qpisf_2s.o \
										   CodecsLib/Audio/G.722.2/g722_2_weight_a.o \
										   CodecsLib/Audio/G.722.2/g722_2_scale.o \
										   CodecsLib/Audio/G.722.2/g722_2_math_op.o \
										   CodecsLib/Audio/G.722.2/g722_2_residu.o \
										   CodecsLib/Audio/G.722.2/g722_2_hp400.o \
										   CodecsLib/Audio/G.722.2/g722_2_bits.o \
										   CodecsLib/Audio/G.722.2/g722_2_lp_dec2.o \
										   CodecsLib/Audio/G.722.2/g722_2_util.o \
										   CodecsLib/Audio/G.722.2/g722_2_cor_h_x.o \
										   CodecsLib/Audio/G.722.2/g722_2_updt_tar.o \
										   CodecsLib/Audio/G.722.2/g722_2_lag_wind.o \
										   CodecsLib/Audio/G.722.2/g722_2_pit_shrp.o \
										   CodecsLib/Audio/G.722.2/g722_2_decim54.o \
										   CodecsLib/Audio/G.722.2/g722_2_isp_isf.o \
										   CodecsLib/Audio/G.722.2/g722_2_levinson.o \
										   CodecsLib/Audio/G.722.2/g722_2_preemph.o \
										   CodecsLib/Audio/G.722.2/g722_2_c2t64fx.o \
										   CodecsLib/Audio/G.722.2/g722_2_d2t64fx.o \
										   CodecsLib/Audio/G.722.2/g722_2_deemph.o \
										   CodecsLib/Audio/G.722.2/g722_2_wb_vad.o \
										   CodecsLib/Audio/G.722.2/g722_2_isfextrp.o \
										   CodecsLib/Audio/G.722.2/g722_2_q_pulse.o \
										   CodecsLib/Audio/G.722.2/g722_2_cod_main.o \
										   CodecsLib/Audio/G.722.2/g722_2_hp7k.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G723),y)
capi_codec-objs                     	+= \
										   CodecsLib/Audio/G.723.1/exc_lbc.o \
										   CodecsLib/Audio/G.723.1/lsp.o \
										   CodecsLib/Audio/G.723.1/util_cng.o \
										   CodecsLib/Audio/G.723.1/decod.o \
										   CodecsLib/Audio/G.723.1/lpc.o \
										   CodecsLib/Audio/G.723.1/AudioDecoderG7231.o \
										   CodecsLib/Audio/G.723.1/dec_cng.o \
										   CodecsLib/Audio/G.723.1/AudioCodecG7231.o \
										   CodecsLib/Audio/G.723.1/tab_lbc.o \
										   CodecsLib/Audio/G.723.1/AudioEncoderG7231.o \
										   CodecsLib/Audio/G.723.1/tame.o \
										   CodecsLib/Audio/G.723.1/cod_cng.o \
										   CodecsLib/Audio/G.723.1/coder.o \
										   CodecsLib/Audio/G.723.1/g7231_vad.o \
										   CodecsLib/Audio/G.723.1/util_lbc.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G726),y)
capi_codec-objs                     	+= \
										   CodecsLib/Audio/G.726/g726.o \
										   CodecsLib/Audio/G.726/AudioEncoderG726.o \
										   CodecsLib/Audio/G.726/AudioDecoderG726.o
endif

ifeq ($(CONFIG_CAPI_CODEC_CNG),y)
capi_codec-objs                     	+= \
										   CodecsLib/Audio/CNG/g711plc.o \
										   CodecsLib/Audio/CNG/g711cng.o
endif

ifeq ($(CONFIG_CAPI_CODEC_ILBC),y)
capi_codec-objs                     	+= \
										   CodecsLib/Audio/ILBC/helpfun.o \
										   CodecsLib/Audio/ILBC/iCBConstruct.o \
										   CodecsLib/Audio/ILBC/syntFilter.o \
										   CodecsLib/Audio/ILBC/anaFilter.o \
										   CodecsLib/Audio/ILBC/iLBC_decode.o \
										   CodecsLib/Audio/ILBC/constants.o \
										   CodecsLib/Audio/ILBC/intops.o \
										   CodecsLib/Audio/ILBC/AudioDecoderILBC.o \
										   CodecsLib/Audio/ILBC/getCBvec.o \
										   CodecsLib/Audio/ILBC/enhancer.o \
										   CodecsLib/Audio/ILBC/iCBSearch.o \
										   CodecsLib/Audio/ILBC/gainquant.o \
										   CodecsLib/Audio/ILBC/hpInput.o \
										   CodecsLib/Audio/ILBC/LPCencode.o \
										   CodecsLib/Audio/ILBC/doCPLC.o \
										   CodecsLib/Audio/ILBC/createCB.o \
										   CodecsLib/Audio/ILBC/StateConstructW.o \
										   CodecsLib/Audio/ILBC/packing.o \
										   CodecsLib/Audio/ILBC/iLBC_filter.o \
										   CodecsLib/Audio/ILBC/LPCdecode.o \
										   CodecsLib/Audio/ILBC/lsf.o \
										   CodecsLib/Audio/ILBC/iLBC_encode.o \
										   CodecsLib/Audio/ILBC/hpOutput.o \
										   CodecsLib/Audio/ILBC/FrameClassify.o \
										   CodecsLib/Audio/ILBC/AudioEncoderILBC.o \
										   CodecsLib/Audio/ILBC/StateSearchW.o
endif

#ifeq ($(CONFIG_CAPI_CODEC_LINEAR),y)
capi_codec-objs                  		 += \
										   CodecsLib/Audio/Linear/AudioDecoderLinear.o \
										   CodecsLib/Audio/Linear/AudioEncoderLinear.o
#endif

ifeq ($(CONFIG_CAPI_CODEC_VAD),y)
capi_codec-objs                      	+= \
										   CodecsLib/Audio/VAD/dec_sid_G729B_VAD.o \
										   CodecsLib/Audio/VAD/lpcfunc_G729B_VAD.o \
										   CodecsLib/Audio/VAD/qsidgain_G729B_VAD.o \
										   CodecsLib/Audio/VAD/dtx_G729B_VAD.o \
										   CodecsLib/Audio/VAD/calcexc_G729B_VAD.o \
										   CodecsLib/Audio/VAD/coder_G729B.o \
										   CodecsLib/Audio/VAD/qua_lsp_G729B_VAD.o \
										   CodecsLib/Audio/VAD/qsidlsf_G729B_VAD.o \
										   CodecsLib/Audio/VAD/VAD.o \
										   CodecsLib/Audio/VAD/pre_proc_G729B_VAD.o \
										   CodecsLib/Audio/VAD/pred_lt3_G729B_VAD.o \
										   CodecsLib/Audio/VAD/util_G729B_VAD.o \
										   CodecsLib/Audio/VAD/lpc_G729B_VAD.o \
										   CodecsLib/Audio/VAD/lspgetq_G729B_VAD.o \
										   CodecsLib/Audio/VAD/taming_G729B_VAD.o \
										   CodecsLib/Audio/VAD/tab_dtx.o \
										   CodecsLib/Audio/VAD/ShiUn.o \
										   CodecsLib/Audio/VAD/cod_ld8k.o \
										   CodecsLib/Audio/VAD/tab_ld8k.o \
										   CodecsLib/Audio/VAD/vad_ITU.o
endif

ifeq ($(CONFIG_CAPI_CODEC_G722),y)
capi_codec-objs               			+= \
 											CodecsLib/Audio/G.722/AudioDecoderG722.o \
											CodecsLib/Audio/G.722/AudioEncoderG722.o \
 											CodecsLib/Audio/G.722/funcg722.o \
											CodecsLib/Audio/G.722/g722.o
endif


