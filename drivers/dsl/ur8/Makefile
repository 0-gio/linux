# Makefile for the TI Linux DSL	device driver.

TI_DSL_DRV_DIR = $(TOPDIR)/drivers/dsl/ur8

EXTRA_CFLAGS +=	-DPOST_SILICON -DCOMMON_NSP 
EXTRA_CFLAGS +=	-DUR8_SAR -g -O2 -DTI_DSL_TASKLET_MODE
#EXTRA_CFLAGS +=	-DNO_ACT -DYAMUNA -DCONFIG_LED_MODULE -DDEREGISTER_LED -DBASE_PSP_8X
EXTRA_CFLAGS +=	-DNO_ACT -DYAMUNA -DCONFIG_TI_DSL

ifeq ($(ANNEX),B)
EXTRA_CFLAGS +=	-DANNEX_B -DB
else
EXTRA_CFLAGS +=	-DANNEX_A -DP
endif

#EXTRA_CFLAGS	    += -I$(TOPDIR)/include/asm/mach-avalanche/
#EXTRA_CFLAGS	    += -I$(TOPDIR)/include/asm/mach-avalanche/generic 
#EXTRA_CFLAGS	    += -I$(TOPDIR)/include/asm/mach-avalanche/yamuna 
EXTRA_CFLAGS	    += -I$(TI_DSL_DRV_DIR)/src/avalanche_headers
EXTRA_CFLAGS	    += -I$(TI_DSL_DRV_DIR)/src/avalanche_headers/generic
EXTRA_CFLAGS	    += -I$(TI_DSL_DRV_DIR)/src/avalanche_headers/yamuna
EXTRA_CFLAGS	    += -I$(TI_DSL_DRV_DIR)/src/ddc/ -I$(TI_DSL_DRV_DIR)/src/dda/linux/ -I$(TI_DSL_DRV_DIR)/src/tiToAvmHalWrapper/
EXTRA_CFLAGS	    +=	-Wno-implicit-function-declaration

EXTRA_CFLAGS	    += -v

#ti_dsl_mod_obj = avalanche_dsl
ti_dsl_mod_obj = dsl_ur8

#obj-m += src/tiToAvmHalWrapper/
obj-m += $(ti_dsl_mod_obj).o


#The order of the objects is important.	Please do not change.
$(ti_dsl_mod_obj)-objs	:= src/tiToAvmHalWrapper/avalanche_generic_setup.o src/tiToAvmHalWrapper/pal_sysResetCtrl.o src/tiToAvmHalWrapper/avalanche_misc.o src/tiToAvmHalWrapper/avalanche_intc.o src/tiToAvmHalWrapper/pal_cppi4.o src/tiToAvmHalWrapper/pal_cppi4TxRx.o src/ddc/ddc_sar_init.o src/ddc/ddc_sar_txrx.o src/ddc/ddc_txrx.o src/dda/linux/dda_txrx.o src/ddc/ddc_init_close.o  src/dda/linux/dda_init_close.o src/dda/linux/dda_input.o src/ddc/ddc_clear_eoc.o src/ddc/dsl_hal_api.o src/ddc/dsl_hal_csl.o src/ddc/dsl_hal_support.o src/ddc/ddc_common.o src/dda/linux/dda_common.o 

clean-files := src/ddc/ddc_sar_init.o src/ddc/ddc_sar_txrx.o src/ddc/ddc_txrx.o src/dda/linux/dda_txrx.o src/ddc/ddc_init_close.o  src/dda/linux/dda_init_close.o src/dda/linux/dda_input.o src/ddc/ddc_clear_eoc.o src/ddc/dsl_hal_api.o src/ddc/dsl_hal_csl.o src/ddc/dsl_hal_support.o src/ddc/ddc_common.o src/dda/linux/dda_common.o
