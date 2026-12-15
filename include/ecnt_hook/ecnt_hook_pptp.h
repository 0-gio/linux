// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _ECNT_HOOK_PPTP_H
#define _ECNT_HOOK_PPTP_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <ecnt_hook/ecnt_hook.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */
#ifndef uint8
#define uint8 unsigned char
#endif

#ifndef uint16
#define uint16 unsigned short
#endif

#ifndef uint32
#define uint32 unsigned long
#endif

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

enum ecnt_net_pptp_subtype {
	ECNT_DP_PPTP_RCV,
	ECNT_DP_PPTP_RX_HOOK,
};

typedef struct
{
	struct sk_buff *skb;
} pptp_data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

/*___________________________________________________________________________
**      function name: ecnt_pptp_api_rx_handle
**      descriptions:
**      	handle pptp pkt comes from half hwnat
**      input parameters:
**		skb: data flow
**      output parameters:
**      	N/A
**
**      return:
**      	success:	> 0
**		failure:	-1
**___________________________________________________________________________
*/

/* ecnt_dp_hook */
int ecnt_pptp_api_rx_handle(struct sk_buff *skb)
{
	int ret = 0;
	pptp_data_s in_data;

	in_data.skb = skb;

	ret = __ECNT_HOOK(ECNT_NET_PPTP, ECNT_DP_PPTP_RX_HOOK, (struct ecnt_data *)&in_data);

	return ret;
}

#endif /* _ECNT_HOOK_PPTP_H */
