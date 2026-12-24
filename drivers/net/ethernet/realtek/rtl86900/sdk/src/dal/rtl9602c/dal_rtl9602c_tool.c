/*
 * Include Files
 */
#include <dal/rtl9602c/dal_rtl9602c.h>
#include <dal/rtl9602c/dal_rtl9602c_tool.h>

int32 dal_rtl9602c_tool_get_chipSubType(uint32 *chipSubType)
{
    /* parameter check */
    RT_PARAM_CHK((NULL == chipSubType), RT_ERR_NULL_POINTER);

    *chipSubType = 0x1c;

    return RT_ERR_OK;
}

int32 dal_rtl9602c_tool_get_patch_info(uint32 idx, uint32 *pData)
{
    int32 ret;

    /* parameter check */
    RT_PARAM_CHK((NULL == pData), RT_ERR_NULL_POINTER);

    *pData = 0;

    return RT_ERR_OK;
}

