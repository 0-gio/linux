/****************************************************************************
*  Program/file: EMUEPROM.C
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
*   This file implements the Eeprom API, and the EEPROM write transaction
*   handling.
*
*
*
****************************************************************************/

/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"

// Interfaces
#include "driver/os_src/eeprom.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

// Product includes
#include <linux/string.h>
#include "driver/os_src/error.h"
#include "driver/os_src/portdef.h"

#if defined(__KERNEL__)
#include <linux/module.h>
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#include <linux/fs.h>
#include <linux/file.h>
#include <asm/uaccess.h>
#endif

/* #include <stdio.h> */
/****************************************************************************
*                              Macro definitions
****************************************************************************/
#ifndef EEPROM_WRITE_DELAY
  #define EEPROM_WRITE_DELAY (0x2) // Time between spooling of two transactions in kernel ticks.
#endif

#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
  // The EEPROM_DEFAULT_DEFINITIONS is an old define, which is not used any more.
  // It is only keept for compatibility
#else
  #ifndef EEPROM_DEFAULT_DEFINITIONS
    #define EEPROM_DEFAULT_DEFINITIONS        // Use to define EEPROM default values in eedef.h
  #endif
#endif

#define EEPROM_MEMSET_CHUNK_SIZE 4*EEPROM_BLOCK_SIZE

#ifndef PROJCFG_EEPROM_RESET_VALUE
  #define EEPROM_RESET_VALUE 0xFF
#else
  #define EEPROM_RESET_VALUE PROJCFG_EEPROM_RESET_VALUE
#endif

#ifndef FLASH
  // Not all compilers automatically places const data in flash memory.
  // Therefore the FLASH modifier is added. Define FLASK in RtxDef.h
  // If not defined, everything works as normal.
  #define FLASH
#endif

#ifndef PROJCFG_EEPROM_MEMMAP_AREAS
  #define PROJCFG_EEPROM_MEMMAP_AREAS 1
  FLASH const EepromResetMemMapAreaType projcfgEepromResetMemMap [] = {
              0, EEPROM_SIZE-1 };
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef struct EepromTransactionTypeTag
{
  struct EepromTransactionTypeTag *pNextTransaction;
  uint16 u16Address;
  uint8  uData[1]; // Note the array may actually be larger but is always atleast of size 1
} ___linux_packed___ EepromTransactionType;

#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
typedef struct EepromDefaultType
{
  uint16 EepromAddress;
  uint16 DataLength;
  EepromUpdateType EepromUpdate;
  uint8  Data[1]; // Note the array may actually be larger but is always atleast of size 1
} ___linux_packed___ EepromDefaultType;
#else
typedef struct EepromDefaultType
{
  uint16 EepromAddress;
  uint8  DataLength;
  EepromUpdateType EepromUpdate;
  uint8  Data[1]; // Note the array may actually be larger but is always atleast of size 1
} ___linux_packed___ EepromDefaultType;
#endif

/****************************************************************************
*                            Global variables/const
****************************************************************************/
uint8  *emu_eeprom_data      = 0;
uint32 extensionEepromLength = 0;

uint8 nrEepTrans=0;
uint8 maxNrEepTrans=0;

static EepromUpdateType EepromCurrentUpdate; // The UpdateType currently in progress
static uint8 EepromResetIndex;               // Used during resetting flash
#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
static uint8 EepromMemSetIndex;
static uint8 EepromMemSetValue;              // Used during resetting flash
static boolean EepromUseMemSetVal;
#endif
#ifdef USE_EEPROM_STRUCTURE_LAYOUT
static uint16 EepromDefWriteIndex;
#else
static uint8 *pEepromDefault;                // Pointer to next default value
#endif


#ifdef EEPROM_DETECT_SIZE
  uint8 EepromPresentSize = 0;
#endif
/****************************************************************************
*                            Local variables/const
****************************************************************************/
#ifdef USE_VARIANT_DEFAULT
static VariantType EeCountryId = NUMBER_OF_VARIANTS;
#endif
/****************************************************************************
*                          Local Function prototypes
****************************************************************************/

/****************************************************************************
*                                Implementation
****************************************************************************/
#define PathAndFilenameEeprom "/var/flash/dect_eeprom"
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
static unsigned int EepromLoadFile
( char*                         Filename,
  unsigned char*                Buffer,
  unsigned int                  SizeOfBuffer
)
{
    struct file                 *FilePointer;
    unsigned int                TotalBytesRead;
    mm_segment_t                OldFs;

    FilePointer = filp_open(Filename, O_RDONLY, 0);
    if (IS_ERR(FilePointer))
    {
        DEB_TRC("[EepromLoadFile] FileOpen(%s) failed\n", Filename);
        return 0;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (FilePointer->f_op->read == NULL)
    {
        DEB_TRC("[EepromLoadFile] FileRead(%s) failed\n", Filename);
        filp_close(FilePointer, NULL);
        return 0;
    }
    /* Disable parameter checking */
    OldFs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    FilePointer->f_pos = 0;
    TotalBytesRead = FilePointer->f_op->read(FilePointer, Buffer, SizeOfBuffer, &FilePointer->f_pos);
    if (TotalBytesRead != SizeOfBuffer)
    {
        DEB_TRC("[EepromLoadFile] FileRead(%s) too short\n", Filename);
        filp_close(FilePointer, NULL);
        return 0;
    }
    set_fs(OldFs);
    /* Close the file */
    filp_close(FilePointer, NULL);
    return TotalBytesRead;
}
#endif // PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
static unsigned int EepromSaveFile
( char*                         Filename,
  unsigned char*                Buffer,
  unsigned int                  SizeOfBuffer
)
{
    struct file                 *FilePointer;
    unsigned int                TotalBytesWrite;
    mm_segment_t                OldFs;

    FilePointer = filp_open(Filename, O_WRONLY | O_CREAT, 0660);
    if (IS_ERR(FilePointer))
    {
        DEB_TRC("[avm_save_load_eepromfile] FileOpen(%s) failed\n", Filename);
        return 0;
    }
    /* Schreibzugriff auf File(system) erlaubt? */
    if (FilePointer->f_op->write == NULL)
    {
        DEB_TRC("[avm_save_load_eepromfile] FileWrite(%s) failed\n", Filename);
        filp_close(FilePointer, NULL);
        return 0;
    }
    /* Disable parameter checking */
    OldFs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an schreiben */
    FilePointer->f_pos = 0;
    TotalBytesWrite = FilePointer->f_op->write(FilePointer, Buffer, SizeOfBuffer, &FilePointer->f_pos);
    if (TotalBytesWrite != SizeOfBuffer)
    {
        DEB_TRC("[EepromSaveFile] FileWrite(%s) too short\n", Filename);
        set_fs(OldFs);
        filp_close(FilePointer, NULL);
        return 0;
    }
    set_fs(OldFs);
    /* Close the file */
    filp_close(FilePointer, NULL);
    return TotalBytesWrite;
}
#endif // PROTOCOL_AVM_EXT
/****************************************************************************
*  FUNCTION: EepromInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Initilize HW and Read Shadow Data
****************************************************************************/
void EepromInit( void)
{
  /* EEPROM_INIT_HW(); */

#ifdef EEPROM_DETECT_SIZE
  EepromPresentSize = EEPROM_DETECT_SIZE();
#endif

#ifndef DO_NOT_USE_EEPROM_SHADOW
  // Read EEPROM_SHADOW_SIZE bytes into shadow array.
  /* EEPROM_READ_HW( EEPROM_SHADOW_START, EEPROM_SHADOW_SIZE, EepromShadowData ); */
#endif
#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
  EepromMemSetIndex     = 0;
  EepromMemSetValue     = EEPROM_RESET_VALUE;
  EepromMemSetValue     = FALSE;
#endif

#if defined( USE_EEPROM_EMULATION)
    if ( !emu_eeprom_data)
        emu_eeprom_data = Alloc( EMUEPROM_SIZE);
    if ( emu_eeprom_data)
    {
        uint8 Ipui_5[5], Ipui_6[5];
        uint8 Uak[16];
            
        if ( EepromLoadFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE) != EMUEPROM_SIZE)
        {
            DEB_TRC("-----------EepromWriteDefaults-----\n");

            EepromWriteDefaults( EEPROM_FACTORY_VAL, FALSE, FALSE);
            EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE);
        } 
            
        /* Kompatibilitaet zu 4er Handset Version: neue Handgerate auf 0xff */
        EepromRead (EENIR_OFFS(Ipui_5), sizeof (Ipui_5), Ipui_5);
        EepromRead (EENIR_OFFS(Ipui_6), sizeof (Ipui_6), Ipui_6);
        
        if ( !memcmp( Ipui_5, "\x0\x0\x0\x0\x0", sizeof (Ipui_5)) &&
             !memcmp (Ipui_6, "\x0\x0\x0\x0\x0", sizeof (Ipui_6))) 
        {
            memset( Ipui_5, 0xff, sizeof( Ipui_5));
            memset( Uak, 0xff, sizeof( Uak));
            EepromWrite (EENIR_OFFS(Ipui_5), sizeof(Ipui_5), Ipui_5);
            EepromWrite (EENIR_OFFS(Ipui_6), sizeof(Ipui_5), Ipui_5);
            EepromWrite (EENIR_OFFS(Uak_5), sizeof(Uak), Uak);
            EepromWrite (EENIR_OFFS(Uak_6), sizeof(Uak), Uak);
        }

        memcpy( ( uint8 *)&extensionEepromLength, &emu_eeprom_data[EEPROM_EXTENSION_LENGTH-EMUEPROM_START], sizeof( uint32));
        if ( extensionEepromLength && ( extensionEepromLength != 0xFFFFFFFFL))
        {
            uint8 *emu_eeprom_data_temp = Alloc( EMUEPROM_SIZE + extensionEepromLength);

            if ( !emu_eeprom_data_temp)
                extensionEepromLength = 0;
            else
            {
                if ( EepromLoadFile( PathAndFilenameEeprom, emu_eeprom_data_temp, EMUEPROM_SIZE + extensionEepromLength) == ( EMUEPROM_SIZE + extensionEepromLength))
                {
                    Free( emu_eeprom_data);
                    emu_eeprom_data = emu_eeprom_data_temp;
                }
                else
                {
                    Free( emu_eeprom_data_temp);
                    extensionEepromLength = 0;
                }
            }

            if ( !extensionEepromLength)
            {
                memcpy( &emu_eeprom_data[EEPROM_EXTENSION_LENGTH-EMUEPROM_START], ( uint8 *)&extensionEepromLength, sizeof( uint32));
                EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE);
            }      
        }
    }
#endif
}

void EepromDeinit( void)
{
    if ( emu_eeprom_data)
    {
        Free( emu_eeprom_data);
        emu_eeprom_data = 0;
    }
}

/****************************************************************************
* Name      : EepromCacheEmpty(void)
* Input     :
*---------------------------------------------------------------------------
* Description: Returns TRUE if cache is empty else FALSE is returned.
****************************************************************************/
//boolean EepromCacheEmpty(void)
//{
//  return(TRUE); // FINISHED
//}

/****************************************************************************
*  FUNCTION: EepromWrite
*
*  INPUTS  : u16Address,  Address in EEPROM to write to
*            uLength,     Length of data chunk
*            pData,       Pointer to data to write
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Writes a chunk of data of length uLength to address u16Address
*               from pData
****************************************************************************/
void EepromWrite(uint16 u16Address, uint8 uLength, uint8 *pData)
{
    uint16 u16EndAddress,i;

    if ( emu_eeprom_data)
    {
        u16EndAddress = u16Address + uLength;

        // Check if write request is outside eeprom size
        if(u16EndAddress > EEPROM_SIZE)
        {
           DEB_TRC("Error_RunTimeError(ERROR_EEPROM_WRONG_WRITE_ADR)");
        }

        /* DEB_TRC("EMUEPROM write 0x%04x: (%u) ", u16Address, uLength ); */

        // Update shadowed memory if necessary.
        for ( i=u16Address; i<u16EndAddress; i++ )
        {
          // Is address i within the shadowed area ?
          if ( ( ((int16)i) >= EMUEPROM_START) &&
               ( ((int16)i) < ( EMUEPROM_START + EMUEPROM_SIZE )))
          {
            emu_eeprom_data[i-EMUEPROM_START] = pData[i-u16Address]; // Write data to shadow
            /* DEB_ERR( "0x%02x ", pData[i-u16Address] ); */
          }
          else
          {
            DEB_TRC("Error_RunTimeError(ERROR_EEPROM_WRONG_WRITE_ADR)");
          }
        }
        /* DEB_ERR( "\n"); */

        if ( extensionEepromLength)
        { 
            memcpy( &emu_eeprom_data[EEPROM_EXTENSION_LENGTH-EMUEPROM_START], ( uint8 *)&extensionEepromLength, sizeof( uint32));
            EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE + extensionEepromLength);
        }
        else
            EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE);
    }          
}

uint8 EepromExpandExtSize( uint16 expandSize)
{
    uint32 newExtensionEepromLength;
    uint8  *new_eeprom_data;
    
    DEB_ERR( "expand size %d %d\n", extensionEepromLength, expandSize);
    
    newExtensionEepromLength = extensionEepromLength + expandSize;
    new_eeprom_data = Alloc( EMUEPROM_SIZE + newExtensionEepromLength);
    if ( new_eeprom_data)
    {
        memcpy( new_eeprom_data, emu_eeprom_data, EMUEPROM_SIZE + extensionEepromLength);
        memset( new_eeprom_data + ( EMUEPROM_SIZE + extensionEepromLength), 0, newExtensionEepromLength - extensionEepromLength);
        Free( emu_eeprom_data);
        emu_eeprom_data       = new_eeprom_data;
        extensionEepromLength = newExtensionEepromLength;
        return 0; // OK
    }
    return 1; // no memory
}

uint8 EepromReadExtRecord( uint16 recordNumber, uint8 *recordLength, uint8 **recordData)
{
    uint16 indexRecord = 0;
    uint16 indexData   = 0;

    if ( extensionEepromLength >= sizeof( uint16))
    {
        while ( ( indexRecord <= recordNumber) 
             && ( extensionEepromLength >= *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]))
             && ( *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) >= ( indexData + sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData])))
        {
            // DEB_ERR( "r dump %*B\n", extensionEepromLength, &emu_eeprom_data[EMUEPROM_SIZE]);
            DEB_ERR( "r record %d %d, %d %d %d\n", 
                     indexRecord, 
                     indexData, 
                     extensionEepromLength, 
                     *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]), 
                     emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);

            if ( indexRecord == recordNumber)
            { 
                if ( recordLength)
                    *recordLength = emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData];
                if ( recordData)
                    *recordData = &emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData+sizeof(uint8)];
            
                // if ( recordLength && recordData)
                //    DEB_ERR( "r dump %*B\n", *recordLength, *recordData);
                
                return 0; // OK
            }

            indexRecord++;
            indexData += ( sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);
        }
    
        DEB_ERR( "record %d not found (too less records, or last record corrupted)\n", recordNumber);
    
        return 2; // record not found (too less records, or last record corrupted)
    }
    
    DEB_ERR( "record %d not found (no records)\n", recordNumber);
    
    return 1; // record not found (no records)
}

uint8 EepromAppendExtRecord( uint8 recordLength, uint8 *recordData)
{
    uint8 *expDataPtr;

    if ( !extensionEepromLength)
    { 
        if ( !EepromExpandExtSize( sizeof( uint16)))
            *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) = 0; 
    }
    
    if ( extensionEepromLength)
    {
        if ( !EepromExpandExtSize( sizeof( uint8) + recordLength))
        {
            *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) += ( sizeof( uint8) + recordLength);
            
            expDataPtr = &emu_eeprom_data[(EMUEPROM_SIZE+extensionEepromLength)-(sizeof(uint8)+recordLength)];
            expDataPtr[0] = recordLength;
            memcpy( &expDataPtr[1], recordData, recordLength);
                
            // DEB_ERR( "w dump %*B\n", extensionEepromLength, &emu_eeprom_data[EMUEPROM_SIZE]);

            memcpy( &emu_eeprom_data[EEPROM_EXTENSION_LENGTH-EMUEPROM_START], ( uint8 *)&extensionEepromLength, sizeof( uint32));
            EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE + extensionEepromLength);
            return 0; // OK
        }      
        return 2; // extension record not possible 
    }
    return 1; // extension area not available 
}

uint8 EepromDeleteExtRecord( uint16 recordNumber)
{
    uint16 indexRecord = 0;
    uint16 indexData   = 0;

    if ( extensionEepromLength >= sizeof( uint16))
    {
        while ( ( indexRecord <= recordNumber) 
             && ( extensionEepromLength >= *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]))
             && ( *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) >= ( indexData + sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData])))
        {
            // DEB_ERR( "r dump %*B\n", extensionEepromLength, &emu_eeprom_data[EMUEPROM_SIZE]);
            DEB_ERR( "d record %d %d, %d %d %d\n", 
                     indexRecord, 
                     indexData, 
                     extensionEepromLength, 
                     *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]), 
                     emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);

            if ( indexRecord == recordNumber)
            { 
                memcpy( &emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData+sizeof(uint8)+emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]],
                        &emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData],
                        *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) - ( indexData + sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]));
                *( ( uint16 *)&emu_eeprom_data[EMUEPROM_SIZE]) -= ( sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);
                extensionEepromLength                          -= ( sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);

                memcpy( &emu_eeprom_data[EEPROM_EXTENSION_LENGTH-EMUEPROM_START], ( uint8 *)&extensionEepromLength, sizeof( uint32));
                EepromSaveFile( PathAndFilenameEeprom, emu_eeprom_data, EMUEPROM_SIZE + extensionEepromLength);
                return 0; // OK
            }

            indexRecord++;
            indexData += ( sizeof( uint8) + emu_eeprom_data[EMUEPROM_SIZE+sizeof(uint16)+indexData]);
        }
    
        DEB_ERR( "record %d not found (too less records, or last record corrupted)\n", recordNumber);
    
        return 2; // record not found (too less records, or last record corrupted)
    }
    
    DEB_ERR( "record %d not found (no records)\n", recordNumber);
    
    return 1; // record not found (no records)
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
*               u16Address into the RAM area pointed to by pData. The write
*               transaction queue is to checked for newer data. If there is
*               newer data in the transaction queue data is read from the
*               transaction
****************************************************************************/
void EepromRead(uint16 u16Address, uint8 uLength, uint8 *pData)
{
    uint16 u16EndAddress;
        
    if ( emu_eeprom_data)
    {
        // Is required data in shadow area
        u16EndAddress = u16Address + uLength;

        // Check if write request is outside eeprom size
        if(u16EndAddress > EEPROM_SIZE)
        {
           DEB_TRC("Error_RunTimeError(ERROR_EEPROM_WRONG_READ_ADR, %u, %u)\n",
              u16Address, uLength);
        }

        // Read data from shadowed memory if present
        if ( ( ((int16)u16Address) >= EMUEPROM_START) &&
             ( ((int16)u16EndAddress) < (EMUEPROM_START+EMUEPROM_SIZE)) )
        {
          // Read from shadowed data ( () in expr are necesarry due to some compiler bug. MLA+CM)
          memcpy( pData, ( void * ) ( emu_eeprom_data + (u16Address-EMUEPROM_START)), uLength );
        }
        else
        {
          // Read Block in EEPROM (MAY BLOCK FOR UP TO +20 ms)
          DEB_TRC("Error_RunTimeError(ERROR_EEPROM_WRONG_READ_ADR), %u\n",
              u16Address);
        }
    }
}

#if defined(USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT) || defined(USE_EEPROM_EXTENDED_DEFAULT_TYPE)

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
//void EepromSetMemSetValue (uint8 Val)
//{
//  EepromMemSetValue = Val;
//}

static void EepromCheckExtendedMemSetValue(void)
{
  if (EepromCurrentUpdate & EEPROM_DEFAULT_MEMSET_VAL)
  {
    EepromUseMemSetVal = TRUE;
  }
  else
  {
    EepromUseMemSetVal = FALSE;
  }
}

/****************************************************************************
*  FUNCTION: EepromGetExtendedUpdateTypeResult
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
boolean EepromGetExtendedUpdateTypeResult(EepromUpdateType EepromUpdate)
{
  // Is this of wanted type?
  if ( (EepromCurrentUpdate & EEPROM_BOTH_VAL) && ( (EepromUpdate & EepromCurrentUpdate & EEPROM_BOTH_VAL) == (EepromCurrentUpdate & EEPROM_BOTH_VAL)))
  {
    // Is this of wanted Level?
    if(((EepromUpdate        & EEPROM_DEFAULT_LEVELALL_VAL) == EEPROM_DEFAULT_LEVELALL_VAL) ||
       ((EepromCurrentUpdate & EEPROM_DEFAULT_LEVELALL_VAL) == EEPROM_DEFAULT_LEVELALL_VAL))
    {
      return(TRUE);
    }
    else
    {
      if(EepromCurrentUpdate & EEPROM_DEFAULT_LEVELALL_VAL) // EepromCurrentUpdate has a level information
      {
        // If EepromUpdate is a bit member of EepromCurrentUpdate, the field will be defaulted.
        // Note!! Only default fields with specified level will be defaulted
        // You CANNOT mix using default fields without DefaultLevels and with DefaultLevels.
        if(EepromUpdate & EepromCurrentUpdate & EEPROM_DEFAULT_LEVELALL_VAL )
        {
          return(TRUE);
        }
        else
        {
          return(FALSE);
        }
      }
      else  // EepromCurrentUpdate has NO level information
      {
        // EepromUpdate must have NO level information or the EEPROM_DEFAULT_LEVELALL_VAL level information
        if(!(EepromUpdate & EEPROM_DEFAULT_LEVELALL_VAL))
        {
          return(TRUE);
        }
        else
        {
          return(FALSE);
        }
      }
    }
  }
  else
  {
    return(FALSE);
  }
}

#endif
//****************************************************************************
#ifdef USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT
static boolean EepromWriteNextExtendedStructureDefault(void)
{
  boolean Result;

  // Is this of wanted type?
  Result = EepromGetExtendedUpdateTypeResult(((DefaultExtendedStructArrType *)pEepromDefault)->UpdateType);
  if ( Result )
  {
    // Yes - do process
    if(EepromUseMemSetVal)
    {
      EepromMemSet ((uint16)(((DefaultExtendedStructArrType *)pEepromDefault)->Addr), (uint8)(((DefaultExtendedStructArrType *)pEepromDefault)->Length), EepromMemSetValue);
    }
    else
    {
      EepromWrite ((uint16)(((DefaultExtendedStructArrType *)pEepromDefault)->Addr), (uint8)(((DefaultExtendedStructArrType *)pEepromDefault)->Length), (uint8*)((DefaultExtendedStructArrType *)pEepromDefault)->DefaultStructAddr);
    }
  }
  // Prepare next
  pEepromDefault += sizeof(DefaultExtendedStructArrType);
  return(Result);

}
#endif
//****************************************************************************
#ifdef USE_EEPROM_EXTENDED_DEFAULT_TYPE
static boolean EepromWriteNextExtendedDefault(void)
{
  boolean Result;

  // Is this of wanted type?
  Result = EepromGetExtendedUpdateTypeResult(((EepromDefaultType *)pEepromDefault)->EepromUpdate);
  if ( Result )
  {
    if (((EepromDefaultType *)pEepromDefault)->EepromUpdate & EEPROM_DEFAULT_FILL_VAL)
    {
      // Yes - do process
      if(((EepromDefaultType *)pEepromDefault)->DataLength > 0x80)
      {
        if(EepromMemSetIndex)
        {
          uint16 TmpLength = ((EepromDefaultType *)pEepromDefault)->DataLength;
          TmpLength -= EepromMemSetIndex*0x80;
          if(TmpLength > 0x80)
          {
            if(EepromUseMemSetVal)
            {
              EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress+EepromMemSetIndex*0x80), 0x80, EepromMemSetValue);
            }
            else
            {
              EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress+EepromMemSetIndex*0x80), 0x80, (uint8)(((EepromDefaultType *)pEepromDefault)->Data[0]));
            }
            EepromMemSetIndex++;
          }
          else
          {
            if(EepromUseMemSetVal)
            {
              EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress+EepromMemSetIndex*0x80), (uint8)TmpLength, EepromMemSetValue);
            }
            else
            {
              EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress+EepromMemSetIndex*0x80), (uint8)TmpLength, (uint8)(((EepromDefaultType *)pEepromDefault)->Data[0]));
            }
            EepromMemSetIndex = 0;
            // and prepare next; Note: When EEPROM_DEFAULT_FILL_VAL specified data content is 0x01 long
            // To align into the uint16 const table you need to add 1 if DataLength is Odd therefor 2 is used and not 1.
            pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + 0x02;
          }

        }
        else
        {
          EepromMemSetIndex++;
          if(EepromUseMemSetVal)
          {
            EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), 0x80, EepromMemSetValue);
          }
          else
          {
            EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), 0x80, (uint8)(((EepromDefaultType *)pEepromDefault)->Data[0]));
          }
        }

      }
      else
      {
        if(EepromUseMemSetVal)
        {
          EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), (uint8)((EepromDefaultType *)pEepromDefault)->DataLength, EepromMemSetValue);
        }
        else
        {
          EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), (uint8)((EepromDefaultType *)pEepromDefault)->DataLength, (uint8)(((EepromDefaultType *)pEepromDefault)->Data[0]));
        }
        // and prepare next; Note: When EEPROM_DEFAULT_FILL_VAL specified data content is 0x01 long
        // To align into the uint16 const table you need to add 1 if DataLength is Odd therefor 2 is used and not 1.
        pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + 0x02;
      }
    }
    else
    {
      // Yes - do process
      if(EepromUseMemSetVal)
      {
        EepromMemSet ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), (uint8)((EepromDefaultType *)pEepromDefault)->DataLength, EepromMemSetValue);
      }
      else
      {
        EepromWrite ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), (uint8)((EepromDefaultType *)pEepromDefault)->DataLength, &(((EepromDefaultType *)pEepromDefault)->Data[0]));
      }
      // and prepare next; To align into the uint16 const table you need to add 1 if DataLength is Odd
      pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + ((EepromDefaultType *)pEepromDefault)->DataLength + (((EepromDefaultType *)pEepromDefault)->DataLength & 0x01);
    }
    return(TRUE);
  }
  else
  {
    if (((EepromDefaultType *)pEepromDefault)->EepromUpdate & EEPROM_DEFAULT_FILL_VAL)
    {
      // Try next; Note: When EEPROM_DEFAULT_FILL_VAL specified data content is 0x01 long
      // To align into the uint16 const table you need to add 1 if DataLength is Odd therefor 2 is used and not 1.
      pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + 0x02;
    }
    else
    {
      // Try next; To align into the uint16 const table you need to add 1 if DataLength is Odd
      pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + ((EepromDefaultType *)pEepromDefault)->DataLength + (((EepromDefaultType *)pEepromDefault)->DataLength & 0x01);
    }
    return(FALSE);
  }
}

#else //USE_EEPROM_EXTENDED_DEFAULT_TYPE

//****************************************************************************
//static boolean EepromWriteNextDefault(void)
//{
//  // Is this of wanted type?
//  if (((EepromDefaultType *)pEepromDefault)->EepromUpdate == EepromCurrentUpdate ||
//      ((EepromDefaultType *)pEepromDefault)->EepromUpdate == EEPROM_BOTH_VAL)
//  {
//    // Yes - do process
//    EepromWrite ((uint16)(((EepromDefaultType *)pEepromDefault)->EepromAddress), (((EepromDefaultType *)pEepromDefault)->DataLength), &(((EepromDefaultType *)pEepromDefault)->Data[0]));
//    // and prepare next
//    pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + ((EepromDefaultType *)pEepromDefault)->DataLength;
//    return(TRUE);
//  }
//  else
//  {
//    // Try next
//    pEepromDefault += OFFSETOF(EepromDefaultType, Data[0]) + ((EepromDefaultType *)pEepromDefault)->DataLength;
//    return(FALSE);
//  }
//}
#endif //USE_EEPROM_EXTENDED_DEFAULT_TYPE

/****************************************************************************
*  FUNCTION: EepromWriteByte
*
*  INPUTS  : u16Address,  Address in EEPROM to write to
*            uData,       the byte to write
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Writes one byte to address u16Address.
****************************************************************************/
void EepromWriteByte(uint16 u16Address, uint8 uData)
{
  EepromWrite(u16Address, 1, &uData);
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
uint8 EepromReadByte(uint16 u16Address)
{
  uint8 uData;
  EepromRead(u16Address, 1, &uData);
  return (uData);

}

/****************************************************************************
*  FUNCTION: EepromWriteDefaults
*
*  INPUTS  : EepromUpdate   - specifies what type of elements in EepromDefaults to update
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: EepromDefault points to an array of uint8 which is build to match
*               a number of EepromDefautTypes.
*               Please notice that EepromDefaulType can vary in length - therefor the
*               array has to be defined as an uint8 array
*               Last EepromDefaultType must be followed by two null bytes (indication an
*               EEPROM address of NULL)
****************************************************************************/
void EepromWriteDefaults (EepromUpdateType EepromUpdate, uint8 PerformSWReset, uint8 PerformResetBeforeWrite)
{
  UNUSED_PARAM(PerformSWReset);
  if ( PerformResetBeforeWrite )
  {
    EepromResetIndex = 0;
    while ( EepromResetIndex < PROJCFG_EEPROM_MEMMAP_AREAS )
    {
      EepromMemSet ( projcfgEepromResetMemMap[EepromResetIndex].StartAddr,
                     projcfgEepromResetMemMap[EepromResetIndex].EndAddr-projcfgEepromResetMemMap[EepromResetIndex].StartAddr +1,
                     EEPROM_RESET_VALUE);
      EepromResetIndex++;  // Prepare next area for spooler routine
    }
  }
  // Get first default value
  pEepromDefault = (uint8 *)&EepromDefaults;
  EepromCurrentUpdate  = EepromUpdate;

  // Check for more def. values not yet processed
  while ( ((EepromDefaultType *)pEepromDefault)->DataLength > 0 )
  {
    EepromWriteNextExtendedDefault();
  }
  pEepromDefault = (uint8 *)&DefaultExtendedStructAddrArr;

  // Check for more def. values not yet processed
  while ( ((DefaultExtendedStructArrType *)pEepromDefault)->Length > 0 )
  {
    EepromWriteNextExtendedStructureDefault();
  }
  // End of def. values reached
  #ifdef USE_VARIANT_DEFAULT
  if(EeCountryId != NUMBER_OF_VARIANTS)
  {
    pEepromDefault = (uint8 *)&VariantDefaulfStructAddrArr[EeCountryId];
    // Check for more def. values not yet processed
    while ( ((DefaultExtendedStructArrType *)pEepromDefault)->Length > 0 )
    {
      EepromWriteNextExtendedStructureDefault();
    }
    // End of def. values reached
    EeCountryId = NUMBER_OF_VARIANTS;
  }
  #endif //USE_VARIANT_DEFAULT

  #if defined(USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT) || defined(USE_EEPROM_EXTENDED_DEFAULT_TYPE)
  EepromCheckExtendedMemSetValue();
  #endif
}

//****************************************************************************
void EepromMemSet (uint16 u16Address, uint8 uLength, uint8 Val)
{
  uint8 MemArray[EEPROM_MEMSET_CHUNK_SIZE];

  // Initialize array
  memset (MemArray,Val, EEPROM_MEMSET_CHUNK_SIZE);

  while (uLength > 0)
  {
    if ( uLength > EEPROM_MEMSET_CHUNK_SIZE )
    {
      EepromWrite (u16Address, EEPROM_MEMSET_CHUNK_SIZE, MemArray);
      u16Address +=EEPROM_MEMSET_CHUNK_SIZE;
      uLength -=EEPROM_MEMSET_CHUNK_SIZE;
    }
    else
    {
      EepromWrite (u16Address, uLength, MemArray);
      uLength=0;
    }
  }
}

#ifdef EEPROM_VERSION_UPDATE
/****************************************************************************
*  FUNCTION: EepromVersionUpdate
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: EepromVersionUpdate can be used to handle update of EEPROM
*               values on devices getting new SW version without being
*               (re-)configured in production
*
*               projcfgEepromVersionUpdate is a custom function taken care of
*               updating EEPROM values for a specific version. It must return
*               TRUE if device has to be rebooted after update.
*
****************************************************************************/
//void EepromVersionUpdate()
//{
//  uint8 PrevVersion=EepromReadByte(EEPROM_VERSION_UPDATE);
//
//  if  ( PrevVersion == 0xFF)
//  {
//    // It is probably first time this SW is included
//    PrevVersion=0;
//    EepromWriteByte(EEPROM_VERSION_UPDATE,0);
//  }
//  while (PrevVersion < UPDATE_EEPROM_CURRENT_VERSION)
//  {
//    uint8 DoReset;
//
//    PrevVersion++;
//    DoReset=projcfgEepromVersionUpdate(PrevVersion);
//    EepromWriteByte(EEPROM_VERSION_UPDATE, PrevVersion);
//    if (DoReset)
//    {
//      PROJCFG_SW_RESET_FUNCTION();
//    }
//  }
//}
#endif
#ifdef USE_VARIANT_DEFAULT
/****************************************************************************
*  FUNCTION: SetEeCountryId
*
*  INPUTS  : Country Id
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Set witch country parameters to use for default
*
****************************************************************************/
//void SetEeCountryId(VariantType CountryId)
//{
//    EeCountryId = CountryId;
//}
#endif
/***************************************************************************\
* End of Module
\***************************************************************************/



