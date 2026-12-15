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
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <osal/lib.h>
#include <rtk/rtusr/include/rtusr_util.h>
#include <rtdrv/rtdrv_netfilter.h>
#include <common/rt_type.h>
#include <hal/chipdef/chip.h>
#include <rtk/l2.h>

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
    rtdrv_rt_ledCfg_t rt_led_cfg;

    /* function body */
    SETSOCKOPT(RTDRV_RT_LED_INIT, &rt_led_cfg, rtdrv_rt_ledCfg_t, 1);

    return RT_ERR_OK;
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
    rtdrv_rt_ledCfg_t rt_led_cfg;

    /* parameter check */
    RT_PARAM_CHK((NULL == pBlinkRate), RT_ERR_NULL_POINTER);

    /* function body */
    osal_memcpy(&rt_led_cfg.group, &group, sizeof(rt_led_blinkGroup_t));
    GETSOCKOPT(RTDRV_RT_LED_BLINKRATE_GET, &rt_led_cfg, rtdrv_rt_ledCfg_t, 1);
    osal_memcpy(pBlinkRate, &rt_led_cfg.blinkRate, sizeof(rt_led_blink_rate_t));

    return RT_ERR_OK;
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
    rtdrv_rt_ledCfg_t rt_led_cfg;

    /* function body */
    osal_memcpy(&rt_led_cfg.group, &group, sizeof(rt_led_blinkGroup_t));
    osal_memcpy(&rt_led_cfg.blinkRate, &blinkRate, sizeof(rt_led_blink_rate_t));
    SETSOCKOPT(RTDRV_RT_LED_BLINKRATE_SET, &rt_led_cfg, rtdrv_rt_ledCfg_t, 1);

    return RT_ERR_OK;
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
    rtdrv_rt_ledCfg_t rt_led_cfg;

    /* parameter check */
    RT_PARAM_CHK((NULL == pMode), RT_ERR_NULL_POINTER);

    /* function body */
    osal_memcpy(&rt_led_cfg.ledIdx, &ledIdx, sizeof(uint32));
    GETSOCKOPT(RTDRV_RT_LED_MODEFORCE_GET, &rt_led_cfg, rtdrv_rt_ledCfg_t, 1);
    osal_memcpy(pMode, &rt_led_cfg.mode, sizeof(rt_led_force_mode_t));

    return RT_ERR_OK;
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
    rtdrv_rt_ledCfg_t rt_led_cfg;

    /* function body */
    osal_memcpy(&rt_led_cfg.ledIdx, &ledIdx, sizeof(uint32));
    osal_memcpy(&rt_led_cfg.mode, &mode, sizeof(rt_led_force_mode_t));
    SETSOCKOPT(RTDRV_RT_LED_MODEFORCE_SET, &rt_led_cfg, rtdrv_rt_ledCfg_t, 1);

    return RT_ERR_OK;
}   /* end of rt_led_modeForce_set */

