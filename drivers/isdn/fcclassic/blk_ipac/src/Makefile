lib:			blk.a

L_TARGET		:= blk.a

STACK			:= stack
STACK_ROOT		:= ../../$(STACK)
EBENE1			:= ebene1
EBENE1_ROOT		:= ../../$(EBENE1)
ISDN_AB			:= isdn_ab
ISDN_AB_ROOT	:= ../../$(ISDN_AB)

EXTRA_CFLAGS	:= -I $(STACK_ROOT)/src -I $(STACK_ROOT)/src/utils -I $(EBENE1_ROOT)/src -I $(ISDN_AB_ROOT)/conftype \
			   -DE1_TimeBase=avm_time_base -DTARGET_32BIT -D_cdecl= -DCONTROLLER_FCC \
			   -DC_PASSIV -D__AR7__ -DDEBUG_LEVEL=$(CONFIG_FCCLASSIC_DEBUG)

ifeq ($(CONFIG_FCCLASSIC_FAX),y)
EXTRA_CFLAGS		+= -DFAX
endif
ifneq ($(CONFIG_FCCLASSIC_DEBUG),y)
EXTRA_CFLAGS        += -DNDEBUG -DNO_BLK_DEBUG 
#//EXTRA_CFLAGS        += -DDEBUG -DCA_PRINTF=printk
else
EXTRA_CFLAGS		+= -DDEBUG 
endif
ifeq ($(CONFIG_FCCLASSIC_MODEM),y)
EXTRA_CFLAGS		+= -DMODEM
endif
ifeq ($(CONFIG_FCCLASSIC_DTMF),y)
EXTRA_CFLAGS		+= -DDTMF
endif
ifeq ($(CONFIG_FCCLASSIC_FRITZX),y)
EXTRA_CFLAGS		+= -DFRITZX
endif

obj-y			:= blk_act.o blk_init.o blk_irq.o blk_isac.o blk_rx.o blk_tx.o transparent.o blk_v23.o

include $(TOPDIR)/Rules.make

