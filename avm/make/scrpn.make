KERNEL_IMG_NAME	:= .vmlinux

# k/gw >= v1.133 compatibility
#
# Arch mips' install target in v4.9 does not support installing a stripped
# kernel image, thus we enforce building arch/mips/boot/vmlinux.bin and request
# k/gw to install it into $(INSTALL_PATH)/boot/.
KGW_LINUX_INSTALL = install&vmlinux.bin
KGW_LINUX_IMAGE_OVERRIDE = arch/mips/boot/vmlinux.bin

.lha.options: $(LINUX_KERNEL_BUILDDIR)/System.map
	rm -f $@
	echo -e "-l \c" >> $@
	grep '[TA] _text' $< | sed -e's/[a-fA-F0-9]\(.*\) [TA] .*/0x8\1/g' | tr '\n' ' ' >> $@

	echo -e "-e \c" >> $@
	grep 'T kernel_entry' $< | sed -e's/[a-fA-F0-9]\(.*\) T .*/0x8\1/g' | tr '\n' ' ' >> $@

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/vmlinux
	@echo "  OBJCOPY $(notdir $<) -> $@"
	$(CROSS_COMPILE)objcopy --remove-section .note.gnu.build-id -S -O binary $< $@
	# fuer Binaer-Images die direkt gebootet werden und eine nachfolgendes FS haben
	@echo "  OBJCOPY $(notdir $<) -> $@.bss"
	$(CROSS_COMPILE)objcopy --remove-section .note.gnu.build-id --set-section-flags .bss=alloc,load,contents --set-section-flags .sbss=alloc,load,contents -S -O binary $< $@.bss
	# fuer dissassemble-helper in avmterm:
	echo `nm $< | grep "kallsyms_\(names\|token\|num_syms\|addresses\)"` >> $@
	echo `file -b -e elf $<` >>$@

# vim: set ft=make noexpandtab ts=8:
