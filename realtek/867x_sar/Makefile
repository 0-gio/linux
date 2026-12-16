obj-y += ra8670.o ra8670app.o ra_debug.o
#obj-y += dummy_adsl71.o
obj-$(CONFIG_ATM_BONDING)		+= ATMBonding.o
obj-$(CONFIG_DEV_xDSL)			+= xdsl_api.o
obj-$(CONFIG_REMOTE_ADSL_PHY)		+= xdsl_event.o

all: check_obj first_rule

check_obj:
	file $(obj-y) | grep Intel | awk -F: '{print $$1};' | xargs rm -f --

EXTRA_CFLAGS += -Wall -ggdb -Werror

#include $(TOPDIR)/Rules.make
