##########################################################################################
#	files
#	- *.eva.production.bin	Produktionsfile ohne Defaultkonfiguration
#	- *.eva.bin				Produktionsfile mit Defaultkonfigruation - Sonderfall EEPROM
#	- *.eva.image			Binfile mit Defaultkonfiguration
#	- *.eva.new.update.rafi Urlader- Updatefile für ar7manager
##########################################################################################
.SILENT:

include Config.in
include Urladerversion.in
include configs/Config.$(BOARD_REF).in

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
XXD				:= xxd
TAR				:= tar
GZIP			:= gzip

export ECHO_ROT        := "\x1B[31m"
export ECHO_GRUEN      := "\x1B[32m"
export ECHO_GELB       := "\x1B[33m"
export ECHO_BLAU       := "\x1B[34m"
export ECHO_LILA       := "\x1B[35m"
export ECHO_TUERKIS    := "\x1B[36m"
export ECHO_HELL_GRAU  := "\x1B[37m"
export ECHO_END        := "\x1B[0m"

HOSTCC			:= gcc -Wall
HOSTLD			:= gcc -Wall
HOSTCC_INCLUDE	:= -Iinclude -I$(AR7BIN_HOME)/$(KERNEL_LAYOUT)/include/linux

TARGET_HOME		:= $(shell pwd)

export KERNEL_INCLUDE  := $(FRITZ_BOX_BUILD_DIR)/$(KERNEL_BUILD)/kernel/$(LINUX_KERNEL_PATH)/include
# tffs.h suchen - alte Kernel-TAGs exportieren tffs.h nicht ins Archiv
#export KERNEL_INCLUDE := $(shell tmp=`find $(KERNEL_INCLUDE) -name tffs.h`; \
		if [ -z $$tmp ]; then \
			$(ECHO) $(FRITZ_BOX_BUILD_DIR)/$(KERNEL_BUILD)/kernel/$(LINUX_KERNEL_PATH)/include; \
		else \
			$(ECHO) ../archiv/tmp-$(ADD_FILE_PID)-release_kernel/include ; fi)

# export KERNEL_INCLUDE := $(shell tmp=`find $(FRITZ_BOX_INCLUDE_PATH) $(KERNEL_INCLUDE) -name tffs.h | tr '\n' ' ' | tr -s ' ' | cut -d' ' -f1` ; $(ECHO) $${tmp%include/*}include )

$(warning KERNEL_INCLUDE = $(KERNEL_INCLUDE))

##########################################################################################
# size of Config-Data	(BYTES)

ifeq ($(CONFIG_URLADER_SIZE),)
export CONFIG_URLADER_SIZE  := 64
endif

export URLADER_CONFIG_SIZE 	:= 1020 

# der Standartwert	1152 Bytes
SIZE_URLADER_CONFIG_II := 1152
ifeq ($(CONFIG_8K_WLAN_CONFIG),1)
SIZE_URLADER_CONFIG_II := 8192
endif
ifeq ($(CONFIG_56K_WLAN_CONFIG),1)
SIZE_URLADER_CONFIG_II := 57344
endif

ifeq ($(CONFIG_DOUBLE_WLAN_CONFIG),1)
export URLADER_CONFIG_II_SIZE	:= "($(SIZE_URLADER_CONFIG_II)<<1)"
else
export URLADER_CONFIG_II_SIZE	:= $(SIZE_URLADER_CONFIG_II)
endif
export URLADER_CONFIG_VERSION 	:= 2

SUPPORT_PING			:= 1

MTD_TFFS_3				:= 3
MTD_TFFS_4				:= 4

export SYS_STACK_SIZE	:= 0x4000

##########################################################################################
export URLADER_VERSION_TMP 	:= $(shell $(ECHO) $(URLADER_VERSION) | sed -e 's/\([0-9].*\)\(M\)/\1/g')
URLADER_VERSION_BETA	:= $(shell $(ECHO) $(URLADER_VERSION) | sed -e 's/\([0-9].*\)\(M\)/\2/g')
ifeq ($(URLADER_VERSION_BETA),$(URLADER_VERSION_TMP))
URLADER_RELEASE         := 1
else
URLADER_RELEASE         := 0
endif
ifeq ($(URLADER_BETA),1)
URLADER_BETA_RELEASE    := 1
else
URLADER_BETA_RELEASE    := 0
endif

export URLADER        	:= urlader.$(URLADER_VERSION)
URLADER_BOARD_REF  		:= urlader.$(BOARD_REF).$(URLADER_VERSION)
ifeq ($(EEPROM),1) 
URLADER         		:= urlader.$(URLADER_VERSION).EEPROM
URLADER_BOARD_REF  		:= urlader.$(BOARD_REF).$(URLADER_VERSION).EEPROM
endif
ifeq ($(ARM_UART_LOADER),1)
URLADER					:= urlader.$(URLADER_VERSION).UART
endif

URLADER_OBJ_DIR 		:= obj-urlader
SRC_DIR         		:= src

URLADER_IMAGE			:= $(URLADER_BOARD_REF).eva.image
URLADER_IMAGE_RAFI		:= $(URLADER_BOARD_REF).eva.new.update.rafi
URLADER_CONFIG_FILE		:= $(URLADER_BOARD_REF).config
#URLADER_CONFIG_FILE_BIN := $(URLADER_CONFIG_FILE).bin
URLADER_CONFIG_FILE_BIN := urlader_config.bin
URLADER_AUTO_HTML		:= urlader.$(BOARD_REF).html.$(URLADER_VERSION).init
URLADER_PRODUCTION		:= $(URLADER).eva.production
URLADER_PRODUCTION_BIN	:= $(URLADER_PRODUCTION).bin
URLADER_PRODUCTION_RAFI	:= $(URLADER_PRODUCTION).rafi
URLADER_PRODUCTION_TAR	:= $(URLADER_PRODUCTION).tar.gz
URLADER_RAM_TEST_RAFI	:= ramtest.$(URLADER_VERSION).rafi

##########################################################################################
INCLUDE_DIRS := -Iinclude -Iinclude/$(TARGET_CPU) -Iinclude/$(TARGET_CPU)/asm -I$(KERNEL_INCLUDE)

EXTRA_CFLAGS  =  $(INCLUDE_DIRS) \
				-DURLADER -DURLADER_VERSION=$(URLADER_VERSION_TMP) -DURLADER_CONFIG_VERSION=$(URLADER_CONFIG_VERSION) \
				-DURLADER_CONFIG_SIZE=$(URLADER_CONFIG_SIZE) -DURLADER_CONFIG_II_SIZE=$(URLADER_CONFIG_II_SIZE) \
			    -DAVM_URLADER_MAJOR_REV=1 -DAVM_URLADER_MINOR_REV="\"$(URLADER_VERSION)\"" \
			    -DTFFS_DOUBLE_BUFFER -DCONFIG_TFFS_ENV -DMTD_TFFS_3=$(MTD_TFFS_3) -DMTD_TFFS_4=$(MTD_TFFS_4) \
			   	-DSYS_STACK_SIZE=$(SYS_STACK_SIZE)

EXTRA_CFLAGS += -DFLASH_SIZE="($(FLASH_SIZE)<<20)" -DSDRAM_SIZE="($(SDRAM_SIZE)<<20)" \
			   	-DBOARD_REF="\"$(BOARD_REF)\"" -DHW_REVISION="\"$(HW_REVISION)\"" -DANNEX="\"$(ANNEX)\"" \
		   	    -DUSB_DEVICE_ID="\"$(USB_DEVICE_ID)\"" -DUSB_REVISION_ID="\"$(USB_REVISION_ID)\"" \
			    -DUSB_DEVICE_NAME="\"$(USB_DEVICE_NAME)\"" \
				-DMTD_COUNT=$(MTD_COUNT) \
			    -DMTD_START_0=$(MTD_START_0) -DMTD_SIZE_0="$(MTD_SIZE_0)" -DMTD_NAME_0="$(MTD_NAME_0)" \
			    -DMTD_START_1=$(MTD_START_1) -DMTD_SIZE_1="$(MTD_SIZE_1)" -DMTD_NAME_1="$(MTD_NAME_1)" \
			    -DMTD_START_2=$(MTD_START_2) -DMTD_SIZE_2="$(MTD_SIZE_2)" -DMTD_NAME_2="$(MTD_NAME_2)" \
			    -DMTD_START_3=$(MTD_START_3) -DMTD_SIZE_3="$(MTD_SIZE_3)" -DMTD_NAME_3="$(MTD_NAME_3)" \
			    -DMTD_START_4=$(MTD_START_4) -DMTD_SIZE_4="$(MTD_SIZE_4)" -DMTD_NAME_4="$(MTD_NAME_4)" \
			    -DMTD_START_5=$(MTD_START_5) -DMTD_SIZE_5="$(MTD_SIZE_5)" -DMTD_NAME_5="$(MTD_NAME_5)" 

DISASS_FLAGS = --debugging --disassemble-all --line-numbers  --source -w 
#DISASS_FLAGS = --stabs --disassemble-all --line-numbers --source -w 
SYMBOL_FLAGS = -t

######## DEBUG #########
#URLADER_DEBUG = 1
#DEBUG_FLAGS   = -g -ggdb -DGDB -O0 #-save-temps
#LDFLAGS       = -X -N --cref #--verbose

ifeq ($(URLADER_DEBUG),1)
EXTRA_CFLAGS += -DQUEUE_NAME
DEBUG_FLAGS   = -g -ggdb -DGDB -O0 #-save-temps
LDFLAGS       = -X -N --cref #--verbose
else
EXTRA_CFLAGS += -DNDEBUG
LDFLAGS		  = -X -N -S #--verbose 
endif


##########################################################################################
ifneq ($(CONFIG_URLADER_BOOT_PORT),)
EXTRA_CFLAGS += -DCONFIG_URLADER_BOOT_PORT=$(CONFIG_URLADER_BOOT_PORT)
ifeq ($(CONFIG_URLADER_BOOT_PORT),eth0)
EXTRA_CFLAGS += -DUSE_CPMAC_A
endif
ifeq ($(CONFIG_URLADER_BOOT_PORT),eth1)
EXTRA_CFLAGS += -DUSE_CPMAC_B
endif
endif
ifneq ($(CONFIG_EMIF_ASYNC_CONFIG),)
EXTRA_CFLAGS += -DCONFIG_EMIF_ASYNC_CONFIG=$(CONFIG_EMIF_ASYNC_CONFIG)
endif
ifneq ($(CONFIG_EMIF_SDRAM_BANK),)
EXTRA_CFLAGS += -DCONFIG_EMIF_SDRAM_BANK=$(CONFIG_EMIF_SDRAM_BANK)
endif
ifneq ($(CONFIG_EMIF_SDRAM_REFRESH),)
EXTRA_CFLAGS += -DCONFIG_EMIF_SDRAM_REFRESH=$(CONFIG_EMIF_SDRAM_REFRESH)
endif
ifneq ($(CONFIG_EMIF_ASYNC_BANK1),)
EXTRA_CFLAGS += -DCONFIG_EMIF_ASYNC_BANK1=$(CONFIG_EMIF_ASYNC_BANK1)
endif
ifneq ($(CONFIG_EMIF_ASYNC_BANK2),)
EXTRA_CFLAGS += -DCONFIG_EMIF_ASYNC_BANK2=$(CONFIG_EMIF_ASYNC_BANK2)
endif
ifneq ($(CONFIG_EMIF_ASYNC_BANK3),)
EXTRA_CFLAGS += -DCONFIG_EMIF_ASYNC_BANK3=$(CONFIG_EMIF_ASYNC_BANK3)
endif
ifneq ($(CONFIG_EMIF_ASYNC_BANK4),)
EXTRA_CFLAGS += -DCONFIG_EMIF_ASYNC_BANK4=$(CONFIG_EMIF_ASYNC_BANK4)
endif
ifneq ($(CONFIG_EMIF_SDRAM_TIMING),)
EXTRA_CFLAGS += -DCONFIG_EMIF_SDRAM_TIMING=$(CONFIG_EMIF_SDRAM_TIMING)
endif
ifneq ($(CONFIG_SWITCH_8030),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8030
endif
ifneq ($(CONFIG_SWITCH_8216),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8216
endif
ifneq ($(CONFIG_SWITCH_8316),)
EXTRA_CFLAGS += -DCONFIG_SWITCH_8316
endif
ifneq ($(CONFIG_UART2),)
EXTRA_CFLAGS += -DCONFIG_UART2
endif
ifneq ($(CONFIG_PCI66),)
EXTRA_CFLAGS += -DCONFIG_PCI66
endif
ifeq ($(SUPPORT_PING), 1)
EXTRA_CFLAGS += -DPING_SUPPORT 
endif

############################ TARGET SPEZIFISCH ###########################################

include Makefile.$(TARGET_CPU)

##########################################################################################
# Objectfiles für alle
##########################################################################################
URLADER_BASE_C_OBJS    = \
		  	$(URLADER_OBJ_DIR)/srloader.o \
		  	$(URLADER_OBJ_DIR)/memory.o \
		  	$(URLADER_OBJ_DIR)/printf.o \
		  	$(URLADER_OBJ_DIR)/support.o \
		  	$(URLADER_OBJ_DIR)/default_config.o 

URLADER_EXT_C_OBJS = \
		  	$(URLADER_OBJ_DIR)/tffs.o \
		  	$(URLADER_OBJ_DIR)/main.o \
		  	$(URLADER_OBJ_DIR)/shell.o \
		  	$(URLADER_OBJ_DIR)/flash.o \
		  	$(URLADER_OBJ_DIR)/flash_info.o \
		  	$(URLADER_OBJ_DIR)/queue.o \
		  	$(URLADER_OBJ_DIR)/LzmaDecode.o \
		  	$(URLADER_OBJ_DIR)/timer.o \
		  	$(URLADER_OBJ_DIR)/crc32.o 

URLADER_NET_OBJS = \
		  	$(URLADER_OBJ_DIR)/ip.o \
		  	$(URLADER_OBJ_DIR)/arp.o \
		  	$(URLADER_OBJ_DIR)/tcp.o \
		  	$(URLADER_OBJ_DIR)/udp.o \
		  	$(URLADER_OBJ_DIR)/ftp.o \
		  	$(URLADER_OBJ_DIR)/icmp.o

URLADER_OBJS +=  $(URLADER_EXT_C_OBJS) $(URLADER_NET_OBJS) $(URLADER_BASE_C_OBJS)

##########################################################################################
# für depend
C_FILES    := $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_DIR)/%.c,$(URLADER_OBJS))
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_DIR)/%.S,$(URLADER_OBJS))
ifneq ($(SRC_ARCH_DIR),)
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_ARCH_DIR)/%.c,$(URLADER_ARCH_OBJS))
C_FILES    += $(patsubst $(URLADER_OBJ_DIR)/%.o,$(SRC_ARCH_DIR)/%.S,$(URLADER_ARCH_OBJS))
endif
C_FILES    := $(shell for i in $(C_FILES) ; do if [ -f $$i ] ; then echo $$i ; fi ; done)
ESC_URLADER_OBJ_DIR  := $(shell echo $(URLADER_OBJ_DIR) | sed -e "s/\//\\\\\//g")

##########################################################################################
#
# bei der Profi-VoIP (HWR = 104) muss ein Urlader fuer den EEPROM generiert werden
# beim Davinci muss ein UART-Loader generiert werden
# 
# urlader_update muss vor urlader_image erfolgen, da im urlader_update_file keine 
# Urladerconfig enthalten sein soll
# 
# für den UR8 werden teilweise andere Dateien zusammengelinkt, um das einheitlich zu halten
# wird zum Schluss die elf-Datei und das Linker-script gelöscht
# d.h. es wird jeder Urlader neu gelinkt
##########################################################################################
#all: depend .tools $(URLADER_RAM_TEST_RAFI) $(URLADER_PRODUCTION_BIN) config urlader_update auto_html 

#all:  depend .tools $(URLADER_PRODUCTION_BIN) config $(URLADER_IMAGE_RAFI) auto_html 
all:  .tools $(URLADER_PRODUCTION_BIN) config $(URLADER_IMAGE_RAFI) auto_html 

ifeq ($(HW_REVISION),104)
ifneq ($(EEPROM),1)
	$(ECHO) "erzeuge EEPROM-Version!"
	make clean_urlader EEPROM=1 $(URLADER).EEPROM.eva.production.bin urlader_update 
endif
endif
ifeq ($(HW_REVISION),201)
ifneq ($(URLADER_DEBUG),1)
ifneq ($(ARM_UART_LOADER),1)
	$(ECHO) "erzeuge UART-LOADER!"
	make clean_urlader ARM_UART_LOADER=1 $(URLADER).UART.eva.production.bin
endif # ifneq ($(ARM_UART_LOADER),1)
endif # ifneq ($(URLADER_DEBUG),1)
endif # ifeq ($(HW_REVISION),201)

#	$(RM) -f $(URLADER).elf $(URLADER).xn

##########################################################################################
##########################################################################################

##########################################################################################
$(URLADER_PRODUCTION_TAR): $(URLADER_PRODUCTION_RAFI) set_config
	$(CP) tools/urlader_config/make_default_config.exe .
	$(ECHO) $(URLADER_PRODUCTION_RAFI) $(URLADER_CONFIG_FILE) $(URLADER_IMAGE_RAFI)
	echo '#' >add-file-urlader
	echo 'PRODTEST F 777 filesystem_urlader/./set_config/set_config ./usr/bin/set_config' >>add-file-urlader
	echo 'PRODTEST F 777 filesystem_urlader/./set_config/config ./usr/bin/urlader.config' >>add-file-urlader
	echo '#if defined(CONFIG_PRODTEST)' >>add-file-urlader
	echo '[WLAN_1130TNET,WLAN_1350TNET] A 777 filesystem_urlader/./set_config/config.wlan ./usr/bin/urlader.config' >>add-file-urlader
	echo 'TR069 A 777 filesystem_urlader/./set_config/config.tr069 ./usr/bin/urlader.config' >>add-file-urlader
	echo 'UNIQUE_PASSWD A 777 filesystem_urlader/./set_config/config.unique_passwd ./usr/bin/urlader.config' >>add-file-urlader
	echo '#endif' >>add-file-urlader
	echo '#if defined(CONFIG_Fritz_Box_Profi)' >>add-file-urlader
	echo ':set download_files=update' >>add-file-urlader
	echo 'BASIS F 777 filesystem_urlader/./set_config/set_config ./var/urlader.setconfig26' >>add-file-urlader
	echo 'BASIS F 777 filesystem_urlader/./set_config/config ./var/urlader.config' >>add-file-urlader
	echo ':set download_files=no' >>add-file-urlader
	echo '#endif' >>add-file-urlader
	$(TAR) -czf $(URLADER_PRODUCTION_TAR) \
 				$(URLADER).eva.pre \
 				Readme.txt \
 				make_default_config.exe \
				$(URLADER_PRODUCTION_RAFI) \
 				$(URLADER_CONFIG_FILE) \
 				$(URLADER_IMAGE_RAFI) 
	$(RM) -f make_default_config.exe

##########################################################################################
# Linker: hier wird alles gelinkt
##########################################################################################
$(URLADER).elf: $(URLADER).xn $(URLADER_OBJ_DIR) $(URLADER_OBJS) $(URLADER_ARCH_OBJS)
#	$(ECHO) $(URLADER_OBJS) $(URLADER_ARCH_OBJS)
	$(LD) $(LDFLAGS) -T$(URLADER).xn -o $(URLADER).elf -Map $(URLADER).map $(OFORMAT) $(URLADER_OBJS) $(URLADER_ARCH_OBJS) $(LDLIB)
	$(OBJDUMP) $(DISASS_FLAGS) $(URLADER).elf  > $(URLADER).dis
	$(OBJDUMP) $(SYMBOL_FLAGS) $(URLADER).elf  > $(URLADER).sym

##########################################################################################
$(URLADER).xn: include/link/$(URLADER_LINKFILE).h 
	$(HOSTCC) $(EXTRA_CFLAGS) -DOBJ_DIR=$(URLADER_OBJ_DIR) -Iinclude -P -E include/link/$(URLADER_LINKFILE).h >$(URLADER).xn

##########################################################################################
./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.c 
#	$(ECHO) $(EXTRA_CFLAGS) 
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader' ...$(ECHO_END)
#	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -S $< -o $@.S 		# mit Assembler Output
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@

./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_DIR)/%.S
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader' ...$(ECHO_END)
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -D_ASSEMBLER_ -D_ASMLANGUAGE -DURLADER_CONFIG_EMPTY -c $< -o $@ 

ifneq ($(SRC_ARCH_DIR),)
./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_ARCH_DIR)/%.c
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader' ...$(ECHO_END)
#	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -S $< -o $@.S 		# mit Assembler Output
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@ 

./$(URLADER_OBJ_DIR)/%.o:	./$(SRC_ARCH_DIR)/%.S
#	$(ECHO) $(EXTRA_CFLAGS)
	$(ECHO) $(ECHO_ROT) compiling $< for 'urlader' ...$(ECHO_END)
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -D_ASSEMBLER_ -D_ASMLANGUAGE -c $< -o $@ 
endif

##########################################################################################
depend:
	$(ECHO) $(ECHO_ROT) "depends" $(ECHO_END)
	$(RM) -f .depend
#	$(ECHO) $(ECHO_ROT) create dependencies $(LINUX_KERNEL_VERSION) $(LINUX_KERNEL_STRING) $(ECHO_END)
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -M $(C_FILES) | \
		sed -e "s/\(.*\):/$(ESC_URLADER_OBJ_DIR)\/\1:/g" >.depend

##########################################################################################
# die Startadresse von ram_test ist durch das flash_update.ko vorgegeben!!! (im Kernel)
##########################################################################################
$(URLADER_RAM_TEST_RAFI):
ifeq ($(ARCHITECTURE),mips)		# im Moment nur für MIPS
	$(ECHO) $(ECHO_ROT) create ramtest $(ECHO_END)
	make -C $(TARGET_HOME)/tools/ram_test clean all
	$(TARGET_HOME)/bin2adam2-ram-format -s \
		-i tools/ram_test/ramtest \
		-o $(URLADER_RAM_TEST_RAFI) \
		-l 0x941646E0 \
		-e 0x941646E0
endif

##########################################################################################
.tools: $(SPECIAL_TOOLS)
	$(ECHO) $(ECHO_ROT) create tools + pre_urlader $(ECHO_END)
	$(HOSTCC) $(TARGET_HOME)/tools/bin2adam2-ram-format.c -o $(TARGET_HOME)/bin2adam2-ram-format
	$(HOSTCC) $(TARGET_HOME)/tools/bin2frm.c -o $(TARGET_HOME)/bin2frm -D__LINUX__
	$(HOSTCC) $(TARGET_HOME)/tools/bin2iic.c -Iinclude -o $(TARGET_HOME)/bin2iic
	$(HOSTCC) $(TARGET_HOME)/tools/bin2hex.c -o $(TARGET_HOME)/bin2hex
	make -C $(TARGET_HOME)/tools/urlader_config clean all 
ifneq ($(NO_PRE_URLADER),1) 
	make -C $(TARGET_HOME)/tools/urlader_loader clean all
else
	$(ECHO) $(ECHO_LILA) "kein pre_urlader verfuegbar!!!" $(ECHO_END)
endif
	touch .tools

##########################################################################################
# $(URLADER).eva.production.rafi enthält sowohl die Flashfunktionen usw als auch den
# "richtigen" Urlader, es wird die Configuration in den Urlader kopiert und das Ganze geflasht
##########################################################################################
$(URLADER_PRODUCTION_RAFI):

ifneq ($(NO_PRE_URLADER),1) 
	$(ECHO) $(ECHO_ROT) "create $(URLADER_PRODUCTION_RAFI)" $(ECHO_END)
	$(CP) tools/urlader_loader/urlader.$(URLADER_VERSION)_flash_fkt.bin $(URLADER).tmp
	$(CAT) $(URLADER_PRODUCTION_BIN) >> $(URLADER).tmp																	  
	$(TARGET_HOME)/bin2adam2-ram-format -s -p \
		-i $(URLADER).tmp \
		-o $(URLADER_PRODUCTION_RAFI) \
		-l $(URLADER_START_ADDR) \
		-e $(URLADER_START_ADDR)
	$(CP) tools/urlader_loader/urlader.$(URLADER_VERSION).eva.pre .
	$(RM) $(URLADER).tmp
else
	$(ECHO) $(ECHO_LILA) "kein $(URLADER_PRODUCTION_RAFI) verfuegbar!!!" $(ECHO_END)
	touch urlader.$(URLADER_VERSION).eva.pre
	touch $(URLADER_PRODUCTION_RAFI)
endif

##########################################################################################
$(URLADER_IMAGE_RAFI): $(URLADER_IMAGE)

ifneq ($(URLADER_DEBUG),1)		# testen ob noch alles in den Flash passt
	$(ECHO) $(ECHO_ROT) "teste Urladersize ..."
	urlader_size=`wc -c $(TARGET_HOME)/$(URLADER_IMAGE)` ; \
	urlader_size=$${urlader_size%% $(TARGET_HOME)/$(URLADER_IMAGE)} ; \
	urlader_config_size=$$(($(CONFIG_URLADER_SIZE)<<10)) ; \
	$(ECHO) " urlader size $$urlader_size urlader_config_size $$urlader_config_size" ;\
	if [ "$$urlader_size" -gt "$$urlader_config_size" ] ; then \
		$(ECHO) "ACHTUNG der Urlader ist zu groß !!! CONFIG_URLADER_SIZE $$urlader_config_size" ; \
		exit 1 ; \
	fi
	$(ECHO) $(ECHO_END)
endif 	# ifneq ($(URLADER_DEBUG),1)

	$(ECHO) $(ECHO_ROT) "create $(URLADER_IMAGE_RAFI)" $(ECHO_END)
	$(TARGET_HOME)/bin2adam2-ram-format -s \
		-i $(URLADER_IMAGE) \
		-o $(URLADER_IMAGE_RAFI) \
		-l $(URLADER_START_ADDR) \
		-e $(URLADER_START_ADDR)
	
##########################################################################################
# 	wir erstellen hier zuerst ein config-file
# 	anschliessend wird daraus ein binäres Configfile gebaut, das in die FW gepatcht wird
##########################################################################################
config:
	$(ECHO) $(ECHO_ROT) "create config" $(ECHO_END)
	$(RM) -f $(URLADER_CONFIG_FILE)
# 	feste integer-werte
	$(ECHO) "emif_async_wait 	$(CONFIG_EMIF_ASYNC_CONFIG)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_sdram_bank 	$(CONFIG_EMIF_SDRAM_BANK)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_sdram_refresh 	$(CONFIG_EMIF_SDRAM_REFRESH)"			>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_sdram_timing 	$(CONFIG_EMIF_SDRAM_TIMING)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_async_bank_1 	$(CONFIG_EMIF_ASYNC_BANK1)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_async_bank_2 	$(CONFIG_EMIF_ASYNC_BANK2)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_async_bank_3 	$(CONFIG_EMIF_ASYNC_BANK3)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "emif_async_bank_4 	$(CONFIG_EMIF_ASYNC_BANK4)" 				>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd0 			$(MTD_START_0),$(MTD_SIZE_0)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd1 			$(MTD_START_1),$(MTD_SIZE_1)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd2 			$(MTD_START_2),$(MTD_SIZE_2)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd3 			$(MTD_START_3),$(MTD_SIZE_3)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd4 			$(MTD_START_4),$(MTD_SIZE_4)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mtd5 			$(MTD_START_5),$(MTD_SIZE_5)" 					>>$(URLADER_CONFIG_FILE)
	$(ECHO) "sdram_size		$$(($(SDRAM_SIZE)<<20))" 						>>$(URLADER_CONFIG_FILE)
	$(ECHO) "flash_size		$$(($(FLASH_SIZE)<<20))" 						>>$(URLADER_CONFIG_FILE)
	$(ECHO) "system_clock		0" 											>>$(URLADER_CONFIG_FILE)
	$(ECHO) "mips_clock		0" 												>>$(URLADER_CONFIG_FILE)
# 	
	$(ECHO)	"# feste strings"												>>$(URLADER_CONFIG_FILE)
ifeq ($(CONFIG_URLADER_CHANGE_HWR),)
	$(ECHO)	"HWRevision			overwrite 		$(HW_REVISION)"				>>$(URLADER_CONFIG_FILE)
endif
	$(ECHO)	"ProductID		overwrite 	$(BOARD_REF)"						>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"usb_device_id		overwrite 	$(USB_DEVICE_ID)"				>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"usb_revision_id		overwrite 	$(USB_REVISION_ID)"			>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"usb_device_name		overwrite 	$(USB_DEVICE_NAME)"			>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"usb_manufacturer_name	overwrite 	AVM"						>>$(URLADER_CONFIG_FILE)
#
	$(ECHO)	"# variable strings"											>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"annex				once 		$(ANNEX)"						>>$(URLADER_CONFIG_FILE)
ifneq ($(CONFIG_URLADER_IP_ADDR),)
	$(ECHO)	"my_ipaddress		once 		$(CONFIG_URLADER_IP_ADDR)"		>>$(URLADER_CONFIG_FILE)
else
	$(ECHO)	"my_ipaddress		once 		192.168.178.1"					>>$(URLADER_CONFIG_FILE)
endif
	$(ECHO)	"SerialNumber		once 		0000000000000000"				>>$(URLADER_CONFIG_FILE)
ifeq ($(MTD_NAME_5),"jffs2")
	$(ECHO) "jffs2_size			once		48"								>>$(URLADER_CONFIG_FILE)
endif
#	für die Defaultconfig sind die MAC-Adressen veränderlich, im Linux werden die Festgeschrieben
#	$(ECHO)	"reserved			once 			00:04:0E:FF:FF:00"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"maca				once 			00:04:0E:FF:FF:01"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"macb				once 			00:04:0E:FF:FF:02"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"macwlan			once 			00:04:0E:FF:FF:03"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"macdsl				once 			00:04:0E:FF:FF:04"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"usb_board_mac		once 			00:04:0E:FF:FF:05"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"usb_rndis_mac		once 			00:04:0E:FF:FF:06"			>>$(URLADER_CONFIG_FILE)
#	$(ECHO)	"bluetooth			once 			00:04:0E:FF:FF:07"			>>$(URLADER_CONFIG_FILE)
#
	$(ECHO)	"# featurebits"													>>$(URLADER_CONFIG_FILE)
	$(ECHO)	"feature_pdefault	on"											>>$(URLADER_CONFIG_FILE)
	$(ECHO) "fw_crc			on"												>>$(URLADER_CONFIG_FILE)
ifeq ($(CONFIG_URLADER_BOOT_PORT),eth1)
	$(ECHO)	"use_cpmac_b		on"											>>$(URLADER_CONFIG_FILE)
endif
ifneq ($(CONFIG_XILINX_RESET),)
	$(ECHO)	"xilinx_reset		on"											>>$(URLADER_CONFIG_FILE)
endif
ifeq ($(TARGET_CPU),arm926)
	$(ECHO)	"arm926			on"												>>$(URLADER_CONFIG_FILE)
endif
ifeq ($(TARGET_CPU),arm1176)
	$(ECHO)	"arm926			on"												>>$(URLADER_CONFIG_FILE)
endif
ifeq ($(ENDIAN), big)
	$(ECHO)	"bigendian		on"												>>$(URLADER_CONFIG_FILE)
endif
ifeq ($(HW_REVISION),104)
	$(ECHO)	"Profi-VoIP			on"											>>$(URLADER_CONFIG_FILE)
endif
ifeq ($(HW_REVISION),103)
	$(ECHO)	"Profi-VoIP			on"											>>$(URLADER_CONFIG_FILE)
endif
ifneq ($(CONFIG_CPU_QUARZ_25),)
	$(ECHO) "cpu_quarz25		on"											>>$(URLADER_CONFIG_FILE)
endif
ifneq ($(CONFIG_DOUBLE_FW),)
	$(ECHO) "double_fw		on"												>>$(URLADER_CONFIG_FILE)
endif
ifneq ($(CONFIG_NAND_FS),)
	$(ECHO) "nand_fs		on"												>>$(URLADER_CONFIG_FILE)
endif

ifneq ($(CONFIG_URLADER_CHANGE_HWR),)
	memory=`grep default_urlader_config $(URLADER).map | head -1 | sed -e 's/.*0x00000000\([0-9a-fA-F]*\).*/0x\1/g'` ; \
	$(TARGET_HOME)/make_default_config -s \
		-i $(URLADER_CONFIG_FILE) -o urlader_config.bin \
		-endian_$(ENDIAN) \
		-word_swap_off \
		-hw_revision $(HW_REVISION) \
		-memory $$(($$memory)) \
		-maca 00:04:0E:FF:FF:01 \
		-macb 00:04:0E:FF:FF:02 \
		-macwlan 00:04:0E:FF:FF:03 \
		-macdsl 00:04:0E:FF:FF:04 \
		-usb_board_mac 00:04:0E:FF:FF:05 \
		-usb_rndis_mac 00:04:0E:FF:FF:06 
else
	memory=`grep default_urlader_config $(URLADER).map | head -1 | sed -e 's/.*0x00000000\([0-9a-fA-F]*\).*/0x\1/g'` ; \
	$(TARGET_HOME)/make_default_config -s \
		-i $(URLADER_CONFIG_FILE) -o urlader_config.bin \
		-endian_$(ENDIAN) \
		-word_swap_off \
		-memory $$(($$memory)) \
		-maca 00:04:0E:FF:FF:01 \
		-macb 00:04:0E:FF:FF:02 \
		-macwlan 00:04:0E:FF:FF:03 \
		-macdsl 00:04:0E:FF:FF:04 \
		-usb_board_mac 00:04:0E:FF:FF:05 \
		-usb_rndis_mac 00:04:0E:FF:FF:06 
endif

	# den urlader mit neuer Urladerconfig linken
	$(RM) ./$(URLADER_OBJ_DIR)/default_config.o 
	$(CC) $(AFLAGS) $(EXTRA_CFLAGS) -c ./$(SRC_DIR)/default_config.S -o ./$(URLADER_OBJ_DIR)/default_config.o 
	$(LD) $(LDFLAGS) -T$(URLADER).xn -o $(URLADER)_config.elf -Map $(URLADER).map $(OFORMAT) $(URLADER_OBJS) $(URLADER_ARCH_OBJS) $(LDLIB)

##########################################################################################
auto_html: $(URLADER_PRODUCTION_TAR) plattform_append_tar
	$(ECHO) "FIRMWARE_VERSION=\"${FIRMWARE_VERSION}\"" > $(URLADER_AUTO_HTML)
	$(ECHO) "ERSTELLT_AM=`date +\\\"%d.%m.%Y\\\"`" >> $(URLADER_AUTO_HTML)
	$(ECHO) "ERSTELLT_UM=`date +\\\"%H:%M:%S\\\"`" >> $(URLADER_AUTO_HTML)
	$(ECHO) "ERSTELLT_VON=\"`logname`\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "SVN_URL=`svn info | grep URL | cut -d' ' -f2`" >> $(URLADER_AUTO_HTML)
	$(ECHO) "SVN_VARIANTE_URL=`svn info | grep URL | cut -d' ' -f2 | sed -e \"s/.*\/branches\/\(.*\)/\/branches\/\1/g\"`" >> $(URLADER_AUTO_HTML)
	$(ECHO) "SVN_VERSION=$(URLADER_VERSION)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "PRODUKT_ANNEX=$(ANNEX)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "FW_SUBVERSION=${FIRMWARE_SUBVERSION}" >> $(URLADER_AUTO_HTML)
	$(ECHO) "PRODUKT=$(BOARD_REF)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "PRODUKT_SHOW_NAME=$(BOARD_REF)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "IMAGE_BUILDER=\"test\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "RELEASE=$(URLADER_RELEASE)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "BETA_RELEASE=$(URLADER_BETA_RELEASE)" >> $(URLADER_AUTO_HTML)
	$(ECHO) "IMG_BUILD_VERSION_BASE=test" >> $(URLADER_AUTO_HTML)
	$(ECHO) "FILESYSTEM2_FREESIZE=" >> $(URLADER_AUTO_HTML)
	$(ECHO) "KERNEL_FREESIZE=" >> $(URLADER_AUTO_HTML)
	$(ECHO) "PREFIX=\"-\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "WEB_UPDATE_IMAGE=\"test\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "OEMS=\"---\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "LAENDER=\"---\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "SPRACHE=\"---\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "AUTOHTML_ADDCMD1=" >> $(URLADER_AUTO_HTML)
	$(ECHO) "AUTOHTML_ADDFILE1=" >> $(URLADER_AUTO_HTML)
	$(ECHO) "FLASH_IMAGE=\"./tmp/$(URLADER_IMAGE)\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "RAFI_URLADER_UPDATE=\"./tmp/$(URLADER_IMAGE_RAFI)\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "RAFI_URLADER_PRE_PRODUCTION=\"./tmp/$(URLADER_PRODUCTION_TAR)\"" >> $(URLADER_AUTO_HTML)
	$(ECHO) "RAFI_URLADER_PRE_CONFIG=\"./tmp/$(URLADER_BOARD_REF).cfg\"" >> $(URLADER_AUTO_HTML)
	$(CP) $(URLADER_AUTO_HTML) ../tmp/
	$(CP) $(URLADER_IMAGE) ../tmp/
	$(CP) $(URLADER_IMAGE_RAFI) ../tmp/
	$(CP) $(URLADER_PRODUCTION_TAR) ../tmp/
	$(CP) $(URLADER_CONFIG_FILE) ../tmp/$(URLADER_BOARD_REF).cfg
	$(shell svn log >> ../tmp/AutoHtml_UrladerHistory)

##########################################################################################
set_config:
	make -C set_config clean all

##########################################################################################
$(URLADER_OBJ_DIR):
	if [ ! -d $(URLADER_OBJ_DIR) ] ; then mkdir -p $(URLADER_OBJ_DIR) ; fi

##########################################################################################
clean: clean_urlader clean_urlader_config clean_tools
	make -C zlib-1.2.2 clean
	$(RM) -f *.flash *.hex *.elf *.dis *.iic *.map *.tmp *.rafi *.bin *.image *.init
	$(RM) -f .depend
	$(RM) -f install
	$(RM) -f tools/*.hex
	$(RM) -f *.srec
	$(RM) -f *.tar.gz
	$(RM) -f .tools

##########################################################################################
clean_urlader:
	$(RM) -fr $(URLADER_OBJ_DIR)
	$(RM) -f urlader.*.xn 
	$(RM) -f $(URLADER).???.update

##########################################################################################
clean_urlader_config:
	$(RM) -f $(URLADER_CONF).dis $(URLADER_CONF).map

##########################################################################################
clean_tools:
	$(RM) -f bin2adam2-ram-format bin2hex bin2frm bin2iic make_default_config 
	make -C $(TARGET_HOME)/tools/urlader_config clean
ifneq ($(NO_PRE_URLADER),1) 
	make -C $(TARGET_HOME)/tools/urlader_loader clean_all
endif
	
##########################################################################################
install:
	$(ECHO) "install"

##########################################################################################
install_tar: 
	$(ECHO) "install_tar"
	$(TAR) czf 	$(INSTALL_TAR_FILE_NAME) \
 				add-file-urlader \
 				set_config/set_config \
 				set_config/config \
 				set_config/config.wlan \
 				set_config/config.tr069 \
 				set_config/config.unique_passwd \
 				$(URLADER_IMAGE_RAFI) \
 				$(URLADER_IMAGE) \
 				$(URLADER_CONFIG_FILE) \
				$(URLADER_PRODUCTION_TAR) \
 				$(URLADER_PRODUCTION_RAFI)


##########################################################################################
.PHONY: distribution install set_config zlib plattform_append_tar

##########################################################################################
-include .depend

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
