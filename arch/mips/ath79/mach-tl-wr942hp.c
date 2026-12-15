
/*
 * TP-LINK TL-WR942HP reference board support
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


#define TL_WR942HP_GPIO_LED_WLAN_2G		16
#define TL_WR942HP_GPIO_LED_WPS              8

#define TL_WR942HP_GPIO_LED_WAN              7
#define TL_WR942HP_GPIO_LED_LAN1             4
#define TL_WR942HP_GPIO_LED_LAN2             22
#define TL_WR942HP_GPIO_LED_LAN3             5
#define TL_WR942HP_GPIO_LED_LAN4             6

#define TL_WR942HP_GPIO_BTN_WPS_AND_RST		1	
#define TL_WR942HP_GPIO_BTN_WIFI				2
#define TL_WR942HP_GPIO_BTN_RE				21

#define TL_WR942HP_KEYS_POLL_INTERVAL        20     /* msecs */
#define TL_WR942HP_KEYS_DEBOUNCE_INTERVAL    (3 * TL_WR942HP_KEYS_POLL_INTERVAL)

#define TL_WR942HP_MAC0_OFFSET               0
#define TL_WR942HP_MAC1_OFFSET               6
#define TL_WR942HP_WMAC_CALDATA_OFFSET       0x1000

static struct gpio_led tl_wr942hp_leds_gpio[] __initdata = {
	{
		.name		= "tl_wr942hp:green:wps",
		.gpio		= TL_WR942HP_GPIO_LED_WPS,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:wlan",
		.gpio		= TL_WR942HP_GPIO_LED_WLAN_2G,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:wan",
		.gpio		= TL_WR942HP_GPIO_LED_WAN,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:lan1",
		.gpio		= TL_WR942HP_GPIO_LED_LAN1,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:lan2",
		.gpio		= TL_WR942HP_GPIO_LED_LAN2,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:lan3",
		.gpio		= TL_WR942HP_GPIO_LED_LAN3,
		.active_low	= 1,
	},
	{
		.name		= "tl_wr942hp:green:lan4",
		.gpio		= TL_WR942HP_GPIO_LED_LAN4,
		.active_low	= 1,
	},
};

static struct gpio_keys_button tl_wr942hp_gpio_keys[] __initdata = {
	{
		.desc		= "wps_reset",
		.type		= EV_KEY,
		.code		= KEY_WPS_BUTTON,
		.debounce_interval = TL_WR942HP_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= TL_WR942HP_GPIO_BTN_WPS_AND_RST,
		.active_low	= 1,
	},
	{
		.desc		= "wireless",
		.type		= EV_KEY,
		.code		= KEY_WLAN,
		.debounce_interval = TL_WR942HP_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= TL_WR942HP_GPIO_BTN_WIFI,
		.active_low	= 1,
	},
	{
		.desc		= "RE",
		.type		= EV_KEY,
		.code		= KEY_RE,
		.debounce_interval = TL_WR942HP_KEYS_DEBOUNCE_INTERVAL,
		.gpio		= TL_WR942HP_GPIO_BTN_RE,
		.active_low	= 1,
	}
};

static void __init tl_wr942hp_gpio_led_setup(void)
{
	ath79_gpio_direction_select(TL_WR942HP_GPIO_LED_WAN, true);
	ath79_gpio_direction_select(TL_WR942HP_GPIO_LED_LAN1, true);
	ath79_gpio_direction_select(TL_WR942HP_GPIO_LED_LAN2, true);
	ath79_gpio_direction_select(TL_WR942HP_GPIO_LED_LAN3, true);
	ath79_gpio_direction_select(TL_WR942HP_GPIO_LED_LAN4, true);

	/* TODO: attach link status to GPIO
	ath79_gpio_output_select(TL_WR942HP_GPIO_LED_WAN,
			QCA956X_GPIO_OUT_MUX_LED_LINK5);
	ath79_gpio_output_select(TL_WR942HP_GPIO_LED_LAN1,
			QCA956X_GPIO_OUT_MUX_LED_LINK1);
	ath79_gpio_output_select(TL_WR942HP_GPIO_LED_LAN2,
			QCA956X_GPIO_OUT_MUX_LED_LINK2);
	ath79_gpio_output_select(TL_WR942HP_GPIO_LED_LAN3,
			QCA956X_GPIO_OUT_MUX_LED_LINK3);
	ath79_gpio_output_select(TL_WR942HP_GPIO_LED_LAN4,
			QCA956X_GPIO_OUT_MUX_LED_LINK4);
	*/

	ath79_register_leds_gpio(-1, ARRAY_SIZE(tl_wr942hp_leds_gpio),
			tl_wr942hp_leds_gpio);
	ath79_register_gpio_keys_polled(-1, TL_WR942HP_KEYS_POLL_INTERVAL,
			ARRAY_SIZE(tl_wr942hp_gpio_keys),
			tl_wr942hp_gpio_keys);
}

static void __init tl_wr942hp_setup(void)
{
	u8 *art = (u8 *) KSEG1ADDR(0x1fff0000);

	ath79_register_m25p80(NULL);

	tl_wr942hp_gpio_led_setup();

	ath79_register_usb();
	ath79_register_pci();

	ath79_register_wmac(art + TL_WR942HP_WMAC_CALDATA_OFFSET, NULL);
	
#ifdef CONFIG_ATHR_PHY_SWAP
	ath79_setup_qca956x_eth_cfg(QCA956X_ETH_CFG_SW_PHY_SWAP |
				   QCA956X_ETH_CFG_SW_PHY_ADDR_SWAP);
#endif

	ath79_register_mdio(0, 0x0);
	ath79_register_mdio(1, 0x0);

	ath79_init_mac(ath79_eth0_data.mac_addr, art + TL_WR942HP_MAC0_OFFSET, 0);
	ath79_init_mac(ath79_eth1_data.mac_addr, art + TL_WR942HP_MAC1_OFFSET, 0);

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

MIPS_MACHINE(ATH79_MACH_TL_WR942HP, "AP151", "TP-LINK TL-WR942HP",
	     tl_wr942hp_setup);