/****************************************************************************
*  Program/file: MODULES\ERROR\error.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: KBP
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*                 Private defines for the error module
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   TNT-AARHUS  $
$Date:   18 Feb 2002 16:08:04  $
$Revision:   1.21  $
$Modtime:   18 Feb 2002 15:10:52  $
$Archive:   J:/sw/MODULES/ERROR/vcs/error.h_v  $

*/

#ifndef ERROR_H
#define ERROR_H

/****************************************************************************
*                               Include files
****************************************************************************/
// Due to backward compatibility
#include <ierror.h>

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define ERROR_FIRST_ERROR (0)
#define ERROR_SECOND_ERROR (1)
#define ERROR_THIRD_ERROR (2)

#ifdef PROJCFG_EEPROM_EXCEP_ERROR_SIZE
  #define EEPROM_EXCEP_ERROR_SIZE PROJCFG_EEPROM_EXCEP_ERROR_SIZE
#else
  #define EEPROM_EXCEP_ERROR_SIZE 8   // Use a default value
#endif

#if !defined(NOEEPROM) || defined(AVM_STUB_FLASH) 
  #ifndef NO_ERROR_IN_EEPROM
    #define NO_ERROR_IN_EEPROM
  #endif
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/


/****************************************************************************
*                           Global variables/const                           
****************************************************************************/


/****************************************************************************
*                             Function prototypes                            
****************************************************************************/
/****************************************************************************
*  FUNCTION: BuildExcpetionError
*
*  INPUTS  : *Error  Pointer to array where error data must be placed
*  OUTPUTS : none
*  RETURNS : Program Counter as it was when exception occured
*
*  DESCRIPTION: Builds the EEPROM exception error in the array uint8 and
*               returns the program counter from where the execption was
*               called
*
*               NOTICE: It is important to define PROJCFG_EEPROM_EXCEP_ERROR_SIZE
*                       to the number of bytes returned by this routine
*
*               NOTICE: BuildException Error is platform dependant
****************************************************************************/
uint32 BuildExcpetionError(uint8* Error);

#endif

