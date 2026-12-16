/****************************************************************************
*  Program/file: DECT.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: TNT
*
*  MODULE: DECT general
*  CONTROLLING DOCUMENT: ETS 300 175-3, ETS 300 175-4, ETS 300 175-5, ETS 300 444
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Type definition of all DECT general types
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JJM  $
$Date:   Jan 30 2003 09:48:48  $
$Revision:   1.37  $
$Modtime:   Jan 30 2003 09:48:36  $

*/

#ifndef __DECT_H
#define __DECT_H

/****************************************************************************
*                               Include files
****************************************************************************/
#include "driver/dect_src/iinfoele.h"

#include <stddef.h>
/****************************************************************************
*                              Macro definitions
****************************************************************************/

// DECT defines
#define NUMBER_OF_DECT_SLOT_PAIRS  12
#define NUMBER_OF_RF_CARRIERS      10

#define NUMBER_OF_DECT_SLOTS       24
#define NUMBER_OF_DECT_RX_SLOTS    12
#define NUMBER_OF_DECT_TX_SLOTS    12



/****************** LCE ******************/
#define LCE_TRANS_VALUE_NOT_USED       0xFF
#define LCE_TRANSACTION_VALUE_INVALID  0xFF

#define LCE_TRANS_FLAG_SET             0x80
#define LCE_TRANS_FLAG_CLEAR           0x00
#define LCE_HEADER_W_SET               0x08
#define LCE_HEADER_W_RESET             0x00
#define LCE_INSTANCE_NOT_USED          0xFF
#define LCE_NO_REQUIRED_CONN_LESS_CC   0xFF

#define LCE_TRANS_VALUE_MASK           0x70
#define LCE_TRANS_FLAG_VALUE_MASK      0xF0
#define LCE_PROTOCOL_DISC_MASK         0x0F
#define LCE_TRANS_FLAG_MASK            0x80

#define LCE_LINK_STILL_REQUIRED        TRUE
#define LCE_LINK_NOT_REQUIRED          FALSE

typedef enum
{
   NOT_CONNECTIONLESS_CC_IND = 0x00,
   CONNECTIONLESS_CC_IND     = 0x01
} IndConnlessCcType;

/****************** DLC ******************/

// LC
#define NO_OF_LLN_NUMBERS 8
#define NO_OF_CLASS_B_LLN_NUMBERS 5

#define NO_LAPC_DLEI_ASSIGNED     0xFF
#define RELEASE_LAPC_DLEI         0x80

#define LAPC_SUSPEND_RESUME_FLAG  0x80

#define NO_OF_MAC_SETUP_ATTEMPTS 3

#define DLC_N251 3

#define C_PLANE_LIMIT 10
#define SIZE_OF_CRC_FIELD 2
#define SIZE_OF_HEADER_FIELD 3
#define MAX_SIZE_OF_FILL_FIELD 7
#define DLC_FILL_PATTERN 0xF0


#define MAX_NO_OF_INFORMATION_BYTES 63

#define RX_BUFFER_SIZE 96

#define SIZE_OF_ENCRYPTIONKEY 8

#define MCEI_UNUSED    0xFF
#define LC_DLEI_UNUSED 0xFF


// LAPC
#define DLC_DLEI_UNUSED 0xFF
#define DLC_DLEI_USED   0x00

#ifdef TNT_TIMER_DEBUG
   #define DLC_00_TIMER_VALUE     2*T1_SEC  * 100
   #define DLC_01_TIMER_VALUE     2*T1_SEC  * 100
   #define DLC_02_TIMER_VALUE     2*T1_SEC  * 100
   #define DLC_03_TIMER_VALUE     2*T1_SEC  * 100
   #define DLC_04_CF_TIMER_VALUE  1*T1_SEC  * 100
   #define DLC_04_CS_TIMER_VALUE  2*T1_SEC  * 100
   #define DLC05_TIMER_VALUE      10*T1_SEC * 100
   #define DLC06_TIMER_VALUE      4*T1_SEC  * 100
   #define DLC_07_TIMER_VALUE     2*T1_SEC  * 100
   #define DLU_02_TIMER_VALUE     5*T1_SEC  * 100
#else
   #define DLC_00_TIMER_VALUE          2*T1_SEC
   #define DLC_01_TIMER_VALUE          2*T1_SEC
   #define DLC_02_TIMER_VALUE          2*T1_SEC
   #define DLC_03_TIMER_VALUE          2*T1_SEC
   #define DLC_04_CF_TIMER_VALUE       1*T1_SEC
   #define DLC_04_CS_TIMER_VALUE       2*T1_SEC
   #define DLC05_TIMER_VALUE           10*T1_SEC
   #define DLC06_TIMER_VALUE           4*T1_SEC
   #define DLC_07_TIMER_VALUE          2*T1_SEC
   #define DLC_CSCF_SWITCH_TIMER_VALUE 5*T1_SEC
   #define DLU_02_TIMER_VALUE          5*T1_SEC
#endif

#define DLC_N250              3

#define NO_OF_LLN_NUMBERS 8
#define NO_OF_CLASS_B_LLN_NUMBERS 5

#define MIN_CLASS_B_LLN 2
#define MAX_CLASS_B_LLN 6

#define NO_MORE_LLN  0xFF
#define LLN_NOT_USED 0xFF

#define ACCEPTED     TRUE
#define NOT_ACCEPTED FALSE

// Bits in LapcFlags
#define TIMER_RECOVERY        0x80
#define PEER_BUSY             0x40
#define OWN_BUSY              0x20
#define POLL_FINAL_BIT        0x10
#define REJECT_EXCEPTION      0x08
#define C_ROUTER_SUSPEND_FLAG 0x04
#define RELEASE_ABNORMAL_FLAG 0x04
#define LCE_SUSPEND_FLAG      0x02
#define WAITING_ON_RESPONS    0x01

#define DLC_MORE_BIT      0x02
#define DLC_CR_BIT        0x02
#define DLC_RES_BIT       0x01
#define DLC_N_BIT         0x01

#define NLF_BIT_SET       0x80
#define NLF_BIT_CLEAR     0x00

#define P_BIT             0x10
#define F_BIT             0x10
#define P_BIT_CLEAR       0x00
#define F_BIT_CLEAR       0x00

#define RES_BIT           0x01

#define CLASS_A_LLN            1
#define CLASS_U_LLN            0
#define CLASS_B_LLN_UNASSIGNED 7

#define CF_LENGTH_LEVEL 8

/****************** IIP ******************/
#define MAX_IIP_IWU_TO_IWU_LENGTH      255
#define MAX_IIP_IWU_TO_IWU_ISDN_LENGTH 254 // ISDN sends data from byte 4 of the IE

/****************** ARC ******************/
#define ARC_CLASS_A 0x00
#define ARC_CLASS_B 0x10
#define ARC_CLASS_C 0x20
#define ARC_CLASS_D 0x30
#define ARC_CLASS_E 0x40
#define ARC_CLASS_F 0x50
#define ARC_CLASS_G 0x60
#define ARC_CLASS_H 0x70

#define ARC_CLASS_MASK 0x70

/****************** SubscriberData ******************/
#define DB_SUBSCRIBER_NOT_FOUND 0xFF
#define DB_SUBSCRIBER_NOT_USED  0xFF
#define DB_CONNECTION_NOT_USED  FALSE
#define DB_CONNECTION_USED      TRUE
#define DB_NO_MORE_CONNECTION   0xFF
#define DB_CONNECTION_NOT_FOUND 0xFF

// Definition for status byte
#define UAK_PRESENT            0x01
#define UAK_CONFIRMED          0x02
#define IPUI_AND_PARK_ASSIGNED 0x04
#define AC_PRESENT             0x08

// Values for TPUI status
#define TPUI_NOT_PRESENT 0x00
#define TPUI_UNCONFIRMED 0x01
#define TPUI_CONFIRMED   0x02

// PP values for TPUI/GROUP TPUI status
//#define DETACHED        0x00
#define ATTACHED               0x01
#define GROUP_TPUI_ASSIGNED    0x04
#define CIPHER_KEY_PRESENT     0x10

// FP values for TPUI/GROUP TPUI status
#define TPUI_BITS              0x03
// Group TPUI bits
#define GROUP_TPUI_UNCONFIRMED 0x04
#define GROUP_TPUI_CONFIRMED   0x08
#define GROUP_TPUI_BITS        0x0C

// DECT data types defines
#define SERVICE_CLASS_LEN  1
#define ZAP_LEN            1
#define LAL_LEN            1
#define DCK_LEN            8
#define AK_LEN            16
#define UAK_LEN           16
#define AC_LEN             4
#define UPI_LEN       AC_LEN

// Persistent data
#define MAX_ARI_LEN       5  //  Max. 36 bits (all types)
#define MAX_ARI_RPN_LEN   5  //  Max. 40 bits (all types)
#define MAX_PARK_LEN      5  //  Max. 36 bits (all types)
#define MAX_IPUI_LEN      13 //  Max. 100 bits (type N, R, S, O, P, Q, T, U)
#define IPEI_LEN           5  //  Always 36 bits
#define RFPI_LEN           5  //
#define TPUI_LEN           3  //
//#define MAX_UAK_OCTETS       16 //  Always 128 bits
#define MAX_PMID_LEN      3  //  Pmid
#define MAX_PMID_FLAG     1
#define PMID_LEN_NO_FLAG (MAX_PMID_LEN - MAX_PMID_FLAG)
//#define MAX_AC_OCTETS        4  //  AC

// Temporary data
#define MAX_TPUI_LEN       3  //  Tpui
#define MAX_TPUI_HEADER    1
#define TPUI_LEN_NO_HEADER (MAX_TPUI_LEN - MAX_TPUI_HEADER)
//#define MAX_DCK_OCTETS       8

#define IPEI_BIT_LENGTH  40
#define TPUI_BIT_LENGTH  20

// Byte positions in capability array
#define FP_CAP_BIT_A12_A15 0
#define FP_CAP_BIT_A16_A23 1
#define FP_CAP_BIT_A24_A31 2
#define FP_CAP_BIT_A32_A39 3
#define FP_CAP_BIT_A40_A47 4

// capabilities: FP_CAP_BIT_A12_A15 (byte 0)
#define FP_CAP_EXTENDED_RF_INFO                0x08
#define FP_CAP_a15_DOUBLE_DUPLEX_BEARER_CONN   0x04
#define FP_CAP_a15_RESERVE                     0x02
#define FP_CAP_a15_DOUBLE_SLOT                 0x01

// capabilities: FP_CAP_BIT_A16_A23 (byte 1)
#define FP_CAP_HALF_SLOT                       0x80
#define FP_CAP_FULL_SLOT                       0x40
#define FP_CAP_FREQUENCY_CONTROL               0x20
#define FP_CAP_PAGE_REPETITION                 0x10
#define FP_CAP_CO_SETUP_ON_DUMMY_ALLOW         0x08
#define FP_CAP_CL_UPLINK                       0x04
#define FP_CAP_CL_DOWNLINK                     0x02
#define FP_CAP_BASIC_A_FIELD_SETUP             0x01

// capabilities: FP_CAP_BIT_A24_A31 (byte 2)
#define FP_CAP_AVANCED_A_FIELD_SETUP           0x80
#define FP_CAP_B_FIELD_SETUP                   0x40
#define FP_CAP_CF_MESSAGES                     0x20
#define FP_CAP_IN_MIN_DELAY                    0x10
#define FP_CAP_IN_NORMAL_DELAY                 0x08
#define FP_CAP_IP_ERROR_DETECTION              0x04
#define FP_CAP_IP_ERROR_CORRECTION             0x02
#define FP_CAP_MULTIBEARER_CONN                0x01

// Higher layer capabilities
// capabilities: FP_CAP_BIT_A32_A39 (byte 3)
#define FP_CAP_ADPCM_G721_VOICE_SERVICE        0x80
#define FP_CAP_GAP_BASIC_SERVICE               0x40
#define FP_CAP_NON_VOICE_CIRC_SWITCH_SERVICE   0x20
#define FP_CAP_NON_VOICE_PACKET_SWITCH_SERVICE 0x10
#define FP_CAP_STANDARD_AUTH_REQUIRED          0x08
#define FP_CAP_STANDARD_CIPHERING_SUPPORTED    0x04
#define FP_CAP_LOCATION_REGISTRATION_SUPPORTED 0x02
#define FP_CAP_SIM_SERVICES_AVAILABLE          0x01

// capabilities: FP_CAP_BIT_A40_A47 (byte 4)
#define FP_CAP_NON_STATIC_FP                   0x80
#define FP_CAP_CISS_SERVICE_AVAILABLE          0x40
#define FP_CAP_CLMS_SERVICE_AVAILABLE          0x20
#define FP_CAP_COMS_SERVICE_AVAILABLE          0x10
#define FP_CAP_ACCESS_RIGHT_REQ_SUPPORTED      0x08
#define FP_CAP_EXTERNEL_HANDOVER_SUPPORTED     0x04
#define FP_CAP_CONNECTION_HANDOVER_SUPPORTED   0x02
#define FP_CAP_RESERVED                        0x01

#define LOCATION_REGISTRATION_SUPPORTED        0x02
#define ACCESS_RIGHTS_REQUESTS_SUPPORTED       0x08

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/

/*************** Dect characters ***************/

typedef enum
{
   DC8_NULL,            DC8_NOTDEF_1,        DC8_HOME,            DC8_END,             /*   0..3   */
   DC8_NOTDEF_4,        DC8_DIAL_PAUSE,      DC8_TAB_FORWARD,     DC8_TAB_BACKWARD,    /*   4..7   */
   DC8_BACKWARD,        DC8_FORWARD,         DC8_DOWN,            DC8_UP,              /*   8..11  */
   DC8_CLEAR_DISPLAY,   DC8_CR,              DC8_FLASH_OFF,       DC8_FLASH_ON,        /*  12..15  */
   DC8_NOTDEF_10,       DC8_XON,             DC8_PULSE,           DC8_XOFF,            /*  16..19  */
   DC8_DTMF_FINITE,     DC8_REG_RECALL,      DC8_DTMF_INFINITE,   DC8_INTERNAL_CALL,   /*  20..23  */
   DC8_SERVICE,         DC8_CLEAR_EOD,       DC8_CLEAR_EOL,       DC8_ESC,             /*  24..27  */
   DC8_NOTDEF_1C,       DC8_NOTDEF_1D,       DC8_NOTDEF_1E,       DC8_NOTDEF_1F,       /*  28..31  */
   IA5_SPACE,           IA5_EXCLAMATION,     IA5_QUOTATION,       IA5_NUMBER,          /*  32..35  */
   IA5_DOLLAR,          IA5_PERCENT,         IA5_AMPERSAND,       IA5_APOSTROPHE,      /*  36..39  */
   IA5_L_PARENTESIS,    IA5_R_PARENTESIS,    IA5_ASTERISK,        IA5_PLUS_SIGN,       /*  40..43  */
   IA5_COMMA,           IA5_HYPHEN,          IA5_FULL_STOP,       IA5_SOLIDUS,         /*  44..47  */
   IA5_DIGIT_0,         IA5_DIGIT_1,         IA5_DIGIT_2,         IA5_DIGIT_3,         /*  48..51  */
   IA5_DIGIT_4,         IA5_DIGIT_5,         IA5_DIGIT_6,         IA5_DIGIT_7,         /*  52..55  */
   IA5_DIGIT_8,         IA5_DIGIT_9,         IA5_COLON,           IA5_SEMICOLON,       /*  56..59  */
   IA5_LESS_THAN,       IA5_EQUAL,           IA5_GREATER_THAN,    IA5_QUESTION_MARK,   /*  60..63  */
   IA5_AT,              IA5_LETTER_A,        IA5_LETTER_B,        IA5_LETTER_C,        /*  64..67  */
   IA5_LETTER_D,        IA5_LETTER_E,        IA5_LETTER_F,        IA5_LETTER_G,        /*  68..71  */
   IA5_LETTER_H,        IA5_LETTER_I,        IA5_LETTER_J,        IA5_LETTER_K,        /*  72..75  */
   IA5_LETTER_L,        IA5_LETTER_M,        IA5_LETTER_N,        IA5_LETTER_O,        /*  76..79  */
   IA5_LETTER_P,        IA5_LETTER_Q,        IA5_LETTER_R,        IA5_LETTER_S,        /*  80..83  */
   IA5_LETTER_T,        IA5_LETTER_U,        IA5_LETTER_V,        IA5_LETTER_W,        /*  84..87  */
   IA5_LETTER_X,        IA5_LETTER_Y,        IA5_LETTER_Z,        IA5_L_SQUAREBRACKET, /*  88..91  */
   IA5_REV_SOLIDUS,     IA5_R_SQUAREBRACKET, IA5_FLEX_ACCENT,     IA5_UNDERLINE,       /*  92..95  */
   IA5_GRAVE_ACCENT,    IA5_LETTER_a,        IA5_LETTER_b,        IA5_LETTER_c,        /*  96..99  */
   IA5_LETTER_d,        IA5_LETTER_e,        IA5_LETTER_f,        IA5_LETTER_g,        /* 100..103 */
   IA5_LETTER_h,        IA5_LETTER_i,        IA5_LETTER_j,        IA5_LETTER_k,        /* 104..107 */
   IA5_LETTER_l,        IA5_LETTER_m,        IA5_LETTER_n,        IA5_LETTER_o,        /* 108..111 */
   IA5_LETTER_p,        IA5_LETTER_q,        IA5_LETTER_r,        IA5_LETTER_s,        /* 112..115 */
   IA5_LETTER_t,        IA5_LETTER_u,        IA5_LETTER_v,        IA5_LETTER_w,        /* 116..119 */
   IA5_LETTER_x,        IA5_LETTER_y,        IA5_LETTER_z,        IA5_L_CURLYBRACKET,  /* 120..123 */
   IA5_VERTICAL_LINE,   IA5_R_CURLYBRACKET,  IA5_TILDE,           IA5_DELETE           /* 124..127 */
} ENUM8(eIeDect8BitChars); /* Section D.2 & ITU T.50 table 5. */

/* DECT 8 bit char values used in phone numbers:
   IA5_DIGIT_0..IA5_DIGIT_9   : Digit 0..9.
   IA5_LETTER_A..IA5_LETTER_D : Digit A..D.
   IA5_NUMBER                 : Digit #.
   IA5_ASTERISK               : Digit *.
   DC8_DIAL_PAUSE             : Dialling pause (detect dialtone or specific time).
   DC8_PULSE                  : Goto pulse.
   DC8_DTMF_FINITE            : Goto DTMF, timed length.
   DC8_DTMF_INFINITE          : Goto DTMF, infinite.
   DC8_REG_RECALL             : Register Recall.
*/

typedef enum
{
   DC4_ZERO,        /* 0x00 */
   DC4_ONE,         /* 0x01 */
   DC4_TWO,         /* 0x02 */
   DC4_THREE,       /* 0x03 */
   DC4_FOUR,        /* 0x04 */
   DC4_FIVE,        /* 0x05 */
   DC4_SIX,         /* 0x06 */
   DC4_SEVEN,       /* 0x07 */
   DC4_EIGTH,       /* 0x08 */
   DC4_NINE,        /* 0x09 */
   DC4_REG_RECALL,  /* 0x0A RTX defined */
   DC4_SPACE,       /* 0x0B */
   DC4_STAR,        /* 0x0C RTX defined */
   DC4_HATCH,       /* 0x0D RTX defined */
   DC4_DTMF,        /* 0x0E RTX defined */
   DC4_NULL         /* 0x0F RTX defined */
} ENUM8(eIeDect4BitChars); /* Section D.3 */


/*************** Broadcast ***************/

typedef enum
{
   RP_ALERTING_ON_PATTERN0         = 0x00, // RP_ is for Ring Pattern in B-format msg.
   RP_ALERTING_ON_PATTERN1         = 0x10,
   RP_ALERTING_ON_PATTERN2         = 0x20,
   RP_ALERTING_ON_PATTERN3         = 0x30,
   RP_ALERTING_ON_PATTERN4         = 0x40,
   RP_ALERTING_ON_PATTERN5         = 0x50,
   RP_ALERTING_ON_PATTERN6         = 0x60,
   RP_ALERTING_ON_PATTERN7         = 0x70,
   RP_ALERTING_ON_CONTINUOUS       = 0x80,
   RP_INCOMING_CALL_RELEASED_BY_FP = 0xA0,
   RP_INCOMING_CALL_ANSWERED       = 0xB0,
   RP_ALERTING_OFF                 = 0xF0
} BroadcastRingPattern;


/****************** LCE ******************/
typedef enum
{
   LCE_TRANSACTION,
   CC_TRANSACTION,
   CISS_TRANSACTION,
   MM_TRANSACTION,
   CLMS_TRANSACTION,
   PR_TRANSACTION,
   COMS_TRANSACTION,
   NO_OF_TRANSACTION_TYPE = 0x07,
   UNKNOWN_TRANSACTION    = 0xFF
} TransactionType;

typedef enum
{
   LCE_NO_RELEASE_UPLINK = FALSE,
   LCE_RELEASE_UPLINK    = TRUE
} ReleaseUplinkType;

typedef enum
{
   LCE_TRANS_VALUE_0,
   LCE_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} LceTransValueType;

typedef enum
{
   CC_TRANS_VALUE_0,
   CC_TRANS_VALUE_1,
   CC_TRANS_VALUE_2,
   CC_TRANS_VALUE_3,
   CC_TRANS_VALUE_4,
   CC_TRANS_VALUE_5,
   CC_TRANS_VALUE_6, // used for connectionless CC
   CC_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} CcTransValueType;

typedef enum
{
   CISS_TRANS_VALUE_0,
   CISS_TRANS_VALUE_1,
   CISS_TRANS_VALUE_2,
   CISS_TRANS_VALUE_3,
   CISS_TRANS_VALUE_4,
   CISS_TRANS_VALUE_5,
   CISS_TRANS_VALUE_6,
   CISS_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} CissTransValueType;

typedef enum
{
   MM_TRANS_VALUE_0,
   MM_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} MmTransValueType;

typedef enum
{
   CLMS_TRANS_VALUE_0,
   CLMS_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} ClmsTransValueType;

typedef enum
{
   COMS_TRANS_VALUE_0,
   COMS_TRANS_VALUE_1,
   COMS_TRANS_VALUE_2,
   COMS_TRANS_VALUE_3,
   COMS_TRANS_VALUE_4,
   COMS_TRANS_VALUE_5,
   COMS_TRANS_VALUE_6,
   COMS_TRANS_VALUE_INVALID = LCE_TRANSACTION_VALUE_INVALID
} ComsTransValueType;

/******************************* FP *********************************/
typedef enum
{
   U_PLAN_SERV_NONE           = 0x00,
   U_PLAN_SERV_UNKNOWN_RING   = 0x01,
   U_PLAN_SERV_ESCAPE         = 0x02,
   U_PLAN_SERV_UNKNOWN        = 0x03,
   U_PLAN_SERV_In_MIN_DELAY   = 0x04,
   U_PLAN_SERV_In_NORM_DELAY  = 0x05,
   U_PLAN_SERV_Ip_ERR_DETECT  = 0x06,
   U_PLAN_SERV_Ip_ERR_CORRECT = 0x07
} LceUPlanServiceType;

typedef enum
{
   // W = 0
   U_PLAN_SERV_NONE_W0           = 0x00,
   U_PLAN_SERV_UNKNOWN_RING_W0   = 0x01,
   U_PLAN_SERV_ESCAPE_W0         = 0x02,
   U_PLAN_SERV_UNKNOWN_W0        = 0x03,
   U_PLAN_SERV_In_MIN_DELAY_W0   = 0x04,
   U_PLAN_SERV_In_NORM_DELAY_W0  = 0x05,
   U_PLAN_SERV_Ip_ERR_DETECT_W0  = 0x06,
   U_PLAN_SERV_Ip_ERR_CORRECT_W0 = 0x07,

   // W = 1
   U_PLAN_SERV_NONE_W1           = 0x08,
   U_PLAN_SERV_UNKNOWN_RING_W1   = 0x09,
   U_PLAN_SERV_ESCAPE_W1         = 0x0A,
   U_PLAN_SERV_UNKNOWN_W1        = 0x0B,
   U_PLAN_SERV_In_MIN_DELAY_W1   = 0x0C,
   U_PLAN_SERV_In_NORM_DELAY_W1  = 0x0D,
   U_PLAN_SERV_Ip_ERR_DETECT_W1  = 0x0E,
   U_PLAN_SERV_Ip_ERR_CORRECT_W1 = 0x0F
} LceHeaderType;

typedef enum
{
   PROT_DIS_LCE  = 0x00,
   PROT_DIS_CC   = 0x03,
   PROT_DIS_CISS = 0x04,
   PROT_DIS_MM   = 0x05,
   PROT_DIS_CLMS = 0x06,
   PROT_DIS_COMS = 0x07,

   PROT_DIS_PR   = 0x08 // LUCY proprietary prototol discriminator
} LceProtocolDiscType;


/****************** MAC ******************/
// Use the same values as in table 34 in 7.2.5.3.8 in EN 300 175-3 V1.4.1
typedef enum
{
   ServiceType_In_MINIMUM_DELAY = 0x00,
   ServiceType_In_NORMAL_DELAY = 0x01,
   ServiceType_Ip_ERROR_DETECTION = 0x02,
   ServiceType_Ip_ERROR_CORRECTION = 0x03,
   ServiceType_UNKNOWN = 0x04,
   ServiceType_C_CHANNEL_ONLY = 0x05
} ServiceTypeDef;

typedef enum
{
   LifeTimeType_UNLIMITED,
   LifeTimeType_1,
   LifeTimeType_2,
   LifeTimeType_3,
   LifeTimeType_4,
   LifeTimeType_5,
   LifeTimeType_6,
   LifeTimeType_7,
   LifeTimeType_7_UNDEFINED
} LifeTimeType;

typedef enum
{
   ConnectionType_BASIC,
   ConnectionType_ADVANCED
} ConnectionTypeDef;

// Use the same values as in table 33 in 7.2.5.3.8 in EN 300 175-3 V1.4.1
typedef enum
{
   up_down_sm_ss_ASYMMETRIC_UPLINK_CONNECTION = 0x00,
   up_down_sm_ss_ASYMMETRIC_DOWNLINK_CONNECTION = 0x01,
   up_down_sm_ss_SYMMETRIC_MULTIBEARER_CONNECTION = 0x02,
   up_down_sm_ss_SYMMETRIC_SINGLEBEARER_CONNECTION = 0x03
} up_down_sm_ss_Type;

typedef enum
{
   switching_type_FULL_TO_DOUBLE,
   switching_type_DOUBLE_TO_FULL,
   switching_type_FULL_TO_FULL,
   switching_type_FULL_TO_HALF,
   switching_type_HALF_TO_FULL,
   switching_type_BASIC_TO_ADVANCED,
   switching_type_NONE
} SwitchingType;

// Use the same values as in table 35 in 7.2.5.3.8 in EN 300 175-3 V1.4.1
typedef enum
{
   slottype_FULL = 0x00,
   slottype_HALF = 0x01,
   slottype_DOUBLE = 0x02
} SlotTypeDef;

typedef enum
{
   resulttype_REJECT = FALSE,
   resulttype_ACCEPT = TRUE
} MacModResultType;

typedef enum
{
   datachanneltype_Gf,
   datachanneltype_Cs,
   datachanneltype_Cf,
   datachanneltype_In,
   datachanneltype_Ip,
   datachanneltype_UNKNOWN
} DataChannelTypeDef;

typedef enum
{
   encryption_GO_CLEAR,
   encryption_GO_CRYPTED
} Encryption_flagType;

// Definitions for C-plane switching.
typedef enum
{
   cplane_switching_CS_TO_CF,
   cplane_switching_CF_TO_CS,
   cplane_switching_CS_TO_CS
} C_PlaneSwitchingType;

typedef enum
{
   cplane_resulttype_ACCEPT,
   cplane_resulttype_REJECT
} MacC_PlaneSwitchingResultType;

/****************** DLC ******************/
typedef enum
{
   ISDN_D_CHANNEL,
   ISDN_B1_CHANNEL,
   ISDN_B2_CHANNEL
} IsdnChannelType;

typedef enum
{
   LU_1  = 0x01,
   LU_2  = 0x02,
   LU_3  = 0x03,
   LU_4  = 0x04,
   LU_5  = 0x05,
   LU_6  = 0x06,
   LU_7  = 0x07,
   LU_8  = 0x08,
   LU_9  = 0x09,
   LU_10 = 0x0A
} LUChannelType;

typedef enum
{
   DLC_CLASS_A_WINDOW_SIZE = 1,
   DLC_CLASS_B_WINDOW_SIZE = 3
} WindowSizeType;

typedef enum
{
   I_COMMAND,
   RR_COMMAND,
   RR_RESPONSE,
   RNR_COMMAND,
   RNR_RESPONSE,
   REJ_COMMAND,
   REJ_RESPONSE,
   SABM_COMMAND,
   DM_RESPONSE,
   UI_COMMAND,
   DISC_COMMAND,
   UA_RESPONSE,
   ERROR_IN_FRAME
} FrameHeader;

typedef enum
{
   I_FRAME       = 0x00,
   RR_FRAME      = 0x01,
   RNR_FRAME     = 0x05,
   REJ_FRAME     = 0x09,
   SABM_FRAME    = 0x2F,
   DM_FRAME      = 0x0F,
   UI_FRAME      = 0x03,
   DISC_FRAME    = 0x43,
   UA_FRAME      = 0x63
} FrameCoding;

typedef enum
{
  C_ROUTER_SUSPEND_MODE_ACK,
  C_ROUTER_SUSPEND_MODE_UNACK
} CRouterSuspendModeType;

typedef enum
{
   RELEASE_MODE_NO_RELEASE,
   RELEASE_MODE_NORMAL,
   RELEASE_MODE_ABNORMAL
} ReleaseModeType;

typedef enum
{
   LAPC_CLASS_IDLE = 0,
   LAPC_CLASS_U    = 1,
   LAPC_CLASS_A    = 2, // also used as modulus value
   LAPC_CLASS_B    = 8  // also used as modulus value
} LapcClassType;

typedef enum
{
   LapcResumeMode_IDLE,
   LapcResumeMode_I_FRAME,
   LapcResumeMode_SABM_FRAME
} LapcResumeModeType;

typedef enum
{
   LapcSuspendMode_ACCEPT,
   LapcSuspendMode_REJECT
} LapcSuspendModeType;


//typedef enum
//{
//   COMMAND = 0x00,
//   RESPONS = 0x02
//} CommandResponsType;

typedef struct
{
   uint8 bAddress;
   uint8 bControl;
   uint8 bLength;
} ___linux_packed___ recDlcFrameHeaderType;

typedef struct
{
   uint8 bAddress;
   uint8 bControl;
   uint8 bLength;
   uint8 bDataArr[1];
} ___linux_packed___ FA_FrameType;

#if 0
typedef enum
{
   IDLE,
   CS_ONLY,
   CF_ONLY,
   CS_AND_CF
} PpCChannelType;
#endif

typedef struct
{
   DataChannelTypeDef CplanChannel;
   uint8              bDataArr[1];
} ___linux_packed___ LapcTxQueueType;

typedef struct
{
   uint8     bC_Channel;
   uint8     bFrameLength;
   uint8     bDataArr[1];
} ___linux_packed___ LcQueueElementType;

typedef enum
{
   LAPC_LOG_ERROR_00, // LapcState_IDLE = 0x00
   LAPC_LOG_ERROR_01,
   LAPC_LOG_ERROR_02,
   LAPC_LOG_ERROR_03,
   LAPC_LOG_ERROR_04,
   LAPC_LOG_ERROR_05,
   LAPC_LOG_ERROR_06,
   LAPC_LOG_ERROR_07,
   LAPC_LOG_ERROR_08,
   LAPC_LOG_ERROR_09,
   LAPC_LOG_ERROR_0A,
   LAPC_LOG_ERROR_0B,
   LAPC_LOG_ERROR_0C,
   LAPC_LOG_ERROR_0D,
   LAPC_LOG_ERROR_0E,
   LAPC_LOG_ERROR_0F,

   LAPC_LOG_ERROR_10, // LapcState_WAITING_ON_C_ROUTER = 0x01
   LAPC_LOG_ERROR_11,
   LAPC_LOG_ERROR_12,
   LAPC_LOG_ERROR_13,
   LAPC_LOG_ERROR_14,
   LAPC_LOG_ERROR_15,
   LAPC_LOG_ERROR_16,
   LAPC_LOG_ERROR_17,
   LAPC_LOG_ERROR_18,
   LAPC_LOG_ERROR_19,
   LAPC_LOG_ERROR_1A,
   LAPC_LOG_ERROR_1B,
   LAPC_LOG_ERROR_1C,
   LAPC_LOG_ERROR_1D,
   LAPC_LOG_ERROR_1E,
   LAPC_LOG_ERROR_1F,

   LAPC_LOG_ERROR_20, // LapcState_ESTABLISH_PENDING = 0x02
   LAPC_LOG_ERROR_21,
   LAPC_LOG_ERROR_22,
   LAPC_LOG_ERROR_23,
   LAPC_LOG_ERROR_24,
   LAPC_LOG_ERROR_25,
   LAPC_LOG_ERROR_26,
   LAPC_LOG_ERROR_27,
   LAPC_LOG_ERROR_28,
   LAPC_LOG_ERROR_29,
   LAPC_LOG_ERROR_2A,
   LAPC_LOG_ERROR_2B,
   LAPC_LOG_ERROR_2C,
   LAPC_LOG_ERROR_2D,
   LAPC_LOG_ERROR_2E,
   LAPC_LOG_ERROR_2F,

   LAPC_LOG_ERROR_30, // LapcState_LINK_ESTABLISHED = 0x03
   LAPC_LOG_ERROR_31,
   LAPC_LOG_ERROR_32,
   LAPC_LOG_ERROR_33,
   LAPC_LOG_ERROR_34,
   LAPC_LOG_ERROR_35,
   LAPC_LOG_ERROR_36,
   LAPC_LOG_ERROR_37,
   LAPC_LOG_ERROR_38,
   LAPC_LOG_ERROR_39,
   LAPC_LOG_ERROR_3A,
   LAPC_LOG_ERROR_3B,
   LAPC_LOG_ERROR_3C,
   LAPC_LOG_ERROR_3D,
   LAPC_LOG_ERROR_3E,
   LAPC_LOG_ERROR_3F,

   LAPC_LOG_ERROR_40, // LapcState_LINK_REESTABLISHING = 0x04
   LAPC_LOG_ERROR_41,
   LAPC_LOG_ERROR_42,
   LAPC_LOG_ERROR_43,
   LAPC_LOG_ERROR_44,
   LAPC_LOG_ERROR_45,
   LAPC_LOG_ERROR_46,
   LAPC_LOG_ERROR_47,
   LAPC_LOG_ERROR_48,
   LAPC_LOG_ERROR_49,
   LAPC_LOG_ERROR_4A,
   LAPC_LOG_ERROR_4B,
   LAPC_LOG_ERROR_4C,
   LAPC_LOG_ERROR_4D,
   LAPC_LOG_ERROR_4E,
   LAPC_LOG_ERROR_4F,

   LAPC_LOG_ERROR_50, // LapcState_WAIT_PEER_RELEASE = 0x05
   LAPC_LOG_ERROR_51,
   LAPC_LOG_ERROR_52,
   LAPC_LOG_ERROR_53,
   LAPC_LOG_ERROR_54,
   LAPC_LOG_ERROR_55,
   LAPC_LOG_ERROR_56,
   LAPC_LOG_ERROR_57,
   LAPC_LOG_ERROR_58,
   LAPC_LOG_ERROR_59,
   LAPC_LOG_ERROR_5A,
   LAPC_LOG_ERROR_5B,
   LAPC_LOG_ERROR_5C,
   LAPC_LOG_ERROR_5D,
   LAPC_LOG_ERROR_5E,
   LAPC_LOG_ERROR_5F,

   LAPC_LOG_ERROR_60, // LapcState_SUSPEND_PENDING = 0x06
   LAPC_LOG_ERROR_61,
   LAPC_LOG_ERROR_62,
   LAPC_LOG_ERROR_63,
   LAPC_LOG_ERROR_64,
   LAPC_LOG_ERROR_65,
   LAPC_LOG_ERROR_66,
   LAPC_LOG_ERROR_67,
   LAPC_LOG_ERROR_68,
   LAPC_LOG_ERROR_69,
   LAPC_LOG_ERROR_6A,
   LAPC_LOG_ERROR_6B,
   LAPC_LOG_ERROR_6C,
   LAPC_LOG_ERROR_6,
   LAPC_LOG_ERROR_6E,
   LAPC_LOG_ERROR_6F,

   LAPC_LOG_ERROR_70, // LapcState_LINK_SUSPENDED = 0x07
   LAPC_LOG_ERROR_71,
   LAPC_LOG_ERROR_72,
   LAPC_LOG_ERROR_73,
   LAPC_LOG_ERROR_74,
   LAPC_LOG_ERROR_75,
   LAPC_LOG_ERROR_76,
   LAPC_LOG_ERROR_77,
   LAPC_LOG_ERROR_78,
   LAPC_LOG_ERROR_79,
   LAPC_LOG_ERROR_7A,
   LAPC_LOG_ERROR_7B,
   LAPC_LOG_ERROR_7C,
   LAPC_LOG_ERROR_7D,
   LAPC_LOG_ERROR_7E,
   LAPC_LOG_ERROR_7F,

   LAPC_LOG_ERROR_80, // LapcState_RESUME_PENDING = 0x08
   LAPC_LOG_ERROR_81,
   LAPC_LOG_ERROR_82,
   LAPC_LOG_ERROR_83,
   LAPC_LOG_ERROR_84,
   LAPC_LOG_ERROR_85,
   LAPC_LOG_ERROR_86,
   LAPC_LOG_ERROR_87,
   LAPC_LOG_ERROR_88,
   LAPC_LOG_ERROR_89,
   LAPC_LOG_ERROR_8A,
   LAPC_LOG_ERROR_8B,
   LAPC_LOG_ERROR_8C,
   LAPC_LOG_ERROR_8D,
   LAPC_LOG_ERROR_8E,
   LAPC_LOG_ERROR_8F,

   LAPC_LOG_ERROR_90, // LapcState_RESUME_PENDING_WAIT_ON_C_ROUTER = 0x09
   LAPC_LOG_ERROR_91,
   LAPC_LOG_ERROR_92,
   LAPC_LOG_ERROR_93,
   LAPC_LOG_ERROR_94,
   LAPC_LOG_ERROR_95,
   LAPC_LOG_ERROR_96,
   LAPC_LOG_ERROR_97,
   LAPC_LOG_ERROR_98,
   LAPC_LOG_ERROR_99,
   LAPC_LOG_ERROR_9A,
   LAPC_LOG_ERROR_9B,
   LAPC_LOG_ERROR_9C,
   LAPC_LOG_ERROR_9D,
   LAPC_LOG_ERROR_9E,
   LAPC_LOG_ERROR_9F,

   LAPC_LOG_ERROR_A0, // LapcState_RELEASE_PENDING = 0x0A
   LAPC_LOG_ERROR_A1,
   LAPC_LOG_ERROR_A2,
   LAPC_LOG_ERROR_A3,
   LAPC_LOG_ERROR_A4,
   LAPC_LOG_ERROR_A5,
   LAPC_LOG_ERROR_A6,
   LAPC_LOG_ERROR_A7,
   LAPC_LOG_ERROR_A8,
   LAPC_LOG_ERROR_A9,
   LAPC_LOG_ERROR_AA,
   LAPC_LOG_ERROR_AB,
   LAPC_LOG_ERROR_AC,
   LAPC_LOG_ERROR_AD,
   LAPC_LOG_ERROR_AE,
   LAPC_LOG_ERROR_AF,

   LAPC_LOG_ERROR_B0, //
   LAPC_LOG_ERROR_B1,
   LAPC_LOG_ERROR_B2,
   LAPC_LOG_ERROR_B3,
   LAPC_LOG_ERROR_B4,
   LAPC_LOG_ERROR_B5,
   LAPC_LOG_ERROR_B6,
   LAPC_LOG_ERROR_B7,
   LAPC_LOG_ERROR_B8,
   LAPC_LOG_ERROR_B9,
   LAPC_LOG_ERROR_BA,
   LAPC_LOG_ERROR_BB,
   LAPC_LOG_ERROR_BC,
   LAPC_LOG_ERROR_BD,
   LAPC_LOG_ERROR_BE,
   LAPC_LOG_ERROR_BF,

   LAPC_LOG_ERROR_C0, //
   LAPC_LOG_ERROR_C1,
   LAPC_LOG_ERROR_C2,
   LAPC_LOG_ERROR_C3,
   LAPC_LOG_ERROR_C4,
   LAPC_LOG_ERROR_C5,
   LAPC_LOG_ERROR_C6,
   LAPC_LOG_ERROR_C7,
   LAPC_LOG_ERROR_C8,
   LAPC_LOG_ERROR_C9,
   LAPC_LOG_ERROR_CA,
   LAPC_LOG_ERROR_CB,
   LAPC_LOG_ERROR_CC,
   LAPC_LOG_ERROR_CD,
   LAPC_LOG_ERROR_CE,
   LAPC_LOG_ERROR_CF,

   LAPC_LOG_ERROR_D0, //
   LAPC_LOG_ERROR_D1,
   LAPC_LOG_ERROR_D2,
   LAPC_LOG_ERROR_D3,
   LAPC_LOG_ERROR_D4,
   LAPC_LOG_ERROR_D5,
   LAPC_LOG_ERROR_D6,
   LAPC_LOG_ERROR_D7,
   LAPC_LOG_ERROR_D8,
   LAPC_LOG_ERROR_D9,
   LAPC_LOG_ERROR_DA,
   LAPC_LOG_ERROR_DB,
   LAPC_LOG_ERROR_DC,
   LAPC_LOG_ERROR_DD,
   LAPC_LOG_ERROR_DE,
   LAPC_LOG_ERROR_DF,

   LAPC_LOG_ERROR_E0, // sub routines: from here and down
   LAPC_LOG_ERROR_E1,
   LAPC_LOG_ERROR_E2,
   LAPC_LOG_ERROR_E3,
   LAPC_LOG_ERROR_E4,
   LAPC_LOG_ERROR_E5,
   LAPC_LOG_ERROR_E6,
   LAPC_LOG_ERROR_E7,
   LAPC_LOG_ERROR_E8,
   LAPC_LOG_ERROR_E9,
   LAPC_LOG_ERROR_EA,
   LAPC_LOG_ERROR_EB,
   LAPC_LOG_ERROR_EC,
   LAPC_LOG_ERROR_ED, // next free
   LAPC_LOG_ERROR_EE,
   LAPC_LOG_ERROR_EF,

   LAPC_LOG_ERROR_F0,
   LAPC_LOG_ERROR_F1,
   LAPC_LOG_ERROR_F2,
   LAPC_LOG_ERROR_F3,
   LAPC_LOG_ERROR_F4,
   LAPC_LOG_ERROR_F5,
   LAPC_LOG_ERROR_F6,
   LAPC_LOG_ERROR_F7,
   LAPC_LOG_ERROR_F8,
   LAPC_LOG_ERROR_F9,
   LAPC_LOG_ERROR_FA,
   LAPC_LOG_ERROR_FB,
   LAPC_LOG_ERROR_FC,
   LAPC_LOG_ERROR_FD,
   LAPC_LOG_ERROR_FE,
   LAPC_LOG_ERROR_FF
}  LapcLogError;

/****************** NWK ******************/
typedef enum
{
   TF_TRANS_ORIG = 0x00,
   TF_TRANS_DEST = 0x80
} TransactionFlagType;

typedef struct
{
   IeNwkHeaderType IeNwlHead;
   uint8           bData[1];
} ___linux_packed___ recNwkMsgDataType;

/****************** CLMS ******************/
#define CLMS_A_BIT_ADR_SECTION          0x08
#define CLMS_A_BIT_DATA_SECTION         0x00

#define CLMS_HEADER_STANDARD_DATA       0x01
#define CLMS_HEADER_STANDARD_LENGTH_IND 0x02
#define CLMS_HEADER_ALPHANUM_DATA       0x05
#define CLMS_HEADER_ALPHANUM_LENGTH     0x06

#define CLMS_FIXED_MAX_LENGTH           20


/****************** SubscriberData ******************/
typedef struct
{
	uint8	bLengthBit;   // Length of IPUI in bits, MSB set to 1
	uint8	bIpuiArr[MAX_IPUI_LEN];
} ___linux_packed___ recIpuiType;

typedef struct
{
	uint8	bPLI;	    // Length of PARK in bits plus 1, MSB set to 1
	uint8	ParkValueArr[IE_RFPI_LEN];
} ___linux_packed___ recParkType;

typedef struct
{
	uint8	bLal;
} ___linux_packed___ recLalType;

typedef struct
{
	uint8	bRfpiArr[RFPI_LEN];
} ___linux_packed___ recRfpiType;

typedef struct
{
	uint8	bZapField;
} ___linux_packed___ recZapFieldType;

typedef struct
{
	uint8	bServiceClassField;
} ___linux_packed___ recServiceClassType;

typedef struct
{
	uint8	bUakArr[UAK_LEN];
} ___linux_packed___ recUakType;

typedef struct
{
	uint8 bIpeiArr[IPEI_LEN];
} ___linux_packed___ recIpeiType;

#define PMID_FLAG_MASK 0x0E
#define PMID_DEFAULT   0x0E
#define PMID_EMERGENCY 0x0F
// assigned PMID: 0..D
typedef struct
{
	uint8 bPmid[MAX_PMID_LEN];
} ___linux_packed___ recPmidType;

typedef struct
{
	uint8 bAcArr[AC_LEN];
} ___linux_packed___ recAcType;

typedef struct
{
	uint8 bUpiArr[UPI_LEN];
} ___linux_packed___ recUpiType;

typedef struct
{
   uint8 bTpuiArr[MAX_TPUI_LEN];
} ___linux_packed___ recTpuiType;

typedef struct
{
   uint8 bDckArr[DCK_LEN];
} ___linux_packed___ recDckType;

typedef enum
{
  TERMINAL_TYPE_GAP,
  TERMINAL_TYPE_DPRS,
  TERMINAL_TYPE_IIP,
  TERMINAL_TYPE_IAP,
  TERMINAL_TYPE_RAP,
  TERMINAL_TYPE_OAM,

  TERMINAL_TYPE_NOT_DEFINED = 0xFF
} TerminalType;

// ****************************** Set of subscriber data *******************
//#define PERS_STATUS_FLAG_INDEX          0      // Size  1
//#define PERS_IPUI_BIT_LEN_INDEX         1      // Size  1
//#define PERS_IPUI_INDEX                 2      // Size 13
//#define PERS_PLI_INDEX                 15      // Size  1
//#define PERS_PARK_INDEX                16      // Size  5
//#define PERS_ARI_INDEX                 21      // Size  5
//#define PERS_ZAP_INDEX                 26      // Size  1
//#define PERS_SERVICE_CLASS_INDEX       27      // Size  1
//#define PERS_AC_INDEX                  28      // Size  4
//#define PERS_UAK_INDEX                 32      // Size 16
//#define PERS_IPEI_INDEX                48      // Size  5
//#define PERS_LAL_INDEX                 53      // Size  1
//#define PERS_TERMINAL_TYPE_INDEX       54      // Size  1


#define PERS_STATUS_FLAG_INDEX          OFFSETOF(recPersitentSubscriberDataType, bStatusFlag)
#define PERS_IPUI_BIT_LEN_INDEX         (OFFSETOF(recPersitentSubscriberDataType, Ipui) + OFFSETOF(recIpuiType, bLengthBit))
#define PERS_IPUI_INDEX                 (OFFSETOF(recPersitentSubscriberDataType, Ipui) + OFFSETOF(recIpuiType, bIpuiArr))
#define PERS_PLI_INDEX                  (OFFSETOF(recPersitentSubscriberDataType, Park) + OFFSETOF(recParkType, bPLI))
#define PERS_PARK_INDEX                 (OFFSETOF(recPersitentSubscriberDataType, Park) + OFFSETOF(recParkType, ParkValueArr))
#define PERS_ARI_INDEX                  OFFSETOF(recPersitentSubscriberDataType, Rfpi)
#define PERS_ZAP_INDEX                  OFFSETOF(recPersitentSubscriberDataType, ZapField)
#define PERS_SERVICE_CLASS_INDEX        OFFSETOF(recPersitentSubscriberDataType, ServiceClass)
#define PERS_AC_INDEX                   OFFSETOF(recPersitentSubscriberDataType, Ac)
#define PERS_UAK_INDEX                  OFFSETOF(recPersitentSubscriberDataType, Uak)
#define PERS_IPEI_INDEX                 OFFSETOF(recPersitentSubscriberDataType, Ipei)
#define PERS_LAL_INDEX                  OFFSETOF(recPersitentSubscriberDataType, Lal)
#define PERS_TERMINAL_TYPE_INDEX        OFFSETOF(recPersitentSubscriberDataType, TermType)
#define PERS_TPUI_INDEX                 OFFSETOF(recPersitentSubscriberDataType, Tpui)
// bit1 and 2=01->normal setup; bit1 and 2=10->fast setup
// bit3 and 4=01->normal paging; bit 3 and 4=10->fast paging
#define PERS_SETUP_PAGING_MODE_INDEX    OFFSETOF(recPersitentSubscriberDataType, SetupPagingMode)
#define PERS_SUB_TERMINAL_TYPE_INDEX    OFFSETOF(recPersitentSubscriberDataType, SubTermType)
#define PERS_LOCAL_NUMBER_INDEX         OFFSETOF(recPersitentSubscriberDataType, LocalNumber)

// *************************** Define Lengths ********************************
#define PERS_STATUS_FLAG_LENGTH        1
#define PERS_IPUI_BIT_LEN_LENGTH       1
#define PERS_IPUI_LENGTH              13
#define PERS_PLI_LENGTH                1
#define PERS_PARK_LENGTH               5
#define PERS_ARI_LENGTH                5
#define PERS_ZAP_LENGTH                1
#define PERS_SERVICE_CLASS_LENGTH      1
#define PERS_AC_LENGTH                 4
#define PERS_UAK_LENGTH               16
#define PERS_IPEI_LENGTH               5
#define PERS_LAL_LENGTH                1
#define PERS_TERMINAL_TYPE_LENGTH      1
#define PERS_TPUI_LENGTH               3
#define PERS_SETUP_PAGING_MODE_LENGTH  1
#define PERS_SUB_TERMINAL_TYPE_LENGTH  1
#define PERS_LOCAL_NUMBER_LENGTH       1

#define CLEAR_STATUS 0x00

typedef struct
{
   uint8               bStatusFlag;
   recIpuiType         Ipui;
   recParkType         Park;
   recRfpiType         Rfpi;
   recZapFieldType     ZapField;
   recServiceClassType ServiceClass;
   recAcType           Ac;
   recUakType          Uak;
   recIpeiType         Ipei;
   recLalType          Lal;
   TerminalType        TermType;
   recTpuiType         Tpui;
   uint8               SetupPagingMode;
   uint8               SubTermType;
   uint8               LocalNumber;
} ___linux_packed___ recPersitentSubscriberDataType;

#define NON_PERS_TPUI_INDEX               OFFSETOF(recTemporarySubscriberDataType, Tpui)
#define NON_PERS_DCK_INDEX                OFFSETOF(recTemporarySubscriberDataType, Dck)
#define NON_PERS_STATUS_FLAG_INDEX        OFFSETOF(recTemporarySubscriberDataType, bStatusFlag)
#define NON_PERS_SETUP_PAGE_STATUS_INDEX  OFFSETOF(recTemporarySubscriberDataType, bSetUpPageStatus)
#define NON_PERS_SERVICE_SETTING_1_INDEX  OFFSETOF(recTemporarySubscriberDataType, bServiceSetting_1)
#define NON_PERS_T_903_STATUS             OFFSETOF(recTemporarySubscriberDataType, T_903)
#define NON_PERS_T_904_STATUS             OFFSETOF(recTemporarySubscriberDataType, T_904)
#define NON_PERS_T_905_STATUS             OFFSETOF(recTemporarySubscriberDataType, T_905)
#define NON_PERS_T_909_STATUS             OFFSETOF(recTemporarySubscriberDataType, T_909)
#define NON_PERS_T_910_STATUS             OFFSETOF(recTemporarySubscriberDataType, T_910)
#define NON_PERS_GROUP_TPUI_INDEX         OFFSETOF(recTemporarySubscriberDataType, GroupTpui)

#define NON_PERS_T_903_LENGTH              1
#define NON_PERS_T_904_LENGTH              1
#define NON_PERS_T_905_LENGTH              1
#define NON_PERS_T_909_LENGTH              1
#define NON_PERS_T_910_LENGTH              1
#define NON_PERS_SERVICE_SETTING_1_LENGTH  1
#define NON_PERS_SETUP_PAGE_STATUS_LENGTH  1
#define NON_PERS_STATUS_FLAG_LENGTH        1
#define NON_PERS_DCK_LENGTH                sizeof(recDckType)
#define NON_PERS_TPUI_LENGTH               sizeof(recTpuiType)

typedef struct
{
   recTpuiType         Tpui;
   recDckType          Dck;
   uint8               bStatusFlag;
   // DPRS
   uint8               bSetUpPageStatus;
   uint8               bServiceSetting_1;
   uint8               T_903;
   uint8               T_904;
   uint8               T_905;
   uint8               T_909;
   uint8               T_910;
   // Group TPUI
   recTpuiType         GroupTpui;
} ___linux_packed___ recTemporarySubscriberDataType;



// ****************************** DECT messages *******************
typedef enum
{
    // CC messages
    CC_ALERTING                      = 0x01,
    CC_CALL_PROC                     = 0x02,
    CC_SETUP                         = 0x05,
    CC_CONNECT                       = 0x07,
    CC_SETUP_ACK                     = 0x0D,
    CC_CONNECT_ACK                   = 0x0F,
    CC_SERVICE_CHANGE                = 0x20,
    CC_SERVICE_ACCEPT                = 0x21,
    CC_SERVICE_REJECT                = 0x23,
    CC_RELEASE                       = 0x4D,
    CC_RELEASE_COM                   = 0x5A,
    CC_IWU_INFO                      = 0x60,
    CC_NOTIFY                        = 0x6E,
    CC_INFO                          = 0x7B,
    // SS messages
    // CISS
    CISS_RELEASE_COM                 = 0x5A,
    CISS_FACILITY                    = 0x62,
    CISS_REGISTER                    = 0x64,
    // CRSS
    CC_HOLD                          = 0x24,
    CC_HOLD_ACK                      = 0x28,
    CC_HOLD_REJ                      = 0x30,
    CC_RETRIEVE                      = 0x31,
    CC_RETRIEVE_ACK                  = 0x33,
    CC_RETRIEVE_REJ                  = 0x37,
    CC_FACILITY                      = 0x62,
    // COMS messages
    COMS_SETUP                       = 0x05,
    COMS_CONNECT                     = 0x07,
    COMS_NOTIFY                      = 0x08,
    COMS_RELEASE                     = 0x4D,
    COMS_RELEASE_COM                 = 0x5A,
    COMS_INFO                        = 0x7B,
    COMS_ACK                         = 0x78,
    // CLMS messages
    //CLMS_FIXED          B-FORMAT message
    CLMS_VARIABLE                    = 0x01,
    // PR messages
    PR_SETUP                         = 0x05,
    PR_CONNECT                       = 0x07,
    PR_RELEASE                       = 0x4D,
    PR_RELEASE_COM                   = 0x5A,
    PR_INFO                          = 0x7B,
    // MM messages
    MM_AUTHENTICATION_REQ            = 0x40,
    MM_AUTHENTICATION_REP            = 0x41,
    MM_KEY_ALLOCATE                  = 0x42,
    MM_AUTHENTICATION_REJ            = 0x43,
    MM_ACCESS_RIGHTS_REQ             = 0x44,  /* CATIQ */ 
    MM_ACCESS_RIGHTS_ACC             = 0x45,
    MM_ACCESS_RIGHTS_REJ             = 0x47,
    MM_ACC_RIGHTS_TERMINATE_REQ      = 0X48,
    MM_ACC_RIGHTS_TERMINATE_ACC      = 0X49,
    MM_ACC_RIGHTS_TERMINATE_REJ      = 0X4B,
    MM_CIPHER_REQ                    = 0x4C,
    MM_CIPHER_SUG                    = 0x4E,
    MM_CIPHER_REJ                    = 0x4F,
    MM_INFO_REQ                      = 0x50,
    MM_INFO_ACC                      = 0x51,
    MM_INFO_SUG                      = 0x52,
    MM_INFO_REJ                      = 0x53,
    MM_LOC_REQ                       = 0x54,
    MM_LOC_ACC                       = 0x55,
    MM_DETACH_REQ                    = 0x56,
    MM_LOC_REJ                       = 0x57,
    MM_IDENTITY_REQ                  = 0x58,
    MM_IDENTITY_REP                  = 0x59,
    MM_TEMPORARY_IDENTITY_ASSIGN     = 0x5C,
    MM_TEMPORARY_IDENTITY_ASSIGN_ACK = 0x5D,
    MM_TEMPORARY_IDENTITY_ASSIGN_REJ = 0x5F,
    // LCE messages
    LCE_PAGE_RESPONSE                = 0x71,
    LCE_PAGE_REJECT                  = 0x72
    // LCE_REQUEST_PAGE           B-FORMAT message
} ___linux_packed___ DectMessageType;



// Release Reason's

#define CCF_RELEASE_OFFSET               0x30
#define ADVANCED_RELEASE_OFFSET          0x40
#define ADVANCED_B_FIELD_RELEASE_OFFSET  0x80

typedef enum
{
   releasetype_XBC_TIMEOUT,
   releasetype_XBC_NORMAL_RELEASE,
   releasetype_XBC_ENCRYPTION_FAILED,
   releasetype_XBC_ATTRIBUTES_T_REQUEST_FAILED,
   releasetype_XBC_RSSI_RAISE_ERROR_FIRST_HALF,
   releasetype_XBC_RSSI_RAISE_ERROR_SECOND_HALF,
   releasetype_XBC_NO_FREE_AUDIO_BUFFERS,
   releasetype_XBC_B_FIELD_NO_RESPONSE_WAIT_OTHER,
   releasetype_XBC_NO_RESPONSE_B_FIELD_OTHER,
   releasetype_XBC_NO_RESPONSE_B_FIELD_WAIT,
   releasetype_XBC_NO_RESPONSE_B_FIELD_1_WAIT,
   releasetype_XBC_NO_RESPONSE_B_FIELD_2_WAIT,
   releasetype_XBC_NO_RESPONSE_B_FIELD_4_WAIT,
   releasetype_XBC_RELEASE_FROM_FP,
   releasetype_XBC_WRONG_MT_MESSAGE,
   releasetype_XBC_NO_RESPONSE_1_WAIT,
   releasetype_XBC_NO_RESPONSE_WAIT_MT,
   releasetype_XBC_NO_RESPONSE_WAIT,
   releasetype_XBC_NO_RESPONSE_WAIT_WRONG_MT,
   releasetype_XBC_NO_RESPONSE_ATTRIBUTES,
   releasetype_XBC_NO_RESPONSE_OTHER,
   releasetype_XBC_NO_RESPONSE_OTHER_2,
   releasetype_XBC_WAIT_ATTRIBUTES_NO_RESPONSE,
   releasetype_XBC_WAIT_CFM_BEARER_RELEASE_FROM_PP,
   releasetype_XBC_WAIT_CFM_BEARER_CRC_ERROR,
   releasetype_XBC_OTHER_CRC_ERROR,
   releasetype_XBC_ASYMMETRIC_UPLINK_SETUP_FAILED,
   releasetype_XBC_ASYMMETRIC_UPLINK_SETUP_REJECTED,
   releasetype_XBC_ASYMMETRIC_UPLINK_RELEASED_FROM_SENDER,
   releasetype_XBC_ASYMMETRIC_DOWNLINK_SLOT_USED,
   releasetype_XBC_ASYMMETRIC_DOWNLINK_SETUP_FAILED,
   releasetype_XBC_ASYMMETRIC_DOWNLINK_SETUP_REJECTED,
   releasetype_XBC_ASYMMETRIC_DOWNLINK_RELEASED_FROM_SENDER,
   releasetype_XBC_ASYMMETRIC_DOWNLINK_SETUP_FAILED_NO_PILOT,
   releasetype_XBC_B_FIELD_NO_RESPONSE_1_WAIT_OTHER,
   releasetype_XBC_B_FIELD_NO_RESPONSE_2_WAIT_OTHER,
   releasetype_XBC_B_FIELD_NO_RESPONSE_3_WAIT_OTHER,
   releasetype_XBC_B_FIELD_INCORRECT_FMIDPMID_ADVANCED_RELEASE,
   releasetype_XBC_B_FIELD_INCORRECT_FMIDPMID_ADVANCED_WAIT,
   releasetype_XBC_B_FIELD_INCORRECT_MESSAGE_IN_STATE_WAIT,
   releasetype_XBC_B_FIELD_B_FIELD_ERROR_IN_STATE__OTHER_CHANGE_B_FIELD,

   releasetype_TIMEOUT_T200_1=CCF_RELEASE_OFFSET,
   releasetype_TIMEOUT_T200_2,
   releasetype_TIMEOUT_T211,
   releasetype_TIMEOUT_T218,
   releasetype_TIMEOUT_T906,
   releasetype_TIMEOUT_T910,
   releasetype_N200,
   releasetype_GOING_OUT_OF_SERVICE,

   releasetype_advanced_UNKNOWN=ADVANCED_RELEASE_OFFSET,
   releasetype_advanced_BEARER_RELEASE_REDUCE_CAPACITY,
   releasetype_advanced_CONNECTION_RELEASE,
   releasetype_advanced_BEARER_SETUP_OR_HANDOVER_FAILED,
   releasetype_advanced_BEARER_HANDOVER_SUCCESSFULLY_COMPLETED,
   releasetype_advanced_ATTEMPTED_BEARER_HO_TO_ANOTHER_CLUSTER,
   releasetype_advanced_TIMEOUT_LOSS_OF_SIGNAL,
   releasetype_advanced_TIMEOUT_LOSS_OF_HANDSHAKE,
   releasetype_advanced_REQUESTED_UNACCEPTABLE_SLOT_TYPE,
   releasetype_advanced_REQUESTED_UNACCEPTABLE_MAC_SERVICE,
   releasetype_advanced_BASE_STATION_BUSY,
   releasetype_advanced_REVERSE_DIRECTION_DOUBLE_SIMPLEX,
   releasetype_advanced_DUPLICATE_PMID,
   releasetype_advanced_UNACCEPTABLE_PMID,

   releasetype_advanced_B_field_UNKNOWN=ADVANCED_B_FIELD_RELEASE_OFFSET,
   releasetype_advanced_B_field_BEARER_RELEASE_REDUCE_CAPACITY,
   releasetype_advanced_B_field_CONNECTION_RELEASE,
   releasetype_advanced_B_field_BEARER_SETUP_OR_HANDOVER_FAILED,
   releasetype_advanced_B_field_BEARER_HANDOVER_SUCCESSFULLY_COMPLETED,
   releasetype_advanced_B_field_ATTEMPTED_BEARER_HO_TO_ANOTHER_CLUSTER,
   releasetype_advanced_B_field_TIMEOUT_LOSS_OF_SIGNAL,
   releasetype_advanced_B_field_TIMEOUT_LOSS_OF_HANDSHAKE,
   releasetype_advanced_B_field_REQUESTED_UNACCEPTABLE_SLOT_TYPE,
   releasetype_advanced_B_field_REQUESTED_UNACCEPTABLE_MAC_SERVICE,
   releasetype_advanced_B_field_BASE_STATION_BUSY,
   releasetype_advanced_B_field_REVERSE_DIRECTION_DOUBLE_SIMPLEX,
   releasetype_advanced_B_field_DUPLICATE_PMID,
   releasetype_advanced_B_field_UNACCEPTABLE_PMID,
   releasetype_advanced_B_field_TARGET_NUMBER_EXCEEDED
} MacReleaseReasonType;

typedef enum
{
   AUDIO_TYPE_NONE,
   AUDIO_TYPE_LOOPBACK,
   AUDIO_TYPE_LOCAL_CONVERSATION,
   AUDIO_TYPE_RAM_CONVERSATION,
   AUDIO_TYPE_ADPCM_0,
   AUDIO_TYPE_ADPCM_1,
   AUDIO_TYPE_ISDN,
   AUDIO_TYPE_SC14417_LU1,
   AUDIO_TYPE_SC14417_LU7,
   AUDIO_TYPE_SC14417_LU8
} MacAudioType;

typedef enum
{
   BEARER_CAUSE_UNKNOWN,
   BEARER_CAUSE_NEW_SETUP,
   BEARER_CAUSE_ADDITIONAL_BEARER,
   BEARER_CAUSE_RESUME,
   BEARER_CAUSE_HANDSHAKE
} BearerCauseType;


/****************************************************************************
*                           Global variables/const
****************************************************************************/


/****************************************************************************
*                             Function prototypes
****************************************************************************/
#endif
