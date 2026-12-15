/****************************************************************************
*  Sourcefile: protrace.h
*
*  Copyright (C): AVM GmbH, Germany
*
*  Programmer: JBA  
*
*****************************************************************************
*  Description: Header for protrace.c
*
*****************************************************************************
*  History:
*  2008.06.02: Started
*
****************************************************************************/

#ifndef _PROTRACE_H_
#define _PROTRACE_H_

#pragma pack(1)

#define PROTRACE_MAGIC_SIGNATURE                                0x204D5641L     // "AVM " in little endian
#define PROTRACE_VERSION_1                                      1

struct ProtraceFixedHeader
{
    DWORD magicSignature;
    WORD  version;
    WORD  totalLength;
    // following:
    // ProtraceFlexHeader with length information
    // context specific with length information
};

#define PROTRACE_ENDPOINT_TYPE_UNKNOWN                          0
#define PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART                  1
#define PROTRACE_ENDPOINT_TYPE_DECT_PORTABLE_PART               2
#define PROTRACE_ENDPOINT_TYPE_DECT_REPEATER                    3
#define PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER                    4

#define PROTRACE_ENDPOINT_SUBTYPE_DEFAULT                       0

#define PROTRACE_COMMAND_NONE                                   0
#define PROTRACE_COMMAND_TRACE_DATA_DECT_DLC_FRAME              1
#define PROTRACE_COMMAND_TRACE_DATA_DECT_MAC_FRAME              2
#define PROTRACE_COMMAND_MAC_TRACE_CONTROL                      3

#define PROTRACE_SUB_COMMAND_REQ                                0
#define PROTRACE_SUB_COMMAND_CONF                               1
#define PROTRACE_SUB_COMMAND_IND                                2
#define PROTRACE_SUB_COMMAND_RESP                               3

#define PROTRACE_COMMAND_FLAG_CONF_RESP_REQUIRED                0x00000001L

struct ProtraceFlexHeader
{
    BYTE  flexHeaderLength;
    WORD  endpointType;
    WORD  endpointSubType;
    WORD  command;
    WORD  subCommand;
    DWORD commandFlags;
    DWORD referenceNumber;
    // following:
    // context specific with length information
};

#define PROTRACE_DECT_DLC_DIRECTION_RECEIVE                     0
#define PROTRACE_DECT_DLC_DIRECTION_SEND                        1

#define PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED                  0
#define PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE               1

struct Protrace_DECT_DLC_Header
{
    BYTE dlcHeaderLength;
    BYTE direction;
    BYTE partToActAs;
    BYTE mcei;
    BYTE reserved;
    // following:
    // WORD dlcBufferLength;
    // BYTE dlcBuffer[n];
};

#define PROTRACE_DECT_MAC_CONTROL_MODE_SEARCH_ENROLLING         0
#define PROTRACE_DECT_MAC_CONTROL_MODE_SEARCH_RFPI              1
#define PROTRACE_DECT_MAC_CONTROL_MODE_SEARCH_SCAN              2
#define PROTRACE_DECT_MAC_CONTROL_MODE_SET_DISTORTION           3

struct Protrace_DECT_MAC_Control_Data
{
    BYTE macControlDataLength;
    BYTE macControlMode;
    // following:
    // BYTE controlContentLength
    // BYTE controlContent[n];
};

struct Protrace_DECT_MAC_Control_Content_RFPI
{
    BYTE rfpiLength;
    BYTE rfpi[5];
};

#define PROTRACE_DECT_MAC_DISTORTION_FLAGS_NONE                 0x0000
#define PROTRACE_DECT_MAC_DISTORTION_FLAG_TO_FIXED              0x0001
#define PROTRACE_DECT_MAC_DISTORTION_FLAG_TO_PORTABLE           0x0002
#define PROTRACE_DECT_MAC_DISTORTION_FLAG_NO_CRC_VALID_AFIELD   0x0004

struct Protrace_DECT_MAC_Control_Content_Disortion
{
    BYTE distortionLength;
    BYTE distortionPMID[3];
    WORD distortionFlags;
    WORD distortionProtect;
    WORD distortionInterval;
    WORD distortionConsecutive;
};

#pragma pack()

int  PROTRACE_Init( void);
void PROTRACE_Deinit( void);

void PROTRACE_TraceData_DECT_MAC_Frame( WORD endpointType, BYTE *macBuffer, WORD macBufferLength);
void PROTRACE_TraceData_DECT_DLC_Frame( WORD endpointType, 
                                        BYTE direction, 
                                        BYTE partToActAs, 
                                        BYTE mcei, BYTE reserved, 
                                        BYTE *dlcBuffer, 
                                        WORD dlcBufferLength, 
                                        BYTE *pmidBuffer, 
                                        BYTE pmidBufferLength);

// procedure located in fp_dlc.c
void PROTRACE_TraceCommand_DECT_MAC_Control( BYTE *macTraceControlData, WORD macTraceControlDataLength);

#endif
