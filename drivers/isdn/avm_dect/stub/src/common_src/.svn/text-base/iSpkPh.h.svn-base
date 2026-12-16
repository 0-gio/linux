/****************************************************************************
*  Program/file: iSpkPh.h
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: BOB/JJM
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

$Author:   jmo  $
$Date:   12 Mar 2004 14:56:28  $
$Revision:   1.0  $
$Modtime:   22 Sep 2003 14:54:44  $
$Archive:   J:/sw/Natalie2/Modules/Interfaces/SpkPh/vcs/iSpkPh.h_v  $

*/

#ifndef I_SPKPH_H
#define I_SPKPH_H

/****************************************************************************
*                               Include files                                 
****************************************************************************/


/****************************************************************************
*                              Macro definitions                             
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs                  
****************************************************************************/

typedef enum
{
  SPK_VOL_LEV1,
  SPK_VOL_LEV2,
  SPK_VOL_LEV3,
  SPK_VOL_LEV4,
  SPK_VOL_LEV5,
  SPK_VOL_MAX
} ENUM8(SpkVolLevelType); //Has to fit in bitfield 3

typedef enum
{
  SPK_RNG_VOL_OFF,
  SPK_RNG_VOL_LEV1,
  SPK_RNG_VOL_LEV2,
  SPK_RNG_VOL_LEV3,
  SPK_RNG_VOL_LEV4,
  SPK_RNG_VOL_LEV5,
  SPK_RNG_VOL_MAX
} ENUM8(SpkRngVolLevelType);//Has to fit in bitfield 3

typedef enum
{
  SPK_RNG_MEL1,
  SPK_RNG_MEL2,
  SPK_RNG_MEL3,
  SPK_RNG_MEL4,
  SPK_RNG_MEL5,
  SPK_RNG_MEL6,
  SPK_RNG_MEL7,
  SPK_RNG_MEL8,
  SPK_RNG_MEL9,
  SPK_RNG_MEL10,
  SPK_RNG_MEL_MAX
} ENUM8(SpkRngMelType);//Has to fit in bitfield 4
  

typedef struct
{
  bitfield KeyClicks : 1;
  bitfield SpkVolLev : 3;     //SpkVolLevelType
  bitfield SpkRingMel : 4;    //SpkRngMelType
  bitfield SpkRingVolLev : 3; //SpkRngVolLevelType
  bitfield Unused : 5;
} SpkPhEepFlagsType;

typedef struct
{
  SpkPhEepFlagsType Flags;
  uint8 ToneVolumeSetting;
//  uint8 ReservedSpkPhSetting[1];
} SpkPhEepCfgType;

/****************************************************************************
*                           Global variables/const                           
****************************************************************************/

extern const SpkPhEepCfgType SpkPhSettingsDefault;

/****************************************************************************
*                             Function prototypes                            
****************************************************************************/
extern void HandleSyncTamOnOffState(uint8 TamState); // TamState=TRUE eq. TAM On.
void SpkTestMelody(SpkRngMelType RingMelody);
void SpkTestMelLev(SpkRngVolLevelType Level);
void SpkTestSpkLev(SpkVolLevelType Level);
void SpkStopTestMelody(void);
void SpkStopTestSpkLev(void);
#endif

