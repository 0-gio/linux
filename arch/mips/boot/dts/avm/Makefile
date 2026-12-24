# SPDX-License-Identifier: GPL-2.0

dtb-$(CONFIG_VR9) += Fritz_Box_HW185.dtb
dtb-$(CONFIG_VR9) += Fritz_Box_HW203.dtb
dtb-$(CONFIG_VR9) += Fritz_Box_HW212.dtb
dtb-$(CONFIG_VR9) += Fritz_Box_HW218.dtb

DTC_EXTRA_INCLUDE_PATH += arch/$(SRCARCH)/include
DTC_EXTRA_INCLUDE_PATH += arch/$(SRCARCH)/include/uapi
DTC_EXTRA_INCLUDE_PATH += include
DTC_EXTRA_INCLUDE_PATH += include/uapi

obj-y				+= $(dtb-y:.dtb=.dtb.o)

# Force kbuild to make empty built-in.o if necessary
obj-				+= dummy.o

always				:= $(dtb-y)
clean-files			:= *.dtb *.dtb.S
