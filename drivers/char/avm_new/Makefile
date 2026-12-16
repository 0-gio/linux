#####################################################################################
#
#   vim: noexpandtab
#
#####################################################################################

O_TARGET		:= vmlinux-obj.o

list-multi	 	:= avm.o
export-objs  	:= avm_sammel.o
avm-objs     	:= avm_sammel.o 

######################################################################################
ifneq ($(CONFIG_AVM_LED),n)
export-objs  	+= avm_led_old.o \
				   avm_led_hardware_error.o \
				   avm_led_if.o

avm-objs		+= avm_led_init.o \
				   avm_led_file.o \
				   avm_led_write.o \
				   avm_led_event.o \
				   avm_led_if.o \
				   \
				   avm_led_mode.o \
				   \
				   avm_led_old.o \
				   avm_led_hardware_error.o 

ifeq ($(CONFIG_AVM_LED_OUTPUT_GPIO),y)
avm-objs     += \
				   avm_led_gpio_bit_driver.o \
				   avm_led_gpio_mask_driver.o 

ifeq ($(CONFIG_AVM_LED_BIER_HOLEN),y)
avm-objs     += avm_led_gpio_bier_holen_driver.o 
endif
endif

ifeq ($(CONFIG_AVM_LED_OUTPUT_SHIFT_REGISTER),y)
avm-objs     += \
				   avm_led_shift_register_bit_driver.o \
				   avm_led_shift_register_mask_driver.o 
endif
endif

######################################################################################
ifneq ($(CONFIG_AVM_EVENT),n)
    export-objs  += avm_event_main.o
    avm-objs     += avm_event_main.o \
                    avm_event_file.o \
                    avm_event_alloc.o
ifeq ($(CONFIG_AVM_PUSH_BUTTON),y)
    avm-objs  	 += avm_event_push_button.o
    export-objs  += avm_event_push_button.o
endif
endif

######################################################################################
ifneq ($(CONFIG_AR7WDT),n)
    export-objs  += ar7wdt_main.o  
    avm-objs	 += ar7wdt_main.o \
                    ar7wdt_file.o \
                    wdtimer.o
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


EXTRA_CFLAGS	+= -DAVM_NEW_HWREV_LIST="\" 79 90 108 94 109 95 107 \""
