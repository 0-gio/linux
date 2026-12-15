/****************************************************************************
*  Program/file: iSwAudioDrv.h
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: JJM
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
$Date:   May 17 2004 15:23:34  $
$Revision:   1.2  $
$Modtime:   May 17 2004 14:59:42  $
$Archive:   J:/sw/Modules/Interfaces/DRIVERS/SwitchAudio/vcs/iSwAudioDrv.h_v  $

*/

#ifndef I_SW_AUDIO_DRV_H
#define I_SW_AUDIO_DRV_H

/****************************************************************************
*                               Include files                                 
****************************************************************************/


/****************************************************************************
*                              Macro definitions                             
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs                  
****************************************************************************/


/****************************************************************************
*                           Global variables/const                           
****************************************************************************/


/****************************************************************************
*                             Function prototypes                            
****************************************************************************/
#if defined(USE_LINEINTF)
boolean SwAuDrvConnect(SwCallEIType ei1, SwCallEIType ei2
#ifndef SW_NO_CALL_TYPE
   , SwCallTypeType CallType
#endif
                       );
void SwAuDrvDisconnect(SwCallEIType ei1, SwCallEIType ei2
#ifndef SW_NO_CALL_TYPE
  , SwCallTypeType CallType
#endif
  );
boolean SwAuDrvConnectConf(SwCallEIType ei1, SwCallEIType ei2, SwCallEIType ei3
#ifndef SW_NO_CALL_TYPE
  , SwCallTypeType CallType
#endif
  );
void SwAuDrvDisconnectConf(SwCallEIType ei1, SwCallEIType ei2, SwCallEIType ei3
#ifndef SW_NO_CALL_TYPE
  , SwCallTypeType CallType
#endif
  );
#else

#ifndef SW_NO_CALL_TYPE
#define SwAuDrvConnect(a, b, c ) ((boolean)(1))
#else
#define SwAuDrvConnect(a, b ) ((boolean)(1))
#endif
#ifndef SW_NO_CALL_TYPE
#define SwAuDrvDisconnect(a, b, c ) ((boolean)(1))
#else
#define SwAuDrvDisconnect(a, b ) ((boolean)(1))
#endif
#ifndef SW_NO_CALL_TYPE
#define SwAuDrvConnectConf(a, b, c, d ) ((boolean)(1))
#else
#define SwAuDrvConnectConf(a, b, c ) ((boolean)(1))
#endif
#ifndef SW_NO_CALL_TYPE
#define SwAuDrvDisconnectConf(a, b, c, d ) ((boolean)(1))
#else
#define SwAuDrvDisconnectConf(a, b, c ) ((boolean)(1))
#endif
#endif

#endif

