lib:			oslib.a
	
L_TARGET		:= oslib.a

bin-part		:= libstub.o io.o
ifeq ($(CONFIG_FCCLASSIC_FAX),y)
bin-part		+= heap.o
endif
oss-part		:= main.o driver.o lib.o tables.o queue.o tools.o
obj-y			:= $(oss-part) $(bin-part) 

TARGET			:= "fcclassic"
EXTRA_CFLAGS		:= -D__$(TARGET)__ -DTARGET=\"$(TARGET)\" -D__AR7__ -DDEBUG_LEVEL=$(CONFIG_FCCLASSIC_DEBUG) -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FCCLASSIC_VCTRLS_NUMBER)

ifeq ($(CONFIG_FCCLASSIC_VCTRLS),y)
EXTRA_CFLAGS		+= -D__AR7_VCTRLS__
endif

ifneq ($(CONFIG_FCCLASSIC_DEBUG),y)
EXTRA_CFLAGS		+= -DNDEBUG 
else
EXTRA_CFLAGS		+= -DDEBUG 
endif

include $(TOPDIR)/Rules.make

