###############################################################################
#
# GLOBAL VARIABLES
#
###############################################################################

# --------- Compiler Settings ---------------------
COMPILER_VERSION := 211
ifeq ($(COMPILER_VERSION),211)
COMPILER_BASE         := ..\TOOLS\CR16C\IAR_V2.11A
CC                    := $(COMPILER_BASE)\cr16c\bin\icccr16c.exe
ASM                   := $(COMPILER_BASE)\cr16c\bin\acr16c.exe
LL                    := $(COMPILER_BASE)\common\bin\xlink.exe
COMPILER_LIBRARY_BASE := $(COMPILER_BASE)\cr16c\lib
COMPILER_INCLUDES_BASE:= $(COMPILER_BASE)\cr16c\inc
IAR_SYSTEM            := 6
OPTIMATION_LEVEL      := -z9
else
ifeq ($(COMPILER_VERSION),220)
COMPILER_BASE         := ..\TOOLS\CR16C\iar_v2.20
CC                    := $(COMPILER_BASE)\icccr16c.exe
ASM                   := $(COMPILER_BASE)\acr16c.exe
LL                    := $(COMPILER_BASE)\xlink.exe
COMPILER_LIBRARY_BASE := $(COMPILER_BASE)\lib
COMPILER_INCLUDES_BASE:= $(COMPILER_BASE)\inc
IAR_SYSTEM            := 7
OPTIMATION_LEVEL      := -Ohz
else
$(error WARNING: Wrong Compiler Version)
endif
endif

# --------- DEBUG ---------------------
ifeq ($(DEBUG),)
DEBUG=0
#DEBUG=1
endif
ifeq ($(DEBUG),1)
$(info -------------)
$(info DEBUG Version)
$(info -------------)
BASIC_COMPILER_OPTIONS := -DDEBUG
BASIC_ASSEMBLER_OPTIONS := -DDEBUG
else
$(info ---------------)
$(info RELEASE Version )
$(info ---------------)
BASIC_COMPILER_OPTIONS := -DNDEBUG
BASIC_ASSEMBLER_OPTIONS := -DNDEBUG
endif
# --------- Dependencies Settings ---------------------
DEPLIST := ..\TOOLS\RtxBuild\DepList.exe
SED     := ..\TOOLS\sed.exe
TOUCH   := ..\TOOLS\touch.bat
SVNREVISION := ..\TOOLS\tortoise\SubWCRev.exe
DEP_MAKEFILE := makefile001.@@@
BUILD_BAT := ..\build.bat

# --------- Code Settings ---------------------
OBJEXT  := r45
OBJDIR  := ..\$(TARGET_HARDWARE)$(TARGET_FIRMWARE)\OBJ
HEXDIR  := ..\$(TARGET_HARDWARE)$(TARGET_FIRMWARE)\HEX
LSTDIR  := ..\$(TARGET_HARDWARE)$(TARGET_FIRMWARE)\LST
NODE_NAME := dectfw_secondlevel_$(TARGET_HARDWARE)
FIRTS_LEVEL_NODE_NAME := dectfw_firstlevel_$(TARGET_HARDWARE)
BMCTYPE := SC14$(TARGET_HARDWARE)

# --------- Environment Settings ---------------------
SHELL := cmd.exe

###############################################################################
#
# OPTIONAL GLOBAL VARIABLES
#
###############################################################################
#AVM_PRODTEST := -DAVM_PRODTEST -DDEPLISTER
#ANALYZER_MODE_FEATURE := -DANALYZER_MODE_FEATURE
#ANALYZER_MODE_FP_STRIPPED := -DANALYZER_MODE_FP_STRIPPED
#ULE_FEATURE := -DULE_FEATURE
#ULE_FEATURE := -DULE_FEATURE -DULE_OLD_RTX_VARIANT
COMPILER_DEBUG := -r

ifneq ($(AVM_PRODTEST),)
$(info -------------)
$(info Produktionstest)
$(info -------------)
endif

################################################################
#
# TARGETS SPECIFIC VARIABLES
#
###############################################################################
DSP_STACK_CHECK_WORDS := -DDSP_STACK_CHECK_WORDS=0

ifeq ($(TARGET_HARDWARE),488)
    MODELMACRO := MEMORY_MODEL_LARGE
    DATA_MODEL := l
    EEPROM_SIZE := 0x1A
    DIP_DUMP := -DDIP_DUMP
    NO_PCM_DEBUG := -DNO_PCM_DEBUG
    FIRMWARE_NAME := dectfw_secondlevel_$(TARGET_HARDWARE)$(TARGET_FIRMWARE).hex
    FIRST_LEVEL_FIRMWARE_NAME := dectfw_firstlevel_$(TARGET_HARDWARE)
    ifeq ($(TARGET_FIRMWARE),rep)
        ANALYZER_MODE_FEATURE := -DANALYZER_MODE_FEATURE
    endif
else
ifeq ($(TARGET_HARDWARE),441)
    MODELMACRO := MEMORY_MODEL_LARGE
    DATA_MODEL := l
    EEPROM_SIZE := 0x1A 
    DIP_DUMP := -DDIP_DUMP 
    CODE_OVERLAY := -DCODE_OVERLAY
    NO_PCM_DEBUG := -DNO_PCM_DEBUG
    FIRMWARE_NAME := dectfw_secondlevel_$(TARGET_HARDWARE)$(TARGET_FIRMWARE).hex
    FIRST_LEVEL_FIRMWARE_NAME := dectfw_firstlevel_$(TARGET_HARDWARE)
    USE_SECOND_SLIC := -DUSE_SIGMA_DELTA -DUSE_CLASSD_INPUT -DSIGMA_DELTA_RATE_LOW -DUSE_PCM_TRANSMISSION_ALAW -DPOTS_CHIP_INTEGRATION -DSIGMA_DELTA_CCODE -DPFILT_V2 -DLINSHIFT -DFIR_INTERPOLATOR
    ifeq ($(TARGET_FIRMWARE),rep)
        ANALYZER_MODE_FEATURE := -DANALYZER_MODE_FEATURE
        ANALYZER_MODE_FP_STRIPPED := -DANALYZER_MODE_FP_STRIPPED
    endif
else
ifeq ($(TARGET_HARDWARE),434)
    MODELMACRO := MEMORY_MODEL_MEDIUM
    DATA_MODEL := m
    EEPROM_SIZE := 0x16
    CODE_OVERLAY := -DCODE_OVERLAY
    FIRMWARE_NAME := dectfw_secondlevel$(TARGET_FIRMWARE).hex
    FIRST_LEVEL_FIRMWARE_NAME := dectfw_firstlevel
    ifeq ($(TARGET_FIRMWARE),rep)
        ANALYZER_MODE_FEATURE := -DANALYZER_MODE_FEATURE
        ANALYZER_MODE_FP_STRIPPED := -DANALYZER_MODE_FP_STRIPPED
    endif
else 
    $(error WARNING: Wrong Target-Hardware)
endif
endif
endif


###############################################################################
#
# COMPILER, ASSEMBLER and LINKER OPTIONS
#
###############################################################################
BASIC_COMPILER_OPTIONS +=\
    -DPROM \
    -e \
    -D__CR16__ \
    -D$(BMCTYPE) \
    -DLMX4180 \
    -D$(MODELMACRO) \
    $(OPTIMATION_LEVEL) \
    -m$(DATA_MODEL) \
    -I..\include  \
    -I.. \
    -I..\common_src \
    -I..\universal_src \
    -I$(COMPILER_INCLUDES_BASE)\clib \
    -I$(COMPILER_INCLUDES_BASE)\dlib \
    -I$(COMPILER_INCLUDES_BASE) \
    -o$(OBJDIR) \
    $(COMPILER_DEBUG) \
    --diag_suppress=Pa039,Pe001 \
    -D_FP_ \
    -DJTAGTERMIO \
    -DGENERATE_SERVICETOOL_CONST \
    -DSC144 \
    -DSMSTE \
    -DSMSTE2 \
    -DLMX4180 \
    -DUSE_EEPROM_EMULATION \
    -DRTXOS_DEBUG__NO_EEPROM \
    -DAVM_STUB \
    -DSIZEOF_EEPROM_DEFAULTS=$(EEPROM_SIZE) \
    -DCATIQ \
    $(DIP_DUMP) \
    $(NO_PCM_DEBUG) \
    -DCONFIG_AVM_POWERMETER \
    $(CODE_OVERLAY) \
    $(AVM_PRODTEST) \
    $(ANALYZER_MODE_FEATURE) \
    $(ANALYZER_MODE_FP_STRIPPED) \
    $(ULE_FEATURE) \
	$(USE_SECOND_SLIC) \
	$(DSP_STACK_CHECK_WORDS) \
	$(DSP_CONTEXT_SAVES)

BASIC_LINKER_OPTIONS :=\
    -f ..\$(TARGET_HARDWARE)\$(NODE_NAME).xcl \
    -o $(HEXDIR)\\$(NODE_NAME)$(TARGET_FIRMWARE).hex2 \
    -l $(HEXDIR)\\$(NODE_NAME)$(TARGET_FIRMWARE).map \
    -C $(COMPILER_LIBRARY_BASE)\\clib\clcr16cn$(DATA_MODEL).r45 \
    -I$(COMPILER_LIBRARY_BASE)\clib      \
    -I$(COMPILER_LIBRARY_BASE)\dlib      \
    -I..                           \

FIRST_LEVEL_LINKER_OPTIONS :=\
    -f ..\$(TARGET_HARDWARE)\$(FIRTS_LEVEL_NODE_NAME).xcl \
    -o $(HEXDIR)\\$(FIRTS_LEVEL_NODE_NAME)$(FIRSTLEVEL_MODE).hex2 \
    -l $(HEXDIR)\\$(FIRTS_LEVEL_NODE_NAME)$(FIRSTLEVEL_MODE).map \
    -C $(COMPILER_LIBRARY_BASE)\\clib\clcr16cnm.r45 \
    -I$(COMPILER_LIBRARY_BASE)\lib \
    -I$(COMPILER_LIBRARY_BASE)\clib \
    -I$(COMPILER_LIBRARY_BASE)\dlib \
    -I$(OBJDIR) \


BASIC_ASSEMBLER_OPTIONS +=\
    -DPROM \
    -DINITTESTMODE \
    -I$(COMPILER_LIBRARY_BASE)\inc\clib \
    -I$(COMPILER_LIBRARY_BASE)\inc\dlib \
    -D$(MODELMACRO) \
    -D$(BMCTYPE) \
    -D__CR16__ \
    -o$(OBJDIR) \
    $(COMPILER_DEBUG) \
    -DJTAGTERMIO \
    -DAVM_STUB \
    -DSIZEOF_EEPROM_DEFAULTS=$(EEPROM_SIZE) \
    -DCATIQ \
    -DNO_PCM_DEBUG \
    $(AVM_PRODTEST) \
    $(USE_SECOND_SLIC) \
    $(ANALYZER_MODE_FEATURE) \
    $(ANALYZER_MODE_FP_STRIPPED) \
    $(ULE_FEATURE) \
	$(USE_SECOND_SLIC) \
	$(DSP_STACK_CHECK_WORDS) \

FIRST_LEVEL_ASSEMBLER_OPTIONS := \
    -DPROM \
    -DINITTESTMODE \
    -I$(COMPILER_LIBRARY_BASE)\inc\clib \
    -I$(COMPILER_LIBRARY_BASE)\inc\dlib \
    -DMEMORY_MODEL_MEDIUM  \
    -D$(BMCTYPE) \
    -D__CR16__ \
    -o$(OBJDIR) \
    $(COMPILER_DEBUG) \
    -DJTAGTERMIO \
    -DAVM_BOOTLDR \
    
ifeq ($(FIRSTLEVEL_MODE),slow)
FIRST_LEVEL_ASSEMBLER_OPTIONS += \
    -DSLOW_MODE
FIRSTLEVEL_MODE_POSTFIX := _$(FIRSTLEVEL_MODE)
#$(info ------$(FIRST_LEVEL_ASSEMBLER_OPTIONS)-------)
endif



###############################################################################
#
# GENERATING ASSEMBLER LIST FILES
#
###############################################################################
# BASIC_COMPILER_OPTIONS += -lA $(LSTDIR)

###############################################################################
#
# DEPENDENCIES INCLUDE
#
###############################################################################
-include depend.$(TARGET_HARDWARE)

###############################################################################
#
# C SOURCE FILES
#
###############################################################################
C_SRC := $(wildcard *.c)
C_SRC += ../$(TARGET_HARDWARE)/map_$(TARGET_HARDWARE).c 
ifeq ($(TARGET_FIRMWARE),rep)
	C_SRC += $(wildcard ../universal_src/*.c)
endif
#$(info C_SRC $(C_SRC))
 
###############################################################################
#
# H SOURCE FILES
#
###############################################################################
H_SRC := $(wildcard *.h)
H_SRC += $(wildcard ../$(TARGET_HARDWARE)/*.h)
ifeq ($(TARGET_FIRMWARE),rep)
	H_SRC += $(wildcard ../universal_src/*.h)
endif
#$(info H_SRC $(H_SRC))

###############################################################################
#
# ASSEMBLER SOURCE FILES
#
###############################################################################
ASM_SRC := cstart.s45 
ifeq ($(TARGET_HARDWARE),434)
ASM_SRC += dsp_prg_434.s45 
else
ASM_SRC += dsp_prg.s45 
endif

FIRST_LEVEL_ASM_SRC := ..\$(TARGET_HARDWARE)\boot_$(TARGET_HARDWARE).s45 

###############################################################################
#
# TARGET SPECIFIC OBJECT FILES
#
###############################################################################
OBJ := $(addprefix $(OBJDIR)\,$(notdir $(C_SRC:.c=.r45)))
OBJ += $(addprefix $(OBJDIR)\,$(ASM_SRC:.s45=.r45))

FIRST_LEVEL_OBJ := $(addprefix $(OBJDIR)\,$(notdir $(FIRST_LEVEL_ASM_SRC:.s45=.r45)))

###############################################################################
#
# BUILD RULES
#
###############################################################################
$(OBJDIR)\\%.r45 : %.c makefile $(BUILD_BAT)
	@echo (CC) $<
	@$(CC) $(BASIC_COMPILER_OPTIONS) --silent $<

$(OBJDIR)\\%.r45 : ..\$(TARGET_HARDWARE)\%.c makefile $(BUILD_BAT)
	@echo (CC) $<
	@$(CC) $(BASIC_COMPILER_OPTIONS) --silent $<

$(OBJDIR)\\%.r45 : ..\universal_src\%.c makefile $(BUILD_BAT)
	@echo (CC) $<
	@$(CC) $(BASIC_COMPILER_OPTIONS) --silent $<

$(OBJDIR)\\%.r45 : %.s45 makefile $(BUILD_BAT)
	@echo (ASM) $<
	@$(ASM) $< $(BASIC_ASSEMBLER_OPTIONS) --silent
   
$(OBJDIR)\\%.r45 : $(FIRST_LEVEL_ASM_SRC) makefile $(BUILD_BAT)
	@echo (ASM) $<
	@$(ASM) $< $(FIRST_LEVEL_ASSEMBLER_OPTIONS)

set_date_time: makefile $(BUILD_BAT)
	@$(TOUCH) projcfg.c

###############################################################################
#
# TARGETS
#
###############################################################################
dep.make: makefile $(C_SRC) $(H_SRC)  $(BUILD_BAT)
	@echo $(BASIC_COMPILER_OPTIONS) -D__IAR_SYSTEMS_ICC__=$(IAR_SYSTEM) > $(DEP_MAKEFILE)
	@if exist depend.$(TARGET_HARDWARE) del depend.$(TARGET_HARDWARE)
	@for %%i in ($(C_SRC)) do \
	@$(DEPLIST) $(DEP_MAKEFILE) %%i
	@$(SED) "s/.*OBJEXT.*/$$\(OBJDIR\)\\&/g" DepList.mak > depend.$(TARGET_HARDWARE)
	@if exist DepList.mak del DepList.mak
	@if exist $(DEP_MAKEFILE) del $(DEP_MAKEFILE)

makedirs: makefile  $(BUILD_BAT)
	@if not exist $(OBJDIR)\nul mkdir $(OBJDIR)
	@if not exist $(LSTDIR)\nul mkdir $(LSTDIR)
	@if not exist $(HEXDIR)\nul mkdir $(HEXDIR)
  
clean: makefile  $(BUILD_BAT)
	@if exist $(OBJDIR) rd /s /q $(OBJDIR)
	@if exist $(HEXDIR) rd /s /q $(HEXDIR)
	@if exist $(LSTDIR) rd /s /q $(LSTDIR)
	@if exist depend.$(TARGET_HARDWARE) del depend.$(TARGET_HARDWARE)
	@echo Clean target $(BMCTYPE) successfully

all: makedirs set_date_time $(OBJ) ..\$(TARGET_HARDWARE)\$(NODE_NAME).xcl
	@echo #######################################################################
	@echo      Linking   $(NODE_NAME)$(TARGET_FIRMWARE).hex                  
	@echo #######################################################################
	@$(LL) $(BASIC_LINKER_OPTIONS) $(OBJ)
	@copy $(HEXDIR)\$(NODE_NAME)$(TARGET_FIRMWARE).hex ..\..\firmware\$(FIRMWARE_NAME)

firstlevel: makedirs $(FIRST_LEVEL_OBJ) ..\$(TARGET_HARDWARE)\$(FIRTS_LEVEL_NODE_NAME).xcl
	@echo #######################################################################
	@echo      Linking   $(FIRTS_LEVEL_NODE_NAME)$(FIRSTLEVEL_MODE).hex                  
	@echo #######################################################################
	@$(LL) $(FIRST_LEVEL_LINKER_OPTIONS) $(FIRST_LEVEL_OBJ)
	@copy $(HEXDIR)\$(FIRTS_LEVEL_NODE_NAME)$(FIRSTLEVEL_MODE).hex ..\..\firmware\$(FIRST_LEVEL_FIRMWARE_NAME)$(FIRSTLEVEL_MODE_POSTFIX).hex

info: 
ifneq ($(USE_SECOND_SLIC),)
	@echo ----------- USE_SECOND_SLIC -----------
	@for %%i in ($(USE_SECOND_SLIC)) do @echo %%i
endif
	@echo ----------- BASIC_COMPILER_OPTIONS -----------
	@for %%i in ($(BASIC_COMPILER_OPTIONS)) do @echo %%i
	@echo ----------- C_SRC -----------
	@for %%i in ($(C_SRC)) do @echo %%i
	@echo ----------- H_SRC -----------
	@for %%i in ($(H_SRC)) do @echo %%i
