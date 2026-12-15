
/*
 * Atheros AP152 reference board support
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
#include <linux/delay.h>
#include <asm/mach-ath79/956x.h>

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

#define AP152_GPIO_LED_WLAN             12
#define AP152_GPIO_LED_WPS              13
#define AP152_GPIO_LED_STATUS           13

#define AP152_GPIO_LED_WAN              4
#define AP152_GPIO_LED_LAN1             16
#define AP152_GPIO_LED_LAN2             15
#define AP152_GPIO_LED_LAN3             14
#define AP152_GPIO_LED_LAN4             11

#define AP152_GPIO_LED_USB0		7
#define AP152_GPIO_LED_USB1		8

#define AP152_GPIO_BTN_RESET            2
#define AP152_GPIO_BTN_WPS              1
#define AP152_KEYS_POLL_INTERVAL        20     /* msecs */
#define AP152_KEYS_DEBOUNCE_INTERVAL    (3 * AP152_KEYS_POLL_INTERVAL)

#define AP152_MAC0_OFFSET               0
#define AP152_MAC1_OFFSET               6
#define AP152_WMAC_CALDATA_OFFSET       0x1000

#define AP152_GPIO_MDC			3
#define AP152_GPIO_MDIO			4

static const char *ap200v1_part_probes[] = {
	"cmdlinepart",
	NULL,
};

static struct flash_platform_data ap200v1_flash_data = {
	.part_probes	= ap200v1_part_probes,
	.nr_parts       = 1,
};

// GPIO2  LAN1 LED,              	    output, negative logic
// GPIO5  WPS(JumpStart) LED,   output, negative logic
// GPIO6  WPS(JumpStart) LED,   output, negative logic
// GPIO17 Power/Status LED,      output, negative logic
// GPIO19 WIFI 2.4GHz LED,       output, negative logic
// GPIO20 WIFI 5GHz LED,          output, negative logic

static struct gpio_led ap152_leds_gpio[] __initdata = {
	{
		.name		= "wps",
		.gpio		= 5,
		.active_low	= 1,
	},
	{
		.name		= "wps1",
		.gpio		= 6,
		.active_low	= 1,
	},	
	{
		.name		= "status",
		.gpio		= 17,
		.active_low	= 1,
	},
    {
        .name       = "lan_1",
        .gpio       = 2,
        .active_low = 1,
    },
    {
        .name       = "wifi_2g",
        .gpio       = 19,
        .active_low = 1,
    },
    {
        .name       = "wifi_5g",
        .gpio       = 20,
        .active_low = 1,
    },    
};

// GPIO2  WPS(JumpStart) Button, input,  negative logic
// GPIO5  WIFI Button,           input,  negative logic
// GPIO5  WIFI Button,           input,  negative logic

static struct gpio_keys_button ap152_gpio_keys[] __initdata = {
        {
                .desc           = "wps",
                .type           = EV_KEY,
                .code           = KEY_WPS_BUTTON,
                .debounce_interval = AP152_KEYS_DEBOUNCE_INTERVAL,
                .gpio           = 14,
                .active_low     = 1,
        },
        {
                .desc           = "reset",
                .type           = EV_KEY,
                .code           = KEY_RESTART,
                .debounce_interval = AP152_KEYS_DEBOUNCE_INTERVAL,
                .gpio           = 15,
                .active_low     = 1,
        },        
        {
                .desc           = "led",
                .type           = EV_KEY,
                .code           = KEY_LED_ONOFF,
                .debounce_interval = AP152_KEYS_DEBOUNCE_INTERVAL,
                .gpio           = 16,
                .active_low     = 1,
        },
};


static struct ar8327_pad_cfg ap152_ar8337_pad0_cfg = {
	.mode = AR8327_PAD_MAC_SGMII,
	.sgmii_txclk_phase_sel = AR8327_SGMII_CLK_PHASE_RISE,
	.sgmii_rxclk_phase_sel = AR8327_SGMII_CLK_PHASE_FALL,
};

static struct ar8327_platform_data ap152_ar8337_data = {
	.pad0_cfg = &ap152_ar8337_pad0_cfg,
	.cpuport_cfg = {
		.force_link = 1,
		.speed = AR8327_PORT_SPEED_1000,
		.duplex = 1,
		.txpause = 1,
		.rxpause = 1,
	},
};

static struct mdio_board_info ap152_mdio0_info[] = {
	{
		.bus_id = "ag71xx-mdio.0",
		.phy_addr = 4,
		.platform_data = &ap152_ar8337_data,
	},
};

#define SGMII_LINK_WAR_MAX_TRY (10)

#if 0
#define ath_reg_rmw_clear(_reg, _mask) do {			\
	__raw_writel((__raw_readl((_reg)) & ~(_mask)), (_reg));	\
	__raw_readl((_reg));					\
} while(0)

#define ath_reg_rmw_set(_reg, _mask)	do {			\
	__raw_writel((ath_reg_rd((_reg)) | (_mask)), (_reg));	\
	__raw_readl((_reg));					\
} while(0)

#define ath_reg_rd(_phys)	__raw_readl(_phys)

#define ath_reg_wr(_phys, _val) do {	\
	__raw_writel(_val, _phys);	\
	__raw_readl(_phys);		\
} while(0)

#define athr_reg_rd(_phys)	__raw_readl(_phys)

#define athr_reg_rmw_set(_reg, _mask)	do {			\
	__raw_writel((ath_reg_rd((_reg)) | (_mask)), (_reg));	\
	__raw_readl((_reg));					\
} while(0)
#endif
typedef unsigned int ath_reg_t;

#define ath_reg_rd(_phys)	(*(volatile ath_reg_t *)KSEG1ADDR(_phys))

#define ath_reg_wr_nf(_phys, _val) \
	((*(volatile ath_reg_t *)KSEG1ADDR(_phys)) = (_val))

#define ath_reg_wr(_phys, _val) do {	\
	ath_reg_wr_nf(_phys, _val);	\
	ath_reg_rd(_phys);		\
} while(0)

#define ath_reg_rmw_set(_reg, _mask)	do {			\
	ath_reg_wr((_reg), (ath_reg_rd((_reg)) | (_mask)));	\
	ath_reg_rd((_reg));					\
} while(0)

#define ath_reg_rmw_clear(_reg, _mask) do {			\
	ath_reg_wr((_reg), (ath_reg_rd((_reg)) & ~(_mask)));	\
	ath_reg_rd((_reg));					\
} while(0)


void athrs_sgmii_res_cal(void)
{
	unsigned int read_data;
	unsigned int reversed_sgmii_value;
	unsigned int i=0;
	unsigned int vco_fast,vco_slow;
	unsigned int startValue=0, endValue=0;
	void __iomem *base = (unsigned long *)0xb8050000;
	
	ath_reg_wr(ETH_SGMII_SERDES_ADDRESS,
			ETH_SGMII_SERDES_EN_LOCK_DETECT_MASK |
			ETH_SGMII_SERDES_EN_PLL_MASK);

	read_data = ath_reg_rd(SGMII_SERDES_ADDRESS);

	vco_fast = SGMII_SERDES_VCO_FAST_GET(read_data);
	vco_slow = SGMII_SERDES_VCO_SLOW_GET(read_data);
	/* set resistor Calibration from 0000 -> 1111 */
	for (i=0; i < 0x10; i++)
	{
		read_data = (ath_reg_rd(SGMII_SERDES_ADDRESS) &
					~SGMII_SERDES_RES_CALIBRATION_MASK) |
				SGMII_SERDES_RES_CALIBRATION_SET(i);	
		ath_reg_wr(SGMII_SERDES_ADDRESS, read_data);

		udelay(50);

		read_data = ath_reg_rd(SGMII_SERDES_ADDRESS);
		if ((vco_fast != SGMII_SERDES_VCO_FAST_GET(read_data)) ||
			(vco_slow != SGMII_SERDES_VCO_SLOW_GET(read_data)) ){
			if (startValue == 0){
				startValue=endValue=i;
			}else{
				endValue=i;
			}
		}
		vco_fast = SGMII_SERDES_VCO_FAST_GET(read_data);
		vco_slow = SGMII_SERDES_VCO_SLOW_GET(read_data);		
	}
	
	if (startValue == 0){
		/* No boundary found, use middle value for resistor calibration value */
		reversed_sgmii_value = 0x7;
	}else{
		/* get resistor calibration from the middle of boundary */
		reversed_sgmii_value = (startValue + endValue)/2; 
	}

	read_data = (ath_reg_rd(SGMII_SERDES_ADDRESS) &
				~SGMII_SERDES_RES_CALIBRATION_MASK) |
			SGMII_SERDES_RES_CALIBRATION_SET(reversed_sgmii_value);

	ath_reg_wr(SGMII_SERDES_ADDRESS, read_data);


	ath_reg_wr(ETH_SGMII_SERDES_ADDRESS,
			ETH_SGMII_SERDES_EN_LOCK_DETECT_MASK |
			/*ETH_SGMII_SERDES_PLL_REFCLK_SEL_MASK |*/
			ETH_SGMII_SERDES_EN_PLL_MASK);

	ath_reg_rmw_set(SGMII_SERDES_ADDRESS,
			SGMII_SERDES_CDR_BW_SET(3) |
			SGMII_SERDES_TX_DR_CTRL_SET(1) |
			SGMII_SERDES_PLL_BW_SET(1) |
			SGMII_SERDES_EN_SIGNAL_DETECT_SET(1) |
			SGMII_SERDES_FIBER_SDO_SET(1) |
			SGMII_SERDES_VCO_REG_SET(3));

	base = (unsigned long *)0xb8060000;
	
	ath_reg_rmw_clear(RST_RESET_ADDRESS, RST_RESET_ETH_SGMII_ARESET_MASK);
	udelay(25);
	ath_reg_rmw_clear(RST_RESET_ADDRESS, RST_RESET_ETH_SGMII_RESET_MASK);

	base = (unsigned long *)0xb8050000;

	while (!(ath_reg_rd(SGMII_SERDES_ADDRESS) & SGMII_SERDES_LOCK_DETECT_STATUS_MASK));
}


void athrs_sgmii_set_up(void)
{
	void __iomem *base;
	
	uint32_t status = 0, count = 0;

#if 0
	printk("[%s:%d]\n", __FUNCTION__, __LINE__);
	base = ioremap(AR71XX_GE0_BASE, AR71XX_GE0_SIZE);
	__raw_writel(0x3f,base);
	iounmap(base);	
	printk("[%s:%d]\n", __FUNCTION__, __LINE__);

	base = ioremap(AR71XX_MII_BASE, AR71XX_MII_SIZE);
	__raw_writel(0x3c041,base);
	iounmap(base);	
#endif

	ath_reg_wr(AR71XX_GE0_BASE, 0x3f);
	udelay(10);
	ath_reg_wr(AR71XX_MII_BASE, 0x3c041);

	base = (unsigned long *)0x0;
	ath_reg_wr(SGMII_CONFIG_ADDRESS, SGMII_CONFIG_MODE_CTRL_SET(2));

	ath_reg_wr(MR_AN_CONTROL_ADDRESS, MR_AN_CONTROL_AN_ENABLE_SET(1) |
			MR_AN_CONTROL_PHY_RESET_SET(1));
	
	/*
	 * SGMII reset sequence suggested by systems team.
	 */
	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_RX_CLK_N_RESET);

	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_HW_RX_125M_N_SET(1));

	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_HW_RX_125M_N_SET(1) |
			SGMII_RESET_RX_125M_N_SET(1));

	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_HW_RX_125M_N_SET(1) |
			SGMII_RESET_TX_125M_N_SET(1) |
			SGMII_RESET_RX_125M_N_SET(1));

	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_HW_RX_125M_N_SET(1) |
			SGMII_RESET_TX_125M_N_SET(1) |
			SGMII_RESET_RX_125M_N_SET(1) |
			SGMII_RESET_RX_CLK_N_SET(1));

	ath_reg_wr(SGMII_RESET_ADDRESS, SGMII_RESET_HW_RX_125M_N_SET(1) |
			SGMII_RESET_TX_125M_N_SET(1) |
			SGMII_RESET_RX_125M_N_SET(1) |
			SGMII_RESET_RX_CLK_N_SET(1) |
			SGMII_RESET_TX_CLK_N_SET(1));

	ath_reg_rmw_clear(MR_AN_CONTROL_ADDRESS, MR_AN_CONTROL_PHY_RESET_SET(1));
	/*
	 * WAR::Across resets SGMII link status goes to weird
	 * state.
	 * if 0xb8070058 (SGMII_DEBUG register) reads other then 0x1f or 0x10
	 * for sure we are in bad  state.
	 * Issue a PHY reset in MR_AN_CONTROL_ADDRESS to keep going.
	 */
	status = (ath_reg_rd(SGMII_DEBUG_ADDRESS) & 0xff);
	while (!(status == 0xf || status == 0x10)) {

		ath_reg_rmw_set(MR_AN_CONTROL_ADDRESS, MR_AN_CONTROL_PHY_RESET_SET(1));
		udelay(100);
		ath_reg_rmw_clear(MR_AN_CONTROL_ADDRESS, MR_AN_CONTROL_PHY_RESET_SET(1));
		if (count++ == SGMII_LINK_WAR_MAX_TRY) {
			printk ("Max resets limit reached exiting...\n");
			break;
		}
		status = (ath_reg_rd(SGMII_DEBUG_ADDRESS) & 0xff);
	}

}

void ath_gmac_mii_setup(void)
{
	unsigned int mgmt_cfg_val;
	ath_reg_wr(SWITCH_CLOCK_SPARE_ADDRESS, 0xc5200);

	mgmt_cfg_val = 7;
	ath_reg_wr(ETH_CFG_ADDRESS, ETH_CFG_ETH_RXDV_DELAY_SET(3) |
				ETH_CFG_ETH_RXD_DELAY_SET(3)|
				ETH_CFG_RGMII_GE0_SET(1) |
				ETH_CFG_GE0_SGMII_SET(1) );
	ath_reg_wr(ETH_XMII_ADDRESS, ETH_XMII_TX_INVERT_SET(1) |
            			     ETH_XMII_RX_DELAY_SET(2)  |
            			     ETH_XMII_TX_DELAY_SET(1)  |
				     ETH_XMII_GIGE_SET(1));
	udelay(1000);
	ath_reg_wr(ATH_MAC_MII_MGMT_CFG, mgmt_cfg_val | (1 << 31));
	ath_reg_wr(ATH_MAC_MII_MGMT_CFG, mgmt_cfg_val);
}
void ath_gmac_hw_start(void)
{	
	ath_reg_wr(ATH_MAC_CFG2, (ATH_MAC_CFG2_PAD_CRC_EN |
					ATH_MAC_CFG2_LEN_CHECK | ATH_MAC_CFG2_IF_10_100));
	ath_reg_wr(ATH_MAC_FIFO_CFG_0, 0x1f00);
	ath_reg_wr(ATH_MAC_FIFO_CFG_1, 0x10ffff);
	ath_reg_wr(ATH_MAC_FIFO_CFG_2, 0xAAA0555);
	ath_reg_wr(ATH_MAC_FIFO_CFG_4, 0x3ffff);
	ath_reg_wr(ATH_MAC_FIFO_CFG_5, 0x7eccf);
	ath_reg_wr(ATH_MAC_FIFO_CFG_3, 0x1f00140);
}
void ath_gmac_enet_initialize(void)
{
	unsigned int mask;	
	athrs_sgmii_res_cal();
	
	ath_reg_rmw_set(RST_RESET_ADDRESS,  RST_RESET_ETH_SGMII_ARESET_SET(1));
	udelay(1000 * 100);
	ath_reg_rmw_clear(RST_RESET_ADDRESS, RST_RESET_ETH_SGMII_ARESET_SET(1));
	udelay(100);
	mask =	RST_RESET_ETH_SGMII_RESET_SET(1) | RST_RESET_ETH_SGMII_ARESET_SET(1) | RST_RESET_EXTERNAL_RESET_SET(1) | 
				RST_RESET_ETH_SWITCH_ANALOG_RESET_SET(1) | RST_RESET_ETH_SWITCH_RESET_SET(1);
	ath_reg_rmw_set(RST_RESET_ADDRESS, mask);
	udelay(1000 * 100);
	mask =	RST_RESET_ETH_SGMII_RESET_SET(1) | RST_RESET_ETH_SGMII_ARESET_SET(1)  | RST_RESET_EXTERNAL_RESET_SET(1);
	ath_reg_rmw_clear(RST_RESET_ADDRESS, mask);
	udelay(1000 * 100);
	ath_reg_rmw_set(ATH_MAC_CFG1, ATH_MAC_CFG1_SOFT_RST| ATH_MAC_CFG1_RX_RST | ATH_MAC_CFG1_TX_RST);
	mask = (ATH_RESET_GE0_MAC | ATH_RESET_GE1_MAC);
	mask = mask | ATH_RESET_GE0_MDIO | ATH_RESET_GE1_MDIO;
	ath_reg_rmw_set(RST_RESET_ADDRESS, mask);
	udelay(1000 * 100);
	ath_reg_rmw_clear(RST_RESET_ADDRESS, mask);
	udelay(1000 * 100);
	udelay(10 * 1000);
	
	ath_gmac_mii_setup();
	
	athrs_sgmii_set_up();
	
	ath_gmac_hw_start();
}

static void __init ap152_mdio_setup(void)
{
	/* ap200v1 use its own software mdc/mdio implementation */
	//ath79_gpio_output_select(AP152_GPIO_MDC, QCA956X_GPIO_OUT_MUX_GE0_MDC);
	//ath79_gpio_output_select(AP152_GPIO_MDIO, QCA956X_GPIO_OUT_MUX_GE0_MDO);
	unsigned int rddata;

	//athrs_sgmii_set_up();
	//athrs_sgmii_res_cal();
	ath_gmac_enet_initialize();
	
	ath79_gpio_output_select(AP152_GPIO_MDC, QCA956X_GPIO_OUT_MUX_GE0_MDC);
	ath79_gpio_output_select(AP152_GPIO_MDIO, QCA956X_GPIO_OUT_MUX_GE0_MDO);

	/*
	 * GPIO 4 as MDI
	 */
	rddata = ath_reg_rd(GPIO_IN_ENABLE3_ADDRESS)&
			 ~GPIO_IN_ENABLE3_MII_GE0_MDI_MASK;
	rddata |= GPIO_IN_ENABLE3_MII_GE0_MDI_SET(4);/*??????GPIO??number*/
	ath_reg_wr(GPIO_IN_ENABLE3_ADDRESS, rddata);
	/*
	 * GPIO 4 as MDO
	 */
	rddata = ath_reg_rd(GPIO_OUT_FUNCTION1_ADDRESS) &
			 ~ (GPIO_OUT_FUNCTION1_ENABLE_GPIO_4_MASK);
	rddata |= (GPIO_OUT_FUNCTION1_ENABLE_GPIO_4_SET(0x20));/*??????32?????MDO????*/
	ath_reg_wr(GPIO_OUT_FUNCTION1_ADDRESS, rddata);

	/*
	 * GPIO 3 as MDC
	 */
	rddata = ath_reg_rd(GPIO_OE_ADDRESS);
	rddata &= ~(1<<3);
	ath_reg_wr(GPIO_OE_ADDRESS, rddata);

	rddata = ath_reg_rd(GPIO_OUT_FUNCTION0_ADDRESS) &
		   ~ (GPIO_OUT_FUNCTION0_ENABLE_GPIO_3_MASK);
	rddata |= GPIO_OUT_FUNCTION0_ENABLE_GPIO_3_SET(0x21);/*??????33?????MDO????*/
	ath_reg_wr(GPIO_OUT_FUNCTION0_ADDRESS, rddata);

	/*ath_reg_wr(0xb8040000,0xdf75e4);*/
	ath79_register_mdio(0, 0x0);
}

static void __init ap152_setup(void)
{
	u8 *art = (u8 *) KSEG1ADDR(0x1fff0000);

	ath79_register_m25p80(&ap200v1_flash_data);

	ath79_register_leds_gpio(-1, ARRAY_SIZE(ap152_leds_gpio),
			ap152_leds_gpio);
        ath79_register_gpio_keys_polled(-1, AP152_KEYS_POLL_INTERVAL,
                                        ARRAY_SIZE(ap152_gpio_keys),
                                        ap152_gpio_keys);
#if 0
	ath79_register_usb();
#endif
	ap152_mdio_setup();

	mdiobus_register_board_info(ap152_mdio0_info,
				    ARRAY_SIZE(ap152_mdio0_info));

	ath79_register_wmac(art + AP152_WMAC_CALDATA_OFFSET, NULL);
	ath79_register_pci();

	/* GMAC0 is connected to an AR8337 switch */
	ath79_init_mac(ath79_eth0_data.mac_addr, art + AP152_MAC0_OFFSET, 0);
	ath79_eth0_data.phy_if_mode = PHY_INTERFACE_MODE_SGMII;
	ath79_eth0_data.speed = SPEED_1000;
	ath79_eth0_data.duplex = DUPLEX_FULL;
	ath79_eth0_data.phy_mask = BIT(4);
	ath79_eth0_data.force_link = 0;
	ath79_eth0_data.mii_bus_dev = &ath79_mdio0_device.dev;
	ath79_eth0_pll_data.pll_1000 = 0x06000000;
	ath79_register_eth(0);
}

MIPS_MACHINE(ATH79_MACH_AP152, "AP152", "Qualcomm Atheros AP152 reference board",
	     ap152_setup);
