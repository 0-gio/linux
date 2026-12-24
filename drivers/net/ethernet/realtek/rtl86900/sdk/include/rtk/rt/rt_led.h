/*
 * Copyright (C) 2018 Realtek Semiconductor Corp.
 * All Rights Reserved.
 *
 * This program is the proprietary software of Realtek Semiconductor
 * Corporation and/or its licensors, and only be used, duplicated,
 * modified or distributed under the authorized license from Realtek.
 *
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER
 * THIS LICENSE OR COPYRIGHT LAW IS PROHIBITED.
 *
 * $Revision: $
 * $Date: $
 *
 * Purpose : Definition of LED Global API
 *
 * Feature : The file have include the following module and sub-modules
 *           (1) LED parameter settings
 *
 */
#ifndef __RT_LED_H__
#define __RT_LED_H__

/*
 * Include Files
 */
#include <common/rt_type.h>
#include <hal/chipdef/chip.h>
#include <rtk/l2.h>

/*
 * Symbol Definition
 */
typedef enum rt_led_blinkGroup_e
{
    RT_LED_BLINK_GROUP_PORT=0,
    RT_LED_BLINK_GROUP_USB,
    RT_LED_BLINK_GROUP_SATA,
    RT_LED_BLINK_GROUP_FORCE_MODE,
    RT_LED_BLINK_GROUP_FORCE_MODE2,
    RT_LED_BLINK_GROUP_END
}rt_led_blinkGroup_t;

typedef enum rt_led_blink_rate_e
{
    RT_LED_BLINKRATE_32MS=0,
    RT_LED_BLINKRATE_64MS,
    RT_LED_BLINKRATE_128MS,
    RT_LED_BLINKRATE_256MS,
    RT_LED_BLINKRATE_512MS,
    RT_LED_BLINKRATE_1024MS,
    RT_LED_BLINKRATE_48MS,
    RT_LED_BLINKRATE_96MS,
    RT_LED_BLINKRATE_END,
}rt_led_blink_rate_t;

typedef enum rt_led_force_mode_e
{
    RT_LED_FORCE_BLINK = 0,
    RT_LED_FORCE_OFF,
    RT_LED_FORCE_ON,
    RT_LED_FORCE_BLINK_GROUP2,
    RT_LED_FORCE_END
}rt_led_force_mode_t;

/*
 * Function Declaration
 */

/* Module Name    : LED     */
/* Sub-module Name: LED parameter settings */

/* Function Name:
 *      rt_led_init
 * Description:
 *      Initialize LED module of the specified device.
 * Input:
 *      None
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK
 *      RT_ERR_FAILED
 * Note:
 *      Module must be initialized before using all of APIs in this module
 */
extern int32
rt_led_init(void);

/* Function Name:
 *      rt_led_blinkRate_get
 * Description:
 *      Get LED blinking rate at mode 0 to mode 3
 * Input:
 *      group      - led blinking group
 * Output:
 *      pBlinkRate - blinking rate.
 * Return:
 *      RT_ERR_OK           - OK
 *      RT_ERR_FAILED       - Failed
 *      RT_ERR_INPUT        - Invalid input parameters.
 * Note:
 *      There are 8 types of LED blinking rates at 32ms, 48ms, 64ms, 96ms, 128ms, 256ms, 512ms, and 1024ms.
 */
extern int32
rt_led_blinkRate_get(rt_led_blinkGroup_t group, rt_led_blink_rate_t *pBlinkRate);

/* Function Name:
 *      rt_led_blinkRate_set
 * Description:
 *      Set LED blinking rate
 * Input:
 *      group      - led blinking group
 *      blinkRate  - blinking rate.
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK           - OK
 *      RT_ERR_FAILED       - Failed
 *      RT_ERR_INPUT        - Invalid input parameters.
 * Note:
 *      There are 8 types of LED blinking rates at 32ms, 48ms, 64ms, 96ms, 128ms, 256ms, 512ms, and 1024ms.
 */
extern int32
rt_led_blinkRate_set(rt_led_blinkGroup_t group, rt_led_blink_rate_t blinkRate);


/* Function Name:
 *      rt_led_modeForce_get
 * Description:
 *      Get Led group to congiuration force mode
 * Input:
 *      ledIdx - LED index id.
 * Output:
 *      pMode  - LED force mode.
 * Return:
 *      RT_ERR_OK           - OK
 *      RT_ERR_FAILED       - Failed
 *      RT_ERR_INPUT        - Invalid input parameters.
 * Note:
 *      The API can get forced Led group mode.
 *      The force modes that can be set are as following:
 *      - LED_FORCE_BLINK,
 *      - LED_FORCE_OFF,
 *      - LED_FORCE_ON.
 *      For LED_OP_SERIAL the max led index is 31
 *      For LED_OP_PARALLEL the max led index is 16
 */
extern int32
rt_led_modeForce_get(uint32 ledIdx, rt_led_force_mode_t *pMode);

/* Function Name:
 *      rt_led_modeForce_set
 * Description:
 *      Set Led group to congiuration force mode
 * Input:
 *      ledIdx - LED index id.
 *      mode  - LED force mode.
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK           - OK
 *      RT_ERR_FAILED       - Failed
 *      RT_ERR_INPUT        - Invalid input parameters.
 * Note:
 *      The API can get forced Led group mode.
 *      The force modes that can be set are as following:
 *      - LED_FORCE_BLINK,
 *      - LED_FORCE_OFF,
 *      - LED_FORCE_ON.
 *      For LED_OP_SERIAL the max led index is 31
 *      For LED_OP_PARALLEL the max led index is 16
 */
extern int32
rt_led_modeForce_set(uint32 ledIdx, rt_led_force_mode_t mode);

#endif