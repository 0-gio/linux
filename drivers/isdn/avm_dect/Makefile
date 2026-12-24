#############################################
# Makefile: automaticly genereated by ./init_avm_dect
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/avm_dect
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/avm_dect
include $(MAIN_PATH)/AVM_DECT.mak

TARGET		 := "avm_dect"
extra-y 	 := dect_fw.h

ifneq ($(CONFIG_AVM_DECT_DEBUG),y)
EXTRA_CFLAGS		+= -DNDEBUG
else
EXTRA_CFLAGS		+= -g -ggdb
EXTRA_CFLAGS		+= -DDEBUG
endif
GCC_VERSION := $(shell \
		V=`$(CROSS_COMPILE)gcc -dumpversion` ; \
		LAST=$${V\#\#*.} ; VVV=$${V%.*} ; MIDDLE=$${VVV\#\#*.} ; FIRST=$${V%%.*} ; \
		VERSION=$$((($$FIRST * 10000) + ($$MIDDLE * 100) + $$LAST)); \
		echo $$VERSION; )

EXTRA_CFLAGS		+= -Wall -Wextra -Werror

IS_NEW_GCC := $(shell if [ $(GCC_VERSION) -ge '40401' ] ; then echo 1 ; else echo 0 ; fi)

ifeq ($(IS_NEW_GCC),1)
EXTRA_CFLAGS		+=-Wframe-larger-than=1024 -Wno-error=unused-parameter
endif

#EXTRA_CFLAGS += -DULE_FEATURE

STUB_FIRMEWARE := \
	$(src)/stub/firmware/dectfw_firstlevel.hex \
	$(src)/stub/firmware/dectfw_secondlevel.hex \
	$(src)/stub/firmware/dectfw_firstlevel_488.hex \
	$(src)/stub/firmware/dectfw_secondlevel_488.hex \
	$(src)/stub/firmware/dectfw_secondlevel_488rep.hex \
	$(src)/stub/firmware/dectfw_firstlevel_441.hex \
	$(src)/stub/firmware/dectfw_secondlevel_441.hex

AVM_DRIVER_OBJ := $(patsubst %.c,%.o,$(wildcard $(src)/driver/os_src/*.c))
AVM_DRIVER_OBJ += $(patsubst %.c,%.o,$(wildcard $(src)/driver/dect_src/*.c))
AVM_DRIVER_OBJ += $(src)/driver/os_src/primitive_names.o
$(TARGET)-objs	+= $(subst $(src)/,,$(AVM_DRIVER_OBJ))

obj-$(CONFIG_AVM_DECT) += $(TARGET).o

$(src)/dect_fw.h: $(STUB_FIRMEWARE)
	if [ ! -d $(srctree)/../../filesystem/lib/modules/dect ]; then \
		mkdir -pv $(srctree)/../../filesystem/lib/modules/dect ; \
	fi
	cp -vf $(src)/stub/firmware/dectfw_*.hex $(srctree)/../../filesystem/lib/modules/dect/

$(src)/driver/os_src/primitive_names.c: $(src)/common/include/primitiv.h
	$(src)/build_prim_names $(src)/common/include/primitiv.h $(src)/driver/os_src/primitive_names.c
