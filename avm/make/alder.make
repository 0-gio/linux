ifneq ($(KGW_SUPPORTS_ARCH_KCONFIGS),)
  $(warning k/gw has learnt to search in avm/conf/$(ARCH)/ for your kernel configuration.)
  $(warning Please remove the related lines from $(lastword $(MAKEFILE_LIST)))
else
  # Until k/gw has learnt to search in linux/avm/conf/$(ARCH)/* for kconfig
  # files, hack the new alternative path for arm64 here.
  ifeq ($(ARCH),arm64)
    _new_AVM_KCONFIG_CONFIG := $(dir $(AVM_KCONFIG_CONFIG))$(ARCH)/$(notdir $(AVM_KCONFIG_CONFIG))
    $(warning Resetting AVM_KCONFIG_CONFIG from $(AVM_KCONFIG_CONFIG) to $(_new_AVM_KCONFIG_CONFIG))
    ifeq ($(wildcard $(_new_AVM_KCONFIG_CONFIG)),)
      $(error Missing $(ARCH) kernel configuration.  You might want to copy $(AVM_KCONFIG_CONFIG) to $(_new_AVM_KCONFIG_CONFIG))
    endif
    AVM_KCONFIG_CONFIG := $(_new_AVM_KCONFIG_CONFIG)
    _kconfig_config_absolute := $(abspath $(AVM_KCONFIG_CONFIG))
  endif
endif
