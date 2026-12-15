/****************************************************************************
*  file: uni_xbc.h
*
*  DESCRIPTION: universal XBC state machine
*
****************************************************************************/

#if defined( SC14488)
    #define STUB_DEBUG_UNI_BLD
#endif

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

#include <kernel.h>
// Interfaces
#include <eeprom.h>
#include <ipcm.h>

#include <rf_def_fp.h>
#include <bmcintf_f.h>
#include <fpslotsw.h>
#include <interrup.h>

#include <dsp_dat.h>
#include <string.h>
#include <serial.h>

#include <build_fp.h>
#include <fp_xbc.h>
#include <uni_bld.h>
#include <uni_xbc.h>

#ifdef EMULATOR
#include <stdio.h>
#endif

#if defined( SC14480) || defined( SC14488) || defined( SC14441)
    #include <488\bmcprg_f.h>
#endif
#include <uni_bmch.h>
#include <uni_bmcp.h>

#if defined( SC14488)
    #undef  PRINTF
    #define PRINTF serial_printf
#endif

#define LMX_TX_SI_REG                                                   0x06
#define LMX_RX_SI_REG                                                   0x07

#define SC_TX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_SYNTH_TIME          16
#define SC_TX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME       ( SC_DIP_SYNTH_OFFSET_TIME + 1 + SC_TX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_SYNTH_TIME)

#define SC_RX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_SYNTH_TIME          18
#define SC_RX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME       ( SC_DIP_SYNTH_OFFSET_TIME + 1 + SC_RX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_SYNTH_TIME)

#if defined( SC14434)

    #define LMX_TX_SLOT_START_RELATIVE_TO_SYNTH                             ( ( uint8)( ( ( 480 - SC_TX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME) / 8) - 6))
    // #define LMX_TX_SLOT_DUMMY_BEARER_LENGTH                                 ( ( uint8)( ( 160 / 8) + 1))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_DUMMY                         ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_DUMMY_BEARER_LENGTH))
    #define LMX_TX_SLOT_FULL_SLOT_LENGTH                                    ( ( uint8)( ( 480 / 8) + 2))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_FULL                          ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_FULL_SLOT_LENGTH))
    #define LMX_TX_SLOT_LONG_SLOT_LENGTH                                    ( ( uint8)( ( ( 480 + 320) / 8) + 2))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_LONG                          ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_LONG_SLOT_LENGTH))

    #define LMX_RX_SLOT_START_RELATIVE_TO_SYNTH                             ( ( uint8)( ( ( 480 - SC_RX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME) / 8) - 7))
    #define LMX_RX_SLOT_FULL_SLOT_LENGTH                                    ( ( uint8)( ( 480 / 8) + 3))
    #define LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_FULL                          ( ( uint8)( LMX_RX_SLOT_START_RELATIVE_TO_SYNTH + LMX_RX_SLOT_FULL_SLOT_LENGTH))
    #define LMX_RX_SLOT_LONG_SLOT_LENGTH                                    ( ( uint8)( ( ( 480 + 320) / 8) + 3))
    #define LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_LONG                          ( ( uint8)( LMX_RX_SLOT_START_RELATIVE_TO_SYNTH + LMX_RX_SLOT_LONG_SLOT_LENGTH))
    #define LMX_RX_SLOT_PROLONG_END_FOR_LOCK_NEW                            ( ( uint8)( ( 480 / 8) * 3))

#elif defined( SC14480) || defined ( SC14488) || defined ( SC14441)

    #define LMX_TX_SLOT_START_RELATIVE_TO_SYNTH                             ( ( uint8)( ( ( 480 - SC_TX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME) / 8) - 6))
    // #define LMX_TX_SLOT_DUMMY_BEARER_LENGTH                                 ( ( uint8)( ( 160 / 8) + 1))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_DUMMY                         ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_DUMMY_BEARER_LENGTH))
    #define LMX_TX_SLOT_FULL_SLOT_LENGTH                                    ( ( uint8)( ( 480 / 8) + 1))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_FULL                          ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_FULL_SLOT_LENGTH))
    #define LMX_TX_SLOT_LONG_SLOT_LENGTH                                    ( ( uint8)( ( ( 480 + 320) / 8) + 1))
    #define LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_LONG                          ( ( uint8)( LMX_TX_SLOT_START_RELATIVE_TO_SYNTH + LMX_TX_SLOT_LONG_SLOT_LENGTH))

    #define LMX_RX_SLOT_START_RELATIVE_TO_SYNTH                             ( ( uint8)( ( ( 480 - SC_RX_DIP_BURST_MODE_CONTROL_REG_WRITTEN_IN_PRE_SLOT_TIME) / 8) - 7))
    #define LMX_RX_SLOT_FULL_SLOT_LENGTH                                    ( ( uint8)( ( 480 / 8) + 2))
    #define LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_FULL                          ( ( uint8)( LMX_RX_SLOT_START_RELATIVE_TO_SYNTH + LMX_RX_SLOT_FULL_SLOT_LENGTH))
    #define LMX_RX_SLOT_LONG_SLOT_LENGTH                                    ( ( uint8)( ( ( 480 + 320) / 8) + 2))
    #define LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_LONG                          ( ( uint8)( LMX_RX_SLOT_START_RELATIVE_TO_SYNTH + LMX_RX_SLOT_LONG_SLOT_LENGTH))
    #define LMX_RX_SLOT_PROLONG_END_FOR_LOCK_NEW                            ( ( uint8)( ( 480 / 8) * 3))

#endif

uint8                            shiftPhysicalSlotNumber = 0;
struct SC_BMC_InstanceControlSet bmcControlSet[SC_BMC_NUMBER_OF_INSTANCE_SETS];

uint8 SC_GET_INSTANCE_FROM_SLOT( uint8 slotNumber)
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( ( slotNumber & ~0x01) == bmcControlSet[instanceIndex].firstSlotNumber)
          || ( ( slotNumber & ~0x01) == bmcControlSet[instanceIndex].secondSlotNumber))
            return instanceIndex;
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid instance for slot %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", slotNumber);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_FIRST_SLOT_FROM_INSTANCE( uint8 instanceIndex)
{
    if ( instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS)
        return bmcControlSet[instanceIndex].firstSlotNumber;
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid rxSlot for instance %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_TX_SLOT_FROM_INSTANCE( uint8 instanceIndex)
{
    if ( instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS)
    {
        if ( bmcControlSet[instanceIndex].partToActAs)
            return bmcControlSet[instanceIndex].secondSlotNumber;
        return bmcControlSet[instanceIndex].firstSlotNumber;
    }
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid txSlot for instance %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_RX_SLOT_FROM_INSTANCE( uint8 instanceIndex)
{
    if ( instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS)
    {
        if ( bmcControlSet[instanceIndex].partToActAs)
            return bmcControlSet[instanceIndex].firstSlotNumber;
        return bmcControlSet[instanceIndex].secondSlotNumber;
    }
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid rxSlot for instance %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_LOWEST_RX_SLOT()
{
    uint8 instanceIndex;
    uint8 slotNumber;

    slotNumber = SC_NUMBER_OF_SLOTS - 1;
    for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) < slotNumber)
            slotNumber = SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
    return slotNumber;
}

uint8 SC_GET_HIGHEST_RX_SLOT()
{
    uint8 instanceIndex;
    uint8 slotNumber;

    slotNumber = 0;
    for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) > slotNumber)
            slotNumber = SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
    return slotNumber;
}

uint8 SC_GET_PREV_SLOT( uint8 slotNumber)
{
    if ( slotNumber < SC_NUMBER_OF_SLOTS)
        return ( ( slotNumber + ( SC_NUMBER_OF_SLOTS - 1)) % SC_NUMBER_OF_SLOTS);
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid prev slot for slot %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", slotNumber);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_NEXT_SLOT( uint8 slotNumber)
{
    if ( slotNumber < SC_NUMBER_OF_SLOTS)
        return ( ( slotNumber + 1) % SC_NUMBER_OF_SLOTS);
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! valid next slot for slot %d not found !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n", slotNumber);
#endif // ifdef STUB_DEBUG_UNI_BLD
    return 0;
}

uint8 SC_GET_NEXT_RX_SLOT( uint8 slotNumber)
{
    uint8 instanceIndex;
    uint8 nextSlotNumber;

    nextSlotNumber = SC_GET_NEXT_SLOT( slotNumber);
    while ( 1)
    {
        for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
            if ( nextSlotNumber == SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex))
                return nextSlotNumber;
        nextSlotNumber = SC_GET_NEXT_SLOT( nextSlotNumber);
    }
    // return SC_NUMBER_OF_SLOTS;
}

uint8 SC_GET_PREV_INSTANCE( uint8 instanceIndex)
{
    return SC_GET_INSTANCE_FROM_SLOT( SC_GET_PREV_SLOT( SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex)));
}

uint8 SC_GET_NEXT_INSTANCE( uint8 instanceIndex)
{
    return SC_GET_INSTANCE_FROM_SLOT( SC_GET_NEXT_SLOT( SC_GET_NEXT_SLOT( SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex))));
}

uint16 SC_BUILD_GetSlotAddress( uint8 indexSlotNumber)
{
    return ( ( SC_SequencerMainProgramStart + 1) + ( ( ( indexSlotNumber + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetThisTXSlotAddress( uint8 instanceIndex)
{
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetPrevTXSlotAddress( uint8 instanceIndex)
{    
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_PREV_SLOT( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex)) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetNextTXSlotAddress( uint8 instanceIndex)
{    
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_NEXT_SLOT( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex)) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetThisRXSlotAddress( uint8 instanceIndex)
{
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetPrevRXSlotAddress( uint8 instanceIndex)
{    
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_PREV_SLOT( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex)) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

uint16 SC_BUILD_GetNextRXSlotAddress( uint8 instanceIndex)
{    
    return ( ( SC_SequencerMainProgramStart + 1) 
         + ( ( ( SC_GET_NEXT_SLOT( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex)) + shiftPhysicalSlotNumber) % SC_NUMBER_OF_SLOTS) * SC_SLOT_DIP_SPACE));
}

void SC_BUILD_LoadProgramToSequencerRam( const unsigned char *sourceProgramAddress, uint16 destSequencerCommandRamPosition, uint16 numberSequencerCommands)
{
    uint16 sourceProgramIndex;
   
#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "DIP load %x-%x\n", destSequencerCommandRamPosition, ( destSequencerCommandRamPosition + numberSequencerCommands));
#endif // ifdef STUB_DEBUG_UNI_BLD

    CtrlTimRamPtr = destSequencerCommandRamPosition;
    sourceProgramIndex = 0;
    while ( numberSequencerCommands)
    {
        PutCtrlCommand( sourceProgramAddress[sourceProgramIndex * 2], sourceProgramAddress[( sourceProgramIndex * 2) + 1]);
        sourceProgramIndex++;
        numberSequencerCommands--;
    }
}

void SC_BUILD_LoadBMCPrograms()
{
#ifdef SC_INTERNAL_RADIO_CALIBRATION
    // load calibration subroutines
    SC_BUILD_LoadProgramToSequencerRam( SC_CalibrationSubroutineProgram, SC_CalibrationSubroutineProgramStart, sizeof( SC_CalibrationSubroutineProgram) / 2);
#endif // SC_INTERNAL_RADIO_CALIBRATION
    
    // load sequencer subroutines
    SC_BUILD_LoadProgramToSequencerRam( SC_SequencerSubroutineProgram, SC_SequencerSubroutineProgramStart, sizeof( SC_SequencerSubroutineProgram) / 2);
}

void SC_BUILD_InitBMCControlSet()
{
    uint8 instanceIndex;

    shiftPhysicalSlotNumber = 0;
    memset( bmcControlSet, 0, sizeof( bmcControlSet));
    for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
    {
        // initial is symmetrical FP slot setup with tx ist first slot and rx is second slot
        bmcControlSet[instanceIndex].firstSlotNumber  = instanceIndex * 2;
        bmcControlSet[instanceIndex].secondSlotNumber = ( instanceIndex * 2) + SC_NUMBER_OF_SLOT_PAIRS;
    }
}
                                
void SC_BUILD_ShiftVirtualSlotNumberLayer( uint8 newLowerSlotNumber, uint8 oldLowerSlotNumber)
{
    uint8 instanceIndex;
    uint8 tempSlotNumber;

    if ( newLowerSlotNumber >= oldLowerSlotNumber)
    { 
        for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        {
            bmcControlSet[instanceIndex].firstSlotNumber += ( newLowerSlotNumber - oldLowerSlotNumber);
            bmcControlSet[instanceIndex].firstSlotNumber %= SC_NUMBER_OF_SLOTS;
            bmcControlSet[instanceIndex].secondSlotNumber += ( newLowerSlotNumber - oldLowerSlotNumber);
            bmcControlSet[instanceIndex].secondSlotNumber %= SC_NUMBER_OF_SLOTS;
            if ( bmcControlSet[instanceIndex].firstSlotNumber > bmcControlSet[instanceIndex].secondSlotNumber)
            {
                tempSlotNumber = bmcControlSet[instanceIndex].firstSlotNumber;
                bmcControlSet[instanceIndex].firstSlotNumber = bmcControlSet[instanceIndex].secondSlotNumber;
                bmcControlSet[instanceIndex].secondSlotNumber = tempSlotNumber;
                if ( bmcControlSet[instanceIndex].partToActAs)
                    bmcControlSet[instanceIndex].partToActAs = SC_PART_TO_ACT_AS_FIXED;
                else
                    bmcControlSet[instanceIndex].partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
            }
        }
        shiftPhysicalSlotNumber += ( SC_NUMBER_OF_SLOTS - ( newLowerSlotNumber - oldLowerSlotNumber));
    }
    else
    {
        for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        {
            bmcControlSet[instanceIndex].firstSlotNumber += ( SC_NUMBER_OF_SLOTS - ( oldLowerSlotNumber - newLowerSlotNumber));
            bmcControlSet[instanceIndex].firstSlotNumber %= SC_NUMBER_OF_SLOTS;
            bmcControlSet[instanceIndex].secondSlotNumber += ( SC_NUMBER_OF_SLOTS - ( oldLowerSlotNumber - newLowerSlotNumber));
            bmcControlSet[instanceIndex].secondSlotNumber %= SC_NUMBER_OF_SLOTS;
            if ( bmcControlSet[instanceIndex].firstSlotNumber > bmcControlSet[instanceIndex].secondSlotNumber)
            {
                tempSlotNumber = bmcControlSet[instanceIndex].firstSlotNumber;
                bmcControlSet[instanceIndex].firstSlotNumber = bmcControlSet[instanceIndex].secondSlotNumber;
                bmcControlSet[instanceIndex].secondSlotNumber = tempSlotNumber;
                if ( bmcControlSet[instanceIndex].partToActAs)
                    bmcControlSet[instanceIndex].partToActAs = SC_PART_TO_ACT_AS_FIXED;
                else
                    bmcControlSet[instanceIndex].partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
            }
        }
        shiftPhysicalSlotNumber += ( oldLowerSlotNumber - newLowerSlotNumber);
    }
    shiftPhysicalSlotNumber %= SC_NUMBER_OF_SLOTS;
}

uint8 SC_BUILD_GetRssi( uint8 instanceIndex)
{
#ifdef SC_MICROWIRE_RSSI
#ifdef SC14434
#ifdef STUB_DEBUG_UNI_BLD
// DPRINTF( " %d:%u", bSlot, ( ( FpDectBmcDataRam( SlotBank[instanceIndex]).RssiData.RxHalf[0] & 0x7E) >> 1));
#endif // ifdef STUB_DEBUG_UNI_BLD
    return ( ( ( FpDectBmcDataRam( SlotBank[instanceIndex]).RssiData.RxHalf[0]) & 0x7E) >> 1);
#endif
#if defined(SC14488) || defined(SC14441)
#ifdef STUB_DEBUG_UNI_BLD
// DPRINTF( " %d:%u", bSlot, ( FpDectBmcDataRam( SlotBank[instanceIndex]).RssiData.RxHalf[0] & 0x7E));
#endif // ifdef STUB_DEBUG_UNI_BLD
    return ( ( FpDectBmcDataRam( SlotBank[instanceIndex]).RssiData.RxHalf[0]) & 0x3F);
#endif
#endif // SC_MICROWIRE_RSSI

#ifndef SC_MICROWIRE_RSSI
#if defined(SC14488) || defined(SC14441)
#ifdef STUB_DEBUG_UNI_BLD
// DPRINTF( "Rx RSSI %u\n", ( FpDectBmcDataRam( SlotBank[instanceIndex]).ReceiveData.FAD_RSSI & 0x3f));
#endif // ifdef STUB_DEBUG_UNI_BLD
    return ( FpDectBmcDataRam( SlotBank[instanceIndex]).ReceiveData.FAD_RSSI & 0x3F);
#endif
#endif // SC_MICROWIRE_RSSI
}

void SC_BUILD_SetMultiframeAndFrameNumbers( uint8 instanceIndex, uint32 nextMultiframeAndRxFrameNumber, uint8 nextTxFrameNumber)
{
/*
    if ( !FpSuperBankPtr->ControlDataField.MFR0_FR_nr
      || ( FpSuperBankPtr->ControlDataField.MFR0_FR_nr == 1)
      || ( FpSuperBankPtr->ControlDataField.MFR0_FR_nr == 0xFF))
*/
//      || !FpSuperBankPtr->ControlDataField2.MFR0_FR_nr)
#ifdef undef    
#ifdef STUB_DEBUG_UNI_BLD
    if ( 0)
    {
        PRINTF( "NUM: %d, %*B, %*B, %*B\n",
        // PRINTF( "NUM: %d, %x %x %x %x, %x, %x, %*B, %*B\n",
                SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                /*
                FpSuperBankPtr->ControlDataField.MFR20_IV28,
                FpSuperBankPtr->ControlDataField.MFR12,
                FpSuperBankPtr->ControlDataField.MFR4,
                FpSuperBankPtr->ControlDataField.MFR0_FR_nr,
                FpSuperBankPtr->ControlDataField2.MFR0_FR_nr,
                FpSuperBankPtr->ControlDataField.IV32[0],
                */
                5, &FpSuperBankPtr->ControlDataField.MFR0_FR_nr,
                8, FpSuperBankPtr->ControlDataField.CK,
                11, FpSuperBankPtr->UnionData.EncryptStatus);
    }
#endif // ifdef STUB_DEBUG_UNI_BLD
#endif
    FpSuperBankPtr->ControlDataField.MFR4        = ( uint8)( nextMultiframeAndRxFrameNumber >> 8);
    FpSuperBankPtr->ControlDataField.MFR12       = ( uint8)( nextMultiframeAndRxFrameNumber >> 16);
    FpSuperBankPtr->ControlDataField.MFR20_IV28  = ( uint8)( nextMultiframeAndRxFrameNumber >> 24) & 0x0F;
    FpSuperBankPtr->ControlDataField.MFR0_FR_nr  = ( uint8)nextMultiframeAndRxFrameNumber;

    // next tx may be in the current frame or in the next frame
    FpSuperBankPtr->ControlDataField2.MFR0_FR_nr = nextTxFrameNumber;
        
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc &= ( uint8)~SCRAMBLE_OFF;
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc &= ( uint8)~SCRAMBLE_OFF;
}

void SC_BUILD_EnableEncryption( uint8 instanceIndex, uint8 txSide)
{
    if ( txSide)
        // tx slot.
        FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc &= ( uint8)~ENC_OFF;
    else
        // rx slot
        FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc &= ( uint8)~ENC_OFF;
}

void SC_BUILD_DisableEncryption( uint8 instanceIndex, uint8 txSide)
{   
    if ( txSide)
        // tx slot.
        FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc |= ( uint8)ENC_OFF;
    else
        // rx slot
        FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc |= ( uint8)ENC_OFF;
}

void SC_BUILD_SwapScramblerAndEncryption( uint8 instanceIndex)
{
    uint8 oldEnc2 = FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc;

    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc &= ~( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc |= FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc & ( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc &= ~( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc |= oldEnc2 & ( SCRAMBLE_OFF | ENC_OFF);
}

void SC_BUILD_CopyScramblerAndEncryption( uint8 instanceIndex, uint8 originInstanceIndex)
{
    memcpy( FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.CK, FpDectBmcDataRam( SlotBank[originInstanceIndex]).ControlDataField.CK, 8);

    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc &= ~( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc |= FpDectBmcDataRam( SlotBank[originInstanceIndex]).ControlDataField.Enc & ( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc &= ~( SCRAMBLE_OFF | ENC_OFF);
    FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc |= FpDectBmcDataRam( SlotBank[originInstanceIndex]).ControlDataField2.Enc & ( SCRAMBLE_OFF | ENC_OFF);

#ifdef STUB_DEBUG_UNI_BLD
    PRINTF( "copy bmc %d => %d, enc %x, enc2 %x, key %*B\n", 
            originInstanceIndex, 
            instanceIndex, 
            FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.Enc & ( SCRAMBLE_OFF | ENC_OFF),
            FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField2.Enc & ( SCRAMBLE_OFF | ENC_OFF),
            8, FpDectBmcDataRam( SlotBank[instanceIndex]).ControlDataField.CK);
#endif // ifdef STUB_DEBUG_UNI_BLD

}

uint8 calibrationEntryRxSlotNumber = SC_NUMBER_OF_SLOTS;

void SC_BUILD_BuildSynthesis( uint16 nextSlotAddress, 
                              uint8  dipSynthSuperBankShiftedOffset, 
                              uint16 dipSynthFunction,
                              uint8  dipPostSynthSuperBankShiftedOffset, 
                              uint16 dipPostSynthesisFunction)
{
    uint16 firstSlotAddress;

    // write first command at last
    firstSlotAddress = CtrlTimRamPtr++;
    
    PutCtrlCommand( JMPF, dipSynthFunction & 0xFF);

#ifdef SC_MICROWIRE_RSSI
    if ( dipPostSynthesisFunction)
    {
        // set other superbank and function to perform in gap between syntheses and A-Field receive
        PutCtrlCommand( BK_C, dipPostSynthSuperBankShiftedOffset);
        PutCtrlCommand( JMPF, dipPostSynthesisFunction & 0xFF);

        // recover own superbank to load crypt and receive A-Field
        PutCtrlCommand( BK_C, dipSynthSuperBankShiftedOffset);
    }
#endif // SC_MICROWIRE_RSSI

    PutCtrlCommand( WNT, 1);
    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);
    else    
        PutCtrlCommand( WT, 1);
    
    // write first command at last
    _PutMainProgramCommand( BK_C, dipSynthSuperBankShiftedOffset, firstSlotAddress);

#ifdef SC_INTERNAL_RADIO_CALIBRATION
    // if this slot is entry for recalibration, store command and set recalibration routine
    if ( ( inboundBroadcastBearerControlSet.calibrationState == SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION)
      && ( firstSlotAddress == SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber)))
    {
        inboundBroadcastBearerControlSet.dipCommandBackup = BMC_SRam[SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber)];
        _PutMainProgramCommand( BR, SC_MODCAL_START, SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber));
    }
#endif // SC_INTERNAL_RADIO_CALIBRATION
}

void SC_BUILD_BuildIdleSlotsAndCycles( uint16 nextSlotAddress, uint16 idleSlots, uint16 idleCycles)
{
    if ( idleSlots)
        PutCtrlCommand( WNT, idleSlots);
   
    if ( idleCycles)
    {
        while ( ( idleCycles - 1) > 256)
        {
            PutCtrlCommand( WT, 0); // wait 0 == 256 symbols !!!
            idleCycles -= 256;
        }
        if ( ( idleCycles - 1) & 0xFF)
            PutCtrlCommand( WT, ( idleCycles - 1) & 0xFF);
    }

    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);
    else    
        PutCtrlCommand( WT, 1);
}

void SC_BUILD_BuildTxIdleSlotCombo( uint8 instanceIndex)
{
    uint8           prevInstanceIndex = SC_GET_PREV_INSTANCE( instanceIndex);
    uint16          prevSlotAddress   = SC_BUILD_GetPrevTXSlotAddress( instanceIndex);
    uint16          nextSlotAddress   = SC_BUILD_GetNextTXSlotAddress( instanceIndex);

    // enable safe phase
    CtrlTimRamPtr = SC_TEMPORARY_IDLE_SLOT_ADDRESS;
    SC_BUILD_BuildIdleSlotsAndCycles( nextSlotAddress, 2, 0);
    _PutMainProgramCommand( BR, SC_TEMPORARY_IDLE_SLOT_ADDRESS, prevSlotAddress);

    // skip + synth offset
    CtrlTimRamPtr = SC_BUILD_GetThisTXSlotAddress( instanceIndex);
    PutCtrlCommand( WNT, 1);
    SC_BUILD_BuildIdleSlotsAndCycles( nextSlotAddress, 0, SC_DIP_SYNTH_OFFSET_TIME);

    bmcControlSet[instanceIndex].txSlotActive = 0;
    
    // set the prev helper slot to "no synthesis"
    CtrlTimRamPtr = prevSlotAddress;

#ifdef SC_MICROWIRE_RSSI
    // if prev workslot is rx, perform second part of RX status
    if ( SC_GET_RX_SLOT_FROM_INSTANCE( prevInstanceIndex) == SC_GET_PREV_SLOT( SC_GET_PREV_SLOT( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex))))
    {
        // set superbank and function of second part of RX status
        PutCtrlCommand( BK_C, BK_C_SuperBankarray[prevInstanceIndex]);
        PutCtrlCommand( JMPF, SC_RX_STATUS_PART_2 & 0xFF);
    }
#endif // SC_MICROWIRE_RSSI

    // skip to next slot
    SC_BUILD_BuildIdleSlotsAndCycles( SC_BUILD_GetThisTXSlotAddress( instanceIndex), 1, 0);
}

void SC_BUILD_BuildTxFullSlotContinued( uint8 instanceIndex, uint16 nextSlotAddress, FpSuperBankType *superBankPtr)
{
                                                                                // prev 420 symbols
    PutCtrlCommand( BK_C, BK_C_SuperBankarray[instanceIndex]);                  // 1 symbol
    PutCtrlCommand( JMPF, SC_TX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH & 0xFF);  // ... symbols ( skip + ... synth offset)

    // skip to the next slot
    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);                         // 1 symbol
    else    
        PutCtrlCommand( WT, 1);                                              // or 1 symbol
                                                                             // takes ... symbols
    // setup slot length
    superBankPtr->bTxSlotLength[0] = LMX_TX_SI_REG;
    superBankPtr->bTxSlotLength[1] = LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_FULL;
    superBankPtr->bTxSlotLength[2] = LMX_TX_SLOT_START_RELATIVE_TO_SYNTH;
}

void SC_BUILD_BuildTxFullSlotMemory( uint8 instanceIndex, uint16 nextSlotAddress, uint8 dipBFieldWriteCommand, FpSuperBankType *superBankPtr, uint16 address)
{
                                                                    // prev 99 symbols
    PutCtrlCommand( BK_C, ( address & 0xFF00) >> BMCBANKSHIFT);     // 1 symbol

/*T*/
    PutCtrlCommand( dipBFieldWriteCommand, address & 0xFF);
    if ( dipBFieldWriteCommand == B_BTFP)
        PutCtrlCommand( JMPF, SC_NIC_AND_WAIT_328 & 0xFF);
    else
        PutCtrlCommand( JMPF, SC_WAIT_329 & 0xFF);
//    PutCtrlCommand( B_BT, address & 0xFF);                          // 1 symbol
//    PutCtrlCommand( JMPF, SC_TX_FULL_SLOT & 0xFF);                  // 1 + 332 symbols
/*T*/

    SC_BUILD_BuildTxFullSlotContinued( instanceIndex, nextSlotAddress, superBankPtr);
}

void SC_BUILD_BuildTxLongSlot( uint8 instanceIndex, uint16 nextSlotAddress, FpSuperBankType *superBankPtr, uint16 address)
{
                                                                 // prev 99 symbols
    PutCtrlCommand( BK_C, ( address & 0xFF00) >> BMCBANKSHIFT);  // 1 symbol
    PutCtrlCommand( B_BT, address & 0xFF);                       // 1 symbol
    PutCtrlCommand( JMPF, SC_TX_LONG_SLOT & 0xFF);                  // 1 + 652 symbols
    PutCtrlCommand( BK_C, BK_C_SuperBankarray[instanceIndex]);   // 1 symbol
    PutCtrlCommand( JMPF, SC_TX_STATUS_LONG_SLOT & 0xFF);           // 1 + 43 symbols

    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);             // 1 symbol
    else    
        PutCtrlCommand( WT, 1);                                  // or 1 symbol
                                                                 // takes 800 symbols
    // setup slot length
    superBankPtr->bTxSlotLength[0] = LMX_TX_SI_REG;
    superBankPtr->bTxSlotLength[1] = LMX_TX_SLOT_END_RELATIVE_TO_SYNTH_LONG;
    superBankPtr->bTxSlotLength[2] = LMX_TX_SLOT_START_RELATIVE_TO_SYNTH;
}

void SC_BUILD_BuildTxSlotCombo( uint8      instanceIndex, 
                                uint8      bFrequency, 
                                BfieldType bField, 
                                uint8      bTxBuffer,
                                uint8      transmitModeAField,
                                uint8      transmitModeBField)
{   
    uint8           prevInstanceIndex = SC_GET_PREV_INSTANCE( instanceIndex);
    uint16          prevSlotAddress   = SC_BUILD_GetPrevTXSlotAddress( instanceIndex);
    uint16          nextSlotAddress   = SC_BUILD_GetNextTXSlotAddress( instanceIndex);
    FpSuperBankType *superBankPtr     = FpSuperBankPtr;
    uint16          postSynthFunc     = 0;
    
    // enable safe phase
    CtrlTimRamPtr = SC_TEMPORARY_IDLE_SLOT_ADDRESS;
    SC_BUILD_BuildIdleSlotsAndCycles( nextSlotAddress, 2, 0);
    _PutMainProgramCommand( BR, SC_TEMPORARY_IDLE_SLOT_ADDRESS, prevSlotAddress);

    if ( bTxBuffer)
        bmcControlSet[instanceIndex].audioConnectMode = bTxBuffer;

    // setup the A-FIELD transmit sequence
    CtrlTimRamPtr = SC_BUILD_GetThisTXSlotAddress( instanceIndex);
    switch ( transmitModeAField)
    {
        case SC_TRANSMIT_MODE_AFIELD_STANDARD :

#ifdef STUB_DEBUG_UNI_BLD
// PRINTF( ".%d/%d/%d/%d", instanceIndex, SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex), SC_BUILD_GetThisTXSlotAddress( instanceIndex), bFrequency);         
#endif // ifdef STUB_DEBUG_UNI_BLD
            
            // if tx slot is in the first half of frame use LOAD_AND_PREP_KEY; otherwiese use LOAD_INTERNMEDIATE_RESULT
            if ( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex) < 12)
                PutCtrlCommand( JMPF, SC_TX_SA_FIELD_LOAD_AND_PREP_KEY & 0xFF);
            else
                PutCtrlCommand( JMPF, SC_TX_SA_FIELD_LOAD_INTERMEDIATE_RESULT & 0xFF);
            break;

        case SC_TRANSMIT_MODE_AFIELD_NO_VALID_CRC :
            PutCtrlCommand( JMPF, SC_WAIT_96 & 0xFF);
            break;
    }
    PutCtrlCommand( U_VINT, ( instanceIndex + 1) << 1);  // 1 symbol

#ifdef undef    
    if ( bField == BFIELD_TYPE_DUMMY_BEARER)
        SC_BUILD_BuildTxDummySlot( instanceIndex, nextSlotAddress, superBankPtr);
    else
    {
        if ( ( bField & BFIELD_SLOT_LONG) || ( (  bTxBuffer & AUDIO_BUFFER_WIDEBAND) && siemensHack))
        {
            if ( ( bTxBuffer & AUDIO_BUFFER_WIDEBAND) && !( bTxBuffer & AUDIO_BUFFER_MUTE))
            {
                // transmit long slot from buffer
                if ( bField & BFIELD_SLOT_LONG)
                    bmcControlSet[instanceIndex].dspTrigger |= SC_DSP_TRIGGER_TX_REQUESTED;
                SC_BUILD_BuildTxLongSlot( instanceIndex, 
                                          nextSlotAddress,
                                          superBankPtr, 
                                          PcmToDoubleSlotBufferTable[bTxBuffer & AUDIO_BUFFER_PCM_MASK]);
            }
            else
            {
                // transmit long slot mute
                SC_BUILD_BuildTxLongSlot( instanceIndex, nextSlotAddress, superBankPtr, PcmToDoubleSlotBufferTable[0]);
            }
        }
        else
        {
            if ( ( bTxBuffer & AUDIO_BUFFER_MUTE) || !( bTxBuffer & ( AUDIO_BUFFER_MEMORY | AUDIO_BUFFER_ADPCM)))
                // transmit full slot mute
                SC_BUILD_BuildTxMuteFullSlot( instanceIndex, nextSlotAddress, superBankPtr);
            else
            {
                if ( bTxBuffer & AUDIO_BUFFER_MEMORY)
#endif
                    switch ( transmitModeBField)
                    {
                        case SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL :
                            // transmit unprotected full slot
                            SC_BUILD_BuildTxFullSlotMemory( instanceIndex, nextSlotAddress, B_BTFU, superBankPtr, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                            break;

                        case SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG :
                            // transmit unprotected long slot
                            SC_BUILD_BuildTxLongSlot( instanceIndex, nextSlotAddress, superBankPtr, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                            break;
    
                        case SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL :
                            // transmit protected full slot
                            SC_BUILD_BuildTxFullSlotMemory( instanceIndex, nextSlotAddress, B_BTFP, superBankPtr, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                            break;
                    }
#ifdef undef
                else
                    // transmit full slot from PCM
                    SC_BUILD_BuildTxFullSlotPCM( instanceIndex, nextSlotAddress, superBankPtr, bTxBuffer);
            }     
        }
    }
#endif
    // setup parameters in super bank
    build_fp_SetFrequency( bFrequency, FREQ_TX);
    
    bmcControlSet[instanceIndex].txSlotActive = 1;

#ifdef SC_MICROWIRE_RSSI
    // if prev workslot is rx, perform second part of RX status
    if ( SC_GET_RX_SLOT_FROM_INSTANCE( prevInstanceIndex) == SC_GET_PREV_SLOT( SC_GET_PREV_SLOT( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex))))
        postSynthFunc = SC_RX_STATUS_PART_2;
#endif // SC_MICROWIRE_RSSI

    // set the prev helper slot to TX synthesis
    CtrlTimRamPtr = prevSlotAddress;
    SC_BUILD_BuildSynthesis( SC_BUILD_GetThisTXSlotAddress( instanceIndex),
                             BK_C_SuperBankarray[instanceIndex],
                             SC_TX_SYNTH,
                             BK_C_SuperBankarray[prevInstanceIndex], 
                             postSynthFunc);
}

void SC_BUILD_ReduceTxSlotLength( uint8 instanceIndex, uint8 reduceLengthInBytes)
{
    FpDectBmcDataRam( SlotBank[instanceIndex]).bTxSlotLength[1] -= reduceLengthInBytes;
}

void SC_BUILD_BuildRxFullSlotContinued( uint8 instanceIndex, uint16 nextSlotAddress, FpSuperBankType *superBankPtr)
{
                                                                             // prev 448 symbols
    PutCtrlCommand( BK_C, BK_C_SuperBankarray[instanceIndex]);               // 1 symbol
    PutCtrlCommand( JMPF, SC_RX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH & 0xFF);  // ... symbols ( skip + ... synth offset)
    
    // skip to the next slot
    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);                         // 1 symbol
    else    
        PutCtrlCommand( WT, 1);                                              // or 1 symbol
                                                                                                        // takes ... symbols
    // setup slot length
    superBankPtr->bRxSlotLength[0] = LMX_RX_SI_REG;
    superBankPtr->bRxSlotLength[1] = LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_FULL;
    superBankPtr->bRxSlotLength[2] = LMX_RX_SLOT_START_RELATIVE_TO_SYNTH;

#ifdef STUB_DEBUG_UNI_BLD
    // PRINTF( "RX Full start:%X, stop: %X\n",superBankPtr->bRxSlotLength[2], superBankPtr->bRxSlotLength[1]);
#endif // ifdef STUB_DEBUG_UNI_BLD
}

void SC_BUILD_BuildRxFullSlot( uint8 instanceIndex, uint16 nextSlotAddress, uint8 dipBFieldReadCommand, FpSuperBankType *superBankPtr, uint16 address)
{
    PutCtrlCommand( BK_C, ( address & 0xFF00) >> BMCBANKSHIFT);
    PutCtrlCommand( dipBFieldReadCommand, address & 0xFF);
    if ( dipBFieldReadCommand == B_BRFP)
        PutCtrlCommand( JMPF, SC_NIC_AND_WAIT_321 & 0xFF);
    else
        PutCtrlCommand( JMPF, SC_WAIT_322 & 0xFF);
    
    SC_BUILD_BuildRxFullSlotContinued( instanceIndex, nextSlotAddress, superBankPtr);
}

void SC_BUILD_BuildRxLongSlot( uint8 instanceIndex, uint16 nextSlotAddress, FpSuperBankType *superBankPtr, uint16 address)
{
                                                                 // prev 126 symbols
    PutCtrlCommand( BK_C, ( address & 0xFF00) >> BMCBANKSHIFT);  // 1 symbol
    PutCtrlCommand( B_BR, address & 0xFF);                       // 1 symbol
    PutCtrlCommand( JMPF, SC_RX_LONG_SLOT & 0xFF);                  // 1 + 646 symbols
    
    PutCtrlCommand( BK_C, BK_C_SuperBankarray[instanceIndex]);   // 1 symbols
    PutCtrlCommand( JMPF, SC_RX_STATUS_LONG_SLOT & 0xFF);           // 1 + 22 symbols
    
    // skip to the next slot
    if ( nextSlotAddress)
        PutCtrlCommand( BR, nextSlotAddress & 0xFF);             // 1 symbol
    else    
        PutCtrlCommand( WT, 1);                                  // or 1 symbol
                                                                 // takes 800 symbols
    // setup slot length
    superBankPtr->bRxSlotLength[0] = LMX_RX_SI_REG;
    superBankPtr->bRxSlotLength[1] = LMX_RX_SLOT_END_RELATIVE_TO_SYNTH_LONG;
    superBankPtr->bRxSlotLength[2] = LMX_RX_SLOT_START_RELATIVE_TO_SYNTH;
}

void SC_BUILD_BuildRxSlotCombo( uint8      instanceIndex, 
                                uint8      bFrequency, 
                                BfieldType bField, 
                                uint8      bRxBuffer,
                                uint8      partToActAs, 
                                uint8      receiveModeAField,
                                uint8      receiveModeBField)
{
    uint16          postSynthFunc = 0;
    FpSuperBankType *superBankPtr = FpSuperBankPtr;
    uint8           prevInstanceIndex;
#ifdef SC_MICROWIRE_RSSI
    uint8           nextInstanceIndex;
#endif // SC_MICROWIRE_RSSI
    uint16          prevSlotAddress;
    uint16          nextSlotAddress;

    // setup the direction in use
    bmcControlSet[instanceIndex].partToActAs = partToActAs;

    // init post "partToActAs"!!!
    prevInstanceIndex = SC_GET_PREV_INSTANCE( instanceIndex);
#ifdef SC_MICROWIRE_RSSI
    nextInstanceIndex = SC_GET_NEXT_INSTANCE( instanceIndex);
#endif // SC_MICROWIRE_RSSI
    prevSlotAddress   = SC_BUILD_GetPrevRXSlotAddress( instanceIndex);
    nextSlotAddress   = SC_BUILD_GetNextRXSlotAddress( instanceIndex);

    // enable safe phase
    CtrlTimRamPtr = SC_TEMPORARY_IDLE_SLOT_ADDRESS;
    SC_BUILD_BuildIdleSlotsAndCycles( nextSlotAddress, 2, 0);
    _PutMainProgramCommand( BR, SC_TEMPORARY_IDLE_SLOT_ADDRESS, prevSlotAddress);

    if ( bRxBuffer)
        bmcControlSet[instanceIndex].audioConnectMode = bRxBuffer;
                                                                   
    // setup the A-FIELD receive sequence
    CtrlTimRamPtr = SC_BUILD_GetThisRXSlotAddress( instanceIndex);
    switch ( receiveModeAField)
    {
        case SC_RECEIVE_MODE_AFIELD_STANDARD :
            // if rx slot is in the first half of frame use adjusted variant with LOAD_AND_PREP_KEY; otherwiese use LOAD_INTERNMEDIATE_RESULT
            if ( ( fp_xbc_XbcState[instanceIndex] != xbc_state_IRC)
              && ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) < 12))
                PutCtrlCommand( JMPF, SC_RX_SA_FIELD_ADJUSTED_LOAD_AND_PREP_KEY & 0xFF);
            else
                PutCtrlCommand( JMPF, SC_RX_SA_FIELD_LOAD_INTERMEDIATE_RESULT & 0xFF);
            break;

        case SC_RECEIVE_MODE_AFIELD_ADJUSTED :
            // assert: adjusted slots are in the first half of the frame (slot 0-11) and use the LOAD_AND_PREP_KEY sequence
            PutCtrlCommand( JMPF, SC_RX_SA_FIELD_ADJUSTED_LOAD_AND_PREP_KEY & 0xFF);
            break;

        case SC_RECEIVE_MODE_AFIELD_LOCK_NEW :
            PutCtrlCommand( JMPF, SC_RX_SA_FIELD_LOCK_NEW & 0xFF);
            break;
    }
    PutCtrlCommand( U_VINT, ( ( instanceIndex + 1) << 1) | DIP_INT_VECTOR_MASK_RX);

#ifdef undef
    if ( bField & BFIELD_SLOT_LONG)
    {
        if ( bRxBuffer & AUDIO_BUFFER_WIDEBAND)
        {
            // receive long slot to buffer
            bmcControlSet[instanceIndex].dspTrigger |= SC_DSP_TRIGGER_RX_REQUESTED;
            SC_BUILD_BuildRxLongSlot( instanceIndex, 
                                      nextSlotAddress, 
                                      superBankPtr, 
                                      PcmToDoubleSlotBufferTable[( bRxBuffer & AUDIO_BUFFER_PCM_MASK) + 4]);
         
        }
        else
        {
            // receive long slot to null
            SC_BUILD_BuildRxLongSlot( instanceIndex, nextSlotAddress, superBankPtr, DOUBLE_SLOT_BUFFER4_OFS);
        }
    }
    else
    {
        if ( ( bRxBuffer & AUDIO_BUFFER_MUTE) || !( bRxBuffer & ( AUDIO_BUFFER_MEMORY | AUDIO_BUFFER_ADPCM)))
        {
#endif         
            switch ( receiveModeBField)
            {
                case SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL :
                    // receive unprotected full slot
                    SC_BUILD_BuildRxFullSlot( instanceIndex, nextSlotAddress, B_BRFU, superBankPtr, bDataRxAddress[bRxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                    break;

                case SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG :
                    // receive unprotected long slot
                    SC_BUILD_BuildRxLongSlot( instanceIndex, nextSlotAddress, superBankPtr, bDataRxAddress[bRxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                    break;
            
                case SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL :
                    // receive protected full slot
                    SC_BUILD_BuildRxFullSlot( instanceIndex, nextSlotAddress, B_BRFP, superBankPtr, bDataRxAddress[bRxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);
                    break;
            }
    
            // prolong radio end of slot for new lock
            if ( receiveModeAField == SC_RECEIVE_MODE_AFIELD_LOCK_NEW)
                superBankPtr->bRxSlotLength[1] += LMX_RX_SLOT_PROLONG_END_FOR_LOCK_NEW;
#ifdef undef        
        }
        else
        {
            if ( bRxBuffer & AUDIO_BUFFER_MEMORY)
                // receive full slot to buffer memory
                SC_BUILD_BuildRxFullSlotConnectedMemory( instanceIndex, 
                                                         nextSlotAddress, 
                                                         superBankPtr, 
                                                         PcmToDoubleSlotBufferTable[bRxBuffer & AUDIO_BUFFER_PCM_MASK]);
            else
                // receive full slot to PCM
                SC_BUILD_BuildRxFullSlotConnectedPCM( instanceIndex, nextSlotAddress, superBankPtr, bRxBuffer);
        }
    }
#endif
    // setup parameters in super bank
    build_fp_SetFrequency( bFrequency, FREQ_RX);
    
    if ( partToActAs == SC_PART_TO_ACT_AS_PORTABLE)
        superBankPtr->ControlDataField.S_err |= SC_BMC_RC0_PP_FP;
    else
        superBankPtr->ControlDataField.S_err &= ~SC_BMC_RC0_PP_FP;
    
    if ( receiveModeAField == SC_RECEIVE_MODE_AFIELD_ADJUSTED)
        superBankPtr->ControlDataField.WIN |= SC_BMC_RC4_ADP;
    else
    {
        // if rx slot is in the first half of frame, use adjusted variant with LOAD_AND_PREP_KEY instead of LOAD_INTERNMEDIATE_RESULT
        if ( ( fp_xbc_XbcState[instanceIndex] != xbc_state_IRC)
          && ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) < 12))
            superBankPtr->ControlDataField.WIN |= SC_BMC_RC4_ADP;
        else
            superBankPtr->ControlDataField.WIN &= ~SC_BMC_RC4_ADP;
    }        
   
#ifdef SC_MICROWIRE_RSSI
    // if prev workslot is rx, perform second part of RX status
    if ( SC_GET_RX_SLOT_FROM_INSTANCE( prevInstanceIndex) == SC_GET_PREV_SLOT( SC_GET_PREV_SLOT( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex))))
        postSynthFunc = SC_RX_STATUS_PART_2;
#endif // SC_MICROWIRE_RSSI

    // set the prev helper slot to RX synthesis
    CtrlTimRamPtr = prevSlotAddress;
    SC_BUILD_BuildSynthesis( SC_BUILD_GetThisRXSlotAddress( instanceIndex),
                             BK_C_SuperBankarray[instanceIndex],
                             SC_RX_SYNTH, 
                             BK_C_SuperBankarray[prevInstanceIndex], 
                             postSynthFunc);

#ifdef SC_MICROWIRE_RSSI
    if ( SC_GET_RX_SLOT_FROM_INSTANCE( nextInstanceIndex) == SC_GET_NEXT_SLOT( SC_GET_NEXT_SLOT( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex))))
    {
        // set the next helper slot to RX synthesis for next work slot and RX status part 2 for current work slot
        CtrlTimRamPtr = SC_BUILD_GetPrevRXSlotAddress( nextInstanceIndex);
        SC_BUILD_BuildSynthesis( SC_BUILD_GetThisRXSlotAddress( nextInstanceIndex),
                                 BK_C_SuperBankarray[nextInstanceIndex],
                                 SC_RX_SYNTH, 
                                 BK_C_SuperBankarray[instanceIndex], 
                                 SC_RX_STATUS_PART_2);
    }
    else
    {
        CtrlTimRamPtr = SC_BUILD_GetPrevTXSlotAddress( nextInstanceIndex);
        
        switch ( macControlSet[nextInstanceIndex].txSlotSynth.transmitSlotFormat)
        {
            case SC_TRANSMIT_SLOT_FORMAT_IDLE :
                // set the next helper slot to idle for next work slot and RX status part 2 for current work slot
                PutCtrlCommand( BK_C, BK_C_SuperBankarray[instanceIndex]);
                PutCtrlCommand( JMPF, SC_RX_STATUS_PART_2 & 0xFF);
    
                // skip to next slot
                SC_BUILD_BuildIdleSlotsAndCycles( SC_BUILD_GetThisTXSlotAddress( nextInstanceIndex), 1, 0);
                break; 

            case SC_TRANSMIT_SLOT_FORMAT_TRANSMIT :
                // set the next helper slot to TX synthesis for next work slot and RX status part 2 for current work slot
                SC_BUILD_BuildSynthesis( SC_BUILD_GetThisTXSlotAddress( nextInstanceIndex),
                                         BK_C_SuperBankarray[nextInstanceIndex],
                                         SC_TX_SYNTH,
                                         BK_C_SuperBankarray[instanceIndex], 
                                         SC_RX_STATUS_PART_2);
                break;
        }
    }
#endif // SC_MICROWIRE_RSSI
}

uint8 *SC_BUILD_GetDataTxAddress( uint8 bTxBuffer)
{
    return ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK];
}

uint8 *SC_BUILD_GetDataRxAddress( uint8 bRxBuffer)
{
    return ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataRxAddress[bRxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK];
}

void SC_BUILD_MuteTxBuffer( uint8 txBufferIndex)
{
    if ( ( txBufferIndex & AUDIO_BUFFER_DATA_BUFFER_MASK) <= 12)
        memset( ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataTxAddress[txBufferIndex & AUDIO_BUFFER_DATA_BUFFER_MASK], AUDIO_CODEC_G722_MUTE_PATTERN, 80);
}

void SC_BUILD_MuteRxBuffer( uint8 rxBufferIndex)
{
    if ( ( rxBufferIndex & AUDIO_BUFFER_DATA_BUFFER_MASK) <= 12)
        memset( ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataRxAddress[rxBufferIndex & AUDIO_BUFFER_DATA_BUFFER_MASK], AUDIO_CODEC_G722_MUTE_PATTERN, 80);
}


#ifdef SC_INTERNAL_RADIO_CALIBRATION
void SC_BUILD_SetModulationCalibrationProgram( uint8 calibrationInitiatorRxSlotNumber)
{
    calibrationEntryRxSlotNumber = ( calibrationInitiatorRxSlotNumber + 3) % SC_NUMBER_OF_SLOTS;
    
    // set the return
    _PutMainProgramCommand( BR, SC_BUILD_GetSlotAddress( ( calibrationEntryRxSlotNumber + 12) % SC_NUMBER_OF_SLOTS), SC_MODCAL_RETURN_LABEL);

    // set the entry
    inboundBroadcastBearerControlSet.dipCommandBackup = BMC_SRam[SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber)];
    _PutMainProgramCommand( BR, SC_MODCAL_START, SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber));
}

void SC_BUILD_RemoveModulationCalibrationProgram( void)
{
    BMC_SRam[SC_BUILD_GetSlotAddress( calibrationEntryRxSlotNumber)] = inboundBroadcastBearerControlSet.dipCommandBackup;
    calibrationEntryRxSlotNumber = SC_NUMBER_OF_SLOTS;
}
#endif // SC_INTERNAL_RADIO_CALIBRATION

void SC_BUILD_SetAntenna( uint8 instanceIndex, uint8 txSide, uint8 antenna)
{
    if ( txSide)
    {
        // tx slot.
        switch ( antenna)
        {
            case 0 :
                LMX4180_USE_TX_NO_ANTENNA;
                break;
            case 1 :
                LMX4180_USE_TX_ANTENNA_1;
                break;
            case 2 :
                LMX4180_USE_TX_ANTENNA_2;
                break;
        }
    } 
    else 
    {
        // rx slot.
        switch ( antenna)
        {
            case 0 :
                LMX4180_USE_RX_NO_ANTENNA;
                break;
            case 1 :
                LMX4180_USE_RX_ANTENNA_1;
                break;
            case 2 :
                LMX4180_USE_RX_ANTENNA_2;
                break;
        }
    }
}

