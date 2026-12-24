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

ARCH_UC		?= $(shell echo $(ARCH) | tr '[a-z]' '[A-Z]')
KERNEL_IMG_NAME	?= .vmlinux

.lha.options: $(FILESYSTEM)/System.map FORCE
	$(call filechk,lha.options)

filechk_lha.options = gawk '$$2 == "T" && $$3 == "_stext" { printf "-l 0x%1$$s -e 0x%1$$s\n", $$1 }' < $<

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/vmlinux
	@echo "COPY (w/o .note.gnu.build-id) $< -> $@" >&2
	$(CROSS_COMPILE)objcopy --remove-section .note.gnu.build-id -S \
		-O binary $< $@
	# fuer dissassemble-helper in avmterm:
	echo `nm $< | grep "kallsyms_\(names\|token\|num_syms\|addresses\)"` >> $@
	echo `file -b -e elf $<` >>$@

install_add_file_helper: $(FILESYSTEM)/include/linux/autoconf.h
install_add_file_helper: $(FILESYSTEM)/build/include/linux/autoconf.h

$(FILESYSTEM)/build/include/linux/autoconf.h $(FILESYSTEM)/include/linux/autoconf.h: $(LINUX_KERNEL_BUILDDIR)/include/generated/autoconf.h FORCE
	$(call filechk,autoconf.h)

filechk_autoconf.h = cat < $<

.PHONY: FORCE
FORCE: ;
