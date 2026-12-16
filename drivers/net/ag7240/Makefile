
# Makefile for Ar7240 gigabit MAC and Phys
#

ENETDIR := $(src)

# ifeq ($(CONFIG_ATHRS16_PHY),y)
# ETH_CONFIG	:= _s16
# endif
# ifeq ($(CONFIG_ATHRS17_PHY),y)
# ETH_CONFIG	:= _s17
# endif
# ifeq ($(CONFIG_ATHRF1_PHY),y)
# ETH_CONFIG	:= _f1e
# endif
# ifeq ($(CONFIG_ATHRS_VIR_PHY),y)
# ETH_CONFIG	:= _vir
# endif
# ifeq ($(CONFIG_ATHRS27_PHY),y)
# ETH_CONFIG	:= _s27
# endif
# ifeq ($(CONFIG_ATHRS26_PHY),y)
# ETH_CONFIG	:= _s26
# endif
# ifeq ($(CONFIG_LANTIQ_11G_PHY),y)
# ETH_CONFIG	:= _11g
# endif

ETH_CONFIG	:= _s16
ETH_CONFIG2	:= _s27

ifneq ($(CONFIG_AG7240_GE0_IS_CONNECTED),n)
ATH_GMAC_GE0_IS_CONNECTED  := 1
ifeq  ($(CONFIG_MACH_AR924X),y)
ATH_GMAC_AR934x := 1
endif
endif

ifneq ($(CONFIG_AG7240_GE1_IS_CONNECTED),n)
ATH_GMAC_GE1_IS_CONNECTED  := 1
ifeq  ($(CONFIG_MACH_AR924X),y)
ATH_GMAC_AR934x := 1
endif
endif

ifneq ($(CONFIG_AG7240_GE0_IS_CONNECTED),n)
ifneq ($(CONFIG_AG7240_GE1_IS_CONNECTED),n)
ATH_GMAC_SUPPORT_DUAL_PHY := 1
# ifeq ($(CONFIG_ATHRS16_PHY),y)
# ETH_CONFIG2	:= _s16
# endif
# ifeq ($(CONFIG_ATHRS17_PHY),y)
# ETH_CONFIG2	:= _s17
# endif
# ifeq ($(CONFIG_ATHRF1_PHY),y)
# ETH_CONFIG2	:= _f1e
# endif
# ifeq ($(CONFIG_ATHRS_VIR_PHY),y)
# ETH_CONFIG2	:= _vir
# endif
# ifeq ($(CONFIG_ATHRS27_PHY),y)
# ETH_CONFIG2	:= _s27
# endif
# ifeq ($(CONFIG_ATHRS26_PHY),y)
# ETH_CONFIG2	:= _s26
# endif
# ifeq ($(CONFIG_LANTIQ_11G_PHY),y)
# ETH_CONFIG2	:= _11g
# endif
endif
endif

ifneq ($(CONFIG_ATHRS_HW_NAT),n)
ATH_GMAC_HW_NAT	:= 1
endif

ifneq ($(CONFIG_ATHRS_HW_ACL),n)
ATHRS_HW_ACL	:= 1
endif

ifneq ($(CONFIG_ATH_GMAC_HW_QOS),n)
ATH_GMAC_HW_QOS	:= 1
endif

ATH_GMAC_RX_TASKLET		:= 1
ATH_GMAC0_RXFCTL		:= 1
ATH_GMAC0_TXFCTL		:= 1
ATH_GMAC1_RXFCTL		:= 1
ATH_GMAC1_TXFCTL		:= 1

ifdef ($(CONFIG_AG7240_GE0_MII),y)
ATH_GMAC0_MII	:= 1
endif
ifdef ($(CONFIG_AG7240_GE0_RGMII),y)
ATH_GMAC0_RGMII	:= 1
endif
ifdef ($(CONFIG_AG7240_GE0_GMII),y)
ATH_GMAC0_GMII	:= 1
endif

ifdef ($(CONFIG_AG7240_GE1_MII),y)
ATH_GMAC1_MII	:= 1
endif
ifdef ($(CONFIG_AG7240_GE1_RGMII),y)
ATH_GMAC1_RGMII	:= 1
endif
ifdef ($(CONFIG_AG7240_GE1_GMII),y)
ATH_GMAC1_GMII	:= 1
endif
ifdef ($(CONFIG_GE1_EXTERNAL_PHY),y)
ATH_SWITCH_ONLY_MODE  := 1
endif


include ${ENETDIR}/Makefile.inc 
ifeq ($(ATH_GMAC_AR934x),1)


obj-m					:= athrs_gmac.o 
athrs_gmac-objs				:=  $(ACCEL-OBJS) $(PHY-OBJS) $(MAC-OBJS) athrs_mac.o athrs_mac_timer.o 

else

obj-$(CONFIG_AG7240)			+= athrs_gmac.o
obj-phy-$(CONFIG_MACH_AR7240)		+= ag7240.o
obj-phy-$(CONFIG_MACH_AR724x)		+= ag7240.o
obj-phy-$(CONFIG_AR7240_S26_PHY)	+= phys/ar7240_s26_phy.o
obj-phy-$(CONFIG_ATHRF1_PHY)            += phys/athrf1_phy.o
obj-phy-$(CONFIG_ATHRF2_PHY)            += phys/athrf2_phy.o
obj-phy-$(CONFIG_ATHRS27_PHY)           += phys/athrs27_phy.o
obj-phy-$(CONFIG_ATHRS16_PHY)		+= phys/athrs16_phy.o
obj-phy-$(CONFIG_ATHRS17_PHY)		+= phys/athrs17_phy.o
obj-phy-$(CONFIG_AR7242_S16_PHY)	+= phys/athrs16_phy.o
obj-phy-$(CONFIG_LANTIQ_11G_PHY)	+= phys/lantiq_11g_phy.o
obj-phy-$(CONFIG_AG7240_QOS)		+= athrs_qos.o vlan_igmp.o
obj-phy-$(CONFIG_AR7240_S26_VLAN_IGMP)	+= vlan_igmp.o
obj-phy-$(CONFIG_AR7240_S27_VLAN_IGMP)	+= vlan_igmp.o
obj-hw-nat-$(CONFIG_ATHRS_HW_NAT)	+= athrs_nf_nat.o athrs_hw_nat.o
obj-hw-acl-$(CONFIG_ATHRS_HW_ACL)	+= athrs_nf_acl.o athrs_hw_acl.o

obj-phy-$(CONFIG_MACH_AR934x) 	        += ag934x.o
obj-phy-$(CONFIG_MACH_HORNET)   	+= ag7240.o
obj-phy-$(CONFIG_AR8021_PHY)        	+= phys/ar8021_phy.o 
obj-phy-$(CONFIG_ATHRS_VIR_PHY)        	+= phys/athrs_vir_phy.o 

ifdef ATH_GMAC_TXQUEUELEN
EXTRA_CFLAGS = -DATH_GMAC_TXQUEUELEN=$$ATH_GMAC_TXQUEUELEN
else
# refer to ether_setup
EXTRA_CFLAGS = -DATH_GMAC_TXQUEUELEN=1000
endif

athrs_gmac-objs				:= $(obj-phy-y) athrs_mac.o athrs_mac_timer.o  athrs_phy_ctrl.o athrs_gmac_ctrl.o $(obj-hw-nat-y) $(obj-hw-acl-y)

endif

EXTRA_CFLAGS += -I ${ENETDIR}/include -I ${ENETDIR}/include/phys -I$(KERNELPATH)/arch/mips/include
EXTRA_CFLAGS += -Wall -Wextra

ifndef NO_PUSH_BUTTON
export NO_PUSH_BUTTON=1
endif

ifeq ($(strip ${NO_PUSH_BUTTON}), 1)
EXTRA_CFLAGS+= -DNO_PUSH_BUTTON=1
else
EXTRA_CFLAGS+= -DNO_PUSH_BUTTON=0
endif

clean:
	rm -f *.o *.ko 
	rm -f phys/*.o *.ko
ifneq ($(ACCEL-OBJS),)
	rm -f hwaccels/*.o
endif



