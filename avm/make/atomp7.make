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

INSTALL_DTBS_PATH ?= $(INSTALL_PATH)

bzImage = $(LINUX_KERNEL_BUILDDIR)/arch/x86/boot/bzImage

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(bzImage) | linux_dtbs_install
	scripts/generate-efifs --kernel=$< --output=$@ --dtbs-root=$(INSTALL_DTBS_PATH)

# Disable '+' appended to not-properly-tagged Linux versions
MAKEFLAGS += LOCALVERSION=

# vim: set ft=make noexpandtab ts=8:
