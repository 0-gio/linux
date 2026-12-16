#include <linux/kconfig.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/gpio.h>
#include <rtk/led.h>
#include <rtk/init.h>

static int __init board_init(void) {
	rtk_led_config_t ledConfig;

	rtk_led_init();

	rtk_led_operation_set(LED_OP_PARALLEL);
	rtk_led_parallelEnable_set(1,ENABLED);

	memset(&ledConfig,0x0,sizeof(rtk_led_config_t));
	ledConfig.ledEnable[LED_CONFIG_SPD1000ACT] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD500ACT] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD100ACT] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD10ACT] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD1000] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD500] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD100] = ENABLED;
	ledConfig.ledEnable[LED_CONFIG_SPD10] = ENABLED;

	rtk_led_config_set(1,LED_TYPE_UTP1,&ledConfig);

	return 0;
}

static void __exit board_exit(void) {
}

int plat_get_gpio(const char *name, unsigned int *gpio, unsigned long *flags) {
	if (!strcmp(name,"button:reset")) {
		*gpio = 19;
		*flags = GPIOF_DIR_IN | GPIOF_ACTIVE_LOW;
		return 0;
	} else if (!strcmp(name,"led:power:green")) {
		*gpio = 41;
		*flags = GPIOF_ACTIVE_LOW;
		return 0;
	} else if (!strcmp(name,"led:internet:green")) {
		*gpio = 27;
		*flags = GPIOF_ACTIVE_LOW |  GPIOF_INIT_HIGH ;
		return 0;
	}

	return -1;
}

module_init(board_init);
module_exit(board_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("HW Board init");



