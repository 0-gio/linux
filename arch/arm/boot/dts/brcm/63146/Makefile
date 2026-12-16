include $(FULL_DTS_DIR)/dts/make.dsl

9$(CONFIG_BCM_CHIP_NUMBER).dtb := $(shell cp -f $(KERNEL_DIR)/include/generated/autoconf.h $(DTB_DIR)/linux_autoconf.h; \
	echo -e $(DSL_DEFS) > $(FULL_DTS_DIR)/dts/dslmemdef.h)

# Enables support for device-tree overlays
DTC_FLAGS := -@

dtb-y := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))
always  :=  $(dtb-y)

.PHONY:dtbs_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd linux_autoconf.h $(FULL_DTS_DIR)/dts/dslmemdef.h
