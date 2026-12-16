/****************************************************************************
*  Program/file: prodtest.c
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: IM
*
*  MODULE: PRODTEST
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Common production test commands for HS and BS
*
*
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   JMO  $
$Date:   27 Oct 2005 10:50:02  $
$Revision:   1.79  $
$Modtime:   27 Oct 2005 10:20:50  $

*/

#if defined(AVM_PRODTEST)

/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include <projcfg.h>
#include <rtxdef.h>
#include <portdef.h>
#include <string.h>
#include <stdio.h>
#include <serial.h>

// Kernel
#include <kernel.h>

// Interfaces
#include <busmail.h>
#include <eeprom.h>
#include <iprodtest.h>

#include <build_fp.h>
#include <fp_xbc.h>

#ifndef PCCOMPILE
  #ifdef PROJCFG_BUILDINFO_SEGMENT
    #pragma constseg=ROM_DATA
    #include <buildinfo.inc>
    #pragma constseg=default
  #else
    #include <buildinfo.inc>
  #endif
#endif

#if defined  RTX_EAI_SUPPORT || defined PRODTEST_EAP_FORMATTED_MAILS
  #include <IRtxEap.h>
#endif

#ifdef  RTX_EAI_SUPPORT
  #include <iRtxEai.h>
#endif

#ifdef _RFP_
 #include <rf_def_fp.h>
#endif

#if (defined(F_TC_HANDSET_AUDIO_LOOP_BACK) || defined(F_TC_HEADSET_AUDIO_LOOP_BACK))
#include <iHsAudioTsk.h>
#endif

#ifdef PRJ_TEST_HEADERFILE
 #include PRJ_TEST_HEADERFILE
#endif
/****************************************************************************
*                              Macro definitions
****************************************************************************/
#ifndef RTX_EAI_SUPPORT
  #ifdef PRODUCT_TEST_RTX_EAI
//    #error Only define PRODUCT_TEST_RTX_EAI if RTX_EAI_SUPPORT is defined too
  #endif
#endif

#ifdef PRODUCT_TEST_SUPPORT_XPROTOCOL
  #ifndef PRODUCT_TEST_RTX_EAI
    #error Only define PRODUCT_TEST_SUPPORT_XPROTOCOL if PRODUCT_TEST_RTX_EAI is defined too
  #endif
  #ifdef PCCOMPILE
    #undef PRODUCT_TEST_SUPPORT_XPROTOCOL // XPROTOCOL doesn't make sense on PC
  #endif
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#ifdef PRODUCT_TEST_SUPPORT_XPROTOCOL
  typedef enum {
    PROTOCOL_RTX_EAI,
    PROTOCOL_XPROTOCOL,
  } ENUM8(ProductionTestProtocolType);
#endif

/****************************************************************************
*                            Global variables/const
****************************************************************************/
#pragma dataseg=NO_RESET
__no_init uint8 TestMode;
#pragma dataseg=default

uint8 NativeTestMode            = 0;
uint8 NativeTestCarrier         = 0;
uint8 NativeTestAddParam0       = 0;
uint8 NativeTestAddParam1       = 0;
uint8 NativeTestAddParam2       = 0;
uint8 NativeTestAddParam3       = 0;
uint8 alwaysEnableSequenceStage = 0;

/****************************************************************************
*                            Local variables/const
****************************************************************************/
#ifdef PCCOMPILE
    const uint16 VersionHexFormat=0x0000;
    const uint8 LinkDate[5]={0x00,0x00,0x00,0x00,0x00};
#endif

#ifdef PRODUCT_TEST_RTX_EAI
  #define MAXBUSRESULTLENGTH 32
  uint8 BusResult[MAXBUSRESULTLENGTH];
  uint8 BusResultLength;
  #ifdef PRODUCT_TEST_SUPPORT_XPROTOCOL
    uint8 ProtocolToUse = PROTOCOL_XPROTOCOL;
  #endif
#endif

#ifdef PRODTEST_EAP_FORMATTED_MAILS
//static const RtxEapMessageReqType* EapMailPtr;
static uint8 ReturnPid;
static uint8 ReturnTid;
static PrimitiveType Primitive;
static uint16 Opcode;
#endif

/****************************************************************************
*                            Function prototypes
****************************************************************************/
#ifdef PROJECT_TEST
extern void ProjectTestHandler(uint8 *MailPtr);
#endif

extern void WarmStart(void);

#ifdef F_TC_SET_EXTENDED_FREQ_BAND
extern uint8 bFreqBand;
extern uint8 bReadFreqBandFromEeprom;
#endif

#ifdef F_TC_WRITE_ENROLL
   #define ENROLL_MAIL_LENGTH 27
   #define ENROLL_CHUNK_SIZE 7
   #define ENROLL_LAST_CHUNK_SIZE 6

   #ifdef _RFP_
      extern void mmfp_WriteEnrollParameters(uint8 bEnrollIndex, uint8 *bRfpiPtr, uint8 *bIpeiPtr, uint8 *bUakPtr);
   #endif
   #ifdef _PP_
      extern void mmpp_WriteEnrollParameters(uint8 bEnrollIndex, uint8 *bRfpiPtr, uint8 *bIpeiPtr, uint8 *bUakPtr);
   #endif
#endif


/****************************************************************************
*                                Implementation
****************************************************************************/

/****************************************************************************
*  FUNCTION: SendBusResult
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION:
****************************************************************************/
#ifdef PRODTEST_EAP_FORMATTED_MAILS
void SendBusResult(uint16 length, uint8* data)
{
   // Allocate room for header and data. The header already has room for one byte so we reduce size by one

   if (Primitive == RTX_EAP_HW_TEST_REQ)
   {
     RtxEapHwTestCfmType* p = (RtxEapHwTestCfmType*) BUSM_AllocateMail(ReturnPid, ReturnTid, sizeof(RtxEapHwTestCfmType)+length-1);
     p->Primitive = Primitive + 1;
     p->Opcode = Opcode;
     memcpy(&p->Parameters, data, length);
     BUSM_DeliverMail((uint8*) p);
   }
   else
   {
     // This is some other EAP command
     if (Primitive > RTX_EAP_TRACE_START_REQ)
     {
       RtxEapMessageCfmType* p = (RtxEapMessageCfmType*) BUSM_AllocateMail(ReturnPid, ReturnTid, sizeof(RtxEapMessageCfmType)+length-1);
       p->Hdr.Primitive = Primitive + 1;
       memcpy(&p->Data, data, length);
       BUSM_DeliverMail((uint8*) p);
     }
     #if !defined PCCOMPILE && (XPROTOCOL==1)
     else
     {
        // This is an old-style obsolete command
        PutBusOldPacketType (length, data);
     }
     #endif
   }
   Primitive = 0;  // Reset the primitive, this allows the X protocol to work too
}
#elif defined PRODUCT_TEST_RTX_EAI
void SendBusResult(uint8 length, uint8 *data)
{
  #ifdef PRODUCT_TEST_SUPPORT_XPROTOCOL
  if (ProtocolToUse == PROTOCOL_XPROTOCOL)
  {
    PutBusOldPacketType (length, data);
  }
  else
  #endif
  {
    if (MAXBUSRESULTLENGTH < length)
    {
      length = MAXBUSRESULTLENGTH;
    }
    memcpy (BusResult,data,length);
    BusResultLength = length;
  }
}
#else
#ifdef PCCOMPILE
void SendBusResult(uint8 x,uint8 *y)
{
  uint8 i;
  for(i=0;i<x;i++)
    LogComment("SendBusResult %02x, \n",y[i]);
}
#else
  #define SendBusResult(x,y)   PutBusOldPacketType(x,y)
#endif // PCCOMPILE
#endif // RTX_EAI_SUPPORT

/****************************************************************************
****************************************************************************/
void ProdTestTaskInit (void)
{

}

/****************************************************************************
*  FUNCTION: ProductTestHandler
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Handle production test commands
****************************************************************************/
void ProdTestTask(uint8 *MailPtr, uint16 length)
{
  if (((recDataType*) MailPtr)->PrimitiveIdentifier == TEST_CMD_req)
  {
      switch (((_TestCmdReqType *)MailPtr)->Function) {
        case TC_GET_EE_CLOCK_FREQUENCY:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 
#if defined(SC14434)
              1
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
              2
#endif
              );

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
#if defined(SC14434)
            EepromRead(DEFAULT_FREQUENCY_ADDRESS, 1, &Mail->Data[0]);
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
            EepromRead(DEFAULT_FREQUENCY_ADDRESS, 2, &Mail->Data[0]);
            {
              unsigned char tmp = Mail->Data[1];
              Mail->Data[1] = Mail->Data[0];
              Mail->Data[0] = tmp;
            }
#endif
            DeliverMail ((unsigned char *)Mail);
          }
          break;
        case TC_SET_CLOCK_FREQUENCY:
#if defined(SC14434)
          build_fp_SetClockFrequency ((uint8) ((((_TestCmdReqType *)MailPtr)->Parm[0]&0xE0)>>5), 
            (uint8) (((_TestCmdReqType *)MailPtr)->Parm[0]&0x1F), 0x01, 1);
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
          build_fp_SetClockFrequency (((_TestCmdReqType *)MailPtr)->Parm[0], 
            ((_TestCmdReqType *)MailPtr)->Parm[1], 0, 1);
#endif
          break;
        case READ_MODULATION:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 1);

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            EepromRead(BMC_MODULATION_ADDRESS, 1, Mail->Data);
            DeliverMail ((unsigned char *)Mail);
          }
          break;
        case WRITE_MODULATION:
          {
            extern void build_fp_SetModulation(uint8 Modulation);

            build_fp_SetModulation(((_TestCmdReqType *)MailPtr)->Parm[0]);  // Write to BMC data RAM and eeprom
          }
          break;
        case TC_WRITE_ID:
          EepromWrite(EEPROM_RFPI, 5, ((_TestCmdReqType *)MailPtr)->Parm);
          break;
        case TC_READ_ID:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 5);

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            EepromRead(EEPROM_RFPI, 5, Mail->Data);
            DeliverMail ((unsigned char *)Mail);
          }
          break;
        case TC_GET_ANTENNA_MODE:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 1);

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            Mail->Data[0] = DIVERSITY_MODE;
            DeliverMail ((unsigned char *)Mail);
          }
          break;
        case TEMP_DIVERSITY_MODE:
          DIVERSITY_MODE = ((_TestCmdReqType *)MailPtr)->Parm[0];
          break;
        case TC_SET_BATTERY_BANDGAP:
          {
            extern void SetBandgapReg(uint8 Value);
            uint8 Bandgap = ((_TestCmdReqType *)MailPtr)->Parm[0];

            SetBandgapReg (Bandgap);
            EepromWrite (EEPROM_BANDGAP, 1, &Bandgap);
          }
          break;
        case TC_GET_BATTERY_BANDGAP:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 1);

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            EepromRead(EEPROM_BANDGAP, 1, Mail->Data);
            DeliverMail ((unsigned char *)Mail);
          }
          break;
#ifdef undef
        case TC_PCM_LOOP:
          SendMail (PCM_TASK, 2, "\x0\x1");
          break;
        case TC_PCM_TEST_TX:
          pcm_test_tx (((_TestCmdReqType *)MailPtr)->Parm);   /* parm contains complete message to be sent */ 
          break;
#endif
        case TC_GET_TESTMODE_FLAG:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, 
              sizeof (TestCmdConfType) - 1 + 1);

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            Mail->Data[0] = TestMode;
            DeliverMail ((unsigned char *)Mail);
          }
          break;

        case TESTCMD_ENTER_NATIVE_TESTMODE:
          if ( ( ( _TestCmdReqType *)MailPtr)->Parm[0])
          {
              PRINTF( "NATIVE Testmode length %u, mode %x, carrier %u, addParam %x %x\n\r",
                      length,
                      ( ( _TestCmdReqType *)MailPtr)->Parm[0], 
                      ( ( _TestCmdReqType *)MailPtr)->Parm[1],
                      ( ( _TestCmdReqType *)MailPtr)->Parm[2],
                      ( ( _TestCmdReqType *)MailPtr)->Parm[3]);

              // enter additional native testmode
              NativeTestMode    = ( ( _TestCmdReqType *)MailPtr)->Parm[0];
              NativeTestCarrier = ( ( _TestCmdReqType *)MailPtr)->Parm[1];
              if ( length >= 7)
              {
                  NativeTestAddParam0 = ( ( _TestCmdReqType *)MailPtr)->Parm[2];
                  NativeTestAddParam1 = ( ( _TestCmdReqType *)MailPtr)->Parm[3];
                  if ( length >= 9)
                  {
                      NativeTestAddParam2 = ( ( _TestCmdReqType *)MailPtr)->Parm[4];
                      NativeTestAddParam3 = ( ( _TestCmdReqType *)MailPtr)->Parm[5];
                  }    
                  else
                  {
                      NativeTestAddParam2 = 0x7F;
                      NativeTestAddParam3 = 0;
                  }
                  alwaysEnableSequenceStage = 0;
              }

              DisableInterrupt();
              memset( fp_xbc_XbcState, xbc_state_NATIVE_TESTSLOT, NUMBER_OF_SLOTS);
              EnableInterrupt();
          }
          break;

#if !defined(CODE_OVERLAY)       
        case TESTCMD_ENTER_TESTMODE:
          if(!((_TestCmdReqType *)MailPtr)->Parm[0]) {
            // Exit testmode
            TestMode = 0;
          } else {
            TestMode = 1;
          }
          /* fall-through */
        case TC_SOFTWARE_RESET:
          WarmStart();
          break;
#endif
        case TC_GET_TEMPERATURE_ADC:
          {
            TestCmdConfType *Mail = (TestCmdConfType *)AllocateMailPacket (UI_TASK, sizeof (TestCmdConfType) - 1 + 2 );
            uint16 temp = 0;

            Mail->Primitive = TEST_CMD_cfm;
            Mail->Function = ((_TestCmdReqType *)MailPtr)->Function;
            /* get temperature */ 
            AD_CTRL_REG |= ADC_START;
            while (( AD_CTRL_REG & ADC_START ) != 0 && temp < 0xff ) {
                temp++;
            }
            if ( temp == 0xff )
            {   /* waited too long */ 
                PRINTF( "{%s} %u %d\n", "Error: read temperature, timeout" );
                temp = 0xffff;
            }
            else
            {
                temp = ADC_REG;
                if ( temp > 2960 ) temp = 0xffff;
            }
            AD_CTRL_REG |= ADC_START;  
            *(( uint16  * ) Mail->Data ) = temp;
            { /* change byte order */ 
              unsigned char tmp = Mail->Data[1];
              Mail->Data[1] = Mail->Data[0];
              Mail->Data[0] = tmp;
            }
          }
          break;
        default:
          break;
      }
  }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_link_info( void )
{
    char buf[0x20]; 

    sprintf( buf, "%d%d/%d%d/%d%d %d%d:%d%d", 
        LinkDate[0] >> 4, LinkDate[0] & 0xF,
        LinkDate[1] >> 4, LinkDate[1] & 0xF,
        LinkDate[2] >> 4, LinkDate[2] & 0xF,
        LinkDate[3] >> 4, LinkDate[3] & 0xF,
        LinkDate[4] >> 4, LinkDate[4] & 0xF );
    PRINTF( "link date and time: %s\n", buf ); 
}

#endif /* defined(AVM_PRODTEST) */
