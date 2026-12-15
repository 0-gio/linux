ARCH		:= arm
CROSS_COMPILE	?= armeb-linux-
ARCH_UC		?= $(shell echo $(ARCH) | tr '[a-z]' '[A-Z]')
KERNEL_IMG_NAME	:= .image.urlader

START_SCRIPT_CAPI = $(FILESYSTEM)/etc/init.d/S17-capi
START_SCRIPT_PIGLET = $(FILESYSTEM)/etc/init.d/S11-piglet

.lha.options: $(FILESYSTEM)/System.map
	echo -e "-l \c" >> $@
	grep 'T stext' $< | sed -e's/\(.*\) T .*/0x\1/g' | tr '\n' ' ' >> $@
	echo -e "-e \c" >> $@
	grep 'T stext' $< | sed -e's/\(.*\) T .*/0x\1/g' | tr '\n' ' ' >> $@

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/arch/arm/boot/zImage
	@echo "COPY $< -> $@" >&2
	cp $< $@


## Install puma_autoconf.h.$(KERNEL_LAYOUT).$(PRODUKTE) or
## puma_autoconf.h.$(KERNEL_LAYOUT), if available.
_puma_autoconf_h_src := $(LINUX_CONFIG)/puma_autoconf.h.$(kernel_layout_produkt_suffix)
_puma_autoconf_h_src += $(LINUX_CONFIG)/puma_autoconf.h.$(KERNEL_LAYOUT)
puma_autoconf_h_src = $(firstword $(wildcard $(_puma_autoconf_h_src) /non-existent/no-such-puma_autoconf.h))
puma_autoconf_h_dst = $(LINUX_KERNEL_SOURCE)/include/linux/puma_autoconf.h

$(puma_autoconf_h_dst): $(puma_autoconf_h_src)
	@echo "SYMLINK $< → $@"
	ln --force --symbolic --relative $< $@

depend update linux_all $(GPL_KERNEL_ARCHIVE): $(if $(wildcard $(puma_autoconf_h_src)),$(puma_autoconf_h_dst))


# Puma7 SDK ARM Kernel requires DOCSIS_SOC to be set;
# but set it only for Puma7 Boxes
kernelvariables_extra_Fritz_Box_HW233a += DOCSIS_SOC=PUMA7
kernelvariables_extra_Fritz_Box_HW233a += KCFLAGS=-mno-unaligned-access
kernelvariables_extra_Fritz_Box_HW252a += DOCSIS_SOC=PUMA7
kernelvariables_extra_Fritz_Box_HW252a += KCFLAGS=-mno-unaligned-access

# vim: set ft=make noexpandtab ts=8:
