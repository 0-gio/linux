# Dont modify! Modify init_avm_dect instead!
#CONFIG_AVM_DECT_DEBUG          := $(CONFIG_FCCLASSIC_DEBUG)
EXTRA_CFLAGS	+= -DCPU_MIPS
EXTRA_CFLAGS	+= -I$(MAIN_PATH)/common/include
