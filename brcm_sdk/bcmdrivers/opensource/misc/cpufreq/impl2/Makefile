#
# Makefile for the bcmsmc cpufreq module
#
obj-$(CONFIG_BCM_CPUFREQ) += bcmsmc-cpufreq.o

ccflags-y += -I. -I$(src)/../include/
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)

ccflags-y += -Werror -Wfatal-errors

clean:
	rm -f core *.ko *.o *.a *.s
