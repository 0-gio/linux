#
# drivers/char/vlynq/Makefile
#
# Makefile for the Linux VLYNQ char device drivers.
#

#PSP_KERNEL ?= PSP_KERNEL_03

#EXTRA_CFLAGS = -D$(PSP_KERNEL)

obj-y += vlynq.o
vlynq-objs := vlynq_drv.o pal_vlynq.o pal_vlynqDev.o pal_vlynqIoctl.o davinci_vlynq_setup.o

ifdef CONFIG_WLAN_VLYNQ_TEST
vlynq-objs += register_access.o 
vlynq-objs += morpheus_int_demo.o
endif

#PWD := $(shell pwd)
#all:
#	$(MAKE) CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) -C $(KERNELDIR) M=$(PWD) modules
#
#clean:
#	rm -f *.o *~ *.~* core .depend dep $(SRCS_OBJ)
#	rm -rf *.o *~ core .depend .*.cmd *.ko *.mod.c .tmp_versions
