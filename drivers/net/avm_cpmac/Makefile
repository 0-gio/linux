#
# Makefile for the "cpmac" family network device drivers.
#

EXTRA_CFLAGS := -DCPMAC_SIGNAL_CONGESTION -DCPMAC_TX_TIMEOUT -DCPPHY_USE_SWITCH

# declare multi-module main driver.
obj-$(CONFIG_AVM_CPMAC)	+= avm_cpmac.o 

# cpphy modules linked to cpmac part because of difficulties using separate lib.a for cpphy */
avm_cpmac-y := cpmac_main.o cpmac_if.o cpphy_cppi.o cpphy_if.o cpphy_mdio.o \
			   cpphy_main.o cpphy_misc.o cpphy_adm6996.o cpmac_eth.o \
			   cpmac_sched.o cpphy_entry.o

EXTRA_CFLAGS	+= -DAVM_CPMAC_SWITCH_HWREV_LIST="\"79 84 94 95 101 102 103 104 105 107 110 111 115 117 119 120 121 122 125 126 127 \""
EXTRA_CFLAGS	+= -DAVM_CPMAC_VDSL_HWREV_LIST="\"105 \""
EXTRA_CFLAGS	+= -DAVM_CPMAC_NO_PHY0_HWREV_LIST="\"79 84 \""
EXTRA_CFLAGS	+= -DAVM_CPMAC_NO_PHY1_HWREV_LIST="\"K 58 60 61 64 65 66 78 \""
