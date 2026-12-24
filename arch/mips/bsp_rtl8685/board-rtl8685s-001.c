#include <linux/kconfig.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/leds.h>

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
}
EXPORT_SYMBOL(PCIE_reset_pin);

#ifdef CONFIG_USE_PCIE_SLOT_1
void PCIE1_reset_pin(int *reset){
        *reset = GPIO_E_4;
}
EXPORT_SYMBOL(PCIE1_reset_pin);
#endif

static void board_01_handle_set(int which, int op) {
	//printk("%s: led %d op %d\n", __FUNCTION__, which, op);
	switch (which) {
	case LED_DSL:	
		GPIO_SET(GPIO_D_5, op);
		break;
	#if 0
	case LED_INTERNET_GREEN:	
		GPIO_SET(GPIO_D_4, op);
		break;
	#endif
#ifdef CONFIG_RTL8672_SW_USB_LED
	case LED_USB_0: 
		GPIO_SET(GPIO_E_5, op);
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
static __init void board_01_handle_init(void) {
	board_01_handle_set(LED_POWER_GREEN, LED_OFF);
	board_01_handle_set(LED_POWER_RED, LED_ON);
	board_01_handle_set(LED_DSL, LED_OFF);
	board_01_handle_set(LED_INTERNET_GREEN, LED_OFF);
	board_01_handle_set(LED_INTERNET_RED, LED_OFF);
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	board_01_handle_set(LED_WPS_GREEN, LED_OFF);
	board_01_handle_set(LED_WPS_RED, LED_OFF);
	board_01_handle_set(LED_WPS_YELLOW, LED_OFF);
#endif
#ifdef CONFIG_RTL8672_SW_USB_LED
	board_01_handle_set(LED_USB_1, LED_OFF);
	board_01_handle_set(LED_USB_0, LED_OFF);
#endif
};

static struct led_operations board_01_operation = {
	.name = "board_01",
	//.handle_init = board_01_handle_init,
	.handle_set = board_01_handle_set,
};


extern void rtk_add_led_gpio(int n_leds, struct gpio_led *p_leds);
static struct gpio_led rtl8685s_leds_gpio[] = {
	{
		.name       = "sys:green:usb",
		.default_trigger = "usb-host",
		.gpio       = GPIO_E_5,
		.active_low = 1,		
	},
	{
		.name       = "sys:green:internet",
		.default_trigger = "netdevgw",
		.gpio       = GPIO_D_4,
		.active_low = 1,		
	},
	{
		.name       = "sys:red:internet",
		//.default_trigger = "netdevgw",
		.gpio       = GPIO_D_0,
		.active_low = 1,		
	}
};

static void __init board_01_pb_init(void) {

	/* Use GPIO_H_4 */
	REG32(BSP_MISC_CR_BASE) &= ~(1<<12);
	
	/* Use GPIO_E_5 */
	REG32(BSP_MISC_CR_BASE) &= ~(1<<24);

	/* Use GPIO_D_5 */
	REG32(BSP_MISC_CR_BASE) |= (1<<26);

	/* Config GPIO_H_4 */
	gpioConfig(GPIO_H_4, GPIO_FUNC_INPUT);
	gpioSet(GPIO_H_4);
	
	
};

static int board_01_pb_is_pushed(int which) {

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

static struct pushbutton_operations board_01_pb_op = {
	//.handle_init = board_01_pb_init,
	.handle_is_pushed = board_01_pb_is_pushed,
};

static int __init board_01_led_init(void) {
	#ifndef CONFIG_JTAG_USABLE
	REG32(BSP_MISC_CR_BASE) &= ~(BSP_JTAG_SEL); // JTAG is mux with GPIO_D
	#endif
	
	/* Enable SWLED0-4 */
	REG32(BSP_PINMUX1) |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4)) ; 
	
	if(IS_RL6405)
	{
	#if !(defined(CONFIG_ATM_BONDING) || defined(CONFIG_PTM_BONDING))
		/* Consider the situation that the pin-strapped value must be refilled of non-bonding board*/
	
		unsigned int reg_val=0;
		
		printk("GPIO : Non-bonding board\n");
		
		reg_val = REG32(BSP_PIN_STATUS);
		reg_val &= ~((1<<24)|(1<<25));
		
		/* Use Old SPIC, set bit[9] = 0, and set bit[7] to inverse */
		reg_val &= ~(1<<9);
		reg_val ^= (1<<7);
				
		REG32(BSP_PIN_STATUS) = reg_val;		
	#endif		
	}
	
	board_01_handle_init();
	board_01_pb_init();
	led_register_operations(&board_01_operation);
	pb_register_operations(&board_01_pb_op);
	#ifdef CONFIG_LEDS_GPIO
	rtk_add_led_gpio(ARRAY_SIZE(rtl8685s_leds_gpio), &rtl8685s_leds_gpio);
	#endif
	return 0;
}


static void __exit board_01_led_exit(void) {
}


arch_initcall(board_01_led_init);
//arch_initcall(board_01_led_exit);



MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("GPIO driver for Reload default");



