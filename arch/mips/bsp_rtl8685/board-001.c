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

#ifdef FWUPGRADE_LED
//jiunming, for telefonica, Recoverable Error during Firmware upgrade
extern unsigned char fwupgradeerrstate;
unsigned char flag_led_power_green;
unsigned char flag_led_power_red;
unsigned char flag_led_dsl;
unsigned char flag_led_internet_green;
unsigned char flag_led_internet_red;
unsigned char flag_led_wps_green;
unsigned char flag_led_wps_red;
unsigned char flag_led_wps_yellow;
#endif


void PCIE_reset_pin(int *reset){	
  	*reset = GPIO_D_4;
}
EXPORT_SYMBOL(PCIE_reset_pin);

extern void rtl819x_add_device_usb(void);

static void board_01_handle_set(int which, int op) {
	//printk("%s: led %d op %d\n", __FUNCTION__, which, op);

	switch (which) {
	case LED_DSL:	
		GPIO_SET(GPIO_D_0, op);
		break;
    case LED_INTERNET_GREEN:    
        GPIO_SET(GPIO_B_3, op);
        break;
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
    case LED_WPS_GREEN:
    case LED_WPS_YELLOW:
        GPIO_SET(RTL8192CD_GPIO_4, op);
        break; 
#endif    
#if 0	
	case LED_LAN0:
		GPIO_SET(GPIO_H_0, op);
		break;
	case LED_LAN1:
		GPIO_SET(GPIO_H_1, op);
		break;
	case LED_LAN2:
		GPIO_SET(GPIO_E_1, op);
		break;
	case LED_LAN3:
		GPIO_SET(GPIO_D_1, op);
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


static void __init board_01_pb_init(void) {
};

static int board_01_pb_is_pushed(int which) {

	switch(which) {
#if defined (CONFIG_RTL8192CD) || defined (CONFIG_RTL8192CD_MODULE)
	case PB_WPS:
		return GPIO_READ(RTL8192CD_GPIO_7);
#endif		
	case PB_RESET:
		return GPIO_READ(GPIO_H_7);

	case PB_WIFISW:
		return GPIO_READ(GPIO_H_4);

	}
	return 0;
}

static struct pushbutton_operations board_01_pb_op = {
	//.handle_init = board_01_pb_init,
	.handle_is_pushed = board_01_pb_is_pushed,
};

extern void rtk_add_led_gpio(int n_leds, struct gpio_led *p_leds);
static struct gpio_led rtl8685_leds_gpio[] = {
	{
		.name       = "rtl8685:green:usb",
		.default_trigger = "usb-host",
		.gpio       = GPIO_F_1,
		.active_low = 1,		
	}
};

static int __init board_01_led_init(void) {	
/*disable pcie1 as device just for 8685*/
	unsigned int bsp_ip_sel;
	#ifndef CONFIG_JTAG_USABLE
	REG32(BSP_MISC_CR_BASE) &= ~(BSP_JTAG_SEL); // JTAG is mux with GPIO_D
	#endif 	
	bsp_ip_sel = REG32(BSP_IP_SEL);
	if(bsp_ip_sel & BSP_EN_PCIE1DEV){
		REG32(BSP_IP_SEL) = bsp_ip_sel & ~(BSP_EN_PCIE1DEV);
		printk("%s-%d bsp_ip_sel:0x%x\n",__func__,__LINE__,REG32(BSP_IP_SEL));
	}
	#ifdef CONFIG_MTD_NAND
	//Note::bit 27, SWLED3 will affect nand flash read control
	//REG32(BSP_PINMUX1) |= ((1 << 29)|(1 << 5)) ; // Enable 176p SWLED0-3, and LED4			
	#else
	REG32(BSP_PINMUX1) |= ((1 << 26) | (1 << 27) | (1 << 28) | (1 << 29) | (1 << 5)) ; // Enable 176p SWLED0-3, and LED4		
	#endif
	
	board_01_handle_init();
	board_01_pb_init();	
	led_register_operations(&board_01_operation);
	pb_register_operations(&board_01_pb_op);
	//#ifdef CONFIG_ARCH_BUS_USB
    //    rtl819x_add_device_usb();
	//#endif
	#ifdef CONFIG_LEDS_GPIO
	rtk_add_led_gpio(ARRAY_SIZE(rtl8685_leds_gpio), &rtl8685_leds_gpio);
	#endif
	return 0;
}


static void __exit board_01_led_exit(void) {
}


arch_initcall(board_01_led_init);
//arch_initcall(board_01_led_exit);



MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("GPIO driver for Reload default");



