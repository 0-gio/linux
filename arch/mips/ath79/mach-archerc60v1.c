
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
#include "dev-eth.h"
#include "dev-gpio-buttons.h"
#include "dev-leds-gpio.h"
#include "dev-m25p80.h"
#include "dev-spi.h"
#include "dev-wmac.h"
#include "machtypes.h"
#include "pci.h"

#if defined(CONFIG_HARDVERION_ArcherC60euv1_2)
#define ARCHER_C60V1_GPIO_LED_LAN			17
#define ARCHER_C60V1_GPIO_LED_PWR			20
#define ARCHER_C60V1_GPIO_LED_WLAN_2G		19
#define ARCHER_C60V1_GPIO_LED_WLAN_5G		18
#define ARCHER_C60V1_GPIO_LED_WPS			14
#define ARCHER_C60V1_GPIO_LED_WAN_INET		16
#define ARCHER_C60V1_GPIO_LED_WAN_LINK		15

#define ARCHER_C60V1_GPIO_BTN_WIFI_AND_WPS	2
#define ARCHER_C60V1_GPIO_BTN_RESET			1
#else
#define ARCHER_C60V1_GPIO_LED_LAN			2
#define ARCHER_C60V1_GPIO_LED_PWR			16
#define ARCHER_C60V1_GPIO_LED_WLAN_2G		17
#define ARCHER_C60V1_GPIO_LED_WLAN_5G		18
#define ARCHER_C60V1_GPIO_LED_WPS			19
#define ARCHER_C60V1_GPIO_LED_WAN_INET		20
#define ARCHER_C60V1_GPIO_LED_WAN_LINK		22

#define ARCHER_C60V1_GPIO_BTN_WIFI_AND_WPS	1
#define ARCHER_C60V1_GPIO_BTN_RESET			21
#endif

#define ARCHER_C60V1_KEYS_POLL_INTERVAL        20     /* msecs */
#define ARCHER_C60V1_KEYS_DEBOUNCE_INTERVAL    (3 * ARCHER_C60V1_KEYS_POLL_INTERVAL)

#define AP151_MAC0_OFFSET               0
#define AP151_MAC1_OFFSET               6
#define AP151_WMAC_CALDATA_OFFSET       0x1000

static struct gpio_led archer_c60v1_leds_gpio[] __initdata = {
	
	/* WPS Led. */
    {
		.name		= "wps",
		.gpio		= ARCHER_C60V1_GPIO_LED_WPS,
		.active_low	= 1,
		.default_state = 0,
	},
	
	/* LAN Led. */
    {
		.name		= "lan",
		.gpio		= ARCHER_C60V1_GPIO_LED_LAN,
		.active_low	= 1,
		.default_state = 0,
	},

	/* WAN Led. */
	{
		.name		= "wan_inet",
		.gpio		= ARCHER_C60V1_GPIO_LED_WAN_INET,
		.active_low	= 1,
		.default_state = 0,
	},
	{
		.name		= "wan_link",
		.gpio		= ARCHER_C60V1_GPIO_LED_WAN_LINK,
		.active_low	= 1,
		.default_state = 0,
	},

	/* WLAN 2G Led. */
    {
		.name		= "wifi_2g",
		.gpio		= ARCHER_C60V1_GPIO_LED_WLAN_2G,
		.active_low	= 1,
		.default_state = 0,
	},
	
	/* Power/System Led. */
    {
		.name		= "status",
		.gpio		= ARCHER_C60V1_GPIO_LED_PWR,
		.active_low	= 1,
		.default_state = 1,
	},
	
	/* WLAN 5G Led. */
	{
		.name		= "wifi_5g",
		.gpio		= ARCHER_C60V1_GPIO_LED_WLAN_5G,
		.active_low	= 1,
		.default_state = 0,
	}
};

static struct gpio_keys_button archer_c60v1_gpio_keys[] __initdata = {
	{
		.desc		= "wifi_wps",
		.type		= EV_KEY,
		.code		= KEY_WLAN,
		.debounce_interval = ARCHER_C60V1_KEYS_POLL_INTERVAL,
		.gpio		= ARCHER_C60V1_GPIO_BTN_WIFI_AND_WPS,
		.active_low	= 1,
	},
	
	{
		.desc		= "reset",
		.type		= EV_KEY,
		.code		= KEY_WPS_BUTTON,
		.debounce_interval = ARCHER_C60V1_KEYS_POLL_INTERVAL,
		.gpio		= ARCHER_C60V1_GPIO_BTN_RESET,
		.active_low	= 1,
	}
	
};

static void __init archer_c60v1_gpio_led_setup(void)
{
	//ath79_gpio_direction_select(ARCHER_C60V1_GPIO_BTN_WIFI_AND_WPS, false);

	ath79_register_leds_gpio(-1, ARRAY_SIZE(archer_c60v1_leds_gpio),
			archer_c60v1_leds_gpio);

	ath79_register_gpio_keys_polled(-1, ARCHER_C60V1_KEYS_POLL_INTERVAL,
			ARRAY_SIZE(archer_c60v1_gpio_keys),
			archer_c60v1_gpio_keys);
}
static void __init archer_c60v1_setup(void)
{
	u8 *art = (u8 *) KSEG1ADDR(0x1f7f0000);

	ath79_register_m25p80(NULL);

	archer_c60v1_gpio_led_setup();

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
}

MIPS_MACHINE(ATH79_MACH_AP151, "AP151", "TP-LINK ARCHER_C60V1 reference board",
	     archer_c60v1_setup);