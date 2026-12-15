/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "emif.h"
#include "led.h"
#include "memory.h"
#include "virian.h"
#include "virian_mac.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"

#include "ar9344_soc.h"
#include "hw_reset.h"
#include "hw_clock.h"
#include "hw_gpio.h"


extern struct _urlader_config_     *urlader_config;

#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)        /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led(void) {

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR9344_GPIO_BASE));
    GPIO->CLEAR = (1<<18);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led1(void) {

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR9344_GPIO_BASE));
    GPIO->CLEAR = (1<<19);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR9344_GPIO_BASE));

    /* Switching regulator settings */
    ar7240_reg_wr_nf(0x18116c40, 0x633c8176); /* AR_PHY_PMU1 */
    ar7240_reg_wr_nf(0x18116c44, 0x10380000); /* AR_PHY_PMU2 */

    *(volatile unsigned int *)(AR9344_RESET_BASE + RESET_REQ_OFF) = ~(
            RST_RESET_I2S_RESET_MASK |
            /*--- RST_RESET_MBOX_RESET_MASK | ---*/
            RST_RESET_LUT_RESET_MASK |
            /*--- RST_RESET_USB_PHY_SUSPEND_OVERRIDE_MASK | ---*/
            /*--- RST_RESET_USB_PHY_RESET_MASK | ---*/
            /*--- RST_RESET_USB_HOST_RESET_MASK | ---*/
            /*--- RST_RESET_PCIE_RESET_MASK | ---*/
            /*--- RST_RESET_PCIE_PHY_RESET_MASK | ---*/
            RST_RESET_ETH_SWITCH_RESET_MASK |
            RST_RESET_GE0_MAC_RESET_MASK |
            /*--- RST_RESET_USB_PHY_ARESET_MASK | ---*/
            RST_RESET_ETH_SWITCH_ARESET_MASK |
            RST_RESET_GE1_MAC_RESET_MASK |
            /*--- RST_RESET_NANDF_RESET_MASK | ---*/
            /*--- RST_RESET_USB_PHY_PLL_PWD_EXT_MASK | ---*/
            RST_RESET_DDR_RESET_MASK |
            /*--- RST_RESET_UART1_RESET_MASK | ---*/
            /*--- RST_RESET_PCIEEP_RESET_MASK | ---*/
            RST_RESET_HOST_RESET_INT_MASK |
            RST_RESET_CPU_COLD_RESET_MASK |
            RST_RESET_CPU_NMI_MASK |
            RST_RESET_GE0_MDIO_RESET_MASK |
            RST_RESET_GE1_MDIO_RESET_MASK |
            RST_RESET_FULL_CHIP_RESET_MASK |
            RST_RESET_CHKSUM_ACC_RESET_MASK |
            /*--- RST_RESET_PCIEEP_RST_INT_MASK | ---*/
            RST_RESET_RTC_RESET_MASK |
            RST_RESET_EXTERNAL_RESET_MASK |
            RST_RESET_HDMA_RESET_MASK |
            RST_RESET_SLIC_RESET_MASK |
            RST_RESET_HOST_RESET_MASK
        );

#if defined(USE_40MHZ)
    *(volatile unsigned int *)(AR9344_PLL_BASE + SWITCH_CLOCK_SPARE_OFF) &= ~1;      /*--- set 40MHz Refclk ---*/
#endif

    GPIO->OE &= ~((1<<18)|(1<<19)|(1<<20)|(1<<21)|(1<<22));
    GPIO->SET   = (1<<18)|(1<<19)|(1<<20)|(1<<21)|(1<<22);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG)
unsigned int GetPLL_freq(void) {

    unsigned int value, nint, pll_div;

    value = ar7240_reg_rd(pll);

    nint = CPU_PLL_CONFIG_NINT_GET(value);
    pll_div = CPU_PLL_CONFIG_REFDIV_GET(value);

    if (pll_div)
#if defined(USE_40MHZ)
        return (MHZ(40) * nint)/pll_div;
#else
        return (MHZ(25) * nint)/pll_div;
#endif
    else
#if defined(USE_40MHZ)
        return (MHZ(40) * nint);
#else
        return (MHZ(25) * nint);
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int ahb_clk_source, value;
    unsigned int clock;

    value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);
    ahb_clk_source = CPU_DDR_CLOCK_CONTROL_AHBCLK_FROM_DDRPLL_GET(value);

    if (ahb_clk_source) {
        clock = GetPLL_freq(AR9344_CPU_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    } else {
        clock = GetPLL_freq(AR9344_DDR_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    unsigned int value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);

    if (CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value)) {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG) / CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value) + 1);
    } else {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG));
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz\n", "AR9341", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);

}
#endif /*--- #if defined(DEBUG) ---*/

