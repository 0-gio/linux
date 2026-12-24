#
# Makefile for the memory technology device drivers.
#
# Note! Dependencies are done automagically by 'make dep', which also
# removes any old dependencies. DON'T put your own dependencies here
# unless it's something special (ie not a .c file).
#
# Note 2! The CFLAGS definitions are now inherited from the
# parent makes..
#
# $Id: Makefile 1.4 2003/12/16 08:28:16Z mpommerenke Exp $

EXTRA_CFLAGS += -DFLASH_FS_INDEX

# The target object and module list name.

O_TARGET	:= tffs-2.0.o

# Objects that export symbols.

export-objs  := tffs_intern.o tffs_mtd.o

# Multipart objects.

list-multi	:= tffs-2.0.o
tffs-objs	:= tffs_init.o tffs_open.o tffs_read.o tffs_write.o tffs_ioctl.o tffs_mtd.o tffs_intern.o tffs_proc.o

# Each configuration option enables a list of files.

obj-$(CONFIG_TFFS2)		+= tffs-2.0.o

# The global Rules.make.

include $(TOPDIR)/Rules.make

# Link rules for multi-part drivers.

tffs-2.0.o: $(tffs-objs)
	$(LD) -r -o $@ $(tffs-objs)
