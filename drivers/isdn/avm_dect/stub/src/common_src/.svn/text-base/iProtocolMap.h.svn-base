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

/* #include <modules\interfaces\SwitchCtrl\iSwitchCtrl.h> */
// Project/Product configuration include section
#include <ProtocolMapCfg.h>

/****************************************************************************
*                              Macro definitions                             
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs                  
****************************************************************************/
typedef struct
{
  uint8 RegFlags;  // bit 0..7 : HS1..8 , 1=HS registrered, 0=HS not registered
  uint8 EmcFlags;  // bit 0..7 : HS1..8 , 1=HS EMC known, 0=unknown HS EMC
} PmHsRegInfoType;

typedef struct
{
  bitfield ProtocolMapAllwaysCallAllOnInt : 1;
  #ifdef VOIP_SUPPORTED
  bitfield ProtocolMapAllowNetCall        : 1;
  bitfield Reserved                       : 6;
  #else
  bitfield Reserved                       : 7;
  #endif
} PmFlagsType;

typedef struct
{
  PmHsRegInfoType RegInfo;
  PmFlagsType     Flags;
} PmEepCfgType;


/****************************************************************************
*                           Global variables/const                           
****************************************************************************/
extern const PmEepCfgType PmEepCfgDefault;

/****************************************************************************
*                             Function prototypes                            
****************************************************************************/

/* void ProtocolMapCcSendAlertBroadCastMail(SwRingPatternType AlertPattern); */
boolean PmPpIsRegistered(uint8 Idx);

#endif

