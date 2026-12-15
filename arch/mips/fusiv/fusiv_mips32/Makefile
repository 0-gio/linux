#
# Makefile for MIPS32 core based Fusiv processor setup routines
#
obj-y  += prom.o setup.o int-handler.o platform.o plat_time.o ikan_clk.o fusiv_mtd.o 
obj-y  += avm_hw_config.o
ifndef CONFIG_FUSIV_VX185
     obj-y	+= irq.o
     obj-y	+= ikan_gpio.o
	 obj-y	+= ikan_bus.o 
else
     obj-y  += vx185_irq.o
     obj-y	+= ikan_gpio_vx185.o
endif
