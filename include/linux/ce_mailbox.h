/*
 *  include/linux/ce_mailbox.h
 *  Description:
 *  Contains RPC configuration api for the Intel(R) Puma(TM) 7 SoC family.
 *
 *  This file is provided under a dual BSD/GPLv2 license.  When using or
 *  redistributing this file, you may do so under either license.
 *
 *  GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2015-2016 Intel Corporation. All rights reserved.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of version 2 of the GNU General Public License as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *  Intel Corporation
 *  2200 Mission College Blvd.
 *  Santa Clara, CA  97052
 *
 *  BSD LICENSE
 *
 *  Copyright(c) 2015-2016 Intel Corporation. All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *   * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *   * Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in
 *     the documentation and/or other materials provided with the
 *     distribution.
 *   * Neither the name Intel Corporation nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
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
 */

#ifndef _CE_MBX_H_
#define _CE_MBX_H_

#include <linux/ioctl.h>               /* needed for the _IOW etc stuff used later */

#define CE_MAILBOX_DEVICE_NAME "ce_mailbox"
#define DIGITS 80

/* RPC-IF structure */
struct npcpu_rpc_info
{
        unsigned int npcpu_ipv4_addr;
        unsigned int appcpu_ipv4_addr;
        unsigned int netmask;
        unsigned int vlan_id;
}__attribute__((packed));


struct npcpu_appcpu_mbx_user
{
       unsigned short  eventId;
       unsigned short  isParamRequired;
       struct npcpu_rpc_info parameter;
       unsigned int resv[2];           /* Reserved */
}__attribute__((packed));

enum npcpu_mbx_event_id
{
    NPCPU_EVENT_GPIO_INIT_EXIT   = 0x0001,
    NPCPU_EVENT_SPI_INIT_EXIT    = 0x0002,
    NPCPU_EVENT_EMMC_INIT_EXIT   = 0x0004,
    NPCPU_EVENT_RPC_IF_OBTAIN_ADDR = 0x0008,
    NPCPU_EVENT_EMMC_ADVANCE_INIT_EXIT = 0x0010,
    NPCPU_EVENT_KERNEL_STARTED   = 0x0020,
    NPCPU_EVENT_URLADER_UPDATE     = 0x0040,
    NPCPU_EVENT_URLADER_RESTART    = 0x0080,
    NPCPU_EVENT_TFFS_UPDATED    = 0x0100,
    NPCPU_EVENT_AVMEVENT        = 0x0200,
    NPCPU_EVENT_AVM_CPU_CONNECT = 0x0800,
};

enum appcpu_mbx_event_id
{
    APPCPU_EVENT_RSVD   = 0x0001,
    APPCPU_EVENT_SPI_ADVANCE_EXIT    = 0x0002,
    APPCPU_EVENT_EMMC_ADVANCE_EXIT   = 0x0004,
    APPCPU_EVENT_LED                 = 0x0008,
    APPCPU_EVENT_AVMEVENT            = 0x0010,
    APPCPU_EVENT_AVM_CPU_CONNECT     = 0x0020,
};

#define MBX_MODULE_ID 1
#define	MBX_SEND_EVENT_CMD           _IOW(MBX_MODULE_ID, 1, struct npcpu_appcpu_mbx_user )
#define	MBX_GET_EVENT_CMD            _IOR(MBX_MODULE_ID, 2, struct npcpu_appcpu_mbx_user )

#if defined CONFIG_X86_PUMA6 || defined CONFIG_X86_PUMA7
#define	MBX_SEND_ACK_CMD             _IOW(MBX_MODULE_ID, 3,struct npcpu_appcpu_mbx_user )
#define	MBX_RECEIVE_ACK_CMD          _IOR(MBX_MODULE_ID, 4,struct npcpu_appcpu_mbx_user )
#define	MBX_REBOOT_EVENT_CMD          _IO(MBX_MODULE_ID, 5)

#define MBX_IOC_MAXNR	5

/* ATOM to DOCSIS interrupts */
#define BOOTCFG_REG_SW_INT_SET      (0x00000138)
#define BOOTCFG_REG_SW_INT_CLR      (0x0000013C)
#define BOOTCFG_REG_SW_INT_STAT     (0x00000140)
#define BOOTCFG_REG_SW_INT_ATOM_2_ARM11_INTC_MASK       be32_to_cpu(0x0000FFFF)
#define BOOTCFG_REG_SW_INT_ATOM_2_ARM11_INTC_REBOOT_ISR be32_to_cpu(0x00000001)
#define BOOTCFG_REG_SW_INT_ATOM_2_PP_COE_PrxPDSP_MASK   be32_to_cpu(0x00FF0000)
#define BOOTCFG_REG_SW_INT_ATOM_2_PP_COE_MASK          be32_to_cpu(0xFF000000)

/* DOCSIS to ATOM/PUnit interrupts */
#define BOOTCFG_REG_SW_INT1_STAT    (0x00000164)
#define BOOTCFG_REG_SW_INT1_SET     (0x00000168)
#define BOOTCFG_REG_SW_INT1_CLR     (0x0000016C)
#define BOOTCFG_REG_SW_INT1_ARM11_2_PUNIT_MASK     be32_to_cpu(0x000000FF)
#define BOOTCFG_REG_SW_INT1_ARM11_2_PUNIT_ISR      be32_to_cpu(0x00000001)
#define BOOTCFG_REG_SW_INT1_PP_2_PUNIT_MASK         be32_to_cpu(0x00000300)
#define BOOTCFG_REG_SW_INT1_ARM11_2_ATOM_MASK       be32_to_cpu(0xFFFF0000)
#define BOOTCFG_REG_SW_INT1_ARM11_2_ATOM_REBOOT_ISR be32_to_cpu(0x00010000)



#ifdef __KERNEL__

void npcpu_appcpu_mbx_trigger_avm_event(void);
void npcpu_appcpu_mbx_trigger_avm_cpu_connect(void);
long npcpu_appcpu_mbx_receive_event_notification(unsigned short eventId, unsigned int *param);
long npcpu_appcpu_mbx_check_event_notification(unsigned short eventId, unsigned int *param);
long npcpu_appcpu_mbx_receive_specific_ack(unsigned short eventId);
long npcpu_appcpu_mbx_send_ack(unsigned short eventID);
long npcpu_appcpu_mbx_send_notification(unsigned short eventID, unsigned int *paramPtr);
void npcpu_bootcfg_ctrl_write_reg(uint32_t regOffset, uint32_t regVal);
uint32_t npcpu_bootcfg_ctrl_read_reg(uint32_t regOffset);
int npcpu_appcpu_mbx_ready(void);

#endif

#else
#define MBX_IOC_MAXNR	3
long npcpu_appcpu_mbx_receive_specific_callback();
#endif /* CONFIG_X86_PUMA6 */

#endif /* _NPCPU_APPCPU_MBX_H_ */
