#
# Makefile for the "cpmac" family network device drivers.
#

CFLAGS_cpphy_entry_low.o =
CFLAGS_cpphy_entry_low_switch.o = -DSWITCH
CFLAGS_cpphy_entry_high.o = -DHIGH_PHY
CFLAGS_cpphy_entry_high_switch.o = -DHIGH_PHY -DSWITCH

EXTRA_CFLAGS := -DCPMAC_SIGNAL_CONGESTION -DCPMAC_TX_TIMEOUT -DCPPHY_USE_SWITCH

# declare multi-module main driver.
obj-$(CONFIG_AVM_CPMAC)	+= avm_cpmac.o cpmac_eth.o cpmac_sched.o

# Commented out for now; we include the drivers in the kernel
# single module drivers for configuration
#obj-$(CONFIG_AVM_CPPHY_LOW)	+= cpphy_entry_low.o
#obj-$(CONFIG_AVM_CPPHY_LOW_SWITCH)	+= cpphy_entry_low_switch.o
#obj-$(CONFIG_AVM_CPPHY_HIGH)	+= cpphy_entry_high.o
#obj-$(CONFIG_AVM_CPPHY_HIGH_SWITCH)	+= cpphy_entry_high_switch.o

# cpphy modules linked to cpmac part because of difficulties using separate lib.a for cpphy */
avm_cpmac-y := cpmac_main.o cpmac_if.o cpphy_cppi.o cpphy_if.o cpphy_mdio.o cpphy_main.o cpphy_misc.o cpphy_adm6996.o

# linked additionally if cpphy modules are built-in
avm_cpmac-$(CONFIG_AVM_CPPHY_LOW)	+= cpphy_entry_low.o
avm_cpmac-$(CONFIG_AVM_CPPHY_LOW_SWITCH)	+= cpphy_entry_low_switch.o
avm_cpmac-$(CONFIG_AVM_CPPHY_HIGH)	+= cpphy_entry_high.o
avm_cpmac-$(CONFIG_AVM_CPPHY_HIGH_SWITCH)	+= cpphy_entry_high_switch.o
EXTRA_CFLAGS	+= -DAVM_CPMAC_SWITCH_HWREV_LIST="\"94 95 101 102 103 104 105 107 110 111 115 117 119 120 121 \""
EXTRA_CFLAGS	+= -DAVM_CPMAC_VDSL_HWREV_LIST="\"105 \""
