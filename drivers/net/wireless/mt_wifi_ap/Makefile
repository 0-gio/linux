EXTRA_CFLAGS = -Idrivers/net/wireless/mt_wifi/include \
		-Idrivers/net/wireless/mt_wifi/ate/include


DRV_NAME = mt_wifi
MT_WIFI_DIR = ../mt_wifi

########################################################
# Common files
########################################################

########################################################
# Rate adaptation related files
########################################################


########################################################
# ASIC related files
########################################################

#ifeq ($(CONFIG_MT_MAC),y)
#    EXTRA_CFLAGS += -DMT_MAC
#
#    asic_objs += $(MT_WIFI_DIR)/mac/ral_nmac.o
#endif

#ifeq ($(CONFIG_RTMP_MAC),y)
#    EXTRA_CFLAGS += -DRTMP_MAC
#
#    asic_objs += $(MT_WIFI_DIR)/mac/ral_omac.o\
#		$(MT_WIFI_DIR)/chips/rtxx_dft.o
#endif


########################################################
# Spec feature related files
########################################################

#ifeq ($(CONFIG_MT_MAC),y)
#	spec_objs += $(MT_WIFI_DIR)/common/ral_ps.o
#endif

#ifeq ($(CONFIG_RTMP_MAC),y)
#	spec_objs += $(MT_WIFI_DIR)/common/ral_ps.o
#endif


# WSC
# FT
#ifeq ($(CONFIG_RT2860V2_80211R_FT),y)
#dot11_ft_objs += $(MT_WIFI_DIR)/common/ft.o\
#                    $(MT_WIFI_DIR)/common/ft_tlv.o\
#                    $(MT_WIFI_DIR)/common/ft_ioctl.o\
#                    $(MT_WIFI_DIR)/common/ft_rc.o\
#                    $(MT_WIFI_DIR)/ap/ap_ftkd.o
#endif

# RR
#ifeq ($(CONFIG_RT2860V2_80211K_RR),y)
#dot11k_rr_objs += $(MT_WIFI_DIR)/common/rrm_tlv.o\
#                    $(MT_WIFI_DIR)/common/rrm_sanity.o\
#                    $(MT_WIFI_DIR)/common/rrm.o
#endif

#HOTSPOT

#
# Common Feature related files
#
func_objs :=



########################################################
# AP feature related files
########################################################

#ifeq ($(CONFIG_RT2860V2_AP_MESH),y)
#EXTRA_CFLAGS += -DMESH_SUPPORT -DINTEL_CMPC
#mesh_objs += $(MT_WIFI_DIR)/common/mesh_bmpkt.o\
#                    $(MT_WIFI_DIR)/common/mesh_ctrl.o\
#                    $(MT_WIFI_DIR)/common/mesh_link_mng.o\
#                    $(MT_WIFI_DIR)/common/mesh_sanity.o\
#                    $(MT_WIFI_DIR)/common/mesh_tlv.o\
#                    $(MT_WIFI_DIR)/common/mesh.o\
#                    $(MT_WIFI_DIR)/common/mesh_inf.o\
#                    $(MT_WIFI_DIR)/common/mesh_forwarding.o\
#                    $(MT_WIFI_DIR)/common/mesh_path_mng.o 
#endif


########################################################
# Linux system related files
########################################################
########################################################
# chip related files
########################################################
#ifeq ($(CONFIG_RALINK_RT2880),y)
#EXTRA_CFLAGS += -DRT2880

#chip_objs += $(MT_WIFI_DIR)/chips/rt2880.o
#endif

#ifeq ($(CONFIG_RT2860V2_AP_TXBF),y)
#EXTRA_CFLAGS += -DTXBF_SUPPORT
#endif

#ifeq ($(CONFIG_RALINK_RT2883),y)
#EXTRA_CFLAGS += -DRT2883 -DDOT11N_SS3_SUPPORT -DA_BAND_SUPPORT -DRTMP_RF_RW_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#            $(MT_WIFI_DIR)/chips/rt2883.o
#endif

#ifeq ($(CONFIG_RALINK_RT3883),y)
#EXTRA_CFLAGS += -DRT3883 -DDOT11N_SS3_SUPPORT -DA_BAND_SUPPORT -DRTMP_RF_RW_SUPPORT
#EXTRA_CFLAGS += -DRTMP_FLASH_SUPPORT -DCONFIG_SWMCU_SUPPORT
#EXTRA_CFLAGS += -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT
#EXTRA_CFLAGS += -DRANGE_EXT_SUPPORT
#EXTRA_CFLAGS += -DSTREAM_MODE_SUPPORT -DFIFO_EXT_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#                    $(MT_WIFI_DIR)/chips/rt3883.o
#                    #$(MT_WIFI_DIR)/ate/chips/rt3883_ate.o

#ifeq ($(CONFIG_TXBF_SUPPORT),y)
#chip_objs += $(MT_WIFI_DIR)/common/cmm_txbf.o\
#                    $(MT_WIFI_DIR)/common/cmm_txbf_cal.o
#endif
#endif

#ifeq ($(CONFIG_RALINK_RT3052),y)
#EXTRA_CFLAGS += -DSPECIFIC_VCORECAL_SUPPORT
#ifeq ($(CONFIG_RALINK_RT3350),y)
#EXTRA_CFLAGS += -DRT3350 -DRT305x -DRTMP_RF_RW_SUPPORT
#else
#EXTRA_CFLAGS += -DRT3052 -DRT305x -DRTMP_RF_RW_SUPPORT
#endif

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#                    $(MT_WIFI_DIR)/chips/rt305x.o
#endif

#ifeq ($(CONFIG_RALINK_RT3352),y)
#EXTRA_CFLAGS += -DRT3352 -DRT305x -DRTMP_RF_RW_SUPPORT
#EXTRA_CFLAGS += -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#                    $(MT_WIFI_DIR)/chips/rt305x.o\
#                    $(MT_WIFI_DIR)/chips/rt3352.o
#endif

#ifeq ($(CONFIG_RT3x52),y)
#EXTRA_CFLAGS += -DRT3052 -DRT3352 -DRT305x -DRTMP_RF_RW_SUPPORT -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#                    $(MT_WIFI_DIR)/chips/rt305x.o\
#                    $(MT_WIFI_DIR)/chips/rt3352.o
#endif

#ifeq ($(CONFIG_RALINK_RT5350),y)
#EXTRA_CFLAGS += -DRT5350 -DRT305x -DRTMP_RF_RW_SUPPORT
#EXTRA_CFLAGS += -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#                    $(MT_WIFI_DIR)/chips/rt305x.o\
#                    $(MT_WIFI_DIR)/chips/rt5350.o
#endif

#ifeq ($(CONFIG_RALINK_RT6352),y)
#EXTRA_CFLAGS += -DRT6352 -DRTMP_RF_RW_SUPPORT -DRTMP_FLASH_SUPPORT -DCONFIG_SWMCU_SUPPORT
#EXTRA_CFLAGS += -DRTMP_RBUS_SUPPORT -DRTMP_MAC_PCI
#EXTRA_CFLAGS += -DRTMP_MAC -DRTMP_BBP -DMT_RF
#EXTRA_CFLAGS += -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT
#EXTRA_CFLAGS += -DRESOURCE_PRE_ALLOC
#EXTRA_CFLAGS += -DENHANCED_STAT_DISPLAY
#EXTRA_CFLAGS += -DLOFT_IQ_CAL_SUPPORT
#EXTRA_CFLAGS += -DRTMP_TEMPERATURE_CALIBRATION
#EXTRA_CFLAGS += -DRELEASE_EXCLUDE
#EXTRA_CFLAGS += -DENHANCE_NEW_MBSSID_MODE
#EXTRA_CFLAGS += -DSPECIFIC_TX_POWER_SUPPORT
#EXTRA_CFLAGS += -DFIFO_EXT_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#		$(MT_WIFI_DIR)/phy/rlt_rf.o\
#            $(MT_WIFI_DIR)/phy/rtmp_phy.o\
#            $(MT_WIFI_DIR)/chips/rt6352.o\
#            $(MT_WIFI_DIR)/common/cmm_rf_cal.o\
#            $(MT_WIFI_DIR)/common/cmm_loft_cal.o
#            #$(MT_WIFI_DIR)/ate/chips/rt6352_ate.o
#endif

#ifeq ($(CONFIG_RALINK_MT7610E),y)
#EXTRA_CFLAGS += -DRT65xx -DMT76x0 -DMT7610 
#EXTRA_CFLAGS += -DMT_MAC -DMT_BBP -DMT_RF -DRTMP_RF_RW_SUPPORT
#EXTRA_CFLAGS += -DRTMP_MAC_PCI -DRTMP_PCI_SUPPORT -DRX_DMA_SCATTER -DCONFIG_ANDES_SUPPORT -DRTMP_EFUSE_SUPPORT
#EXTRA_CFLAGS += -DA_BAND_SUPPORT -DSPECIFIC_BCN_BUF_SUPPORT -DNEW_MBSSID_MODE -DENHANCE_NEW_MBSSID_MODE
#EXTRA_CFLAGS += -DVCORECAL_SUPPORT -DMT76x0_TSSI_CAL_COMPENSATION
#EXTRA_CFLAGS += -DRESOURCE_PRE_ALLOC
#EXTRA_CFLAGS += -DENHANCED_STAT_DISPLAY
#EXTRA_CFLAGS += -DRELEASE_EXCLUDE

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#            $(MT_WIFI_DIR)/phy/rlt_rf.o\
#            $(MT_WIFI_DIR)/phy/rlt_phy.o\
#            $(MT_WIFI_DIR)/phy/rtmp_phy.o\
#            $(MT_WIFI_DIR)/chips/mt76x0.o\
#            $(MT_WIFI_DIR)/chips/rt65xx.o\
#            $(MT_WIFI_DIR)/common/ee_efuse.o\
#            $(MT_WIFI_DIR)/common/ee_prom.o\
#            $(MT_WIFI_DIR)/mcu/mcu_and.o\
#            $(MT_WIFI_DIR)/common/cmm_mac_pci.o\
#            $(MT_WIFI_DIR)/common/cmm_data_pci.o\
#            $(MT_WIFI_DIR)/os/linux/pci_main_dev.o\
#            $(MT_WIFI_DIR)/os/linux/rt_rbus_pci_drv.o
#            #$(MT_WIFI_DIR)/ate/chips/rt6590_ate.o
#endif

#ifeq ($(CONFIG_RALINK_MT7612E),y)
#EXTRA_CFLAGS += -DRT65xx -DMT76x2 -DMT7612
#EXTRA_CFLAGS += -DMT_MAC -DMT_BBP -DMT_RF -DRTMP_RF_RW_SUPPORT
#EXTRA_CFLAGS += -DRTMP_MAC_PCI -DRTMP_PCI_SUPPORT -DRX_DMA_SCATTER -DCONFIG_ANDES_SUPPORT -DRTMP_EFUSE_SUPPORT
#EXTRA_CFLAGS += -DA_BAND_SUPPORT -DSPECIFIC_BCN_BUF_SUPPORT -DNEW_MBSSID_MODE -DENHANCE_NEW_MBSSID_MODE
#EXTRA_CFLAGS += -DRESOURCE_PRE_ALLOC -DRTMP_EFUSE_SUPPORT -DCONFIG_FPGA_MODE
#EXTRA_CFLAGS += -DENHANCED_STAT_DISPLAY -DNEW_RATE_ADAPT_SUPPORT -DDYNAMIC_VGA_SUPPORT
#EXTRA_CFLAGS += -DRELEASE_EXCLUDE -DFIFO_EXT_SUPPORT
#EXTRA_CFLAGS += -DMCS_LUT_SUPPORT -DPEER_DELBA_TX_ADAPT 
#EXTRA_CFLAGS += -DSPECIFIC_TX_POWER_SUPPORT

#chip_objs += $(MT_WIFI_DIR)/phy/rt_rf.o\
#            $(MT_WIFI_DIR)/phy/mt_rf.o\
#            $(MT_WIFI_DIR)/phy/rlt_phy.o\
#            $(MT_WIFI_DIR)/phy/rtmp_phy.o\
#            $(MT_WIFI_DIR)/chips/mt76x2.o\
#            $(MT_WIFI_DIR)/chips/rt65xx.o\
#            $(MT_WIFI_DIR)/common/ee_efuse.o\
#            $(MT_WIFI_DIR)/common/ee_prom.o\
#            $(MT_WIFI_DIR)/mcu/mcu_and.o\
#            $(MT_WIFI_DIR)/common/cmm_mac_pci.o\
#            $(MT_WIFI_DIR)/common/cmm_data_pci.o\
#            $(MT_WIFI_DIR)/os/linux/pci_main_dev.o\
#            $(MT_WIFI_DIR)/os/linux/rt_rbus_pci_drv.o
#endif

ifeq ($(CONFIG_RALINK_MT7603E),y)
EXTRA_CFLAGS += -DMT7603 -DMT_BBP -DMT_RF -DRTMP_RF_RW_SUPPORT -DMT_MAC -DRTMP_MAC_PCI -DRTMP_PCI_SUPPORT -DMCS_LUT_SUPPORT
EXTRA_CFLAGS += -DRTMP_EFUSE_SUPPORT 
EXTRA_CFLAGS += -DRELEASE_EXCLUDE
EXTRA_CFLAGS += -DMT_RF -DRTMP_RF_RW_SUPPORT
EXTRA_CFLAGS += -DRTMP_PCI_SUPPORT -DRX_DMA_SCATTER -DCONFIG_ANDES_SUPPORT -DRTMP_EFUSE_SUPPORT
EXTRA_CFLAGS += -DA_BAND_SUPPORT -DNEW_MBSSID_MODE -DENHANCE_NEW_MBSSID_MODE
EXTRA_CFLAGS += -DRESOURCE_PRE_ALLOC -DRTMP_EFUSE_SUPPORT -DCONFIG_FPGA_MODE
EXTRA_CFLAGS += -DENHANCED_STAT_DISPLAY -DNEW_RATE_ADAPT_SUPPORT
EXTRA_CFLAGS += -DRELEASE_EXCLUDE -DFIFO_EXT_SUPPORT
EXTRA_CFLAGS += -DMCS_LUT_SUPPORT
EXTRA_CFLAGS += -DRTMP_WLAN_HOOK_SUPPORT -DUSE_BMC
EXTRA_CFLAGS +=  -DMT7603_E1 -DMT7603_E2
#Force Load F/W one time
EXTRA_CFLAGS +=  -DLOAD_FW_ONE_TIME
EXTRA_CFLAGS +=  -DCAL_FREE_IC_SUPPORT

endif

#ifeq ($(CONFIG_RALINK_MT7620),y)
#EXTRA_CFLAGS += -DRT6352 \
#				-DRTMP_RF_RW_SUPPORT \
#				-DRF_BANK -DRTMP_FLASH_SUPPORT \
#				-DCONFIG_SWMCU_SUPPORT \
#				-DRTMP_MAC_PCI \
#				-DRTMP_BBP \
#				-DRTMP_RBUS_SUPPORT
#EXTRA_CFLAGS += -DSPECIFIC_BCN_BUF_SUPPORT -DVCORECAL_SUPPORT
#EXTRA_CFLAGS += -DRESOURCE_PRE_ALLOC
#EXTRA_CFLAGS += -DENHANCED_STAT_DISPLAY
#EXTRA_CFLAGS += -DLOFT_IQ_CAL_SUPPORT
#EXTRA_CFLAGS += -DRTMP_TEMPERATURE_CALIBRATION
#EXTRA_CFLAGS += -DDYNAMIC_VGA_SUPPORT
#EXTRA_CFLAGS += -DMCS_LUT_SUPPORT -DPEER_DELBA_TX_ADAPT
#chip_objs += $(MT_WIFI_DIR)/os/linux/rbus_main_dev.o\
#			$(MT_WIFI_DIR)/phy/rf.o\
#			$(MT_WIFI_DIR)/phy/rt_rf.o\
#	        $(MT_WIFI_DIR)/common/cmm_rf_cal.o\
#			$(MT_WIFI_DIR)/phy/rtmp_phy.o\
#	        $(MT_WIFI_DIR)/hw_ctrl/cmm_asic.o\
#	        $(MT_WIFI_DIR)/hif/hif_pci.o\
#	        $(MT_WIFI_DIR)/mcu/mcu.o\
#	        $(MT_WIFI_DIR)/mac/rtmp_mac.o\
#	        $(MT_WIFI_DIR)/common/ee_prom.o\
#	        $(MT_WIFI_DIR)/common/ral_ps.o\
#	        $(MT_WIFI_DIR)/common/rtmp_swmcu.o\
#	        $(MT_WIFI_DIR)/common/cmm_loft_cal.o\
#			$(MT_WIFI_DIR)/chips/rt6352.o
## to check ##
#EXTRA_CFLAGS += -DMT_RF
#chip_objs += $(MT_WIFI_DIR)/phy/rlt_rf.o
#endif

#
# Root 
#

###################
#  CFLAGS
##################
EXTRA_CFLAGS += -DAGGREGATION_SUPPORT -DPIGGYBACK_SUPPORT -DWMM_SUPPORT  -DLINUX \
               -Wall -Wstrict-prototypes -Wno-trigraphs
#-DDBG_DIAGNOSE -DDBG_RX_MCS -DDBG_TX_MCS

EXTRA_CFLAGS += -DCONFIG_AP_SUPPORT -DSCAN_SUPPORT -DAP_SCAN_SUPPORT
EXTRA_CFLAGS += -DDOT11_N_SUPPORT -DSTATS_COUNT_SUPPORT -DIAPP_SUPPORT -DDOT1X_SUPPORT
#EXTRA_CFLAGS += -DRALINK_ATE -DRALINK_QA -DCONFIG_RT2880_ATE_CMD_NEW
EXTRA_CFLAGS += -DCONFIG_RA_NAT_NONE

#provide busy time statistics for every TBTT */
#EXTRA_CFLAGS += -DQLOAD_FUNC_BUSY_TIME_STATS 

# provide busy time alarm mechanism 
# use the function to avoid to locate in some noise environments 
#EXTRA_CFLAGS += -DQLOAD_FUNC_BUSY_TIME_ALARM

ifeq ($(CONFIG_RT2860V2_AUTO_CH_SELECT_ENCANCE),y)
EXTRA_CFLAGS += -DAUTO_CH_SELECT_ENHANCE
endif

ifeq ($(CONFIG_RT2860V2_SNMP),y)
EXTRA_CFLAGS += -DSNMP_SUPPORT
endif

ifeq ($(CONFIG_RT2860V2_AP_32B_DESC),y)
EXTRA_CFLAGS += -DDESC_32B_SUPPORT
endif

ifeq ($(CONFIG_RT2860V2_HW_ANTENNA_DIVERSITY),y)
EXTRA_CFLAGS += -DHW_ANTENNA_DIVERSITY_SUPPORT
endif

ifeq ($(CONFIG_RT2860V2_EXT_CHANNEL_LIST),y)
EXTRA_CFLAGS += -DEXT_BUILD_CHANNEL_LIST
endif

ifeq ($(CONFIG_MT_MEMORY_OPTIMIZATION),y)
EXTRA_CFLAGS += -DMEMORY_OPTIMIZATION
else
EXTRA_CFLAGS += -DDBG
endif

ifeq ($(CONFIG_MT_RTMP_INTERNAL_TX_ALC),y)
EXTRA_CFLAGS += -DRTMP_INTERNAL_TX_ALC
endif

EXTRA_CFLAGS += -DIP_ASSEMBLY
#ifeq ($(CONFIG_RT2860V2_AP_RTMP_TEMPERATURE_CALIBRATION),y)
#ifeq ($(CONFIG_RALINK_MT7620),y)
#EXTRA_CFLAGS   += -DRTMP_TEMPERATURE_CALIBRATION
#endif
#endif

MODULE_FLAGS=$(EXTRA_CFLAGS)
export MODULE_FLAGS
obj-m+=$(MT_WIFI_DIR)/tools/plug_in/
