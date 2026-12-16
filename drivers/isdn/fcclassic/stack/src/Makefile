lib:			stack-dss1.a

L_TARGET		:= stack-dss1.a

# Slightly more complex due to the presence of subdirectories...

HERE			:= $(shell pwd)
ISDN_AB			:= isdn_ab
ISDN_AB_ROOT		:= ../../$(ISDN_AB)

STACK_FEATURES		:= -DCOMPRESSION
ifeq ($(CONFIG_FCCLASSIC_FAX),y)
STACK_FEATURES		+= -DFAX
endif
ifeq ($(CONFIG_FCCLASSIC_MODEM),y)
STACK_FEATURES		+= -DMODEM
endif
ifeq ($(CONFIG_FCCLASSIC_DTMF),y)
STACK_FEATURES		+= -DDTMF
endif
ifeq ($(CONFIG_FCCLASSIC_FRITZX),y)
STACK_FEATURES		+= -DFRITZX
endif
ifneq ($(CONFIG_FCCLASSIC_DEBUG),y)
STACK_FEATURES      += -DNDEBUG 
else
STACK_FEATURES		+= -DDEBUG 
endif

EXTRA_CFLAGS		:=  -I $(HERE) -I $(HERE)/utils -I $(HERE)/mapper11 -I $(HERE)/dss1 \
			    -I $(HERE)/c20lib -I $(ISDN_AB_ROOT)/src -I $(ISDN_AB_ROOT)/conftype \
			    -D_cdecl= -DTARGET_32BIT -DC_PASSIV -D__AR7__ -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FCCLASSIC_VCTRLS_NUMBER) \
                -DDEBUG_LEVEL=$(CONFIG_FCCLASSIC_DEBUG) $(STACK_FEATURES)

VPATH			:= $(HERE):$(HERE)/dss1:$(HERE)/c20lib

obj-y			:= add_serv.o b2_build.o b2_conf.o b2_hdl.o b2_queue.o b2_reset.o \
			   b2_rx.o b2_rxdat.o b2_rxsfr.o b2_rxufr.o b2_scan.o b2_send.o b2_tei.o \
			   b2_timer.o b2_trans.o b2_tx.o b2_txreq.o b2_v42.o b2_x75.o b3.o b3_hdl.o \
			   b3_irq.o b3_mgt.o b3_ncci.o b3_queue.o bdata.o cap20.o cap_d.o cap_mgt.o \
			   cap_pro.o cip.o cm.o d2_init.o d2_mini.o d3_bch.o d3_cr.o d3_data.o \
			   ddata.o gsm.o gsm_faci.o li.o manu.o map_adap.o map_cnv1.o map_libf.o \
			   map_trns.o mdebug.o mem_sub.o messages.o patch.o queues.o schedule.o \
			   timer.o trace.o x25_buil.o x25_d1.o x25_dmac.o x25_even.o x25_irq.o \
			   x25_pfac.o x25_pmac.o x25_psel.o x25_queu.o x25_rmac.o x25_rncp.o \
			   x25_rset.o x25_scan.o x25_send.o \
			\
			   address.o facility.o fac_aoc.o fac_ccbs.o fac_cf.o fac_3pty.o fac_ect.o \
			   fac_mwi.o fac_mcid.o fac_ccnr.o asn1.o d3_scan.o d3_send.o d3_hndlr.o \
			\
			   msg.o 00000024.o 00000025.o 00000026.o 00000027.o 00000028.o 00000029.o \
			   00000030.o 00000031.o 00000032.o 00000033.o 00000034.o 00000035.o 00000036.o \
			   00000037.o 00000038.o 00000039.o 00000040.o 00000041.o 00000042.o 00000043.o \
			   00000044.o 00000045.o 00000046.o 00000047.o 

include $(TOPDIR)/Rules.make

