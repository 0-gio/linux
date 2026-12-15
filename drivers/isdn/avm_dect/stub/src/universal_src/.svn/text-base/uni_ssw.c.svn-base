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

#define SC_SLOTSW_NUMBER_OF_PENDING_INTERRUPTS  0x1F    // modulo 2 aligned mask; e.g. 0x03, 0x07, 0x0F...

uint16 scSlotSw_bPendingInterruptsArr[SC_SLOTSW_NUMBER_OF_PENDING_INTERRUPTS + 1];
uint16 scSlotSw_bEnqueueIndex;
uint16 scSlotSw_bDequeueIndex;
uint16 scSlotSw_bInterruptPending;

uint8 lastInterruptedInstanceIndex = 0;

void SC_SLOTSW_MacInterrupt( uint8 TempDipCtrlReg)
{
    uint8 bCurrentTaskSave;
    uint8 instanceIndex; 
        
//    PRINTF( " i%x", TempDipCtrlReg);

    // check if DIP interrupt with instance vector is present
    if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_INSTANCE_ONE_BASED) 
    {
        lastInterruptedInstanceIndex = ( ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_INSTANCE_ONE_BASED) >> 1) - 1;
        if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK_RX)
        {
            if ( bmcControlSet[lastInterruptedInstanceIndex].dspTrigger & SC_DSP_TRIGGER_RX_REQUESTED)
            {
                // dsp_conn_buf_rx_ready( bmcControlSet[lastInterruptedInstanceIndex].audioConnectMode & AUDIO_BUFFER_PCM_MASK); 
                bmcControlSet[lastInterruptedInstanceIndex].dspTrigger &= ~SC_DSP_TRIGGER_RX_REQUESTED;
            }
        }
        else
        {
// PRINTF( "T%d/%d\n", lastInterruptedInstanceIndex, FpDectBmcDataRam( SlotBank[lastInterruptedInstanceIndex]).bTxFreqArr[2]);         
            if ( bmcControlSet[lastInterruptedInstanceIndex].dspTrigger & SC_DSP_TRIGGER_TX_REQUESTED)
            {
                // dsp_conn_buf_tx_ready( bmcControlSet[lastInterruptedInstanceIndex].audioConnectMode & AUDIO_BUFFER_PCM_MASK); 
                bmcControlSet[lastInterruptedInstanceIndex].dspTrigger &= ~SC_DSP_TRIGGER_TX_REQUESTED;
            }
        }
        TempDipCtrlReg &= ~DIP_INT_VECTOR_MASK;
    }

    // check if DIP interrupt should be delivered to MAC layer
    if ( TempDipCtrlReg & DIP_INT_VECTOR_MASK) 
    {
        {
            uint16 Temp_scSlotSw_bEnqueueIndex = scSlotSw_bEnqueueIndex;

            // New interrupt - Store Interrupt number
            scSlotSw_bPendingInterruptsArr[Temp_scSlotSw_bEnqueueIndex] = lastInterruptedInstanceIndex;
            
            // Update Enqueue index and wrap
            scSlotSw_bEnqueueIndex = ( uint16)( ( Temp_scSlotSw_bEnqueueIndex + 1) & SC_SLOTSW_NUMBER_OF_PENDING_INTERRUPTS);
        }

        // Check if XBC is running
        if ( ++scSlotSw_bInterruptPending == 1)
        {
            // Save CurrentTask
            bCurrentTaskSave = CurrentTask;       // Store CurrentTask

            // Clear interrupt - Enable new DIP interrupts - All interrupts are enabled
            EnableNestingInterrupt();    // Set PSR_I which will allow all other interrupts

            // Protect InterruptPending 
            DisableInterrupt();
            // Update CurrentTask
            CurrentTask = MAC_INTERRUPT_TASK;     // Set CurrentTask to MAC interrupt
            // Make loop
            do
            {
                // Remove protection for scSlotSw_bInterruptPending
                EnableInterrupt();
                
                // get back instanceIndex for interrupt queue
                instanceIndex = ( uint8)scSlotSw_bPendingInterruptsArr[scSlotSw_bDequeueIndex];

                FpSuperBankPtr = &FpDectBmcDataRam( SlotBank[instanceIndex]);

                // Set the frame number for next frame
                // build_Fp_SetFrameNumber();

                // Call xbc - function pointer call
                {
                    BurstDataStruc tempRxData;
                
                    memcpy( ( uint8 *)&tempRxData, ( BurstDataStruc *)&FpSuperBankPtr->_RxData, sizeof( BurstDataStruc));
                    SC_XBC_Task( instanceIndex, ( BurstDataStruc *)&tempRxData, ( BurstDataStruc *)&FpSuperBankPtr->_TxData);
                }       
                 
/*
                if ( GET_RX_SLOT_FROM_INSTANCE( instanceIndex) == GET_HIGHEST_RX_SLOT())
                {
                    FrameNumber = (uint8) (w32MultiFrameAndFrameNo&0x0f);

                    w32MultiFrameAndFrameNo++;
                    w32MultiFrameAndFrameNo &= 0x0fffffff;

                    Fp_xbc_EndOfFrameTask(); // Update Frame numbers

                }
*/

                // Update Dequeue number and wrap
                scSlotSw_bDequeueIndex = ( uint16)( ( scSlotSw_bDequeueIndex + 1) & SC_SLOTSW_NUMBER_OF_PENDING_INTERRUPTS);

                // Protect InterruptPending
                DisableInterrupt();
                // Decrement InterruptPending
            } while ( --scSlotSw_bInterruptPending != 0);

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
    {
        // Clear interrupt
        EnableNestingInterrupt();    // Set PSR_I which will allow all other interrupts
    }
}

