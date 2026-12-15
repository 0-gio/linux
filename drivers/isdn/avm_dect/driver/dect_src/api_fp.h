/****************************************************************************
*  Program/file: APP_TASK.H
*
*  Copyright (C) by RTX LECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   30 Apr 2004 14:46:08  $
$Revision:   1.3  $
$Modtime:   29 Apr 2004 19:40:00  $

*/

#include <linux_avm_dect_api.h>
#ifdef USE_DECT_MONITOR
#include <dect_monitor.h>
#endif
#include <apiintf.h>


#ifndef __API_FP_TASK_H
#define __API_FP_TASK_H

extern void FpUIInit( void);
extern void FpUI( uint8 *MailPtr, uint16 MailLength);

#define USER_TASK        UI_TASK
#define SW_TASKID_BSSW   BASECTRL_TASK

void DspSendMailToHost (uint8 *HostMail, uint32 MailLength);
void ApiFpFastUotaHandleRxTrigger (void);

#define HANDSET_MANUFACTURER_MASK       0xc0
#define HANDSET_MANUFACTURER_UNKNOWN    0x00
#define HANDSET_MANUFACTURER_SV         0x40
#define HANDSET_MANUFACTURER_SIEMENS    0x80
#define HANDSET_MANUFACTURER_EMC_AVAILABLE 0xC0

#define DECT_EMC_UNKNOWN                0x00
#define DECT_EMC_SIEMENS                0x02
#define DECT_EMC_SV                     0xD5
#define DECT_EMC_PHILIPS                0x1001
#define DECT_EMC_CCT                    0x0351
#define DECT_EMC_SIEMENS_MODEL_PRE_4000 250
#define DECT_EMC_AVM                    0x0B74
#define DECT_EMC_MODEL_UNKNOWN          0

#define ACCESS_RIGHTS_TIMEOUT_VALUE 60 //secs

#define UNITDATA_MAX_LENGTH             20


#endif
