ARCH		:= arm
CROSS_COMPILE	?= armeb-linux-
ARCH_UC		?= $(shell echo $(ARCH) | tr '[a-z]' '[A-Z]')
KERNEL_IMG_NAME	:= .image.urlader

START_SCRIPT_CAPI = $(FILESYSTEM)/etc/init.d/S17-capi
START_SCRIPT_PIGLET = $(FILESYSTEM)/etc/init.d/S11-piglet

.lha.options: $(LINUX_KERNEL_BUILDDIR)/System.map force
	echo -e "-l \c" >> $@
	grep 'T stext' $< | sed -e's/\(.*\) T .*/0x\1/g' | tr '\n' ' ' >> $@
	echo -e "-e \c" >> $@
	grep 'T stext' $< | sed -e's/\(.*\) T .*/0x\1/g' | tr '\n' ' ' >> $@

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/arch/arm/boot/zImage
	@echo "COPY $< -> $@" >&2
	cp $< $@


# Puma7 SDK ARM Kernel requires DOCSIS_SOC to be set; as this very Makefile is
# only used for armp7 kernel-layout based boards, use of the generic variable
# name is sufficient.
kernelvariables_extra += DOCSIS_SOC=PUMA7
kernelvariables_extra += KCFLAGS=-mno-unaligned-access

# vim: set ft=make noexpandtab ts=8:
