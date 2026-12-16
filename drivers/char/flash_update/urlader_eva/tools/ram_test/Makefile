##########################################################################################
#
#
#
##########################################################################################
#.SILENT:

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

##########################################################################################
URLADER_CONFIG_SIZE		:= 1020
URLADER_CONFIG_II_SIZE  := 1152
URLADER_CONFIG_VERSION 	:= 2

SYS_STACK_SIZE			:= 0x4000

RAMTEST         		:= ramtest

RAMTEST_OBJ_DIR 		:= obj-ramtest
SRC_DIR         		:= src

##########################################################################################
INCLUDE_DIRS := -I../../include -I../../include/$(TARGET_CPU) -Iinclude -I$(KERNEL_INCLUDE)

EXTRA_CFLAGS  = -DEL -DURLADER $(INCLUDE_DIRS) -DURLADER_CONFIG_SIZE=$(URLADER_CONFIG_SIZE) -DSEARCH_TFFS \
				-DSYS_STACK_SIZE=$(SYS_STACK_SIZE) -DURLADER_CONFIG_II_SIZE=$(URLADER_CONFIG_II_SIZE)

#DISASS_FLAGS = -b elf32-little --debugging --disassemble-all --line-numbers  -EL --source -w 
DISASS_FLAGS = -b elf32-little --stabs --disassemble-all --line-numbers  -EL --source -w 
SYMBOL_FLAGS = -t

######## DEBUG #########
ifeq ($(URLADER_DEBUG),1)
EXTRA_CFLAGS += -DQUEUE_NAME
DEBUG_FLAGS   = -g -ggdb -DGDB
LDFLAGS       = -EL -X -N --cref
else
GCC_FLAGS     = -Os
EXTRA_CFLAGS += -DNDEBUG
LDFLAGS		  = -EL -X -N -S 
endif


###################################### TARGET SPEZIFISCH ####################################################
######## ######## MIPS UR8 ######### ######## 
ifeq ($(TARGET_CPU),ur8)
URLADER_LINKFILE   	 = ur8_link
URLADER_START_ADDR := 0x941646E0

EXTRA_CFLAGS += -DCONFIG_MIPS_UR8 -DSTART_ADDR=$(URLADER_START_ADDR)  #-DTEST_URLADER

ifeq ($(URLADER_DEBUG),1)
DEBUG_FLAGS  += -G 0 
endif

DISASS_FLAGS += --disassembler-options=reg-names=mips32 --disassembler-options=cp0-names=mips32 
GCC_FLAGS	 += -march=4kc -mtune=mips32 

######## MIPS DEBUG #########
CFLAGS        = $(DEBUG_FLAGS) $(GCC_FLAGS) -Wall -Wno-trigraphs -mno-abicalls -fno-pic -nostdlib -fno-builtin -nostdinc
AFLAGS        = $(GCC_FLAGS) -Wall -Wno-trigraphs -nostdinc -mno-abicalls -fno-pic -nostdlib
OFORMAT       = --oformat elf32-tradlittlemips

endif  # ifeq ($(TARGET_CPU),ur8)

######## ######## MIPS ######### ######## 
ifeq ($(TARGET_CPU),mipsel)
URLADER_LINKFILE   = ar7_link
URLADER_START_ADDR := 0x941646E0

EXTRA_CFLAGS += -DCONFIG_MIPS_AR7 -DSTART_ADDR=$(URLADER_START_ADDR)

ifeq ($(URLADER_DEBUG),1)
DEBUG_FLAGS  += -G 0 
endif

DISASS_FLAGS += --disassembler-options=reg-names=mips32 --disassembler-options=cp0-names=mips32 
GCC_FLAGS	 += -march=4kc 

######## MIPS DEBUG #########
CFLAGS        = $(DEBUG_FLAGS) $(GCC_FLAGS) -Wall -Wno-trigraphs -mno-abicalls -fno-pic -nostdlib -fno-builtin -nostdinc
AFLAGS        = $(GCC_FLAGS) -Wall -Wno-trigraphs -nostdinc -mno-abicalls -fno-pic -nostdlib
OFORMAT       = --oformat elf32-tradlittlemips

endif  # ifeq ($(TARGET_CPU),mipsel)

######## ######## ARM (UBIK2) ######### ######## 
ifeq ($(TARGET_CPU),arm946e)
URLADER_LINKFILE   = arm946e_link
URLADER_START_ADDR := 0x10600000

EXTRA_CFLAGS += -DARM946e -DSTART_ADDR=$(URLADER_START_ADDR)

DISASS_FLAGS +=
GCC_FLAGS    += -march=armv5te -mlittle-endian -fomit-frame-pointer 
				#-mthumb-interwork 	funktioniert nicht mit der vorhandenen libgcc.a
LDLIB		  = libgcc.a

CFLAGS        = $(DEBUG_FLAGS) $(GCC_FLAGS) -Wall -fno-builtin -nostdinc
AFLAGS        = $(GCC_FLAGS) -D__ASSEMBLY__ -Wall -Wno-trigraphs 
OFORMAT		  = 

######## ARM DEBUG #########
ifneq ($(URLADER_DEBUG),1)
GCC_FLAGS    += -Os
endif

endif 	# ifeq ($(TARGET_CPU),arm946e)

######## ######## DaVinci ######### ######## 
ifeq ($(TARGET_CPU),arm926)
URLADER_LINKFILE   = arm926_link
URLADER_START_ADDR := 0x80600700

EXTRA_CFLAGS += -DARM926 -DSTART_ADDR=$(URLADER_START_ADDR)

ifeq ($(ARM_UART_LOADER),1)
EXTRA_CFLAGS += -DARM_UART_LOADER -DARM_EXT_C
endif
ifneq ($(ARM_UART_LOADER),1)
EXTRA_CFLAGS += -DARM_EXT_C
endif

DISASS_FLAGS +=
GCC_FLAGS    = -march=armv4 -mlittle-endian -fomit-frame-pointer -fno-strict-aliasing -fno-common \
			   -ffixed-r8 -msoft-float -ffreestanding -isystem -pipe \
			   -Wall -Wstrict-prototypes 

				#-mthumb-interwork 	funktioniert nicht mit der vorhandenen libgcc.a 
#LDLIB		 = $(FRITZ_BOX_BUILD_DIR)/base_arm926_build/toolchain/build_arm_nofpu/staging_dir/lib/gcc/arm-linux-uclibc/3.4.6/libgcc.a
LDLIB		 = ~/bin/arm926/lib/gcc/arm-linux-uclibc/3.4.6/libgcc.a

CFLAGS       = $(DEBUG_FLAGS) $(GCC_FLAGS) -Wall -fno-builtin -nostdinc
AFLAGS       = $(GCC_FLAGS) -D__ASSEMBLY__ -Wall -Wno-trigraphs 
OFORMAT		 = 

######## ARM DEBUG #########
ifneq ($(URLADER_DEBUG),1)
GCC_FLAGS    += -Os
endif

endif 	# ifeq ($(TARGET_CPU),arm926)
	
##########################################################################################
MIPS_S_OBJS    = \
		  	$(RAMTEST_OBJ_DIR)/boot_ar7.o \
		  	$(RAMTEST_OBJ_DIR)/init_ar7.o

MIPS_BASE_C_OBJS = \
		  	$(RAMTEST_OBJ_DIR)/ar7.o 

UR8_S_OBJS 	   = \
		  	$(RAMTEST_OBJ_DIR)/boot_ur8.o \
		  	$(RAMTEST_OBJ_DIR)/init_ur8.o

UR8_BASE_C_OBJS = \
		  	$(RAMTEST_OBJ_DIR)/ur8.o 

ARM_S_OBJS	   = \
		  	$(RAMTEST_OBJ_DIR)/boot_arm.o \
		  	$(RAMTEST_OBJ_DIR)/fiq_arm.o

ARM_BASE_C_OBJS = \
		  	$(RAMTEST_OBJ_DIR)/hw_init_arm.o \
		  	$(RAMTEST_OBJ_DIR)/stack_init_arm.o \
		  	$(RAMTEST_OBJ_DIR)/exception_arm.o \
		  	$(RAMTEST_OBJ_DIR)/arm.o \
		  	$(RAMTEST_OBJ_DIR)/serial_arm.o \
		  	$(RAMTEST_OBJ_DIR)/usb_ubik2.o \
		  	$(RAMTEST_OBJ_DIR)/usb_ubik2ep0.o \
		  	$(RAMTEST_OBJ_DIR)/usb_cdcep0data.o \
		  	$(RAMTEST_OBJ_DIR)/usb_cdc.o
		  
ARM926_S_OBJS = \
		  	$(RAMTEST_OBJ_DIR)/boot_arm926.o \
		  	$(RAMTEST_OBJ_DIR)/init_arm926.o

ARM926_BASE_C_OBJS = \
		  	$(RAMTEST_OBJ_DIR)/arm926.o \
		  	$(RAMTEST_OBJ_DIR)/interrupt_arm926.o \
		  	$(RAMTEST_OBJ_DIR)/stack_init_arm.o \
		  	$(RAMTEST_OBJ_DIR)/exception_arm.o

URLADER_BASE_C_OBJS    = \
		  	$(RAMTEST_OBJ_DIR)/sio.o \
		  	$(RAMTEST_OBJ_DIR)/memory.o  \
		  	$(RAMTEST_OBJ_DIR)/flash_fkt.o \
		  	$(RAMTEST_OBJ_DIR)/main.o 

ifeq ($(URLADER_DEBUG),1)
URLADER_BASE_C_OBJS   += \
		  	$(RAMTEST_OBJ_DIR)/printf.o 
endif

ARM_EXT_C_OBJS = 

MIPS_EXT_C_OBJS = 

ifneq ($(ARM_UART_LOADER), 1)
ARM926_EXT_C_OBJS = $(RAMTEST_OBJ_DIR)/cpmac.o
endif

ifeq ($(TARGET_CPU),mipsel)
URLADER_OBJS  = $(MIPS_S_OBJS) $(MIPS_BASE_C_OBJS) $(MIPS_EXT_C_OBJS) $(URLADER_BASE_C_OBJS)
endif

ifeq ($(TARGET_CPU),ur8)
URLADER_OBJS  = $(UR8_S_OBJS) $(UR8_BASE_C_OBJS) $(MIPS_EXT_C_OBJS) $(URLADER_BASE_C_OBJS)
endif

ifeq ($(TARGET_CPU),arm946e)
URLADER_OBJS  = $(ARM_S_OBJS) $(ARM_BASE_C_OBJS) $(ARM_EXT_C_OBJS) $(URLADER_BASE_C_OBJS)
endif

ifeq ($(TARGET_CPU),arm926)
URLADER_OBJS  = $(ARM926_S_OBJS) $(ARM926_BASE_C_OBJS) $(ARM926_EXT_C_OBJS) $(URLADER_BASE_C_OBJS)
endif


##########################################################################################
# für depend
C_FILES    := $(patsubst $(RAMTEST_OBJ_DIR)/%.o,$(SRC_DIR)/%.c,$(URLADER_OBJS))
C_FILES    += $(patsubst $(RAMTEST_OBJ_DIR)/%.o,$(SRC_DIR)/%.S,$(URLADER_OBJS))
C_FILES    := $(shell for i in $(C_FILES) ; do if [ -f $$i ] ; then echo $$i ; fi ; done)
ESC_URLADER_OBJ_DIR  := $(shell echo $(RAMTEST_OBJ_DIR) | sed -e "s/\//\\\\\//g")

##########################################################################################
#
##########################################################################################
all: $(RAMTEST_OBJ_DIR) depend $(RAMTEST)

##########################################################################################
$(RAMTEST): $(RAMTEST).elf 

	$(OBJCOPY) -O binary $(RAMTEST).elf --only-section .text_sdram $(RAMTEST)

	# für den gdb zum flashen des Urladers
	$(CP) $(RAMTEST) $(URLADER_LINKFILE).bin
ifeq ($(TARGET_CPU),arm946e)
	./bin2frm +fubik -i$(URLADER_LINKFILE).bin -o$(URLADER_LINKFILE).lod -l0x10000000 -e0x10000000 
endif

##########################################################################################
$(RAMTEST).elf: $(RAMTEST).xn $(URLADER_OBJS) 
	$(LD) $(LDFLAGS) -T$(RAMTEST).xn -o $(RAMTEST).elf -Map $(RAMTEST).map $(OFORMAT) $(URLADER_OBJS) $(LDLIB)
	$(OBJDUMP) -b elf32-little --stabs --disassemble-all --line-numbers  -EL --source -w $(RAMTEST).elf  > $(RAMTEST).dis
	$(OBJDUMP) $(SYMBOL_FLAGS) $(RAMTEST).elf  > $(RAMTEST).sym

##########################################################################################
$(RAMTEST).xn: include/link/$(URLADER_LINKFILE).h 
	$(HOSTCC) $(EXTRA_CFLAGS) -DOBJ_DIR=$(RAMTEST_OBJ_DIR) -Iinclude -P -E include/link/$(URLADER_LINKFILE).h >$(RAMTEST).xn

##########################################################################################
./$(RAMTEST_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.c 
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) compiling $< for 'ram_test' ...
#	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -S $< -o $@.S 		# mit Assembler Output
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@ 

./$(RAMTEST_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.S
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) compiling $< for 'ram_test' ...
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -D_ASSEMBLER_ -D_ASMLANGUAGE -DMIPS32SIM -c $< -o $@ 

##########################################################################################
depend:
	$(RM) -f .depend
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -M $(C_FILES) | \
		sed -e "s/\(.*\):/$(ESC_URLADER_OBJ_DIR)\/\1:/g" >.depend

##########################################################################################
$(RAMTEST_OBJ_DIR):
	if [ ! -d $(RAMTEST_OBJ_DIR) ] ; then mkdir -p $(RAMTEST_OBJ_DIR) ; fi

##########################################################################################
clean: clean_ramtest clean_ramtest_config
	$(RM) -f *.flash
	$(RM) -f .depend
	$(RM) -f *.hex
	$(RM) -f *.elf
	$(RM) -f *.bin
	$(RM) -f *eva.pre
	$(RM) -f *update.pre
	$(RM) -f *.srec
	$(RM) -f *.map
	$(RM) -f *.iic
	$(RM) -f *.dis
	$(RM) -f *.rafi
	$(RM) -f *.tar.gz
	$(RM) -f *.ramtest

##########################################################################################
clean_ramtest:
	$(RM) -fr $(RAMTEST_OBJ_DIR)
	$(RM) -f $(RAMTEST)*.xn 
	$(RM) -f $(RAMTEST).???.update
	$(RM) -f $(TARGET_HOME)/include/$(URLADER_LINKFILE)_bin.h

##########################################################################################
clean_ramtest_config:
	$(RM) -f $(URLADER_CONF).dis $(URLADER_CONF).map

##########################################################################################
clean_all: clean
	$(RM) -f *_config.pre *.sym Config.* *.xn

##########################################################################################
.PHONY: distribution 

##########################################################################################
-include .depend

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
