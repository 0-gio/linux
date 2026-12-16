##########################################################################################
#
#
#
##########################################################################################
.SILENT:

##### Include the make variables (CC, etc...) #####

AS              := $(CROSS_COMPILE)as
LD              := $(CROSS_COMPILE)ld
CC              := $(CROSS_COMPILE)gcc
AR              := $(CROSS_COMPILE)ar
OBJCOPY         := $(CROSS_COMPILE)objcopy
OBJDUMP         := $(CROSS_COMPILE)objdump
GREP		    := grep
TOUCH           := touch
RM              := rm
CAT				:= cat
CP              := cp
DD				:= dd
STAT			:= stat

HOSTCC			:= gcc -Wall
HOSTLD			:= gcc -Wall
HOSTCC_INCLUDE	:= -Iinclude -I$(AR7BIN_HOME)/$(KERNEL_LAYOUT)/include/linux

TARGET_HOME		:= $(shell pwd)

SRC_ARCH_DIR   		:= src/$(TARGET_CPU)

##########################################################################################

URLADER_CONF			:= $(URLADER)_config

URLADER_OBJ_DIR 		:= obj-urlader
SRC_DIR         		:= src

##########################################################################################
INCLUDE_DIRS := -I../../include -I../../include/$(TARGET_CPU) -Iinclude -I$(KERNEL_INCLUDE)

EXTRA_CFLAGS  =  $(INCLUDE_DIRS)

EXTRA_CFLAGS += -DURLADER -DURLADER_VERSION=$(URLADER_VERSION) \
			   	-DURLADER_CONFIG_SIZE=$(URLADER_CONFIG_SIZE) -DURLADER_CONFIG_VERSION=$(URLADER_CONFIG_VERSION) \
				-DURLADER_CONFIG_II_SIZE=$(URLADER_CONFIG_II_SIZE) \
				-DMTD_START_2=$(MTD_START_2) -DSYS_STACK_SIZE=$(SYS_STACK_SIZE) \
				-Dold_lfix

#DISASS_FLAGS = -b elf32-little --debugging --disassemble-all --line-numbers  -EL --source -w 
DISASS_FLAGS = --stabs --disassemble-all --line-numbers  --source -w 
SYMBOL_FLAGS = -t

######## DEBUG #########
#DEBUG_FLAGS   = -g -ggdb -DGDB
#LDFLAGS       = -X -N --cref

ifeq ($(URLADER_DEBUG),1)
EXTRA_CFLAGS += -DQUEUE_NAME
DEBUG_FLAGS   = -g -ggdb -DGDB
LDFLAGS       = -X -N --cref
else
EXTRA_CFLAGS += -DNDEBUG
LDFLAGS		  = -X -N -S 
endif

###################################### SPEZIFISCHE EINSTELLUNGEN ###########################################
ifneq ($(CONFIG_SWITCH_8216),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8216
endif
ifneq ($(CONFIG_SWITCH_8316),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8316
endif
ifneq ($(CONFIG_SWITCH_8030),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8030
endif

###################################### TARGET SPEZIFISCH ####################################################
	
include Makefile.$(TARGET_CPU)

##########################################################################################

URLADER_EXT_C_OBJS += \
		  	$(URLADER_OBJ_DIR)/crc32.o \
		  	$(URLADER_OBJ_DIR)/main.o \
		  	$(URLADER_OBJ_DIR)/printf.o 

URLADER_OBJS +=  $(URLADER_S_OBJS) $(URLADER_BASE_C_OBJS) $(URLADER_EXT_C_OBJS) $(URLADER_NET_C_OBJS)

##########################################################################################
# für depend
C_FILES    := $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_DIR)/%.c,$(URLADER_OBJS))
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_DIR)/%.S,$(URLADER_OBJS))
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_ARCH_DIR)/%.c,$(URLADER_ARCH_OBJS))
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_ARCH_DIR)/%.S,$(URLADER_ARCH_OBJS))
C_FILES    := $(shell for i in $(C_FILES) ; do if [ -f $$i ] ; then echo $$i ; fi ; done)
ESC_URLADER_OBJ_DIR  := $(shell echo $(URLADER_OBJ_DIR) | sed -e "s/\//\\\\\//g")

##########################################################################################
#
##########################################################################################
all: depend $(URLADER_OBJ_DIR) $(URLADER).elf $(URLADER).eva.pre
#	$(RM) -f $(URLADER).elf $(URLADER).xn

##########################################################################################
$(URLADER).elf: $(URLADER).xn $(URLADER_OBJS) $(URLADER_ARCH_OBJS) 
	$(LD) $(LDFLAGS) -T$(URLADER).xn -o $(URLADER).elf -Map $(URLADER).map $(OFORMAT) $(URLADER_OBJS) $(URLADER_ARCH_OBJS) $(LDLIB)
	$(OBJDUMP) --stabs --disassemble-all --line-numbers  --source -w $(URLADER).elf  > $(URLADER).dis
	$(OBJDUMP) $(SYMBOL_FLAGS) $(URLADER).elf  > $(URLADER).sym

##########################################################################################
$(URLADER).xn: include/link/$(URLADER_LINKFILE).h 
	$(HOSTCC) $(EXTRA_CFLAGS) -DOBJ_DIR=$(URLADER_OBJ_DIR) -Iinclude -P -E include/link/$(URLADER_LINKFILE).h >$(URLADER).xn

##########################################################################################
./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.c 
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader_loader' ...$(ECHO_END)
#	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -S $< -o $@.S 		# mit Assembler Output
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@ 
./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_ARCH_DIR)/%.c
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader_loader' ...$(ECHO_END)
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@ 

./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.S
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader_loader' ...$(ECHO_END)
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -D_ASSEMBLER_ -D_ASMLANGUAGE -DMIPS32SIM -c $< -o $@ 
./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_ARCH_DIR)/%.S
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader_loader' ...$(ECHO_END)
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -D_ASSEMBLER_ -D_ASMLANGUAGE -DMIPS32SIM -c $< -o $@ 

##########################################################################################
depend:
	$(RM) -f .depend
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -M $(C_FILES) | \
		sed -e "s/\(.*\):/$(ESC_URLADER_OBJ_DIR)\/\1:/g" >.depend


##########################################################################################
$(URLADER_OBJ_DIR):
	if [ ! -d $(URLADER_OBJ_DIR) ] ; then mkdir -p $(URLADER_OBJ_DIR) ; fi

##########################################################################################
clean: clean_urlader clean_urlader_config
	$(RM) -f *.flash
	$(RM) -f .depend
	$(RM) -f install
	$(RM) -f tools/*.hex
	$(RM) -f *.hex
	$(RM) -f *.elf
	$(RM) -f *.bin
	$(RM) -f *eva.pre
	$(RM) -f *eva.pre.unswapped
	$(RM) -f *update.pre
	$(RM) -f *.srec
	$(RM) -f *.map
	$(RM) -f *.iic
	$(RM) -f *.dis
	$(RM) -f *.rafi
	$(RM) -f *.tar.gz

##########################################################################################
clean_urlader:
	$(RM) -fr $(URLADER_OBJ_DIR)
	$(RM) -f $(URLADER)*.xn 
	$(RM) -f $(URLADER).???.update
	$(RM) -f $(TARGET_HOME)/include/$(URLADER_LINKFILE)_bin.h

##########################################################################################
clean_urlader_config:
	$(RM) -f $(URLADER_CONF).dis $(URLADER_CONF).map

##########################################################################################
clean_all: clean
	$(RM) -f *_config.pre *.sym Config.* *.xn

##########################################################################################
.PHONY: distribution tools install

##########################################################################################
-include .depend

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
