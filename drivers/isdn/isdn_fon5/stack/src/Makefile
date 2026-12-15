#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

# Slightly more complex due to the presence of subdirectories...

ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
ISDN_AB_ROOT	:= $(ISDN_BUILD_ROOT)/isdn_ab/src
E1_ROOT         := $(ISDN_BUILD_ROOT)/ebene1/src
STACK_ROOT      := $(ISDN_BUILD_ROOT)/stack/src

STACK_FEATURES		:=
ifeq ($(CONFIG_FBOX_COMPRESSION),y)
STACK_FEATURES		+= -DCOMPRESSION
endif
ifeq ($(CONFIG_FBOX_FAX),y)
STACK_FEATURES		+= -DFAX
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
STACK_FEATURES		+= -DMODEM
endif
ifeq ($(CONFIG_FBOX_DTMF),y)
STACK_FEATURES		+= -DDTMF
endif
ifeq ($(CONFIG_FBOX_FRITZX),y)
STACK_FEATURES		+= -DFRITZX
endif
ifneq ($(CONFIG_FBOX_DEBUG),y)
STACK_FEATURES      += -DNDEBUG
else
STACK_FEATURES		+= -DDEBUG
endif

EXTRA_CFLAGS += -I $(STACK_ROOT) -I $(STACK_ROOT)/utils -I $(STACK_ROOT)/mapper11 -I $(STACK_ROOT)/dss1 \
                -I $(STACK_ROOT)/newd2 -I $(E1_ROOT) -mlong-calls \
		        -I $(STACK_ROOT)/ntmode -I $(STACK_ROOT)/c20lib -I $(ISDN_AB_ROOT) \
			    -D_cdecl= -DTARGET_32BIT -DC_PASSIV -D__AR7__ \
			    -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) $(STACK_FEATURES) \
                -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2) \
				-DRM_MEMSUB
# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.

ifeq ($(CONFIG_FBOX_UBIK2),0)
EXTRA_CFLAGS    += -DCA_PRINTF=printk 
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
EXTRA_CFLAGS    += -DCA_PRINTF=avm_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif

lib-y		:= add_serv.o b2_build.o b2_conf.o b2_hdl.o b2_queue.o b2_reset.o \
			   b2_rx.o b2_rxdat.o b2_rxsfr.o b2_rxufr.o b2_scan.o b2_send.o b2_tei.o \
			   b2_timer.o b2_trans.o b2_tx.o b2_txreq.o b2_v42.o b2_x75.o b3.o b3_hdl.o \
			   b3_irq.o b3_mgt.o b3_ncci.o b3_queue.o bdata.o cap20.o cap_d.o cap_mgt.o \
			   cap_pro.o cip.o cm.o d2_init.o d2_mini.o d3_bch.o d3_cr.o d3_data.o d3_plci.o \
			   ddata.o gsm.o gsm_faci.o li.o mem_linux.o manu.o map_adap.o map_cnv1.o map_libf.o \
			   map_trns.o mdebug.o messages.o patch.o queues.o schedule.o \
			   timer.o trace.o x25_buil.o x25_d1.o x25_dmac.o x25_even.o x25_irq.o \
			   x25_pfac.o x25_pmac.o x25_psel.o x25_queu.o x25_rmac.o x25_rncp.o \
			   x25_rset.o x25_scan.o x25_send.o 

manu.c: manumain.c manuatm.c manufx.c manusup.c manutro.c manuusa.c manuvcom.c manuhard.c manu12.c manu13.c

ifeq ($(CONFIG_FBOX_UBIK2),1)
lib-y       += d3n_cr.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
lib-y       += d3n_cr.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
lib-y       += d3n_cr.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
lib-y       += d3n_cr.o
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
lib-y       += d3n_cr.o
endif

