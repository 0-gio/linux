/****************************************************************************
*  file: uni_xbc.c
*
*  DESCRIPTION: universal XBC state machine
*
****************************************************************************/

#if !defined( AVM_PRODTEST)
    #define STUB_TRACE_MAC_LAYER
#endif

#if defined( SC14488)
    #define STUB_DEBUG_UNI_XBC
#endif

#include <string.h>

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

// Kernel
#include <kernel.h>
#include <eeprom.h>

#include <uni_bmch.h>

#include <rf_def_fp.h>
#include <fp_csf.h>
#include <fp_xbc.h>
#include <uni_bld.h>
#include <uni_xbc.h>
#include <prot_int_fp.h>

#include <serial.h>
#if defined(AVM_STUB_DEBUG)
    #include <ipcm.h>
#endif

#include <apiintf.h>

#if defined (SC14488)
    #define STUB_DEBUG_CSF
    #define EXTRA_441_CODE_SEGMENT
#elif defined(SC14441)
    #define EXTRA_441_CODE_SEGMENT @ "EXTRA_CODE_SEGMENT"
    // no debug for CSF module
#else
    #define EXTRA_441_CODE_SEGMENT
    // no debug for CSF module
#endif

#if defined( SC14488)
    #undef  PRINTF
    #define PRINTF serial_printf
#endif

uint8                                           anaRepMode = SC_MAC_ANA_REP_MODE_REPEATER;
struct SC_MAC_InstanceControlSet                macControlSet[SC_MAC_NUMBER_OF_INSTANCE_SETS];
struct SC_MAC_InboundBroadcastBearerControlSet  inboundBroadcastBearerControlSet;
struct SC_MAC_OutboundBroadcastBearerControlSet outboundBroadcastBearerControlSet;
struct SC_MAC_DistortionControlSet              distortionControlSet[SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS];
struct SC_MAC_RssiValueSets                     rssiValueSets;

#ifdef STUB_TRACE_MAC_LAYER
extern uint8 macHeaderTraceModuloNT;

void SC_MAC_StoreSlotDataTraceSet( uint8 indexSlotNumber, BurstDataStruc XDATA *dataPtr, uint8 carrier, uint16 resolvingFlags)
{
    uint8 slotDataSetsValid = frameDataTraceSet.slotDataSetsValid;
    
    if ( frameDataTraceEnable && dataPtr && ( slotDataSetsValid < 12))
    {
        frameDataTraceSet.slotData[slotDataSetsValid].length              = sizeof( struct SC_MAC_SlotDataTraceSet) - 1;
        frameDataTraceSet.slotData[slotDataSetsValid].indexSlotNumberDiv2 = indexSlotNumber >> 1;
        frameDataTraceSet.slotData[slotDataSetsValid].phase               = 0;
        frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags      = ( uint8)resolvingFlags; // send only the lower 8 bit to the tracer
        
        // received slot?
        if ( !( resolvingFlags & CS_MAC_SLOT_DATA_TRACE_TX_FROM_HERE))
        {
            if ( SYNC_OK)
            {
                frameDataTraceSet.slotData[slotDataSetsValid].phase           = PHASE;
                frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SFIELD_VALID_RESOLVED;
            }

            if ( A_CRC_OK)
                frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_AFIELD_VALID_CRC_RESOLVED;
        }

        frameDataTraceSet.slotData[slotDataSetsValid].carrier = carrier;

        memcpy( frameDataTraceSet.slotData[slotDataSetsValid].aFieldData, &( dataPtr->head), 6);

        // reduce trace depth in case of specific MAC elements
        switch ( dataPtr->head & MAC_HDR_MSK)
        {
            case MAC_HDR_CT_0 :
            case MAC_HDR_CT_1 :
                frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                break;

            case MAC_HDR_NT :
                if ( ( macHeaderTraceModuloNT++ % 10)
                  && ( !memcmp( dataPtr->tail, rfpi, 5)
                    || ( ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED)
                      && !memcmp( inboundBroadcastBearerControlSet.rfpi, dataPtr->tail, 4)
                      && ( ( inboundBroadcastBearerControlSet.rfpi[4] & 0xF8) == ( dataPtr->tail[4] & 0xF8))))
                  && !( resolvingFlags & CS_MAC_SLOT_DATA_TRACE_NO_EMISSION_WAKEUP_TRIGGER))
                    frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                break;
        }
        
        frameDataTraceSet.slotDataSetsValid++;
    }
}
#endif

void SC_MAC_InitInstance( uint8 instanceIndex)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "init instance %d\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC

    memset( &macControlSet[instanceIndex], 0, sizeof( struct SC_MAC_InstanceControlSet));

    macControlSet[instanceIndex].companionInstanceIndex    = SC_MAC_INSTANCE_UNASSIGNED;
    macControlSet[instanceIndex].hlAssistanceInstanceIndex = SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED;
    macControlSet[instanceIndex].bFieldType                = MAC_B_FIELD_NO_B_FIELD;

    // init distortion index
    macControlSet[instanceIndex].distortControlSetIndex = SC_MAC_DISTORT_CONTROL_SET_INDEX_UNASSIGNED;
   
    // init rx slot synth
    // macControlSet[instanceIndex].rxSlotSynth.carrierFrequency    = 5;
    macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = 0;
    macControlSet[instanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_FIXED;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeAField   = SC_RECEIVE_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField   = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;
    
    // init tx slot synth
    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat  = SC_TRANSMIT_SLOT_FORMAT_IDLE;
    // macControlSet[instanceIndex].txSlotSynth.carrierFrequency    = 5;
    macControlSet[instanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].txSlotSynth.txBuffer            = 0;
    macControlSet[instanceIndex].txSlotSynth.transmitModeAField  = SC_TRANSMIT_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].txSlotSynth.transmitModeBField  = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
    
    // init legacy informations (from old structure of stub)
    FpSlotData[instanceIndex].bCcfId    = SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED;
    FpSlotData[instanceIndex].rfcarrier = 5;
    
    // Register for RSSI microwire
    FpDectBmcDataRam( SlotBank[instanceIndex]).RssiData.RegAdr = 0xA4;
    
    fp_xbc_XbcState[instanceIndex] = xbc_state_IRC;
}

void SC_MAC_Init()
{
    uint8 instanceIndex;
    uint8 carrierIndex;
    uint8 slotTupelIndex;

    // init inbound broadcast bearer control
    memset( &inboundBroadcastBearerControlSet, 0, sizeof( struct SC_MAC_InboundBroadcastBearerControlSet));
    inboundBroadcastBearerControlSet.instanceIndex           = SC_MAC_INSTANCE_UNASSIGNED;
    inboundBroadcastBearerControlSet.predictiveInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;

    // init outbound broadcast bearer control
    memset( &outboundBroadcastBearerControlSet, 0, sizeof( struct SC_MAC_OutboundBroadcastBearerControlSet));
    outboundBroadcastBearerControlSet.instanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
    outboundBroadcastBearerControlSet.rpn           = 0;

    // init instance control sets
    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        SC_MAC_InitInstance( instanceIndex);

    // init distortion control sets
    memset( &distortionControlSet, 0, sizeof( struct SC_MAC_DistortionControlSet) * SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS);
    
    // init distort test set
/*
    memcpy(  distortionControlSet[0].distortPMID, "\xFF\xFF\xFF", 3);
    distortionControlSet[0].distortFlags          = SC_MAC_DISTORT_FLAG_TO_FIXED | SC_MAC_DISTORT_FLAG_TO_PORTABLE;
    distortionControlSet[0].distortValueProtect   = SC_MAC_DISTORT_PROTECT_DEFAULT;
    distortionControlSet[0].distortValueInterval  = SC_MAC_DISTORT_INTERVAL_DEFAULT;
    distortionControlSet[0].distortValueConsecute = SC_MAC_DISTORT_CONSECUTE_DEFAULT;
*/    
    // init rssi control set
    memset( &rssiValueSets, 0, sizeof( struct SC_MAC_RssiValueSets));
    for ( carrierIndex = 0; carrierIndex < SC_NUMBER_OF_CARRIERS; carrierIndex++)
        for ( slotTupelIndex = 0; slotTupelIndex < SC_NUMBER_OF_SLOT_TUPEL; slotTupelIndex++)
            rssiValueSets.rssiOnCarrier[carrierIndex].rssiOnSlot[slotTupelIndex] = SC_MAC_RSSI_RESET_VALUE;
}

uint8 SC_MAC_GET_INSTANCE_IN_STATE( uint8 instanceState)
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( fp_xbc_XbcState[instanceIndex] == instanceState)
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == instanceState)))
            return instanceIndex;
    return SC_MAC_INSTANCE_UNASSIGNED;
}
/*
uint8 SC_MAC_GET_INSTANCE_IN_STATE_HIGHEST_SLOT_NUMBER( uint8 instanceState)
{
    uint8 instanceIndex;
    uint8 highestSlotNumber = 0;
    uint8 instanceIndexHighestSlotNumber = SC_MAC_INSTANCE_UNASSIGNED;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( fp_xbc_XbcState[instanceIndex] == instanceState)
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == instanceState)))
            if ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) >= highestSlotNumber)
            {
                highestSlotNumber = SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
                instanceIndexHighestSlotNumber = instanceIndex;
            }
    return instanceIndexHighestSlotNumber;
}
*/
uint8 SC_MAC_GetBlindFullSlotInfoState( uint8 *blindFullSlotInfo, uint8 firstSlotNumber)
{
    if ( firstSlotNumber > 3)
        return ( blindFullSlotInfo[1] & ( 0x80 >> ( firstSlotNumber - 4)));
    return ( blindFullSlotInfo[0] & ( 0x08 >> firstSlotNumber));
}

uint8 SC_MAC_ClearBlindFullSlotInfoState( uint8 *blindFullSlotInfo, uint8 firstSlotNumber)
{
    if ( firstSlotNumber > 3)
        return ( blindFullSlotInfo[1] &= ~( 0x80 >> ( firstSlotNumber - 4)));
    return ( blindFullSlotInfo[0] &= ~( 0x08 >> firstSlotNumber));
}

inline uint8 SC_MAC_RssiAproximateValue( uint8 oldRssiValue, uint8 newRssiValue)
{ 
    if ( newRssiValue >= oldRssiValue)
        return newRssiValue;
    return ( oldRssiValue - 1);
}

#define SC_MAC_ALLOC_CHECK_FLAG_NONE                            0
#define SC_MAC_ALLOC_CHECK_FLAG_INIT_IRC                        0x01
#define SC_MAC_ALLOC_CHECK_FLAG_AGAINST_INBOUND_BLIND_SLOT_INFO 0x02
#define SC_MAC_ALLOC_CHECK_FLAG_APROXIMATE_BOTH_SLOTS           0x04

uint8 SC_MAC_AllocInstance( uint8 excludeInstanceIndex, uint8 checkFlags, uint8 *carrierPtr, uint8 *rssiValuePtr)
{
    uint8 carrierIndex;
    uint8 slotTupelIndex;
    uint8 bestCarrier       = SC_NUMBER_OF_CARRIERS;
    uint8 bestRssiValue     = SC_MAC_RSSI_RESET_VALUE;
    uint8 bestInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;

    for ( carrierIndex = 0; carrierIndex < SC_NUMBER_OF_CARRIERS; carrierIndex++)
        for ( slotTupelIndex = 0; slotTupelIndex < ( SC_NUMBER_OF_SLOT_TUPEL / 2); slotTupelIndex++)
        {
            uint8 instanceIndex = SC_GET_INSTANCE_FROM_SLOT( slotTupelIndex * 2);
            uint8 compareRssiValue;

            if ( checkFlags & SC_MAC_ALLOC_CHECK_FLAG_APROXIMATE_BOTH_SLOTS)
                compareRssiValue = ( rssiValueSets.rssiOnCarrier[carrierIndex].rssiOnSlot[slotTupelIndex] 
                                   + rssiValueSets.rssiOnCarrier[carrierIndex].rssiOnSlot[slotTupelIndex + ( SC_NUMBER_OF_SLOT_TUPEL / 2)]) >> 1;
            else   
                compareRssiValue = rssiValueSets.rssiOnCarrier[carrierIndex].rssiOnSlot[slotTupelIndex];
            
            if ( ( instanceIndex != excludeInstanceIndex)
              && ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_IRC)
                || ( ( checkFlags & SC_MAC_ALLOC_CHECK_FLAG_INIT_IRC)
                  && ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
                  && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_IRC)))
              && ( bestRssiValue >= compareRssiValue)
              && ( !( checkFlags & SC_MAC_ALLOC_CHECK_FLAG_AGAINST_INBOUND_BLIND_SLOT_INFO)
                || SC_MAC_GetBlindFullSlotInfoState( inboundBroadcastBearerControlSet.blindFullSlotInfo, slotTupelIndex * 2)))
            {
                bestCarrier       = carrierIndex;
                bestRssiValue     = compareRssiValue;
                bestInstanceIndex = instanceIndex;
            }     
        }

    if ( carrierPtr)
        *carrierPtr = bestCarrier;
    if ( rssiValuePtr)
        *rssiValuePtr = bestRssiValue;
    return bestInstanceIndex;
}

uint8 SC_MAC_FreeInstance( uint8 instanceIndex)
{   
    if ( instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS)
    {
        SC_MAC_InitInstance( instanceIndex);
        return 0; // OK
    }
    return 1; // invalid instanceIndex
}

uint8 SC_MAC_GetInstanceByPMID( uint8 excludeInstanceIndex, uint8 instanceState, uint8 *pmid)
{
    uint8 instanceIndex;
    
    if ( pmid)
        for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
            if ( ( instanceIndex != excludeInstanceIndex)
              && ( fp_xbc_XbcState[instanceIndex] == instanceState)
              && !memcmp( pmid, macControlSet[instanceIndex].lastUsedPMID, 3))
                return instanceIndex;
    return SC_MAC_INSTANCE_UNASSIGNED;
}

uint8 SC_MAC_AllocHigherLayerInstance()
{
    uint8 hlInstanceIndex;
    uint8 macCheckInstanceIndex;

    for ( hlInstanceIndex = 1; hlInstanceIndex < SC_HIGHER_LAYER_NUMBER_OF_INSTANCE_SETS; hlInstanceIndex++)
    {
        macCheckInstanceIndex = 0; 
        while ( macCheckInstanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS)
        { 
            if ( ( FpSlotData[macCheckInstanceIndex].bCcfId == hlInstanceIndex)
              || ( macControlSet[macCheckInstanceIndex].hlAssistanceInstanceIndex == hlInstanceIndex))
                break;
            macCheckInstanceIndex++; 
        }

        // no mac instance uses this hl instance
        if ( macCheckInstanceIndex == SC_MAC_NUMBER_OF_INSTANCE_SETS)
        {
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "alloc hl inst %d\n", hlInstanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
            return hlInstanceIndex;
        }
    }
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "alloc hl inst failed\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
    return SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED;
}
                                                
void SC_MAC_CopyInstanceCapabilities( uint8 instanceIndex, uint8 originInstanceIndex)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "copy inst %d => %d, rx %d, tx %d, flags %x\n", 
            originInstanceIndex, 
            instanceIndex, 
            macControlSet[originInstanceIndex].rxSlotSynth.rxBuffer,
            macControlSet[originInstanceIndex].txSlotSynth.txBuffer,
            macControlSet[originInstanceIndex].modeFlags);
#endif // ifdef STUB_DEBUG_UNI_XBC

    FpSlotData[instanceIndex].bCcfId                           = FpSlotData[originInstanceIndex].bCcfId;
    macControlSet[instanceIndex].hlAssistanceInstanceIndex     = macControlSet[originInstanceIndex].hlAssistanceInstanceIndex;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer          = macControlSet[originInstanceIndex].rxSlotSynth.rxBuffer;
    macControlSet[instanceIndex].txSlotSynth.txBuffer          = macControlSet[originInstanceIndex].txSlotSynth.txBuffer;
    macControlSet[instanceIndex].modeFlags                     = macControlSet[originInstanceIndex].modeFlags;

    SC_BUILD_CopyScramblerAndEncryption( instanceIndex, originInstanceIndex);
}

void SC_MAC_SynchonizeDlcSequenceNumbers( uint8 instanceIndex)
{
    uint8 originInstanceIndex;

    originInstanceIndex = SC_MAC_GetInstanceByPMID( instanceIndex, 
                                                    xbc_state_OUTBOUND_REPEATER_TBC,
                                                    macControlSet[instanceIndex].lastUsedPMID);
    if ( originInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
    {
        macControlSet[instanceIndex].dlcRxNr = macControlSet[originInstanceIndex].dlcRxNr;
        macControlSet[instanceIndex].dlcTxNs = macControlSet[originInstanceIndex].dlcTxNs;
    } 

    if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
    {
        originInstanceIndex = SC_MAC_GetInstanceByPMID( macControlSet[instanceIndex].companionInstanceIndex, 
                                                        xbc_state_INBOUND_REPEATER_TBC,
                                                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].lastUsedPMID);
        if ( originInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
        {
            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcRxNr = macControlSet[originInstanceIndex].dlcRxNr;
            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs = macControlSet[originInstanceIndex].dlcTxNs;
        }
    }    
}

void SC_MAC_SwapRxTx( uint8 instanceIndex)
{
    uint8 tempBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;

    // swap buffer
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer = macControlSet[instanceIndex].txSlotSynth.txBuffer;
    macControlSet[instanceIndex].txSlotSynth.txBuffer = tempBuffer;
    
    // swap slot synthisation
    SC_BUILD_SwapScramblerAndEncryption( instanceIndex);
}

void SC_MAC_UpdateSlotSynth( uint8 instanceIndex)
{
    SC_BUILD_BuildRxSlotCombo( instanceIndex, 
                               FpSlotData[instanceIndex].rfcarrier, // macControlSet[instanceIndex].rxSlotSynth.carrierFrequency,
                               macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType,
                               macControlSet[instanceIndex].rxSlotSynth.rxBuffer,
                               macControlSet[instanceIndex].rxSlotSynth.partToActAs,
                               macControlSet[instanceIndex].rxSlotSynth.receiveModeAField,
                               macControlSet[instanceIndex].rxSlotSynth.receiveModeBField);
    
    switch ( macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat)
    {
        case SC_TRANSMIT_SLOT_FORMAT_IDLE :
            SC_BUILD_BuildTxIdleSlotCombo( instanceIndex);
            break; 

        case SC_TRANSMIT_SLOT_FORMAT_TRANSMIT :
            SC_BUILD_BuildTxSlotCombo( instanceIndex, 
                                       FpSlotData[instanceIndex].rfcarrier, // macControlSet[instanceIndex].txSlotSynth.carrierFrequency,
                                       macControlSet[instanceIndex].txSlotSynth.slotFieldFormatType,
                                       macControlSet[instanceIndex].txSlotSynth.txBuffer,
                                       macControlSet[instanceIndex].txSlotSynth.transmitModeAField,
                                       macControlSet[instanceIndex].txSlotSynth.transmitModeBField);
            break;
    }
}

void SC_MAC_RecycleInstance( uint8 instanceIndex)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "INSTANCE Recycle instance %d slot %d, carrier %d\n", instanceIndex, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
        
    FpSlotData[instanceIndex].rfcarrier = 5;
    
    macControlSet[instanceIndex].stateToEnterAfterInit = xbc_state_IRC;
    fp_xbc_XbcState[instanceIndex] = xbc_state_INIT;
}

void SC_MAC_RecycleSwitchedInstances( uint8 instanceIndex)
{
    uint8 checkForAlternateInboundRepeaterTbc = 0;

    // free this instance, if not inbound broadcast bearer
    if ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
    {
#ifdef STUB_DEBUG_UNI_XBC
        PRINTF( "Keep instance %d rxSlot %d, carrier %d, as IN DBC\n", instanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
        
        macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
        fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
    }
    else
    { 
        // free this instance, if not outbound broadcast bearer
        if ( instanceIndex == outboundBroadcastBearerControlSet.instanceIndex)
        {
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "Keep instance %d rxSlot %d, carrier %d, as OUT DBC\n", instanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
        
            macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_FIXED;
            fp_xbc_XbcState[instanceIndex] = xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL;
            checkForAlternateInboundRepeaterTbc = 1;
        }
        else
            SC_MAC_RecycleInstance( instanceIndex);
    }        
    
    if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
      && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].companionInstanceIndex == instanceIndex))
    {
        // free companion instance, if not inbound broadcast bearer
        if ( macControlSet[instanceIndex].companionInstanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
        {
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "Keep instance %d rxSlot %d, carrier %d, as IN DBC\n", macControlSet[instanceIndex].companionInstanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( macControlSet[instanceIndex].companionInstanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
            
            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
            fp_xbc_XbcState[macControlSet[instanceIndex].companionInstanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
        }
        else
        {
            // free companion instance, if not outbound broadcast bearer
            if ( macControlSet[instanceIndex].companionInstanceIndex == outboundBroadcastBearerControlSet.instanceIndex)
            {
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "Keep instance %d rxSlot %d, carrier %d, as OUT DBC\n", macControlSet[instanceIndex].companionInstanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( macControlSet[instanceIndex].companionInstanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
                
                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_FIXED;
                fp_xbc_XbcState[macControlSet[instanceIndex].companionInstanceIndex] = xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL;
                checkForAlternateInboundRepeaterTbc = 1;
            }
            else
                SC_MAC_RecycleInstance( macControlSet[instanceIndex].companionInstanceIndex);
        }        
        
        // unbind linked instances
        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].companionInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
    }
    macControlSet[instanceIndex].companionInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;

    // replace outbound broadcast bearer to running inbound TBC if available
    if ( checkForAlternateInboundRepeaterTbc)
    {
        uint8 instanceIndexInAlternateInboundRepeaterTbc = SC_MAC_GET_INSTANCE_IN_STATE( xbc_state_INBOUND_REPEATER_TBC);
        
        if ( instanceIndexInAlternateInboundRepeaterTbc != SC_MAC_INSTANCE_UNASSIGNED)
        {
            outboundBroadcastBearerControlSet.instanceIndex = instanceIndexInAlternateInboundRepeaterTbc;
            outboundBroadcastBearerControlSet.closeCounter  = SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_STANDARD;
        }
    }       
}

void SC_MAC_RequestLock( uint8 instanceIndex)
{
    // clear RFPI locked, static system information (because slot number my be not longer valid) and evaluation
    inboundBroadcastBearerControlSet.capabilitiesValidFlags &= ~( FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED 
                                                                | FIXED_PART_CAPABILITY_STATIC_SYSTEM_INFORMATION_VALID 
                                                                | FIXED_PART_CAPABILITY_MULTI_FRAME_NUMBER_VALID
                                                                | FIXED_PART_CAPABILITY_SWISSVOICE_COMPATIBLE_FLAG
                                                                | FIXED_PART_CAPABILITY_EVALUATED);
    
    // clear all information if RFPI is not in account
    if ( !( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_ACCOUNTED))
        inboundBroadcastBearerControlSet.capabilitiesValidFlags = 0;
    
    // reset timer
    inboundBroadcastBearerControlSet.t207InvalidFrame0CRCCount = 0; // reset T207
    inboundBroadcastBearerControlSet.t208NoNTWithPARICount     = 0; // reset T208
    
    FpSdPtr->rfcarrier++;
    if ( FpSdPtr->rfcarrier > 9)
        FpSdPtr->rfcarrier = 0;

    macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = 0;
    macControlSet[instanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_PORTABLE;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeAField   = SC_RECEIVE_MODE_AFIELD_LOCK_NEW;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField   = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;
}

void SC_MAC_ReinitializeSlotLayout( uint8 excludeInstanceIndex1, uint8 excludeInstanceIndex2, uint8 forceExecution)
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++) 
        if ( ( instanceIndex != excludeInstanceIndex1)
          && ( instanceIndex != excludeInstanceIndex2)
          && ( !( ( fp_xbc_XbcState[instanceIndex] == xbc_state_IRC) 
               || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
                 && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_IRC)))
            || forceExecution))
            SC_MAC_RecycleInstance( instanceIndex);
}

#define SC_MAC_IN_BLIND_SLOT_INFO_KEEP_FREE 1

void SC_MAC_UpdateOutboundBlindSlotInfo()
{
    uint8  instanceIndex;
    uint16 outBlindSlotInfoMask    = 0;
    uint8  outBlindSlotInfoCount   = 0;
    uint8  inBlindSlotInfoKeepFree = SC_MAC_IN_BLIND_SLOT_INFO_KEEP_FREE;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
    {
        if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_IRC) 
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_IRC)))
        { 
            if ( inBlindSlotInfoKeepFree && SC_MAC_GetBlindFullSlotInfoState( inboundBroadcastBearerControlSet.blindFullSlotInfo, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex)))
                inBlindSlotInfoKeepFree--; 
            else
            {
                outBlindSlotInfoMask |= ( 0x800 >> SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex));
                outBlindSlotInfoCount++;
            }         
        }
    }
        
    // hide slot layouts where ist no way to serve this slot downlink to fixed part!
    if ( inBlindSlotInfoKeepFree == SC_MAC_IN_BLIND_SLOT_INFO_KEEP_FREE)
        outBlindSlotInfoMask = 0;

#ifdef STUB_DEBUG_UNI_XBC
    if ( ( outboundBroadcastBearerControlSet.blindSlotInfo[0] != ( uint8)( outBlindSlotInfoMask >> 8))
      || ( outboundBroadcastBearerControlSet.blindSlotInfo[1] != ( uint8)outBlindSlotInfoMask))
        PRINTF( "OUT Blind Slot Mask changed old: 0x%x,0x%x new: 0x%x,0x%x\n", 
                outboundBroadcastBearerControlSet.blindSlotInfo[0],
                outboundBroadcastBearerControlSet.blindSlotInfo[1],
                ( uint8)( outBlindSlotInfoMask >> 8),
                ( uint8)outBlindSlotInfoMask);
#endif // ifdef STUB_DEBUG_UNI_XBC

    outboundBroadcastBearerControlSet.blindSlotInfo[0] = ( uint8)( outBlindSlotInfoMask >> 8);
    outboundBroadcastBearerControlSet.blindSlotInfo[1] = ( uint8)outBlindSlotInfoMask;
}

void SC_MAC_StartInboundBroadcastBearer( uint8 instanceIndex, uint8 rfCarrier)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "INSTANCE Start Inbound Broadcast Bearer instance %d slot %d, carrier %d\n", instanceIndex, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex), rfCarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC

    FpSlotData[instanceIndex].rfcarrier = rfCarrier;
    
    macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = 0;
    macControlSet[instanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_PORTABLE;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeAField   = SC_RECEIVE_MODE_AFIELD_ADJUSTED;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField   = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;

    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat  = SC_TRANSMIT_SLOT_FORMAT_IDLE;
    
    macControlSet[instanceIndex].stateToEnterAfterInit = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
    fp_xbc_XbcState[instanceIndex] = xbc_state_INIT;
    
    inboundBroadcastBearerControlSet.instanceIndex = instanceIndex;
    
    SC_MAC_UpdateOutboundBlindSlotInfo();
}

uint8 SC_MAC_IsOutboundDummyBearerAvailable()
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL) 
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL)))
            return instanceIndex;
/*
        switch ( fp_xbc_XbcState[instanceIndex])
        {
            case xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL :
                return instanceIndex;

            case xbc_state_INIT :
                if ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL)
                    return instanceIndex;
                break;
        }
*/
    return SC_MAC_INSTANCE_UNASSIGNED;
}

void SC_MAC_StartOutboundBroadcastBearerInstance( uint8 instanceIndex, uint8 rfCarrier)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "INSTANCE Start Outbound Broadcast Bearer instance %d slot %d, carrier %d\n", instanceIndex, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex), rfCarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC

    FpSlotData[instanceIndex].rfcarrier = rfCarrier;
    
    macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = 0;
    macControlSet[instanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_FIXED;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeAField   = SC_RECEIVE_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField   = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;

    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat  = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
    macControlSet[instanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].txSlotSynth.txBuffer            = 0;
    macControlSet[instanceIndex].txSlotSynth.transmitModeAField  = SC_TRANSMIT_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].txSlotSynth.transmitModeBField  = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
    
    macControlSet[instanceIndex].operationTimeoutCount = 0;
    
    macControlSet[instanceIndex].stateToEnterAfterInit = xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL;
    fp_xbc_XbcState[instanceIndex] = xbc_state_INIT;
    
    outboundBroadcastBearerControlSet.instanceIndex = instanceIndex;
    
    SC_MAC_UpdateOutboundBlindSlotInfo();
}

#define SC_MAC_START_DUMMY_BEARER_IF_NOT_AVALABLE   0
#define SC_MAC_START_DUMMY_BEARER_FORCE_NEW         1

uint8 SC_MAC_StartOutboundBroadcastBearer( uint8 startDummyBearerMode)
{
    uint8 instanceIndex;
    uint8 bestCarrier = SC_NUMBER_OF_CARRIERS;
    
    instanceIndex = SC_MAC_IsOutboundDummyBearerAvailable();
    if ( ( instanceIndex == SC_MAC_INSTANCE_UNASSIGNED)
      || ( startDummyBearerMode == SC_MAC_START_DUMMY_BEARER_FORCE_NEW))
    {
        instanceIndex = SC_MAC_AllocInstance( SC_MAC_INSTANCE_UNASSIGNED, SC_MAC_ALLOC_CHECK_FLAG_INIT_IRC, &bestCarrier, 0);
        if ( ( instanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
          && ( bestCarrier != SC_NUMBER_OF_CARRIERS))
            SC_MAC_StartOutboundBroadcastBearerInstance( instanceIndex, bestCarrier);
    
    }
    return instanceIndex;
}

void SC_MAC_StopOutboundBroadcastBearer()
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL) 
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL)))
            SC_MAC_RecycleInstance( instanceIndex);

    outboundBroadcastBearerControlSet.instanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
}

void SC_MAC_StartOutboundFixedPartRequestBearerInstance( uint8 instanceIndex, uint8 rfCarrier)
{
#ifdef STUB_DEBUG_UNI_XBC
    PRINTF( "INSTANCE Start Outbound FP_REQ Bearer instance %d slot %d, carrier %d\n", instanceIndex, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex), rfCarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC

    FpSlotData[instanceIndex].rfcarrier = rfCarrier;
    
    macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = 0;
    macControlSet[instanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_PORTABLE;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeAField   = SC_RECEIVE_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField   = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;

    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat  = SC_TRANSMIT_SLOT_FORMAT_IDLE; // becomes "TRANSMIT" in state handler
    macControlSet[instanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_DUMMY_BEARER;
    macControlSet[instanceIndex].txSlotSynth.txBuffer            = 0;
    macControlSet[instanceIndex].txSlotSynth.transmitModeAField  = SC_TRANSMIT_MODE_AFIELD_STANDARD;
    macControlSet[instanceIndex].txSlotSynth.transmitModeBField  = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
    
    macControlSet[instanceIndex].operationTimeoutCount = 0;
    
    macControlSet[instanceIndex].stateToEnterAfterInit = xbc_state_OUTBOUND_FP_REQUEST_TBC;
    fp_xbc_XbcState[instanceIndex] = xbc_state_INIT;
    
    SC_MAC_UpdateOutboundBlindSlotInfo();
}

uint8 SC_MAC_StartOutboundFixedPartRequestBearer()
{
    uint8 instanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
    uint8 bestCarrier   = SC_NUMBER_OF_CARRIERS;
    
    instanceIndex = SC_MAC_AllocInstance( instanceIndex, 
                                          SC_MAC_ALLOC_CHECK_FLAG_INIT_IRC
                                        | SC_MAC_ALLOC_CHECK_FLAG_AGAINST_INBOUND_BLIND_SLOT_INFO 
                                        | SC_MAC_ALLOC_CHECK_FLAG_APROXIMATE_BOTH_SLOTS, 
                                          &bestCarrier, 0);
    if ( ( instanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
      && ( bestCarrier != SC_NUMBER_OF_CARRIERS))
        SC_MAC_StartOutboundFixedPartRequestBearerInstance( instanceIndex, bestCarrier);
    
    return instanceIndex;
}

void SC_MAC_StopOutboundFixedPartRequestBearer()
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
        if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_FP_REQUEST_TBC) 
          || ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INIT)
            && ( macControlSet[instanceIndex].stateToEnterAfterInit == xbc_state_OUTBOUND_FP_REQUEST_TBC)))
            SC_MAC_RecycleInstance( instanceIndex);
}

void SC_MAC_StoreAndEvaluateMACLayerInformation( uint8 instanceIndex, BurstDataStruc XDATA *rxDataPtr)
{
    uint8 replaceInstanceIndex;
    uint8 blindSlotInfoModified = 0;
    
    switch ( rxDataPtr->tail[3] & MAC_PT_INFO_TYPE_MASK)
    {
        case MAC_PT_INFO_TYPE_FILL_BITS_OR_LONG_SLOT_INFO :
            
            if ( ( inboundBroadcastBearerControlSet.blindLongSlotInfo[0] != rxDataPtr->tail[3])
              || ( inboundBroadcastBearerControlSet.blindLongSlotInfo[1] != rxDataPtr->tail[4]))
            { 
                blindSlotInfoModified = 1;
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "IN Blind Long Slot Mask changed old: 0x%x,0x%x new: 0x%x,0x%x\n", 
                        inboundBroadcastBearerControlSet.blindLongSlotInfo[0],
                        inboundBroadcastBearerControlSet.blindLongSlotInfo[1],
                        rxDataPtr->tail[3],
                        rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
            }        
            
            memcpy( inboundBroadcastBearerControlSet.blindLongSlotInfo, &rxDataPtr->tail[3], 2);

            if ( blindSlotInfoModified)
                SC_MAC_UpdateOutboundBlindSlotInfo();
            break;
        
        case MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_CIRCUIT_MODE :
            
            if ( ( inboundBroadcastBearerControlSet.blindFullSlotInfo[0] != rxDataPtr->tail[3])
              || ( inboundBroadcastBearerControlSet.blindFullSlotInfo[1] != rxDataPtr->tail[4]))
            {  
                blindSlotInfoModified = 1;
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "IN Blind Full Slot Mask changed old: 0x%x,0x%x new: 0x%x,0x%x\n", 
                        inboundBroadcastBearerControlSet.blindFullSlotInfo[0],
                        inboundBroadcastBearerControlSet.blindFullSlotInfo[1],
                        rxDataPtr->tail[3],
                        rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
            }       
            
            memcpy( inboundBroadcastBearerControlSet.blindFullSlotInfo, &rxDataPtr->tail[3], 2);
            inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_FULL_BLIND_SLOT_INFO_VALID;

            if ( blindSlotInfoModified)
                SC_MAC_UpdateOutboundBlindSlotInfo();
            break;
        
        case MAC_PT_INFO_TYPE_OTHER_BEARER :
        case MAC_PT_INFO_TYPE_RECOMMENDED_OTHER_BEARER :
        case MAC_PT_INFO_TYPE_DUMMY_OR_CL_BEARER_POSITION :
        case MAC_PT_INFO_TYPE_CL_BEARER_POSITION :
            if ( ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_EVALUATED)
#ifdef SC_INTERNAL_RADIO_CALIBRATION
              && ( inboundBroadcastBearerControlSet.calibrationState != SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION)
#endif // SC_INTERNAL_RADIO_CALIBRATION
               )
            {
                if ( ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) == ( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK))
                  && ( FpSdPtr->rfcarrier != rxDataPtr->tail[4]))
                {
                    // change frequency only
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "IN DBC keep slot, but change carrier from %d to %d\n", FpSdPtr->rfcarrier, rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    FpSdPtr->rfcarrier = rxDataPtr->tail[4];
                    build_fp_SetFrequency( FpSdPtr->rfcarrier, FREQ_RX);
                }

                replaceInstanceIndex = SC_GET_INSTANCE_FROM_SLOT( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK);
                if ( instanceIndex != replaceInstanceIndex)
                {
                    uint8 designatedXbcState = fp_xbc_XbcState[replaceInstanceIndex];

                    if ( designatedXbcState == xbc_state_INIT)
                        designatedXbcState = macControlSet[replaceInstanceIndex].stateToEnterAfterInit;

                    switch ( designatedXbcState)
                    {
                        case xbc_state_IRC :
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "IN DBC new instance %d, slot %d, carrier %d\n", replaceInstanceIndex, ( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK), rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            SC_MAC_StartInboundBroadcastBearer( replaceInstanceIndex, rxDataPtr->tail[4]);
                            break;

                        case xbc_state_INBOUND_ANALYZER_TBC :
                        case xbc_state_OUTBOUND_REPEATER_TBC :
/*
                            #ifndef SC_MAC_ANALYZER_MONITOR_ALL_SLOTS
                            if ( ( fp_xbc_XbcState[replaceInstanceIndex] == xbc_state_INBOUND_TBC)
                            #endif
                            #ifdef SC_MAC_ANALYZER_MONITOR_ALL_SLOTS
*/
                            if ( 0
//                            #endif
                              || ( SC_GET_FIRST_SLOT_FROM_INSTANCE( replaceInstanceIndex) != ( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK))
                              || ( FpSlotData[replaceInstanceIndex].rfcarrier != rxDataPtr->tail[4]))
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "IN DBC change to outdated TBC instance %d, slot %d, carrier %d cleanup companuion, if available\n", replaceInstanceIndex, ( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK), rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                SC_MAC_StartInboundBroadcastBearer( replaceInstanceIndex, rxDataPtr->tail[4]);
                                
                                if ( macControlSet[replaceInstanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                {
                                    SC_MAC_RecycleInstance( macControlSet[replaceInstanceIndex].companionInstanceIndex);
                                    
                                    // unbind linked instances
                                    macControlSet[macControlSet[replaceInstanceIndex].companionInstanceIndex].companionInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
                                    macControlSet[replaceInstanceIndex].companionInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
                                }
                            }
                            else
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "IN DBC change to OUT TBC instance %d, slot %d, carrier %d\n", replaceInstanceIndex, ( rxDataPtr->tail[3] & ~MAC_PT_INFO_TYPE_MASK), rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                inboundBroadcastBearerControlSet.instanceIndex = replaceInstanceIndex;
                            }
                            break;

                        case xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL :
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "IN DBC FAILED!!! to change, instance %d in state %d, try to replace OUT DBC\n", replaceInstanceIndex, fp_xbc_XbcState[replaceInstanceIndex]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            inboundBroadcastBearerControlSet.predictiveInstanceIndex    = replaceInstanceIndex;
                            inboundBroadcastBearerControlSet.predictiveCarrierFrequency = rxDataPtr->tail[4];
                            if ( ( outboundBroadcastBearerControlSet.instanceIndex == replaceInstanceIndex) 
                              && !outboundBroadcastBearerControlSet.closeCounter
                              && outboundBroadcastBearerControlSet.rpn)
                            {
                                outboundBroadcastBearerControlSet.closeCounter = SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_FAST;
                            
                                if ( SC_MAC_StartOutboundBroadcastBearer( SC_MAC_START_DUMMY_BEARER_FORCE_NEW) == SC_MAC_INSTANCE_UNASSIGNED)
                                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                            }
                            break;

                        default :
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "IN DBC change in progress, instance %d in state %d, try to replace OUT DBC\n", replaceInstanceIndex, fp_xbc_XbcState[replaceInstanceIndex]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            break;
                    }
                }
            }
            break;

#ifdef STUB_DEBUG_UNI_XBC
        default :
            // PRINTF( "PT info type other: %*B\n", 6, &rxDataPtr->head);
            break;
#endif // ifdef STUB_DEBUG_UNI_XBC
    }
}

uint8 SC_MAC_StoreAndEvaluateInboundBroadcastBearerInformation( uint8 instanceIndex, BurstDataStruc XDATA *rxDataPtr, uint8 *broadcastMessageFound)
{
    uint8 replaceInstanceIndex;
    uint8 lockToRfpi = 0;

    switch ( rxDataPtr->head & MAC_HDR_MSK)
    {
        case MAC_HDR_NT :
/*
            rxDataPtr->tail[0] = ~rxDataPtr->tail[0];
            rxDataPtr->tail[1] = ~rxDataPtr->tail[1];
            rxDataPtr->tail[2] = ~rxDataPtr->tail[2];
            rxDataPtr->tail[3] = ~rxDataPtr->tail[3];
            rxDataPtr->tail[4] = ~rxDataPtr->tail[4];
*/
            if ( broadcastMessageFound)
                *broadcastMessageFound = 1;

            if ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_ACCOUNTED)
            {
                if ( memcmp( inboundBroadcastBearerControlSet.rfpi, rxDataPtr->tail, 4)
                  || ( ( inboundBroadcastBearerControlSet.rfpi[4] & 0xF8) != ( rxDataPtr->tail[4] & 0xF8)) 
                  || ( ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER) && ( rxDataPtr->tail[4] & 0x06)))
                {    
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "NT RFPI %*B received, but not the one %*B we are LOCKED to, frame %x\n", 5, rxDataPtr->tail, 5, inboundBroadcastBearerControlSet.rfpi, inboundBroadcastBearerControlSet.multiframeAndFrameNumber); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                    
                    if ( !( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED))
                        return 2;
                    
                    if ( inboundBroadcastBearerControlSet.t208NoNTWithPARICount < ( MAC_T208_MAX_NO_NT_WITH_PARI_COUNT - 5))
                        inboundBroadcastBearerControlSet.t208NoNTWithPARICount = MAC_T208_MAX_NO_NT_WITH_PARI_COUNT - 5;
                }
                else
                {
                    if ( !( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED)
                      || memcmp( inboundBroadcastBearerControlSet.rfpi, rxDataPtr->tail, 5))
                        lockToRfpi = 1;

                    if ( ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
                      && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED)
                      && ( inboundBroadcastBearerControlSet.rfpi[4] & 0x07)
                      && !( rxDataPtr->tail[4] & 0x07))
                    {
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "NT RFPI %*B fallback from %*B\n", 5, rxDataPtr->tail, 5, inboundBroadcastBearerControlSet.rfpi);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                        outboundBroadcastBearerControlSet.rpn = 0;
                        if ( SC_MAC_StartOutboundFixedPartRequestBearer() == SC_MAC_INSTANCE_UNASSIGNED)
                            inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                    }      

                    memcpy( inboundBroadcastBearerControlSet.rfpi, rxDataPtr->tail, 5); // update RFPI to the FP/REP we are locked to 
                    inboundBroadcastBearerControlSet.t208NoNTWithPARICount = 0;         // reset T208
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED;
                }      
            }
            else
            {
                if ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_FIXED_PART_CAPABILITY_VALID)
                {
                    if ( !( inboundBroadcastBearerControlSet.fixedPartCapabilities[4] & 0x08)
                      || ( inboundBroadcastBearerControlSet.searchMode == 2)
                      || ( ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER) && ( rxDataPtr->tail[4] & 0x06)))
                    {
                        // RFPI is NOT enrolling/serach/central, drop all other information and search for other base
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "NT RFPI %d, %*B new, but not enrolling/search/central\n", FpSdPtr->rfcarrier, 5, rxDataPtr->tail); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                        inboundBroadcastBearerControlSet.capabilitiesValidFlags = 0;
                        return 1;
                    }
                    lockToRfpi = 1;
                    
                    // RFPI is enroling; take it in account 
                    memcpy( inboundBroadcastBearerControlSet.rfpi, rxDataPtr->tail, 5);
                    inboundBroadcastBearerControlSet.t208NoNTWithPARICount = 0; // reset T208
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags = FIXED_PART_CAPABILITY_RFPI_VALID_ACCOUNTED | FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED;
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "NT RFPI new: %*B\n", 5, rxDataPtr->tail);
#endif // ifdef STUB_DEBUG_UNI_XBC
                }
            }

            // make RFPI persistent, if in analyzer mode
            if ( lockToRfpi && ( anaRepMode == SC_MAC_ANA_REP_MODE_ANALYZER))
            {
                RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));

                // store analyzed RFPI in driver
                newMail->Primitive          = RFPI_IND;
                newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
                newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_PROPAGATE | RFPI_OPERATION_IND_FLAG_LOCKED;
                newMail->rfpiInstance       = 0;
                memcpy( newMail->rfpi, inboundBroadcastBearerControlSet.rfpi, 5);
                memset( newMail->rfpiVersion, 0, 4);
                newMail->rfpiFlags          = 0;
                DeliverMail( ( uint8 *)newMail);
            }
            break;

        case MAC_HDR_QT :
            if ( broadcastMessageFound)
                *broadcastMessageFound = 1;
            
#ifdef STUB_DEBUG_UNI_XBC
            if ( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK) != 8)
                PRINTF( "DBC IN rxSlot %d carrier %d resync frame number %x to Modulo 8\n", 
                        SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                        FpSdPtr->rfcarrier,
                        ( uint16)inboundBroadcastBearerControlSet.multiframeAndFrameNumber);
#endif // ifdef STUB_DEBUG_UNI_XBC
            
            inboundBroadcastBearerControlSet.multiframeAndFrameNumber &= ~MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK;
            inboundBroadcastBearerControlSet.multiframeAndFrameNumber |= 8;

            switch ( rxDataPtr->tail[0] & MAC_QT_SYSTEM_INFORMATION_MASK)
            {
                case MAC_QT_SYSTEM_INFORMATION_STATIC_SYSTEM_INFORMATION_0 :
                case MAC_QT_SYSTEM_INFORMATION_STATIC_SYSTEM_INFORMATION_1 :
                    if ( memcmp( inboundBroadcastBearerControlSet.staticSystemInformation, rxDataPtr->tail, 5))
                    {
                        memcpy( inboundBroadcastBearerControlSet.staticSystemInformation, rxDataPtr->tail, 5);
#ifdef STUB_DEBUG_UNI_XBC
                        // PRINTF( "NT rec new Static System Information: %*B\n", 5, rxDataPtr->tail);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_STATIC_SYSTEM_INFORMATION_VALID;
#ifdef STUB_DEBUG_UNI_XBC
/*                    
                    if ( 1 || ( inboundBroadcastBearerControlSet.primaryReceiveCarrier != ( ( inboundBroadcastBearerControlSet.staticSystemInformation[4] + ( NUMBER_OF_CARRIERS - 1)) % NUMBER_OF_CARRIERS)))
                        PRINTF( "DBC IN rxSlot %d Update primary receive carrier from %d to %d\n", 
                                SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                                inboundBroadcastBearerControlSet.primaryReceiveCarrier,
                                ( inboundBroadcastBearerControlSet.staticSystemInformation[4] + ( NUMBER_OF_CARRIERS - 1)) % NUMBER_OF_CARRIERS);
*/                  
#endif // ifdef STUB_DEBUG_UNI_XBC
                    // inbound carrier to use in this frame (next possible TX)
                    inboundBroadcastBearerControlSet.primaryReceiveCarrier = inboundBroadcastBearerControlSet.staticSystemInformation[4] + ( SC_NUMBER_OF_CARRIERS - 1);
                    inboundBroadcastBearerControlSet.primaryReceiveCarrier %= SC_NUMBER_OF_CARRIERS;
                  
                    // synchonized outbound carrier given for next frame (program RX for next frame)
                    outboundBroadcastBearerControlSet.primaryReceiveCarrier = inboundBroadcastBearerControlSet.staticSystemInformation[4];
                    break;

                case MAC_QT_SYSTEM_INFORMATION_FIXED_PART_CAPABILITIES :
                    if ( memcmp( inboundBroadcastBearerControlSet.fixedPartCapabilities, rxDataPtr->tail, 5))
                    {
                        memcpy( inboundBroadcastBearerControlSet.fixedPartCapabilities, rxDataPtr->tail, 5);
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "QT rec new Fixed Part Capabilities XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX: %*B, %d\n", 5, rxDataPtr->tail, FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_FIXED_PART_CAPABILITY_VALID;
                    break;

                case MAC_QT_SYSTEM_INFORMATION_EXTENDED_FIXED_PART_CAPABILITIES :
                    if ( memcmp( inboundBroadcastBearerControlSet.extendedFixedPartCapabilities, rxDataPtr->tail, 5))
                    {
                        memcpy( inboundBroadcastBearerControlSet.extendedFixedPartCapabilities, rxDataPtr->tail, 5);
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "QT rec new Extended Fixed Part Capabilities: %*B\n", 5, rxDataPtr->tail);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_VALID;
                    break;
                
                case MAC_QT_SYSTEM_INFORMATION_MULTI_FRAME_NUMBER :
#ifdef STUB_DEBUG_UNI_XBC
                    // PRINTF( "QT multi frame number : %*B\n", 5, rxDataPtr->tail);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    inboundBroadcastBearerControlSet.multiframeAndFrameNumber &= 0x0000000FL;
                    inboundBroadcastBearerControlSet.multiframeAndFrameNumber |= ( ( uint32)rxDataPtr->tail[2]) << 20;
                    inboundBroadcastBearerControlSet.multiframeAndFrameNumber |= ( ( uint32)rxDataPtr->tail[3]) << 12;
                    inboundBroadcastBearerControlSet.multiframeAndFrameNumber |= ( ( uint32)rxDataPtr->tail[4]) << 4;
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_MULTI_FRAME_NUMBER_VALID;
                    break;

                case MAC_QT_SYSTEM_INFORMATION_EXTENDED_FIXED_PART_CAPABILITIES_PART_2 :
                    if ( memcmp( inboundBroadcastBearerControlSet.extendedFixedPartCapabilitiesPart2, rxDataPtr->tail, 5))
                    {
                        memcpy( inboundBroadcastBearerControlSet.extendedFixedPartCapabilitiesPart2, rxDataPtr->tail, 5);
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "QT rec new Extended Fixed Part Capabilities Part 2: %*B\n", 5, rxDataPtr->tail);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_PART2_VALID;
                    break;
                
                case MAC_QT_SYSTEM_INFORMATION_MANUFACTURER_EXCEPTION :
                    switch ( rxDataPtr->tail[0] & ~MAC_QT_SYSTEM_INFORMATION_MASK)
                    {
                        case 0x00 :
                            if ( !memcmp( rxDataPtr->tail, "\x70SAGH", 5))
                                inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_SWISSVOICE_COMPATIBLE_FLAG;
                            break;

                        case 0x01 :
#ifdef STUB_DEBUG_UNI_XBC
                            // PRINTF( "QT manufacturer 0x71 : %*B\n", 6, &rxDataPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC

                            // am I accounted?
                            if ( outboundBroadcastBearerControlSet.rpn && !( rxDataPtr->tail[1] & ( 0x01 << ( outboundBroadcastBearerControlSet.rpn - 2))))
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "QT manufacturer 0x71 : %*B, we are not accounted!!!\n", 6, &rxDataPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                outboundBroadcastBearerControlSet.rpn = 0;
                                if ( SC_MAC_StartOutboundFixedPartRequestBearer() == SC_MAC_INSTANCE_UNASSIGNED)
                                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                            }      
                            break;
                    }
                    break;
                
#ifdef STUB_DEBUG_UNI_XBC
                default :
                    // PRINTF( "QT other: %*B\n", 6, &rxDataPtr->head);
                    break;
#endif // ifdef STUB_DEBUG_UNI_XBC
            }
            break;

        case MAC_HDR_PT :
            if ( broadcastMessageFound)
                *broadcastMessageFound = 1;

            if ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED)
            {
                switch ( rxDataPtr->tail[0] & MAC_PT_HDR_MASK)
                {
                    case MAC_PT_HDR_ZERO_LENGTH_PAGE :
#ifdef STUB_DEBUG_UNI_XBC
                        // PRINTF( "PT zero length t3 %d, t4 %d\n", rxDataPtr->tail[3], rxDataPtr->tail[4]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        SC_MAC_StoreAndEvaluateMACLayerInformation( instanceIndex, rxDataPtr);
                        break;
                    
                    case MAC_PT_HDR_SHORT_PAGE :
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "PT short %d [%*B]\n", rxDataPtr->tail[0] & MAC_PT_HDR_MASK, 6, &rxDataPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        SC_MAC_StoreAndEvaluateMACLayerInformation( instanceIndex, rxDataPtr);
                        // fall through

                    case MAC_PT_HDR_FULL_PAGE :
                    case MAC_PT_HDR_MAC_RESUME_PAGE :
                    case MAC_PT_HDR_LONG_PAGE_MIDDLE :
                    case MAC_PT_HDR_LONG_PAGE_FIRST :
                    case MAC_PT_HDR_LONG_PAGE_LAST :
                    case MAC_PT_HDR_LONG_PAGE_ALL :
                    default :
#ifdef STUB_DEBUG_UNI_XBC
                        if ( ( rxDataPtr->tail[0] & MAC_PT_HDR_MASK) != MAC_PT_HDR_SHORT_PAGE)
                            PRINTF( "PT %d [%*B]\n", rxDataPtr->tail[0] & MAC_PT_HDR_MASK, 6, &rxDataPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC

                        // pipe PTs only if this is the main inbound broadcast bearer to prevent duplic processing
                        if ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
                        {
                            if ( ( ( inboundBroadcastBearerControlSet.ptCacheNextIn + 1) % SC_MAC_PT_CACHE_ELEMENTS_MAX) != inboundBroadcastBearerControlSet.ptCacheNextOut)
                            {
                                memcpy( inboundBroadcastBearerControlSet.ptCacheBuffer[inboundBroadcastBearerControlSet.ptCacheNextIn], &rxDataPtr->head, 6);
                                inboundBroadcastBearerControlSet.ptCacheNextIn++;
                                inboundBroadcastBearerControlSet.ptCacheNextIn %= SC_MAC_PT_CACHE_ELEMENTS_MAX;
                            }
/*                         
                            if ( !inboundBroadcastBearerControlSet.transferPagingCacheValid)
                            {
                                memcpy( inboundBroadcastBearerControlSet.transferPagingCache, &rxDataPtr->head, 6);
                                inboundBroadcastBearerControlSet.transferPagingCacheValid = 1;
                            }
*/                            
#ifdef STUB_DEBUG_UNI_XBC
                            else
                                PRINTF( "PT overflow %d, %*B\n", instanceIndex, 6, &rxDataPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        }      
#ifdef undef                        

                        if ( PagingMap[PagingInputPtr].Attempts == 0)
                        {
                            if ( ( rxDataPtr->tail[0] & MAC_PT_HDR_MASK) == MAC_PT_HDR_SHORT_PAGE)
                                PagingMap[PagingInputPtr].pagingMode = SC_MAC_PAGING_MODE_STANDARD;
                            else
                                PagingMap[PagingInputPtr].pagingMode = SC_MAC_PAGING_MODE_RAW_PASS_THROUGH;
                            memcpy( PagingMap[PagingInputPtr].bSduArr, rxDataPtr->tail, 5);
                            PagingMap[PagingInputPtr].Attempts = 3;
                            
                            PagingInputPtr++;
                            if ( PagingInputPtr == PAGING_BUFFER_SIZE)
                                PagingInputPtr = 0;
                        }
#endif                    
                        break;
                }
            }
            break;

#ifdef STUB_DEBUG_UNI_XBC
        default :
/*
            PRINTF( "MAC_HDR in my slot: %d, base slot: %d, carrier: %d, rec other: %*B\n", 
                    SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                    inboundBroadcastBearerControlSet.staticSystemInformation[0] & MAC_QT_SLOT_NUMBER_MASK, 
                    FpSdPtr->rfcarrier,
                    6, &rxDataPtr->head);
*/
            break;
#endif // ifdef STUB_DEBUG_UNI_XBC
    }
    return 0;
}

#define INBOUND_BROADCAST_RETURN_CODE_OK                    0
#define INBOUND_BROADCAST_RETURN_CODE_JUMP_TO_OTHER_BEARER  1
#define INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER 2

uint8 SC_MAC_ProcessInboundBroadcastBearerChannel( uint8 instanceIndex, BurstDataStruc *rxDataPtr, uint8 *broadcastMessageFound)
{
    if ( instanceIndex != inboundBroadcastBearerControlSet.instanceIndex)
    {
        if ( A_CRC_OK)
        {
            switch ( rxDataPtr->head & MAC_HDR_MSK)
            {
                case MAC_HDR_NT :
                case MAC_HDR_QT :
                case MAC_HDR_PT :
#ifdef STUB_DEBUG_UNI_XBC
/*
                    PRINTF( "IN DBC (embedded) in instance %d, slot %d, carrier %d, data %*B\n", 
                            instanceIndex,
                            GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                            FpSdPtr->rfcarrier,
                            6, &rxDataPtr->head);
*/
#endif // ifdef STUB_DEBUG_UNI_XBC
                    if ( broadcastMessageFound)
                        *broadcastMessageFound = 1;
                    break;
            }
        }

        if ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL)
            return INBOUND_BROADCAST_RETURN_CODE_JUMP_TO_OTHER_BEARER;
    }
    else
    {
        switch ( inboundBroadcastBearerControlSet.state)
        {
            case BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED :
                {
                    RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));

                    SC_MAC_StopOutboundFixedPartRequestBearer();
                    SC_MAC_StopOutboundBroadcastBearer();
                    SC_MAC_ReinitializeSlotLayout( instanceIndex, SC_MAC_INSTANCE_UNASSIGNED, 0);
                    outboundBroadcastBearerControlSet.rpn = 0;
                    
                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_ACTIVE_UNLOCKED;
                    SC_MAC_RequestLock( instanceIndex);
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "MacRcv IDLE UNLOCKED, change to ACTIVE UNLOCKED\n");
#endif // ifdef STUB_DEBUG_UNI_XBC

                    // announce search for RFPI to driver
                    newMail->Primitive          = RFPI_IND;
                    newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
                    newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_SEARCH;
                    newMail->rfpiInstance       = 0;
                    memcpy( newMail->rfpi, inboundBroadcastBearerControlSet.rfpi, 5);
                    memset( newMail->rfpiVersion, 0, 4);
                    newMail->rfpiFlags          = 0;
                    DeliverMail( ( uint8 *)newMail);
                }
                return INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER;

            case BROADCAST_BEARER_STATE_INBOUND_ACTIVE_UNLOCKED :
                if ( !( A_CRC_OK))
                {
#ifdef STUB_DEBUG_UNI_XBC
                    // PRINTF( "MacRcv ACTIVE UNLOCKED no valid CRC, change carrier\n"); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                    SC_MAC_RequestLock( instanceIndex);
                    return INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER;
                }
                inboundBroadcastBearerControlSet.t207InvalidFrame0CRCCount = 0;
                inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_LOCKED;
#ifdef STUB_DEBUG_UNI_XBC
                // PRINTF( "MacRcv ACTIVE UNLOCKED, change to IDLE LOCKED\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
                // fall through to LOCKED

            case BROADCAST_BEARER_STATE_INBOUND_IDLE_LOCKED :
                macControlSet[instanceIndex].rxSlotSynth.receiveModeAField = SC_RECEIVE_MODE_AFIELD_ADJUSTED;
                if ( !( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK))
                {
                    if ( A_CRC_OK)
                        inboundBroadcastBearerControlSet.t207InvalidFrame0CRCCount = 0; // reset T207
                    else
                    {
                        inboundBroadcastBearerControlSet.t207InvalidFrame0CRCCount++;
                        if ( inboundBroadcastBearerControlSet.t207InvalidFrame0CRCCount >= MAC_T207_MAX_INVALID_FRAME0_CRC_COUNT)
                        {
                            inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "[%d] MacRcv LOCKED 5 sec no valid CRC in frame 0, change to IDLE UNLOCKED \n", SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex)); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                        }
                    }
                }
                
                inboundBroadcastBearerControlSet.t208NoNTWithPARICount++;
                
                if ( A_CRC_OK)
                {
                    if ( SC_MAC_StoreAndEvaluateInboundBroadcastBearerInformation( instanceIndex, rxDataPtr, broadcastMessageFound))
                    {
                        inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "MacRcv LOCKED not enrolling or locked PARI, change to IDLE UNLOCKED \n"); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    else
                    {
                        if ( ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_RFPI_VALID_LOCKED)
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_STATIC_SYSTEM_INFORMATION_VALID)
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_FIXED_PART_CAPABILITY_VALID)
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_MULTI_FRAME_NUMBER_VALID)
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_FULL_BLIND_SLOT_INFO_VALID)
                          && !( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_EVALUATED))
                        {
                            if ( SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex) != ( inboundBroadcastBearerControlSet.staticSystemInformation[0] & MAC_QT_SLOT_NUMBER_MASK)) 
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "LOCK ON PARI slot disal!, mSlot: %d, bSlot: %d, bCarr: %d, dBearerSlot: %d, dBearerInst: %d\n", 
                                        SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                                        inboundBroadcastBearerControlSet.staticSystemInformation[0] & MAC_QT_SLOT_NUMBER_MASK, 
                                        FpSdPtr->rfcarrier,
                                        BroadCastBearerSlot,
                                        ( BroadCastBearerSlot != SC_MAC_INSTANCE_UNASSIGNED) ? SC_GET_INSTANCE_FROM_SLOT( BroadCastBearerSlot) : SC_MAC_INSTANCE_UNASSIGNED);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            
                                SC_BUILD_ShiftVirtualSlotNumberLayer( inboundBroadcastBearerControlSet.staticSystemInformation[0] & MAC_QT_SLOT_NUMBER_MASK, 
                                                                      SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex));
                            }
                            
                            SC_MAC_ReinitializeSlotLayout( instanceIndex, SC_MAC_INSTANCE_UNASSIGNED, 1);

                            // evaluation and slot setup done
                            inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_EVALUATED;
                           
                            if ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
                            { 
                                if ( outboundBroadcastBearerControlSet.rpn)
                                { 
                                    if ( SC_MAC_StartOutboundBroadcastBearer( SC_MAC_START_DUMMY_BEARER_IF_NOT_AVALABLE) == SC_MAC_INSTANCE_UNASSIGNED)
                                        inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                }
                                else
                                {
                                    if ( SC_MAC_StartOutboundFixedPartRequestBearer() == SC_MAC_INSTANCE_UNASSIGNED)
                                        inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                }
                            }
#ifdef SC_INTERNAL_RADIO_CALIBRATION
                            else
                                // calibrate once on start (repeater does it after fixed part request)
                                inboundBroadcastBearerControlSet.calibrationState = SC_MAC_CALIBRATION_STATE_RUN_CALIBRATION;
#endif // SC_INTERNAL_RADIO_CALIBRATION
                        }
                    }
                }
                
                if ( inboundBroadcastBearerControlSet.t208NoNTWithPARICount >= MAC_T208_MAX_NO_NT_WITH_PARI_COUNT)
                {
                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "MacRcv LOCKED 20 sec no NT with PARI, change to IDLE UNLOCKED \n"); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                }

                if ( inboundBroadcastBearerControlSet.state != BROADCAST_BEARER_STATE_INBOUND_IDLE_LOCKED)
                    return INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER;
                break;
        }
    }
    return INBOUND_BROADCAST_RETURN_CODE_OK;
}

void SC_MAC_ProcessOutboundBroadcastBearerChannel( uint8 instanceIndex, uint8 replyQ1Q2, BurstDataStruc *txDataPtr)
{
    uint32 nextMultiframeAndFrameNumber = ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK;

    txDataPtr->head = MAC_HDR_NT;
    memcpy( txDataPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
    txDataPtr->tail[4] &= 0xF8;
    txDataPtr->tail[4] |= outboundBroadcastBearerControlSet.rpn;
                
    if ( !( nextMultiframeAndFrameNumber & 1))  // next tx in even frame ?
    { 
        switch ( nextMultiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK)
        {
            case 0 : // PT
                // default PT format is zero legth page; overwrite if other is requested
                txDataPtr->head = MAC_HDR_PT;
                txDataPtr->tail[0] = MAC_PT_HDR_ZERO_LENGTH_PAGE | ( inboundBroadcastBearerControlSet.rfpi[2] & 0x0f);  // zero length page header
                txDataPtr->tail[1] = inboundBroadcastBearerControlSet.rfpi[3];                                          // last 20 bit of the rfpi.
                txDataPtr->tail[2] = inboundBroadcastBearerControlSet.rfpi[4] & 0xF8;                                   // last 20 bit of the rfpi.
                txDataPtr->tail[2] |= outboundBroadcastBearerControlSet.rpn;                                            // repeater number
                switch ( outboundBroadcastBearerControlSet.ptInfoCycle)
                {
                    case SC_MAC_PT_INFO_CYCLE_P0 :
                        // position of main broadcast bearer
                        txDataPtr->tail[3] = MAC_PT_INFO_TYPE_DUMMY_OR_CL_BEARER_POSITION 
                                           | ( SC_GET_TX_SLOT_FROM_INSTANCE( outboundBroadcastBearerControlSet.instanceIndex) & 0x0F);
                        txDataPtr->tail[4] = FpSlotData[outboundBroadcastBearerControlSet.instanceIndex].rfcarrier;
                        break;

                    case SC_MAC_PT_INFO_CYCLE_P1 :
                        switch ( outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle)
                        {
                            default :
                            case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_PREPARE :
                                outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle = SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_SEND;
                                // fall through

                            case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_SEND :
                                // blind full slot info
                                txDataPtr->tail[3] = MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_CIRCUIT_MODE 
                                                   | ( outboundBroadcastBearerControlSet.blindSlotInfo[0] & 0x0F);
                                txDataPtr->tail[4] = outboundBroadcastBearerControlSet.blindSlotInfo[1];
                                break;

                            case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_PREPARE :
                                outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle = SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_SEND;
                                // fall through
                                
                            case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_SEND :
                                // blind long slot info
                                txDataPtr->tail[3] = MAC_PT_INFO_TYPE_FILL_BITS_OR_LONG_SLOT_INFO 
                                                   | ( outboundBroadcastBearerControlSet.blindSlotInfo[0] & 0x0F);
                                txDataPtr->tail[4] = outboundBroadcastBearerControlSet.blindSlotInfo[1];
                                break;
                        }
                        break;

                    case SC_MAC_PT_INFO_CYCLE_P2 :
                        if ( inboundBroadcastBearerControlSet.ptCacheNextOut != inboundBroadcastBearerControlSet.ptCacheNextIn)
                        {
                            memcpy( &txDataPtr->head, inboundBroadcastBearerControlSet.ptCacheBuffer[inboundBroadcastBearerControlSet.ptCacheNextOut], 6);
                            break;
                        }
/*
                        if ( inboundBroadcastBearerControlSet.transferPagingCacheValid)
                        {
                            memcpy( &txDataPtr->head, inboundBroadcastBearerControlSet.transferPagingCache, 6);
                            inboundBroadcastBearerControlSet.transferPagingCacheValid = 0;
                            break;
                        }
*/                        
                        outboundBroadcastBearerControlSet.ptInfoCycle++;
                        // fall through

                    case SC_MAC_PT_INFO_CYCLE_P3 :
                    default :
                        txDataPtr->head = MAC_HDR_NT;
                        memcpy( txDataPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
                        txDataPtr->tail[4] &= 0xF8;
                        txDataPtr->tail[4] |= outboundBroadcastBearerControlSet.rpn;
                        break;
                }
                break;

            case 8 : // QT
                txDataPtr->head = MAC_HDR_QT;
                switch ( outboundBroadcastBearerControlSet.qtInfoCycle)
                {
                    case QT_INFO_CYCLE_Q0 :     // Static system info.
                        // fall through

                    case QT_INFO_CYCLE_Q1 :     // Static system info (odd: antenna change)
                        txDataPtr->tail[0] = MAC_QT_SYSTEM_INFORMATION_STATIC_SYSTEM_INFORMATION_0 
                                           | ( SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex) & 0x0F);
                        txDataPtr->tail[1] = 0x03;
                        txDataPtr->tail[2] = 0xFF;
                        txDataPtr->tail[3] = FpSlotData[instanceIndex].rfcarrier;
                        txDataPtr->tail[4] = ( outboundBroadcastBearerControlSet.primaryReceiveCarrier + 1) % SC_NUMBER_OF_CARRIERS;
                        break;

                    #ifdef PROTOCOL_SWISSVOICE_COMPATIBLE
                    case QT_INFO_CYCLE_Q2 :     // swissvoice compatibe
                        if( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_SWISSVOICE_COMPATIBLE_FLAG)
                        {
                            memcpy( txDataPtr->tail, "\x70SAGH", 5);
                            break;
                        }
                        outboundBroadcastBearerControlSet.qtInfoCycle++;
                        // fall through
                    #endif

                    case QT_INFO_CYCLE_Q3 :     // Fixed part capabilities.
                        memcpy( txDataPtr->tail, inboundBroadcastBearerControlSet.fixedPartCapabilities, 5);
                        break;

                    case QT_INFO_CYCLE_Q4 :     // Extended fixed part capabilities
                        if ( ( inboundBroadcastBearerControlSet.fixedPartCapabilities[0] & FIXED_PART_CAPABILITIY_OCTET_0_EXTENDED_FIXED_PART_CAPABILITIES_AVAILABLE)
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_VALID))
                        {
                            memcpy( txDataPtr->tail, inboundBroadcastBearerControlSet.extendedFixedPartCapabilities, 5);
                            break;
                        }
                        outboundBroadcastBearerControlSet.qtInfoCycle++;
                        // fall through
                        
                    case QT_INFO_CYCLE_Q5 :     // Extended fixed part capabilities part 2
                        if ( ( inboundBroadcastBearerControlSet.extendedFixedPartCapabilities[1] & EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE) 
                          && ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_EXTENDED_FIXED_PART_CAPABILITY_PART2_VALID))
                        {
                            memcpy( txDataPtr->tail, inboundBroadcastBearerControlSet.extendedFixedPartCapabilitiesPart2, 5);
                            break;
                        } 
                        outboundBroadcastBearerControlSet.qtInfoCycle++;
                        // fall through

                    default:
                    case QT_INFO_CYCLE_Q6 :     // Multiframe number.
                       txDataPtr->tail[0] = MAC_QT_SYSTEM_INFORMATION_MULTI_FRAME_NUMBER | 0x0F;
                       txDataPtr->tail[1] = 0x0F;
                       txDataPtr->tail[2] = ( uint8)( nextMultiframeAndFrameNumber >> 20);
                       txDataPtr->tail[3] = ( uint8)( nextMultiframeAndFrameNumber >> 12);
                       txDataPtr->tail[4] = ( uint8)( nextMultiframeAndFrameNumber >> 4);
                       break;
                }
                break; // QT

            case 14 : // keep NT
            default : // keep NT
                break;
        }
    }

    if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
      && !( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX))
        txDataPtr->head |= macControlSet[macControlSet[instanceIndex].companionInstanceIndex].bFieldType | replyQ1Q2;
    else
        txDataPtr->head |= MAC_B_FIELD_U_TYPE_0 | replyQ1Q2;
}

#define MAC_MESSAGE_EVALUATION_NONE                     0
#define MAC_MESSAGE_EVALUATION_TYPE_MT                  0x0001
#define MAC_MESSAGE_EVALUATION_ENABLE_WAIT              0x0002
#define MAC_MESSAGE_EVALUATION_CONTAINS_FMID            0x0004
#define MAC_MESSAGE_EVALUATION_CONTAINS_PMID            0x0008
#define MAC_MESSAGE_EVALUATION_CONTAINS_RFPI            0x0010
#define MAC_MESSAGE_EVALUATION_DATA                     0x0020
#define MAC_MESSAGE_EVALUATION_DROP                     0x0040
#define MAC_MESSAGE_EVALUATION_STARTED                  0x0080
#define MAC_MESSAGE_EVALUATION_LAST                     0x0100
#define MAC_MESSAGE_EVALUATION_BFIELD_PROTECTED_DATA    0x0200
#define MAC_MESSAGE_EVALUATION_ATTRIBUTE_FULL           0x0400
#define MAC_MESSAGE_EVALUATION_ATTRIBUTE_LONG           0x0800
#define MAC_MESSAGE_EVALUATION_HEADER_BFIELD_LONG       0x1000
#define MAC_MESSAGE_EVALUATION_ENCRYPTION_ENABLE        0x2000
#define MAC_MESSAGE_EVALUATION_ESCAPE                   0x4000
// #define MAC_MESSAGE_EVALUATION_TRACE                    0x8000

uint16 SC_MAC_EvaluateMessage( BurstDataStruc XDATA *dataPtr)
{
    uint16 evaluationFlags;

    evaluationFlags = 0;
    
    if ( ( dataPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_LONG_SLOT)
        evaluationFlags |= MAC_MESSAGE_EVALUATION_HEADER_BFIELD_LONG;

    switch ( dataPtr->head & MAC_HDR_MSK)
    {
        case MAC_HDR_CT_0 :
        case MAC_HDR_CT_1 :
            evaluationFlags |= MAC_MESSAGE_EVALUATION_DATA;
            break;

        case MAC_HDR_NT :
            evaluationFlags |= MAC_MESSAGE_EVALUATION_CONTAINS_RFPI;
            break;

        case MAC_HDR_MT_FIRST_PP :
        case MAC_HDR_MT :
            switch ( dataPtr->tail[0] & MAC_MT_HDR_MASK)
            {
                case MAC_MT_HDR_BASIC_CONNECTION :
                case MAC_MT_HDR_ADVANCED_CONNECTION :
/*                 
                    switch ( dataPtr->tail[0] & MAC_MT_CMD_MSK)
                    {
                        case MAC_MT_CMD_ACCESS_REQ :
                        case MAC_MT_CMD_BEARER_HANDOVER_REQ :
                        case MAC_MT_CMD_BEARER_CFM :
                        case MAC_MT_CMD_ATTRIBUTES_T_REQ :
                        case MAC_MT_CMD_ATTRIBUTES_T_CFM :
                        case MAC_MT_CMD_RELEASE :
                            evaluationFlags |= MAC_MESSAGE_EVALUATION_TRACE;
                            break;
                    }
*/                    
                    evaluationFlags |= MAC_MESSAGE_EVALUATION_TYPE_MT;
                    switch ( dataPtr->tail[0] & MAC_MT_CMD_MSK)
                    {
                        case MAC_MT_CMD_ACCESS_REQ :
                        case MAC_MT_CMD_BEARER_HANDOVER_REQ :
                            evaluationFlags |= ( MAC_MESSAGE_EVALUATION_ENABLE_WAIT 
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_FMID 
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_PMID);
                            break;

                        case MAC_MT_CMD_BEARER_CFM :
                            evaluationFlags |= ( MAC_MESSAGE_EVALUATION_ENABLE_WAIT 
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_FMID 
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_PMID);
                            if ( ( dataPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_BASIC_CONNECTION)
                                evaluationFlags |= MAC_MESSAGE_EVALUATION_STARTED;
                            break;

                        case MAC_MT_CMD_ATTRIBUTES_T_REQ :
                        case MAC_MT_CMD_BANDWIDTH_T_REQ :
                        case MAC_MT_CMD_BANDWIDTH_T_CFM :
                        case MAC_MT_CMD_CHANNEL_LIST :
                            break;

                        case MAC_MT_CMD_ATTRIBUTES_T_CFM :
                            if ( ( dataPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_ADVANCED_CONNECTION)
                            {
                                evaluationFlags |= MAC_MESSAGE_EVALUATION_STARTED;
                            
                                switch ( ( dataPtr->tail[3] & MAC_SLOT_TYPE_MASK) >> 4)
                                {
                                    case MAC_SLOT_FULL :
                                        evaluationFlags |= MAC_MESSAGE_EVALUATION_ATTRIBUTE_FULL;
                                        break;
                                    
                                    case MAC_SLOT_LONG :
                                        evaluationFlags |= MAC_MESSAGE_EVALUATION_ATTRIBUTE_LONG;
                                        break;
                                } 
                            }
                            break;

                        case MAC_MT_CMD_WAIT :
                            evaluationFlags |= ( MAC_MESSAGE_EVALUATION_ENABLE_WAIT
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_FMID 
                                               | MAC_MESSAGE_EVALUATION_CONTAINS_PMID 
                                               | MAC_MESSAGE_EVALUATION_DROP);
                            break;

                        case MAC_MT_CMD_RELEASE :
                            evaluationFlags |= ( MAC_MESSAGE_EVALUATION_CONTAINS_PMID | MAC_MESSAGE_EVALUATION_LAST);
                            if ( ( dataPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_BASIC_CONNECTION)
                                evaluationFlags |= MAC_MESSAGE_EVALUATION_CONTAINS_FMID;
                            break;

                        default :
                            evaluationFlags |= ( MAC_MESSAGE_EVALUATION_CONTAINS_FMID | MAC_MESSAGE_EVALUATION_CONTAINS_PMID);
                            break;
                    }
                    break;

                case MAC_MT_HDR_ENCRYPTION :
                    evaluationFlags |= ( MAC_MESSAGE_EVALUATION_CONTAINS_FMID | MAC_MESSAGE_EVALUATION_CONTAINS_PMID);
                    switch ( dataPtr->tail[0] & MAC_MT_CMD_MSK)
                    {
                        case MAC_MT_ENCRYPTION_START :
                        case MAC_MT_ENCRYPTION_CONFIRM :
                        // case MAC_MT_ENCRYPTION_GRANT :
                            evaluationFlags |= MAC_MESSAGE_EVALUATION_ENCRYPTION_ENABLE;
                            break;

                    }
                    break;
              
                case MAC_MT_HDR_ESCAPE :
                    evaluationFlags |= ( MAC_MESSAGE_EVALUATION_ESCAPE | MAC_MESSAGE_EVALUATION_CONTAINS_FMID | MAC_MESSAGE_EVALUATION_CONTAINS_PMID);
                    break;
            }
            break;
    }
    
    switch ( dataPtr->head & MAC_B_FIELD_MSK)
    {
        case MAC_B_FIELD_U_TYPE_1 :
            evaluationFlags |= MAC_MESSAGE_EVALUATION_BFIELD_PROTECTED_DATA;
            break;
    }
    
    return evaluationFlags;
}

void SC_MAC_UpdateAllDistortionCounter()
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS; instanceIndex++)
    {
        switch ( fp_xbc_XbcState[instanceIndex])
        {
            case xbc_state_INBOUND_ANALYZER_TBC :
                if ( ( macControlSet[instanceIndex].distortControlSetIndex != SC_MAC_DISTORT_CONTROL_SET_INDEX_UNASSIGNED)
                  && ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & ( SC_MAC_DISTORT_FLAG_TO_FIXED | SC_MAC_DISTORT_FLAG_TO_PORTABLE)))
                {
                    if ( macControlSet[instanceIndex].distortCountProtect)
                        macControlSet[instanceIndex].distortCountProtect--;
                    else
                    {
                        if ( macControlSet[instanceIndex].distortCountInterval)
                            macControlSet[instanceIndex].distortCountInterval--;
                        else
                        {
                            // at the beginning of consecutive distortion send cycle, load consecute count new
                            if ( !macControlSet[instanceIndex].distortCountConsecute)
                                macControlSet[instanceIndex].distortCountConsecute = distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortValueConsecute;

                            if ( macControlSet[instanceIndex].distortCountConsecute)
                                macControlSet[instanceIndex].distortCountConsecute--;
                            
                            // at the end of consecutive distortion send cycle, load interval count new
                            if ( !macControlSet[instanceIndex].distortCountConsecute)
                                macControlSet[instanceIndex].distortCountInterval = distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortValueInterval;
                        }
                    }
                }
                break;
        }
    }
}

void SC_MAC_AssignDistortionParameters( uint8 instanceIndex)
{
    uint8 indexDistortionSet;

    for ( indexDistortionSet = 0; indexDistortionSet < SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS; indexDistortionSet++)
    {
        if ( !memcmp(  distortionControlSet[indexDistortionSet].distortPMID, macControlSet[instanceIndex].lastUsedPMID, 3)
          && ( indexDistortionSet != macControlSet[instanceIndex].distortControlSetIndex))
        {
            macControlSet[instanceIndex].distortCountProtect    = distortionControlSet[indexDistortionSet].distortValueProtect;
            macControlSet[instanceIndex].distortControlSetIndex = indexDistortionSet;
            return;
        }
    }

    for ( indexDistortionSet = 0; indexDistortionSet < SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS; indexDistortionSet++)
    {
        if ( !memcmp(  distortionControlSet[indexDistortionSet].distortPMID, "\xFF\xFF\xFF", 3)
          && ( indexDistortionSet != macControlSet[instanceIndex].distortControlSetIndex))
        {
            macControlSet[instanceIndex].distortCountProtect    = distortionControlSet[indexDistortionSet].distortValueProtect;
            macControlSet[instanceIndex].distortControlSetIndex = indexDistortionSet;
            return;
        }
    }
}

void SC_MAC_CsDataSegmentInd( uint8 instanceIndex, uint8 bNr, uint8 *bData, uint8 byteOffset, uint8 lengthByte)
{
    recFpCsDataSegmentExtendedIndType *NewMailPtr;
    uint8                             mainMcei = FpSlotData[instanceIndex].bCcfId;
    
/* for evaluation purpose only
    if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_UNDECRYPTED)
        NewMailPtr = ( recFpCsDataSegmentExtendedIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentExtendedIndType) + 15);
    else
*/

    NewMailPtr = ( recFpCsDataSegmentExtendedIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentExtendedIndType));
    NewMailPtr->PrimitiveIdentifier = FP_CS_DATA_SEGMENT_IND;
    switch ( macControlSet[instanceIndex].rxSlotSynth.partToActAs)
    {
        case SC_PART_TO_ACT_AS_FIXED :
            NewMailPtr->bMcei         = mainMcei;
            NewMailPtr->directionSend = 0;  // PP->FP is receive
            break;

        case SC_PART_TO_ACT_AS_PORTABLE :
            if ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
            {
                NewMailPtr->bMcei = mainMcei;
                mainMcei = FpSlotData[macControlSet[instanceIndex].companionInstanceIndex].bCcfId;
            }
            else
                NewMailPtr->bMcei = macControlSet[instanceIndex].hlAssistanceInstanceIndex;
            NewMailPtr->directionSend = 1;  // FP->PP is "virtual" send
            break;
    }
    NewMailPtr->bSlot        = SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex);
    NewMailPtr->bCarrier     = FpSdPtr->rfcarrier;
    NewMailPtr->bNr          = bNr;
    memcpy( NewMailPtr->bData, bData, 5);
    NewMailPtr->partToActAs  = macControlSet[instanceIndex].rxSlotSynth.partToActAs;
    NewMailPtr->lsig[0]      = macControlSet[instanceIndex].lastUsedPMID[0];
    NewMailPtr->lsig[1]      = macControlSet[instanceIndex].lastUsedPMID[1];
    NewMailPtr->lsig[2]      = macControlSet[instanceIndex].lastUsedPMID[2];
    NewMailPtr->combinedMcei = mainMcei;

/* for evaluation purpose only
    if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_UNDECRYPTED)
    {
        NewMailPtr->extCrypt[0] = SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
        if ( macControlSet[instanceIndex].rxSlotSynth.receiveModeBField == SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG)
            NewMailPtr->extCrypt[0] |= 0x80;
        NewMailPtr->extCrypt[1] = byteOffset;
        NewMailPtr->extCrypt[2] = lengthByte;
        memcpy( &NewMailPtr->extCrypt[3], &inboundBroadcastBearerControlSet.multiframeAndFrameNumber, 4);
        memcpy( &NewMailPtr->extCrypt[7], ( ( FpSuperBankType *)&FpDectBmcDataRam( SlotBank[instanceIndex]))->ControlDataField.CK, 8);
    }
*/

    mac_DeliverMail( ( uint8 *)NewMailPtr);
}

void SC_MAC_FormatMT( uint8 instanceIndex, uint8 command, uint8 replyQ1Q2, BurstDataStruc XDATA *txDataPtr)
{
    if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
      && !( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX))
        txDataPtr->head = MAC_HDR_MT | macControlSet[macControlSet[instanceIndex].companionInstanceIndex].bFieldType | replyQ1Q2;
    else
        txDataPtr->head = MAC_HDR_MT | MAC_B_FIELD_U_TYPE_0 | replyQ1Q2;
    txDataPtr->tail[0] = macControlSet[instanceIndex].connectionType | command;
    txDataPtr->tail[1] = macControlSet[instanceIndex].lastUsedFMID[0];
    txDataPtr->tail[2] = ( macControlSet[instanceIndex].lastUsedFMID[1] & 0xF0) | ( macControlSet[instanceIndex].lastUsedPMID[0] & 0x0F);
    txDataPtr->tail[3] = macControlSet[instanceIndex].lastUsedPMID[1];
    txDataPtr->tail[4] = macControlSet[instanceIndex].lastUsedPMID[2];
}

void SC_MAC_ResolveEscape( uint8 instanceIndex, uint16 modeFlags, BurstDataStruc *dataPtr)
{
    switch ( dataPtr->tail[0] & MAC_MT_CMD_MSK)
    {
        case ( MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
            
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "DLC R on: %d, %x, %x\n", instanceIndex, dataPtr->tail[0], modeFlags);
#endif // ifdef STUB_DEBUG_UNI_XBC

            macControlSet[instanceIndex].modeFlags |= modeFlags;
            break;

        case ( MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
            
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "DLC C on: %d, %x, %x\n", instanceIndex, dataPtr->tail[0], modeFlags);
#endif // ifdef STUB_DEBUG_UNI_XBC

            // assign rx and tx buffer to own buffer pair
            if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer > 6)
                macControlSet[instanceIndex].rxSlotSynth.rxBuffer -= 6;
            macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
            
            // enable TX protected mode (in full slot!)
            macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;
            
            // enable RX protected mode (in full slot!)
            macControlSet[instanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;

            macControlSet[instanceIndex].modeFlags |= modeFlags;
            break;

        case ( MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_REQ | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
        case ( MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
            
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "DLC off: %d, %x, %x\n", instanceIndex, dataPtr->tail[0], modeFlags);
#endif // ifdef STUB_DEBUG_UNI_XBC

            if ( ( modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX) && ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX))
            {
                if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                {
                    // reassign tx buffer cross to companions rx buffer
                    if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer > 6)
                        macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer - 6;
                    else
                        macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer + 6;
                }

                SC_BUILD_MuteTxBuffer( macControlSet[instanceIndex].txSlotSynth.txBuffer);

                // reenable TX unprotected mode (keep in full slot!)
                macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
            }
            
            if ( ( modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX) && ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX))
            {
                // reenable RX unprotected mode (keep in full slot!)
                macControlSet[instanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;

                // declare all lasting segments to CT0/1 segments
                macControlSet[instanceIndex].dlcCTSegmentReceiveCount = macControlSet[instanceIndex].dlcCacheFilling / MAX_CS_SEGMENT_SIZE;
            }

            macControlSet[instanceIndex].modeFlags &= ~modeFlags;
            break;
    }
}

uint8 scMacNewBufferIndexRoundRobin;

uint8 SC_MAC_GetFreePayloadBuffer()
{
    uint8 bufferProbeCount;
    uint8 instanceIndex; 
        
    for ( bufferProbeCount = 0; bufferProbeCount < 6; bufferProbeCount++)
    {
        // try an other payload buffer
        scMacNewBufferIndexRoundRobin++;
        if ( scMacNewBufferIndexRoundRobin > 6)
            scMacNewBufferIndexRoundRobin = 1;

        // discover other slots payload buffer usage
        instanceIndex = 0;
        while ( ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer != scMacNewBufferIndexRoundRobin) 
             && ( ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer <= 6) 
               || ( ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer - 6) != scMacNewBufferIndexRoundRobin)) 
             && ( macControlSet[instanceIndex].txSlotSynth.txBuffer != scMacNewBufferIndexRoundRobin) 
             && ( ( macControlSet[instanceIndex].txSlotSynth.txBuffer <= 6) 
               || ( ( macControlSet[instanceIndex].txSlotSynth.txBuffer - 6) != scMacNewBufferIndexRoundRobin)) 
             && ( instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS))
            instanceIndex++;

        // payload buffer not in use of other slot
        if ( instanceIndex == SC_MAC_NUMBER_OF_INSTANCE_SETS)
        {
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "alloc payload buffer %d\n", scMacNewBufferIndexRoundRobin);
#endif // ifdef STUB_DEBUG_UNI_XBC
            
            SC_BUILD_MuteRxBuffer( scMacNewBufferIndexRoundRobin);
            SC_BUILD_MuteTxBuffer( scMacNewBufferIndexRoundRobin);
            
            return scMacNewBufferIndexRoundRobin;
        }        
            
#ifdef STUB_DEBUG_UNI_XBC
        PRINTF( "alloc payload no resource\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
    }
    return 0;
}

void SC_XBC_Task( uint8 instanceIndex, BurstDataStruc XDATA *RxPtr, BurstDataStruc XDATA *TxPtr)
{
    uint8 txSlotNumber;
    uint8 rxSlotNumber;
    uint8 companionInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
    uint8 broadcastMessageFound;
    uint8 gottenQ1Q2             = ( A_CRC_OK ? ( RxPtr->head & ( Q1 | Q2)) : 0);
    uint8 replyQ1Q2              = ( A_CRC_OK ? Q2 : 0);
    uint8 importantQ2            = 0;
#ifdef STUB_TRACE_MAC_LAYER
    uint8 slotHotPreProcessing = 0;
#endif
    
    txSlotNumber = SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex);
    rxSlotNumber = SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
    FpSdPtr      = &FpSlotData[instanceIndex];

#ifdef STUB_DEBUG_UNI_XBC
    if ( rxSlotNumber != SC_GET_NEXT_RX_SLOT( inboundBroadcastBearerControlSet.lastRxSlotNumber))
        PRINTF( "missing rx slot %d, get %d, low %d, high %d\n", 
                SC_GET_NEXT_RX_SLOT( inboundBroadcastBearerControlSet.lastRxSlotNumber), 
                rxSlotNumber,
                SC_GET_LOWEST_RX_SLOT(),
                SC_GET_HIGHEST_RX_SLOT());
#endif // ifdef STUB_DEBUG_UNI_XBC

    inboundBroadcastBearerControlSet.lastRxSlotNumber = rxSlotNumber;
    
    switch ( inboundBroadcastBearerControlSet.slotFirstLastState)
    {
        case SLOT_FIRST_LAST_STATE_FIRST_SLOT_AWAITED :
            // first interrupting slot in frame
            if ( ( rxSlotNumber == SC_GET_LOWEST_RX_SLOT())
#ifdef SC_INTERNAL_RADIO_CALIBRATION
              || ( ( inboundBroadcastBearerControlSet.calibrationState == SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION)
                && ( rxSlotNumber <= SC_GET_RX_SLOT_FROM_INSTANCE( inboundBroadcastBearerControlSet.instanceIndex)))      
#endif // SC_INTERNAL_RADIO_CALIBRATION
               )
            {
                // last rx slot awaited
                inboundBroadcastBearerControlSet.slotFirstLastState = SLOT_FIRST_LAST_STATE_LAST_SLOT_AWAITED;
                
                FrameNumber = (uint8 )( w32MultiFrameAndFrameNo & 0x0F);
                w32MultiFrameAndFrameNo++;
                w32MultiFrameAndFrameNo &= 0x0FFFFFFFL;
                Fp_xbc_EndOfFrameTask(); // Update Frame numbers
                
                // update inbound
                inboundBroadcastBearerControlSet.multiframeAndFrameNumber++;
                inboundBroadcastBearerControlSet.multiframeAndFrameNumber &= MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK;
                inboundBroadcastBearerControlSet.primaryReceiveCarrier++;
                inboundBroadcastBearerControlSet.primaryReceiveCarrier %= SC_NUMBER_OF_CARRIERS;
                
                // update outbound
                outboundBroadcastBearerControlSet.primaryReceiveCarrier++;
                outboundBroadcastBearerControlSet.primaryReceiveCarrier %= SC_NUMBER_OF_CARRIERS;
                
                // increment QT and PT info cycles if next send frame appropriate
                {
                    uint32 nextMultiframeAndFrameNumber = ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK;

                    switch ( nextMultiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK)
                    {
                        case 0 : // PT
                            if ( ( outboundBroadcastBearerControlSet.ptInfoCycle == SC_MAC_PT_INFO_CYCLE_P2)
                              && ( inboundBroadcastBearerControlSet.ptCacheNextOut != inboundBroadcastBearerControlSet.ptCacheNextIn))
                            {
                                inboundBroadcastBearerControlSet.ptCacheNextOut++;
                                inboundBroadcastBearerControlSet.ptCacheNextOut %= SC_MAC_PT_CACHE_ELEMENTS_MAX;
                            }

                            outboundBroadcastBearerControlSet.ptInfoCycle++;
                            if ( outboundBroadcastBearerControlSet.ptInfoCycle >= SC_MAC_PT_INFO_CYCLE_LAST)
                                outboundBroadcastBearerControlSet.ptInfoCycle = SC_MAC_PT_INFO_CYCLE_P0;

                            switch ( outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle)
                            {
                                case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_SEND :
                                    outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle = SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_PREPARE;
                                    break;
                                       
                                case SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_LONG_SEND :
                                    outboundBroadcastBearerControlSet.ptBlindSlotInfoCycle = SC_MAC_PT_BLIND_SLOT_INFO_CYCLE_FULL_PREPARE;
                                    break;
                            }
                            break;

                        case 8 : // QT
                            outboundBroadcastBearerControlSet.qtInfoCycle++;
                            if ( outboundBroadcastBearerControlSet.qtInfoCycle >= QT_INFO_CYCLE_LAST)
                                outboundBroadcastBearerControlSet.qtInfoCycle = QT_INFO_CYCLE_Q0;
                            break;
                    }
                }

                SC_MAC_UpdateAllDistortionCounter();
                 
            }
            break;

        case SLOT_FIRST_LAST_STATE_LAST_SLOT_AWAITED :
            // last interrupting slot in frame
            if ( rxSlotNumber == SC_GET_HIGHEST_RX_SLOT())
            {
                // first rx slot awaited
                inboundBroadcastBearerControlSet.slotFirstLastState = SLOT_FIRST_LAST_STATE_FIRST_SLOT_AWAITED;
            }
            break;
    }

#ifdef SC_INTERNAL_RADIO_CALIBRATION
    // process recalibration states
    if ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
        switch ( inboundBroadcastBearerControlSet.calibrationState)
        {
            case SC_MAC_CALIBRATION_STATE_IDLE :
                if ( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & SC_MAC_MODCAL_TIMEOUT_BIT_PATTERN)
                  || ( SC_MAC_GET_INSTANCE_IN_STATE( xbc_state_INBOUND_REPEATER_TBC) != SC_MAC_INSTANCE_UNASSIGNED)
                  || ( SC_MAC_GET_INSTANCE_IN_STATE( xbc_state_OUTBOUND_REPEATER_TBC) != SC_MAC_INSTANCE_UNASSIGNED)
                  || ( SC_MAC_GET_INSTANCE_IN_STATE( xbc_state_INBOUND_ANALYZER_TBC) != SC_MAC_INSTANCE_UNASSIGNED)
                  || ( SC_MAC_GET_INSTANCE_IN_STATE( xbc_state_OUTBOUND_FP_REQUEST_TBC) != SC_MAC_INSTANCE_UNASSIGNED))
                    break;
                inboundBroadcastBearerControlSet.calibrationState = SC_MAC_CALIBRATION_STATE_RUN_CALIBRATION;
                // fall through

            case SC_MAC_CALIBRATION_STATE_RUN_CALIBRATION :
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "%d MODCAL start %d %d\n", instanceIndex, rxSlotNumber, DIP_SLOT_NUMBER_REG);
#endif // ifdef STUB_DEBUG_UNI_XBC

                SC_BUILD_SetModulationCalibrationProgram( rxSlotNumber);
                inboundBroadcastBearerControlSet.calibrationState = SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION;
                
                // may be, that last normal slot ist skiped by calibration routine
                inboundBroadcastBearerControlSet.slotFirstLastState = SLOT_FIRST_LAST_STATE_FIRST_SLOT_AWAITED;
                break;

            case SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION :
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "%d MODCAL finish %d %d\n", instanceIndex, rxSlotNumber, DIP_SLOT_NUMBER_REG);
#endif // ifdef STUB_DEBUG_UNI_XBC

                SC_BUILD_RemoveModulationCalibrationProgram();
                build_fp_ModulationCalibration();
                inboundBroadcastBearerControlSet.calibrationState = SC_MAC_CALIBRATION_STATE_IDLE;
                break;
        }         

#endif // SC_INTERNAL_RADIO_CALIBRATION

#ifdef STUB_TRACE_MAC_LAYER
    // is slot hot pre processing?
    switch ( fp_xbc_XbcState[instanceIndex])
    {
        case xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL :
        case xbc_state_INBOUND_ANALYZER_TBC :
        case xbc_state_INBOUND_REPEATER_TBC :
        case xbc_state_OUTBOUND_REPEATER_TBC :
            slotHotPreProcessing++;
            break;
    }
#endif

    if ( fp_xbc_XbcState[instanceIndex] == xbc_state_IRC)
    { 
        // recorde aproximated rssi on idle slots
        rssiValueSets.rssiOnCarrier[FpSdPtr->rfcarrier].rssiOnSlot[rxSlotNumber>>1] = SC_MAC_RssiAproximateValue( rssiValueSets.rssiOnCarrier[FpSdPtr->rfcarrier].rssiOnSlot[rxSlotNumber>>1], SC_BUILD_GetRssi( instanceIndex));
    }
    else          
    {
        // reset rssi recording on active slots
        rssiValueSets.rssiOnCarrier[FpSdPtr->rfcarrier].rssiOnSlot[rxSlotNumber>>1] = SC_MAC_RSSI_RESET_VALUE;
        rssiValueSets.rssiOnCarrier[FpSdPtr->rfcarrier].rssiOnSlot[txSlotNumber>>1] = SC_MAC_RSSI_RESET_VALUE;
    }        
    
    switch ( fp_xbc_XbcState[instanceIndex])
    {
        case xbc_state_INIT :
#ifdef STUB_DEBUG_UNI_XBC
            PRINTF( "(RE)INIT instance %d, txSlot %d, rxSlot %d, state %d\n", 
                    instanceIndex, 
                    SC_GET_TX_SLOT_FROM_INSTANCE( instanceIndex), 
                    SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), 
                    macControlSet[instanceIndex].stateToEnterAfterInit);
#endif // ifdef STUB_DEBUG_UNI_XBC
            
            fp_xbc_XbcState[instanceIndex] = (state_XbcType)macControlSet[instanceIndex].stateToEnterAfterInit;

            // first operation after state change
            switch ( fp_xbc_XbcState[instanceIndex])
            {
/*             
                case xbc_state_OUTBOUND_REPEATER_TBC :
                    // encryption will be driven form former handler!
                    break;
*/
                case xbc_state_IRC :
                    SC_MAC_FreeInstance( instanceIndex);
                    // fall through

                default :
                    SC_BUILD_DisableEncryption( instanceIndex, 0);
                    SC_BUILD_DisableEncryption( instanceIndex, 1);
                    break;
            }           
            
            SC_MAC_UpdateSlotSynth( instanceIndex);
            SC_MAC_UpdateOutboundBlindSlotInfo();
            break;

        case xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL :

            if ( macControlSet[instanceIndex].rxSlotSynth.partToActAs != SC_PART_TO_ACT_AS_PORTABLE)
                macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
            else
            {
#ifdef STUB_DEBUG_UNI_XBC
/*
if ( A_CRC_OK
  && ( ( RxPtr->head & 0xE0) != 0x60)
  && ( ( RxPtr->head & 0xE0) != 0xE0)
  && !( ( ( RxPtr->head & 0xE0) == 0x80) && ( RxPtr->tail[2] == 0xFF)))
    PRINTF( "Dummy Bearer %d,%d: [%*B], CRC: %d STA[3]: %X\n", instanceIndex, FpSdPtr->rfcarrier, 6, &RxPtr->head, CRC_BITS, ( uint16)FpSuperBankPtr->ReceiveData.Phase);
*/
                if ( ( PHASE && ( PHASE != 0xFF) && ( PHASE != 1)) /*|| !A_CRC_OK*/)
                {
                    uint8 bmcConfigArr[19];
                    
                    memcpy( &bmcConfigArr, &FpSuperBankPtr->ControlDataField.S_err, 19);
                    PRINTF( "bmc: %*B\n", 19, &bmcConfigArr);

                    PRINTF( "dummy %d, rx %d, phase %x, s/crc %x, rssi %d, frame %x, A-Field %*B\n", 
                            instanceIndex, 
                            SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), 
                            PHASE, 
                            ( SYNC_OK | A_CRC_OK), 
                            SC_BUILD_GetRssi( instanceIndex), 
                            ( uint16)inboundBroadcastBearerControlSet.multiframeAndFrameNumber,
                            5, &RxPtr->head);
                }     
#endif // ifdef STUB_DEBUG_UNI_XBC

                // TX off, inbound dummy bearer only
                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_IDLE;

                if ( SC_MAC_ProcessInboundBroadcastBearerChannel( instanceIndex, RxPtr, 0) == INBOUND_BROADCAST_RETURN_CODE_JUMP_TO_OTHER_BEARER)
                    SC_MAC_RecycleInstance( instanceIndex);
            }         
        
            SC_MAC_UpdateSlotSynth( instanceIndex);
            break;
        
        case xbc_state_OUTBOUND_BROADCAST_BEARER_CHANNEL :
            if ( ( outboundBroadcastBearerControlSet.instanceIndex == instanceIndex) || outboundBroadcastBearerControlSet.closeCounter)
            {
                // close countdown and next tx frame is 0
                if ( outboundBroadcastBearerControlSet.closeCounter
                  && ( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK) == 15))
                {
                    uint8 ptInfoCycleBackup = outboundBroadcastBearerControlSet.ptInfoCycle;

                    // broadcast of dummy bearer position in this slot
                    outboundBroadcastBearerControlSet.ptInfoCycle = SC_MAC_PT_INFO_CYCLE_P0;
                    SC_MAC_ProcessOutboundBroadcastBearerChannel( instanceIndex, 0, TxPtr);
                    outboundBroadcastBearerControlSet.ptInfoCycle = ptInfoCycleBackup;
                    outboundBroadcastBearerControlSet.closeCounter--;
                }
                else
                {
                    SC_MAC_ProcessOutboundBroadcastBearerChannel( instanceIndex, 0, TxPtr);
                    
                    if ( !( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x7F)
                      && ( inboundBroadcastBearerControlSet.calibrationState != SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION))
                    {
#ifdef STUB_DEBUG_UNI_XBC
/*                     
                        PRINTF( "in %d, dummy %d, first %d, last %d, fl %d\n", 
                                SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), 
                                SC_GET_RX_SLOT_FROM_INSTANCE( inboundBroadcastBearerControlSet.instanceIndex), 
                                SC_GET_LOWEST_RX_SLOT(), 
                                SC_GET_HIGHEST_RX_SLOT(),
                                inboundBroadcastBearerControlSet.slotFirstLastState);
*/
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                        macControlSet[instanceIndex].rxSlotSynth.partToActAs        = SC_PART_TO_ACT_AS_PORTABLE;
                        macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_IDLE;
                    }
                    else
                    {
                        if ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_PORTABLE)
                        {
                            uint8 currentRssiValue;
                            uint8 bestInstanceIndex;
                            uint8 bestCarrier   = SC_NUMBER_OF_CARRIERS;
                            uint8 bestRssiValue = SC_MAC_RSSI_RESET_VALUE;
#ifdef STUB_DEBUG_UNI_XBC
/*
                            PRINTF( "out %d, dummy %d, first %d, last %d, fl %d\n", 
                                    SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), 
                                    SC_GET_RX_SLOT_FROM_INSTANCE( inboundBroadcastBearerControlSet.instanceIndex), 
                                    SC_GET_LOWEST_RX_SLOT(), 
                                    SC_GET_HIGHEST_RX_SLOT(),
                                    inboundBroadcastBearerControlSet.slotFirstLastState);
*/                            
#endif // ifdef STUB_DEBUG_UNI_XBC
                            currentRssiValue  = SC_BUILD_GetRssi( instanceIndex);
                            bestInstanceIndex = SC_MAC_AllocInstance( SC_MAC_INSTANCE_UNASSIGNED, SC_MAC_ALLOC_CHECK_FLAG_NONE, &bestCarrier, &bestRssiValue);
#ifdef STUB_DEBUG_UNI_XBC
/*
                            PRINTF( "dummy slot %d, rssi %d, best %d, inst %d, carrier %d\n", 
                                    rxSlotNumber, 
                                    currentRssiValue,
                                    bestRssiValue,
                                    bestInstanceIndex,
                                    bestCarrier);
*/
#endif // ifdef STUB_DEBUG_UNI_XBC
                            if ( ( bestInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                              && ( currentRssiValue > ( bestRssiValue + SC_MAC_RSSI_MARGIN)))
                            {
                                outboundBroadcastBearerControlSet.closeCounter = SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_STANDARD;
                                SC_MAC_StartOutboundBroadcastBearerInstance( bestInstanceIndex, bestCarrier);
                            }

#ifdef STUB_DEBUG_UNI_XBC
/* 
                            {
                                uint8 instanceIndex1, instanceIndex2;
                            
                                for ( instanceIndex1 = 0; instanceIndex1 < SC_NUMBER_OF_CARRIERS; instanceIndex1++)
                                {
                                    PRINTF( "rssi carrier %d:", instanceIndex1);
                                    for ( instanceIndex2 = 0; instanceIndex2 < SC_NUMBER_OF_SLOT_TUPEL; instanceIndex2++)
                                        if ( rssiValueSets.rssiOnCarrier[instanceIndex1].rssiOnSlot[instanceIndex2] != 0x40)
                                            PRINTF( " s%d/r%d", 
                                                    ( instanceIndex2 << 1), 
                                                    rssiValueSets.rssiOnCarrier[instanceIndex1].rssiOnSlot[instanceIndex2]);
                                    PRINTF( "\n");
                                }
                            }       
*/
#endif // ifdef STUB_DEBUG_UNI_XBC

                            macControlSet[instanceIndex].rxSlotSynth.partToActAs        = SC_PART_TO_ACT_AS_FIXED;
                            macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                        }
                    }
                }
            }
            else
            {
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "close OUTBOUND instance %d\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC

                if ( inboundBroadcastBearerControlSet.predictiveInstanceIndex == instanceIndex)
                {
                    SC_MAC_StartInboundBroadcastBearer( instanceIndex, inboundBroadcastBearerControlSet.predictiveCarrierFrequency);
                    inboundBroadcastBearerControlSet.predictiveInstanceIndex = SC_MAC_INSTANCE_UNASSIGNED;
                }
                else
                    SC_MAC_RecycleInstance( instanceIndex);
            }
            
            SC_MAC_UpdateSlotSynth( instanceIndex);
            break;

        case xbc_state_OUTBOUND_FP_REQUEST_TBC :
            if ( SC_MAC_ProcessInboundBroadcastBearerChannel( instanceIndex, RxPtr, 0) == INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER)
            {
                // this bearer channel is also broadcast bearer and is out of lock
                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
            }
            else
            {
                // count the frames for opertaion
                macControlSet[instanceIndex].operationTimeoutCount++;
                
                if ( !( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_MT_RELEASE))
                {
                    if ( A_CRC_OK
                      && ( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT)
                      && ( ( ( RxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_BASIC_CONNECTION)
                        || ( ( RxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_ADVANCED_CONNECTION))
                      && ( ( RxPtr->tail[0] & MAC_MT_CMD_MSK) == MAC_MT_CMD_BEARER_CFM))
                    {
                        union SC_MAC_RepeaterConf *rxPayloadBufferPtr = ( union SC_MAC_RepeaterConf *)SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer);

                        SC_BUILD_DisableEncryption( instanceIndex, 0);
                        
#ifdef STUB_DEBUG_UNI_XBC
//                        PRINTF( "%d REP_REG_CONF %d, crc %x, %*B\n", instanceIndex, macControlSet[instanceIndex].rxSlotSynth.rxBuffer, ( CalcCrc16( 0, ( uint8 *)rxPayloadBufferPtr, 38) ^ 0x0001), 40, ( uint8 *)rxPayloadBufferPtr);
#endif // ifdef STUB_DEBUG_UNI_XBC

                        if ( ( ( ( uint16)rxPayloadBufferPtr->data[38] << 8) | rxPayloadBufferPtr->data[39]) == ( CalcCrc16( 0, ( uint8 *)rxPayloadBufferPtr, 38) ^ 0x0001))
                        {
                            switch ( rxPayloadBufferPtr->command)
                            {
                                case SC_MAC_REPEATER_REGISTER_CONF :
                                    {
                                        RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));
                                            
#ifdef STUB_DEBUG_UNI_XBC
                                        PRINTF( "REP_REG_CONF %d, retCode %d, rpn %d\n", instanceIndex, rxPayloadBufferPtr->returnCode, rxPayloadBufferPtr->reg.assignedRepeaterNumber);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                    
                                        switch ( rxPayloadBufferPtr->returnCode)
                                        {
                                            case SC_MAC_REPEATER_RETURN_CODE_OK :
                                                if ( ( rxPayloadBufferPtr->reg.assignedRepeaterNumber >= 2) 
                                                  && ( rxPayloadBufferPtr->reg.assignedRepeaterNumber <= 7))
                                                {
                                                    inboundBroadcastBearerControlSet.capabilitiesValidFlags |= FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION;
                                                    outboundBroadcastBearerControlSet.rpn = rxPayloadBufferPtr->reg.assignedRepeaterNumber;
                                                    
                                                    // store repeated RFPI in driver
                                                    newMail->Primitive          = RFPI_IND;
                                                    newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
                                                    newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_PROPAGATE | RFPI_OPERATION_IND_FLAG_LOCKED;
                                                    newMail->rfpiInstance       = 0;
                                                    memcpy( newMail->rfpi, inboundBroadcastBearerControlSet.rfpi, 5);
                                                    memset( newMail->rfpiVersion, 0, 4);
                                                    newMail->rfpiFlags          = 0;
                                                    DeliverMail( ( uint8 *)newMail);
                                                    
                                                    if ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
                                                    { 
                                                        if ( SC_MAC_StartOutboundBroadcastBearer( SC_MAC_START_DUMMY_BEARER_IF_NOT_AVALABLE) == SC_MAC_INSTANCE_UNASSIGNED)
                                                            inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                                    }

                                                    macControlSet[instanceIndex].operationTimeoutCount = 0;
                                                    
                                                    // has repeater authentication with rand answerd?
                                                    if ( rxPayloadBufferPtr->length >= ( sizeof( struct SC_MAC_RepeaterRegisterConf) - 1))
                                                    {
                                                        MmExtAuthAndCipherKeyReqType *authMail = ( MmExtAuthAndCipherKeyReqType *)AllocateMailPacket( FP_MM_TASK, sizeof( MmExtAuthAndCipherKeyReqType));
                                                        
                                                        // send rs and rand to upper layers to authenticate and get cipher key
                                                        authMail->PrimitiveIdentifier = MM_EXT_AUTH_AND_CIPHER_KEY_REQ;
                                                        authMail->instance            = PROJCFG_FP_CCF_INSTANCES - 1; // we are the repeater ourself!
                                                        if ( inboundBroadcastBearerControlSet.fixedPartCapabilities[4] & 0x08)
                                                            authMail->authType = 0; // auth and cipher
                                                        else
                                                            authMail->authType = 1; // cipher only
                                                        memcpy( authMail->rsValue, inboundBroadcastBearerControlSet.rsValue, 8);
                                                        memcpy( authMail->randValue, rxPayloadBufferPtr->reg.randValue, 8);
                                                        DeliverMail( ( uint8 *)authMail);
                                                    }
                                                    
                                                    break;
                                                }
                                                // fall through
                                                
                                            case SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED_WAIT :
                                            default :
                                                macControlSet[instanceIndex].operationTimeoutCount = MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT;
                                                break;
                                            
                                            case SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED :
                                                if ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION)
                                                {
                                                    // clear repeated RFPI in driver
                                                    newMail->Primitive          = RFPI_IND;
                                                    newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
                                                    newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_PROPAGATE;
                                                    memcpy( newMail->rfpi, "\xFF\xFF\xFF\xFF\xFF", 5);
                                                    DeliverMail( ( uint8 *)newMail);
                                                   
                                                    // invalidate persitance
                                                    inboundBroadcastBearerControlSet.capabilitiesValidFlags &= ~FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION;
                                                }     
                                                macControlSet[instanceIndex].operationTimeoutCount = MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT;
                                                break;
                                        }
                                    }
                                    break;

                                default :
                                    // invalid command
                                    macControlSet[instanceIndex].operationTimeoutCount = MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT;
                                    break;
                            }
                        }
                                
                        // MT first ACCESS/HANDOVER is confirmed
                        macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                    }
                    else
                    {
                        // MT first ACCESS/HANDOVER unconfirmed ?
                        if ( ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED)
                          && ( !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ENABLE_WAIT)
                            || ( ++macControlSet[instanceIndex].operationTimeoutCount > MAC_OPERATION_MAX_WAIT_COUNT)))
                        {
                            macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                            macControlSet[instanceIndex].operationTimeoutCount = MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT;
                        }
                        else
                        {
                            if ( FpSlotData[instanceIndex].rfcarrier != inboundBroadcastBearerControlSet.primaryReceiveCarrier)
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "carrier wait %d, prim %d\n", FpSlotData[instanceIndex].rfcarrier, inboundBroadcastBearerControlSet.primaryReceiveCarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                 
                                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_IDLE;
                            }
                            else
                            {
                                if ( !macControlSet[instanceIndex].rxSlotSynth.rxBuffer)
                                {
                                    macControlSet[instanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer();
                                    macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                }
                                
                                if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)
                                { 
                                    union SC_MAC_RepeaterReq *txPayloadBufferPtr = ( union SC_MAC_RepeaterReq *)SC_BUILD_GetDataTxAddress( macControlSet[instanceIndex].txSlotSynth.txBuffer);
                                    uint16                   crc16;

                                    TxPtr->head    = MAC_HDR_MT_FIRST_PP | Q2;
                                    TxPtr->tail[0] = MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_ACCESS_REQ;
                                    TxPtr->tail[1] = ( inboundBroadcastBearerControlSet.rfpi[3] << 4) | ( inboundBroadcastBearerControlSet.rfpi[4] >> 4);
                                    TxPtr->tail[2] = ( inboundBroadcastBearerControlSet.rfpi[4] << 4) | 0x0E;
                                    TxPtr->tail[3] = 0x12;
                                    TxPtr->tail[4] = 0x34;
                                    
                                    memset( ( uint8 *)txPayloadBufferPtr, 0, 38);
                                    txPayloadBufferPtr->length                      = sizeof( struct SC_MAC_RepeaterRegisterReq) - 1;
                                    txPayloadBufferPtr->command                     = SC_MAC_REPEATER_REGISTER_REQ;
                                    txPayloadBufferPtr->reg.preferredRepeaterNumber = outboundBroadcastBearerControlSet.rpn;
                                    memcpy( txPayloadBufferPtr->reg.rfpi, rfpi, 5);
                                    memcpy( txPayloadBufferPtr->reg.version, "\01\x80\x00\x00", 4);
                                    txPayloadBufferPtr->reg.flags = RFPI_FLAGS_LONG_SLOTS_SUPPORTED;
                                    
                                    // reset cipher key
                                    memcpy( inboundBroadcastBearerControlSet.dckToFixedPart, "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF", 8);
                                    memcpy( inboundBroadcastBearerControlSet.resToFixedPart, "\xFF\xFF\xFF\xFF", 4);
                                    
                                    // generate, store and send the rs
                                    *( ( uint32 *)&inboundBroadcastBearerControlSet.rsValue[0]) = inboundBroadcastBearerControlSet.multiframeAndFrameNumber;
                                    *( ( uint32 *)&inboundBroadcastBearerControlSet.rsValue[4]) = ~inboundBroadcastBearerControlSet.multiframeAndFrameNumber;
                                    memcpy( txPayloadBufferPtr->reg.rsValue, inboundBroadcastBearerControlSet.rsValue, 8);

                                    crc16 = CalcCrc16( 0, ( uint8 *)txPayloadBufferPtr, 38) ^ 0x0001;
                                    txPayloadBufferPtr->data[38] = ( uint8)( crc16 >> 8);
                                    txPayloadBufferPtr->data[39] = ( uint8)( crc16 & 0xFF);

                                    build_fp_LoadEncryptionKey( instanceIndex, ( uint8 *)txPayloadBufferPtr);
                                    SC_BUILD_EnableEncryption( instanceIndex, 0);
                                    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;

#ifdef STUB_DEBUG_UNI_XBC
//                                    PRINTF( "REP_REG_REQ %d, crc %x, %*B\n", instanceIndex, crc16, 40, ( uint8 *)txPayloadBufferPtr);
#endif // ifdef STUB_DEBUG_UNI_XBC

                                    macControlSet[instanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                                    macControlSet[instanceIndex].operationTimeoutCount = 0;
                                }
                                else
                                {
#ifdef STUB_DEBUG_UNI_XBC
                                    PRINTF( "REP_REG_REQ no resource\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
                                    
                                    macControlSet[instanceIndex].operationTimeoutCount = MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT;
                                }        
                            }
                        }          
                    } 
                  
                    // success or timeout ?
                    if ( outboundBroadcastBearerControlSet.rpn
                      || ( macControlSet[instanceIndex].operationTimeoutCount >= MAC_OPERATION_REGISTER_REQUESTED_TIMEOUT_COUNT))
                    {
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "REP_REG_REQ end rpn %d, timeout count %d\n", outboundBroadcastBearerControlSet.rpn, macControlSet[instanceIndex].operationTimeoutCount);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            
                        macControlSet[instanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_MT_RELEASE;
                        macControlSet[instanceIndex].operationTimeoutCount = 0;
                    }
                }  

                if ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_MT_RELEASE)
                {
                    TxPtr->head    = MAC_HDR_MT | Q2;
                    TxPtr->tail[0] = MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_RELEASE;
                    TxPtr->tail[1] = ( inboundBroadcastBearerControlSet.rfpi[3] << 4) | ( inboundBroadcastBearerControlSet.rfpi[4] >> 4);
                    TxPtr->tail[2] = ( inboundBroadcastBearerControlSet.rfpi[4] << 4) | 0x0E;
                    TxPtr->tail[3] = 0x12;
                    TxPtr->tail[4] = 0x34;

                    if ( macControlSet[instanceIndex].operationTimeoutCount >= MAC_OPERATION_RELEASE_COUNT)
                    {
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "REP_REG_REQ released\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                        macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_RELEASE;

                        if ( outboundBroadcastBearerControlSet.rpn)
                        { 
                            if ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "REP_REG_REQ keep instance %d rxSlot %d, carrier %d, as IN DBC\n", instanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), FpSdPtr->rfcarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
                            }
                            else
                                SC_MAC_RecycleInstance( instanceIndex);
                        }
                        else
                        {
                            // if RFPI is not persistent, clear rfpi and search for new enrolling fixed part
                            if ( !( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION))
                            {
                                inboundBroadcastBearerControlSet.searchMode = 0;
                                memset( inboundBroadcastBearerControlSet.rfpi, 0, 5);
                                inboundBroadcastBearerControlSet.capabilitiesValidFlags = 0;
                            }        
                            inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                        }        

#ifdef SC_INTERNAL_RADIO_CALIBRATION
                        // calibrate once on start (analyzer does it after locked)
                        inboundBroadcastBearerControlSet.calibrationState = SC_MAC_CALIBRATION_STATE_RUN_CALIBRATION;
#endif // SC_INTERNAL_RADIO_CALIBRATION
                    }
                }       
            }

            SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, 
                                                   ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 
                                                   ( uint8)( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK));
                
            SC_MAC_UpdateSlotSynth( instanceIndex);
            break;

        case xbc_state_IRC:
            if ( inboundBroadcastBearerControlSet.calibrationState != SC_MAC_CALIBRATION_STATE_IN_RECALIBRATION)
            {
                if ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_PORTABLE)
                    macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_FIXED;
                else
                {
                    if ( A_CRC_OK)
                    {
                        if ( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT_FIRST_PP)
                        {
                            switch ( RxPtr->tail[0])
                            {
                                case ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_ACCESS_REQ) :
                                case ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_ACCESS_REQ) :
                                case ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                                case ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                    
#ifdef STUB_DEBUG_UNI_XBC
                                    PRINTF( "Mask IN: 0x%x,0x%x OUT: 0x%x,0x%x RPN: %d Flags: %x\n", 
                                            inboundBroadcastBearerControlSet.blindFullSlotInfo[0],
                                            inboundBroadcastBearerControlSet.blindFullSlotInfo[1],
                                            outboundBroadcastBearerControlSet.blindSlotInfo[0],
                                            outboundBroadcastBearerControlSet.blindSlotInfo[1],
                                            outboundBroadcastBearerControlSet.rpn,
                                            inboundBroadcastBearerControlSet.capabilitiesValidFlags);

                                    PRINTF( "MacRcv (First): [%*B], instance: %d, slot: %u, carrier %d, pCarrier %d, pFR l %d c %d STA[3]: %X\n", 
                                            6, &RxPtr->head, 
                                            instanceIndex,
                                            ( uint16)txSlotNumber,
                                            FpSdPtr->rfcarrier,
                                            0,
                                            0,
                                            FrameNumber,
                                            ( uint16)FpSuperBankPtr->ReceiveData.Phase);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            
                                    if ( ( RxPtr->tail[1] == ( uint8)( ( inboundBroadcastBearerControlSet.rfpi[3] << 4) | ( inboundBroadcastBearerControlSet.rfpi[4] >> 4))) 
                                      && ( ( ( RxPtr->tail[2] >> 4) & 0x08) == ( inboundBroadcastBearerControlSet.rfpi[4] & 0x08))
                                      && ( ( anaRepMode == SC_MAC_ANA_REP_MODE_ANALYZER)
                                        || ( outboundBroadcastBearerControlSet.rpn && ( ( ( RxPtr->tail[2] >> 4) & 0x07) == outboundBroadcastBearerControlSet.rpn)))) 
                                    {
                                        uint8 bestCarrier = SC_NUMBER_OF_CARRIERS;
                                        
                                        if ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
                                        {
                                            // allocate companion instance
                                            companionInstanceIndex = macControlSet[instanceIndex].companionInstanceIndex;
                                            if ( companionInstanceIndex == SC_MAC_INSTANCE_UNASSIGNED)
                                                companionInstanceIndex = SC_MAC_AllocInstance( instanceIndex, 
                                                                                               SC_MAC_ALLOC_CHECK_FLAG_AGAINST_INBOUND_BLIND_SLOT_INFO 
                                                                                             | SC_MAC_ALLOC_CHECK_FLAG_APROXIMATE_BOTH_SLOTS, 
                                                                                               &bestCarrier, 0);
                                             
#ifdef STUB_DEBUG_UNI_XBC
                                            PRINTF( "alloc companion %d\n", companionInstanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                        }
                                        
                                        // valid repeater companion or analyzer mode ?
                                        if ( ( companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                          || ( anaRepMode == SC_MAC_ANA_REP_MODE_ANALYZER))
                                        {
                                            // setup generic inbound instance control set
                                            
                                            // basic, or advanced connetion
                                            macControlSet[instanceIndex].connectionType = RxPtr->tail[0] & MAC_MT_HDR_MASK;
                                            
                                            // fill cycles without data with WAIT
                                            macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_MT_WAIT;

                                            // FMID is taken from ACCESS/HANDOVER_REQ
                                            macControlSet[instanceIndex].lastUsedFMID[0] = RxPtr->tail[1];
                                            macControlSet[instanceIndex].lastUsedFMID[1] = RxPtr->tail[2] & 0xF0;
                                            
                                            // PMID is taken from ACCESS/HANDOVER_REQ
                                            macControlSet[instanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                                            macControlSet[instanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                                            macControlSet[instanceIndex].lastUsedPMID[2] = RxPtr->tail[4];
                                
                                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_HEADER_BFIELD_LONG)
                                            {
                                                macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG;
                                                macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG;
                                            }
                                            
                                            if ( anaRepMode == SC_MAC_ANA_REP_MODE_REPEATER)
                                            {
                                                uint8 originInstanceIndex;
                                                
                                                // assign companions
                                                macControlSet[instanceIndex].companionInstanceIndex          = companionInstanceIndex;
                                                macControlSet[companionInstanceIndex].companionInstanceIndex = instanceIndex;

                                                // setup repeater inbound instance control set
                                                macControlSet[instanceIndex].bFieldType = RxPtr->head & MAC_B_FIELD_MSK;
                                                memcpy( macControlSet[instanceIndex].transferDataCache, &RxPtr->head, 6);
                                                macControlSet[instanceIndex].transferDataCacheValid = 1;
                                                
                                                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_REPEATER_TBC;
                                    
                                                SC_MAC_FormatMT( instanceIndex, MAC_MT_CMD_WAIT, Q2, TxPtr);
                                                
                                                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                                                macControlSet[instanceIndex].txSlotSynth.transmitModeAField = SC_TRANSMIT_MODE_AFIELD_STANDARD;

                                                // setup repeater outbound (companion) instance control set

                                                // basic, or advanced connetion
                                                macControlSet[companionInstanceIndex].connectionType = RxPtr->tail[0] & MAC_MT_HDR_MASK;
                                                
                                                // FMID is taken from inbound broadcast bearer RFPI
                                                macControlSet[companionInstanceIndex].lastUsedFMID[0] = ( inboundBroadcastBearerControlSet.rfpi[4] >> 4) | ( inboundBroadcastBearerControlSet.rfpi[3] << 4);
                                                macControlSet[companionInstanceIndex].lastUsedFMID[1] = inboundBroadcastBearerControlSet.rfpi[4] << 4;

                                                // PMID is taken from ACCESS/HANDOVER_REQ
                                                macControlSet[companionInstanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                                                macControlSet[companionInstanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                                                macControlSet[companionInstanceIndex].lastUsedPMID[2] = RxPtr->tail[4];

                                                // setup the init differerent slot informations
                                                macControlSet[companionInstanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_PORTABLE;
                                                macControlSet[companionInstanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_MUTE;

                                                if ( bestCarrier != SC_NUMBER_OF_CARRIERS)
                                                    FpSlotData[companionInstanceIndex].rfcarrier = bestCarrier;
                                                else
                                                {
                                                    FpSlotData[companionInstanceIndex].rfcarrier = inboundBroadcastBearerControlSet.primaryReceiveCarrier;
                                                    FpSlotData[companionInstanceIndex].rfcarrier++;
                                                    if ( SC_GET_RX_SLOT_FROM_INSTANCE( companionInstanceIndex) < rxSlotNumber)
                                                        FpSlotData[companionInstanceIndex].rfcarrier++;
                                                    FpSlotData[companionInstanceIndex].rfcarrier %= SC_NUMBER_OF_CARRIERS;
                                                }

                                                macControlSet[companionInstanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                                                macControlSet[companionInstanceIndex].txSlotSynth.transmitModeAField = SC_TRANSMIT_MODE_AFIELD_STANDARD;
                                                 
                                                if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_HEADER_BFIELD_LONG)
                                                {
                                                    macControlSet[companionInstanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG;
                                                    macControlSet[companionInstanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG;
                                                }
                                                        
                                                // get allready assigned informations if available, otherwiese assign new
                                                originInstanceIndex = SC_MAC_GetInstanceByPMID( instanceIndex, 
                                                                                                xbc_state_INBOUND_REPEATER_TBC,
                                                                                                macControlSet[instanceIndex].lastUsedPMID);
                                                if ( originInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                    FpSlotData[instanceIndex].bCcfId = FpSlotData[originInstanceIndex].bCcfId;
                                                else
                                                    FpSlotData[instanceIndex].bCcfId = SC_MAC_AllocHigherLayerInstance();
                                                
                                                originInstanceIndex = SC_MAC_GetInstanceByPMID( companionInstanceIndex, 
                                                                                                xbc_state_OUTBOUND_REPEATER_TBC,
                                                                                                macControlSet[companionInstanceIndex].lastUsedPMID);
                                                if ( originInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                    FpSlotData[companionInstanceIndex].bCcfId = FpSlotData[originInstanceIndex].bCcfId;
                                                else
                                                    FpSlotData[companionInstanceIndex].bCcfId = SC_MAC_AllocHigherLayerInstance();
                                               
#ifdef STUB_DEBUG_UNI_XBC
                                                PRINTF( "%d assign/alloc hl inst %d\n", instanceIndex, FpSlotData[instanceIndex].bCcfId);
                                                PRINTF( "%d comp assign/alloc hl inst %d\n", companionInstanceIndex, FpSlotData[companionInstanceIndex].bCcfId);
#endif // ifdef STUB_DEBUG_UNI_XBC

                                                // assign B-Field buffers
                                                macControlSet[instanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer();
                                                macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                                macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer();
                                                macControlSet[companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer;
    /*
                                                // disable encryption
                                                SC_BUILD_DisableEncryption( instanceIndex, 0);
                                                SC_BUILD_DisableEncryption( instanceIndex, 1);
                                                SC_BUILD_DisableEncryption( companionInstanceIndex, 0);
                                                SC_BUILD_DisableEncryption( companionInstanceIndex, 1);
    */

#ifdef undef                                                 
                                                // assign higher layer instances and buffers
                                                switch ( RxPtr->tail[0])
                                                {
                                                    case ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                                                    case ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                                                        {
                                                            uint8 originInstanceIndex1 = SC_MAC_GetInstanceByPMID( instanceIndex, 
                                                                                                                   xbc_state_INBOUND_REPEATER_TBC,
                                                                                                                   macControlSet[instanceIndex].lastUsedPMID);
        
                                                            uint8 originInstanceIndex2 = SC_MAC_GetInstanceByPMID( companionInstanceIndex, 
                                                                                                                   xbc_state_OUTBOUND_REPEATER_TBC,
                                                                                                                   macControlSet[companionInstanceIndex].lastUsedPMID);
        
                                                            if ( ( originInstanceIndex1 != SC_MAC_INSTANCE_UNASSIGNED)
                                                              && ( originInstanceIndex2 != SC_MAC_INSTANCE_UNASSIGNED))
                                                            {
#ifdef STUB_DEBUG_UNI_XBC
                                                                PRINTF( "%d assign hl inst %d\n", instanceIndex, FpSlotData[originInstanceIndex1].bCcfId);
                                                                PRINTF( "%d associate hl inst %d\n", companionInstanceIndex, FpSlotData[originInstanceIndex2].bCcfId);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                                
                                                                SC_MAC_CopyInstanceCapabilities( instanceIndex, originInstanceIndex1);

                                                                // override if DLC BField data modes to protected full
                                                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                                                                    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                                                    macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;
                                                                
                                                                // use in standard endoint buffer pair pre phase
                                                                FpSlotData[companionInstanceIndex].bCcfId = FpSlotData[originInstanceIndex2].bCcfId;
                                                                if ( FpSlotData[companionInstanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                                {
                                                                    // assign B-Field buffers; use the same indices as higher layer instances
                                                                    macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer(); // FpSlotData[companionInstanceIndex].bCcfId;
                                                                    macControlSet[companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer;
                                                                }

    /*                                                            
                                                                SC_MAC_CopyInstanceCapabilities( companionInstanceIndex, originInstanceIndex2);
                                                                
                                                                // override if DLC BField data modes to protected full
                                                                if ( macControlSet[companionInstanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                                                                    macControlSet[companionInstanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                                                if ( macControlSet[companionInstanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                                                    macControlSet[companionInstanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;
    */    
                                                                break;
                                                            }
                                                        }
                                                        // fall through

                                                    default :
                                                        FpSlotData[instanceIndex].bCcfId = SC_MAC_AllocHigherLayerInstance();
                                                        if ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                        {
#ifdef STUB_DEBUG_UNI_XBC
                                                            PRINTF( "%d alloc hl inst %d\n", instanceIndex, FpSlotData[instanceIndex].bCcfId);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                            // assign B-Field buffers; use the same indices as higher layer instances
                                                            macControlSet[instanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer(); // FpSlotData[instanceIndex].bCcfId;
                                                            macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                
                                                            FpSlotData[companionInstanceIndex].bCcfId = SC_MAC_AllocHigherLayerInstance();
                                                            if ( FpSlotData[companionInstanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                            {
#ifdef STUB_DEBUG_UNI_XBC
                                                                PRINTF( "%d comp alloc hl inst %d\n", companionInstanceIndex, FpSlotData[companionInstanceIndex].bCcfId);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                                
                                                                // assign B-Field buffers; use the same indices as higher layer instances
                                                                macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer = SC_MAC_GetFreePayloadBuffer(); // FpSlotData[companionInstanceIndex].bCcfId;
                                                                macControlSet[companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer;

                                                                /*                                                        
                                                                // assign tx buffers cross to rx buffers
                                                                macControlSet[companionInstanceIndex].txSlotSynth.txBuffer = 6 + macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                                                macControlSet[instanceIndex].txSlotSynth.txBuffer = 6 + macControlSet[companionInstanceIndex].rxSlotSynth.rxBuffer;
        */                                                        
                                                            }
                                                            else
                                                                // if assignment of companion failed, use standard endpoint buffer pair
                                                                macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                                        }

                                                        // disable encryption here, because for xbc_state_OUTBOUND_REPEATER_TBC it will not be done in xbc_state_INIT
                                                        SC_BUILD_DisableEncryption( companionInstanceIndex, 0);
                                                        SC_BUILD_DisableEncryption( companionInstanceIndex, 1);
                                                        break;
                                                }
#endif
                                                // if accounted portable part receive the MAC confirm B-Field in protected full
        /*
                                                if ( ( RxPtr->tail[2] & 0x0F) != 0x0E)
                                                {
                                                    macControlSet[companionInstanceIndex].rxSlotSynth.receiveModeBFieldBackup = macControlSet[companionInstanceIndex].rxSlotSynth.receiveModeBField;
                                                    macControlSet[companionInstanceIndex].rxSlotSynth.receiveModeBField       = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                                }
        */
#ifdef STUB_DEBUG_UNI_XBC
                                                PRINTF( "order init comp %d\n", companionInstanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                macControlSet[companionInstanceIndex].stateToEnterAfterInit = xbc_state_OUTBOUND_REPEATER_TBC;
                                                fp_xbc_XbcState[companionInstanceIndex] = xbc_state_INIT;
                                            
                                                SC_MAC_UpdateOutboundBlindSlotInfo();
                                            }
                                            else
                                            {
                /*                        
                                            companionInstanceIndex = macControlSet[instanceIndex].companionInstanceIndex;
                                            if ( companionInstanceIndex == SC_MAC_INSTANCE_UNASSIGNED)
                                                companionInstanceIndex = SC_MAC_AllocInstance2( instanceIndex, SC_MAC_ALLOC_CHECK_FLAG_AGAINST_INBOUND_BLIND_SLOT_INFO);
                */
                                            // if ( 1) // companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                            // {
#ifdef STUB_DEBUG_UNI_XBC
                                                PRINTF( "%d, alloc comp inst %d\n", instanceIndex, companionInstanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                /*
                                                macControlSet[instanceIndex].companionInstanceIndex          = companionInstanceIndex;
                                                macControlSet[companionInstanceIndex].companionInstanceIndex = instanceIndex;
                */                                
                                                // SC_MAC_FormatWait( instanceIndex, Q2, TxPtr);
                /*
                                                #if !defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
                                                // setup the init differerent slot inforamations
                                                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat  = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                                                macControlSet[instanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_MUTE;
                                                #endif
                */
                                                macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
                                                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_ANALYZER_TBC;
                                                SC_MAC_UpdateOutboundBlindSlotInfo();
                                                
                                                // fp_xbc_UpdateBlindSlotInfo( 0, GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex));
                /*
                                                #if !defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
                                                // setup outbound (companion) instance control set

                                                // basic, or advanced connetion
                                                macControlSet[companionInstanceIndex].connectionType = RxPtr->tail[0] & MAC_MT_HDR_MASK;
                                                
                                                // FMID is taken from inbound broadcast bearer RFPI
                                                macControlSet[companionInstanceIndex].lastUsedFMID[0] = ( inboundBroadcastBearerControlSet.rfpi[4] >> 4) | ( inboundBroadcastBearerControlSet.rfpi[3] << 4);
                                                macControlSet[companionInstanceIndex].lastUsedFMID[1] = inboundBroadcastBearerControlSet.rfpi[4] << 4;

                                                // PMID is taken from ACCESS/HANDOVER_REQ
                                                macControlSet[companionInstanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                                                macControlSet[companionInstanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                                                macControlSet[companionInstanceIndex].lastUsedPMID[2] = RxPtr->tail[4];

                                                // setup the init differerent slot inforamations
                                                macControlSet[companionInstanceIndex].rxSlotSynth.partToActAs         = SC_PART_TO_ACT_AS_PORTABLE;
                                                macControlSet[companionInstanceIndex].txSlotSynth.slotFieldFormatType = BFIELD_TYPE_MUTE;

                                                FpSlotData[companionInstanceIndex].rfcarrier = inboundBroadcastBearerControlSet.primaryReceiveCarrier;
                                                FpSlotData[companionInstanceIndex].rfcarrier++;
                                                if ( GET_RX_SLOT_FROM_INSTANCE( companionInstanceIndex) < rxSlotNumber)
                                                    FpSlotData[companionInstanceIndex].rfcarrier++;
                                                FpSlotData[companionInstanceIndex].rfcarrier %= NUMBER_OF_CARRIERS;

                                                macControlSet[companionInstanceIndex].stateToEnterAfterInit = xbc_state_OUTBOUND_TBC;
                                                fp_xbc_XbcState[companionInstanceIndex] = xbc_state_INIT;

                                                fp_xbc_UpdateBlindSlotInfo( 0, GET_FIRST_SLOT_FROM_INSTANCE( companionInstanceIndex));
                                                #endif // SC_MAC_ANALYZER_MONITOR_ALL_SLOTS
                */                                
                //                                #if defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
                                                switch ( RxPtr->tail[0])
                                                {
                                                    case ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                                                    case ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ) :
                                                        {
                                                            uint8 originInstanceIndex = SC_MAC_GetInstanceByPMID( instanceIndex, 
                                                                                                                  xbc_state_INBOUND_ANALYZER_TBC,
                                                                                                                  macControlSet[instanceIndex].lastUsedPMID);
                                                            
                                                            if ( originInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                            {
#ifdef STUB_DEBUG_UNI_XBC
                                                                PRINTF( "assign hl inst %d,%d\n", FpSlotData[originInstanceIndex].bCcfId, macControlSet[originInstanceIndex].hlAssistanceInstanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                                SC_MAC_CopyInstanceCapabilities( instanceIndex, originInstanceIndex);
                                                                break;
                                                            }
                                                        }
                                                        // fall through

                                                    default :
                                                        FpSlotData[instanceIndex].bCcfId = SC_MAC_AllocHigherLayerInstance();
                                                        if ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                        {
                                                            macControlSet[instanceIndex].hlAssistanceInstanceIndex = SC_MAC_AllocHigherLayerInstance();
                                                            if ( macControlSet[instanceIndex].hlAssistanceInstanceIndex == SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                                FpSlotData[instanceIndex].bCcfId = SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED;

                                                        }

                                                        // assign B-Field buffer; use the same indices as higher layer instances
                                                        if ( ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                                          && ( macControlSet[instanceIndex].hlAssistanceInstanceIndex != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED))
                                                        {
                                                            macControlSet[instanceIndex].rxSlotSynth.rxBuffer = FpSlotData[instanceIndex].bCcfId;
                                                            macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].hlAssistanceInstanceIndex;
                                                        }
                                                        break;
                                                }
                                                
                                                // SC_MAC_ReorgAssistanceInstanceAssignments();
                        
                                                // macControlSet[instanceIndex].rxSlotSynth.slotFieldFormatType = BFIELD_TYPE_ACTIVE;
                                                // macControlSet[instanceIndex].rxSlotSynth.rxBuffer            = AUDIO_BUFFER_MEMORY | ( instanceIndex + 2);
                //                                #endif
#ifdef STUB_DEBUG_UNI_XBC
                /*
                                                PRINTF( "XXX portable=%d, rx=%d, tx=%d, cf=%d <-> base=%d, rx=%d, tx=%d, cf=%d\n", 
                                                        instanceIndex, rxSlotNumber, txSlotNumber, FpSdPtr->rfcarrier, 
                                                        companionInstanceIndex, 
                                                        GET_RX_SLOT_FROM_INSTANCE( companionInstanceIndex), 
                                                        GET_TX_SLOT_FROM_INSTANCE( companionInstanceIndex),
                                                        FpSlotData[companionInstanceIndex].rfcarrier);
                */
#endif // ifdef STUB_DEBUG_UNI_XBC
                                            }
                                        }
                                    }
                                    break;

#ifdef STUB_DEBUG_UNI_XBC
                                default :
                                    PRINTF( "MacRcv UNKNOWN : [%*B], instance: %d, txSlot: %u, carrier %d, STA[3]: %X\n", 
                                            6, &RxPtr->head, 
                                            instanceIndex,
                                            ( uint16)txSlotNumber,
                                            FpSdPtr->rfcarrier,
                                            ( uint16)FpSuperBankPtr->ReceiveData.Phase);
                                    break;
#endif // ifdef STUB_DEBUG_UNI_XBC
                            }
                        }
                    }

                    // set next primary receive carrier if not used and no mission to send on current frequency
                    if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_IRC)
                      && ( macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat == SC_TRANSMIT_SLOT_FORMAT_IDLE))
                    {
                        FpSdPtr->rfcarrier = outboundBroadcastBearerControlSet.primaryReceiveCarrier;

                        // reverse slot for rssi measurement purpose
                        macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
                    }
                }
            }          
                
            SC_MAC_UpdateSlotSynth( instanceIndex);
            break;

        case xbc_state_INBOUND_REPEATER_TBC :
        case xbc_state_OUTBOUND_REPEATER_TBC :

#ifdef STUB_DEBUG_UNI_XBC
            if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_REPEATER_TBC)
              && PHASE && ( PHASE != 0xFF) && ( PHASE != 1))
                PRINTF( "%d, %d, P %x\n", instanceIndex, SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), PHASE);
#endif // ifdef STUB_DEBUG_UNI_XBC

            // count the bad CRCs and record b-field type
            if ( A_CRC_OK)
            {
                macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount = 0;
                macControlSet[instanceIndex].bFieldType = RxPtr->head & MAC_B_FIELD_MSK;
                if ( !( gottenQ1Q2 & Q2) && !( !( gottenQ1Q2 & Q2) && ( gottenQ1Q2 & Q1)))
                { 
                    macControlSet[instanceIndex].acrcAndQ2FailureCount++;
#ifdef STUB_DEBUG_UNI_XBC
                    // PRINTF( "[%d] Q1 %x, Q2 %x\n", instanceIndex, gottenQ1Q2 & Q1, gottenQ1Q2 & Q2);
#endif // ifdef STUB_DEBUG_UNI_XBC
                }     
            }
            else
            {
                macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount++;
                macControlSet[instanceIndex].acrcAndQ2FailureCount++;
#ifdef STUB_DEBUG_UNI_XBC
                // PRINTF( "[%d] A-CRC\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
            }

            if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
            { 
                // last valid resolved B-Field-Type states "B-Field is available" and X_CRC ist corrupt
                if ( ( macControlSet[instanceIndex].bFieldType != MAC_B_FIELD_NO_B_FIELD) && !X_CRC_OK)
                {
#ifdef STUB_DEBUG_UNI_XBC
                    // PRINTF( "[%d] X_CRC invalid\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    
                    if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer > 6)
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_HI_BUFFER;
                    else
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_LO_BUFFER;
                }
                else
                {
                    if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer > 6)
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_HI_BUFFER;
                    else
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_LO_BUFFER;
                }
            }

            // evaluate the embedded broadcast bearer (in the link to base)
            broadcastMessageFound = 0;
            if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_REPEATER_TBC)
              && ( SC_MAC_ProcessInboundBroadcastBearerChannel( instanceIndex, RxPtr, &broadcastMessageFound) == INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER))
            {
                // this bearer channel is also broadcast bearer and is out of lock
                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
            }
            else
            {
                uint8 dropTransfer = 0;
                
                if ( !broadcastMessageFound && A_CRC_OK)
                {
#ifdef STUB_DEBUG_UNI_XBC
/*
                    if ( ( RxPtr->head & MAC_HDR_MSK) != MAC_HDR_NT)
                        PRINTF( "MacRcv [%*B], inst %d, sl %u, car %d, fra %d, bfi %d, brx %d\n", 
                                            6, &RxPtr->head, 
                                            instanceIndex,
                                            ( uint16)txSlotNumber,
                                            FpSdPtr->rfcarrier,
                                            ( uint8)( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK),
                                            macControlSet[instanceIndex].rxSlotSynth.receiveModeBField,
                                            macControlSet[instanceIndex].rxSlotSynth.rxBuffer);
*/                    
#endif // ifdef STUB_DEBUG_UNI_XBC
                    if ( !( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_NT)
                      && !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DROP))
                    {
                        uint8 originInstanceIndex;

                        // it is important to acknowledge the reception of this A-Fields
                        importantQ2 = Q2;
                        
                        if ( ( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT)
                          && ( ( ( RxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_BASIC_CONNECTION)
                            || ( ( RxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_ADVANCED_CONNECTION))
                          && ( ( RxPtr->tail[0] & MAC_MT_CMD_MSK) == MAC_MT_CMD_BEARER_CFM))
                        {
                            struct SC_MAC_RepeaterFixedPartInfoConf *rxPayloadBufferPtr = ( struct SC_MAC_RepeaterFixedPartInfoConf *)SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer);

                            SC_BUILD_DisableEncryption( instanceIndex, 0);

#ifdef STUB_DEBUG_UNI_XBC
//                            PRINTF( "REP_INFO_CONF %d, crc %x, %*B\n", instanceIndex, ( CalcCrc16( 0, ( uint8 *)rxPayloadBufferPtr, 38) ^ 0x0001), 40, ( uint8 *)rxPayloadBufferPtr);
#endif // ifdef STUB_DEBUG_UNI_XBC
                            
                            dropTransfer = 1; // set transfer to invalid by default -> check CONFIRM
                            if ( ( ( ( uint16)rxPayloadBufferPtr->data[38] << 8) | rxPayloadBufferPtr->data[39]) == ( CalcCrc16( 0, ( uint8 *)rxPayloadBufferPtr, 38) ^ 0x0001))
                            {
                                switch ( rxPayloadBufferPtr->command)
                                {
                                    case SC_MAC_REPEATER_FIXED_PART_INFORMATION_CONF :
                                        
#ifdef STUB_DEBUG_UNI_XBC
                                        PRINTF( "REP_INFO_CONF %d, retCode %d\n", instanceIndex, rxPayloadBufferPtr->returnCode);
#endif // ifdef STUB_DEBUG_UNI_XBC

                                        switch ( rxPayloadBufferPtr->returnCode)
                                        {
                                            case SC_MAC_REPEATER_RETURN_CODE_OK :
                                                build_fp_LoadEncryptionKey( instanceIndex, rxPayloadBufferPtr->cipherKey);
                                                if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                    build_fp_LoadEncryptionKey( macControlSet[instanceIndex].companionInstanceIndex, rxPayloadBufferPtr->cipherKey);

                                                if ( rxPayloadBufferPtr->flags & SC_MAC_REPEATER_FLAG_ENCRYPTION_ACTIVE)
                                                {
                                                    SC_BUILD_EnableEncryption( instanceIndex, 0);
                                                    SC_BUILD_EnableEncryption( instanceIndex, 1);

                                                    if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                    {
                                                        SC_BUILD_EnableEncryption( macControlSet[instanceIndex].companionInstanceIndex, 0);
                                                        SC_BUILD_EnableEncryption( macControlSet[instanceIndex].companionInstanceIndex, 1);
                                                    }
                                                }
                                                            
                                                if ( ( rxPayloadBufferPtr->flags & SC_MAC_REPEATER_FLAG_PROTECTED_DATA_DLC)
                                                  && ( macControlSet[instanceIndex].rxSlotSynth.receiveModeBField != SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG)
                                                  && ( macControlSet[instanceIndex].txSlotSynth.transmitModeBField != SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG))
                                                { 
                                                    macControlSet[instanceIndex].modeFlags |= ( SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX | SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX);
                                                    
                                                    if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].modeFlags |= ( SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX | SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX);
                                                }

                                                SC_MAC_SynchonizeDlcSequenceNumbers( instanceIndex);

                                                // send authenticated key stream to mm if assigned link and range valid
                                                if ( ( ( RxPtr->tail[2] & 0x0F) != 0x0E)
                                                  && ( ( RxPtr->tail[4] & 0x0F) && ( ( RxPtr->tail[4] & 0x0F) <= 6)))
                                                {
                                                    recDataType XDATA * XDATA newMailPtr;

                                                    newMailPtr = ( recDataType *)AllocateMailPacket( FP_MM_TASK, ( uint16)( sizeof( PrimitiveType) + 4 + UAK_LEN));
                                                    if ( newMailPtr)
                                                    {
                                                        newMailPtr->PrimitiveIdentifier = FP_MAC_AUTH_KEY_STREAM_IND;
                                                        // bMmei
                                                        newMailPtr->bData[0] = RxPtr->tail[4] & 0x0F;
                                                        // lsig
                                                        newMailPtr->bData[1] = RxPtr->tail[2] & 0x0F;
                                                        newMailPtr->bData[2] = RxPtr->tail[3];
                                                        newMailPtr->bData[3] = RxPtr->tail[4];
                                                        // auth key stream
                                                        memcpy( &newMailPtr->bData[4], rxPayloadBufferPtr->authKeyStream, UAK_LEN);
                                                        DeliverMail( ( uint8 *)newMailPtr);
#ifdef STUB_DEBUG_UNI_XBC
                                                        PRINTF( "send to MM\n");
#endif // ifdef STUB_DEBUG_UNI_XBC
                                                    }
                                                }
                                                dropTransfer = 0; // transfer is valid
                                                break;

                                            case SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED_WAIT :
                                            default :
                                                break;

                                            case SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED :
                                                {
                                                    RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));
                                            
                                                    // clear repeated RFPI in driver
                                                    newMail->Primitive          = RFPI_IND;
                                                    newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
                                                    newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_PROPAGATE;
                                                    memcpy( newMail->rfpi, "\xFF\xFF\xFF\xFF\xFF", 5);
                                                    DeliverMail( ( uint8 *)newMail);
                                                    
                                                    inboundBroadcastBearerControlSet.searchMode = 0;
                                                    memset( inboundBroadcastBearerControlSet.rfpi, 0, 5);
                                                    inboundBroadcastBearerControlSet.capabilitiesValidFlags = 0;
                                                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                                }
                                                break;
                                        }
                                        break;
                                }
                            }

                            if ( !dropTransfer)
                            {
                                // override if DLC BField data modes to protected full
                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                                    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                    macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;

                                if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                {
                                    // override if DLC BField data modes to protected full
                                    if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                    if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;

                                    // except DLC BField, assign tx buffers cross to rx buffers
                                    if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                        macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer;
                                    else
                                    {
                                        if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer > 6)
                                            macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer - 6;
                                        else
                                            macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer + 6;
                                        SC_BUILD_MuteTxBuffer( macControlSet[instanceIndex].txSlotSynth.txBuffer);
                                    }

                                    if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer;
                                    else
                                    {
                                        if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer > 6)
                                            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer - 6;
                                        else    
                                            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.txBuffer = macControlSet[instanceIndex].rxSlotSynth.rxBuffer + 6;
                                        SC_BUILD_MuteTxBuffer( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.txBuffer);
                                    }
                                }
                            }

                            // MT first ACCESS/HANDOVER is confirmed
                            macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                        }
                        else
                        {
                            // MT first ACCESS/HANDOVER unconfirmed ?
                            if ( ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED)
                              && ( !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ENABLE_WAIT)
                                || ( ++macControlSet[instanceIndex].operationTimeoutCount > MAC_OPERATION_MAX_WAIT_COUNT)))
                            {
                                macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                                dropTransfer = 1;
                            }
                        }
                        
                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_FMID)
                        {
                            macControlSet[instanceIndex].lastUsedFMID[0] = RxPtr->tail[1];
                            macControlSet[instanceIndex].lastUsedFMID[1] = RxPtr->tail[2] & 0xF0;
                        }
                        
                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_PMID)
                        {
                            macControlSet[instanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                            macControlSet[instanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                            macControlSet[instanceIndex].lastUsedPMID[2] = RxPtr->tail[4];
                        }

                        if ( !dropTransfer)
                        { 
                             // not CT0/1 and space in cache
                             if ( !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DATA))
                             {
                                 if ( !macControlSet[instanceIndex].transferDataCacheValid)
                                 {
                                     memcpy( macControlSet[instanceIndex].transferDataCache, &RxPtr->head, 6);
                                     macControlSet[instanceIndex].transferDataCacheValid = 1;
                                 }
                                 else
                                 {    
                                     replyQ1Q2 &= ~Q2;

#ifdef STUB_DEBUG_UNI_XBC
                                     PRINTF( "%d overflow 1\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                 }       
                             }

                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ENABLE_WAIT)
                            {
                                macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_MT_WAIT;
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "GOTO WAIT PHASE %d\n", instanceIndex); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                            }

                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_STARTED)
                            { 
                                macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_NT_RFPI;
                                
                                // reset ACRC and Q2 counter
                                macControlSet[instanceIndex].acrcAndQ2FailureCount = 0;
                                
                                // replace outbound broadcast bearer to this TBC
                                if ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_REPEATER_TBC) 
                                {
                                    outboundBroadcastBearerControlSet.instanceIndex = instanceIndex;
                                    outboundBroadcastBearerControlSet.closeCounter  = SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_STANDARD;
                                }
                            }

                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ENCRYPTION_ENABLE)
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                PRINTF( "R CRYPT: %d, %x, %*B\n", instanceIndex, TxPtr->tail[0], 4, &inboundBroadcastBearerControlSet.multiframeAndFrameNumber);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                // enable tx encryption
                                SC_BUILD_EnableEncryption( instanceIndex, 1);
                            }

                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ESCAPE)
                                SC_MAC_ResolveEscape( instanceIndex, SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX, RxPtr);

                            if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ATTRIBUTE_FULL)
                            { 
                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                                    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                                else
                                    macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;
                                
                                if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                                    macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;
                                else
                                    macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
                            }

                            // resolve A-Field DLC (CT0/1)
                            if ( ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DATA)
                              && ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                              && ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                && ( FpSlotData[macControlSet[instanceIndex].companionInstanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)))
                            {
                                if ( MAX_CS_SEGMENT_SIZE <= ( SC_MAC_DLC_CACHE_SIZE_MAX - macControlSet[instanceIndex].dlcCacheFilling))
                                {
                                    if ( !macControlSet[instanceIndex].dlcCTSegmentReceiveCount
                                      || ( macControlSet[instanceIndex].dlcCTSegmentReceiveHeader != ( RxPtr->head & MAC_HDR_MSK)))
                                    {
                                        memcpy( &macControlSet[instanceIndex].dlcCacheBuffer[macControlSet[instanceIndex].dlcCacheFilling], 
                                                RxPtr->tail, 
                                                MAX_CS_SEGMENT_SIZE);
                                        macControlSet[instanceIndex].dlcCacheFilling += MAX_CS_SEGMENT_SIZE;
                                        
                                        if ( !macControlSet[instanceIndex].dlcCTSegmentReceiveCount && !macControlSet[instanceIndex].dlcCTSegmentTransmitCount)
                                            macControlSet[instanceIndex].dlcCTSegmentTransmitHeader = RxPtr->head & MAC_HDR_MSK;

                                        macControlSet[instanceIndex].dlcCTSegmentReceiveHeader = RxPtr->head & MAC_HDR_MSK;
                                        macControlSet[instanceIndex].dlcCTSegmentReceiveCount++;

                                        macControlSet[instanceIndex].dlcRxNr++;
                                        macControlSet[instanceIndex].dlcRxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                                    }
#ifdef STUB_DEBUG_UNI_XBC
                                    else
                                        PRINTF( "%d drop re-received CT0/1\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                }
                                else
                                { 
                                    replyQ1Q2 &= ~Q2;

#ifdef STUB_DEBUG_UNI_XBC
                                    if ( MAX_CS_SEGMENT_SIZE > ( SC_MAC_DLC_CACHE_SIZE_MAX - macControlSet[instanceIndex].dlcCacheFilling))
                                        PRINTF( "%d overflow 2\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                                }

                                SC_MAC_CsDataSegmentInd( instanceIndex, ( RxPtr->head >> 5), RxPtr->tail, 0, 0);
                            }
                        }       
                    }
                }
                else
                {
                    // MT first ACCESS/HANDOVER unconfirmed ?
                    if ( !A_CRC_OK && ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED))
                    { 
                        macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                        dropTransfer = 1;
                    }        
                }
                
                if ( dropTransfer)
                {
                    macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_MT_RELEASE;
                    macControlSet[instanceIndex].operationTimeoutCount = 0;
                    if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                    {
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].replyMode = SC_MAC_REPLY_MODE_MT_RELEASE;
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].operationTimeoutCount = 0;
                    }       
                }
                    
                // resolve B-Field DLC
                if ( ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                  && ( replyQ1Q2 & Q2)
                  && ( ( RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_U_TYPE_1))
                {
                    uint8 rxCsSegmentNumber;
                    uint8 rxCsSegmentIndex;
                    
                    {
                        uint8 length = SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[0] + 1;
                        uint8 *data = SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer); 
                    
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "R %d DLC Data %d, %*B\n", instanceIndex, length, length, data);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                    
                    rxCsSegmentNumber = SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[0] / MAX_CS_SEGMENT_SIZE;
                    
                    // if greater than maximum number of possible segments, drop all
                    if ( rxCsSegmentNumber > 7)
                        rxCsSegmentNumber = 0;

                    if ( B3_CRC_OK && ( ( rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE) <= ( SC_MAC_DLC_CACHE_SIZE_MAX - macControlSet[instanceIndex].dlcCacheFilling)))
                    {
                        uint8 *rxPayloadBufferPtr = build_fp_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer);
                        uint8 rxCsSegmentNumber   = rxPayloadBufferPtr[0] / MAX_CS_SEGMENT_SIZE;
                        uint8 rxNr                = ( rxPayloadBufferPtr[0] > ( rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE)) ? ( rxPayloadBufferPtr[( rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE) + 1] & DLC_ACC_FIRST_TRANSPORTED_SEQUENCE_NUMBER_MASK) : 0xFF;
                       
                        if ( ( rxNr != 0xFF) && !( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC))
                        {
                            macControlSet[instanceIndex].dlcRxNr = rxNr;
                            macControlSet[instanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC;
                        }

                        for ( rxCsSegmentIndex = 0; rxCsSegmentIndex < rxCsSegmentNumber; rxCsSegmentIndex++)
                        {
                            if ( ( rxNr == 0xFF) || ( rxNr == macControlSet[instanceIndex].dlcRxNr))
                            {
                                memcpy( &macControlSet[instanceIndex].dlcCacheBuffer[macControlSet[instanceIndex].dlcCacheFilling], 
                                        &rxPayloadBufferPtr[1 + ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE)], 
                                        MAX_CS_SEGMENT_SIZE);
                                macControlSet[instanceIndex].dlcCacheFilling += MAX_CS_SEGMENT_SIZE;

                                // report to higher layers
                                if ( ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                                  && ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                  && ( FpSlotData[macControlSet[instanceIndex].companionInstanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED))
                                    SC_MAC_CsDataSegmentInd( instanceIndex, 0xFF, &rxPayloadBufferPtr[1 + ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE)], 0, 0);

                                macControlSet[instanceIndex].dlcRxNr++;
                                macControlSet[instanceIndex].dlcRxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                            }         
                            
                            if ( rxNr != 0xFF)
                            {
                                rxNr++;
                                rxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                            }
                        }

                        // it is important to acknowledge the reception of this A-Field associated B-Field
                        importantQ2 = Q2;
                    }
                    else
                    {
                        replyQ1Q2 &= ~Q2;
                        replyQ1Q2 |= Q1;
                        
#ifdef STUB_DEBUG_UNI_XBC
                        if ( !B3_CRC_OK)
                            PRINTF( "%d B3_CRC not OK via Q2, ack A-Field via Q1\n", instanceIndex);
                        else
                            PRINTF( "%d overflow 4\n", instanceIndex);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    }
                }

                // cleanup acknowledged transmission of DLC cache
                if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                  && macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit)
                {
                    if ( ( gottenQ1Q2 & Q2) || ( !( gottenQ1Q2 & Q2) && ( gottenQ1Q2 & Q1)))
                    {
                        uint8 dlcCacheAcknowledged = 0;

                        if ( gottenQ1Q2 & Q2)
                            dlcCacheAcknowledged = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit;
                        else
                            if ( !( gottenQ1Q2 & Q2) && ( gottenQ1Q2 & Q1))
                            {
                                if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount)
                                    dlcCacheAcknowledged = MAX_CS_SEGMENT_SIZE;
                            
                                // simulate RX CT0/CT1 pairs to process TX segments in corrupt B-Field situations
                                if ( !macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentReceiveCount)
                                    macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentReceiveCount +=2;
                            }

                        // all allready sended DLC data are acknowledged
                        memcpy( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheBuffer,
                                &macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheBuffer[dlcCacheAcknowledged],
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheFilling - dlcCacheAcknowledged);
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs -= ( ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit - dlcCacheAcknowledged) / MAX_CS_SEGMENT_SIZE);
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheFilling -= dlcCacheAcknowledged;
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit = 0;

                        if ( dlcCacheAcknowledged && macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount)
                        {
                            if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitHeader == MAC_HDR_CT_0)
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitHeader = MAC_HDR_CT_1;
                            else
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitHeader = MAC_HDR_CT_0;

                            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentReceiveCount--;
                        }
                    }
                    else
                    { 
                        // reset transmit progression
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs -=( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit / MAX_CS_SEGMENT_SIZE);
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit = 0;
                    }

                    if ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount)
                        macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount--;
                }
            }      
        
            // send broadcast bearer information in even frames
            if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_REPEATER_TBC) 
              && ( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x00000001L))    // next tx in even frame ?
              && !( ( macControlSet[instanceIndex].replyMode != SC_MAC_REPLY_MODE_MT_WAIT)
                 && ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                 && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid)
                 && !( SC_MAC_EvaluateMessage( ( BurstDataStruc *)macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCache) & MAC_MESSAGE_EVALUATION_DATA)))
                SC_MAC_ProcessOutboundBroadcastBearerChannel( instanceIndex, replyQ1Q2, TxPtr);
            else
            {
                if ( ( macControlSet[instanceIndex].replyMode != SC_MAC_REPLY_MODE_MT_RELEASE)
                  && ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                  && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid))
                {
                    memcpy( &TxPtr->head, macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCache, 6);
                    macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid = 0;
                    TxPtr->head &= ~( Q1 | Q2);
                    TxPtr->head |= replyQ1Q2;
                                            
                    if ( ( ( TxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT_FIRST_PP)
                      && ( ( ( TxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_BASIC_CONNECTION)
                        || ( ( TxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_ADVANCED_CONNECTION))
                      && ( ( ( TxPtr->tail[0] & MAC_MT_CMD_MSK) == MAC_MT_CMD_ACCESS_REQ)
                        || ( ( TxPtr->tail[0] & MAC_MT_CMD_MSK) == MAC_MT_CMD_BEARER_HANDOVER_REQ)))
                    {
                        if ( FpSlotData[instanceIndex].rfcarrier != inboundBroadcastBearerControlSet.primaryReceiveCarrier)
                        {
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "carrier wait %d, prim %d\n", FpSlotData[instanceIndex].rfcarrier, inboundBroadcastBearerControlSet.primaryReceiveCarrier);
#endif // ifdef STUB_DEBUG_UNI_XBC
                             
                            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid = 1;
                            macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_IDLE;
                        }
                        else
                        {
                            struct SC_MAC_RepeaterFixedPartInfoReq *txPayloadBufferPtr = ( struct SC_MAC_RepeaterFixedPartInfoReq *)SC_BUILD_GetDataTxAddress( macControlSet[instanceIndex].txSlotSynth.txBuffer);
                            uint16                                 crc16;

                            memset( ( uint8 *)txPayloadBufferPtr, 0, 38);
                            txPayloadBufferPtr->command        = SC_MAC_REPEATER_FIXED_PART_INFORMATION_REQ;
                            txPayloadBufferPtr->repeaterNumber = outboundBroadcastBearerControlSet.rpn;
                            memcpy( txPayloadBufferPtr->rfpi, rfpi, 5);
                            
                            if ( memcmp( inboundBroadcastBearerControlSet.resToFixedPart, "\xFF\xFF\xFF\xFF", 4))
                            {
                                memcpy( txPayloadBufferPtr->resValue, inboundBroadcastBearerControlSet.resToFixedPart, 4);
                                txPayloadBufferPtr->length = sizeof( struct SC_MAC_RepeaterFixedPartInfoReq) - 1;
                            }
                            else
                                txPayloadBufferPtr->length = sizeof( struct SC_MAC_RepeaterFixedPartInfoOldReq) - 1;

                            crc16 = CalcCrc16( 0, ( uint8 *)txPayloadBufferPtr, 38) ^ 0x0001;
                            txPayloadBufferPtr->data[38] = ( uint8)( crc16 >> 8);
                            txPayloadBufferPtr->data[39] = ( uint8)( crc16 & 0xFF);
                                                    
                            if ( memcmp( inboundBroadcastBearerControlSet.dckToFixedPart, "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF", 8))
                            {
#ifdef STUB_DEBUG_UNI_XBC
//                                PRINTF( "REP_INFO %d use dck %*B\n", instanceIndex, 8, inboundBroadcastBearerControlSet.dckToFixedPart);
#endif // ifdef STUB_DEBUG_UNI_XBC

                                build_fp_LoadEncryptionKey( instanceIndex, inboundBroadcastBearerControlSet.dckToFixedPart);
                            }
                            else
                                build_fp_LoadEncryptionKey( instanceIndex, ( uint8 *)txPayloadBufferPtr);
                            SC_BUILD_EnableEncryption( instanceIndex, 0);
                            macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                            
#ifdef STUB_DEBUG_UNI_XBC
//                            PRINTF( "REP_INFO_REQ %d, crc %x, %*B\n", instanceIndex, crc16, 40, ( uint8 *)txPayloadBufferPtr);
#endif // ifdef STUB_DEBUG_UNI_XBC
                
                            SC_MAC_ClearBlindFullSlotInfoState( inboundBroadcastBearerControlSet.blindFullSlotInfo, SC_GET_FIRST_SLOT_FROM_INSTANCE( instanceIndex));
                        
                            macControlSet[instanceIndex].operationFlags |= SC_MAC_OPERATION_FLAG_MT_FIRST_UNCONFIRMED;
                            macControlSet[instanceIndex].operationTimeoutCount = 0;
                        }
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_STARTED)
                    { 
                        macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_NT_RFPI;
    
                        // replace outbound broadcast bearer to this TBC
                        if ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_REPEATER_TBC) 
                        {
                            outboundBroadcastBearerControlSet.instanceIndex = instanceIndex;
                            outboundBroadcastBearerControlSet.closeCounter  = SC_MAC_OUTBOUND_DUMMY_BEARER_CLOSE_COUNTDOWN_STANDARD;
                        }
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_FMID)
                    {
                        TxPtr->tail[1] = macControlSet[instanceIndex].lastUsedFMID[0];
                        TxPtr->tail[2] = ( macControlSet[instanceIndex].lastUsedFMID[1] & 0xF0) | ( TxPtr->tail[2] & 0x0F);
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_RFPI)
                    {
                        memcpy( TxPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
                        if ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_REPEATER_TBC)
                        { 
                            TxPtr->tail[4] &= 0xF8;
                            TxPtr->tail[4] |= outboundBroadcastBearerControlSet.rpn;
                        }
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_ENCRYPTION_ENABLE)
                    {
#ifdef STUB_DEBUG_UNI_XBC
                        PRINTF( "T CRYPT: %d, %x, %*B\n", instanceIndex, TxPtr->tail[0], 4, &inboundBroadcastBearerControlSet.multiframeAndFrameNumber);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                        // enable rx encryption
                        SC_BUILD_EnableEncryption( instanceIndex, 0);
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_ESCAPE)
                        SC_MAC_ResolveEscape( instanceIndex, SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX, TxPtr);
                    
                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_ATTRIBUTE_FULL)
                    { 
                        if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_RX)
                            macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;
                        else
                            macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;
                        
                        if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
                            macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL;
                        else
                            macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
                    }
                }
                else
                { 
                    switch ( macControlSet[instanceIndex].replyMode)
                    {
                        case SC_MAC_REPLY_MODE_MT_WAIT :
                            if ( !( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x00000001L))   // next tx in odd frame ?
                            {
                                SC_MAC_FormatMT( instanceIndex, MAC_MT_CMD_WAIT, replyQ1Q2, TxPtr);
                                break;
                            }
                            // fall through

                        case SC_MAC_REPLY_MODE_NT_RFPI :
                        default :
                            if ( !( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x00000001L)
                              && ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                              && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheFilling - macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit)
                              && macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentReceiveCount
                              && !macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount)
                            {
                                TxPtr->head = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitHeader;
                                memcpy( TxPtr->tail, 
                                        &macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheBuffer[macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit], 
                                        MAX_CS_SEGMENT_SIZE);
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs++;
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit += MAX_CS_SEGMENT_SIZE;
                                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount++;
                            }
                            else
                            {
                                TxPtr->head = MAC_HDR_NT;
                                memcpy( TxPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
                                if ( fp_xbc_XbcState[instanceIndex] == xbc_state_INBOUND_REPEATER_TBC)
                                { 
                                    TxPtr->tail[4] &= 0xF8;
                                    TxPtr->tail[4] |= outboundBroadcastBearerControlSet.rpn;
                                }
                            }
                        
                            // append header informations
                            if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                              && !( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX))
                                TxPtr->head |= macControlSet[macControlSet[instanceIndex].companionInstanceIndex].bFieldType | replyQ1Q2;
                            else
                                TxPtr->head |= MAC_B_FIELD_U_TYPE_0 | replyQ1Q2;
                            break;

                        case SC_MAC_REPLY_MODE_MT_RELEASE :
                            SC_MAC_FormatMT( instanceIndex, MAC_MT_CMD_RELEASE, replyQ1Q2, TxPtr);
                            break;
                    }
                }

                if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                  && macControlSet[macControlSet[instanceIndex].companionInstanceIndex].acrcAndQ2FailureCount
                  && !importantQ2
                  && ( replyQ1Q2 & Q2)
                  && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].replyMode == SC_MAC_REPLY_MODE_NT_RFPI)
                  && ( macControlSet[instanceIndex].replyMode == SC_MAC_REPLY_MODE_NT_RFPI))
                {
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "%d => %d A-CRC and Q2 %d\n", 
                            macControlSet[instanceIndex].companionInstanceIndex,
                            instanceIndex,
                            macControlSet[macControlSet[instanceIndex].companionInstanceIndex].acrcAndQ2FailureCount);
#endif // ifdef STUB_DEBUG_UNI_XBC

                    replyQ1Q2 &= ~Q2;
                    TxPtr->head &= ~Q2;
                    macControlSet[macControlSet[instanceIndex].companionInstanceIndex].acrcAndQ2FailureCount--;
                }
#ifdef STUB_DEBUG_UNI_XBC
/*
                if ( ( TxPtr->head & MAC_HDR_MSK) != MAC_HDR_NT)
                    PRINTF( "MacSnd [%*B], inst %d, sl %u, car %d, fra %d, bfi %d, btx %d\n", 
                             6, &TxPtr->head, 
                             instanceIndex,
                             ( uint16)txSlotNumber,
                             FpSdPtr->rfcarrier,
                             ( uint8)( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK),
                             macControlSet[instanceIndex].txSlotSynth.transmitModeBField,
                             macControlSet[instanceIndex].txSlotSynth.txBuffer);
*/
#endif // ifdef STUB_DEBUG_UNI_XBC
            }

            if ( ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_TX)
              && ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
              && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheFilling - macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit)
              && !( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentReceiveCount - macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCTSegmentTransmitCount))
            {
                uint8 *txPayloadBufferPtr = SC_BUILD_GetDataTxAddress( macControlSet[instanceIndex].txSlotSynth.txBuffer);
                uint8 transmitLength = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheFilling - macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit;

                if ( transmitLength > ( ( ( MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT - 1) / MAX_CS_SEGMENT_SIZE) * MAX_CS_SEGMENT_SIZE))
                    transmitLength = ( ( ( MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT - 1) / MAX_CS_SEGMENT_SIZE) * MAX_CS_SEGMENT_SIZE);

                memset( txPayloadBufferPtr, 0, 40);
                txPayloadBufferPtr[0] = transmitLength;
                memcpy( &txPayloadBufferPtr[1],
                        &macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheBuffer[macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit],
                        transmitLength);
                
                txPayloadBufferPtr[0]++;
                txPayloadBufferPtr[1 + transmitLength] = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs;

                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs += ( transmitLength / MAX_CS_SEGMENT_SIZE);
                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcTxNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                macControlSet[macControlSet[instanceIndex].companionInstanceIndex].dlcCacheInTransmit += transmitLength;

                TxPtr->head &= ~MAC_B_FIELD_MSK;
                TxPtr->head |= MAC_B_FIELD_U_TYPE_1;

                {
                    uint8 length = SC_BUILD_GetDataTxAddress( macControlSet[instanceIndex].txSlotSynth.txBuffer)[0] + 1;
                    uint8 *data  = SC_BUILD_GetDataTxAddress( macControlSet[instanceIndex].txSlotSynth.txBuffer); 
                
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "T %d DLC Data %*B\n", instanceIndex, length, data);
#endif // ifdef STUB_DEBUG_UNI_XBC
                }
            }

            // set frame numbers right for scrambler and encryption
            switch ( macControlSet[instanceIndex].rxSlotSynth.partToActAs)
            {
                case SC_PART_TO_ACT_AS_FIXED :
                    // next tx is in the next frame; next rx is in the next frame
                    SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, 
                                                           ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 
                                                           ( uint8)( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK));
                    break;

                case SC_PART_TO_ACT_AS_PORTABLE :
                    // next tx is in the current frame; next rx is in the next frame
                    SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, 
                                                           ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 
                                                           ( uint8)( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & MULTIFRAME_AND_FRAME_NUMBER_FRAME_NUMBER_MASK));
                    break;
            }

            if ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
            {
                // if crosslink, toggle transfer buffer
                if ( ( macControlSet[instanceIndex].txSlotSynth.txBuffer != macControlSet[instanceIndex].rxSlotSynth.rxBuffer)
                  && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].txSlotSynth.txBuffer != macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer))
                {
                    if ( macControlSet[instanceIndex].rxSlotSynth.rxBuffer > 6)
                        macControlSet[instanceIndex].rxSlotSynth.rxBuffer -= 6;
                    else
                        macControlSet[instanceIndex].rxSlotSynth.rxBuffer += 6;

                    // if companion has crosslink, use older generation transfer buffer
                    macControlSet[instanceIndex].txSlotSynth.txBuffer = macControlSet[macControlSet[instanceIndex].companionInstanceIndex].rxSlotSynth.rxBuffer;
                }
            }

            SC_MAC_UpdateSlotSynth( instanceIndex);

            // redurce transmit slot length to suppress the transmission of X/Z-CRCs
            if ( macControlSet[instanceIndex].txSlotSynth.txBuffer > 6)
            {
                if ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_HI_BUFFER)
                {
                    SC_BUILD_ReduceTxSlotLength( instanceIndex, 1);
                    macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_HI_BUFFER;
                }
            }
            else
            {
                if ( macControlSet[instanceIndex].operationFlags & SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_LO_BUFFER)
                {
                    SC_BUILD_ReduceTxSlotLength( instanceIndex, 1);
                    macControlSet[instanceIndex].operationFlags &= ~SC_MAC_OPERATION_FLAG_SUPPRESS_X_CRC_LO_BUFFER;
                }
            }

            if ( ( macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount >= MAC_T201_MAX_BEARER_CRC_FAILURE_TIMEOUT_COUNT)
              || ( ( macControlSet[instanceIndex].replyMode != SC_MAC_REPLY_MODE_MT_RELEASE)
                && ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_LAST))
              || ( ( macControlSet[instanceIndex].replyMode == SC_MAC_REPLY_MODE_MT_RELEASE)
                && ( ( ++macControlSet[instanceIndex].operationTimeoutCount > MAC_OPERATION_RELEASE_COUNT)
                  || ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_LAST))))
            { 
#ifdef STUB_DEBUG_UNI_XBC
                PRINTF( "LAST! inst %d, t201 %d, rplyMo %d, opCnt %d\n", 
                        instanceIndex, 
                        macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount,
                        macControlSet[instanceIndex].replyMode,
                        macControlSet[instanceIndex].operationTimeoutCount);
#endif // ifdef STUB_DEBUG_UNI_XBC

                SC_MAC_RecycleSwitchedInstances( instanceIndex);
            }
            break;

        case xbc_state_INBOUND_ANALYZER_TBC :
//        case xbc_state_OUTBOUND_TBC :
               
            macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_IDLE;
            macControlSet[instanceIndex].txSlotSynth.transmitModeAField = SC_TRANSMIT_MODE_AFIELD_STANDARD;

#ifdef STUB_DEBUG_UNI_XBC
/*            
            #if !defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
            if ( !A_X_Z_CRC_OK && ( macControlSet[instanceIndex].replyMode >= SC_MAC_REPLY_MODE_MT_WAIT))
                PRINTF( "CRC failure %d\n", instanceIndex); 
            #endif
*/
/*
            if ( PHASE && ( PHASE != 1) && ( PHASE != 0xFF))
                PRINTF( "PHASE %d %d %d\n", instanceIndex, macControlSet[instanceIndex].rxSlotSynth.partToActAs, PHASE); 

            if ( !A_CRC_OK)
                PRINTF( "CRC failure %d %d %d\n", instanceIndex, macControlSet[instanceIndex].rxSlotSynth.partToActAs, SYNC_OK); 
*/
#endif // ifdef STUB_DEBUG_UNI_XBC

            if ( A_CRC_OK)
                macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount = 0;
            else    
                macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount++;

#ifdef STUB_DEBUG_UNI_XBC
            // if ( !A_CRC_OK)
            //     PRINTF( "A-CRC-failed: %d, Phase: %x\n", SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), PHASE);

            if ( PHASE && ( PHASE != 0xFF) && ( PHASE != 1))
                 PRINTF( "%d, P %x\n", SC_GET_RX_SLOT_FROM_INSTANCE( instanceIndex), PHASE);
/*            
            if ( A_CRC_OK && !BMC_DRam.FpDectDataRam.LongSlotBuffer0[PcmToDoubleSlotBufferTable[instanceIndex + 2] - 0x350])
                PRINTF( "ReceivePattern: %d %d [%*B]\n", 
                        RxPtr->head,
                        PcmToDoubleSlotBufferTable[instanceIndex + 2],
                        8, &BMC_DRam.FpDectDataRam.LongSlotBuffer0[PcmToDoubleSlotBufferTable[instanceIndex + 2] - 0x350]);
            BMC_DRam.FpDectDataRam.LongSlotBuffer0[PcmToDoubleSlotBufferTable[instanceIndex + 2] - 0x350] = 0;
            // memset( &BMC_DRam.FpDectDataRam.LongSlotBuffer0[PcmToDoubleSlotBufferTable[instanceIndex + 2] - 0x350], 0, 20);
*/            
#endif // ifdef STUB_DEBUG_UNI_XBC
            broadcastMessageFound = 0;
/*          
            #ifndef SC_MAC_ANALYZER_MONITOR_ALL_SLOTS
            if ( ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_TBC)
            #endif
            #ifdef SC_MAC_ANALYZER_MONITOR_ALL_SLOTS
*/
            if ( ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_PORTABLE)
//            #endif
              && ( SC_MAC_ProcessInboundBroadcastBearerChannel( instanceIndex, RxPtr, &broadcastMessageFound) == INBOUND_BROADCAST_RETURN_CODE_RELOCK_ON_THIS_BEARER))
            {
                // this bearer channel is also broadcast bearer and is out of lock
                fp_xbc_XbcState[instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
            }
            else
            {
/*             
                #if ( !defined( AVM_PRODTEST) && !defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS))
                if ( !broadcastMessageFound && A_CRC_OK)
                {

                    if ( ( !macControlSet[instanceIndex].transferDataCacheValid
                        || ( macControlSet[instanceIndex].transferDataCache[0] == 0x61))
                      && !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DROP))
                    {
                        memcpy( macControlSet[instanceIndex].transferDataCache, &RxPtr->head, 6);
                        macControlSet[instanceIndex].transferDataCacheValid = 1;

                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_FMID)
                        {
                            macControlSet[instanceIndex].lastUsedFMID[0] = RxPtr->tail[1];
                            macControlSet[instanceIndex].lastUsedFMID[1] = RxPtr->tail[2] & 0xF0;
                        }
                        
                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_PMID)
                        {
                            macControlSet[instanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                            macControlSet[instanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                            macControlSet[instanceIndex].lastUsedPMID[2] = RxPtr->tail[4];
                        }

                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ENABLE_WAIT)
                        {
                            macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_MT_WAIT;
#ifdef STUB_DEBUG_UNI_XBC
                            PRINTF( "GOTO WAIT PHASE %d\n", instanceIndex); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                        }

                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_STARTED)
                            macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_NT_RFPI;

#ifdef STUB_DEBUG_UNI_XBC
                        if ( ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_FMID)
                          && ( RxPtr->tail[1] != macControlSet[instanceIndex].lastUsedFMID[0]))
                            PRINTF( "OTHER FMID %d rxSlot %d rxCarrier %d [%*B]\n", 
                                    instanceIndex, 
                                    GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                                    FpSdPtr->rfcarrier, 
                                    6, &RxPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                        if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DATA)
                        {
                            recFpCsDataSegmentIndType *NewMailPtr;

                            NewMailPtr = ( recFpCsDataSegmentIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentIndType));
                            NewMailPtr->PrimitiveIdentifier = FP_CS_DATA_SEGMENT_IND;
                            NewMailPtr->bMcei               = 1 + instanceIndex;
                            NewMailPtr->bSlot               = GET_RX_SLOT_FROM_INSTANCE( instanceIndex);
                            NewMailPtr->bCarrier            = FpSdPtr->rfcarrier;
                            NewMailPtr->bNr                 = ( uint8)( RxPtr->head >> 5);
                            memcpy( NewMailPtr->bData, RxPtr->tail, 5);
                            NewMailPtr->directionSend = 0;
                            if ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_TBC)
                                NewMailPtr->directionSend = 1;
                            NewMailPtr->partToActAs = macControlSet[instanceIndex].rxSlotSynth.partToActAs;
                            NewMailPtr->lsig[0]     = macControlSet[instanceIndex].lastUsedPMID[1];
                            NewMailPtr->lsig[1]     = macControlSet[instanceIndex].lastUsedPMID[2];
                            mac_DeliverMail( ( uint8 *)NewMailPtr);
                        }
                    }
#ifdef STUB_DEBUG_UNI_XBC
                    else
                        if ( !( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DROP))
                            PRINTF( "DROP %d rxSlot %d rxCarrier %d [%*B]\n", 
                                    instanceIndex, 
                                    GET_RX_SLOT_FROM_INSTANCE( instanceIndex),
                                    FpSdPtr->rfcarrier, 
                                    6, &RxPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                    
                }

                if ( ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                  && ( macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid))
                {
                    memcpy( &TxPtr->head, macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCache, 6);
                    macControlSet[macControlSet[instanceIndex].companionInstanceIndex].transferDataCacheValid--;

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_STARTED)
                        macControlSet[instanceIndex].replyMode = SC_MAC_REPLY_MODE_NT_RFPI;

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_FMID)
                    {
                        TxPtr->tail[1] = macControlSet[instanceIndex].lastUsedFMID[0];
                        TxPtr->tail[2] = ( macControlSet[instanceIndex].lastUsedFMID[1] & 0xF0) | ( TxPtr->tail[2] & 0x0F);
                    }

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_RFPI)
                    {
                        if ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_TBC)
                            memcpy( TxPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
                        else    
                            memcpy( TxPtr->tail, rfpi, 5);
                    }

                    macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;

                    SC_MAC_InterconnectInstancePayload( instanceIndex);

                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_LAST)
                        SC_MAC_RecycleSwitchedInstances( instanceIndex);
                    
#ifdef STUB_DEBUG_UNI_XBC
                    if ( SC_MAC_EvaluateMessage( TxPtr) & MAC_MESSAGE_EVALUATION_TRACE)
                        PRINTF( "FROM %d rxSlot %d rxCarrier %d TO %d txSlot %d txCarrier %d [%*B]\n", 
                                macControlSet[instanceIndex].companionInstanceIndex,
                                ( macControlSet[instanceIndex].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED) 
                                    ? GET_RX_SLOT_FROM_INSTANCE( macControlSet[instanceIndex].companionInstanceIndex) 
                                    : SC_MAC_SLOT_UNASSIGNED,
                                FpSlotData[macControlSet[instanceIndex].companionInstanceIndex].rfcarrier,
                                instanceIndex, 
                                GET_TX_SLOT_FROM_INSTANCE( instanceIndex),
                                FpSdPtr->rfcarrier, 
                                6, &TxPtr->head);
#endif // ifdef STUB_DEBUG_UNI_XBC
                }
                else
                {
                    switch ( macControlSet[instanceIndex].replyMode)
                    {
                        case SC_MAC_REPLY_MODE_MT_WAIT :
                            SC_MAC_FormatWait( instanceIndex, A_CRC_OK ? Q2 : 0, TxPtr);
                            break;
                        case SC_MAC_REPLY_MODE_NT_RFPI :
                            TxPtr->head = MAC_HDR_NT | ( A_CRC_OK ? Q2 : 0);
                            if ( fp_xbc_XbcState[instanceIndex] == xbc_state_OUTBOUND_TBC)
                                memcpy( TxPtr->tail, inboundBroadcastBearerControlSet.rfpi, 5);
                            else
                                memcpy( TxPtr->tail, rfpi, 5);
                            break;
                    }
                    
                    if ( macControlSet[instanceIndex].replyMode)
                        macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                }
                #endif // !AVM_PRODTEST && !SC_MAC_ANALYZER_MONITOR_ALL_SLOTS 
*/

//                #if defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
                
                // resolve A-Field (other than dummy bearer)
                if ( !broadcastMessageFound && A_CRC_OK)
                {
                    if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_CONTAINS_PMID)
                    {
                        macControlSet[instanceIndex].lastUsedPMID[0] = RxPtr->tail[2] & 0x0F;
                        macControlSet[instanceIndex].lastUsedPMID[1] = RxPtr->tail[3];
                        macControlSet[instanceIndex].lastUsedPMID[2] = RxPtr->tail[4];
                        
                        SC_MAC_AssignDistortionParameters( instanceIndex);
                    }
                    
                    if ( ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_DATA)
                      && ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                      && ( macControlSet[instanceIndex].hlAssistanceInstanceIndex != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED))
                        SC_MAC_CsDataSegmentInd( instanceIndex, ( RxPtr->head >> 5), RxPtr->tail, 0, 0);

// Fritz:        41 56 4D 20 01 00 19 00 10 00 00 00 00 03 00 00 00 00 00 00 00 00 00 00 00 07 01 05 01 12 01 EC C1
// Gigaset 4010: 41 56 4D 20 01 00 19 00 10 00 00 00 00 03 00 00 00 00 00 00 00 00 00 00 00 07 01 05 00 35 B1 1A F9
// Gigaset S790: 41 56 4D 20 01 00 19 00 10 00 00 00 00 03 00 00 00 00 00 00 00 00 00 00 00 07 01 05 01 49 CE 47 D0
// distortion:   41 56 4D 20 01 00 1F 00 10 00 00 00 00 03 00 00 00 00 00 00 00 00 00 00 00 0D 03 0B FF FF FF 0A 00 FF 00 FF 00 FF 00
// Fritz Urs:    41 56 4D 20 01 00 19 00 10 00 00 00 00 03 00 00 00 00 00 00 00 00 00 00 00 07 01 05 01 27 90 12 E0

                    switch ( RxPtr->head & MAC_HDR_MSK)
                    {
                        case MAC_HDR_MT_FIRST_PP :
                        case MAC_HDR_MT :
                            switch ( RxPtr->tail[0] & MAC_MT_HDR_MASK)
                            {
                                case MAC_MT_HDR_ENCRYPTION :
                                    switch ( RxPtr->tail[0] & MAC_MT_CMD_MSK)
                                    {
                                        case MAC_MT_ENCRYPTION_CONFIRM :
                                        case MAC_MT_ENCRYPTION_GRANT :
                                            
#ifdef STUB_DEBUG_UNI_XBC
                                            // PRINTF( "CRYPT: %d, %x, %*B\n", rxSlotNumber, RxPtr->tail[0], 4, &inboundBroadcastBearerControlSet.multiframeAndFrameNumber);
#endif // ifdef STUB_DEBUG_UNI_XBC
// for evaluation purpose only: macControlSet[instanceIndex].modeFlags |= SC_MAC_MODE_FLAG_UNDECRYPTED;
                                            SC_BUILD_EnableEncryption( instanceIndex, 1);
                                            break;
                                    }
                                    break;

                                case MAC_MT_HDR_ESCAPE :
                                    switch ( RxPtr->tail[0] & MAC_MT_CMD_MSK)
                                    {
                                        case ( MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                                        case ( MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                                            
#ifdef STUB_DEBUG_UNI_XBC
                                            PRINTF( "DLC on: %d, %x\n", rxSlotNumber, RxPtr->tail[0]);
#endif // ifdef STUB_DEBUG_UNI_XBC
                        
                                            switch ( macControlSet[instanceIndex].rxSlotSynth.partToActAs)
                                            {
                                                case SC_PART_TO_ACT_AS_FIXED :
                                                    macControlSet[instanceIndex].modeFlags |= SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_PP_2_FP;
                                                    break;

                                                case SC_PART_TO_ACT_AS_PORTABLE :
                                                    macControlSet[instanceIndex].modeFlags |= SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP;
                                                    break;
                                            }
                                            break;

                                        case ( MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_REQ | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                                        case ( MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                                            
#ifdef STUB_DEBUG_UNI_XBC
                                            PRINTF( "DLC off: %d, %x\n", rxSlotNumber, RxPtr->tail[0]);
#endif // ifdef STUB_DEBUG_UNI_XBC

                                            switch ( macControlSet[instanceIndex].rxSlotSynth.partToActAs)
                                            {
                                                case SC_PART_TO_ACT_AS_FIXED :
                                                    macControlSet[instanceIndex].modeFlags &= ~SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_PP_2_FP;
                                                    break;

                                                case SC_PART_TO_ACT_AS_PORTABLE :
                                                    macControlSet[instanceIndex].modeFlags &= ~SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP;
                                                    break;
                                            }
                                            break;
                                    }
                                    break;
                            }
                            break;
                    }

                    if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ATTRIBUTE_FULL)
                    { 
                        macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL;
                        macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL;
                    }

                    if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_ATTRIBUTE_LONG)
                    {
                        macControlSet[instanceIndex].rxSlotSynth.receiveModeBField  = SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG;
                        macControlSet[instanceIndex].txSlotSynth.transmitModeBField = SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG;
                    }
        
                    // override if DLC BField data mode to full
                    if ( macControlSet[instanceIndex].modeFlags & ( SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP | SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP))
                        macControlSet[instanceIndex].rxSlotSynth.receiveModeBField = SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL;

                    // close transport bearer?
                    if ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_LAST)
                        SC_MAC_RecycleSwitchedInstances( instanceIndex);
                }

                // resolve B-Field
                if ( ( ( ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_FIXED)
                      && ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_PP_2_FP))
                    || ( ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_PORTABLE)
                      && ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_DLC_BFIELD_DATA_FP_2_PP)))
                  && ( ( RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_U_TYPE_1)
                  && B3_CRC_OK
                  && ( FpSlotData[instanceIndex].bCcfId != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED)
                  && ( macControlSet[instanceIndex].hlAssistanceInstanceIndex != SC_MAC_HIGHER_LAYER_INSTANCE_UNASSIGNED))
                {
                    uint8 rxCsSegmentNumber;
                    uint8 rxCsSegmentIndex;
                    
#ifdef STUB_DEBUG_UNI_XBC
                    // PRINTF( "DLC Data %x\n", SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[0]);
#endif // ifdef STUB_DEBUG_UNI_XBC

                    rxCsSegmentNumber = SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[0] / MAX_CS_SEGMENT_SIZE;
                    
                    // if greater than maximum number of possible segments, drop all
                    if ( rxCsSegmentNumber > 7)
                        rxCsSegmentNumber = 0;

/* for evaluation purpose only
                    if ( macControlSet[instanceIndex].modeFlags & SC_MAC_MODE_FLAG_UNDECRYPTED)

                        for ( rxCsSegmentIndex = 0; 
                              ( ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE) + MAX_CS_SEGMENT_SIZE) <= 35; 
                              rxCsSegmentIndex++)
                            SC_MAC_CsDataSegmentInd( instanceIndex, 
                                                     0xFF, 
                                                     &SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[1+(rxCsSegmentIndex*MAX_CS_SEGMENT_SIZE)], 
                                                     6 + ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE), 
                                                     rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE);
                    else
*/

                        for ( rxCsSegmentIndex = 0; rxCsSegmentIndex < rxCsSegmentNumber; rxCsSegmentIndex++)
                            SC_MAC_CsDataSegmentInd( instanceIndex, 0xFF, &SC_BUILD_GetDataRxAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer)[1+(rxCsSegmentIndex*MAX_CS_SEGMENT_SIZE)], 0, 0);
                }
                
                if ( macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount >= MAC_T201_MAX_BEARER_CRC_FAILURE_TIMEOUT_COUNT)
                {
#ifdef STUB_DEBUG_UNI_XBC
                    PRINTF( "TIMEOUT T201 instance %d, count %d\n", instanceIndex, macControlSet[instanceIndex].t201BaererCRCFailureTimeoutCount); 
#endif // ifdef STUB_DEBUG_UNI_XBC
                    SC_MAC_RecycleSwitchedInstances( instanceIndex);
                }

#ifdef STUB_DEBUG_UNI_XBC
/*                
                if ( A_CRC_OK && ( SC_MAC_EvaluateMessage( RxPtr) & MAC_MESSAGE_EVALUATION_BFIELD_PROTECTED_DATA))
                    PRINTF( "P-DATA %d, act as %d [%*B]\n",
                            instanceIndex,
                            macControlSet[instanceIndex].rxSlotSynth.partToActAs,
                            40, SC_BUILD_GetDataBufferAddress( macControlSet[instanceIndex].rxSlotSynth.rxBuffer));
*/
#endif // ifdef STUB_DEBUG_UNI_XBC

                // swap next tx to rx and vice versa; except transformation to dummy bearer, than keep/swap to portable part
                if ( ( fp_xbc_XbcState[instanceIndex] != xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL)
                  || ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_FIXED))
                {
                    switch ( macControlSet[instanceIndex].rxSlotSynth.partToActAs)
                    {
                        case SC_PART_TO_ACT_AS_FIXED :
                            // perform distortion ?
                            if ( ( macControlSet[instanceIndex].distortControlSetIndex != SC_MAC_DISTORT_CONTROL_SET_INDEX_UNASSIGNED)
                              && ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_TO_PORTABLE)
                              && macControlSet[instanceIndex].distortCountConsecute
                              && ( !( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x00000001L)
                                || ( ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_FORCE_CONTINUED_DISTORTION)
                                  && !( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_TO_FIXED))))
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                // PRINTF( "a%x", ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x0000000FL));
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                // next rx is in the next frame; next tx is in the next frame (for distortion)
                                SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, 
                                                                       ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 
                                                                       ( uint8)( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & 0x0F));
                                
                                memset( &TxPtr->head, 0xFF, 6);
                                if ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_NO_CRC_VALID_AFIELD)
                                    macControlSet[instanceIndex].txSlotSynth.transmitModeAField = SC_TRANSMIT_MODE_AFIELD_NO_VALID_CRC;
                                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                            }
                            else
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                // if ( macControlSet[instanceIndex].distortCountConsecute)
                                //     PRINTF( "p%x", ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x0000000FL));
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_PORTABLE;
                                SC_MAC_SwapRxTx( instanceIndex);
                            
                                // next rx is in the next frame; no tx
                                SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 0);
                            }
                            break;

                        case SC_PART_TO_ACT_AS_PORTABLE :
                            // perform distortion ? 
                            if ( ( macControlSet[instanceIndex].distortControlSetIndex != SC_MAC_DISTORT_CONTROL_SET_INDEX_UNASSIGNED)
                              && ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_TO_FIXED)
                              && macControlSet[instanceIndex].distortCountConsecute
                              && ( ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x00000001L)
                                || !( macControlSet[instanceIndex].distortOperationFlags & SC_MAC_DISTORT_OPERATION_FLAG_DISTORT_DONE)
                                || ( ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_FORCE_CONTINUED_DISTORTION)
                                  && !( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_TO_PORTABLE))))
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                // PRINTF( "b%x", ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x0000000FL));
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                // next rx is in the next frame; next tx is in the current frame (for distortion)
                                SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, 
                                                                       ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber + 1) & MULTIFRAME_AND_FRAME_NUMBER_WRAP_MASK, 
                                                                       ( uint8)( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x0F));
                                
                                memset( &TxPtr->head, 0xFF, 6);
                                if ( distortionControlSet[macControlSet[instanceIndex].distortControlSetIndex].distortFlags & SC_MAC_DISTORT_FLAG_NO_CRC_VALID_AFIELD)
                                    macControlSet[instanceIndex].txSlotSynth.transmitModeAField = SC_TRANSMIT_MODE_AFIELD_NO_VALID_CRC;
                                macControlSet[instanceIndex].txSlotSynth.transmitSlotFormat = SC_TRANSMIT_SLOT_FORMAT_TRANSMIT;
                                macControlSet[instanceIndex].distortOperationFlags |= SC_MAC_DISTORT_OPERATION_FLAG_DISTORT_DONE;
                            }
                            else
                            {
#ifdef STUB_DEBUG_UNI_XBC
                                // if ( macControlSet[instanceIndex].distortCountConsecute)
                                //     PRINTF( "f%x", ( inboundBroadcastBearerControlSet.multiframeAndFrameNumber & 0x0000000FL));
#endif // ifdef STUB_DEBUG_UNI_XBC
                                
                                macControlSet[instanceIndex].rxSlotSynth.partToActAs = SC_PART_TO_ACT_AS_FIXED;
                                SC_MAC_SwapRxTx( instanceIndex);
                            
                                // next rx is in the current frame; no tx
                                SC_BUILD_SetMultiframeAndFrameNumbers( instanceIndex, inboundBroadcastBearerControlSet.multiframeAndFrameNumber, 0);
                                
                                macControlSet[instanceIndex].distortOperationFlags &= ~SC_MAC_DISTORT_OPERATION_FLAG_DISTORT_DONE;
                            }
                            break;
                    }
                }
            }

            if ( ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
              && ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_PORTABLE))
            {
                // set receiver type to drift adjusted
                macControlSet[instanceIndex].rxSlotSynth.receiveModeAField = SC_RECEIVE_MODE_AFIELD_ADJUSTED;
            }
            else
            {
                // set receiver type to standard
                macControlSet[instanceIndex].rxSlotSynth.receiveModeAField = SC_RECEIVE_MODE_AFIELD_STANDARD;
            }
            
            SC_MAC_UpdateSlotSynth( instanceIndex);
            break;
    }

#ifdef STUB_TRACE_MAC_LAYER
    {
        uint16 resolvingFlags = 0;

        switch ( fp_xbc_XbcState[instanceIndex])
        {
            case xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL :
                resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SFIELD_ACT_AS_PP;
                
                if ( ( inboundBroadcastBearerControlSet.capabilitiesValidFlags & FIXED_PART_CAPABILITY_EVALUATED)
                  && ( macControlSet[instanceIndex].rxSlotSynth.receiveModeAField == SC_RECEIVE_MODE_AFIELD_ADJUSTED))
                    resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SLOT_LOCKED_TO;
                break;
            
            case xbc_state_INBOUND_ANALYZER_TBC :
//                #if defined( SC_MAC_ANALYZER_MONITOR_ALL_SLOTS)
                if ( macControlSet[instanceIndex].rxSlotSynth.partToActAs == SC_PART_TO_ACT_AS_FIXED)
                { 
                    resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SFIELD_ACT_AS_PP;
                    
                    if ( instanceIndex == inboundBroadcastBearerControlSet.instanceIndex)
                        resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SLOT_LOCKED_TO;
                }
//                #endif
                break;

            case xbc_state_OUTBOUND_REPEATER_TBC :
                resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SFIELD_ACT_AS_PP;
                
                if ( macControlSet[instanceIndex].rxSlotSynth.receiveModeAField == SC_RECEIVE_MODE_AFIELD_ADJUSTED)
                    resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SLOT_LOCKED_TO;
                break;
        }
                        
        if ( slotHotPreProcessing)
            SC_MAC_StoreSlotDataTraceSet( rxSlotNumber,
                                          RxPtr, 
                                          FpSlotData[instanceIndex].rfcarrier, 
                                          resolvingFlags);
        else
        {
            // is slot hot post processing?
            switch ( fp_xbc_XbcState[instanceIndex])
            {
                case xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL :
                case xbc_state_INBOUND_ANALYZER_TBC :
                case xbc_state_INBOUND_REPEATER_TBC :
                case xbc_state_OUTBOUND_REPEATER_TBC :
                    SC_MAC_StoreSlotDataTraceSet( rxSlotNumber,
                                                  RxPtr, 
                                                  FpSlotData[instanceIndex].rfcarrier, 
                                                  resolvingFlags);
                    break;
                
            }
        }
    }
#endif // STUB_TRACE_MAC_LAYER
}

