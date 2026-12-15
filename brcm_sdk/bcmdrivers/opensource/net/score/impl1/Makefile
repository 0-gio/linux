# File: bcmdrivers/opensource/net/score/impl1/Makefile
#
# Makefile for the SCORE module
#
bcm_score-objs := score_main.o score_procfs.o score_qstat.o score_ct.o score_hw.o score_queue.o
obj-$(CONFIG_BCM_SCORE) += bcm_score.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD) 
ccflags-y += -I$(INC_BCMLIBS_PATH)
ccflags-y += -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMBOARDPARMS_PATH)/$(BRCM_BOARD) $(EXTRA_CFLAGS_RDPA) $(INC_RDP_FLAGS)
ccflags-y += -I$(INC_RDPA_MW_PATH)
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/char/archer/impl1
ccflags-y += -I$(INC_BRCMDRIVER_PRIV_PATH)/bcm963xx
ccflags-y += $(EXTRA_INCLUDES) $(INC_RDP_FLAGS)

ccflags-y += -Werror

clean:
	rm -f core *.ko *.o *.a *.s

