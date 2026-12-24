/****************************************************************************
*  Program/file: INFOSEEK.C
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
$Date:   21 Feb 2002 12:46:06  $
$Revision:   1.6  $
$Modtime:   21 Feb 2002 12:45:52  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"

// Interfaces
#include "driver/dect_src/iinfoele.h"

// local includes
#include "driver/dect_src/infoseek.h"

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
*                            Local variables/const
****************************************************************************/

/****************************************************************************
*                          Local Function prototypes
****************************************************************************/
uint8 *infoseek_GetInfoElement(uint8 bInfoElement, uint8 *bStartPtr, uint16 bDataLength);

/****************************************************************************
*                               Implementation                              *
****************************************************************************/
/****************************************************************************
*  FUNCTION:<FUNCNAME>
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
uint8 *infoseek_GetInfoElement(uint8 bInfoElement, uint8 *bStartPtr, uint16 bDataLength)
{
   uint8 *bEndPtr;
   uint8 bLengthOfInfo;

   bEndPtr = (bStartPtr + bDataLength);

   while ((bStartPtr != NULL) && (*bStartPtr != bInfoElement))
   {
      /* Set pointer to start of next IE */
      if ((*bStartPtr & IE_FIXED_LENGTH_MASK) == 0x00)  // variable length IE
      {
         // length of variable length IE is placed at the 2. octet
         bLengthOfInfo = *(bStartPtr + 1);
         bStartPtr     = bStartPtr + sizeof(IeVarLengthHeaderType) + bLengthOfInfo;
      }
      else // fixed length IE
      {
         // double octet IE
         if ((*bStartPtr & IE_FIXED_LENGTH_DOUBLE_OCTET_MASK) == IE_FIXED_LENGTH_DOUBLE_OCTET_MASK)
         {
            bStartPtr = bStartPtr + IE_DOUBLE_OCTET_LENGTH;
         }
         else // singel octet IE
         {
            bStartPtr = bStartPtr + IE_SINGLE_OCTET_LENGTH;
         }
      }

      // check if all IE has been checked
      if (bStartPtr >= bEndPtr)
      {
         bStartPtr = NULL;
      }
    }
    return (bStartPtr);
}


