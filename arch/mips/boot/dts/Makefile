
ifdef CONFIG_VR9
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_3370-1.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_3370-2.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_3370.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_6840-1.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_6840-2.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_6840.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_7360.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW183.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW185.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW193.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW196.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW202.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW203.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW209.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW212.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW218.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW223.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW243.dtb
endif

ifdef CONFIG_AR9

endif

ifdef CONFIG_AR10
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW192.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW192_310.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW198.dtb
endif

ifdef CONFIG_SOC_AR724X
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW173.dtb

DTC_EXTRA_INCLUDE_PATH	+= arch/mips/include/asm/mach-ath79
DTC_EXTRA_CPP_FLAGS	+= -DCONFIG_SOC_AR724X
endif

ifdef CONFIG_SOC_AR934X
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW180.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW184.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW190.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW194.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW195.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW201.dtb

DTC_EXTRA_INCLUDE_PATH	+= arch/mips/include/asm/mach-ath79
DTC_EXTRA_CPP_FLAGS	+= -DCONFIG_SOC_AR934X
endif

ifdef CONFIG_SOC_QCA953X
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW215.dtb

DTC_EXTRA_INCLUDE_PATH	+= arch/mips/include/asm/mach-ath79
DTC_EXTRA_CPP_FLAGS	+= -DCONFIG_SOC_QCA953X
endif

ifdef CONFIG_SOC_QCA955X     
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW200.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW205.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW206.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW214.dtb

DTC_EXTRA_INCLUDE_PATH  += arch/mips/include/asm/mach-ath79
DTC_EXTRA_CPP_FLAGS	+= -DCONFIG_SOC_QCA955X
endif

ifdef CONFIG_SOC_QCA956X
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW217.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW219.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW219_310.dtb

DTC_EXTRA_INCLUDE_PATH	+= arch/mips/include/asm/mach-ath79
DTC_EXTRA_CPP_FLAGS	+= -DCONFIG_SOC_QCA956X
endif

ifdef CONFIG_FUSIV_VX185
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW191.dtb
dtb-$(CONFIG_OF_AVM_DT) := Fritz_Box_HW191_310.dtb
endif

# [GJu] FIXME diese Trees konnte ich nicht zuordnen
#dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_6840-1.dtb
#dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW201_1.dtb

DTC_EXTRA_INCLUDE_PATH += arch/$(SRCARCH)/include
DTC_EXTRA_INCLUDE_PATH += arch/$(SRCARCH)/include/uapi
DTC_EXTRA_INCLUDE_PATH += include
DTC_EXTRA_INCLUDE_PATH += include/uapi

targets += dtbs
targets += $(dtb-y)

# *.dtb used to be generated in the directory above. Clean out the
# old build results so people don't accidentally use them.
dtbs: $(addprefix $(obj)/, $(dtb-y))
	$(Q)rm -f $(obj)/../*.dtb

clean-files := $(obj)/*.dtb
