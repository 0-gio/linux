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

EXTRA_CFLAGS := -I$(TOPDIR)/include/asm/avalanche/generic

# Multipart objects.
list-multi	 := avm_i2c.o

######################################################################################
#export-objs  += i2c_main.o
avm_i2c-objs  += i2c_file.o \
				 i2c_main.o


# Each configuration option enables a list of files.

obj-$(CONFIG_AVM_I2C)  := avm_i2c.o

# The global Rules.make.

include $(TOPDIR)/Rules.make

# Link rules for multi-part drivers.
avm_i2c.o: $(avm_i2c-objs)
	$(LD) -r -o $@ $(avm_i2c-objs)

clean:
	rm -f *.o

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
