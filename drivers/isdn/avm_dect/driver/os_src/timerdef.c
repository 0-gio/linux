/****************************************************************************
*  Program/module: <TIMERDEF.C>                                             *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: <DATE>  <TIME>                                                  *
*  Last update: 030225 14:55:31                                             *
*                                                                           *
*  All rights reserved RTX Telecom A/S, no copy/reuse allowed unless        *
*  written premission.                                                      *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
****************************************************************************/


/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   lhj  $
$Date:   31 Oct 2005 19:58:14  $
$Revision:   1.6  $
$Modtime:   31 Oct 2005 19:57:52  $

*/

/****************************************************************************
*                              Include files                                *
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"



/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/


/****************************************************************************
*                                Enumerations                               *
****************************************************************************/


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/


/****************************************************************************
*                              Global variables                             *
****************************************************************************/


/****************************************************************************
*                              Local variables                              *
****************************************************************************/


/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/


/****************************************************************************
*                               Implementation                              *
****************************************************************************/
const MailTimerType MailTimerDefinitionTable[NUMBER_OF_TIMERS+1] =
{
   // Protocol timers.
   { FP_CCF_TASK,     FP_TIMEOUT_RSSI_SCAN,  0     },             // RSSI_SCAN_TIMER
   { FP_CCF_TASK,     TIMEOUT,        0            },             // DUMMY_BEARER_TIMER
   { FP_CCF_TASK,     FP_TIMEOUT_USA_MOVE_DUMMY, 0 },             // DUMMY_BEARER_USA_DECT_TIMER
#if defined(USE_PCM_STATUS)
   { PCM_TASK,        PCM_STATUS_TIMEOUT, 0 },                    // PCM_STATUS_TIMER
#endif
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,0            },             // FP_DLC_TIMER_0,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,1            },             // FP_DLC_TIMER_1,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,2            },             // FP_DLC_TIMER_2,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,3            },             // FP_DLC_TIMER_3,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,4            },             // FP_DLC_TIMER_4,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,5            },             // FP_DLC_TIMER_5,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LAPC,6            },             // FP_DLC_TIMER_6,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 0            },             // FP_LCE_TIMER_0,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 1            },             // FP_LCE_TIMER_1,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 2            },             // FP_LCE_TIMER_2,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 3            },             // FP_LCE_TIMER_3,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 4            },             // FP_LCE_TIMER_4,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 5            },             // FP_LCE_TIMER_5,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_LCE, 6            },             // FP_LCE_TIMER_6,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 0   },             // FP_DLC_RESOLVER_TIMER_0,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 1   },             // FP_DLC_RESOLVER_TIMER_1,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 2   },             // FP_DLC_RESOLVER_TIMER_2,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 3   },             // FP_DLC_RESOLVER_TIMER_3,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 4   },             // FP_DLC_RESOLVER_TIMER_4,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 5   },             // FP_DLC_RESOLVER_TIMER_5,
   { FP_DLC_LCE_TASK, FP_TIMEOUT_DLC_RESOLVER, 6   },             // FP_LCE_TIMER_6,
   { FP_CC_TASK,      TIMEOUT,        0            },             // FP_CC_TIMER_0
   { FP_CC_TASK,      TIMEOUT,        1            },             // FP_CC_TIMER_1
   { FP_CC_TASK,      TIMEOUT,        2            },             // FP_CC_TIMER_2
   { FP_CC_TASK,      TIMEOUT,        3            },             // FP_CC_TIMER_3
   { FP_CC_TASK,      TIMEOUT,        4            },             // FP_CC_TIMER_4
   { FP_CC_TASK,      TIMEOUT,        5            },             // FP_CC_TIMER_5
   { FP_CC_TASK,      TIMEOUT,        6            },             // FP_CC_TIMER_6
   { FP_CC_TASK,      TIMEOUT_CC06,   0            },             // FP_CC_TIMER_CC06_0
   { FP_CC_TASK,      TIMEOUT_CC06,   1            },             // FP_CC_TIMER_CC06_1
   { FP_CC_TASK,      TIMEOUT_CC06,   2            },             // FP_CC_TIMER_CC06_2
   { FP_CC_TASK,      TIMEOUT_CC06,   3            },             // FP_CC_TIMER_CC06_3
   { FP_CC_TASK,      TIMEOUT_CC06,   4            },             // FP_CC_TIMER_CC06_4
   { FP_CC_TASK,      TIMEOUT_CC06,   5            },             // FP_CC_TIMER_CC06_5
   { FP_CC_TASK,      TIMEOUT_CC06,   6            },             // FP_CC_TIMER_CC06_6
   { FP_CC_TASK,      TIMEOUT_CC07,   0            },             // FP_CC_TIMER_CC07_0
   { FP_CC_TASK,      TIMEOUT_CC07,   1            },             // FP_CC_TIMER_CC07_1
   { FP_CC_TASK,      TIMEOUT_CC07,   2            },             // FP_CC_TIMER_CC07_2
   { FP_CC_TASK,      TIMEOUT_CC07,   3            },             // FP_CC_TIMER_CC07_3
   { FP_CC_TASK,      TIMEOUT_CC07,   4            },             // FP_CC_TIMER_CC07_4
   { FP_CC_TASK,      TIMEOUT_CC07,   5            },             // FP_CC_TIMER_CC07_5
   { FP_CC_TASK,      TIMEOUT_CC07,   6            },             // FP_CC_TIMER_CC07_6
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x00       },             // FP_MM_TIMER_0_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x01       },             // FP_MM_TIMER_1_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x02       },             // FP_MM_TIMER_2_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x03       },             // FP_MM_TIMER_3_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x04       },             // FP_MM_TIMER_4_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x05       },             // FP_MM_TIMER_5_0
   { FP_MM_TASK,      TIMEOUT,   0x00 | 0x06       },             // FP_MM_TIMER_6_0
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x00       },             // FP_MM_TIMER_0_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x01       },             // FP_MM_TIMER_1_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x02       },             // FP_MM_TIMER_2_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x03       },             // FP_MM_TIMER_3_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x04       },             // FP_MM_TIMER_4_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x05       },             // FP_MM_TIMER_5_1
   { FP_MM_TASK,      TIMEOUT,   0x10 | 0x06       },             // FP_MM_TIMER_6_1


   { LINETASK,        LI_S_TIMEOUT,    0           },

   { BASECTRL_TASK,   TIMEOUT,  SW_STATE_TIMER     },
   { BASECTRL_TASK,   TIMEOUT,  SW_AUTORING_TIMER  },
   { BASECTRL_TASK,   TIMEOUT,  SW_REGMODE_TIMER   },

   { KEYBOARD_TASK,   TIMEOUT,  0                  },


   { OPERATOR_TASK,   TIMEOUT,   FP_APP_OP_CB_TIMER},   // OP Call Back Timer
   { OPERATOR_TASK,   TIMEOUT,   FP_APP_OP_VACID_SILENCE_TIMER},// Operator silence before VACID timer
   { OPERATOR_TASK,   TIMEOUT,   FP_APP_OP_RETRY_TIMER},        // Operator retry setup timer
   { OPERATOR_TASK,   TIMEOUT,   FP_APP_OP_INT_RING_TIMER},// Operator internal ring timeout
   { OPERATOR_TASK,   TIMEOUT,   FP_APP_OP_CADENCE_FILTER_TIMER}, //Operator double ring filter timer
   { OPERATOR_TASK,   TIMEOUT,   OPER_ABORT_CALL_BACK_TIMER},     //Time to try call back
   { OPERATOR_TASK,   TIMEOUT,   OPER_RETRY_TAM_TIMER},           //Oper retry open tam timer
   { SPKPH_TASK,      TIMEOUT,   FP_APP_SP_KEY_TIMER},  // Key functionality timer
   { SPKPH_TASK,      TIMEOUT,   FP_APP_RING_CANDENCE_TIMER},  // Key functionality timer
   { SPKPH_TASK,      TIMEOUT,   FP_APP_ENROLLMENT_TIMER}, // Enrollment enable timer
   { SPKPH_TASK,      TIMEOUT,   FP_APP_SP_BUSY_TONE_TIMER}, //Time periode iside which to indicate busy tone.
   { SPKPH_TASK,      TIMEOUT,   FP_APP_SP_PAGE_ALL_TIMER}, // Time periode for the enrollment to be enabled.
   { SPKPH_TASK,      TIMEOUT,   FP_APP_SP_TEST_TIMER},     // Ring at startup, to catch reset.
   { LINEMAPTASK,     TIMEOUT,   LIMAP_DELAY_CONF_TONE_TIMER}, //delay conf beep.

   { FP_CHARGER_TASK,  TIMEOUT,   FP_CHARGER_TIMER},

   { LED_TASK,        LED_TIMER_TIMEOUT,       0   },
   { PROD_TEST_TASK,  TIMEOUT,   PROD_TEST_PROTOCOL_ACK_TIMER   },
   { PROD_TEST_TASK,  TIMEOUT,   PROD_TEST_PROTOCOL_ALIVE_TIMER },
   { PROD_TEST_TASK,  TIMEOUT,   PROD_TEST_AUTO_FREQ_ADJ_TIMER  },
   { PROD_TEST_TASK,  TIMEOUT,   PROD_TEST_RX_BURST_TIMER       },

   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_0 },
   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_1 },
   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_2 },
   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_3 },
   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_4 },
   { SIGDETECTASK,    TIMEOUT,  SIGNAL_TIMER_5 },

//   { FP_AUDIO_TASK,   TIMEOUT,  0},

   { SMS_CTRL_TASK,   TIMEOUT,  SMS_CTRL_TIMER},
   { SMS_DLL_TASK,    TIMEOUT,  SMS_DLL_TIMER },
   { SMS_TL_TASK,     TIMEOUT,  SMS_TL_TIMER },
   { FSK_DRV_TASK,    TIMEOUT,  FSK_RECEIVE_TIMER},
   { SMS_DLL2_TASK,   TIMEOUT,  SMS_DLL2_TIMER},
   { SMS_DLL2_TASK,   TIMEOUT,  SMS_DLL2_INTERPACKET_TIMER},
   { SMS_TL2_TASK,    TIMEOUT,  SMS_TL2_TIMER},

   { SMSSTORAGETASK,  TIMEOUT,  SMSSTORAGE_SENDQUEUE_TIMER  },
   { SMSSTORAGETASK,  TIMEOUT,  SMSSTORAGE_TIME_SLICE_TIMER  },
   { SMSPP2FPTASK,    TIMEOUT,  SMSPP2FP_BROADCAST_TIMER  },
   { SMSPP2FPTASK,    TIMEOUT,  SMSPP2FP_SMS_DEMO_TIMER  },
   { UI_TASK,         UI_ENROLLMENT_TIMEOUT,  UI_ENROLLMENT_TIMER},
   { UI_TASK,         RFPI_REQ_TRIGGER_TIMOUT,  RFPI_REQ_TIMER},
   { UI_TASK,         TIMEOUT,  USERINTERFACETIMER},    // USERTASK_TIMER
   { UI_TASK,         TIMEOUT,  PP_API_POWEROFF_TIMER}, // PP_API_POWEROFF_TIMER
   { BSMMI_TASK,      TIMEOUT,  BSMMI_TASK_TIMER },
   { PAGE_TASK,       TIMEOUT,  FP_PAGE_CANDENCE_TIMER },
   { BASECTRL_TASK,   TIMEOUT,  SW_TIMER },
   { PROTOCOLMAPTASK, TIMEOUT,  BASEAPP_TIMER},

   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 0},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_0 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 1},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_1 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 2},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_2 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 3},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_3 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 4},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_4 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 5},  // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_5 
   { PROTOCOLMAPTASK, TIMEOUT_PROTOCOLMAP_CODEC_CHANGE_01, 6},   // PROTOCOLMAP_CODEC_CHANGE_TIMER_01_6 
   { UI_TASK,         PCMLINK_UPDATE_TIMEOUT,  PCMLINK_UPDATE_TIMER} // switch the pcmlink driver for transmitting the stub status
};

#ifdef FUNCTION_TIMER_SUPPORT
  extern void StopFunctionTimer(FunctionTimerIdentifier FuncTimerId);
  extern void LiDrvFnTimer_TimeOut(FunctionTimerIdentifier FuncTimerId);

  const FunctionTimerCallBackType FunctionTimerDefinitionTable[TIMER__NUMBER_OF_FUNCTION_TIMERS] =
  {
    { StopFunctionTimer    , 0 },  // THIS IS A REQUIRED DUMMY ENTRY, OTHERWISE THE SYSTEM WRITES TO ADDR 0x00 IN MEM !?
  };
#endif







