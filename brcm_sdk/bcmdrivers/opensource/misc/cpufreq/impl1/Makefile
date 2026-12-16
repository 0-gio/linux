#
# Makefile for the bcm63xx cpufreq module
#
obj-$(CONFIG_BCM_CPUFREQ) += bcm63xx-cpufreq.o

ccflags-y += -I. -I$(src)/../include/
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)

ccflags-y += -Werror -Wfatal-errors

clean:
	rm -f core *.ko *.o *.a *.s
