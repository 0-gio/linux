/******************************************************************************
**
** FILE NAME    : ifx_ppa_api_qos.c
** PROJECT      : UEIP
** MODULES      : PPA API (Routing/Bridging Acceleration APIs)
**
** DATE         : 11 DEC 2009
** AUTHOR       : Shao Guohua
** DESCRIPTION  : PPA Protocol Stack QOS API Implementation
** COPYRIGHT    : Copyright (c) 2006
**          Infineon Technologies AG
**          Am Campeon 1-12, 85579 Neubiberg, Germany
**
**   Any use of this software is subject to the conclusion of a respective
**   License agreement. Without such a License agreement no rights to the
**   software are granted
**
** HISTORY
** $Date        $Author            $Comment
** 11 DEC 2009  Shao Guohua        Initiate Version
*******************************************************************************/
#include <linux/autoconf.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/init.h>
#include <linux/slab.h>
#if defined(CONFIG_IFX_PPA_API_PROC)
#include <linux/proc_fs.h>
#endif
#include <linux/netdevice.h>
#include <linux/in.h>
#include <net/sock.h>
#include <net/ip_vs.h>
#include <asm/time.h>

/*
 *  PPA Specific Head File
 */
#include <net/ifx_ppa_api.h>
#include <net/ifx_ppa_ppe_hal.h>
#include "ifx_ppa_api_misc.h"
#include "ifx_ppa_api_netif.h"
#include "ifx_ppa_api_session.h"


#ifdef CONFIG_IFX_PPA_QOS
int32_t ifx_ppa_get_qnum( uint32_t portid, uint32_t flag)
{
    return ifx_ppa_drv_get_qnum(portid, flag);
}

uint32_t ppa_ioctl_get_qnum(unsigned int cmd, unsigned long arg, PPA_CMD_DATA * cmd_info)
{
    int res = IFX_FAILURE;
    
    ppa_memset(&cmd_info->qnum_info, 0, sizeof(cmd_info->qnum_info) );
    if ( copy_from_user( &cmd_info->qnum_info, (void *)arg, sizeof(cmd_info->qnum_info)) != 0 )
        return IFX_FAILURE;
    cmd_info->qnum_info.queue_num = ifx_ppa_drv_get_qnum(cmd_info->qnum_info.portid, cmd_info->qnum_info.flags);
    res = IFX_SUCCESS;
    if ( ppa_copy_to_user( (void *)arg, &cmd_info->qnum_info, sizeof(cmd_info->qnum_info)) != 0 )
        return IFX_FAILURE;

   return res;
}

#ifdef CONFIG_IFX_PPA_QOS_WFQ

int32_t ifx_ppa_set_wfq( uint32_t portid, uint32_t queueid, uint32_t weight_level, uint32_t flag )
{
    return ifx_ppa_drv_set_wfq( portid, queueid, weight_level, flag);
}

int32_t ifx_ppa_get_wfq( uint32_t portid, uint32_t queueid, uint32_t *weight_level, uint32_t flag)
{
    return ifx_ppa_drv_get_wfq( portid, queueid, weight_level,  flag);
}

int32_t ifx_ppa_reset_wfq( uint32_t portid, uint32_t queueid, uint32_t flag)
{
   return ifx_ppa_drv_reset_wfq(portid, queueid, flag);
}

int32_t ppa_enable_qos_wfq(uint32_t portid,  int32_t f_enable, uint32_t flag)
{
    int i;
    int max_queue = ifx_ppa_drv_get_qnum(portid, flag);

    if( max_queue <= 0 )
        return IFX_FAILURE;

    ifx_ppa_drv_control_wfq(portid, f_enable, flag);    

    for( i=0; i<max_queue; i++ )
           ifx_ppa_reset_wfq( portid, i, 0);

    return IFX_SUCCESS;
}

int32_t ppa_get_qos_wfq_status(uint32_t portid,  int32_t *f_enable, uint32_t flag)
{ 
    if( f_enable )
        *f_enable = ifx_ppa_drv_wfq_status(portid, flag);
    
    return IFX_SUCCESS;
}


uint32_t ppa_ioctl_set_wfq(unsigned int cmd, unsigned long arg, PPA_CMD_DATA * cmd_info)
{ /*note, arg is a pointer from ioctl, not normally pointer  */
    int32_t res;
    
    ppa_memset(&cmd_info->wfq_info, 0, sizeof(cmd_info->wfq_info) );

    if ( ppa_copy_from_user( &cmd_info->wfq_info, (void *)arg, sizeof(cmd_info->wfq_info)) != 0 )
        return IFX_FAILURE;
  
     res = ifx_ppa_set_wfq(cmd_info->wfq_info.portid, cmd_info->wfq_info.queueid, cmd_info->wfq_info.weight, cmd_info->wfq_info.flags);
     if ( res != IFX_SUCCESS )
    {
        dbg("ifx_ppa_set_wfq fail");
        res = IFX_FAILURE;
    }

     return res;
}

uint32_t ppa_ioctl_reset_wfq(unsigned int cmd, unsigned long arg, PPA_CMD_DATA * cmd_info)
{ /*note, arg is a pointer from ioctl, not normally pointer  */
    int res = IFX_FAILURE;
    
    ppa_memset(&cmd_info->wfq_info, 0, sizeof(cmd_info->wfq_info) );

    if ( ppa_copy_from_user( &cmd_info->wfq_info, (void *)arg, sizeof(cmd_info->wfq_info)) != 0 )
        return IFX_FAILURE;

    res = ifx_ppa_reset_wfq(cmd_info->wfq_info.portid, cmd_info->wfq_info.queueid, cmd_info->wfq_info.flags);
    if ( res != IFX_SUCCESS )
    {
        dbg("ifx_ppa_reset_wfq fail");
        res = IFX_FAILURE;
    }

    return res;   
}

uint32_t ppa_ioctl_get_wfq(unsigned int cmd, unsigned long arg, PPA_CMD_DATA * cmd_info)
{ /*note, arg is a pointer from ioctl, not normally pointer  */
    int res = IFX_FAILURE;
        
    ppa_memset(&cmd_info->wfq_info, 0, sizeof(cmd_info->wfq_info) );

    if ( ppa_copy_from_user( &cmd_info->wfq_info, (void *)arg, sizeof(cmd_info->wfq_info)) != 0 )
        return IFX_FAILURE;

    res = ifx_ppa_get_wfq(cmd_info->wfq_info.portid, cmd_info->wfq_info.queueid, &cmd_info->wfq_info.weight, cmd_info->wfq_info.flags);
    if ( res != IFX_SUCCESS )
    {
        dbg("ppa_ioctl_get_wfq fail");
        res = IFX_FAILURE;
    }

    if ( ppa_copy_to_user( (void *)arg, &cmd_info->wfq_info, sizeof(cmd_info->wfq_info)) != 0 )
        return IFX_FAILURE;

    return res;
}
#endif  //end of CONFIG_IFX_PPA_QOS_WFQ

#endif  //end of CONFIG_IFX_PPA_QOS


