KERNEL_IMG_NAME := .vmlinux

START_SCRIPT_CAPI := $(FILESYSTEM)/etc/init.d/E41-capi
START_SCRIPT_PIGLET := $(FILESYSTEM)/etc/init.d/S11-piglet

define filechk_lha_options
	(set -e; \
	grep '[TA] _text' $< | sed -e's/\(.*\) [TA] .*/-l 0x\1/g' | tr -d '\n'; \
	echo -n ' '; \
	grep 'T kernel_entry' $< | sed -e's/\(.*\) T .*/-e 0x\1/g' | tr -d '\n' \
	) <$<
endef

.lha.options: $(LINUX_KERNEL_BUILDDIR)/System.map force
	$(call filechk,lha_options)

$(FILESYSTEM)/boot/uImage: $(LINUX_KERNEL_BUILDDIR)/arch/mips/boot/uImage linux_uImage
	$(call cmd_install, $<, $@)

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/vmlinux $(FILESYSTEM)/boot/uImage
	@echo "  OBJCOPY $(notdir $<) -> $@"
	$(CROSS_COMPILE)objcopy --remove-section .note.gnu.build-id -S -O binary $< $@
	# fuer dissassemble-helper in avmterm:
	echo `nm $< | grep "kallsyms_\(names\|token\|num_syms\|addresses\)"` >> $@
	echo `file -b -e elf $<` >>$@

RLX_ARCH_SYMLINK: install-kernel-module-build-environment
	$(call cmd_symlink, mips, $(INSTALL_KBUILD_PATH)/arch/rlx)

install: RLX_ARCH_SYMLINK linux_uImage $(FILESYSTEM)/boot/uImage
# vim: set ft=make noexpandtab ts=8:
