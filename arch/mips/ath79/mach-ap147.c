/*
 * Atheros AP147 reference board support
 *
 * Copyright (c) 2013 The Linux Foundation. All rights reserved.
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

#include <asm/mach-ath79/ar71xx_regs.h>

#include "common.h"
#include "dev-eth.h"
#include "dev-gpio-buttons.h"
#include "dev-leds-gpio.h"
#include "dev-m25p80.h"
#include "dev-spi.h"
#include "dev-usb.h"
#include "dev-wmac.h"
#include "machtypes.h"
#include "pci.h"
/*
#define AP147_GPIO_LED_WLAN		12
#define AP147_GPIO_LED_WPS		13
#define AP147_GPIO_LED_STATUS		13

#define AP147_GPIO_LED_WAN		4
#define AP147_GPIO_LED_LAN1		16
#define AP147_GPIO_LED_LAN2		15
#define AP147_GPIO_LED_LAN3		14
#define AP147_GPIO_LED_LAN4		11

#define AP147_GPIO_BTN_WPS		17
*/
#define AP147_KEYS_POLL_INTERVAL	20	/* msecs */
#define AP147_KEYS_DEBOUNCE_INTERVAL	(3 * AP147_KEYS_POLL_INTERVAL)



//#define AP147_GPIO_LED_STATUS		13

#define AP147_GPIO_BTN_WPS_AND_RST	1	
#define AP147_GPIO_BTN_WIFI		0

#define AP147_GPIO_LED_STATUS	2
#define AP147_GPIO_LED_WLAN		3

#define AP147_GPIO_LED_WAN		        4
#define AP147_GPIO_LED_WAN_INTERNET		11

#define AP147_GPIO_LED_LAN1		12
#define AP147_GPIO_LED_LAN2		13
#define AP147_GPIO_LED_LAN3		14
#define AP147_GPIO_LED_LAN4		15
#define AP147_GPIO_LED_USB		16
#define AP147_GPIO_LED_WPS		17

#define AP147_MAC0_OFFSET		0
#define AP147_MAC1_OFFSET		6
#define AP147_WMAC_CALDATA_OFFSET	0x1000

static struct gpio_led ap147_leds_gpio[] __initdata = {
/*	{
		.name		= "ap147:green:status",
		.gpio		= AP147_GPIO_LED_STATUS,
		.active_low	= 1,
	},
	{
		.name		= "ap147:green:wlan",
		.gpio		= AP147_GPIO_LED_WLAN,
		.active_low	= 1,
	}
*/
    {
		.name		= "lan_1",
		.gpio		= AP147_GPIO_LED_LAN1,
		.active_low	= 1,
	},
	{
		.name		= "lan_2",
		.gpio		= AP147_GPIO_LED_LAN2,
		.active_low	= 1,
	},
	{
		.name		= "lan_3",
		.gpio		= AP147_GPIO_LED_LAN3,
		.active_low	= 1,
	},
	{
		.name		= "lan_4",
		.gpio		= AP147_GPIO_LED_LAN4,
		.active_low	= 1,
	},

	{
		.name		= "wan_inet",
		.gpio		= AP147_GPIO_LED_WAN_INTERNET,
		.active_low	= 0,
	},
	{
		.name		= "wan_link",
		.gpio		= AP147_GPIO_LED_WAN,
		.active_low	= 0,
	},
	{
		.name		= "usb_1",
		.gpio		= AP147_GPIO_LED_USB,
		.active_low	= 1,
	},
    {
		.name		= "wps",
		.gpio		= AP147_GPIO_LED_WPS,
		.active_low	= 1,
	},
    {
		.name		= "status",
		.gpio		= AP147_GPIO_LED_STATUS,
		.active_low	= 1,
	},
	{
	    //this led is for wlan driver
		.name		= "wifi_2g",
		.gpio		= AP147_GPIO_LED_WLAN,
		.active_low	= 1,
	}
};

static struct gpio_keys_button ap147_gpio_keys[] __initdata = {
	{
		.desc		= "wps_reset",
		.type		= EV_KEY,
		.code		= KEY_WPS_BUTTON,
		.debounce_interval = AP147_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= AP147_GPIO_BTN_WPS_AND_RST,
		.active_low	= 1,
	},
	{
		.desc		= "wireless",
		.type		= EV_KEY,
		.code		= KEY_WLAN,
		.debounce_interval = AP147_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= AP147_GPIO_BTN_WIFI,
		.active_low	= 1,
	}

};

static void __init ap147_gpio_led_setup(void)
{

//	ath79_gpio_direction_select(AP147_GPIO_LED_WAN_INTERNET, true);
	ath79_gpio_direction_select(AP147_GPIO_LED_LAN1, true);
	ath79_gpio_direction_select(AP147_GPIO_LED_LAN2, true);
	ath79_gpio_direction_select(AP147_GPIO_LED_LAN3, true);
	ath79_gpio_direction_select(AP147_GPIO_LED_LAN4, true);

//	ath79_gpio_output_select(AP147_GPIO_LED_WAN_INTERNET,
//			QCA953X_GPIO_OUT_MUX_LED_LINK5);
#if 0
	ath79_gpio_output_select(AP147_GPIO_LED_LAN4,
			QCA953X_GPIO_OUT_MUX_LED_LINK1);
	ath79_gpio_output_select(AP147_GPIO_LED_LAN3,
			QCA953X_GPIO_OUT_MUX_LED_LINK2);
	ath79_gpio_output_select(AP147_GPIO_LED_LAN2,
			QCA953X_GPIO_OUT_MUX_LED_LINK3);
	ath79_gpio_output_select(AP147_GPIO_LED_LAN1,
			QCA953X_GPIO_OUT_MUX_LED_LINK4);
#endif
	ath79_register_leds_gpio(-1, ARRAY_SIZE(ap147_leds_gpio),
			ap147_leds_gpio);
	ath79_register_gpio_keys_polled(-1, AP147_KEYS_POLL_INTERVAL,
			ARRAY_SIZE(ap147_gpio_keys),
			ap147_gpio_keys);
}

static void __init ap147_setup(void)
{
    #if (CONFIG_ATH79_ART_FLASH_SIZE ==8)
        u8 *art = (u8 *) KSEG1ADDR(0x1f7f0000); //8M Flash art date address
    #elif (CONFIG_ATH79_ART_FLASH_SIZE == 4)
        u8 *art = (u8 *) KSEG1ADDR(0x1f3f0000); //4M Flash art date address
    #else 
        u8 *art = (u8 *) KSEG1ADDR(0x1fff0000); //16M Flash art date address
    #endif

	ath79_register_m25p80(NULL);

	ap147_gpio_led_setup();
	ath79_register_usb();
	ath79_register_pci();

	ath79_register_wmac(art + AP147_WMAC_CALDATA_OFFSET, NULL);

	ath79_register_mdio(0, 0x0);
	ath79_register_mdio(1, 0x0);

	ath79_init_mac(ath79_eth0_data.mac_addr, art + AP147_MAC0_OFFSET, 0);
	ath79_init_mac(ath79_eth1_data.mac_addr, art + AP147_MAC1_OFFSET, 0);

	/* WAN port */
	ath79_eth0_data.phy_if_mode = PHY_INTERFACE_MODE_MII;
	ath79_eth0_data.speed = SPEED_100;
	ath79_eth0_data.duplex = DUPLEX_FULL;
	ath79_eth0_data.phy_mask = BIT(4);
	ath79_register_eth(0);

	/* LAN ports */
	ath79_eth1_data.phy_if_mode = PHY_INTERFACE_MODE_GMII;
	ath79_eth1_data.speed = SPEED_1000;
	ath79_eth1_data.duplex = DUPLEX_FULL;
	ath79_switch_data.phy_poll_mask |= BIT(4);
	ath79_switch_data.phy4_mii_en = 1;
	ath79_register_eth(1);
}

MIPS_MACHINE(ATH79_MACH_AP147, "AP147", "Qualcomm Atheros AP147 reference board",
	     ap147_setup);
