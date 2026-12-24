DTC_INCLUDE += $(objtree)/include/ $(srctree)/include/

# Enables support for device-tree overlays
DTC_FLAGS := -@

dtb-y := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))
dtb-y += Fritz_Box_HW290-0.dtb
dtb-y += Fritz_Box_HW313-0.dtb
always  :=  $(dtb-y)

.PHONY:dtsb_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd
