/****************************************************************************
*  Program/file: FP_CSF.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: MACFP
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Mac state machine.
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   jbl  $
$Date:   05 Jul 2006 12:04:18  $
$Revision:   1.34  $
$Modtime:   05 Jul 2006 12:03:26  $

*/
#if defined ( SC14488)
    #define STUB_DEBUG_CSF
    #define STUB_DEBUG_CSF_2

    #define EXTRA_434_CODE_SEGMENT
    #define EXTRA_441_CODE_SEGMENT
    #define EXTRA_434_AND_441_CODE_SEGMENT
#elif defined ( SC14441)
    // no debug for CSF module
    
    #define EXTRA_434_CODE_SEGMENT
    #define EXTRA_441_CODE_SEGMENT @ "EXTRA_CODE_SEGMENT"
    #define EXTRA_434_AND_441_CODE_SEGMENT @ "EXTRA_CODE_SEGMENT"
#else
    // no debug for CSF module
    
    #define EXTRA_434_CODE_SEGMENT @ "SEG_CODE_SHARED_MEM"
    #define EXTRA_441_CODE_SEGMENT
    #define EXTRA_434_AND_441_CODE_SEGMENT @ "SEG_CODE_SHARED_MEM"
#endif

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

// Kernel
#include <kernel.h>

// Interfaces
#include <eeprom.h>

#include <linux_avm_dect_api.h>
#include <rf_def_fp.h>
#include <fp_csf.h>

#ifdef USE_DECT_MONITOR
#include <eedef.h>
#include <dect_monitor.h>
void fp_csf_monitor_init( void );
uint8 fp_csf_monitor_get_temp( void );
static void fp_csf_monitor_conn_status_cfm( uint8 pp_id, uint8 mode );
static void fp_csf_monitor_dect_status_cfm( void );
#if defined(CODE_OVERLAY)
__no_init monitor_carrier_interference_t monitor_carrier_interference[10] @ "SEG_DATA_OVERLAYABLE_FIXED";
#else
monitor_carrier_interference_t monitor_carrier_interference[10]; 
#endif
#endif

#include <Iinfoele.h>
#include <iminigap.h>
#include <prot_int_fp.h>
#include <iRtxEai.h>
#include <build_fp.h>
#include <fp_xbc.h>
#ifdef ANALYZER_MODE_FEATURE
    #include <uni_bld.h>
    #include <uni_xbc.h>
#endif

#include <string.h>

#ifdef MINIGAP_DATA
#include <m_data.h>
#endif
#include <ipcm.h>
#include <ipcmdrv.h>
#include <dsp_dat.h>

#include <serial.h>

#include <apiintf.h>

extern SlotQualityType SlotQuality[6];
extern volatile uint16 LastDelta;
extern uint8 bExtendedFixedPartCapPart2[5];
volatile uint8 VoicePcmSlots = 0;

#if defined(DIP_DUMP) && defined(AVM_STUB_DEBUG)
#define DIP_DUMP_PART_LENGTH 0x10
uint16 DipDumpOffset;
#endif
#ifdef MAC_TRACE
#define MAC_TRACE_OFFSET 6
uint16 MacTraceStartIndex = 0;
#endif

uint8 CsfStartMode = CSF_START_MODE_FIXED_PART;     /* for Start/Stop of DECT */
uint8 XDATA fmid[2];                                // Fixed Mac ID, equals 12 LSB of RFPI, aligned left

#if defined(SC14488) || defined(SC14480)
extern uint8 do_handover[MAX_SLOT_INDEX];
#endif

uint8 XDATA rfpi[5];

extern BIT bRepeaterConnected;
extern uint8 AudioConnectMode[6];
extern uint8 VCO_Cal;

extern uint8 NativeTestMode;
extern uint8 NativeTestCarrier;
extern uint8 NativeTestAddParam0;
extern uint8 NativeTestAddParam1;
extern uint8 NativeTestAddParam2;
extern uint8 NativeTestAddParam3;
extern uint8 alwaysEnableSequenceStage;

// For dummy bearer handling
uint8 XDATA bDummyBearerSlotIndex = 0x00;

#if defined(CODE_OVERLAY)
__no_init FpCcfDataType XDATA FpCcfData[PROJCFG_FP_CCF_INSTANCES] @ "SEG_DATA_OVERLAYABLE_FIXED";
#else
FpCcfDataType XDATA FpCcfData[PROJCFG_FP_CCF_INSTANCES];
#endif

// Paging communication buffers.
#if defined(CODE_OVERLAY)
__no_init PagingEntryType XDATA PagingMap[PAGING_BUFFER_SIZE] @ "SEG_DATA_OVERLAYABLE_FIXED";
#else
PagingEntryType XDATA PagingMap[PAGING_BUFFER_SIZE];
#endif
uint8 XDATA PagingInputPtr;
uint8 XDATA PagingOutputPtr;

#ifndef ANALYZER_MODE_FP_STRIPPED
// Long paging data.
#if defined(CODE_OVERLAY)
__no_init LongPageType XDATA LongPageBuffer @ "SEG_DATA_OVERLAYABLE_FIXED";
__no_init LongPageType XDATA BaseNamePageBuffer @ "SEG_DATA_OVERLAYABLE_FIXED";
#else
__no_init LongPageType XDATA LongPageBuffer;
__no_init LongPageType XDATA BaseNamePageBuffer;
#endif
#define LONG_PAGE_BUFFERS 5
#if defined(CODE_OVERLAY)
__no_init LongPageType XDATA LongPageQueue[LONG_PAGE_BUFFERS] @ "SEG_DATA_2_OVERLAYABLE_FIXED";
#else
__no_init LongPageType XDATA LongPageQueue[LONG_PAGE_BUFFERS];
#endif
uint8 XDATA LongPageQueueStart;
uint8 XDATA LongPageQueueEnd;
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

#if defined(CODE_OVERLAY)
__no_init FpCcfRepeaterDataType XDATA fpCcfRepeaterData[PROJCFG_FP_CCF_INSTANCES-1] @ "SEG_DATA_2_OVERLAYABLE_FIXED";
#else
FpCcfRepeaterDataType XDATA fpCcfRepeaterData[PROJCFG_FP_CCF_INSTANCES-1];
#endif

FpCcfRepeaterAccountType XDATA fpCcfRepeaterAccount[SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS];
uint8                    XDATA fpCcfRepeaterAccountMaintainedMask = 0;
uint8                    XDATA fpCcfRepeaterAccountActiveMask = 0;

/*--- uint16 *TestTxBuf; ---*/

#ifdef PROTOCOL_ESCAPE_PT
   uint8 fp_csf_bEscapePtArr[2];
#endif

// Rssi scanning stuff.
#ifdef PROTOCOL_ONE_SW
   uint8 XDATA fp_csf_bRssiFreq[6];
   uint8 XDATA fp_csf_bScanState[6];
   uint8 XDATA fp_csf_RssiValue[6];
   FreeChannelMapType XDATA fp_csf_FreeChannelMap[6];
#else
#if defined(CODE_OVERLAY)
__no_init uint8 XDATA fp_csf_bRssiFreq[MAX_SLOT_INDEX] @ "SEG_DATA_OVERLAYABLE_FIXED";
__no_init uint8 XDATA fp_csf_bScanState[MAX_SLOT_INDEX] @ "SEG_DATA_OVERLAYABLE_FIXED";
__no_init uint8 XDATA fp_csf_RssiValue[MAX_SLOT_INDEX] @ "SEG_DATA_OVERLAYABLE_FIXED";
__no_init FreeChannelMapType XDATA fp_csf_FreeChannelMap[MAX_SLOT_INDEX] @ "SEG_DATA_OVERLAYABLE_FIXED";
#else
   uint8 XDATA fp_csf_bRssiFreq[MAX_SLOT_INDEX];
   uint8 XDATA fp_csf_bScanState[MAX_SLOT_INDEX];
   uint8 XDATA fp_csf_RssiValue[MAX_SLOT_INDEX];
   FreeChannelMapType XDATA fp_csf_FreeChannelMap[MAX_SLOT_INDEX];
#endif
#endif

uint8 XDATA fp_csf_bRssiScanSlot;

uint8 XDATA bBroadcastChannelIndex;


// used for bug-fix of af ADPCM/DSP problem.
uint8 XDATA fFirstAudio = FALSE;

extern volatile uint16 radioPort2RegValue;

void ReleaseDsp(FpCcfDataType XDATA *FpCcfDataPtr);

uint8 NumberOfBits( uint16 mask) EXTRA_441_CODE_SEGMENT
{
    uint8 numberOfBits = 0;
    while ( mask)
    {
        if ( mask & 0x0001)
            numberOfBits++;
        mask >>= 1;
    }
    return numberOfBits;
}

void FpCcfClearPcmSlot (FpMacIntStructType* FpSdPtr) EXTRA_441_CODE_SEGMENT
{
  FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE; 
  FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE; 
  VoicePcmSlots &= ~(1 << FpSdPtr->pcmSlotNumber);
  FpSdPtr->pcmSlotNumber   = 0; 
}

void FpCcfSendFpCapabilities (void) EXTRA_441_CODE_SEGMENT
{
  StubFpCapIndType *Mail;

  Mail = (StubFpCapIndType *)AllocateMailPacket (UI_TASK, 
    sizeof (StubFpCapIndType));
  Mail->Primitive = STUB_FP_CAP_IND;
  memcpy (Mail->FpCapabilities, &bFixedPartCap[3], 2);
  Mail->bDectStatus = ( CsfStartMode == CSF_START_MODE_FIXED_PART) ? DECT_STATUS_ON : DECT_STATUS_OFF;
  DeliverMail ((unsigned char *)Mail);
}


#if defined(PROTOCOL_RF_POWER_CONTROL)
   extern uint8 mmfp_bNumberOfEnrollment;
#endif


#ifdef PROTOCOL_RF_POWER_CONTROL
boolean fFullPower;
uint8 bNumberOfConversation;
boolean fDummyLowPower = FALSE;  // Used to set the power on the dummy to low, when the headset is in the craddle


extern void mmfp_GetNumberOfEnrollment(void);

uint8 bGetNumberOfConversations(void) EXTRA_441_CODE_SEGMENT
{
   uint8 i;
   uint8 bNumber = 0;

   for(i=0; i<PROJCFG_FP_CCF_INSTANCES; i++)
   {
      if(FpCcfData[i].State > STATE_CCF_UNUSED)
      {
         bNumber++;
      }
   }

   bNumberOfConversation = bNumber;

   return bNumber;
}

void CheckPowerLevel(void) EXTRA_441_CODE_SEGMENT
{
   uint8 i;

   if(bGetNumberOfConversations() < mmfp_bNumberOfEnrollment)
   {
      // Some PP's are locked to a conversation, or we have a dummy bearer.
      #ifdef PCCOMPILE
         printf("CheckPowerLevel, go to FULL power, %d %d\n", bGetNumberOfConversations(), mmfp_bNumberOfEnrollment);
      #endif

      if(fFullPower == FALSE)
      {
         // Set power level to max on all bearers.
         DisableInterrupt();
         for(i=0; i<MAX_SLOT_INDEX; i++)
         {
            build_fp_IncreaseRfPower(GET_SLOT_FROM_INDEX(i), 0xff);
         }
         EnableInterrupt();
      }

      fFullPower = TRUE;
   }
   else
   {
      // All enrolled PP's has a conversation.
      fFullPower = FALSE;

      #ifdef PCCOMPILE
         printf("CheckPowerLevel, go to LOW power, %d %d\n", bGetNumberOfConversations(), mmfp_bNumberOfEnrollment);
      #endif
   }
}
#endif

void FpCcfTaskInit(void) @ "LOWLEVELINIT_2"
{
   uint8 i;

   /* temperature sensor */ 
#if defined(SC14434)
   AD_CTRL_REG = ( 0x6 << 3 ) | ADC_START;
#elif defined(SC14480) || defined(SC14488)|| defined(SC14441)
   AD_CTRL_REG = ( 0x7 << 3 ) | ADC_START;
#else
#error "fp_csf.c: SC undefined"
#endif

    //   memset(fp_csf_bRssiScanState, 0xff, MAX_SLOT_INDEX);
   #ifdef PROTOCOL_AFH
      build_fp_InitAFH();
   #endif   
#ifdef USE_DECT_MONITOR
   fp_csf_monitor_init( );
#endif

   for(i=0; i<MAX_SLOT_INDEX; i++)
   {
//      fp_csf_FreeChannelMap[i].bChannelNo = GET_SLOT_FROM_INDEX(i);
      fp_csf_FreeChannelMap[i].bCarrier = 0x00;
      fp_csf_FreeChannelMap[i].bRssi = 0xff;
   }

   // Reset the paging data
   for(i=0; i<PAGING_BUFFER_SIZE; i++)
   {
      PagingMap[i].Attempts = 0;
   }

   PagingInputPtr = 0;
   PagingOutputPtr = 0;

#ifndef ANALYZER_MODE_FP_STRIPPED
   // Reset long page queue.
   memset(&LongPageQueue, 0, sizeof(LongPageQueue));
   LongPageBuffer.bNumberOfFragments = 0;
   BaseNamePageBuffer.bNumberOfFragments = 0;
   LongPageQueueStart = 0;
   LongPageQueueEnd = 0;
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

   #ifdef PROTOCOL_ESCAPE_PT
      fp_csf_bEscapePtArr[0] = 0x00;
      fp_csf_bEscapePtArr[1] = 0x00;
   #endif

   // Reset CCF data
   memset(FpCcfData, 0, sizeof(FpCcfDataType)*PROJCFG_FP_CCF_INSTANCES);

   for(i=0; i<PROJCFG_FP_CCF_INSTANCES; i++)
   {
      FpCcfData[i].bSlot = 0xff;
      FpCcfData[i].bCarrier = 0xff;
/*T*/
/*
      FpCcfData[i].bRxAudioBuffer = AUDIO_BUFFER_MUTE;
      FpCcfData[i].bTxAudioBuffer = AUDIO_BUFFER_MUTE;
*/
/*T*/
#ifdef USE_DECT_MONITOR
      FpCcfData[i].rssi_avg_rx = RSSI_INIT;
#endif
   }

//   EepromWrite( EEPROM_RFPI, 5, "\x00\x0C\xD0\xEE\x90"); // RTX ULE FP RFPI

   EepromRead( EEPROM_RFPI, 5, rfpi);

   // Calculate fmid
   {
      fmid[1] = (uint8) (rfpi[4]<<4);
      fmid[0] = (uint8) ((rfpi[4]>>4) | (rfpi[3]<<4));
   }

#if defined(CODE_OVERLAY)
   memset( FpSlotData, 0x0, sizeof( FpSlotData));
   memset( fpCcfRepeaterData, 0, sizeof( FpCcfRepeaterDataType) * ( PROJCFG_FP_CCF_INSTANCES - 1));
#endif
   memset( fpCcfRepeaterAccount, 0, sizeof( FpCcfRepeaterAccountType) * SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS);
   fpCcfRepeaterAccountMaintainedMask = 0;
   fpCcfRepeaterAccountActiveMask = 0;
   // Init XBC data
   for(i=0; i<MAX_SLOT_INDEX; i++)
   {
      memset(FpSlotData[i].FmidPmid, 0xff, 4);
      #ifdef PROTOCOL_ADVANCED_CONNECTIONS
         FpSlotData[i].bCfBufferIndex = 0xff;
      #endif
      FpCcfClearPcmSlot (&FpSlotData[i]);
      fp_xbc_XbcState[i] = xbc_state_IRC;
   }

   build_fp_StartBmc (DIP_START_MODE_START);

   // Make RSSI scanning before setting up the dummy.
   StartTimer(RSSI_SCAN_TIMER, T10_MS);
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
      if(TESTMODEFLAG)
      {
         StartTimer(DUMMY_BEARER_TIMER, T10_MS);
      }
      else
      {
#endif
         #ifdef PROTOCOL_FAST_DUMMY_SETUP
            StartTimer(DUMMY_BEARER_TIMER, T100_MS);
         #else
            StartTimer(DUMMY_BEARER_TIMER, 3*T1_SEC);
         #endif
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
      }
#endif

   #ifdef PROTOCOL_FEATURE_SETUP_ON_DUMMY
      bFixedPartCap[1] |= 0x08;
   #endif

   #ifdef PROTOCOL_PREAMBLE_DIVERSITY
      bFixedPartCap[0] |= 0x08;   // Enable extended fixed part capabilities.
   #endif

   #ifdef PROTOCOL_ADVANCED_CONNECTIONS
      bFixedPartCap[2] |= 0xa0;
   #endif

   memset(fp_csf_bRssiFreq, 0x00, MAX_SLOT_INDEX);
   memset(fp_csf_bScanState, 0xff, MAX_SLOT_INDEX);
   memset(fp_csf_RssiValue, 0xf0, MAX_SLOT_INDEX);

   // Start the RSSI scanning on a random frequency.
   fp_csf_bRssiFreq[1] |= ((uint8) ((rfpi[4]&0x38)>>3));

   #ifdef PROTOCOL_RF_POWER_CONTROL
      fFullPower = FALSE;
      mmfp_GetNumberOfEnrollment();
      CheckPowerLevel();
   #endif

#ifdef NO_EMISSION_MODE_FEATURE
    memset( &noEmissionSet, 0, sizeof( struct NoEmissionSet));
    noEmissionSet.operationFlags = NO_EMISSION_OPERATION_FLAG_INIT;
    noEmissionSet.state          = NO_EMISSION_STATE_IDLE;
#endif

// Repeater control.
#ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
  // Repeater alwayes enabled, i.e. the repeater doesn't send the
  // messages to turn off the encryption and to allow intercell handover.
  // Changed: we like encryption
  /*--- bFixedPartCap[3] &= ~0x04; ---*/
  /*--- bRepeaterConnected = 1; ---*/

  // remove advanced connection and Cf data.
#ifdef PROTOCOL_ADVANCED_CONNECTIONS
  bFixedPartCap[2] &= (uint8) ~0xA0;
#endif
#endif
#ifdef AVM_STUB_DEBUG
  StartTimer (STUB_ALIVE_TIMER, 3 * T1_SEC);
#endif
#ifdef SC14434
  SetClkDivDyn(0x11);
#endif
#if defined(CODE_OVERLAY)
}

void ResetTraceAndDataQueue(void) EXTRA_441_CODE_SEGMENT
{
#endif
#if !defined(AVM_PRODTEST)
    memset( &frameDataTraceSet, 0, sizeof( frameDataTraceSet));
    memset( &protectedDataQueue, 0, sizeof( protectedDataQueue));
#endif
}

void BearerRelease(uint8 bMcei, uint8 bSlot, uint16 line) EXTRA_441_CODE_SEGMENT
{
   uint8 bSlotIndex = (uint8) (GET_INDEX_FROM_SLOT(bSlot));

   if(FpSlotData[bSlotIndex].bCcfId == bMcei)
   {
      SET(FpSlotData[bSlotIndex].bCommandFlags, COMMAND_FLAGS_RELEASE_BEARER);
      /* no printf during disabled int */
#ifdef undef
      PRINTF( "MAC:RELEASE_BEARER, case 10, form Slot %u, fromSlotFlags %u, for Slot %u, forSlotFlags %u, called from fp_csf-line %u\n", 
              CurrentSlot, FpSlotData[GET_INDEX_FROM_SLOT( CurrentSlot)].bFlags, bSlot, FpSlotData[bSlotIndex].bFlags, line);  /* testing!!! */
#endif
   }
}

#ifdef MINIGAP_DATA
void ConnectData(uint8 bMcei, uint8 bDataChannel) EXTRA_441_CODE_SEGMENT
{
   FpCcfDataType XDATA *CcfDataPtr = &FpCcfData[bMcei];

   #ifdef PCCOMPILE
      PrintfInt("CCF: ConnectData %d %d\n", bMcei, bDataChannel);
   #endif

   DisableInterrupt();
   if ( CcfDataPtr->bSlot != 0xFF)
   {
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bSlot)].rxPayloadBuffer = AUDIO_BUFFER_DATA; 
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bSlot)].txPayloadBuffer = AUDIO_BUFFER_DATA; 
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bSlot)].pcmSlotNumber   = 0; 
   }
   if ( CcfDataPtr->bHandoverSlot != 0xFF)
   {
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bHandoverSlot)].rxPayloadBuffer = AUDIO_BUFFER_DATA; 
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bHandoverSlot)].txPayloadBuffer = AUDIO_BUFFER_DATA; 
        FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bHandoverSlot)].pcmSlotNumber   = 0; 
   }
   SET(FpSlotData[GET_INDEX_FROM_SLOT(CcfDataPtr->bSlot)].bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);

   EnableInterrupt();
}
#endif
    
uint8 newBufferIndexRoundRobin;

uint8 GetFreePayloadBuffer() EXTRA_441_CODE_SEGMENT
{
    uint8 bufferProbeCount;
    uint8 slotInstanceIndex; 
        
    for ( bufferProbeCount = 0; bufferProbeCount < 6; bufferProbeCount++)
    {
        // try an other payload buffer
        newBufferIndexRoundRobin++;
        if ( newBufferIndexRoundRobin > 6)
            newBufferIndexRoundRobin = 1;

        // discover other slots payload buffer usage
        slotInstanceIndex = 0;
        while ( ( /*( fp_xbc_XbcState[slotInstanceIndex] == xbc_state_IRC) 
               ||*/ ( ( FpSlotData[slotInstanceIndex].rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK) != newBufferIndexRoundRobin)) 
             && ( slotInstanceIndex < MAX_SLOT_INDEX))
            slotInstanceIndex++;
/*
        #ifdef NO_EMISSION_MODE_FEATURE
        // don't use buffer pair 4 and above in no emission wakeup phase!
        if ( ( noEmissionSet.state == NO_EMISSION_STATE_WAKEUP_TRANSMISSION) && ( newBufferIndexRoundRobin >= 4))
            slotInstanceIndex = 0;
        #endif
*/
        // payload buffer not in use of other slot
        if ( slotInstanceIndex == MAX_SLOT_INDEX)
            return newBufferIndexRoundRobin;
    }
    return 0;
}

uint8 AssignFreePayloadBuffer( uint8 bMcei) EXTRA_441_CODE_SEGMENT
{
    FpCcfDataType XDATA *CcfDataPtr           = &FpCcfData[bMcei];
    FpMacIntStructType  *localFpSdPtr         = ( CcfDataPtr->bSlot != 0xFF) ? &FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bSlot)] : 0;
    FpMacIntStructType  *localFpSdHandoverPtr = ( CcfDataPtr->bHandoverSlot != 0xFF) ? &FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bHandoverSlot)] : 0;
    uint8               freeBufferIndex;

//    uint8               bufferProbeCount;
//    uint8               slotInstanceIndex;

    // buffer not allready assigned ? 
    if ( localFpSdPtr && !( localFpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK))
    {
        freeBufferIndex = GetFreePayloadBuffer();
        if ( freeBufferIndex)
        {
            localFpSdPtr->txPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
            localFpSdPtr->txPayloadBuffer |= freeBufferIndex;
            localFpSdPtr->rxPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
            localFpSdPtr->rxPayloadBuffer |= freeBufferIndex;
            if ( localFpSdHandoverPtr)
            {
                localFpSdHandoverPtr->txPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                localFpSdHandoverPtr->txPayloadBuffer |= freeBufferIndex;
                localFpSdHandoverPtr->rxPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                localFpSdHandoverPtr->rxPayloadBuffer |= freeBufferIndex;
            }
            return 0; // OK
        }


/*
        for ( bufferProbeCount = 0; bufferProbeCount < 6; bufferProbeCount++)
        {
            // try an other payload buffer
            newBufferIndexRoundRobin++;
            if ( newBufferIndexRoundRobin > 6)
                newBufferIndexRoundRobin = 1;

            // discover other slots payload buffer usage
            slotInstanceIndex = 0;
            while ( ( ( fp_xbc_XbcState[slotInstanceIndex] == xbc_state_IRC) 
                   || ( ( FpSlotData[slotInstanceIndex].rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK) != newBufferIndexRoundRobin)) 
                 && ( slotInstanceIndex < MAX_SLOT_INDEX))
                slotInstanceIndex++;

            #ifdef NO_EMISSION_MODE_FEATURE
            // don't use buffer pair 4 and above in no emission wakeup phase!
            if ( ( noEmissionSet.state == NO_EMISSION_STATE_WAKEUP_TRANSMISSION) && ( newBufferIndexRoundRobin >= 4))
                slotInstanceIndex = 0;
            #endif

            // payload buffer not in use of other slot
            if ( slotInstanceIndex == MAX_SLOT_INDEX)
            {
                localFpSdPtr->txPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                localFpSdPtr->txPayloadBuffer |= newBufferIndexRoundRobin;
                localFpSdPtr->rxPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                localFpSdPtr->rxPayloadBuffer |= newBufferIndexRoundRobin;
                if ( localFpSdHandoverPtr)
                {
                    localFpSdHandoverPtr->txPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                    localFpSdHandoverPtr->txPayloadBuffer |= newBufferIndexRoundRobin;
                    localFpSdHandoverPtr->rxPayloadBuffer &= AUDIO_BUFFER_ATTRIBUTE_MASK;
                    localFpSdHandoverPtr->rxPayloadBuffer |= newBufferIndexRoundRobin;
                }
                
//                PRINTF( "[%u] AssBuff new: %u\n", bMcei, newBufferIndexRoundRobin);

                return 0; // OK
            }
        }
*/                
//        PRINTF( "[%u] AssBuff no res\n", bMcei);

        return 2; // no buffer resource
    }
/*    
    if ( localFpSdPtr)
        PRINTF( "[%u] AssBuff keep: %u\n", bMcei, ( localFpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK));
    else
        PRINTF( "[%u] AssBuff no slot!\n", bMcei);
*/
    return 1; // old payload buffer allready assigned
}

void ConnectLine( uint8 bMcei, uint8 payloadBufferAttributes, uint8 pcmSlotNumber, uint8 macLayerMasterSlave) EXTRA_441_CODE_SEGMENT
{
    FpCcfDataType XDATA *CcfDataPtr           = &FpCcfData[bMcei];
    FpMacIntStructType  *localFpSdPtr         = ( CcfDataPtr->bSlot != 0xFF) ? &FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bSlot)] : 0;
    FpMacIntStructType  *localFpSdHandoverPtr = ( CcfDataPtr->bHandoverSlot != 0xFF) ? &FpSlotData[GET_INDEX_FROM_SLOT( CcfDataPtr->bHandoverSlot)] : 0;
    pcm_switch_mode_t   SwitchMode;

#ifdef STUB_DEBUG_CSF
    PRINTF ("[%u]ConnectLine, 0x%x\n",bMcei, payloadBufferAttributes);
#endif                       

    if ( localFpSdPtr)
    {
        DisableInterrupt();
        
        /* keine Beeinflussung des Mutings */
        localFpSdPtr->rxPayloadBuffer &= (AUDIO_BUFFER_MUTE | AUDIO_BUFFER_PCM_MASK);
        localFpSdPtr->rxPayloadBuffer |= payloadBufferAttributes; 
        /* keine Beeinflussung des Mutings */
        localFpSdPtr->txPayloadBuffer &= (AUDIO_BUFFER_MUTE | AUDIO_BUFFER_PCM_MASK);
        localFpSdPtr->txPayloadBuffer |= payloadBufferAttributes; 
        localFpSdPtr->pcmSlotNumber   = pcmSlotNumber; 
        if ( localFpSdHandoverPtr)
        {
            /* keine Beeinflussung des Mutings */
            localFpSdHandoverPtr->rxPayloadBuffer &= (AUDIO_BUFFER_MUTE | AUDIO_BUFFER_PCM_MASK);
            localFpSdHandoverPtr->rxPayloadBuffer |= payloadBufferAttributes;
            /* keine Beeinflussung des Mutings */
            localFpSdHandoverPtr->txPayloadBuffer &= (AUDIO_BUFFER_MUTE | AUDIO_BUFFER_PCM_MASK);
            localFpSdHandoverPtr->txPayloadBuffer |= payloadBufferAttributes; 
            localFpSdHandoverPtr->pcmSlotNumber   = pcmSlotNumber; 
        }

        if ( payloadBufferAttributes & AUDIO_BUFFER_WIDEBAND)
        {
            // catiq wideband
            if ( localFpSdPtr->bFlags & ( XBC_FLAGS_LONG_SLOT/* | XBC_FLAGS_LONG_SLOT_BACKUP*/)) 
            {
                SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                EnableInterrupt();
                SendMailP2( PROTOCOLMAPTASK, FP_MAC_CONNECT_AUDIO_ADPCM_IND, bMcei, payloadBufferAttributes | pcmSlotNumber);
// PRINTF( "a1 %x, %d, %d\n", ( payloadBufferAttributes | pcmSlotNumber), CcfDataPtr->bSlot, CcfDataPtr->bHandoverSlot);                
#ifdef STUB_DEBUG_CSF
                PRINTF ("ConnectLine, 1\n"); /* testing!!! */
#endif                       
            } 
            else 
            {
                /* switch bearer if the connection not already long slot (only if not MAC layer slave) */
                localFpSdPtr->bSentCnt = 0;
                SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO | ( macLayerMasterSlave ? 0 : COMMAND_FLAGS_LONG_SLOT));
                EnableInterrupt();
#ifdef STUB_DEBUG_CSF
                PRINTF ("ConnectLine, 2\n"); /* testing!!! */
#endif                       
            }
        } 
        else 
        {
            if ( localFpSdPtr->bFlags & ( XBC_FLAGS_LONG_SLOT/* | XBC_FLAGS_LONG_SLOT_BACKUP*/)) 
            {
                /* switch bearer if the connection is long slot (only if not MAC layer slave) */
                localFpSdPtr->bSentCnt = 0;
                /*--- localFpSdPtr->bMuteCnt = 2; ---*/
                SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO | ( macLayerMasterSlave ? 0 : COMMAND_FLAGS_FULL_SLOT));
                EnableInterrupt();
#ifdef STUB_DEBUG_CSF
                PRINTF ("ConnectLine, 3\n"); /* testing!!! */
#endif                       
            } 
            else 
            {
                SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                EnableInterrupt();
                SendMailP2( PROTOCOLMAPTASK, FP_MAC_CONNECT_AUDIO_ADPCM_IND, bMcei, payloadBufferAttributes | pcmSlotNumber);
// PRINTF( "a2 %x, %d, %d\n", ( payloadBufferAttributes | pcmSlotNumber), CcfDataPtr->bSlot, CcfDataPtr->bHandoverSlot);                
#ifdef STUB_DEBUG_CSF
                PRINTF ("ConnectLine, 4\n"); /* testing!!! */
#endif                       
            }
        }

        if (!(CcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE)) 
            SwitchMode = SWITCH_MUTE;
        else 
        {
            if ( payloadBufferAttributes & AUDIO_BUFFER_WIDEBAND) 
                SwitchMode = SWITCH_WIDEBAND;
            else 
                SwitchMode = SWITCH_ADPCM;
        }
        dsp_conn_switch( SwitchMode, 
                         pcmSlotNumber,
                         localFpSdPtr->rxPayloadBuffer,
                         localFpSdPtr->txPayloadBuffer);
    }
}

void ReleaseDsp(FpCcfDataType XDATA *FpCcfDataPtr) EXTRA_441_CODE_SEGMENT
{
    uint8 pcmSlotNumberToDiscDsp = 0;

    if ( FpCcfDataPtr->bSlot != 0xFF)
        pcmSlotNumberToDiscDsp = FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)].pcmSlotNumber;
        
     if ( !pcmSlotNumberToDiscDsp && ( FpCcfDataPtr->bHandoverSlot != 0xFF))
        pcmSlotNumberToDiscDsp = FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bHandoverSlot)].pcmSlotNumber;
        
    if ( pcmSlotNumberToDiscDsp)
        dsp_conn_switch( SWITCH_OFF, pcmSlotNumberToDiscDsp, 0, 0); 
}
  
/*
#if defined(SC14434)
void FpCsfBuildExtendedFormat (LongPageType *OutBuffer,
    uint16 Addr, uint8 Discriminator, uint8 len, 
    uint8 *InBuffer) @ "SEG_CODE_SHARED_MEM"
#else
void FpCsfBuildExtendedFormat (LongPageType *OutBuffer,
    uint16 Addr, uint8 Discriminator, uint8 len, 
    uint8 *InBuffer)EXTRA_CODE_SEGMENT
#endif
*/
void FpCsfBuildExtendedFormat( LongPageType *OutBuffer, uint16 Addr, uint8 Discriminator, uint8 len, uint8 *InBuffer) EXTRA_441_CODE_SEGMENT
{
  uint8 seg=0, pt_hdr;

  if (Discriminator) {
    /* first 36 bits of a long page, Multi-section, standard */
    OutBuffer->bData[0] = 0x50 | 0x0A;  /* the first 36 bits of a long page */
    pt_hdr = 0x40;    /* prepare MAC-hdr for next segments: long page */
  } else {
    /* Swissvoice Discriminator: handle all CLMS-FIXED parts as full page */
    /* Multi-section, alphanumeric */
    OutBuffer->bData[0] = 0x20 | 0x0E;
    pt_hdr = 0x20;    /* prepare MAC-hdr for next segments: full page (sv is not spec conform!) */
  }
  OutBuffer->bData[1] = (uint8) (Addr >> 8);
  OutBuffer->bData[2] = (uint8) (Addr & 0xff);
  OutBuffer->bData[3] = Discriminator;
  OutBuffer->bData[4] = (uint8) (len << 3);        // Bit length

  /* handle all middle parts of a long page */
  while(len >= 4) {
     OutBuffer->bData[5*(seg+1)] = (uint8) (pt_hdr | seg);
     memcpy (&OutBuffer->bData[5*(seg+1)+1], &InBuffer[seg*4], 4);
     len -= 4;
     seg++;
  }

  if (len) {
     /* last 36 bits of a long page */
     OutBuffer->bData[5*(seg+1)] = (uint8) (pt_hdr | seg);
     memcpy(&OutBuffer->bData[5*(seg+1)+1], &InBuffer[seg*4], len);
     memset(&OutBuffer->bData[5*(seg+1)+1+len], 0xff, 4 - len);
     seg++;
  }
  if (Discriminator) {    /* all non SwissVoice (see above) */
     /* signal: last 36 bits of a long page */
     OutBuffer->bData[5*(seg-1+1)] |= (uint8) 0x20;
  }
  /*--- PRINTF ("CLMS-Fixed: [%*B]", (seg+1) * 5, TmpBuffer.bData ); ---*/ /* testing!!! */

  /* should be last statement: signal in use */
  OutBuffer->bNumberOfFragments = seg+1;    
}

#ifdef CPU_8051
void FpCcfTask(void)
#else
void FpCcfTask( uint8 *MailPtr, uint16 MailLength) EXTRA_441_CODE_SEGMENT
#endif
{
   switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
   {
      case RFPI_REQ:
        {
          RfpiCfmType *Mail;

          Mail = (RfpiCfmType *)AllocateMailPacket (UI_TASK, 
            sizeof (RfpiCfmType));
          Mail->Primitive = RFPI_CFM;
          EepromRead(EEPROM_RFPI, 5, Mail->Rfpi);
          if (bRepeaterConnected) {
            Mail->Rfpi[4] |= 1;
          }
          DeliverMail ((unsigned char *)Mail);
          FpCcfSendFpCapabilities();
#ifdef HOST_XCRC_HANDLING
          /* verzoegertes Init der P0 Ports, die das Laden des FPGA stoeren 
              koennen (Problem bei 7270v1/v2) */
#if defined (SC14480) || defined (SC14488)
          /* nicht bei der 7390 */
          if (ee_id_mode & 0x02) {
#endif
            build_fp_init_xcrc ();
#if defined (SC14480) || defined (SC14488)
          }
#endif
#endif
        }
        break;

      case SET_RFPI_REQ :
        if ( MailLength >= sizeof( RfpiSetReqType))
        {
            switch ( ( ( RfpiSetReqType *)MailPtr)->rfpiType)
            {
                case RFPI_TYPE_REPEATER :
                    if ( ( ( RfpiSetReqType *)MailPtr)->rfpiInstance < 6)
                    { 
                        memcpy( fpCcfRepeaterAccount[( ( RfpiSetReqType *)MailPtr)->rfpiInstance].rfpi, ( ( RfpiSetReqType *)MailPtr)->rfpi, 5);
                        fpCcfRepeaterAccountMaintainedMask |= ( 1 << ( ( RfpiSetReqType *)MailPtr)->rfpiInstance);
                        if ( memcmp( fpCcfRepeaterAccount[( ( RfpiSetReqType *)MailPtr)->rfpiInstance].rfpi, "\x00\x00\x00\x00\x00", 5))
                            fpCcfRepeaterAccountActiveMask |= ( 1 << ( ( RfpiSetReqType *)MailPtr)->rfpiInstance);
                        else
                            fpCcfRepeaterAccountActiveMask &= ~( 1 << ( ( RfpiSetReqType *)MailPtr)->rfpiInstance);
                    }
                    break;
            }
        }
        break;

      case FP_MAC_START_STOP_REQ:

         /*--- RtxEaiPrintf ("FP_MAC_START_REQ, ignore\n"); ---*/   /* testing!!! */
         /*--- break; ---*/ /* testing */
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
         if ( MailLength >= 5)
         {         
#ifdef STUB_DEBUG_CSF_2
             PRINTF( "StartStop params: %u %x %x %x %x %x\n\r", 
                     MailLength, 
                     ( ( recDataType *)MailPtr)->bData[0], 
                     ( ( recDataType *)MailPtr)->bData[1], 
                     ( ( recDataType *)MailPtr)->bData[2],
                     ( ( recDataType *)MailPtr)->bData[3],
                     ( ( recDataType *)MailPtr)->bData[4]);
#endif // ifdef STUB_DEBUG_CSF_2

             NativeTestMode    = ( ( recDataType *)MailPtr)->bData[1]; 
             NativeTestCarrier = ( ( recDataType *)MailPtr)->bData[2];
             if ( MailLength >= 7)
             {
                 NativeTestAddParam0 = ( ( recDataType *)MailPtr)->bData[3];
                 NativeTestAddParam1 = ( ( recDataType *)MailPtr)->bData[4];
                 if ( MailLength >= 9)
                 {
                     NativeTestAddParam2 = ( ( recDataType *)MailPtr)->bData[5];
                     NativeTestAddParam3 = ( ( recDataType *)MailPtr)->bData[6];
                 }
                 else
                 {
                     NativeTestAddParam2 = 0x7F;
                     NativeTestAddParam3 = 0;
                 }
                 alwaysEnableSequenceStage = 0;
             }

             if ( NativeTestMode)
             {
                 DisableInterrupt();
                 memset( fp_xbc_XbcState, xbc_state_NATIVE_TESTSLOT, NUMBER_OF_SLOTS);
             }
         }
#endif
         if (((recDataType*) MailPtr)->bData[0] == 1) {
           if ( CsfStartMode == CSF_START_MODE_FIXED_PART) {
             RtxEaiPrintf ("FP_MAC_START_REQ, ignore, already started\n");
           } else {

#ifdef ANALYZER_MODE_FEATURE
             RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));

             // erase stored analyzed or repeated RFPI in driver
             newMail->Primitive          = RFPI_IND;
             newMail->rfpiType           = RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART;
             newMail->rfpiOperationFlags = RFPI_OPERATION_IND_FLAG_PROPAGATE;
             memcpy( newMail->rfpi, "\xFF\xFF\xFF\xFF\xFF", 5);
             newMail->rfpiInstance = 0;
             DeliverMail( ( uint8 *)newMail);
#endif

             CsfStartMode = CSF_START_MODE_FIXED_PART;
             memset( fp_xbc_XbcState, xbc_state_IRC, sizeof( fp_xbc_XbcState));
             RtxEaiPrintf ("FP_MAC_START_REQ\n");
             build_fp_StartBmc( DIP_START_MODE_RESTART);
             // Make RSSI scanning before setting up the dummy.
             StartTimer(RSSI_SCAN_TIMER, T10_MS);
  #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
             if(TESTMODEFLAG) {
                StartTimer(DUMMY_BEARER_TIMER, T10_MS);
             } else {
  #endif
  #ifdef PROTOCOL_FAST_DUMMY_SETUP
               StartTimer(DUMMY_BEARER_TIMER, T100_MS);
  #else
               StartTimer(DUMMY_BEARER_TIMER, 3*T1_SEC);
  #endif
  #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
             }
  #endif 

             FpCcfSendFpCapabilities();

#ifdef NO_EMISSION_MODE_FEATURE
            DisableInterrupt();
            switch ( noEmissionSet.state)
            {
                case NO_EMISSION_STATE_IDLE :
                    if ( ( noEmissionSet.operationFlags & ( NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE | NO_EMISSION_OPERATION_FLAG_INIT)) == ( NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE | NO_EMISSION_OPERATION_FLAG_INIT))
                    {
                        noEmissionSet.operationFlags &= ~NO_EMISSION_OPERATION_FLAG_INIT;
                        noEmissionSet.counter        = NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT;
                        noEmissionSet.state          = NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT;
                    }
                    break;
                
                case NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER :
                case NO_EMISSION_STATE_ACTIVE_SCAN :
                case NO_EMISSION_STATE_WAKEUP_REQUESTED :
                case NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM :
                case NO_EMISSION_STATE_WAKEUP_SLOTZERO :
                case NO_EMISSION_STATE_WAKEUP_TRANSMISSION :
#ifdef STUB_DEBUG_XBC
                    PRINTF( "start go wakeup c %d\n", BroadCastBearerCarrier);
#endif
                    noEmissionSet.counter = NO_EMISSION_WAKEUP_COUNT;
                    noEmissionSet.state   = NO_EMISSION_STATE_WAKEUP_REQUESTED;
                    break;
            }  
            EnableInterrupt();
#endif
           }
         } else {
#ifndef ANALYZER_MODE_FEATURE
           if ( CsfStartMode == CSF_START_MODE_FIXED_PART)
#endif
           {
#if defined(AVM_PRODTEST)
             RtxEaiPrintf ("FP_MAC_STOP_REQ, ignore stop for prodtest\n");
#else

#ifdef ANALYZER_MODE_FEATURE
            uint8 oldCsfStartMode = CsfStartMode; 

#ifdef STUB_DEBUG_CSF_2
            PRINTF("FP_MAC_START_STOP_REQ adv %d\n", ( ( recDataType *)MailPtr)->bData[0]);
#endif // ifdef STUB_DEBUG_CSF_2

            switch ( ( ( recDataType *)MailPtr)->bData[0])
            {
                case 2:
                    anaRepMode = SC_MAC_ANA_REP_MODE_REPEATER;
                    CsfStartMode = CSF_START_MODE_REPEATER;
                    break;

                case 3:
                    anaRepMode = SC_MAC_ANA_REP_MODE_ANALYZER;
                    CsfStartMode = CSF_START_MODE_ANALYZER;
                    break;

                case 0 :
                default : // all undefined start modes are "off"
                    CsfStartMode = CSF_START_MODE_OFF;
                    break;
            }
#endif
#ifndef ANALYZER_MODE_FEATURE
             CsfStartMode = CSF_START_MODE_OFF;
#endif

#ifdef ANALYZER_MODE_FEATURE
            if ( CsfStartMode != oldCsfStartMode)
#endif
            {
#if defined(DIP_DUMP) && defined(AVM_STUB_DEBUG)
                DipDumpOffset = 0;     /* testing!!! */
                RtxEaiPrintf ("FP_MAC_STOP_REQ\n");
#endif
                StopTimer(RSSI_SCAN_TIMER);
                StopTimer(DUMMY_BEARER_TIMER);
                build_fp_StopBmc();
                FpCcfSendFpCapabilities();
            }           
#endif
           } 
#ifndef ANALYZER_MODE_FEATURE
           else 
           {
             RtxEaiPrintf ("FP_MAC_STOP_REQ, ignore, already stopped\n");
           }
#endif
         }
         break;

#ifndef ANALYZER_MODE_FP_STRIPPED
      case FP_MAC_SET_REPEATER_MODE:
         fp_xbc_SetRepeaterMode (((recDataType*) MailPtr)->bData[0]);
         // recalculate fmid
         if (bRepeaterConnected) {
           fmid[1] |= 0x10;         /* unterstes Bit der RFPI */
           rfpi[4] |= 0x1;
         } else {
           fmid[1] &= ~0x10;
           rfpi[4] &= ~0x1;
         }
         break;

      case FP_MAC_SET_ECO_MODE :
         // ECO power level
         if ( ( ( ( recDataType *)MailPtr)->bData[0] & 0x7F) >= 2)
              radioPort2RegValue &= ~0x1000;
         else
              radioPort2RegValue |= 0x1000;
         build_fp_SetAllExtWireRadioData( 0x09, radioPort2RegValue);

#ifdef NO_EMISSION_MODE_FEATURE
        // ECO no emission
        DisableInterrupt();
        if ( ( ( recDataType *)MailPtr)->bData[0] & 0x80)
            noEmissionSet.operationFlags |= NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE;
        else
            noEmissionSet.operationFlags &= ~NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE;

/*T*/         
// noEmissionSet.operationFlags |= NO_EMISSION_CONFIGURATION_FLAG_NO_EMISSION_ENABLE;
/*T*/

        if ( ( noEmissionSet.operationFlags & ( NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE | NO_EMISSION_OPERATION_FLAG_INIT)) == ( NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE | NO_EMISSION_OPERATION_FLAG_INIT))
        {
            noEmissionSet.operationFlags &= ~NO_EMISSION_OPERATION_FLAG_INIT;
            noEmissionSet.counter        = NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT;
            noEmissionSet.state          = NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT;
        }
        EnableInterrupt();
#ifdef STUB_DEBUG_CSF
        PRINTF( "FP_MAC_SET_ECO_MODE 0x%x\n", ( ( recDataType *)MailPtr)->bData[0]);
#endif
#endif
         break;

      case FP_MAC_SET_CATIQ20_MODE :
         DisableInterrupt();
         if (((recDataType *)MailPtr)->bData[0])
         {
//              printf("CAT-iq 2.0 ON\n");
             bExtendedFixedPartCapPart2[3] |= 0x10;   //switch on bit 28 (a36 - HeaderByte)
         }
         else
         {
//              printf("CAT-iq 2.0 OFF\n");
             bExtendedFixedPartCapPart2[3] &= ~(0x10);  // swicth off bit 28 (bit 4/7 from Byte 3/4)
         }
         EnableInterrupt();
         break;
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

      case FP_MAC_FRAME_TRACE_DATA_REQ :
         frameDataTraceEnable = ( ( recDataType *)MailPtr)->bData[0];
         break;

#ifndef ANALYZER_MODE_FP_STRIPPED
      #ifdef PROTOCOL_SUSPEND_CONNECTION
      case FP_MAC_SUSPEND_CONNECTION_REQ:
         DisableInterrupt();
         SET(FpCcfData[((recDataType*) MailPtr)->bData[0]].bCcfFlags, CCF_FLAGS_SUSPEND_CONNECTION);
         EnableInterrupt();
         break;
      case FP_MAC_RESUME_CONNECTION_REQ:
         DisableInterrupt();
         CLR(FpCcfData[((recDataType*) MailPtr)->bData[0]].bCcfFlags, CCF_FLAGS_SUSPEND_CONNECTION);
         EnableInterrupt();
         break;
      #endif

      #ifdef PROTOCOL_RF_POWER_CONTROL
      case FP_HANDSET_ENROLLED:
      case FP_HANDSET_DISENROLLED:
         // New PP has been registrated or deregistrated, check the power level.
         // This is used in the EMU project, where handsets are enrolled and
         // disenrolled by writing to the eeprom.
         mmfp_GetNumberOfEnrollment();
         CheckPowerLevel();
         break;
      case HS_CRADLE_IND:
         fDummyLowPower = TRUE;
         DisableInterrupt();
         if((fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC) ||
            (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi))
         {
            build_fp_ReduceRfPower(BroadCastBearerSlot, 0xff);
         }
         EnableInterrupt();
         break;
      case HS_UNCRADLE_IND:
         fDummyLowPower = FALSE;
         DisableInterrupt();
         if((fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC) ||
            (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi))
         {
            build_fp_IncreaseRfPower(BroadCastBearerSlot, 0xff);
         }
         EnableInterrupt();
         break;
      #endif

      case FP_MNCL_UNITDATA_REQ:
         if ( CsfStartMode == CSF_START_MODE_FIXED_PART) {
            LongPageType TmpBuffer;

            FpCsfBuildExtendedFormat (&TmpBuffer,
                ((FpMnclUnitDataReqType*) MailPtr)->Addr,
                ((FpMnclUnitDataReqType*) MailPtr)->Discriminator,
                ((FpMnclUnitDataReqType*) MailPtr)->Length,
                ((FpMnclUnitDataReqType*) MailPtr)->Info);

            if (!LongPageBuffer.bNumberOfFragments && 
                !BaseNamePageBuffer.bNumberOfFragments) {
              memcpy(&LongPageBuffer, &TmpBuffer, sizeof(LongPageType));
            } else {
              memcpy(&(LongPageQueue[LongPageQueueStart]), &TmpBuffer, sizeof(LongPageType));
              if (LongPageQueueStart == (LONG_PAGE_BUFFERS-1)) { 
                 LongPageQueueStart = 0;
              } else {
                 LongPageQueueStart++;
              }
              if (LongPageQueueEnd == LongPageQueueStart) {
                 if (LongPageQueueEnd == (LONG_PAGE_BUFFERS-1)) { 
                    LongPageQueueEnd = 0;
                 } else {
                    LongPageQueueEnd++;
                 }
              }
            }
         }
         break;

      case FP_MULTIFRAME_SYNC_IND:
         LongPageBuffer.bNumberOfFragments = 0x00;
         if (BaseNamePageBuffer.bNumberOfFragments &&
             ((recDataType *)MailPtr)->bData[0]) {
            memcpy(&LongPageBuffer, &BaseNamePageBuffer, sizeof(LongPageType));
         } else if (LongPageQueueEnd == LongPageQueueStart) {
            memcpy(&LongPageBuffer, &(LongPageQueue[LongPageQueueEnd]), 
                sizeof(LongPageType));
            if (LongPageQueueEnd == (LONG_PAGE_BUFFERS-1)) { 
               LongPageQueueEnd = 0;
            } else {
               LongPageQueueEnd++;
            }
         }
         break;

      case FP_ALERT_BROADCAST_REQ:
         DisableInterrupt();
         if(PagingMap[PagingInputPtr].Attempts == 0) {
            #ifdef PCCOMPILE
               PrintfInt("FP_ALERT_BROADCAST_REQ paging, index %d\n", PagingInputPtr);
            #endif

            PagingMap[PagingInputPtr].bSduArr[0] = 1;     // W, LCE header, Ringing
            PagingMap[PagingInputPtr].bSduArr[1] = (uint8) ((((FpAlertBroadcastReq*) MailPtr)->RingPattern << 4) | 0x0F);  // Ring pattern | CBI High
            PagingMap[PagingInputPtr].bSduArr[2] = 0xFF;  // CBI low
            PagingMap[PagingInputPtr].Attempts = 3; // Number of paging attempts
            PagingInputPtr = fp_xbc_NextPagingIndex (PagingInputPtr);
         }
         EnableInterrupt();
         break;

      case FP_MAC_PAGE_REQ:
         DisableInterrupt();
         if(PagingMap[PagingInputPtr].Attempts == 0)
         {
            #ifdef PCCOMPILE
               PrintfInt("FP_MAC_PAGE_REQ paging, index %d\n", PagingInputPtr);
            #endif

            memcpy(PagingMap[PagingInputPtr].bSduArr, &((recDataType*) MailPtr)->bData[0], 3);
            PagingMap[PagingInputPtr].Attempts = 3; // Number of paging attempts
            PagingInputPtr = fp_xbc_NextPagingIndex (PagingInputPtr);
         }
         EnableInterrupt();
         break;

      case FP_MAC_SET_ENROLL_BIT:
#ifdef STUB_DEBUG_CSF
         PRINTF ("FP_MAC_SET_ENROLL_BIT\n");
#endif
         FpCsfBuildExtendedFormat (&BaseNamePageBuffer,
            0xCFFF,     /* Adr: Connectionless Group TPUI */
            0x01,       /* Protocol Discriminator: DECT InfoElement */
            MailLength-2, ((recDataType*) MailPtr)->bData);
         if (!LongPageBuffer.bNumberOfFragments) {
            memcpy(&LongPageBuffer, &BaseNamePageBuffer, sizeof(LongPageType));
         }   
         DisableInterrupt();
         bFixedPartCap[4] |= 0x08;
         EnableInterrupt();
         FpCcfSendFpCapabilities();
         break;

      case FP_MAC_CLEAR_ENROLL_BIT:
         RtxEaiPrintf ("FP_MAC_CLEAR_ENROLL_BIT\n");
         /* kein erneutes Aussenden des CATIQ 2.0 Basisstationsnamen */
         BaseNamePageBuffer.bNumberOfFragments = 0;
         DisableInterrupt();
         bFixedPartCap[4] &= ~0x08;
         EnableInterrupt();
         FpCcfSendFpCapabilities();
         break;

      case FP_MAC_DIP_DEBUG_CMD:
         switch (((recDataType*) MailPtr)->bData[0]) {
#if defined (AVM_STUB_DEBUG) && defined(DIP_DUMP)
           case 0:
             DipDumpOffset = 0x00; /* testing!!! */
#if defined(SC14488) || defined(SC14441)
             DipDumpInit (0x200, DipDumpOffset);
#else
             DipDumpInit (0x98, DipDumpOffset);
#endif
             break;

           case 1:
             DipDump (DIP_DUMP_PART_LENGTH, DipDumpOffset);
             DipDumpOffset += DIP_DUMP_PART_LENGTH;
             break;
#endif
#if defined(SC14488) || defined (SC14480)
           case 2:
             {
               extern uint8 RunModCalOnce;

#ifdef STUB_DEBUG_CSF
               build_fp_PrintModData(); 
               PRINTF ("ModCal before 0x%x slots, recal now\n", ( uint16)( w32MultiFrameAndFrameNo & MODCAL_TIMEOUT_BIT_PATTERN));
#endif
               RunModCalOnce = 1;
             }
             break;
#ifdef STUB_DEBUG_CSF
           case 3:
             {
               uint16 tmp1, tmp2;

               tmp1 = DIP_PC_REG;
               tmp2 = DIP_SLOT_NUMBER_REG;
               PRINTF ("DIP_PC: 0x%x, DIP_SLOT: 0x%x\n",
                   tmp1, tmp2);
             }
             break;
           case 4:
             {
               extern uint8 MacInt;

               PRINTF ("Ints: mac_int: 0x%x, DIP_STATUS: 0x%x\n",
                 MacInt, DIP_STATUS_REG);
             }
             break;
#endif
#endif
#ifdef MAC_TRACE
           case 5:
             {
               unsigned char i;

#ifdef STUB_DEBUG_CSF
               for (i = MacTraceStartIndex; 
                   (i < MacTraceStartIndex + MAC_TRACE_OFFSET) &&
                   (i < sizeof (RingMacTraceBuf) / sizeof (RingMacTraceBuf[0]));
                   i++) {
                 PRINTF ("McTrc %u %x %x [%*B] [%*B]\n",
                    (i << 8) | (RingMacTraceBuf[i].id & 0xff),
                    RingMacTraceBuf[i].slot,
                    RingMacTraceBuf[i].tx_rx_freq,
                    6, RingMacTraceBuf[i].a_field_rx,
                    6, RingMacTraceBuf[i].a_field_tx);
               }
#endif                       
               if (i == (sizeof (RingMacTraceBuf) / sizeof (RingMacTraceBuf[0]))) {
                 MacTraceStartIndex = 0;
               } else {
                 MacTraceStartIndex += MAC_TRACE_OFFSET;
               }
             }
             break;
#endif

#ifdef undef
           case 6:
             build_fp_print_slots ();
             break;
#endif
#if defined(SC14488) || defined(SC14480)
           case 7:
             PRINTF( "VoicePcmSlots: 0x%x\n", VoicePcmSlots);
             break;
#endif
#if defined(SC14488) || defined(SC14480)
           case 8:
             {
               uint8 bMcei = ((recDataType *)MailPtr)->bData[1];    /* Handgeraetenr oder 0 fuer alle */

               if (bMcei < PROJCFG_FP_CCF_INSTANCES) {
                 /* HG-spezifisch */
                 FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[bMcei];

                 if (FpCcfDataPtr->bSlot != 0xff) {
                   uint8 slotIndex = GET_INDEX_FROM_SLOT (FpCcfDataPtr->bSlot);

                   do_handover[slotIndex] = 20;
#ifdef STUB_DEBUG_CSF
                   PRINTF ("Do Handover, hg %u, slot %u\n", 
                       bMcei, FpCcfDataPtr->bSlot);        /* testing!!! */
#endif
                 } else {
#ifdef STUB_DEBUG_CSF
                   PRINTF ("Do Handover, hg %u not active\n", bMcei);
#endif
                 }
               } else {
                 /* auf allen Slots (die das im TBC und ADVANCED_ATTRIBUTES auswerten) Startwert setzen */
                 memset (do_handover, 20, sizeof (do_handover));
#ifdef STUB_DEBUG_CSF
                 PRINTF ("Do Handover, start on all slots\n");
#endif                       
               }
             }
             break;
#endif

#if defined(SC14488) || defined(SC14480)
           case 9:
             break;
#endif


#ifdef undef
           case 10:
             build_fp_ContinuousTransmit (0);
             break;
#endif
/*
           case 11:
             PRINTF("PCM_HW_INFO: P2_MOD_REG: %x\n", P2_MODE_REG);
             PRINTF("PCM_HW_INFO: P2_DIR_REG: %x\n", P2_DIR_REG);
             PRINTF("PCM_HW_INFO: PAD_CTRL_REG: %x\n", PAD_CTRL_REG);
             break;
*/

#if defined(SC14488) || defined(SC14480)
           case 12 :
             dsp_conn_states();
             break;

           case 13 :
             {
                uint8 bufferProbeCount;
        
                PRINTF( "shared buf");
                for ( bufferProbeCount = 0; bufferProbeCount < 6; bufferProbeCount++)
                    PRINTF( " %d: rx,%d tx,%d;",
                            ( FpSlotData[bufferProbeCount].rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK),
                            ( FpSlotData[bufferProbeCount].txPayloadBuffer & AUDIO_BUFFER_PCM_MASK));
                PRINTF( "\n");
             }
             break;
#endif            

           default:
#ifdef STUB_DEBUG_CSF
             PRINTF ("DIP Debug cmd not supported: [%*B]\n", 
               1, ((recDataType*) MailPtr)->bData );
#endif            
             break;
         }
         break;

      #ifdef PROTOCOL_ESCAPE_PT
      case FP_MAC_ESCAPE_PT_REQ:
         DisableInterrupt();
         fp_csf_bEscapePtArr[0] = (uint8) (((recDataType*) MailPtr)->bData[0]&0x0f);
         fp_csf_bEscapePtArr[1] = ((recDataType*) MailPtr)->bData[1];
         //bSendEscapePtCnt = 8;    // Send the escape information in the next 8 frames.
         EnableInterrupt();
         break;
      #endif

      // Dummy bearer handling.
      case FP_RSSI_SCAN_IND:
         {
            uint8 bSlotIndex;
            uint8 carrier;

            bSlotIndex = GET_INDEX_FROM_SLOT(((recFpRssiScanIndType*) MailPtr)->bSlot);
            carrier = ((recFpRssiScanIndType*) MailPtr)->bCarrier; 
            if ((((recFpRssiScanIndType*) MailPtr)->bRssi <= fp_csf_FreeChannelMap[bSlotIndex].bRssi) ||
               ( carrier != fp_csf_FreeChannelMap[bSlotIndex].bCarrier))
            {
               {
                  fp_csf_FreeChannelMap[bSlotIndex].bRssi = ((recFpRssiScanIndType*) MailPtr)->bRssi;
                  fp_csf_FreeChannelMap[bSlotIndex].bCarrier = carrier;
               }
            }
         }
         break;

      case FP_BROADCAST_QUALITY_IND:
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
         if(TESTMODEFLAG)
         {
            // Don't change the dummy in testmode.
            return;
         }
#endif
         // ON no break.
      case TIMEOUT:
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
         if(TESTMODEFLAG)
         {
            DisableInterrupt();
            
            if ( NativeTestMode)
            {
                memset( fp_xbc_XbcState, xbc_state_NATIVE_TESTSLOT, NUMBER_OF_SLOTS);
            }
            else
            {
                #if defined(_FULL_BIT_RATE_)
                   bDummyBearerSlotIndex = 0x00;
                   FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                #elif defined(PROTOCOL_DOUBLE_SLOT)
                   bDummyBearerSlotIndex = 0x03;
                   FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                #else
                   bDummyBearerSlotIndex = 0x02;
                   FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                #endif
                fp_xbc_XbcState[bDummyBearerSlotIndex] = xbc_state_REQUEST_DBC;
                fp_csf_RssiValue[bDummyBearerSlotIndex] = 0xf0;
            /* testing!!! */
                /*--- fp_xbc_XbcState[bDummyBearerSlotIndex+1] = xbc_state_REQUEST_DBC; ---*/
                /*--- fp_csf_RssiValue[bDummyBearerSlotIndex+1] = 0xf0; ---*/
                /*--- FpSlotData[bDummyBearerSlotIndex+1].rfcarrier = 7; ---*/
            }

            EnableInterrupt();
         } else 
#endif
         if ( ( ( ( recDataType *)MailPtr)->PrimitiveIdentifier == FP_BROADCAST_QUALITY_IND)
           || ( fp_xbc_bNumberOfBearers == 0))
         {
            uint8 bAverageRssiValue;

            bDummyBearerSlotIndex++;
            if (bDummyBearerSlotIndex >= MAX_SLOT_INDEX) {
               bDummyBearerSlotIndex -= (uint8) MAX_SLOT_INDEX;
            }

            // Get average value of the fp_csf_freechannelmap. Wee only accept
            // the channel to be used for dummy bearer, if the rssi
            // channel is no more than LMRSSIMARGIN above the average
            // value of all the rssi values in the free channel map.
            {
              uint16 Tmp = 0;
              uint8 i;

              for(i=0; i<MAX_SLOT_INDEX; i++) {
                Tmp += fp_csf_FreeChannelMap[i].bRssi;
              }
              bAverageRssiValue = (uint8) (Tmp/MAX_SLOT_INDEX);
            }

            DisableInterrupt();
            
            if ( ( fp_xbc_XbcState[bDummyBearerSlotIndex] == xbc_state_IRC) 
             &&  ( fp_csf_FreeChannelMap[bDummyBearerSlotIndex].bRssi <= (bAverageRssiValue + LMRSSIMARGIN)) 
             &&  ( ( ( ( recDataType *)MailPtr)->PrimitiveIdentifier == FP_BROADCAST_QUALITY_IND)
                || ( fp_xbc_bNumberOfBearers == 0))
               )
            {
               fp_csf_RssiValue[bDummyBearerSlotIndex] = fp_csf_FreeChannelMap[bDummyBearerSlotIndex].bRssi;
#ifdef NO_EMISSION_MODE_FEATURE
               if ( noEmissionSet.state == NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT) 
                   FpSlotData[bDummyBearerSlotIndex].rfcarrier = ( ( noEmissionSet.counter - 1) / ( NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT / 10));
               else
#endif
                   FpSlotData[bDummyBearerSlotIndex].rfcarrier = fp_csf_FreeChannelMap[bDummyBearerSlotIndex].bCarrier;
               fp_xbc_XbcState[bDummyBearerSlotIndex] = xbc_state_REQUEST_DBC;
               EnableInterrupt();
               break;
            }
            else
            {
               EnableInterrupt();
               StartTimer(DUMMY_BEARER_TIMER, T10_MS);
            }
         }
         break;

      case FP_TIMEOUT_RSSI_SCAN:
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
         if(TESTMODEFLAG)
         {
            // Don't run RSSI scanning in testmode.
            break;
         }
#endif

         fp_csf_bRssiScanSlot++;
         if (fp_csf_bRssiScanSlot >= MAX_SLOT_INDEX) {
           fp_csf_bRssiScanSlot -= (uint8) MAX_SLOT_INDEX;
         }

         DisableInterrupt();
         fp_csf_bScanState[fp_csf_bRssiScanSlot] = 0x00;
         EnableInterrupt();

         StartTimer(RSSI_SCAN_TIMER, 2*T100_MS);
         break;

#ifdef USE_DECT_MONITOR
      case MONITOR_DRV_STUB_CONN_STATUS_REQ:
         /*--- PRINTF ("TESTMODE: 0x%x: %x %x %x %x\n", ---*/
           /*--- TestTxBuf, *TestTxBuf, *(TestTxBuf+1), *(TestTxBuf+2), *(TestTxBuf+39)); ---*/ /* testing!!! */
         fp_csf_monitor_conn_status_cfm (
            ((monitor_drv_stub_conn_status_req_t * )MailPtr)->data.pp_id,
            ((monitor_drv_stub_conn_status_req_t * )MailPtr)->data.mode);
         break;

      case MONITOR_DRV_STUB_DECT_STATUS_REQ:
         fp_csf_monitor_dect_status_cfm( );
         break;
#endif
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

      default:
         {
            uint8               bMcei                 = ( ( ( ( recDataType *)MailPtr)->bData[0] < PROJCFG_FP_CCF_INSTANCES) ? ( ( recDataType *)MailPtr)->bData[0] : 0);
            FpCcfDataType XDATA *FpCcfDataPtr         = &FpCcfData[bMcei];
            uint8               slotIndex             = GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot);
            FpMacIntStructType  *localFpSdPtr         = &FpSlotData[slotIndex];
            FpMacIntStructType  *localFpSdHandoverPtr = &FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bHandoverSlot)];

            switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
            {
#ifndef ANALYZER_MODE_FP_STRIPPED
                case FP_TIMEOUT_HANDOVER_REQUESTED :
#ifdef STUB_DEBUG_CSF
                    PRINTF ("handover timeout %d %x\n", bMcei, localFpSdPtr->bFlags);
#endif
                    // inform higher layer
                    fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, bMcei, 
                                       ( localFpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE) ? 4 : 0, 3);
                    
                    // reset bfield protected data state postamble
                    CLR( localFpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);
                    break;

               // Connect audio primitives:
               #ifdef MINIGAP_DATA
               case FP_MAC_CONNECT_AUDIO_MINIGAP_DATA:
                  m_data_Init(((recDataType*) MailPtr)->bData[0]);
                  ConnectData(((recDataType*) MailPtr)->bData[0], ((recDataType*) MailPtr)->bData[1]);
                  break;
               #endif

               #ifdef USE_DECT_MONITOR
               case MONITOR_DRV_STUB_TESTMODE_REQ:
#ifdef STUB_DEBUG_CSF
                    PRINTF ("TESTMODE_REQ, mode %u, pcm_slot: 0x%x, pattern: 0x%x\n",
                      ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.mode,
                      ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.pcm_slot,
                      ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.pattern);
#endif                       
                    if (((monitor_drv_stub_testmode_req_t *)MailPtr)->data.mode) {
                      uint8 i, max_len;
                      uint16 *buf;
                      uint16 pattern = 
                          ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.pattern;
                      uint8 audio_mode =
                          ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.pcm_slot |
                          AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA;

                      DisableInterrupt();
                      if (FpCcfDataPtr->bSlot != 0xff) {
                        if (fp_xbc_is_long( slotIndex)) {
                          audio_mode |= AUDIO_BUFFER_WIDEBAND;
                        }
                      }           
                      EnableInterrupt();

                      /* neues Pattern immer aktualisieren */
                      FpCcfDataPtr->testmode_pattern = pattern;
                      localFpSdPtr->txPayloadBuffer = audio_mode;
                      localFpSdPtr->rxPayloadBuffer = audio_mode;
                      localFpSdPtr->pcmSlotNumber   = audio_mode & AUDIO_BUFFER_PCM_MASK;
                      dsp_conn_switch( ( audio_mode & AUDIO_BUFFER_WIDEBAND) ? SWITCH_RX_ONLY_WIDEBAND : SWITCH_RX_ONLY_ADPCM, 
                                       localFpSdPtr->pcmSlotNumber,
                                       localFpSdPtr->rxPayloadBuffer,
                                       localFpSdPtr->txPayloadBuffer); 
                      /* Testpattern schreiben */
                      max_len = (audio_mode & AUDIO_BUFFER_WIDEBAND) ? 40 : 20;
                      buf = (uint16 *)build_fp_GetDataTxAddress (audio_mode);
                   /*--- TestTxBuf = buf; ---*/
                      for (i=0; i<max_len; i++) {
                        *buf++ = pattern;
                      }
                      /*--- *TestTxBuf = pattern; ---*/ /* testing!!! */
                  /*--- PRINTF ("TESTMODF: 0x%x: %x %x %x %x\n", ---*/
                    /*--- TestTxBuf, pattern ---*/ /* *TestTxBuf */
                       /*--- , *(TestTxBuf+1), *(TestTxBuf+2), *(TestTxBuf+39)); ---*/ /* testing!!! */

                      if (!(FpCcfDataPtr->bCcfFlags & CCF_FLAGS_TESTMODE) &&
                          (FpCcfDataPtr->State > STATE_CCF_UNUSED)) {
                        /* Sendesignal einschalten */
                        FpCcfDataPtr->bCcfFlags |= CCF_FLAGS_UNMUTE;
                        DisableInterrupt();
                        SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                        EnableInterrupt();
                      }
                      SET(FpCcfDataPtr->bCcfFlags, CCF_FLAGS_TESTMODE);
                    } else if ((FpCcfDataPtr->bCcfFlags & CCF_FLAGS_TESTMODE) &&
                        (FpCcfDataPtr->State > STATE_CCF_UNUSED)) {
                      uint8 audio_mode =
                          ((monitor_drv_stub_testmode_req_t *)MailPtr)->data.pcm_slot | 
                        AUDIO_BUFFER_MUTE;

                      DisableInterrupt();
                      if (FpCcfDataPtr->bSlot != 0xff) {
                        if (fp_xbc_is_long( slotIndex)) {
                          audio_mode |= AUDIO_BUFFER_WIDEBAND;
                        }
                      }
                      EnableInterrupt();
                      localFpSdPtr->txPayloadBuffer = audio_mode;
                      localFpSdPtr->rxPayloadBuffer = audio_mode;
                      localFpSdPtr->pcmSlotNumber   = audio_mode & AUDIO_BUFFER_PCM_MASK;
                      dsp_conn_switch( SWITCH_MUTE, 
                                       localFpSdPtr->pcmSlotNumber,
                                       localFpSdPtr->rxPayloadBuffer,
                                       localFpSdPtr->txPayloadBuffer); 
                      DisableInterrupt();
                      FpCcfDataPtr->bCcfFlags &= ~CCF_FLAGS_UNMUTE;
                      SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                      EnableInterrupt();
                      CLR( FpCcfDataPtr->bCcfFlags, CCF_FLAGS_TESTMODE);
                    }
                    FpCcfDataPtr->bit_err = 0;
                    break;
                    #endif

               case FP_MAC_CONNECT_AUDIO_ADPCM_REQ:
/*
SendMailP4( PROTOCOLMAPTASK, 
            FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
            bMcei, 
            ( ( recDataType *)MailPtr)->bData[1], 
            ( ( recDataType *)MailPtr)->bData[2], 
            ( ( recDataType *)MailPtr)->bData[3]);
*/

                    if ( ( FpCcfDataPtr->State > STATE_CCF_UNUSED)
                      && ( fp_xbc_XbcState[slotIndex] == xbc_state_TBC))
                    {
//                        uint16 extendedPcmSlotMaskInUseOld = FpCcfDataPtr->extendedPcmSlotMaskInUse;
                        uint16 extendedPcmSlotMask         = 0;
                        uint8  extendedPcmServiceType      = 0;
                        uint8  bandwidthReqRequired        = 0;
                        uint8  macLayerMasterSlave         = 0;
                        uint8  pcmSlotNumber               = 0;
                        uint8  indexPcmSlotMask;
                        uint8  indexSlotInstance;

                        pcmSlotNumber = ( ( recDataType *)MailPtr)->bData[1];
                        if ( ( pcmSlotNumber & 0x0F) == 0x0F)
                            pcmSlotNumber &= ~0x0F;
                        if ( MailLength >= 6)
                            extendedPcmSlotMask = ( ( ( uint16)( ( recDataType *)MailPtr)->bData[3]) << 8) | ( ( uint16)( ( recDataType *)MailPtr)->bData[2]);
                        if ( MailLength >= 7)
                            macLayerMasterSlave = ( ( recDataType *)MailPtr)->bData[4];
                        if ( MailLength >= 8)
                            extendedPcmServiceType = ( ( recDataType *)MailPtr)->bData[5];

#ifdef STUB_DEBUG_CSF
PRINTF( "[%u]xxx l:%u ma:%x ms:%u n:%u t:%u %u %x\n", 
        ( ( recDataType *)MailPtr)->bData[0], 
        MailLength, 
        extendedPcmSlotMask,
        macLayerMasterSlave,
        pcmSlotNumber,
        extendedPcmServiceType,
        PCM_SLOT_GET_NUMBER_FROM_MASK( extendedPcmSlotMask),
        PCM_SLOT_GET_MASK_FROM_NUMBER( PCM_SLOT_GET_NUMBER_FROM_MASK( extendedPcmSlotMask)));
                        
if ( extendedPcmSlotMask || FpCcfDataPtr->extendedPcmSlotMask)
    PRINTF( "[%u] PCM-Mask new:%x old:%x num:%x\n", 
            ( ( recDataType *)MailPtr)->bData[0], 
            extendedPcmSlotMask,
            FpCcfDataPtr->extendedPcmSlotMask,
            pcmSlotNumber);
#endif                       
                        
                        DisableInterrupt();
                        // send the bandwidth req to the portable part if 
                        // - switch 1 slot to data only
                        // - switch 1 slot with data only back to audio
                        // - >1 slots and/or different to prev mask
                        // - and old or new serviceType > 1
                        if ( ( ( extendedPcmSlotMask 
                              && ( ( ( ( ( recDataType *)MailPtr)->bData[1] & AUDIO_BUFFER_DATA_BUFFER_MASK) == AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED)
                                || ( ( ( FpCcfDataPtr->extendedPcmSlotNumberAndAttributes & AUDIO_BUFFER_DATA_BUFFER_MASK) == AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED)
                                  && ( ( ( ( recDataType *)MailPtr)->bData[1] & AUDIO_BUFFER_DATA_BUFFER_MASK) != AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED))))
                            || ( ( ( NumberOfBits( extendedPcmSlotMask) > 1) || ( NumberOfBits( FpCcfDataPtr->extendedPcmSlotMask) > 1))
                              && ( NumberOfBits( extendedPcmSlotMask) != NumberOfBits( FpCcfDataPtr->extendedPcmSlotMask))))
                          && ( ( extendedPcmServiceType > DECT_PCM_SERVICE_CNTRL_DATA) || ( FpCcfDataPtr->extendedPcmServiceType > DECT_PCM_SERVICE_CNTRL_DATA)))
                            bandwidthReqRequired = 1;
                        EnableInterrupt();

                        // store the new slot number and attributes
                        FpCcfDataPtr->extendedPcmSlotNumberAndAttributes = ( ( recDataType *)MailPtr)->bData[1];

                        if ( extendedPcmSlotMask && !( PCM_SLOT_GET_MASK_FROM_NUMBER( pcmSlotNumber & AUDIO_BUFFER_DATA_BUFFER_MASK) & extendedPcmSlotMask))
                        {
                            // mask single slot number, but take attributes 
                            pcmSlotNumber &= ~AUDIO_BUFFER_DATA_BUFFER_MASK;

                            // is the old slot member of the new slot mask ?
                            if ( localFpSdPtr->usedPcmSlotMaskBit & extendedPcmSlotMask)
                            {
                                // take the same pcm slot as before
                                pcmSlotNumber |= PCM_SLOT_GET_NUMBER_FROM_MASK( localFpSdPtr->usedPcmSlotMaskBit);
                            }
                            else
                            {
                                // take a new pcm slot
                                pcmSlotNumber |= PCM_SLOT_GET_NUMBER_FROM_MASK( extendedPcmSlotMask);
                            }
                        }

// PRINTF( "[%u] Connect PCM slot number: %u\n", bMcei, pcmSlotNumber);
// break;
/*
ccc = ( ( recDataType *)MailPtr)->bData[1] & ~0x03;
if ( extendedPcmSlotMask & 0x0004)
    ccc |= 0x01;
if ( extendedPcmSlotMask & 0x0010)
    ccc |= 0x02;
if ( extendedPcmSlotMask & 0x0040)
    ccc |= 0x03;
if ( extendedPcmSlotMask & 0x0004)
    extendedPcmSlotMask |= 0x0050;
*/

                        // The conversation must be active before we connect the audio.
                        if ( pcmSlotNumber 
                          && ( ( pcmSlotNumber & AUDIO_BUFFER_DATA_BUFFER_MASK) != AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED)
                          /*&& !( localFpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT_BACKUP)*/)
                        {
                            AssignFreePayloadBuffer( bMcei);
                            /* Buffer initialisieren, weil UNMUTE schneller */
                            /* sein kann als Empfangsdaten zur Verfuegung stehen */
                            build_fp_MuteRxBuffer (
                                localFpSdPtr->rxPayloadBuffer,
                                pcmSlotNumber & AUDIO_BUFFER_PCM_MASK);
                            ConnectLine( bMcei, pcmSlotNumber & AUDIO_BUFFER_ATTRIBUTE_MASK, pcmSlotNumber & AUDIO_BUFFER_PCM_MASK, macLayerMasterSlave);
                            if (extendedPcmServiceType == DECT_PCM_SERVICE_AUDIO) {
                              VoicePcmSlots |= (1 << (localFpSdPtr->pcmSlotNumber));
                            } else {
                              VoicePcmSlots &= ~(1 << (localFpSdPtr->pcmSlotNumber));
                            }
                            fFirstAudio = TRUE;
                        }
                        else
                        {
                            dsp_conn_switch( SWITCH_OFF,  localFpSdPtr->pcmSlotNumber, localFpSdPtr->rxPayloadBuffer, localFpSdPtr->txPayloadBuffer);
                            FpCcfClearPcmSlot (localFpSdPtr);
                        }

                        DisableInterrupt();

                        // set the "inUse" Bits for the lead slot
                        if ( pcmSlotNumber & AUDIO_BUFFER_DATA_BUFFER_MASK)
                        {
                            localFpSdPtr->usedPcmSlotMaskBit = PCM_SLOT_GET_MASK_FROM_NUMBER( pcmSlotNumber & AUDIO_BUFFER_DATA_BUFFER_MASK);
                            FpCcfDataPtr->extendedPcmSlotMaskInUse |= localFpSdPtr->usedPcmSlotMaskBit;

#ifdef STUB_DEBUG_CSF
PRINTF( "s pcm inst %u, %x %x, %d %d\n", 
        GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot), 
        FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)].usedPcmSlotMaskBit, 
        localFpSdPtr->usedPcmSlotMaskBit,
        FpCcfDataPtr->bSlot,
        FpCcfDataPtr->bHandoverSlot);
#endif                       

                        }

                        for ( indexPcmSlotMask = 0; indexPcmSlotMask < 16; indexPcmSlotMask++)
                        {
                            // is this pcm slot in use, but not in the new pcm mask
                            if ( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & ( 0x0001 << indexPcmSlotMask))
                              && !( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & ( 0x0001 << indexPcmSlotMask)) & extendedPcmSlotMask))
                            {

#ifdef STUB_DEBUG_CSF
PRINTF( "c pcm bit %x\n",  ( FpCcfDataPtr->extendedPcmSlotMaskInUse & ( 0x0001 << indexPcmSlotMask)));
#endif                       

                                for ( indexSlotInstance = 0; indexSlotInstance < MAX_SLOT_INDEX; indexSlotInstance++) 
                                {
                                    // is this bearer using the pcm slot ?
                                    if ( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & ( 0x0001 << indexPcmSlotMask)) & FpSlotData[indexSlotInstance].usedPcmSlotMaskBit)
                                    {

#ifdef STUB_DEBUG_CSF
PRINTF( "c pcm index %u\n",  indexSlotInstance);
#endif                       

                                        // is this slot the lead slot ?
                                        if ( indexSlotInstance == GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot))
                                        {

#ifdef STUB_DEBUG_CSF
PRINTF( "c pcm ad hoc %u\n",  indexSlotInstance);
#endif                       

                                            // release the "inUse" Bits of the lead slot
                                            FpCcfDataPtr->extendedPcmSlotMaskInUse &= ~localFpSdPtr->usedPcmSlotMaskBit;
                                            localFpSdPtr->usedPcmSlotMaskBit = 0;
                                        }
                                        else
                                        {

#ifdef STUB_DEBUG_CSF
PRINTF( "c pcm rel %u\n",  indexSlotInstance);
#endif                       

                                            // release the bearer that is not the lead slot
                                            BearerRelease( bMcei, GET_SLOT_FROM_INDEX( indexSlotInstance), __LINE__);
                                        }
                                    }
                                }
                            }
                        }
                        
                        // store the new pcm mask and service type
                        FpCcfDataPtr->extendedPcmSlotMask    = extendedPcmSlotMask;
                        FpCcfDataPtr->extendedPcmServiceType = extendedPcmServiceType;
                            
                        if ( bandwidthReqRequired)
                        {
                            localFpSdPtr->bGeneralCounter = 0;
                            SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_BANDWIDTH_T_REQ);
                        }
                        EnableInterrupt();

                        /* send answer to upper layers always when requested from upper layer */
                        SendMailP4( PROTOCOLMAPTASK, 
                                    FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                                    bMcei, 
                                    pcmSlotNumber, 
                                    ( uint8)( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0x00FF),
                                    ( uint8)( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0xFF00) >> 8));
// PRINTF( "a3 %x\n", pcmSlotNumber);                
                    } 
                    else 
                    {
#ifdef STUB_DEBUG_CSF
                        PRINTF( "[%u]CONNECT_AUDIO_ADPCM_REQ, ill state %u\n",
                                bMcei, FpCcfDataPtr->State);
#endif                       
                        // inform the upper layers about the non-existing bearer
                        SendMailP4( PROTOCOLMAPTASK, 
                                    FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                                    bMcei, 
                                    0x0F, 0, 0);
// PRINTF( "a4 %x\n", 0);                
                    }
                    break;

               case FP_MAC_CONNECT_AUDIO_SILENCE:
                   if (FpCcfDataPtr->State > STATE_CCF_UNUSED) {
                       ReleaseDsp (FpCcfDataPtr);
                       if (FpCcfDataPtr->bSlot != 0xff) {
                           DisableInterrupt();
                           FpCcfClearPcmSlot (localFpSdPtr);
                           if (FpCcfDataPtr->bHandoverSlot != 0xff) {
                               FpCcfClearPcmSlot (localFpSdHandoverPtr);
                           }
                           SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                           EnableInterrupt();
                       }
                   }
                   break;

               case FP_MAC_MUTE_MODE:
                   if (FpCcfDataPtr->State > STATE_CCF_UNUSED) {
                     uint8 MuteMode, ChangeMode = 0;

                     MuteMode = ((recDataType*) MailPtr)->bData[1] & AUDIO_BUFFER_MUTE;
                     if (MuteMode) {
                       ChangeMode = FpCcfDataPtr->bCcfFlags & 
                           (CCF_FLAGS_MUTE_INITIALLY | CCF_FLAGS_UNMUTE);
                       FpCcfDataPtr->bCcfFlags &= ~CCF_FLAGS_UNMUTE;
                     } else {
                       ChangeMode = !(FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE);
                       FpCcfDataPtr->bCcfFlags |= CCF_FLAGS_UNMUTE;
                     }
                     FpCcfDataPtr->bCcfFlags &= ~CCF_FLAGS_MUTE_INITIALLY;
                     if (ChangeMode) {
                       pcm_switch_mode_t switch_mode;
                        if ( FpCcfDataPtr->bSlot != 0xFF)
                        {
                            if ( MuteMode) 
                            {
                                localFpSdPtr->txPayloadBuffer |= AUDIO_BUFFER_MUTE;
                            } 
                            else 
                            {
                                localFpSdPtr->txPayloadBuffer &= ~AUDIO_BUFFER_MUTE;
                            }
                            localFpSdPtr->rxPayloadBuffer = localFpSdPtr->txPayloadBuffer;
                           
                            // set dsp only if not in special-mode
                            if ( !( localFpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT_BACKUP))
                            {
                                if ( MuteMode) 
                                {
                                    switch_mode = SWITCH_MUTE;
                                } 
                                else 
                                {
                                    if ( localFpSdPtr->txPayloadBuffer & AUDIO_BUFFER_WIDEBAND) 
                                    {
                                        switch_mode = SWITCH_WIDEBAND;
                                    } 
                                    else 
                                    {
                                        switch_mode = SWITCH_ADPCM;
                                    }
                                }
                                dsp_conn_switch( switch_mode, 
                                                 localFpSdPtr->pcmSlotNumber,
                                                 localFpSdPtr->rxPayloadBuffer,
                                                 localFpSdPtr->txPayloadBuffer);
                            }
                        }
                       DisableInterrupt();
                       if (FpCcfDataPtr->bSlot != 0xff) {
                         if (AudioConnectMode[slotIndex] != AUDIO_BUFFER_MUTE) {
                           if (MuteMode) {
                             SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_MUTE);
                             CLR( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_UNMUTE);
                           } else {
                             CLR( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_MUTE);
                             SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_UNMUTE);
                           }
                         }
                       }
                       EnableInterrupt();
                     }
#ifdef STUB_DEBUG_CSF
                     if ( slotIndex == 0xff) {
                       PRINTF ("[%u]FP_MAC_MUTE_MODE, %u %u\n",
                           bMcei, MuteMode, ChangeMode);  /* testing!!! */
                     } else {
                       PRINTF ("[%u]FP_MAC_MUTE_MODE, %u, %u, 0x%x, 0x%x\n",
                           bMcei, MuteMode, ChangeMode, AudioConnectMode[slotIndex],
                           localFpSdPtr->bCommandFlags);  /* testing!!! */
                     }
#endif                       
                  }
                  break;

               case FP_MAC_DIS_REQ:
                  if(FpCcfDataPtr->State > STATE_CCF_UNUSED)
                  {
                     uint16 f_release = 0;
                     // Release the audio
                     ReleaseDsp(FpCcfDataPtr);

                     DisableInterrupt();
                     if(FpCcfDataPtr->bSlot != 0xff)
                     {
                        FpCcfClearPcmSlot (localFpSdPtr);
                        f_release = 1;
                        BearerRelease(bMcei, FpCcfDataPtr->bSlot, __LINE__);
                        FpCcfDataPtr->bSlot = 0xff;
                        FpCcfDataPtr->bCarrier = 0xff;
#ifdef USE_DECT_MONITOR
                        FpCcfDataPtr->rssi_avg_rx = RSSI_INIT;
#endif
                     }

                     if(FpCcfDataPtr->bHandoverSlot != 0xff)
                     {
                        FpCcfClearPcmSlot (localFpSdHandoverPtr);
                        BearerRelease(bMcei, FpCcfDataPtr->bHandoverSlot, __LINE__);
                        FpCcfDataPtr->bHandoverSlot    = 0xff;
                        FpCcfDataPtr->bHandoverCarrier = 0xff;
                     }

                     FpCcfDataPtr->State = STATE_CCF_UNUSED;
#ifdef USE_DECT_MONITOR
                     fp_csf_monitor_reset_conn_status (bMcei, 1);
#endif
                     FpCcfDataPtr->extendedPcmSlotMask                = 0;
                     FpCcfDataPtr->extendedPcmSlotMaskInUse           = 0; 
                     FpCcfDataPtr->extendedPcmSlotNumberAndAttributes = 0;
                     FpCcfDataPtr->extendedPcmServiceType             = 0;

                     EnableInterrupt();

                     if (f_release) {
                       SendMailP1(FP_DLC_LCE_TASK, FP_MAC_DIS_IND, bMcei);
                     }
                     #ifdef PROTOCOL_RF_POWER_CONTROL
                        CheckPowerLevel();
                     #endif

                     #ifdef PROTOCOL_SEND_NOTIFICATION_WHEN_CONNECTION_IS_CLOSED
                        SendMailP1(BASECTRL_TASK, FP_MAC_CONNECTION_CLOSED_IND, bMcei);
                     #endif
                  }
                  break;

               case FP_MAC_TX_MULTIPLE_SEGMENT_DATA_REQ:
                  if ( FpCcfDataPtr->State > STATE_CCF_UNUSED)
                  {
                    DisableInterrupt();
                    if ( FpCcfDataPtr->CData.txCsSegmentsPending < MAX_CS_SEGMENT_QUEUE_SIZE)
                    {
                        uint8 dataToQueueSize;

                        dataToQueueSize = ( ( FpMacTxMultipleSegmentDataReqType *)MailPtr)->dataLength;
                        if ( dataToQueueSize > ( ( MAX_CS_SEGMENT_QUEUE_SIZE - FpCcfDataPtr->CData.txCsSegmentsPending) * MAX_CS_SEGMENT_SIZE))
                        {
//                            PRINTF( "CS reduct %u %u\n", dataToQueueSize, FpCcfDataPtr->CData.txCsSegmentsPending); 
                            dataToQueueSize = ( MAX_CS_SEGMENT_QUEUE_SIZE - FpCcfDataPtr->CData.txCsSegmentsPending) * MAX_CS_SEGMENT_SIZE;
                        }

                        memcpy( &FpCcfDataPtr->CData.bCsSegment[FpCcfDataPtr->CData.txCsSegmentsPending*MAX_CS_SEGMENT_SIZE], 
                                ( ( FpMacTxMultipleSegmentDataReqType *)MailPtr)->dataBuffer, 
                                dataToQueueSize);
                        FpCcfDataPtr->CData.txCsSegmentsPending += ( dataToQueueSize / MAX_CS_SEGMENT_SIZE);
/*                        
                        PRINTF( "CS %u %u %x %d\n", 
                                dataToQueueSize, 
                                FpCcfDataPtr->CData.txCsSegmentsPending, 
                                ( ( FpMacTxMultipleSegmentDataReqType *)MailPtr)->dataBuffer[2], 
                                ( ( FpMacTxMultipleSegmentDataReqType *)MailPtr)->dataBuffer[( ( FpMacTxMultipleSegmentDataReqType *)MailPtr)->dataLength]); 
*/
                    }
/*
                    else
                        PRINTF( "CS ovl %u\n", FpCcfDataPtr->CData.txCsSegmentsPending); 
*/                   
                    // kick process if appropriate
                    if ( !FpCcfDataPtr->CData.txCsSegmentsInSendProgress)
                        SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                    EnableInterrupt();
                  }
                  break;

               case FP_MAC_CO_DATA_REQ:
                  #ifdef PCCOMPILE
                     LogComment("CCF FP_MAC_CO_DATA_REQ, bMcei %d, state %d, slot %d, %d\n", bMcei, FpCcfDataPtr->State, FpCcfDataPtr->bSlot, GET_INDEX_FROM_SLOT(FpCcfDataPtr->bSlot));
                  #endif
                  if ( FpCcfDataPtr->State > STATE_CCF_UNUSED)
                  {
                    DisableInterrupt();
                    if ( FpCcfDataPtr->CData.txCsSegmentsPending < MAX_CS_SEGMENT_QUEUE_SIZE)
                    {
                        memcpy( &FpCcfDataPtr->CData.bCsSegment[FpCcfDataPtr->CData.txCsSegmentsPending*MAX_CS_SEGMENT_SIZE], 
                                &( ( recDataType *)MailPtr)->bData[1], 
                                MAX_CS_SEGMENT_SIZE);
                        FpCcfDataPtr->CData.txCsSegmentsPending++;
                    }

                    // kick process if appropriate
                    if ( !FpCcfDataPtr->CData.txCsSegmentsInSendProgress)
                        SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                    EnableInterrupt();
                  }
                  break;

               #ifdef PROTOCOL_ADVANCED_CONNECTIONS
               case FP_MAC_CF_DATA_REQ:
                  if(FpCcfDataPtr->State > STATE_CCF_UNUSED)
                  {
                     FpCcfDataPtr->CData.CfData.bDataPtr = ((recFpMacCoDataCfReqType*) MailPtr)->bDataPtr;
                     FpCcfDataPtr->CData.CfData.bNumberOfSegments = ((recFpMacCoDataCfReqType*) MailPtr)->bNumberOfSegments;

                     DisableInterrupt();
                     SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                     EnableInterrupt();
                  }
                  break;
               case FP_CF_DATA_SEGMENT_IND:
                  if((FpCcfDataPtr->bCcfFlags&CCF_FLAGS_CS_RX) == ((recFpCfDataSegmentIndType*) MailPtr)->bNr)
                  {
                     recDataType XDATA * XDATA NewMailPtr;

                     // Send data to DLC
                     NewMailPtr = (recDataType*) AllocateMailPacket(FP_DLC_LCE_TASK, (uint16) (sizeof(PrimitiveType) + 2 + ((recDataType*) MailPtr)->bData[3]*8));
                     NewMailPtr->PrimitiveIdentifier = FP_MAC_CO_DATA_IND;
                     NewMailPtr->bData[0] = bMcei;
                     NewMailPtr->bData[1] = ((recFpCfDataSegmentIndType*) MailPtr)->bNumberOfSegments;
                     memcpy(&NewMailPtr->bData[2], ((recFpCfDataSegmentIndType*) MailPtr)->bData, ((recFpCfDataSegmentIndType*) MailPtr)->bNumberOfSegments*8);
                     DeliverMail((uint8*) NewMailPtr);

                     // Toggle packet number.
                     FpCcfDataPtr->bCcfFlags ^= CCF_FLAGS_CS_RX;
                  }
                  break;
               #endif
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

               case FP_CS_DATA_SEGMENT_IND:

// PRINTF( "CSF: %d, %d, %d, %*B\n", bMcei, ( ( recFpCsDataSegmentIndType *)MailPtr)->bNr, ( MailLength - sizeof( recFpCsDataSegmentIndType)), 5, ( ( recFpCsDataSegmentIndType *)MailPtr)->bData);

                  #ifdef PCCOMPILE
                      LogComment("Flag %d %d, Mcei %d", FpCcfDataPtr->bCcfFlags&CCF_FLAGS_CS_RX, ((recFpCsDataSegmentIndType*) MailPtr)->bNr, bMcei);
                  #endif
                  if ( ( ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_CS_RX) == ( ( recFpCsDataSegmentIndType *)MailPtr)->bNr)
                    || ( ( ( recFpCsDataSegmentIndType *)MailPtr)->bNr == 0xFF)
#ifdef ANALYZER_MODE_FEATURE
//                    || ( MailLength > sizeof( recFpCsDataSegmentIndType))
#endif
                    )
                  {
                     recDataType XDATA * XDATA NewMailPtr;
                     uint8                     newMailLength = sizeof( PrimitiveType) + 7;

#ifdef ANALYZER_MODE_FEATURE
                     newMailLength += ( MailLength - sizeof( recFpCsDataSegmentIndType));
#endif
                     // Send data to DLC
                     NewMailPtr = ( recDataType *)AllocateMailPacket( FP_DLC_LCE_TASK, newMailLength);
                     NewMailPtr->PrimitiveIdentifier = FP_MAC_CO_DATA_IND;
                     NewMailPtr->bData[0] = bMcei;
                     NewMailPtr->bData[1] = 1;
                     memcpy( &NewMailPtr->bData[2], ( ( recFpCsDataSegmentIndType *)MailPtr)->bData, 5);
#ifdef ANALYZER_MODE_FEATURE
                     memcpy( &NewMailPtr->bData[7], &( ( recFpCsDataSegmentIndType *)MailPtr)->bData[5], ( MailLength - sizeof( recFpCsDataSegmentIndType)));
#endif
                     DeliverMail( ( uint8*)NewMailPtr);
                     
                     // Toggle packet number.
                     if ( ( ( recFpCsDataSegmentIndType *)MailPtr)->bNr != 0xFF)
                         FpCcfDataPtr->bCcfFlags ^= CCF_FLAGS_CS_RX;
                  }
/*
else
    PRINTF( "CSF %d X: %x %x, %*B\n", bMcei, ( ( recFpCsDataSegmentIndType *)MailPtr)->bNr, ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_CS_RX), 5, ( ( recFpCsDataSegmentIndType *)MailPtr)->bData);
*/    
                  break;

               case FP_MAC_ENC_KEY_REQ:
                  
                  // PRINTF("FP_MAC_ENC_KEY_REQ, bMcei: %u\n", bMcei);
/*                  
                  if ( ( FpCcfDataPtr->State > STATE_CCF_UNUSED)
#ifdef ANALYZER_MODE_FEATURE
                    || ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))  
#endif
                     )
*/
                  {
                      DisableInterrupt();
                      // If the key is loaded during handover, the key must be loaded
                      // to both slots.
                      if ( ( ( recDataType *)MailPtr)->bData[0] >= PROJCFG_FP_CCF_INSTANCES)
                      {
#ifdef STUB_DEBUG_CSF_2
                          PRINTF( "REPEATER-CRYPT len %d, inst %d, DCK %*B, RES %*B\n", 
                                  MailLength, 
                                  ( ( recDataType *)MailPtr)->bData[0], 
                                  8, &( ( recDataType *)MailPtr)->bData[1],
                                  4, &( ( recDataType *)MailPtr)->bData[9]);
#endif // ifdef STUB_DEBUG_CSF_2
                          
                          if ( ( ( recDataType *)MailPtr)->bData[0] == ( ( PROJCFG_FP_CCF_INSTANCES * 2) - 1))
                          {
#ifdef ANALYZER_MODE_FEATURE
                              memcpy( inboundBroadcastBearerControlSet.dckToFixedPart, &( ( recDataType *)MailPtr)->bData[1], 8);
                              if ( MailLength >= 15)
                                memcpy( inboundBroadcastBearerControlSet.resToFixedPart, &( ( recDataType *)MailPtr)->bData[9], 4);
#endif
                          }       
                          else
                          {
                              memcpy( fpCcfRepeaterAccount[( ( recDataType *)MailPtr)->bData[0] - PROJCFG_FP_CCF_INSTANCES].dckToRepeater, &( ( recDataType *)MailPtr)->bData[1], 8);
                              if ( MailLength >= 15)
                                    memcpy( fpCcfRepeaterAccount[( ( recDataType *)MailPtr)->bData[0] - PROJCFG_FP_CCF_INSTANCES].resToRepeater, &( ( recDataType *)MailPtr)->bData[9], 4);
                          }
                      }
                      else
                      {
                          uint8 i;

                          // PRINTF( "bMcei: %u", bMcei);
                        
                          for ( i=0; i < MAX_SLOT_INDEX; i++) 
                          {
                              // PRINTF( " %u:%u", i, FpSlotData[i].bCcfId);
#ifdef ANALYZER_MODE_FEATURE
                              // PRINTF( ":%u", macControlSet[i].hlAssistanceInstanceIndex);
#endif
                              if ( ( bMcei == FpSlotData[i].bCcfId)
#ifdef ANALYZER_MODE_FEATURE
                                || ( ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))  
                                  && ( ( bMcei == macControlSet[i].hlAssistanceInstanceIndex)
                                    || ( ( macControlSet[i].companionInstanceIndex != SC_MAC_INSTANCE_UNASSIGNED)
                                      && ( bMcei == FpSlotData[macControlSet[i].companionInstanceIndex].bCcfId))))
#endif
                                 )
                              {
                                  // PRINTF( " %u:%u\n", i, FpSlotData[i].bCcfId);
                                  
                                  build_fp_LoadEncryptionKey( i, &( ( recDataType *)MailPtr)->bData[1]);
                                  FpSlotData[i].bFlags |= XBC_FLAGS_ENCRYPTION_KEY_AVAILABLE;
                              }
                          }
                          // PRINTF( "\n");
                      }
                      EnableInterrupt();
                  }
                  break;
               
               case FP_MAC_AUTH_KEY_STREAM_REQ:
                  DisableInterrupt();
                  
                  if ( bMcei)
                      memcpy( fpCcfRepeaterData[bMcei-1].authKeyStream, &( ( recDataType *)MailPtr)->bData[1], UAK_LEN);
                  
                  EnableInterrupt();
                  break;

#ifndef ANALYZER_MODE_FP_STRIPPED
#if !defined(AVM_PRODTEST)
               /* Platz schaffen fuer Produktionstestvariante */
               case FP_MAC_START_STOP_HIGHSPEED_DATA_REQ :

                  // PRINTF( "HS Data Start-Stop Req: %d\n", ( ( recDataType *)MailPtr)->bData[1]);
                  
                  DisableInterrupt();

                  if ( fp_xbc_XbcState[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)] == xbc_state_TBC)
                  {
                      // generally set! FpMacIntStructType *localFpSdPtr = &FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)];
                    
                      // acknowledge and cleanup old pending request first
                      if ( localFpSdPtr->bCommandFlags & ( COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ))
                      {
                          uint8 oldMode = 0;
                          
                          if ( localFpSdPtr->bCommandFlags & COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ)
                              oldMode = 1;
                          if ( localFpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                              oldMode += 4;
                          fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, localFpSdPtr->bCcfId, oldMode, 2);
                      }
                      CLR( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ 
                                                      | COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ
                                                      | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);

                      // create new request
                      localFpSdPtr->bGeneralCounter = 0;
                      switch ( ( ( recDataType *)MailPtr)->bData[1])
                      {
                          case 0 :
                          case 4 :
                              SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ);
                              if ( ( ( recDataType *)MailPtr)->bData[1] == 4)
                                  SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                              EnableInterrupt();
/*                              
                              // dsp buffer occupation on
                              pcm_switch_mode_t SwitchMode;
                              
                              if ( !( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE))
                                  SwitchMode = SWITCH_MUTE;
                              else 
                              {
                                  if (localFpSdPtr->txPayloadBuffer & AUDIO_BUFFER_WIDEBAND) 
                                      SwitchMode = SWITCH_WIDEBAND;
                                  else 
                                      SwitchMode = SWITCH_ADPCM;
                              }
                              dsp_conn_switch( SwitchMode, localFpSdPtr->pcmSlotNumber, localFpSdPtr->rxPayloadBuffer, localFpSdPtr->txPayloadBuffer);
*/                              
                              break;

                          case 1 :
                          case 5 :
                              // assign shared memory buffer pair if not allready assigned via upper layers
                              if ( !AssignFreePayloadBuffer( bMcei))
                              {
                                  // unmute if local assigned
                                  localFpSdPtr->txPayloadBuffer &= ~AUDIO_BUFFER_MUTE;
                                  localFpSdPtr->rxPayloadBuffer &= ~AUDIO_BUFFER_MUTE;
                              }
                              
                              SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ);
                              if ( ( ( recDataType *)MailPtr)->bData[1] == 5)
                                  SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                              EnableInterrupt();
                              
                              // dsp buffer occupatuion off
                              dsp_conn_switch( SWITCH_OFF,  localFpSdPtr->pcmSlotNumber, localFpSdPtr->rxPayloadBuffer, localFpSdPtr->txPayloadBuffer);
                              break;
                      }
                  }
                  else
                  {
                      EnableInterrupt();
                      // PRINTF( "HS Data Start-Stop; invalid TBC state\n");
                  }
                  break;
               
               case FP_MAC_START_STOP_HIGHSPEED_DATA_CFM :

                  // PRINTF( "HS Data Start-Stop Cfm: %d\n", ( ( recDataType *)MailPtr)->bData[1]);

                  switch ( ( ( recDataType *)MailPtr)->bData[1])
                  {
                      case 0 :
                      case 4 :
                          {
                              // dsp buffer occupation on
                              pcm_switch_mode_t SwitchMode;
                              
                              if ( !( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE))
                                  SwitchMode = SWITCH_MUTE;
                              else 
                              {
                                  if (localFpSdPtr->txPayloadBuffer & AUDIO_BUFFER_WIDEBAND) 
                                      SwitchMode = SWITCH_WIDEBAND;
                                  else 
                                      SwitchMode = SWITCH_ADPCM;
                              }
                              dsp_conn_switch( SwitchMode, localFpSdPtr->pcmSlotNumber, localFpSdPtr->rxPayloadBuffer, localFpSdPtr->txPayloadBuffer);
                          }       
                          break;
                  }
                  break;

               case FP_MAC_HIGHSPEED_DATA_REQ :
#ifdef undef
                  PRINTF ("MAC_HS_REQ, [%x], 0x%x, 0x%x\n",
                    ((FpMacHighSpeedDataReqType *)MailPtr)->Data[0], 
                    ((FpMacHighSpeedDataReqType *)MailPtr)->Data[38], 
                    ((FpMacHighSpeedDataReqType *)MailPtr)->Data[39]); /* testing!!! */
#endif
                  DisableInterrupt();
                  if ( fp_xbc_XbcState[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)] == xbc_state_TBC)
                  {
                      uint8 indexElement = ProtectedDataQueueGetFreeElement();
                      if ( indexElement != UNASSIGNED_PROTECTED_DATA_QUEUE_ELEMENT_INDEX)
                      {
                          protectedDataQueue[indexElement].inUse         = 1;
                          protectedDataQueue[indexElement].handsetNumber = ( ( FpMacHighSpeedDataReqType *)MailPtr)->bHandsetNo;
                          protectedDataQueue[indexElement].blockNumber   = ( ( FpMacHighSpeedDataReqType *)MailPtr)->BlockNr;
                          memcpy( protectedDataQueue[indexElement].dataBuffer, 
                            ((FpMacHighSpeedDataReqType *)MailPtr)->Data, 
                            MAC_UNPROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT);
                      }
                      else
                          fp_xbc_SendP1MailToUI( FP_MAC_HIGHSPEED_DATA_CFM, ( ( FpMacHighSpeedDataReqType *)MailPtr)->bHandsetNo);
                  }
                  else
                  {
                      fp_xbc_SendP1MailToUI( FP_MAC_HIGHSPEED_DATA_CFM, ( ( FpMacHighSpeedDataReqType *)MailPtr)->bHandsetNo);
/*
                      PRINTF("[%u]HS Data; ill state %u, %u\n",
                        bMcei,
                        fp_xbc_XbcState[GET_INDEX_FROM_SLOT(FpCcfDataPtr->bSlot)],
                        FpCcfDataPtr->bSlot);
*/
                  }
                  EnableInterrupt();
                  break;
#endif

               case FP_BEARER_RELEASE_IND:
                    { 
                        FpMacIntStructType *mailedFpSdPtr = &FpSlotData[GET_INDEX_FROM_SLOT( ( ( recFpBearerReleaseIndType *)MailPtr)->bSlot)];
               
                        switch(FpCcfDataPtr->State)
                        {
                           case STATE_CCF_ACTIVE:
                              {
                                  uint16 extendedPcmSlotMaskInUseOld = FpCcfDataPtr->extendedPcmSlotMaskInUse;

                                  if((((recFpBearerReleaseIndType*) MailPtr)->bSlot == FpCcfDataPtr->bSlot) &&
                                     (((recFpBearerReleaseIndType*) MailPtr)->bCarrier == FpCcfDataPtr->bCarrier))
                                  {
                                     // Normal bearer release.
                                     SendMailP1( FP_DLC_LCE_TASK, FP_MAC_DIS_IND, bMcei);
                                     ReleaseDsp( FpCcfDataPtr);

                                     FpCcfDataPtr->State = STATE_CCF_UNUSED;
#ifdef USE_DECT_MONITOR
                                     fp_csf_monitor_reset_conn_status (bMcei, 1);
#endif
                                     #ifdef PROTOCOL_RF_POWER_CONTROL
                                        CheckPowerLevel();
                                     #endif

                                     #ifdef PROTOCOL_SEND_NOTIFICATION_WHEN_CONNECTION_IS_CLOSED
                                        SendMailP1( BASECTRL_TASK, FP_MAC_CONNECTION_CLOSED_IND, bMcei);
                                     #endif

                                     SendMailP3( FP_DLC_LCE_TASK,
                                                 FP_MAC_TX_SEGMENT_QUEUE_STATE_IND, 
                                                 bMcei, 
                                                 MAX_CS_SEGMENT_QUEUE_SIZE,
                                                 FpCcfDataPtr->CData.txCsSegmentsPending);
                                     FpCcfDataPtr->CData.txCsSegmentsPending        = 0;
                                     FpCcfDataPtr->CData.txCsSegmentsInSendProgress = 0;
                                     FpCcfDataPtr->CData.txNs                       = 0;
                                     FpCcfDataPtr->CData.rxNr                       = 0;
                                     FpCcfDataPtr->CData.flags                      = CDATA_FLAGS_NONE;

                                     // disable all slot<->pcm relations
                                     FpCcfDataPtr->extendedPcmSlotMask                = 0;
                                     FpCcfDataPtr->extendedPcmSlotMaskInUse           = 0; 
                                     FpCcfDataPtr->extendedPcmSlotNumberAndAttributes = 0;
                                     FpCcfDataPtr->extendedPcmServiceType             = 0;
                  
                                  }
                                  else
                                  {
                                      // release used pcm slot bit from global pcm slot mask
                                      FpCcfDataPtr->extendedPcmSlotMaskInUse &= ~mailedFpSdPtr->usedPcmSlotMaskBit;
                                  }

                                  // notify upper layers
                                  if ( FpCcfDataPtr->extendedPcmSlotMaskInUse != extendedPcmSlotMaskInUseOld)
                                  {
                                      SendMailP4( PROTOCOLMAPTASK, 
                                                  FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                                                  bMcei, 
                                                  PCM_SLOT_GET_NUMBER_FROM_MASK( mailedFpSdPtr->usedPcmSlotMaskBit), 
                                                  ( uint8)( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0x00FF),
                                                  ( uint8)( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0xFF00) >> 8));
// PRINTF( "a5 %x\n", PCM_SLOT_GET_NUMBER_FROM_MASK( mailedFpSdPtr->usedPcmSlotMaskBit));                
                                  }

                                  // disable slot from buffers
                                  FpCcfClearPcmSlot (mailedFpSdPtr);
                                  mailedFpSdPtr->usedPcmSlotMaskBit = 0;
                              }
                              break;

                           case STATE_CCF_HANDOVER:
                              if((((recFpBearerReleaseIndType*) MailPtr)->bSlot == FpCcfDataPtr->bSlot) &&
                                 (((recFpBearerReleaseIndType*) MailPtr)->bCarrier == FpCcfDataPtr->bCarrier))
                              {
                                 // Release of the new channel, go back to the old channel.

                                 #ifdef PCCOMPILE
                                    LogComment("BEARER_RELEASE_IND, handover, release new channel");
                                 #endif

                                 // Connect the audio back to the old channel.
                                 // Release the audio on the new slot.
                                 DisableInterrupt();
                                 SET( localFpSdPtr->bFlags, XBC_FLAGS_MUTE_RX);
                                 SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                                 // Set the audio on the old slot
                                 SET( localFpSdHandoverPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                                 EnableInterrupt();

                                 // (re)take information from the new slot to the old slot
                                 localFpSdHandoverPtr->rxPayloadBuffer    = mailedFpSdPtr->rxPayloadBuffer; 
                                 localFpSdHandoverPtr->txPayloadBuffer    = mailedFpSdPtr->txPayloadBuffer; 
                                 localFpSdHandoverPtr->pcmSlotNumber      = mailedFpSdPtr->pcmSlotNumber; 
                                 localFpSdHandoverPtr->usedPcmSlotMaskBit = mailedFpSdPtr->usedPcmSlotMaskBit; 

                                 // go back to the old slot
                                 FpCcfDataPtr->bSlot    = FpCcfDataPtr->bHandoverSlot;
                                 FpCcfDataPtr->bCarrier = FpCcfDataPtr->bHandoverCarrier;
                              }
                              else if((((recFpBearerReleaseIndType*) MailPtr)->bSlot == FpCcfDataPtr->bHandoverSlot) &&
                                      (((recFpBearerReleaseIndType*) MailPtr)->bCarrier == FpCcfDataPtr->bHandoverCarrier))
                              {
                                 // Release of the old channel.

                                 #ifdef PCCOMPILE
                                    LogComment("BEARER_RELEASE_IND, handover, release old channel");
                                 #endif

                              }
                              else
                              {
                                  // Release message not belonging to handover procedure
                                  uint16 extendedPcmSlotMaskInUseOld = FpCcfDataPtr->extendedPcmSlotMaskInUse;
                                  
                                  // release used pcm slot bit from global pcm slot mask
                                  FpCcfDataPtr->extendedPcmSlotMaskInUse &= ~mailedFpSdPtr->usedPcmSlotMaskBit;
                                  if ( FpCcfDataPtr->extendedPcmSlotMaskInUse != extendedPcmSlotMaskInUseOld)
                                  {
                                      SendMailP4( PROTOCOLMAPTASK, 
                                                  FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                                                  bMcei, 
                                                  PCM_SLOT_GET_NUMBER_FROM_MASK( mailedFpSdPtr->usedPcmSlotMaskBit), 
                                                  ( uint8)( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0x00FF),
                                                  ( uint8)( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0xFF00) >> 8));
// PRINTF( "a6 %x\n", PCM_SLOT_GET_NUMBER_FROM_MASK( mailedFpSdPtr->usedPcmSlotMaskBit)); 
                                  }
                                  
                                  // disable slot from buffers
                                  mailedFpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE; 
                                  mailedFpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE; 
                                  mailedFpSdPtr->pcmSlotNumber   = 0; 
                                  mailedFpSdPtr->usedPcmSlotMaskBit = 0;
                                  break;
                              }

                              FpCcfDataPtr->State = STATE_CCF_ACTIVE;
                              FpCcfDataPtr->bHandoverSlot    = 0xff;
                              FpCcfDataPtr->bHandoverCarrier = 0xff;
                              FpCcfDataPtr->bQuality         = 0xff;
                              break;

                        }
                    }
                    break;

               #if defined (PROTOCOL_ADVANCED_CONNECTIONS)
               case FP_ADVANCED_BEARER_IND:
               #endif
               case FP_BASIC_BEARER_IND:
                  if(FpCcfDataPtr->State == STATE_CCF_UNUSED)
                  {
                     FpMacIntStructType *mailedFpSdPtr = &FpSlotData[GET_INDEX_FROM_SLOT( ( ( recFpBearerIndType *)MailPtr)->bSlot)];
                     uint8 bType = 0;

                     FpCcfDataPtr->bCcfFlags = 0;               // Clear all CCF flags.

                     // Audio handling, reset pointers.
                     mailedFpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE; 
                     mailedFpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE; 
                     mailedFpSdPtr->pcmSlotNumber = 0; 

                     FpCcfDataPtr->bHandoverSlot = 0xff;
                     FpCcfDataPtr->bHandoverCarrier = 0xff;

                     SET(FpCcfDataPtr->bCcfFlags, 
                        CCF_FLAGS_CS_RX |
                        CCF_FLAGS_CS_TX |
                        CCF_FLAGS_MUTE_INITIALLY);

                     #if defined (PROTOCOL_ADVANCED_CONNECTIONS)
                        if(((recFpBearerIndType*) MailPtr)->PrimitiveIdentifier == FP_ADVANCED_BEARER_IND)
                        {
                           bType = 1;
                        }
                     #endif

                     #ifdef PROTOCOL_DOUBLE_SLOT
                        bType = 0;
                     #endif

                     SendMailP2(FP_DLC_LCE_TASK, FP_MAC_CON_IND, bMcei, bType);
                     SendMailP3( FP_DLC_LCE_TASK,
                                 FP_MAC_TX_SEGMENT_QUEUE_STATE_IND, 
                                 bMcei, 
                                 MAX_CS_SEGMENT_QUEUE_SIZE,
                                 FpCcfDataPtr->CData.txCsSegmentsPending);
                     FpCcfDataPtr->CData.txCsSegmentsPending        = 0;
                     FpCcfDataPtr->CData.txCsSegmentsInSendProgress = 0;
                     FpCcfDataPtr->CData.txNs                       = 0;
                     FpCcfDataPtr->CData.rxNr                       = 0;
                     FpCcfDataPtr->CData.flags                      = CDATA_FLAGS_NONE;
                     SendMailP1(FP_DLC_LCE_TASK, FP_MAC_CO_DTR_IND, bMcei);

                     FpCcfDataPtr->bSlot = ((recFpBearerIndType*) MailPtr)->bSlot;
                     FpCcfDataPtr->bCarrier = ((recFpBearerIndType*) MailPtr)->bCarrier;
                     FpCcfDataPtr->State = STATE_CCF_ACTIVE;
                     #ifdef PROTOCOL_RF_POWER_CONTROL
                        CheckPowerLevel();
                     #endif

#ifdef STUB_DEBUG_CSF
                     PRINTF("[%u]FP_BASIC_BEARER_IND, Slot %d, freq %d\n", 
                         bMcei, FpCcfDataPtr->bSlot, FpCcfDataPtr->bCarrier);
#endif                       
                  }
                  else
                  {
                     // Release the channel.
                     DisableInterrupt();
                     BearerRelease(bMcei, ((recFpBearerIndType*) MailPtr)->bSlot, __LINE__);
                     EnableInterrupt();
                  }
                  break;
               
#ifdef MULTI_BEARER_FEATURE
               case FP_MULTI_BEARER_IND :
                  {
                      uint16 pcmSlotMaskUnused;
                      uint8  pcmSlotNumber;

                      pcmSlotMaskUnused = FpCcfDataPtr->extendedPcmSlotMask & ~FpCcfDataPtr->extendedPcmSlotMaskInUse;
                          
                      if ( !pcmSlotMaskUnused || ( FpCcfDataPtr->State != STATE_CCF_ACTIVE))
                      {
                         // Multi-Bearer not allowed in other states. release the bearer.
                         DisableInterrupt();
                         BearerRelease( bMcei, ( ( recFpBearerIndType *)MailPtr)->bSlot, __LINE__);
                         EnableInterrupt();
                      }
                      else
                      {
                          uint16 extendedPcmSlotMaskInUseOld = FpCcfDataPtr->extendedPcmSlotMaskInUse;
                          
                          pcmSlotNumber = ( FpCcfDataPtr->extendedPcmSlotNumberAndAttributes & ~AUDIO_BUFFER_DATA_BUFFER_MASK) | PCM_SLOT_GET_NUMBER_FROM_MASK( pcmSlotMaskUnused);
                          localFpSdPtr->usedPcmSlotMaskBit = PCM_SLOT_GET_MASK_FROM_NUMBER( pcmSlotNumber & AUDIO_BUFFER_DATA_BUFFER_MASK);
                          FpCcfDataPtr->extendedPcmSlotMaskInUse |= localFpSdPtr->usedPcmSlotMaskBit;
                          ConnectLine( bMcei, pcmSlotNumber & AUDIO_BUFFER_ATTRIBUTE_MASK, pcmSlotNumber & AUDIO_BUFFER_PCM_MASK, 0);

                          if ( FpCcfDataPtr->extendedPcmSlotMaskInUse != extendedPcmSlotMaskInUseOld)
                          { 
                              SendMailP4( PROTOCOLMAPTASK, 
                                          FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                                          bMcei, 
                                          pcmSlotNumber, 
                                          ( uint8)( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0x00FF),
                                          ( uint8)( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0xFF00) >> 8));
// PRINTF( "a7 %x\n", pcmSlotNumber); 
                          }

#ifdef STUB_DEBUG_CSF
                          PRINTF( "MAC MultiBearer Ind s:%u mu:%x p:%x \n", ( ( recFpBearerIndType *)MailPtr)->bSlot, pcmSlotMaskUnused, pcmSlotNumber);
#endif                       
                      }
                  }
                  break;
#endif
               case FP_BASIC_BEARER_HANDOVER_IND:
                  if(FpCcfDataPtr->State != STATE_CCF_ACTIVE)
                  {
                     // Bearer handover not allowed in these states. release the bearer.
                     DisableInterrupt();
                     BearerRelease(bMcei, ((recFpBearerIndType*) MailPtr)->bSlot, __LINE__);
                     EnableInterrupt();
                  }
                  else
                  {
                     FpMacIntStructType *mailedFpSdPtr = &FpSlotData[GET_INDEX_FROM_SLOT( ( ( recFpBearerIndType *)MailPtr)->bSlot)];
                     
                     // take information from the old slot to the new slot
                     fp_xbc_CopySlotConfiguration( GET_INDEX_FROM_SLOT( ( ( recFpBearerIndType *)MailPtr)->bSlot), GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot), FpCcfDataPtr);
                     SET( mailedFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);

#ifdef MULTI_BEARER_FEATURE
                     // set the old slot to "keep" if the new slot is symmetric multibearer
                     if ( ( mailedFpSdPtr->attributeConnectionType & MAC_CON_MASK) == MAC_CON_SYMMETRIC_MULTI_BEARER)
                     {
                         SET( localFpSdPtr->operationFlags, MAC_CONTROL_SET_OPERATION_FLAG_KEEP_HANDOVER_AS_ACTIVE);
                     }
#endif

                     // swap the channels, the new channel is the active channel for Cs etc.
                     FpCcfDataPtr->bHandoverSlot    = FpCcfDataPtr->bSlot;
                     FpCcfDataPtr->bHandoverCarrier = FpCcfDataPtr->bCarrier;
                     FpCcfDataPtr->bSlot            = ( ( recFpBearerIndType *)MailPtr)->bSlot;
                     FpCcfDataPtr->bCarrier         = ( ( recFpBearerIndType *)MailPtr)->bCarrier;
                           
                     FpCcfDataPtr->State = STATE_CCF_HANDOVER;

                     FpCcfDataPtr->bQuality = 0xff;
                  }
                  break;

               case FP_BEARER_QUALITY_IND:
                  /* PRINTF( "FP_BEARER_QUALITY_IND: 0x%x\n", ((recFpBearerQualityIndType*) MailPtr)->bQualitySum ); */
                  if(FpCcfDataPtr->State == STATE_CCF_HANDOVER)
                  {
                     if(FpCcfDataPtr->bQuality == 0xff)
                     {
                        // First quality measurament.
                        FpCcfDataPtr->bQuality = ((recFpBearerQualityIndType*) MailPtr)->bQualitySum;
                     }
                     else
                     {
                        uint8 bChQuality;     // New channel
                        uint8 bHoQuality;     // Old channel

                        if((((recFpBearerQualityIndType*) MailPtr)->bSlot == FpCcfDataPtr->bHandoverSlot) &&
                           (((recFpBearerQualityIndType*) MailPtr)->bCarrier == FpCcfDataPtr->bHandoverCarrier))
                        {
                           // Second mail is for the handover channel (original channel).
                           bChQuality = FpCcfDataPtr->bQuality;
                           bHoQuality = ((recFpBearerQualityIndType*) MailPtr)->bQualitySum;
                        }
                        else if((((recFpBearerQualityIndType*) MailPtr)->bSlot == FpCcfDataPtr->bSlot) &&
                                (((recFpBearerQualityIndType*) MailPtr)->bCarrier == FpCcfDataPtr->bCarrier))
                        {
                           bChQuality = ((recFpBearerQualityIndType*) MailPtr)->bQualitySum;
                           bHoQuality = FpCcfDataPtr->bQuality;
                        }
                        else
                        {
                           // Quality message not belongging to the connection.
                           break;
                        }

                        DisableInterrupt();
                        
                        FpCcfDataPtr->State = STATE_CCF_ACTIVE;

                        // The value 32 (8*4) is received if there is no errors.
                        // So we accept the new as better even if half the frames
                        // on the new bearer is has errors.
                        if ( ( bChQuality + 16) < bHoQuality)
                        {
                           // New channel is much worse than old channel,
                           // so release the new channel.

                           #ifdef PCCOMPILE
                              LogComment("FP_BEARER_QUALITY_IND, go back to old channel");
                           #endif
                     
                           // Connect the audio back to the old channel.
                           // Release the audio on the new slot.
                           SET( localFpSdPtr->bFlags, XBC_FLAGS_MUTE_RX);
                           SET( localFpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                           // Set the audio on the old slot
                           SET( localFpSdHandoverPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);

                           // (re)take information from the new slot to the old slot
                           localFpSdHandoverPtr->rxPayloadBuffer    = localFpSdPtr->rxPayloadBuffer; 
                           localFpSdHandoverPtr->txPayloadBuffer    = localFpSdPtr->txPayloadBuffer; 
                           localFpSdHandoverPtr->pcmSlotNumber      = localFpSdPtr->pcmSlotNumber; 
                           localFpSdHandoverPtr->usedPcmSlotMaskBit = localFpSdPtr->usedPcmSlotMaskBit;

                           // release new slot and go back to old slot
                           BearerRelease( bMcei, FpCcfDataPtr->bSlot, __LINE__);
                           FpCcfDataPtr->bSlot            = FpCcfDataPtr->bHandoverSlot;
                           FpCcfDataPtr->bCarrier         = FpCcfDataPtr->bHandoverCarrier;
                           FpCcfDataPtr->bHandoverSlot    = 0xff;
                           FpCcfDataPtr->bHandoverCarrier = 0xff;
                           FpCcfDataPtr->bQuality         = 0xff;
                           EnableInterrupt();
#ifdef STUB_DEBUG_CSF
                           PRINTF ("QUALITY_IND: reject handover, back to slot/carrier %u/%u\n",
                               FpCcfDataPtr->bSlot, FpCcfDataPtr->bCarrier);   /* testing!!! */
#endif
                        }
                        else
                        {
#ifdef MULTI_BEARER_FEATURE
                           // release old channel or notify the new channel to multibearer
                           if ( ( FpSlotData[GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot)].attributeConnectionType >> 6) == MAC_CON_SYMMETRIC_MULTI_BEARER)
                               SendMailP3( FP_CCF_TASK, FP_MULTI_BEARER_IND, bMcei, FpCcfDataPtr->bHandoverSlot, FpCcfDataPtr->bHandoverCarrier);
                           else
#endif
                           {
                               // release the old channel
                               BearerRelease(bMcei, FpCcfDataPtr->bHandoverSlot, __LINE__);
                    
                               if ( ( localFpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT)
                                 && ( !StopTimer( HANDOVER_REQUESTED_TIMER_0 + bMcei)))
                               {
#ifdef STUB_DEBUG_CSF
                                   PRINTF ("handover ack %d %x\n", bMcei, localFpSdPtr->bFlags);
#endif
                                   // inform higher layer
                                   fp_xbc_SendP3Mail( FP_CCF_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, bMcei, 
                                                      ( localFpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE) ? 4 : 0, 0);
                                   fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, bMcei, 
                                                      ( localFpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE) ? 4 : 0, 0);
                    
                                   // reset bfield protected data state postamble
                                   CLR( localFpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);
                               }
                           }
                           
                           FpCcfDataPtr->bHandoverSlot    = 0xff;
                           FpCcfDataPtr->bHandoverCarrier = 0xff;
                           FpCcfDataPtr->bQuality         = 0xff;
                           EnableInterrupt();
                        }
                     }
                  }
                  break;

                case FP_MAC_NO_EMISSION_REQ :
#ifdef NO_EMISSION_MODE_FEATURE
                    DisableInterrupt();
                    switch ( ( ( recDataType *)MailPtr)->bData[1])
                    {
                        case 0 : // invalidate handset
                            noEmissionSet.terminalCapabilityAdditionalOptionsNoEmissionBlockedMask &= ~( 0x01 << ( ( ( recDataType *)MailPtr)->bData[0] - 1));
                            break;
                      
                        case 1 : // terminal capability additional options
                            if ( ( ( recDataType *)MailPtr)->bData[2] & DECT_PP_CAPABILITIES_NO_EMISSION)
                                noEmissionSet.terminalCapabilityAdditionalOptionsNoEmissionBlockedMask &= ~( 0x01 << ( ( ( recDataType *)MailPtr)->bData[0] - 1));
                            else
                                noEmissionSet.terminalCapabilityAdditionalOptionsNoEmissionBlockedMask |= ( 0x01 << ( ( ( recDataType *)MailPtr)->bData[0] - 1));
                            break;
                    }

#ifdef STUB_DEBUG_CSF
                    PRINTF( "FP_NO_EMISSION_REQ 0x%x 0x%x 0x%x 0x%x\n", 
                            ( ( recDataType *)MailPtr)->bData[0], 
                            ( ( recDataType *)MailPtr)->bData[1], 
                            ( ( recDataType *)MailPtr)->bData[2], 
                            noEmissionSet.terminalCapabilityAdditionalOptionsNoEmissionBlockedMask);
#endif
                    EnableInterrupt();
#endif
                    break;

                case FP_MAC_RESYNC_AUDIO:
#ifdef STUB_DEBUG_CSF_2
                   PRINTF ("RESYNC_AUDIO\n");
#endif // ifdef STUB_DEBUG_CSF_2
                   DisableInterrupt();
                   if (FpCcfDataPtr->bSlot != 0xff) {
                     uint8 SlotIndex = GET_INDEX_FROM_SLOT (FpCcfDataPtr->bSlot);

#if defined(SC14434)
                     if (fp_xbc_is_long(SlotIndex)) {
#endif
                       SET(FpSlotData[SlotIndex].bCommandFlags, 
                           COMMAND_FLAGS_CONNECT_AUDIO);
#if defined(SC14434)
                     }
#endif
                   }
                   EnableInterrupt();
                   break;
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

#ifdef ANALYZER_MODE_FEATURE
                case FP_MAC_TRACE_CONTROL_REQ :
#ifdef STUB_DEBUG_CSF_2
                    PRINTF( "MAC trace control %*B\n", ( ( ( recDataType *)MailPtr)->bData[1] + 1), &( ( recDataType *)MailPtr)->bData[1]);
#endif // ifdef STUB_DEBUG_CSF_2
                
                    if ( ( ( recDataType *)MailPtr)->bData[1])
                    {
                        switch ( ( ( recDataType *)MailPtr)->bData[2])
                        {
                            case 0 :
                                // search for enrolling fixed part; clear rfpi
                            case 2 :
                                // search forever; clear rfpi
                                inboundBroadcastBearerControlSet.searchMode = ( ( recDataType *)MailPtr)->bData[2];
                                memset( inboundBroadcastBearerControlSet.rfpi, 0, 5);
                                inboundBroadcastBearerControlSet.capabilitiesValidFlags = 0;
                                inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                break;

                            case 1 :
                                if ( ( ( ( recDataType *)MailPtr)->bData[1] >= 7) && ( ( ( recDataType *)MailPtr)->bData[3] >= 5))
                                {
                                    // search for given rfpi or clear rfpi
                                    inboundBroadcastBearerControlSet.searchMode = ( ( recDataType *)MailPtr)->bData[2];
                                    memcpy( inboundBroadcastBearerControlSet.rfpi, &( ( recDataType *)MailPtr)->bData[4], 5);
                                    inboundBroadcastBearerControlSet.capabilitiesValidFlags = FIXED_PART_CAPABILITY_RFPI_VALID_ACCOUNTED | FIXED_PART_CAPABILITY_PERSISTENT_REGISTRATION;
                                    inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
                                }
                                break;

                            case 3 :
                                if ( ( ( ( recDataType *)MailPtr)->bData[1] >= ( sizeof( struct Protrace_DECT_MAC_Control_Content_Distortion) + 1)) 
                                  && ( ( ( recDataType *)MailPtr)->bData[3] >= ( sizeof( struct Protrace_DECT_MAC_Control_Content_Distortion) - 1)))
                                {
                                    struct Protrace_DECT_MAC_Control_Content_Distortion *contentDistortion = ( struct Protrace_DECT_MAC_Control_Content_Distortion *)&( ( recDataType *)MailPtr)->bData[3];
                                    uint8                                               indexDistortionSet;

                                    // distortion existing ?
                                    for ( indexDistortionSet = 0; indexDistortionSet < SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS; indexDistortionSet++)
                                    {
                                        if ( !memcmp(  distortionControlSet[indexDistortionSet].distortPMID, contentDistortion->distortionPMID, 3))
                                        {
                                            if ( !contentDistortion->distortionFlags)
                                                memset( &distortionControlSet[indexDistortionSet], 0, sizeof( struct SC_MAC_DistortionControlSet));
                                            else
                                                memcpy( distortionControlSet[indexDistortionSet].distortPMID, contentDistortion->distortionPMID, 11);
                                            break;
                                        }
                                    }
                                    
                                    // new distortion
                                    if ( indexDistortionSet == SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS)
                                        for ( indexDistortionSet = 0; indexDistortionSet < SC_MAC_NUMBER_OF_DISTORTION_CONTROL_SETS; indexDistortionSet++)
                                        {
                                            if ( !memcmp( distortionControlSet[indexDistortionSet].distortPMID, "\x00\x00\x00", 3))
                                            {
                                                memcpy( distortionControlSet[indexDistortionSet].distortPMID, contentDistortion->distortionPMID, 11);
                                                break;
                                            }
                                        }
                                }
                                break;
                        }
                    }
                    break;
#endif
            }
         }

   }
}

#ifdef USE_DECT_MONITOR

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void fp_csf_monitor_init( void ) @ "LOWLEVELINIT_2"
{
    int16 i;

    // PRINTF( "{fp_csf_monitor_init}\n" );

    AD_CTRL_REG |= ADC_START;
    while (( AD_CTRL_REG & ADC_START ))
        __no_operation( );
    ( void ) ADC_REG;
    AD_CTRL_REG |= ADC_START;

    for ( i=0; i<10; i++ )
    {
        monitor_carrier_interference[i].peak = 0;
        monitor_carrier_interference[i].hold_cnt = HOLD_CNT_RESET;
    }
    for (i=0; i<PROJCFG_FP_CCF_INSTANCES; i++) {
      fp_csf_monitor_reset_conn_status (i, 1);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void fp_csf_monitor_reset_conn_status (uint8 pp_id, uint8 new) EXTRA_434_AND_441_CODE_SEGMENT
{
  unsigned int i;

  if (new) {
    FpCcfData[pp_id].handover = 0;
    for (i=0; i<10; i++) {
      monitor_carrier_interference[i].peak = 0;
    }
    FpCcfData[pp_id].rssi_avg_rx = 0;
    FpCcfData[pp_id].abs_duration = 0;
  }
  FpCcfData[pp_id].a_crc_err = 0;
  FpCcfData[pp_id].x_crc_err = 0;
  FpCcfData[pp_id].z_crc_err = 0;
  FpCcfData[pp_id].q1_err = 0;
  FpCcfData[pp_id].q2_err = 0;
  FpCcfData[pp_id].slide_err = 0;
  FpCcfData[pp_id].sync_err = 0;
  FpCcfData[pp_id].rx_bframe = 0;
  FpCcfData[pp_id].rel_duration = 0;
  FpCcfData[pp_id].bit_err = 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void fp_csf_monitor_conn_status_cfm (uint8 pp_id, uint8 mode) EXTRA_434_AND_441_CODE_SEGMENT
{
  monitor_drv_stub_conn_status_cfm_t *p_mail; 
  uint8 rssi, i, slot_type;

  if (pp_id >= PROJCFG_FP_CCF_INSTANCES) {
#ifdef STUB_DEBUG_CSF
    PRINTF( "{conn_status_cfm} error: invalid id\n" );
#endif                       
    return ;
  }
#ifdef STUB_DEBUG_CSF
  // PRINTF ("{conn_status_cfm} %u, %u\n", pp_id, mode);
#endif                       
  p_mail = ( monitor_drv_stub_conn_status_cfm_t *)AllocateMailPacket( UI_TASK, sizeof (monitor_drv_stub_conn_status_cfm_t) + 40);
  p_mail->primitive        = MONITOR_DRV_STUB_CONN_STATUS_CFM;
  p_mail->data.pp_id       = pp_id;
  p_mail->data.slot        = FpCcfData[pp_id].bSlot;
  p_mail->data.carrier     = FpCcfData[pp_id].bCarrier;
  if (p_mail->data.slot != 0xff) {
    rssi= GET_REAL_RSSI( FpCcfData[pp_id].rssi_avg_rx );
  } else {
    rssi = 0xff;
  }
  for (i=0; i<10; i++) {
    /* design: fuer alle anderen den peak Wert vom Dummy Bearer Scan nutzen */
    p_mail->data.rssi[i] = monitor_carrier_interference[i].peak;
  }
  if ((p_mail->data.carrier < 10) && (FpCcfData[pp_id].State == STATE_CCF_ACTIVE)) {
    /* den Wert fuer die aktuelle Verbindung wie bisher berechnen und schreiben */
    p_mail->data.rssi[p_mail->data.carrier] = rssi;
  }
  p_mail->data.encryption = build_fp_is_encryption_active (FpCcfData[pp_id].bSlot);
  p_mail->data.mode = mode;
  if (FpCcfData[pp_id].bSlot == 0xff) {
    slot_type = MONITOR_SLOT_TYPE_UNUSED;
  } else if (fp_xbc_is_long (GET_INDEX_FROM_SLOT(FpCcfData[pp_id].bSlot))) {
    slot_type = MONITOR_SLOT_TYPE_LONG;
  } else {
    slot_type = MONITOR_SLOT_TYPE_FULL;
  }
  p_mail->data.slot_type = slot_type;
  /* lokal */
  p_mail->data.a_crc_err = FpCcfData[pp_id].a_crc_err;
  p_mail->data.x_crc_err = FpCcfData[pp_id].x_crc_err;
  p_mail->data.z_crc_err = FpCcfData[pp_id].z_crc_err;
  p_mail->data.q1_err = FpCcfData[pp_id].q1_err;
  p_mail->data.q2_err = FpCcfData[pp_id].q2_err;
  p_mail->data.slide_err = FpCcfData[pp_id].slide_err;
  p_mail->data.sync_err = FpCcfData[pp_id].sync_err;
  p_mail->data.rx_bframe = FpCcfData[pp_id].rx_bframe;
  p_mail->data.handover = FpCcfData[pp_id].handover;
  p_mail->data.rel_duration = FpCcfData[pp_id].rel_duration;
  p_mail->data.BER = FpCcfData[pp_id].bit_err;
  if (FpCcfData[pp_id].State == STATE_CCF_UNUSED) {
    p_mail->data.abs_duration = 0;  /* es kann sein, dass der Zaehler nach dem */
                                    /* Loeschen noch um 1 inkrementiert wird */
  } else {
    p_mail->data.abs_duration = FpCcfData[pp_id].abs_duration;
  }
  fp_csf_monitor_reset_conn_status (pp_id, 0);
  FpCcfData[pp_id].handover = 0;

#ifdef ULE_FEATURE
  memcpy( ( uint8 *)( p_mail + 1), FpCcfData[pp_id].lastUleData, 40);
#endif // ifdef ULE_FEATURE
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void fp_csf_monitor_dect_status_cfm( void ) EXTRA_434_AND_441_CODE_SEGMENT
{
    uint16 i;
    monitor_drv_stub_dect_status_cfm_t *p_mail; 

    p_mail = ( monitor_drv_stub_dect_status_cfm_t *) AllocateMailPacket ( UI_TASK, sizeof( monitor_drv_stub_dect_status_cfm_t ));
    p_mail->primitive                 = MONITOR_DRV_STUB_DECT_STATUS_CFM;
    p_mail->data.dummy_bearer_carrier = BroadCastBearerCarrier;
    p_mail->data.dummy_bearer_slot    = BroadCastBearerSlot;  
    for ( i=0; i<10; i++ )
        p_mail->data.interference[i] = monitor_carrier_interference[i].peak;
    p_mail->data.temp = fp_csf_monitor_get_temp( );
    
    // TX Abschwächung (0: max TX Level; 3: min TX Level)
    p_mail->data.eco_level = 0;
    if ( !( radioPort2RegValue & 0x1000))
        p_mail->data.eco_level += 2;
        
#ifdef NO_EMISSION_MODE_FEATURE
    DisableInterrupt();
    if ( ( noEmissionSet.state != NO_EMISSION_STATE_IDLE)
      && ( noEmissionSet.state != NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT))
        p_mail->data.eco_level |= 0x40;
    EnableInterrupt();
#endif
#if defined(AVM_STUB_DEBUG)
    // PRINTF( "{%s} %d %d %d\n", "fp_csf_monitor_dect_status", p_mail->data.dummy_bearer_carrier, p_mail->data.dummy_bearer_slot, p_mail->data.eco_level);
#endif
}
#endif /* USE_DECT_MONITOR */ 

#if defined (USE_DECT_MONITOR) || defined (CONFIG_AVM_POWERMETER)
/*-------------------------------------------------------------------------------------*\
 * input: ADC reg.value
 * return: degree Celsius
\*-------------------------------------------------------------------------------------*/
uint8 fp_csf_monitor_get_temp( void ) EXTRA_434_AND_441_CODE_SEGMENT
{
    uint8 *p_alpha;  /* temp. coefficent [-6.97 ... -9.02], normalized to 10 * ( -1 ) */ 
    int16 temp;
    uint16 register_val;

    temp = 0;
    while (( AD_CTRL_REG & ADC_START ) != 0 && temp < 0xff )
        temp++;
    if ( temp == 0xff )
    {   /* waited too long */ 
#ifdef STUB_DEBUG_CSF_2
        PRINTF( "{%s} %u %d\n", "fp_csf_monitor_get_temp", register_val, temp );
#endif // ifdef STUB_DEBUG_CSF_2
        return INVALID_TEMP;
    }
    register_val = ADC_REG;
    /* PRINTF( "{%s} %u %d\n", "fp_csf_monitor_get_temp", register_val, temp ); */
    AD_CTRL_REG |= ADC_START;

    if ( register_val > 2960 )
    {
#ifdef STUB_DEBUG_CSF
        PRINTF( "invalid temperatur \n" );
#endif                       
        return INVALID_TEMP;
    }
    p_alpha = EepromFindVal( EE_ID_TEMP_COEFF );
    if ( NULL == p_alpha )
    {
        // PRINTF(  "invalid eeprom value\n" );
        return INVALID_TEMP;
    }
    if ( p_alpha[2] < 70 || p_alpha[2] > 90 )
    {
        // PRINTF( "invalid temp. coeff.: %x\n", p_alpha[2] );
        return INVALID_TEMP;
    }

    temp = (( 2960 - register_val ) * 10 / p_alpha[2] ) - 273;
    if ( temp < 1 )
    {
#ifdef STUB_DEBUG_CSF_2
        PRINTF( "{%s} %d limited to 1\n", "fp_csf_monitor_get_temp", temp );
#endif // ifdef STUB_DEBUG_CSF_2
        temp = 1;
    }
    if ( temp > 55 )
    {
#ifdef STUB_DEBUG_CSF_2
        PRINTF( "{%s} %d limited to 55\n", "fp_csf_monitor_get_temp", temp );
#endif // ifdef STUB_DEBUG_CSF_2
        temp = 55;
    }
#if defined(AVM_STUB_DEBUG)
    /* PRINTF( "{%s} %d %u %d\n", "fp_csf_monitor_get_temp", p_alpha[2], register_val, temp ); */
#endif
    return ( uint8 ) temp; 
}
#endif

#ifdef CONFIG_AVM_POWERMETER
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void monitor_drv_stub_dect_temperature_ind( void ) EXTRA_434_AND_441_CODE_SEGMENT
{
    ApiFpTemperatureIndType *p_mail;
    uint8  temp; 

    temp = fp_csf_monitor_get_temp( );
    /* PRINTF( "{%s} %d\n", "monitor_drv_stub_dect_temperature_ind", temp ); */

    p_mail = ( ApiFpTemperatureIndType *) AllocateMailPacket ( UI_TASK, sizeof( ApiFpTemperatureIndType ));
    p_mail->PrimitiveIdentifier = API_TEMPERATURE_IND;
    p_mail->temperature         = temp;
    p_mail->keepPcmlinkActive   = 0;
#ifdef ANALYZER_MODE_FEATURE
    p_mail->keepPcmlinkActive   = 1;
#endif

#ifdef USE_DECT_MONITOR
    // send DECT status also cyclic to driver (if DECT is ON)
    if ( CsfStartMode == CSF_START_MODE_FIXED_PART)
        fp_csf_monitor_dect_status_cfm();
#endif
}
#endif

#ifdef ANALYZER_MODE_FEATURE
uint8 SC_IFC_StartInboundBroadcastBearerChannel()
{
    DisableInterrupt();
    
    if ( inboundBroadcastBearerControlSet.instanceIndex == 0xFF)
    {
        inboundBroadcastBearerControlSet.instanceIndex = 0;
        while ( ( inboundBroadcastBearerControlSet.instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS)
             && ( fp_xbc_XbcState[inboundBroadcastBearerControlSet.instanceIndex] != xbc_state_IRC))
            inboundBroadcastBearerControlSet.instanceIndex++;
        
        if ( inboundBroadcastBearerControlSet.instanceIndex < SC_MAC_NUMBER_OF_INSTANCE_SETS)
        {
            FpSlotData[inboundBroadcastBearerControlSet.instanceIndex].rfcarrier = 0;
            inboundBroadcastBearerControlSet.state = BROADCAST_BEARER_STATE_INBOUND_IDLE_UNLOCKED;
            fp_xbc_XbcState[inboundBroadcastBearerControlSet.instanceIndex] = xbc_state_INBOUND_BROADCAST_BEARER_CHANNEL;
        }
        else
            inboundBroadcastBearerControlSet.instanceIndex = 0xFF;
    }

    EnableInterrupt();

    return inboundBroadcastBearerControlSet.instanceIndex;
}
#endif

