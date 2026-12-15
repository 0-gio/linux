/****************************************************************************
*  Program/file: EEDEF.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: AUTOMATIC GENERATED
*
*  MODULE: Eeprom Config
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: EEPROM definition file.
*
*
*         Auto generated. DO NOT EDIT.
*         Edit the eedef.lua script file
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   28 Feb 2007 14:53:22  $
$Revision:   1.13  $
$Modtime:   28 Feb 2007 14:53:10  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>

#include <dspcfg.h>
#include <kernel.h>

#include <eeprom.h>

#include <string.h>

/* #include <lineintf\pstn\linetask\eep.h> */
/* #include <lineintf\pstn\clip\eep.h> */
/* #include <drivers\lineintf\pstn\sc14428\eep.h> */
/* #include <drivers\lineintf\pstn\plugpol\eep.h> */
#include <ispkph.h>
/* #include <Natalie2\modules\interfaces\LineMap\iLineMap.h> */
/* #include <Natalie2\fp\config\lineintf\pstn\sigdetec\sigdetcfg.h> */

//#if defined USE_VARIANT_DEFAULT
/* #include <MODULES\Interfaces\Lineintf\Pstn\linetask\ilinecfg.h> */
/* #include <MODULES\Interfaces\DRIVERS\Lineintf\Pstn\sc14428\isclidrvcfg.h> */
/* #include <MODULES\Interfaces\Lineintf\Pstn\clip\iclipcfg.h> */
#include <iprotocolmap.h>
//#include <Natalie2\fp\config\EeVariantDef.h>
//#endif

#ifdef PROJCFG_SMS_INCLUDED
  #include <ISmsStorageTask.h>
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
uint8 DiversityMode;
uint8 Rf;

const BmcConfigType BmcConfigDefault =
{
   0x26,   // S_err, S_err[0..3],INV_RDI,INV_TDO,SenseA,PP/Fpn
   0x00,   // Slide_Mask, Slide & Mask
   0x20,   // Vol
   0x20,   // DAC, DAC[0..5]
   0x08,   // WIN, ADP,WIN[0..3]
   0x01    // Enc, ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
};

#pragma constseg=INTTABLE
const uint8 EepromDefaults[SIZEOF_EEPROM_DEFAULTS] =
{
   EE_DEFAULT_SIZE5(EE_ID_RFPI, EEPROM_FACTORY_VAL, 0xff,0xff,0xff,0xff,0xff),
#if defined(SC14434)
   EE_DEFAULT_UINT8(EE_ID_FREQ, EEPROM_FACTORY_VAL, 0x7B),
   EE_DEFAULT_UINT8(EE_ID_BMC_MODULATION, EEPROM_FACTORY_VAL, 0x0E),
   EE_DEFAULT_UINT8(EE_ID_BANDGAP, EEPROM_FACTORY_VAL, 9),
   EE_DEFAULT_UINT8(EE_ID_TEMP_COEFF, EEPROM_FACTORY_VAL, 88 ),  /* temp.coeff * 10 */ 
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
   EE_DEFAULT_SIZE2(EE_ID_FREQ, EEPROM_FACTORY_VAL, 0x0B, 0x03),
   EE_DEFAULT_UINT8(EE_ID_BMC_MODULATION, EEPROM_FACTORY_VAL, 0x25),
   EE_DEFAULT_UINT8(EE_ID_BANDGAP, EEPROM_FACTORY_VAL, 0x8),
   EE_DEFAULT_UINT8(EE_ID_TEMP_COEFF, EEPROM_FACTORY_VAL, 80 ),  /* temp.coeff * 10 */ 
   EE_DEFAULT_UINT8(EE_ID_MODE, EEPROM_BOTH_VAL, 0x00),   /* Bit0 = 0 -> PCM-Slave, sonst Master */ 
                                                          /* Bit1 = 0: keine Rx Fehler an Host, Rx Fehler an Host */
                                                          /* Bit2 = 0: keine Beeinflussung der serielle Schnittst., 1 Abschaltung der ser. Schnittst. */
                                                          /* Bit3 = 0: PCM-CLK normal, 1: PCM-CLK double */
                                                          
#endif
#if defined(AVM_PRODTEST)
   EE_DEFAULT_UINT8(EE_ID_INITIAL_TESTMODE, EEPROM_BOTH_VAL, 0x01),
   /*--- EE_DEFAULT_UINT8(EE_ID_INITIAL_TESTMODE, EEPROM_BOTH_VAL, 0x00), ---*/
#endif
};
#pragma constseg=default

/****************************************************************************
****************************************************************************/
uint8 *EepromFindVal (uint8 Type)
{
  uint8 *CurEntry = (uint8 *)EepromDefaults;

  /* design: use default values where not patched */
  while (CurEntry - EepromDefaults + 2 + CurEntry[1] <= SIZEOF_EEPROM_DEFAULTS) {
    /* Read data if present */
    if (CurEntry[0] == Type) {
      return CurEntry;
    }
    CurEntry += 2 + CurEntry[1]; /* Type, Len, Data... */
  }
  return NULL;
}

/****************************************************************************
*  FUNCTION: EepromRead
*
*  INPUTS  : u16Address,  Address in EEPROM to Read from
*            uLength,     Length of data chunk
*            pData,       Pointer to read data into
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Read a chunk of data of length uLength from the EEPROM address
*               u16Address into the RAM area pointed to by pData. 
****************************************************************************/
void EepromRead(uint8 Type, uint8 Length, uint8 *Data)
{
  uint8 *CurEntry;

  if ((CurEntry = EepromFindVal (Type))) {
    /* Read data if present */
    memcpy (Data, &CurEntry[2], Length);
  } else {
    /* should not happen */
    memset (Data, 0, Length);
  }
}

/****************************************************************************
*  FUNCTION: EepromReadByte
*
*  INPUTS  : u16Address,  Address in EEPROM to Read from
*  OUTPUTS : none
*  RETURNS : uData, the byte read
*
*  DESCRIPTION: Read one byte from the EEPROM address u16Address. The write
*               transaction queue is to checked for newer data. If there is
*               newer data in the transaction queue data is read from the
*               transaction
****************************************************************************/
uint8 EepromReadByte(uint8 Type)
{
  uint8 uData;

  EepromRead(Type, 1, &uData);
  return (uData);
  
}

/****************************************************************************
*  FUNCTION: EepromWrite
*
*  INPUTS  : u16Address,  Address in EEPROM to Read from
*            uLength,     Length of data chunk
*            pData,       Pointer to read data into
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Write a chunk of data of length uLength to the EEPROM address
*               u16Address from the RAM area pointed to by pData. 
****************************************************************************/
void EepromWrite(uint8 Type, uint8 Length, uint8 *Data)
{
  uint8 *CurEntry;

  if ((CurEntry = EepromFindVal (Type))) {
    /* Read data if present */
    memcpy (&CurEntry[2], Data, Length);
  }
}
