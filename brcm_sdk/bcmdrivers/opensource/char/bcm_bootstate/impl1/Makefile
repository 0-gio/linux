#
# Makefile for the bcm bootstate driver
#

obj-$(CONFIG_BCM_BOOTSTATE) += bcm_bootstate.o

ccflags-y += -I. -I$(src)/../include/
ccflags-y += -Werror -Wfatal-errors

clean:
	rm -f core *.ko *.o *.a *.s
