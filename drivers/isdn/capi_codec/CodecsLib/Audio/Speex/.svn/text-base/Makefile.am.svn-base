##
## $Id: Makefile.am,v 1.2 2007-03-28 13:54:46 calle Exp $
##

AUTOMAKE_OPTIONS	= foreign
CLEANFILES              = *~ comperr
MAINTAINERCLEANFILES    = configure aclocal.m4 Makefile.in config.h.in \
			  stamp-h stamp-h.in comperr core

SHAREDLIBS=$(shell pwd)/../../../..
include $(SHAREDLIBS)/ar7def.mk

DEFS = $(PROJECTDEFS)

INCLUDES = \
   -I.. \
   -I../.. \
   -I../../../../h \
   $(all_includes)

# libspeex laeuft unter Kernel 2.6 nicht mit
# "-O3 -finline-functions -Winline -funroll-loops"
CFLAGS = -D_GNU_SOURCE $(PROJECTCFLAGS) -O2 -D_LIBC \
         -DOUT_OF_SPECS_OPTIMIZATION $(CODEX_CPU_CFLAGS) -Wall 

lib_LTLIBRARIES = libspeex.la

libspeex_la_LDFLAGS = -version-info 2:0:0

# -Wc, damit es keine Probleme wegen uclibc/libslab etc. gibt.
AM_LDFLAGS = -L$(TARGETFS)/lib -Wc,-nostdlib -Wc,$(shell $(CC) -print-libgcc-file-name)

libspeex_la_LIBADD = -lm_pic

vpath %.c .:..:../..


# Speex
libspeex_la_SOURCES = \
	AudioDecoderSpeex.c AudioEncoderSpeex.c \
	speex.c \
	speex_bits.c \
	speex_callbacks.c \
	speex_cb_search.c \
	speex_exc_10_16_table.c \
	speex_exc_10_32_table.c \
	speex_exc_20_32_table.c \
	speex_exc_5_256_table.c \
	speex_exc_5_64_table.c \
	speex_exc_8_128_table.c \
	speex_filters.c \
	speex_gain_table.c \
	speex_gain_table_lbr.c \
	speex_hexc_10_32_table.c \
	speex_hexc_table.c \
	speex_high_lsp_tables.c \
	speex_lpc.c \
	speex_lsp.c \
	speex_lsp_tables_nb.c \
	speex_ltp.c \
	speex_math_approx.c \
	speex_misc.c \
	speex_modes.c \
	speex_nb_celp.c \
	speex_preprocess.c \
	speex_quant_lsp.c \
	speex_sb_celp.c \
	speex_smallft.c \
	speex_stereo.c \
	speex_vbr.c \
	speex_vq.c

libtool: $(LIBTOOL_DEPS)
	$(SHELL) ./config.status --recheck

*.o: libtool
