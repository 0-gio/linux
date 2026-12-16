#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
STACK			:= stack
STACK_ROOT		:= $(ISDN_BUILD_ROOT)/$(STACK)
ifeq ($(CONFIG_FBOX_UBIK2),0)
BLK				:= blk_ipac
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
BLK				:= blk_fpga
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
BLK				:= blk_fpgaisdn
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
BLK				:= blk_pcmlink
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
BLK				:= blk_delic
endif
BLK_ROOT		:= $(ISDN_BUILD_ROOT)/$(BLK)
E1_ROOT         := $(ISDN_BUILD_ROOT)/ebene1
OS_ROOT	        := $(ISDN_BUILD_ROOT)/os

EXTRA_CFLAGS	+= -I $(STACK_ROOT)/src/utils -I $(STACK_ROOT)/src -I $(BLK_ROOT)/src \
				   -I $(ISDN_BUILD_ROOT)/isdn_ab/src \
                   -I $(E1_ROOT)/src -I $(OS_ROOT)/src -mlong-calls \
			       -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
			       -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2) \
				   -DD1
# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.

lib-y			:= ab_linux.o analogab.o v23pcm.o clip_rx.o 

ifeq ($(CONFIG_FBOX_UBIK2),5)
EXTRA_CFLAGS    += -D_DELIC_ -I $(E1_ROOT)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf -DPCMLINK_NO_VOICE_DSP -D__far= -DPCMROUTE_MAXSLOTENTRIES=0x50
lib-y			+= ab_delic.o pcmroute.o pcmroute_smpconv.o pcmroute_tg.o pcmroute_codecs.o pcmroute_lmr.o pcmroute_dtmfgen.o pcmroute_dtmfscan.o pcmroute_fastplc.o pcmroute_g722.o
lib-y			+= pcmroute_kernel.o pcmroute_ec.o pcmroute_slotlist.o pcmroute_band3eq.o pcmroute_shared.o pcmroute_ced.o
lib-y			+= echok.o intecho.o fft.o adaptor_statemachine.o ec_output.o
lib-y			+= dtmf_decoder.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
EXTRA_CFLAGS    += -D_FPGA_ -I $(E1_ROOT)
EXTRA_CFLAGS    += -DCA_PRINTF=avm_DebugPrintf
lib-y			+= ab_fpgapcmroute.o pcmroute_tg.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
EXTRA_CFLAGS    += -D_FPGA_ -I $(E1_ROOT)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf -DPCMLINK_NO_VOICE_DSP -D__far=
EXTRA_CFLAGS    += -I $(TOPDIR)/drivers/char/echo_lib_ubik2/include
lib-y			+= ab_fpgapcmroute.o pcmroute.o pcmroute_smpconv.o pcmroute_tg.o pcmroute_codecs.o pcmroute_lmr.o pcmroute_dtmfgen.o pcmroute_dtmfscan.o pcmroute_fastplc.o pcmroute_g722.o
lib-y			+= pcmroute_kernel.o pcmroute_ec.o pcmroute_slotlist.o pcmroute_band3eq.o pcmroute_shared.o pcmroute_ced.o
lib-y			+= ../../../../char/echo_lib_ubik2/echo_lib.o
lib-y			+= dtmf_decoder.o
ifeq ($(CONFIG_FBOX_DEBUG),y)
lib-y			+= ab_debug.o 
endif
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
EXTRA_CFLAGS    += -D_FPGA_ -I $(E1_ROOT)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
lib-y			+= ab_fpga.o isdn_link.o
EXTRA_CFLAGS	+= -DECHO_CANCEL=2
lib-y			+= echok.o intecho.o fft.o
ifeq ($(CONFIG_FBOX_DEBUG),y)
lib-y			+= ab_debug.o 
endif
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),0)
lib-y			+= peb3265.o
endif

ifneq ($(CONFIG_FBOX_DEBUG),y)
EXTRA_CFLAGS	+= -DNDEBUG
else
EXTRA_CFLAGS	+= -DDEBUG
endif
ifeq ($(CONFIG_FBOX_FAX),y)
EXTRA_CFLAGS	+= -DFAX
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
EXTRA_CFLAGS	+= -DMODEM
endif
ifeq ($(CONFIG_FBOX_DTMF),y)
EXTRA_CFLAGS	+= -DDTMF
endif
ifeq ($(CONFIG_FBOX_FRITZX),y)
EXTRA_CFLAGS	+= -DFRITZX
endif
EXTRA_CFLAGS	+= -DC_PASSIV

extra-y 	:= tmp_capidef.h

$(src)/tmp_capidef.h: $(src)/capidef.h
	cp -vf $(src)/capidef.h $(src)/tmp_capidef.h 
	if [ !-d $(TOPDIR)/../../filesystem/include/linux ]; then \
		mkdir -pv $(TOPDIR)/../../filesystem/include/linux ; \
	fi
	cp -vf $(src)/capidef.h $(TOPDIR)/../../filesystem/include/linux/capidef.h 

