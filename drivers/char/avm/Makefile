#
# Makefile for the AVM support driver
# 

obj-$(CONFIG_AVM_SAMMEL) += avm_sammel.o 

obj-$(CONFIG_AVM_EVENT) += avm_event_main.o \
                           avm_event_file.o \
                           avm_event_alloc.o

obj-$(CONFIG_AVM_PUSH_BUTTON) += avm_event_push_button.o

obj-$(CONFIG_AVM_WATCHDOG) += ar7wdt_main.o \
                              ar7wdt_file.o \
                              ar7wdt_hw.o

ifeq ($(CONFIG_AVM_LED),n)
obj-$(CONFIG_MIPS_AVALANCHE_LED) += led_hal.o \
                                    led_drv.o \
                                    hardware_error.o
endif

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE

#
# 
#
#
#
# Alles hier drueber ist aktualisiert!
#
#
#





# The global Rules.make.

#include $(TOPDIR)/Rules.make

#clean:
#	rm -f *.o

