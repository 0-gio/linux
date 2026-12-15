/****************************************************************************
*  Program/file: RDBG.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: Debug
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Remote debugging functions, eeprom communication etc.
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LHJ1  $
$Date:   24 Feb 2004 17:38:12  $
$Revision:   1.9  $
$Modtime:   24 Feb 2004 15:29:42  $

*/

#ifndef __RDBG_H
#define __RDBG_H

extern uint8 XDATA TestModeFlag;

#ifndef RDBG_DATA_TYPE
#define RDBG_DATA_TYPE XDATA
#endif


/* Public routines ************************************************************/

// mailtrace functions
//extern void rdbg_LogRemoteMail(uint8 bSender, uint8 bReceiver, uint16 bLength, uint8 *bPacket, PrimitiveType Primitiv);
extern uint8 rdbg_LogRemoteMail(uint8 bSender, uint8 bReceiver, uint16 bLength, uint8 *bPacket, PrimitiveType Primitiv);
extern void  rdbg_LogRemoteStartTimer(uint16 bTimerId, uint8 bTaskId, uint16 wTime);
extern void  rdbg_LogRemoteStopTimer(uint16 bTimerId, uint8 bTaskId );
extern void  rdbg_LogComment(const char *format, ...);

extern void  rdbg_SendMessage(PrimitiveType Primitiv);

// Common data for XBC trace (A-field trace and BMC status trace).
#define XBC_TRACE_A_FIELD                   0x01
#define XBC_TRACE_BMC_STATUS                0x02
#define XBC_TRACE_BMC_STATUS_MULTI_BEARER   0x04
extern volatile uint8 XDATA bXbcTraceRun;


// Log bmc status.
//extern volatile uint8 bBmcTraceRun;
#ifdef LOG_MAC_BMC_STATUS_MULTI_BEARER
extern void rdbg_LogBmcStatus(uint8 bChannel, uint8 bRssi, uint8 bCrc, uint8 bPhase, uint8 bCrcB9B4, uint8 bFrequency, uint8 bDC, uint8 bTap_SlErr);
#else
extern void rdbg_LogBmcStatus(uint8 bRssi, uint8 bCrc, uint8 bPhase, uint8 bCrcB9B4, uint8 bFrequency, uint8 bDC, uint8 bTap_SlErr);
#endif
#define BMC_TRACE_RSSI       0x01
#define BMC_TRACE_CRC        0x02
#define BMC_TRACE_CRC_B9B4   0x04
#define BMC_TRACE_PHASE      0x08
#define BMC_TRACE_FREQ       0x10
#define BMC_TRACE_DC         0x20
#define BMC_TRACE_TAP_SL_ERR 0x40
#define BMC_TRACE_TX_POWER   0x80

#ifdef LOG_MAC_BMC_STATUS_MULTI_BEARER
   #define LOG_DATA_SIZE   50
#else
   #define LOG_DATA_SIZE   20
#endif
extern uint8 XDATA bBmcLogData[LOG_DATA_SIZE];
extern volatile uint8 XDATA bBmcLogIndex;
extern volatile uint8 XDATA bBmcTraceProgram;
extern volatile uint8 XDATA bBmcTraceTask;
extern volatile uint8 XDATA bBmcTraceLength;
extern volatile uint8 XDATA bBmcTraceMask;
extern volatile uint8 XDATA bBmcTraceCounter;



extern void TbHandleTaskInit(void);
extern void TbHandleTask(uint8 *MailPtr);
#ifdef PRODUCT_TEST
  extern void ProductTestHandler(uint8 *MailPtr);
#endif


/* Public variables ***********************************************************/

// Mailtrace variables:
#ifndef NUMBER_OF_LOG_PRIMITIVES
   #define NUMBER_OF_LOG_PRIMITIVES   15
#endif

extern uint8 XDATA  rdbg_bMailtraceProgramId;
extern uint8 XDATA  rdbg_bMailtraceTaskId;
extern uint8 XDATA  rdbg_bMailtraceRun;
extern uint8 XDATA  rdbg_bTraceCounter;
extern uint8 XDATA  rdbg_bMailtraceOptions[NULL_TASK];
extern PrimitiveType RDBG_DATA_TYPE rdbg_bPrimitivesLog[NUMBER_OF_LOG_PRIMITIVES + 1];
extern PrimitiveType RDBG_DATA_TYPE rdbg_bPrimitivesExclude[NUMBER_OF_LOG_PRIMITIVES + 1];
#define RDBG_INPUT_MAIL  0x01
#define RDBG_OUTPUT_MAIL 0x02
#define RDBG_TIMER       0x04
#define RDBG_COMMENT     0x08
#define RDBG_STATELOG    0x10
extern void rdbg_StopMailtrace(void);

extern uint8 bRdbgPrintfRun;

// Module test variables
extern uint8 XDATA rdbg_bModuleTest;
extern uint8 XDATA rdbg_bTestedTask;
extern uint8 XDATA rdbg_bModuleTestProgramId;

// Mac frame log variables
#define AFIELD_DATA_FP_RX           0x00
#define AFIELD_DATA_FP_TX           0x01
#define AFIELD_DATA_PP_RX           0x02
#define AFIELD_DATA_PP_TX           0x03
#define A_B_FULL_SLOT_DATA_FP_RX    0x04
#define A_B_FULL_SLOT_DATA_FP_TX    0x05
#define A_B_FULL_SLOT_DATA_PP_RX    0x06
#define A_B_FULL_SLOT_DATA_PP_TX    0x07
#define A_B_DOUBLE_SLOT_DATA_FP_RX  0x08
#define A_B_DOUBLE_SLOT_DATA_FP_TX  0x09
#define A_B_DOUBLE_SLOT_DATA_PP_RX  0x0A
#define A_B_DOUBLE_SLOT_DATA_PP_TX  0x0B
#ifdef A_TRACE_EXTENDED_FREQ
extern void rdbg_LogAfields(uint8 bSlot, uint8 bCarrier, uint8 bFrameNumber, uint8 *bMultiFrameNumber, uint8 *bFrame, uint8 bType, uint8 bRssi);
extern void rdbg_LogAfieldsSearch(uint8 bSlot, uint8 bCarrier, uint8 bFrameNumber, uint8 *bMultiFrameNumber, uint8 XDATA *bFrame, uint8 bType, uint8 bRssi);
#else
extern void rdbg_LogAfields(uint8 bChannel, uint8 bFrameNumber, uint8 *bMultiFrameNumber, uint8 *bFrame, uint8 bType, uint8 bRssi);
extern void rdbg_LogAfieldsSearch(uint8 bChannel, uint8 bFrameNumber, uint8 *bMultiFrameNumber, uint8 XDATA *bFrame, uint8 bType, uint8 bRssi);
#endif
//extern void rdbg_LogA_B_fields(uint8 bChannel, uint8 bFrameNumber, uint8 *bMultiFrameNumber, uint8 *bFrame, uint8 *bBfield, uint8 bType);
//extern volatile uint8 bAfieldLog;
extern volatile uint8 XDATA bAfieldNtExcludeCounter;
extern volatile uint8 XDATA bAfieldLogAllCounter;
#define A_TRACE_NT_LOG_AFTER_NT   6

#ifndef RDBG_A_TRACE_NT_AFTER_MT_CNT
#define RDBG_A_TRACE_NT_AFTER_MT_CNT 10
#endif
#ifdef RDBG_PRINTF
   extern void rdbg_Printf(const char *format, ...);
#endif

extern const char CODE RdbgLinkDate[];
extern const char CODE RdbgLinkTime[];
extern const uint8 CODE SWVersion[5]; 


#endif

