#
# Makefile for the bcmlibs module
#

ifneq ($(strip $(CONFIG_BCM_PKTFWD)),)
    ccflags-y += -DBCM_PKTFWD
	# Enable credit based Host Flow Control
	ifneq ($(strip $(CONFIG_BCM_PKTFWD_FLCTL)),)
		ccflags-y += -DBCM_PKTFWD_FLCTL
	endif
endif # CONFIG_BCM_PKTFWD

bcmlibs-objs   := bcmlibs_module.o bit_pool_util.o
bcmlibs-objs   += bcm_pktfwd.o
bcmlibs-objs   += bcm_bitmap_utils.o
bcmlibs-objs   += bcm_bitmap_pool_utils.o

obj-$(CONFIG_BCM_LIBS) += bcmlibs.o

ccflags-y += -I. -I$(src)/../include/
ccflags-y += -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD)
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)

ccflags-y += -Werror -Wfatal-errors

clean:
	rm -f core *.ko *.o *.a *.s


bcm_headers_install:
	echo BCMLIBS installing header
	echo $(INSTALL_HEADERS_WITH_CP) ../include/* $(INC_BCMDRIVER_PATH)/include/
	$(INSTALL_HEADERS_WITH_CP) ../include/* $(INC_BCMDRIVER_PATH)/include/

.PHONY: bcm_headers_install

