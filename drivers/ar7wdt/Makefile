
#EXTRA_CFLAGS += 

# The target object and module list name.

O_TARGET	:= vmlinux-obj.o

# Objects that export symbols.

export-objs  := ar7wdt_main.o  

# Multipart objects.

list-multi	:= ar7wdt.o
ar7wdt-objs	:= ar7wdt_main.o ar7wdt_file.o wdtimer.o

# Each configuration option enables a list of files.

obj-$(CONFIG_AR7WDT)		+= ar7wdt.o

# The global Rules.make.

include $(TOPDIR)/Rules.make

# Link rules for multi-part drivers.

ar7wdt.o: $(ar7wdt-objs)
	$(LD) -r -o $@ $(ar7wdt-objs)
