#####################################################################################
#
#   vim: noexpandtab
#
#####################################################################################
#   
#   Copyright (C) 2006 AVM GmbH <fritzbox_info@avm.de>
#
#   This program is free software; you can redistribute it and/or modify
#   it under the terms of the GNU General Public License as published by
#   the Free Software Foundation; either version 2 of the License, or
#   (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#   GNU General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program; if not, write to the Free Software
#   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
# 
#####################################################################################


avm-objs	:= avm_sammel.o


######################################################################################
ifneq ($(CONFIG_AVM_LED),n)
avm-objs	+= avm_led_init.o \
				   avm_led_file.o \
				   avm_led_write.o \
				   avm_led_event.o \
				   \
				   avm_led_mode.o \
				   avm_led_if.o \
				   \
				   avm_led_old.o \
				   avm_led_hardware_error.o 

ifeq ($(CONFIG_AVM_LED_OUTPUT_GPIO),y)
avm-objs     += \
				   avm_led_gpio_bit_driver.o \
				   avm_led_gpio_mask_driver.o 

ifneq ($(CONFIG_AVM_LED_BIER_HOLEN),n)
avm-objs     += avm_led_shift_register_bier_holen_driver.o  \
 				avm_led_gpio_bier_holen_driver.o 
endif

ifeq ($(CONFIG_AVM_LED_OUTPUT_DUAL_GPIO),y)
avm-objs     += avm_led_gpio_dual_bit_driver.o 
endif
endif

ifeq ($(CONFIG_AVM_LED_OUTPUT_SHIFT_REGISTER),y)
avm-objs     += \
				   avm_led_shift_register_bit_driver.o \
				   avm_led_shift_register_mask_driver.o 
endif
ifeq ($(CONFIG_AVM_MIPS_PROFILING),y)
avm-objs     += \
				   avm_led_profile.o 
endif
endif

######################################################################################
ifneq ($(CONFIG_AVM_EVENT),n)
    avm-objs     += avm_event_main.o \
                    avm_event_file.o \
                    avm_event_alloc.o
ifeq ($(CONFIG_AVM_PUSH_BUTTON),y)
    avm-objs     += avm_event_push_button.o
endif
endif

######################################################################################
ifneq ($(CONFIG_AR7WDT),n)
    avm-objs	 += ar7wdt_main.o \
                    ar7wdt_file.o \
					ar7wdt_hw_26.o
endif


######################################################################################
ifneq ($(CONFIG_AVM_DEBUG),n)
    avm-objs	 += avm_debug.o
endif

######################################################################################
obj-$(CONFIG_AVM_SAMMEL) += avm.o 

# EXTRA_CFLAGS	+= -g -ggdb -save-temps
EXTRA_CFLAGS	+= -DAVM_NEW_HWREV_LIST="\" 118 117 110 114 129 115 108 94 127 122 101 120 102 121 104 103 105 95 107 106 128 79 112 111 \""
