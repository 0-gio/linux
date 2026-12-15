/*
 * ar80xx.c: ar80xx(ar8031/ar8033/ar8035) PHY driver
 *
 * Copyright (c) 2013 The Linux Foundation. All rights reserved.
 * Copyright (C) 2009 Felix Fietkau <nbd@openwrt.org>
 * Copyright (C) 2011-2012 Gabor Juhos <juhosg@openwrt.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/if.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/list.h>
#include <linux/if_ether.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <linux/netlink.h>
#include <linux/bitops.h>
#include <net/genetlink.h>
#include <linux/delay.h>
#include <linux/phy.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/lockdep.h>
#include <linux/mdcmdio.h>
#include "ar80xx.h"
#include <asm/mach-ath79/ar71xx_regs.h>
#include <linux/athrs_mac_iomap.h>

#define AR8033_PHY_PROC_NAME "ar8033_phy_status"

static struct proc_dir_entry *ar8033_proc_entry = NULL;

static uint32_t linkup = 0x0;

static int ar8033_phy_proc_read(char *page, char **start, off_t off,
                               int count, int *eof, void *data)
{
	struct phy_device pdev = {0};
	ar8033_read_status(&pdev);

    return sprintf (page, "%d\n", linkup);
}

static int ar8033_phy_proc_write(struct file *file, const char *buf,
                                        unsigned long count, void *data)
{
    u_int32_t val = 0;

    	

    return 0;
}

static void __init ar8033_proc_setup(void)
{
	ar8033_proc_entry = create_proc_entry (AR8033_PHY_PROC_NAME, 0644, NULL);
    if (!ar8033_proc_entry)
    {
        printk("Error: Can not create /proc/%s\n", AR8033_PHY_PROC_NAME);
        return;
    }

    ar8033_proc_entry->write_proc = ar8033_phy_proc_write;
    ar8033_proc_entry->read_proc = ar8033_phy_proc_read;    
}


static int
ar8033_config_init(struct phy_device *pdev)
{
	u32 v;
	v = phy_read(pdev, AR80XX_REG_CHIP_CONFIG);
	phy_write(pdev, AR80XX_REG_CHIP_CONFIG, AR80XX_BT_BX_REG_SEL | v);

	pdev->autoneg = AUTONEG_ENABLE;

	return 0;
}

#if 0
int
ar8033_read_status(struct phy_device *pdev)
{
	void __iomem *base;
    uint32_t phy_hw_status = 0x0;
    uint32_t speed = 0x0;
	uint32_t duplex = 0x0;
	uint32_t regval = 0;


	/*genphy_read_status(pdev);*/

    smiRead(AR80XX_PHY_ADDR, 0x11, &phy_hw_status);

    speed = (phy_hw_status & (3<<14)) >> 14;

	//printk("phy_hw_status %08x\n", phy_hw_status);
	switch (speed) {
		 case 0:
				 //printk("Checking Speed 10BaseT\n");
				 pdev->speed = SPEED_10;
				 break;
		 case 1:
				 //printk("Checking Speed 100BaseT\n");
				 pdev->speed = SPEED_100;
				 break;
		 case 2:
				 //printk("Checking Speed 1000BaseT\n");
				 pdev->speed = SPEED_1000;
				 break;
		 default:
				 //printk("Checking Speed Unknown\n");
				 pdev->speed = SPEED_1000;
				 break;
	}

	linkup = (phy_hw_status & (1<<10)) >> 10;
	if (linkup)
	{
		//pdev->state = PHY_UP;
		//pdev->link = linkup;
	}
	else
	{
		//pdev->state = PHY_DOWN;
		//pdev->link = linkup;
	}

	duplex = (phy_hw_status & (1<<13)) >> 13;
	if (duplex)
	{
		//pdev->duplex = DUPLEX_FULL;
	}
	else
	{
		//pdev->duplex = DUPLEX_HALF;
	}
		/*printk("[%s:%d]#linkup %d, pdev->state %d, pdev->link %d; duplex %d, pdev->duplex %d###\n", __FUNCTION__, __LINE__,
		linkup, pdev->state, pdev->link,duplex,pdev->duplex );*/

	base = ioremap(AR71XX_PLL_BASE, AR71XX_PLL_SIZE);

	if (pdev->speed == SPEED_1000) {
            ath_gmac_set_mac_if(0x19000000, 1);
            ath_gmac_reg_rmw_set(0x19000000, ATH_MAC_FIFO_CFG_5, (1 << 19));		
		__raw_writel( ETH_SGMII_GIGE_SET(1) | ETH_SGMII_CLK_SEL_SET(1),
			base + ETH_SGMII_ADDRESS_OFFSET);
	} else if (pdev->speed == SPEED_100) {
            ath_gmac_set_mac_if(0x19000000, 0);
            ath_gmac_set_mac_speed(0x19000000, 1);
            ath_gmac_reg_rmw_clear(0x19000000, ATH_MAC_FIFO_CFG_5, (1 << 19));		
		__raw_writel( ETH_SGMII_PHASE0_COUNT_SET(1) | ETH_SGMII_PHASE1_COUNT_SET(1),
			base + ETH_SGMII_ADDRESS_OFFSET);
	} else {
            ath_gmac_set_mac_if(0x19000000, 0);
            ath_gmac_set_mac_speed(0x19000000, 0);
            ath_gmac_reg_rmw_clear(0x19000000, ATH_MAC_FIFO_CFG_5, (1 << 19));		
		__raw_writel( ETH_SGMII_PHASE0_COUNT_SET(19) | ETH_SGMII_PHASE1_COUNT_SET(19),
			base + ETH_SGMII_ADDRESS_OFFSET);
	}
	iounmap(base);

	return 0;
}
EXPORT_SYMBOL(ar8033_read_status);
#endif

int
ar8033_read_status(struct phy_device *pdev)
{
	void __iomem *base;
	
	genphy_read_status(pdev);

	base = ioremap(AR71XX_PLL_BASE, AR71XX_PLL_SIZE);

	if (pdev->speed == SPEED_1000) 
	{
		__raw_writel( ETH_SGMII_GIGE_SET(1) | ETH_SGMII_CLK_SEL_SET(1),
		base + ETH_SGMII_ADDRESS_OFFSET);
	} 
	else if (pdev->speed == SPEED_100) 
	{	
		__raw_writel( ETH_SGMII_PHASE0_COUNT_SET(1) | ETH_SGMII_PHASE1_COUNT_SET(1),
		base + ETH_SGMII_ADDRESS_OFFSET);
	}
	else
	{
		__raw_writel( ETH_SGMII_PHASE0_COUNT_SET(19) | ETH_SGMII_PHASE1_COUNT_SET(19),
		base + ETH_SGMII_ADDRESS_OFFSET);
	}
	iounmap(base);

	return 0;
}

static int
ar8033_config_aneg(struct phy_device *pdev)
{
	u32 v;

	v = phy_read(pdev, MII_BMCR);
	phy_write(pdev, MII_BMCR, v | AR80XX_AUTO_NEGO);

	v = genphy_config_aneg(pdev);
	if (v < 0) {
		printk("%s, Error: 0x%x\n", __func__, v);
		return v;
	}

	return 0;
}

static int
ar8033_probe(struct phy_device *pdev)
{
	return 0;
}

static void
ar8033_remove(struct phy_device *pdev)
{
}

static struct phy_driver ar80xx_phy_drivers[] = {
    {
	.phy_id		= AR80XX_PHY_ID_AR8033,
	.name		= "Qualcomm Atheros AR8033 PHY",
	.phy_id_mask	= AR80XX_PHY_ID_MASK,
	.features	= PHY_GBIT_FEATURES,
	.probe          = ar8033_probe,
	.remove         = ar8033_remove,
	.config_init	= &ar8033_config_init,
	.config_aneg	= &ar8033_config_aneg,
	.read_status    = &ar8033_read_status,
	.driver		= { .owner = THIS_MODULE },
    },
};

int __init
ar80xx_phy_init(void)
{
	int ret;
	int i;

	for (i = 0; i < ARRAY_SIZE(ar80xx_phy_drivers); i++) {
		ret = phy_driver_register(&ar80xx_phy_drivers[i]);
		if (ret) {
			while (i-- > 0)
				phy_driver_unregister(&ar80xx_phy_drivers[i]);
			return ret;
		}
	}

	/*ar8033_proc_setup();*/
	
	return 0;
}

void __exit
ar80xx_phy_exit(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(ar80xx_phy_drivers); i++)
		phy_driver_unregister(&ar80xx_phy_drivers[i]);
}

module_init(ar80xx_phy_init);
module_exit(ar80xx_phy_exit);
MODULE_LICENSE("GPL");

