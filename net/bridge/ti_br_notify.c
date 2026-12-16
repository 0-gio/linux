/*
 *
 * ti_br_notify.c
 * Description:
 * TI unmanaged bridge implementation
 *
 * Copyright (C) 2009 Texas Instruments Incorporated - http://www.ti.com/ 
 * 
 * 
 *  Redistribution and use in source and binary forms, with or without 
 *  modification, are permitted provided that the following conditions 
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright 
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the 
 *    documentation and/or other materials provided with the   
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
*/

#include <linux/bitops.h>
#include <linux/cpu.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/skbuff.h>

#ifdef CONFIG_TI_UNMANAGED_BRIDGE

/**************************************************************************
 * FUNCTION NAME : ti_blackhole
 **************************************************************************
 * DESCRIPTION   :
 *  The function is the registered blackhole routine which swallows all
 *  packets received from the bridge management interface before they reach 
 *  the networking stacks.
 *
 * RETURNS       :
 *  Always return -1 i.e. never pass the packet up the stack
 ***************************************************************************/
int ti_blackhole(struct sk_buff *skb)
{
    kfree_skb(skb);
    return -1;
}

/**************************************************************************
 * FUNCTION NAME : ti_unmanaged_bridge_handler
 **************************************************************************
 * DESCRIPTION   :
 *  This function is registered with the device notifier and its function
 *  is to detect if a bridged management interface has been bought up. If 
 *  one is detected it blackholes the management interface
 *
 * RETURNS       :
 *  0   - Bridged Management Interface; event has been processed.
 *  1   - Process the event normally as Open Source...
 ***************************************************************************/
int ti_unmanaged_bridge_handler (struct net_device *dev, unsigned long event)
{
    /* Check if the interface is a bridged management interface? */
    if ((dev->priv_flags & IFF_EBRIDGE) == 0)
        return 1;

    /* Check if the bridged management interface is being bought up? */
    if (event == NETDEV_UP)
    {
        ti_register_protocol_handler (dev, ti_blackhole);
        return 0;
    }

    /* All other events are handled as open source. */
    return 1;
}

#endif /* CONFIG_TI_UNMANAGED_BRIDGE */
