
ifdef CONFIG_SOC_GRX500
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW221.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW221-1.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW221-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW226.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW234.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW239.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW239-255.dtb
$(wildcard $(obj)/*.dtb): $(src)/hw221.dtsi
$(wildcard $(obj)/*.dtb): $(src)/grx_common.dtsi
$(wildcard $(obj)/*.dtb): $(src)/chip-grx350.dtsi
$(wildcard $(obj)/*.dtb): $(src)/xrx500_anywan_bc.dtsi
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225-1.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225-3.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225-4.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225-5.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW225-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW226-1.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW226-100.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW226-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW234-1.dtb
endif
ifdef CONFIG_SOC_GRX500_BOOTCORE
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0221.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0221-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0225.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0225-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0226.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0226-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0234.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0234-255.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0239.dtb
dtb-$(CONFIG_OF_AVM_DT) += Fritz_Box_HW0239-255.dtb
endif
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
