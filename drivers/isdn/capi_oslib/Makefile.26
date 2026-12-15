
TARGET		 := "isdn_oslib"

EXTRA_CFLAGS += -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) $(STACK_FEATURES) \
                -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2) \
				-DMAX_VIRTUAL_CONTROLLERS=10
# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.

EXTRA_CFLAGS += -D__$(TARGET)__ -DTARGET=\"$(TARGET)\" \
                   -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
                   -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)

EXTRA_CFLAGS += -D__AR7_VCTRLS__ -D__AR7__ -D__CAPI_OSLIB__

ifneq ($(CONFIG_FBOX_DEBUG),y)
EXTRA_CFLAGS		+= -DNDEBUG 
else
EXTRA_CFLAGS		+= -DDEBUG 
endif

capi_oslib-objs		:= libstub.o io.o
ifeq ($(CONFIG_FBOX_FAX),y)
capi_oslib-objs		+= heap.o
endif
capi_oslib-objs		+= main.o driver.o lib.o tables.o queue.o tools.o transparent.o

obj-$(CONFIG_CAPI_OSLIB) += capi_oslib.o
