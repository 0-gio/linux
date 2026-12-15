/****************************************************************************
*  Program/file: INFOSEEK.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: TNT
*
*  MODULE: INFOSEEK
*  CONTROLLING DOCUMENT: ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: searching for the IE
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LHJ1  $
$Date:   21 Feb 2002 12:34:14  $
$Revision:   1.0  $
$Modtime:   19 Mar 1999 16:45:56  $

*/

#ifndef __INFO_SEEK_H
#define __INFO_SEEK_H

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
extern uint8 *infoseek_GetInfoElement(uint8 bInfoElement, uint8 *bStartPtr, uint16 bDataLength);
#endif
