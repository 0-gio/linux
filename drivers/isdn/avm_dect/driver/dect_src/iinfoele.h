/****************************************************************************
*  Program/file: INFOELEM.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: TNT
*
*  MODULE: DECT generel
*  CONTROLLING DOCUMENT: ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Type definition of all DECT information elements
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   TNT-AARHUS  $
$Date:   Dec 05 2002 08:45:52  $
$Revision:   1.34  $
$Modtime:   Dec 04 2002 22:25:42  $

*/

#ifndef __INFO_ELEMENT_H
#define __INFO_ELEMENT_H

/****************************************************************************
*                               Include files
****************************************************************************/

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define IE_FIXED_LENGTH_MASK                0x80
#define IE_FIXED_LENGTH_DOUBLE_OCTET_MASK   0xE0
#define IE_SINGLE_OCTET_LENGTH              0x01
#define IE_DOUBLE_OCTET_LENGTH              0x02

#define IE_MORE_FOLLOW    0x00
#define IE_NO_MORE_FOLLOW 0x80

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
typedef enum
{
   IE_ALPHA_NUM      = 0x76,  // Variable length
   IE_AUTH           = 0x0A,  // Variable length
   IE_ALLOC          = 0x0B,  // Variable length
   IE_BASIC_SER      = 0xE0,  // Fixed length, Double octet
   IE_CALL_ID        = 0x1A,  // Variable length
   IE_CALL_ATTRIB    = 0x13,  // Variable length
   IE_CALLED_PAR_NO  = 0x70,  // Variable length
   IE_CALLED_SUBADDR = 0x71,  // Variable length
   IE_CALLING_PAR_NO = 0x6C,  // Variable length
   IE_CALLING_PAR_NAME = 0x6D,  // Variable length
   IE_CIPH_INFO      = 0x19,  // Variable length
   IE_CONN_ATTRIB    = 0x17,  // Variable length
   IE_CONNECTION_ID  = 0x1B,  // Variable length
   IE_DATA           = 0x0E,  // Variable length
   IE_DECT_DUR_ELEM  = 0x72,  // Variable length
   IE_DELIMIT_REQ    = 0xA2,  // Fixed length, Single octet
   IE_DURATION       = 0x72,  // Variable length
   IE_END_TO_END     = 0x64,  // Variable length
   IE_ESCAPE         = 0xEF,  // Fixed length, Double octet
   IE_ESC_TO_PROP    = 0x7B,  // Variable length
   IE_ESC_FOR_EXTENT = 0x7F,  // Variable length
   IE_FACILITY       = 0x1C,  // Variable length
   IE_FEAT_ACT       = 0x38,  // Variable length
   IE_FEAT_IND       = 0x39,  // Variable length
   IE_FIXED_ID       = 0x06,  // Variable length
   IE_IDENTITY_TYPE  = 0x02,  // Variable length
   IE_INFO_TYPE      = 0x01,  // Variable length
   IE_IWU_ATTRIB     = 0x12,  // Variable length
   IE_IWU_PACKET     = 0x7A,  // Variable length
   IE_IWU_TO_IWU     = 0x77,  // Variable length
   IE_KEY_INFO       = 0x56,  // Variable length
   IE_LOC_AREA       = 0x07,  // Variable length
   IE_MMS_GEN_HEADER = 0x20,  // Variable length
   IE_MMS_OBJ_HEADER = 0x21,  // Variable length
   IE_MMS_EXT_HEADER = 0x22,  // Variable length
   IE_MODEL_ID		 = 0x78,  // Variable length
   IE_MULTI_DISP     = 0x28,  // Variable length
   IE_MULTI_KEYPAD   = 0x2C,  // Variable length
   IE_NETW_ASSIGN_ID = 0x09,  // Variable length
   IE_NETW_PARAM     = 0x41,  // Variable length
   IE_PORT_ID        = 0x05,  // Variable length
   IE_PROGRESS_IND   = 0x1E,  // Variable length
   IE_RAND           = 0x0C,  // Variable length
   IE_RATE_PARM      = 0x65,  // Variable length
   IE_RES            = 0x0D,  // Variable length
   IE_REJ_REASON     = 0x60,  // Variable length
   IE_REL_REASON     = 0xE2,  // Fixed length, Double octet
   IE_REPEAT_IND     = 0xD0,  // Fixed length, Single octet
   IE_RS             = 0x0E,  // Variable length
   IE_SEGM_INFO      = 0x75,  // Variable length
   IE_SENDING_COMP   = 0xA1,  // Fixed length, Single octet
   IE_SERVICE_CHANGE_INFO = 0x16,  // Variable length
   IE_SER_CLASS      = 0x54,  // Variable length
   IE_SETUP_CAP      = 0x62,  // Variable length
   IE_SHIFT          = 0x90,  // Fixed length, Single octet
   IE_SIGNAL         = 0xE4,  // Fixed length, Double octet
   IE_SEGMENT_INFO   = 0x75,  // Variable length
   IE_SINGLE_DISP    = 0xE8,  // Fixed length, Double octet
   IE_SINGLE_KEYPAD  = 0xE9,  // Fixed length, Double octet
   IE_TERM_CAP       = 0x63,  // Variable length
   IE_TEST_HOOK_CTRL = 0xE6,  // Fixed length, Double octet
   IE_TIMER_DATE     = 0x23,  // Variable length
   IE_TIMER_RESTART  = 0xE5,  // Fixed length, Double octet
   IE_TRANSIT_DELAY  = 0x66,  // Variable length
   IE_WINDOW_SIZE    = 0x67,  // Variable length
   IE_ZAP            = 0x52,  // Variable length
   IE_CODEC_LIST     = 0x7C,   // Variable length  /* CATIQ */ 
   IE_CALL_INFORMATION = 0x7E   // Variable length  /* CATIQ 2.0 */ 
} ENUM8(NwkIEType);

// profile indicator 6
#define TERMINAL_CAPABILITY_PROFILE_INDICATOR_6_NO_EMISSION_MODE_SUPPORT                        0x40

// profile indicator 7
#define BIT_TERM_CAP_PROFILE_7_WIDEBAND     0x02
#define BIT_TERM_CAP_PROFILE_7_CAT_1        0x04
#define BIT_TERM_CAP_PROFILE_7_CAT_2        0x08
#define BIT_TERM_CAP_PROFILE_7_CAT_3        0x10
#define MASK_TERM_CAP_PROFILE_7_FULL_CATIQ (BIT_TERM_CAP_PROFILE_7_WIDEBAND | BIT_TERM_CAP_PROFILE_7_CAT_1 | BIT_TERM_CAP_PROFILE_7_CAT_2 | BIT_TERM_CAP_PROFILE_7_CAT_3)

/* DEFINES USED IN MM AND CC MESSAGES */
#define GROUP_PORT_ID  0x80
#define GROUP_FIXED_ID 0x84

#define IE_IPEI_LEN 5
#define IE_IPUI_LEN 5
#define IE_TPUI_LEN 2
#define IE_RFPI_LEN 5
#define IE_PARK_LEN 5
#define IE_RAND_LEN 8
#define IE_RES_LEN  4
#define IE_RS_LEN   8
//#define IE_AC_LEN   4
//#define IE_UPI_LEN  IE_AC_LEN
#define DCK_LEN   8
#define AK_LEN   16
#define UAK_LEN  16
//#define IE_AC_LEN   4
#define AC_LEN   4
#define UPI_LEN AC_LEN

#define IPEI_BIT_LENGTH  40
#define IPEI_BYTE_LENGTH  5
#define RFPI_BIT_LEN 40


#define ARC_ID_BITS 0x70

#define ARI_CLASS_A 0x00
#define ARI_CLASS_B 0x10
#define ARI_CLASS_C 0x20
#define ARI_CLASS_D 0x30
#define ARI_CLASS_E 0x40
#define ARI_CLASS_F 0x50
#define ARI_CLASS_G 0x60
#define ARI_CLASS_H 0x70

typedef struct
{
   uint8 bMessageType;
   uint8 bLengthOfContent;
} ___linux_packed___ IeVarLengthHeaderType;

#define TRANS_FLAG_MASK    0x80
#define TRANS_VALUE_MASK   0x70
#define PROTOCOL_DISC_MASK 0x0F
typedef struct
{
   uint8 bTfTvProtDisc;  /*TransactionFlag, TransactionValue and ProtDiscriminator*/
   uint8 bMessageType;
} ___linux_packed___ IeNwkHeaderType;

typedef struct
{
   uint8 bProtDiscrim;  /* TransId, TransIdValue and ProtDiscrim*/
//   DectMessageType MessageType;
   uint8 MessageType;
} ___linux_packed___  IeNwlHeadType;

#define UAK_IPUI_RELATED      0x00
#define UAK_IPUI_PARK_RELATED 0x80
#define AC_IPUI_RELATED       0x00
#define AC_IPUI_PARK_RELATED  0x08

#define UAK_NO_0 0x00
#define AC_NO_0  0x00

typedef enum
{
   DECT_STANDARD_AUTHENTICATION_ALGORITHM_1 = 0x01,
   GSM_AUTHENTICATION_ALGORITHM             = 0x40
} ENUM8(AuthAlgoIdType);

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   AuthAlgoIdType bAuthAlgId;
   uint8 bUakNoAcNo;
} ___linux_packed___ IeAllocType;

#define UAK_TYPE 0x10
#define UPI_TYPE 0x30
#define AC_TYPE  0x40

#define IPUI_PARK_RELATED  0x08
#define AUTH_KEY_TYPE_MASK 0xf0
#define AUTH_KEY_NO_MASK   0x0f

#define INC_BIT 0x80
#define UPC_BIT 0x10

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bAuthAlgId;
   uint8 bAuthKeyType_No;
   uint8 bI_T_U_CiphKeyNo;
} ___linux_packed___ IeAuthType;

#define LOCK_LIMIT_BITS 0x70
#define TIME_LIMIT_BITS 0x0F

#define LOCK_LIMIT__TEMP_USER_LIMIT_1 0x60
#define LOCK_LIMIT__TEMP_USER_LIMIT_2 0x50
#define LOCK_LIMIT__NO_LIMITS         0x70

#define TIME_LIMIT__ERASE             0x00
#define TIME_LIMIT__DEFINED_TIME_1    0x01
#define TIME_LIMIT__DEFINED_TIME_2    0x02
#define TIME_LIMIT__STANDARD_TIME     0x04
#define TIME_LIMIT__INFINITE          0x0F

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bLockLimits_TimeLimits;
} ___linux_packed___ IeDurationType;

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bManic_msbs;
  uint8	bManic_lsbs;
  uint8 bModic;
} ___linux_packed___ IeModelIdType;

// Group defines
#define IDENTITY_GROUP_PORTABLE_ID    0x80
#define IDENTITY_GROUP_NETWORK_ID     0x81
#define IDENTITY_GROUP_FIXED_ID       0x84
#define IDENTITY_GROUP_PROPRIETARY_ID 0x8F

// Type defines
#define PORTABLE_IDENTITY_TYPE_IPUI   0x80
#define PORTABLE_IDENTITY_TYPE_IPEI   0x90
#define PORTABLE_IDENTITY_TYPE_TPUI   0xA0

#define FIXED_IDENTITY_TYPE_ARI       0x80
#define FIXED_IDENTITY_TYPE_ARI_RPN   0x81
#define FIXED_IDENTITY_TYPE_PARK      0xA0


// TPUI types
#define CONNECTIONLESS_GROUP_TPUI     0xCC
#define CALL_GROUP_TPUI               0xDD
#define DEFAULT_INDIVIDUAL_TPUI       0xE0
#define EMERGENCY_TPUI                0xF1


typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 IdentityGroup;
   uint8 IdentityType;
} ___linux_packed___ IeIdentityType;

/*************************************/
#define CALL_CLASS_MASK     0xF0
#define BASIC_SERVICE_MASK  0x0F

typedef enum
{
   MESSAGE_CALL_SETUP               = 0x40,
   DECT_ISDN_IIP                    = 0x70,
   NORMAL_CALL_SETUP                = 0x80,
   INTERNAL_CALL_SETUP              = 0x90,
   EMERGENCY_CALL_SETUP             = 0xA0,
   SERVICE_CALL_SETUP               = 0xB0,
   EXTERNAL_HAND_OVER_CALL_SETUP    = 0xC0,
   SUPPLEMENTARY_SERVICE_CALL_SETUP = 0xD0,
   OA_M_CALL_SETUP                  = 0xE0,
   CALL_CLASS_RESERVED              = 0xF0
} ENUM8(CallClassType);

typedef enum
{
   BASIC_SPEECH   = 0x00,
   DECT_GSM_IWP   = 0x04,
   LRMS_E_PROFILE = 0x05,
   GSM_IWP_SMS    = 0x06,
   DECT_IIP_IWU   = 0x07,
   WIDEBAND_SPEECH_DEFAULTS = 0x08,  /* CATIQ */ 
   OTHER          = 0x0F
} ENUM8(BasicServiceType);
#define SPECIFIC_PROFILE_DEFAULT_SETUP BASIC_SPEECH

typedef struct
{
    uint8   bMessageType;
    uint8   bCallClassBasicServ;
} ___linux_packed___ IeBasicSerType;
/*************************************/
typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
} ___linux_packed___ IeHeaderType;

#define DECT_CODING_STD 0x00

#define NWK_ATTRIB_UNDEFINED            0x00
#define NWK_BASIC_SPEECH                0x01
#define NWK_ATTRIB_DPRS                 0x02
#define NWK_ATTRIB_DECT_GSM_IWP_PHASE_2 0x08

#define C_PLAN_CLASS_U             0x00
#define C_PLAN_CLASS_A_SHARED      0x20
#define C_PLAN_CLASS_B_SHARED      0x40
#define C_PLAN_CLASS_B_INDEPENDENT 0x50

#define C_PLAN_ROUTING_Cs_ONLY                 0x00
#define C_PLAN_ROUTING_Cs_PREFERED_CF_ACCEPTED 0x01
#define C_PLAN_ROUTING_CF_PREFERED_Cs_ACCEPTED 0x02
#define C_PLAN_ROUTING_CF_ONLY                 0x04
#define C_PLAN_ROUTING_CF_ONLY_DEDICATED       0x0B

#define U_PLAN_SYMMETRIC  0x00
#define U_PLAN_ASYMMETRIC 0x40

#define LU_IDENT_LU1  0x01
#define LU_IDENT_LU2  0x02
#define LU_IDENT_LU3  0x03
#define LU_IDENT_LU4  0x04
#define LU_IDENT_LU5  0x05
#define LU_IDENT_LU6  0x06
#define LU_IDENT_LU7  0x07
#define LU_IDENT_LU8  0x08
#define LU_IDENT_LU9  0x09
#define LU_IDENT_LU10 0x0A
#define LU_IDENT_UNDEFINED 0xFF

#define U_PLAN_CLASS_0_MIN_DELAY    0x00
#define U_PLAN_CLASS_0_NORMAL_DELAY 0x10
#define U_PLAN_CLASS_1              0x20
#define U_PLAN_CLASS_2_GO_BACK_N    0x40
#define U_PLAN_CLASS_2_SELECTIVE    0x50
#define U_PLAN_CLASS_3              0x60

#define U_PLAN_FRAME_FU1  0x01
#define U_PLAN_FRAME_FU2  0x02
#define U_PLAN_FRAME_FU3  0x03
#define U_PLAN_FRAME_FU4  0x04
#define U_PLAN_FRAME_FU5  0x05
#define U_PLAN_FRAME_FU6  0x06
#define U_PLAN_FRAME_FU7  0x07
#define U_PLAN_FRAME_FU8  0x08
#define U_PLAN_FRAME_FU9  0x09
#define U_PLAN_FRAME_FU10 0x0A
#define U_PLAN_FRAME_FU10_A 0x0B
typedef struct // Coding standard: IIP standard
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bCodingStdNWKAttrib;
  uint8 bCplanClassRouting;
  uint8 bUPlanSymLUIdent;
  uint8 bUPlanClassFrameType;
} ___linux_packed___ IeCallAttributesIipType;

#define LU_CHANNEL_IDENT_MASK 0x1F
typedef struct // Coding standard: DECT standard
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bCodingStdNWKAttrib;
  uint8 bCplanClassRouting;
  uint8 bUPlanSymLUIdent;
  uint8 bUPlanClassFrameType;
} ___linux_packed___ IeCallAttributesType;

#define NUMBER_TYPE_UNKNOWN              0x00
#define NUMBER_TYPE_INTERNATIONAL_NUMBER 0x10
#define NUMBER_TYPE_NATIONAL_NUMBER      0x20
#define NUMBER_TYPE_NWK_SPEC_NUMBER      0x30
#define NUMBER_TYPE_SUBS_NUMBER          0x40
#define NUMBER_TYPE_ABBREVIATED_NUMBER   0x60
#define NUMBER_TYPE_RESERVED             0x70

#define NUMBER_PLAN_ID_UNKNOWN           0x00
#define NUMBER_PLAN_ID_ISDN_TEL          0x01
#define NUMBER_PLAN_ID_DATA_PLAN_X121    0x03
#define NUMBER_PLAN_ID_TCP_IP            0x07
#define NUMBER_PLAN_ID_NATIONAL_STD_PLAN 0x08
#define NUMBER_PLAN_ID_PRIVAT_PLAN       0x09
#define NUMBER_PLAN_ID_INTERNET_CHAR     0x0B
#define NUMBER_PLAN_ID_LAN_MAC           0x0C
#define NUMBER_PLAN_ID_X400              0x0D
#define NUMBER_PLAN_ID_PROFILE_SERV      0x0E
#define NUMBER_PLAN_ID_RESERVED          0x0F
typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bNumberTypeNumberPlanId;
  uint8 bCalledPartyAddr[1];
} ___linux_packed___ IeCalledPartyNoType;

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bNumberType;
  uint8 bCallingPartyAddr[1];
} ___linux_packed___ IeCallingPartyNoType;

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bNumberType;
  uint8 bPresentScreeningType;
  uint8 bCallingPartyAddr[1];
} ___linux_packed___ IeCallingPartyNo2Type;

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bPresentScreeningType;
  uint8 bCallingPartyName[1];
} ___linux_packed___ IeCallingPartyNameType;

#define CIPHER_ALGO_IDENTIFIER_MASK 0x7F
#define CIPHER_SWITCH_MASK          0x80
#define CIPHER_KEY_TYPE_MASK        0xF0
#define CIPHER_KEY_NUMBER_MASK      0x0F

#define ENABLE_CIPHERING    0x80
#define DISABLE_CIPHERING   0x00

#define DECT_STANDARD_CIPHER_ALGORITHM_1 0x01

#define DERIVED_CIPHER_KEY  0x90
#define STATIC_CIPHER_KEY   0xA0

#define IPUI_PARK_CIPHER_KEY_NO 0x08

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
	uint8 bY_N_CiphAlgId;
	uint8 bCiphKeyType_No;
} ___linux_packed___  IeCiphInfoType;

#define SYMMETRIC_CONNECTION           0x10
#define ASYMMETRIC_F_P_1_DUPLEX_BEARER 0x40
#define ASYMMETRIC_F_P_2_DUPLEX_BEARER 0x50
#define ASYMMETRIC_P_F_1_DUPLEX_BEARER 0x60
#define ASYMMETRIC_P_F_2_DUPLEX_BEARER 0x70

#define CONN_IDENT_UNKNOWN      0x00

#define TARGET_BEARER_P_F       0x00
#define MIN_BEARER_P_F          0x20
#define TARGET_BEARER_F_P       0x40
#define MIN_BEARER_F_P          0x60
#define NO_OF_BEARER_NO_U_PLAN  0x00
#define NO_OF_BEARER_1          0x01
#define NO_OF_BEARER_2          0x02
#define NO_OF_BEARER_3          0x03
#define NO_OF_BEARER_4          0x04
#define NO_OF_BEARER_5          0x05
#define NO_OF_BEARER_6          0x06
#define NO_OF_BEARER_7          0x07
#define NO_OF_BEARER_8          0x08
#define NO_OF_BEARER_9          0x09
#define NO_OF_BEARER_10         0x0A
#define NO_OF_BEARER_11         0x0B
#define NO_OF_BEARER_12         0x0C
#define NO_OF_BEARER_13         0x0D
#define NO_OF_BEARER_14         0x0E
#define NO_OF_BEARER_15         0x0F
#define NO_OF_BEARER_16         0x10
#define NO_OF_BEARER_17         0x11
#define NO_OF_BEARER_18         0x12
#define NO_OF_BEARER_19         0x13
#define NO_OF_BEARER_20         0x14
#define NO_OF_BEARER_21         0x15
#define NO_OF_BEARER_22         0x16
#define NO_OF_BEARER_23         0x17

#define MAC_SLOT_SIZE_HALF   0x00
#define MAC_SLOT_SIZE_FULL   0x40
#define MAC_SLOT_SIZE_DOUBLE 0x50

#define MAC_SERVICE_In_MIN_DELAY    0x00
#define MAC_SERVICE_In_NORMAL_DELAY 0x01
#define MAC_SERVICE_Ip_DETECT       0x02
#define MAC_SERVICE_Ip_CORRECT      0x03

#define CF_NEVER_Cs_ONLY                  0x00
#define CF_DEMAND_1_BEARER_INERRUPT       0x20
#define CF_DEMAND_2_BEARER_INERRUPT       0x30
#define CF_RESERVED_1_BEARER_NON_INERRUPT 0x40
#define CF_RESERVED_2_BEARER_NON_INERRUPT 0x50

#define MAC_PACKET_LIFETIME_NOT_APPLICABLE 0x00
#define MAC_PACKET_LIFETIME_MAX_0          0x08
#define MAC_PACKET_LIFETIME_MAX_1          0x09
#define MAC_PACKET_LIFETIME_MAX_2          0x0A
#define MAC_PACKET_LIFETIME_MAX_3          0x0B
#define MAC_PACKET_LIFETIME_MAX_4          0x0C
#define MAC_PACKET_LIFETIME_MAX_5          0x0D
#define MAC_PACKET_LIFETIME_MAX_6          0x0E
#define MAC_PACKET_LIFETIME_MAX_7          0x0F

typedef struct  // Coding standard: IIP standard
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bSymConnIdent;
  uint8 bTargetBearerP_F;
  uint8 bSlotSizeMacService;
  uint8 bCfChanAttribPackLifeTime;
} ___linux_packed___ IeConnectionAttributesIipType;

typedef struct  // Coding standard: DPRS profile (asymetric)
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bSymConnIdent;
  uint8 bTargetBearerP_F;
  uint8 bMinBearerP_F;
  uint8 bTargetBearerF_P;
  uint8 bMinBearerF_P;
  uint8 bSlotSizeMacServiceP_F;
  uint8 bMacServiceF_P;
  uint8 bCfChanAttribP_FPackLifeTimeP_F;
  uint8 bCfChanAttribF_PPackLifeTimeF_P;
} ___linux_packed___ IeConnectionAttributesAsymDprsType;

typedef struct  // Coding standard: DPRS profile (symetric)
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bSymConnIdent;
  uint8 bTargetBearer; // max. 12
  uint8 bSlotSizeMacServiceP_F;
  uint8 bMacServiceF_P;
  uint8 bCfChanAttribP_FPackLifeTimeP_F;
  uint8 bCfChanAttribF_PPackLifeTimeF_P;
} ___linux_packed___ IeConnectionAttributesSymDprsType;

typedef struct  // Coding standard: E profile
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bSymConnIdent;
  uint8 bTargetBearerP_F;
} ___linux_packed___ IeConnectionAttributesEprofileType;

typedef struct  // Coding standard: DECT standard
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bSymConnIdent;
  uint8 bTargetBearerP_F;
  uint8 bMinBearerP_F;
  uint8 bTargetBearerF_P;
  uint8 bMinBearerF_P;
  uint8 bSlotSizeMacService;
  uint8 bMacServiceF_P;
  uint8 bCfChanAttribPackLifeTime;
  uint8 bCfChanAttribF_PPackLifeTimeF_P;
} ___linux_packed___ IeConnectionAttributesType;

#define U_PLAN_LINK_IDENTITY_MASK    0xF0
#define CONNECTION_IDENTITY_MASK     0x0F
#define LCN_MASK                     0x0F
#define ECN_MASK                     0x07
#define MAX_ECN                      0x08
#define LCN_ADVANCED_CONN_SET        0x08
#define LCN_ADVANCED_CONN_CLR        0x00

#define U_PLANE_ID__UNNUMBERED_LINK  0x00
#define CONNECTION_ID__UNKNOWN       0x00

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
  uint8 bUPlanLinkIdConnId;
  uint8 bListOfOtherUPlanConnAss;
} ___linux_packed___ IeConnectionIdType;

typedef struct
{
  uint8 bMessageType;
  uint8 bInfoLength;
} ___linux_packed___ IeConnectionIdHeaderType;

typedef enum
{
   FIXED_ID_ARI         = 0x80,
   FIXED_ID_ARI_RPN     = 0x81,
   FIXED_ID_ARI_RPN_WRS = 0x82,
   FIXED_ID_PARK        = 0xA0
} ENUM8(FixedIdTypeType);

typedef struct
{
   uint8 bMessageType;
	uint8 bInfoLength;
   FixedIdTypeType bRfpiId;
   uint8 bRfpiLength;
   uint8 bRfpi[IE_RFPI_LEN];
} ___linux_packed___  IeFixedIdType;

typedef enum
{
   MMS_SEND         = 0x00,
   MMS_SEND_REQ     = 0x08,
   MMS_SEND_RPY     = 0x04,
   MMS_RETRIEVE     = 0x10,
   MMS_RETRIEVE_HDR = 0x18,
   MMS_RECEIVE_HDR  = 0x14,
   MMS_EXT_CMD      = 0x20,
   MMS_EXT_CMD_RPY  = 0x24,
   MMS_STATUS       = 0x28,
   MMS_STATUS_RPY   = 0x2C,
   MMS_ESC_CMD      = 0x30,
   MMS_ESC_CMD_RPY  = 0x34
} ENUM8(MmsGenHdrCommandType);

typedef enum
{
   RPY_NOT_REQ_FROM_MCE = 0x00,
   RPY_NOT_REQ_FROM_EE  = 0x00,
   RPY_REQ_FROM_MCE     = 0x01,
   RPY_REQ_FROM_EE      = 0x02
} ENUM8(MmsGenHdrRpyReqType);

typedef enum
{
   MMS_MSG_IDENT_INIT = 0x00,
   MMS_MSG_IDENT_RPY  = 0x40
} ENUM8(MmsMsgIdentDirectionType);

typedef enum
{
   MMS_MSG_SEQUENCE_00 = 0x00,
   MMS_MSG_SEQUENCE_01 = 0x10,
   MMS_MSG_SEQUENCE_02 = 0x20,
   MMS_MSG_SEQUENCE_03 = 0x30
} ENUM8(MmsRplySeqNumberType);

typedef enum
{
   MMS_MSG_ACTION_ID_00 = 0x00,
   MMS_MSG_ACTION_ID_01 = 0x01,
   MMS_MSG_ACTION_ID_02 = 0x02,
   MMS_MSG_ACTION_ID_03 = 0x03,
   MMS_MSG_ACTION_ID_04 = 0x04,
   MMS_MSG_ACTION_ID_05 = 0x05,
   MMS_MSG_ACTION_ID_06 = 0x06,
   MMS_MSG_ACTION_ID_07 = 0x07,
   MMS_MSG_ACTION_ID_08 = 0x08,
   MMS_MSG_ACTION_ID_09 = 0x09,
   MMS_MSG_ACTION_ID_10 = 0x0A,
   MMS_MSG_ACTION_ID_11 = 0x0B,
   MMS_MSG_ACTION_ID_12 = 0x0C,
   MMS_MSG_ACTION_ID_13 = 0x0D,
   MMS_MSG_ACTION_ID_14 = 0x0E,
   MMS_MSG_ACTION_ID_15 = 0x0F
} ENUM8(MmsMsgActionIdType);

typedef enum
{
   MMS_SERVICE_TYPE_UNSPEC_APPLICABLE = 0x00,
   MMS_SERVICE_TYPE_ANY_METHOD        = 0x01,
   MMS_SERVICE_TYPE_ADD_DATA_IWU_SELECT = 0x02,
   MMS_SERVICE_TYPE_MSG_HANDLING_FACILITY = 0x03,
   MMS_SERVICE_TYPE_PHYSICAL = 0x04,
   MMS_SERVICE_TYPE_VOICE_TELEPHONY = 0x08,
   MMS_SERVICE_TYPE_TELEX = 0x09,
   MMS_SERVICE_TYPE_TELETEX = 0x0A,
   MMS_SERVICE_TYPE_FACSIM_GRP_3_REAL_TIME = 0x0B,
   MMS_SERVICE_TYPE_FACSIM_GRP_3_STORE = 0x0B,
   MMS_SERVICE_TYPE_FACSIM_GRP_4_REAL_TIME = 0x0C,
   MMS_SERVICE_TYPE_FACSIM_GRP_4_STORE = 0x0C,
   MMS_SERVICE_TYPE_VIDEOTEX = 0x0D,
   MMS_SERVICE_TYPE_ERMES = 0x10,
   MMS_SERVICE_TYPE_NATIONAL_PAGING = 0x11,
   MMS_SERVICE_TYPE_UCI = 0x12,
   MMS_SERVICE_TYPE_GSM_SMS = 0x13,
   MMS_SERVICE_TYPE_NATIVE_DECT_MMS = 0x14,
   MMS_SERVICE_TYPE_IA5_TERMINAL = 0x16,
   MMS_SERVICE_TYPE_ITU_X400_MSG_HADLING = 0x17,
   MMS_SERVICE_TYPE_FTP = 0x20,
   MMS_SERVICE_TYPE_WWW = 0x21,
   MMS_SERVICE_TYPE_GOPHER = 0x22,
   MMS_SERVICE_TYPE_NEWS = 0x23,
   MMS_SERVICE_TYPE_NEWS_NNTP = 0x24,
   MMS_SERVICE_TYPE_TELNET = 0x25,
   MMS_SERVICE_TYPE_WIDE_AREA_INFO_SERVER = 0x26,
   MMS_SERVICE_TYPE_HOST_SPEC_FILE_NAME = 0x27,
   MMS_SERVICE_TYPE_RESERVED_PROPRIETARY = 0x60
} ENUM8(MmsServiceType);

typedef enum
{
   MMS_SERV_SUB_TYPE_DEFAULT = 0x00,
   MMS_SERV_SUB_TYPE_NOT_DEF = 0x00
} ENUM8(MmsServiceSubType);

typedef enum
{
   // sucessful transactions
   MMS_CMD_MMS_SEND_SUCCESS_COMP_MCE                = 0x00,
   MMS_CMD_MMS_SEND_RX_MCE_AND_PENDING              = 0x01,
   MMS_CMD_MMS_SEND_REQ_GRANTED                     = 0x04,
   MMS_CMD_MMS_SEND_REQ_GRANTED_CAP_SERV            = 0x05,
   MMS_CMD_MMS_SEND_REQ_DEFAULT_CONFIG              = 0x06,
   MMS_CMD_MMS_MSG_RX_OR_RETRIEVE_EE                = 0x08,
   MMS_CMD_MMS_MSG_SENT_TO_EE                       = 0x09,
   MMS_CMD_MMS_SEND_MSG_OBJ_HDR_SENT_EE             = 0x0A,
   MMS_CMD_MMS_SEND_MSG_WAIT_NOTIFY_EE              = 0x0B,

   // temporary errors
   MMS_CMD_MMS_SEND_CONGESTION                      = 0x20,
   MMS_CMD_MMS_SEND_EE_BUSY                         = 0x21,
   MMS_CMD_MMS_SEND_NO_RESP_EE                      = 0x22,
   MMS_CMD_MMS_SEND_UNABLE_CMD_TEMP_MCE             = 0x23,
   MMS_CMD_MMS_SEND_QUALITY_SERV_NOT_AVAIL          = 0x24,
   MMS_CMD_MMS_SEND_ERROR_IN_EE                     = 0x25,
   MMS_CMD_MMS_SEND_NO_MEM_AVAIL                    = 0x26,
   MMS_CMD_MMS_SEND_NO_PROCESS_CAP_AVAIL            = 0x27,
   MMS_CMD_MMS_SEND_NOT_GRANTED_RESEND_OBJ          = 0x28,

   // permanent errors
   MMS_CMD_MMS_SEND_CMD_NOT_SUPPORT                 = 0x40,
   MMS_CMD_MMS_SEND_UNABLE_CMD_LACK_IE_SUPPORT      = 0x41,
   MMS_CMD_MMS_SEND_UNABLE_CMD_MCE_FAILURE          = 0x42,
   MMS_CMD_MMS_SEND_INVALID_ADDRESS                 = 0x44,
   MMS_CMD_MMS_SEND_INVALID_NETWORK                 = 0x45,
   MMS_CMD_MMS_SEND_UNKNOWN_MULT_PARENT_ID          = 0x46,
   MMS_CMD_MMS_SEND_EE_NOT_AVAIL                    = 0x48,
   MMS_CMD_MMS_SEND_EE_NOT_SUPPORT_OBJ_TYPE         = 0x49,
   MMS_CMD_MMS_SEND_SERVICE_TYPE_NOT_SUPPORT        = 0x4C,
   MMS_CMD_MMS_SEND_SERVICE_SUBTYPE_NOT_SUPP        = 0x4D,
   MMS_CMD_MMS_SEND_INCOMPATIBLE_FILE_TYPE          = 0x50,
   MMS_CMD_MMS_SEND_DATA_CONV_NOT_SUPPORT           = 0x51,
   MMS_CMD_MMS_SEND_DATA_CONV_SOURCE_DATA_CORR      = 0x52,
   MMS_CMD_MMS_SEND_DATA_CONV_SOURCE_DATA_TOO_LARGE = 0x53
} ENUM8(MmsCmdOutcomeType);

typedef struct
{
   uint8 bMessageType;
	uint8 bInfoLength;
   uint8 MmsCmdRpyReq;
   uint8 MmsMsgIndentifier;
   uint8 ServiceType;
   uint8 CmdOutCome;
} ___linux_packed___  IeMmsGenericHdrType;

typedef struct
{
   uint8 bMessageType;
	uint8 bInfoLength;
   uint8 MmsCmdRpyReq;
   uint8 MmsMsgIndentifier;
   uint8 ServiceType;
} ___linux_packed___  IeMmsGenericHdrSmsSendReqType;

typedef enum
{
   OBJ_LENGTH_DESC_USER_DATA_LENGTH_SPEC      = 0x00,
   OBJ_LENGTH_DESC_USER_DATA_LENGTH__NOT_SPEC = 0x08,
   OBJ_LENGTH_DESC_NO_USER_DATA_PRESENT       = 0x10,
   OBJ_LENGTH_DESC_RESERVED                   = 0x18
} ENUM8(MmsObjLengthDescType);

typedef enum
{
   OBJ_LENGTH_OCTETS_1      = 0x00,
   OBJ_LENGTH_OCTETS_2      = 0x01,
   OBJ_LENGTH_OCTETS_3      = 0x02,
   OBJ_LENGTH_OCTETS_4      = 0x03,
   OBJ_LENGTH_OCTETS_5      = 0x04,
   OBJ_LENGTH_OCTETS_6      = 0x05,
   OBJ_LENGTH_OCTETS_7      = 0x06,
   OBJ_LENGTH_OCTETS_8      = 0x07
} ENUM8(MmsObjNoOfLengthOctetsType);

typedef enum
{
   OBJ_SRC_USER_DATA_CAT_AUDIO      = 0x00,
   OBJ_SRC_USER_DATA_CAT_IMAGE      = 0x20,
   OBJ_SRC_USER_DATA_CAT_VIDEO      = 0x40,
   OBJ_SRC_USER_DATA_CAT_OTHER      = 0x60
} ENUM8(MmsObjSrcUserDataCatType);

typedef enum
{
   OBJ_SRC_DATA_ENCOD_NO_TRANSFER           = 0x00,
   OBJ_SRC_DATA_ENCOD_UUENCODE              = 0x01,
   OBJ_SRC_DATA_ENCOD_BASE64                = 0x02,
   OBJ_SRC_DATA_ENCOD_USER_DATA_COMP_V42    = 0x04,
   OBJ_SRC_DATA_ENCOD_USER_DATA_COMP_ZIP    = 0x05,
   OBJ_SRC_DATA_ENCOD_USER_DATA_ENCRYPT_PGP = 0x08
} ENUM8(MmsObjSrcUserDataTransEncodingType);

typedef enum
{
   OBJ_DEST_USER_DATA_CAT_AUDIO      = 0x00,
   OBJ_DEST_USER_DATA_CAT_IMAGE      = 0x20,
   OBJ_DEST_USER_DATA_CAT_VIDEO      = 0x40,
   OBJ_DEST_USER_DATA_CAT_OTHER      = 0x60
} ENUM8(MmsObjDestDataTransCatType);

typedef enum
{
   OBJ_DEST_DATA_ENCOD_NO_TRANSFER           = 0x00,
   OBJ_DEST_DATA_ENCOD_UUENCODE              = 0x01,
   OBJ_DEST_DATA_ENCOD_BASE64                = 0x02,
   OBJ_DEST_DATA_ENCOD_USER_DATA_COMP_V42    = 0x04,
   OBJ_DEST_DATA_ENCOD_USER_DATA_COMP_ZIP    = 0x05,
   OBJ_DEST_DATA_ENCOD_USER_DATA_ENCRYPT_PGP = 0x08
} ENUM8(MmsObjDestDataTransEncodingType);

typedef enum
{
   OBJ_SRC_DATA_UNKNOWN                      = 0x00,
   OBJ_SRC_DATA_SIMPLE_FORMAT_DOC            = 0x01,
   OBJ_SRC_DATA_BASIC_TEXT                   = 0x02,
   OBJ_SRC_DATA_IA5_TEXT                     = 0x04,
   OBJ_SRC_DATA_TELEX                        = 0x05,
   OBJ_SRC_DATA_TELETEX                      = 0x06,
   OBJ_SRC_DATA_VIDEOTEX                     = 0x08,
   OBJ_SRC_DATA_TIFF_IMAGE                   = 0x09,
   OBJ_SRC_DATA_GIF_IMAGE                    = 0x0A,
   OBJ_SRC_DATA_JPEG_IMAGE                   = 0x0B,
   OBJ_SRC_DATA_ITU_T4_1_DIMENTIONAL         = 0x0C,
   OBJ_SRC_DATA_ITU_T4_2_DIMENTIONAL         = 0x0D,
   OBJ_SRC_DATA_ITU_T6                       = 0x0E,
   OBJ_SRC_DATA_32KBS_ADPCM_AUDIO            = 0x10,
   OBJ_SRC_DATA_16KBS_ADPCM_AUDIO            = 0x11,
   OBJ_SRC_DATA_8KBS_ADPCM_AUDIO             = 0x12,
   OBJ_SRC_DATA_AVI_AUDIO                    = 0x13,
   OBJ_SRC_DATA_AU_AUDIO                     = 0x14,
   OBJ_SRC_DATA_TFT_ITU_T434                 = 0x20,
   OBJ_SRC_DATA_ENCAPS_RFC_822               = 0x21,
   OBJ_SRC_DATA_ENCAPS_GSM_SMS               = 0x22,
   OBJ_SRC_DATA_ENCAPS_X400                  = 0x23,
   OBJ_SRC_DATA_POSTSCRIPT_FILE              = 0x24,
   OBJ_SRC_DATA_EXT_POSTSCRIPT_FILE          = 0x25,
   OBJ_SRC_DATA_MPEG_VIDEO                   = 0x26,
   OBJ_SRC_DATA_AVI_VIDEO                    = 0x27,
   OBJ_SRC_DATA_MOV_VIDEO                    = 0x28,
   OBJ_SRC_DATA_MULTI_PARENT_MULTI_MSG       = 0x38,
   OBJ_SRC_DATA_DATA_MULTI_PARENT_SINGLE_MSG = 0x39,
   OBJ_SRC_DATA_MULTIPART_MSG_END            =  0x3F,

   // double filed user data types (octets 5a must be included)
   OBJ_SRC_DATA_CAT_AUDIO_USER_DATA          = 0x40,
   OBJ_SRC_DATA_CAT_IMAGE_USER_DATA          = 0x41,
   OBJ_SRC_DATA_CAT_VIDEO_AUDIO_COMB_DATA    = 0x42,
   OBJ_SRC_DATA_CAT_IMAGE_REPLACE_PREV_IMAGE = 0x45,
   OBJ_SRC_DATA_CAT_VIDEO_ONLY_USER_DATA     = 0x46,
   OBJ_SRC_DATA_CAT_OPERATING_SYSTEM_FILE    = 0x48,
   OBJ_SRC_DATA_CAT_APP_FILE                 = 0x49,
   OBJ_SRC_DATA_CAT_EXE_FILE                 = 0x4A,
   OBJ_SRC_DATA_CAT_UNFORMATTED_TEXT         = 0x4B,
   OBJ_SRC_DATA_CAT_FORMATTED_TEXT           = 0x4C,
   OBJ_SRC_DATA_CAT_MULTIPART_USER_DATA      = 0x78,
   OBJ_SRC_DATA_CAT_PROPRIETARY_USER_DATA    = 0x7F
} ENUM8(MmsObjSrcUserDataType);

typedef struct
{
   uint8 bMessageType;
	uint8 bInfoLength;
   uint8 RervLengthDescNoOfLengthOctets;
   uint8 SrcUdCatSrcDataCoding;
   uint8 DestUdCatDestDataCoding;
   uint8 SrcDataType;
   uint8 MultiParentDataType;
} ___linux_packed___  IeMmsObjHdrType;

typedef struct
{
   uint8 bMessageType;
	uint8 bInfoLength;
   uint8 RervLengthDescNoOfLengthOctets;
   uint8 UserDataLength;
   uint8 SrcUdCatSrcDataCoding;
   uint8 SrcDataType;
} ___linux_packed___  IeMmsObjHdrSmsSendReqType;

#define LOCATION_AREA_LEVEL_SIZE 1

#define LOCATION_AREA_LEVEL_INCLUDED 0x40
#define EXTENDED_LOCATION_INFORMATION_INCLUDED 0x80
#define LOCATION_AREA_LEVEL_AND EXTENDED_LOCATION_INFORMATION_INCLUDED 0xC0

#define LOCATION_AREA_LEVEL_MASK 0x3F

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bLocAreaLevel;
} ___linux_packed___  IeLocAreaType;


#define DECT_MODEL_VALUE_LENGTH 3

typedef struct
{
    uint8 bMessageType;
    uint8 bInfoLength;
    uint8 bModelValue[DECT_MODEL_VALUE_LENGTH];
} ___linux_packed___ IeDectModelIdType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bIdGroup;
   uint8 bIdType;
} ___linux_packed___  IeIdType;

typedef enum
{
   LOCATE_SUGGEST               = 0x00,
   ACCESS_RIGHTS_MODIFY_SUGGEST = 0x01,
   AUTH_OF_PP_FAILURE           = 0x04,
   EXTERNAL_HANDOVER_PARAMETERS = 0x08,
   LOCATION_AREA                = 0x09,
   HANDOVER_REFERENCE           = 0x0A,
   MULTIFRAME_AND_PSCN_SYNC_EXTERNAL_HANDOVER_CANDIDATE = 0x0B,
   EXTERNAL_HANDOVER_CANDIDATE  = 0x0C,
   MULTIFRAME_SYNC_EXTERNAL_HANDOVER_CANDIDATE = 0x0D,
   MULTIFRAME_PSCN_AND_MULTIFRAME_SYNC_EXTERNAL_HANDOVER_CANDIDATE = 0x0F,
   NON_SYNC_EXTERNAL_HANDOVER_CANDIDATE = 0x0E,
   OLD_FIXED_PART_IDENTITY = 0x10,
   OLD_NETWORK_ASSIGNED_IDENTITY = 0x11,
   OLD_NETWORK_ASSIGNED_LOCATION_AREA = 0x12,
   OLD_NETWORK_ASSIGNED_HANDOVER_REFERENCE = 0x13,
   BILLING = 0x20,
   DEBITING = 0x21,
   CK_TRANSFER = 0x22,
   HANDOVER_FAILED__REVERSION_TO_OLD_CHANNEL = 0x23,
   OAM_CALL = 0x24,
   DISTRIBUTED_COMMUNICATION_DOWNLOAD = 0x25
} ENUM8(ParameterTypeCodingType);

#define PARAMETER_TYPE_CODING_MASK 0x7F

#define EXT_0 0x00
#define EXT_1 0x80

typedef struct
{
   uint8                   bMessageType;
   uint8                   bInfoLength;
   ParameterTypeCodingType bParameter[1];
} ___linux_packed___ IeInfoTypeType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bIpui [1];
} ___linux_packed___  IeIpuiType;

#define CODING_STD_DECT    0x00
#define CODING_STD_PROFILE 0x20
typedef struct // Coding Standard: DECT standard
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingStd;
   uint8 bInfoTransCapability;
   uint8 NegIndExtConnType;
   uint8 bTransModeInfoTransRate;
   uint8 bUnitrateRateMult;
   uint8 StructConfEstab;
   uint8 bSymInfoTransRate;
   uint8 bUnitRateRateMult;
   uint8 bUserProtocolID;
   uint8 bL3ProtocolID;
   uint8 bL2ProtocolID;
} ___linux_packed___  IeIwuAttributesType;

typedef struct // Coding Standard: Profile defined
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingStd;
   uint8 bProfile;
   uint8 NegIndProfileSubType;
   uint8 bIwuAttributesInfo[1];
} ___linux_packed___  IeIwuAttributesProfileType;

#define PROFILE_FREL_SUPPORT   0x00
#define PROFILE_STREAM_SUPPORT 0x01

#define NEGOTIATION_IND_NOT_POSSIBLE               0x00
#define NEGOTIATION_IND_PEER_ATTRIB                0x20
#define NEGOTIATION_IND_EXCH_ATTRIB                0x40
#define NEGOTIATION_IND_ECH_ATTRIB_AND_PEER_ATTRIB 0x60

#define PROFILE_SUB_TYPE_ISO8802_3 0x00
#define PROFILE_SUB_V24_RS232      0x00
#define PROFILE_SUB_TYPE_ISO8802_5 0x01
#define INTERNET_PROTOCOL          0x02
#define POINT_TO_POINT_PROTOCOL    0x04
#define B_ETHERNET_WLAN            0x08

#define PROFILE_SUBS_TYPE_SMS      0x00

#define PROFILE_A_B         0x00
#define PROFILE_C           0x01
#define PROFILE_D           0x02
#define PROFILE_E           0x03
#define PROFILE_F           0x04
#define PROFILE_GSM_CIR_NT  0x08
#define PROFILE_GSM_CIR_T   0x09
#define PROFILE_GSM_PACK    0x0A
#define PROFILE_GSM_MESS    0x0B
#define PROFILE_GSM_FASC_3  0x0C
#define PROFILE_GSM_CTM_32  0x0D
// LU10 specific
#define PROFILE_DPRS_FREL_SERVICE   0x00
#define PROFILE_DPRS_STREAM_SUPPORT 0x01

typedef struct // Coding Standard: Profile defined LU10
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingStdProfile;
   uint8 NegIndProfileSubType;
} ___linux_packed___  IeIwuAttributesLU10ProfileType;

/******************************************/
typedef enum
{
   PD_USER_SPECIFIC_REJ  = 0x80,
   PD_USER_SPECIFIC_SEND = 0xC0,
   PD_USER_SPECIFIC_TX = 0xC0
} ENUM8(IeProtDiscType);

typedef enum
{
   DISC_UNSPECIFIED = 0x80,
   DISC_EMC         = 0x81
} ENUM8(IeDiscTypeType);

#define 	IWU_TO_IWU_PROT_DISC_DECT_ISDN_C_PLAN 0x20
#define 	IWU_TO_IWU_PROT_DISC_DECT_ISDN_U_PLAN 0x21
#define 	IWU_TO_IWU_PROT_DISC_DECT_ISDN_OAM    0x22
#define  IWU_TO_IWU_SEND                       0x40
#define  IWU_TO_IWU_REJECT                     0x00
typedef struct
{
    uint8           bMessageType;
    uint8           bInfoLength;
    IeProtDiscType  bIeProtDisc;
} ___linux_packed___ IeIwuToIwuType;

typedef struct
{
    uint8           bMessageType;
    uint8           bInfoLength;
    IeProtDiscType  bIeProtDisc;
    IeDiscTypeType  bIeDiscType;
    uint8           bIeDiscHighByte; //EMC_high: when PD_USER_SPECIFIC_TX is used
    uint8           bIeDiscLowByte;  //EMC_low:  when PD_USER_SPECIFIC_TX is used
    uint8           bProprietaryData[1];
} ___linux_packed___ IeIwuToIwuInfoBsHsType;


typedef enum
{
   PD_USER_SPECIFIC              = 0x00,
   PD_OSI_HIGH_LAYER_PROTOCOL    = 0x01,
   PD_ITU_T_X244                 = 0x02,
   PD_IA5_CHARACTERS             = 0x04,
   PD_ITU_T_V120                 = 0x07,
   PD_ITU_T_Q931_MESSAGE         = 0x08,
   PD_ITU_T_Q931_ELEMENTS        = 0x09,
   PD_ITU_T_Q931_PARTIAL_MESSAGE = 0x0A,
   PD_GSM_RECOM_04_08_MESSAGE    = 0x10,
   PD_GSM_RECOM_04_08_ELEMENTS   = 0x11,
   PD_GSM_LMRS                   = 0x14,
   PD_RLL_ACCESS_PROFILE         = 0x15,
   PD_DECT_ISDN_INTERM_C_PLAN    = 0x20,
   PD_DECT_ISDN_INTERM_U_PLAN    = 0x21,
   PD_DECT_ISDN_INTERM_SYSTEM    = 0x22,
   PD_TERMINAL_DATA              = 0x23,
   PD_UNKNOWN                    = 0x3F
} ENUM8(ProtDiscType);

typedef struct
{
    uint8           bMessageType;
    uint8           bInfoLength;
    ProtDiscType    bProtDisc;
    uint8           bProprietaryData[1];
} ___linux_packed___ IeIwuToIwuProfileType;
/****************************************/
#define SEG_INFO_FIRST_SEGMENT_FOLLOWS      0x80
#define SEG_INFO_SUBSEQUENT_SEGMENT_FOLLOWS 0x00
#define SEG_INFO_SEGMENT_FLAG_MASK          0x80
#define SEG_INFO_LENGTH_MASK                0x7F

typedef struct
{
   uint8           bMessageType;
   uint8           bInfoLength;
   uint8           bNoOfSegRem;
   uint8           bSegElemType;
} ___linux_packed___ IeSegInfoType;
/****************************************/
#define PRO_DISC_IWU_TO_IWU_MASK  0x3F
#define SERVICE_CAT_MASK          0xE0
#define SERVICE_TYPE_MASK         0x1F
#define SERVICE_IND_MASK          0x01

#define RAP_SERVICE_REQUEST       0x01
#define RAP_SERVICE_REJECT        0x00

#define SERVICE_CAT_RAP_CC   0x20
#define SERVICE_CAT_RAP_OA_M 0x40

#define RAP_EMC_DISCRIMINATOR_TYPE 0x11

#define SERV_TYPE_RESERVED_RAP_CC     0x00
#define SERV_TYPE_ON_HOOK_RAP_CC      0x01
#define SERV_TYPE_OFF_HOOK_RAP_CC     0x02
#define SERV_TYPE_COIN_COL_RAP_CC     0x03
#define SERV_TYPE_POL_REV_RAP_CC      0x04
#define SERV_TYPE_SW_64KBS_RAP_CC     0x05
#define SERV_TYPE_SW_32KBS_RAP_CC     0x06
#define SERV_TYPE_LINE_PAR_RAP_CC     0x07
#define SERV_TYPE_MODEM_DET_RAP_CC    0x08
#define SERV_TYPE_METER_PUL_RAP_CC    0x09
#define SERV_TYPE_PULS_NOTI_RAP_CC    0x0A
#define SERV_TYPE_HOOK_ON_ACK_RAP_CC  0x0B
#define SERV_TYPE_HOOK_OFF_ACK_RAP_CC 0x0C

#define SERV_TYPE_CLAIM_ENABLE_OAM   0x00
#define SERV_TYPE_CLAIM_DISABLE_OAM  0x01
#define SERV_TYPE_CLAIM_ACTIVE_OAM   0x02
#define SERV_TYPE_PHY_RES_FAULT_OAM  0x03
#define SERV_TYPE_REMOTE_TEST_OAM    0x04
#define SERV_TYPE_ALARM_OAM          0x05
#define SERV_TYPE_RESYNC_REQ_OAM     0x06
#define SERV_TYPE_REMOTE_CONFIG_OAM  0x07
#define SERV_TYPE_REM_CONF_INFO_OAM  0x08
#define SERV_TYPE_ADV_FILE_TRANS_OAM 0x09
#define SERV_TYPE_SUBS_SUGGEST_OAM   0x0A
#define SERV_TYPE_CLAIM_INACTIVE_OAM 0x0B
#define SERV_TYPE_ESCAPE_OAM         0x1F

#define PD_RAP 0x15
typedef struct
{
   uint8           bMessageType;
   uint8           bInfoLength;
   uint8           bS_R_ProtDisc;
   uint8           ScServiceType;
   uint8           RapIwuToIwuContents[1];
} ___linux_packed___ IeIwuToIwuRapType;
/****************************************/
typedef struct IeMultiDisplayType
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bDisplayInfo[1];
} ___linux_packed___  IeMultiDisplayType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bKeypadInfo[1];
} ___linux_packed___ IeMultiKeypadType;
/****************************************/
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bPLI;
   uint8 bPark[1];
} ___linux_packed___  IeParkType;

typedef enum
{
   PORT_ID_IPUI = 0x80,
   PORT_ID_IPEI = 0x90,
   PORT_ID_TPUI = 0xA0
} ENUM8(IdTypeType);

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
	IdTypeType bType;
   uint8 bLength;
   uint8 bData[1];
} ___linux_packed___  IePortIdType;

#define PORT_ID_LENGTH_BITS 0x7F

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
	IdTypeType bIdType;
   uint8 bLength;
} ___linux_packed___  IePortIdHeaderType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
	IdTypeType bIdType;
   uint8 bLength;
   uint8 bIpui[1];
} ___linux_packed___  IePortIdIpuiType;

#define IE_PORT_ID_INFO_LENGTH  (sizeof(IePortIdHeaderType) - sizeof(IeVarLengthHeaderType))
#define IE_PORT_ID_HEADER_LENGTH  (sizeof(IePortIdHeaderType))


typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
	IdTypeType bIdType;
   uint8 bLength;
   uint8 bIpei[IE_IPEI_LEN];
} ___linux_packed___  IePortIdIpeiType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bIpui;
   uint8 bIpuiLength;
   uint8 bData[IE_IPUI_LEN];
} ___linux_packed___  IeDefIPUIType;

#define IE_PORT_ID_TPUI_LENGTH 5
#define IE_PORT_ID_TPUI_TPUI_BIT_LENGTH 0x94    // MSb = 1 and 20 bit in TPUI

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bIpuiTpui;
   uint8 bIpuiTpuiLength;
   uint8 bTpui1Digit;
   uint8 bTpui2Digit;
   uint8 bTpuiLSb;
} ___linux_packed___  IePortIdTpuiType;


#define CODING_STD_MASK    0x60
#define LOCATION_MASK      0x0F
#define PROGRESS_DESC_MASK 0X7F

#define CODING_STD_ITU_T_STD_CODING 0x00
#define CODING_STD_RESERVED         0x20
#define CODING_STD_NATIONAL_STD     0x40
#define CODING_STD_IDENTIFY_LOC     0x60

#define LOC_COD_USER                   0x00
#define LOC_COD_PRIVATE_NW_LOCAL_USER  0x01
#define LOC_COD_PUBLIC_NW_LOCAL_USER   0x02
#define LOC_COD_PUBLIC_NW_REMOTE_USER  0x04
#define LOC_COD_PRIVATE_NW_REMOTE_USER 0x05
#define LOC_COD_INTERNATIONAL_NW       0x07
#define LOC_COD_NW_BEYOND_INTERWORKING 0x0A
#define LOC_COD_NOT_APPLICABLE         0x0F

#define PROG_DESC_NOT_END_TO_END_ISDN    0x01
#define PROG_DESC_DEST_ADR_NON_ISDN      0x02
#define PROG_DESC_ORG_ADR_NON_ISDN       0x03
#define PROG_DESC_CALL_RETURN_ISDN       0x04
#define PROG_DESC_SERVICE_CHANGE_OCCUR   0x05
#define PROG_DESC_IN_BAND_INFO_AVAIL     0x08
#define PROG_DESC_IN_BAND_INFO_NOT_AVAIL 0x09
#define PROG_DESC_END_TO_END_PLMN_ISDN   0x20
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingStdLocation;
   uint8 bProgressDescription;
} ___linux_packed___  IeProgressIndicatorType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bIpuiTpui;
   uint8 bIpuiTpuiLength;
   uint8 bData[IE_TPUI_LEN + 1];
} ___linux_packed___  IeTPUIType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bRandField[ IE_RAND_LEN ];
} ___linux_packed___  IeRandType;

/*************************************/
typedef enum
{
   // generel values
   RR_NORMAL                          = 0x00,
   RR_UNEXPECTED_MESSAGE              = 0x01,
   RR_UNKNOWN_TRANSACTION_ID          = 0x02,
   RR_MANDATORY_IE_MISSING            = 0x03,
   RR_INVALID_IE_CONTENTS             = 0x04,
   RR_INCOMPATIBLE_SERVICE            = 0x05,
   RR_SERVICE_NOT_IMPLEMENTED         = 0x06,
   RR_NEGOTIATION_NOT_SUPPORTED       = 0x07,
   RR_INVALID_IDENTITY                = 0x08,
   RR_AUTHENTICATION_FAILED           = 0x09,
   RR_UNKNOWN_IDENTITY                = 0x0A,
   RR_NEGOTIATION_FAILED              = 0x0B,
   RR_TIMER_EXPIRY                    = 0x0D,
   RR_PARTIAL_RELEASE 		           = 0x0E,
   RR_UNKNOWN			 		           = 0x0F,

   // user value
   RR_USER_DETACHED		              = 0x11,
   RR_USER_NOT_IN_RANGE		           = 0x11,
   RR_USER_UNKNOWN                    = 0x12,
   RR_USER_ALREADY_ACTIVE             = 0x13,
   RR_USER_BUSY					        = 0x14,
   RR_USER_REJECTION		              = 0x15,
   RR_USER_CALL_MODIFY		           = 0x16,

   // external handover values
   RR_EXTERNAL_HANDOVER_NOT_SUPPORTED = 0x21,
   RR_NETWORK_PARAMETERS_MISSING		  = 0x22,
   RR_EXTERNAL_HANDOVER_RELEASE		  = 0x23,

   // temporary overload
   RR_OVERLOAD                        = 0x31,
   RR_INSUFFICIENT_RESOURCES          = 0x32,
   RR_INSUFFICIENT_BEARERS_AVAILABLE  = 0x33,
   RR_IWU_CONGESTION                  = 0x34
} ENUM8(ReleaseReasonType);

typedef struct
{
   uint8             bMessageType;
   ReleaseReasonType bReason;
} ___linux_packed___  IeReleaseReasonType;

/*************************************/
typedef enum
{
   REJ_NO_REJECT_REASON               = 0x00, // This is not DECT
   REJ_TPUI_UNKNOWN                   = 0x01,
   REJ_IPUI_UNKNOWN                   = 0x02,
   REJ_NETWORK_ASSIGNED_ID_UNKNOWN    = 0x03,
   REJ_IPEI_NOT_ACCEPTED              = 0x05,
   REJ_IPUI_NOT_ACCEPTED              = 0x06,
   REJ_AUTH_FAILED                    = 0x10,
   REJ_NO_AUTH_ALGORITHM              = 0x11,
   REJ_AUTH_ALGORITHM_NOT_SUPPORTED   = 0x12,
   REJ_AUTH_KEY_NOT_SUPPORTED         = 0x13,
   REJ_UPI_NOT_ENTERED                = 0x14,
   REJ_NO_CIPHER_ALGORITHM            = 0x17,
   REJ_CIPHER_ALGORITHM_NOT_SUPPORTED = 0x18,
   REJ_CIPHER_KEY_NOT_SUPPORTED       = 0x19,
   REJ_INCOMPATIBLE_SERVICE           = 0x20,
   REJ_FALSE_LCE_REPLY                = 0x21,
   REJ_LATE_LCE_REPLY                 = 0x22,
   REJ_INVALID_TPUI                   = 0x23,
   REJ_TPUI_ASSIGN_LIMIT_UNACCEPT     = 0x24,
   REJ_UNSUFFICIENT_MEMORY            = 0x2F,
   REJ_OVERLOAD                       = 0x30,
   REJ_TEST_CALL_BACK_NORM_ENBLOC     = 0x40,
   REJ_TEST_CALL_BACK_NORM_PIECEWISE  = 0x41,
   REJ_TEST_CALL_BACK_EMERG_ENBLOC    = 0x42,
   REJ_TEST_CALL_BACK_EMERG_PIECEWISE = 0x43,
   REJ_INVALID_MESSAGE                = 0x5F,
   REJ_IE_ERROR                       = 0x60,
   REJ_INVALID_IE_CONTENTS            = 0x64,
   REJ_TIMER_EXPIRY                   = 0x70,
   REJ_PLMN_NOT_ALLOWD                = 0x76,
   REJ_LOCATION_AREA_NOT_ALLOWED      = 0x80,
   REJ_NATIONAL_ROAMING_NOT_ALLOWED   = 0x81
} ENUM8(RejectReasonType);

typedef struct
{
   uint8            bMessageType;
   uint8            bInfoLength;
   RejectReasonType bReason;
} ___linux_packed___ IeRejectReasonType;
/***************************************/

#define IE_REPEAT_IND_NON_PRIO_LIST 0xD1
#define IE_REPEAT_IND_PRIO_LIST     0xD2
typedef struct
{
   uint8 bMessageType;
} ___linux_packed___  IeRepeatIndType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bResField[4];
} ___linux_packed___  IeResType;

typedef struct
{
    uint8 bMessageType;
    uint8 bInfoLength;
    uint8 bRsField[8];
} ___linux_packed___ IeRsType;

#define IE_SER_CLASS_LEN 1

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bSerClassValue;
} ___linux_packed___  IeSerClassType;

#define SC_INFO_DECT_STD_CODING 0x00

#define SC_MASTER_CODING_INIT_SIDE_MASTER 0x00
#define SC_MASTER_CODING_RX_SIDE_MASTER   0x10

#define SC_CHANGE_MODE_NONE                                        0x00
#define SC_CHANGE_MODE_CONNECTION_REVERSAL                         0x01
#define SC_CHANGE_MODE_BANDWIDTH_CHANGE                            0x02
#define SC_CHANGE_MODE_MOD_SCHEME_CHANGE                           0x03
#define SC_CHANGE_MODE_REROUTING                                   0x04
#define SC_CHANGE_MODE_BANDWIDTH_PLUS_MOD_SCHEME_CHANGE            0x05
#define SC_CHANGE_MODE_REROUTING_PLUS_BANDWIDTH_CHANGE             0x06
#define SC_CHANGE_MODE_BANDWIDTH_OR_MODULATION_SCHEME_CHANGE       0x07
#define SC_CHANGE_MODE_SUSPEND                                     0x08
#define SC_CHANGE_MODE_RESUME                                      0x09
#define SC_CHANGE_MODE_CHANGE_TO_DATA                              0x0A
#define SC_CHANGE_MODE_CHANGE_TO_VOICE                             0x0B
#define SC_CHANGE_MODE_IWU_ATTRIB_CHANGE                           0x0C
#define SC_CHANGE_MODE_PROFILE_BASIC_SERVICE_AND_IWU_ATTRIB_CHANGE 0x0E
#define SC_CHANGE_MODE_RESERVED                                    0x0F

#define SC_CHANGE_MODE_MASK 0x0F

#define SC_A_ATTRIB_NOT_APPLICABLE    0x00
#define SC_A_ATTRIB_MAINTAIN_OLD_CONN 0x20
#define SC_A_ATTRIB_RELEASE_OLD_CONN  0x30

#define SC_RESET_CODING_NOT_RESET        0x00
#define SC_RESET_CODING_RESET_STATE_VAR  0x08

#define SC_B_ATTRIB_NOT_APPLICABLE      0x00
#define SC_B_ATTRIB_INT_DATA_TRANS      0x20
#define SC_B_ATTRIB_MAINTAIN_DATA_TRANS 0x30
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingStdChangeMode;
   uint8 bA_Attrib_R_B_Attrib;
} ___linux_packed___  IeSerChangeInfoType;

/*****************************************/
#define NORMAL_PAGING 0x01
#define FAST_PAGING   0x02
#define NORMAL_SETUP  0x04
#define FAST_SETUP    0x08

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bPageSetupCapability;
} ___linux_packed___ IeSetupCapabilityType;

#define PROTOCOL_DISC_DPRS 0x10

#define PAGE_CAP_NORMAL_PAGING 0x01
#define PAGE_CAP_FAST_PAGING   0x02

#define SETUP_CAP_NORMAL_SETUP 0x04
#define SETUP_CAP_FAST_SETUP 0x08

#define SERVICE_SETTING_1_DEFAULT                  0x00
#define SERVICE_SETTING_1_Ip_ERROR_CORRECT_SUPPORT 0x01
#define SERVICE_SETTING_1_ASYM_Q2                  0x02
#define SERVICE_SETTING_1_ASYM_ANY_CASE            0x04
#define SERVICE_SETTING_1_Q1_Ip_ERROR_DETECT       0x08

#define PARM_SETTING_1_DEFAULT                 0x00
#define PARM_SETTING_1_T903_PROVIDED           0x01
#define PARM_SETTING_1_T904_PROVIDED           0x02
#define PARM_SETTING_1_T905_PROVIDED           0x04
#define PARM_SETTING_1_T909_PROVIDED           0x08
#define PARM_SETTING_1_T910_PROVIDED           0x010
#define PARM_SETTING_1_BEARER_NUMBERS_PROVIDED 0x020

#define T903_DEFAULT 0x05
#define T903_MIN     0x00
#define T903_MAX     0xFA

#define T904_DEFAULT 0x0A
#define T904_MIN     0x00
#define T904_MAX     0x1F

#define T905_DEFAULT 0x0A
#define T905_MIN     0x00
#define T905_MAX     0x1F

#define T909_DEFAULT  0x1F
#define T909_MIN      0x00
#define T909_MAX      0xFE
#define T909_INFINITE 0xFF

#define T910_DEFAULT  0x20
#define T910_MIN      0x01
#define T910_MAX      0xFE
#define T910_INFINITE 0xFF

#define BEARER_NUMBER_1  0x01
#define BEARER_NUMBER_2  0x02
#define BEARER_NUMBER_3  0x03
#define BEARER_NUMBER_4  0x04
#define BEARER_NUMBER_5  0x05
#define BEARER_NUMBER_6  0x06
#define BEARER_NUMBER_7  0x07
#define BEARER_NUMBER_8  0x08
#define BEARER_NUMBER_9  0x09
#define BEARER_NUMBER_10 0x0A
#define BEARER_NUMBER_11 0x0B
#define BEARER_NUMBER_12 0x0C
#define BEARER_NUMBER_13 0x0D
#define BEARER_NUMBER_14 0x0E
#define BEARER_NUMBER_15 0x0F
#define BEARER_NUMBER_16 0x10
#define BEARER_NUMBER_17 0x11
#define BEARER_NUMBER_18 0x12
#define BEARER_NUMBER_19 0x13
#define BEARER_NUMBER_20 0x14
#define BEARER_NUMBER_21 0x15
#define BEARER_NUMBER_22 0x16
#define BEARER_NUMBER_23 0x17
#define BEARER_NUMBER_24 0x18

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bProtDiscPageSetupCap;
   uint8 bServiceSetting_1;
   uint8 bParameterSetting_1;
   uint8 bT903;
   uint8 bT904;
   uint8 bT905;
   uint8 bT909;
   uint8 bT910;
   uint8 bBearerNumber;
} ___linux_packed___ IeSetupCapabilityDprsType;

/*****************************************/
typedef enum
{
   DIAL_TONE_ON               = 0x00,
   RINGBACK_TONE_ON           = 0x01,
   INTERCEPT_TONE_ON          = 0x02,
   NETWORK_CONGESTION_TONE_ON = 0x03,
   BUSY_TONE_ON               = 0x04,
   CONFIRM_TONE_ON            = 0x05,
   ANSWER_TONE_ON             = 0x06,
   CALL_WAITING_TONE_ON       = 0x07,
   TONES_OFF                  = 0x3F,
   ALERTING_ON_PATTERN0       = 0x40,
   ALERTING_ON_PATTERN1       = 0x41,
   ALERTING_ON_PATTERN2       = 0x42,
   ALERTING_ON_PATTERN3       = 0x43,
   ALERTING_ON_PATTERN4       = 0x44,
   ALERTING_ON_PATTERN5       = 0x45,
   ALERTING_ON_PATTERN6       = 0x46,
   ALERTING_ON_PATTERN7       = 0x47,
   ALERTING_ON_CONTINUOUS     = 0x48,
   ALERTING_OFF               = 0x4F
} ENUM8(SignalValueType);

#define GAP_INTERNAL_CALL ALERTING_ON_PATTERN0
#define GAP_EXERNAL_CALL  ALERTING_ON_PATTERN1

typedef struct
{
   uint8           bMessageType;
   SignalValueType bSignalValue;
} ___linux_packed___  IeSignalType;
/*****************************************/

/*****************************************/
#define TONE_CAP_NOT_APPLICABLE              0x00
#define TONE_CAP_NO_TONE_CAP                 0x10
#define TONE_CAP_DIAL_TONE_ONLY              0x20
#define TONE_CAP_ITU_RECOM_E182_TONE_SUPPORT 0x30
#define TONE_CAP_COMPLETE_DECT_TONE_SUPPORT  0x40

#define DISPLAY_CAP_NOT_APPLICABLE 0x00
#define DISPLAY_CAP_NO_DISPLAY     0x01
#define DISPLAY_CAP_NUMERIC        0x02
#define DISPLAY_CAP_NUMERIC_PLUS   0x03
#define DISPLAY_CAP_ALPHANUMERIC   0x04
#define DISPLAY_CAP_FULL_DISPLAY   0x05
#define DISPLAY_CAP_MASK           0x0F

#define ECHO_NOT_APPLICABLE  0x00
#define ECHO_MIN_TCL         0x10
#define ECHO_FULL_TCL        0x20

#define NOISE_REJ_NOT_APPLICABLE 0x00
#define NOISE_REJ_NO_NOISE_REJ   0x04
#define NOISE_REJ_PROVIDED       0x08

#define VOL_CTRL_NOT_APPLICABLE         0x00
#define VOL_CTRL_NO_PP_ADAPT_VOL_CTRL   0x01
#define VOL_CTRL_PP_ADAPT_VOL_CTRL      0x02
#define VOL_CTRL_DIS_FP_ADAPT_VOL_CTRL  0x03

#define SLOT_TYPE_CAP_HALF_SLOT   0x00
#define SLOT_TYPE_CAP_FULL_SLOT   0x08
#define SLOT_TYPE_CAP_DOUBLE_SLOT 0x10

#define SCROLL_BEHAVIOUR_NOT_APPLICABLE   0x00
#define SCROLL_BEHAVIOUR_TYPE1            0x01
#define SCROLL_BEHAVIOUR_TYPE2            0x02

#define PROF_IND1_CAP_SUPPORT            0x01
#define PROF_IND1_GAP_SUPPORT            0x02
#define PROF_IND1_DECT_GSM_PROF          0x04
#define PROF_IND1_ISDN_END_SYS_SUPPORT   0x08
#define PROF_IND1_LRMS_SUPPORT           0x10
#define PROF_IND1_DPRS_STREAM_SUPPORT    0x20
#define PROF_IND1_DPRS_ASYM_SUPPORT      0x40

#define PROF_IND2_DPRS_FREL_SUPPORT      0x01
#define PROF_IND2_PROF_D_CLASS_2_SUPPORT 0x02
#define PROF_IND2_ISDN_IIP_SUPPORT       0x04
#define PROF_IND2_DECT_GSM_BEARER        0x08
#define PROF_IND2_DECT_GSM_SMS           0x10
#define PROF_IND2_DECT_GSM_FACSIM        0x20
#define PROF_IND2_RAP_1_PROF_SUPPORT     0x40

#define PROF_IND3_DECT_DSM_DUAL_MODE     0x01
#define PROF_IND3_WRS_SUPPORT            0x02
#define PROF_IND3_SMS_OVER_LMRS_SUPPORT  0x04
#define PROF_IND3_DMAP_SUPPORT           0x08
#define PROF_IND3_MULTIPORT_CTA          0x10
#define PROF_IND3_ETHERNET_SUPPORT       0x20
#define PROF_IND3_TOKEN_RING_SUPPORT     0x40

#define PROF_IND4_IP_SUPPORT             0x01
#define PROF_IND4_PPP_SUPPORT            0x02
#define PROF_IND4_V24_SUPPORT            0x04
#define PROF_IND4_CF_SUPPORT             0x08
#define PROF_IND4_IPQ_SERVICES_SUPPORT   0x10
#define PROF_IND4_RAP2_SUPPORT           0x20
#define PROF_IND4_RESERVED               0x40

#define PROF_IND5_2_LEVEL_MOD_B_Z        0x01
#define PROF_IND5_4_LEVEL_MOD_B_Z        0x02
#define PROF_IND5_8_LEVEL_MOD_B_Z        0x04
#define PROF_IND5_RESERVED               0x08
#define PROF_IND5_2_LEVEL_MOD_A          0x10
#define PROF_IND5_4_LEVEL_MOD_A          0x20
#define PROF_IND5_8_LEVEL_MOD_A          0x40

#define CONTROLCODES_NOT_APPLICABLE      0x00
#define CONTROLCODES_CODING001           0x01
#define CONTROLCODES_CODING010           0x02
#define CONTROLCODES_CODING011           0x03
#define CONTROLCODES_CODING100           0x04

#define ESCAPETO8BITCHARSET_LATIN1       0x01
#define ESCAPETO8BITCHARSET_LATIN9       0x02
#define ESCAPETO8BITCHARSET_LATIN5       0x04
#define ESCAPETO8BITCHARSET_LATIN7       0x08

#define BLINDSLOTS_NONE                  0x00
#define BLINDSLOTS_ADJACENT              0x40
#define BLINDSLOTS_SECOUND               0x80
#define BLINDSLOTS_USERSPEC              0xC0

typedef struct // no display support
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bToneDispCap;
   uint8 bEchoParm;
   uint8 bSlotTypeCapability;
//   uint8 nNoOfStoredDispCharMSB;
//   uint8 nNoOfStoredDispCharLSB;
//   uint8 bNoOfLine;
//   uint8 bScrollingBehavField;
   uint8 bProfileInd[1];
//   uint8 bProfileInd_1;
//   uint8 bProfileInd_2;
//   uint8 bProfileInd_3;
//   uint8 bProfileInd_4;
//   uint8 bProfileInd_5;
//   uint8 bControlCodes;
//   uint8 bEscToCharset_1;
//   uint8 bEscChar[1];
} ___linux_packed___  IeTermCapType;

typedef struct // with display support
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bToneDispCap;
   uint8 bEchoParm;
   uint8 bSlotTypeCapability;
   uint8 nNoOfStoredDispCharMSB;
   uint8 nNoOfStoredDispCharLSB;
   uint8 bNoOfCharPerLine;
   uint8 bNoOfLine;
   uint8 bScrollingBehavField;
   uint8 bProfileInd_1;
   uint8 bProfileInd_2;
   uint8 bProfileInd_3;
   uint8 bControlCodes;
   uint8 bEscToCharset_1;
   uint8 bEscChar[1];
} ___linux_packed___  IeTermCapDisplayType;

/*****************************************/
#define CODING_TIME      0x40
#define CODING_DATE      0x80
#define CODING_TIME_DATE 0xC0

#define INTERPRET_CURRENT_TIME_DATE  0x00
#define INTERPRET_TIME_DURATION      0x01
#define INTERPRET_DELIVER_MMS_MSG    0x20
#define INTERPRET_MMS_DATA_CREATED   0x21
#define INTERPRET_MMS_DATA_MODIFIED  0x22
#define INTERPRET_MCE_DATA_RECIEVED  0x23
#define INTERPRET_DATA_ACCESSED_END  0x24
#define INTERPRET_TIME_DATE_STAMP_ID 0x28


typedef struct // coding: Date
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingInterpret;
   uint8 Year;
   uint8 Month;
   uint8 Day;
} ___linux_packed___  IeTimeDate_DateType;

typedef struct // coding: Time
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingInterpret;
   uint8 Hour;
   uint8 Minute;
   uint8 Second;
   uint8 TimeZone;
} ___linux_packed___  IeTimeDate_TimeType;

typedef struct // coding: Date and time
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bCodingInterpret;
   uint8 Year;
   uint8 Month;
   uint8 Day;
   uint8 Hour;
   uint8 Minute;
   uint8 Second;
   uint8 TimeZone;
} ___linux_packed___  IeTimeDate_DateTimeType;

/*****************************************/
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bForwardDelay;  // 1..63
   uint8 bBackwardDelay; // 1..63
} ___linux_packed___  IeTransitDelayType;

/********************************************/
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bForwardValue_0;
   uint8 bForwardValue_1;
   uint8 bBackwardValue_0;
   uint8 bBackwardValue_1;
} ___linux_packed___  IeWindowSizeDprsType;

/********************************************/
#define IE_ZAP_LEN 1

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bZapValue;
} ___linux_packed___  IeZapType;

typedef struct
{
   uint8           bMessageType;
   uint8           bInfoLength;
   IeDiscTypeType  bIeDiscType;
   uint8           bIeDiscHighByte;
   uint8           bIeDiscLowByte;
   uint8           bData[1];
} ___linux_packed___ IeEscapeToProprietaryType;


/********************************************/
typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bProtocolDis;
   uint8 bDiscriminatorType;
   uint8 bTypeParameter;
   uint8 bLength;
   uint8 bParentIpeiArr[IE_IPEI_LEN];
} ___linux_packed___ IeCtuIwuToIwuElementType;

/********************************************/
typedef enum
{
   HANDOVER_REF_NOT_REQUIRED    = 0x68,
   HANDOVER_REF_PRIVAT_NETWORK  = 0x69,
   HANDOVER_REF_GSM_NETWORK     = 0x6A,
   HANDOVER_REF_PUBLIC_NETWORK  = 0x6B,
   PROPRIETARY                  = 0x7F,
   HANDOVER_REF_REQ_GSM_NETWORK = 0xEA
} ENUM8(DiscriminatorType);

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   DiscriminatorType eDiscriminator;
} ___linux_packed___ IeNetworkParameterType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 Coding_Location;
   uint8 ProgressIndication;
} ___linux_packed___ IeProgressIndication;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bIpui[5];
} ___linux_packed___ IePortableIdentityIpuiType;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bTpui[3];
} ___linux_packed___ IePortableIdentityTpuiType;

#if defined(CATIQ)

#define IE_CODEC_LIST_CODEC_NEGOTIATION_INDICATOR_MASK      0x70
#define IE_CODEC_LIST_CODEC_NEGOTIATION_NOT_POSSIBLE        0x00
#define IE_CODEC_LIST_CODEC_NEGOTIATION_ON                  0x10

#define MAX_CODECS_IN_LIST 3

typedef enum
{
    CODEC_ID_USER_SPEC_32KBIT = 1, /* user specific, information transfer rate 32 kbit/s */ 
    CODEC_ID_726,                  /* G.726 ADPCM, information transfer rate 32 kbit/s   */ 
    CODEC_ID_722,                  /* G.722, information transfer rate 64 kbit/s 	  */ 
    CODEC_ID_711_ALAW,             /* G.711 A law PCM, information transfer rate 64 kbit/s */ 
    CODEC_ID_711_ULAW,             /*  G.711 ¿ law PCM , information transfer rate 64 kbit/s 	  */ 
    CODEC_ID_729,                  /* G.729.1, information transfer rate 32 kbit/s 	  */ 
    CODEC_ID_MPEG4_32,             /* MPEG-4 ER AAC-LD, information transfer rate 32 kbit/s 	*/ 
    CODEC_ID_MPEG4_64,             /* MPEG-4 ER AAC-LD, information transfer rate 64 kbit/s 	  */ 
    CODEC_ID_USER_SPEC_64,         /* user specific, information transfer rate 64 kbit/s 	  */ 
} ENUM8(CodedIdentifierType);

typedef enum
{
    SLOT_SIZE_HALF = 0, /* 0 0 0 0 	Half slot; j = 0. 	  */ 
	SLOT_SIZE_LONG_640, /* 0 0 0 1 	Long slot; j = 640    */ 	 
	SLOT_SIZE_LONG_672, /* 0 0 1 0 	Long slot; j = 672    */ 	 
	SLOT_SIZE_FULL,     /* 0 1 0 0 	Full slot 	          */
	SLOT_SIZE_DOUBLE,   /* 0 1 0 1 	Double slot 	      */
} ENUM8(MacSlotSizeType);

typedef struct 
{
    uint8 codec_id;
    uint8 data[2];
} ___linux_packed___ codec_def_t;

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bNegotiationIndicator;
   codec_def_t codecs[0];
} ___linux_packed___ IeCodecListType;

#define LEN_IE_CODEC_LIST( p ) ((( IeCodecListType * ) p )->bInfoLength + 2 )

#define IE_OCTET_EA                                                     0x80

// Service Change octet 3
#define IE_SERVICE_CHANGE_INFO_BANDWIDTH_CHANGE                         0x02
#define IE_SERVICE_CHANGE_INFO_MODULATION_SCHEME_CHANGE                 0x03
#define IE_SERVICE_CHANGE_INFO_BANDWIDTH_PLUS_MODULATION_SCHEME_CHANGE  0x05
#define IE_SERVICE_CHANGE_INFO_BANDWIDTH_OR_MODULATION_SCHEME_CHANGE    0x07
#define IE_SERVICE_CHANGE_INFO_AUDIO_CODEC_CHANGE                       0x0D
#define IE_SERVICE_CHANGE_INFO_CHANGE_MASK                              0x0F

#define IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER                0x00
#define IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER                 0x10
#define IE_SERVICE_CHANGE_INFO_MASTER_SLAVE_MASK                        0x10

// Attributes octet 4
#define IE_SERVICE_CHANGE_MAINTAIN_OLD_CONNECTION                       0x20
#define IE_SERVICE_CHANGE_RELEASE_OLD_CONNECTION                        0x30

#define IE_SERVICE_CHANGE_RESET_STATE_VARIABLES                         0x08

#define IE_SERVICE_CHANGE_INTERRUPT_DATA_TRANSFER                       0x02
#define IE_SERVICE_CHANGE_MAINTAIN_DATA_TRANSFER                        0x03


typedef struct
{
    uint8 bMessageType;
    uint8 bInfoLength;
    uint8 changeMode;
    uint8 attributes;
} ___linux_packed___ IeServiceChangeInfoType;

#endif

/*typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   IdTypeType bIdType;
   uint8 bLength;
}  IeFixedIdHeaderType;
*/

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   uint8 bType;
   uint8 bLength;
   uint8 bPark[5];
} ___linux_packed___ IeFixedIdentityType;


/*

typedef enum
{
   CONFIGURATION_AGENT = 0x00,
   DEFAULT_AGENT       = 0x01,
   DOWNLOADING_AGENT   = 0x02
} ENUM8(PrInfoAgentType);

typedef struct
{
   uint8 bMessageType;
   uint8 bInfoLength;
   DiscriminatorType eDiscriminator;
   PrInfoAgentType ePrInfoAgent;
} ___linux_packed___ PrIeNetworkParameterType;

typedef enum
{
   SET_REQUEST = 0x00,
   SET_CONFIRM = 0x01,
   GET_REQUEST = 0x02,
   GET_CONFIRM = 0x03
} ENUM8(PrimitivIdType);

typedef enum
{
   DOWNLOADING           = 0x00,
   USER_SERVICES         = 0x01,
   NETWORK_SERVICES      = 0x02,
   READ_ONLY_PARAMETERS  = 0x03,
   READ_WRITE_PARAMETERS = 0x04,
   CTA_DEFAULTS          = 0x05
} ENUM8(ClassIdentityType);

typedef enum
{
   PR_RESERVED           = 0x00,
   SET_0                 = 0x00,
   SET_1                 = 0x10,
   SET_2                 = 0x20,
   SET_3                 = 0x30
} ENUM8(SetNumberType);

#define CLASS_IDENTITY_MASK 0x0F
#define SET_NUMBER_MASK     0xF0

#define ERROR_CODE_OK  0x00
#define ERROR_CODE_NOK 0x01
#define ERROR_CODE_NOT_SIGNIFICANT 0x0F

typedef enum
{
   LAST_MESSAGE = 0,
   NEW_MESSAGE_IS_COMMING,
   NOT_SIGNIFICANT
} ENUM8(EndOfTransactionIdType);

typedef enum
{
   USER_SPECIFIC = 0x80
} ENUM8(PrDiscriminatorType);

typedef struct
{
   uint8                  bMessageType;
   uint8                  bInfoLength;
   IeProtDiscType         eProtDiscriminator;
   PrDiscriminatorType    bDiscriminatorType;
   PrimitivIdType         ePrimitivId;
   uint8                  SetNumber_ClassIdentity;
   uint8                  ErrorCodeIdentity;
   EndOfTransactionIdType EndOfTranscationIdentity;
} ___linux_packed___ PrIeConfigIwuToIwuType;

#define IWU_TO_IWU_GET_REQUEST_LENGTH 6


typedef enum
{
   POTS = 0,
   PACKET_DATA = 1,
   ISDN = 2,
   METERED_PULSES = 3,
   V90 = 4
} ENUM8(UserServicesType);

typedef enum
{
   PREFERENTIAL_RFP = 0,
   TRANSMISSION_RELATIVE_LEVEL = 1,
   RECEPTION_RELATIVE_LEVEL = 2
} ENUM8(ReadWriteParametersType);

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value[5];
} ___linux_packed___ PreferentialRFP_Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} ___linux_packed___ UserServicesPotsType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} ___linux_packed___ UserServicesPIsdnType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} ___linux_packed___ UserServicesPacketDataType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} ___linux_packed___ UserServicesMeteredPulsesType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} ___linux_packed___ UserServicesV90Type;

typedef struct
{
   uint8 TypePots;
   uint8 LengthPots;
   uint8 ValuePots;
   uint8 TypePacketData;
   uint8 LengthPacketData;
   uint8 ValuePacketData;
   uint8 TypeIsdn;
   uint8 LengthIsdn;
   uint8 ValueIsdn;
   uint8 TypeMeteredPulse;
   uint8 LengthMeteredPulse;
   uint8 ValueMeteredPulse;
   uint8 TypeV90;
   uint8 LengthV90;
   uint8 ValueV90;
} ___linux_packed___ PrIeUserServicesClassType;

typedef struct
{
   uint8 TypeN1;
   uint8 LengthN1;
   uint8 ValueN1;
   uint8 TypeN2;
   uint8 LengthN2;
   uint8 ValueN2;
   uint8 TypeN4;
   uint8 LengthN4;
   uint8 ValueN4;
   uint8 TypeN5;
   uint8 LengthN5;
   uint8 ValueN5;
   uint8 TypeN8;
   uint8 LengthN8;
   uint8 ValueN8;
   uint8 TypeN9;
   uint8 LengthN9;
   uint8 ValueN9;
   uint8 TypeN11;
   uint8 LengthN11;
   uint8 ValueN11;
   uint8 TypeN12;
   uint8 LengthN12;
   uint8 ValueN12;
   uint8 TypeN13;
   uint8 LengthN13;
   uint8 ValueN13;
   uint8 TypeN15;
   uint8 LengthN15;
   uint8 ValueN15;
   uint8 TypeN17;
   uint8 LengthN17;
   uint8 ValueN17;
   uint8 TypeN18;
   uint8 LengthN18;
   uint8 ValueN18;
   uint8 TypeN20;
   uint8 LengthN20;
   uint8 ValueN20;
   uint8 TypeN21;
   uint8 LengthN21;
   uint8 ValueN21;
   uint8 TypeN26;
   uint8 LengthN26;
   uint8 ValueN26;
   uint8 TypeN28;
   uint8 LengthN28;
   uint8 ValueN28;
} ___linux_packed___ PrIeNetworkServicesClassSet0Type;

typedef struct
{
   uint8 TypeP2;
   uint8 LengthP2;
   uint8 ValueP2;
   uint8 TypeP7;
   uint8 LengthP7;
   uint8 ValueP7;
   uint8 TypeP15;
   uint8 LengtP15;
   uint8 ValueP15;
   uint8 TypeP17;
   uint8 LengthP17;
   uint8 ValueP17;
   uint8 TypeP21;
   uint8 LengthP21;
   uint8 ValueP21;
   uint8 TypeP22;
   uint8 LengthP22;
   uint8 ValueP22;
   uint8 TypeN100;
   uint8 LengthN100;
   uint8 ValueN100;
   uint8 TypeN101;
   uint8 LengthN101;
   uint8 ValueN101;
   uint8 TypeN102;
   uint8 LengthN102;
   uint8 ValueN102;
   uint8 TypeN103;
   uint8 LengthN103;
   uint8 ValueN103;
   uint8 TypeNN104;
   uint8 LengthN104;
   uint8 ValueN104;
   uint8 TypeN105;
   uint8 LengthN105;
   uint8 ValueN105;
   uint8 TypeN106;
   uint8 LengthN106;
   uint8 ValueN106;
   uint8 TypeN107;
   uint8 LengthN107;
   uint8 ValueN107;
   uint8 TypeN108;
   uint8 LengthN108;
   uint8 ValueN108;
   uint8 TypeN109;
   uint8 LengthN109;
   uint8 ValueN109;
} ___linux_packed___ PrIeNetworkServicesClassSet1Type;

typedef struct
{
   uint8 TypeN110;
   uint8 LengthN110;
   uint8 ValueN110;
   uint8 TypeN111;
   uint8 LengthN111;
   uint8 ValueN111;
   uint8 TypeN112;
   uint8 LengtN112;
   uint8 ValueN112;
   uint8 TypenN113;
   uint8 LengthN113;
   uint8 ValueN113;
   uint8 TypeN114;
   uint8 LengthN114;
   uint8 ValueN114;
   uint8 TypeN115;
   uint8 LengthN115;
   uint8 ValueN115;
   uint8 TypeN116;
   uint8 LengthN116;
   uint8 ValueN116;
   uint8 TypeN117;
   uint8 LengthN117;
   uint8 ValueN117;
   uint8 TypeN118;
   uint8 LengthN118;
   uint8 ValueN118;
   uint8 TypeP23;
   uint8 LengthP23;
   uint8 ValueP23;
} ___linux_packed___ PrIeNetworkServicesClassSet2Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 SoftwareVersion[42];
} ___linux_packed___ PrIeReadOnlyParametersClassSet0Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 SoftwareVersion[42];
} ___linux_packed___ PrIeReadOnlyParametersClassSet1Type;


typedef enum
{
   CTA_410 = 1,
   CTA_420 = 2,
   CTA_430 = 3,
   CTU     = 4,
   ATS_A   = 5,
   ATS_I   = 6,
   ATS_D   = 7,
   CTA_110 = 8,
   CTA_210 = 9,
   CTA_240 = 10
} ENUM8(HardwareType);

typedef struct
{
   uint8        TypeHardware;
   uint8        LengthHardware;
   HardwareType eHardwareType;
   uint8 TypeActiveBank;
   uint8 LengthActiveBank;
   uint8 bActiveBank;
} ___linux_packed___ PrIeReadOnlyParametersClassSet2Type;


typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 bPreferentialArr[5];
} ___linux_packed___ PrIeReadWriteParametersClassSet0Type;

typedef struct
{
   uint8 Type_TxRelativeLevel;
   uint8 Length_TxRelativeLevel;
   uint8 Value_TxRelativeLevel;
   uint8 Type_RxRelativeLevel;
   uint8 Length_RxRelativeLevel;
   uint8 Value_RxRelativeLevel;
   uint8 Type_CurrentLimit;
   uint8 Length_CurrentLimit;
   uint8 Value_CurrentLimit;
   uint8 Type_EchoCancelEnable;
   uint8 Length_EchoCancelEnable;
   uint8 Value_EchoCancelEnable;
} ___linux_packed___ Ats_PrIeReadWriteParametersSet0Type;

typedef struct
{
   uint8 Type_Impedance;
   uint8 Length_Impedance;
   uint8 Value_Impedance;
   uint8 Type_RingingFrequency;
   uint8 Length_RingingFrequency;
   uint8 Value_RingingFrequency;
   uint8 Type_MinOnHook;
   uint8 Length_MinOnHook;
//   uint16 Value_MinOnHook;
   uint8 Value_MinOnHook_LSB;
   uint8 Value_MinOnHook_MSB;
   uint8 Type_MinOffHook;
   uint8 Length_MinOffHook;
//   uint16 Value_MinOffHook;
   uint8 Value_MinOffHook_LSB;
   uint8 Value_MinOffHook_MSB;
   uint8 Type_MinTimeBetweenDigit;
   uint8 Length_MinTimeBetweenDigit;
//   uint16 Value_MinTimeBetweenDigit;
   uint8 Value_MinTimeBetweenDigit_LSB;
   uint8 Value_MinTimeBetweenDigit_MSB;
   uint8 Type_MaxCallDuration;
   uint8 Length_MaxCallDuration;
   uint8 Value_MaxCallDuration;
   uint8 Type_PowerDownDuration;
   uint8 Length_PowerDownDuration;
   uint8 Value_PowerDownDuration;
   uint8 Type_MeteredPulseFrequency;
   uint8 Length_MeteredPulseFrequency;
   uint8 Value_MeteredPulseFrequency;
   uint8 Type_InterMeteredPulseMinDuration;
   uint8 Length_InterMeteredPulseMinDuration;
//   uint16 Value_InterMeteredPulseMinDuration;
   uint8 Value_InterMeteredPulseMinDuration_LSB;
   uint8 Value_InterMeteredPulseMinDuration_MSB;
} ___linux_packed___ Ats_PrIeReadWriteParametersSet1Type;

typedef struct
{
   uint8 Type_MeteredPulseMinDuration;
   uint8 Length_MeteredPulseMinDuration;
//   uint16 Value_MeteredPulseMinDuration;
   uint8 Value_MeteredPulseMinDuration_LSB;
   uint8 Value_MeteredPulseMinDuration_MSB;
   uint8 Type_InterPulseLineReversalMinDuration;
   uint8 Length_InterPulseLineReversalMinDuration;
//   uint16 Value_InterPulseLineReversalMinDuration;
   uint16 Value_InterPulseLineReversalMinDuration_LSB;
   uint16 Value_InterPulseLineReversalMinDuration_MSB;
   uint8 Type_PulseLinePolarityReversalMinDuration;
   uint8 Length_PulseLinePolarityReversalMinDuration;
//   uint16 Value_PulseLinePolarityReversalMinDuration;
   uint8 Value_PulseLinePolarityReversalMinDuration_LSB;
   uint8 Value_PulseLinePolarityReversalMinDuration_MSB;
   uint8 Type_PulseNotificationAdvanceTiming;
   uint8 Length_PulseNotificationAdvanceTiming;
   uint8 Value_PulseNotificationAdvanceTiming;
   uint8 Type_InitialRingPulseDuration;
   uint8 Length_InitialRingPulseDuration;
   uint8 Value_InitialRingPulseDuration;
   uint8 Type_DisconnectionToneFrequency;
   uint8 Length_DisconnectionToneFrequency;
//   uint16 Value_DisconnectionToneFrequency_Freq;
   uint8 Value_DisconnectionToneFrequency_Freq_LSB;
   uint8 Value_DisconnectionToneFrequency_Freq_MSB;
//   uint16 Value_DisconnectionToneFrequency_ON;
   uint8 Value_DisconnectionToneFrequency_ON_LSB;
   uint8 Value_DisconnectionToneFrequency_ON_MSB;
//   uint16 Value_DisconnectionToneFrequency_OFF;
   uint8 Value_DisconnectionToneFrequency_OFF_LSB;
   uint8 Value_DisconnectionToneFrequency_OFF_MSB;
   uint8 Type_UserIsolationToneFrequency;
   uint8 Length_UserIsolationToneFrequency;
//   uint16 Value_UserIsolationToneFrequency_Freq;
   uint16 Value_UserIsolationToneFrequency_Freq_LSB;
   uint16 Value_UserIsolationToneFrequency_Freq_MSB;
//   uint16 Value_UserIsolationToneFrequency_ON;
   uint16 Value_UserIsolationToneFrequency_ON_LSB;
   uint16 Value_UserIsolationToneFrequency_ON_MSB;
//   uint16 Value_UserIsolationToneFrequency_OFF;
   uint16 Value_UserIsolationToneFrequency_OFF_LSB;
   uint16 Value_UserIsolationToneFrequency_OFF_MSB;
   uint8 Type_LoopDisconnectDiallingPattern;
   uint8 Length_LoopDisconnectDiallingPattern;
   uint8 Value_LoopDisconnectDiallingPattern_MinOpen;
   uint8 Value_LoopDisconnectDiallingPattern_MaxOpen;
   uint8 Value_LoopDisconnectDiallingPattern_MinClosed;
   uint8 Value_LoopDisconnectDiallingPattern_MaxClosed;
   uint8 Type_RecallButtonPattern;
   uint8 Length_RecallButtonPattern;
//   uint16 Value_RecallButtonPattern_Min;
   uint8 Value_RecallButtonPattern_Min_LSB;
   uint8 Value_RecallButtonPattern_Min_MSB;
//   uint16 Value_RecallButtonPattern_Max;
   uint8 Value_RecallButtonPattern_Max_LSB;
   uint8 Value_RecallButtonPattern_Max_MSB;
   uint8 Type_DiallingMode;
   uint8 Length_DiallingMode;
   uint8 Value_DiallingMode;
} ___linux_packed___ Ats_PrIeReadWriteParametersSet2Type;

typedef struct
{
   uint8 Type_BellPattern0;
   uint8 Length_BellPattern0;
   uint8 Value_BellPattern0_On1;
   uint8 Value_BellPattern0_Off1;
   uint8 Value_BellPattern0_On2;
   uint8 Value_BellPattern0_Off2;

   uint8 Type_BellPattern1;
   uint8 Length_BellPattern1;
   uint8 Value_BellPattern1_On1;
   uint8 Value_BellPattern1_Off1;
   uint8 Value_BellPattern1_On2;
   uint8 Value_BellPattern1_Off2;

   uint8 Type_BellPattern2;
   uint8 Length_BellPattern2;
   uint8 Value_BellPattern2_On1;
   uint8 Value_BellPattern2_Off1;
   uint8 Value_BellPattern2_On2;
   uint8 Value_BellPattern2_Off2;

   uint8 Type_BellPattern3;
   uint8 Length_BellPattern3;
   uint8 Value_BellPattern3_On1;
   uint8 Value_BellPattern3_Off1;
   uint8 Value_BellPattern3_On2;
   uint8 Value_BellPattern3_Off2;

   uint8 Type_BellPattern4;
   uint8 Length_BellPattern4;
   uint8 Value_BellPattern4_On1;
   uint8 Value_BellPattern4_Off1;
   uint8 Value_BellPattern4_On2;
   uint8 Value_BellPattern4_Off2;

   uint8 Type_BellPattern5;
   uint8 Length_BellPattern5;
   uint8 Value_BellPattern5_On1;
   uint8 Value_BellPattern5_Off1;
   uint8 Value_BellPattern5_On2;
   uint8 Value_BellPattern5_Off2;

   uint8 Type_BellPattern6;
   uint8 Length_BellPattern6;
   uint8 Value_BellPattern6_On1;
   uint8 Value_BellPattern6_Off1;
   uint8 Value_BellPattern6_On2;
   uint8 Value_BellPattern6_Off2;

   uint8 Type_BellPattern7;
   uint8 Length_BellPattern7;
   uint8 Value_BellPattern7_On1;
   uint8 Value_BellPattern7_Off1;
   uint8 Value_BellPattern7_On2;
   uint8 Value_BellPattern7_Off2;
} ___linux_packed___ Ats_PrIeReadWriteParametersSet3Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 ValueArr[1];
} ___linux_packed___ TypeLengthValuesType;

typedef enum
{
   UNKNOW_IDENTIFIER                = 0x00,
   OUT_OF_RANGE                     = 0x01,
   IDENTIFIER_CAN_NOT_BE_MODIFIED   = 0x02,
   WRONG_LENGTH                     = 0x03
} ENUM8(ErrorType);

typedef struct
{
   uint8     Type;
   uint8     Length;
   ErrorType Error;
} ___linux_packed___ TypeLengthErrorType;

typedef enum
{
   N1 = 0,
   N2 = 1,
   N4 = 2,
   N5 = 3,
   N8 = 4,
   N9 = 5,
   N11 = 6,
   N12 = 7,
   N13 = 8,
   N15 = 9,
   N17 = 10,
   N18 = 11,
   N20 = 12,
   N21 = 13,
   N26 = 14,
   N28 = 15
} ENUM8(NetworkServicesSet0Type);

typedef enum
{
   P2 = 16,
   P7 = 17,
   P15 = 18,
   P17 = 19,
   P21 = 20,
   P22 = 21,
   N100 = 22,
   N101 = 23,
   N102 = 24,
   N103 = 25,
   N104 = 26,
   N105 = 27,
   N106 = 28,
   N107 = 29,
   N108 = 30,
   N109 = 31
} ENUM8(NetworkServicesSet1Type);

typedef enum
{
   N110 = 32,
   N111 = 33,
   N112 = 34,
   N113 = 35,
   N114 = 36,
   N115 = 37,
   N116 = 38,
   N117 = 39,
   N118 = 40,
   P23  = 41
} ENUM8(NetworkServicesSet2Type);

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Value;
} NetworkServicesSet2P23Type;

typedef enum
{
   TX_RELATIVE_LEVEL  = 1,
   RX_RELATIVE_LEVEL  = 2,
   MAX_CURRENT        = 3,
   ECHO_CANCEL_ENABLE = 4
} ENUM8(AtsA_ReadWriteParametersSet0Type);

typedef AtsA_ReadWriteParametersSet0Type AtsI_ReadWriteParametersSet0Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 TxRelativeLevel;
} ___linux_packed___ TxRelativeLevelType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 RxRelativeLevel;
} ___linux_packed___ RxRelativeLevelType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 CurrentLimit;
} ___linux_packed___ CurrentLimitType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 EchoCancellationEnable;
} ___linux_packed___ EchoCancellationEnableType;


typedef enum
{
   Z_LINE                     = 5,
   RINGING_FREQUENCY          = 6,
   MIN_ON_HOOK_DETECTION_TIME = 8,
   MIN_OFF_HOOK_DETECT_TIME   = 9,
   MIN_TIME_BETWEEN_DIGITS    = 10,
   MAX_CONVERSATION_TIME      = 11,
   POWER_DOWN_DURATION        = 12,
   METER_PULSE_FREQ           = 13,
   INTER_METER_PULSE_DURATION = 14
} ENUM8(AtsA_ReadWriteParametersSet1Type);

typedef AtsA_ReadWriteParametersSet1Type AtsI_ReadWriteParametersSet1Type;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 Impedance;
} ___linux_packed___ ImpedanceType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 RingingFrequency;
} ___linux_packed___ RingingFrequencyType;

typedef struct
{
   uint8 Type;
   uint8 Length;
   uint8 MinOnHookDetectionTime;
} ___linux_packed___ MinOnHookDetectionTimeType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 MinOffHookDetectionTime;
} ___linux_packed___ MinOffHookDetectionTimeType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 MinTimeBetwweenDigits;
} ___linux_packed___ MinTimeBetwweenDigitsType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 MaxConversationTime;
} ___linux_packed___ MaxConversationTimeType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 PowerDownDuration;
} ___linux_packed___ PowerDownDurationType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 MeterPulseFreq;
} ___linux_packed___ MeterPulseFreqType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 InterMeterPulseDuration;
} ___linux_packed___ InterMeterPulseDurationType;


typedef enum
{
   METER_PULSE_MIN_DURATION         = 15,
   INTER_METER_PULSE_MIN_DURATION   = 16,
   POLARITY_REVERSAL_MIN_DURATION   = 17,
   PULSE_NOT_ADVANCE_TIMING         = 18,
   INITIAL_RING_DURATION            = 19,
   DISCON_TONE_FREQ                 = 20,
   USER_ISOLATION_FREQ              = 21,
   LOOP_DISCONNECT_PATTERN          = 22,
   RECALL_BUTTON_PATTERN            = 23,
   DIALLING_MODE                    = 24
} ENUM8(AtsA_ReadWriteParametersSet2Type);

typedef AtsA_ReadWriteParametersSet2Type AtsI_ReadWriteParametersSet2Type;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 MeterPulseMinDuration;
} ___linux_packed___ MeterPulseMinDurationType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 InterMeterPulseMinDuration;
} ___linux_packed___ InterMeterPulseMinDurationType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 PolarityReversalMinDuration;
} ___linux_packed___ PolarityReversalMinDurationType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  PulseNotificationAdvanceTiming;
} ___linux_packed___ PulseNotificationAdvanceTimingType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  InitialRingPulseDuration;
} ___linux_packed___ InitialRingPulseDurationType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  Freq;
   uint8  On;
   uint8  Off;
} ___linux_packed___ DisconnectToneType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  Freq;
   uint8  On;
   uint8  Off;
} ___linux_packed___ UserIsolationToneType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  MinOpen;
   uint8  MaxOpen;
   uint8  MinClosed;
   uint8  MaxClosed;
} ___linux_packed___ LoopDisconnectDiallingPatternType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 Min;
   uint16 Max;
} ___linux_packed___ RecallButtonPatternType;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint8  Mode;
} ___linux_packed___ DiallingModeType;

typedef enum
{
   R_W_BELL_PATTERN_0         = 25,
   R_W_BELL_PATTERN_1         = 26,
   R_W_BELL_PATTERN_2         = 27,
   R_W_BELL_PATTERN_3         = 28,
   R_W_BELL_PATTERN_4         = 29,
   R_W_BELL_PATTERN_5         = 30,
   R_W_BELL_PATTERN_6         = 31,
   R_W_BELL_PATTERN_7         = 32
} ENUM8(AtsA_ReadWriteParametersSet3Type);

typedef AtsA_ReadWriteParametersSet3Type AtsI_ReadWriteParametersSet3Type;

typedef struct
{
   uint8  Type;
   uint8  Length;
   uint16 On1;
   uint16 Off1;
   uint16 On2;
   uint16 Off2;
} ___linux_packed___ BellPatternType;

typedef struct
{
   uint8 CurrentPowerDefaultValue_MSB;
   uint8 CurrentPowerDefaultValue_LSB;
   uint8 TemporaryPowerDefaultValue_MSB;
   uint8 TemporaryPowerDefaultValue_LSB;
   uint8 CurrentBatteryDefaultValue_MSB;
   uint8 CurrentBatteryDefaultValue_LSB;
   uint8 TemporaryBatteryDefaultValue_MSB;
   uint8 TemporaryBatteryDefaultValue_LSB;
   uint8 CurrentSubscriberLineDefaultValue_MSB;
   uint8 CurrentSubscriberLineDefaultValue_LSB;
   uint8 TemporarySubscriberLineDefaultValue_MSB;
   uint8 TemporarySubscriberLineDefaultValue_LSB;
   uint8 CurrentBoardDefaultValue_MSB;
   uint8 CurrentBoardDefaultValue_LSB;
   uint8 TemporaryBoardDefaultValue_MSB;
   uint8 TemporaryBoardDefaultValue_LSB;
   uint8 CurrentRadioLinkDefaultValue_MSB;
   uint8 CurrentRadioLinkDefaultValue_LSB;
   uint8 TemporaryRadioLinkDefaultValue_MSB;
   uint8 TemporaryRadioLinkDefaultValue_LSB;
} ___linux_packed___ DefaultInformationType;

#define NO_FAULT              0x00
#define POWER_FAULT           0x01
#define BATTERY_FAULT         0x01
#define SUBSCRIBER_LINE_FAULT 0x01
#define BOARD_FAULT           0x01
#define RADIO_LINK_FAULT      0x02

*/

// some additional types
#if !defined( BYTE)
    #define BYTE unsigned char
#endif

#if !defined( WORD)
    #define WORD unsigned short
#endif

#if !defined( DWORD)
    #define DWORD unsigned long
#endif

#define PROCESS_ADV_INFOELE

#define IE_INFORMATION_SOURCE_UNDEFINED                         0
#define IE_INFORMATION_SOURCE_CALL_CONTROL                      1
#define IE_INFORMATION_SOURCE_MOBILITY_MANAGEMENT               2

#define IE_TRAILER_MESSAGE_DIRECTION_NONE                       0
#define IE_TRAILER_MESSAGE_DIRECTION_INBOUND                    1
#define IE_TRAILER_MESSAGE_DIRECTION_OUTBOUND                   2

#define IE_SCAN_STRUCTURE_TYPE_SINGLE_OCTET                     0
#define IE_SCAN_STRUCTURE_TYPE_DOUBLE_OCTET                     1
#define IE_SCAN_STRUCTURE_TYPE_VARIABLE_LENGTH                  2

#define IE_SCAN_OK                                              0
#define IE_SCAN_INVALID_PARAMETER                               1
#define IE_SCAN_NOT_FOUND                                       2
#define IE_SCAN_LENGTH_INTEGRITY_FAILURE                        3
#define IE_SCAN_NO_NEGOTIATION                                  4

#define IE_SYNTH_INDEX_APPEND                                   0xFFFF

#define IE_SYNTH_OK                                             0
#define IE_SYNTH_INVALID_PARAMETER                              1
#define IE_SYNTH_UNSUPPORTED_MODE                               2
#define IE_SYNTH_LENGTH_FAILURE                                 3

WORD  IE_GetInfoElementTotalLength( BYTE *ieElementPtr);
DWORD IE_GetInfoElementByIndex( WORD ieIndex,
                                BYTE *ieBufferPtr,
                                WORD ieBufferLength,
                                BYTE **ieElementPtr,
                                WORD *ieElementValidGivenLength,
                                BYTE *ieElementType,
                                WORD *ieElementStructureType,
                                BYTE **ieElementContentPtr,
                                WORD *ieElementContentValidGivenLength,
                                WORD *ieElementContentInheritAnnouncedLength);
DWORD IE_GetInfoElementByElementType( BYTE ieElementTypeRequested,
                                      BYTE *ieBufferPtr,
                                      WORD ieBufferLength,
                                      BYTE **ieElementPtr,
                                      WORD *ieElementValidGivenLength,
                                      BYTE **ieElementContentPtr,
                                      WORD *ieElementContentValidGivenLength,
                                      WORD *ieElementContentInheritAnnouncedLength);

DWORD IE_CodecList_GetCodecByIndex( WORD        codecIndex,
                                    BYTE        *ieCodecListBufferPtr,
                                    WORD        ieCodecListBufferLength,
                                    BYTE        *negotiationIndicatorOctet,
                                    codec_def_t **codecEntryPtr,
                                    WORD               *codecEntryValidGivenLength);
DWORD IE_CodecList_GetCompatibleCodec( WORD        ieCompatibleIndex,
                                       BYTE        *ieFirstCodecListBufferPtr,
                                       WORD        ieFirstCodecListBufferLength,
                                       BYTE        *ieSecondCodecListBufferPtr,
                                       WORD        ieSecondCodecListBufferLength,
                                       codec_def_t **firstCompatibleCodecEntryPtr);

DWORD IE_InsertInfoElementByIndex( WORD ieIndex,
                                   BYTE *ieBufferPtr,
                                   WORD *ieBufferLengthCurrent,
                                   WORD ieBufferLengthMax,
                                   BYTE *ieNewElementPtr,
                                   BYTE **ieNewElementPtrInplace);

DWORD IE_CheckInfoElementBuffer( WORD  ieInformationSource,
                                 WORD  ieTrailerMessageDirection,
                                 BYTE  ieTrailerMessageType,
                                 DWORD associatedContext,
                                 BYTE  *ieBufferPtr,
                                 WORD  ieBufferLength);

#endif
