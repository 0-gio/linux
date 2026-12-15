#####################################################################################
#
#   vim: noexpandtab
#
#####################################################################################
.SILENT:
.SUFFIXES : .c .o .s .asm .as .obj

MAKEFILE_ROOTDIR := $(MAKEDIR)  

################################################################################
#
#      TOOLS
#
################################################################################

WINE_CMD  := wine ../tools/windows/

CC  	  := $(WINE_CMD)cl6x.exe -q
AA  	  := $(WINE_CMD)ar6x.exe
HX  	  := $(WINE_CMD)hex6x.exe
LIB_EXE   := $(WINE_CMD)ar6x
ASM       := $(WINE_CMD)asm6x
ECHO      := echo
MAKEDEP   := $(WINE_CMD)makedep.exe
RM		  := rm -f
CD  	  := cd
MKDIR     := mkdir
CP 		  := cp
MAKE	  := make
CAT		  := cat
SED		  := sed

TI_INCLUDE    := ../tools/windows/ti_include
SVN_OS_LIBDIR := ../libs

ifneq ($(DEBUG),0)
DEBUG 	:= 1
VERSION := -d
else
DEBUG 	:= 0
VERSION := -r
endif

################################################################################
# Auswahl der Lib
################################################################################
OS_LIBNAME 	  := pcmroute

ifeq ($(MAJOR_VERSION),)
MAJOR_VERSION :=2
endif

################################################################################
OS_LIB   := $(OS_LIBNAME)$(VERSION)
SRC_DIR  := .
OBJ_DIR  := obj-$(OS_LIB)
ASM_DIR  := asm-$(OS_LIB)
TEMP_DIR := tmp

################################################################################
OPT_SPEED  := -o3 -on2 
OPT_MEMORY := -o2 -ms3 -on2
OPT_BOTH   := -o3 -ms2 -on2

################################################################################
LIB_FLAGS  := aq
C_FLAGS    := -mw -mx -q -c -k -mb -mv6205 -b -s -as -al $(C_INCL) \
    	      -fr$(OBJ_DIR) -fs$(ASM_DIR) -ft$(TEMP_DIR) \
			  $(OPT_BOTH)
	    	  

C_DEFINES  := -DAR7_UBIK2 -D__DSP__ -D__far=far \
			  -DPCMROUTE_SUPPORT_DTMFGEN \
			  -DPCMROUTE_SUPPORT_16KHZ \
			  -DPCMROUTE_SUPPORT_LMR=4 \
			  -DPCMROUTE_SUPPORT_DTMFSCAN=3 \
			  -DPCMROUTE_SUPPORT_EC=3 \
 			  -DPCMROUTE_SUPPORT_PLC=4 
#define PCMROUTE_SUPPORT_CODECS=8
ifeq ($(DEBUG), 0)
C_DEFINES  += -DNDEBUG
else
C_DEFINES  += -DUBIK2_DEBUG_PRINTF 
endif

################################################################################
C_INCL  = -I../libs \
		  -I../glue_lib/include  \
		  -I$(TI_INCLUDE)

DEP_OPT = -A -D -Xignore.mak -I$(TI_INCLUDE)

################################################################################
OBJFILES = \
	$(OBJ_DIR)/mcsp_link.obj\
	$(OBJ_DIR)/pcmroute.obj\
	$(OBJ_DIR)/pcmroute_shared.obj\
	$(OBJ_DIR)/pcmroute_lmr.obj\
	$(OBJ_DIR)/pcmroute_fastplc.obj\
	$(OBJ_DIR)/pcmroute_g722.obj\
	$(OBJ_DIR)/pcmroute_dtmfscan.obj\
	$(OBJ_DIR)/pcmroute_dtmfgen.obj\
	$(OBJ_DIR)/pcmroute_smpconv.obj\
	$(OBJ_DIR)/pcmroute_dsp.obj\
	$(OBJ_DIR)/dsp_ohio_isdnab.obj\
	$(OBJ_DIR)/echok.obj\
	$(OBJ_DIR)/intecho.obj\
	$(OBJ_DIR)/fft.obj

DEPEND_LIST = \
		$(SRC_DIR)/pcmroute_*.c \
		$(SRC_DIR)/*echo*.c \
	   	$(SRC_DIR)/fft.c

################################################################################
all: start_text depend gen_lib

################################################################################
#       Regeln zum Erzeugen von OBJ Files
################################################################################
$(OBJ_DIR)/%.obj : $(SRC_DIR)/%.c
			$(ECHO) Compiling "$<"
			$(CC) -c $(C_FLAGS) $(C_DEFINES) $(C_INCL) $<

################################################################################
#       Erzeugen der OS Lib
################################################################################
gen_lib: update_version $(OBJFILES)
	$(ECHO) Creating "$(OS_LIB).lib" "and copy to" $(SVN_OS_LIBDIR) 
	$(RM) $(OS_LIB).lib
	$(LIB_EXE) $(LIB_FLAGS) $(OS_LIB).lib $(OBJFILES)
	$(CP) $(OS_LIB).lib $(SVN_OS_LIBDIR)/$(OS_LIB).lib

################################################################################
#       Erzeugen der Abhängigkeiten
################################################################################
depend: update_version 
	$(ECHO) "Creating depend ..."
	gcc -M $(DEPEND_LIST) $(C_DEFINES) -U__linux__ $(C_INCL) >.tmp
	$(CAT) .tmp | $(SED) -e "s/\(.*\):\(.*\)/$(OBJ_DIR)\/\1bj:\2/g" >.depend
	$(RM) .tmp

################################################################################
#       Anlegen der Verzeichnisse
################################################################################
dirs:
	$(ECHO) "Creating dirs ..."
	if [ ! -d $(OBJ_DIR) ] ; then $(MKDIR) $(OBJ_DIR) ; fi
	if [ ! -d $(TEMP_DIR) ] ; then $(MKDIR) $(TEMP_DIR) ; fi
	if [ ! -d $(ASM_DIR) ] ; then $(MKDIR) $(ASM_DIR) ; fi

################################################################################
rmdirs:
	if [ -d $(OBJ_DIR) ] ; then $(RM) -r $(OBJ_DIR); fi
	if [ -d $(TEMP_DIR) ] ; then $(RM) -r $(TEMP_DIR); fi
	if [ -d $(ASM_DIR) ] ; then $(RM) -r $(ASM_DIR); fi

################################################################################
#       Aufräumen
################################################################################
clean:
	$(ECHO) cleanup project ...
	if [ -d $(OBJ_DIR) ] ; then $(RM) $(OBJ_DIR)/*.* ; fi
	if [ -d $(TEMP_DIR) ] ; then $(RM) $(TEMP_DIR)/*.* ; fi
	if [ -d $(ASM_DIR) ] ; then $(RM) $(ASM_DIR)/*.* ; fi
	$(RM) $(OS_LIB).lib
	$(RM) $(OS_LIBNAME)_version.h

###############################################################################
help: usage

usage:
	$(ECHO) "------------------------------------------------------------------"
	$(ECHO) "Makefile fuer PCMROUTER (regelt Kommunikation MIPS/McBSP/DSP)	   "
	$(ECHO) "                                                          		   "
	$(ECHO) "Ziele: depend, dirs, clean, all, everything, clean_all            "
	$(ECHO) "zusaetzliche Parameter:                                           "
	$(ECHO) "DEBUG=0/1      -   Release-Version (default:Debugversion)	 	   " 
	$(ECHO) "------------------------------------------------------------------"

start_text:
	$(ECHO) "--------------------------------------------------------"
	$(ECHO) "Startverzeichniss: $(MAKEDIR)							 "
	$(ECHO) "Ziel:$(OS_LIB).lib										 " 	
	$(ECHO) "--------------------------------------------------------"

###############################################################################
# Alle Versionen generieren
###############################################################################
everything:
	$(MAKE) depend
	$(ECHO) "Release-Versionen"
	$(MAKE) DEBUG=0 dirs clean all
	$(ECHO) "Debug-Versionen"
	$(MAKE) DEBUG=1 dirs clean all

###############################################################################
# komplett aufräumen
###############################################################################
clean_all:
	$(ECHO) "Alle Release-Versionen loeschen"
	$(MAKE) DEBUG=0 clean rmdirs 
	$(ECHO) "Alle Debug-Versionen loeschen"
	$(MAKE) DEBUG=1 clean rmdirs
	$(RM) .depend
	$(RM) svnversion.h

###############################################################################
# 	erzeugt svnversion.h mit entsprechender Revision
###############################################################################
update_version:
	$(ECHO) "/*-- autogenerated svnversion.h ---*/" > svnversion.h
	$(ECHO) "const char svnVersion[] = \""[$(OS_LIB)=$(MAJOR_VERSION).`svnversion .`"] \";" >> svnversion.h  

-include .depend
