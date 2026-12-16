include $(BRCM_DTS_DIR)/dts/make.dsl

dtb-y := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))
always	:=  $(dtb-y)

# Add generated/dts/dslmemdef.h as dependency to all DTBs
$(addprefix $(obj)/,$(dtb-y)): $(objtree)/include/generated/dts/dslmemdef.h

.PHONY: dtbs_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd

