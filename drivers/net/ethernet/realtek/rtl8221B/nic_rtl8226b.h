/*
 * Copyright (C) 2019 Realtek Semiconductor Corp.
 * All Rights Reserved.
 *
 * This program is the proprietary software of Realtek Semiconductor
 * Corporation and/or its licensors, and only be used, duplicated,
 * modified or distributed under the authorized license from Realtek.
 *
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER
 * THIS LICENSE OR COPYRIGHT LAW IS PROHIBITED.
 *
 * Purpose : PHY 8226 Driver
 *
 * Feature : PHY 8226 Driver
 *
 */
#ifndef __NIC_RTL8226B_H__
#define __NIC_RTL8226B_H__

#include "rtl8226_typedef.h"


#define NO_LINK 0
#define LINK_SPEED_10M 10
#define LINK_SPEED_100M 100
#define LINK_SPEED_500M 500
#define LINK_SPEED_1G 1000
#define LINK_SPEED_2P5G 2500

typedef enum
{
    PHY_CROSSPVER_MODE_AUTO = 0,
    PHY_CROSSPVER_MODE_MDI,
    PHY_CROSSPVER_MODE_MDIX,
    PHY_CROSSPVER_MODE_END
} PHY_CROSSPVER_MODE;

typedef enum
{
    PHY_CROSSPVER_STATUS_MDI = 0,
    PHY_CROSSPVER_STATUS_MDIX,
    PHY_CROSSPVER_STATUS_END
} PHY_CROSSPVER_STATUS;

typedef enum
{
    PHY_AUTO_MODE = 0,
    PHY_SLAVE_MODE,
    PHY_MASTER_MODE,
    PHY_MASTER_SLAVE_END
} PHY_MASTERSLAVE_MODE;

typedef struct
{
    UINT32 Half_10:1;
    UINT32 Full_10:1;

    UINT32 Half_100:1;
    UINT32 Full_100:1;

    UINT32 Full_1000:1;

    UINT32 adv_2_5G:1;

    UINT32 FC:1;
    UINT32 AsyFC:1;
} PHY_LINK_ABILITY;

typedef struct
{
    UINT8 EEE_100:1;
    UINT8 EEE_1000:1;
    UINT8 EEE_2_5G:1;
} PHY_EEE_ENABLE;

typedef struct
{
    UINT8 TX_SWAP:1;
    UINT8 RX_SWAP:1;
} PHY_SERDES_POLARITY_SWAP;

typedef enum
{
    TESTMODE_CHANNEL_NONE = 0,
    TESTMODE_CHANNEL_A,
    TESTMODE_CHANNEL_B,
    TESTMODE_CHANNEL_C,
    TESTMODE_CHANNEL_D,
    TESTMODE_CHANNEL_END
} PHY_TESTMODE_CHANNEL;

typedef struct
{
    UINT32 TM1:1;
    UINT32 TM2:1;
    UINT32 TM3:1;
    UINT32 TM4:1;
    UINT32 TM5:1;
    UINT32 TM6:1;

    UINT32 TONE1:1;
    UINT32 TONE2:1;
    UINT32 TONE3:1;
    UINT32 TONE4:1;
    UINT32 TONE5:1;

    UINT32 TMFINISH:1;

    UINT32 NORMAL:1;
    UINT32 HARMONIC:1;
    UINT32 LINKPLUSE:1;

    PHY_TESTMODE_CHANNEL channel:3;
} PHY_IEEE_TEST_MODE;

typedef enum
{
    MIS_MATCH_OPEN = 1, // Mis-Match_Open, larger_than_130ohm
    MIS_MATCH_SHORT = 2, // Mis-Match_short, less_than_77ohm
} PHY_RTCT_STATUS_MISMATCH;

typedef struct
{
    BOOL Open;
    BOOL Short;
    PHY_RTCT_STATUS_MISMATCH Mismatch;
} PHY_RTCT_STATUS;

typedef struct
{

    UINT16 linkType;

    UINT32 rxLen;
    UINT32 txLen;

    UINT32 channelALen;
    UINT32 channelBLen;
    UINT32 channelCLen;
    UINT32 channelDLen;

    PHY_RTCT_STATUS channelAStatus;
    PHY_RTCT_STATUS channelBStatus;
    PHY_RTCT_STATUS channelCStatus;
    PHY_RTCT_STATUS channelDStatus;
} PHY_RTCT_RESULT;

typedef enum
{
    PHY_SERDES_MODE_OTHER = 0,
    PHY_SERDES_MODE_SGMII,
    PHY_SERDES_MODE_HiSGMII,
    PHY_SERDES_MODE_2500BASEX,
    PHY_SERDES_MODE_USXGMII,
    PHY_SERDES_MODE_NO_SDS,
    PHY_SERDES_MODE_END
} PHY_SERDES_MODE;

typedef enum
{
    PHY_SERDES_OPTION_2500BASEX_SGMII = 0,
    PHY_SERDES_OPTION_HiSGMII_SGMII,
    PHY_SERDES_OPTION_2500BASEX,
    PHY_SERDES_OPTION_HiSGMII,
    PHY_SERDES_OPTION_OTHER,
} PHY_SERDES_OPTION;

typedef struct
{
    UINT16 MASK15_0;
    UINT16 MASK31_16;
    UINT16 MASK47_32;
    UINT16 MASK63_48;
    UINT16 MASK79_64;
    UINT16 MASK95_80;
    UINT16 MASK111_96;
    UINT16 MASK127_112;
    UINT16 CRC;
} PHY_WAKEUP_FRAME;

typedef struct
{
    UINT16 REG15_0;
    UINT16 REG31_16;
    UINT16 REG47_32;
    UINT16 REG63_48;
} PHY_MULTICAST_REG;

typedef struct
{
    UINT16 ADDR15_0;
    UINT16 ADDR31_16;
    UINT16 ADDR47_32;
} PHY_MAC_ADDRESS;

typedef struct
{
    UINT32 LINKCHG:1;
    UINT32 MAGIC:1;
    UINT32 ARBITRARY:1;
    UINT32 UNICAST:1;
    UINT32 MULTICAST:1;
    UINT32 BROADCAST:1;

    UINT32 FRAME0:1;
    UINT32 FRAME1:1;
    UINT32 FRAME2:1;
    UINT32 FRAME3:1;
    UINT32 FRAME4:1;
    UINT32 FRAME5:1;
    UINT32 FRAME6:1;
    UINT32 FRAME7:1;

    UINT32 MAXPKTLENGTH;
    PHY_MAC_ADDRESS macaddress;
    PHY_MULTICAST_REG multicast;

    PHY_WAKEUP_FRAME wakeframe0;

} PHY_WOL_EVENT;

typedef struct
{
    bool	Enable;
    UINT16	Temperature;
    UINT16	Temperature_threshold;
} PHY_THERMAL_RESULT;

BOOLEAN
Rtl8226b_ThermalSensor_get(
    IN HANDLE hDevice,
    OUT PHY_THERMAL_RESULT *pTsResult
);

BOOLEAN
Rtl8226b_ThermalSensor_resume_2P5G(
    IN HANDLE hDevice
);

BOOLEAN
Rtl8226b_wol_set(
    IN HANDLE hDevice,
    IN PHY_WOL_EVENT *pwolevent
);

BOOLEAN
Rtl8226b_wol_exit(
    IN HANDLE hDevice
);

BOOLEAN
Rtl8226b_phy_reset(
    IN HANDLE hDevice
);

BOOLEAN
Rtl8226b_autoNegoEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_autoNegoEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_autoNegoAbility_get(
    IN  HANDLE hDevice,
    OUT PHY_LINK_ABILITY *pPhyAbility
);

BOOLEAN
Rtl8226b_autoNegoAbility_set(
    IN HANDLE hDevice,
    IN PHY_LINK_ABILITY *pPhyAbility
);

BOOLEAN
Rtl8226b_duplex_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_duplex_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_is_link(
    IN  HANDLE hDevice,
    OUT BOOL *plinkok
);

BOOLEAN
Rtl8226b_speed_get(
    IN  HANDLE hDevice,
    OUT UINT16 *pSpeed
);

BOOLEAN
Rtl8226b_force_speed_set(
    IN HANDLE hDevice,
    IN UINT16 Speed
);

BOOLEAN
Rtl8226b_enable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_greenEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_greenEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_eeeEnable_get(
    IN  HANDLE hDevice,
    OUT PHY_EEE_ENABLE *pEeeEnable
);

BOOLEAN
Rtl8226b_eeeEnable_set(
    IN HANDLE hDevice,
    IN PHY_EEE_ENABLE *pEeeEnable
);

BOOLEAN
Rtl8226b_crossOverMode_get(
    IN  HANDLE hDevice,
    OUT PHY_CROSSPVER_MODE *CrossOverMode
);

BOOLEAN
Rtl8226b_crossOverMode_set(
    IN HANDLE hDevice,
    IN PHY_CROSSPVER_MODE CrossOverMode
);

BOOLEAN
Rtl8226b_crossOverStatus_get(
    IN  HANDLE hDevice,
    OUT PHY_CROSSPVER_STATUS *pCrossOverStatus
);

BOOLEAN
Rtl8226b_masterSlave_get(
    IN  HANDLE hDevice,
    OUT PHY_MASTERSLAVE_MODE *MasterSlaveMode
);

BOOLEAN
Rtl8226b_masterSlave_set(
    IN HANDLE hDevice,
    IN PHY_MASTERSLAVE_MODE MasterSlaveMode
);

BOOLEAN
Rtl8226b_loopback_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_loopback_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_downSpeedEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_downSpeedEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_gigaLiteEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_gigaLiteEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_mdiSwapEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_mdiSwapEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_rtct_start(
    IN HANDLE hDevice
);

BOOLEAN
Rtl8226b_rtctResult_get(
    IN HANDLE hDevice,
    OUT PHY_RTCT_RESULT *pRtctResult
);

BOOLEAN
Rtl8226b_linkDownPowerSavingEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_linkDownPowerSavingEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_2p5gLiteEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_2p5gLiteEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

BOOLEAN
Rtl8226b_ThermalSensorEnable_get(
    IN  HANDLE hDevice,
    OUT BOOL *pEnable
);

BOOLEAN
Rtl8226b_ThermalSensorEnable_set(
    IN HANDLE hDevice,
    IN BOOL Enable,
    IN UINT16 threshold
);

BOOLEAN
Rtl8226b_ieeeTestMode_set(
    IN HANDLE hDevice,
    IN UINT16 Speed,
    IN PHY_IEEE_TEST_MODE *pIEEEtestmode
);

BOOLEAN
Rtl8226b_serdes_rst(
    IN HANDLE hDevice
);

BOOLEAN
Rtl8226b_serdes_link_get(
    IN  HANDLE hDevice,
    OUT BOOL *perdesLink,
    OUT PHY_SERDES_MODE *SerdesMode
);

BOOLEAN
Rtl8226b_serdes_option_set(
    IN HANDLE hDevice,
    IN UINT8 functioninput
);

BOOLEAN
Rtl8226b_serdes_option_get(
    IN HANDLE hDevice,
    OUT PHY_SERDES_OPTION *SerdesOption
);

BOOLEAN
Rtl8226b_serdes_polarity_swap(
    IN HANDLE hDevice,
    IN PHY_SERDES_POLARITY_SWAP *ppolarityswap
);

BOOLEAN
Rtl8226b_serdes_autoNego_set(
    IN HANDLE hDevice,
    IN BOOL Enable
);

#endif /* __NIC_RTL8226_H__ */

