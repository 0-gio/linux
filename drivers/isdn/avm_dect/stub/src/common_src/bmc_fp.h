#ifndef __BMC_FP_H
#define __BMC_FP_H
/****************************************************************************
*  Program/file: bmc_fp.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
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
*  DESCRIPTION:
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info                                  
*****************************************************************************

$Author:   LHJ1  $
$Date:   14 May 2004 14:32:58  $
$Revision:   1.1  $
$Modtime:   14 May 2004 08:57:46  $
$Archive:   J:/sw/natalie2/fp/Config/vcs/bmc_fp.h_v  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/

#if defined (SC14488) || defined (SC14441)
  #include <488\bmcprg_f.h>
  #include <488\bmcprg_f.c>
#else
  #include <434\bmcprg_f.h>
  #include <434\bmcprg_f.c>
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/

/****************************************************************************
*                            Global variables/const
****************************************************************************/

/****************************************************************************
*                            Function prototypes
****************************************************************************/

#endif
