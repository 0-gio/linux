/****************************************************************************
*  Program/file: FP_XBC.C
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
*  DESCRIPTION: XBC state machine.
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
$Date:   05 Jul 2006 12:04:42  $
$Revision:   1.57  $
$Modtime:   05 Jul 2006 12:04:02  $

*/

#if defined( SC14488)
    #define STUB_DEBUG_XBC
#elif defined( SC14441)
    // no debug for XBC module
#endif

#if !defined(AVM_PRODTEST)
#define STUB_TRACE_MAC_LAYER
#endif

#include <string.h>

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

// Kernel
#include <kernel.h>
#include <eeprom.h>

#include <rf_def_fp.h>
#include <fp_csf.h>
#include <fp_xbc.h>
#ifdef ANALYZER_MODE_FEATURE
    #include <uni_bld.h>
    #include <uni_xbc.h>
#endif
#include <prot_int_fp.h>
#if defined(LOG_MAC_A_FIELDS) || defined(LOG_MAC_BMC_STATUS)
#ifdef INFINEON_RF
   #include <modules\interfaces\rdbg\rdbg.h>
#else
   #include <modules\rdbg\rdbg.h>
#endif
#endif

#include <apiintf.h>

#ifdef MINIGAP_DATA
   #include <m_data.h>
#endif

#ifdef PROTOCOL_SYNCRONIZE_TIMER
   #include <iminigap.h>
#endif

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

#ifdef NO_EMISSION_MODE_FEATURE
struct NoEmissionSet noEmissionSet;
#endif

#ifndef BASECTRL_PROTOCOL_CLIENT
#define BASECTRL_PROTOCOL_CLIENT   BASECTRL_TASK
#endif

#ifdef PROTOCOL_ADVANCED_CONNECTIONS
   static const uint8 CODE MBn_Null_Message[8] = {0xA0, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F};    // Null message used for proceted full slots.
#endif

#include <serial.h>
#if defined(AVM_STUB_DEBUG)
#include <ipcm.h>
#endif

#ifdef PROTOCOL_GAP_COMMON_COMPATIBLE
   BIT fOnlyOneAlertBroadcastPrMultiFrame;
#endif

#ifdef PROTOCOL_SUSPEND_CONNECTION
   uint8 fp_xbc_bSuspendCsCnt = 0;
#endif

#ifdef USE_DECT_MONITOR
extern monitor_carrier_interference_t monitor_carrier_interference[10]; 
#endif

state_XbcType XDATA fp_xbc_XbcState[MAX_SLOT_INDEX];      // State in the XBC interrupt

#ifdef USA_DECT
      uint8 fp_xbc_bRssiScanAnt[MAX_SLOT_INDEX];
      uint8 fp_xbc_bRssiResultFirstAnt[MAX_SLOT_INDEX];
#endif

uint8 XDATA primrecvcarrier = 0;     // Primary Receiver Carrier. In all idle-receiver slot this frequency (0..9) will in next
                                     // frame be scanned for access-request from handsets
                                     
uint8 BlindSlotToggle = 0;

uint8 XDATA QinfoCycle = 0;                    // Counter used to arbitrate different information on the Q-channel
uint8 XDATA BroadCastInfoCycle = 0;            // Counter used to arbitrate different information on the Paging-channel

// The length of the Pt broadcast sequence.
#ifdef PROTOCOL_ESCAPE_PT
      #define BROADCAST_INFP_CYCLE_LENGTH  10
#else
      #define BROADCAST_INFP_CYCLE_LENGTH  8
#endif

/*--- #define PRINTF_PP_STATUS( a ) PRINTF a ---*/
#define PRINTF_PP_STATUS( a ) 

#if defined(CODE_OVERLAY)
__no_init FpMacIntStructType XDATA FpSlotData[MAX_SLOT_INDEX] @  "SEG_DATA_OVERLAYABLE_FIXED";
#else
FpMacIntStructType XDATA FpSlotData[MAX_SLOT_INDEX];   // MacIntStruct define in bs_xbc.h
#endif
FpMacIntStructType XDATA * XDATA FpSdPtr;


BIT BsTxFlag = 0;
BIT BsExtendFlag = 0;
BIT fLongPage = 0;
uint8 PairingSent = 0;
uint8 XDATA PtTxPacket[5];


uint8 XDATA BroadCastBearerSlot = 0xff;
uint8 XDATA BroadCastBearerCarrier = 0xff;

#ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
BIT bRepeaterConnected = 0;
// Used to control the repeater.
// BIT0: if set, accept the messages to disable encryption.
// BIT1: if set, disable encryption permanently and set bearer HO information to allow intercell handover.
uint8 XDATA bRepeaterControl;
#endif

// extended FP Info
// full slot
// CO setup on dummy set.
// basic A-Field setup
// advanced A-Field setup
// I minimum Delay
// ADPCM G.726
// GAP basic speech
// Standard authentication required
// Standard ciphering supported
// Location registration supported

uint8 XDATA bFixedPartCap[5] = {0x38, 0x49, 0x90, 0xCE, 0x00};   

uint8 XDATA bExtendedFixedPartCapPart2[5] = { SYSTEM_INFORMATION_QH_IDENTIFIER_EXTENDED_FIXED_PART_CAPABILITIY_2 
                                            | EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_0_LONG_SLOT_640_SUPPORT,
                                              0x00, 
                                              EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_2_NG_DECT_WIDEBAND_VOICE, 
                                              EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_3_NO_EMISSION_MODE_SUPPORT, 
                                              0x00};
// uint8 XDATA bExtendedFixedPartCapPart2[5] = {0xc8, 0x00, 0x80, 0x00, 0x00};  // long slot 640, NG-DECT Wideband voice

#ifdef PROTOCOL_PREAMBLE_DIVERSITY
/* preamble diversity, Extended FP part 2 */
uint8 XDATA bExtendedFixedPartCap[5] = { 0x40, 
                                         0x10 | EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE,
                                         0x00, 
#ifndef ULE_FEATURE
                                         0x00, 
#endif // ifndef ULE_FEATURE
#ifdef ULE_FEATURE
                                         0x20,
#endif // ifdef ULE_FEATURE
                                         0x00};
// uint8 XDATA bExtendedFixedPartCap[5] = {0x40, 0x11, 0x00, 0x00, 0x00};
#else
#error ExtendedFixedPartCap muss bei CATiq immer da sein
#endif

// RTX ULE FP
// uint8 XDATA bFixedPartCap[5] = { 0x38, 0x57, 0xB0, 0xCE, 0x00};
// uint8 XDATA bExtendedFixedPartCapPart2[5] = { 0xC8, 0x00, 0x84, 0x30, 0x00};
// uint8 XDATA bExtendedFixedPartCap[5] = { 0x40, 0x11, 0x00, 0x20, 0x00};

uint8 XDATA fp_xbc_FullBlindSlotInfo[2] = {FULL_BLIND_SLOT_INIT_1, FULL_BLIND_SLOT_INIT_2};

#ifdef STUB_TRACE_MAC_LAYER
#if defined(CODE_OVERLAY)
#pragma dataseg=MAC_TRACE_DATA_SEG_OVERLAY
__no_init struct SC_MAC_FrameDataTraceSet frameDataTraceSet;
#pragma dataseg=default
#else
#pragma dataseg=MAC_TRACE_DATA_SEG
__no_init struct SC_MAC_FrameDataTraceSet frameDataTraceSet;
#pragma dataseg=default
#endif
#endif
uint8                                     frameDataTraceEnable = 0;

uint8 XDATA fp_xbc_bNumberOfBearers = 0;
#ifdef MAC_TRACE
uint8 SaveSlot = 0xff;
uint16 SaveCnt = 0;
#endif

#if defined(SC14488) || defined(SC14480)
uint8 do_handover[MAX_SLOT_INDEX];
#endif

// For paging handling.
uint8 XDATA bPagingOutputIndex;
uint8 XDATA bFirstIndexInFrame;
uint8 XDATA bShortPagingRunning;
static void HandlePaging(void);

#ifdef LOG_MAC_BMC_STATUS
   uint8 XDATA bLastEstablishedSlot;
   uint8 XDATA bPhase;
#endif

/* #define TEST_BER_CALCULATIONS */

#ifdef TEST_BER_CALCULATIONS
   uint16 LongTermBer;
#endif


// Frequency exclusion.

#ifdef LOG_MAC_BMC_STATUS
volatile uint8 bTbcRssi;
#endif
extern volatile uint8 rxSlotsInOperationTagged;
extern volatile uint8 rxSlotsPredictiveProtectionCount;

extern uint8 NativeTestMode;
extern uint8 NativeTestCarrier;
extern uint8 NativeTestAddParam0;
extern uint8 NativeTestAddParam1;

uint8 availableHandsetMask = 0;

#if !defined(AVM_PRODTEST)
#if defined(CODE_OVERLAY)
#pragma dataseg=PROTECTED_UPDATE_DATA_SEG_OVERLAY
__no_init struct ProtectedDataQueueElement protectedDataQueue[MAX_PROTECTED_DATA_QUEUE_ELEMENTS];
#pragma dataseg=default
#else
#pragma dataseg=PROTECTED_UPDATE_DATA_SEG
__no_init struct ProtectedDataQueueElement protectedDataQueue[MAX_PROTECTED_DATA_QUEUE_ELEMENTS];
#pragma dataseg=default
#endif

uint8 ProtectedDataQueueGetFreeElement() EXTRA_441_CODE_SEGMENT
{
    uint8 indexElement;

    for ( indexElement = 0; indexElement < MAX_PROTECTED_DATA_QUEUE_ELEMENTS; indexElement++)
        if ( !protectedDataQueue[indexElement].inUse)
            return indexElement;
    return UNASSIGNED_PROTECTED_DATA_QUEUE_ELEMENT_INDEX;
}

uint8 ProtectedDataQueueGetNextElementForHandset( uint8 handsetNumber)
{
    uint8  indexElement;
    uint16 lowestBlockNumber;
    uint8  indexElementLowestBlockNumber;

    lowestBlockNumber             = 0xFFFF;
    indexElementLowestBlockNumber = UNASSIGNED_PROTECTED_DATA_QUEUE_ELEMENT_INDEX;
    for ( indexElement = 0; indexElement < MAX_PROTECTED_DATA_QUEUE_ELEMENTS; indexElement++)
        if ( protectedDataQueue[indexElement].inUse
          && ( protectedDataQueue[indexElement].handsetNumber == handsetNumber)
          && ( protectedDataQueue[indexElement].blockNumber < lowestBlockNumber))
        {
            lowestBlockNumber = protectedDataQueue[indexElement].blockNumber;
            indexElementLowestBlockNumber = indexElement;
        }
    return indexElementLowestBlockNumber;
}

void ProtectedDataQueueReleaseByHandset( uint8 handsetNumber) EXTRA_441_CODE_SEGMENT
{
    uint8  indexElement;

    for ( indexElement = 0; indexElement < MAX_PROTECTED_DATA_QUEUE_ELEMENTS; indexElement++)
        if ( protectedDataQueue[indexElement].inUse
          && ( protectedDataQueue[indexElement].handsetNumber == handsetNumber))
        {
            protectedDataQueue[indexElement].inUse = 0;
            fp_xbc_SendP1MailToUI( FP_MAC_HIGHSPEED_DATA_CFM, handsetNumber);
        }
}

void ProtectedDataReleaseBySlotNumberAndCcfId( uint8 slotNumber, uint8 ccfId) EXTRA_441_CODE_SEGMENT
{
    CLR( FpSlotData[GET_INDEX_FROM_SLOT( slotNumber)].bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                            | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                            | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX
                                                            | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);
    CLR( FpSlotData[GET_INDEX_FROM_SLOT( slotNumber)].bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ 
                                                                   | COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ
                                                                   | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
    
    if ( ( ( slotNumber == FpCcfData[ccfId].bSlot) && ( FpCcfData[ccfId].bHandoverSlot == 0xFF)) 
      || ( ( FpCcfData[ccfId].bSlot == 0xFF) && ( FpCcfData[ccfId].bHandoverSlot == 0xFF))) 

    {
#ifdef STUB_DEBUG_XBC
        PRINTF( "HS Release %u %u %u %u\n", slotNumber, ccfId, FpCcfData[ccfId].bSlot, FpCcfData[ccfId].bHandoverSlot);
#endif
    
        ProtectedDataQueueReleaseByHandset( ccfId);
    }
}
#endif

#ifdef USE_DECT_MONITOR
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static uint16 rssi_get_avg( uint16 x_rssi_avg, uint8 rssi)
{
    return x_rssi_avg + rssi - ( x_rssi_avg >> N_RSSI_SHIFTS );
}
#endif

#ifdef ULE_FEATURE
const uint16 crc16_rtx_table[256] =
{
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
    0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
    0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
    0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
    0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
    0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
    0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
    0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
    0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
    0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
    0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
    0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
    0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
    0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
    0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
    0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
    0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
    0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
    0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
    0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
    0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
    0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
    0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0,
};

uint16 CalcCrc16_RTX( uint16 Sum, uint8 *CharPtr, uint32 len)
{
    while (len--)
        Sum = crc16_rtx_table[(Sum >> 8) ^ *CharPtr++] ^ (Sum << 8);
    return Sum;
}
#endif // ifdef ULE_FEATURE

uint16 CalcCrc16( uint16 crc, uint8 *buffer, uint16 len) EXTRA_441_CODE_SEGMENT
{
    uint16 c;
    uint8  i;

    while ( len--)
    {
        c = ( ( uint16)*buffer++) << 8;
        for ( i = 0; i < 8; i++)
        {
            if ( ( crc ^ c) & 0x8000)
                crc = ( crc << 1) ^ 0x0589;
            else    
                crc <<= 1;
            c <<= 1;
        }
    }
    return crc;
}

static void FindDummyBearer(void)
{
   if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_CS_DATA_REQ)
   {
      uint8 XDATA bHandoverSlotIndex;

      if(FpCcfData[FpSdPtr->bCcfId].bSlot != 0xff)
      {
         bHandoverSlotIndex = (uint8) (GET_INDEX_FROM_SLOT(FpCcfData[FpSdPtr->bCcfId].bSlot));

         #ifdef PCCOMPILE
            PrintfInt("XXXXXXXXXXXX     Cs ack during handover, slot %d %d\n", CurrentSlot, GET_SLOT_FROM_INDEX(bHandoverSlotIndex));
         #endif

         if(fp_xbc_XbcState[bHandoverSlotIndex] == xbc_state_TBC)
         {
            // The packet has not been acknowledged.
            SET( FpSlotData[bHandoverSlotIndex].bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
         }
      }

      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
   }

   if((BroadCastBearerSlot) == CurrentSlot)
   {
      uint8 bIndex;

      for(bIndex=0; bIndex<MAX_SLOT_INDEX; bIndex++)
      {
         if((fp_xbc_XbcState[bIndex] == xbc_state_TBC) && 
            ((GET_SLOT_FROM_INDEX(bIndex)) != CurrentSlot) &&
            (SlotLengthArray[bIndex] >= 2))
         {
#ifdef STUB_DEBUG_XBC
            if ( BroadCastBearerSlot != GET_SLOT_FROM_INDEX(bIndex))
                PRINTF( "INFO Dummy Bearer changed 1 old:%d,%d new:%d,%d\n", 
                        BroadCastBearerSlot, 
                        BroadCastBearerCarrier, 
                        GET_SLOT_FROM_INDEX(bIndex), 
                        FpSlotData[bIndex].rfcarrier);
#endif
        
            // Move the broadcast to another TBC
            BroadCastBearerSlot = GET_SLOT_FROM_INDEX(bIndex);
            BroadCastBearerCarrier = FpSlotData[bIndex].rfcarrier;

            BroadCastInfoCycle = BROADCAST_INFP_CYCLE_LENGTH-1;

            #ifdef LOG_MAC_BMC_STATUS
               bLastEstablishedSlot = BroadCastBearerSlot;
            #endif
            break;
         }
      }
   }
}

static void fp_xbc_SendMailToLc(PrimitiveType PrimitiveIdentifier, uint8 bMcei)
{
   recSendMailP1Type XDATA * XDATA NewMailPtr;

   NewMailPtr = (recSendMailP1Type*) mac_AllocateMailPacket(FP_DLC_LCE_TASK, sizeof(recSendMailP1Type));
   NewMailPtr->PrimitiveIdentifier = PrimitiveIdentifier;
   NewMailPtr->bParm1 = bMcei;
   mac_DeliverMail((uint8*) NewMailPtr);
}

static void fp_xbc_SendMailToLcP3( PrimitiveType PrimitiveIdentifier, uint8 bMcei, uint8 param2, uint8 param3)
{
   recSendMailP3Type XDATA * XDATA NewMailPtr;

   NewMailPtr = ( recSendMailP3Type *)mac_AllocateMailPacket( FP_DLC_LCE_TASK, sizeof( recSendMailP3Type));
   NewMailPtr->PrimitiveIdentifier = PrimitiveIdentifier;
   NewMailPtr->bParm1 = bMcei;
   NewMailPtr->bParm2 = param2;
   NewMailPtr->bParm3 = param3;
   mac_DeliverMail((uint8*) NewMailPtr);
}

void fp_xbc_SendP1MailToUI( PrimitiveType PrimitiveIdentifier, uint8 bMcei)
{
   recSendMailP1Type XDATA * XDATA NewMailPtr;

   NewMailPtr = ( recSendMailP1Type *)mac_AllocateMailPacket( UI_TASK, sizeof( recSendMailP1Type));
   NewMailPtr->PrimitiveIdentifier = PrimitiveIdentifier;
   NewMailPtr->bParm1 = bMcei;
   mac_DeliverMail( ( uint8 *)NewMailPtr);
}

void fp_xbc_SendP3Mail( TaskIdentifier taskIdentifier, PrimitiveType PrimitiveIdentifier, uint8 bMcei, uint8 param2, uint8 param3)
{
   recSendMailP3Type XDATA * XDATA NewMailPtr;

   NewMailPtr = ( recSendMailP3Type *)mac_AllocateMailPacket( taskIdentifier, sizeof( recSendMailP3Type));
   NewMailPtr->PrimitiveIdentifier = PrimitiveIdentifier;
   NewMailPtr->bParm1 = bMcei;
   NewMailPtr->bParm2 = param2;
   NewMailPtr->bParm3 = param3;
   mac_DeliverMail( ( uint8 *)NewMailPtr);
}

static void fp_xbc_SendBearerInd(PrimitiveType Prim)
{
   recFpBearerIndType XDATA * XDATA NewMailPtr;

   NewMailPtr = (recFpBearerIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpBearerIndType));
   NewMailPtr->PrimitiveIdentifier = Prim;
   NewMailPtr->bMcei = FpSdPtr->bCcfId;
   NewMailPtr->bSlot = CurrentSlot;
   NewMailPtr->bCarrier = FpSlotData[CurrentSlotIndex].rfcarrier;
   mac_DeliverMail((uint8*) NewMailPtr);
}

static void fp_xbc_SendChangeAudioTypeCfm (uint8 bCause)
{
   recFpChangeAudioCfmType XDATA * XDATA NewMailPtr;
   uint8 bAudioType = FpSdPtr->txPayloadBuffer;

   NewMailPtr = (recFpChangeAudioCfmType*) mac_AllocateMailPacket(PROTOCOLMAPTASK, 
     sizeof(recFpChangeAudioCfmType));
   NewMailPtr->PrimitiveIdentifier = FP_MAC_CONNECT_AUDIO_ADPCM_IND;
   NewMailPtr->bMcei = FpSdPtr->bCcfId;
   if (bCause != MAC_ERR_CHANGE_AUDIO_NOERR) {
      bAudioType = ((bAudioType ^ AUDIO_BUFFER_WIDEBAND) & AUDIO_BUFFER_WIDEBAND) | (bAudioType & ~AUDIO_BUFFER_WIDEBAND);
      FpSdPtr->txPayloadBuffer = bAudioType;
      FpSdPtr->rxPayloadBuffer = bAudioType;
      /* to check: need to switch dsp? */
   }
   NewMailPtr->bAudioType = ( bAudioType & AUDIO_BUFFER_ATTRIBUTE_MASK) | FpSdPtr->pcmSlotNumber;
   mac_DeliverMail((uint8*) NewMailPtr);
// PRINTF( "b2[%d,%d] %x,%x\n", CurrentSlot, FpSdPtr->bCcfId, ( ( bAudioType & AUDIO_BUFFER_ATTRIBUTE_MASK) | FpSdPtr->pcmSlotNumber), bCause);                
}

static void fp_xbc_SendBearerReleaseInd(uint8 bCause)
{
   recFpBearerReleaseIndType XDATA * XDATA NewMailPtr;

   NewMailPtr = (recFpBearerReleaseIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpBearerReleaseIndType));
   NewMailPtr->PrimitiveIdentifier = FP_BEARER_RELEASE_IND;
   NewMailPtr->bMcei = FpSdPtr->bCcfId;
   NewMailPtr->bSlot = CurrentSlot;
   NewMailPtr->bCarrier = FpSlotData[CurrentSlotIndex].rfcarrier;
   NewMailPtr->bReleaseReason = bCause;
   mac_DeliverMail((uint8*) NewMailPtr);
}

static void fp_xbc_SendBroadcastQualityInd( uint8 slotNumber, uint8 carrier, uint8 adcValue, uint8 adcValueLimit)
{
    recFpBroadcastQualityIndType XDATA * XDATA NewMailPtr;

    NewMailPtr =  ( recFpBroadcastQualityIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpBroadcastQualityIndType));
    NewMailPtr->PrimitiveIdentifier = FP_BROADCAST_QUALITY_IND;
    NewMailPtr->bSlot               = slotNumber;
    NewMailPtr->bCarrier            = carrier;
    NewMailPtr->bAdcValue           = adcValue;
    NewMailPtr->bAdcValueLimit      = adcValueLimit;
    mac_DeliverMail( ( uint8 *)NewMailPtr);
}

static void fp_xbc_SendExtendedPageSync (void)
{
    recSendMailP1Type XDATA * XDATA NewMailPtr;

    NewMailPtr = (recSendMailP1Type*) mac_AllocateMailPacket(FP_CCF_TASK, 
        sizeof(recSendMailP1Type));
    NewMailPtr->PrimitiveIdentifier = FP_MULTIFRAME_SYNC_IND;
    NewMailPtr->bParm1 = PairingSent;
    mac_DeliverMail((uint8*) NewMailPtr);
    PairingSent = 0;
}

uint16 fp_xbc_is_long (uint8 SlotIndex)
{
  return FpSlotData[SlotIndex].bFlags & XBC_FLAGS_LONG_SLOT;
}

void fp_xbc_SetRepeaterMode (uint8 mode) EXTRA_441_CODE_SEGMENT
{
  uint8 OldFixedPartCap = bFixedPartCap[3];

  if (mode) {
    // remove encryption
    bFixedPartCap[3] &= ~0x04;
    bRepeaterConnected = 1;

    // remove CAT-iq and no emission also
    bExtendedFixedPartCapPart2[0] &= ~EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_0_LONG_SLOT_640_SUPPORT; // 0x08;
    bExtendedFixedPartCapPart2[2] &= ~EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_2_NG_DECT_WIDEBAND_VOICE; // 0x80;
    bExtendedFixedPartCapPart2[3] &= ~EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_3_NO_EMISSION_MODE_SUPPORT;

    // remove ext cap part2 bit in ext cap also if part2 is empty
    if ( !memcmp( bExtendedFixedPartCapPart2, "\xC0\x00\x00\x00\x00", 5))
        bExtendedFixedPartCap[1] &= ~EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE;
/*
    if (((bExtendedFixedPartCapPart2[0] & 0x0F) == 0) 
        (bExtendedFixedPartCapPart2[1] == 0) &&
        (bExtendedFixedPartCapPart2[2] == 0) &&
        (bExtendedFixedPartCapPart2[3] == 0) &&
        (bExtendedFixedPartCapPart2[4] == 0)) {
        bExtendedFixedPartCap[1] &= ~EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE; // 0x01;
    }
*/

#ifdef STUB_DEBUG_XBC
    // PRINTF ("FP_MAC_REPEATER_MODE: on\n");
#endif
  } else {
    // add encryption
    bFixedPartCap[3] |= 0x04;
    bRepeaterConnected = 0;

    // add CAT-iq and no emission again
    bExtendedFixedPartCapPart2[0] |= EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_0_LONG_SLOT_640_SUPPORT; // 0x08;
    bExtendedFixedPartCapPart2[2] |= EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_2_NG_DECT_WIDEBAND_VOICE; // 0x80;
    bExtendedFixedPartCapPart2[3] |= EXTENDED_FIXED_PART_CAPABILITIY_2_OCTET_3_NO_EMISSION_MODE_SUPPORT;
    
    // add ext cap part2 bit also
    bExtendedFixedPartCap[1] |= EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE; // 0x01;
#ifdef STUB_DEBUG_XBC
    // PRINTF ("FP_MAC_REPEATER_MODE: off\n");
#endif
  }
  if (OldFixedPartCap ^ bFixedPartCap[3]) {
    FpCcfSendFpCapabilities();
  }
}

void fp_xbc_SendMtMessage(BurstDataStruc XDATA *TxPtr, uint8 bHead, uint8 bMacMtCmd)
{
   TxPtr->head = bHead;   // Mt header
   TxPtr->tail[0] = bMacMtCmd;
   memcpy(&(TxPtr->tail[1]), &FpSdPtr->FmidPmid[0], 4);  // setup fmid,pmid

   if((bMacMtCmd == MAC_MT_CMD_RELEASE) && (FpSdPtr->bFlags&XBC_FLAGS_ADVANCED_CONNECTION))
   {
      // Release, send advanced release.
      TxPtr->tail[0] = MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_RELEASE;
      TxPtr->tail[1] = 0x0f;   // Spare, LBN
      TxPtr->tail[2] &= 0x0f;  // Reason = unknown, PMID
      // tail[3] and tail[4] already filled with PMID.
   }
#ifdef STUB_DEBUG_XBC
   PRINTF ("MacSend: [%*B]\n",
     6, &TxPtr->head);      /* testing!!! */
#endif
}

void fp_xbc_ChangeSlotToFull() EXTRA_441_CODE_SEGMENT
{
    FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];

    uint8 payloadBufferAttributes = ( ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE)
                                  | ( ( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                          | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                          | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)) ? AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38 : 0);

    CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
    FpCcfDataPtr->extendedPcmSlotNumberAndAttributes &= ~AUDIO_BUFFER_WIDEBAND;
    
    /* encryption bleibt unveraendert */
    build_fp_BuildFullTxSlot( ( uint8)( CurrentSlot), FpSdPtr->rfcarrier, BFIELD_MUTE);
    build_fp_BuildFullRxSlot( ( uint8)( CurrentSlot + NUMBER_OF_SLOTS), FpSdPtr->rfcarrier, BFIELD_MUTE);
    build_fp_ConnectTxAudio( CurrentSlot, 
                             0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                             FpSdPtr->txPayloadBuffer | payloadBufferAttributes);
    build_fp_ConnectRxAudio( CurrentSlot, 
                             0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                             FpSdPtr->rxPayloadBuffer | payloadBufferAttributes);
    
    fp_xbc_UpdateBlindSlotInfo();
}

void fp_xbc_NotifyUpperLayersAboutMac() EXTRA_441_CODE_SEGMENT
{
    FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];
    
    SendMailP4( PROTOCOLMAPTASK, 
                FP_MAC_CONNECT_AUDIO_ADPCM_IND, 
                FpSdPtr->bCcfId, 
                ( FpCcfDataPtr->extendedPcmSlotNumberAndAttributes & ~AUDIO_BUFFER_DATA_BUFFER_MASK) | PCM_SLOT_GET_NUMBER_FROM_MASK( FpSdPtr->usedPcmSlotMaskBit),
                ( uint8)( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0x00FF),
                ( uint8)( ( FpCcfDataPtr->extendedPcmSlotMaskInUse & 0xFF00) >> 8));
// PRINTF( "b1[%d,%d] %x\n", CurrentSlot, FpSdPtr->bCcfId, ( FpCcfDataPtr->extendedPcmSlotNumberAndAttributes & ~AUDIO_BUFFER_DATA_BUFFER_MASK) | PCM_SLOT_GET_NUMBER_FROM_MASK( FpSdPtr->usedPcmSlotMaskBit));                
}

/* return 1 to send new attributes_req */
uint8 fp_xbc_ChangeSlot (BurstDataStruc XDATA *TxPtr,
  BurstDataStruc XDATA *RxPtr,
  uint16 command_flags, uint8 mac_slot_type) EXTRA_441_CODE_SEGMENT
{
#ifdef STUB_DEBUG_XBC
  /*--- PRINTF ("Chang %x %x %x %x\n", ---*/
    /*--- RxPtr->head, RxPtr->tail[0], command_flags, FpSdPtr->bCommandFlags); ---*/  /* testing!!! */
#endif
  if (((RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT) &&
      ((RxPtr->tail[0] & (0xe0 | MAC_MT_CMD_MSK)) == 
      MAC_MT_CMD_ATTRIBUTES_T_CFM) && 
      FpSdPtr->bSentCnt) {
    // The command has been acknowledged.
    CLR(FpSdPtr->bCommandFlags, command_flags);
    /* send other msg */
#ifndef undef
    TxPtr->head = MAC_HDR_PT;
    TxPtr->tail[0] = (uint8) (rfpi[2]&0x0f);      //Zero length page header
    TxPtr->tail[1] = rfpi[3];      // Last 20 bit of the rfpi.
    TxPtr->tail[2] = rfpi[4];      // Last 20 bit of the rfpi.
    TxPtr->tail[3] = (uint8) (fp_xbc_FullBlindSlotInfo[0] | 0x00);
    TxPtr->tail[4] = fp_xbc_FullBlindSlotInfo[1] | 0;
#else
    fp_xbc_SendMtMessage (TxPtr, MAC_HDR_MT, 
      ((FpSdPtr->bFlags & XBC_FLAGS_ADVANCED_CONNECTION) ? 
      MAC_MT_HDR_ADVANCED_CONNECTION : 
      MAC_MT_HDR_BASIC_CONNECTION) | MAC_MT_CMD_WAIT);
#endif
    if ((RxPtr->tail[3] & 0x30) != (mac_slot_type << 4)) {
      /* Aushandlung wg. reject gescheitert */

      fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_REJECT);
// PRINTF( "c2\n");        

    } else if (command_flags == COMMAND_FLAGS_FULL_SLOT) {
//      FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];

      fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_NOERR);
      
      /* no bearer handover */
      fp_xbc_ChangeSlotToFull();
      fp_xbc_NotifyUpperLayersAboutMac();

    } else if (command_flags == COMMAND_FLAGS_LONG_SLOT) {
      /* timer t218 nur fuer full -> long */
      FpCcfData[FpSdPtr->bCcfId].T218timer = 300;   /* 3s */
    }
    return 0;
  }
  if (FpSdPtr->bSentCnt >= 5) {
    CLR(FpSdPtr->bCommandFlags, command_flags);
    fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_SHORT_TMO);
    fp_xbc_SendBearerReleaseInd(0);
    SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_RELEASE_BEARER);
    return 0;
  }
  FpSdPtr->bSentCnt++;
  TxPtr->head = MAC_HDR_MT;
  TxPtr->tail[0] = ((FpSdPtr->bFlags & XBC_FLAGS_ADVANCED_CONNECTION) ? 
    MAC_MT_HDR_ADVANCED_CONNECTION : 
    MAC_MT_HDR_BASIC_CONNECTION) | MAC_MT_CMD_ATTRIBUTES_T_REQ;
  TxPtr->tail[1] = 0x0f;   // ecn lbn
  TxPtr->tail[2] = ( MAC_CON_SYMMETRIC_SINGLE_BEARER << 6) | 
    (MAC_SRV_VOICE << 3) | 0;
  TxPtr->tail[3] = (mac_slot_type << 4) | 
    (MAC_CF_NO << 3) | 7;
  TxPtr->tail[4] = (MAC_MOD_A_2LEVEL << 2) | (MAC_MOD_B_2LEVEL);
#ifdef STUB_DEBUG_XBC
  PRINTF ("MacSend: [%*B]\n",
    6, &TxPtr->head);      /* testing!!! */
#endif
  return 1;
}

void fp_xbc_HandleT218 (void)
{
  if (!(FpSdPtr->bCommandFlags &
      (COMMAND_FLAGS_HANDOVER_FIRST_OTHER | COMMAND_FLAGS_HANDOVER_SECOND_OTHER)) &&
      ((FpCcfData[FpSdPtr->bCcfId].T218timer) ||
      (FpSdPtr->bFlags & XBC_FLAGS_SLOT_CHANGE))) {
    FpCcfData[FpSdPtr->bCcfId].T218timer = 0;
    CLR (FpSdPtr->bFlags, XBC_FLAGS_SLOT_CHANGE);
    if ( ( ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT) 
       &&  ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_WIDEBAND)) 
      || ( !( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT) 
        && !( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_WIDEBAND))) 
    {
        fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_NOERR);
    } 
    else 
    {
        fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_REJECT);
// PRINTF( "c1\n");        
    }
  }
}

uint8 fp_xbc_NumberOfAvailableHandsets()
{
    uint8 numberOfHandsets = 0;
    uint8 tempHandsetMask = availableHandsetMask;

    while ( tempHandsetMask)
    {
        if ( tempHandsetMask & 0x01)
            numberOfHandsets++;
        tempHandsetMask >>= 1;
    }
    return numberOfHandsets;
}

void fp_xbc_UpdateBlindSlotInfo(void)
{
  uint16 full_blind_slots = 0;
  uint8  slot_index;
  uint8  numberOfPropagatedSlots = 0;

  for ( slot_index = MAX_SLOT_INDEX; slot_index; slot_index--) {
    full_blind_slots >>= 2;
    if ( fp_xbc_XbcState[slot_index-1] == xbc_state_IRC) {
      if ( ( numberOfPropagatedSlots < ( fp_xbc_NumberOfAvailableHandsets() + 1))
        || ( !fp_xbc_NumberOfAvailableHandsets() && ( numberOfPropagatedSlots < 2))) {
        full_blind_slots |= 0x800;
        numberOfPropagatedSlots++;
      }
    }
  }

#ifdef STUB_DEBUG_XBC
  if ( ( fp_xbc_FullBlindSlotInfo[0] != (uint8)((full_blind_slots >> 8) & 0xff))
    || ( fp_xbc_FullBlindSlotInfo[1] != (uint8)(full_blind_slots & 0xff)))
      PRINTF( "INFO Blind Slot Mask changed old:0x%x,0x%x new:0x%x,0x%x num:%d,%d\n", 
              fp_xbc_FullBlindSlotInfo[0], fp_xbc_FullBlindSlotInfo[1], 
              ( uint8)((full_blind_slots >> 8) & 0xff), ( uint8)(full_blind_slots & 0xff),
              fp_xbc_NumberOfAvailableHandsets(), numberOfPropagatedSlots);
#endif

  fp_xbc_FullBlindSlotInfo[0] = (uint8)((full_blind_slots >> 8) & 0xff);
  fp_xbc_FullBlindSlotInfo[1] = (uint8)(full_blind_slots & 0xff);
}

uint8 fp_xbc_NextPagingIndex (uint8 PagingIndex)
{
  PagingIndex++;
  if (PagingIndex == PAGING_BUFFER_SIZE) {
     PagingIndex = 0;
  }
  return PagingIndex;
}

#ifdef undef
static void fp_xbc_clear_page (uint8 CcfId)
{
  uint8 i;

  if (CcfId) {
    for (i=0; i<PAGING_BUFFER_SIZE; i++) {
      if (PagingMap[i].Attempts && 
          (PagingMap[i].bSduArr[1] == 0x11) &&
          (PagingMap[i].bSduArr[2] == CcfId)) {
        PagingMap[i].Attempts = 0;
        if (i == PagingOutputPtr) {
          PagingOutputPtr = fp_xbc_NextPagingIndex (PagingOutputPtr);
        }
        if (i == bPagingOutputIndex) {
          bPagingOutputIndex = fp_xbc_NextPagingIndex (bPagingOutputIndex);
        }
        break;
      }
    }
  }
}
#endif

static void fp_xbc_ToggleAntenna (void)
{
  if ((DIVERSITY_MODE == 0) || (DIVERSITY_MODE == 4)) {
    if (FpSdPtr->bFlags & XBC_FLAGS_ANTENNA) {
       CLR(FpSdPtr->bFlags, XBC_FLAGS_ANTENNA);
    } else {
       SET(FpSdPtr->bFlags, XBC_FLAGS_ANTENNA);
    }
  }
}

static void RunDiversity(BurstDataStruc XDATA *RxPtr)
{
   switch(DIVERSITY_MODE)
   {
      case 0:
         #ifdef PROTOCOL_PREAMBLE_DIVERSITY
         if(FpSdPtr->bFlags&XBC_FLAGS_PREAMBLE_DIVERSITY)
         {
           if(fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_TBC) {
             // Set the antenna for the Tx slot.
             build_fp_RunPreambleDiversity(CurrentSlot);
             return;
           }
         }
         #endif
         // OK, no break.
      case 4:
         if(fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_TBC)
         {
            if ( !A_CRC_OK 
              || ( ( RxPtr->head & Q2) && ( RxPtr->head & Q1))
              || ( ( RxPtr->head & Q1) && !( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX))))
//              || ( ( RxPtr->head & Q1) && !( FpCcfData[FpSdPtr->bCcfId].CData.flags & ( CDATA_FLAG_Q1_ACK_REQUESTED | CDATA_FLAG_Q1_ACK_ACTIVE))))
            {
               // Error, change the antenna.
               fp_xbc_ToggleAntenna ();
            }
         }
         break;
      case 1:
         CLR(FpSdPtr->bFlags, XBC_FLAGS_ANTENNA);
         break;
      case 2:
         SET(FpSdPtr->bFlags, XBC_FLAGS_ANTENNA);
         break;
      case 3:
         if(TIME_16_MULTIFRAMES)  // Toggle the antenne each 16. multiframes, i.e. each 2,56 seconds
         {
            fp_xbc_ToggleAntenna ();
         }
         break;
   }

   if(fp_xbc_XbcState[CurrentSlotIndex] != xbc_state_IRC)
   {
      // In the IRC state, don't set the Tx antenna.
      build_fp_SetAntenna(CurrentSlot, (uint8) (FpSdPtr->bFlags&XBC_FLAGS_ANTENNA));
   }
   build_fp_SetAntenna((uint8) (CurrentSlot+NUMBER_OF_SLOTS), (uint8) (FpSdPtr->bFlags&XBC_FLAGS_ANTENNA));
}

void RunTMUX(BurstDataStruc XDATA *txptr)
{
   switch((FrameNumber + 1)&0xf)
   {
      case 8:  // Qt
         {
            /* Antennen pro Multiframe abwechseln (ausser wenn im Gespraech) */
            uint8 slot_index = GET_INDEX_FROM_SLOT(CurrentSlot);

            if (fp_xbc_XbcState[slot_index] != xbc_state_TBC) {
               fp_xbc_ToggleAntenna ();
               build_fp_SetAntenna (CurrentSlot, 
                   FpSdPtr->bFlags & XBC_FLAGS_ANTENNA);
               build_fp_SetAntenna (CurrentSlot + NUMBER_OF_SLOTS, 
                   FpSdPtr->bFlags & XBC_FLAGS_ANTENNA);
           }
         }
         txptr->head = MAC_HDR_QT;
            
         switch(QinfoCycle)
         {
            case QT_INFO_CYCLE_Q0:      // Static system info.
               /* fall-through */

            case QT_INFO_CYCLE_Q1:      // Static system info (odd: antenna change)
               txptr->tail[0] = CurrentSlot;
               txptr->tail[1] = 0x03;
               txptr->tail[2] = 0xff;
               txptr->tail[3] = FpSdPtr->rfcarrier;
               if(primrecvcarrier == (NUMBER_OF_CARRIERS-1))
               {
                  txptr->tail[4] = 0;
               }
               else
               {
                  txptr->tail[4] = (uint8) (primrecvcarrier + 1);
               }
               break;

            case QT_INFO_CYCLE_Q2:
                // send repeater information in every second multiframe
                if ( w32MultiFrameAndFrameNo & 0x00000010L)
                {
                    memset( txptr->tail, 0, 5);
                    txptr->tail[0] = 0x71;
                    txptr->tail[1] = fpCcfRepeaterAccountActiveMask;
                    break;
                }
                else
                { 
#ifdef PROTOCOL_SWISSVOICE_COMPATIBLE
                    memcpy( txptr->tail, "\x70SAGH", 5);
                    break;
#endif
#ifndef PROTOCOL_SWISSVOICE_COMPATIBLE
                    QinfoCycle++;
                    // fall through
#endif
                }

            case QT_INFO_CYCLE_Q3:      // Fixed part capabilities.
               memcpy( txptr->tail, bFixedPartCap, 5);
               if (bFixedPartCap[4] & 0x08) {
                   PairingSent = 1;
               }
               break;
            #ifdef PROTOCOL_PREAMBLE_DIVERSITY
            case QT_INFO_CYCLE_Q4:      // Extended fixed part capabilities
               memcpy( txptr->tail, bExtendedFixedPartCap, 5);
               break;
            #endif
            case QT_INFO_CYCLE_Q5:
               if ( bExtendedFixedPartCap[1] & EXTENDED_FIXED_PART_CAPABILITIY_OCTET_1_PART_2_AVAILABLE) {
                   memcpy( txptr->tail, bExtendedFixedPartCapPart2, 5);
                   break;
               } else {
                  QinfoCycle++;
                  /*--- kein break! ---*/
               }
            default:
            case QT_INFO_CYCLE_Q6:      // Multiframe number.
               txptr->tail[0] = 0x6f;
               txptr->tail[1] = 0x0f;
               txptr->tail[2] = MULTI_FRAME_NUMBER_16_23;
               txptr->tail[3] = MULTI_FRAME_NUMBER_8_15;
               txptr->tail[4] = MULTI_FRAME_NUMBER_0_7;
               break;
            #ifdef SARI_SUPPORTED
            case QT_INFO_CYCLE_Q7:     // SARI
               txptr->tail[0] = 0x52;  // 1 SARI in the list.
               memcpy(&txptr->tail[1], SHADOW_VAR_ADDRESS(EEPROM_SARI), 5);
               break;
            #endif
         }
         break;
      case 14 : // Nt
         RFPircSetNt:
         txptr->head = MAC_HDR_NT;
         memcpy( &( txptr->tail[0]), rfpi, 5); // Nt
/*
         txptr->tail[0] = ~txptr->tail[0];
         txptr->tail[1] = ~txptr->tail[1];
         txptr->tail[2] = ~txptr->tail[2];
         txptr->tail[3] = ~txptr->tail[3];
         txptr->tail[4] = ~txptr->tail[4];
*/
         #ifdef SARI_SUPPORTED
            txptr->tail[0] |= 0x80;
         #endif
         break;
      
#ifdef NO_EMISSION_MODE_FEATURE
      case 0 :
        if ( ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN)
          || ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN_ABORT))
        {
            if ( noEmissionSet.counter)
            {
                noEmissionSet.counter--;
                
                txptr->head = MAC_HDR_PT;
                txptr->tail[0] = MAC_PT_HDR_ZERO_LENGTH_PAGE | ( rfpi[2] & 0x0F);   // zero length page header
                if ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN)
                    txptr->tail[0] |= MAC_PT_HDR_EXTENED_FLAG;                      // add extended flag for idle carrier number in frame 2
                txptr->tail[1] = rfpi[3];                                           // last 20 bit of the rfpi
                txptr->tail[2] = rfpi[4];                                           // last 20 bit of the rfpi
                // no emission multiframe countdown
                txptr->tail[3] = MAC_PT_INFO_TYPE_BEARER_HANDOVER_REPLACEMENT_INFORMATION 
                               | MAC_PT_BEARER_HANDOVER_REPLACEMENT_INFORMATION_INFO_TYPE_MULTIFRAME_COUNTDOWN;
                if ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN_ABORT)
                    txptr->tail[4] = NO_EMISSION_COUNTDOWN_ABORT_VALUE;
                else
                    txptr->tail[4] = noEmissionSet.counter;
                
#ifdef STUB_DEBUG_XBC
                PRINTF( "no emission countdown %d, %d\n", txptr->tail[4], BroadCastBearerCarrier);
#endif
            }
            
            if ( !noEmissionSet.counter)
            {
                if ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN_ABORT)
                {
#ifdef STUB_DEBUG_XBC
                    PRINTF( "no emission aborted\n");
#endif
                    noEmissionSet.state = NO_EMISSION_STATE_IDLE;
                }
                else
                {
#ifdef STUB_DEBUG_XBC
                    PRINTF( "no emission active s %d, c %d\n", CurrentSlot, BroadCastBearerCarrier);
#endif
                    noEmissionSet.leadDummyBearerSlotNumber = CurrentSlot;
                    noEmissionSet.state                     = NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER;
                }
            }
            break;
        }
        // fall through
        goto DoDefaultMultiframeProcess;

      case 2 :
        if ( ( noEmissionSet.state == NO_EMISSION_STATE_COUNTDOWN)
          && ( noEmissionSet.counter != NO_EMISSION_COUNTDOWN_COUNT))
        {
            txptr->head = MAC_HDR_PT;
            txptr->tail[0] = MAC_PT_HDR_ZERO_LENGTH_PAGE | ( rfpi[2] & 0x0F);   // zero length page header
            txptr->tail[1] = rfpi[3];                                           // last 20 bit of the rfpi
            txptr->tail[2] = rfpi[4];                                           // last 20 bit of the rfpi
            // no emission idle scan carrier number
            txptr->tail[3] = MAC_PT_INFO_TYPE_BEARER_HANDOVER_REPLACEMENT_INFORMATION 
                           | MAC_PT_BEARER_HANDOVER_REPLACEMENT_INFORMATION_INFO_TYPE_IDLE_SCAN_CARRIER_NUMBER;
            txptr->tail[4] = BroadCastBearerCarrier;
            break;
        }
        // fall through
#endif

      default:
      DoDefaultMultiframeProcess:
         if (!(FrameNumber & 1)) {
            goto RFPircSetNt;
         }
         #ifdef PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC
         else if((FpSdPtr->bSendDummyPositionCnt) && (FrameNumber == 15)) {
            FpSdPtr->bSendDummyPositionCnt--;
            txptr->head = MAC_HDR_PT;
            txptr->tail[0] = (uint8) (rfpi[2]&0x0f);      //Zero length page header
            txptr->tail[1] = rfpi[3];      // Last 20 bit of the rfpi.
            txptr->tail[2] = rfpi[4];      // Last 20 bit of the rfpi.
            //Send: Dummy or C/L bearer position info
            txptr->tail[3] = (uint8) ((BroadCastBearerSlot)|0x50);
            txptr->tail[4] = BroadCastBearerCarrier;
         }
         #endif
         else if (BsTxFlag || ((FrameNumber == 15) && 
            (!(BroadCastInfoCycle & 0x1)))) {
            txptr->head = MAC_HDR_PT;
            memcpy(txptr->tail, PtTxPacket, 5);
         } else {
            goto RFPircSetNt;
         }
         break;
   }
}

void fp_xbc_ReplaceDummyBearerToTransportBearerIfAppropriate( uint8 currentSlot, FpMacIntStructType *fpSdPtr)
{
#ifdef undef
    uint8 slotIndex;
    uint8 availableFreeBearerSlots = 0;

    for (slotIndex = 0; slotIndex < MAX_SLOT_INDEX; slotIndex++)
        if ( fp_xbc_XbcState[slotIndex] == xbc_state_IRC)
            availableFreeBearerSlots++;
#endif
    
    // See if wee are going to close the dummy.
    if ( ( ( fp_xbc_XbcState[GET_INDEX_FROM_SLOT( BroadCastBearerSlot)] == xbc_state_DBC)
        #ifdef USA_DECT
        || ( fp_xbc_XbcState[GET_INDEX_FROM_SLOT( BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi_SuspendDummy)
        #endif
        || ( fp_xbc_XbcState[GET_INDEX_FROM_SLOT( BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi))
#ifdef undef
        && ( availableFreeBearerSlots < 2)
#endif
        )
    {
        // Close the dummy bearer.
      
#ifdef STUB_DEBUG_XBC
        if ( BroadCastBearerSlot != currentSlot)
            PRINTF( "INFO Dummy Bearer changed 2 old:%d,%d new:%d,%d\n", BroadCastBearerSlot, BroadCastBearerCarrier, currentSlot, fpSdPtr->rfcarrier);
#endif        
        BroadCastBearerSlot    = currentSlot;
        BroadCastBearerCarrier = fpSdPtr->rfcarrier;
    }
}

#ifdef USE_DECT_MONITOR
void fp_xbc_PeekHold (uint8 carrier)
{
  /* 
   * Peak-Hold-Prinzip, wenn neuer peak halten und hold_cnt runterzählen, 
   * dann peak automatisch mit jedem Aufruf runterzählen
   * jeder neue Peak setzt cnt auf HOLD_CNT_RESET */ 
  
  if (!SYNC_OK) {
    uint8 rssi;

    rssi = build_fp_GetRssi (CurrentSlot + NUMBER_OF_SLOTS);
    if (monitor_carrier_interference[carrier].peak < rssi) {
      monitor_carrier_interference[carrier].peak = rssi;
      monitor_carrier_interference[carrier].hold_cnt = HOLD_CNT_RESET;
    } else if (!monitor_carrier_interference[carrier].hold_cnt &&
        monitor_carrier_interference[carrier].peak) { 
      monitor_carrier_interference[carrier].peak--;
    }
  }
  if (monitor_carrier_interference[carrier].hold_cnt) {
    monitor_carrier_interference[carrier].hold_cnt--;
  }
}
#endif

uint8 macHeaderTraceModuloNT = 0;

#ifdef STUB_TRACE_MAC_LAYER
void SC_MAC_StoreSlotDataTraceSets( uint8 instanceIndex, BurstDataStruc XDATA *rxDataPtr, BurstDataStruc XDATA *txDataPtr, uint8 resolvingFlags)
{
    if ( frameDataTraceEnable)
    {
        uint8 slotDataSetsValid = frameDataTraceSet.slotDataSetsValid;
        
        if ( rxDataPtr && ( slotDataSetsValid < 12))
        {
            frameDataTraceSet.slotData[slotDataSetsValid].length              = sizeof( struct SC_MAC_SlotDataTraceSet) - 1;
            frameDataTraceSet.slotData[slotDataSetsValid].indexSlotNumberDiv2 = ( GET_SLOT_FROM_INDEX( instanceIndex) + NUMBER_OF_SLOTS) >> 1;
            frameDataTraceSet.slotData[slotDataSetsValid].phase               = 0;
            frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags      = resolvingFlags;
            
            if ( SYNC_OK)
            {
                frameDataTraceSet.slotData[slotDataSetsValid].phase           = PHASE;
                frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_SFIELD_VALID_RESOLVED;
            }

            if ( A_CRC_OK)
                frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags |= CS_MAC_SLOT_DATA_TRACE_AFIELD_VALID_CRC_RESOLVED;
                            
            frameDataTraceSet.slotData[slotDataSetsValid].carrier = FpSlotData[instanceIndex].rfcarrier;

            memcpy( frameDataTraceSet.slotData[slotDataSetsValid].aFieldData, &( rxDataPtr->head), 6);

            // reduce trace depth in case of specific MAC elements
            switch ( rxDataPtr->head & MAC_HDR_MSK)
            {
                case MAC_HDR_CT_0 :
                case MAC_HDR_CT_1 :
                    frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                    break;

                case MAC_HDR_NT :
                    if ( ( macHeaderTraceModuloNT++ % 10)
                      && !memcmp( rxDataPtr->tail, rfpi, 5)
                      && !( rxDataPtr && !txDataPtr))
                        frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                    break;
            }

            slotDataSetsValid++;
        }
        
        if ( txDataPtr && ( slotDataSetsValid < 12))
        {
            frameDataTraceSet.slotData[slotDataSetsValid].length              = sizeof( struct SC_MAC_SlotDataTraceSet) - 1;
            frameDataTraceSet.slotData[slotDataSetsValid].indexSlotNumberDiv2 = GET_SLOT_FROM_INDEX( instanceIndex) >> 1;
            frameDataTraceSet.slotData[slotDataSetsValid].phase               = 0;
            frameDataTraceSet.slotData[slotDataSetsValid].resolvingFlags      = resolvingFlags | CS_MAC_SLOT_DATA_TRACE_TX_FROM_HERE;
            
            frameDataTraceSet.slotData[slotDataSetsValid].carrier = FpSlotData[instanceIndex].rfcarrier;

            memcpy( frameDataTraceSet.slotData[slotDataSetsValid].aFieldData, &( txDataPtr->head), 6);

            // reduce trace depth in case of specific MAC elements
            switch ( txDataPtr->head & MAC_HDR_MSK)
            {
                case MAC_HDR_CT_0 :
                case MAC_HDR_CT_1 :
                    frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                    break;

                case MAC_HDR_NT :
                    if ( macHeaderTraceModuloNT++ % 10)
                        frameDataTraceSet.slotData[slotDataSetsValid].length = sizeof( struct SC_MAC_SlotDataTraceSet) - 6;
                    break;
            }

            slotDataSetsValid++;
        }
            
        frameDataTraceSet.slotDataSetsValid = slotDataSetsValid;
    }
}
#endif

uint8 fp_xbc_GetSlotsActiveOnCcfId( uint8 bCcfId)
{
    uint8 indexSlot;
    uint8 activeSlotCount = 0;

    for ( indexSlot = 0; indexSlot < MAX_SLOT_INDEX; indexSlot++) 
    {
        if ( ( fp_xbc_XbcState[indexSlot] >= xbc_state_ADVANCED_ATTRIBUTES)
          && ( FpSlotData[indexSlot].bCcfId == bCcfId))
            activeSlotCount++;
    }

    return activeSlotCount;
}

void fp_xbc_CopySlotConfiguration( uint8 toSlotIndex, uint8 fromSlotIndex, void *FpCcfDataPtr)
{
    FpMacIntStructType *FpSdPtrToBearer   = &FpSlotData[toSlotIndex];
    FpMacIntStructType *FpSdPtrFromBearer = &FpSlotData[fromSlotIndex];

#if !defined(AVM_PRODTEST)
    SET( FpSdPtrToBearer->bFlags, FpSdPtrFromBearer->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE
                                                              | XBC_FLAGS_ENCRYPTION_KEY_AVAILABLE));
    if ( !( FpSdPtrToBearer->bFlags & XBC_FLAGS_LONG_SLOT)) 
        SET( FpSdPtrToBearer->bFlags, FpSdPtrFromBearer->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING
                                                                  | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                  | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX));
#endif

    // copy buffer pointers and PCM slot bit from the old slot/bearer
    FpSdPtrToBearer->rxPayloadBuffer    = FpSdPtrFromBearer->rxPayloadBuffer; 
    FpSdPtrToBearer->txPayloadBuffer    = FpSdPtrFromBearer->txPayloadBuffer; 
    FpSdPtrToBearer->pcmSlotNumber      = FpSdPtrFromBearer->pcmSlotNumber; 
    FpSdPtrToBearer->usedPcmSlotMaskBit = FpSdPtrFromBearer->usedPcmSlotMaskBit;

    // copy encryptions key from handovered bearer
    build_fp_CopyEncryptionKey( toSlotIndex, fromSlotIndex);

    // is this a handover of an encrypted bearer?
    if ( ( ( FpCcfDataType *)FpCcfDataPtr)->bCcfFlags & CCF_FLAGS_ENCRYPTION_ACTIVE)
    {
        build_fp_EnableEncryption( GET_SLOT_FROM_INDEX( toSlotIndex));
        build_fp_EnableEncryption( GET_SLOT_FROM_INDEX( toSlotIndex) + NUMBER_OF_SLOTS);
    }
}

void Fp_xbc_task(BurstDataStruc XDATA *RxPtr, BurstDataStruc XDATA *TxPtr)
{
   BIT Cf_Q2_Patt = 0;
#ifdef STUB_TRACE_MAC_LAYER
   uint8 slotHotPreProcessing = 0;
#endif
#ifdef NO_EMISSION_MODE_FEATURE
   uint8 noEmissionTraceFlags = NO_EMISSION_TRACE_FLAGS_NONE;
#endif
   uint8 suspendAFieldTXProcessing = 0;
   
   FpSdPtr = &FpSlotData[CurrentSlotIndex];
             
#ifdef USE_DECT_MONITOR
   // evaluate the frequencies only in the savest slots in the back of the rx side
   if ( ( CurrentSlotIndex >= rxSlotsInOperationTagged) || ( CurrentSlotIndex == 5)) 
     fp_xbc_PeekHold (FpSdPtr->rfcarrier);
#endif
   /*--- build_fp_SetSyncPosition(CurrentSlot); ---*/
               
#ifdef STUB_TRACE_MAC_LAYER
    // is slot hot pre processing?
    switch ( fp_xbc_XbcState[CurrentSlotIndex])
    {
        case xbc_state_DBC :
        case xbc_state_DBC_MeassureRssi :
        case xbc_state_DBC_LastMinuteRssiScan :
        case xbc_state_DBC_RELEASE_1 :
        case xbc_state_DBC_RELEASE_2 :
        case xbc_state_REQUEST_DBC :
        case xbc_state_DBC_RELEASE_3 :
        case xbc_state_DBC_RELEASE_4 :
        case xbc_state_DBC_RELEASE_5 :
            slotHotPreProcessing++;
        case xbc_state_ADVANCED_ATTRIBUTES :
        case xbc_state_TBC :
        case xbc_state_SEND_SECOND_RELEASE_1 :
        case xbc_state_BASIC_ATTRIBUTES :
            slotHotPreProcessing++;
            break;
    }
#endif

   switch(fp_xbc_XbcState[CurrentSlotIndex])
   {
      case xbc_state_IRC:
#ifdef NO_EMISSION_MODE_FEATURE
        switch ( noEmissionSet.state)
        {
            case NO_EMISSION_STATE_ACTIVE_SCAN :
                if ( A_CRC_OK
                  && ( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_NT)
                  && !memcmp( RxPtr->tail, rfpi, 5))
                {
#ifdef STUB_DEBUG_XBC
                    PRINTF( "no emission wakeup from PT s %d, c %x\n", CurrentSlot, BroadCastBearerCarrier);
#endif
                    // recover slot to normal operation 
                    build_fp_PatchRxSAField( CurrentSlot + NUMBER_OF_SLOTS, RECEIVE_MODE_STANDARD);
                    FpSdPtr->rfcarrier = primrecvcarrier;
                    
                    // go to wakeup
                    noEmissionSet.counter = NO_EMISSION_WAKEUP_COUNT;
                    noEmissionSet.state   = NO_EMISSION_STATE_WAKEUP_REQUESTED;
    
                    noEmissionTraceFlags |= NO_EMISSION_TRACE_FLAG_WAKEUP_TRIGGER;
                }
                else
                {
                    // enable no emission scan slot
                    build_fp_PatchRxSAField( CurrentSlot + NUMBER_OF_SLOTS, RECEIVE_MODE_LOCK_NEW);
                    FpSdPtr->rfcarrier = BroadCastBearerCarrier;
                }
                build_fp_SetFrequency( FpSdPtr->rfcarrier, FREQ_RX);
                break;
            
            case NO_EMISSION_STATE_WAKEUP_REQUESTED :
            case NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM :
            case NO_EMISSION_STATE_WAKEUP_SLOTZERO :
                // recover slot to normal operation 
                build_fp_PatchRxSAField( CurrentSlot + NUMBER_OF_SLOTS, RECEIVE_MODE_STANDARD);
                FpSdPtr->rfcarrier = primrecvcarrier;
                build_fp_SetFrequency( FpSdPtr->rfcarrier, FREQ_RX);
                break;
            
            default :
#endif
                // if there  is something "like" DECT, but not valid: expand the rx-frame-half tagging
                if ( 0 && SYNC_OK && !A_CRC_OK)
                {
#ifdef STUB_DEBUG_XBC
                    // PRINTF( "sync ok but acrc not 0x%x %d\n", SYNC_OK, CurrentSlot);
#endif
                    rxSlotsPredictiveProtectionCount = 20;
                }

                /*--- build_fp_ResetSyncPosition(CurrentSlot); ---*/
                #if defined (CATIQ) || defined(PROTOCOL_DOUBLE_SLOT)
                if ( A_CRC_OK)
                #else
                if ( A_X_CRC_OK)
                #endif
                {
                   label_State_IRC_State:

                   // Test for first Mt MAC layer control, see 7.1.2.
                   if ( ( RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT_FIRST_PP)
                   {
                      /*--- BIT bConnectTxAudio = FALSE; ---*/

#if defined(STUB_DEBUG_XBC) || defined(AVM_PRODTEST)
#if ( defined (SC14488) || defined (SC14441))
                      PRINTF ("MacRcv (First): [%*B], slot %u, chan %u, ph: %u\n", 
                         6, &RxPtr->head, (uint16)CurrentSlot, FpSdPtr->rfcarrier,
                         FpSuperBankPtr->ReceiveData.Phase);
#else
                      PRINTF ("MacRcv (First): [%*B], slot %u, chan %u\n", 
                         6, &RxPtr->head, (uint16)CurrentSlot, FpSdPtr->rfcarrier);
#endif
#endif
#ifdef ULE_FEATURE
                        if ( RxPtr->tail[0] == 0xA1)
                        { 
                            build_fp_BuildFullTxSlot( ( uint8)( CurrentSlot), FpSdPtr->rfcarrier, BFIELD_MUTE | BFIELD_ENC_OFF);
                            TxPtr->head = 0xE1;
                            TxPtr->tail[0] = 0xAF;

                            memcpy(&FpSdPtr->FmidPmid[0], (uint8 *) &RxPtr->tail[1], 4); 
                            memcpy( &( TxPtr->tail[1]), &FpSdPtr->FmidPmid[0], 4);

                            PRINTF( "MacRcv ULE [B: %*B]\n", 40, build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer));
                            PRINTF( "MacSend ULE : [%*B]\n", 6, &TxPtr->head);

                            // ULE burst has ended, so set rx to next primary receive carrier
                            FpSdPtr->rfcarrier = primrecvcarrier;
                            build_fp_SetFrequency( FpSdPtr->rfcarrier, FREQ_RX);
                        }
                        else
#endif // ifdef ULE_FEATURE
                      if ( ( RxPtr->tail[0] == ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_ACCESS_REQ)) 
                        || ( RxPtr->tail[0] == ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ))
                        || ( RxPtr->tail[0] == ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_ACCESS_REQ)) 
                        || ( RxPtr->tail[0] == ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_BEARER_HANDOVER_REQ))
#ifdef ULE_FEATURE
                        || ( RxPtr->tail[0] == 0xA0)
#endif // ifdef ULE_FEATURE
                         )
                      {
                            // Check FMID (ignore lowest bit rpn)
                            if ( ( RxPtr->tail[1] == fmid[0]) && ( ( RxPtr->tail[2] & 0xE0) == ( fmid[1] & 0xE0)))
                            {
                                FpCcfDataType XDATA *FpCcfDataPtr;
                                uint8               Bfield = BFIELD_MUTE;
                                FpMacIntStructType  XDATA * XDATA FpSdPtrOldBearer = 0;

                                // FMID ok
                                if ( ( RxPtr->tail[2] & 0x0F) <= 0x0B) 
                                {
                                    FpSdPtr->bCcfId = ( uint8)( RxPtr->tail[4] & 0x0F);
                                    
                                    // Check on the ID
                                    if ( RxPtr->tail[3] == 0x11)
                                    {
                                        if ( FpSdPtr->bCcfId > ( PROJCFG_FP_CCF_INSTANCES - 1)) 
                                        {
#ifdef STUB_DEBUG_XBC
                                            PRINTF ("MAC: id exceeds limit %x\n", FpSdPtr->bCcfId);
#endif
                                            break;
                                        }

                                        availableHandsetMask |= ( 0x01 << FpSdPtr->bCcfId);
#ifdef STUB_DEBUG_XBC
                                        PRINTF("MAC: handset mask 0x%02x\n", availableHandsetMask);
#endif
                                    }
                                    else
#ifdef ULE_FEATURE
                                        FpSdPtr->bCcfId = 0;
#endif
#ifndef ULE_FEATURE
                                    {
#ifdef STUB_DEBUG_XBC
                                        PRINTF ("MAC: id exceeds limit %*B\n", 3, &RxPtr->tail[2]);
#endif
                                        break;
                                    }
#endif
                                } 
                                else if ( ( RxPtr->tail[2] & 0x0F) == 0x0E) 
                                    FpSdPtr->bCcfId = 0;
                                else 
                                {
#ifdef STUB_DEBUG_XBC
                                    PRINTF("MAC: ill id: %x\n", RxPtr->tail[2]&0x0f);
#endif
                                    break;
                                }

                               FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];

                               FpSdPtr->bFlags             &= XBC_FLAGS_ANTENNA;        // Clear all flags, execpt the antenna.
                               FpSdPtr->bCommandFlags      = 0;                         // Clear all flags.
                               FpSdPtr->operationFlags     = XBC_OPERATION_FLAGS_NONE;  // Clear all flags.

                               if ( ( ( ( RxPtr->tail[0]) & MAC_MT_CMD_MSK) == MAC_MT_CMD_ACCESS_REQ) 
#ifdef ULE_FEATURE
                                 || ( ( ( RxPtr->tail[0]) & MAC_MT_CMD_MSK) == 0xA0)
#endif // ifdef ULE_FEATURE
                                  )
                               {
                                  // ACCESS_REQUEST

                                  // check if protable part entity is unused
                                  if ( ( FpCcfDataPtr->State != STATE_CCF_UNUSED) || fp_xbc_GetSlotsActiveOnCcfId( FpSdPtr->bCcfId))
                                  {
#ifdef STUB_DEBUG_XBC
                                    PRINTF( "ACCESS, Id %d in use (%d,%d)\n", FpSdPtr->bCcfId, FpCcfDataPtr->State, fp_xbc_GetSlotsActiveOnCcfId( FpSdPtr->bCcfId));
#endif
                                    break;
                                  }

                                  // FpSdPtr->bFlags             &= XBC_FLAGS_ANTENNA;    // Clear all flags, execpt the antenna.
                                  // FpSdPtr->bCommandFlags      = 0;                     // Clear all flags.
                                  // FpSdPtr->operationFlags     = 0;                     // Clear all flags.
                                  FpSdPtr->usedPcmSlotMaskBit = 0;
                                  FpCcfDataPtr->bCcfFlags     = 0;                     // Clear all flags
                                  FpCcfDataPtr->bPrevSlot     = CurrentSlot;

                                  SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SETUP_FIRST_OTHER);

                                  // Don't start the quality measurament.
                                  FpSdPtr->QualityCount = 0;  // Set the quality parameters to disable.
                                  FpSdPtr->QualitySum = 0;
                                  FpSdPtr->SyncCount = XBC_SYNC_MIN_LEVEL;
                                  CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_QUALITY_CONTROL);
#ifdef USE_DECT_MONITOR
                                  fp_csf_monitor_reset_conn_status (FpSdPtr->bCcfId, 1);
#endif
                               } else {
                                  // BEARER HANDOVER
                                  
                                  // check if handover is not allready in progress
                                  if ( ( FpCcfDataPtr->State != STATE_CCF_ACTIVE) || ( fp_xbc_GetSlotsActiveOnCcfId( FpSdPtr->bCcfId) > 1))
                                  {
#ifdef STUB_DEBUG_XBC
                                    PRINTF( "HANDOVER, Id %d allready in handover (%d,%d)\n", FpSdPtr->bCcfId, FpCcfDataPtr->State, fp_xbc_GetSlotsActiveOnCcfId( FpSdPtr->bCcfId));
#endif
                                    break;
                                  }

                                  // FpSdPtr->bCommandFlags = 0;
                                  // FpSdPtr->bFlags &= XBC_FLAGS_ANTENNA;    // Clear all flags, execpt the antenna.
                                  /* Flags: delay for an extra other msg with respect to 300175-3 10.5.1.2.1 */
                                  /* to avoid telling upper layer codec change to early */
                                  /* when handset releases after first other */
                                  SET( FpSdPtr->bCommandFlags, COMMAND_FLAGS_HANDOVER_FIRST_OTHER);

#ifdef undef
                                  // Connect the Tx audio.
                                  bConnectTxAudio = TRUE;
#endif

                                  // Start the quality measurament.
                                  FpSdPtr->QualityCount = 8;  // Set the quality parameters to start automatic.
                                  FpSdPtr->QualitySum = 0;
                                  FpSdPtr->SyncCount = XBC_SYNC_MIN_LEVEL;
                                  SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_QUALITY_CONTROL);

                                  if ( FpCcfDataPtr->bSlot != 0xff) {

                                      FpSdPtrOldBearer = &FpSlotData[GET_INDEX_FROM_SLOT(FpCcfDataPtr->bSlot)];
/*                                    
                                    // do copy at first other!
                                    // copy buffer pointers and PCM slot bit from the old slot/bearer
                                    FpSdPtr->rxPayloadBuffer    = FpSdPtrOldBearer->rxPayloadBuffer; 
                                    FpSdPtr->txPayloadBuffer    = FpSdPtrOldBearer->txPayloadBuffer; 
                                    FpSdPtr->pcmSlotNumber      = FpSdPtrOldBearer->pcmSlotNumber; 
                                    FpSdPtr->usedPcmSlotMaskBit = FpSdPtrOldBearer->usedPcmSlotMaskBit;
*/                                    
                                    
                                    if ( ( RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_LONG_SLOT) 
                                    {
                                        if ( !( FpSdPtrOldBearer->bFlags & XBC_FLAGS_LONG_SLOT)) 
                                        {
                                            // full->long
                                            SET( FpSdPtrOldBearer->bFlags, XBC_FLAGS_SLOT_CHANGE);
                                        
                                            // reset buffer once more if this is the switch back from full-data to long-audio
                                            if ( FpSdPtrOldBearer->bFlags & XBC_FLAGS_LONG_SLOT_BACKUP)
                                                build_fp_MuteTxBuffer( FpSdPtr->txPayloadBuffer);
                                        }
                                    } 
                                    else
                                    {
                                        if ( FpSdPtrOldBearer->bFlags & XBC_FLAGS_LONG_SLOT) 
                                        {
                                            // long->full
                                            SET( FpSdPtrOldBearer->bFlags, XBC_FLAGS_SLOT_CHANGE);
                                        }
                                        else
                                        {
                                            // full->full: keep long slot backup state for new slot if set 
                                            SET( FpSdPtr->bFlags, FpSdPtrOldBearer->bFlags & XBC_FLAGS_LONG_SLOT_BACKUP);
                                        }
                                    }
/*
#if !defined(AVM_PRODTEST)
                                    SET( FpSdPtr->bFlags, FpSdPtrOldBearer->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING
                                                                                     | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                                     | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX
                                                                                     | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE
                                                                                     | XBC_FLAGS_ENCRYPTION_KEY_AVAILABLE));
#endif
*/
                                    // Start the quality measurament on the old bearer.
                                    FpSdPtrOldBearer->QualityCount = 8;
                                    FpSdPtrOldBearer->QualitySum = 0;
                                    SET(FpSdPtrOldBearer->bCommandFlags, COMMAND_FLAGS_QUALITY_CONTROL);
                                    
                                    build_fp_CopyEncryptionKey( CurrentSlotIndex, GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot));
                                  }
#ifdef USE_DECT_MONITOR
                                  FpCcfDataPtr->handover++;
#endif
                               }

                               // get a copy of PT identity
                               memcpy(&FpSdPtr->FmidPmid[0], 
                                 (uint8 *) &RxPtr->tail[1], 4); 

                               if ((RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_LONG_SLOT) {
                                  SET( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT);
                                  Bfield |= BFIELD_SLOT_LONG;
#ifdef MAC_TRACE
                               } else {
                                  SaveSlot = CurrentSlot;
                                  SaveCnt = 0x20;
#endif
                               }

                                build_fp_BuildFullTxSlot( ( uint8)( CurrentSlot), FpSdPtr->rfcarrier, Bfield | BFIELD_ENC_OFF);
                                build_fp_BuildFullRxSlot( ( uint8)( CurrentSlot + NUMBER_OF_SLOTS), FpSdPtr->rfcarrier, Bfield);
                                build_fp_EnableScrambler( CurrentSlot);
                               
#ifdef ULE_FEATURE
                               if ( RxPtr->tail[0] == 0xA0)
                               { 
                                    build_fp_ConnectRxAudio( CurrentSlot, 
                                                             0, // scan with full slots 
                                                             ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) | AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA);
                                   TxPtr->head = 0xC1;
                                   TxPtr->tail[0] = 0xA1;
                                   memcpy( &( TxPtr->tail[1]), &FpSdPtr->FmidPmid[0], 4);

                                   PRINTF( "MacSend ULE : [%*B]\n", 6, &TxPtr->head);
                               }
                               else
#endif // ifdef ULE_FEATURE
                                    // Send bearer confirm.
                                    /* Spec: answer with the same BA field bits in the first message */
                                    fp_xbc_SendMtMessage( TxPtr, 
                                                          MAC_HDR_MT | Q2 | (RxPtr->head & MAC_B_FIELD_MSK), 
                                                          ( RxPtr->tail[0] & MAC_MT_HDR_MASK) | MAC_MT_CMD_BEARER_CFM);  


                                if ( ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) &&
                                     /* testweise, um zu sehen, ob damit das Zirpgeraeusch in Zeiten des Tx-Ruhebuffers behoben ist */
                                     ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) )
                                {
                                    union SC_MAC_RepeaterReq  *rxPayloadBufferPtr = ( union SC_MAC_RepeaterReq *)build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer);
                                    union SC_MAC_RepeaterConf *txPayloadBufferPtr = ( union SC_MAC_RepeaterConf *)build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);
                                    uint16 crc16;
                                    
                                    if ( ( ( ( ( uint16)rxPayloadBufferPtr->data[38] << 8) | rxPayloadBufferPtr->data[39]) == ( CalcCrc16( 0, ( uint8 *)rxPayloadBufferPtr, 38) ^ 0x0001))
                                      && rxPayloadBufferPtr->length)
                                    {   
                                        uint8 accountIndex = 0xFF;

                                        memset( ( uint8 *)txPayloadBufferPtr, 0, 40);
                                        txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_UNSUPPORTED_COMMAND;
                                        
                                        switch ( rxPayloadBufferPtr->command)
                                        {
                                            case SC_MAC_REPEATER_REGISTER_REQ :
                                                {
                                                    uint8 operationFlags = 0;

                                                    txPayloadBufferPtr->length     = sizeof( struct SC_MAC_RepeaterRegisterOldConf) - 1;
                                                    txPayloadBufferPtr->command    = SC_MAC_REPEATER_REGISTER_CONF;
                                                    txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED_WAIT;
                                                    if ( fpCcfRepeaterAccountMaintainedMask == 0x3F)
                                                        txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED;
        
                                                    // repeater accounted?
                                                    for ( accountIndex = 0; accountIndex < SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS; accountIndex++)
                                                        if ( !memcmp( rxPayloadBufferPtr->reg.rfpi, fpCcfRepeaterAccount[accountIndex].rfpi, 5))
                                                        {
                                                            txPayloadBufferPtr->reg.assignedRepeaterNumber = accountIndex + 2;
                                                            operationFlags |= RFPI_OPERATION_IND_FLAG_REFRESHED;
                                                            break;
                                                        }

                                                    // repeater is not accounted, but fp is currently enrolling?
                                                    if ( !txPayloadBufferPtr->reg.assignedRepeaterNumber && ( bFixedPartCap[4] & 0x08))
                                                    {
                                                        txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_REGISTER_OUT_OF_ACCOUNTS;
                                                        for ( accountIndex = 0; accountIndex < SC_MAC_NUMBER_OF_REPEATER_ACCOUNTS; accountIndex++)
                                                            if ( !memcmp( fpCcfRepeaterAccount[accountIndex].rfpi, "\x00\x00\x00\x00\x00", 5))
                                                            { 
                                                                memcpy( fpCcfRepeaterAccount[accountIndex].rfpi, rxPayloadBufferPtr->reg.rfpi, 5);
                                                                txPayloadBufferPtr->reg.assignedRepeaterNumber = accountIndex + 2;
                                                                break;
                                                            }       
                                                    }
        
                                                    // repeater assigned?
                                                    if ( txPayloadBufferPtr->reg.assignedRepeaterNumber)
                                                    {
                                                        RfpiIndType *newMail = ( RfpiIndType *)AllocateMailPacket( UI_TASK, sizeof( RfpiIndType));

                                                        // store repeater RFPI in driver
                                                        newMail->Primitive          = RFPI_IND;
                                                        newMail->rfpiType           = RFPI_TYPE_REPEATER;
                                                        newMail->rfpiOperationFlags = operationFlags;
                                                        newMail->rfpiInstance       = accountIndex;
                                                        memcpy( newMail->rfpi, fpCcfRepeaterAccount[accountIndex].rfpi, 5);
                                                        if ( rxPayloadBufferPtr->length >= ( sizeof( struct SC_MAC_RepeaterRegisterReq) - 1))
                                                        {
                                                            memcpy( newMail->rfpiVersion, rxPayloadBufferPtr->reg.version, 4);
                                                            newMail->rfpiFlags = rxPayloadBufferPtr->reg.flags;
                                                        }
                                                        else
                                                        {
                                                            memcpy( newMail->rfpiVersion, "\01\x80\x00\x00", 4);
                                                            newMail->rfpiFlags = RFPI_FLAGS_LONG_SLOTS_SUPPORTED;
                                                        }
                                                        DeliverMail( ( uint8 *)newMail);
                                                        
                                                        // reset cipher key
                                                        memcpy( fpCcfRepeaterAccount[accountIndex].dckToRepeater, "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF", 8);
                                                        
                                                        // has repeater authentication with rs requested?
                                                        if ( rxPayloadBufferPtr->length >= ( sizeof( struct SC_MAC_RepeaterRegisterReq) - 1))
                                                        {
                                                            MmExtAuthAndCipherKeyReqType *authMail = ( MmExtAuthAndCipherKeyReqType *)AllocateMailPacket( FP_MM_TASK, sizeof( MmExtAuthAndCipherKeyReqType));
                                                            
                                                            // answer the rs with a generated rand
                                                            txPayloadBufferPtr->length = sizeof( struct SC_MAC_RepeaterRegisterConf) - 1;
                                                            *( ( uint32 *)&txPayloadBufferPtr->reg.randValue[0]) = ~w32MultiFrameAndFrameNo;
                                                            *( ( uint32 *)&txPayloadBufferPtr->reg.randValue[4]) = w32MultiFrameAndFrameNo;
                                                            
                                                            // send rs and rand to upper layers to authenticate and get cipher key
                                                            authMail->PrimitiveIdentifier = MM_EXT_AUTH_AND_CIPHER_KEY_REQ;
                                                            authMail->instance            = accountIndex;
                                                            if ( bFixedPartCap[4] & 0x08)
                                                                authMail->authType = 0; // auth and cipher
                                                            else
                                                                authMail->authType = 1; // cipher only
                                                            memcpy( authMail->rsValue, rxPayloadBufferPtr->reg.rsValue, 8);
                                                            memcpy( authMail->randValue, txPayloadBufferPtr->reg.randValue, 8);
                                                            DeliverMail( ( uint8 *)authMail);
                                                        }
                                                                
                                                        fpCcfRepeaterAccountActiveMask |= ( 1 << accountIndex);
                                                        txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_OK;
                                                    }
                                                }              
                                                break;
                                            
                                            case SC_MAC_REPEATER_FIXED_PART_INFORMATION_REQ :
                                                txPayloadBufferPtr->length         = sizeof( struct SC_MAC_RepeaterFixedPartInfoConf) - 1;
                                                txPayloadBufferPtr->command        = SC_MAC_REPEATER_FIXED_PART_INFORMATION_CONF;
                                                // txPayloadBufferPtr->repeaterNumber = 0;
                                                txPayloadBufferPtr->returnCode     = SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED_WAIT;
                                                if ( fpCcfRepeaterAccountMaintainedMask == 0x3F)
                                                    txPayloadBufferPtr->returnCode = SC_MAC_REPEATER_RETURN_CODE_NOT_ACCOUNTED;
                                                
                                                // repeater accounted?
                                                if ( ( rxPayloadBufferPtr->repeaterNumber >= 2) 
                                                  && ( rxPayloadBufferPtr->repeaterNumber <= 7)
                                                  && !memcmp( rxPayloadBufferPtr->info.rfpi, fpCcfRepeaterAccount[rxPayloadBufferPtr->repeaterNumber-2].rfpi, 5))
                                                {
                                                    // check for identic authentication/cipher result
                                                    if ( ( rxPayloadBufferPtr->length >= ( sizeof( struct SC_MAC_RepeaterFixedPartInfoReq) - 1))
                                                      && memcmp( fpCcfRepeaterAccount[rxPayloadBufferPtr->repeaterNumber-2].resToRepeater, "\x00\x00\x00\x00", 4)
                                                      && memcmp( rxPayloadBufferPtr->info.resValue, fpCcfRepeaterAccount[rxPayloadBufferPtr->repeaterNumber-2].resToRepeater, 4))
                                                    {
                                                        fpCcfRepeaterAccountActiveMask &= ~( 1 << ( rxPayloadBufferPtr->repeaterNumber - 2));
                                                        break;
                                                    }                                                    
                                                     
                                                    accountIndex = rxPayloadBufferPtr->repeaterNumber - 2;

                                                    if ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_ENCRYPTION_ACTIVE)
                                                        txPayloadBufferPtr->info.flags |= SC_MAC_REPEATER_FLAG_ENCRYPTION_ACTIVE;
                                                    if ( FpSdPtrOldBearer && ( FpSdPtrOldBearer->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)))
                                                        txPayloadBufferPtr->info.flags |= SC_MAC_REPEATER_FLAG_PROTECTED_DATA_DLC;
                                                    memcpy( txPayloadBufferPtr->info.cipherKey, FpDectBmcDataRam( SlotBank[CurrentSlotIndex]).ControlDataField.CK, DCK_LEN);
                                                    if ( FpSdPtr->bCcfId)
                                                        memcpy( txPayloadBufferPtr->info.authKeyStream, fpCcfRepeaterData[FpSdPtr->bCcfId-1].authKeyStream, UAK_LEN);
                                            
                                                    txPayloadBufferPtr->repeaterNumber = rxPayloadBufferPtr->repeaterNumber;
                                                    txPayloadBufferPtr->returnCode     = SC_MAC_REPEATER_RETURN_CODE_OK;
                                                }
                                                break;
                                        }

                                        crc16 = CalcCrc16( 0, ( uint8 *)txPayloadBufferPtr, 38) ^ 0x0001;
                                        txPayloadBufferPtr->data[38] = ( uint8)( crc16 >> 8);
                                        txPayloadBufferPtr->data[39] = ( uint8)( crc16 & 0xFF);
                                        
                                        build_fp_ConnectTxAudio( CurrentSlot, 
                                                                 FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT, 
                                                                 ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) 
                                                               | ( ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT) ? AUDIO_BUFFER_WIDEBAND : 0)
                                                               | AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA);
                                            
                                        if ( txPayloadBufferPtr->returnCode != SC_MAC_REPEATER_RETURN_CODE_UNSUPPORTED_COMMAND)
                                        {
                                            if ( ( txPayloadBufferPtr->command != SC_MAC_REPEATER_REGISTER_CONF)
                                              && ( accountIndex != 0xFF)
                                              && memcmp( fpCcfRepeaterAccount[accountIndex].dckToRepeater, "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF", 8))
                                                build_fp_LoadEncryptionKey( GET_INDEX_FROM_SLOT( CurrentSlot), fpCcfRepeaterAccount[accountIndex].dckToRepeater);
                                            else
                                                build_fp_LoadEncryptionKey( GET_INDEX_FROM_SLOT( CurrentSlot), ( uint8 *)rxPayloadBufferPtr);
                                            build_fp_EnableEncryption( CurrentSlot);

                                            // set repeater operation
                                            bRepeaterConnected = 1;
                                            fmid[1] |= 0x10; // unterstes Bit der RFPI
                                            rfpi[4] |= 0x1;

                                        }
                                    }
#ifdef undef                                    
                                    else
                                    {
                                        memset( ( uint8 *)txPayloadBufferPtr, 0xA5, 40);
                                        memcpy( ( uint8 *)txPayloadBufferPtr, ( uint8 *)rxPayloadBufferPtr, 20);
                                        memcpy( ( ( uint8 *)txPayloadBufferPtr) + 30, ( ( uint8 *)rxPayloadBufferPtr) + 70, 10);
                                        memset( ( ( uint8 *)txPayloadBufferPtr) + 35, 0x60 | ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK), 5);
                                        build_fp_ConnectTxAudio( CurrentSlot, 
                                                                 FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT, 
                                                                 ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) 
                                                               | ( ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT) ? AUDIO_BUFFER_WIDEBAND : 0)
                                                               | AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA);                                                               
                                    }
#endif
                                }
                               
                               /* hier darf noch nicht per ConnectTxAudio */
                               /* gesynct werden, da die Verbindung im HG */
                               /* fruehestens NACH erfolgreichem 1. OTHER */
                               /* Empfang umgeschaltet wird lt. Jörn: 1 Mail */
                               /* von xbc -> csf, dann Handling im EndOfFrame */
#ifdef undef
                               if ( bConnectTxAudio) {
                                 build_fp_ConnectTxAudio( CurrentSlot,
                                                          FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                          FpSdPtr->txPayloadBuffer | 
                                                          ( ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT) ? AUDIO_BUFFER_MUTE : 0)
                                                        | ( ( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                                                | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                                | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)) ? AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38 : 0)
                                   );
                               }
#endif
                               
                               // Set the Tx antenne for the first transmission to the antenne where we received
                               // the access_request.
                               build_fp_SetAntenna(CurrentSlot, (uint8) (FpSdPtr->bFlags&XBC_FLAGS_ANTENNA));
                               build_fp_SetAntenna((uint8) (CurrentSlot + NUMBER_OF_SLOTS), (uint8) (FpSdPtr->bFlags&XBC_FLAGS_ANTENNA));

                               FpSdPtr->T201timer = MAC_NORFPI_LOCKTIME;       // Reset timer for check for valid RFPI

                               #ifdef PROTOCOL_RF_POWER_CONTROL
                                  if(((RxPtr->tail[0])&0x0f) != 0x00)
                                  {
                                     // In bearer handover, Set the power level on the new bearer to the same level
                                     // as the old bearer, and increase it 1 step.
                                     build_fp_CopyRfPower(CurrentSlot, FpCcfDataPtr->bSlot);
                                     build_fp_IncreaseRfPower(CurrentSlot, EEIR_VAL(PowerCrcStepUp));
                                  }
                               #endif

                               if ( ( RxPtr->tail[0] & MAC_MT_HDR_MASK) == MAC_MT_HDR_ADVANCED_CONNECTION)
                               {
                                  // Advanced access request or bearer handover.
                                  SET(FpSdPtr->bFlags, XBC_FLAGS_ADVANCED_CONNECTION);

                                  // Advanced access request, go to attributes state.
                                  fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_ADVANCED_ATTRIBUTES;
                               } else {
                                  fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_TBC;
                                  fp_xbc_bNumberOfBearers++;

                                  #ifdef PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC
                                     FpSdPtr->bSendDummyPositionCnt = 2;
                                  #endif
                               }

                               fp_xbc_UpdateBlindSlotInfo();

                               #ifdef PROTOCOL_RF_POWER_CONTROL
                                  FpSdPtr->bPowerCrcHighPowerCnt = 0;
                                  FpSdPtr->bPowerCrcSum = 0;
                               #endif
/*
                               // do enable at first other!
                               // Check if we are going to start the encryption.
                               if(FpCcfDataPtr->bCcfFlags&CCF_FLAGS_ENCRYPTION_ACTIVE)
                               {
                                  #ifdef PCCOMPILE
                                     PrintfInt("Start encryption, slot %d, ccfid %d\n", CurrentSlot, FpSdPtr->bCcfId);
                                  #endif
                                  build_fp_EnableEncryption(CurrentSlot);
                                  build_fp_EnableEncryption((uint8) (CurrentSlot+NUMBER_OF_SLOTS));
                               }
*/
                            } else {
#ifdef STUB_DEBUG_XBC
                               PRINTF("MAC: First MT, ill FMID %x%x (%x%x), PMID %x%x%x", 
                                 RxPtr->tail[1], RxPtr->tail[2]&0xf0,
                                 fmid[0], fmid[1],
                                 RxPtr->tail[2]&0x0f, RxPtr->tail[3], RxPtr->tail[4]);
#endif
                            }
                      }
                   }
                   else
                   {
                   /*--- FpSdPtr->rfcarrier = primrecvcarrier; ---*/
                   // This is called if the BMC has no global register for the scan freq.
                   /*--- build_fp_SetFrequency(primrecvcarrier, FREQ_RX); ---*/
#ifdef STUB_DEBUG_XBC
                        // PRINTF ("MacRcv (Other): [%*B], slot %u, chan %u\n", 6, &RxPtr->head, (uint16)CurrentSlot, FpSdPtr->rfcarrier);
#endif
                   }
                }
                else
                {
                    FpSdPtr->rfcarrier = primrecvcarrier;
                    // This is called if the BMC has no global register for the scan freq.
                    build_fp_SetFrequency( FpSdPtr->rfcarrier, FREQ_RX);
               
#ifdef ULE_FEATURE
                    // make save, that TX is idle in case of ULE burst usage in previous frame
                    build_fp_BuildIdleTxSlot( CurrentSlot);
#endif // #ifdef ULE_FEATURE

                    // preallocate buffer for possible information transport with repeater
                    if ( !( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                      || !( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK))
                    {
                        FpSdPtr->rxPayloadBuffer |= GetFreePayloadBuffer();
                        FpSdPtr->txPayloadBuffer |= ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK);
                    }
                    
                    if ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                    {
                        // struct SC_MAC_RepeaterFixedPartInfoReq  *rxPayloadBufferPtr = ( struct SC_MAC_RepeaterFixedPartInfoReq *)build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer);
                        build_fp_BuildFullRxSlot( CurrentSlot + NUMBER_OF_SLOTS, FpSdPtr->rfcarrier, BFIELD_MUTE);
                        
                        // build_fp_EnableScrambler( CurrentSlot);
                        // build_fp_EnableScrambler( CurrentSlot + NUMBER_OF_SLOTS);
                        // build_fp_DisableEncryption( CurrentSlot);
                        // build_fp_DisableEncryption( CurrentSlot + NUMBER_OF_SLOTS);
                                        
                        // memset( ( uint8 *)rxPayloadBufferPtr, 0x50 | ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK), 80);
                        
                        build_fp_ConnectRxAudio( CurrentSlot, 
                                                 0, // scan with full slots 
                                                 ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) | AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA);
                    }

#ifdef NO_EMISSION_MODE_WAKEUP_RECOVERY
                    switch ( noEmissionSet.state)
                    {
                        case NO_EMISSION_STATE_WAKEUP_TRANSMISSION :
                            
                            // select other carrier if carrier is allready broadcasted with dummy bearer information
                            while ( ( noEmissionSet.dummyPointerRoundRobinEnumCarrier == FpSlotData[GET_INDEX_FROM_SLOT( noEmissionSet.leadDummyBearerSlotNumber)].rfcarrier)
                                 || ( noEmissionSet.dummyPointerRoundRobinEnumCarrier == BroadCastBearerCarrier))
                            {
                                noEmissionSet.dummyPointerRoundRobinEnumCarrier++;
                                noEmissionSet.dummyPointerRoundRobinEnumCarrier %= 10;
                            }

#ifdef STUB_DEBUG_XBC
                            // PRINTF( "wakeup pointer %d, c %x\n", CurrentSlot, noEmissionSet.dummyPointerRoundRobinEnumCarrier);
#endif                
                            if ( !( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                              || !( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK))
                            {
                                FpSdPtr->rxPayloadBuffer |= GetFreePayloadBuffer();
                                FpSdPtr->txPayloadBuffer |= ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK);
                            }

                            if ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                            {
                                uint8  *txPayloadBufferPtr = build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);
                                uint16 crc16;

                                // do it round robin over all carrier only for the first wakeup
                                if ( noEmissionSet.operationFlags & NO_EMISSION_OPERATION_FLAG_WAKEUP_DONE)
                                    build_fp_BuildFullTxSlot( CurrentSlot, FpSlotData[GET_INDEX_FROM_SLOT( noEmissionSet.leadDummyBearerSlotNumber)].rfcarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
                                else
                                    build_fp_BuildFullTxSlot( CurrentSlot, noEmissionSet.dummyPointerRoundRobinEnumCarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
                                build_fp_DisableScrambler( CurrentSlot);
                                build_fp_ConnectTxAudio( CurrentSlot, 
                                                         FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                         FpSdPtr->txPayloadBuffer | AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_4x8);
                                
                                // format dummy pointer XSync data
                                TxPtr->head = MAC_HDR_NT_CONNECTIONLESS | MAC_B_FIELD_NO_B_FIELD;
                                memcpy( TxPtr->tail, rfpi, 5);
                                txPayloadBufferPtr[0] = FpSlotData[GET_INDEX_FROM_SLOT( noEmissionSet.leadDummyBearerSlotNumber)].rfcarrier;
                                txPayloadBufferPtr[1] = noEmissionSet.leadDummyBearerSlotNumber << 4;
                                txPayloadBufferPtr[2] = CurrentSlot;
                                
                                crc16 = CalcCrc16( 0, txPayloadBufferPtr, 3) ^ 0x0001;
                                txPayloadBufferPtr[3] = ( uint8)( crc16 >> 8);
                                txPayloadBufferPtr[4] = ( uint8)( crc16 & 0xFF);
                                
                                noEmissionSet.dummyPointerRoundRobinEnumCarrier++;
                                noEmissionSet.dummyPointerRoundRobinEnumCarrier %= 10;
                        
                                noEmissionTraceFlags |= NO_EMISSION_TRACE_FLAG_DUMMY_POINTER_WITH_XSYNC;
                            }
                            break;
                    }
#endif
                }

                if ( fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_IRC) {
                  // Tx Rssi scan. Don't do it if setup attempt on dummy.
                  if(fp_csf_bScanState[CurrentSlotIndex] != 0xff) {
                      switch(fp_csf_bScanState[CurrentSlotIndex])
                      {
                         case 0:
                            label_SetRssiScanFreq:
                            build_fp_BuildRssiScanSlot(CurrentSlot, 
                               fp_csf_bRssiFreq[CurrentSlotIndex]);
                            fp_csf_bScanState[CurrentSlotIndex]++;
                            #ifdef USA_DECT
                               build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 0);
                               fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 0;
                            #endif
                            break;

                         case 1:
                         case 2:
                         case 3:
                            #ifdef USA_DECT
                               if(fp_xbc_bRssiScanAnt[CurrentSlotIndex] == 0)
                               {
                                  build_fp_BuildRssiScanSlot(CurrentSlot, fp_csf_bRssiFreq[CurrentSlotIndex]);
                                  build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 1);
                                  fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 1;

                                  // Store the RSSI.
                                  fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] = build_fp_GetRssi(CurrentSlot);
                                  break;
                               }
                            #endif

                            {
                               recFpRssiScanIndType XDATA * XDATA NewMailPtr;

                               NewMailPtr =  (recFpRssiScanIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpRssiScanIndType));
                               NewMailPtr->PrimitiveIdentifier = FP_RSSI_SCAN_IND;
                               NewMailPtr->bSlot = CurrentSlot;
                               NewMailPtr->bCarrier = fp_csf_bRssiFreq[CurrentSlotIndex];
                               NewMailPtr->bRssi = build_fp_GetRssi(CurrentSlot);
                               #ifdef USA_DECT
                               if(fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] > NewMailPtr->bRssi)
                                  NewMailPtr->bRssi = fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex];
                               NewMailPtr->bRssi1 = fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex];
                               NewMailPtr->bRssi2 = build_fp_GetRssi(CurrentSlot);
                               #endif
                               mac_DeliverMail((uint8*) NewMailPtr);

                            }
                            fp_csf_bRssiFreq[CurrentSlotIndex]++;
                            if (fp_csf_bRssiFreq[CurrentSlotIndex] == NUMBER_OF_CARRIERS)
                                fp_csf_bRssiFreq[CurrentSlotIndex] = 0x00;
                            // change freq to bscsf_bRssiScanFreq[CurrentSlotIndex]
                            goto label_SetRssiScanFreq;

                         case 4:
                            CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
                            build_fp_BuildIdleTxSlot(CurrentSlot);
                            fp_csf_bScanState[CurrentSlotIndex] = 0xff;
                            break;
                      }
                  }
                  if (FrameNumber == CurrentSlot) {    /* once each Multiframe */
                     fp_xbc_ToggleAntenna ();
                  }
                  RunDiversity(RxPtr);
                }
#ifdef NO_EMISSION_MODE_FEATURE
                break;
        }
#endif
        break;

      #ifdef USA_DECT
      case xbc_state_REQUEST_DBC_RSSI_1:
         build_fp_BuildRssiScanSlot(CurrentSlot, FpSdPtr->rfcarrier);
         build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 0);
         fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_REQUEST_DBC_RSSI_2;
         fp_csf_bScanState[CurrentSlotIndex] = 0xff;
         break;

      case xbc_state_REQUEST_DBC_RSSI_2:
         // Store the RSSI of the first antenna.
         fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] = build_fp_GetRssi(CurrentSlot);
         build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 1);
         fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_REQUEST_DBC_RSSI_3;
         break;

      case xbc_state_REQUEST_DBC_RSSI_3:
         if(fp_xbc_bNumberOfBearers == 0)
         {
            uint8 XDATA bAdcValue;

            bAdcValue =  build_fp_GetRssi(CurrentSlot);

            if(fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] > bAdcValue)
            {
               bAdcValue = fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex];
            }

            // Make a rssi scan to see if the rssi has raised.
            if((bAdcValue > (uint8) (fp_csf_RssiValue[CurrentSlotIndex] + LMRSSIMARGIN))   // Rssi Raise error
               #ifdef USA_DECT
                  || (bAdcValue > EEIR_VAL(bMaxRssiLevel))
               #endif
               )
            {
               fp_xbc_SendBroadcastQualityInd( CurrentSlot, FpSdPtr->rfcarrier, bAdcValue, fp_csf_RssiValue[CurrentSlotIndex]);
#ifdef undef
               recFpBroadcastQualityIndType XDATA * XDATA NewMailPtr;

               NewMailPtr =  (recFpBroadcastQualityIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpBroadcastQualityIndType));
               NewMailPtr->PrimitiveIdentifier = FP_BROADCAST_QUALITY_IND;
               NewMailPtr->bSlot = CurrentSlot;
               NewMailPtr->bCarrier = FpSdPtr->rfcarrier;
               NewMailPtr->bAdcValue = bAdcValue;
               NewMailPtr->bAdcValueLimit = fp_csf_RssiValue[CurrentSlotIndex];
               mac_DeliverMail((uint8*) NewMailPtr);
#endif
               CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
               FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE;
               FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE;
               FpSdPtr->pcmSlotNumber   = 0;
               fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_IRC;
               build_fp_BuildIdleTxSlot(CurrentSlot);
               build_fp_BuildRxScanSlot((uint8) (CurrentSlot + NUMBER_OF_SLOTS));
            }
            else
            {
               if(bAdcValue < fp_csf_RssiValue[CurrentSlotIndex])
               {
                  fp_csf_RssiValue[CurrentSlotIndex] = bAdcValue;
               }

#ifdef STUB_DEBUG_XBC
               if ( BroadCastBearerSlot != currentSlot)
                   PRINTF( "INFO Dummy Bearer changed 3 old:%d,%d new:%d,%d\n", BroadCastBearerSlot, BroadCastBearerCarrier, currentSlot, fpSdPtr->rfcarrier);
#endif

               BroadCastBearerSlot = CurrentSlot;
               BroadCastBearerCarrier = FpSdPtr->rfcarrier;

               build_fp_BuildFullTxSlot(BroadCastBearerSlot, BroadCastBearerCarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
               build_fp_BuildFullRxSlot((uint8) (BroadCastBearerSlot+NUMBER_OF_SLOTS), BroadCastBearerCarrier, BFIELD_DUMMY_BEARER);
               //FpSdPtr->rfcarrier = BroadCastBearerCarrier;
               fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;

               #ifndef PROTOCOL_FEATURE_SETUP_ON_DUMMY
                  fp_xbc_UpdateBlindSlotInfo();
               #endif

               #ifdef PROTOCOL_RF_POWER_CONTROL
                  if(fDummyLowPower)
                  {
                     build_fp_ReduceRfPower(CurrentSlot, 0xff);
                  }
               #endif

               #ifdef USA_DECT
                  FpSdPtr->bDummyBearerTimeCnt = 0;
               #endif

               RunTMUX(TxPtr);
               TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;
            }
         }
         else
         {
            // Go back to IRC
            CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
            FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE;
            FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE;
            FpSdPtr->pcmSlotNumber   = 0;
            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_IRC;
            build_fp_BuildIdleTxSlot(CurrentSlot);
            build_fp_BuildRxScanSlot((uint8) (CurrentSlot + NUMBER_OF_SLOTS));
         }
         break;
      #endif

      case xbc_state_REQUEST_DBC:
         if(fp_xbc_bNumberOfBearers == 0)
         {

#ifdef STUB_DEBUG_XBC
            if ( BroadCastBearerSlot != CurrentSlot)
                PRINTF( "INFO Dummy Bearer changed 4 old:%d,%d new:%d,%d\n", BroadCastBearerSlot, BroadCastBearerCarrier, CurrentSlot, FpSdPtr->rfcarrier);
#endif

            BroadCastBearerSlot = CurrentSlot;
            BroadCastBearerCarrier = FpSdPtr->rfcarrier;

            build_fp_BuildFullTxSlot(BroadCastBearerSlot, BroadCastBearerCarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
            build_fp_BuildFullRxSlot((uint8) (BroadCastBearerSlot+NUMBER_OF_SLOTS), BroadCastBearerCarrier, BFIELD_DUMMY_BEARER);
            
            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;
            fp_csf_bScanState[CurrentSlotIndex] = 0xff;

            #ifdef PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC
               FpSdPtr->bSendDummyPositionCnt = 0;
            #endif

            #ifndef PROTOCOL_FEATURE_SETUP_ON_DUMMY
               fp_xbc_UpdateBlindSlotInfo();
            #endif

            #ifdef PROTOCOL_RF_POWER_CONTROL
               if(fDummyLowPower)
               {
                  build_fp_ReduceRfPower(CurrentSlot, 0xff);
               }
            #endif

            RunTMUX(TxPtr);
            TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;
         }
         else
         {
            // Go back to IRC
            CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
            FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE;
            FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE;
            FpSdPtr->pcmSlotNumber   = 0;
            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_IRC;
            build_fp_BuildIdleTxSlot(CurrentSlot);
            fp_xbc_UpdateBlindSlotInfo();
         }
         break;

      #ifdef USA_DECT
      case xbc_state_DBC_MeassureRssi_SuspendDummy:
         if(fp_xbc_bRssiScanAnt[CurrentSlotIndex] == 0)
         {
            build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 1);
            fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 1;

            // Store the RSSI.
            fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] = build_fp_GetRssi(CurrentSlot);
            break;
         }

         {
            uint8 XDATA bAdcValue;

            bAdcValue =  build_fp_GetRssi(CurrentSlot);

            if(fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] > bAdcValue)
            {
               bAdcValue = fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex];
            }

            if(bAdcValue <= EEIR_VAL(bMaxRssiLevel))
            {
               // The Rssi is below the threshold, continoue the dummy.
               build_fp_BuildFullTxSlot(CurrentSlot, FpSdPtr->rfcarrier, 
                 BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
               RunTMUX(TxPtr);
               TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;
               fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;

               #ifdef PROTOCOL_RF_POWER_CONTROL
                  if(fDummyLowPower)
                  {
                     build_fp_ReduceRfPower(CurrentSlot, 0xff);
                  }
               #endif
            }
            else
            {
               build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 0);
               fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 0;
            }
         }
         break;
      #endif

      case xbc_state_DBC_MeassureRssi:
        {
            uint8 XDATA bAdcValue;

            #ifdef USA_DECT
               if(fp_xbc_bRssiScanAnt[CurrentSlotIndex] == 0)
               {
                  build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 1);
                  fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 1;

                  // Store the RSSI.
                  fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] = build_fp_GetRssi(CurrentSlot);
                  break;
               }
            #endif

            bAdcValue =  build_fp_GetRssi(CurrentSlot);
                        
// PRINTF( "rssi %*B: %d, %d\n", 5, rfpi, bAdcValue, fp_csf_RssiValue[CurrentSlotIndex]);

            #ifdef USA_DECT
            if(fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex] > bAdcValue)
            {
               bAdcValue = fp_xbc_bRssiResultFirstAnt[CurrentSlotIndex];
            }
            #endif

// bAdcValue += 150;
            // Make a rssi scan to see if the rssi has raised.
            if((bAdcValue > (uint8) (fp_csf_RssiValue[CurrentSlotIndex] + LMRSSIMARGIN))   // Rssi Raise error
               #ifdef USA_DECT
                  || ((bAdcValue > EEIR_VAL(bMaxRssiLevel)) && (EEIR_VAL(bRssiScanType) == 0x01))
               #endif
               )
            {
               fp_xbc_SendBroadcastQualityInd( CurrentSlot, FpSdPtr->rfcarrier, bAdcValue, fp_csf_RssiValue[CurrentSlotIndex]);
#ifdef undef
               recFpBroadcastQualityIndType XDATA * XDATA NewMailPtr;

               NewMailPtr =  (recFpBroadcastQualityIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpBroadcastQualityIndType));
               NewMailPtr->PrimitiveIdentifier = FP_BROADCAST_QUALITY_IND;
               NewMailPtr->bSlot = CurrentSlot;
               NewMailPtr->bCarrier = FpSdPtr->rfcarrier;
               NewMailPtr->bAdcValue = bAdcValue;
               NewMailPtr->bAdcValueLimit = fp_csf_RssiValue[CurrentSlotIndex];
               mac_DeliverMail((uint8*) NewMailPtr);
#endif
            }
            else
            {
               if(bAdcValue < fp_csf_RssiValue[CurrentSlotIndex])
               {
                  fp_csf_RssiValue[CurrentSlotIndex] = bAdcValue;
               }
            }

            #ifdef USA_DECT
               if(bAdcValue > EEIR_VAL(bMaxRssiLevel))
               {
                  // The Rssi is above the threshold, make a pause after max. 30 seconds until
                  // the Rssi again is below the threshold.
                  if(FpSdPtr->bDummyBearerTimeCnt == 0)
                  {
                     FpSdPtr->bDummyBearerTimeCnt = 187;
                  }   
               }
               else
               {
                  FpSdPtr->bDummyBearerTimeCnt = 0;
               }
            #endif

            // reinit standard dummy bearer
            build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;

            #ifdef PROTOCOL_RF_POWER_CONTROL
            if ( fDummyLowPower)
                build_fp_ReduceRfPower( CurrentSlot, 0xff);
            #endif
        }
        // fall through to standard dummy bearer processing

      case xbc_state_DBC:
         /*--- build_fp_ResetSyncPosition(CurrentSlot); ---*/
        {
            uint8 standardProcessing = 1;

#ifdef NO_EMISSION_MODE_FEATURE
            if ( CurrentSlot == noEmissionSet.leadDummyBearerSlotNumber)
            {
                standardProcessing = 0;

                switch ( noEmissionSet.state)
                {
                    case NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER :
                        // dummy bearer slot off
                        build_fp_BuildIdleTxSlot( CurrentSlot);
                        build_fp_BuildRxScanSlot( ( uint8)( CurrentSlot + NUMBER_OF_SLOTS));

                        noEmissionSet.state = NO_EMISSION_STATE_ACTIVE_SCAN;
                        break;
                    
                    case NO_EMISSION_STATE_ACTIVE_SCAN :
                        break;

                    case NO_EMISSION_STATE_WAKEUP_REQUESTED :
#ifdef STUB_DEBUG_XBC
                        PRINTF( "do wakeup requested %d %d\n", CurrentSlot, FpSdPtr->rfcarrier);
#endif
                        // execute slot system initialisation in the next frame loop
                        
                        noEmissionSet.state = NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM;
                        break;
                    
                    case NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM :
#ifdef STUB_DEBUG_XBC
                        PRINTF( "do wakeup slot system  %d %d\n", CurrentSlot, FpSdPtr->rfcarrier);
#endif
                        // execute slot zero initialisation in the next frame loop
                        build_fp_PatchSlotLoopBranch( SLOT_LOOP_BRANCH_MODE_ADPCM_SYNC_START);
                        
                        noEmissionSet.state = NO_EMISSION_STATE_WAKEUP_SLOTZERO;
                        break;

                    case NO_EMISSION_STATE_WAKEUP_SLOTZERO :
#ifdef STUB_DEBUG_XBC
                        PRINTF( "do wakeup slotzero %d %d\n", CurrentSlot, FpSdPtr->rfcarrier);
#endif
                        // go back to standard loop
                        build_fp_PatchSlotLoopBranch( SLOT_LOOP_BRANCH_MODE_STANDARD);
                        
                        if ( !( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                          || !( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK))
                        {
                            FpSdPtr->rxPayloadBuffer |= GetFreePayloadBuffer();
                            FpSdPtr->txPayloadBuffer |= ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK);
                        }

                        if ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                        {
                            // build "non short dummy bearer" slot
                            build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_MUTE | BFIELD_ENC_OFF);
                            build_fp_DisableScrambler( CurrentSlot);
                            build_fp_ConnectTxAudio( CurrentSlot, 
                                                     FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                     FpSdPtr->txPayloadBuffer | AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_4x8);
                        }

#ifdef NO_EMISSION_MODE_WAKEUP_RECOVERY
                        noEmissionSet.dummyPointerRoundRobinBaseCarrier = ( FpSdPtr->rfcarrier + 1) % 10;
                        noEmissionSet.dummyPointerRoundRobinEnumCarrier = noEmissionSet.dummyPointerRoundRobinBaseCarrier;
#endif

                        noEmissionSet.state = NO_EMISSION_STATE_WAKEUP_TRANSMISSION;
                        // fall through

                    case NO_EMISSION_STATE_WAKEUP_TRANSMISSION :
                       
                        // if payload buffer is assigned
                        if ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                        {
                            uint8 *txPayloadBufferPtr = build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);
                            uint8 predictedPrimaryReceiveCarrier;

                            // format subfield sync information
                            txPayloadBufferPtr[0] = MAC_B_FIELD_MESSAGE_EXTENDED_SYSTEM_INFORMATION 
                                                  | MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_SYNC_INFORMATION;
                            if ( primrecvcarrier == ( NUMBER_OF_CARRIERS - 1))
                                predictedPrimaryReceiveCarrier = 0;
                            else
                                predictedPrimaryReceiveCarrier = primrecvcarrier + 1;
                            txPayloadBufferPtr[1] = ( ( CurrentSlot & 0x0F) << 4) | ( ( predictedPrimaryReceiveCarrier & 0x30) >> 4);
                            txPayloadBufferPtr[2] = ( ( predictedPrimaryReceiveCarrier & 0x0F) << 4) | ( ( FrameNumber + 1) & 0x0F);
                            txPayloadBufferPtr[3] = MULTI_FRAME_NUMBER_16_23;
                            txPayloadBufferPtr[4] = MULTI_FRAME_NUMBER_8_15;
                            txPayloadBufferPtr[5] = MULTI_FRAME_NUMBER_0_7;
                            if ( BlindSlotToggle) 
                            {
                                // send blind long slot info
                                txPayloadBufferPtr[6] = MAC_PT_INFO_TYPE_FILL_BITS_OR_LONG_SLOT_INFO | ( fp_xbc_FullBlindSlotInfo[0] & 0x0F);
                                txPayloadBufferPtr[7] = fp_xbc_FullBlindSlotInfo[1];
                            } 
                            else 
                            {
                                // send blind full slot info
                                txPayloadBufferPtr[6] = MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_CIRCUIT_MODE | ( fp_xbc_FullBlindSlotInfo[0] & 0x0F);
                                txPayloadBufferPtr[7] = fp_xbc_FullBlindSlotInfo[1];
                            }
                            BlindSlotToggle ^= 1;
        
                            noEmissionTraceFlags |= NO_EMISSION_TRACE_FLAG_SYNC_SUBFIELD;
                        }
                        
                        // send standard dummy bearer A-Field
                        RunTMUX( TxPtr);
                        TxPtr->head |= MAC_B_FIELD_E_TYPE_MAC;
                        RunDiversity( RxPtr);

                        noEmissionSet.counter--;
                        if ( !noEmissionSet.counter)
                        {
#ifdef STUB_DEBUG_XBC
                            PRINTF( "wakeup go idle %d %d 0x%x\n", CurrentSlot, FpSdPtr->rfcarrier, noEmissionSet.operationFlags);
#endif
                            // reenable scrambler!
                            FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE;
                            FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE;
                            FpSdPtr->pcmSlotNumber   = 0;
                            build_fp_EnableScrambler( CurrentSlot);

                            // recover dummy bearer slot
                            build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
                            build_fp_BuildFullRxSlot( ( uint8)( CurrentSlot + NUMBER_OF_SLOTS), FpSdPtr->rfcarrier, BFIELD_DUMMY_BEARER);
                        
#if defined( SC14434)
                            // run one reawake round
                            noEmissionSet.counter = NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT;
                            noEmissionSet.state   = NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT;
#elif defined( SC14480) || defined( SC14488)  || defined(SC14441)
                            // go to normal operation
                            noEmissionSet.state = NO_EMISSION_STATE_IDLE;
#else
    #error "state after wakeup undefined"
#endif
                            noEmissionSet.operationFlags |= NO_EMISSION_OPERATION_FLAG_WAKEUP_DONE;                        
                        }

#ifdef NO_EMISSION_MODE_WAKEUP_RECOVERY
                        // this value (30) corresponds with the handset scan value !!!
                        if ( !( noEmissionSet.counter % 30))
                        {
                            noEmissionSet.dummyPointerRoundRobinBaseCarrier = noEmissionSet.dummyPointerRoundRobinEnumCarrier;
                            noEmissionSet.dummyPointerRoundRobinBaseCarrier %= 10;
                        }
                        noEmissionSet.dummyPointerRoundRobinEnumCarrier = noEmissionSet.dummyPointerRoundRobinBaseCarrier;
#endif
                        break;
                    
                    default :
                        standardProcessing = 1;
                        break;
                }
            }
            
            switch ( noEmissionSet.state)
            {
                case NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT :
                    noEmissionSet.counter--;
                    if ( !( ( noEmissionSet.counter + 1) % ( NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT / 10)))
                    {
#ifdef STUB_DEBUG_XBC
                        PRINTF( "reawake cycle %d\n", ( noEmissionSet.counter / ( NO_EMISSION_REAWAKE_ROUND_AFTER_INIT_COUNT / 10)));
#endif

                        // kick dummy bearer to next carrier
                        fp_xbc_SendBroadcastQualityInd( CurrentSlot, FpSdPtr->rfcarrier, 0, 0);
                    }

                    if ( !noEmissionSet.counter)
                    {
#ifdef STUB_DEBUG_XBC
                        PRINTF( "init go idle %d %d\n", CurrentSlot, FpSdPtr->rfcarrier);
#endif
                        // go to normal operation
                        noEmissionSet.state = NO_EMISSION_STATE_IDLE;

                        // kick dummy bearer once more
                        fp_xbc_SendBroadcastQualityInd( CurrentSlot, 
                                                        FpSdPtr->rfcarrier, 
                                                        fp_csf_RssiValue[CurrentSlotIndex] + LMRSSIMARGIN + 1, 
                                                        fp_csf_RssiValue[CurrentSlotIndex]);
                    }
                    break;

            }
#endif

            if ( standardProcessing)
            {
                if ( BroadCastBearerSlot != CurrentSlot)
                {
                   // Close the dummy bearer.
                   #ifdef PCCOMPILE
                      LogComment("Close dummy slot %d, carrier %d, CurrentSlot %d", BroadCastBearerSlot, BroadCastBearerCarrier, CurrentSlot);
                   #endif
                   fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC_RELEASE_1;
                   goto label_DbcRelease;
                }
                else if((FrameNumber == 0x06) && TIME_8_MULTIFRAMES 
                   #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
                   && (!TESTMODEFLAG)
                   #endif
                )
                {
                   // Make a RSSI measurament each 8 multiframes, i.e. each 1.125 second in frame 6.
                   build_fp_BuildRssiScanSlot(CurrentSlot, FpSdPtr->rfcarrier);
                   #ifdef USA_DECT
                      build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 0);
                      fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 0;
                   #endif
                   fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC_MeassureRssi;
                }
                else
                {
                    RunTMUX( TxPtr);
                    TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;

#ifdef ULE_FEATURE
                    if ( !( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                      || !( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK))
                    {
                        FpSdPtr->rxPayloadBuffer |= GetFreePayloadBuffer();
                        FpSdPtr->txPayloadBuffer |= ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK);
                    }

                    if ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                    {
                        uint8  *txPayloadBufferPtr = build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);
                        uint16 crc16;
#ifndef ULE_OLD_RTX_VARIANT
                        uint8 predictedPrimaryReceiveCarrier;
#endif // ifndef ULE_OLD_RTX_VARIANT
                        
                        // build "non short dummy bearer" slot
                        build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_MUTE | BFIELD_ENC_OFF);
                        build_fp_DisableScrambler( CurrentSlot);
                        build_fp_ConnectTxAudio( CurrentSlot, 
                                                 FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                 FpSdPtr->txPayloadBuffer | AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA);

#ifndef ULE_OLD_RTX_VARIANT
                        // format subfield sync word
                        txPayloadBufferPtr[0] = MAC_B_FIELD_MESSAGE_MORE_DATA_BIT
                                              | MAC_B_FIELD_MESSAGE_EXTENDED_SYSTEM_INFORMATION 
                                              | MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_SYNC_WORD;
                        memcpy( &txPayloadBufferPtr[1], "\xAA\xAE\x36\x40", 4);
                        txPayloadBufferPtr[4] |= ( rfpi[1] & 0x0F);
                        memcpy( &txPayloadBufferPtr[5], &rfpi[2], 3);

                        crc16 = CalcCrc16( 0, &txPayloadBufferPtr[0], 8) ^ 0x0001;
                        txPayloadBufferPtr[8] = ( uint8)( crc16 >> 8);
                        txPayloadBufferPtr[9] = ( uint8)( crc16 & 0xFF);
                        
                        // format subfield sync word
                        txPayloadBufferPtr[10] = MAC_B_FIELD_MESSAGE_MORE_DATA_BIT
                                               | MAC_B_FIELD_MESSAGE_EXTENDED_SYSTEM_INFORMATION 
                                               | MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_PAGE;
                        memcpy( &txPayloadBufferPtr[11], &rfpi[0], 0);
                        txPayloadBufferPtr[12] &= 0xF0;
                        txPayloadBufferPtr[12] |= ( ( FpSdPtr->rfcarrier & 0x30) >> 4); 
                        txPayloadBufferPtr[13] = FpSdPtr->rfcarrier << 4; 
                        txPayloadBufferPtr[14] = 0;
                        txPayloadBufferPtr[15] = 0;
                        txPayloadBufferPtr[16] = 0;
                        txPayloadBufferPtr[17] = 0;

                        crc16 = CalcCrc16( 0, &txPayloadBufferPtr[10], 8) ^ 0x0001;
                        txPayloadBufferPtr[18] = ( uint8)( crc16 >> 8);
                        txPayloadBufferPtr[19] = ( uint8)( crc16 & 0xFF);
                        
                        // format subfield sync information
                        txPayloadBufferPtr[20] = MAC_B_FIELD_MESSAGE_EXTENDED_SYSTEM_INFORMATION 
                                               | MAC_EXTENDED_SYSTEM_INFORMATION_COMMAND_SUBFIELD_SYNC_INFORMATION;
                        if ( primrecvcarrier == ( NUMBER_OF_CARRIERS - 1))
                            predictedPrimaryReceiveCarrier = 0;
                        else
                            predictedPrimaryReceiveCarrier = primrecvcarrier + 1;
                        txPayloadBufferPtr[21] = ( ( CurrentSlot & 0x0F) << 4) | ( ( predictedPrimaryReceiveCarrier & 0x30) >> 4);
                        txPayloadBufferPtr[22] = ( ( predictedPrimaryReceiveCarrier & 0x0F) << 4) | ( ( FrameNumber + 1) & 0x0F);
                        txPayloadBufferPtr[23] = MULTI_FRAME_NUMBER_16_23;
                        txPayloadBufferPtr[24] = MULTI_FRAME_NUMBER_8_15;
                        txPayloadBufferPtr[25] = MULTI_FRAME_NUMBER_0_7;
                        txPayloadBufferPtr[26] = MAC_PT_INFO_TYPE_BLIND_FULL_SLOT_INFO_PACKET_MODE | ( fp_xbc_FullBlindSlotInfo[0] & 0x0F);
                        txPayloadBufferPtr[27] = fp_xbc_FullBlindSlotInfo[1];
                        
                        crc16 = CalcCrc16( 0, &txPayloadBufferPtr[20], 8) ^ 0x0001;
                        txPayloadBufferPtr[28] = ( uint8)( crc16 >> 8);
                        txPayloadBufferPtr[29] = ( uint8)( crc16 & 0xFF);
                        
                        memset( &txPayloadBufferPtr[30], 0, 10); 

                        crc16 = CalcCrc16( 0, &txPayloadBufferPtr[30], 8) ^ 0x0001;
                        txPayloadBufferPtr[38] = ( uint8)( crc16 >> 8);
                        txPayloadBufferPtr[39] = ( uint8)( crc16 & 0xFF);
                        
                        // tag available B-Field MAC information in A-Field header
                        TxPtr->head &= ~MAC_B_FIELD_NO_B_FIELD;
                        TxPtr->head |= MAC_B_FIELD_E_TYPE_MAC;
#endif // ifndef ULE_OLD_RTX_VARIANT

#ifdef ULE_OLD_RTX_VARIANT
                        txPayloadBufferPtr[7] = ( uint8)( ( w32MultiFrameAndFrameNo & 0x0F000000L) >> 24);
                        txPayloadBufferPtr[8] = ( uint8)( ( w32MultiFrameAndFrameNo & 0x00FF0000L) >> 16);
                        txPayloadBufferPtr[9] = ( uint8)( ( w32MultiFrameAndFrameNo & 0x0000FF00L) >> 8);
                        txPayloadBufferPtr[10] = ( uint8)( w32MultiFrameAndFrameNo & 0x000000FFL);
                        if ( primrecvcarrier == ( NUMBER_OF_CARRIERS - 1))
                            txPayloadBufferPtr[11] = 0;
                        else
                            txPayloadBufferPtr[11] = primrecvcarrier + 1;
                        txPayloadBufferPtr[12] = fp_xbc_FullBlindSlotInfo[0] & 0x0F;
                        txPayloadBufferPtr[13] = fp_xbc_FullBlindSlotInfo[1];
                        txPayloadBufferPtr[14] = CurrentSlot;

                        crc16 = CalcCrc16_RTX( 0, &txPayloadBufferPtr[7], 8);
                        txPayloadBufferPtr[15] = ( uint8)( crc16 >> 8);
                        txPayloadBufferPtr[16] = ( uint8)( crc16 & 0xFF);
                        
                        TxPtr->head &= ~MAC_B_FIELD_NO_B_FIELD;
#endif // ifdef ULE_OLD_RTX_VARIANT

//                        PRINTF( "[%*B]", 10, txPayloadBufferPtr);                        
                    }
#endif // ifdef ULE_FEATURE

#ifdef CATIQ
                   if(A_CRC_OK)
#else
                   if(A_X_CRC_OK)
#endif
                   {
                      #ifdef PCCOMPILE
                         LogComment("setup on dummy slot %d, carrier %d, CurrentSlot %d", BroadCastBearerSlot, BroadCastBearerCarrier, CurrentSlot);
                      #endif
                      goto label_State_IRC_State;
                   }
                   RunDiversity(RxPtr);
                }

                #ifdef USA_DECT
                   if((FrameNumber == 0) 
                       #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
                       && (!TESTMODEFLAG) 
                       #endif
                       && (EEIR_VAL(bRssiScanType) == 0x01))
                   {
                      if(FpSdPtr->bDummyBearerTimeCnt > 0)
                      {
                         FpSdPtr->bDummyBearerTimeCnt--;
                         if(FpSdPtr->bDummyBearerTimeCnt == 0)
                         {
                            // Suspend the dummy until the Rssi is below the threshold.
                            build_fp_BuildRssiScanSlot(CurrentSlot, FpSdPtr->rfcarrier);
                            build_fp_BuildRssiScanSlot_SetAnt(CurrentSlot, 0);
                            fp_xbc_bRssiScanAnt[CurrentSlotIndex] = 0;
                            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC_MeassureRssi_SuspendDummy;
                         }
                      }
                   }
                #endif

                #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
                if(TESTMODEFLAG)
                {
                   // Load the frequency each frame. The frequency offset can be changed from the
                   // test interface.
                   build_fp_BuildFullTxSlot(CurrentSlot, FpSdPtr->rfcarrier, 
                       BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
                }
                #endif
            }
        }
        break;

      case xbc_state_DBC_RELEASE_1:
      case xbc_state_DBC_RELEASE_2:
      case xbc_state_DBC_RELEASE_3:
      case xbc_state_DBC_RELEASE_4:
         label_DbcRelease:

         if((FrameNumber == 15) && (fLongPage == FALSE) && (BsTxFlag == FALSE))
         {
            // Send recommended other bearer.
            TxPtr->head = MAC_HDR_PT | MAC_B_FIELD_NO_B_FIELD;
            TxPtr->tail[0] = (uint8) (rfpi[2]&0x0f); // Zero length page header
            TxPtr->tail[1] = rfpi[3];                // Last 20 bit of the rfpi.
            TxPtr->tail[2] = rfpi[4];                // Last 20 bit of the rfpi.

            switch(fp_xbc_XbcState[CurrentSlotIndex])
            {
               case xbc_state_DBC_RELEASE_1:
                  // Other bearer
                  TxPtr->tail[3] = (uint8) (0x20 | BroadCastBearerSlot);
                  break;

               case xbc_state_DBC_RELEASE_2:
                  // Recommended other bearer
                  TxPtr->tail[3] = (uint8) (0x30 | BroadCastBearerSlot);
                  break;

               default:
                  // Dummy or CL bearer position
                  TxPtr->tail[3] = (uint8) (0x50 | BroadCastBearerSlot);
                  break;
            }
            TxPtr->tail[4] = BroadCastBearerCarrier;

            fp_xbc_XbcState[CurrentSlotIndex]++;
         }
         else
         {
            RunTMUX(TxPtr);
            TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;
         }

#ifdef CATIQ
         if(A_CRC_OK)
#else
         if(A_X_CRC_OK)
#endif
         {
            #ifdef PCCOMPILE
               LogComment("setup on dummy slot %d, carrier %d, CurrentSlot %d", BroadCastBearerSlot, BroadCastBearerCarrier, CurrentSlot);
            #endif
            goto label_State_IRC_State;
         }

         RunDiversity(RxPtr);
         break;

      case xbc_state_DBC_RELEASE_5:
         CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
         FpSdPtr->txPayloadBuffer = AUDIO_BUFFER_MUTE;
         FpSdPtr->rxPayloadBuffer = AUDIO_BUFFER_MUTE;
         FpSdPtr->pcmSlotNumber   = 0;
         fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_IRC;
         build_fp_BuildIdleTxSlot(CurrentSlot);
         build_fp_BuildRxScanSlot((uint8) (CurrentSlot + NUMBER_OF_SLOTS));

         #ifndef PROTOCOL_FEATURE_SETUP_ON_DUMMY
            fp_xbc_UpdateBlindSlotInfo();
         #endif
         break;

      case xbc_state_ADVANCED_ATTRIBUTES:
#if defined(CATIQ)
         if(A_CRC_OK)
#else
         if(A_X_CRC_OK)
#endif
         {
            if ((RxPtr->head & MAC_HDR_MSK) == MAC_HDR_MT) {
              if (RxPtr->tail[0] == (MAC_MT_HDR_ADVANCED_CONNECTION | 
                MAC_MT_CMD_ATTRIBUTES_T_REQ)) {
                        
                FpSdPtr->attributeConnectionType = RxPtr->tail[2] & ( MAC_CON_MASK << 6);
                
                fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_TBC;
                fp_xbc_bNumberOfBearers++;
                
                // shorten from long to full?
                if ( ( RxPtr->tail[3] & MAC_SLOT_TYPE_MASK) == ( MAC_SLOT_FULL << 4))
                {
                    CLR( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT_BACKUP);
                    if ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT)
                        fp_xbc_ChangeSlotToFull();
                }
                
                memcpy(TxPtr, &RxPtr->head, 6);
                TxPtr->tail[0] = ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_ATTRIBUTES_T_CFM);

                #ifdef PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC
                   FpSdPtr->bSendDummyPositionCnt = 2;
                #endif

                #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                      #if !defined (PROTOCOL_DOUBLE_SLOT)
                      // Double slots don't use Cf.
                      FpSdPtr->bCfBufferIndex = build_fp_AllocCfBuffer(CurrentSlot, &FpSdPtr->bCfPtr);
                      if(FpSdPtr->bCfBufferIndex == 0xff)
                      {
                         // No free buffers, not possible to establish the bearer.
                         goto label_SendRelease;
                      }
                      #endif

                #endif

                fp_xbc_HandleT218 ();

#ifdef STUB_DEBUG_XBC
                PRINTF ("MacRcv (Adv): [%*B]\n", 6, &RxPtr->head);
                PRINTF ("MacSend (Adv): [%*B]\n", 6, &TxPtr->head);
#endif
              } else {
#ifdef STUB_DEBUG_XBC
                PRINTF ("MacRcv (Adv,unexptd): [%*B]\n",
                  6, &RxPtr->head);      /* testing!!! */
#endif
                goto label_RunTMux;
              }
            } else {
              goto label_RunTMux;
            }
         } else {
            #ifdef PROTOCOL_ADVANCED_CONNECTIONS
               label_SendRelease:
            #endif

            // basic bearer release
            fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);

            // fp_xbc_bNumberOfBearers is decreased in xbc_state_SEND_SECOND_RELEASE_1, so increase it.
            // fp_xbc_bNumberOfBearers is normally increased when entering TBC.
            fp_xbc_bNumberOfBearers++;

            fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_SEND_SECOND_RELEASE_1;
            goto label_SetQbitsAndDiversity;
         }
         break;

      case xbc_state_TBC:

            // disable encryption and clear buffer because of possible repeater prelude communication
            if ( FpSdPtr->bCommandFlags & ( COMMAND_FLAGS_SETUP_FIRST_OTHER | COMMAND_FLAGS_HANDOVER_FIRST_OTHER))
            {
                build_fp_DisableEncryption( CurrentSlot);
                if ( FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
                    build_fp_MuteTxBuffer( FpSdPtr->txPayloadBuffer);
            }

            // take over slot configuration from handovered bearer
            {
                FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];
            
                if ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_HANDOVER_FIRST_OTHER)
                  && ( FpCcfDataPtr->bSlot != 0xFF))
                    fp_xbc_CopySlotConfiguration( CurrentSlotIndex, GET_INDEX_FROM_SLOT( FpCcfDataPtr->bSlot), FpCcfDataPtr);
            }
            
            if ( FpSdPtr->bCommandFlags & ( COMMAND_FLAGS_SETUP_FIRST_OTHER | COMMAND_FLAGS_HANDOVER_FIRST_OTHER))
                fp_xbc_NotifyUpperLayersAboutMac();

            #ifdef PROTOCOL_SUSPEND_CONNECTION
            if(A_CRC_OK)
            {
               if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_SUSPEND_CMD)
               {
                  if(RxPtr->head&0x01)
                  {
                     // The suspend/resume command has been acknowledged.
                     CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);
                  }
               }
            }

            if(FpCcfData[FpSdPtr->bCcfId].bCcfFlags&CCF_FLAGS_SUSPEND_CONNECTION)
            {
               if(FpSdPtr->bSuspendState == 0)
               {
                  uint8 i, ActiveBearers = 0;

                  for(i=0; i<MAX_SLOT_INDEX; i++)
                  {
                     if(fp_xbc_XbcState[i] == xbc_state_TBC)
                        ActiveBearers++;
                  }

                  if(ActiveBearers == 1)
                  {
                     // Start the suspend. If more than 1 active connection, f.x. during handover or dual slot diversity,
                     // wait to start the suspended connection.
                     FpSdPtr->bSuspendState = 1;

                     SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);
                     FpSdPtr->bSuspendCommand = 1;
                  }
               }
            }
            else
            {
               if(FpSdPtr->bSuspendState == 2)
               {
                  // Resume the connection
                  FpSdPtr->bSuspendState = 3;
                  build_fp_HandleSuspendConnection(0, CurrentSlot);

                  SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);
                  FpSdPtr->bSuspendCommand = 3;
               }
            }
         #endif

#ifdef USE_DECT_MONITOR
         {
           FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];

           /* calc. the rssi avererage value */ 
           FpCcfDataPtr->rssi_avg_rx = 
               rssi_get_avg (FpCcfDataPtr->rssi_avg_rx, 
               build_fp_GetRssi( FpCcfDataPtr->bSlot + NUMBER_OF_SLOTS));

           if (FpCcfDataPtr->rel_duration == 0xffff) {
             /* protect against overrun */
             FpCcfDataPtr->a_crc_err >>= 1;
             FpCcfDataPtr->x_crc_err >>= 1;
             FpCcfDataPtr->z_crc_err >>= 1;
             FpCcfDataPtr->q1_err >>= 1;
             FpCcfDataPtr->q2_err >>= 1;
             FpCcfDataPtr->slide_err >>= 1;
             FpCcfDataPtr->sync_err >>= 1;
             FpCcfDataPtr->rx_bframe >>= 1;
             FpCcfDataPtr->handover >>= 1;
             FpCcfDataPtr->rel_duration >>= 1;
             FpCcfDataPtr->bit_err >>= 1;
           }
           FpCcfDataPtr->rel_duration++;
           FpCcfDataPtr->abs_duration++;

           if (!SYNC_OK) {
             FpCcfDataPtr->sync_err++;
           } else {
             if (!A_CRC_OK) {
               FpCcfDataPtr->a_crc_err++;
             } else {
               if ((RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_NO_B_FIELD) {
                 CLR (FpSdPtr->bFlags, XBC_FLAGS_BFIELD);
               } else {
                 SET (FpSdPtr->bFlags, XBC_FLAGS_BFIELD);
               }
               if (RxPtr->head & Q1) {
                 FpCcfDataPtr->q1_err++;
               }
               if (!(RxPtr->head & Q2)) {
                 FpCcfDataPtr->q2_err++;
               }
             }
             if (FpSdPtr->bFlags & XBC_FLAGS_BFIELD) {
               /* nur auswerten, wenn HG grundsaetzlich B-Kanal Daten schickt */
               /* wenn A-CRC, dann Wert vom letzten korrekt empfangenen Frame */
               if (!X_CRC_OK) {
                 FpCcfDataPtr->x_crc_err++;
               }
               if (!Z_CRC_OK) {
                 FpCcfDataPtr->z_crc_err++;
               }
               FpCcfDataPtr->rx_bframe++;
               if (FpCcfDataPtr->bCcfFlags & CCF_FLAGS_TESTMODE) {
                 uint8 i, max_length;
                 uint16 *buf;

                 max_length = (FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_WIDEBAND) ? 40 : 20;
                 buf = (uint16 *)build_fp_GetDataRxAddress (FpSdPtr->rxPayloadBuffer);
                 for (i=0; i<max_length; i++) {
                   uint16 pattern = *buf++ ^ FpCcfDataPtr->testmode_pattern; /* delta */

                   while (pattern) {
                     if (pattern & 1) {
                       FpCcfDataPtr->bit_err++;
                     }
                     pattern >>= 1;
                   }
                 }
               }
             }
             if (!SLIDE_OK) {
               FpCcfDataPtr->slide_err++;
             }
           }
         }
#endif
         if( A_CRC_OK)
         {
            FpCcfDataType XDATA *FpCcfDataPtr       = &FpCcfData[FpSdPtr->bCcfId];
            uint8               *rxPayloadBufferPtr = build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer);
            
            if ( FpSdPtr->bFlags & XBC_FLAGS_CS_DATA_WAIT_FOR_ACK)
            {
                CLR( FpSdPtr->bFlags, XBC_FLAGS_CS_DATA_WAIT_FOR_ACK);

                if ( ( RxPtr->head & Q2) || ( !( RxPtr->head & Q2) && ( RxPtr->head & Q1)))
                {
                    uint8 txCsSegmentsAcknowledged = 0;

                    if ( RxPtr->head & Q2)
                        txCsSegmentsAcknowledged = FpCcfDataPtr->CData.txCsSegmentsInSendProgress;
                    else
                        if ( !( RxPtr->head & Q2) && ( RxPtr->head & Q1) && ( FpCcfDataPtr->CData.flags & CDATA_FLAG_TX_CS_AFIELD_USED))
                            txCsSegmentsAcknowledged = 1;

                    // The packet has been acknowledged from PP.
                    memcpy( FpCcfDataPtr->CData.bCsSegment, 
                            &FpCcfDataPtr->CData.bCsSegment[txCsSegmentsAcknowledged*MAX_CS_SEGMENT_SIZE], 
                            ( FpCcfDataPtr->CData.txCsSegmentsPending - txCsSegmentsAcknowledged) * MAX_CS_SEGMENT_SIZE);
                    
                    FpCcfDataPtr->CData.txNs -= ( FpCcfDataPtr->CData.txCsSegmentsInSendProgress - txCsSegmentsAcknowledged);
                    FpCcfDataPtr->CData.txNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                    FpCcfDataPtr->CData.txCsSegmentsPending -= txCsSegmentsAcknowledged;
                    FpCcfDataPtr->CData.txCsSegmentsInSendProgress = 0;
                    if ( FpCcfDataPtr->CData.txCsSegmentsPending)
                        SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                    if ( FpCcfDataPtr->CData.flags & CDATA_FLAG_TX_CS_AFIELD_USED)
                        FpCcfDataPtr->bCcfFlags ^= CCF_FLAGS_CS_TX;

                    if ( txCsSegmentsAcknowledged)
                        fp_xbc_SendMailToLcP3( FP_MAC_TX_SEGMENT_QUEUE_STATE_IND, 
                                               FpSdPtr->bCcfId, 
                                               MAX_CS_SEGMENT_QUEUE_SIZE,
                                               txCsSegmentsAcknowledged);
                    fp_xbc_SendMailToLc( FP_MAC_CO_DTR_IND, FpSdPtr->bCcfId);
                }
                else
                {
                    // The packet has not been acknowledged.
                    FpCcfDataPtr->CData.txNs -= FpCcfDataPtr->CData.txCsSegmentsInSendProgress;
                    FpCcfDataPtr->CData.txNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                    FpCcfDataPtr->CData.txCsSegmentsInSendProgress = 0;
                    SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                }
            }
            switch(RxPtr->head >> 5)
            {
               case 0:   // Cs 0
               case 1:   // Cs 1
                    {
#ifdef ULE_FEATURE
                        if ( !FpSdPtr->bCcfId && !( ( FpSdPtr->FmidPmid[1] & 0x0F) == 0x0E))            
                        {
                            recFpCsDataSegmentExtendedIndType *NewMailPtr = ( recFpCsDataSegmentExtendedIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentExtendedIndType));

                            NewMailPtr->PrimitiveIdentifier = FP_CS_DATA_SEGMENT_IND;
                            NewMailPtr->bMcei               = FpSdPtr->bCcfId;
                            NewMailPtr->directionSend       = 0;
                            NewMailPtr->bSlot               = CurrentSlot;
                            NewMailPtr->bCarrier            = FpSdPtr->rfcarrier;
                            NewMailPtr->bNr                 = ( uint8)( RxPtr->head >> 5);
                            memcpy( NewMailPtr->bData, RxPtr->tail, 5);
                            NewMailPtr->partToActAs          = SC_PART_TO_ACT_AS_FIXED;
                            memcpy( NewMailPtr->lsig, &FpSdPtr->FmidPmid[1], 3);
                            NewMailPtr->lsig[0]              &= 0x0F;
                            NewMailPtr->combinedMcei         = FpSdPtr->bCcfId;
                            mac_DeliverMail( ( uint8 *)NewMailPtr);
                        }
                        else
#endif
                        {
                            recFpCsDataSegmentIndType XDATA * XDATA NewMailPtr;

                            NewMailPtr = ( recFpCsDataSegmentIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentIndType));
                            NewMailPtr->PrimitiveIdentifier = FP_CS_DATA_SEGMENT_IND;
                            NewMailPtr->bMcei               = FpSdPtr->bCcfId;
                            NewMailPtr->bSlot               = CurrentSlot;
                            NewMailPtr->bCarrier            = FpSdPtr->rfcarrier;
                            NewMailPtr->bNr                 = ( uint8)( RxPtr->head >> 5);
                            memcpy( NewMailPtr->bData, RxPtr->tail, 5);
                            mac_DeliverMail( ( uint8 *)NewMailPtr);
                        }

                        FpCcfDataPtr->CData.rxNr++;
                        FpCcfDataPtr->CData.rxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;

                        // PRINTF( "R DLC CS %*B\n", 6, &RxPtr->head); 
                        
                        #ifdef PROTOCOL_SUSPEND_CONNECTION
                           fp_xbc_bSuspendCsCnt = 0x20;
                        #endif
                    }
                    break;

               case 3:                   // Nt, in connection check
                  if((*((uint16 *)(&rfpi[0])) == *((uint16 *)(&RxPtr->tail[0]))) &&
                     (*((uint16 *)(&rfpi[2])) == *((uint16 *)(&RxPtr->tail[2]))) &&
                     ((rfpi[4] & 0xfe) == (RxPtr->tail[4] & 0xfe))) /* mask repeater bit */
                  {
                     FpSdPtr->T201timer = MAC_NORFPI_LOCKTIME;  // Reset timer when valid RFPI are received

                     // Update the syncronisation window on correct RFPI.
                     #ifdef PROTOCOL_SUSPEND_CONNECTION
                     if(FpSdPtr->bSuspendState != 2)
                     #endif
                     {
                        build_fp_NewSyncWindow(CurrentSlot);
                     }
                  }
                  else
                  {
                     // Correct A-CRC but wrong Nt. This can happen f.x. during
                     // bearer handover with repeaters.
                        if(FpSdPtr->QualityCount > 0)
                        {
                           fp_xbc_SendBearerReleaseInd(0);
                           SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_RELEASE_BEARER);
                        }
                  }
                  break;
               case 2:
               case 4:
               case 5:
                  break;            // Unused
               case 6:                 // MAC layer control Mt
               case 7:                 // First Mt
                  if ( RxPtr->tail[0] != MAC_MT_HDR_QUALITY | 0x7) {
                    // no prolonged preamble trace
#ifdef STUB_DEBUG_XBC
                    PRINTF ("MacRcv (TBC): [%*B]\n", 6, &RxPtr->head);
#endif
                  }
                  switch(RxPtr->tail[0])
                  {
#ifdef ULE_FEATURE
                    case 0xA2 :
                        PRINTF( "MacRcv ULE [B: %*B]\n", 40, build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer));
                        
                        memcpy( FpCcfData[FpSdPtr->bCcfId].lastUleData, build_fp_GetDataRxAddress( FpSdPtr->rxPayloadBuffer), 40); 
                        // fall through

                    case 0xAF :
                        TxPtr->head = 0xC1;
                        TxPtr->tail[0] = 0xAF;
                        memcpy( &( TxPtr->tail[1]), &FpSdPtr->FmidPmid[0], 4);
                        suspendAFieldTXProcessing = 1;
                        
                        fp_xbc_SendBearerReleaseInd( 0);
         
                        fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;
                        break;
#endif // ifdef ULE_FEATURE

                     // basic release
                     case MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_RELEASE:   
                       if (memcmp(&FpSdPtr->FmidPmid[0], (uint8 *) &RxPtr->tail[1], 4)) {
                          break;
                       }
                       /* fall-through */

                     // advanced release
                     case MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_RELEASE:
                       memset(FpSdPtr->FmidPmid, 0xff, 4);

                       #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                       if(FpSdPtr->bCfBufferIndex != 0xff)
                       {
                          build_fp_FreeCfBuffer(FpSdPtr->bCfBufferIndex);
                          FpSdPtr->bCfBufferIndex = 0xff;
                       }
                       #endif

                       if(!(FpSdPtr->bCommandFlags&(COMMAND_FLAGS_HANDOVER_FIRST_OTHER | COMMAND_FLAGS_HANDOVER_SECOND_OTHER)))
                       {
                         fp_xbc_SendBearerReleaseInd(1);
                       }

                       CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
                       build_fp_BuildFullTxSlot(CurrentSlot, FpSdPtr->rfcarrier,
                         BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
                       build_fp_BuildFullRxSlot((uint8) (CurrentSlot+NUMBER_OF_SLOTS), FpSdPtr->rfcarrier, BFIELD_DUMMY_BEARER);
                       
                       FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                       ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                       fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;   //xbc_state_IRC;
                       fp_csf_RssiValue[CurrentSlotIndex] = 0xf0;

                       #ifdef PROTOCOL_RF_POWER_CONTROL
                          if(fDummyLowPower)
                          {
                             build_fp_ReduceRfPower(CurrentSlot, 0xff);
                          }
                       #endif

                       #ifdef PROTOCOL_SUSPEND_CONNECTION
                          if(FpSdPtr->bSuspendState == 2)
                          {
                             FpSdPtr->bSuspendState = 0;
                             build_fp_HandleSuspendConnection(0, CurrentSlot);
                          }
                       #endif

                       FindDummyBearer();
                       fp_xbc_bNumberOfBearers--;

                       #ifdef PROTOCOL_FEATURE_SETUP_ON_DUMMY
                          fp_xbc_UpdateBlindSlotInfo();
                       #endif

                       #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
                       if(TESTMODEFLAG)
                       {
                          uint8 bDummyBearerSlotIndex;

                          #if defined(_FULL_BIT_RATE_)
                             bDummyBearerSlotIndex = 0x00;
                             FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                          #elif defined(PROTOCOL_DOUBLE_SLOT) || defined(DECT_16_KHZ)
                             bDummyBearerSlotIndex = 0x03;
                             FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                          #else
                             /* AVM */ 
                             bDummyBearerSlotIndex = 0x02;
                             FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
                          #endif

                          FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                          ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                          fp_xbc_XbcState[bDummyBearerSlotIndex] = xbc_state_REQUEST_DBC;
                          fp_csf_RssiValue[bDummyBearerSlotIndex] = 0xf0;
                       }
                       #endif

                       RunTMUX(TxPtr);
                       TxPtr->head |= MAC_B_FIELD_NO_B_FIELD;
                       goto label_EndOfXbc;

                     case MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_ATTRIBUTES_T_REQ:
                     case MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_ATTRIBUTES_T_REQ:
  
                       // shorten from long to full?
                       if ( ( RxPtr->tail[3] & MAC_SLOT_TYPE_MASK) == ( MAC_SLOT_FULL << 4))
                       {
                           CLR( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT_BACKUP);
                           if ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT)
                               fp_xbc_ChangeSlotToFull();
                       }
                       fp_xbc_NotifyUpperLayersAboutMac();

// SET( FpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                       TxPtr->head = MAC_HDR_MT;
                       memcpy (TxPtr->tail, RxPtr->tail, 5);
                       TxPtr->tail[0] |= MAC_MT_CMD_ATTRIBUTES_T_CFM;
#ifdef STUB_DEBUG_XBC
                       PRINTF ("MacSend (TBC): [%*B]\n", 
                         6, &TxPtr->head);  /* testing!!! */
#endif
                       suspendAFieldTXProcessing = 1;
                       break;
                       // goto label_SetQbitsAndDiversity;

                     #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
                     case 0x21: // MAC test, LoopBack
                        if ( TESTMODEFLAG)
                        {
                            if ( !( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK))
                            {
                                FpSdPtr->rxPayloadBuffer |= GetFreePayloadBuffer();
                                FpSdPtr->txPayloadBuffer |= ( FpSdPtr->rxPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK);
                            }

                            build_fp_LoopBackData( CurrentSlotIndex, FpSdPtr->rxPayloadBuffer);
                            build_fp_DisableScrambler( CurrentSlot);
                            build_fp_DisableScrambler( CurrentSlot + 12);

                            #ifdef LOG_MAC_BMC_STATUS
                            bLastEstablishedSlot = CurrentSlot;
                            #endif

                            PRINTF( "Testmode Loop enabled\n");
                        }

                        break;
                     case 0x22: // MAC test, defeat antenne diversity
                        if(TESTMODEFLAG)
                        {
                           DIVERSITY_MODE = (uint8) (((RxPtr->tail[1] >> 4) & 0x7)+1);
                           
                           PRINTF( "Testmode DiversityMode: %x\n", DIVERSITY_MODE);
                        }
                        break;
                     case 0x2f: // MAC test, Clear test modes
                        if(TESTMODEFLAG)
                        {
                           DIVERSITY_MODE = 0;
                           
                           PRINTF( "Testmode Diversity off\n");
                        }
                        break;
                     #endif
                     #ifdef PROTOCOL_PREAMBLE_DIVERSITY
                     case 0x37:
                        if(DIVERSITY_MODE == 0)
                        {
                           build_fp_EnablePreambleDiversity(CurrentSlot);
                           /* altes Schema: kein FAD */ 
#ifdef undef
                           /* do not set preamble diversity */
                           SET(FpSdPtr->bFlags, XBC_FLAGS_PREAMBLE_DIVERSITY);
#endif
                        }
                        break;
                     #endif
                     case 0x50:  // Start encryption.
                        if(!memcmp(&FpSdPtr->FmidPmid[0], (uint8 *) &RxPtr->tail[1], 4))
                        {
                           if (FpSdPtr->bFlags & XBC_FLAGS_ENCRYPTION_KEY_AVAILABLE) {
                             if(!(FpSdPtr->bCommandFlags&COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM))
                             {
                                SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM);
                                FpSdPtr->bGeneralCounter = 0;

                                // Enable Tx encryption.
                                build_fp_EnableEncryption(CurrentSlot);
                             }
                           } else {
#ifdef STUB_DEBUG_XBC
                             PRINTF ("ignore enc: no key\n");
#endif
                           }
                        }
                        break;
                     case 0x52:  // Start encryption grant.
                        if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM)
                        {
                           CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM);

                           fp_xbc_SendMailToLc(FP_MAC_ENC_EKS_IND, FpSdPtr->bCcfId);
                           SET(FpCcfData[FpSdPtr->bCcfId].bCcfFlags, CCF_FLAGS_ENCRYPTION_ACTIVE);

                           #ifdef PCCOMPILE
                              PrintfInt("XXXXXXXXX Start encryption slot %d, id %d\n", CurrentSlot, FpSdPtr->bCcfId);
                           #endif


                        }
                        break;

#if !defined(AVM_PRODTEST)
                    case ( MAC_MT_HDR_BASIC_CONNECTION | MAC_MT_CMD_BANDWIDTH_T_CFM) :
                    case ( MAC_MT_HDR_ADVANCED_CONNECTION | MAC_MT_CMD_BANDWIDTH_T_CFM) :
                        // bfield to data confirm.
                        if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BANDWIDTH_T_REQ)
                        {
                           CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_BANDWIDTH_T_REQ);

                           // inform higher layer
                           // fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 
                           //                    ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) ? 5 : 1, 0);
                        }
                        break;

                     case ( MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_CFM) :
                     case ( MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                        if ( ( RxPtr->tail[1] == fmid[0]) && ( ( RxPtr->tail[2] & 0xE0) == ( fmid[1] & 0xE0)))
                        {
                           // bfield to data confirm.
                           if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ)
                           {
                              uint8 bBufferDataType = AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38;

                              CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);

                              // data protocol in full slot only, because of the SC14434 based base stations without long-B-Field-CRC support
                              if ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT)
                              {
                                  CLR( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT);
                                  SET( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT_BACKUP);
                                  
                                  FpSdPtr->txPayloadBuffer &= ~AUDIO_BUFFER_WIDEBAND;
                                  FpSdPtr->rxPayloadBuffer &= ~AUDIO_BUFFER_WIDEBAND;
                                  build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_MUTE);
                                  build_fp_BuildFullRxSlot( CurrentSlot + NUMBER_OF_SLOTS, FpSdPtr->rfcarrier, BFIELD_MUTE);
                              }

                              // set bfield protected data state and reinit slots with protected data
                              if ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC)
                              {
                                  CLR( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING);
                                  SET( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX);
                                  CLR( FpSdPtr->operationFlags, XBC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC); // sync rxNr new
                              }
                              else
                              {
                                  CLR( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                      | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX
                                                      | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);
                                  SET( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING);

#if defined(USE_DECT_MONITOR)
                                  if (!build_fp_is_encryption_active (CurrentSlot)) {
                                      /* Nur wenn keine Verschluesselung aktiv ist, */
                                      /* kann die R-CRC vom dect_manager verwendet */
                                      /* werden (DECT Spec - Tx: Crypt vor R-CRC) */
                                      bBufferDataType = AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA;
                                  }
#endif
                              }

                              build_fp_ConnectTxAudio( CurrentSlot, 
                                                       0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                                                       FpSdPtr->txPayloadBuffer | bBufferDataType);
                              build_fp_ConnectRxAudio( CurrentSlot, 
                                                       0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                                                       FpSdPtr->rxPayloadBuffer | AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38);
                              
                              // inform higher layer
                              fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 
                                                 ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) ? 5 : 1, 0);
                           }
// SET( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                        }   
                        break;

                     case ( MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_CFM) :
                     case ( MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_CFM | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) :
                        if ( ( RxPtr->tail[1] == fmid[0]) && ( ( RxPtr->tail[2] & 0xE0) == ( fmid[1] & 0xE0)))
                        {
                           // bfield to data confirm.
                           if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ)
                           {
                              CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);

                              // reset bfield protected data state and reinit slots with audio
                              CLR( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                  | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                  | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX
                                                  | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);

                              // restore long slot if prev protected data
                              if ( FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT_BACKUP)
                              {
                                  // CLR( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT_BACKUP);
                                  // SET( FpSdPtr->bFlags, XBC_FLAGS_LONG_SLOT);

                                  FpSdPtr->txPayloadBuffer |= AUDIO_BUFFER_WIDEBAND;
                                  FpSdPtr->rxPayloadBuffer |= AUDIO_BUFFER_WIDEBAND;

                                  // suspend Q2 simulation for the pp driven handover period!
                                  FpSdPtr->q2SimulationCount = QUALITY_EVALUATION_Q2_SIMULATION_SUSPEND_COUNT;

/* don't prolong slot here; instead wait for handover to long-slot form portable part
                                  build_fp_BuildFullTxSlot( CurrentSlot, FpSdPtr->rfcarrier, BFIELD_SLOT_LONG | BFIELD_MUTE);
                                  build_fp_BuildFullRxSlot( CurrentSlot + NUMBER_OF_SLOTS, FpSdPtr->rfcarrier, BFIELD_SLOT_LONG | BFIELD_MUTE);
*/
                                  if ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC)
                                  {
                                      SET( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_POSTAMBLE);
                                  }
                                  StartTimer( HANDOVER_REQUESTED_TIMER_0 + FpSdPtr->bCcfId, T202);
                              }
                              else
                              {
                                  build_fp_ConnectTxAudio( CurrentSlot, 
                                                           0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                                                           FpSdPtr->txPayloadBuffer 
                                                         | ( ( FpCcfData[FpSdPtr->bCcfId].bCcfFlags & CCF_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE));
                                  build_fp_ConnectRxAudio( CurrentSlot, 
                                                           0/*FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT*/, // is never long here!
                                                           FpSdPtr->rxPayloadBuffer 
                                                         | ( ( FpCcfData[FpSdPtr->bCcfId].bCcfFlags & CCF_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE));

                                  // inform higher layer
                                  fp_xbc_SendP3Mail( FP_CCF_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 
                                                     ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) ? 4 : 0, 0);
                                  fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 
                                                     ( RxPtr->tail[0] & MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC) ? 4 : 0, 0);
                              }
                           }
                        }   
                        break;
#endif

                     #ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
                     case 0x78:  //Allow Cipher control
                        if((!memcmp(&RxPtr->tail[1],&rfpi[1],3)) && 
                           ((RxPtr->tail[4] & 0xfe) == (rfpi[4] & 0xfe)) &&
                           (bRepeaterControl&0x01))
                        {
                           SET(FpSdPtr->bFlags,XBC_FLAGS_ALLOW_CIPHER_CONTROL);
                           bRepeaterConnected = 1;
                        }
                        break;

                      case 0x79:  //Cspher turn off
                        if((!memcmp(&RxPtr->tail[1],&rfpi[0],4)) && 
                           (FpSdPtr->bFlags&XBC_FLAGS_ALLOW_CIPHER_CONTROL) && 
                           (bRepeaterControl&0x01))
                        {
                           fp_xbc_SetRepeaterMode (1);
                        }
                        break;
                     #endif

                     #ifdef PROTOCOL_RF_POWER_CONTROL
                     case 0x39:   // Quality control, power control.
                        #ifdef PCCOMPILE
                           LogComment("Quality control, power, up/down %d, rssi %d, crc %02X", RxPtr->tail[1], RxPtr->tail[2], RxPtr->tail[3]);
                        #endif
                        if(fFullPower == FALSE)
                        {
                           if(RxPtr->tail[1] == 0x03)
                           {
                              // Increase RF power due to CRC error
                              #ifdef PCCOMPILE
                                 LogComment("Increase RF power due to CRC error");
                              #endif
                              build_fp_IncreaseRfPower(CurrentSlot, EEIR_VAL(PowerCrcStepUp));
                              FpSdPtr->bPowerCrcHighPowerCnt = EEIR_VAL(PowerCrcHighCnt);
                           }
                           else if(RxPtr->tail[1] == 0x01)
                           {
                              // Reduce RF power
                              #ifdef PCCOMPILE
                                 LogComment("Reduce RF power");
                              #endif
                              if(FpSdPtr->bPowerCrcHighPowerCnt == 0)
                              {
                                 build_fp_ReduceRfPower(CurrentSlot, EEIR_VAL(PowerRssiStepDown));
                              }
                           }
                           else if(RxPtr->tail[1] == 0x02)
                           {
                              // Increase RF power
                              #ifdef PCCOMPILE
                                 LogComment("Increase RF power");
                              #endif
                              build_fp_IncreaseRfPower(CurrentSlot, EEIR_VAL(PowerRssiStepUp));
                           }
                        }
                        break;
                     #endif

                     #ifdef PROTOCOL_SUSPEND_CONNECTION
                     case 0x3C:
                        FpSdPtr->bSuspendState = 2;
                        SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);
                        FpSdPtr->bSuspendCommand = 2;

                        if((FpCcfData[FpSdPtr->bCcfId].bCcfFlags&CCF_FLAGS_SUSPEND_CONNECTION) == 0)
                        {
                           SET(FpCcfData[FpSdPtr->bCcfId].bCcfFlags, CCF_FLAGS_SUSPEND_CONNECTION);
                           SendMailP1(BASECTRL_PROTOCOL_CLIENT, FP_MAC_SUSPEND_CONNECTION_IND, FpSdPtr->bCcfId);
                        }
                        #ifdef PCCOMPILE
                           PrintfInt("start suspend\n");
                        #endif
                        break;
                     case 0x3D:
                        FpSdPtr->bSuspendState = 2;
                        #ifdef PCCOMPILE
                           PrintfInt("Connection suspended\n");
                        #endif
                        break;
                     case 0x3E:
                        FpSdPtr->bSuspendState = 0;
                        SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);
                        FpSdPtr->bSuspendCommand = 4;

                        build_fp_HandleSuspendConnection(0, CurrentSlot);

                        if(FpCcfData[FpSdPtr->bCcfId].bCcfFlags&CCF_FLAGS_SUSPEND_CONNECTION)
                        {
                           CLR(FpCcfData[FpSdPtr->bCcfId].bCcfFlags, CCF_FLAGS_SUSPEND_CONNECTION);
                           SendMailP1(BASECTRL_PROTOCOL_CLIENT, FP_MAC_RESUME_CONNECTION_IND, FpSdPtr->bCcfId);
                        }
                        #ifdef PCCOMPILE
                           PrintfInt("start resume\n");
                        #endif
                        break;
                     case 0x3F:
                        FpSdPtr->bSuspendState = 0;

                        build_fp_HandleSuspendConnection(0, CurrentSlot);

                        #ifdef PCCOMPILE
                           PrintfInt("Connection suspended\n");
                        #endif
                        break;
                     #endif
                  }
                  break;
            }


            // Handle Cf
            #if defined(PROTOCOL_ADVANCED_CONNECTIONS) && !defined(PROTOCOL_DOUBLE_SLOT)
            if(FpSdPtr->bFlags&XBC_FLAGS_ADVANCED_CONNECTION)
            {
               uint8 XDATA bNumberOfCfFragments;

               switch((RxPtr->head&0x0e)>>1)
               {
                  case 0x02:    // All Cf 0
                  case 0x03:    // All Cf 1
                     #ifdef PCCOMPILE
                        LogComment("All CF, %02X, %02X", B0_B1_B2_B3_CRC_OK, (RxPtr->head&0x0e)>>1);
                     #endif
                     if(B0_B1_B2_B3_CRC_OK)
                     {
                        bNumberOfCfFragments = 4;
                        goto label_SendCfDataSegmentInd;
                     }
                     else
                     {
                        Cf_Q2_Patt = 1;
                     }
                     break;
                  case 0x04:    // Not all Cf 0
                  case 0x05:    // Not all Cf 1
                     #ifdef PCCOMPILE
                        LogComment("Not all CF, %02X, %02X", B0_B1_B2_B3_CRC_OK, (RxPtr->head&0x0e)>>1);
                     #endif
                     if(B0_B1_B2_B3_CRC_OK)
                     {
                        uint8 i;

                        // Find the number of segments.
                        for(i=0; i<4; i++)
                       {
                           #ifdef PCCOMPILE
                                 LogComment("i = %d, %02X, %d", i, FpSdPtr->bCfPtr[8*i], ((FpSdPtr->bCfPtr[8*i]&0x80) == 0x00));
                           #endif

                           if((FpSdPtr->bCfPtr[8*i]&0x80) == 0x00)
                           {
                              // Next subfield contains Cf data.
                              bNumberOfCfFragments = (uint8) (4 - i - 1);
                              #ifdef PCCOMPILE
                                 LogComment("bNumberOfCfFragments %d", bNumberOfCfFragments);
                              #endif
                              goto label_SendCfDataSegmentInd;
                           }
                        }
                        // This should not occur, but it might be allowed to send a Cf message with 0 fragments.
                        break;

                        label_SendCfDataSegmentInd:
                        {
                           recFpCfDataSegmentIndType XDATA * XDATA NewMailPtr;

                           NewMailPtr = (recFpCfDataSegmentIndType*) mac_AllocateMailPacket(FP_CCF_TASK, (uint16) (sizeof(recFpCfDataSegmentIndType) - 1 + bNumberOfCfFragments*8));
                           NewMailPtr->PrimitiveIdentifier = FP_CF_DATA_SEGMENT_IND;
                           NewMailPtr->bMcei = FpSdPtr->bCcfId;
                           NewMailPtr->bSlot = CurrentSlot;
                           NewMailPtr->bCarrier = FpSdPtr->rfcarrier;
                           NewMailPtr->bNr = (uint8) ((RxPtr->head&0x02)>>1);
                           NewMailPtr->bNumberOfSegments = bNumberOfCfFragments;
                           memcpy(&NewMailPtr->bData[0], (uint8*) &FpSdPtr->bCfPtr[8*(4-bNumberOfCfFragments)], bNumberOfCfFragments*8);
                           mac_DeliverMail((uint8*) NewMailPtr);
                        }
                     }
                     else
                     {
                        Cf_Q2_Patt = 1;
                     }
                     break;
               }
            }
            #endif

            // Handle minigap data.
            #ifdef MINIGAP_DATA
               if ( FpSdPtr->rxPayloadBuffer == AUDIO_BUFFER_DATA)
               {
                  if(RxPtr->head&0x02)
                  {
                     #ifdef MINIGAP_DATA_DOUBLE_SLOT
                     if((B0_B1_B2_B3_CRC_OK) && (B4_B5_B6_B7_B8_B9_CRC_OK))
                     #else
                     if(B0_B1_B2_B3_CRC_OK)
                     #endif
                     {
                        m_data_Receive(build_fp_GetDataRxAddress(CurrentSlot), FpSdPtr->bCcfId);
                     }
                  }
               }
            #endif
         // memset( build_fp_GetDataTxAddress( CurrentSlot, FpSdPtr->txPayloadBuffer), CurrentSlot, 40); 

#if !defined(AVM_PRODTEST)
            if ( ( FpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING)
              && ( ( RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_U_TYPE_1)
              && B3_CRC_OK)
            {
                recDataType40 XDATA * XDATA NewMailPtr;
                
                NewMailPtr = ( recDataType40 *)mac_AllocateMailPacket( UI_TASK,
                    sizeof (recDataType40));
                NewMailPtr->PrimitiveIdentifier = FP_MAC_HIGHSPEED_DATA_IND;
                NewMailPtr->bData[0] = FpSdPtr->bCcfId;
                memcpy( &NewMailPtr->bData[1], rxPayloadBufferPtr, MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT);
#ifdef undef
                PRINTF( "HS Data Receive %d [%*B]\n", 
                        FpSdPtr->bCcfId, 
                        16, &NewMailPtr->bData[1]);
#endif
                mac_DeliverMail( ( uint8 *)NewMailPtr);
/*
                uint8 *xxx = build_fp_GetDataRxAddress( CurrentSlot, FpCcfData[FpSdPtr->bCcfId].bRxAudioBuffer);
                PRINTF( "HS Data Receive: %X [%*B]\n", CRC_BITS, 8, xxx);
                // MAC_DATA_Receive( build_pp_GetDataRxAddress( CurrentSlot), MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT);
                
                if ( xxx[0] == 255)
                    SET( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ);
*/
            }

            if ( ( FpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)
              && ( ( RxPtr->head & MAC_B_FIELD_MSK) == MAC_B_FIELD_U_TYPE_1))
            {
                if ( B3_CRC_OK)
                {
                    uint8 rxCsSegmentNumber = rxPayloadBufferPtr[0] / MAX_CS_SEGMENT_SIZE;
                    uint8 rxCsSegmentIndex;
                    uint8 rxNr              = ( rxPayloadBufferPtr[0] > ( rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE)) ? ( rxPayloadBufferPtr[( rxCsSegmentNumber * MAX_CS_SEGMENT_SIZE) + 1] & DLC_ACC_FIRST_TRANSPORTED_SEQUENCE_NUMBER_MASK) : 0xFF;

                    // PRINTF( "R DLC Data %d, %*B\n", rxPayloadBufferPtr[0], rxPayloadBufferPtr[0], &rxPayloadBufferPtr[1]); 
                    
                    if ( ( rxNr != 0xFF) && !( FpSdPtr->operationFlags & XBC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC))
                    {
//                        PRINTF( "R %d DLC sync nr %d -> %d\n", CurrentSlot, FpCcfDataPtr->CData.rxNr, rxNr);
                        
                        FpCcfDataPtr->CData.rxNr = rxNr;
                        SET( FpSdPtr->operationFlags, XBC_OPERATION_FLAG_DLC_SEQ_NR_IN_SYNC);
                    }

                    for ( rxCsSegmentIndex = 0; rxCsSegmentIndex < rxCsSegmentNumber; rxCsSegmentIndex++)
                    {
                        if ( ( rxNr == 0xFF) || ( rxNr == FpCcfDataPtr->CData.rxNr))
                        {
                            recFpCsDataSegmentIndType XDATA * XDATA NewMailPtr;

                            NewMailPtr = ( recFpCsDataSegmentIndType *)mac_AllocateMailPacket( FP_CCF_TASK, sizeof( recFpCsDataSegmentIndType));
                            NewMailPtr->PrimitiveIdentifier = FP_CS_DATA_SEGMENT_IND;
                            NewMailPtr->bMcei               = FpSdPtr->bCcfId;
                            NewMailPtr->bSlot               = CurrentSlot;
                            NewMailPtr->bCarrier            = FpSdPtr->rfcarrier;
                            NewMailPtr->bNr                 = 0xFF;
                            memcpy( NewMailPtr->bData, &rxPayloadBufferPtr[ 1 + ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE)], MAX_CS_SEGMENT_SIZE);
                            mac_DeliverMail( ( uint8 *)NewMailPtr);

                            FpCcfDataPtr->CData.rxNr++;
                            FpCcfDataPtr->CData.rxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                        }       
                        
                        if ( rxNr != 0xFF)
                        {
                            rxNr++;
                            rxNr &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                        }
                    }
/*
                    if ( rxPayloadBufferPtr[0] > ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE))
                    {
                        if ( rxPayloadBufferPtr[ ( rxCsSegmentIndex * MAX_CS_SEGMENT_SIZE) + 1] & DLC_ACC_OPERATION_FLAG_Q1_ACK_REQUESTED)
                        {
                            if ( FpCcfDataPtr->CData.flags & CDATA_FLAG_Q1_ACK_REQUESTED)
                                SET( FpCcfDataPtr->CData.flags, CDATA_FLAG_Q1_ACK_ACTIVE);
                        }
                    }
*/
                }
                else
                {
                    Cf_Q2_Patt = 1;
                }
            }
#endif
         }
         else
         {
            if ( FpSdPtr->bFlags & XBC_FLAGS_CS_DATA_WAIT_FOR_ACK)
            {
               CLR(FpSdPtr->bFlags, XBC_FLAGS_CS_DATA_WAIT_FOR_ACK);

               // The packet has not been acknowledged.
               FpCcfData[FpSdPtr->bCcfId].CData.txNs -= FpCcfData[FpSdPtr->bCcfId].CData.txCsSegmentsInSendProgress;
               FpCcfData[FpSdPtr->bCcfId].CData.txNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
               FpCcfData[FpSdPtr->bCcfId].CData.txCsSegmentsInSendProgress = 0;
               SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
            }
#ifdef STUB_DEBUG_XBC
            PRINTF ("[%u]MAC-TBC: A_CRC, sync: %u\n", CurrentSlot, SYNC_OK);    /* testing!!! */
#endif
         }

         // some BMC's handles the mute automatically but no automatic handling for long slot.
         /*--- build_fp_HandleMuteRxAudio(CurrentSlot); ---*/

         #ifdef PROTOCOL_RF_POWER_CONTROL
            if(!A_X_CRC_OK)
            {
               FpSdPtr->bPowerCrcSum++;
               FpSdPtr->bPowerRssiArr[FrameNumber] = 0xff;

               if(FrameNumber == 6)
               {
                  // We didn't receive any information from the FP, so we might
                  // have missed a request for more power, so increase our
                  // transmit power, but only for the rest of this and the next
                  // multiframe.
                  build_fp_IncreaseRfPower(CurrentSlot, EEIR_VAL(PowerCrcStepUp));
                  FpSdPtr->bPowerCrcSum = 2;
               }
            }
            else
            {
               FpSdPtr->bPowerRssiArr[FrameNumber] = build_fp_GetRssi((uint8) (CurrentSlot+NUMBER_OF_SLOTS));
            }

            if(FrameNumber == 0)
            {
               if(FpSdPtr->bPowerCrcHighPowerCnt > 0)
               {
                  FpSdPtr->bPowerCrcHighPowerCnt--;
               }
            }
         #endif



         // Check for RFPI handshake.
         if(FrameNumber == 0)
         {
            FpSdPtr->T201timer--;
            if(FpSdPtr->T201timer==0)  //No RFPI received
            {
               label_LhjReleaseBearer:
               fp_xbc_SendBearerReleaseInd(2);
               // Release the bearer.
               SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_RELEASE_BEARER);
    // PRINTF ("MAC:RELEASE 4, Slot: %u\n", CurrentSlot);     /* testing!!! */
            }
         }

         if (FpCcfData[FpSdPtr->bCcfId].T218timer) {
           if (!--FpCcfData[FpSdPtr->bCcfId].T218timer) {
             fp_xbc_SendChangeAudioTypeCfm (MAC_ERR_CHANGE_AUDIO_LONG_TMO);
           }
         }

         if(FpSdPtr->bFlags&XBC_FLAGS_START_RX_ENCRYPTION)
         {
            CLR(FpSdPtr->bFlags, XBC_FLAGS_START_RX_ENCRYPTION);

            // Enable Rx encryption.
            build_fp_EnableEncryption((uint8) (CurrentSlot+NUMBER_OF_SLOTS));
         }

#ifdef undef
         if (FpSdPtr->bCommandFlags & COMMAND_FLAGS_FULL_SLOT) {
           PRINTF ("Rx: %x, %*B\n", 
             FpSdPtr->bCommandFlags, 6, &RxPtr->head);  /* testing!!! */
         }
#endif
/*
switch( RxPtr->head >> 5)
{
    case 0 : // Cs 0
    case 1 : // Cs 1
        if ( A_CRC_OK)
            PRINTF( "X%d[%x]", CurrentSlot, FpSdPtr->bCommandFlags);
        break;
}
*/
         if ( !suspendAFieldTXProcessing)
         { 
             if ( FpSdPtr->bCommandFlags)
             {
                FpCcfDataType XDATA *FpCcfDataPtr = &FpCcfData[FpSdPtr->bCcfId];

                if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_QUALITY_CONTROL)
                {
                   // Quality control during bearer handover.
                   if(A_CRC_OK)
                   {
                      FpSdPtr->QualitySum++;

                      // Also count Q2
                      if(RxPtr->head & Q2)
                         FpSdPtr->QualitySum++;
                   }

                   if(X_CRC_OK)
                      FpSdPtr->QualitySum++;

    //               if((RxPtr->RXST1&0x0f) == 0)
                   if(Z_CRC_OK)
                      FpSdPtr->QualitySum++;

                   FpSdPtr->QualityCount--;
                   if((FpSdPtr->QualityCount)==0)
                   {
                      recFpBearerQualityIndType *NewMailPtr;

                      NewMailPtr = (recFpBearerQualityIndType*) mac_AllocateMailPacket(FP_CCF_TASK, sizeof(recFpBearerQualityIndType));
                      NewMailPtr->PrimitiveIdentifier = FP_BEARER_QUALITY_IND;
                      NewMailPtr->bMcei = FpSdPtr->bCcfId;
                      NewMailPtr->bSlot = CurrentSlot;
                      NewMailPtr->bCarrier = FpSdPtr->rfcarrier;
                      NewMailPtr->bQualitySum = FpSdPtr->QualitySum;
                      mac_DeliverMail((uint8*) NewMailPtr);

                      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_QUALITY_CONTROL);
                   }
                }


                if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_CONNECT_AUDIO)
                {
                  if ( FpSdPtr->bFlags & XBC_FLAGS_MUTE_RX)
                  {
                     CLR( FpSdPtr->bFlags, XBC_FLAGS_MUTE_RX);
                     build_fp_ConnectRxAudio( CurrentSlot, 
                                              FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                              FpSdPtr->rxPayloadBuffer | AUDIO_BUFFER_MUTE);
                     CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                  }
                  else
                  {
                      uint8 payloadBufferAttributes = ( ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE)
                                                    | ( ( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                                            | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                            | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)) ? AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38 : 0);
                     
                      build_fp_ConnectTxAudio( CurrentSlot, 
                                               FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                               FpSdPtr->txPayloadBuffer | payloadBufferAttributes);
                      build_fp_ConnectRxAudio( CurrentSlot, 
                                               FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                               FpSdPtr->rxPayloadBuffer | payloadBufferAttributes);

                      #ifdef LOG_MAC_BMC_STATUS
                      bLastEstablishedSlot = CurrentSlot;
                      #endif
                      if (((FpSdPtr->rxPayloadBuffer | payloadBufferAttributes) &
                          (AUDIO_BUFFER_DATA_TYPE_MASK | AUDIO_BUFFER_MUTE)) == 
                          AUDIO_BUFFER_MUTE) {
                          /* keine Daten, nur Mute: */
                          /* Rx Buffer initialisieren, damit der DSP beim spaeteren */
                          /* Unmute auf initialisierte Daten greift */
                          /* seltsamerweise funktioniert das nicht bei der */
                          /* Unmutebehandlung in FP_MAC_MUTE_MODE ?! */
                          build_fp_MuteRxBuffer (FpSdPtr->rxPayloadBuffer,
                              FpSdPtr->pcmSlotNumber);
                      }
                      /* Mute/Unmute gleich mit loeschen, damit ConnectTx/RxAudio() */
                      /* nicht sinnlos doppelt aufgerufen werden (kostet Zeit) */
                      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO |
                          COMMAND_FLAGS_MUTE | COMMAND_FLAGS_UNMUTE);
                  }
                }
                if ( FpSdPtr->bCommandFlags & ( COMMAND_FLAGS_MUTE | COMMAND_FLAGS_UNMUTE)) {
                    uint8 payloadBufferAttributes = ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE)
                                                  | ( ( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                                          | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                          | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX)) ? AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38 : 0);
         
                    build_fp_ConnectTxAudio( CurrentSlot, 
                                             FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                             FpSdPtr->txPayloadBuffer | payloadBufferAttributes);
                    build_fp_ConnectRxAudio( CurrentSlot, 
                                             FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT, 
                                             FpSdPtr->rxPayloadBuffer | payloadBufferAttributes);
                    if (((FpSdPtr->rxPayloadBuffer | payloadBufferAttributes) &
                        (AUDIO_BUFFER_DATA_TYPE_MASK | AUDIO_BUFFER_MUTE)) == 
                        AUDIO_BUFFER_MUTE) {
                        /* keine Daten, nur Mute: */
                        /* Rx Buffer initialisieren, damit der DSP beim spaeteren */
                        /* Unmute auf initialisierte Daten greift */
                        /* seltsamerweise funktioniert das nicht bei der */
                        /* Unmutebehandlung in FP_MAC_MUTE_MODE ?! */
                        build_fp_MuteRxBuffer (FpSdPtr->rxPayloadBuffer,
                            FpSdPtr->pcmSlotNumber);
                    }
                    CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_MUTE | COMMAND_FLAGS_UNMUTE);
                }

                if (FpSdPtr->bCommandFlags & COMMAND_FLAGS_LONG_SLOT) {
                  if (fp_xbc_ChangeSlot (TxPtr, RxPtr, 
                      COMMAND_FLAGS_LONG_SLOT, MAC_SLOT_LONG)) {
                    goto label_SetQbitsAndDiversity;
                  }
                } else if (FpSdPtr->bCommandFlags & COMMAND_FLAGS_FULL_SLOT) {
                  if (fp_xbc_ChangeSlot (TxPtr, RxPtr, 
                      COMMAND_FLAGS_FULL_SLOT, MAC_SLOT_FULL)) {
                    goto label_SetQbitsAndDiversity;
                  }
                } 

                if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_RELEASE_BEARER)
                {
                   CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_RELEASE_BEARER);

                   fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);     // basic bearer release
        /*--- PRINTF ("MAC:RELEASE 5, Slot: %u\n", CurrentSlot); ---*/     /* testing!!! */

                   #ifdef PROTOCOL_SUSPEND_CONNECTION
                      if(FpSdPtr->bSuspendState == 2)
                      {
                         FpSdPtr->bSuspendState = 0;
                         build_fp_HandleSuspendConnection(0, CurrentSlot);
                      }
                   #endif

                   FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                   ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                   fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_SEND_SECOND_RELEASE_1;
                   goto label_SetQbitsAndDiversity;
                }

                if ((FpSdPtr->bCommandFlags & COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM) && 
                    (((FrameNumber)&1)==0)) {
                   // See if encryption protocol is running.
                   FpSdPtr->bGeneralCounter++;
                   if(FpSdPtr->bGeneralCounter == 7)
                   {
                      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_TX_ENCRYPTION_CONFIRM);
                      // The START_CONF has been send 6 times without answer from the PP, so release the connection.
                      goto label_LhjReleaseBearer;
                   }
                   else
                   {
                      fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, 0x51);    // START.CONF
                      /* eigentlich nicht specconform (?), aber zumindest Siemens */
                      /* scheint erst ein weiteres Frame spaeter die Encryption */
                      /* einzuschalten */
                      // Start the Rx encryption AFTER next Rx interrupt.
                      SET(FpSdPtr->bFlags, XBC_FLAGS_START_RX_ENCRYPTION);
                   }

                   goto label_SetQbitsAndDiversity;
#if !defined(AVM_PRODTEST)
                } 
                else if ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BANDWIDTH_T_REQ) && ( ( FrameNumber & 1) == 0))
                {
                    // reset tx buffer before we go to different multibearer service
                    build_fp_MuteTxBuffer( FpSdPtr->txPayloadBuffer);
                    
                    if ( FpSdPtr->bGeneralCounter >= 6)
                    {
                        FpSdPtr->bGeneralCounter = 0;

                        CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_BANDWIDTH_T_REQ);
                         
                        // inform higher layer about failure
                        // fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 5, 1);
                            
                        goto label_RunTMux;
                    }
                    else
                    {
                        FpSdPtr->bGeneralCounter++;
                       
                        TxPtr->head = MAC_HDR_MT;
                        TxPtr->tail[0] = ( ( ( FpSdPtr->bFlags & XBC_FLAGS_ADVANCED_CONNECTION) ? MAC_MT_HDR_ADVANCED_CONNECTION : 0) | MAC_MT_CMD_BANDWIDTH_T_REQ);
                        TxPtr->tail[1] = NumberOfBits( FpCcfDataPtr->extendedPcmSlotMask);
                        TxPtr->tail[2] = FpCcfDataPtr->extendedPcmServiceType;
                        TxPtr->tail[3] = 0xFF;
                        if ( ( FpCcfDataPtr->extendedPcmSlotNumberAndAttributes & AUDIO_BUFFER_DATA_BUFFER_MASK) != AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED)
                            TxPtr->tail[4] = 0; // default logical bearer has audio capability
                        else
                            TxPtr->tail[4] = 0x0F; // no logical bearer has audio capability
#ifdef STUB_DEBUG_XBC
                        PRINTF ("MacSend: Bandwidth_t [%*B] %x\n", 6, &TxPtr->head, FpCcfDataPtr->extendedPcmSlotMask);
#endif
                        
                        goto label_SetQbitsAndDiversity;
                    }
                }
                else if ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ) && ( ( FrameNumber & 1) == 0))
                {
                    // if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                    // { 
                    //     SET( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX);
                    // }

                    // reset tx buffer before we go to data service
                    build_fp_MuteTxBuffer( FpSdPtr->txPayloadBuffer);
                    
                    if ( FpSdPtr->bGeneralCounter >= 6)
                    {
                        FpSdPtr->bGeneralCounter = 0;

                        if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                        {
                            CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                            // if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                            // { 
                            //     CLR( FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX);
                            // }
                            
                            // inform higher layer about failure
                            fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 5, 1);
                            
                            goto label_RunTMux;
                        }
                        else
                        {
                            CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ);
                            
                            // switch to bfield protected data protocol has failed, release the connection.
                            goto label_LhjReleaseBearer;
                        }
                    }
                    else
                    {
                        FpSdPtr->bGeneralCounter++;

                        if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                            fp_xbc_SendMtMessage( TxPtr, MAC_HDR_MT, MAC_MT_HDR_ESCAPE 
                                                       | MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ 
                                                       | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC);
                        else
                            fp_xbc_SendMtMessage( TxPtr, MAC_HDR_MT, MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_SWITCH_TO_BFIELD_PROTECTED_DATA_REQ);
                        
                        goto label_SetQbitsAndDiversity;
                    }
                }
                else if ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ) && ( ( FrameNumber & 1) == 0))
                {
                    if (FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC) {
                        /* ab sofort keine DLC Beschleunigung mehr */
                        CLR (FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX);
                    }
                    // reset tx buffer before we go back to prev service
                    build_fp_MuteTxBuffer( FpSdPtr->txPayloadBuffer);
                    
                    if ( FpSdPtr->bGeneralCounter >= 6)
                    {
                        FpSdPtr->bGeneralCounter = 0;

                        if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                        {
                            CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ | COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC);
                            if (FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC) {
                                /* Abschaltung gescheitert; DLC Beschleunigung weiterhin aktiv */
                                CLR (FpSdPtr->bFlags, XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX);
                            }
                            
                            // inform higher layer about failure
                            fp_xbc_SendP3Mail( UI_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId, 4, 1);
                            
                            goto label_RunTMux;
                        }
                        else
                        {
                            CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CLOSE_BFIELD_PROTECTED_DATA_REQ);
                            
                            // reset to standard trunk has failed, release the connection.
                            goto label_LhjReleaseBearer;
                        }
                    }
                    else
                    {
                        FpSdPtr->bGeneralCounter++;

                        if ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_BFIELD_PROTECTED_DATA_MODE_DLC)
                            fp_xbc_SendMtMessage( TxPtr, MAC_HDR_MT, MAC_MT_HDR_ESCAPE 
                                                       | MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_REQ
                                                       | MAC_MT_ESCAPE_CMD_BFIELD_PROTECTED_DATA_MODE_BIT_DLC);
                        else
                            fp_xbc_SendMtMessage( TxPtr, MAC_HDR_MT, MAC_MT_HDR_ESCAPE | MAC_MT_ESCAPE_CMD_CLOSE_BFIELD_PROTECTED_DATA_REQ);
                        
                        goto label_SetQbitsAndDiversity;
                    }
#endif
                }
                #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                else if((FpSdPtr->bCommandFlags&COMMAND_FLAGS_CS_DATA_REQ) && (FpSdPtr->bFlags&XBC_FLAGS_ADVANCED_CONNECTION)
                   #ifdef PROTOCOL_DOUBLE_SLOT
                      && (0)
                   #endif
                   )
                {
                   uint8 bNumberOfCfSegments = FpCcfDataPtr->CData.CfData.bNumberOfSegments;

                   CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                   SET(FpSdPtr->bFlags, XBC_FLAGS_CS_DATA_WAIT_FOR_ACK);

                   // Send Cf data packet
                   RunTMUX(TxPtr);

                   {
                      uint8 i;

                      memcpy(&FpSdPtr->bCfPtr[8*(4-bNumberOfCfSegments)], FpCcfDataPtr->CData.CfData.bDataPtr, 8*bNumberOfCfSegments);
                      for(i=0; i<(4-bNumberOfCfSegments); i++)
                      {
                         memcpy(&FpSdPtr->bCfPtr[i*8], MBn_Null_Message, 8);
                      }

                      if(bNumberOfCfSegments < 4)
                      {
                         FpSdPtr->bCfPtr[8*(4-bNumberOfCfSegments-1)] &= 0x7f;   // Set the next subfield to Cf message
                      }
                   }

                   if ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_CS_TX)
                   {
                      if(bNumberOfCfSegments < 4)
                         // Not all Cf, packet number 1
                         TxPtr->head |= MAC_B_FIELD_E_TYPE_NOT_ALL_1;
                      else
                         // All Cf, packet number 1
                         TxPtr->head |= MAC_B_FIELD_E_TYPE_ALL_1;
                   }
                   else
                   {
                      if(bNumberOfCfSegments < 4)
                         // Not all Cf, packet number 0
                         TxPtr->head |= MAC_B_FIELD_E_TYPE_NOT_ALL_0;
                      else
                         // All Cf, packet number 0
                         TxPtr->head |= MAC_B_FIELD_E_TYPE_ALL_0;
                   }

                   goto label_SetQbitsAndDiversity;
                }
                #endif
                else if ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_CS_DATA_REQ) 
                       && ( FpCcfDataPtr->CData.txCsSegmentsInSendProgress < FpCcfDataPtr->CData.txCsSegmentsPending)
                       && ( ( ( ( FrameNumber)&1) == 0)
                #ifdef PROTOCOL_SUSPEND_CONNECTION
                   || (FpSdPtr->bSuspendState == 2)
                #endif
                   ))
                {
                   CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                   SET(FpSdPtr->bFlags, XBC_FLAGS_CS_DATA_WAIT_FOR_ACK);

                   // Send CS data packet
                   if(FpCcfData[FpSdPtr->bCcfId].bCcfFlags & CCF_FLAGS_CS_TX)
                   {
                      TxPtr->head = MAC_HDR_CT_1;          // Header
                   }
                   else
                   {
                      TxPtr->head = MAC_HDR_CT_0;          // Header
                   }
                   FpCcfData[FpSdPtr->bCcfId].CData.flags |= CDATA_FLAG_TX_CS_AFIELD_USED;

                   memcpy( TxPtr->tail, 
                           &FpCcfData[FpSdPtr->bCcfId].CData.bCsSegment[FpCcfData[FpSdPtr->bCcfId].CData.txCsSegmentsInSendProgress*MAX_CS_SEGMENT_SIZE], 
                           MAX_CS_SEGMENT_SIZE);

                   FpCcfData[FpSdPtr->bCcfId].CData.txNs++;
                   FpCcfData[FpSdPtr->bCcfId].CData.txNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                   FpCcfData[FpSdPtr->bCcfId].CData.txCsSegmentsInSendProgress++; 

                   #ifdef PROTOCOL_SUSPEND_CONNECTION
                      fp_xbc_bSuspendCsCnt = 0x20;
                   #endif

                   goto label_SetQbitsAndDiversity;
                }
                else if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_SETUP_FIRST_OTHER)
                {
#ifdef CATIQ
                   if(A_CRC_OK)
#else
                   if(A_X_CRC_OK)
#endif
                   {
                         {
                            // The bearer has now been fully established.
                            CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SETUP_FIRST_OTHER);

                            fp_xbc_ReplaceDummyBearerToTransportBearerIfAppropriate( CurrentSlot, FpSdPtr);
    /*
                            // See if wee are going to close the dummy.
                            if((fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC)
                               #ifdef USA_DECT
                               || (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi_SuspendDummy)
                               #endif
                               || (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi))
                            {
                               // Close the dummy bearer.
                               BroadCastBearerSlot = CurrentSlot;
                               BroadCastBearerCarrier = FpSdPtr->rfcarrier;
                            }
    */
                            #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                            if(FpSdPtr->bFlags&XBC_FLAGS_ADVANCED_CONNECTION)
                            {
                               fp_xbc_SendBearerInd(FP_ADVANCED_BEARER_IND);
                            }
                            else
                            #endif
                            fp_xbc_SendBearerInd(FP_BASIC_BEARER_IND);
                            /*--- fp_xbc_clear_page (FpSdPtr->bCcfId); ---*/
                            goto label_RunTMux;
                         }
                   }
                   else
                   {
                      fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);     // basic bearer release
        // PRINTF ("MAC:RELEASE 6, Slot: %u\n", CurrentSlot);     /* testing!!! */

                      #ifdef PROTOCOL_SUSPEND_CONNECTION
                         if(FpSdPtr->bSuspendState == 2)
                         {
                            FpSdPtr->bSuspendState = 0;
                            build_fp_HandleSuspendConnection(0, CurrentSlot);
                         }
                      #endif

                      FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                      ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                      fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_SEND_SECOND_RELEASE_1;
#ifdef USE_DECT_MONITOR
                      fp_csf_monitor_reset_conn_status (FpSdPtr->bCcfId, 1);
#endif
                      goto label_SetQbitsAndDiversity;
                   }
                }
                else if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_HANDOVER_FIRST_OTHER)
                {
#ifdef CATIQ
                   if(A_CRC_OK)
#else
                   if(A_X_CRC_OK)
#endif
                   {
                      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_HANDOVER_FIRST_OTHER);
                      SET(FpSdPtr->bCommandFlags, COMMAND_FLAGS_HANDOVER_SECOND_OTHER);
                      goto label_RunTMux;
                   }
                   else
                   {
                      // The handover has failed
                      fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);     // basic bearer release
        // PRINTF ("MAC:RELEASE 7, Slot: %u\n", CurrentSlot);     /* testing!!! */
                      #ifdef PROTOCOL_SUSPEND_CONNECTION
                         if(FpSdPtr->bSuspendState == 2)
                         {
                            FpSdPtr->bSuspendState = 0;
                            build_fp_HandleSuspendConnection(0, CurrentSlot);
                         }
                      #endif

                      FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                      ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                      fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_SEND_SECOND_RELEASE_1;
                      goto label_SetQbitsAndDiversity;
                   }
                }
                else if(FpSdPtr->bCommandFlags&COMMAND_FLAGS_HANDOVER_SECOND_OTHER)
                {
#ifdef CATIQ
                   if(A_CRC_OK)
#else
                   if(A_X_CRC_OK)
#endif
                   {
                      /* handover succeded: clear flg prior to fp_xbc HandleT218() */
                      CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_HANDOVER_SECOND_OTHER);
                      fp_xbc_HandleT218 ();

                      fp_xbc_SendBearerInd(FP_BASIC_BEARER_HANDOVER_IND);

                      fp_xbc_ReplaceDummyBearerToTransportBearerIfAppropriate( CurrentSlot, FpSdPtr);
    /*
                      // See if wee are going to close the dummy.
                      if((fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC) 
                         #ifdef USA_DECT
                         || (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi_SuspendDummy)
                         #endif
                         || (fp_xbc_XbcState[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)] == xbc_state_DBC_MeassureRssi))
                      {
                         // Close the dummy bearer.
                         BroadCastBearerSlot = CurrentSlot;
                         BroadCastBearerCarrier = FpSdPtr->rfcarrier;
                      }
    */
                      // In dual slot diversity, don't remove the audio on the old slot.
                      #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                      // In advanced connections we use a set of Cf buffers for
                      // each slot, so don't connect the audion from the old slot
                      if((FpSdPtr->bFlags&XBC_FLAGS_ADVANCED_CONNECTION) == 0)
                      #endif
                      {
                         /* connect the audio */
                         FpCcfDataType *FpCcfDataPtr           = &FpCcfData[FpSdPtr->bCcfId];
                         uint8         payloadBufferAttributes = ( ( FpCcfDataPtr->bCcfFlags & CCF_FLAGS_UNMUTE) ? 0 : AUDIO_BUFFER_MUTE)
                                                               | ( ( FpSdPtr->bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                                                                       | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX
                                                                                       | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)) ? AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38 : 0);
                         
                         FpCcfDataPtr->bPrevSlot = CurrentSlot;
                         build_fp_ConnectTxAudio( CurrentSlot,
                                                  FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                  FpSdPtr->txPayloadBuffer | payloadBufferAttributes);
                         build_fp_ConnectRxAudio( CurrentSlot, 
                                                  FpSdPtr->bFlags & XBC_FLAGS_LONG_SLOT,
                                                  FpSdPtr->rxPayloadBuffer | payloadBufferAttributes); 
                         if ( FpCcfDataPtr->bSlot != 0xff)
                         {
                            // Remove the Rx audio on the old slot.
                            SET(FpSlotData[GET_INDEX_FROM_SLOT( ( uint8)( FpCcfDataPtr->bSlot))].bFlags, XBC_FLAGS_MUTE_RX);
                            SET(FpSlotData[GET_INDEX_FROM_SLOT( ( uint8)( FpCcfDataPtr->bSlot))].bCommandFlags, COMMAND_FLAGS_CONNECT_AUDIO);
                         }
                      }

                      #ifdef LOG_MAC_BMC_STATUS
                         bLastEstablishedSlot = CurrentSlot;
                      #endif

                      goto label_RunTMux;
                   }
                   else
                   {
                      // The handover has failed
                      fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);     // basic bearer release
        // PRINTF ("MAC:RELEASE 8, Slot: %u\n", CurrentSlot);     /* testing!!! */
                      #ifdef PROTOCOL_SUSPEND_CONNECTION
                         if(FpSdPtr->bSuspendState == 2)
                         {
                            FpSdPtr->bSuspendState = 0;
                            build_fp_HandleSuspendConnection(0, CurrentSlot);
                         }
                      #endif

                      FpSdPtr->usedPcmSlotMaskBit = 0;
#if !defined(AVM_PRODTEST)
                      ProtectedDataReleaseBySlotNumberAndCcfId( CurrentSlot, FpSdPtr->bCcfId);
#endif

                      fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_SEND_SECOND_RELEASE_1;
                      goto label_SetQbitsAndDiversity;
                   }
                }
                #ifdef PROTOCOL_SUSPEND_CONNECTION
                else if((FpSdPtr->bCommandFlags&COMMAND_FLAGS_SUSPEND_CMD) /*&& (((FrameNumber)&1)==0)*/)
                {
                   // Send until the message is acknowleded by a Q2 bit.
                   // CLR(FpSdPtr->bCommandFlags, COMMAND_FLAGS_SUSPEND_CMD);

                   TxPtr->head = MAC_HDR_MT;   // Mt header
                   TxPtr->tail[1] = 0x00;   // Parm1:
                   TxPtr->tail[2] = 0x00;   // Parm2
                   TxPtr->tail[3] = 0x00;   // Spare
                   TxPtr->tail[4] = 0x00;   // Spare

                   switch(FpSdPtr->bSuspendCommand)
                   {
                      case 1:   // Suspend request
                         TxPtr->tail[0] = 0x3C;   // Quality control,
                         #ifdef PCCOMPILE
                            PrintfInt("start suspend req\n");
                         #endif
                         break;
                      case 2:   // Suspend confirm
                         TxPtr->tail[0] = 0x3D;   // Quality control,
                         #ifdef PCCOMPILE
                            PrintfInt("start suspend cfm\n");
                         #endif
                         break;
                      case 3:   // Resume request
                         TxPtr->tail[0] = 0x3E;   // Quality control,
                         #ifdef PCCOMPILE
                            PrintfInt("start resume req\n");
                         #endif
                         break;
                      case 4:   // Resume confirm
                         TxPtr->tail[0] = 0x3F;   // Quality control,
                         #ifdef PCCOMPILE
                            PrintfInt("start resume cfm\n");
                         #endif
                         break;
                   }
                }
                #endif
                else {
                   goto label_RunTMux;
                }
             }
             else
             {
                label_RunTMux:

                #ifdef PROTOCOL_RF_POWER_CONTROL
                // Power control
                if(FrameNumber == 6)
                {
                   uint8 i, bMinRssi;

                   bMinRssi = 0xff;

                   for(i=0; i<16; i++)
                   {
                      if(FpSdPtr->bPowerRssiArr[i] != 0xff)
                      {
                         if(FpSdPtr->bPowerRssiArr[i] < bMinRssi)
                         {
                            bMinRssi = FpSdPtr->bPowerRssiArr[i];
                         }
                      }
                   }

                   TxPtr->head = MAC_HDR_MT;   // Mt header
                   TxPtr->tail[0] = MAC_MT_HDR_QUALITY | 0x9;  // Quality
                   // TxPtr->tail[1] filled in below
                   TxPtr->tail[2] = bMinRssi;        // Rssi
                   TxPtr->tail[3] = CRC_BITS;        // CRC
                   TxPtr->tail[4] = FpSdPtr->bPowerCrcSum; // CRC
                   if(FpSdPtr->bPowerCrcSum > EEIR_VAL(PowerCrcLimit))
                   {
                      TxPtr->tail[1] = 0x03;  // Increase RF power due to CRC errors.

                      // Increase own Tx power.
                      #ifdef PCCOMPILE
                         LogComment("Increase own Tx RF power due to receive CRC error");
                      #endif
                      if(fFullPower == FALSE)
                      {
                         build_fp_IncreaseRfPower(CurrentSlot, EEIR_VAL(PowerCrcStepUp));
                      }
                      FpSdPtr->bPowerCrcHighPowerCnt = EEIR_VAL(PowerCrcHighCnt);
                   }
                   else if((bMinRssi < EEIR_VAL(PowerLowRssiLimit)) && (bMinRssi != 0xff))
                   {
                      TxPtr->tail[1] = 0x02;  // increase RF power
                   }
                   else if((bMinRssi > EEIR_VAL(PowerHighRssiLimit)) && (bMinRssi != 0xff))
                   {
                      TxPtr->tail[1] = 0x01;  // reduce RF power
                   }
                   else
                   {
                      // Keep RF power at present level, don't send any mail.
                      RunTMUX(TxPtr);
                   }
                }
                else
                #endif
                RunTMUX(TxPtr);
             }
         }

// Set the Q-bits and diversity
label_SetQbitsAndDiversity:

#if defined(SC14488) || defined(SC14480)
         if (do_handover[CurrentSlotIndex]) {
           do_handover[CurrentSlotIndex]--;
           Cf_Q2_Patt = 1;
           if (!do_handover[CurrentSlotIndex]) {
             PRINTF("Q2 simul off\n");
           }
         }
#endif

        FpSdPtr->crcEvaluationFilter <<= 1;
        if ( !A_CRC_OK || ( ( ( RxPtr->head & MAC_B_FIELD_MSK) != MAC_B_FIELD_NO_B_FIELD) && !X_CRC_OK))
            FpSdPtr->crcEvaluationFilter |= 0x0001;
        FpSdPtr->crcEvaluationFilter &= QUALITY_EVALUATION_CRC_FILTER_MASK;

        if ( FpSdPtr->crcEvaluationFilter && (FpSdPtr->q2SimulationCount == 0))
        {
            uint16 evaluationFilter = FpSdPtr->crcEvaluationFilter;
            uint8  evaluationBits = 0;

            while ( evaluationFilter)
            {
                if ( evaluationFilter & 0x0001)
                    evaluationBits++;
                evaluationFilter >>= 1;
            }

            if ( evaluationBits >= QUALITY_EVALUATION_CRC_FILTER_THRESHOLD)
                FpSdPtr->q2SimulationCount = QUALITY_EVALUATION_Q2_SIMULATION_COUNT;
        }

        if ( ( A_CRC_OK) && !Cf_Q2_Patt) {
/*
switch( RxPtr->head >> 5)
{
    case 0 : // Cs 0
    case 1 : // Cs 1
        PRINTF( "Q%d", CurrentSlot);
        break;
}
*/
           /* design: Set Q1 when slide-error OR BField is corrupt */
          if ((SLIDE_OK) && ((!(FpSdPtr->bFlags & XBC_FLAGS_BFIELD)) || (X_Z_CRC_OK))
 			  && (FpSdPtr->q2SimulationCount <= QUALITY_EVALUATION_Q2_SIMULATION_SUSPEND_COUNT)
          	  ) {
            TxPtr->head |= Q2;
          } else {
            TxPtr->head |= Q1|Q2;  /* Q1: bad rcv situation: we need help */
          }
        }
        else
            if ( A_CRC_OK && Cf_Q2_Patt) // && ( FpCcfData[FpSdPtr->bCcfId].CData.flags & CDATA_FLAG_Q1_ACK_ACTIVE))
                TxPtr->head |= Q1;
/*
else
switch( RxPtr->head >> 5)
{
    case 0 : // Cs 0
    case 1 : // Cs 1
        PRINTF( "F[%d,%x,%x,%x,%d,%d,%x]", CurrentSlot, FpSdPtr->bFlags, A_CRC_OK, X_CRC_OK, Cf_Q2_Patt, FpSdPtr->q2SimulationCount, FpSdPtr->crcEvaluationFilter);
        break;
}
*/
        if ( FpSdPtr->q2SimulationCount) {
			FpSdPtr->q2SimulationCount--;
		}
            
         RunDiversity(RxPtr);

         #ifdef PROTOCOL_RF_POWER_CONTROL
            if(FrameNumber == 6)
            {
               FpSdPtr->bPowerCrcSum = 0;
            }
         #endif

         #ifdef PROTOCOL_SUSPEND_CONNECTION
            if(FpSdPtr->bSuspendState == 2)
            {
               if((FrameNumber == 0) && (A_CRC_OK)  && (fp_xbc_bSuspendCsCnt == 0))
               {
                  uint8 i;

                  build_fp_HandleSuspendConnection(1, CurrentSlot);

                  // Clear the Q2 bit.
                  TxPtr->head &= ~Q2;

                  for(i=0; i<15; i++) {
                     // Update primrecvcarrier
                     primrecvcarrier++;
                     if(primrecvcarrier == NUMBER_OF_CARRIERS)
                     {
                        primrecvcarrier = 0;
                     }
                  }
               }
               else
               {
                  build_fp_HandleSuspendConnection(0, CurrentSlot);

                  if(fp_xbc_bSuspendCsCnt > 0)
                  {
                     fp_xbc_bSuspendCsCnt--;
                  }
               }
            }

         #endif

#if !defined(AVM_PRODTEST)
        {
            FpCcfDataType XDATA *FpCcfDataPtr       = &FpCcfData[FpSdPtr->bCcfId];
            uint8               *txPayloadBufferPtr = build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);

            if ( FpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING)
            {
                uint8 indexElement = ProtectedDataQueueGetNextElementForHandset( FpSdPtr->bCcfId);
                if ( indexElement != UNASSIGNED_PROTECTED_DATA_QUEUE_ELEMENT_INDEX)
                {
                    memcpy( txPayloadBufferPtr,
                            protectedDataQueue[indexElement].dataBuffer,
                            /* design: _UNPROTECTED, um 2 Byte trailing R-CRC des */
                            /* dect_managers in jedem Fall erst mal zu merken */
                            MAC_UNPROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT);
                    protectedDataQueue[indexElement].inUse = 0;
                    TxPtr->head &= ~MAC_B_FIELD_MSK;
                    TxPtr->head |= MAC_B_FIELD_U_TYPE_1;
                    fp_xbc_SendP1MailToUI( FP_MAC_HIGHSPEED_DATA_CFM, FpSdPtr->bCcfId);
                }
            }
            
            if ( ( FpSdPtr->bFlags & XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX) &&
                 /* testweise, um zu sehen, ob das Zirpgeraeusch damit in Zeiten des Tx-Ruhebuffers behoben ist */
                 (FpSdPtr->txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK) )
            {
                if ( ( ( FpSdPtr->bCommandFlags & COMMAND_FLAGS_CS_DATA_REQ)
                    || ( ( TxPtr->head & MAC_HDR_MSK) == MAC_HDR_CT_0)
                    || ( ( TxPtr->head & MAC_HDR_MSK) == MAC_HDR_CT_1))
                  && ( FpCcfDataPtr->CData.txCsSegmentsInSendProgress < FpCcfDataPtr->CData.txCsSegmentsPending))
                {
                    uint8 txCsSegmentsToSend;

                    if ( ( ( TxPtr->head & MAC_HDR_MSK) != MAC_HDR_CT_0)
                      && ( ( TxPtr->head & MAC_HDR_MSK) != MAC_HDR_CT_1))
                        FpCcfDataPtr->CData.flags &= ~CDATA_FLAG_TX_CS_AFIELD_USED;

                    // set to wait for ack, if not allready set
                    CLR( FpSdPtr->bCommandFlags, COMMAND_FLAGS_CS_DATA_REQ);
                    SET( FpSdPtr->bFlags, XBC_FLAGS_CS_DATA_WAIT_FOR_ACK);

                    txCsSegmentsToSend = FpCcfDataPtr->CData.txCsSegmentsPending - FpCcfDataPtr->CData.txCsSegmentsInSendProgress;
                    if ( ( ( txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE) + 1) > MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT)
                        txCsSegmentsToSend = ( MAC_PROTECTED_BFIELD_DATA_LENGTH_FULL_SLOT - 1) / MAX_CS_SEGMENT_SIZE;

                    memset( txPayloadBufferPtr, 0, 40);
                    txPayloadBufferPtr[0] = txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE;
                    memcpy( &txPayloadBufferPtr[1], 
                            &FpCcfDataPtr->CData.bCsSegment[FpCcfDataPtr->CData.txCsSegmentsInSendProgress*MAX_CS_SEGMENT_SIZE], 
                            txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE);

                    txPayloadBufferPtr[0]++;
                    txPayloadBufferPtr[1 + ( txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE)] = FpCcfData[FpSdPtr->bCcfId].CData.txNs;
                    txPayloadBufferPtr[2 + ( txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE)] = 0xA5;
/*
                    // DLC acceleration operations
                    txPayloadBufferPtr[0] += 1;
                    txPayloadBufferPtr[( txCsSegmentsToSend * MAX_CS_SEGMENT_SIZE) + 1] = DLC_ACC_OPERATION_FLAG_Q1_ACK_REQUESTED;
                    SET( FpCcfDataPtr->CData.flags, CDATA_FLAG_Q1_ACK_REQUESTED); 
*/
                    FpCcfData[FpSdPtr->bCcfId].CData.txNs += txCsSegmentsToSend;
                    FpCcfData[FpSdPtr->bCcfId].CData.txNs &= DLC_ACC_SEQUENCE_NUMBER_MODULO;
                    FpCcfDataPtr->CData.txCsSegmentsInSendProgress += txCsSegmentsToSend; 

                    TxPtr->head &= ~MAC_B_FIELD_MSK;
                    TxPtr->head |= MAC_B_FIELD_U_TYPE_1;
                }
            }
        }        
#endif

         break;

      case xbc_state_SEND_SECOND_RELEASE_1:
         fp_xbc_SendMtMessage(TxPtr, MAC_HDR_MT, MAC_MT_CMD_RELEASE);     // basic bearer release
         //In some projects it is nessesary to build the complete packet         TxPtr->head = 6<<5;     // Mt header, clear Q1 and Q2 bit

         FindDummyBearer();
         fp_xbc_bNumberOfBearers--;

         CLR( FpSdPtr->bFlags, ( XBC_FLAGS_LONG_SLOT | XBC_FLAGS_LONG_SLOT_BACKUP));
         #ifdef PROTOCOL_FEATURE_SETUP_ON_DUMMY
            fp_xbc_UpdateBlindSlotInfo();
         #endif

         build_fp_BuildFullTxSlot(CurrentSlot, FpSdPtr->rfcarrier, 
            BFIELD_DUMMY_BEARER | BFIELD_ENC_OFF);
         build_fp_BuildFullRxSlot((uint8) (CurrentSlot+NUMBER_OF_SLOTS), FpSdPtr->rfcarrier, BFIELD_DUMMY_BEARER);
         fp_xbc_XbcState[CurrentSlotIndex] = xbc_state_DBC;   //xbc_state_IRC;
         fp_csf_RssiValue[CurrentSlotIndex] = 0xf0;

         #ifdef PROTOCOL_RF_POWER_CONTROL
            if(fDummyLowPower)
            {
               build_fp_ReduceRfPower(CurrentSlot, 0xff);
            }
         #endif

         memset(FpSdPtr->FmidPmid, 0xff, 4);

         #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
         if(TESTMODEFLAG)
         {
            uint8 bDummyBearerSlotIndex;

            #if defined(_FULL_BIT_RATE_)
               bDummyBearerSlotIndex = 0x00;
               FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
            #elif defined(PROTOCOL_DOUBLE_SLOT) || defined(DECT_16_KHZ)
               bDummyBearerSlotIndex = 0x03;
               FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
            #else
               bDummyBearerSlotIndex = 0x02;
               FpSlotData[bDummyBearerSlotIndex].rfcarrier = 5;
            #endif
            fp_xbc_XbcState[bDummyBearerSlotIndex] = xbc_state_REQUEST_DBC;
            fp_csf_RssiValue[bDummyBearerSlotIndex] = 0xf0;
         }
         #endif

         #ifdef PROTOCOL_ADVANCED_CONNECTIONS
         if(FpSdPtr->bCfBufferIndex != 0xff)
         {
            build_fp_FreeCfBuffer(FpSdPtr->bCfBufferIndex);
            FpSdPtr->bCfBufferIndex = 0xff;
         }
         #endif
         break;

#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
      case xbc_state_NATIVE_TESTSLOT :
         {
             uint8 bField = BFIELD_MUTE;

             if ( NativeTestMode & 0x02)
             {
                bField |= BFIELD_SLOT_LONG;
                SET( FpSlotData[GET_INDEX_FROM_SLOT( CurrentSlot)].bFlags, XBC_FLAGS_LONG_SLOT);
             }

             if ( NativeTestMode & 0x04)
                 bField |= BFIELD_UNMODULATED_CARRIER;

             if ( NativeTestMode & 0x08) {
                 build_fp_BuildIdleTxSlot( CurrentSlot);
             } else {
                 build_fp_BuildFullTxSlot( CurrentSlot, NativeTestCarrier, bField);
             }

             if ( NativeTestMode & 0x10)
             {
                 switch ( alwaysEnableSequenceStage)
                 {
                     case 0 :
                         PRINTF( "NATIVE stage 0, %x %x\n\r", NativeTestAddParam0, NativeTestAddParam1);

                         // BURST_MODE_CTRL_REG & ALW_EN_REG
                         build_fp_BuildIdleRxSlot( CurrentSlot + NUMBER_OF_SLOTS, 
                                                   0x00, ( ( uint16)( NativeTestCarrier & 0x7F)) | ( ( ( uint16)( NativeTestCarrier & 0x80)) << 7), 
                                                   0x04, ( ( uint16)NativeTestAddParam0 | ( ( uint16)NativeTestAddParam1 << 8)));

                         alwaysEnableSequenceStage = 1;
                         break;

                     case 1 :
                         PRINTF( "NATIVE stage 1, %x %x\n\r", NativeTestAddParam2, NativeTestAddParam3);

                         // BIAS_CTRL_REG & ALW_EN_REG
                         build_fp_BuildIdleRxSlot( CurrentSlot + NUMBER_OF_SLOTS, 
                                                   0x04, ( ( uint16)NativeTestAddParam0 | ( ( uint16)NativeTestAddParam1 << 8)),
                                                   0x4D, ( ( uint16)NativeTestAddParam2 | ( ( uint16)NativeTestAddParam3 << 8)));

                         alwaysEnableSequenceStage = 2;
                         break;

                     case 2 :
                     default :
                         // PRINTF( "NATIVE stage %d\n", alwaysEnableSequenceStage);
                         
                         // go to idle
                         build_fp_BuildIdleRxSlot( CurrentSlot + NUMBER_OF_SLOTS, 0, 0, 0, 0);
/*
                         // BIAS_CTRL_REG & PADR_DCF_REG
                         build_fp_BuildIdleRxSlot( CurrentSlot + NUMBER_OF_SLOTS, 
                                                   0x4D, 0x0D80,  // reset value is 0x0100; fritz-fp value is 0x0000
                                                   0x14, 0x992C); // reset value is 0x872C; fritz-fp value is 0x892C
                         // alwaysEnableSequenceStage = 0;
*/
                         break;
                 }
             }
             else
                 build_fp_BuildFullRxSlot( CurrentSlot + NUMBER_OF_SLOTS, NativeTestCarrier, bField);
         }
         break;
#endif
      }


   label_EndOfXbc:
   ;

#ifdef LOG_MAC_BMC_STATUS
   if(bLastEstablishedSlot == CurrentSlot)
   {
      bTbcRssi = build_fp_GetRssi((uint8) (CurrentSlot+NUMBER_OF_SLOTS));
   }
#endif

   // Place XBC A-field logging here.
   #if defined(LOG_MAC_A_FIELDS) || defined(LOG_MAC_BMC_STATUS)
      if(bXbcTraceRun)
      {
         #ifdef LOG_MAC_A_FIELDS
            if(bXbcTraceRun&XBC_TRACE_A_FIELD)
            {
               uint8 XDATA bMultiFrameNumber[3];

               bMultiFrameNumber[0] = MULTI_FRAME_NUMBER_16_23;
               bMultiFrameNumber[1] = MULTI_FRAME_NUMBER_8_15;
               bMultiFrameNumber[2] = MULTI_FRAME_NUMBER_0_7;

               if(A_CRC_OK)           // Any burst received ?
               {
                  #ifdef A_TRACE_EXTENDED_FREQ
                     rdbg_LogAfields(CurrentSlot, FpSdPtr->rfcarrier, FrameNumber, bMultiFrameNumber, (uint8 XDATA*) &RxPtr->head, AFIELD_DATA_FP_RX, 0);
                  #else
                     rdbg_LogAfields((uint8)((FpSdPtr->rfcarrier<<4)|CurrentSlot), FrameNumber, bMultiFrameNumber, (uint8 XDATA*) &RxPtr->head, AFIELD_DATA_FP_RX, 0);
                  #endif
               }

               // Tx
               if((fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_DBC) || (fp_xbc_XbcState[CurrentSlotIndex]>=xbc_state_DBC_RELEASE_1))
               {
                  #ifdef A_TRACE_EXTENDED_FREQ
                     rdbg_LogAfields(CurrentSlot, FpSdPtr->rfcarrier, FrameNumber, bMultiFrameNumber, (uint8 XDATA*) TxPtr, AFIELD_DATA_FP_TX, 0);
                  #else
                     rdbg_LogAfields((uint8)((FpSdPtr->rfcarrier<<4)|CurrentSlot), FrameNumber, bMultiFrameNumber, (uint8 XDATA*) TxPtr, AFIELD_DATA_FP_TX, 0);
                  #endif
               }
            }
         #endif

         #ifdef LOG_MAC_BMC_STATUS
            if((bXbcTraceRun&XBC_TRACE_BMC_STATUS) && (bLastEstablishedSlot == CurrentSlot))
            {
               #ifdef LOG_MAC_BMC_STATUS
                  bPhase = build_fp_GetPhase(CurrentSlot);
               #endif

               {
                  // Put the antenna in RxPtr->head
                  RxPtr->head &= 0x11;
                  #ifdef PROTOCOL_PREAMBLE_DIVERSITY
                  if((FpSdPtr->bFlags&XBC_FLAGS_PREAMBLE_DIVERSITY) && (fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_TBC))
                  {
                     if(build_fp_GetAntenna())
                     {
                        RxPtr->head |= MAC_B_FIELD_U_TYPE_1;
                     }
                  }
                  else
                  #endif
                  {
                     if(FpSdPtr->bFlags&XBC_FLAGS_ANTENNA)
                     {
                        RxPtr->head |= MAC_B_FIELD_U_TYPE_1;
                     }
                  }

                     //rdbg_LogBmcStatus(bTbcRssi, (uint8) ((CRC_BITS&0xc3) | ((RxPtr->head&0x10)<<1) | ((RxPtr->head&0x01)<<4) | ((ANTENNA_SELECT)<<3)), PHASE, 0, Frequency, 0);
                     #ifdef PROTOCOL_RF_POWER_CONTROL
                        rdbg_LogBmcStatus(bTbcRssi, (uint8) ((CRC_BITS&0xc3) | ((RxPtr->head&0x10)<<1) | ((RxPtr->head&0x01)<<4) | ((ANTENNA_SELECT)<<3)), PHASE, 0, 0, 0, SLIDE_ERROR_LOG, build_fp_GetTxPower(CurrentSlot));
                     #else
                           rdbg_LogBmcStatus(bTbcRssi, (uint8) ((CRC_BITS&0xc3) | ((RxPtr->head&0x10)<<1) | ((RxPtr->head&0x01)<<4) | ((ANTENNA_SELECT)<<3)), PHASE, 0, 0, 0, SLIDE_ERROR_LOG);
                     #endif
               }
            }
         #endif
      }
   #endif

#ifdef STUB_TRACE_MAC_LAYER
#ifdef NO_EMISSION_MODE_FEATURE
    switch ( noEmissionSet.state)
    {
        case NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER :
        case NO_EMISSION_STATE_ACTIVE_SCAN :
        case NO_EMISSION_STATE_WAKEUP_REQUESTED :
        case NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM :
        case NO_EMISSION_STATE_WAKEUP_SLOTZERO :
            // don't trace because of no emission states
            break;
        
        default :
#endif
            if ( slotHotPreProcessing)
                SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, 
                                               ( slotHotPreProcessing == 2) ? NULL : RxPtr, 
                                               ( fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_DBC_MeassureRssi) ? NULL : TxPtr, 
                                               0);
            else
            {
                // is slot hot post processing?
                switch ( fp_xbc_XbcState[CurrentSlotIndex])
                {
                    case xbc_state_DBC :
                    case xbc_state_DBC_MeassureRssi :
                    case xbc_state_DBC_LastMinuteRssiScan :
                    case xbc_state_DBC_RELEASE_1 :
                    case xbc_state_DBC_RELEASE_2 :
                    case xbc_state_REQUEST_DBC :
                    case xbc_state_DBC_RELEASE_3 :
                    case xbc_state_DBC_RELEASE_4 :
                    case xbc_state_DBC_RELEASE_5 :
                        SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, NULL, TxPtr, 0);
                        break;

                    case xbc_state_ADVANCED_ATTRIBUTES :
                    case xbc_state_TBC :
                    case xbc_state_SEND_SECOND_RELEASE_1 :
                    case xbc_state_BASIC_ATTRIBUTES :
                        SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, RxPtr, TxPtr, 0);
                        break;
                }
            }
#ifdef NO_EMISSION_MODE_FEATURE
            break;
    }

    // trace no emission wakeup trigger from pp
    if ( noEmissionTraceFlags & NO_EMISSION_TRACE_FLAG_WAKEUP_TRIGGER)
        SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, RxPtr, NULL, 0);

    // trace no emission wakeup dummy pinter    
    if ( noEmissionTraceFlags & NO_EMISSION_TRACE_FLAG_DUMMY_POINTER_WITH_XSYNC)
        SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, NULL, TxPtr, 0);
    
    // trace no emission wakeup SyncSubfiled or XSync
    if ( noEmissionTraceFlags & ( NO_EMISSION_TRACE_FLAG_SYNC_SUBFIELD | NO_EMISSION_TRACE_FLAG_DUMMY_POINTER_WITH_XSYNC))
    {
        uint8 *txPayloadBufferPtr = build_fp_GetDataTxAddress( FpSdPtr->txPayloadBuffer);
                    
        SC_MAC_StoreSlotDataTraceSets( CurrentSlotIndex, NULL, ( BurstDataStruc *)txPayloadBufferPtr, CS_MAC_SLOT_DATA_TRACE_BFIELD_DATA);
    }
#endif
#endif

#ifdef NO_EMISSION_MODE_FEATURE
    // is slot in use except idle (IRC) or stable dummy (DBC)
    switch ( fp_xbc_XbcState[CurrentSlotIndex])
    {
        // dumy bearer (re)organisation in progress
        case xbc_state_REQUEST_DBC :
        case xbc_state_DBC_RELEASE_1 :
        case xbc_state_DBC_RELEASE_2 :
        case xbc_state_DBC_RELEASE_3 :
        case xbc_state_DBC_RELEASE_4 :
        case xbc_state_DBC_RELEASE_5 :
        // TBC in use
        case xbc_state_BASIC_ATTRIBUTES :
        case xbc_state_ADVANCED_ATTRIBUTES :
        case xbc_state_TBC :
        case xbc_state_SEND_SECOND_RELEASE_1 :
            noEmissionSet.instancesInUseForTBC |= ( 0x01 << CurrentSlotIndex);
            break;

        default :
            noEmissionSet.instancesInUseForTBC &= ~( 0x01 << CurrentSlotIndex);
            break;
    }
#endif
}

/*******************************************************************************
* Name      : bs_xbc_EndOfFrameTask                                            *
* Input     : none                                                             *
* Output    : none                                                             *
* Modifies  :                                                                  *
*------------------------------------------------------------------------------*
* Description:                                                                 *
*    Handle "end of frame task" the function is called in the start of the tx  *
*            direction, which means the frame number rx is in the current      *
*            position, while the tx frame number is in the next frame. The     *
*            common frame and multiframe number is used to derive the          *
*            framenumbers                                                      *
********************************************************************************
*******************************************************************************/



void Fp_xbc_EndOfFrameTask(void)
{
#ifdef NO_EMISSION_MODE_FEATURE
    if ( ( noEmissionSet.operationFlags & NO_EMISSION_OPERATION_FLAG_NO_EMISSION_ENABLE)    // "no emission" enabled
      && !noEmissionSet.terminalCapabilityAdditionalOptionsNoEmissionBlockedMask            // all current known handsets are "no emission" capable
      && !noEmissionSet.instancesInUseForTBC                                                // no transport bearer in use
      && ( BsTxFlag == FALSE)                                                               // no paging pending
      && !( bFixedPartCap[4] & 0x08)                                                        // no running enroll procedure
      && ( bRepeaterConnected == 0))                                                        // no repeater mode
    {
        switch ( noEmissionSet.state)
        {
            case NO_EMISSION_STATE_IDLE :
                noEmissionSet.counter++;
                    
                if ( noEmissionSet.counter > NO_EMISSION_NO_ACTIVITY_COUNT)
                {
#ifdef STUB_DEBUG_XBC
                    PRINTF( "no emission start countdown\n");
#endif
                    noEmissionSet.counter = NO_EMISSION_COUNTDOWN_COUNT;
                    noEmissionSet.state   = NO_EMISSION_STATE_COUNTDOWN;
                }
                break;
        }
    }
    else
    {
        switch ( noEmissionSet.state)
        {
            case NO_EMISSION_STATE_COUNTDOWN :
#ifdef STUB_DEBUG_XBC
                PRINTF( "go abort\n");
#endif
                noEmissionSet.counter = NO_EMISSION_COUNTDOWN_ABORT_COUNT;
                noEmissionSet.state   = NO_EMISSION_STATE_COUNTDOWN_ABORT;
                break;

            case NO_EMISSION_STATE_ACTIVE_SCAN :
#ifdef STUB_DEBUG_XBC
                PRINTF( "go wakeup c %d\n", BroadCastBearerCarrier);
#endif
                noEmissionSet.counter = NO_EMISSION_WAKEUP_COUNT;
                noEmissionSet.state   = NO_EMISSION_STATE_WAKEUP_REQUESTED;
                break;

            case NO_EMISSION_STATE_COUNTDOWN_ABORT :
            case NO_EMISSION_STATE_ACTIVE_DISABLE_DUMMY_BEARER :
            case NO_EMISSION_STATE_WAKEUP_REQUESTED :
            case NO_EMISSION_STATE_WAKEUP_RECOVER_SLOT_SYSTEM :
            case NO_EMISSION_STATE_WAKEUP_SLOTZERO :
            case NO_EMISSION_STATE_WAKEUP_TRANSMISSION :
            case NO_EMISSION_STATE_REAWAKE_ROUND_AFTER_INIT :
                // keep in state (will be cleared in other handlers)
                break;

            default :
                noEmissionSet.counter = 0;
                noEmissionSet.state   = NO_EMISSION_STATE_IDLE;
                break;
        }
    }
#endif

#ifdef STUB_TRACE_MAC_LAYER
    if ( frameDataTraceEnable && frameDataTraceSet.slotDataSetsValid)
    {
        recDataType XDATA * XDATA NewMailPtr;
        uint8                     sizeOfTraceData;
        uint8                     indexSlotDataTraceSet;

        // send frame trace data to DLC
        sizeOfTraceData = frameDataTraceSet.length + 1;
        for ( indexSlotDataTraceSet = 0; indexSlotDataTraceSet < frameDataTraceSet.slotDataSetsValid; indexSlotDataTraceSet++)
            sizeOfTraceData += ( frameDataTraceSet.slotData[indexSlotDataTraceSet].length + 1);

        NewMailPtr = ( recDataType *)AllocateMailPacket( FP_DLC_LCE_TASK, ( uint16)( sizeof( PrimitiveType) + 1 + sizeOfTraceData));
        if ( NewMailPtr)
        {
            NewMailPtr->PrimitiveIdentifier = FP_MAC_FRAME_TRACE_DATA_IND;
            NewMailPtr->bData[0] = 1; // dummy bMcei 1 to carrie this mail as "fixed part" to DLC
#ifdef ANALYZER_MODE_FEATURE
            if ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))
                NewMailPtr->bData[0] = 2; // dummy bMcei 2 to carrie this mail as "analyzer" to DLC
#endif
            memcpy( &NewMailPtr->bData[1], &frameDataTraceSet, frameDataTraceSet.length + 1);
            sizeOfTraceData = frameDataTraceSet.length + 1;
            for ( indexSlotDataTraceSet = 0; indexSlotDataTraceSet < frameDataTraceSet.slotDataSetsValid; indexSlotDataTraceSet++)
            {
                memcpy( &NewMailPtr->bData[1 + sizeOfTraceData], 
                        &frameDataTraceSet.slotData[indexSlotDataTraceSet], 
                        frameDataTraceSet.slotData[indexSlotDataTraceSet].length + 1);
                sizeOfTraceData += ( frameDataTraceSet.slotData[indexSlotDataTraceSet].length + 1);
            }

            DeliverMail((uint8*) NewMailPtr);
        }
   }
#endif

    // Update primrecvcarrier
    primrecvcarrier++;
    if ( primrecvcarrier == NUMBER_OF_CARRIERS)
    {
        primrecvcarrier = 0;
    }

#ifdef STUB_TRACE_MAC_LAYER
    if ( frameDataTraceEnable)
    {
        uint32 traceMultiFrameAndFrameNo = w32MultiFrameAndFrameNo;

#ifdef ANALYZER_MODE_FEATURE
        if ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))
        {
            traceMultiFrameAndFrameNo = inboundBroadcastBearerControlSet.multiframeAndFrameNumber;
            traceMultiFrameAndFrameNo++;
            traceMultiFrameAndFrameNo &= 0x0FFFFFFFL;
        }
        else
#endif
        {
            traceMultiFrameAndFrameNo--;
            traceMultiFrameAndFrameNo &= 0x0FFFFFFFL;
        }
        // set frame trace data to new frame
        frameDataTraceSet.length                        = sizeof( struct SC_MAC_FrameDataTraceHeaderSet) - 1;
        frameDataTraceSet.primaryReceiveCarrier         = primrecvcarrier;
        frameDataTraceSet.multiframeAndFrameNumberLow16 = ( uint16)( traceMultiFrameAndFrameNo & 0x0000FFFFL);
        frameDataTraceSet.multiframeAndFrameNumberMid8  = ( uint16)( ( traceMultiFrameAndFrameNo & 0x00FF0000L) >> 16);
        frameDataTraceSet.multiframeAndFrameNumberHigh4 = ( uint16)( ( traceMultiFrameAndFrameNo & 0x0F000000L) >> 24);
        frameDataTraceSet.slotDataSetsValid             = 0;
    }
#endif

  #ifdef PROTOCOL_SYNCRONIZE_TIMER
      if(FrameNumber == 0)
      {
         SyncronizeUserTimerFp(w32MultiFrameAndFrameNo>>4);
      }
   #endif

   switch((FrameNumber+2)&0x0f)  // next FrameNumber to be send
   {
      // T-MUX
      // E V E N  frames
      case 0:
         // Update QinfoCycle
         QinfoCycle++;
         if(QinfoCycle >= QT_INFO_CYCLE_LAST)
            QinfoCycle = 0;
         BroadCastInfoCycle++;
         if(BroadCastInfoCycle == BROADCAST_INFP_CYCLE_LENGTH)          // Update BroadCastInfoCycle
            BroadCastInfoCycle = 0;

         bPagingOutputIndex = PagingOutputPtr;
         bFirstIndexInFrame = PagingOutputPtr;
         BsTxFlag = FALSE;

         #ifdef PROTOCOL_GAP_COMMON_COMPATIBLE
            fOnlyOneAlertBroadcastPrMultiFrame = 0;
         #endif

         bShortPagingRunning = FALSE;
         HandlePaging();

         if(BsTxFlag == FALSE)
         {
            // No broadcast from higher layer, so send normal Pt.
            PtTxPacket[0] = (uint8) (rfpi[2]&0x0f);      //Zero length page header
            PtTxPacket[1] = rfpi[3];      // Last 20 bit of the rfpi.
            PtTxPacket[2] = rfpi[4];      // Last 20 bit of the rfpi.

            switch(BroadCastInfoCycle)
            {
               case 0:
                  //Send: Dummy or C/L bearer position info
                  PtTxPacket[3] = (uint8) ((BroadCastBearerSlot)|0x50);
                  PtTxPacket[4] = FpSlotData[GET_INDEX_FROM_SLOT(BroadCastBearerSlot)].rfcarrier;
                  break;
               case 4:
                  #ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
                  if(bRepeaterConnected)
                  {
                     // A repeater is connected, so bearer handover to other FP's
                     // is allowed.
                     PtTxPacket[3] = 0x92;   // Bearer handover supported in the whole internal handover area.
                     PtTxPacket[4] = 0x0f;
                  }
                  else
                  #endif
                  {
                     // Bearer handover information.
                     PtTxPacket[3] = 0x91;   // No bearer HO to other RFP's, intracell bearer HO supported.
                     PtTxPacket[4] = 0x0f;
                  }
                  break;
               #ifdef PROTOCOL_ESCAPE_PT
               case 8:
                  PtTxPacket[3] = (uint8) (0x70 | fp_csf_bEscapePtArr[0]);
                  PtTxPacket[4] = fp_csf_bEscapePtArr[1];
                  break;
               #endif
               default:
                  if (BlindSlotToggle) {
                    //Send: Blind long slot info
                    PtTxPacket[3] = (uint8) (fp_xbc_FullBlindSlotInfo[0] | 0x00);
                    PtTxPacket[4] = fp_xbc_FullBlindSlotInfo[1] | 0;
                  } else {
                    //Send: Blind full slot info
                    PtTxPacket[3] = (uint8) (fp_xbc_FullBlindSlotInfo[0] | 0x10);
                    PtTxPacket[4] = fp_xbc_FullBlindSlotInfo[1];
                  }
                  BlindSlotToggle ^= 1;
                  break;
            }
         }
         break;
      case  2:
      case  4:
      case  6:
      case 10:
      case 12:
      /*--- case 14: ---*/
         //More paging to be send?

         if(BsExtendFlag)
         {
            HandlePaging();
         }
         else
         {
            if (PairingSent && !bShortPagingRunning) {
               /* Trigger zum Senden des Basisstationsnamen */
               fp_xbc_SendExtendedPageSync ();
            }
            BsTxFlag = FALSE;
         }

      case 14:
         break;
   }
}


static void HandlePaging(void)
{
#ifndef ANALYZER_MODE_FP_STRIPPED
   BsExtendFlag = FALSE;
   fLongPage = FALSE;

   if ((LongPageBuffer.bNumberOfFragments&0x0f) && (bShortPagingRunning == FALSE)
      )
   {
      // Long page has priority over normal paging.
      memcpy(PtTxPacket, &LongPageBuffer.bData[5*(LongPageBuffer.bNumberOfFragments>>4)], 5);
      LongPageBuffer.bNumberOfFragments--;
      LongPageBuffer.bNumberOfFragments += (uint8) 0x10;

      fLongPage = TRUE;

      BsTxFlag = TRUE;
      if(LongPageBuffer.bNumberOfFragments&0x0f)
      {
         BsExtendFlag = TRUE;

         #ifdef PROTOCOL_GAP_COMMON_COMPATIBLE
            PtTxPacket[0] |= 0x80;
         #endif
      } else {
         // Ready for next long page.
         fp_xbc_SendExtendedPageSync ();
      }
   }
   else
   {
      if(PagingMap[bPagingOutputIndex].Attempts)
      {
         #ifdef PCCOMPILE
            PrintfInt("XBC Handling, Framenumber %d, index %d %d\n", FrameNumber, PagingOutputPtr, bPagingOutputIndex);
         #endif

         #ifdef PROTOCOL_GAP_COMMON_COMPATIBLE
            if((PagingMap[bPagingOutputIndex].bSduArr[0]&0x0f) == 0x01)
            {
               fOnlyOneAlertBroadcastPrMultiFrame = TRUE;
            }
         #endif

         bShortPagingRunning = TRUE;

         #ifdef PCCOMPILE
            PrintfInt("XBC paging, Send page, Framenumber %d, index %d %d\n", FrameNumber, PagingOutputPtr, bPagingOutputIndex);
         #endif

         PtTxPacket[0] = (uint8) PagingMap[bPagingOutputIndex].bSduArr[0];   
         if ((PagingMap[bPagingOutputIndex].bSduArr[0] & MAC_PT_HDR_MASK) == 
             MAC_PT_HDR_FULL_PAGE) {
           /* long slot, first 4 bits of our DEFAULT_TPUI_0 */
           PtTxPacket[1] = (uint8) (MAC_PT_ATTRIBUTES_LONG_SLOT | 0x0);   
           PtTxPacket[2] = PagingMap[bPagingOutputIndex].bSduArr[1];
           PtTxPacket[3] = PagingMap[bPagingOutputIndex].bSduArr[2];
           PtTxPacket[4] = 0;
         } else {
           //  Setup short page indicator.
           PtTxPacket[0] |= MAC_PT_HDR_SHORT_PAGE;
           PtTxPacket[1] = PagingMap[bPagingOutputIndex].bSduArr[1];
           PtTxPacket[2] = PagingMap[bPagingOutputIndex].bSduArr[2];
           PtTxPacket[3] = (uint8) (fp_xbc_FullBlindSlotInfo[0] | 0x10);
           PtTxPacket[4] = fp_xbc_FullBlindSlotInfo[1];
         }

         PagingMap[bPagingOutputIndex].Attempts--;
         if (!PagingMap[bPagingOutputIndex].Attempts) {
           PagingOutputPtr = fp_xbc_NextPagingIndex (PagingOutputPtr);
         }
         bPagingOutputIndex = fp_xbc_NextPagingIndex (bPagingOutputIndex);
#ifdef STUB_DEBUG_XBC
         PRINTF ("MacSend (P-Chan): [%*B]\n",
           5, PtTxPacket);      /* testing!!! */
#endif
         // expand total rx-frame-half protection for at least 20 DECt frames
         rxSlotsPredictiveProtectionCount = 20;
         BsTxFlag = TRUE;
      }

      // Any extended paging message to be send?
      if(PagingMap[bPagingOutputIndex].Attempts && (bPagingOutputIndex != bFirstIndexInFrame))     // Don't send extended paging for the last paging in a multiframe.
      {
         #ifdef PCCOMPILE
            PrintfInt("XBC paging, Extended paging, index %d %d\n", PagingOutputPtr, bPagingOutputIndex);
         #endif

         #ifdef PROTOCOL_GAP_COMMON_COMPATIBLE
            if((PagingMap[bPagingOutputIndex].bSduArr[0]&0x0f) == 0x01)
            {
               if(fOnlyOneAlertBroadcastPrMultiFrame)
               {
                  #ifdef PCCOMPILE
                     PrintfInt("XBC paging, only one alert broadcast pr. multiframe, index %d %d\n", PagingOutputPtr, bPagingOutputIndex);
                  #endif
                  return;
               }
            }
         #endif

         PtTxPacket[0] |= 0x80;
         BsExtendFlag = TRUE;
      }
   }
#endif // ifndef ANALYZER_MODE_FP_STRIPPED
}


// Called from test interface.
// Get the RSSI on the Rx slot of the connection. If more than one connection, the RSSI of the first connection is returned.
// If no connection, 0xff is returned.
#ifdef LOG_MAC_BMC_STATUS
uint8 fp_xbc_GetRssiOnConversation(void)
{
   return bTbcRssi;
}
#endif

