/****************************************************************************
*  Program/module: <PROJCFG.C>                                              *
*  Description:                                                             *
*                                                                           *
*  Programmer: <LHJ>                                                        *
*  Created: <990309>  <13.00>                                               *
*                                                                           *
*  All rights reserved RTX Telecom A/S, no copy/reuse allowed unless        *
*  written premission.                                                      *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
****************************************************************************/


/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   jmo  $
$Date:   12 Mar 2004 14:55:40  $
$Revision:   1.0  $
$Modtime:   09 Mar 2004 20:26:10  $
*  
*    Rev 1.5   Nov 02 2000 18:24:36   fm
* Linkdate 
* 
*    Rev 1.4   Oct 19 2000 14:14:36   fm
* 
*    Rev 1.3   Oct 17 2000 18:20:44   fm
* IdleTimerFunction added
* 
*    Rev 1.2   Oct 10 2000 10:10:18   fm
* AirRandom
* 
*    Rev 1.1   Aug 16 2000 15:38:44   SS
* No change.
* 
*    Rev 1.0   Jun 30 2000 15:59:28   fm
* Initial revision.
* 
*    Rev 1.6   23 Mar 2000 11:56:56   CM
* Cleaned up

*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>
#include <lnkdat.h>
#include <portdef.h>

#include <dspcfg.h>
// Kernel
#include <kernel.h>

// Interfaces
#include <string.h>
#include <stdio.h>
#include <eeprom.h>
#include <serial.h>

/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

/****************************************************************************
*                              Global variables                             *
****************************************************************************/

#ifndef PCCOMPILE
 #pragma constseg=FIXEDROM
#endif

const uint8 LinkDateAndTime[LINKDATE_LENGTH]=
{
    (uint8)(LinkYear&0xff),
    LinkMonth,
    LinkDay,
    LinkHour,
    LinkMinute,
};
#ifndef PCCOMPILE
 #pragma constseg=default
#endif

#if defined(AVM_STUB)
const struct _build_info g_build_info = 
{
    __DATE__, __TIME__
};
#endif

const EepromResetMemMapAreaType projcfgEepromResetMemMap [] = {
           0, 0x0020 };

/****************************************************************************
*                              Local variables                              *
****************************************************************************/
/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/


/****************************************************************************
*                               Implementation                              *
****************************************************************************/


