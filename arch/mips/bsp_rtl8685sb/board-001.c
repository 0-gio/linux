#include <linux/kconfig.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/leds.h>

#include "led-generic.h"
#include "pushbutton.h"
#include "bspgpio.h"
#include <bspchip.h>

#define LOW_ACTIVE	1

static void GPIO_SET(int w, int op) {
	gpioConfig(w, GPIO_FUNC_OUTPUT);
	if (LED_ON==op) 
		gpioClear(w); 
	else 
		gpioSet(w);
}

static void GPIO_SET_HA(int w, int op) {
	gpioConfig(w, GPIO_FUNC_OUTPUT);
	if (LED_ON==op) 
		gpioSet(w); 
	else 
		gpioClear(w);
}

#if LOW_ACTIVE
#define GPIO_READ(w) (!gpioRead(w))	
#else
#define GPIO_READ(w) (gpioRead(w))
#endif


void PCIE_reset_pin(int *reset){	
  	*reset = GPIO_E_2;
}
EXPORT_SYMBOL(PCIE_reset_pin);

void PCIE1_reset_pin(int *reset){	
  	*reset = GPIO_E_3;
}
EXPORT_SYMBOL(PCIE1_reset_pin);

extern void rtl819x_add_device_usb(void);

static void board_01_handle_set(int which, int op) {
	//printk("%s: led %d op %d\n", __FUNCTION__, which, op);
	switch (which) {
	case LED_POWER_GREEN:
		GPIO_SET(GPIO_D_4,op);
		break;
	case LED_POWER_RED:
		GPIO_SET(GPIO_H_7,op);
		break;
	case LED_DSL:	
		GPIO_SET(GPIO_D_5, op);
		break;
	case LED_INTERNET_GREEN:	
		GPIO_SET(GPIO_D_0, op);
		break;
	case LED_INTERNET_RED:	
		GPIO_SET(GPIO_H_4, op);
		break;
	case LED_USB_0:
		GPIO_SET(GPIO_A_1, op);
		break;
	case LED_USB_1:
		GPIO_SET(GPIO_B_1, op);
		break;
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	case LED_WPS_RED:
	    GPIO_SET_HA(GPIO_D_3, op);
		break;
	case LED_WPS:		
		GPIO_SET(GPIO_D_2, op);
#endif
	    break;
#ifdef CONFIG_HIGH_ACTIVE_SWITCH_LED
	case LED_LAN0:
		GPIO_SET_HA(GPIO_B_3, op);
		break;
	case LED_LAN1:
		GPIO_SET_HA(GPIO_B_4, op);
		break;
	case LED_LAN2:
		GPIO_SET_HA(GPIO_B_5, op);
		break;
	case LED_LAN3:
		GPIO_SET_HA(GPIO_B_6, op);
		break;
	case LED_LAN4: // EWAN
		GPIO_SET_HA(GPIO_B_7, op);
		break;
#else
	case LED_LAN0:
		GPIO_SET(GPIO_B_3, op);
		break;
	case LED_LAN1:
		GPIO_SET(GPIO_B_4, op);
		break;
	case LED_LAN2:
		GPIO_SET(GPIO_B_5, op);
		break;
	case LED_LAN3:
		GPIO_SET(GPIO_B_6, op);
		break;
	case LED_LAN4: // EWAN
		GPIO_SET(GPIO_B_7, op);
		break;
#endif
	
	default:
		led_handle_set(which, op);
	}
}
#include <linux/delay.h>
static __init void board_01_handle_init(void) {
	board_01_handle_set(LED_POWER_GREEN, LED_OFF);
	board_01_handle_set(LED_POWER_RED, LED_ON);
	board_01_handle_set(LED_DSL, LED_OFF);
	board_01_handle_set(LED_INTERNET_GREEN, LED_OFF);
	board_01_handle_set(LED_INTERNET_RED, LED_OFF);
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	board_01_handle_set(LED_WPS, LED_OFF);
	board_01_handle_set(LED_WPS_RED, LED_OFF);	
#endif
#ifdef CONFIG_RTL8672_SW_USB_LED
	board_01_handle_set(LED_USB_0, LED_OFF);
#endif
};

static struct led_operations board_01_operation = {
	.name = "board_01",
	//.handle_init = board_01_handle_init,
	.handle_set = board_01_handle_set,
};


static void board_01_pb_init(void) {
};

static int board_01_pb_is_pushed(int which) {

	switch(which) {
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	case PB_WPS:
		return GPIO_READ(GPIO_F_3);
#endif		
	case PB_RESET:
		return GPIO_READ(GPIO_E_4);
	case PB_WIFISW:
		return GPIO_READ(GPIO_E_0);

	}
	return 0;
}

static struct pushbutton_operations board_01_pb_op = {
	//.handle_init = board_01_pb_init,
	.handle_is_pushed = board_01_pb_is_pushed,
};

extern void rtk_add_led_gpio(int n_leds, struct gpio_led *p_leds);
static struct gpio_led rtl8685g_leds_gpio[] = {
	{
		.name       = "rtl8685g:green:usb",
		.default_trigger = "usb-host",
		.gpio       = GPIO_B_1,
		.active_low = 1,		
	}
};

static int board_01_led_init(void) {	
#ifndef CONFIG_JTAG_USABLE
	REG32(BSP_MISC_CR_BASE) &= ~(BSP_JTAG_SEL); // JTAG is mux with GPIO_D
#endif

	/* Use GPIO_H_4 */
	REG32(BSP_MISC_CR_BASE) &= ~(1<<12);

	/* Use GPIO_E_5 */
	REG32(BSP_MISC_CR_BASE) &= ~(1<<24);

	/* Use GPIO_D_5 */
	REG32(BSP_MISC_CR_BASE) |= (1<<26);

	/* Use GPIO_F_3 */
	REG32(BSP_MISC_CR_BASE) &= (~(1<<31));

#ifndef CONFIG_HIGH_ACTIVE_SWITCH_LED
	REG32(BSP_PINMUX1) |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4));
#endif

	/* Use GPIO_E_4 */
	REG32(BSP_MISC_CR_BASE) &= (~(1<<27));
#ifndef CONFIG_REMOTE_ADSL_PHY/*Disable PCIE interface and slow down DRAM Freq. for Remote PHY */
	REG32(0xb8000600) |= (1<<6)|(1<<5);
#else
	REG32(0xb8000200) |= (1<<31);
	REG32(0xb8000200) &= (~(1<<30));
	REG32(0xb8000204) &= (~(1<<5));
#endif
	
	board_01_handle_init();
	board_01_pb_init();	
	led_register_operations(&board_01_operation);
	pb_register_operations(&board_01_pb_op);

#ifdef CONFIG_LEDS_GPIO
	rtk_add_led_gpio(ARRAY_SIZE(rtl8685g_leds_gpio), &rtl8685g_leds_gpio);
#endif

	return 0;
}


static void __exit board_01_led_exit(void) {
}


arch_initcall(board_01_led_init);
//arch_initcall(board_01_led_exit);



MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("GPIO driver for Reload default");



