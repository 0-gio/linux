#
# Makefile for the switch api
#
EXTRA_CFLAGS := -I$(TOPDIR)/include/switch_api

ifeq ($(CONFIG_AR9),y)
EXTRA_CFLAGS += -DAR9
endif
ifeq ($(CONFIG_VR9),y)
EXTRA_CFLAGS += -DVR9
endif
ifeq ($(CONFIG_DANUBE),y)
EXTRA_CFLAGS += -DDANUBE
endif
ifeq ($(CONFIG_AMAZON_SE),y)
EXTRA_CFLAGS += -DAMAZON_SE
endif

ifneq ($(CONFIG_IFX_ETHSW_API_COC),)
IFX_ETHSW_PM_MODULE_SUPPORT=yes
#EXTRA_CFLAGS += -DIFX_ETHSW_PM_MODULE_SUPPORT
#EXTRA_CFLAGS += -DIFX_ETHSW_AR9_PLATFORM_SUPPORT
endif

  obj-$(CONFIG_IFX_ETHSW_API)	+= drv_switch_api.o
  obj-$(CONFIG_GPHY_DRIVER)     += GPHY/ 

  drv_switch_api-objs	:= ifx_ethsw_linux.o
  drv_switch_api-objs	+= ifx_ethsw_init.o
ifeq ($(CONFIG_AR9),y)
  drv_switch_api-objs   += ifx_ethsw_tantosG_api.o
  drv_switch_api-objs   += ifx_ethsw_PSB6970_ll_table.o
  drv_switch_api-objs   += ifx_ethsw_rml.o
  drv_switch_api-objs   += ifx_ethsw_ral.o
ifeq ($(IFX_ETHSW_PM_MODULE_SUPPORT),yes)
  drv_switch_api-objs	+= ifx_ethsw_pm.o
  drv_switch_api-objs	+= ifx_ethsw_pm_plat.o
endif
  drv_switch_api-objs   += AR9.o
  drv_switch_api-objs   += Tantos3G.o
endif
ifeq ($(CONFIG_DANUBE),y)
  drv_switch_api-objs   += ifx_ethsw_tantosG_api.o
  drv_switch_api-objs   += ifx_ethsw_PSB6970_ll_table.o
  drv_switch_api-objs   += ifx_ethsw_rml.o
  drv_switch_api-objs   += ifx_ethsw_ral_danube.o
ifeq ($(IFX_ETHSW_PM_MODULE_SUPPORT),yes)
  drv_switch_api-objs	+= ifx_ethsw_pm.o
  drv_switch_api-objs	+= ifx_ethsw_pm_plat.o
endif
  drv_switch_api-objs   += AR9.o
  drv_switch_api-objs   += Tantos3G.o
endif

ifeq ($(CONFIG_AMAZON_SE),y)
ifeq ($(CONFIG_AMAZON_SE_TANTOS0G_GPIO),y)
EXTRA_CFLAGS += -DAMAZON_SE_TANTOS0G_GPIO
endif
  drv_switch_api-objs   += ifx_ethsw_tantosG_api.o
  drv_switch_api-objs   += ifx_ethsw_PSB6970_ll_table.o
  drv_switch_api-objs   += ifx_ethsw_rml.o
  drv_switch_api-objs   += ifx_ethsw_ral_amazon_se.o
ifeq ($(IFX_ETHSW_PM_MODULE_SUPPORT),yes)
  drv_switch_api-objs	+= ifx_ethsw_pm.o
  drv_switch_api-objs	+= ifx_ethsw_pm_plat.o
endif
  drv_switch_api-objs   += AR9.o
  drv_switch_api-objs   += Tantos3G.o
endif

ifeq ($(CONFIG_VR9),y)
  drv_switch_api-objs   += ifx_ethsw_flow_api.o
  drv_switch_api-objs   += ifx_ethsw_flow_ll_table.o
  drv_switch_api-objs   += ifx_ethsw_pce.o
  drv_switch_api-objs   += ifx_ethsw_vr9_ral.o
  drv_switch_api-objs   += ifx_ethsw_vr9_reg_direct_access.o
endif


#  obj-m	+= drv_switch_api_test.o
#  drv_switch_api_test-objs	:= ifx_ethsw_test.o
