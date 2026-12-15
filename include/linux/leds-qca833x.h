/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LEDS_QCA833X_H
#define _LEDS_QCA833X_H
#include <linux/leds.h>

#define QCA833X_LED_STATE_OFF 0
#define QCA833X_LED_STATE_ON 1

/*
 * QCA833X_MAX_LEDS is the maximum number of LEDs supported by the driver. Even
 * though the QCA833X has 15 LEDs, only 9 are supported by the driver. This is
 * caused by multiple factors:
 * 1.	While each LED from PHY 4 can be controlled separately from the other LEDs
 *		via the last 16 bits of the LED_CTRL0-2 registers, the first 16-bits of LED_CTRL0-2
 *		registers and 32 bits in LED_CTRL3 register are shared between the LEDs of PHY 0-3.
 *		This means that the driver can only set control rules for the LEDs of PHY 0-3 as a
 *		group. Via the LED_CTRL3 register, the driver can set a separate LED_PATTERN_EN for
 *		each LED of PHY 1-3 to enable the LEDs separately. Control rules set for LEDs of
 *		PHY 1-3 are applied to all LEDs of PHY 1-3. This was probably done to save space
 *		in the LED_CTRL registers.
 *
 * 2.	Control of the LEDs of PHY 0 is poorly documented. The datasheet does not state
 *		how to set LED_PATTERN_EN for PHY 0. If more LEDs are needed in the future, this
 *		is however the most likely candidate for additional LEDs since its LED_CTRL
 *		register control rules could simply be missing. It could be possible that Bits 2-7
 *		or Bits 26-31 of the LED_CTRL3 register are used to control the LEDs of PHY 0.
 *
 * 3.	The current driver, which can be found in the vendor module, only supports the control
 *		of the LEDs of PHY 1-3. These LEDs are controllable via the LED_PATTERN_EN found in the
 *		LED_CTRL3 register. Since we should not use more than 9 LEDs, no effort was made to
 *		support the LEDs of PHY 0 and PHY 4.
 *
 * LEDs of PHY 1-3 are controllable via LED-ID which is set in DT. The following IDs control
 * the following LEDs on a QCA8337 switch:
 *
 *		+----------------+-----+-----+------+
 *		| LED-ID (in DT) | PHY | LED | GPIO |
 *		+----------------+-----+-----+------+
 *		|       0        |  3  |  0  | B76  |
 *		|       1        |  2  |  0  | A85  |
 *		|       2        |  1  |  0  | B73  |
 *		|       3        |  3  |  1  | A86  |
 *		|       4        |  2  |  1  | B74  |
 *		|       5        |  1  |  1  | A83  |
 *		|       6        |  3  |  2  | B75  |
 *		|       7        |  2  |  2  | A84  |
 *		|       8        |  1  |  2  | B72  |
 *		+----------------+-----+-----+------+
 */
#define QCA833X_MAX_LEDS 9

struct qca833x_led {
	struct led_classdev cdev;
	int id;
};

struct qca833x_leds_platform_data {
	int num_leds;
	struct led_info *leds;
};

struct qca833x_led_api {
	int (*led_set)(int, int);
};

int register_qca833x_api(struct qca833x_led_api *api);
int unregister_qca833x_api(void);

#endif /* _LEDS_QCA833X_H*/
