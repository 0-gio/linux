/****************************************************************************
*  Program/file: BMC422_F.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: MAC PP
*  CONTROLLING DOCUMENT: ETS 300 175-3, SC14424 data sheet
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: BMC program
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
$Date:   13 Feb 2007 12:43:14  $
$Revision:   1.7  $
$Modtime:   13 Feb 2007 11:50:40  $

*/

#ifndef BMC422_F_H
#define BMC422_F_H


/* Patch adr of Radio */
#if defined(SC14434)
#define ALW_EN_REG 0
#define PORT4_DCF_REG 0x07
#define PADR_DCF_REG 0x10
#define PORT_CTRL_REG 0x16
#define PAD_IO_REG 0x17
#define BIAS_CTRL_REG 0x25
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
#define ALW_EN_REG 0
#define PORT4_DCF_REG 0x07
#define PADR_DCF_REG 0x10
#define PORT_CTRL_REG 0x15
#define PAD_IO_REG 0x16
#define BIAS_CTRL_REG 0x0A
#define PLL_CTRL2_REG 0x19
#endif

// Define Codec register size
#define CODEC_CONFIG_DATA_SIZE 6
// Define BMC config register size
#define BMC_CONFIG_DATA_SIZE   6

#define BMC_RAM_INIT_PATTERN 0x00

#define BKC_SHIFT                        3

// Continuert RX
#define CONTINUERT_RX_B_FIELD_OFFSET     0x40
// Continuert TX
#define CONTINUERT_TX_BUFFER_BANK         (0x0FF>>BKC_SHIFT)

#define SUPER_BANK_0         ( ( SLOT_BANK_BASE_OFS + ( 0 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
#define SUPER_BANK_1         ( ( SLOT_BANK_BASE_OFS + ( 1 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
#define SUPER_BANK_2         ( ( SLOT_BANK_BASE_OFS + ( 2 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
#define SUPER_BANK_3         ( ( SLOT_BANK_BASE_OFS + ( 3 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
#define SUPER_BANK_4         ( ( SLOT_BANK_BASE_OFS + ( 4 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
#define SUPER_BANK_5         ( ( SLOT_BANK_BASE_OFS + ( 5 * SLOT_BANK_SIZE)) >> BKC_SHIFT)
/*
#define SUPER_BANK_0         (0x000>>BKC_SHIFT)
#define SUPER_BANK_1         (0x040>>BKC_SHIFT)
#define SUPER_BANK_2         (0x080>>BKC_SHIFT)
#define SUPER_BANK_3         (0x0C0>>BKC_SHIFT)
#define SUPER_BANK_4         (0x100>>BKC_SHIFT)
#define SUPER_BANK_5         (0x140>>BKC_SHIFT)
*/

#define PROTECTED_FULL_SLOT_BUFFER_SIZE      32
#define PROTECTED_DOUBLE_SLOT_BUFFER_SIZE    80
#define UNPROTECTED_FULL_SLOT_BUFFER_SIZE    40
#define UNPROTECTED_DOUBLE_SLOT_BUFFER_SIZE 100


#define ADPCM0_PTR                    0xFD    // parameter to select adpcm 0
#define ADPCM1_PTR                    0xFE    // parameter to select adpcm 1
#define LOAD_POINTER                  0xFF

//#define MAIN_PROGRAM_SIZE 9   // Size of main program loop without last branch and first B_RST
// Main program definitions
//#define LOAD_CONTROL_DATA             0
#define BANK_SHIFT_A_FIELD_BANK       0
//#define LD_PTR_SYNTESE_REF            2
#define JUMP_A_FIELD_PROGRAM          1
#define BANK_SHIFT_B_FIELD_BANK       2
#define B_FIELD_PROGRAM               3
#define JUMP_B_FIELD_WAIT             4
#define BANK_SHIFT_STATUS_FIELD_BANK  5
#define JUMP_STATUS_PROGRAM           6


//#define INIT_BANK                    (0x300>>BKC_SHIFT)



// Buffer data types
#define FREQ_WORD_SIZE                3

typedef enum
{
   DIP_START_MODE_START,
   DIP_START_MODE_STOP,
   DIP_START_MODE_RESTART
} dip_start_mode_t; 

typedef struct
{
   uint8 head;
   uint8 tail[5];
} FpBurstDataStruc;

typedef struct
{
    union
    {
        uint8 ADCvalue;
        uint8 FAD_RSSI; // for embedded radios only
    };
    uint8 crcresult;
    uint8 SlideError;
    uint8 Phase;
    uint8 Ones;
    uint8 B5_B10_CRC; // 6 bit Bn_CRC
} FpRXburstDataStruc;

// BMC Internal Register RC0 bits
#define SC_BMC_RC0_PP_FP    0x01

// BMC Internal Register RC4 bits
#define SC_BMC_RC4_ADP      0x10

typedef struct
{
   uint8   S_err;       // S_err[0..3],INV_RDI,INV_TDO,SenseA,PP/Fpn
   uint8   Slide_Mask;  // Slide & Mask
   uint8   Vol;
   uint8   DAC;         // DAC[0..5]
   uint8   WIN;         // ADP,WIN[0..3]
   uint8   Enc;         // ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
   uint8   MFR0_FR_nr;  // MFR[0..3],FR_nr[0..3]
   uint8   MFR4;        // MFR[4..11]
   uint8   MFR12;       // MFR[12..19]
   uint8   MFR20_IV28;  // IV[28..31],MFR[20..23]
   uint8   IV32[1];     // IV[32..39] and IV[40..47] and IV[48..55] and IV[56..63]
   uint8   CK[8];       // CK_0, CK_1, CK_2, CK_3, CK_4, CK_5, CK_6, CK_7
} FpBMC_Control_Type;

#if defined(LMX4180)
   typedef struct
   {
      FpBurstDataStruc  _TxData;                    // 0x0E   6 bytes long
      uint8             EncryptStatus[11];          // 0x35  11 bytes long Krypterings status, skrives med D_WRS og laeses med D_LDS
   } ShareType;

   typedef struct
   {
      uint8 bTxRssiScanStatus[3];
   } TxRssiScanType;

   typedef struct
   {
      uint8   Enc;         // ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
      uint8   MFR0_FR_nr;  // MFR[0..3],FR_nr[0..3]
   } BMC_Control_Type2;

   typedef struct
   {
     uint8 RegAdr;
     uint8 RxHalf[2];
     uint8 TxHalf[2];
   } RssiDataType;

   typedef struct
   {
      uint8                bRxFreqArr[FREQ_WORD_SIZE];    // 0x00
      uint8                bTxFreqArr[FREQ_WORD_SIZE];    // 0x03
      uint8                bRxSlotLength[FREQ_WORD_SIZE]; // 0x06
      uint8                bTxSlotLength[FREQ_WORD_SIZE]; // 0x09
      RssiDataType         RssiData;                      // 0x0C
      FpRXburstDataStruc   ReceiveData;                   // 0x11,  6 bytes long
      union
      {
          FpBurstDataStruc _RxData;                       // 0x17,  6 bytes long
          // _TxData used with analyzer and repeater
          FpBurstDataStruc _TxData;                       // 0x17,  6 bytes long
      };
      FpBMC_Control_Type   ControlDataField;              // 0x1D  19 bytes, Control data (skrives med B_RC) og Krypterings data (loades med D_LDK).
      // ControlDataField2 used for rx in fp mode and for tx in analyzer/repeater mode:
      BMC_Control_Type2    ControlDataField2;             // 0x30,  2 bytes long
      union                                              
      {
        // _TxData used with standard fixed part
        FpBurstDataStruc   _TxData;                       // 0x32   6 bytes long
        uint8              EncryptStatus[11];             // 0x32  11 bytes long Krypterings status, skrives med D_WRS og laeses med D_LDS
      } UnionData;
      uint8                extWireRadioData[3];           // 0x3D
   } FpSuperBankType;

   typedef struct
   {
      uint8 bData[8];
   } ReadStatusType;
#endif

#if defined(SC14488) || defined(SC14441)
typedef struct
{
  uint8           PllFzero[FREQ_WORD_SIZE];
  uint8           PllFmax[FREQ_WORD_SIZE];
  uint8           PllFmin[FREQ_WORD_SIZE];
  uint8           ResetPll[FREQ_WORD_SIZE];
  uint8           SetBmcwShadow1[FREQ_WORD_SIZE];
  uint8           SetBmcwShadow2[FREQ_WORD_SIZE];
  uint8           ResetBmcwShadow1[FREQ_WORD_SIZE];
  uint8           ResetBmcwShadow2[FREQ_WORD_SIZE];
  uint8           SetSynthCtrl1[FREQ_WORD_SIZE];
  uint8           ResetSynthCtrl1[FREQ_WORD_SIZE];
  uint8           StopRf[FREQ_WORD_SIZE];
  uint8           GaussGainResultFzero[2];
  uint8           GaussGainMSBFzero[2];
  uint8           GaussGainResultFmax[2];
  uint8           GaussGainMSBFmax[2];
  uint8           GaussGainResultFmin[2];
  uint8           GaussGainMSBFmin[2];
} ModulationCalibrationDataType;
#endif

// extern SuperBankType *SuperBankPtrArr[12];
extern FpSuperBankType *FpSuperBankPtr;

typedef struct
{
#if defined (SC14434)
    // --- Bank 0 + 1
    FpSuperBankType SlotBank[6];                // 0x000
    uint8           Spare1[0x20];               // 0x180
    uint8           TxDataBuffer6[80];          // 0x1A0
    uint8           Spare2[0x10];               // 0x1F0

    // --- Bank 2
    uint8           TxAdpcmBuffer0[40];         // 0x200
    uint8           TxAdpcmBuffer1[40];
    uint8           RxAdpcmBuffer0[40];
    uint8           RxAdpcmBuffer1[40];
    uint8           RxDataBuffer1[80];
    uint8           Spare3[0x10];

    // --- Bank 3
    uint8           TxAdpcmBuffer2[40];         // 0x300
    uint8           TxAdpcmBuffer3[40];
    uint8           RxAdpcmBuffer2[40];
    uint8           RxAdpcmBuffer3[40];
    uint8           RxDataBuffer3[80];
    uint8           Spare4[0x10];

    // --- Bank 4
    uint8           RxDataBuffer4[80];          // 0x400
    uint8           RxDataBuffer5[80];
    uint8           RxDataBuffer6[80];
    uint8           Spare5[0x10];

    // --- Bank 5
    uint8           TxMuteBuffer[80];           // 0x500
    uint8           TxDataBuffer1[80];
    uint8           TxDataBuffer2[80];
    uint8           Spare6[0x10];

    // --- Bank 6
    uint8           TxDataBuffer3[80];          // 0x600
    uint8           TxDataBuffer4[80];
    uint8           TxDataBuffer5[80];

    uint8           Spare7[0x10];               // 0x6F0
   
    // --- Bank 7
    uint8           RxMuteBuffer[80];          // 0x700
    uint8           RxDataBuffer2[80];
#endif

#if defined (SC14488) || defined(SC14441)
    // --- Bank 0 + 1
    FpSuperBankType SlotBank[6];             // 0x000
    uint8           Spare1[0x20];            // 0x180
    uint8           TxDataBuffer6[80];       // 0x1A0
    uint8           Spare2[0x10];            // 0x1F0

    // --- Bank 2
    uint8           xxxTxAdpcmBuffer0[40];      // 0x200
    uint8           xxxTxAdpcmBuffer1[40];
    uint8           xRxMuteBuffer[80];
    uint8           xRxDataBuffer1[80];
    uint8           Spare3[0x10];

    // --- Bank 3
    uint8           xxxTxAdpcmBuffer2[40];      // 0x300
    uint8           xxxTxAdpcmBuffer3[40];
    uint8           xRxDataBuffer2[80];
    uint8           xRxDataBuffer3[80];
    uint8           Spare4[0x10];

    // --- Bank 4
    uint8           RxDataBuffer4[80];       // 0x400
    uint8           RxDataBuffer5[80];
    uint8           RxDataBuffer6[80];
    uint8           Spare5[0x10];

    // --- Bank 5
    uint8           TxMuteBuffer[80];        // 0x500
    uint8           TxDataBuffer1[80];
    uint8           TxDataBuffer2[80];
    uint8           Spare6[0x10];

    // --- Bank 6
    uint8           TxDataBuffer3[80];       // 0x600
    uint8           TxDataBuffer4[80];
    uint8           TxDataBuffer5[80];
    uint8           Spare7[0x10];            // 0x6F0
   
    // --- Bank 7
    ModulationCalibrationDataType ModulationCalibrationData; // 0x700
#endif
} BmcDataRamFpDectType;


#ifndef  FP_AND_PP_DUAL_PROTOCOL
typedef union
{
  //  uint8 Byte[0x800-0x400];   // minimum size 0x400
  BmcDataRamFpDectType FpDectDataRam;
} BmcDataRamType;

//  extern __no_init BmcDataRamType BmcDataRam;
  extern BmcDataRamType BMC_DRam;
  //#define BmcDataRam(x)    BMC_DRam.x
#endif

#define FpDectBmcDataRam(x)    BMC_DRam.FpDectDataRam.x


extern uint16
     #if defined(MINIGAP_DATA) || defined(PROTOCOL_ADVANCED_CONNECTIONS)
        FP_DECT_DATA_BUFFER_0_OFS,
        FP_DECT_DATA_BUFFER_1_OFS,
        FP_DECT_DATA_BUFFER_2_OFS,
        FP_DECT_DATA_BUFFER_3_OFS,
        FP_DECT_DATA_BUFFER_4_OFS,
        FP_DECT_DATA_BUFFER_5_OFS,
     #endif
     #if defined (PROTOCOL_DOUBLE_SLOT) || defined (CATIQ)
        DOUBLE_SLOT_BUFFER0_OFS,
        DOUBLE_SLOT_BUFFER1_OFS,
        DOUBLE_SLOT_BUFFER2_OFS,
        DOUBLE_SLOT_BUFFER3_OFS,
        DOUBLE_SLOT_BUFFER4_OFS,
        DOUBLE_SLOT_BUFFER5_OFS,
        DOUBLE_SLOT_BUFFER6_OFS,
        DOUBLE_SLOT_BUFFER7_OFS,
     #endif
//     FP_SILENTBUFFER_OFS,
     ENCRYPT_STATUS_SOFS,
     FP_TX_SYNT_BUFFER_OFS,
     SCRATCHBUFFER_OFS,
     INT_SPEECHBUFFER0_OFS,
     INT_SPEECHBUFFER1_OFS,
     INT_SPEECHBUFFER2_OFS,
     INT_SPEECHBUFFER3_OFS,
     INT_SPEECHBUFFER4_OFS,
     INT_SPEECHBUFFER5_OFS,
     EXT_SPEECHBUFFER0_OFS,
     EXT_SPEECHBUFFER1_OFS,
     EXT_SPEECHBUFFER2_OFS,
     EXT_SPEECHBUFFER3_OFS,
     EXT_SPEECHBUFFER4_OFS,
     EXT_SPEECHBUFFER5_OFS,
     EXT_SPEECHBUFFER6_OFS,
     EXT_SPEECHBUFFER7_OFS;

#ifdef undef
extern uint16
              FP_MainProgramStart,
              MainProgramEnd,
              BmcProgramStart,

              // Used in the double slot SW.
              LABEL_WAIT_481,
              RX_STATUS_FULL_SLOT,
              RX_WAIT_DOUBLE_SLOT__SECOND_HALF,

              TX_SYNT,
              RX_SYNT,
              RX_SYNT_TX_RSSI,
              TX_SYNT_STATUS,
              RX_SYNT_STATUS,

            FP_CLK_100_ON,
            FP_CLK_100_OFF,

            FP_SLOT_0,
            FP_SLOT_1,
            FP_SLOT_2,
            FP_SLOT_3,
            FP_SLOT_4,
            FP_SLOT_5,
            FP_SLOT_6,
            FP_SLOT_7,
            FP_SLOT_8,
            FP_SLOT_9,
            FP_SLOT_10,
            FP_SLOT_11,
            FP_SLOT_12,
            FP_SLOT_13,
            FP_SLOT_14,
            FP_SLOT_15,
            FP_SLOT_16,
            FP_SLOT_17,
            FP_SLOT_18,
            FP_SLOT_19,
            FP_SLOT_20,
            FP_SLOT_21,
            FP_SLOT_22,
            FP_SLOT_23,

            RX_DELAY_COMP_1,
            RX_DELAY_COMP_2,
            RX_DELAY_COMP_3,
            RX_DELAY_COMP_4,
            RX_DELAY_COMP_5,
            RX_DELAY_COMP_6,
            RX_DELAY_COMP_7,

            RX_SA_FIELD__SECOND_HALF,
            RX_WAIT_FULL_SLOT__SECOND_HALF,
            RX_WAIT_DOUBLE_SLOT__SECOND_HALF,
            RX_STATUS__SECOND_HALF,
            FP_TX_SA_COMMON_2,

            FP_TX_SA_FIELD_ANT_1,
            FP_TX_SA_FIELD_ANT_2,
            FP_TX_SA_COMMON,
            FP_TX_SA_PROLONGED_PREAMBLE_1,
            FP_TX_SA_PROLONGED_PREAMBLE_2,
            FP_ALTERNATING_BITS_IN_SYNT_1,
            FP_ALTERNATING_BITS_IN_SYNT_2,
            RX_SYNT_RFDIS,

            DRON_TIMING_1,
            DRON_TIMING_2,
            DRON_TIMING_3,
            DRON_TIMING_4,
            RXDSG_TIMING_1,
            RXDSG_TIMING_2,
            RXDSG_TIMING_3,
            RXDSG_TIMING_4,

            SCANRSSILEVEL_SOFS,

            FP_RX_SA_FIELD_ANT_1,
            FP_RX_SA_FIELD_ANT_2,
            FP_RX_SA_FIELD,

            TX_SA_TIMING,
            
            A_RCV_COMMAND,
            ADPCMSYNCSTART,
            SELECT_ANT_1,
            SELECT_ANT_2,

            #if defined(LMX4169) || defined(LMX4180)
            RSSISCANSTART,
            #else
            RSSISCANSTART_ANT_1,
            RSSISCANSTART_ANT_2,
            #endif
            RSSISCANWRITESTATUS,

            TX_WAIT_FULL_SLOT__FIRST_HALF,
            TX_WAIT_DOUBLE_SLOT__FIRST_HALF,
            TX_WAIT_NO_BXZ_FIELD__FIRST_HALF,
            TX_STATUS__FIRST_HALF,
            TX_STATUS_DUMMY_BEARER,

#if !defined(AVM_STUB)
            FP_DECT_CONT_RX_START,
            FP_DECT_CONT_RX_END,
#endif
            InitBMCprogram,InitBMCprogramEnd,

            SUSPEND_PROGRAM;
#endif

extern void Generate_SC14400_Program(char *szHeaderText);



#ifdef PROTOCOL_EXTENDED_FREQ
   #define NUMBER_OF_FREQ 15
#else
   #define NUMBER_OF_FREQ 10
#endif

void _PutMainProgramCommand(uint8 Opcode, uint8 Operand, uint16 Address);
void InitBmc (dip_start_mode_t StartMode);
void DipDumpInit (uint16 TotalLen, uint16 Offset);
void DipDump (uint16 Len, uint16 Offset);


#endif

