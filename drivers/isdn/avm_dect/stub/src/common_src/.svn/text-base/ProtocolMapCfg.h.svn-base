/****************************************************************************
*  Program/file: PhbCfg.h
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: JJM
*
*  MODULE: Phonebook and cliplist configuration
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

$Author:   SS  $
$Date:   04 Nov 2004 10:21:26  $
$Revision:   1.4  $
$Modtime:   04 Nov 2004 10:21:24  $
$Archive:   J:/sw/natalie2/fp/Config/vcs/ProtocolMapCfg.h_v  $

*/

#ifndef PROTOCOLMAP_CFG_H
#define PROTOCOLMAP_CFG_H

/****************************************************************************
*                               Include files                                 
****************************************************************************/

#include <dspcfg.h>

/****************************************************************************
*                              Macro definitions                             
****************************************************************************/

#define MULTIKEYPAD_KEY_INT_TRANSFER_SUPPORTED

#define MAX_PROTOCOL_INTF_CC 1
#define MAX_BASECTRL_INTF_CC 2
#define MAX_PROTOCOL_MAP_CONNECTIONS 4

#define ProtocolMapProtocolSetState(p) p
#define ProtocolMapBaseCtrlSetState(p) p
#define SW_NO_MAC_CONNECTIONS           4
#define SW_TASKID_CCAUDIO  FP_CCF_TASK
#define SW_AUDIOTYPE_ADPCMLINE     SW_AUDIOTYPE_ADPCM0
#define SW_AUDIOTYPE_ADPCMLINECONF SW_AUDIOTYPE_ADPCM1

#define PM_EEP_DEFAULT  { \
                            {0,  /* uint8 RegFlags;   bit 0..7 : HS1..8 , 1=HS registrered, 0=HS not registered */ \
                             0}, /* uint8 EmcFlags;   bit 0..7 : HS1..8 , 1=HS EMC known, 0=unknown HS EMC      */ \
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
#define PM_IWU_CMD_PAGE_RESPONSE  TRUE

#define PM_USE_DELAYED_IWU_DATA      TRUE
#define PM_USE_DELAYED_CLIPIWU_DATA  FALSE

/****************************************************************************
*                     Enumerations/Type definitions/Structs                  
****************************************************************************/

/****************************************************************************
*                           Global variables/const                           
****************************************************************************/

/****************************************************************************
*                             Function prototypes                            
****************************************************************************/


#endif

