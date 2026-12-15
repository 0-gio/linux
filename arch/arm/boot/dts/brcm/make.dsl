ifeq "$(ADSL)" "ANNEX_A"
DSL_DEFS = "\#define ADSL_ANNEXA\\n"
endif
ifeq "$(ADSL)" "ANNEX_B"
DSL_DEFS = "\#define ADSL_ANNEXB\\n"
endif
ifeq "$(ADSL)" "ANNEX_C"
DSL_DEFS = "\#define ADSL_ANNEXC\\n"
endif
ifeq "$(BRCM_PHY_CO)" "y"
DSL_DEFS := $(DSL_DEFS)"\#define PHY_CO\\n"
endif

DSL_HDR = "\#include \"AdsPhyMemDefs.h\""
_dslmemdefs := $(DSL_DEFS)
DSL_DEFS := $(DSL_DEFS)$(DSL_HDR)

$(info $$DSL_DEFS is [${DSL_DEFS}])

# generated-y is currently not evaluated here, but keep it for documentational
# reasons.
generated-y += $(objtree)/include/generated/dts/dslmemdef.h

$(objtree)/include/generated/dts/dslmemdef.h: /dev/null FORCE
	$(call filechk,$(@F))

define filechk_dslmemdef.h
	( echo $(_dslmemdefs); \
	cat $(srctree)/$(BRCM_DTS_DIR)/AdsPhyMemDefs.h )
endef

# Add generated/dts/dslmemdef.h as dependency for all dtbs with a line like the
# following in each appropriate Makefile:
#    $(addprefix $(obj)/,$(dtb-y)): $(objtree)/include/generated/dts/dslmemdef.h

.PHONY: FORCE
FORCE: ;
