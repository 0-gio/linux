/****************************************************************************
*  Program/file: EEPROM.H
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: CM
*
*  MODULE: EEPROM
*  CONTROLLING DOCUMENT: "EEPROM DESIGN.DOC", Version 1.0
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*    Public interface definitions for the EEPROM modules
*
*    Following has to be defined per project.
*
*    EEPROM_INIT_HW  A hardware specific init routine. See EepromInit
*    EEPROM_READ_HW  A HW specific routine for reading data. See EepromRead
*    EEPROM_WRITE_HW A HW specific routine for writing data. See EepromWriteTransaction
*
*    When running on PC default is to use the simulations routines found in EEPROM/EE_SIM
*
*    The module has to know something about the physical EEPROM connected. This is
*    typically set in a config/eedef.h file and includes:
*
*    EEPROM_SIZE            Physical size of EEPROM
*    EEPROM_BLOCK_SIZE      Size of least physical block to write at once
*    EEPROM_BLOCK_SIZE_MASK (EEPROM_BLOCK_SIZE-1)
*    EEPROM_SHADOW_START    // Automatically gained from EepromType.
*    EEPROM_SHADOW_SIZE     // Automatically gained from EepromType.
*
*    EEPROM values stored at shadow addresses will be "shadowed" to RAM for
*    faster access. Write of shadow data will be handled in the same way as other
*    addresses.
*
*    Possible NEW configurations
*     USE_EEPROM_EXTENDED_DEFAULT_TYPE:
*         If defined then the default-types are extended with more level default-defines 
*         and the FILL define. The different levels are used as bit-checking so you can
*         specify whether the value in level 1 shall be defaulted at factory defaulting 
*         only or both factory and normal default. (EEPROM_FACTORY_VAL|EEPROM_DEFAULT_LEVEL1_VAL)
*
*     USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT:
*         If defined then you have posibilities to make a default-type where you can give  
*         an address to a const area holding the default-values of the eeprom area. 
*
*
*
*    Possible other configurations
*
*      USE_EEPROM_STRUCTURE_LAYOUT:
*         If this is defined then the eeprom layout has to be defined as structures
*         On structures from this interface file. The DefaultStructAddrArr must be 
*         defined and filled out in order to write defaults.
*
*      PROJCFG_EEPROM_RESET_VALUE:
*         Must be set to an 8bit value 0..255. If set all EEPROM addresses being
*         reset will get this value. Default if not set is 0xFF
*         EEPROM addresses can be reset by setting PerformResetBeforeWrite when
*         calling EepromWriteDefault
*
*      PROJCFG_EEPROM_MEMMAP_AREAS:
*         Defines the number of entries in the array specifying which EEPROM
*         addresses to reset.
*         In projcfg.c the following const has to be declared:
*
*           const EepromResetMemMapAreaType
*               projcfgEepromResetMemMap [PROJCFG_EEPROM_MEMMAP_AREAS] = {
*                    Area1_Start, Area1_End,  // e.g. 0x40, 0x5F
*                    Area2_Start, Area2_End,
*                    :
*                    :
*               };
*
*         If PROJCFG_EEPROM_MEMMAP_AREAS is not defined, the module will define
*         it to 1 and define the whole EEPROM to be reset
*
*      EEPROM_DEFAULT_DEFINITIONS:
*         Is used to define default values to written when calling EepromWriteDefaults
*         The format is a consecutive number of data in the following format:
*
*           Addr_low_byte, Addr_high_byte, Length, data_0, .., data_n
*
*         where
*          (Addr_high_byte << 8)+ Addr_low_byte defines the start EEPROM address
*          Length specifies the number of data to follow
*          data_0 .. data_n is the values to write
*
*      EEPROM_VERSION_UPDATE:
*         If define the function EepromVersioUpdate becomes available. This also
*         require a custom function declared as:
*
*            uint8 projcfgEepromVersionUpdate(uint8 VersionId)
*
*
*      DO_NOT_USE_EEPROM_SHADOW
*
*         If defined (in eedef.h) the EEPROM_SHADOW area is not used
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LH  $
$Date:   Nov 28 2003 14:15:38  $
$Revision:   1.31  $
$Modtime:   Nov 28 2003 14:15:14  $

*/

#ifndef EEPROM_H
#define EEPROM_H

#if defined(USE_EEPROM_EMULATION)
#ifdef USE_EEPROM_STRUCTURE_LAYOUT
#error not implemented
#endif
#endif


/****************************************************************************
*                               Include files
****************************************************************************/
#define EEOFFSETOF(s_name, m_name) ((uint16) (size_t) &(((s_name XDATA *)0)->m_name))
#ifndef DCT2G4_EEPROM
 // Standard EEPROM size type is uint8
 #define EESIZEOF(s_name, m_name)  ((uint8) sizeof(((s_name XDATA *)0)->m_name))
#else
 // but 2G4 uses uint16:
 #define EESIZEOF(s_name, m_name)  ((uint16) sizeof(((s_name XDATA *)0)->m_name))
#endif
#define EEIR_START_ADDR            EEOFFSETOF(EepromType,EepromInRam)
#define EENIR_START_ADDR           EEOFFSETOF(EepromType,EepromNotInRam)
#define EEIR_OFFS(i)               ((uint16)(EEIR_START_ADDR+EEOFFSETOF(EepromInRamType,i)))
#define EENIR_OFFS(i)              ((uint16)(EENIR_START_ADDR+EEOFFSETOF(EepromNotInRamType,i)))
#ifndef AVM_STUB
#if defined(USE_EEPROM_EMULATION)
#define EEIR_VAL(parm)             emu_eprom_data[EEIR_OFFS(parm)]
#else
#define EEIR_VAL(parm)             EepromShadowData[EEIR_OFFS(parm)]
#endif
#endif

#ifndef DO_NOT_USE_EEPROM_SHADOW
#define EEPROM_SHADOW_START        EEIR_START_ADDR
#ifndef DCT2G4_EEPROM
 // Standard EEPROM size type is uint8
 #define EEPROM_SHADOW_SIZE         ((uint8) sizeof(EepromInRamType))
#else
 // but 2G4 uses uint16:
 #define EEPROM_SHADOW_SIZE         ((uint16) sizeof(EepromInRamType))
#endif
#endif //DO_NOT_USE_EEPROM_SHADOW
#if defined(USE_EEPROM_EMULATION)
#define EMUEPROM_START             0
#define EMUEPROM_SIZE              ((uint16) sizeof(EepromType))
#endif

#include <eedef.h>

// Compatibility Check
#if defined(USE_EEPROM_STRUCTURE_LAYOUT) && defined(USE_EEPROM_EXTENDED_DEFAULT_TYPE)
    #error When using USE_EEPROM_STRUCTURE_LAYOUT the USE_EEPROM_EXTENDED_DEFAULT_TYPE is incompatible
    #error You need to use USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT when using USE_EEPROM_EXTENDED_DEFAULT_TYPE
#endif

#if defined(USE_EEPROM_STRUCTURE_LAYOUT) && defined(USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT)
    #error When using USE_EEPROM_STRUCTURE_LAYOUT the USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT is incompatible
#endif

#if defined(USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT) && !defined(USE_EEPROM_EXTENDED_DEFAULT_TYPE)
    #error You need to use USE_EEPROM_EXTENDED_DEFAULT_TYPE when using USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT
#endif

#ifndef DCT2G4_EEPROM

/****************************************************************************
*                              Macro definitions
****************************************************************************/


//#define EEPROM_SHADOW_ADDRESS(address) ((void*)(EepromShadowData+address-EEPROM_SHADOW_START))
#if !defined(HANDLE_DIFFERENT_EEPROM_CONFIGURATIONS) || !defined(DO_NOT_USE_EEPROM_SHADOW)
#define SHADOW_VAR_ADDRESS(variable) (void *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#define SHADOW_VAR_BYTE8_ADDRESS(variable) (uint8 *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#define SHADOW_VAR_WORD16_ADDRESS(variable) (uint16 *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#define SHADOW_VAR_BYTE8(variable) *((uint8 *)(EepromShadowData+variable-EEPROM_SHADOW_START))
#define SHADOW_VAR_WORD16(variable) *((uint16 *)(EepromShadowData+variable-EEPROM_SHADOW_START))

#define EEPROM_SHADOW_VAR_ADDRESS(variable) (void *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#define EEPROM_SHADOW_VAR_UINT8_ADDRESS(variable) (uint8 *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#define EEPROM_SHADOW_VAR_UINT16_ADDRESS(variable) (uint16 *)(EepromShadowData+variable-EEPROM_SHADOW_START)
#endif

#ifdef PCCOMPILE
  #define EEPROM_INIT_HW()  
  #define EEPROM_READ_HW  EepromSimRead
  #define EEPROM_WRITE_HW EepromSimWrite
#endif
#ifdef EEPROM_DATAFLASH_428
  #define EEPROM_INIT_HW  Eeprom428Init  
  #define EEPROM_READ_HW  EepromReadBlock428
  #define EEPROM_WRITE_HW EepromWriteBlock428
#endif
#ifdef EEPROM_RAM_DRV
  #define EEPROM_INIT_HW            EepromNoHwInit
  //#define EEPROM_DETECT_SIZE        /* no avail */
  #define EEPROM_READ_HW            EepromNoHwReadBlock
  #define EEPROM_WRITE_HW           EepromNoHwWriteBlock
#endif
#ifndef EEPROM_INIT_HW
#if defined(USE_EEPROM_EMULATION)
  #define EEPROM_READ_HW(EeAdr, EeLength, EeDataPtr)
  #define EEPROM_WRITE_HW(EeAdr, EeLength, EeDataPtr) do { memcpy(( void * ) (&emu_eprom_data[EeAdr]), EeDataPtr, EeLength ); } while (0)
#else
  #define EEPROM_INIT_HW            EeInit
  #define EEPROM_DETECT_SIZE        EeDetectSize
  #define EEPROM_READ_HW            EeReadBlock
  #define EEPROM_WRITE_HW           EeWriteBlock
#endif
#endif

#ifndef FLASH
  // Not all compilers automatically places const data in flash memory.
  // Therefore the FLASH modifier is added. Define FLASK in RtxDef.h
  // If not defined, everything works as normal.
  #define FLASH
#endif

#ifdef PCCOMPILE
extern void EEPROM_READ_HW(uint16 u16Address, uint8 uLength, uint8 *pData);
extern void EEPROM_WRITE_HW(uint16 u16Address, uint8 uLength, uint8 *pData);
#else
extern void EEPROM_INIT_HW(void);
extern uint8 EEPROM_DETECT_SIZE(void);
#if !defined(USE_EEPROM_EMULATION)
extern uint8 EEPROM_READ_HW(uint16 u16Address, uint8 uLength, uint8 *pData);
#endif
#endif
/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/

#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
typedef enum
{
  EEPROM_IGNORE_VAL          =0x0000,
  EEPROM_DEFAULT_VAL         =0x0001,
  EEPROM_FACTORY_VAL         =0x0002,
  EEPROM_BOTH_VAL            =0x0003,
  EEPROM_DEFAULT_FILL_VAL    =0x0004,
  EEPROM_DEFAULT_MEMSET_VAL  =0x0008,
  EEPROM_DEFAULT_LEVEL1_VAL  =0x0010,
  EEPROM_DEFAULT_LEVEL2_VAL  =0x0020,
  EEPROM_DEFAULT_LEVEL3_VAL  =0x0040,
  EEPROM_DEFAULT_LEVEL4_VAL  =0x0080,
  EEPROM_DEFAULT_LEVEL5_VAL  =0x0100,
  EEPROM_DEFAULT_LEVEL6_VAL  =0x0200,
  EEPROM_DEFAULT_LEVEL7_VAL  =0x0400,
  EEPROM_DEFAULT_LEVEL8_VAL  =0x0800,
  EEPROM_DEFAULT_LEVEL9_VAL  =0x1000,
  EEPROM_DEFAULT_LEVEL10_VAL =0x2000,
  EEPROM_DEFAULT_LEVEL11_VAL =0x4000,
  EEPROM_DEFAULT_LEVEL12_VAL =0x8000,
  EEPROM_DEFAULT_LEVELALL_VAL=0xfff0,
  EEPROM_DEFAULT_ALLWAYS_VAL =(EEPROM_DEFAULT_LEVELALL_VAL|EEPROM_BOTH_VAL)
} ENUM16(EepromUpdateType);
#else
typedef enum
{
  EEPROM_DEFAULT_VAL,
  EEPROM_FACTORY_VAL,
  EEPROM_BOTH_VAL
} ENUM8(EepromUpdateType);
#endif

typedef struct EepromGetAreaAdrListTypeTag
{
    uint16 Length;
    uint16 StartAdr;
    struct EepromGetAreaAdrListTypeTag*  Next;
}EepromGetAreaAdrListType;
typedef struct
{
  uint16 StartAddr;
  uint16 EndAddr;
} EepromResetMemMapAreaType;

typedef struct
{
  uint16            Addr;
  EepromUpdateType UpdateType;
} EepromDefaultHeaderType;

#ifdef USE_EEPROM_STRUCTURE_LAYOUT

typedef struct
{
  const void FLASH *DefaultStructAddr;
  uint8 DefaultStructLength;
} DefaultStructArrType;


extern FLASH const DefaultStructArrType DefaultStructAddrArr[];

#endif
#ifdef USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT
typedef struct
{
  uint16            Addr;
  uint16            Length;
  EepromUpdateType  UpdateType;
  const void FLASH* DefaultStructAddr;
} DefaultExtendedStructArrType;

extern FLASH const DefaultExtendedStructArrType DefaultExtendedStructAddrArr[];

#define EE_DEFAULT_ADDRESS(Parm, UpdateType, ConstDefaultAddr)    {EEOFFSETOF(EepromType,Parm), (size_t) sizeof(((EepromType XDATA *)0)->Parm),         UpdateType, (uint8*)ConstDefaultAddr }

// Example of use in eedef.c
// const DefaultStructArrType DefaultStructAddrArr[] =
// {
//   EENIR_DEFAULT_ADDRESS(UiAudioVar    , EEPROM_FACTORY_VAL, ((uint8*)&UiAudioTypeDefault)),
// 
//   // Keep the next one as the last (expecting (uint16)0 == NULL ) and data length as 0
//   { 0x0000, 0x00, 0x00, NULL  }
// };

#endif

#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
#ifdef AVM_STUB
#define EE_DEFAULT_UINT8(Parm,Type,Value)                      (uint8)(Parm), 0x01, (Value)
#define EE_DEFAULT_SIZE2(Parm,Type,V1,V2)                      (uint8)(Parm), 0x02, V1, V2
#define EE_DEFAULT_SIZE5(Parm,Type,V1,V2,V3,V4,V5)             (uint8)(Parm), 0x05, V1, V2, V3, V4, V5
#else   /* AVM_STUB */
#define EE_DEFAULT_FILL(Parm,Type,Value)                       EEOFFSETOF(EepromType,Parm), (uint16)(sizeof(((EepromType XDATA *)0)->Parm)),Type|EEPROM_DEFAULT_FILL_VAL, Value
#define EE_DEFAULT_UINT8(Parm,Type,Value)                      EEOFFSETOF(EepromType,Parm), (uint16)0x0001,Type, Value
#define EE_DEFAULT_UINT16(Parm,Type,Value)                     EEOFFSETOF(EepromType,Parm), (uint16)0x0002,Type, Value
#define EE_DEFAULT_UINT32(Parm,Type,Value)                     EEOFFSETOF(EepromType,Parm), (uint16)0x0004,Type, (uint16)Value, (uint16)(Value>>16)
#define EE_DEFAULT_SIZE1(Parm,Type,V1)                         EEOFFSETOF(EepromType,Parm), (uint16)0x0001,Type, (uint16)V1                        
#define EE_DEFAULT_SIZE2(Parm,Type,V1,V2)                      EEOFFSETOF(EepromType,Parm), (uint16)0x0002,Type, (uint16)(V1+(V2<<8))
#define EE_DEFAULT_SIZE3(Parm,Type,V1,V2,V3)                   EEOFFSETOF(EepromType,Parm), (uint16)0x0003,Type, (uint16)(V1+(V2<<8)),V3
#define EE_DEFAULT_SIZE4(Parm,Type,V1,V2,V3,V4)                EEOFFSETOF(EepromType,Parm), (uint16)0x0004,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8))
#define EE_DEFAULT_SIZE5(Parm,Type,V1,V2,V3,V4,V5)             EEOFFSETOF(EepromType,Parm), (uint16)0x0005,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8)),V5
#define EE_DEFAULT_SIZE6(Parm,Type,V1,V2,V3,V4,V5,V6)          EEOFFSETOF(EepromType,Parm), (uint16)0x0006,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8)),(uint16)(V5+(V6<<8))
#define EE_DEFAULT_SIZE7(Parm,Type,V1,V2,V3,V4,V5,V6,V7)       EEOFFSETOF(EepromType,Parm), (uint16)0x0007,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8)),(uint16)(V5+(V6<<8)),V7
#define EE_DEFAULT_SIZE8(Parm,Type,V1,V2,V3,V4,V5,V6,V7,V8)    EEOFFSETOF(EepromType,Parm), (uint16)0x0008,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8)),(uint16)(V5+(V6<<8)),(uint16)(V7+(V8<<8))
#define EE_DEFAULT_SIZE9(Parm,Type,V1,V2,V3,V4,V5,V6,V7,V8,V9) EEOFFSETOF(EepromType,Parm), (uint16)0x0009,Type, (uint16)(V1+(V2<<8)),(uint16)(V3+(V4<<8)),(uint16)(V5+(V6<<8)),(uint16)(V7+(V8<<8)),V9
#endif      /* AVM_STUB */
#endif
/****************************************************************************
*                           Global variables/const
****************************************************************************/
#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
#ifdef AVM_STUB
extern FLASH const uint8 EepromDefaults[];
#else
extern FLASH const uint16 EepromDefaults[];
#endif
#endif

#ifndef DO_NOT_USE_EEPROM_SHADOW
#ifndef AVM_STUB
#if defined(USE_EEPROM_EMULATION)
extern uint8 XDATA emu_eprom_data[EMUEPROM_SIZE];
#else
extern uint8 XDATA EepromShadowData[EEPROM_SHADOW_SIZE];
#endif
#endif
#endif

extern FLASH const EepromResetMemMapAreaType projcfgEepromResetMemMap[];


/****************************************************************************
*                             Function prototypes
****************************************************************************/
extern void EepromInit(void);
extern boolean EepromCacheEmpty(void);
extern void WriteEepromDataFromQueue(void);
extern void EepromSetMemSetValue(uint8 Val);
#if !defined(USE_EEPROM_EMULATION)
extern void EepromSpooler(void);
extern void EepromFlush(void);
extern void FreeAdrList(EepromGetAreaAdrListType *List);
#endif
#ifdef AVM_STUB
extern void EepromWrite(uint8 Type, uint8 uLength, uint8 *pData);
extern void EepromRead(uint8 Type, uint8 uLength, uint8 *pData);
extern uint8 EepromReadByte(uint8 Type);
#else
extern void EepromWrite(uint16 u16Address, uint8 uLength, uint8 *pData);
extern void EepromRead(uint16 u16Address, uint8 uLength, uint8 *pData);
extern uint8 EepromReadByte(uint16 u16Address);
#endif
extern void EepromWriteByte(uint16 u16Address, uint8 uData);
extern void EepromWriteDefaults (EepromUpdateType EepromUpdate, uint8 PerformSWReset, uint8 PerformResetBeforeWrite);
extern void EepromVersionUpdate(void);
extern EepromGetAreaAdrListType* EepromGetAreaAdrList(EepromUpdateType AreaId);

/****************************************************************************
*  FUNCTION: EepromMemSet
*
*  INPUTS  : u16Address: destination addr. in EEPROM
*            uLength: number of bytes to write
*            Val: the value to write
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: 
*            Fill the specified area of the EEPROM with the specified value.   
*               
****************************************************************************/
void EepromMemSet (uint16 u16Address, uint8 uLength, uint8 Val);

#else // DCT2G4_EEPROM

extern void EepromInit(void);
extern void EepromWrite(uint16 u16Address, uint16 uLength, uint8 *pData);
extern void EepromRead(uint16 u16Address, uint16 uLength, uint8 *pData);
extern void EepromWriteByte(uint16 u16Address, uint8 uData);
extern uint8 EepromReadByte(uint16 u16Address);

#endif

extern uint8 EepromPresentSize; // indicates if hardcodevalues is used in stead of eepromreads

#endif


/***************************************************************************\
* End of Module
\***************************************************************************/



