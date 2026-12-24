/****************************************************************************
*  Program/file: <FILENAME>
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: <USER>
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: BUSMAIL defines a common method for transferring data
*               via the UART.
*               BUSMAIL is
*
*
*    Definitions affecting the module:
*
*    BUSM_FLOW_CONTROL
*       If set a HDLC look a like protocol will be activated in BUSMAIL.
*       When set neither  TCPMAIL nor EXTERN_BUSM must be set
*
*    BUSM_FLOW_CONTROL_DEBUG
*       When BUSM_FLOW_CONTROL is set this turns on more trace info
* 
*    BUSM_FLOW_POLL_TIMEOUT
*       Defines number of kernelticks to wait for retransmission. Default is 100
*
*    BUSM_NUMBER_OF_INSTANCES
*       Defines number of interfaces supported. If not defined it defaults to 1
*       If BUSM_NUMBER_OF_INSTANCES > 1 
*       neither TCPMAIL nor EXTERN_BUSM must be set
* 
*    BUSM_DEFAULT_DRIVER_INSTANCE
*       If BUSM_NUMVER_OF_INSTANCES > 1 this define specifies what instance 
*       (i.e. what driver) to use by default at startup. Default is instance 0
*
*    BUSM_SEPARATE_RX_TX_INTERRUPT
*       Must be set if the platform used generates individual interrupts for
*       TX and RX events.
*
*    EXTERN_BUSM
*       When defined the BUSMAIL module is able to coexist with other protocols
*       on the UART. It's supposed to call an external protocol handler if
*       data received are not valid for the standard protocol.
*
*    BUSM_TX_BUF_SIZE
*       Can be set to overrule the default size of the TX buffer
*
*    BUSM_NUM_RX_BUFFERS
*       Can be set to overrule the default number of RX buffers
*
*    BUSM_RX_BUF_SIZE
*       Can be set to overrule the default size of an RX buffer
*
*    XPROTOCOL
*       Sendmail protocol - must also be supported in driver
*
*    BUSM_DELIVER_MAIL_FUNC
*       See BUSM_DELIVER_MAIL_FUNC below
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   MLA  $
$Date:   19 Aug 2003 12:35:18  $
$Revision:   1.13  $
$Modtime:   19 Aug 2003 11:59:46  $

*/

#ifndef BUSMAIL_H
#define BUSMAIL_H

/****************************************************************************
*                               Include files                                 
****************************************************************************/
#include <interrup.h>
/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define MAIL_TRACE_ACTIVE_SERIAL BIT0
#ifdef TCPMAIL
#define MAIL_TRACE_ACTIVE_TCP BIT1
#endif

#ifndef BUSM_NUMBER_OF_INSTANCES
  #define BUSM_NUMBER_OF_INSTANCES 1
#endif

#if (BUSM_NUMBER_OF_INSTANCES > 1)
  #ifdef TCPMAIL 
    #error TCPMAIL can not be set when BUSM_NUMBER_OF_INSTANCES > 1
  #endif
  #ifdef EXTERN_BUSM 
    #error EXTERN_BUSM can not be set when BUSM_NUMBER_OF_INSTANCES > 1
  #endif
#endif

#ifdef BUSM_FLOW_CONTROL
  #ifdef TCPMAIL 
    #error TCPMAIL can not be set when BUSM_FLOW_CONTROL is defined
  #endif
  #ifdef EXTERN_BUSM 
    #error EXTERN_BUSM can not be set when BUSM_FLOW_CONTROL is defined
  #endif
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
enum {
  BUSM_9600,
  BUSM_19200,
  BUSM_57600,
  BUSM_115200 
};


#if (BUSM_NUMBER_OF_INSTANCES > 1)
  typedef void (* BUSM_KickStartTxFuncType) (uint8 *BufferPtr);
  typedef void (* BUSM_UART_InitFuncType) (uint8 eBaudrate);
  typedef void (* BUSM_ProtocolInitFuncType) (uint8 AssignedInstance);
  typedef uint8 (* BUSM_RxBusyFuncType)(void);
  typedef void (* BUSM_RxResetFuncType)(void);
  typedef void (* BUSM_DisableUartDriverFuncType)(void);
  #ifdef XPROTOCOL
    typedef void (* BUSM_KickStartTxOldMailFuncType)(uint8 SendByte);
    typedef  uint16 (* BUSM_TxBusyFuncType)(void);
  #endif

  typedef struct BusmDrvIntfType
  {
    BUSM_KickStartTxFuncType        BUSM_KickStartTxFunc;
    BUSM_UART_InitFuncType          BUSM_UART_InitFunc; 
    BUSM_ProtocolInitFuncType       BUSM_ProtocolInitFunc;
    BUSM_RxBusyFuncType             BUSM_RxBusyFunc;
    BUSM_RxResetFuncType            BUSM_RxResetFunc;
    BUSM_DisableUartDriverFuncType  BUSM_DisableUartDriverFunc;
    #ifdef XPROTOCOL
      BUSM_KickStartTxOldMailFuncType BUSM_KickStartTxOldMailFunc;
      BUSM_TxBusyFuncType             BUSM_TxBusyFunc;
    #endif
  } BusmDrvIntfType;
#endif

/****************************************************************************
*                           Global variables/const
****************************************************************************/
#ifdef EXTERN_BUSM
volatile extern uint8 BUSM_ExternProtocol;  // True if not running RTX BUSM
#endif

#if (BUSM_NUMBER_OF_INSTANCES > 1)
  // has to be defined in projcfg.c
  extern const BusmDrvIntfType BusmDrvIntf[BUSM_NUMBER_OF_INSTANCES];
#endif

/****************************************************************************
*                             Function prototypes
****************************************************************************/

/****************************************************************************
*  FUNCTION: BUSM_Init
*
*  INPUTS  : eBaudRate - baudrate to run on UART
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
*      Inititates the UART, i.e. it enables the interrupts and configures the
*      baudrate
****************************************************************************/
extern void BUSM_Init(uint8 eBaudRate);

/****************************************************************************
*  FUNCTION: BUSM_AllocateMail
*
*  INPUTS  : uProgramId - Id of receiving program on PC
*            uTaskId    - Id of task sending mail
*            u16Size    - Number of bytes to allocate for mail
*  OUTPUTS : none
*  RETURNS : Pointer to buffer of size u16Size or NULL if no free space
*
*  DESCRIPTION:  Same functionality as AllocateMail, but must be used when
*                sending mail over UART
****************************************************************************/
extern uint8 *BUSM_AllocateMail(uint8 uProgramId, uint8 uTaskId, uint16 u16Size);

/****************************************************************************
*  FUNCTION: BUSM_DeliverMail
*
*  INPUTS  : *Mail - Pointer previously returned by BUSM_AllocateMail
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Register the mail as ready to be send and sends it
*                if TX buffer idle
****************************************************************************/
extern void BUSM_DeliverMail(uint8 *Mail);


/****************************************************************************
*  FUNCTION: BUSM_SendMailP0
*
*  INPUTS  : uProgramId - Id of receiving program on PC
*            uTaskId    - Id of task sending mail
*            ePrimitive - Primitive to send
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Convenient method to send an empty primitive on BUSM
****************************************************************************/
extern void BUSM_SendMailP0(uint8 uProgramId, uint8 uTaskId, PrimitiveType ePrimitive);


/****************************************************************************
*  FUNCTION: BUSM_SendMailP1-3
*
*  INPUTS  : uProgramId - Id of receiving program on PC
*            uTaskId    - Id of task sending mail
*            ePrimitive - Primitive to send
*            uParm1..uParm3  - 1 to 3 bytes to send
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Convenient method to send a mail on serial bus with
*                only a few parameters
****************************************************************************/
extern void BUSM_SendMailP1(uint8 uProgramId, uint8 uTaskId, PrimitiveType ePrimitive, uint8 uParm1);
extern void BUSM_SendMailP2(uint8 uProgramId, uint8 uTaskId, PrimitiveType ePrimitive, uint8 uParm1, uint8 uParm2);
extern void BUSM_SendMailP3(uint8 uProgramId, uint8 uTaskId, PrimitiveType ePrimitive, uint8 uParm1, uint8 uParm2, uint8 uParm3);

/****************************************************************************
*  FUNCTION: BUSM_TxFlush
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:   Flushes the Tx buffer
*
*                 Be sure to disable at least UART interrupt while calling
*                 this function
*
****************************************************************************/
extern void BUSM_TxFlush(void);


/****************************************************************************
*  FUNCTION: BUSM_TxBusy
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : True if TX state machine is busy
*
*  DESCRIPTION:
****************************************************************************/
extern uint16 BUSM_TxBusy(void);


extern void PutBusOldPacketType(uint8 Length, uint8 * Address);  // only used to be compliant with old RTX bus

#if (BUSM_NUMBER_OF_INSTANCES > 1)
/****************************************************************************
*  FUNCTION: BUSM_SetTaskDiversion
*
*  INPUTS  : uTaskId    : the Task to be configured. 0..NUMBER_OF_TASKS
*            Driver     : Driver/Busmail instance to use when sending from uTaskId
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Configures the BusmDestinationTable which defines what interface
*               (i.e Busmail instance) to use when sending Busmail from a certain 
*               task.
****************************************************************************/
extern void BUSM_SetTaskDiversion(uint8 uTaskId, uint8 Driver);

/****************************************************************************
*  FUNCTION: BUSM_GetTaskDiversion
*
*  INPUTS  : uTaskId    : Task to set diversion for
*  OUTPUTS : none
*  RETURNS : returns the driver id (BUSMail instance) to be used for uTaskId
*
*  DESCRIPTION: Returns values defined by BUSM_SetTaskDiversion
*
****************************************************************************/
uint8 BUSM_GetTaskDiversion(uint8 uTaskId);
#endif

#ifndef PCCOMPILE
/****************************************************************************
*  FUNCTION: BUSM_ReceiveMail
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:  Function to be called by OS. It will poll the receive queueu
*                and if a complete mail has been received on UART it will be
*                sent to the right destination task.
****************************************************************************/
extern void BUSM_ReceiveMail(void);
extern void BUSM_TimerCountDown(void);

#ifndef CPU_8051
  /****************************************************************************
  *  FUNCTION: BUSM_UartIntHandler
  *  FUNCTION: BUSM_UartTxIntHandler
  *  FUNCTION: BUSM_UartRxIntHandler
  *
  *  INPUTS  : none
  *  OUTPUTS : none
  *  RETURNS : none
  *
  *  DESCRIPTION: The interrupt functions servicing the UART interrupts.
  *               Select the routines appropriate for the specific platform
  ****************************************************************************/
  #ifdef BUSM_SEPARATE_RX_TX_INTERRUPT
    INTERRUPT_FUNC(BUSM_UartTxIntHandler, BUSM_UART_TX_ISR_VECTOR_NR);
    INTERRUPT_FUNC(BUSM_UartRxIntHandler, BUSM_UART_RX_ISR_VECTOR_NR);
  #else  // BUSM_SEPARATE_RX_TX_INTERRUPT
    INTERRUPT_FUNC(BUSM_UartIntHandler, BUSM_UART_ISR_VECTOR_NR);
  #endif  // BUSM_SEPARATE_RX_TX_INTERRUPT
#endif  // CPU_8051

#if (BUSM_NUMBER_OF_INSTANCES > 1)
  extern void BUSM_DummyDisableDriver(void);
  #ifdef XPROTOCOL
    extern void BUSM_DummyKickStartTxOldMail(uint8 SendByte);
    extern uint16 BUSM_DummyTxBusy(void);
  #endif
#endif

/****************************************************************************
*  FUNCTION: BUSM_Disable
*
*  INPUTS  : Driver  : Id of driver to disable
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Specified driver will be disabled. I.e. it will not be possible 
*               to send and receive mails on it anymore
****************************************************************************/
extern void BUSM_Disable(uint8 Driver);

/****************************************************************************
*  FUNCTION: BUSM_CalcRemainingBuffer
*
*  INPUTS  : u16Size: Size of mail
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Simulate allocation of mail to determine the amount of free
*  busmail buffer after allocation of such a mail.
****************************************************************************/
uint16 BUSM_CalcRemainingBuffer(uint16 u16Size);


#ifdef BUSM_DELIVER_MAIL_FUNC
/****************************************************************************
*  FUNCTION: BUSM_DELIVER_MAIL_FUNC
*
*  INPUTS  : TaskId: Receiving task
*            BusMailLength: Length of mail
*            BusMailPtr: Ptr to mail
*  OUTPUTS : none
*  RETURNS : TRUE if mail is handled. FALSE if mail is to be handled normally.
*
*  DESCRIPTION: Define this to a function matching the prototype below in
*  order to be able to deliver busmails without first copying them to the
*  OS mail buffer. This is usefull if large mails are sent _to_ target via
*  serial bus. However, it may impede debugging and functions such as
*  os_GetMailInfo won't work.
****************************************************************************/
boolean BUSM_DELIVER_MAIL_FUNC(TaskIdentifier TaskId, uint16 BusMailLength, uint8 *BusMailPtr);
#endif

#endif  // !PCCOMPILE


#endif  // BUSMAIL_H





