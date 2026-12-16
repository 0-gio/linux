#
# Makefile for the enet_ingress test driver
#

NAME = bcm_enet_ingress

ifneq (,$(filter $(BRCM_CHIP),6858 6856 6855 6888 68880 6837 68375))
obj-$(CONFIG_BCM_ENET) = $(NAME).o
endif

ccflags-y += -DTEST_INGRESS

ENET_DIR = $(BRCMDRIVERS_DIR)/opensource/net/enet/bcm9$(BRCM_CHIP)

$(NAME)-objs += enet_ingress.o
enet_objs = port.o port_types.o mux_index.o port_group.o
enet_objs-$(CONFIG_BLOG) += enet_blog.o

ccflags-y += -I$(ENET_DIR) -I$(BRCMDRIVERS_DIR)/opensource/phy
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/net/enet/shared

ifneq ($(strip $(CONFIG_BCM_RDPA)),)
ccflags-y += $(INC_RDP_FLAGS)
ccflags-y += -DRUNNER
enet_objs-$(CONFIG_BCM_ENET_EGRESS_TC) += runner_egress_tc.o
enet_objs += runner.o runner_standalone.o
endif

RDP_RING = 1
enet_objs += rdp_ring.o

ccflags-y += -DENET_INT_COALESCING_ENABLE -DENET_INTERRUPT_COALESCING_TIMEOUT_US=500 -DENET_INTERRUPT_COALESCING_MAX_PKT_CNT=32 

ifneq ($(strip $(CONFIG_BCM_GPON)),)
enet_objs += gpon.o
ccflags-y += -DENET_GPON
endif
ifneq ($(CONFIG_BCM_EPON_STACK),)
enet_objs += epon.o
ccflags-y += -DENET_EPON
endif

-include $(TOPDIR)/Rules.make

ccflags-y += -Werror -Wall


enet_objs += $(enet_objs-y)
$(NAME)-objs += $(enet_objs)

SHARED_TARGETS = $(addprefix $(src)/,$(enet_objs:.o=.c))
$(SHARED_TARGETS):
	ln -sf $(patsubst %.o, %.c,$(ENET_DIR)/$(notdir $@)) $(patsubst %.o, %.c,$@)

clean:
	rm -f core *.o *.a *.s *.ko .*.cmd .*.o.d Module.symvers modules.builtin modules.order *.mod.c
	rm -rf .tmp_versions
	find -type l -delete

.PHONY: clean 

