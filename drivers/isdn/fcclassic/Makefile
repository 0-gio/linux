###################################################################################################################
#
#   vim: noexpandtab
#
###################################################################################################################

O_TARGET		:= vmlinux-obj.o

# Directories and the like...
# 
STACK			:= stack/src
EBENE1			:= ebene1/src
BLOCK			:= blk_ipac/src
ISDN_AB			:= isdn_ab/src
OSLIB			:= os/src

BINARY_O		:= binarypart.o
BINARY_A		:= binarypart.a
LIBS_BINARY		:= $(STACK)/stack-dss1.a $(EBENE1)/e1r-4.a $(BLOCK)/blk.a $(ISDN_AB)/isdn_ab.a
LIBS			:= $(OSLIB)/oslib.a $(LIBS_BINARY)
ANALOGLIBS		:= libs/a1dtmf.a libs/a1fax3.a libs/a1modem.a libs/a1uti.a libs/a1v110.a \
			   libs/a1v34.a libs/a1v42bis.a

OBJS_SOURCE		:= $(OSLIB)/main.o $(OSLIB)/driver.o $(OSLIB)/lib.o $(OSLIB)/tables.o \
			   $(OSLIB)/queue.o $(OSLIB)/tools.o
OBJS_BINARY		:= $(OSLIB)/libstub.o $(OSLIB)/io.o 
ifeq ($(CONFIG_FCCLASSIC_FAX),y)
OBJS_BINARY		+= $(OSLIB)/heap.o
endif
OBJS_OSLIB		:= $(OBJS_SOURCE) $(OBJS_BINARY)

# Kernel build declarations...
#
list-multi		:= fcclassic.o
fcclassic-objs		:= $(LIBS)

subdir-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= $(STACK)
subdir-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= $(EBENE1)
subdir-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= $(BLOCK)
subdir-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= $(ISDN_AB)
subdir-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= $(OSLIB)

obj-$(CONFIG_ISDN_CAPI_FCCLASSIC)	+= fcclassic.o $(LIBS)

include $(TOPDIR)/Rules.make

# Three-step linking:
#
fcclassic.o:		$(OBJS_SOURCE) $(BINARY_O)
			@echo "[Linking driver...]"
			$(LD) -r -o $@ $(OBJS_SOURCE) $(BINARY_O)

$(BINARY_O):		$(BINARY_A)
			@echo "[Creating object file for binary part]"
			$(LD) -r -u avm_lib_attach -u avm_lib_detach -u avm_time_base $(BINARY_A) -o $@
	
$(BINARY_A):		$(OBJS_BINARY) $(LIBS_BINARY) $(ANALOGLIBS) merge_ar
			@echo "[Creating library file for binary part]"
			$(AR) -M < merge_ar

merge_ar:
			rm -f merge_ar
			@echo "; Library merging ar script" >merge_ar
			@echo "CREATE binarypart.a" >>merge_ar
			@for obj in $(OBJS_BINARY); do echo "ADDMOD $$obj"; done >>merge_ar
			@echo "ADDLIB stack/src/stack-dss1.a" >>merge_ar
			@echo "ADDLIB ebene1/src/e1r-4.a" >>merge_ar
			@echo "ADDLIB blk_ipac/src/blk.a" >>merge_ar
ifeq ($(strip $(CONFIG_FCCLASSIC_FRITZX)),y)
			@echo "ADDLIB isdn_ab/src/isdn_ab.a" >>merge_ar
endif
ifeq ($(strip $(CONFIG_FCCLASSIC_DTMF)),y)
			@echo "ADDLIB libs/a1dtmf.a" >>merge_ar
endif
ifeq ($(strip $(CONFIG_FCCLASSIC_FAX)),y)
			@echo "ADDLIB libs/a1fax3.a" >>merge_ar
			@echo "ADDLIB libs/a1v34.a" >>merge_ar
endif
ifeq ($(strip $(CONFIG_FCCLASSIC_MODEM)),y)
			@echo "ADDLIB libs/a1modem.a" >>merge_ar
endif
			@echo "ADDLIB libs/a1uti.a" >>merge_ar
			@echo "ADDLIB libs/a1v110.a" >>merge_ar
			@echo "ADDLIB libs/a1v42bis.a" >>merge_ar
			@echo "SAVE" >>merge_ar
			@echo "END" >>merge_ar
			
$(OBJS_OSLIB):		$(OSLIB)/oslib.a
	
$(LIBS):	;	@echo "[Target: $@]"
			make -C `dirname $@` CFLAGS="$(CFLAGS)" lib

$(ANALOGLIBS):		analoglibs.tar.gz
			@tar -xzf analoglibs.tar.gz -C libs
			

