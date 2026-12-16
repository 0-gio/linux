# k/gw >= v1.133 compatibility
#
# Arch mips' install target in v4.9 does not support installing a stripped
# kernel image, thus we enforce building arch/mips/boot/vmlinux.bin and request
# k/gw to install it into $(INSTALL_PATH)/boot/.
KGW_LINUX_IMAGE_OVERRIDE = arch/mips/boot/vmlinux.bin
$(LINUX_KERNEL_BUILDDIR)/$(KGW_LINUX_IMAGE_OVERRIDE): linux_vmlinux.bin
# TODO[PHH]: combine `linux_vmlinux.bin` with Makefile:105 `linux_…&all`

define filechk_lha_options
	sed -r -n \
	-e 's/.(.*) T _text\>/--load-address 0x9\1 /' \
	-e 's/.(.*) T kernel_entry\>/--entry-address 0x9\1 /' \
	-e 'T next;H;: next;$$ {g;s/\s+/ /gp}' $<
endef

.lha.options: $(LINUX_KERNEL_BUILDDIR)/System.map FORCE
	$(call filechk,lha_options)

# vim: set ft=make noexpandtab ts=8:
