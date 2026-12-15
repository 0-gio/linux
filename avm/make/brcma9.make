KERNEL_IMG_NAME := .vmlinux

START_SCRIPT_CAPI := $(FILESYSTEM)/etc/init.d/E41-capi
START_SCRIPT_PIGLET := $(FILESYSTEM)/etc/init.d/S11-piglet

ADD_FILE_HELPER := $(wildcard add_file_helper/*)
ADD_FILE_HELPER := $(wildcard scripts/add-file-helper/*)

.lha.options: $(LINUX_KERNEL_BUILDDIR)/System.map
	$(Q)echo "-l 0x00008000 -e 0x00008000" > $@

$(FILESYSTEM)/$(KERNEL_IMG_NAME): $(LINUX_KERNEL_BUILDDIR)/vmlinux $(FILESYSTEM)/usr/src/sdk
	@echo "  OBJCOPY $(notdir $<) -> $@"
	$(CROSS_COMPILE)objcopy --remove-section .note.gnu.build-id -S -O binary $< $@
	# fuer dissassemble-helper in avmterm:
	echo `nm $< | grep "kallsyms_\(names\|token\|num_syms\|addresses\)"` >> $@
	echo `file -b -e elf $<` >>$@


kernel: bcm_kernel
$(call gpl_package_destdir,linux): bcm_kernel

# KERNEL_DIR is an ugly Broadcom redefinition for srctree.  Unfortunately, we
# have to keep it to not break the BCM stuff.
export KERNEL_DIR := $(CURDIR)/$(LINUX_KERNEL_SOURCE)

SDK_DIR := $(KERNEL_DIR)/brcm_sdk
BUILD_DIR := $(SDK_DIR)
export PROFILE := 963138BGWV_FB7569

PROFILE_SUFFIX := $(firstword $(GU_PRODUCT) $(GU_KL))

override PROFILE_FILE := $(SDK_DIR)/963138BGWV_$(PROFILE_SUFFIX)

include $(SDK_DIR)/make.common
export CROSS_COMPILE

export INC_BCMDRIVER_PATH
export INC_BCMLIBS_PATH
export BUILD_ETHTOOL

# gibts da einen besseren ort für?
export CXX := $(CROSS_COMPILE)g++

export INC_UTILS_PATH INC_FLASH_PATH INC_SPI_PATH

kernelvariables_extra += INC_BCMDRIVER_PATH=$(INC_BCMDRIVER_PATH:$(KERNEL_DIR)/%=%) BUILD_ETHTOOL=$(BUILD_ETHTOOL) CXX=$(CXX) INC_UTILS_PATH=$(INC_UTILS_PATH:$(KERNEL_DIR)/%=%) INC_FLASH_PATH=$(INC_FLASH_PATH:$(KERNEL_DIR)/%=%) INC_SPI_PATH=$(INC_SPI_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += BRCM_BOARD=$(BRCM_BOARD)
kernelvariables_extra += BRCM_CHIP=$(BRCM_CHIP)
kernelvariables_extra += SHARED_DIR=$(SHARED_DIR:$(KERNEL_DIR)/%=%)
kernelvariables_extra += REL_INC_BRCMSHARED_PUB_PATH=$(INC_BRCMSHARED_PUB_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += REL_INC_BRCMSHARED_PRIV_PATH=$(INC_BRCMSHARED_PRIV_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += REL_INC_BRCMDRIVER_PRIV_PATH=$(INC_BRCMDRIVER_PRIV_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += REL_INC_BRCMDRIVER_PUB_PATH=$(INC_BRCMDRIVER_PUB_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += REL_BRCMDRIVERS_DIR=$(BRCMDRIVERS_DIR:$(KERNEL_DIR)/%=%)
kernelvariables_extra += INC_BRCMBOARDPARMS_PATH=$(INC_BRCMBOARDPARMS_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += INC_BRCMSHARED_PUB_PATH=$(INC_BRCMSHARED_PUB_PATH:$(KERNEL_DIR)/%=%)
kernelvariables_extra += BCM_KF=y

$(SDK_DIR)/bcmdrivers/Makefile.autogen:
	$(MAKE) -C $(SDK_DIR)/build BUILD_DIR=$(SDK_DIR) PROFILE_FILE=$(PROFILE_FILE) version_info
	$(MAKE) -C $(SDK_DIR)/bcmdrivers version_info

bcm-header-dirs := $(INC_BRCMSHARED_PUB_PATH)/$(BRCM_BOARD) \
		$(INC_BRCMSHARED_PUB_PATH)/pmc \
		$(INC_BRCMSHARED_PUB_PATH)/drv/phys \
		$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) \
		$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD) \
		$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) \
		$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc \
		$(BRCMDRIVERS_DIR)/opensource/phy \
		$(BRCMDRIVERS_DIR)/broadcom/char/wlcsm_ext/impl1/include \
		$(BRCMDRIVERS_DIR)/opensource/misc/pmc/impl1 \
		$(BRCMDRIVERS_DIR)/opensource/misc/pmc/impl1/$(BRCM_CHIP) \
		$(KERNEL_DIR)/bcmkernel/include

bcm_kernel: $(SDK_DIR)/bcmdrivers/Makefile.autogen
	@echo "BCMDRIVERS AUTOGEN DONE"

install: $(FILESYSTEM)/usr/src/sdk

.PHONY: $(FILESYSTEM)/usr/src/sdk
$(FILESYSTEM)/usr/src/sdk:
	$(call cmd_install,$(PROFILE_FILE),$@/$(PROFILE))
	$(call cmd_install,$(SDK_DIR)/make.common,$@/make.common)
	$(call cmd_install,$(SDK_DIR)/make.toolchain,$@/make.toolchain)
	$(call cmd_install,$(SDK_DIR)/version.make,$@/version.make)
	$(call cmd_install,$(SDK_DIR)/make.deprules,$@/make.deprules)

copy_recursively = $(cpio) --pass-through --unconditional --make-directories --dereference --preserve-modification-time $(1)

install_linux_stuff: install-brcm-build-environment

# Newer versions of kernel-/gu-wrapper will override this
INSTALL_KBUILD_PATH ?= $(CURDIR)/$(FILESYSTEM)/build

.PHONY: install-brcm-build-environment
install-brcm-build-environment: install-kernel-module-build-environment
	$(Q)echo "  INSTALL BRCM BUILD ENVIRONMENT"
	cd $(SDK_DIR) && ( \
	   find bcmdrivers shared -path bcmdrivers/broadcom/net/wl -prune -o -name '*.h' -type f \
	) | $(call copy_recursively,$(INSTALL_KBUILD_PATH)/brcm_sdk)
	cd $(SDK_DIR) && ( \
	   find bcmdrivers/broadcom/net/wl -name '*.h' -type f \
	) | $(call copy_recursively,$(INSTALL_MOD_PATH)/usr/src/sdk/wl_headers/)
	cd $(KERNEL_DIR) && ( \
	   find bcmkernel -name '*.h' -type f \
	) | $(call copy_recursively,$(INSTALL_KBUILD_PATH))

.PHONY: bcmdrivers_clean
bcmdrivers_clean:
	$(MAKE) -C $(SDK_DIR)/bcmdrivers cleanlinks

.clean.files += $(SDK_DIR)/bcmdrivers/Kconfig.autogen
.clean.files += $(SDK_DIR)/bcmdrivers/Makefile.autogen

.clean.files += $(SDK_DIR)/build/.done_bcmdrivers_autogen
.clean.files += $(SDK_DIR)/build/.done_create_install
.clean.files += $(SDK_DIR)/build/.done_pre_kernelbuild

clean: bcmdrivers_clean
