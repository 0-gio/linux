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

PROJECT  		:= pcmrouter

MAKEDIR := 
RM         := rm -f
ECHO       := echo
MAKE       := make
CD  	   := cd
CP 		   := cp
CAT		   := cat	
MV		   := mv
MKDIR      := mkdir
TOUCH	   := touch
SVNVERSION := svnversion
SED 	   := sed
OBJ_DIR := obj-$(PROJECT)-$(VERSION)
SRC_DIR := .
LIB_EXT := a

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

ifneq ($(REMOTE),1)
C_DEFINES  := -DPCMLINK_NO_VOICE_DSP 
else
C_DEFINES  := 
VERSION	   := -remote$(VERSION)
endif


################################################################################
OS_LIB   := $(OS_LIBNAME)$(VERSION)
SRC_DIR  := .
OBJ_DIR  := obj-$(OS_LIB)
ASM_DIR  := asm-$(OS_LIB)
TEMP_DIR := tmp

################################################################################

################################################################################
LIB_FLAGS  := aq
C_FLAGS    := 
	    	  

C_DEFINES  += -DMAINTEST -D__far= -DMAINTEST_KERNEL \
			  -DPCMROUTE_SUPPORT_EC=3 -DPCMROUTE_SUPPORT_PLC=8 -DPCMROUTE_SUPPORT_DTMFSCAN=4 \
			  -DPCMROUTE_SUPPORT_LMR=4 -DPCMROUTE_SUPPORT_DTMFGEN -DPCMROUTE_SUPPORT_16KHZ \
			  -DPCMROUTE_SUPPORT_G722_64=8 -DPCMROUTE_SUPPORT_EQUALIZE=8 -DPCMROUTE_SUPPORT_DECTFILTER=5
#define PCMROUTE_SUPPORT_CODECS=8
ifeq ($(DEBUG), 0)
C_DEFINES  += -DNDEBUG
C_FLAGS    += -O2
else
C_FLAGS    += -O0 -ggdb -Wall -Wextra
endif

################################################################################
C_INCL  = 

DEP_OPT = -A -D -Xignore.mak

################################################################################
OBJFILES = \
	$(OBJ_DIR)/pcmroute.o\
	$(OBJ_DIR)/pcmroute_kernel.o\
	$(OBJ_DIR)/pcmroute_shared.o\
	$(OBJ_DIR)/pcmroute_lmr.o\
	$(OBJ_DIR)/pcmroute_fastplc.o\
	$(OBJ_DIR)/pcmroute_slotlist.o\
	$(OBJ_DIR)/pcmroute_dtmfscan.o\
	$(OBJ_DIR)/pcmroute_dtmfgen.o\
	$(OBJ_DIR)/pcmroute_smpconv.o\
	$(OBJ_DIR)/pcmroute_ec.o\
	$(OBJ_DIR)/pcmroute_g722.o\
	$(OBJ_DIR)/pcmroute_dectfilter.o\
	$(OBJ_DIR)/pcmroute_band3eq.o\
	$(OBJ_DIR)/pcmroute_ced.o\
	$(OBJ_DIR)/dtmf_decoder.o\
	$(OBJ_DIR)/ec_output.o\
	$(OBJ_DIR)/adaptor_statemachine.o\
	$(OBJ_DIR)/echok.o\
	$(OBJ_DIR)/intecho.o\
	$(OBJ_DIR)/fft.o \

ifeq ($(REMOTE),1)
OBJFILES += \
			$(OBJ_DIR)/_pcmroute_shared.o \
			$(OBJ_DIR)/pcmroute_dsp.o
endif

DEPEND_LIST = \
		$(SRC_DIR)/pcmroute_*.c \
		$(SRC_DIR)/*echo*.c \
	   	$(SRC_DIR)/fft.c

# all1: start_text update_version $(SRC_DIR)/_pcmroute_shared.c $(OBJFILES)

################################################################################
all: start_text clean dirs depend $(SRC_DIR)/_pcmroute_shared.c update_version $(OBJFILES)
		   $(ECHO) Generate Libfiles $(LIBFILES)
			for i in $(LIBFILES) ; do \
                 $(ECHO) Entering directory `dirname $$i` - `basename $$i` ;\
                 $(CD) `dirname $$i` ; \
                 $(RM) `basename $$i` ; \
                 $(MAKE) -f test.mak LIBNAME=`basename $$i` CC=$(CC) PROJECT_EXT=-$(PROJECT)-$(WINE_IF) DEBUG=$(DEBUG) C_DEFINES="$(C_DEFINES)" LIB_INCL=$(LIB_INCL) C_FLAGS="$(C_FLAGS)";  \
                 $(ECHO) Leaving directory ; \
            	 $(CD) .. ; \
 			done
			echo "$(CC) $(OBJFILES) $(LIB_SPEC) $(LIBFILES) $(LIBS:%=-l%) -o $(PROJECT)"
			$(CC) $(OBJFILES) $(LIB_SPEC) $(LIBFILES) $(LIBS:%=-l%) -o $(PROJECT)
			readelf -s  $(PROJECT) > $(PROJECT)$(VERSION).sym

################################################################################
#       Regeln zum Erzeugen von OBJ Files
################################################################################
$(OBJ_DIR)/%.o : $(SRC_DIR)/%.c
			$(ECHO) Compiling  "$<" with $(CC)
			$(CC) -c $(C_FLAGS) $(C_DEFINES) $(LIB_INCL) $(C_INCL) $< -o $(OBJ_DIR)/$*.o

$(SRC_DIR)/_pcmroute_shared.c:  pcmroute_shared.c
			echo "#if defined(MAINTEST_KERNEL)"	>   _pcmroute_shared.c
			echo "#undef MAINTEST_KERNEL"	    >>  _pcmroute_shared.c
			echo "#define MAINTEST_DSP"	    	>>  _pcmroute_shared.c
			echo "#endif"						>>  _pcmroute_shared.c
			cat pcmroute_shared.c   			>> _pcmroute_shared.c


################################################################################
#       Erzeugen der Abhängigkeiten
################################################################################
depend:
	$(ECHO) "Creating depend ..."
	$(CC) -M $(DEPEND_LIST) $(C_DEFINES) $(C_FLAGS) $(LIB_INCL) $(C_INCL) >.tmp
	$(CAT) .tmp | $(SED) -e "s/\(.*\):\(.*\)/$(OBJ_DIR)\/\1:\2/g" >.depend
	$(RM) .tmp
	for i in $(LIBFILES) ; do \
		 $(ECHO) Entering directory `dirname $$i` - `basename $$i` ;\
		 $(CD) `dirname $$i` ; \
		 $(MAKE) -f test.mak depend LIBNAME=`basename $$i` CC=$(CC) PROJECT_EXT=-$(PROJECT)-$(WINE_IF) DEBUG=$(DEBUG) C_DEFINES="$(C_DEFINES)" C_FLAGS="$(C_FLAGS)" ; \
		 $(ECHO) Leaving directory ; \
		 $(CD) .. ; \
	done

################################################################################
#       Anlegen der Verzeichnisse
################################################################################
dirs:
	$(ECHO) "Creating dirs ..."
	if [ ! -d $(OBJ_DIR) ] ; then $(MKDIR) $(OBJ_DIR) ; fi
	for i in $(LIBFILES) ; do \
		 $(ECHO) Entering directory `dirname $$i` - `basename $$i` ;\
		 $(CD) `dirname $$i` ; \
		 $(MAKE) -f test.mak dirs LIBNAME=`basename $$i` CC=$(CC) PROJECT_EXT=-$(PROJECT)-$(WINE_IF) DEBUG=$(DEBUG) C_DEFINES="$(C_DEFINES)" C_FLAGS="$(C_FLAGS)" ;  \
		 $(ECHO) Leaving directory ; \
		 $(CD) .. ; \
	done

################################################################################
rmdirs:
	if [ -d $(OBJ_DIR) ] ; then $(RM) -r $(OBJ_DIR); fi
	for i in $(LIBFILES) ; do \
		 $(ECHO) Entering directory `dirname $$i` - `basename $$i` ;\
		 $(CD) `dirname $$i` ; \
		 $(MAKE) -f test.mak rmdirs LIBNAME=`basename $$i` CC=$(CC) PROJECT_EXT=-$(PROJECT)-$(WINE_IF) DEBUG=$(DEBUG) C_DEFINES="$(C_DEFINES)" C_FLAGS="$(C_FLAGS)" ;  \
		 $(ECHO) Leaving directory ; \
		 $(CD) .. ; \
	done

################################################################################
#       Aufräumen
################################################################################
clean:
	$(ECHO) cleanup project ...
	if [ -d $(OBJ_DIR) ] ; then $(RM) $(OBJ_DIR)/*.* ; fi
	for i in $(LIBFILES) ; do \
		 $(ECHO) Entering directory `dirname $$i` - `basename $$i` ;\
		 $(CD) `dirname $$i` ; \
		 $(MAKE) -f test.mak clean LIBNAME=`basename $$i` CC=$(CC) PROJECT_EXT=-$(PROJECT)-$(WINE_IF) DEBUG=$(DEBUG) C_DEFINES="$(C_DEFINES)" C_FLAGS="$(C_FLAGS)" ;  \
		 $(ECHO) Leaving directory ; \
		 $(CD) .. ; \
	done

###############################################################################
# 	erzeugt svnversion.h mit entsprechender Revision
###############################################################################
update_version:
	$(ECHO) "/*-- autogenerated svnversion.h ---*/" > svnversion.h
	$(ECHO) "const char svnVersion[] = \""[$(OS_LIB)=$(MAJOR_VERSION).`svnversion .`"] \";" >> svnversion.h  


###############################################################################
install: dirs clean all depend
help: usage

usage:
	$(ECHO) '---- MAKEFILE ------------------------------------------------------'
	$(ECHO) "Start erfolgt von Verzeichniss `pwd`  						 "
	$(ECHO) 'Zusaetzliche Parameter: DEBUG=1/0  (default: 1) 					 ' 	
	$(ECHO) '--------------------------------------------------------------------'

start_text:
	$(ECHO) '--------------------------------------------------------'
	$(ECHO) "Startverzeichniss: `pwd` 						 		 "
	$(ECHO) 'Ziel:$(PROJECT)	   								     ' 	
	$(ECHO) 'DEBUG: $(DEBUG)  					 					 '
	$(ECHO) '--------------------------------------------------------'

-include .depend
