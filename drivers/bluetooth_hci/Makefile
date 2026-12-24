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
# $Id: Makefile 1.1 2004/02/24 15:52:34Z mpommerenke Exp $

EXTRA_CFLAGS += 

# The target object and module list name.

O_TARGET	:= vmlinux-obj.o

# Objects that export symbols.

# export-objs  := manu_intern.o

# Multipart objects.

list-multi	:= bluetooth-hci.o
bluetooth_hci-objs	:= bluetooth_hci.o 

# Each configuration option enables a list of files.

obj-$(CONFIG_AVM_BLUETOOTH_HCI)	+= bluetooth_hci.o

# The global Rules.make.

include $(TOPDIR)/Rules.make

# Link rules for multi-part drivers.

bluetooth-hci.o: $(bluetooth_hci-objs)
	$(LD) -r -o $@ $(bluetooth_hci-objs)

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
