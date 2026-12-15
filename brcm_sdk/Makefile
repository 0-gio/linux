# Determine whether a -j flag was used explicitly.
# Note that this needs the -j to be standalone, ie not "-krj12".
# Post make-4.4.1 it could be derived from MAKEFLAGS instead.
JVAL := $(filter -j%,$(subst -j ,-j,$(shell tr '\0' ' ' </proc/$$PPID/cmdline)))

# An explicit -j (and optional -l) flag overrides the following.
# Otherwise, by default let make spawn 1 job per core.
# To set max jobs, specify on command line, BRCM_MAX_JOBS=8
# To also specify a max load, BRCM_MAX_JOBS="6 --max-load=3.0"
# To specify max load without max jobs, BRCM_MAX_JOBS=" --max-load=3.5"
ifneq ($(strip $(BRCM_MAX_JOBS)),)
  $(if $(JVAL),$(error Error: do not use both $(JVAL) and BRCM_MAX_JOBS))
  ACTUAL_MAX_JOBS := $(strip $(BRCM_MAX_JOBS))
else ifneq ($(strip $(JVAL)),)
  ACTUAL_MAX_JOBS := $(patsubst -j%,%,$(JVAL))
  $(if $(shell echo $(ACTUAL_MAX_JOBS) | tr -d [:digit:]),$(error Error: must provide a numeric value with -j))
else
  ACTUAL_MAX_JOBS := $(shell nproc)
endif

export ACTUAL_MAX_JOBS
JARG := $(if $(JVAL),,-j$(ACTUAL_MAX_JOBS))

BUILD_HOST := $(shell hostname --fqdn)
ifneq ($(wildcard /projects/bca/tools/nice_build/$(BUILD_HOST)),)
  NICE_BUILD := nice -n 10
else
  NICE_BUILD := 
endif

.PHONY: default
default:
	$(strip $(NICE_BUILD) $(MAKE) -f build/Makefile $(JARG) $(MAKEOVERRIDES) $(MAKECMDGOALS))

.PHONY: $(MAKECMDGOALS)
$(MAKECMDGOALS): default
