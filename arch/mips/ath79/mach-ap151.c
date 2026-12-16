
/*
 * Atheros AP151 reference board support
 *
 * Copyright (c) 2014 The Linux Foundation. All rights reserved.
 * Copyright (c) 2012 Gabor Juhos <juhosg@openwrt.org>
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 *
 */

#include <linux/platform_device.h>
#include <linux/ath9k_platform.h>
#include <linux/ar8216_platform.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>

#include <asm/mach-ath79/ar71xx_regs.h>

#include "common.h"
#include "dev-m25p80.h"
#include "machtypes.h"
#include "pci.h"
#include "dev-eth.h"
#include "dev-gpio-buttons.h"
#include "dev-leds-gpio.h"
#include "dev-spi.h"
#include "dev-usb.h"
#include "dev-wmac.h"

extern void gpio_set_value(unsigned gpio, int value);

static struct proc_dir_entry *shift_register_entry = NULL;
uint32_t shift_register_data = 0xfe;


#define SHIFT_REG_TW_FACTOR	                120
#define SHIFT_REG_SER_SRCLK_DELAY_FACTOR	150
#define SHIFT_REG_SRCLR_RCLK_DELAY_FACTOR	80


#define AP151_SHIFT_REGISTER_NAME "shift_register"

#define AP151_GPIO_BTN_WPS_AND_RST	1	
#define AP151_GPIO_BTN_WIFI		2

#define AP151_GPIO_LED_STATUS	22
#define AP151_GPIO_LED_WPS		21
#ifdef CONFIG_NO_SERIAL_FOR_942RU
#define AP151_GPIO_LED_USB1		14
#define AP151_GPIO_LED_USB2		15
#else
#define AP151_GPIO_LED_USB1		7
#define AP151_GPIO_LED_USB2		8
#endif

#define AP151_GPIO_SHIFT_OE     16
#define AP151_GPIO_SHIFT_SER    17
#define AP151_GPIO_SHIFT_SRCLK  18
#define AP151_GPIO_SHIFT_SRCLR  19
#define AP151_GPIO_SHIFT_RCLK   20

#define AP151_KEYS_POLL_INTERVAL        20     /* msecs */
#define AP151_KEYS_DEBOUNCE_INTERVAL    (3 * AP151_KEYS_POLL_INTERVAL)

#define AP151_MAC0_OFFSET               0
#define AP151_MAC1_OFFSET               6
#define AP151_WMAC_CALDATA_OFFSET       0x1000


enum SHIFT_REGISTER_OUTPUT {
    QH_HUB_RESET = 0,
	QG_WIFI_LED,
	QF_WAN_OLED,
	QE_WAN_YLED,
	QD_LAN1_LED,
	QC_LAN2_LED,
	QB_LAN3_LED,
	QA_LAN4_LED,	
	SHIFT_REGISTER_OUTPUT_NUM
};


static struct gpio_led ap151_leds_gpio[] __initdata = {
/*	{
		.name		= "ap151:green:wps",
		.gpio		= AP151_GPIO_LED_WPS,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:wlan",
		.gpio		= AP151_GPIO_LED_WLAN_2G,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:wan",
		.gpio		= AP151_GPIO_LED_WAN,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:lan1",
		.gpio		= AP151_GPIO_LED_LAN1,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:lan2",
		.gpio		= AP151_GPIO_LED_LAN2,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:lan3",
		.gpio		= AP151_GPIO_LED_LAN3,
		.active_low	= 1,
	},
	{
		.name		= "ap151:green:lan4",
		.gpio		= AP151_GPIO_LED_LAN4,
		.active_low	= 1,
	},*/
	{
		.name		= "usb_1",
		.gpio		= AP151_GPIO_LED_USB1,
		.active_low	= 1,
	},
	{
		.name		= "usb_2",
		.gpio		= AP151_GPIO_LED_USB2,
		.active_low	= 1,
	},
	{
		.name		= "wps",
		.gpio		= AP151_GPIO_LED_WPS,
		.active_low	= 1,
	},
    {
		.name		= "status",
		.gpio		= AP151_GPIO_LED_STATUS,
		.active_low	= 1,
        .default_state = LEDS_GPIO_DEFSTATE_ON,
	}
};

static struct gpio_keys_button ap151_gpio_keys[] __initdata = {
	{
		.desc		= "wps_reset",
		.type		= EV_KEY,
		.code		= KEY_WPS_BUTTON,
		.debounce_interval = AP151_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= AP151_GPIO_BTN_WPS_AND_RST,
		.active_low	= 1,
	},
	{
		.desc		= "wireless",
		.type		= EV_KEY,
		.code		= KEY_WLAN,
		.debounce_interval = AP151_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= AP151_GPIO_BTN_WIFI,
		.active_low	= 1,
	}

};

static void shift_register_set(u_int32_t val) 
{
    int index = 0;
	int value = 0;
    
	gpio_set_value(AP151_GPIO_SHIFT_RCLK, 0);
	
	for(index = 0; index < SHIFT_REGISTER_OUTPUT_NUM; index++)
	{
		value = (val >> index) & 0x1;
        gpio_set_value(AP151_GPIO_SHIFT_SER, value);
        ndelay(SHIFT_REG_SER_SRCLK_DELAY_FACTOR);
		gpio_set_value(AP151_GPIO_SHIFT_SRCLK, 1);
		ndelay(SHIFT_REG_TW_FACTOR);
		gpio_set_value(AP151_GPIO_SHIFT_SRCLK, 0);	
	}

	gpio_set_value(AP151_GPIO_SHIFT_RCLK, 1);
    ndelay(SHIFT_REG_TW_FACTOR);
	gpio_set_value(AP151_GPIO_SHIFT_RCLK, 0);
	ndelay(SHIFT_REG_TW_FACTOR);
}

static int shift_register_proc_read(char *page, char **start, off_t off,
                               int count, int *eof, void *data)
{
    return sprintf (page, "%u\n", shift_register_data);
}

static int shift_register_proc_write(struct file *file, const char *buf,
                                        unsigned long count, void *data)
{
    u_int32_t val = 0;

    if (sscanf(buf, "%u", &val) != 1)
    {
        return -EINVAL;
    }

    if ((val < 0) || (val > 0xff))
    {
        return -EINVAL;
    }

	if(val != shift_register_data)
	{
	    shift_register_set(val);
	}
    shift_register_data = val;
    	

    return count;
}


static void __init ap151_shift_register_setup(void)
{
#if 0
    gpio_set_value(AP151_GPIO_SHIFT_OE, 1);
	gpio_set_value(AP151_GPIO_SHIFT_SER, 0);
	gpio_set_value(AP151_GPIO_SHIFT_SRCLK, 0);
	gpio_set_value(AP151_GPIO_SHIFT_SRCLR, 0);
	gpio_set_value(AP151_GPIO_SHIFT_RCLK, 0);
	
	ath79_gpio_direction_select(AP151_GPIO_SHIFT_OE, true);
	ath79_gpio_direction_select(AP151_GPIO_SHIFT_SER, true);
	ath79_gpio_direction_select(AP151_GPIO_SHIFT_SRCLK, true);
	ath79_gpio_direction_select(AP151_GPIO_SHIFT_SRCLR, true);
	ath79_gpio_direction_select(AP151_GPIO_SHIFT_RCLK, true);
	
    /*clear shift register*/
	

	
	ndelay(SHIFT_REG_TW_FACTOR);
	gpio_set_value(AP151_GPIO_SHIFT_SRCLR, 1);
	ndelay(SHIFT_REG_SRCLR_RCLK_DELAY_FACTOR);

    shift_register_set(shift_register_data);
    
    printk("reset hub\n");
	
	ndelay(1000);
	shift_register_data |= 1<< QH_HUB_RESET;
	shift_register_set(shift_register_data);
#endif
    shift_register_set(0xfe);
    gpio_set_value(AP151_GPIO_SHIFT_OE, 0);
  
}


static void __init ap151_proc_setup(void)
{
	shift_register_entry = create_proc_entry (AP151_SHIFT_REGISTER_NAME, 0644, NULL);
    if (!shift_register_entry)
    {
        printk("Error: Can not create /proc/%s\n", AP151_SHIFT_REGISTER_NAME);
        return;
    }

    shift_register_entry->write_proc = shift_register_proc_write;
    shift_register_entry->read_proc = shift_register_proc_read;    
}


static void __init ap151_gpio_led_setup(void)
{
	/*ath79_gpio_direction_select(AP151_GPIO_LED_WAN, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_LAN1, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_LAN2, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_LAN3, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_LAN4, true);*/

	/* TODO: attach link status to GPIO
	ath79_gpio_output_select(AP151_GPIO_LED_WAN,
			QCA956X_GPIO_OUT_MUX_LED_LINK5);
	ath79_gpio_output_select(AP151_GPIO_LED_LAN1,
			QCA956X_GPIO_OUT_MUX_LED_LINK1);
	ath79_gpio_output_select(AP151_GPIO_LED_LAN2,
			QCA956X_GPIO_OUT_MUX_LED_LINK2);
	ath79_gpio_output_select(AP151_GPIO_LED_LAN3,
			QCA956X_GPIO_OUT_MUX_LED_LINK3);
	ath79_gpio_output_select(AP151_GPIO_LED_LAN4,
			QCA956X_GPIO_OUT_MUX_LED_LINK4);
	*/

	ath79_gpio_direction_select(AP151_GPIO_LED_WPS, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_STATUS, true);
#ifdef CONFIG_NO_SERIAL_FOR_942RU
	ath79_gpio_direction_select(AP151_GPIO_LED_USB1, true);
	ath79_gpio_direction_select(AP151_GPIO_LED_USB2, true);
#endif

	ath79_gpio_direction_select(AP151_GPIO_BTN_WPS_AND_RST, false);
	ath79_gpio_direction_select(AP151_GPIO_BTN_WIFI, false);

	ath79_register_leds_gpio(-1, ARRAY_SIZE(ap151_leds_gpio),
			ap151_leds_gpio);
	ath79_register_gpio_keys_polled(-1, AP151_KEYS_POLL_INTERVAL,
			ARRAY_SIZE(ap151_gpio_keys),
			ap151_gpio_keys);

}


static void __init ap151_setup(void)
{
	u8 *art = (u8 *) KSEG1ADDR(0x1fff0000);

	ath79_register_m25p80(NULL);

	ap151_gpio_led_setup();
	ap151_shift_register_setup();

	ath79_register_usb();
	ath79_register_pci();

	ath79_register_wmac(art + AP151_WMAC_CALDATA_OFFSET, NULL);
	
#ifdef CONFIG_ATHR_PHY_SWAP
	ath79_setup_qca956x_eth_cfg(QCA956X_ETH_CFG_SW_PHY_SWAP |
				   QCA956X_ETH_CFG_SW_PHY_ADDR_SWAP);
#endif
	ath79_register_mdio(0, 0x0);
	ath79_register_mdio(1, 0x0);

	ath79_init_mac(ath79_eth0_data.mac_addr, art + AP151_MAC0_OFFSET, 0);
	ath79_init_mac(ath79_eth1_data.mac_addr, art + AP151_MAC1_OFFSET, 0);

	/* WAN port */
	ath79_eth0_data.phy_if_mode = PHY_INTERFACE_MODE_MII;
	ath79_eth0_data.speed = SPEED_100;
	ath79_eth0_data.duplex = DUPLEX_FULL;
#ifdef CONFIG_ATHR_PHY_SWAP
	ath79_eth0_data.phy_mask = BIT(0);
#else
	ath79_eth0_data.phy_mask = BIT(4);
#endif
	ath79_register_eth(0);

	/* LAN ports */
	ath79_eth1_data.phy_if_mode = PHY_INTERFACE_MODE_GMII;
	ath79_eth1_data.speed = SPEED_1000;
	ath79_eth1_data.duplex = DUPLEX_FULL;
#ifdef CONFIG_ATHR_PHY_SWAP
	ath79_switch_data.phy_poll_mask |= BIT(0);
#else
	ath79_switch_data.phy_poll_mask |= BIT(4);
#endif
	ath79_switch_data.phy4_mii_en = 1;
	ath79_register_eth(1);
	ap151_proc_setup();
}

MIPS_MACHINE(ATH79_MACH_AP151, "AP151", "Qualcomm Atheros AP151 reference board",
	     ap151_setup);
