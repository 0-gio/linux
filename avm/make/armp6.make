# Currently, the puma6 Linux tree is not out-of-tree build compatible
LINUX_KERNEL_BUILDDIR := $(LINUX_KERNEL_SOURCE)

# Somehow, 7zip is used for Puma 6 ARM kernel ...
SEVENZIP = $(GU_ROOT)/$(_7ZIP)
kernelvariables_extra += SEVENZIP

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

.lha.options: $(FILESYSTEM)/System.map
	$(call filechk,lha.options)

define filechk_lha.options
	( \
		sed -nre '/T stext/{ s/(.*) T .*/0x\1/g p }' \
		| tr "\n" " " \
		| xargs -I{} printf '-l {} -e {}\n' \
	)
endef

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

define filechk_autoconf.h
	cat
endef

FORCE: ;
