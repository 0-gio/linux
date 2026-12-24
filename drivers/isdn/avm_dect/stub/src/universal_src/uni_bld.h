/****************************************************************************
*  file: uni_bld.h
*
*  DESCRIPTION: universal Interface to the BMC
*
****************************************************************************/

#ifndef UNI_BLD_H
#define UNI_BLD_H

uint8 SC_GET_INSTANCE_FROM_SLOT( uint8 slotNumber);
uint8 SC_GET_FIRST_SLOT_FROM_INSTANCE( uint8 instanceIndex);
uint8 SC_GET_RX_SLOT_FROM_INSTANCE( uint8 instanceIndex);
uint8 SC_GET_TX_SLOT_FROM_INSTANCE( uint8 instanceIndex);
uint8 SC_GET_LOWEST_RX_SLOT();
uint8 SC_GET_HIGHEST_RX_SLOT();
uint8 SC_GET_NEXT_RX_SLOT( uint8 slotNumber);

void  SC_BUILD_ShiftVirtualSlotNumberLayer( uint8 newLowerSlotNumber, uint8 oldLowerSlotNumber);

/* lower part of private bfield */
typedef enum
{
   BFIELD_TYPE_DUMMY_BEARER,
   BFIELD_TYPE_MUTE,
   BFIELD_TYPE_ACTIVE
} ENUM8(BfieldType);

#define BFIELD_TYPE_MASK    0x0F

/* upper part of private bfield */
#define BFIELD_SLOT_DOUBLE  0x80
#define BFIELD_SLOT_LONG    0x40
#define BFIELD_SLOT_MSK     0xc0

// recept S-Bits in fixed part, oder portable part order
#define SC_PART_TO_ACT_AS_FIXED     0
#define SC_PART_TO_ACT_AS_PORTABLE  1

// setup receive mode A-Field
#define SC_RECEIVE_MODE_AFIELD_STANDARD         0
#define SC_RECEIVE_MODE_AFIELD_LOCK_NEW         1
#define SC_RECEIVE_MODE_AFIELD_ADJUSTED         2

// setup receive mode B-Field
#define SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL 0
#define SC_RECEIVE_MODE_BFIELD_UNPROTECTED_LONG 1
#define SC_RECEIVE_MODE_BFIELD_PROTECTED_FULL   2

#define SC_DSP_TRIGGER_RX_REQUESTED     0x01
#define SC_DSP_TRIGGER_TX_REQUESTED     0x02

struct SC_BMC_InstanceControlSet
{
    // assigned slots
    uint8 firstSlotNumber;
    uint8 secondSlotNumber;

    // control
    uint8 audioConnectMode;
    uint8 txSlotActive;
    uint8 partToActAs;

    // dsp trigger
    uint8 dspTrigger;
};

struct SC_BMC_ReceiveSlotSyntheziseSet
{
//    uint8      carrierFrequency; 
    BfieldType slotFieldFormatType; 
    uint8      rxBuffer;
    uint8      partToActAs; 
    uint8      receiveModeAField;
    uint8      receiveModeBField;
//    uint8      receiveModeBFieldBackup;
};

#define SC_TRANSMIT_SLOT_FORMAT_IDLE                0
#define SC_TRANSMIT_SLOT_FORMAT_TRANSMIT            1
#define SC_TRANSMIT_SLOT_FORMAT_MEASURE_RSSI        2

// setup transmit mode A-Field
#define SC_TRANSMIT_MODE_AFIELD_STANDARD            0
#define SC_TRANSMIT_MODE_AFIELD_NO_VALID_CRC        1

// setup transmit mode B-Field
#define SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_FULL    0
#define SC_TRANSMIT_MODE_BFIELD_UNPROTECTED_LONG    1
#define SC_TRANSMIT_MODE_BFIELD_PROTECTED_FULL      2

struct SC_BMC_TransmitSlotSyntheziseSet
{
    uint8      transmitSlotFormat;
//    uint8      carrierFrequency;
    BfieldType slotFieldFormatType;
    uint8      txBuffer;
    uint8      transmitModeAField;
    uint8      transmitModeBField;
};

extern struct SC_BMC_InstanceControlSet bmcControlSet[SC_BMC_NUMBER_OF_INSTANCE_SETS];

uint8 SC_BUILD_GetRssi( uint8 instanceIndex);
void SC_BUILD_SetMultiframeAndFrameNumbers( uint8 instanceIndex, uint32 nextMultiframeAndRxFrameNumber, uint8 nextTxFrameNumber);
void SC_BUILD_EnableEncryption( uint8 instanceIndex, uint8 txSide);
void SC_BUILD_DisableEncryption( uint8 instanceIndex, uint8 txSide);
void SC_BUILD_SwapScramblerAndEncryption( uint8 instanceIndex);
void SC_BUILD_CopyScramblerAndEncryption( uint8 instanceIndex, uint8 originInstanceIndex);

void SC_BUILD_LoadBMCPrograms();
void SC_BUILD_InitBMCControlSet();
void SC_BUILD_BuildTxIdleSlotCombo( uint8 instanceIndex);
void SC_BUILD_BuildTxSlotCombo( uint8      instanceIndex, 
                                uint8      bFrequency, 
                                BfieldType bField, 
                                uint8      bTxBuffer,
                                uint8      transmitModeAField,
                                uint8      transmitSize);

void SC_BUILD_ReduceTxSlotLength( uint8 instanceIndex, uint8 reduceLengthInBytes);
void SC_BUILD_BuildRxSlotCombo( uint8      instanceIndex, 
                                uint8      bFrequency, 
                                BfieldType bField, 
                                uint8      bRxBuffer,
                                uint8      partToActAs, 
                                uint8      receiveModeAField,
                                uint8      receiveModeBField);
uint8 *SC_BUILD_GetDataTxAddress( uint8 bTxBuffer);
uint8 *SC_BUILD_GetDataRxAddress( uint8 bRxBuffer);
void SC_BUILD_MuteTxBuffer( uint8 txBufferIndex);
void SC_BUILD_MuteRxBuffer( uint8 rxBufferIndex);
void SC_BUILD_SetModulationCalibrationProgram( uint8 calibrationInitiatorRxSlotNumber);
void SC_BUILD_RemoveModulationCalibrationProgram( void);
void SC_BUILD_SetAntenna( uint8 instanceIndex, uint8 txSide, uint8 antenna);

#endif

