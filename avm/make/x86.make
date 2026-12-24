# Currently, the puma6 Linux tree is not out-of-tree build compatible
LINUX_KERNEL_BUILDDIR := $(LINUX_KERNEL_SOURCE)

# Disable timestamp in Linux config
KCONFIG_NOTIMESTAMP=yes
kernelvariables_extra += KCONFIG_NOTIMESTAMP

install: $(FILESYSTEM)/lib/firmware
$(FILESYSTEM)/lib/firmware:
	mkdir -p $@

START_SCRIPT_CAPI = $(FILESYSTEM)/etc/init.d/S17-capi
START_SCRIPT_PIGLET = $(FILESYSTEM)/etc/init.d/S11-piglet

ARCH_UC		:= 80386
KERNEL_IMG_NAME	:= .bzImage

.lha.options: /dev/null FORCE
	$(call filechk,lha.options)

filechk_lha.options = echo "-l 0x40b20000 -e 0x40b20000 -LE"

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/arch/x86/boot/bzImage
	$(call cmd_install,$<,$@)

.PHONY: FORCE
FORCE: ;
