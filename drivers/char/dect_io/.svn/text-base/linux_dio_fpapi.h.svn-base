#ifndef _DECT_UICP_FPAPI_H_
#define _DECT_UICP_FPAPI_H_

#define DECT_UICP_DEV_NAME "dect_io"

#define DECT_UICP_CMD_GET_JIFFIES       0x01

#define DECT_UICP_FPAPI_FP_CONN_ID      0x80
#define DECT_UICP_FPAPI_FP_CONN_DIR_TO_PP 0x10
#define DECT_UICP_FPAPI_ANY_PP_CONN_ID 1
/* to do */
#define DECT_UICP_FPAPI_DATA_CONN         0x08
#define DECT_UICP_FPAPI_CALL_CONN         0x00

#define DECT_UICP_FPAPI_MAX_MSG_LENGTH    4096

#define DECT_UICP_FPAPI_TO_FIXPART_API      0x52
#define DECT_UICP_FPAPI_FROM_FIXPART_API    0x53

/*------------------------------------------------------------------------------------------*\
    primitive values and stuff for DECT API 
\*------------------------------------------------------------------------------------------*/
#define USERTASK            0x14
#define PRODTESTTASK        0x15
#define PCM_TASK            0x23
#define CALLCLASS_EXT       0
#define CALLCLASS_INT       1
#define CALLCLASS_SERVICE   2
#define CALLCLASS_EXT_DATA  5

#define TONES_OFF           0x3f

#define RR_NORMAL           0
#define RR_UNKNOWN          0xf

#include "linux/avm_dect_api.h"

typedef struct
{
  unsigned char ReasonCode;
  unsigned char ReasonName;
  unsigned char NumberLen;
  unsigned char NameLen;
  unsigned char TimeDateLen;
  unsigned char VmwiLen;
  unsigned char NmssLen;
  unsigned char Data[1];
} dect_uicp_clip_hdr_t; /* for API_FP_SETUP_ADVANCED_REQ */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct
{
  unsigned int jiffies;
  unsigned int hz;
} dect_uicp_cmd_get_jiffies_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct __attribute__ ((packed)) _dect_uicp_busmail_mail {
    unsigned char program_id;
    unsigned char task_id;
    unsigned short primitive;
} dect_uicp_busmail_mail_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct _dect_uicp_fpapi_hdr {
  unsigned short length;
  unsigned char command;
  unsigned char conn_id;
} dect_uicp_fpapi_hdr_t;

#endif
