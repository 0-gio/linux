##########################################################################################
#
#
#
##########################################################################################
.SILENT:

##### Include the make variables (CC, etc...) #####

AS              = as
LD              = ld
CC              = gcc
AR              = ar
OBJCOPY         = objcopy
OBJDUMP         = objdump
GREP		    = grep
TOUCH           = touch
RM              = rm
CAT				= cat
CP              = cp
DD				= dd
ECHO            = echo -e
ECHO_ROT        = "\x1B[31m"
ECHO_GRUEN      = "\x1B[32m"

ECHO_GELB       = "\x1B[33m"
ECHO_BLAU       = "\x1B[34m"
ECHO_LILA       = "\x1B[35m"
ECHO_TUERKIS    = "\x1B[36m"
ECHO_HELL_GRAU  = "\x1B[37m"
ECHO_END        = "\x1B[0m"

HOSTCC			= gcc -Wall
HOSTLD			= gcc -Wall

TARGET_HOME		= $(shell pwd)

##########################################################################################
URLADER_CONFIG  = make_default_config
SRC_DIR			= src

OBJ_DIR			= obj_$(URLADER_CONFIG)

##########################################################################################
URLADER_CONFIG_SIZE 	= 1020
URLADER_CONFIG_II_SIZE 	= 1152
URLADER_CONFIG_VERSION 	= 2

##########################################################################################
INCLUDE_DIRS = -I./include -I../../include

EXTRAFLAGS   = -DURLADER_CONFIG_SIZE=$(URLADER_CONFIG_SIZE) \
			   -DURLADER_CONFIG_II_SIZE=$(URLADER_CONFIG_II_SIZE) \
			   -DURLADER_CONFIG_VERSION=$(URLADER_CONFIG_VERSION)

DISASS_FLAGS = 

CFLAGS 		+= -fno-builtin

ifeq ($(TARGET_CPU),vr9)
EXTRAFLAGS 	 += -DCONFIG_MIPS_VR9
endif
ifeq ($(TARGET_CPU),ar9)
EXTRAFLAGS 	 += -DCONFIG_MIPS_AR9
endif
ifeq ($(TARGET_CPU),virian)
EXTRAFLAGS 	 += -DCONFIG_MIPS_VIRIAN
endif
ifeq ($(TARGET_CPU),wasp)
EXTRAFLAGS 	 += -DCONFIG_MIPS_AR9344
endif
ifeq ($(TARGET_CPU),ikanos)
EXTRAFLAGS 	 += -DCONFIG_MIPS_IKANOS
endif
ifeq ($(TARGET_CPU),ur8)
EXTRAFLAGS 	 += -DCONFIG_MIPS_UR8
endif
ifeq ($(TARGET_CPU),mipsel)
EXTRAFLAGS 	 += -DCONFIG_MIPS_AR7
endif
ifeq ($(TARGET_CPU),arm946e)
EXTRAFLAGS	 += -DARM946e
endif
ifeq ($(TARGET_CPU),arm926)
EXTRAFLAGS	 += -DARM926
endif
ifeq ($(TARGET_CPU),arm1176)
EXTRAFLAGS	 += -DARM926 -DARM1176
endif
INCLUDE_DIRS += -I../../include/$(TARGET_CPU)

##########################################################################################
OBJS    = \
		  $(OBJ_DIR)/urlader_config.o

##########################################################################################
all: urlader_version objects
	$(CP) $(URLADER_CONFIG) ../../$(URLADER_CONFIG)

##########################################################################################
urlader_version:
	$(ECHO) "#ifndef _URLADER_VERSION_" > include/urlader_version.h
	$(ECHO) "#define _URLADER_VERSION_" >> include/urlader_version.h
	$(ECHO) "#define URLADER_VERSION	$(URLADER_VERSION_TMP)" >> include/urlader_version.h
ifeq ($(TARGET_CPU),arm1176)
	$(ECHO) "#define MEMORY	($(URLADER_START_ADDR) + 0x580 + 1020 + 8192 + 4)" >> include/urlader_version.h
else
	$(ECHO) "#define MEMORY	$(URLADER_START_ADDR)" >> include/urlader_version.h
endif
	$(ECHO) "#endif" >> include/urlader_version.h

##########################################################################################
objects: $(OBJ_DIR) $(OBJS) 
	$(HOSTLD) $(LDFLAGS) -o $(URLADER_CONFIG) $(OBJS)
	
##########################################################################################
./$(OBJ_DIR)/%.o:	./$(SRC_DIR)/%.c
	$(HOSTCC) $(CFLAGS) $(INCLUDE_DIRS) $(EXTRAFLAGS) -c $< -o $@ 

##########################################################################################
clean: 
	$(RM) -fr $(OBJ_DIR)
	$(RM) -f $(URLADER_CONFIG)
	$(RM) -f depend.mak
	$(RM) -f *.elf
	$(RM) -f ./$(SRC_DIR)/default_urlader_config.c
	$(RM) -f ./include/hw_emif.h
	$(RM) -f ./include/urlader_config.h
	$(RM) -f urlader_config

##########################################################################################
make_link:
	if [ ! -e ./$(SRC_DIR)/default_urlader_config.c ] ; then \
		ln -s ../../src/urlader_config.c ./$(SRC_DIR)/default_urlader_config.c ; fi
	if [ ! -e ./include/hw_emif.h ] ; then \
		ln -s ../../include/hw_emif.h ./include/hw_emif.h ; fi
	if [ ! -e ./include/urlader_config.h ] ; then \
		ln -s ../../include/urlader_config.h ./include/urlader_config.h ; fi

##########################################################################################
depend:
	$(RM) -f depend.mak
	for i in $(URLADER_OBJS) ; do \
		filename=`echo $$i | sed -e "s/.*$(OBJ_DIR)\/\(.*\).o/$(SRC_DIR)\/\1.c/g"`; \
		if [ ! -f $$filename ] ; then \
			filename=`echo $$i | sed -e "s/.*$(OBJ_DIR)\/\(.*\).o/$(SRC_DIR)\/\1.S/g"`; \
		fi ; \
		$(CC) $(CFLAGS) -M $$filename | sed -e "s/^\(.*\).o:/$(OBJ_DIR)\/\1.o:/g" >>depend.mak ; \
		echo -e "\n" >>depend.mak ; \
	done

##########################################################################################
$(OBJ_DIR):
	if [ ! -d $(OBJ_DIR) ] ; then mkdir -p $(OBJ_DIR) ; fi

##########################################################################################
.PHONY: 

##########################################################################################
-include depend.mak

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
