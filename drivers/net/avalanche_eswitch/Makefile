# File: drivers/net/avalanche_cpmac/Makefile
#
# Makefile for the Linux network (CPMAC) device drivers.
#


O_TARGET := avalanche_eswitch.o
obj-$(CONFIG_MIPS_AVALANCHE_ESWITCH) += avalanche_eswitch.o
list-multi      := avalanche_eswitch.o


EXTRA_CFLAGS :=  -Ihal -Idrv -I ../../../include/asm-mips/avalanche

avalanche_eswitch-objs := drv/eswitch.o drv/eswitchHalLx.o drv/eswitchConfig.o\
                        hal/cpswhaleswitch.o hal/cpswhaleswitchcppi.o\
                        hal/cpswhaleswitchparams.o hal/cpswhaleswitchpdsp1.o\
                        hal/cpswhaleswitchpdsp2.o hal/cpswhalutlmiimdio.o\
                        hal/cpswhalutlparams.o hal/cpswhalutlsupport.o\
                        hal/cpswhalutlunreset.o

include $(TOPDIR)/Rules.make

avalanche_eswitch.o:      $(avalanche_eswitch-objs)
	$(LD) -r -o $@ $(avalanche_eswitch-objs)

clean:
	rm -f core *.o *.a *.s
