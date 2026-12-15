##########################################################################################
#
#
#
##########################################################################################
.SILENT:

export PATH := $(PATH)

##### Include the make variables (CC, etc...) #####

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

HOSTCC			= gcc 
HOSTLD			= gcc

TARGET_HOME		= $(shell pwd)

SRC_DIR			= src
OBJ_DIR         = obj
LHA				= urlader_lha

##########################################################################################
INCLUDE_DIRS = -I. -Iinclude

EXTRAFLAGS   = -DHAVE_CONFIG_H -DSUPPORT_LH7   

DISASS_FLAGS = -b elf32-little --debugging --disassemble-all --line-numbers  -EL --source -w
			   

######## DEBUG #########
ifneq ($(DEBUG),0)
DEBUG_FLAGS  = -g -ggdb -G 0 -DGDB
GCC_FLAGS    = 
LDFLAGS      = 
else
EXTRAFLAGS	 += -DNDEBUG
GCC_FLAGS    = -Os
LDFLAGS		 = -Wall -g -O2
endif

CFLAGS       = -Wall $(INCLUDE_DIRS)

AFLAGS       = $(GCC_FLAGS) -Wall -Wno-trigraphs -nostdinc -mno-abicalls -fno-pic \
		       -nostdlib

OFORMAT      = 

##########################################################################################
C_OBJS    = \
		  $(OBJ_DIR)/append.o \
		  $(OBJ_DIR)/bitio.o \
		  $(OBJ_DIR)/crcio.o \
		  $(OBJ_DIR)/dhuf.o \
		  $(OBJ_DIR)/huf.o \
		  $(OBJ_DIR)/maketbl.o \
		  $(OBJ_DIR)/maketree.o \
		  $(OBJ_DIR)/shuf.o \
		  $(OBJ_DIR)/slide.o \
		  $(OBJ_DIR)/compress_lha.o

##########################################################################################
all: $(OBJ_DIR) $(C_OBJS) $(LHA)

##########################################################################################
$(LHA):
	$(HOSTLD) $(LDFLAGS) -o $(LHA) $(C_OBJS)

##########################################################################################
./$(OBJ_DIR)/%.o:	./$(SRC_DIR)/%.c 
	$(ECHO) $(ECHO_ROT) compiling $< for 'lha' ...$(ECHO_END)
	$(HOSTCC) $(CFLAGS) $(EXTRAFLAGS) -c $< -o $@ 

##########################################################################################
depend:
	$(RM) -f depend.mak
	for i in $(C_OBJS) ; do \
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
clean: 
	$(RM) -f *.flash
	$(RM) -f depend.mak
	$(RM) -f tools/*.hex
	$(RM) -f *.hex
	$(RM) -f *.elf
	$(RM) -f *.bin
	$(RM) -f *.map
	$(RM) -f $(LHA)
	$(RM) -fr $(OBJ_DIR)

##########################################################################################
.PHONY: distribution

##########################################################################################
-include depend.mak

#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
