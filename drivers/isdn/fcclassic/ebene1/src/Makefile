lib:			e1r-4.a

L_TARGET		:= e1r-4.a

STACK			:= stack
STACK_ROOT		:= ../../$(STACK)


EXTRA_CFLAGS	:= -D_cdecl= -DE1_TimeBase=avm_time_base -DTARGET_32BIT -DC_PASSIV \
			       -D__AR7__ -I $(STACK_ROOT)/src -I $(STACK_ROOT)/src/utils 

EXTRA_CFLAGS	+= -DDEBUG_LEVEL=$(CONFIG_FCCLASSIC_DEBUG)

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

obj-y			:= e1.o e1_conn.o e1_dchan.o e1_dummy.o e1_init.o e1_rx.o e1_tx.o \
			       i33.o i33_crc.o i33_rx.o i33_tx.o atm.o 

include $(TOPDIR)/Rules.make

