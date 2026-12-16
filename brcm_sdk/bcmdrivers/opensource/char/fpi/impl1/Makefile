# File: bcmdrivers/opensource/char/fpi/impl1/Makefile
#
# Makefile for the Flow Provisioning Interface module
#

bcm_fpi-objs := fpi.o
ifneq ($(strip $(CONFIG_XFRM)),)
ifneq ($(strip $(CONFIG_BCM_SPU_HW_OFFLOAD)),)
bcm_fpi-objs += fpi_spu.o
endif
endif

bcm_fpi_blog-objs := fpi_blog.o

obj-$(CONFIG_BCM_FPI) += bcm_fpi.o
obj-$(CONFIG_BCM_FPI_BLOG) += bcm_fpi_blog.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BCMLIBS_PATH)

ccflags-y += -Werror -Wfatal-errors 

# heatmap: Add bcm_asan hooks for desired files
ifneq ($(strip $(CONFIG_BCM_HEATMAP_BLOG)),)
CFLAGS_fpi_blog.o   += $(HEATMAP_CFLAGS)
CFLAGS_fpi_spu.o    += $(HEATMAP_CFLAGS)
CFLAGS_fpi.o        += $(HEATMAP_CFLAGS)
endif # CONFIG_BCM_HEATMAP_BLOG

clean:
	rm -f core *.ko *.o *.a *.s



