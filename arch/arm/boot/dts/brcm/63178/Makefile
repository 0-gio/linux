include $(BRCM_DTS_DIR)/make.dsl

DTC_INCLUDE += $(objtree)/include/ $(srctree)/include/

# Enables support for device-tree overlays
DTC_FLAGS := -@

dtb-y := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))
dtb-y += Fritz_Box_HW256-0.dtb Fritz_Box_HW256-1.dtb
always	:=  $(dtb-y)

# Add generated/dts/dslmemdef.h as dependency to all DTBs
$(addprefix $(obj)/,$(dtb-y)): $(objtree)/include/generated/dts/dslmemdef.h

.PHONY:dtbs_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd

