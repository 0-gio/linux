// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __VOIP_ECNT_EVENT_H_
#define __VOIP_ECNT_EVENT_H_

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

typedef enum {
	ECNT_EVENT_INFO_VOICE_POORQUALITYSTATS, /*addobject*/
	ECNT_EVENT_VOICE_EVENTS,
	ECNT_EVENT_VOIP_NOTIFYVOICECALLINFO, /*notifyvoicecallinfo*/

	ECNT_EVENT_VOIP_MAX = 255
} ECNT_EVENT_VOIP_SubType_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CUC) */
struct voicecall_info {
	char CallDirect[16];
	unsigned int IsSuccess;
	unsigned int CallDuration;
	char CallNumber[64];
	unsigned int POTSindex;
};
#endif
/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
#endif /* __KERNEL_ECNT_EVENT_H_ */
