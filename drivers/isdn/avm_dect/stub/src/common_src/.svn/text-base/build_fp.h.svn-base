/****************************************************************************
*  Program/file: BUILD_FP.H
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
*  DESCRIPTION: Interface to the BMC in the FP.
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
$Date:   07 Dec 2006 11:46:54  $
$Revision:   1.7  $
$Modtime:   07 Dec 2006 08:51:52  $

*/

#ifndef BUILD_FP_H
#define BUILD_FP_H

#include <bmcintf_f.h>
#ifdef FP_AND_PP_DUAL_PROTOCOL
   #include <interface\bmcintf_p.h>
#endif

// Test mode flag handling
#define  TESTMODEFLAG  TestMode

#ifdef AVM_STUB
#define DIVERSITY_MODE  DiversityMode
#else
#define DIVERSITY_MODE  EEIR_VAL(DiversityMode)
#endif

// define the slots
#define NUMBER_OF_SLOTS      12
#define MAX_SLOT_INDEX        6
#define NUMBER_OF_CARRIERS   10

// analyzer: define the slots
#define SC_NUMBER_OF_SLOTS              24
#define SC_NUMBER_OF_SLOT_PAIRS         ( SC_NUMBER_OF_SLOTS / 2)
#define SC_NUMBER_OF_SLOT_TUPEL         ( SC_NUMBER_OF_SLOTS / 2)
#define SC_NUMBER_OF_CARRIERS           10
#define SC_BMC_NUMBER_OF_INSTANCE_SETS  6

#ifdef undef
  #define GET_INDEX_FROM_SLOT(slot)    ((uint8) ((slot)>>1))
  #define GET_SLOT_FROM_INDEX(index)   ((uint8) ((index)<<1))
#else
  /*--- #define GET_INDEX_FROM_SLOT(slot)    ((((uint8)(slot)) > 11) ? (PRINTF ("[ILL SLOT %u\n", slot), SlotIndexArray[(slot)]) : SlotIndexArray[(slot)]) ---*/
  /*--- #define GET_SLOT_FROM_INDEX(index)   ((((uint8)(index)) > 5) ? (PRINTF ("[ILL INDEX %u\n", index), 0) : SlotOffsetArray[(index)]) ---*/
  #define GET_INDEX_FROM_SLOT(slot)    (SlotIndexArray[(slot)])
  #define GET_SLOT_FROM_INDEX(index)   (SlotOffsetArray[(index)])
#endif

// Default values if blind slot info
#define FULL_BLIND_SLOT_INIT_1  0x0A
#define FULL_BLIND_SLOT_INIT_2  0xAA

#define PCM_SLOT_VALID_SLOT_MASK    0x000E

inline uint8 PCM_SLOT_GET_NUMBER_FROM_MASK( uint16 pcmSlotMask)
{
    uint16 pcmSlotValidMask   = PCM_SLOT_VALID_SLOT_MASK;
    uint8  indexPcmSlotNumber = 0;

    while ( pcmSlotMask)
    {
        if ( pcmSlotValidMask & 0x0001)
            indexPcmSlotNumber++;
        
        if ( pcmSlotMask & pcmSlotValidMask & 0x0001)
            return indexPcmSlotNumber;

        pcmSlotMask      >>= 1;
        pcmSlotValidMask >>= 1;
    }
    return 0;
}

inline uint16 PCM_SLOT_GET_MASK_FROM_NUMBER( uint8 pcmSlotNumber)
{
    uint16 pcmSlotMask = 0x0001;

    while ( pcmSlotMask && pcmSlotNumber)
    {
        if ( pcmSlotMask & PCM_SLOT_VALID_SLOT_MASK)
            pcmSlotNumber--;
        
        if ( !pcmSlotNumber)
            return pcmSlotMask;

        pcmSlotMask <<= 1;
    }
    return 0;
}

#define LMRSSIMARGIN  10

//#define CurrentSlotIndex CurrentSlot
#define mac_AllocateMailPacket(ptr, size)  AllocateMailPacket(ptr, size)
#define mac_DeliverMail(Ptr)  DeliverMail(Ptr)

// probably not in use anymore
#define AUDIO_BUFFER_LOCAL_0_FIRST   0
#define AUDIO_BUFFER_LOCAL_0_SECOND  1
#define AUDIO_BUFFER_LOCAL_1_FIRST   2
#define AUDIO_BUFFER_LOCAL_1_SECOND  3
#define AUDIO_BUFFER_LOCAL_2_FIRST   4
#define AUDIO_BUFFER_LOCAL_3_SECOND  5

// define the audio types (high nibble bits: attributes and slotsize; low nibble: pcm slot number).
#define AUDIO_BUFFER_PCM_MASK                       0x07
#define AUDIO_BUFFER_DATA_BUFFER_MASK               0x0F
#define AUDIO_BUFFER_DATA_BUFFER_UNASSIGNED         0x0F
#define AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA     0x10
#define AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38    0x20
#define AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_4x8   0x30
#define AUDIO_BUFFER_DATA_TYPE_MASK                 0x30
#define AUDIO_BUFFER_WIDEBAND                       0x40
#define AUDIO_BUFFER_MUTE                           0x80
#define AUDIO_BUFFER_ATTRIBUTE_MASK                 0xF0

/* upper 6 bits: zero coding; lower 2 bits: infinite coding */
#define AUDIO_CODEC_G722_MUTE_PATTERN 0xfe

#define AUDIO_CODEC_G726_MUTE_PATTERN 0x0

/* DIP Interrupt Vector Masks */
#define DIP_INT_VECTOR_MASK                     0x0F
#define DIP_INT_VECTOR_MASK_RX                  0x01
#define DIP_INT_VECTOR_MASK_INSTANCE_ONE_BASED  0x0E

#define NUMBER_OF_MAC_AUDIO_BUFFERS  14

typedef enum
{
   FREQ_RX,
   FREQ_TX,
   FREQ_RX_IN_TX_SYNTH
} ENUM8(FrequencyType);

typedef struct {
  uint8 ACrc;
  uint8 Xcrc;
  uint8 Zmask;
} SlotQualityType;

/* upper part of private bfield */
#define BFIELD_SLOT_DOUBLE          0x80
#define BFIELD_SLOT_LONG            0x40
#define BFIELD_ENC_OFF              0x10
#define BFIELD_UNMODULATED_CARRIER  0x04
#define BFIELD_DUMMY_BEARER         0x02
#define BFIELD_MUTE                 0x01

#define SC_DSP_TRIGGER_RX_REQUESTED     0x01
#define SC_DSP_TRIGGER_TX_REQUESTED     0x02

#if defined(SC14488) || defined(SC14441)
void build_fp_ResetDummyBearerRssi (void);
void build_fp_SetModulationCalibrationData(void);
void build_fp_SetModulationCalibrationProgram(void);
void build_fp_RemoveModulationCalibrationProgram(void);
void build_fp_ModulationCalibration(void);
void build_fp_HandleStartAdpcm(void);
#endif
void build_fp_ContinuousTransmit(uint8 bAntenna);
void build_fp_SetFrequency (uint8 bFrequency, FrequencyType FreqType);
void build_fp_SetAllExtWireRadioData( uint8 wireRadioRegister, uint16 wireRadioData);
extern void build_fp_BuildFullTxSlot(uint8 SlotPointer, uint8 bFrequency, uint8 Bfield);
extern void build_fp_BuildFullRxSlot(uint8 SlotPointer, uint8 bFrequency, uint8 Bfield);

// setup special receive procedures
#define RECEIVE_MODE_STANDARD    0
#define RECEIVE_MODE_LOCK_NEW    1
#define RECEIVE_MODE_ADJUSTED    2

extern void build_fp_PatchRxSAField( uint8 slotNumber, uint8 receiveMode);

// setup slot loop branch
#define SLOT_LOOP_BRANCH_MODE_STANDARD           0
#define SLOT_LOOP_BRANCH_MODE_ADPCM_SYNC_START   1

extern void build_fp_PatchSlotLoopBranch( uint8 slotLoopBranchMode);

#ifdef PROTOCOL_ONE_SW
   extern void build_fp_BuildRxScanSlot(uint8 SlotPointer);
#else
   #define build_fp_BuildRxScanSlot(SlotPointer);
#endif
extern void build_fp_BuildIdleTxSlot(uint8 SlotPointer);
#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
extern void build_fp_BuildIdleRxSlot( uint8 SlotPointer, uint8 uWireAddress0, uint16 uWireData0, uint8 uWireAddress1, uint16 uWireData1);
#endif
#ifdef USA_DECT
extern void build_fp_BuildRssiScanSlot_SetAnt(uint8 SlotPointer, uint8 bAnt);
#endif
extern void build_fp_BuildRssiScanSlot(uint8 bSlot, uint8 bFreq);
#ifndef PROTOCOL_ONE_SW
   #define build_fp_LoadScanFreq(bFrequency, Antenna);
#endif
extern void build_fp_LoadScanFreq_Slot(uint8 bSlot, uint8 bFrequency, uint8 Antenna);
extern void build_fp_ConnectTxAudio (uint8 SlotPointer, uint8 Wideband, uint8 bTxBuffer);
extern void build_fp_ConnectRxAudio (uint8 SlotPointer, uint8 Wideband, uint8 bRxBuffer);
extern uint8 *build_fp_GetDataTxAddress( uint8 bTxBuffer);
extern uint8 *build_fp_GetDataRxAddress( uint8 bRxBuffer);
//extern void build_fp_ConnectAudio(uint8 bSlot, uint8 bRxBuffer, uint8 bTxBuffer);
extern void build_fp_EnableScrambler( uint8 bSlot);
extern void build_fp_DisableScrambler( uint8 bSlot);
extern void build_fp_EnableEncryption( uint8 bSlot);
extern void build_fp_DisableEncryption( uint8 bSlot);

#if defined(USE_DECT_MONITOR)
uint8 build_fp_is_encryption_active( uint8 slot );
#endif
extern void build_fp_LoadEncryptionKey(uint8 bSlotPair, uint8 *bKeyPtr);
extern void build_fp_LoopBackData(uint8 bSlotIndex, uint8 loopBuffer);
extern void build_fp_ProgOscillator(uint16 bValue);
extern void build_fp_ContiniousTxProgram(uint8 bFrequency);
extern void build_fp_BmcInitialize(void);
#ifdef PROTOCOL_STOP_MAC
extern void build_fp_StopBmc(void);
#endif
extern void build_fp_PrintModData (void);
extern void build_fp_StartBmc (dip_start_mode_t StartMode);
extern void build_fp_SetAntenna(uint8 SlotPointer, uint8 Antenna);
extern void build_SetModulationGain(uint8 bGain);
extern void build_fp_SetPowerLevel(uint8 bPowerLevel);
extern uint8 build_fp_GetRssi(uint8 bSlot);
extern void build_fp_DeactivateMac(void);
extern void build_fp_CopyEncryptionKey(uint8 ToSlot, uint8 FromSlot);
//extern void build_fp_SlotAudioHandling(uint8 SlotNr);
extern void build_fp_HandleMuteRxAudio(uint8 bSlot);
extern void build_fp_MuteRxAudio(uint8 SlotIndex, uint8 Mute, uint8 PcmSlot);
extern void build_fp_MuteTxBuffer( uint8 txPayloadBuffer);
extern void build_fp_MuteRxBuffer(uint8 rx_audio, uint8 pcm_slot);

#ifdef PROTOCOL_ONE_SW
   extern void build_fp_HandleLowLevelTestMode(void);
#else
   #define build_fp_HandleLowLevelTestMode();
#endif

#ifdef PROTOCOL_BURST_RX
   extern void build_fp_RxBurst(uint8 Freq, uint8 bNumberOfSlots, uint8 bNumberOfFrames, uint8 bAnt);
   extern void build_fp_RxBurst_Stop(void);
   extern void build_fp_RxBurstMeasurament(void);
   extern void build_fp_RxBurst_SendResult(void);

   extern uint8 bRxBurstTestRunning;
   extern uint8 RxBurst_bNumberOfFrames;
   extern uint8 RxBurst_bNumberOfSlots;
   extern uint8 RxBurst_bSlotCnt;
   extern uint8 RxBurst_bFrameCnt;
#endif

extern void build_fp_SetClockFrequency(uint8 Coarse_adjust, uint8 Fine_adjust, uint8 Cl_select, uint8 do_write);
extern void build_fp_ContineousReceive(uint8 Freq, uint8 Antenna);
extern void build_fp_ContineousTransmit(uint8 Freq, uint8 Antenna);
extern void build_fp_SlotMergeTx (uint8 Slot, uint8 AddWide);
extern void build_fp_SlotMergeRx (uint8 Slot, uint8 AddWide);
extern void build_fp_HandleSlotChange (uint8 SlotIndex);
extern void build_fp_print_slots (void);

#ifdef PROTOCOL_PREAMBLE_DIVERSITY
extern void build_fp_EnablePreambleDiversity(uint8 bSlotPair);
extern void build_fp_RunPreambleDiversity(uint8 bSlotPair);
extern uint8 build_fp_GetAntenna(void);
#endif

// Cf buffer allocation
#ifdef PROTOCOL_ADVANCED_CONNECTIONS
extern void build_fp_FreeCfBuffer(uint8 bBufferIndex);
extern uint8 build_fp_AllocCfBuffer(uint8 bSlot, uint8 **Ptr);
#endif

#ifdef MINIGAP_DATA
extern uint8* build_fp_GetDataTxAddress(uint8 bSlot);
extern uint8* build_fp_GetDataRxAddress(uint8 bSlot);
#endif

#ifdef PROTOCOL_RF_POWER_CONTROL
   extern void build_fp_ReduceRfPower(uint8 bSlot, uint8 bSteps);
   extern void build_fp_IncreaseRfPower(uint8 bSlot, uint8 bSteps);
   extern void build_fp_CopyRfPower(uint8 ToSlot, uint8 FromSlot);
   extern uint8 build_fp_GetTxPower(uint8 bSlot);
   extern void build_fp_SetTxPower(uint8 bSlot);
#endif

void build_fp_SetStartAdpcm (uint8 value);
void build_fp_handle_voice_CRC (uint8 slot);
#ifdef HOST_XCRC_HANDLING
void build_fp_init_xcrc (void);
#endif

extern uint16 fp_xbc_is_long (uint8 Slot);

#define build_fp_GetPhase(parm)    1   //build_fp_GetPhaseStep7()

#define build_fp_SetSyncPosition(parm)
#ifdef PROTOCOL_SYNC_WINDOW_TIMING
   extern void build_fp_ResetSyncPosition(uint8 bSlot);
   extern void build_fp_NewSyncWindow(uint8 bSlot);
#else
   #define build_fp_ResetSyncPosition(parm)
   #define build_fp_NewSyncWindow(parm)
#endif


#ifdef PROTOCOL_SUSPEND_CONNECTION
   extern uint8 build_fp_HandleSuspendConnection(uint8 bSuspend, uint8 bSlot);
#endif


#ifdef PROTOCOL_MULTI_BEARER
   extern uint8 *build_fp_GetDoubleSlotRxBuffer(uint8 bSlot);
   extern uint8 *build_fp_GetDoubleSlotTxBuffer(uint8 bSlot);
#endif

extern uint8 XDATA FrameNumber;
extern uint8 XDATA CurrentSlot;                   // This is the slotnumber 0-23
extern uint8 XDATA CurrentSlotIndex;

#define ALLBMASK 0x3C
#define ALLBMASK_double  0x3F

#ifndef PROTOCOL_ONE_SW
   #define A_CRC_OK              (FpSuperBankPtr->ReceiveData.crcresult&ACRCMASK)
   #define X_CRC_OK              (FpSuperBankPtr->ReceiveData.crcresult&XCRCMASK)
   #define B3_CRC_OK             (FpSuperBankPtr->ReceiveData.crcresult&B3CRCMASK)
   #define SYNC_OK               (FpSuperBankPtr->ReceiveData.crcresult&SYNCMASK)
   #define A_X_CRC_OK            ((FpSuperBankPtr->ReceiveData.crcresult&(ACRCMASK|XCRCMASK)) == (ACRCMASK|XCRCMASK))
   #define X_Z_CRC_OK            ((FpSuperBankPtr->ReceiveData.crcresult&(XCRCMASK|ZMASK)) == (XCRCMASK|ZMASK))
   #define Z_CRC_OK              (FpSuperBankPtr->ReceiveData.crcresult&ZMASK)
   #define B0_B1_B2_B3_CRC_OK    ((FpSuperBankPtr->ReceiveData.crcresult & ALLBMASK) == ALLBMASK)
   #if defined(SC14430) || defined(SC14438) || defined(SC14434) || defined(SC14480) || defined(SC14488) || defined(SC14441)
       #define SLIDE_OK              ((FpSuperBankPtr->ReceiveData.SlideError>>4) == 0)
   #else
       #define SLIDE_OK              ((FpSuperBankPtr->ReceiveData.SlideError&0xf) == 0)
   #endif
   #define CRC_BITS              (FpSuperBankPtr->ReceiveData.crcresult)

   // Used for Rx burst
   #define ALL_CRC_OK            ((FpSuperBankPtr->ReceiveData.crcresult&(ACRCMASK|XCRCMASK|ZMASK|ALLBMASK)) == (ACRCMASK|XCRCMASK|ZMASK|ALLBMASK))

   #define SLIDE_ERROR_LOG         (FpSuperBankPtr->ReceiveData.SlideError)
   #define PHASE               (FpSuperBankPtr->ReceiveData.Phase)
#endif


extern uint32 w32MultiFrameAndFrameNo;
#define MULTI_FRAME_NUMBER_16_23 ((uint8) ((w32MultiFrameAndFrameNo&0x0ff00000)>>20))
#define MULTI_FRAME_NUMBER_8_15  ((uint8) ((w32MultiFrameAndFrameNo&0x000ff000)>>12))
#define MULTI_FRAME_NUMBER_0_7   ((uint8) ((w32MultiFrameAndFrameNo&0x00000ff0)>>4))

#define TIME_16_MULTIFRAMES  ((w32MultiFrameAndFrameNo&0x000000ff) == 0)
#define TIME_8_MULTIFRAMES   ((w32MultiFrameAndFrameNo&0x00000070) == 0)

extern uint8 DipDspSyncTxInfo;
extern uint8 DipDspSyncRxInfo;

void build_fp_handle_dsp_sync (uint8 SlotIndex);

// excluded since triggering of RX-Phase
// void build_fp_handle_voice_CRC (uint8 slot);

extern uint8 SlotLengthArray[6];
extern uint8 SlotOffsetArray[6];
extern uint8 SlotIndexArray[12];

#ifdef LOG_MAC_BMC_STATUS
extern uint8 ANTENNA_SELECT;
#endif

#ifdef LMX4180
  #define STARTRXBIT_LMX4180        0x02
  #define STARTTXBIT_LMX4180        0x01
  #define LMX4180_ANTENNA_CTRL_BITS (BIT7|BIT6) // Bit15 and Bit14 in BURST_MODE_CTRL_REG (bit7 and bit6 in upper byte)
  #define LMX4180_ANTENNA2          BIT6        // Bit14 in BURST_MODE_CTRL_REG (bit6 in upper byte)
  #define LMX4180_FAD               (uint8)(BIT7|BIT6) // Bit15 and Bit14 in BURST_MODE_CTRL_REG (bit7 and bit6 in upper byte)
  #define LMX4180_NO_ANTENNA_SWITCHING BIT7
  
#ifndef undef
  #define LMX4180_USE_RX_ANTENNA_1     FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS
  #define LMX4180_USE_RX_ANTENNA_2     FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_ANTENNA2

  #define LMX4180_USE_TX_ANTENNA_1     FpSuperBankPtr->bTxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS
  #define LMX4180_USE_TX_ANTENNA_2     FpSuperBankPtr->bTxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bTxFreqArr[1] |= LMX4180_ANTENNA2
  #define LMX4180_USE_FAD              FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_FAD                                          
  #define LMX4180_USE_TX_NO_ANTENNA    FpSuperBankPtr->bTxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bTxFreqArr[1] |= LMX4180_NO_ANTENNA_SWITCHING
  #define LMX4180_USE_RX_NO_ANTENNA    FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_NO_ANTENNA_SWITCHING
#else
  /* Test area */
  #define LMX4180_USE_RX_ANTENNA_1     FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_ANTENNA2
  #define LMX4180_USE_RX_ANTENNA_2     FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_ANTENNA2
  #define LMX4180_USE_TX_ANTENNA_1     FpSuperBankPtr->bTxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bTxFreqArr[1] |= LMX4180_ANTENNA2
  #define LMX4180_USE_TX_ANTENNA_2     FpSuperBankPtr->bTxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bTxFreqArr[1] |= LMX4180_ANTENNA2
  #define LMX4180_USE_FAD              FpSuperBankPtr->bRxFreqArr[1] &= ~LMX4180_ANTENNA_CTRL_BITS; \
                                       FpSuperBankPtr->bRxFreqArr[1] |= LMX4180_NO_ANTENNA_SWITCHING
#endif

  #define TX_LMX4180_00(i)          STARTTXBIT_LMX4180
  #define TX_LMX4180_01(i)          0x00
  #define TX_LMX4180_02(i)          ((uint8)(i & 0x7f))
  #define RX_LMX4180_00(i)          STARTRXBIT_LMX4180
  #define RX_LMX4180_01(i)          BIT5        // Use EO_RX as the stop SI for RSSIPH. Bit13 in BURST_MODE_CTRL_REG (bit5 in upper byte)
  #define RX_LMX4180_02(i)          ((uint8)(i & 0x7f))

#endif

extern const uint8 BK_C_SuperBankarray[6];

#define ENC_OFF         0x80    // Encryption off
#define SCRAMBLE_OFF    0x08    // Scrambling off
#define SENSE_A         0x02

#define PutCtrlCommand(opc,parm) PutCtrlCommandProc((opc<<8)|((uint8) (parm)))
#define PutCtrlCommandProc(parm) intr_b_PutCtrlCommandProc(parm)
extern void intr_b_PutCtrlCommandProc(uint16 arg);

extern const uint16 bDataRxAddress[];
extern const uint16 bDataTxAddress[];

#ifdef MAC_TRACE

#define MAX_MAC_TRACE_ENTRIES 0x60

typedef struct {
  uint16 id;
  uint8 tx_rx_freq;
  uint8 slot;
  unsigned char a_field_rx[6];
  unsigned char a_field_tx[6];
} mac_trace_entry_t;

extern mac_trace_entry_t RingMacTraceBuf[MAX_MAC_TRACE_ENTRIES];
extern uint8 SaveSlot;
extern uint16 SaveCnt;

#endif

#endif

