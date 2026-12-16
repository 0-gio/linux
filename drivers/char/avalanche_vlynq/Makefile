#
# Makefile for the linux kernel.
#
# Note! Dependencies are done automagically by 'make dep', which also
# removes any old dependencies. DON'T put your own dependencies here
# unless it's something special (ie not a .c file).
#
# Note 2! The CFLAGS definitions are now in the main makefile...

O_TARGET := avalanche_vlynq.o
obj-$(CONFIG_MIPS_AVALANCHE_VLYNQ) +=  avalanche_vlynq.o
list-multi      := avalanche_vlynq.o

EXTRA_CFLAGS := -I$(TOPDIR)/include/asm/avalanche/generic/hal_modules -I$(TOPDIR)/include/asm/avalanche/generic 

export-objs := vlynq_drv.o 

avalanche_vlynq-objs := vlynq_drv.o  vlynq_hal.o  vlynq_init.o

include $(TOPDIR)/Rules.make

avalanche_vlynq.o: $(avalanche_vlynq-objs)
	$(LD) -r -o $@ $(avalanche_vlynq-objs)

clean:
	rm -f core *.o *.a *.s
