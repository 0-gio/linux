/*
 * int34d9-regulator.c - Puma7 Rohm regulator driver
 *
 * Copyright (c) 2015 - 2016, Intel Corporation.
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/platform_device.h>
#include <linux/i2c.h>
#include <linux/err.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/mutex.h>
#include <linux/gpio.h>
#include <linux/acpi_gpio.h>
#include <linux/regulator/int34d9-regulator.h>

static int puma7_rohm_lpm_bbu = PUMA7_ROHM_LPM_CFG_BBU;
static int puma7_rohm_lpm_sb = PUMA7_ROHM_LPM_CFG_FAST_STANDBY;
static int puma7_rohm_lpm_dsb = PUMA7_ROHM_LPM_CFG_DEEP_STANDBY;

module_param(puma7_rohm_lpm_bbu, int, 0644);
MODULE_PARM_DESC(puma7_rohm_lpm_bbu, "BBU Low Power Mode configuration");
module_param(puma7_rohm_lpm_sb, int, 0644);
MODULE_PARM_DESC(puma7_rohm_lpm_sb, "Standby Low Power Mode configuration");
module_param(puma7_rohm_lpm_dsb, int, 0644);
MODULE_PARM_DESC(puma7_rohm_lpm_dsb, "Deep Standby Low Power Mode configuration");

static DEFINE_MUTEX(puma7_rohm_mutex);

static s32 puma7_rohm_pmic_write(struct puma7_rohm_pmic *pmic, u8 reg, u8 val)
{
   s32 ret_val;

   mutex_lock(&puma7_rohm_mutex);

   ret_val = i2c_smbus_write_byte_data(pmic->client, reg, val);
      
   mutex_unlock(&puma7_rohm_mutex);
   
   return ret_val;
}

static s32 puma7_rohm_pmic_read(struct puma7_rohm_pmic *pmic, u8 reg)
{
   s32 ret_val;

   mutex_lock(&puma7_rohm_mutex);
   
   ret_val = i2c_smbus_read_byte_data(pmic->client, reg);

   mutex_unlock(&puma7_rohm_mutex);

   return ret_val;
}

static int puma7_rohm_regulator_is_enabled(struct regulator_dev *rdev)
{
   struct puma7_rohm_pmic *pmic = rdev_get_drvdata(rdev);
   u32 mask = rdev->desc->enable_mask;
   u8 reg = (u8)rdev->desc->enable_reg;
   s32 reg_val;

   reg_val = puma7_rohm_pmic_read(pmic, reg);
   if(reg_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_read error! %s\n", __func__);
      return reg_val;
   } 
   
   return ((reg_val & mask)? 0 : 1);
}

static s32 puma7_rohm_regulator_enable(struct regulator_dev *rdev)
{
   struct puma7_rohm_pmic *pmic = rdev_get_drvdata(rdev);
   u32 mask = rdev->desc->enable_mask;
   u8 reg = (u8)rdev->desc->enable_reg;
   s32 reg_val;
   s32 ret_val;

   reg_val = puma7_rohm_pmic_read(pmic, reg);
   if(reg_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_read error! %s\n", __func__);
      return reg_val;
   } 

   reg_val = reg_val & ~mask;

   ret_val = puma7_rohm_pmic_write(pmic, reg, reg_val);
   if(ret_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
   }
   
   return ret_val;
}

static int puma7_rohm_regulator_disable(struct regulator_dev *rdev)
{
   struct puma7_rohm_pmic *pmic = rdev_get_drvdata(rdev);
   u32 mask = rdev->desc->enable_mask;
   u8 reg = (u8)rdev->desc->enable_reg;
   s32 reg_val, ret_val;

   reg_val = puma7_rohm_pmic_read(pmic, reg);
   if(reg_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_read error! %s\n", __func__);
      return reg_val;
   } 

   reg_val = reg_val | mask;
   
   ret_val = puma7_rohm_pmic_write(pmic, reg, reg_val);
   if(ret_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
   }

   return ret_val;
}

static int puma7_rohm_pmic_set_lpm_mode(struct regulator_dev *rdev, 
                                          unsigned int mode)
{
   struct puma7_rohm_pmic *pmic = rdev_get_drvdata(rdev);
   u8 reg_val;
   s32 ret_val;

	switch (mode) {
   	case PUMA7_ROHM_PMIC_MODE_ACTIVE:
   		reg_val = PUMA7_ROHM_LPM_CFG_ACTIVE;
   		break;
   	case PUMA7_ROHM_PMIC_MODE_BBU:
   		reg_val = puma7_rohm_lpm_bbu & 0xFF;
   		break;
   	case PUMA7_ROHM_PMIC_MODE_FAST_STANDBY:
   		reg_val = puma7_rohm_lpm_sb & 0xFF;
   		break;
      case PUMA7_ROHM_PMIC_MODE_DEEP_STANDBY:
         reg_val = puma7_rohm_lpm_dsb & 0xFF;
         break;
      default:
         return -EINVAL;
	}
   
   ret_val = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_LPMCTRL_REG, reg_val);
   if(ret_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
   } else {
      pmic->mode = mode;
   }
   
   return ret_val;
}

static unsigned int puma7_rohm_pmic_get_lpm_mode(struct regulator_dev *rdev)
{
   struct puma7_rohm_pmic *pmic = rdev_get_drvdata(rdev);
   
   return pmic->mode;
}


static struct regulator_ops puma7_rohm_regulator_ops = {
	.is_enabled = puma7_rohm_regulator_is_enabled,
	.enable = puma7_rohm_regulator_enable,
	.disable = puma7_rohm_regulator_disable,
};

static struct regulator_ops puma7_rohm_pmic_ops = {
	.is_enabled = puma7_rohm_regulator_is_enabled,
	.enable = puma7_rohm_regulator_enable,
	.disable = puma7_rohm_regulator_disable,
   .set_mode = puma7_rohm_pmic_set_lpm_mode,
   .get_mode = puma7_rohm_pmic_get_lpm_mode,      
};

static const struct regulator_desc puma7_rohm_reg[] = {
	{
		.name = "VPLT_DCDC",
		.id = PUMA7_ROHM_VPLT,
		.ops = &puma7_rohm_regulator_ops,
		.type = REGULATOR_VOLTAGE,
		.owner = THIS_MODULE,
		.enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
		.enable_mask = PUMA7_ROHM_VPLT_EN_MASK,
	},
	{
		.name = "VCC0_VID_BUCK",
		.id = PUMA7_ROHM_VCC0,
		.ops = &puma7_rohm_regulator_ops,
		.type = REGULATOR_VOLTAGE,
		.owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_VCC0_EN_MASK,
	},
	{
		.name = "V3P3_EXT_DCDC",
		.id = PUMA7_ROHM_V3P3_EXT,
		.ops = &puma7_rohm_regulator_ops,
		.type = REGULATOR_VOLTAGE,
		.owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_V3P3_EXT_EN_MASK,
	},
	{
		.name = "VNN_VID_BUCK",
		.id = PUMA7_ROHM_VNN,
		.ops = &puma7_rohm_regulator_ops,
		.type = REGULATOR_VOLTAGE,
		.owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_VNN_EN_MASK,
	},
	{
		.name = "V1P15_BUCK",
		.id = PUMA7_ROHM_V1P15,
		.ops = &puma7_rohm_regulator_ops,
		.type = REGULATOR_VOLTAGE,
		.owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_V1P15_EN_MASK,
	},
   {
      .name = "V1P05A_BUCK",
      .id = PUMA7_ROHM_V1P05A,
      .ops = &puma7_rohm_regulator_ops,
      .type = REGULATOR_VOLTAGE,
      .owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_V1P05A_EN_MASK,
   },
   {
      .name = "VDDQ_BUCK",
      .id = PUMA7_ROHM_VDDQ,
      .ops = &puma7_rohm_regulator_ops,
      .type = REGULATOR_VOLTAGE,
      .owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_VDDQ_EN_MASK,
   },
   {
      .name = "V1P8A_BUCK",
      .id = PUMA7_ROHM_V1P8A,
      .ops = &puma7_rohm_regulator_ops,
      .type = REGULATOR_VOLTAGE,
      .owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_V1P8A_EN_MASK,
   },
   {
      .name = "PUMA7_ROHM",
      .id = PUMA7_ROHM,
      .ops = &puma7_rohm_pmic_ops,
      .type = REGULATOR_VOLTAGE,
      .owner = THIS_MODULE,
      .enable_reg = PUMA7_ROHM_PMIC_LPMCTRL_REG,
      .enable_mask = PUMA7_ROHM_EN_MASK,
   },
};

int puma7_rohm_regulator_init(void *driver_data)
{
	struct puma7_rohm_pmic *pmic = driver_data;
   static int num_subdev = 0;
   struct puma7_rohm_subdev_data *sub = pmic->platform_data.subdevs;
   int ret = 0;

   sub = sub + num_subdev;
   if(num_subdev < PUMA7_ROHM_SUPPLY_NUMBER) {
      printk(KERN_INFO "Puma7 Rohm %s regulator %d initialised\n", sub->name, sub->id);
      sub->regulator_data.constraints.always_on = 1;
      if(sub->id == PUMA7_ROHM) {
         sub->regulator_data.constraints.valid_modes_mask = ( PUMA7_ROHM_PMIC_MODE_ACTIVE |
                                                              PUMA7_ROHM_PMIC_MODE_BBU |
                                                              PUMA7_ROHM_PMIC_MODE_FAST_STANDBY |
                                                              PUMA7_ROHM_PMIC_MODE_DEEP_STANDBY );
         sub->regulator_data.constraints.valid_ops_mask = REGULATOR_CHANGE_MODE;
      }
      num_subdev++;
   } else {
      ret = -EINVAL;
   }
   
   return ret;
}

static int puma7_rohm_ac_dc_indication(struct puma7_rohm_pmic *pmic, int ac_dc)
{
   int ret = 0;
   struct acpi_object_list input;
   union acpi_object param;
   acpi_status status;

   param.type = ACPI_TYPE_INTEGER;
   param.integer.value = ac_dc;

   input.count = 1;
   input.pointer = &param;
   
   status = acpi_evaluate_object(pmic->handle, "PADI", &input, NULL);

   if (!ACPI_SUCCESS(status)) {
      dev_err(&pmic->client->dev, "Puma ACPI PADI method execution failed!\n");
      ret = -EINVAL;
   }

   return ret;
}

/* PMIC interrupt handler */
static irqreturn_t puma7_rohm_pmic_isr(int irq, void *data)
{
   struct puma7_rohm_pmic *pmic = data;
   s32 pwr_src;
   s32 reg_val;

   reg_val = puma7_rohm_pmic_read(pmic, PUMA7_ROHM_PMIC_IRQLVL1_REG);
   if(reg_val < 0) {
      dev_err(&pmic->client->dev, "puma7_rohm_pmic_read error! %s\n", __func__);
      return IRQ_NONE;
   } else if ( reg_val & PUMA7_ROHM_PMIC_IRQLVL1_THRM) {
      acpi_bus_generate_netlink_event(ACPI_PUMA7_ROHM_CLASS, ACPI_PUMA7_ROHM_DEVICE_NAME, PUMA7_ROHM_THERMAL_NOTIFY_CRITICAL, 0);
   
      reg_val = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_THRMIRQ_REG, PUMA7_ROHM_PMIC_THRMIRQ_PMICHOT);
      if (reg_val < 0) {
         dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
         return IRQ_NONE;
      }
   } else if ( reg_val & PUMA7_ROHM_PMIC_IRQLVL1_PWRSRC) {
   
      reg_val = puma7_rohm_pmic_read(pmic, PUMA7_ROHM_PMIC_SPWRSRC_REG);
      if (reg_val < 0) {
         dev_err(&pmic->client->dev, "puma7_rohm_pmic_read error! %s\n", __func__);
         return IRQ_NONE;
      }
      pwr_src = (reg_val & PUMA7_ROHM_PMIC_SPWRSRC_SDCINDET) ? 1 : 0; // 0 = Disconnected   1 = Connected
      
      if ((puma7_rohm_ac_dc_indication(pmic, pwr_src)) < 0) {
         dev_err(&pmic->client->dev, "puma7_rohm_ac_dc_indication error! %s\n", __func__);
         return IRQ_NONE;
      }
      
      reg_val = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_PWRSRCIRQ_REG, PUMA7_ROHM_PMIC_THRMIRQ_DCINDET);
      if (reg_val < 0) {
         dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
         return IRQ_NONE;
      }
   }

   return IRQ_HANDLED;
}


static int puma7_rohm_regulator_probe(struct i2c_client *client,
				   const struct i2c_device_id *i2c_id)
{
   struct regulator_dev **rdev;
   struct device *dev = &client->dev;
   struct puma7_rohm_platform_data *pdata; 
   struct puma7_rohm_subdev_data *sub;
   struct regulator_config config = { };
   struct puma7_rohm_pmic *pmic;
   int i, ret = -EINVAL;
   unsigned long driver_private_data;
   unsigned int gpio_index;
   struct acpi_gpio_info info;
   int pwr_src;
   int reg_val;

   driver_private_data = i2c_id->driver_data;

   pmic = devm_kzalloc(dev, sizeof(struct puma7_rohm_pmic) +
   		sizeof(struct regulator_dev *) * PUMA7_ROHM_SUPPLY_NUMBER,
   		GFP_KERNEL);
   if (!pmic)
   	return -ENOMEM;

   pmic->client = client;
   pmic->handle = ACPI_HANDLE(dev);
   pmic->mode = PUMA7_ROHM_PMIC_MODE_ACTIVE;
   
   rdev = pmic->rdev;
   pdata = &(pmic->platform_data);

   pdata->num_subdevs = PUMA7_ROHM_SUPPLY_NUMBER;
   pdata->subdevs = devm_kzalloc(dev, sizeof(struct puma7_rohm_subdev_data) *
   					PUMA7_ROHM_SUPPLY_NUMBER, GFP_KERNEL);
   if (!pdata->subdevs)
      return -ENOMEM;
   sub = pdata->subdevs;
   for (i = 0; i < PUMA7_ROHM_SUPPLY_NUMBER; i++) {
      sub->id = puma7_rohm_reg[i].id;
      strlcpy(sub->name, puma7_rohm_reg[i].name, NAME_MAX_LEN);
      sub->regulator_data.regulator_init = puma7_rohm_regulator_init;
      sub->regulator_data.driver_data =  sub;    
      sub++;
   }

   /* Finally register regulators */
   for (i = 0; i < pdata->num_subdevs; i++) {
      config.dev = dev;
      config.init_data = &(pdata->subdevs[i].regulator_data);
      config.driver_data = pmic;

      rdev[i] = regulator_register(&puma7_rohm_reg[i], &config);
      if (IS_ERR(rdev[i])) {
         ret = PTR_ERR(rdev[i]);
         dev_err(&client->dev, "failed to register %s\n", puma7_rohm_reg[i].name);
         goto err_unregister;
      }
   }

   i2c_set_clientdata(client, pmic);

   if ((gpio_index = acpi_get_gpio_by_index(&client->dev, 0,  &info)) < 0) {
      dev_err(dev, "GPIO INT resource not found for PMIC device : %s\n", __func__);
   } else if((ret = gpio_request(gpio_index, "PMIC")) != 0) {
      dev_err(dev, "gpio_request failed for %d! : %s\n", gpio_index, __func__);
   } else if ((ret = gpio_direction_input(gpio_index)) != 0) {
      dev_err(dev, "gpio_direction_input failed for %d: %s\n", gpio_index, __func__);
   } else {
      client->irq = gpio_to_irq(gpio_index);
      ret = devm_request_threaded_irq(dev, client->irq, NULL,
      				puma7_rohm_pmic_isr,
      				IRQF_TRIGGER_RISING |
      				IRQF_ONESHOT,
      				ACPI_PUMA7_ROHM_DEVICE_NAME, pmic);
   }

   if (ret == 0) {  
      /* configure the PMIC */
      if((ret = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_LPMCTRL_REG, PUMA7_ROHM_LPM_CFG_ACTIVE)) < 0) {
         dev_err(dev, "puma7_rohm_pmic_write failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_LPMCTRL_REG, __func__);
      } else if((ret = puma7_rohm_pmic_read(pmic, PUMA7_ROHM_PMIC_LPMCTRL_REG)) != PUMA7_ROHM_LPM_CFG_ACTIVE) {
         dev_err(dev, "puma7_rohm_pmic_read failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_LPMCTRL_REG, __func__);
      } else if ((ret = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_MIRQLVL1_REG, ~(PUMA7_ROHM_PMIC_IRQLVL1_THRM | PUMA7_ROHM_PMIC_IRQLVL1_PWRSRC))) < 0) {
         dev_err(dev, "puma7_rohm_pmic_write failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_MIRQLVL1_REG, __func__);
      } else if ((ret = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_MTHRMIRQ_REG, ~(PUMA7_ROHM_PMIC_THRMIRQ_PMICHOT))) < 0) {
         dev_err(dev, "puma7_rohm_pmic_write failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_MTHRMIRQ_REG, __func__);
      } else if ((ret = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_MPWRSRCIRQS0_REG, ~(PUMA7_ROHM_PMIC_THRMIRQ_DCINDET))) < 0) {
         dev_err(dev, "puma7_rohm_pmic_write failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_MPWRSRCIRQS0_REG, __func__);
      } else if ((ret = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_MPWRSRCIRQSX_REG, ~(PUMA7_ROHM_PMIC_THRMIRQ_DCINDET))) < 0) {
         dev_err(dev, "puma7_rohm_pmic_write failed for 0x%x: %s\n", PUMA7_ROHM_PMIC_MPWRSRCIRQSX_REG, __func__);
      } else if((reg_val = puma7_rohm_pmic_read(pmic, PUMA7_ROHM_PMIC_SPWRSRC_REG)) < 0){
         dev_err(dev, "puma7_rohm_pmic_read error! %s\n", __func__);
      } else {
         pwr_src = (reg_val & PUMA7_ROHM_PMIC_SPWRSRC_SDCINDET) ? 1 : 0; // 0 = Disconnected   1 = Connected
         
         if((puma7_rohm_ac_dc_indication(pmic, pwr_src)) < 0) {
            dev_err(dev, "puma7_rohm_ac_dc_indication error! %s\n", __func__);
         } else {
           /* In some cases, where PMIC interrupt flag is set before PMIC initialization.
            * during that case, PMIC was not able to generate the BBU/AC mode switch event.
            * Fix is to reset the interrupt status register during PMIC initialization.
            */
            reg_val = puma7_rohm_pmic_write(pmic, PUMA7_ROHM_PMIC_PWRSRCIRQ_REG, PUMA7_ROHM_PMIC_THRMIRQ_DCINDET);
            if(reg_val < 0) {
               dev_err(&pmic->client->dev, "puma7_rohm_pmic_write error! %s\n", __func__);
            } else {
              return 0;
            }
         }
      }
   }

err_unregister:
      while (--i >= 0)
         regulator_unregister(rdev[i]);

   return ret;
   
}

static int puma7_rohm_regulator_remove(struct i2c_client *client)
{

   struct puma7_rohm_pmic *pmic = i2c_get_clientdata(client);
   int i;

   for (i = 0; i < PUMA7_ROHM_SUPPLY_NUMBER; i++) {
      regulator_unregister(pmic->rdev[i]);
   }

   gpio_free(client->irq);
   return 0;
}


static const struct i2c_device_id puma7_rohm_id[] = {
	{ .name = ACPI_PUMA7_ROHM_DEVICE_NAME, .driver_data = 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, puma7_rohm_id);


static struct acpi_device_id puma7_rohm_acpi_match[] = {
	{ ACPI_PUMA7_ROHM_DEVICE_NAME, 0},
	{ },
};
MODULE_DEVICE_TABLE(acpi, puma7_rohm_acpi_match);

static struct i2c_driver puma7_rohm_driver = {
	.probe = puma7_rohm_regulator_probe,
   .remove = puma7_rohm_regulator_remove,   
	.driver		= {
		.name	= ACPI_PUMA7_ROHM_DEVICE_NAME,
		.owner	= THIS_MODULE,
      .acpi_match_table = ACPI_PTR(puma7_rohm_acpi_match),
	},
	.id_table	= puma7_rohm_id,
};

static int __init puma7_rohm_init(void)
{
   return i2c_add_driver(&puma7_rohm_driver);
}
rootfs_initcall(puma7_rohm_init);

static void __exit puma7_rohm_exit(void)
{
   i2c_del_driver(&puma7_rohm_driver);
}
module_exit(puma7_rohm_exit);

/* Module information */
MODULE_DESCRIPTION("PUMA7 ROHM voltage regulator driver");
MODULE_AUTHOR("Vinay Patel");
MODULE_LICENSE("GPL v2");

