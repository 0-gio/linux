/*
 * int34d9-regulator.h - Puma7 SoC ROHM PMIC Driver
 *
 * Copyright (C) 2015 - 2016 Intel Corporation. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License version
 * 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * 
 */

#ifndef __LINUX_REGULATOR_INT34D9_H__
#define __LINUX_REGULATOR_INT34D9_H__

#include <linux/regulator/machine.h>
#include <linux/regulator/driver.h>
#include <linux/acpi.h>

enum PUMA7_ROHM_REGULATOR_SUPPLIES {
   PUMA7_ROHM_VPLT,  
   PUMA7_ROHM_VCC0,  
   PUMA7_ROHM_V3P3_EXT, 
   PUMA7_ROHM_VNN,    
   PUMA7_ROHM_V1P15,  
   PUMA7_ROHM_V1P05A, 
   PUMA7_ROHM_VDDQ,   
   PUMA7_ROHM_V1P8A,  
   PUMA7_ROHM,
   PUMA7_ROHM_SUPPLY_NUMBER
};

#define PUMA7_ROHM_PMIC_MODE_ACTIVE          0x1
#define PUMA7_ROHM_PMIC_MODE_BBU             0x2
#define PUMA7_ROHM_PMIC_MODE_FAST_STANDBY    0x4
#define PUMA7_ROHM_PMIC_MODE_DEEP_STANDBY    0x8

#define PUMA7_ROHM_LPM_CFG_ACTIVE          0x0
#define PUMA7_ROHM_LPM_CFG_BBU             0x19
#define PUMA7_ROHM_LPM_CFG_FAST_STANDBY    0x1F
#define PUMA7_ROHM_LPM_CFG_DEEP_STANDBY    0xFF

#define PUMA7_ROHM_PMIC_LPMCTRL_REG       0x54
#define PUMA7_ROHM_PMIC_IRQLVL1_REG       0x02
#define PUMA7_ROHM_PMIC_IRQLVL1_THRM      0x02
#define PUMA7_ROHM_PMIC_IRQLVL1_PWRSRC    0x01
#define PUMA7_ROHM_PMIC_THRMIRQ_REG       0x05
#define PUMA7_ROHM_PMIC_THRMIRQ_PMICHOT   0x01
#define PUMA7_ROHM_PMIC_PWRSRCIRQ_REG     0x03
#define PUMA7_ROHM_PMIC_THRMIRQ_DCINDET   0x02
#define PUMA7_ROHM_PMIC_MIRQLVL1_REG      0x0E
#define PUMA7_ROHM_PMIC_MTHRMIRQ_REG      0x12
#define PUMA7_ROHM_PMIC_MPWRSRCIRQS0_REG  0x0F
#define PUMA7_ROHM_PMIC_MPWRSRCIRQSX_REG  0x10
#define PUMA7_ROHM_PMIC_SPWRSRC_REG       0x1E
#define PUMA7_ROHM_PMIC_SPWRSRC_SDCINDET  0x02


#define PUMA7_ROHM_VPLT_EN_MASK        0x80  
#define PUMA7_ROHM_VCC0_EN_MASK        0x40
#define PUMA7_ROHM_V3P3_EXT_EN_MASK    0x20
#define PUMA7_ROHM_VNN_EN_MASK         0x10
#define PUMA7_ROHM_V1P15_EN_MASK       0x08
#define PUMA7_ROHM_V1P05A_EN_MASK      0x04
#define PUMA7_ROHM_VDDQ_EN_MASK        0x02
#define PUMA7_ROHM_V1P8A_EN_MASK       0x01
#define PUMA7_ROHM_EN_MASK             0xFF

#define PUMA7_ROHM_THERMAL_NOTIFY_CRITICAL      0x90
#define PUMA7_ROHM_BATTERY_NOTIFY_STATUS_CHANGE 0x82  
#define ACPI_PUMA7_ROHM_CLASS       "regulator"
#define ACPI_PUMA7_ROHM_DEVICE_NAME	"INT34D9"
#define NAME_MAX_LEN			 40


/**
 * struct puma7_rohm_subdev_data - regulator subdev data
 * @id: regulator id
 * @name: name of regulator
 * @regulator_data: regulator initialisation data
 */
struct puma7_rohm_subdev_data {
   int         id;
   char        name[NAME_MAX_LEN];
   struct regulator_init_data regulator_data;
};

/**
 * struct puma7_rohm_platform_data - platform data for PUMA7 ROHM PMIC
 * @num_subdevs: total number of regulators
 * @subdevs: pointer to regulatrs used
 */
struct puma7_rohm_platform_data {
   int num_subdevs;
   struct puma7_rohm_subdev_data *subdevs;
};

/**
 * struct puma7_rohm_pmic - Puma7 Rohm PMIC device
 * @client: points to i2c slave PMIC device
 * @handle: handle to the ACPI PMIC device
 * @mode: Low power mode
 * @platform_data: platform data for PUMA7 ROHM PMIC
 * @rdev: points to regulator device within PMIC
 */
struct puma7_rohm_pmic {
   struct i2c_client *client;
   acpi_handle handle;
   int mode;
   struct puma7_rohm_platform_data platform_data;
   struct regulator_dev *rdev[];
};
 
#endif /* __LINUX_REGULATOR_INT34D9_H__ */
