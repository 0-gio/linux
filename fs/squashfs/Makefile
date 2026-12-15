#
# Makefile for the linux squashfs routines.
#

O_TARGET := squashfs.o 
EXTRA_CFLAGS += -I../inflate_fs

obj-y  := inode.o lzma_decode.a

obj-m := $(O_TARGET)

include $(TOPDIR)/Rules.make
