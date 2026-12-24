xdsl_ctrl := xdslctrl
$(xdslctrl)-objs := xdsl_ctrl.o xdsl_ctrl_tx.o xdsl_ctrl_rx.o xdsl_ctrl_api.o crc32.o xdsl_timer.o xdsl_ctrl_erb.o

#obj-m := $(xdsl_phy).o
obj-y := $(xdslctrl).o
obj-$(CONFIG_XDSL_CTRL_BY_PHY)		+= phy/xdsl_ctrl_phy.o phy/pktGen.o
obj-$(CONFIG_XDSL_CTRL_BY_NFBI)		+= nfbi/xdsl_ctrl_nfbi.o

KERNELDIR := /lib/modules/`uname -r`/build

all:
		$(MAKE) -C $(KERNELDIR) M=`pwd` modules

clean:
		$(MAKE) -C $(KERNELDIR) M=`pwd` clean
