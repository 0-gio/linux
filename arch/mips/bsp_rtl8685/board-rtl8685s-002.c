#include <linux/kconfig.h>
#include <linux/module.h>
#include <linux/kernel.h>

#include "led-generic.h"
#include "pushbutton.h"
#include "bspgpio.h"
#include <bspchip.h>

#define LOW_ACTIVE	1
#if LOW_ACTIVE

#define GPIO_SET(w, op)  do { \
	gpioConfig(w, GPIO_FUNC_OUTPUT); \
	if (LED_ON==op) gpioClear(w); \
	else gpioSet(w); \
} while (0);

#define GPIO_READ(w) (!gpioRead(w))
		
#else

#define GPIO_SET(w, op)  do { \
	gpioConfig(w, GPIO_FUNC_OUTPUT); \
	if (LED_ON==op) gpioSet(w); \
	else gpioClear(w); \
} while (0);

#define GPIO_READ(w) (gpioRead(w))

#endif

void PCIE_reset_pin(int *reset){	
  	*reset = GPIO_D_2;
	//*reset = GPIO_D_4;
}
EXPORT_SYMBOL(PCIE_reset_pin);

static void board_02_handle_set(int which, int op) {
	switch (which) {
	case LED_DSL:	
		GPIO_SET(GPIO_B_1, op);
		break;
#ifdef CONFIG_RTL8672_SW_USB_LED
	case LED_USB_0: 
		GPIO_SET(GPIO_B_0, op);
		break;
#endif
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	case LED_WPS_GREEN:
	case LED_WPS_YELLOW:
	    GPIO_SET(RTL8192CD_GPIO_4, op); 
#endif
	    break;
	
	default:
		led_handle_set(which, op);
	}
}
#include <linux/delay.h>
static __init void board_02_handle_init(void) {
	board_02_handle_set(LED_POWER_GREEN, LED_OFF);
	board_02_handle_set(LED_POWER_RED, LED_ON);
	board_02_handle_set(LED_DSL, LED_OFF);
	board_02_handle_set(LED_INTERNET_GREEN, LED_OFF);
	board_02_handle_set(LED_INTERNET_RED, LED_OFF);
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	board_02_handle_set(LED_WPS_GREEN, LED_OFF);
	board_02_handle_set(LED_WPS_RED, LED_OFF);
	board_02_handle_set(LED_WPS_YELLOW, LED_OFF);
#endif
#ifdef CONFIG_RTL8672_SW_USB_LED
	board_02_handle_set(LED_USB_0, LED_OFF);
#endif
};

static struct led_operations board_02_operation = {
	.name = "board_02",
	//.handle_init = board_02_handle_init,
	.handle_set = board_02_handle_set,
};


static void __init board_02_pb_init(void) {
};

static int board_02_pb_is_pushed(int which) {

	switch(which) {
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	case PB_WPS:
		return GPIO_READ(RTL8192CD_GPIO_7);
#endif		
	case PB_RESET:
		return GPIO_READ(GPIO_H_4);

	case PB_WIFISW:
		return GPIO_READ(GPIO_H_7);
	}
	return 0;
}

static struct pushbutton_operations board_02_pb_op = {
	//.handle_init = board_02_pb_init,
	.handle_is_pushed = board_02_pb_is_pushed,
};

static int __init board_02_led_init(void) {
	#ifndef CONFIG_JTAG_USABLE
	REG32(BSP_MISC_CR_BASE) &= ~(BSP_JTAG_SEL); // JTAG is mux with GPIO_D
	#endif

	REG32(BSP_PINMUX1) |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4)) ; // Enable 176p SWLED0-3, and LED4		
	
	board_02_handle_init();
	board_02_pb_init();
	led_register_operations(&board_02_operation);
	pb_register_operations(&board_02_pb_op);
	return 0;
}


static void __exit board_02_led_exit(void) {
}


arch_initcall(board_02_led_init);
//arch_initcall(board_02_led_exit);



MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("GPIO driver for Reload default");

