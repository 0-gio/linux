#
# Makefile for the memory technology device drivers.
#
# Note! Dependencies are done automagically by 'make dep', which also
# removes any old dependencies. DON'T put your own dependencies here
# unless it's something special (ie not a .c file).
#
# Note 2! The CFLAGS definitions are now inherited from the
# parent makes..
#
# $Id: Makefile 1.1 2003/12/18 17:10:00Z mpommerenke Exp $

# The target object and module list name.

O_TARGET	:= vmlinux-obj.o

# Objects that export symbols.

# Multipart objects.
list-multi	 := avm.o
export-objs  := avm_sammel.o
avm-objs     := avm_sammel.o 

######################################################################################
ifeq ($(CONFIG_AVM_EVENT),y)
    export-objs  += avm_event_main.o
    avm-objs     += avm_event_main.o \
                    avm_event_file.o \
                    avm_event_alloc.o
endif
ifeq ($(CONFIG_AVM_EVENT),m)
    export-objs  += avm_event_main.o
    avm-objs     += avm_event_main.o \
                    avm_event_file.o \
                    avm_event_alloc.o
endif
ifeq ($(CONFIG_AVM_PUSH_BUTTON),y)
    avm-objs     += avm_event_push_button.o
endif

######################################################################################
ifeq ($(CONFIG_AR7WDT),y)
    export-objs  += ar7wdt_main.o  
    avm-objs	 += ar7wdt_main.o \
                    ar7wdt_file.o \
                    wdtimer.o
endif
ifeq ($(CONFIG_AR7WDT),m)
    export-objs  += ar7wdt_main.o  
    avm-objs	 += ar7wdt_main.o \
                    ar7wdt_file.o \
                    wdtimer.o
endif

######################################################################################
ifeq ($(CONFIG_AVM_LED),n)
ifeq ($(CONFIG_MIPS_AVALANCHE_LED),y)
    export-objs  += led_drv.o \
                    hardware_error.o
    avm-objs     += led_hal.o \
                    led_drv.o \
                    hardware_error.o
endif
ifeq ($(CONFIG_MIPS_AVALANCHE_LED),m)
    export-objs  += led_drv.o \
                    hardware_error.o
    avm-objs     += led_hal.o \
                    led_drv.o \
                    hardware_error.o
endif
endif

######################################################################################

# Each configuration option enables a list of files.

obj-$(CONFIG_AVM_SAMMEL)  := avm.o

# The global Rules.make.

include $(TOPDIR)/Rules.make

# Link rules for multi-part drivers.
avm.o: $(avm-objs)
	$(LD) -r -o $@ $(avm-objs)

clean:
	rm -f *.o

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
