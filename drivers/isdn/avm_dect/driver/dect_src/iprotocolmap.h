/****************************************************************************
*  Program/file: iProtocolMap.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LH
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JJM  $
$Date:   Jul 21 2004 15:00:00  $
$Revision:   1.1  $
$Modtime:   Jul 21 2004 14:22:30  $
$Archive:   J:/sw/MODULES/INTERFACES/ProtocolMap/vcs/iProtocolMap.h_v  $

*/

#ifndef I_PROTOCOL_MAP_H
#define I_PROTOCOL_MAP_H

/****************************************************************************
*                               Include files
****************************************************************************/

#include "driver/dect_src/iswitchctrl.h"
// Project/Product configuration include section
// #include "driver/os_src/protocolmapcfg.h"
#define MULTIKEYPAD_KEY_INT_TRANSFER_SUPPORTED

#define MAX_BASECTRL_INTF_CC 2
#define MAX_PROTOCOL_MAP_CONNECTIONS 6

#define ProtocolMapProtocolSetState(p) p
#define ProtocolMapBaseCtrlSetState(p) p
#define SW_NO_MAC_CONNECTIONS           6
#define SW_TASKID_CCAUDIO  FP_CCF_TASK
#define SW_AUDIOTYPE_ADPCMLINE     SW_AUDIOTYPE_ADPCM0
#define SW_AUDIOTYPE_ADPCMLINECONF SW_AUDIOTYPE_ADPCM1

#define PM_EEP_DEFAULT  { \
                            {0,  /* uint8 RegFlags;   bit 0..7 : HS1..8 , 1=HS registrered, 0=HS not registered */ \
                             0}, /* uint8 reserved; */ \
                            {FALSE,  /* bitfield ProtocolMapAllwaysCallAllOnInt : 1;                            */ \
                             0}  /* bitfield Reserved                       : 6;                                */ \
                         }

#define PM_IWU_CMD_NEW_CALL       FALSE
#define PM_IWU_CMD_CONFERENCE     FALSE
#define PM_IWU_CMD_END_CONF       FALSE
#define PM_IWU_CMD_TOGGLE         FALSE
#define PM_IWU_CMD_CALL_HOLD      FALSE
#define PM_IWU_CMD_CALL_RETRIEVE  FALSE
#define PM_IWU_CMD_RELEASE_IND    FALSE
#define PM_IWU_CMD_PAGE_RESPONSE  FALSE

#define PM_USE_DELAYED_IWU_DATA      TRUE


/****************************************************************************
*                              Macro definitions
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef struct
{
  uint8 RegFlags;  // bit 0..7 : HS1..8 , 1=HS registrered, 0=HS not registered
  uint8 reserved;
} ___linux_packed___ PmHsRegInfoType;

typedef struct
{
  bitfield ProtocolMapAllwaysCallAllOnInt : 1;
  #ifdef VOIP_SUPPORTED
  bitfield ProtocolMapAllowNetCall        : 1;
  bitfield Reserved                       : 6;
  #else
  bitfield Reserved                       : 7;
  #endif
} ___linux_packed___ PmFlagsType;

typedef struct
{
  PmHsRegInfoType RegInfo;
  PmFlagsType     Flags;
} ___linux_packed___ PmEepCfgType;


/****************************************************************************
*                           Global variables/const
****************************************************************************/
extern const PmEepCfgType PmEepCfgDefault;

/****************************************************************************
*                             Function prototypes
****************************************************************************/

void ProtocolMapCcSendAlertBroadCastMail(SwRingPatternType AlertPattern,
    uint8 HandsetMask);
boolean PmPpIsRegistered(uint8 Idx);

#endif

