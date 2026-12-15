#####################################################################################
#
#   vim: noexpandtab
#
#####################################################################################


#####################################################################################
TOP_DIR              = $(strip $(shell pwd))

CC = $(CROSS_COMPILE)gcc
STRIP = $(CROSS_COMPILE)strip
RM = rm -f
CP = cp

ifeq ($(GDB_DEBUG),1)
DEBUG_FLAGS 	:= -g -ggdb -G 0 -DGDB
endif

ifeq ($(TARGET_CPU),mipsel)
CFLAGS 		  	:= -march=4kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_AR7 
endif

ifeq ($(TARGET_CPU),virian)
CFLAGS 		  	:= -march=mips32r2 -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_AR7242 -DCONFIG_MIPS_AR7240 -DBIG_ENDIAN
endif

ifeq ($(TARGET_CPU),wasp)
CFLAGS 		  	:= -march=74kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_AR9344 -DBIG_ENDIAN
endif

ifeq ($(TARGET_CPU),ar9)
CFLAGS 		  	:= -march=34kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_AR9 -DBIG_ENDIAN
ifneq ($(BOOT_FROM_SPI),)
EXTRA_CFLAGS += -DCFG_BOOT_FROM_SPI -DUSE_NAND -DUSE_SPI
else
EXTRA_CFLAGS += -DCFG_BOOT_FROM_NOR
endif

endif

ifeq ($(TARGET_CPU),vr9)
CFLAGS 		  	:= -march=34kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_VR9 -DBIG_ENDIAN
ifneq ($(BOOT_FROM_SPI),)
EXTRA_CFLAGS += -DCFG_BOOT_FROM_SPI -DUSE_NAND -DUSE_SPI
else
EXTRA_CFLAGS += -DCFG_BOOT_FROM_NOR
endif

endif

ifeq ($(TARGET_CPU),ikanos)
CFLAGS 		  	:= -march=4kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_IKANOS -DBIG_ENDIAN
endif

ifeq ($(TARGET_CPU),ur8)
CFLAGS 		  	:= -march=4kc -Os -Wa,--trap  -Wall 
EXTRA_CFLAGS  	:= -DCONFIG_MIPS_UR8 -DBIG_ENDIAN
endif

ifeq ($(TARGET_CPU),arm926)
CFLAGS 			:= 	-mcpu=arm926ej-s -mlittle-endian -fomit-frame-pointer -fno-strict-aliasing -fno-common \
		   			-ffixed-r8 -msoft-float -ffreestanding -isystem -pipe -mno-thumb-interwork \
		   			-Wall -Wstrict-prototypes 

EXTRA_CFLAGS  	:= -DARM926
endif

ifeq ($(TARGET_CPU),arm946e)
CFLAGS 	        := -march=armv5te -mlittle-endian -fomit-frame-pointer
EXTRA_CFLAGS  	:= -DARM946e
endif

ifeq ($(TARGET_CPU),arm1176)
CFLAGS    		:= -mcpu=arm1176jz-s -mbig-endian -fomit-frame-pointer -fno-strict-aliasing -fno-common \
			   	   -ffixed-r8 -ffreestanding -isystem -pipe \
			       -Wall -Wstrict-prototypes 

EXTRA_CFLAGS  	:= -DARM1176 -DURLADER_START_ADDR=$(URLADER_START_ADDR) -DBIG_ENDIAN
endif

SET_CONFIG_VERSION := $(shell svnversion -c . | sed -e 's/\(.*:\)\([0-9M].*\)/\2/g')

CFLAGS       	+= -DURLADER_CONFIG_SIZE=$(URLADER_CONFIG_SIZE) -DURLADER_CONFIG_II_SIZE=$(URLADER_CONFIG_II_SIZE)
CFLAGS			+= -DSET_CONFIG_VERSION=\"$(SET_CONFIG_VERSION)\" -DFLASH_SIZE="($(FLASH_SIZE)<<20)"
INCLUDE_DIRS 	:= -I../include/$(TARGET_CPU)


#####################################################################################
all: 
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) $(DEBUG_FLAGS) $(INCLUDE_DIRS) -static -o set_config set_config.c

#####################################################################################
depend:

#####################################################################################
clean:
	$(RM) set_config set_config.o

#####################################################################################
#install:
#	if [ ! -d $(FILESYSTEM)/bin ] ; then mkdir -p $(FILESYSTEM)/bin ; chmod 777 $(FILESYSTEM)/bin ; fi
#	rm -f $(FILESYSTEM)/bin/meminfo 
#	cp meminfo $(FILESYSTEM)/bin
#ifeq ($(GDB_DEBUG),1)
#	$(STRIP) --strip-debug $(FILESYSTEM)/bin/meminfo 
#else
#	$(STRIP) -s $(FILESYSTEM)/bin/meminfo 
#endif
#	echo -e " bin/meminfo\c" >>../file_list_555

.PHONY: install clean depend all
