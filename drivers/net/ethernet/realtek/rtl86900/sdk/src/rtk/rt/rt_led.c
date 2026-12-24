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

/*
 * Include Files
 */
#include <common/rt_type.h>
#include <hal/chipdef/chip.h>
#include <rtk/led.h>
#include <rtk/init.h>
#include <rtk/default.h>
#include <dal/dal_mgmt.h>
#include <common/util/rt_util.h>
#include <hal/common/halctrl.h>
#include <rtk/rt/rt_led.h>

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
int32
rt_led_init(void)
{
    int32   ret;

    /* function body */
    if (NULL == RT_MAPPER->led_init)
        return RT_ERR_DRIVER_NOT_FOUND;
    RTK_API_LOCK();
    ret = RT_MAPPER->led_init();
    RTK_API_UNLOCK();
    return ret;
}   /* end of rt_led_init */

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
int32
rt_led_blinkRate_get(rt_led_blinkGroup_t group, rt_led_blink_rate_t *pBlinkRate)
{
    int32   ret;

    /* function body */
    if (NULL == RT_MAPPER->led_blinkRate_get)
        return RT_ERR_DRIVER_NOT_FOUND;
    RTK_API_LOCK();
    ret = RT_MAPPER->led_blinkRate_get(group, pBlinkRate);
    RTK_API_UNLOCK();
    return ret;
}   /* end of rt_led_blinkRate_get */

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
int32
rt_led_blinkRate_set(rt_led_blinkGroup_t group, rt_led_blink_rate_t blinkRate)
{
    int32   ret;

    /* function body */
    if (NULL == RT_MAPPER->led_blinkRate_set)
        return RT_ERR_DRIVER_NOT_FOUND;
    RTK_API_LOCK();
    ret = RT_MAPPER->led_blinkRate_set(group, blinkRate);
    RTK_API_UNLOCK();
    return ret;
}   /* end of rt_led_blinkRate_set */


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
int32
rt_led_modeForce_get(uint32 ledIdx, rt_led_force_mode_t *pMode)
{
    int32   ret;

    /* function body */
    if (NULL == RT_MAPPER->led_modeForce_get)
        return RT_ERR_DRIVER_NOT_FOUND;
    RTK_API_LOCK();
    ret = RT_MAPPER->led_modeForce_get(ledIdx, pMode);
    RTK_API_UNLOCK();
    return ret;
}   /* end of rt_led_modeForce_get */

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
int32
rt_led_modeForce_set(uint32 ledIdx, rt_led_force_mode_t mode)
{
    int32   ret;

    /* function body */
    if (NULL == RT_MAPPER->led_modeForce_set)
        return RT_ERR_DRIVER_NOT_FOUND;
    RTK_API_LOCK();
    ret = RT_MAPPER->led_modeForce_set(ledIdx, mode);
    RTK_API_UNLOCK();
    return ret;
}   /* end of rt_led_modeForce_set */

