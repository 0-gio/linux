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

$Author:   lhj  $
$Date:   22 Nov 2005 21:19:56  $
$Revision:   1.5  $
$Modtime:   22 Nov 2005 20:37:36  $

*/


#ifndef FP_CSF_H
#define FP_CSF_H



extern void FpCcfTaskInit(void);
#ifdef CPU_8051
extern void FpCcfTask(void);
#else
extern void FpCcfTask(uint8 *MailPtr);
#endif

extern uint8 XDATA rfpi[5];
extern uint8 XDATA fmid[2];                       // Fixed Mac ID, equals 12 LSB of RFPI, aligned left


// Flags.
#define CCF_FLAGS_CS_RX                0x01     // Don't change the value.
#define CCF_FLAGS_CS_TX                0x02
#define CCF_FLAGS_ENCRYPTION_ACTIVE    0x10
#define CCF_FLAGS_ADVANCED_CONNECTION  0x20
#ifdef PROTOCOL_SUSPEND_CONNECTION
#define CCF_FLAGS_SUSPEND_CONNECTION   0x40
#endif

// The states in the CCF state machine.
typedef enum
{
   STATE_CCF_UNUSED,
   STATE_CCF_ACTIVE,
   STATE_CCF_HANDOVER
} state_CcfStateType;

#ifdef undef
typedef struct
{
   uint8 bNumberOfSegments;
   uint8 *bDataPtr;
} ___linux_packed___ CfDataType;

typedef union
{
   uint8 bCsSegment[5];
   CfDataType CfData;
} ___linux_packed___ CDataType;

typedef struct
{
   state_CcfStateType State;
   uint8 bCcfFlags;
   CDataType  CData;

//   uint8 bChannel;
//   uint8 bHandoverChannel;
   uint8 bSlot;
   uint8 bCarrier;
   uint8 bHandoverSlot;
   uint8 bHandoverCarrier;
   uint8 bQuality;
   #ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
      uint8 bHandoverQuality;
      uint8 KeepDualSlot;
   #endif

   #ifdef CONNECTION_HANDOVER_SUPPORT
      uint8 bConnectionHandoverSlot;
   #endif

   // Audio handling.
   uint8 bRxAudioBuffer;
   uint8 bTxAudioBuffer;
   uint8 bConnectedTo;
} ___linux_packed___ FpCcfDataType;

extern FpCcfDataType XDATA FpCcfData[PROJCFG_FP_CCF_INSTANCES];
#endif


#ifndef PAGING_BUFFER_SIZE
   #define PAGING_BUFFER_SIZE   6
#endif

typedef struct
{
   uint8 bSduArr[3];   // The paging message
   uint8 Attempts;         // Number of pagings
} ___linux_packed___ PagingEntryType;
extern PagingEntryType XDATA PagingMap[PAGING_BUFFER_SIZE];

extern uint8 XDATA PagingInputPtr;
extern uint8 XDATA PagingOutputPtr;


typedef struct
{
   #ifdef PROTOCOL_PAGE_REPETITION
   uint8 bNumberOfTransmissions;
   uint8 bNumberOfFragments2;
   #endif
   uint8 bNumberOfFragments;
   uint8 bData[30];
} ___linux_packed___ LongPageType;

extern LongPageType XDATA LongPageBuffer;




extern uint8 XDATA bFixedPartCap[5];


// Mail definitions.
/*typedef struct
{
  PrimitiveType  Primitive;
  uint8          Mcei;
  uint8          Channel;
  uint8          Quality;
//  uint8          RssiLevel;
} ___linux_packed___ BearerQualityIndType;
*/

#ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
   #ifdef _2_4_GHZ_
      #define QUALITY_COUNT_NUMBER    (FREQ_HOP_NUF+1)  // one extra cycle to make sure it is cyclic into the frequencies
   #else
      #define QUALITY_COUNT_NUMBER    50
   #endif
   #define MUL_QUAL_TIMES_FACTOR      2
   #define KEEP_DUAL_SLOT_TIMES_INIT  2
   #define KEEP_DUAL_SLOT_TIMES      10
#endif

#define Q2PATT 0x01
#define Q1PATT 0x10
#define NOBFIELDPATT  0x0e
#define IN_BFIELDPATT 0x00


#ifdef PROTOCOL_RF_POWER_CONTROL
   extern boolean fFullPower;
   extern boolean fDummyLowPower;
#endif


#ifdef PROTOCOL_DUAL_SLOT_DIVERSITY
   extern boolean bsccf_AllowDualSlot(void);
#endif

#ifdef PROTOCOL_ESCAPE_PT
   extern uint8 fp_csf_bEscapePtArr[2];
#endif

#ifdef PROTOCOL_ESCAPE_BROADCAST
   extern uint8 fp_csf_bSendEscape;
   extern uint8 fp_csf_bEscapeBroadcastData[5];
#endif

#ifdef PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE
   extern _BIT bRepeaterConnected;
   extern uint8 XDATA bRepeaterControl;
#endif

#endif
