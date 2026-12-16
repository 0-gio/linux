ARCH		:= x86
ARCH_UC		:= 80386
CROSS_COMPILE	?= i686-linux-uclibc-
KERNEL_IMG_NAME	:= .image.urlader

START_SCRIPT_CAPI = $(FILESYSTEM)/etc/init.d/E41-capi
START_SCRIPT_PIGLET = $(FILESYSTEM)/etc/init.d/S11-piglet

.lha.options: $(MAKEFILES)
	@echo "  GEN     $@"
	rm -f $@
	echo "-l 0x40b20000 -e 0x40b20000 -LE" >> $@

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/arch/x86/boot/bzImage
	scripts/generate_atomp7_img.sh $< $@

# Disable '+' appended to not-properly-tagged Linux versions
MAKEFLAGS += LOCALVERSION=

# vim: set ft=make noexpandtab ts=8:
