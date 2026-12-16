/****************************************************************************
*  Program/file: IRtxEai.h
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LKA
*
*  MODULE: RTX Embedded Access Protocol Interface (RtxEai)
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*  DESCRIPTION:
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   LKA  $
$Date:   Apr 22 2004 10:58:52  $
$Revision:   1.16  $
$Modtime:   Apr 22 2004 10:45:16  $
$Archive:   J:/sw/Modules/Interfaces/RtxEai/vcs/IRtxEai.h_v  $

*/

#ifndef IRTX_EAI_H
#define IRTX_EAI_H

/****************************************************************************
*                               Include files
****************************************************************************/
#include <RtxEaiCfg.h>
#include <stdarg.h>

/****************************************************************************
*                              Macro definitions
****************************************************************************/


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#define RTX_EAI_LOG_INPUT_MAIL     0x01
#define RTX_EAI_LOG_OUTPUT_MAIL    0x02
#define RTX_EAI_LOG_TIMERS         0x04
#define RTX_EAI_LOG_HEAP           0x08
#define RTX_EAI_LOG_TASK_FUNCTIONS 0x10
#define RTX_EAI_LOG_PRINTF         0x20

// The following defines bit values that can be used to set the GraphConfig 
// parameter to RtxEaiAddGraphEx():
#define RTX_EAI_AG_CONFIG_AUTO_SCALE BIT0
#define RTX_EAI_AG_CONFIG_X_PC_TIME  BIT1
#define RTX_EAI_AG_CONFIG_X_LINE0    BIT2

// The following defines bit values that can be used to set the Options 
// parameter to RtxEaiAddGraphEx():
#define RTX_EAI_AG_OPTION_SIGNED BIT0

// The following defines bit values that can be used to set the Options 
// parameter to RtxEaiAddLineToGraphEx():
#define RTX_EAI_ALTG_OPTION_FORCE_SIGNED   BIT0
#define RTX_EAI_ALTG_OPTION_FORCE_UNSIGNED BIT1
#define RTX_EAI_ALTG_OPTION_PLOT_DOTS      BIT2
#define RTX_EAI_ALTG_OPTION_PLOT_STAIRS    BIT3
#define RTX_EAI_ALTG_OPTION_PLOT_BINARY    BIT4

/****************************************************************************
*                           Global variables/const
****************************************************************************/
#ifdef RTX_EAI_LOG_TRACE_SUPPORT
  extern uint8 RtxEaiLogOptions[RTX_EAI_NO_OF_TASKS];
  #ifdef RTX_EAI_NO_OF_LOG_PRIMITIVES
  extern uint16 RtxEaiLogPrimitives[RTX_EAI_NO_OF_LOG_PRIMITIVES+1];
  #endif
  #ifdef RTX_EAI_NO_OF_EXCLUDE_PRIMITIVES
  extern uint16 RtxEaiExcludePrimitives[RTX_EAI_NO_OF_EXCLUDE_PRIMITIVES+1];
  #endif
  extern boolean RtxEaiTraceStarted;
  extern uint8 RtxEaiTraceProgramId;
  extern uint8 RtxEaiTraceTaskId;
#endif
  
/****************************************************************************
*                             Function prototypes
****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
*  FUNCTION: RtxEaiInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to initialise the RtxEai module.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiInit(void);
#else
#define RtxEaiInit()
#endif

/****************************************************************************
*  FUNCTION: RtxEaiTerminate
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to terminate the RtxEai module.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiTerminate(void);
#else
#define RtxEaiTerminate()
#endif

/****************************************************************************
*  FUNCTION: RtxEaiKick
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function can be used to kick the RTX EAI interface. This
*               can e.g. be used to kick the HW driver to deliver received
*               data to the RTX EAI module.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiKick(void);
#else
#define RtxEaiKick()
#endif

/****************************************************************************
*  FUNCTION: RtxEaicommandHandler
*
*  INPUTS  : ProgramId: the ID of the mail originator
*            MailPtr
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function can be used by the application to forward a EAP
*               message to the RtxEai module.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiCommandHandler(uint8 ProgramId, const uint8* MailPtr);
#else
#define RtxEaiCommandHandler(ProgramId, MailPtr)
#endif

// "RtxEai Buffer API"
/****************************************************************************
*  FUNCTION: RtxEaiGetBuffer
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Size specifies the requested buffer size.
*  OUTPUTS : none.
*  RETURNS : pointer to the buffer allocated (points to message part of EAP
*            packet). NULL is returned if the TX buffer is full.
*
*  DESCRIPTION: This function is used to allocate an TX buffer. The RtxEai is
*               responsible for the EAP framing. This function can be used to
*               send any EAP packet from any task in the system.
*               This function is e.g. used in the Bluetooth systems to send
*               debug information generated by the RTX Bluetooth Core to the
*               host.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
uint8 *RtxEaiGetBuffer(uint8 ProgramId, uint8 TaskId, uint16 Size);
#else
#define RtxEaiGetBuffer(ProgramId, TaskId, Size) NULL
#endif

/****************************************************************************
*  FUNCTION: RtxEaiDeliverBuffer()
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to send a buffer allocated by the
*               RtxEaiGetBuffer() function.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiDeliverBuffer(uint8 *p);
#else
#define RtxEaiDeliverBuffer(p)
#endif

// "RtxEai Message API"
/****************************************************************************
*  FUNCTION: RtxEaiSendMessage()
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Primitive holds the message id.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a messages (primitive only). 
*               The RtxEai module is responsible for the EAP framing. 
*               This function can be used to send a message from any task in 
*               the system.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiSendMessage(uint8 ProgramId, uint8 TaskId, uint16 Primitive);
#else
#define RtxEaiSendMessage(ProgramId, TaskId, Primitive) 
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendMail()
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            MailPtr holds pointer to the mail.
*            MailSize holds the length of the mail.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a mail from the target to a host
*               application. 
*               The RtxEai module is responsible for the EAP framing but the 
*               calling task is responsible for the mail formatting. 
*               This function can be used to send a mail from any task in 
*               the system.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiSendMail(uint8 ProgramId, uint8 TaskId, uint8 *MailPtr, uint16 MailSize);
#else
#define RtxEaiSendMail(ProgramId, TaskId, MailPtr, MailSize) 
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendMailToEapSendMail()
*
*  INPUTS  : MailPtr holds pointer to the mail.
*            MailSize holds the length of the mail.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a mail from the target to the 
*               "EAP Send Mail" program running on a PC. This function sends 
*               the mail using ProgramId = 1 and TaskId = 0. 
*               The RtxEai module is responsible for the EAP framing but the 
*               calling task is responsible for the mail formatting. 
*               This function can be used to send a mail from any task in 
*               the system. It should eg. be used in tasks that need to send 
*               back a mail to the "EAP Send Mail" when it has received a mail
*               from the "EAP Send Mail" program.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiSendMailToEapSendMail(uint8 *MailPtr, uint16 MailSize);
#else
#define RtxEaiSendMailToEapSendMail(MailPtr, MailSize) 
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendSwBuildInfoCfm()
*
*  INPUTS  : ProgramId
*            TaskId
*            ProgramerId
*            VersionHexFormat
*            VersionStrFormat
*            LinkData
*            ReleaseLabel
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to send a RTX_EAP_SW_BUILD_INFO_CFM
*               message to the Host.
****************************************************************************/
void RtxEaiSendSwBuildInfoCfm(uint8 ProgramId,
                              uint8 TaskId,
                              const uint8 *ProgramerId,
                              const uint16 VersionHexFormat,
                              const uint8 *VersionStrFormat,
                              const uint8 *LinkDate,
                              const uint8 *ReleaseLabel);

/****************************************************************************
*  FUNCTION: RtxEaiSendProjectTestEvent
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Opcode holds the message id.
*            ParamtersLength the length of the parameters
*            pParameters pointer to struct holding the paramters.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a RTX_EAP_PROJECT_TEST_CFM 
*               message to an application on the host. 
****************************************************************************/
#ifdef RTX_EAI_PROJECT_TEST_HANDLER
void RtxEaiSendProjectTestEvent(uint8 ProgramId, 
                                uint8 TaskId, 
                                uint16 Opcode, 
                                uint16 ParametersLength, 
                                uint8* pParameters);
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendRfTestEvent
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Opcode holds the message id.
*            ParamtersLength the length of the parameters
*            pParameters pointer to struct holding the paramters.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a RTX_EAP_RF_TEST_CFM message
*               to an application on the host. 
****************************************************************************/
#ifdef RTX_EAI_RF_TEST_HANDLER
void RtxEaiSendRfTestEvent(uint8 ProgramId, 
                           uint8 TaskId, 
                           uint16 Opcode, 
                           uint16 ParametersLength, 
                           uint8* pParameters);
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendHwTestEvent
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Opcode holds the message id.
*            ParamtersLength the length of the parameters
*            pParameters pointer to struct holding the paramters.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a RTX_EAP_HW_TEST_CFM message
*               to an application on the host. 
****************************************************************************/
#ifdef RTX_EAI_HW_TEST_HANDLER
void RtxEaiSendHwTestEvent(uint8 ProgramId, 
                           uint8 TaskId, 
                           uint16 Opcode, 
                           uint16 ParametersLength, 
                           uint8* pParameters);
#endif

/****************************************************************************
*  FUNCTION: RtxEaiSendSwTestEvent
*
*  INPUTS  : ProgramId specifies the destination application on the host.
*                      (Part of EAP payload header.)
*            TaskId specifies the destination task / thread in the host
*                   application. (Part of EAP payload header.)
*            Opcode holds the message id.
*            ParamtersLength the length of the parameters
*            pParameters pointer to struct holding the paramters.
*  OUTPUTS : none.
*  RETURNS : void.
*
*  DESCRIPTION: This function is used to send a RTX_EAP_SW_TEST_CFM message
*               to an application on the host. 
****************************************************************************/
#ifdef RTX_EAI_SW_TEST_HANDLER
void RtxEaiSendSwTestEvent(uint8 ProgramId, 
                           uint8 TaskId, 
                           uint16 Opcode, 
                           uint16 ParametersLength, 
                           uint8* pParameters);
#endif

// "RtxEai Trace API"
/****************************************************************************
*  FUNCTION: RtxEaiLogMail
*
*  INPUTS  : Sender the task that has sent the mail
*            Receiver the receiver of the mail
*            Primitive the primitive of the mail
*            MailLength length of the mail incl. the Primitive
*            MailPtr pointer to the mail
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to send an RTX_EAP_TRACE_xxx_MAIL_IND
*               message to the host. The mail trace message is only sent to
*               the host if it is included in the mail trace options down
*               loaded by the host.
****************************************************************************/
#ifdef RTX_EAI_LOG_TRACE_SUPPORT
void RtxEaiLogMail(uint8 Sender, uint8 Receiver, uint16 Primitive, uint16 MailLength, uint8 *MailPtr);
#else
#define RtxEaiLogMail(Sender, Receiver, Primitive, MailLength, MailPtr)
#endif

/****************************************************************************
*  FUNCTION: RtxEaiLogComment
*
*  INPUTS  : TaskId
*            format, ...
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to log a comment / text in the trace
*               stream / window. The text is only logged if this function is
*               enabled for the spceified task.
****************************************************************************/
#ifdef RTX_EAI_LOG_COMMENT_SUPPORT
void RtxEaiLogComment(const char* format, ...);
#endif

/****************************************************************************
*  FUNCTION: RtxEaiVaLogComment
*
*  INPUTS  : TaskId,
*            format,
*            argptr
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to log a comment / text in the trace
*               stream / window. The text is only logged if this function is
*               enabled for the spceified task.
****************************************************************************/
#ifdef RTX_EAI_LOG_COMMENT_SUPPORT
void RtxEaiVaLogComment(uint8 TaskId, const char* format, va_list argptr);
#else
#define RtxEaiVaLogComment(TaskId, format, argptr)
#endif

/****************************************************************************
*  FUNCTION: RtxEaiLogPdu
*
*  INPUTS  : TaskId
*            ProtocolId
*            PduLength
*            PduPtr
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to log a PDU. The PDU is only logged if
*               this function is enabled for the spceified task.
****************************************************************************/
#ifdef RTX_EAI_LOG_PDU_SUPPORT
void RtxEaiLogPdu(uint8 TaskId, uint8 ProtocolId, uint8 Direction, uint16 PduLength, uint8 *PduPtr);
#else
#define RtxEaiLogPdu(TaskId, ProtocolId, Direction, PduLength, PduPtr)
#endif

/****************************************************************************
*  FUNCTION: RtxEaiLogFunction
*
*  INPUTS  : TaskId
*            FunctionId
*            ParameterLength
*            ParameterPtr
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to log a function call. The function
*               call is only logged if this function is enabled for the
*               spceified task.
****************************************************************************/
#ifdef RTX_EAI_LOG_FUNCTION_SUPPORT
void RtxEaiLogFunction(uint8 TaskId, uint16 FunctionId, uint16 ParametersLength, uint8 *ParametersPtr);
#else
#define RtxEaiLogFunction(TaskId, FunctionId, ParametersLength, ParametersPtr)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RAW_DATA_SUPPORT
void RtxEaiLogRawData(uint8 TaskId, uint16 DataLength, uint8 *DataPtr);
#else
#define RtxEaiLogRawData(TaskId, DataLength, DataPtr)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RUNTIMER_ERROR_SUPPORT
void RtxEaiLogRuntimeError(uint8 TaskId, uint32 LineNumber, char *FileName);
#else
#define RtxEaiLogRuntimeError(TaskId, LineNumber, FileName)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_ASSERT_SUPPORT
void RtxEaiLogAssert(uint8 TaskId, uint32 LineNumber, char *FileName);
#else
#define RtxEaiLogAssert(TaskId, LineNumber, FileName)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_TIMER_SUPPORT
void RtxEaiLogTimerStart(uint8 TaskId, uint8 TimerId, uint16 Time);
#else
#define RtxEaiLogTimerStart(TaskId, TimerId, Time)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_TIMER_SUPPORT
void RtxEaiLogTimerStop(uint8 TaskId, uint8 TimerId);
#else
#define RtxEaiLogTimerStop(TaskId, TimerId)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RT_TIMER_SUPPORT
void RtxEaiLogRtTimerCreate(uint8 TaskId, uint32 TimerId);
#else
#define RtxEaiLogRtTimerCreate(TaskId, TimerId)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RT_TIMER_SUPPORT
void RtxEaiLogRtTimerDestroy(uint8 TaskId, uint32 TimerId);
#else
#define RtxEaiLogRtTimerDestroy(TaskId, TimerId)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RT_TIMER_SUPPORT
void RtxEaiLogRtTimerStart(uint8 TaskId, uint32 TimerId, uint32 Time);
#else
#define RtxEaiLogRtTimerStart(TaskId, TimerId, Time)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_RT_TIMER_SUPPORT
void RtxEaiLogRtTimerStop(uint8 TaskId, uint32 TimerId);
#else
#define RtxEaiLogRtTimerStop(TaskId, TimerId)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_HEAP_SUPPORT
void RtxEaiLogHeapAlloc(uint8 TaskId, uint32 Address, uint16 Size);
#else
#define RtxEaiLogHeapAlloc(TaskId, Address, Size)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_HEAP_SUPPORT
void RtxEaiLogHeapFree(uint8 TaskId, uint32 Address);
#else
#define RtxEaiLogHeapFree(TaskId, Address)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_WATCH_SUPPORT
void RtxEaiLogAddWatch(uint8 TaskId, uint32 Address, uint16 Size, char *Name);
#else
#define RtxEaiLogAddWatch(TaskId, Address, Size, Name)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_PRINTF_SUPPORT
void RtxEaiPrintf(const char* format, ...);
#endif
#ifndef RTX_EAI_SUPPORT
#ifdef AVM_STUB_DEBUG
#include <serial.h>
#define RtxEaiPrintf SerialPutString
#else
#define RtxEaiPrintf( a )
#endif
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_PRINTF_SUPPORT
void RtxEaiVaPrintf(uint8 TaskId, const char* format, va_list argptr);
#else
#define RtxEaiVaPrintf(TaskId, format, argptr)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_CLEAR_SCREEN_SUPPORT
void RtxEaiClearScreen(uint8 TaskId);
#else
#define RtxEaiClearScreen(TaskId)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_SCREEN_GOTOXY_SUPPORT
void RtxEaiScreenGotoxy(uint8 TaskId, uint8 X,uint8 Y);
#else
#define RtxEaiScreenGotoxy(TaskId, X,Y)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_GRAPH_UPDATE_SUPPORT
void RtxEaiLogGraphUpdate(uint8 GraphId, uint8 NumberOfLines, uint8 DataElementSize, void *pLineData);
#else
#define RtxEaiLogGraphUpdate(GraphId, NumberOfLines, DataElementSize, pLineData)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_GRAPH_DATA_SUPPORT
void RtxEaiLogGraphData(uint8 GraphId, uint8 LineId, uint8 DataElementSize, uint16 SampleCount, void *pLineData);
#else
#define RtxEaiLogGraphData(GraphId, LineId, DataElementSize, SampleCount, pLineData)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_LOG_GRAPH_DATA_SUPPORT
void RtxEaiLogGraphDataEx(uint8 GraphId, uint8 LineId, uint8 Append, uint8 DataElementSize, uint16 SampleCount, uint8 NumberOfLines, void *pLineData);
#else
#define RtxEaiLogGraphDataEx(GraphId, LineId, Append, DataElementSize, SampleCount, NumberOfLines, pLineData)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_ADD_GRAPH_SUPPORT
void RtxEaiAddGraph(uint8 GraphId, uint8 GraphConfig, uint8 Options, char *pName);
#else
#define RtxEaiAddGraph(GraphId, GraphConfig, Options, pName)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_ADD_LINE_TO_GRAPH_SUPPORT
void RtxEaiAddLineToGraph(uint8 GraphId, uint8 LineId, uint32 MaxY, uint16 YScale, char *pName);
#else
#define RtxEaiAddLineToGraph(GraphId, LineId, MaxY, YScale, pName)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_ADD_LINE_TO_GRAPH_SUPPORT
void RtxEaiAddLineToGraphEx(uint8 GraphId, uint8 LineId, uint32 MaxY, uint16 YScale, uint8 Options, char *pName);
#else
#define RtxEaiAddLineToGraphEx(GraphId, LineId, MaxY, YScale, Options, pName)
#endif

/****************************************************************************
*  FUNCTION:
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION:
****************************************************************************/
#ifdef RTX_EAI_REMOVE_GRAPH_SUPPORT
void RtxEaiRemoveGraph(uint8 GraphId);
#else
#define RtxEaiRemoveGraph(GraphId)
#endif

//
// RtxEai application callbacks
//

/****************************************************************************
*  FUNCTION: RTX_EAP_SW_BUILD_INFO_REQ_RECEIVED
*
*  INPUTS  : ProgramId and TaskId specifies the destination address of the
*            RTX_EAP_SW_BUILD_INFO_CFM.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by the RtxEai when RTX_EAP_SW_BUILD_INFO_REQ is received.
*               RtxEaiSendSwBuildInfoCfm() should be called from this function.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAP_SW_BUILD_INFO_REQ_RECEIVED(uint8 ProgramId, uint8 TaskId);

/****************************************************************************
*  FUNCTION: RTX_EAI_TRACE_STARTED
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by the RtxEai when the mail trace is started by the host.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_TRACE_STARTED
void RTX_EAI_TRACE_STARTED(void);
#endif

/****************************************************************************
*  FUNCTION: RTX_EAI_TRACE_STOPPED
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by the RtxEai when the mail trace is stopped by the host.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_TRACE_STOPPED
void RTX_EAI_TRACE_STOPPED(void);
#endif

/****************************************************************************
*  FUNCTION: RTX_EAI_SEND_MAIL
*
*  INPUTS  : Destination
*            MAilPtr
*            MailLength
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by the RtxEai to send a mail received from the host to a task.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_SEND_MAIL
void RTX_EAI_SEND_MAIL(uint8 Destination, uint16 MailLength, uint8 *MailPtr);
#endif
#ifdef RTX_EAI_SEND_MAIL_ALT_CH1
void RTX_EAI_SEND_MAIL_ALT_CH1(uint8 Destination, uint16 MailLength, uint8 *MailPtr);
#endif
#ifdef RTX_EAI_SEND_MAIL_ALT_CH2
void RTX_EAI_SEND_MAIL_ALT_CH2(uint8 Destination, uint16 MailLength, uint8 *MailPtr);
#endif
#ifdef RTX_EAI_SEND_MAIL_ALT_CH3
void RTX_EAI_SEND_MAIL_ALT_CH3(uint8 Destination, uint16 MailLength, uint8 *MailPtr);
#endif

/****************************************************************************
*  FUNCTION: RTX_EAI_KEY_PRESS_HANDLER
*
*  INPUTS  : Destination
*            KeyCode
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by the RtxEai to send a key press received from the
*               host to a task.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_KEY_PRESS_HANDLER
void RTX_EAI_KEY_PRESS_HANDLER(uint8 Destination, uint32 KeyCode);
#endif
#ifdef RTX_EAI_KEY_PRESS_HANDLER_ALT_CH1
void RTX_EAI_KEY_PRESS_HANDLER_ALT_CH1(uint8 Destination, uint32 KeyCode);
#endif
#ifdef RTX_EAI_KEY_PRESS_HANDLER_ALT_CH2
void RTX_EAI_KEY_PRESS_HANDLER_ALT_CH2(uint8 Destination, uint32 KeyCode);
#endif
#ifdef RTX_EAI_KEY_PRESS_HANDLER_ALT_CH3
void RTX_EAI_KEY_PRESS_HANDLER_ALT_CH3(uint8 Destination, uint32 KeyCode);
#endif

/****************************************************************************
*  FUNCTION: RTX_EAI_TRACE_SET_ALT_LOG_CHx
*
*  INPUTS  : ProgramId indicates the ProgramId used by the RTX Monitor to
*                      identify this log channel.
*            NumberOfTasks indicates the number of elements in the LogOption[]
*            LogOptionPtr is a pointer to LogOption[]
*            NumberOfLogPrimitives the number of elements in LogPrimitives[]
*            LogPrimitivesPtr is a pointer to LogPrimitives[]
*            NumberOfExcludePrimitives number of elements in ExcludePrimitives[]
*            ExcludePrimitivesPtr is a pointer to ExcludePrimitives[]
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used by the RtxEai to store the downloaded
*               options of an alternative log channel.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_TRACE_SET_ALT_LOG_CH1
void RTX_EAI_TRACE_SET_ALT_LOG_CH1(uint8 ProgramId,
                                   uint8 NumberOfTasks,
                                   uint8 *LogOptionPtr,
                                   uint8 NumberOfLogPrimitives,
                                   uint16 *LogPrimitivesPtr,
                                   uint8 NumberOfExcludePrimitives,
                                   uint16 *ExcludePrimitivesPtr);
#endif
#ifdef RTX_EAI_TRACE_SET_ALT_LOG_CH2
void RTX_EAI_TRACE_SET_ALT_LOG_CH2(uint8 ProgramId,
                                   uint8 NumberOfTasks,
                                   uint8 *LogOptionPtr,
                                   uint8 NumberOfLogPrimitives,
                                   uint16 *LogPrimitivesPtr,
                                   uint8 NumberOfExcludePrimitives,
                                   uint16 *ExcludePrimitivesPtr);
#endif
#ifdef RTX_EAI_TRACE_SET_ALT_LOG_CH3
void RTX_EAI_TRACE_SET_ALT_LOG_CH3(uint8 ProgramId,
                                   uint8 NumberOfTasks,
                                   uint8 *LogOptionPtr,
                                   uint8 NumberOfLogPrimitives,
                                   uint16 *LogPrimitivesPtr,
                                   uint8 NumberOfExcludePrimitives,
                                   uint16 *ExcludePrimitivesPtr);
#endif


/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_READ
*
*  INPUTS  : DataPtr pointer to memory block where to the data read is copied.
*            Address holds the Offset in the NVS form which data is read.
*            NumberOfBytes to read.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to read from the NVS.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_NVS_READ(uint8 *DataPtr, uint32 Address, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_READ_NB
*
*  INPUTS  : ProgramId Identifies the originatior (on the host) of the req.
*            TaskId Identifies the originatior (on the host) of the req.
*            Address holds the Offset in the NVS form which data is read.
*            NumberOfBytes to read.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to read from the NVS without waiting for 
*               the read function to complete in RtxEai.c. Used when the 
*               RTX_EAI_NVS_READ_REQ message is recived. It is the application 
*               that sends the RTX_EAP_NVS_READ_CFM message back to the host/PC
*               when the requested data has been read from the NVS.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_NVS_READ_NB(uint8 ProgramId, 
                         uint8 TaskId, 
                         uint32 Address, 
                         uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_WRITE
*
*  INPUTS  : Address 
*            DataPtr
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to write some data to the NVS.
*               Some PC / HOST applications like e.g. the ServiceTool expects 
*               an RTX_EAP_NVS_WRITE_CFM message when the NVS in the target
*               has been updated. RtxEai.c sends this messages when this 
*               function has been called.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_NVS_WRITE(uint32 Address, uint8 *DataPtr, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_WRITE_NB
*
*  INPUTS  : ProgramId Identifies the originatior (on the host) of the req.
*            TaskId Identifies the originatior (on the host) of the req.
*            Address 
*            DataPtr
*            NumberOfBytes
*            
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to write some data to the NVS when it is
*               not possible to wait / block until the NVS has been updated.
*               It is used when a RTX_EAP_NVS_WRITE_REQ is received.
*               Some PC / HOST applications like e.g. the ServiceTool expects 
*               an RTX_EAP_NVS_WRITE_CFM message when the NVS in the target
*               has been updated. RtxEai.c does not send this messages when this 
*               function is used because.
*               A RTX_EAP_NVS_WRITE_CFM should be sent to the Host application
*               identified by the ProgramId and TaskId paramters.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_NVS_WRITE_NB(uint8 ProgramId, 
                          uint8 TaskId, 
                          uint32 Address, 
                          uint8 *DataPtr, 
                          uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_SET_DEFAULT
*
*  INPUTS  : Option Project specific option
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to request a default programming of
*               the NVS.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_NVS_SET_DEFAULT(uint32	Option);

/****************************************************************************
*  FUNCTION: RTX_EAI_NVS_GET_CACHE_STATE
*
*  INPUTS  : void
*  OUTPUTS : none
*  RETURNS : TRUE if the cache is empty and FALSE otherwise.
*
*  DESCRIPTION: This function is used to query whether the NVS cache is empty.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
uint8 RTX_EAI_NVS_GET_CACHE_STATE(void);

/****************************************************************************
*  FUNCTION: RTX_EAI_DSP_READ
*
*  INPUTS  : DataPtr pointer to memory block where to the data read is copied.
*            Address holds the Offset in the DSP RAM form which data is read.
*            NumberOfBytes to read.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to read from the DSP RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DSP_READ(uint8 *DataPtr, uint32 Address, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_DSP_WRITE
*
*  INPUTS  : Address
*            DataPtr
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to write data to the DSP RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DSP_WRITE(uint32 Address, uint8 *DataPtr, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_DSP_MEMSET
*
*  INPUTS  : Address
*            NewValue
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to initialise some of the DSP RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DSP_MEMSET(uint32 Address, uint8 NewValue, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_FPGA_READ
*
*  INPUTS  : DataPtr pointer to memory block where to the data read is copied.
*            Address holds the Offset in the FPGA RAM form which data is read.
*            NumberOfBytes to read.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to read from the FPGA RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_FPGA_READ(uint8 *DataPtr, uint32 Address, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_FPGA_WRITE
*
*  INPUTS  : Address
*            DataPtr
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to write data to the FPGA RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_FPGA_WRITE(uint32 Address, uint8 *DataPtr, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_FPGA_MEMSET
*
*  INPUTS  : Address
*            NewValue
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to initialise some of the FPGA RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_FPGA_MEMSET(uint32 Address, uint8 NewValue, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_SEQUENCER_READ
*
*  INPUTS  : DataPtr pointer to memory block where to the data read is copied.
*            Address holds the Offset in the SEQUENCER RAM form which data is read.
*            NumberOfBytes to read.
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to read from the SEQUENCER RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_SEQUENCER_READ(uint8 *DataPtr, uint32 Address, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_SEQUENCER_WRITE
*
*  INPUTS  : Address
*            DataPtr
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to write data to the SEQUENCER RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_SEQUENCER_WRITE(uint32 Address, uint8 *DataPtr, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_SEQUENCER_MEMSET
*
*  INPUTS  : Address
*            NewValue
*            NumberOfBytes
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to initialise some of the SEQUENCER RAM.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_SEQUENCER_MEMSET(uint32 Address, uint8 NewValue, uint16 NumberOfBytes);

/****************************************************************************
*  FUNCTION: RTX_EAI_PROJECT_TEST_HANDLER
*
*  INPUTS  : ProgramId
*            TaskId
*            Opcode
*            Parameters
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to handle project specific test commands.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_PROJECT_TEST_HANDLER(uint8 ProgramId, 
                                  uint8 TaskId, 
                                  uint16 Opcode, 
                                  uint16 ParametersLength,
                                  uint8 *Parameters);

/****************************************************************************
*  FUNCTION: RTX_EAI_RF_TEST_HANDLER
*
*  INPUTS  : ProgramId
*            TaskId
*            Opcode
*            Parameters
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to handle RF test commands.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_RF_TEST_HANDLER(uint8 ProgramId, 
                             uint8 TaskId, 
                             uint16 Opcode, 
                             uint16 ParametersLength,
                             uint8 *Parameters);

/****************************************************************************
*  FUNCTION: RTX_EAI_HW_TEST_HANDLER
*
*  INPUTS  : ProgramId
*            TaskId
*            Opcode
*            Parameters
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to handle HW test commands.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_HW_TEST_HANDLER(uint8 ProgramId, 
                             uint8 TaskId, 
                             uint16 Opcode, 
                             uint16 ParametersLength,
                             uint8 *Parameters);

/****************************************************************************
*  FUNCTION: RTX_EAI_SW_TEST_HANDLER
*
*  INPUTS  : ProgramId
*            TaskId
*            Opcode
*            Parameters
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to handle SW test commands.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_SW_TEST_HANDLER(uint8 ProgramId, 
                             uint8 TaskId, 
                             uint16 Opcode, 
                             uint16 ParametersLength,
                             uint8 *Parameters);

/****************************************************************************
*  FUNCTION: RTX_EAI_PROJECT_COMMAND_HANDLER
*
*  INPUTS  : ProgramId, MailPtr
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to handle project specific commands.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
#ifdef RTX_EAI_PROJECT_COMMAND_HANDLER_OWN_DEFINE
  // in some old projects the RTX_EAI_PROJECT_COMMAND_HANDLER is redefined to a normal task and hereby the ProgramId cannot be transferred. FM
#else
void RTX_EAI_PROJECT_COMMAND_HANDLER(uint8 ProgramId, const uint8* MailPtr);
#endif


// Driver Interface.

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_INIT
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to initialise the RtxEai driver.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DRIVER_INIT(void);

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_TERMINATE
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to shutdown the RtxEai driver.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DRIVER_TERMINATE(void);

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_KICK
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: This function is used to by the RtxEai module to trigger the
*               driver to e.g. read data from RX buffer.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DRIVER_KICK(void);

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_GET_TX_BUFFER
*
*  INPUTS  : Size specifies the requested buffer size excluding the EAP
*            framing overhead.
*  OUTPUTS : none
*  RETURNS : pointer to payload buffer or NULL if no buffer is available.
*
*  DESCRIPTION: Called by the RtxEai to get a buffer for TX from the HW driver.
*               (use #define in RtxEaiCfg.h to rename the callback)
*               The HW driver is responsible for the formatting of the EAP
*               framing including the Header field and the checksum field if
*               used on that interface.
****************************************************************************/
uint8* RTX_EAI_DRIVER_TX_GET_BUFFER(uint16 Size);

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_DELIVER_TX_BUFFER
*
*  INPUTS  : BufferPtr
*            Size
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by RtxEai once a buffer returned from
*               RTX_EAI_DRIVER_GET_TX_BUFFER() is filled and ready for TX.
*               The HW driver must calculate the the checksum if it is used.
*               (use #define in RtxEaiCfg.h to rename the callback)
****************************************************************************/
void RTX_EAI_DRIVER_TX_DELIVER_BUFFER(uint8 *p);

/****************************************************************************
*  FUNCTION: RtxEaiDriverRxBufferReady
*
*  INPUTS  : BufferPtr pointer to payload part of EAP message received
*            Size indicates the sice of the payload buffer
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by driver once a complete EAP packet has been received.
*               This function MUST be called from "OS kernel loop" context as
*               the EAP messages received are processed in the context of this
*               function. I.e. do not call this function from interrupt context.
*               The HW driver must check the checksum if it is used.
*               The driver must keep the data until RTX_EAI_DRIVER_RX_BUFFER_READ()
*               is called from the EapiIf implementation.
****************************************************************************/
#ifdef RTX_EAI_SUPPORT
void RtxEaiDriverRxBufferReady(uint8* BufferPtr, uint16 Size);
#else
#define RtxEaiDriverRxBufferReady(BufferPtr, Size)
#endif

/****************************************************************************
*  FUNCTION: RTX_EAI_DRIVER_RX_BUFFER_READ
*
*  INPUTS  : BufferPtr
*            Size
*  OUTPUTS : none
*  RETURNS : void
*
*  DESCRIPTION: Called by RtxEai when an RX buffer has been read.
*               (use #define in RtxEaiCfg.h to rename the callback).
*               The driver should not call RtxEaiDriverRxBufferReady from
*               this context.
****************************************************************************/
void RTX_EAI_DRIVER_RX_BUFFER_READ(void);

#ifdef  RTX_EAI_SUPPORT
void RtxEaiPrintBuffer( char *p_comment, uint8 *p_buf, uint16 len );
#define RTX_EAI_PRINT_BUFFER( a, b, c ) RtxEaiPrintBuffer( a, b, c )
#else
#ifndef AVM_STUB_DEBUG
#define RTX_EAI_PRINT_BUFFER( a, b, c )
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif

