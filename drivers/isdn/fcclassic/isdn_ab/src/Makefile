lib:			isdn_ab.a

L_TARGET		:= isdn_ab.a

# HONK?		$(ISDN_AB_OBJDIR)/bt_tcs.o 
#		$(ISDN_AB_OBJDIR)/ssi_io.o 

STACK			:= stack
STACK_ROOT		:= ../../$(STACK)
BLK			:= blk_ipac
BLK_ROOT		:= ../../$(BLK)

EXTRA_CFLAGS	:= -I $(STACK_ROOT)/src/utils -I $(STACK_ROOT)/src -I $(BLK_ROOT)/src \
			       -I ../conftype -DDEBUG_LEVEL=$(CONFIG_FCCLASSIC_DEBUG)

ifneq ($(CONFIG_FCCLASSIC_DEBUG),y)
EXTRA_CFLAGS	+= -DNDEBUG
else
EXTRA_CFLAGS	+= -DDEBUG
endif
ifeq ($(CONFIG_FCCLASSIC_FAX),y)
EXTRA_CFLAGS	+= -DFAX
endif
ifeq ($(CONFIG_FCCLASSIC_MODEM),y)
EXTRA_CFLAGS	+= -DMODEM
endif
ifeq ($(CONFIG_FCCLASSIC_DTMF),y)
EXTRA_CFLAGS	+= -DDTMF
endif
ifeq ($(CONFIG_FCCLASSIC_FRITZX),y)
EXTRA_CFLAGS	+= -DFRITZX
endif

obj-y			:= ab_linux.o analogab.o peb3265.o v23pcm.o 

include $(TOPDIR)/Rules.make

