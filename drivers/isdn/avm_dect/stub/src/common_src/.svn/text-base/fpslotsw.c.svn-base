/****************************************************************************
*  Program/file: FPSLOTSW.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: FM
*
*  MODULE: MAC FP
*  CONTROLLING DOCUMENT: ETS 300 175-3
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Entry function for the interrupt systems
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
$Date:   13 Feb 2007 12:41:52  $
$Revision:   1.8  $
$Modtime:   13 Feb 2007 11:19:44  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

// Kernel
#include <kernel.h>
#include <eedef.h>
#include <interrup.h>
#include <portdef.h>
#include <rf_def_fp.h>
#include <string.h>
#include <serial.h>


// Local interfaces
#include <build_fp.h>
#include <fpslotsw.h>
#include <bmcintf_f.h>
#if defined(PROTOCOL_MULTI_BEARER)
   #include <modules\dect\minigap\macfp_multibearer\fp_csf.h>
   #include <modules\dect\minigap\macfp_multibearer\fp_xbc.h>
#elif defined(_CDM_)
   #include <modules\dect\minigap\macfp2\fp_csf.h>
   #include <modules\dect\minigap\macfp2\fp_xbc.h>
#else
    #include <fp_csf.h>
    #include <fp_xbc.h>
    #ifdef ANALYZER_MODE_FEATURE
        #include <uni_bld.h>
        #include <uni_xbc.h>
    #endif
#endif

extern void Fp_xbc_EndOfFrameTask(void);
extern void Fp_xbc_task(BurstDataStruc XDATA *RxPtr, BurstDataStruc XDATA *TxPtr);
#ifdef MAC_TRACE
static uint16 RingTraceIndex = 0;
static uint16 TraceId = 0;
mac_trace_entry_t RingMacTraceBuf[MAX_MAC_TRACE_ENTRIES];
#endif


#if !defined(FP_AND_PP_DUAL_PROTOCOL)
uint8 XDATA CurrentSlot;                   // This is the slotnumber 0-23
uint8 XDATA FrameNumber;
#endif
uint8 XDATA CurrentSlotIndex;
uint8 XDATA MultiFrameNumber[3];

//#define NUMBER_OF_DECT_SLOTS 24
//#define NUMBER_OF_DECT_SLOT_PAIRS  12

/*--- #define DEMONSTRATE_BAD_HW ---*/

#define MAX_DIP_INT 12
#define NUMBER_OF_PENDING_INTERRUPTS 0x1F   // must be: 0x01, 0x03, 0x07, 0x0f, 0x1f, 0x3f etc..

#if defined(CODE_OVERLAY)
__no_init uint16 FpSlotSw_bPendingInterruptsArr[NUMBER_OF_PENDING_INTERRUPTS + 1] @  "SEG_DATA_OVERLAYABLE_FIXED";
#else
uint16 FpSlotSw_bPendingInterruptsArr[NUMBER_OF_PENDING_INTERRUPTS + 1];
#endif
uint16 FpSlotSw_bEnqueueIndex;
uint16 FpSlotSw_bDequeueIndex;
//uint16 FpSlotSw_bNextSlot;
uint16 FpSlotSw_bSlotInt;
uint16 FpSlotSw_bInterruptPending;
//uint16 FpSlotSw_bMaxNumberOfPendingInterrupts;

/*uint16 FpSlotSw_OneInstructionArray[FP_SLOTSW_ONE_INSTRUCTION_ARRAY_SIZE];
uint16 FpSlotSw_OneInstruction_WriteIndex;
uint16 FpSlotSw_OneInstruction_ReadIndex;
*/
uint8 RunModulationCalibrationProgram = 0x00;
uint8 RunModCalOnce = 0;

void FpSlotSw_InitVariables(void)
{
   FpSlotSw_bEnqueueIndex                 = 0;
   FpSlotSw_bDequeueIndex                 = 0;
//   FpSlotSw_bNextSlot                     = 2;
   FpSlotSw_bSlotInt                      = 0;
   FpSlotSw_bInterruptPending             = 0;
//   FpSlotSw_bMaxNumberOfPendingInterrupts = 0;

   // Initialize the one instruction queue
//   FpSlotSw_OneInstruction_WriteIndex = 0;
//   FpSlotSw_OneInstruction_ReadIndex  = 0;
#if defined(CODE_OVERLAY)
   memset( FpSlotSw_bPendingInterruptsArr, 0, sizeof( FpSlotSw_bPendingInterruptsArr ));
#endif

#if defined(SC14434)
    /* Zerberus (Bit 4) */
    P0_MODE_REG = 0;
    P0_DIR_REG |= 0x0010;
#elif defined(SC14488)
    /* Zerberus PortBit */
    P0_MODE_REG_bit.P0_4_MODE  = 0;
    P0_DIR_REG_bit.Px_4_DIR    = 3;
    PAD_CTRL_REG_bit.P04567_OD = 0;     /* normal mode */
#elif defined(SC14441)
    P2_MODE_REG_bit.P2_6_MODE    = 0;
    P2_DIR_REG_bit.Px_6_DIR      = 3;
    P2_SET_DATA_REG_bit.Px_6_SET = 1;
#endif
}


uint8 MacInt;


void fpslotsw_InsertNextEnumeratedInterrupt()
{
    uint16 Temp_FpSlotSw_bEnqueueIndex = FpSlotSw_bEnqueueIndex;
    uint16 Temp_FpSlotSw_bSlotInt      = FpSlotSw_bSlotInt;
    uint8  Temp_FpSlotSw_bSlotIndex    = GET_INDEX_FROM_SLOT( Temp_FpSlotSw_bSlotInt);

    // New interrupt - Store Interrupt number
    FpSlotSw_bPendingInterruptsArr[Temp_FpSlotSw_bEnqueueIndex] = Temp_FpSlotSw_bSlotInt;

    // Update Enqueue index and wrap
    FpSlotSw_bEnqueueIndex = ( uint16)( ( Temp_FpSlotSw_bEnqueueIndex + 1) & NUMBER_OF_PENDING_INTERRUPTS);

    // update slot interrupt enumeration
    Temp_FpSlotSw_bSlotInt += SlotLengthArray[Temp_FpSlotSw_bSlotIndex];
    if ( Temp_FpSlotSw_bSlotInt == 12)
        FpSlotSw_bSlotInt = 0;
    else
        FpSlotSw_bSlotInt = Temp_FpSlotSw_bSlotInt;
}
  
uint8 lostInt = 0;
uint8 instanceIndexPreCheck;
uint8 instanceIndexDest;
uint8 dipCtrlRegPreCheck;
uint8 slotNumberRegPreCheck;
uint8 lastSlotNumberRegPreCheck;
volatile uint8 rxSlotsInOperationTagged = 0xFF;
volatile uint8 rxSlotsPredictiveProtectionCount = 0;
extern volatile uint8 VoicePcmSlots;
extern volatile uint8 ModCalSettled;

// uint16 xxxxxxx = 0;

void fpslotsw_TagRxPhaseForHostProcessor( uint8 instanceIndex, uint8 postOperationFlag)
{
    // tagging "rx phase"
    if ( ( instanceIndex < 5) && ( rxSlotsInOperationTagged == 0xFF))
    {
        switch ( fp_xbc_XbcState[instanceIndex])
        {
            case xbc_state_IRC :
            case xbc_state_REQUEST_DBC :
            case xbc_state_DBC :
            case xbc_state_DBC_MeassureRssi :
            case xbc_state_DBC_LastMinuteRssiScan :
            case xbc_state_DBC_RELEASE_1 :
            case xbc_state_DBC_RELEASE_2 :
            case xbc_state_DBC_RELEASE_3 :
            case xbc_state_DBC_RELEASE_4 :
                // fall trough if pre last slot to keep tagging of last slot even if no rx slot is used
#if !defined(DEMONSTRATE_BAD_HW)
                if ( ( instanceIndex < 4) && !rxSlotsPredictiveProtectionCount)
                    break;
#endif /*--- #if !defined(DEMONSTRATE_BAD_HW) ---*/

            default :
                // PRINTF( "on %u\n", instanceIndex);
#if defined(DEMONSTRATE_BAD_HW)
#ifdef SC14434
            	P0_RESET_OUTPUT_DATA_REG |= 0x0010;
#endif
#if defined( SC14488)
            	P0_RESET_DATA_REG_bit.Px_4_RESET = 1;
#endif
#if defined(SC14441)
	            P2_RESET_DATA_REG_bit.Px_6_RESET = 1;
#endif
#else /*--- #if defined(DEMONSTRATE_BAD_HW) ---*/
#ifdef SC14434
                P0_SET_OUTPUT_DATA_REG |= 0x0010;
#endif
#if defined( SC14488)
                P0_SET_DATA_REG_bit.Px_4_SET = 1;
#endif
#if defined(SC14441)
//                P2_SET_DATA_REG_bit.Px_6_SET = 1;
#endif
#endif /*--- #else ---*//*--- #if defined(DEMONSTRATE_BAD_HW) ---*/
                rxSlotsInOperationTagged = instanceIndex;
                break;
        }
    }
    else
    {
        if ( !postOperationFlag && ( instanceIndex == 5))
        {
/*
    xxxxxxx++;
    if ( !( xxxxxxx % 100))
        PRINTF( "first protect %u\n", rxSlotsInOperationTagged);
*/
            // PRINTF( "off %u\n", instanceIndex);
#if defined(DEMONSTRATE_BAD_HW)
#ifdef SC14434
            P0_SET_OUTPUT_DATA_REG |= 0x0010;
#endif
#if defined( SC14488)
            P0_SET_DATA_REG_bit.Px_4_SET = 1;
#endif
#if defined(SC14441)
            P2_SET_DATA_REG_bit.Px_6_SET = 1;
#endif
#else /*--- #if defined(DEMONSTRATE_BAD_HW) ---*/
#ifdef SC14434
            P0_RESET_OUTPUT_DATA_REG |= 0x0010;
#endif
#if defined( SC14488)
            P0_RESET_DATA_REG_bit.Px_4_RESET = 1;
#endif
#if defined(SC14441)
//            P2_RESET_DATA_REG_bit.Px_6_RESET = 1;
#endif
#endif /*--- #else ---*//*--- #if defined(DEMONSTRATE_BAD_HW) ---*/
            rxSlotsInOperationTagged = 0xFF;
            if ( rxSlotsPredictiveProtectionCount)
                rxSlotsPredictiveProtectionCount--;
        }
    }
}

#ifdef ANALYZER_MODE_FEATURE
void SC_SLOTSW_MacInterrupt( uint8 TempDipCtrlReg);
#endif

/*******************************************************************************
* Name       :
* Input      :
*------------------------------------------------------------------------------*
* Description:                                                                 *
*******************************************************************************/
#if defined(FP_AND_PP_DUAL_PROTOCOL) || defined(_FP_PROTOCOL_)
  void fpslotsw_MacInterrupt(void)
#else
  INTERRUPT_FUNC(MacInterrupt, DIP_INTERRUPT_VECTOR_NR)
#endif
{
   uint8 bCurrentTaskSave;
   uint8 TempDipCtrlReg;
   uint8 instanceIndex;
   uint8 firstExecutedSlot = 0xFF;
//    uint8 preExecutedDipSlot;

   MacInt++;
   // Readout the DIP_CTRL_REG
   TempDipCtrlReg = DIP_CTRL_REG;
   // Clear interrupt pending bit
   CLEAR_PENDING_DIP_INTERRUPT;

#ifdef ANALYZER_MODE_FEATURE
    if ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))
    { 
        SC_SLOTSW_MacInterrupt( TempDipCtrlReg);
        return;
    }
#endif

#ifndef ANALYZER_MODE_FP_STRIPPED
    // check if DIP interrupt with instance vector is present
    if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_INSTANCE_ONE_BASED) 
    {
        instanceIndex = ( ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_INSTANCE_ONE_BASED) >> 1) - 1;      /* 0x0e */
       
        if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_RX)        /* & 0x01 */
        {
            if ( instanceIndex > 5)
            {
//                PRINTF( "failure intvec inst %u (REG: %x)\n", instanceIndex, TempDipCtrlReg);
                return;
            }
    
            while ( instanceIndex != GET_INDEX_FROM_SLOT( FpSlotSw_bSlotInt))
            {
                if ( !lostInt)
                {
                    instanceIndexPreCheck     = GET_INDEX_FROM_SLOT( FpSlotSw_bSlotInt);
                    instanceIndexDest         = instanceIndex;
                    dipCtrlRegPreCheck        = TempDipCtrlReg;
                    lastSlotNumberRegPreCheck = dipCtrlRegPreCheck;
                    slotNumberRegPreCheck     = DIP_SLOT_NUMBER_REG;
                }
                lostInt++;
                
                fpslotsw_InsertNextEnumeratedInterrupt();
            }
        }
        else 
        {
            if ( DIP_SLOT_NUMBER_REG == GET_SLOT_FROM_INDEX( instanceIndex)) {
              /* nur wenn kein zusaetzliches untypisches Delay anliegt, sonst */
              /* erneut probieren (Int nicht loeschen) */
              build_fp_handle_dsp_sync (instanceIndex);
#ifdef undef
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
              PRINTF ("INFO INFO INFO [dspsync : %u %u]\n", 
                  DIP_SLOT_NUMBER_REG, DspRegBank1->DSP_MAIN_CNT_REG & 0xff);
#endif
#endif
            }
#if defined(SC14480) || defined(SC14488)  || defined(SC14441)
            /* only tx vectored ints are sync only with SC14488 DIP Code */
            TempDipCtrlReg &= ~DIP_INT_VECTOR_MASK;
#endif
        }
#if defined(SC14434)
        /*there are no unvectored rx ints with SC14488 DIP Code anymore */
        TempDipCtrlReg &= ~DIP_INT_VECTOR_MASK;
#endif
    }
   
    // check if DIP interrupt should be delivered to MAC layer
    if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK) 
    {
        fpslotsw_TagRxPhaseForHostProcessor( GET_INDEX_FROM_SLOT( FpSlotSw_bSlotInt), 0);
#if !defined(DEMONSTRATE_BAD_HW)
        /* mute when not synced anymore */
        build_fp_handle_voice_CRC (FpSlotSw_bSlotInt); 
#endif /*--- #if !defined(DEMONSTRATE_BAD_HW) ---*/
          
        fpslotsw_InsertNextEnumeratedInterrupt();

        // Check if XBC is running
        if ( ++FpSlotSw_bInterruptPending == 1)
        {
           // Save CurrentTask
           bCurrentTaskSave = CurrentTask;       // Store CurrentTask

           // Clear interrupt - Enable new DIP interrupts - All interrupts are enabled
           EnableNestingInterrupt();    // Set PSR_I which will allow all other interrupts

           // Protect InterruptPending
           DisableInterrupt();
           
           // Update CurrentTask
           CurrentTask = MAC_INTERRUPT_TASK;     // Set CurrentTask to MAC interrupt
           
           if ( lostInt)
           {   
/*
              PRINTF( "Lost int, exp inst %u, intvec inst %u (REG: %x), (DIP-Slot %u->%u) frn: %u\n", 
                       instanceIndexPreCheck,
                       instanceIndexDest,
                       dipCtrlRegPreCheck,
                       lastSlotNumberRegPreCheck,
                       slotNumberRegPreCheck,
                       FrameNumber);
*/
              lostInt = 0;
           }
           
           // Make loop
           do
           {
              // Remove protection for FpSlotSw_bInterruptPending
              EnableInterrupt();

              // Setup CurrentSlot
              CurrentSlot = (uint8) FpSlotSw_bPendingInterruptsArr[FpSlotSw_bDequeueIndex];

              if ( firstExecutedSlot == 0xFF);
              {
                  firstExecutedSlot  = CurrentSlot;
//                   preExecutedDipSlot = DIP_SLOT_NUMBER_REG;
              }

#if defined(SC14488) || defined(SC14441)
              if (CurrentSlot == 0) {
                 // Periodic modulation gain calibration. Don't it run periodically in testmode
                 if ((!(w32MultiFrameAndFrameNo & MODCAL_TIMEOUT_BIT_PATTERN) ||
                     RunModCalOnce)
#if defined(AVM_PRODTEST)
                     && !TESTMODEFLAG 
#endif
                     && !RunModulationCalibrationProgram) {
                   if (ModCalSettled && VoicePcmSlots) {
                     /* keine Rekalibrierung, wenn Audio aktiv (Knackser) */
                     /* aber gleich nach deren Ende */
                     RunModCalOnce = 1;
                   } else {
                     RunModulationCalibrationProgram = 0x01;
                     RunModCalOnce = 0;
                   }
                 }
                 
                 if ( RunModulationCalibrationProgram == 0x01)
                 { 
                   build_fp_SetModulationCalibrationProgram();
                   RunModulationCalibrationProgram = 0x02;
                 } else if(RunModulationCalibrationProgram == 0x02) {
                   build_fp_RemoveModulationCalibrationProgram();
                   build_fp_ResetDummyBearerRssi ();
                   build_fp_ModulationCalibration();
                   RunModulationCalibrationProgram = 0x00;
                 }
                 build_fp_HandleStartAdpcm();
              }
#endif

              {
                 CurrentSlotIndex = GET_INDEX_FROM_SLOT(CurrentSlot);

                 FpSuperBankPtr = &FpDectBmcDataRam(SlotBank[CurrentSlotIndex]);

                 // Set the frame number for next frame
                 build_Fp_SetFrameNumber();

                 // Call xbc - function pointer call
                 Fp_xbc_task((BurstDataStruc*) &FpSuperBankPtr->_RxData, 
                     (BurstDataStruc*) &FpSuperBankPtr->UnionData._TxData);

                 // post XBC-interrupt to slotprocessing delay monitoring
/*                 {
                     uint8 slotProcessingDelay;

                     if ( DIP_SLOT_NUMBER_REG > ( CurrentSlot + 12))
                         slotProcessingDelay = DIP_SLOT_NUMBER_REG - ( CurrentSlot + 12);
                     else    
                         slotProcessingDelay = 24 - ( ( CurrentSlot + 12) - DIP_SLOT_NUMBER_REG);
                         
                     if ( slotProcessingDelay > 2)
                         PRINTF( "frameNumber %u; post slot processing delay: %u; CR16 %u behind DIP %u\n", 
                                 FrameNumber,
                                 slotProcessingDelay,
                                 ( CurrentSlot + 12), 
                                 DIP_SLOT_NUMBER_REG);
                 }
*/
#ifdef MAC_TRACE
                 if (CurrentSlot == SaveSlot) {
                   RingMacTraceBuf[RingTraceIndex].id = TraceId++;
                   RingMacTraceBuf[RingTraceIndex].slot = CurrentSlot;
                   RingMacTraceBuf[RingTraceIndex].tx_rx_freq = 
                     (FpSuperBankPtr->bTxFreqArr[2] << 4) |
                     FpSuperBankPtr->bRxFreqArr[2] & 0xf;
                   memcpy (RingMacTraceBuf[RingTraceIndex].a_field_rx,
                     &FpSuperBankPtr->_RxData, 6);
                   memcpy (RingMacTraceBuf[RingTraceIndex].a_field_tx,
                     &FpSuperBankPtr->UnionData._TxData, 6);
                   if (++RingTraceIndex == (sizeof (RingMacTraceBuf) / 
                       sizeof (RingMacTraceBuf[0]))) {
                     RingTraceIndex = 0;
                   }
                   if (SaveCnt > 1) {
                     SaveCnt--;
                   } else {
                     SaveCnt = 0;
                     SaveSlot = 0xff;
                   }
                 }
#endif
                 
                 if ((CurrentSlot + SlotLengthArray [CurrentSlotIndex]) >= 12) {
                   FrameNumber = (uint8) (w32MultiFrameAndFrameNo&0x0f);

                   w32MultiFrameAndFrameNo++;
                   w32MultiFrameAndFrameNo &= 0x0fffffff;

                   Fp_xbc_EndOfFrameTask(); // Update Frame numbers
                 }

              }

              // Update Dequeue number and wrap
              FpSlotSw_bDequeueIndex = (uint16) ((FpSlotSw_bDequeueIndex + 1) & NUMBER_OF_PENDING_INTERRUPTS);

              // Protect InterruptPending
              DisableInterrupt();
           
           // loop while queue not empty
           } while ( FpSlotSw_bDequeueIndex != FpSlotSw_bEnqueueIndex);
           FpSlotSw_bInterruptPending = 0;
#ifdef undef
           // post XBC-interrupt to slotprocessing delay monitoring
           {
               uint8 slotProcessingDelay;

               if ( DIP_SLOT_NUMBER_REG > ( CurrentSlot + 12))
                   slotProcessingDelay = DIP_SLOT_NUMBER_REG - ( CurrentSlot + 12);
               else    
                   slotProcessingDelay = 24 - ( ( CurrentSlot + 12) - DIP_SLOT_NUMBER_REG);
                   
               if ( slotProcessingDelay > 2)
                   PRINTF( "frn %u; post slot processing delay: %u; CR16 %u->%u behind DIP %u->%u\n", 
                           FrameNumber,
                           slotProcessingDelay,
                           ( firstExecutedSlot + 12),
                           ( CurrentSlot + 12), 
                           preExecutedDipSlot,
                           DIP_SLOT_NUMBER_REG);
           }
#endif
           
           // Restore CurrentTask
           CurrentTask = bCurrentTaskSave;
           // Enable interrupt on exit from while loop
           EnableInterrupt();
        }
        else
        {
          // Clear interrupt
          EnableNestingInterrupt();    // Set PSR_I which will allow all other interrupts
        }
    } 
    else
#endif // ifndef ANALYZER_MODE_FP_STRIPPED
    {
        // Clear interrupt
        EnableNestingInterrupt();    // Set PSR_I which will allow all other interrupts
    }
}
 
