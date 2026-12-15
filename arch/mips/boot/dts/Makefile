ifeq ($(CONFIG_OF_AVM_DT),y)

# AVM product specific

# drgfly
dtb-$(CONFIG_SOC_QCA956X) += \
	Fritz_Box_HW219-0.dtb \
	Fritz_Box_HW240-0.dtb \
	Fritz_Box_HW241-0.dtb \
	Fritz_Box_HW263-0.dtb

# hbee
dtb-$(CONFIG_SOC_QCA953X) += \
	Fritz_Box_HW194-0.dtb \
	Fritz_Box_HW215-0.dtb \
	Fritz_Box_HW216-0.dtb \
	Fritz_Box_HW222-0.dtb

# wasp (CONFIG_SOC_AR934X)

# scrpn
dtb-$(CONFIG_SOC_QCA955X) += \
	Fritz_Box_HW200-0.dtb \
	Fritz_Box_HW205-0.dtb \
	Fritz_Box_HW206-0.dtb \
	Fritz_Box_HW206-1.dtb \
	Fritz_Box_HW206-7.dtb \
	Fritz_Box_HW214-0.dtb \
	Fritz_Box_HW238-0.dtb \
	Fritz_Box_HW254-0.dtb

dtb-$(CONFIG_OF_AVM_DT) += \
	Fritz_Box_HW190-0.dtb \
	Fritz_Box_HW201-1.dtb \
	Fritz_Box_HW201-2.dtb

else
dts-dirs	+= brcm
dts-dirs	+= cavium-octeon
dts-dirs	+= ingenic
dts-dirs	+= lantiq
dts-dirs	+= mti
dts-dirs	+= netlogic
dts-dirs	+= qca
dts-dirs	+= ralink
dts-dirs	+= xilfpga
endif

obj-y		:= $(addsuffix /, $(dts-dirs))

dtstree		:= $(srctree)/$(src)
dtb-$(CONFIG_OF_ALL_DTBS) := $(patsubst $(dtstree)/%.dts,%.dtb, $(foreach d,$(dts-dirs), $(wildcard $(dtstree)/$(d)/*.dts)))

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb *.dtb.S
