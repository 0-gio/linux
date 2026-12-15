/*==============================================================================
;*  $Header:   J:/sw/modules/interfaces/PRODTEST/vcs/iprodtest.h_v   1.50   01 Dec 2005 11:32:32   aes  $ *
;*
;*  description:
;*
;*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
;*  The information in this document is confidential and sole property of
;*  RTX Research A/S. (c) Copyright 1997 by RTX Research A/S.
;*============================================================================*/

/*============================ MACROS / CONSTANTS ============================*/

#ifndef __IPRODTEST_H
#define __IPRODTEST_H



typedef enum // 1 byte
{
  TESTCMD_ENTER_TESTMODE         = 0x01,
  TESTCMD_ENTER_NATIVE_TESTMODE  = 0x0A,
  TC_GET_ANTENNA_MODE            = 0x0f,
#ifdef _RFP_
  ECHO_SUPPRESSOR_OFF            = 0x10,
  ECHO_CANCELLER_OFF             = 0x11,
  TEMP_DIVERSITY_MODE            = 0x13,
  TC_ECHO_SUPPRESSOR_ON          = 0x25,
  TC_ECHO_CANCELLER_ON           = 0x26,
  TC_CHARDECT_FREQ_OK            = 0x27,
 // TC_TAD_STATUS                  = 0x31, // Return 16 bit status from TAD module
 // TC_CLIP_STATUS                 = 0x32, // Return 16 bit status from CLIP module
  TC_TAD_TESTCMD                 = 0x34, // Send a testcmd request to TAD module
  TC_ACDCLOAD                    = 0x1E,
  TC_GET_CLIP_STATUS             = 0x48,
  TC_LINE_SINGLE_TONE            = 0x54,
  TC_LINE_DTMF_TONE              = 0x55,
  TC_LINE_STOP_TONE              = 0x56,
#else
  TC_LOOP_BACK                   = 0x10,
  TC_DIALTONE                    = 0x11,
  TEMP_DIVERSITY_MODE            = 0x13,   // Same as in Bs : use TC_DISPLAY_TEST2 number if problem occur.
  TC_DISPLAY_TEST                = 0x13,
  TC_SLEEP                       = 0x14,
  TC_OPENAUDIO                   = 0x47,
#endif

// COMMON FOR HS AND BS.
  TC_READ_CHECKSUM_EEP           = 0x3C,
  TC_CALC_CHECKSUM_EEP           = 0x3D,
  TC_TEST_CMD_RESULT             = 0x33,
  TC_USERDEFAULT                 = 0x06,
  TC_BUZZER                      = 0x07,
  TC_READ_COMP                   = 0x09,// HS
  TC_READ_RSSI                   = 0x0A,
  TC_WRITE_RSSI                  = 0x0B,// HS
  TC_READ_RSSI_IN_IDLE           = 0x0C,
  TC_WRITE_RSSI_LIMIT            = 0x0D,
  TC_SET_FAST_RSSI_SCANNING      = 0x0E,
  READ_MODULATION                = 0x11,
  WRITE_MODULATION               = 0x12,
  TC_RFOFF                       = 0x15,
  TC_SW_VERSION                  = 0x16,
  TC_READ_BATTERY_VOLTAGE        = 0x17,// HS
  TC_FLASH_CHECKSUM              = 0x18,
  TC_KEYTEST                     = 0x19,// HS/BS
  TC_READ_LR                     = 0x1A,
  TC_WRITE_ID                    = 0x1B,
  TC_READ_ID                     = 0x1C,
  TC_SET_QUAD                    = 0x1D,

  TC_READ_QUAD                   = 0x20,
  TC_WRITE_LR                    = 0x21,
  TC_READ_COMP_RSSI              = 0x22,// HS
  TC_NO_SLEEP                    = 0x23,// HS
  TC_CURRENT_FREQ                = 0x24,

  TC_SOFTWARE_RESET              = 0x28,
  TC_SOFTWARE_LINK_DATE          = 0x29,
  TC_SW_BUILD                    = 0x2a,
  TC_RFTEST_C                    = 0x2b,
  TC_RFTEST_D                    = 0x2c,
  TC_RFTEST_E                    = 0x2d,
  TC_RFTEST_F                    = 0x2e,
  TC_RFTEST_H                    = 0x2f,
  TC_LED_TEST                    = 0x30,
  TC_PCBA_TYPE                   = 0x31,
  TC_LCD_TEST                    = 0x32,
  TC_RFTEST_I                    = 0x35,
  TC_RING_DETECTION              = 0x36,  // BS
  TC_READ_RMS                    = 0x37,  // BS/HS
  TC_READ_DTMF_VOLUME            = 0x38,  // BS
  TC_WRITE_DTMF_VOLUME           = 0x39,  // BS
  TC_SET_CLOCK_FREQUENCY         = 0x3A,  // HS/BS
  TC_GET_EE_CLOCK_FREQUENCY      = 0x3B,  // HS/BS
  TC_SET_BATTERY_BANDGAP         = 0x3C,
  TC_GET_BATTERY_BANDGAP         = 0x3D,
  TC_PRODUCT_ID                  = 0x3E,
  TC_RFCLK                       = 0x40,
  TC_CRADLE_TEST                 = 0x41,   // HS
  TC_CODEC_BANDGAP               = 0x42,   // HS
  TC_FIXED_EMC                   = 0x43,
  TC_GET_TESTMODE_FLAG           = 0x44,  // HS/BS
  TC_SET_FIXED_FREQ              = 0x45,  // HS/BS
  TC_SET_BURST_PA_ON             = 0x46,  // HS/BS
  TC_READ_ADC                    = 0x49,
  TC_LINE_PLUG_STATE             = 0x4A,  // BS
  TC_CURRENT_LIMITER             = 0x4B,  // BS
  TC_EECACHEEMPTY                = 0x4C,  // BS/HS
  TC_DISPLAY_TEST2               = 0x4D,  // HS
  TC_CIPHERING                   = 0x4E,  // BS
  TC_IWU                         = 0x4F,  // BS
  TC_DELETE_SUBSCRIPTIONS        = 0x50,  // BS
  TC_SINGLE_ALERT_MODE           = 0x51,  // BS
  TC_RELEASE_CALL                = 0x52,  // BS
  TC_LI_READ_LV                  = 0x53,  // BS , line-driver read line-voltage
  TC_REGISTRATION_TRANSISTOR_ON  = 0x57,  // HS
  TC_REGISTRATION_TRANSISTOR_OFF = 0x58,  // HS
  TC_GET_RXSEARCHMODE            = 0x59,  // HS
  TC_WRITE_CODEC_GAINCTRL        = 0x5A,  //BS
  TC_READ_EEPROM_PRESENT_SIZE    = 0x5B,  // BS/HS
  TC_HOOK                        = 0x5C,  // HS
  TC_WRITE_BMC_MOD_DEVIATION     = 0x5D,  // BS/HS
  TC_WRITE_BATTERY_PARAMS        = 0x5E,  // HS
  TC_WRITE_FSKMUTE               = 0x5F,  // BS
  TC_WRITE_FLASHTIME             = 0x60,  // BS
  TC_DISP_TYPE                   = 0x61,  // HS
  
  
  TC_HANDSET_AUDIO_LOOP_BACK     = 0x62,  // HS
  TC_HEADSET_AUDIO_LOOP_BACK     = 0x63,  // HS
  TC_READ_HEADSET_ADC            = 0x64,  // HS

  TC_HS4_SELECT                  = 0x65,  // HS
  TC_HANDSFREE_OPTION            = 0x66,  // HS
  TC_MENU_SELECT                 = 0x67,  // HS

  TC_BSPKPHONE_AUDIO_LOOP_BACK   = 0x68,  // BS

  TC_DATAMODULE                  = 0x69,  // HS

  TC_NO_OF_VALID_REGS            = 0x6a,  // BS
  TC_KEY_SELECT                  = 0x6b,  // BS
  TC_PHB_CLIP_START_ADR          = 0x6c,  // BS

  TC_VIBRATOR                    = 0x70,  // HS
  TC_BACKLIGHT                   = 0x71,  // HS

  TC_GET_HEADSET_STATE           = 0x72,  // HS

  TC_AUTO_SUBS                   = 0x73,  // HS

  TC_SET_SWITCH_REG              = 0x74,  // HS

  TC_SET_CONTRAST                = 0x75,  // HS

  TC_SET_TEMPERATURE_ADJUST      = 0x76,  // HS

  TC_READ_TEMPERATURE_ADJUST     = 0x77,  // HS

  TC_READ_CURRENT_CONSUMP        = 0x78,  // HS

  TC_SET_US_DECT                 = 0x79,   // BS/HS
  TC_SET_EU_DECT                 = 0x7A,   // BS/HS
  TC_WRITE_RSSI_RF_B_OFFSET      = 0x7B,   // BS,REP, 12 slot

  TC_START_TONE                  = 0x80,   // HS
  TC_AUDIO_PA                    = 0x81,   // HS
  TC_WRITE_AC_CODE               = 0x82,   // BS/HS
  TC_CAR_DETECT_TST              = 0x83,   // BS
  TC_AB_TALK_TST                 = 0x84,   // BS
  TC_READ_DSP_ID                 = 0x85,   // BS

  TC_DSP_CMD                     = 0x86,   // BS

  TC_WRITE_LOW_BATTERY           = 0x87,   // HS
  TC_WRITE_NO_BATTERY            = 0x88,   // HS
  TC_WRITE_HIGH_BATTERY          = 0x89,   // HS
  
  TC_EARPIECE_SOUND              = 0x8A,   // HS    
  TC_HANDSFREE_SOUND             = 0x8B,   // HS
  TC_CLOSE_AUDIO                 = 0x8C,   // HS
  TC_LOOPBACK_HANDSFREE          = 0x8D,   // HS
  TC_DIALTONE_HANDSFREE          = 0x8E,   // HS
  TC_CLOSE_HANDSFREE             = 0x8F,   // HS 
  
  TC_BLUETOOTH_TEST              = 0x90,   // HS 
  TC_SERIAL_TEST                 = 0x91,   // HS 
  
  TC_RF_CONSTANT_ON              = 0x92,   // HS
  
  TC_HEADSET_SOUND               = 0x93,   // HS
  
  TC_LOCK_STATE                  = 0x94,   // HS  

  TC_TEST_TONE                   = 0x95,   // BS/HS

  TC_PP_AUDIO_TEST_RMS           = 0x96,   // BS/HS

  TC_PSTN_LINE                   = 0x97,
  
  TC_TOGGLE_CHARGE_PORT          = 0x98,   // HS
  
  TC_SET_RF_VARIATION            = 0x99,   // HS/BS

  TC_FP_KEY_TEST                 = 0x9A,   // BS

  TC_PP_AUDIO_ADJ_CMD            = 0x9B,   // PP

  TC_READ_PROD_DATA              = 0x9C,   // BS/HS
  TC_WRITE_PROD_DATA             = 0x9D,   // BS/HS

  TC_BER_DUT                     = 0x9E,   // BS/HS
  
  TC_WRITE_ENROLL_1              = 0xA0,   // BS/HS
  TC_WRITE_ENROLL_2              = 0xA1,   // BS/HS
  TC_WRITE_ENROLL_3              = 0xA2,   // BS/HS
  TC_WRITE_ENROLL_4              = 0xA3,   // BS/HS

  TC_SET_EXTENDED_FREQ_BAND      = 0xA4,   // BS/HS
  TC_READ_SLICE_LEVEL            = 0xA5,   // BS/HS
  TC_SET_RX_OFF                  = 0xA6,   // BS/HS
  TC_READ_RX_MODULATION          = 0xA7,   // BS/HS
  TC_READ_RX_MODULATION_EEPROM   = 0xA8,   // BS/HS
  TC_WRITE_RX_MODULATION_EEPROM  = 0xA9,   // BS/HS

  TC_WRITE_ENROLL_DATA           = 0xAA,   // HS
  TC_PP_SW_VERSION_VIA_FP        = 0xAB,   
  TC_FP_DSP_SW_VERSION           = 0xAC,
  TC_FP_POWER_SET                = 0xAD,
  TC_SERIALNO_READ               = 0xAE,
  TC_SERIALNO_WRITE              = 0xAF,

  TC_PHB_STORE_REQ = 0xB0, //HS
  TC_PHB_STORE_CFM = 0xB1,  //HS
  TC_PHB_CLR_REQ = 0xB2,  //HS
  TC_PHB_CLR_CFM = 0xB3,  //HS

  TC_SET_DSP_AUTOVOL_ON_OFF      = 0xBE,

  TC_TAM_TEST_CMD = 0xBF, // BS



  TC_MEMORY_READ = 0xC0, // HS/BS
  TC_MEMORY_WRITE = 0xC1, // HS/BS



  TC_PP_AUDIO_HS_TEST_RMS           = 0xC2,   // HS
  TC_PP_AUDIO_HS_ENABLE_VREF        = 0xC3,   // HS
  TC_PP_AUDIO_HS_ENABLE_VREF_HS     = 0xC4,   // HS
  TC_MMI_TEST                       = 0xC5,

  TC_SET_BATTERY_CAPACITY           = 0xC6,

  TC_REMOTE_TEST_CMD                = 0xC7, // was 0xC6... duplicate with TC_SET_BATTERY_CAPACITY //LVJ281105

  TC_SET_CONTRAST_VALUE             = 0xC8,   // HS

  TC_HANDSFREE_NOISE                = 0xC9,   // HS / BS

  TC_GET_TEMPERATURE_ADC            = 0xCA,

  TC_LAST_GLOBAL                    = 0xD0    // Local test command is defined in config\test.h



} ENUM8(TestCommandFunctionType);


/****************************************************************************
*                              Macro definitions                             
****************************************************************************/
#define EEDEFAULT_NORMAL   0x00
#define EEDEFAULT_FORCED   0x01
#define EEDEFAULT_FF_FILL  0x02
#define EEDEFAULT_PHB      0x03
#define EEDEFAULT_FACTORY  0x04

// Can't send more than 8 byte with current protocol
#define PROD_TEST_DATA_MAX_CHUNK 8
/***********************************************************************\
  TEST_CMD_req function parameters
\***********************************************************************/

#define TESTCMD_ENTER_TESTMODE          0x01
//#define TESTCMD_EXIT_TESTMODE           0x02 only handset
#define TESTCMD_SET_COMPERATOR          0x03
#define TESTCMD_WARMSTART               0x04
#define TESTCMD_FREQUNCY_SHIFT          0x05
#define TESTCMD_CONT_RX_QUAD_TRACK      0x06
#define TESTCMD_D2_BER_TEST             0x07
#define TESTCMD_RF_CHANNEL_SHIFT        0x09
#define TESTCMD_ENTER_NATIVE_TESTMODE   0x0A
#define TESTCMD_STARTLOGRXFRAME         0x99


 
/*================================== TYPES ===================================*/

typedef struct {
                 uint8 TaskID;
                 uint8 EEmessageID;
                 uint8 NoOfBytes;
                 uint16 EEaddress;
               }EEPROMType;

typedef struct {
                 PrimitiveType Primitive;
                 EEPROMType EEprom;
               }EEwriteReqType;

typedef struct {
           PrimitiveType Primitive;
           EEPROMType EEprom;
           uint8 EEbuffer[1];
        }  EEwriteReqBufferType;



typedef struct {
                 PrimitiveType Primitive;
                 EEPROMType EEprom;
               }EEreadReqType;

typedef struct {
                 PrimitiveType Primitive;
                 uint8 EEmessageID;
                 uint8 NoOfBytes;
               }EEdataCfmType;

typedef struct {
	   PrimitiveType Primitive;
           uint8 EEmessageID;
           uint8 NoOfBytes;
           uint8 EEbuffer[1];
        }  EEdataCfmBufferType;


typedef struct {
  PrimitiveType Primitive;
  uint8         Adjustment;
  uint8         EEMessageID;
  uint8         PhbSize;
  uint8         ClipSize;
} EEdataDefaultType;

typedef struct 
{
  PrimitiveType Primitive;
  uint8 Function;
} TestCmdReqType;

typedef struct
{
  PrimitiveType Primitive;
  uint8 Function;
  uint8 Parm[10];
} _TestCmdReqType;

typedef struct
{
  PrimitiveType Primitive;
  uint8 Function;
  uint8 Data[1];
} TestCmdConfType;

typedef struct
{
  PrimitiveType Primitive;
  uint8 Function;
  uint8 Length;
  uint8 DataOffset;
  uint8 Data[1];
} TestCmdProdDataType;

typedef struct
{
  PrimitiveType Primitive;
  uint8 Function;
  union
  {
    uint8 lAdressArr[4];
    uint32 lAdress;
  } AddressField;
  uint8 bNumberOfBytes;      
} TestCmdMemoryReadType;

typedef struct
{
  PrimitiveType Primitive;
  uint8 Function;
  union
  {
    uint8 lAdressArr[4];
    uint32 lAdress;
  } AddressField;
  uint8 bNumberOfBytes;      
  uint8 Data[1];         
} TestCmdMemoryWriteType;


/*============================= EXTERN VARIABLES =============================*/
extern const uint8  ReleaseLabel[];
extern const uint16 VersionHexFormat;
extern const uint8  VersionStrFormat[];
extern const uint8  ProgrammerId[];
extern const uint8  LinkDate[5];
/*================================ PROTOTYPES ================================*/
#ifdef PCCOMPILE
  extern uint8 TestMode;
  #ifdef _PP_
    extern uint8 TestCarrier;
  #endif
#else
  #if __IAR_SYSTEMS_ICC__ >= 5
    #pragma dataseg=NO_RESET
  #endif
  extern uint8 TestMode;
  extern uint8 NativeTestMode;
  extern uint8 NativeTestCarrier;
  extern uint8 NativeTestAddParam0;
  extern uint8 NativeTestAddParam1;
  extern uint8 NativeTestAddParam2;
  extern uint8 NativeTestAddParam3;
  extern uint8 alwaysEnableSequenceStage;
  #ifdef _PP_
    extern uint8 TestCarrier;
  #endif
  #if __IAR_SYSTEMS_ICC__ >= 5
    #pragma dataseg=default
  #endif
#endif


#endif
/*=================================== END ====================================*/
