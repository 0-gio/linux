include $(BRCM_DTS_DIR)/make.dsl

dtb-y := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))
dtb-y += 96764REF1.dtb Fritz_Box_HW290-0.dtb
always  :=  $(dtb-y)

DTC_FLAGS += --symbols

# Add generated/dts/dslmemdef.h as dependency to all DTBs
$(addprefix $(obj)/,$(dtb-y)): $(objtree)/include/generated/dts/dslmemdef.h

.PHONY:dtsb_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd

