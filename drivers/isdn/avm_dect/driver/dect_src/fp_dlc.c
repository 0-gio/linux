/****************************************************************************
*  Program/file: FP_DLC.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: INFOSEEK
*  CONTROLLING DOCUMENT: ETS 300 175-4 and ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: DLC and LCE layer in FP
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
$Date:   24 Feb 2005 19:57:08  $
$Revision:   1.46  $
$Modtime:   24 Feb 2005 19:53:28  $

*/


#include "driver/os_src/rtxdef.h"
#include "driver/os_src/portdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"

// MiniGap interface
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/prot_int_fp.h"
#include "driver/os_src/eeprom.h"

#include "driver/dect_src/infoseek.h"


#include "driver/dect_src/fp_dlc.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

#include <linux/string.h>
#include <linux/slab.h>

#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif

// protrace
#include "driver/dect_src/ksocktypes.h"
#include "driver/dect_src/protrace.h"
#include "driver/dect_src/mmfp.h"
#ifndef PCCOMPILE
   #define printf rdbg_Printf
#endif

extern uint8 XDATA fStartEncryption[PROJCFG_FP_CC_INSTANCES];

extern uint8 XDATA * DATA GlobalXdataPtr;
extern uint8 DATA GlobalVar1;
extern uint8 DATA GlobalVar2;

extern uint8 lastEcoLevelFromStub;
uint8 pagingRetryN300ToUse = N300;

#define FpDlcPtr   ((FpDlcDataType XDATA*) GlobalXdataPtr)
#define bMcei  GlobalVar1

#ifdef __IAR_SYSTEMS_ICC__
   #if (__IAR_SYSTEMS_ICC__ >= 5)
      #define ASSIGN_FPDLCPTR(x) GlobalXdataPtr = (uint8 XDATA * DATA) x
   #else
      #define ASSIGN_FPDLCPTR(x) GlobalXdataPtr = (typeof(GlobalXdataPtr))x)
   #endif
#else
   #define ASSIGN_FPDLCPTR(x) GlobalXdataPtr = (typeof(GlobalXdataPtr))(x)
#endif


FpDlcDataType XDATA FpDlcData[PROJCFG_FP_DLC_INSTANCES];

/*--- static unsigned short swallow; ---*/  /* testing!!! */

static void CheckForCsFragment(void);
static void ClearBuffers( void);
void LapcBuildIFrame(uint8 fRetrans);
static void Send_RR_Frame(uint8 bNLF);
static void CheckForReleasePending(void);
static void DlReleaseReqAbnormal(uint16 Line);
void StoreCcAndMmData(uint8 *MailPtr);
void HandleCcAndMmDataReq(uint8 *MailPtr);


void SendMacPage(uint16 Line)
{
   UNUSED_PARAM(Line);
   DEB_INFO ("[%u]SendMacPage, send FP_MAC_PAGE_REQ from %u\n", bMcei, Line);
   SendMailP3(FP_CCF_TASK, FP_MAC_PAGE_REQ, FpDlcPtr->lce_header, DEFAULT_TPUI_1, (uint8) (DEFAULT_TPUI_2 | bMcei));
   StartTimer((uint8) (FP_LCE_TIMER_0 + bMcei), LCE03_TIMER_VALUE);
}

void SendMacPage2 (uint8 bHandsetNo, uint8 lce_header)
{
   DEB_INFO ("[%u]SendMacPage2, send FP_MAC_PAGE_REQ\n", bHandsetNo);
   SendMailP3 (FP_CCF_TASK, FP_MAC_PAGE_REQ, lce_header, DEFAULT_TPUI_1, (uint8) (DEFAULT_TPUI_2 | bHandsetNo));
   StartTimer((uint8) (FP_LCE_TIMER_0 + bHandsetNo), LCE03_TIMER_VALUE);
}

static void ClearInstance(void)
{
   ClearBuffers();
   FpDlcPtr->State = FP_DLC_STATE_IDLE;

   FpDlcPtr->iActiveCcTi = 0;
   FpDlcPtr->iActiveMmTi = 0;

   FpDlcPtr->bHandsetNo = 0;

   // Stop all timers.
   StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
   StopTimer((uint8) (FP_DLC_TIMER_0 + bMcei));
   StopTimer((uint8) (FP_DLC_RESOLVER_TIMER_0 + bMcei));

   {
      uint8 *Ptr;
      uint16 iMailLength;

      // Dequeue all queue'ed mails.
      while((Ptr = Queue_GetElement(&FpDlcPtr->LapcQueueReleasePending, &iMailLength, 0)) != NULL)
      {
         HandleCcAndMmDataReq(Ptr);
         Queue_DeQueue(&FpDlcPtr->LapcQueueReleasePending);
      }
   }
}

static void DlReleaseReqAbnormal(uint16 Line)
{
    UNUSED_PARAM(Line);
    DEB_INFO( "[%u]DlReleaseReqAbnormal, send FP_MAC_DIS_REQ from %u\n", bMcei, Line);
    SendMailP1( FP_CCF_TASK, FP_MAC_DIS_REQ, bMcei);
    FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_DISCONNECT_REQUESTED;
    ClearInstance();
}

void DlReleaseReqNormal(void)
{
   StartTimer((uint8) (FP_LCE_TIMER_0 + bMcei), LCE01_TIMER_VALUE);
   FpDlcPtr->State = FP_DLC_STATE_RELEASE_PENDING;
   CheckForReleasePending();
}

unsigned char DlGetHandsetNo (uint8 bMcei)
{
  if ((bMcei < PROJCFG_FP_DLC_INSTANCES) && 
      (FpDlcData[bMcei].State == FP_DLC_STATE_ACTIVE)) {
    return FpDlcData[bMcei].bHandsetNo;
  }
  return 0;
}

void DlSetHandsetNo (uint8 bMcei, uint8 bHandsetNo)
{
  if (bMcei < PROJCFG_FP_DLC_INSTANCES) {
    FpDlcData[bMcei].bHandsetNo = bHandsetNo;
  }
}

void DlSetN250 (uint8 bHandsetNo, uint8 bExtendedRetransmit)
{
  if (bHandsetNo < PROJCFG_FP_DLC_INSTANCES) {
    FpDlcData[bHandsetNo].bExtendedN250 = bExtendedRetransmit;
  }
}

static void ReleaseUpperLayers(void)
{
   uint8 i;

   #ifdef FP_DLC_DEBUG
      printf("ReleaseUpperLayers: %04X %04X,", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
   #endif

   // Release all CC instances.
   for(i=0; i<16; i++)
   {
      if(FpDlcPtr->iActiveCcTi&(0x01<<i))
      {
         // The instance is active.
         SendMailP3(FP_CC_TASK, FP_LCE_CC_RELEASE_LINK_IND, bMcei, 0, (uint8) (i<<4));
      }
   }

   for(i=0; i<16; i++)
   {
      if(FpDlcPtr->iActiveMmTi&(0x01<<i))
      {
         // The instance is active.
         SendMailP3(FP_MM_TASK, FP_LCE_MM_RELEASE_LINK_IND, bMcei, 0, (uint8) (i<<4));
      }
   }

   #ifdef FP_DLC_DEBUG
      printf(" %04X %04X\n", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
   #endif
}


static void LCE_SendPacket(uint8 XDATA *bReceiveBuffer)
{
/*   #ifdef FP_DLC_DEBUG
      printf("Adress %02X, Control %02X, length %d\n",  bReceiveBuffer[0], bReceiveBuffer[1], bReceiveBuffer[2]>>2);
      printf("TI %d, PD %d\n", bReceiveBuffer[3]>>4, bReceiveBuffer[3]&0x0f);
      printf("MessageType %02X\n", bReceiveBuffer[4]);
   #endif  */

   #ifndef PROTOCOL_CORRECT_PARTIAL_RELEASE
   // Clear partial release.
   CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_PARTIAL_RELEASE);
   StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
   #endif
   
   if(FpDlcPtr->State == FP_DLC_STATE_RELEASE_PENDING)
   {
      // In release pending we do not accept data.
      return;

      // This can happen if the handset establish a new call at the same time
      // as an old call is being released.
      //XXXFpDlcPtr->State = FP_DLC_STATE_ACTIVE;
   }

   if(bReceiveBuffer[2]&0x02)
   {
      // More bit set, enqueue the message.
      Queue_EnQueue(&FpDlcPtr->ReceiveQueue, (uint8) ((bReceiveBuffer[2]>>2)), &bReceiveBuffer[3]);

      #ifdef FP_DLC_DEBUG
         LogComment("Queue LCE receive fragment, length %d", (uint8) (bReceiveBuffer[2]>>2));
      #endif
   }
   else
   {
      uint8 bReceiveTask;
      PrimitiveType Primitive;
      uint8 bPD_TI;

      #ifdef FP_DLC_DEBUG
         LogComment("Last LCE receive fragment, length %d", (uint8) (bReceiveBuffer[2]>>2));
      #endif

      {
         uint8 *Ptr;
         uint16 iLength;

         Ptr = Queue_GetElement(&FpDlcPtr->ReceiveQueue, &iLength, 0);

         if(Ptr == NULL)
         {
            bPD_TI = bReceiveBuffer[3];
         }
         else
         {
            bPD_TI = Ptr[0];
         }
      }

      switch(bPD_TI&0x0f)
      {
         case PROT_DIS_LCE:
            break;
         case PROT_DIS_CC:
            bReceiveTask = FP_CC_TASK;
            Primitive = FP_CC_DATA_IND;
            FpDlcPtr->iActiveCcTi |= (uint16) ((0x01<<(bPD_TI>>4)));
            goto label_SendMail;

         case PROT_DIS_CISS:
            bReceiveTask = FP_CC_TASK;      /* HACK: map this Siemens Traffic to CC */
            Primitive = FP_CISS_DATA_IND;
            /*--- FpDlcPtr->iActiveCissTi |= (uint16) ((0x01<<(bPD_TI>>4))); ---*/
            goto label_SendMail;

         case PROT_DIS_MM:
            #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
            // Clear partial release.
            CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_PARTIAL_RELEASE);
            StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
            #endif
            bReceiveTask = FP_MM_TASK;
            Primitive = FP_MM_DATA_IND;
            #ifdef FP_DLC_DEBUG
               printf("FP_MM_DATA_IND: Ti%d, %04X %04X,", bPD_TI>>4, FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
            #endif
            FpDlcPtr->iActiveMmTi |= (uint16) ((0x01<<(bPD_TI>>4)));
            #ifdef FP_DLC_DEBUG
               printf(" %04X %04X\n", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
            #endif

            label_SendMail:

            // Complete packet received.
            {
               uint8 bTotalPacketLength;

               bTotalPacketLength = (uint8) (bReceiveBuffer[2]>>2);

               {
                  uint8 i = 0;
                  uint16 iLength;

                  while(Queue_GetElement(&FpDlcPtr->ReceiveQueue, &iLength, i) != NULL)
                  {
                     #ifdef FP_DLC_DEBUG
                        LogComment("Get element, i = %d, length %d", i, iLength);
                     #endif

                     i++;
                     bTotalPacketLength += (uint8) iLength;
                  }
               }

               #ifdef FP_DLC_DEBUG
                  LogComment("Total packet length %d, mail length %d", bTotalPacketLength, (uint16) (sizeof(FpLceNwlDataType) - 1 - 2 + bTotalPacketLength));
               #endif

               {
                  FpLceNwlDataType *NewMailPtr;
                  uint8 *Ptr;
                  uint8 Offset = 0;
                  uint16 iLength;

                  NewMailPtr = (FpLceNwlDataType*) AllocateMailPacket(bReceiveTask, (uint16) (sizeof(FpLceNwlDataType) - 1 - 2 + /*bLength*/bTotalPacketLength));
                  NewMailPtr->PrimitiveIdentifier = Primitive;
                  NewMailPtr->bInstance = bMcei;
                  NewMailPtr->bLength = bTotalPacketLength;

                  // Copy the queued fragments.
                  while((Ptr = Queue_GetElement(&FpDlcPtr->ReceiveQueue, &iLength, 0)) != NULL)
                  {
                     memcpy(((uint8*) &NewMailPtr->bTI_PD) + Offset, Ptr, iLength);
                     Queue_DeQueue(&FpDlcPtr->ReceiveQueue);
                     Offset += (uint8) iLength;
                  }

                  // Copy last fragment
                  memcpy(((uint8*) &NewMailPtr->bTI_PD) + Offset, &bReceiveBuffer[3], (uint8) (bReceiveBuffer[2]>>2));
               }
            }
            break;
          default:
            DEB_INFO ("LCE_SendPacket, unhandled prot disc 0x%x\n",
                bPD_TI);
            break;
      }
   }
}


#if defined(PCCOMPILE) || !defined(CPU_8051)
static uint8 CheckCarry(uint16 wSumValue)
{
   uint8 bCarry = 0;

   if(wSumValue > 255)
      bCarry = 1;

  return (bCarry);
}
#endif


static void GetCheckSum_step_b_c(uint8 *bDataPtr, uint8 bLength, uint8 *C0, uint8 *C1)
{
   uint8 i;
   #if defined(PCCOMPILE) || !defined(CPU_8051)
      uint8 CY;
   #endif

   *C0 = 0;
   *C1 = 0;

   for(i = 0; i < bLength; i++)
   {
      #if defined(PCCOMPILE) || !defined(CPU_8051)
         // Simulate the CY flag from C51
         CY = CheckCarry((uint16) (((uint16) *C0) + ((uint16) bDataPtr[i])));
      #endif
      (*C0) += bDataPtr[i]; // if CY set then the value is rolled over
      if(CY || ((*C0) == 255)) // modulus 255
         (*C0)++;

      #if defined(PCCOMPILE) || !defined(CPU_8051)
         // Simulate the CY flag from target
         CY = CheckCarry((uint16) (((uint16) *C1) + ((uint16) *C0)));
      #endif
      (*C1) += (*C0); // if CY set then the value is rolled over
      if(CY || ((*C1) == 255)) // modulus 255
         (*C1)++;
   }
}

static void GetCheckSum(uint8 *bDataPtr, uint8 bLength)
{
    uint8 C0, C1, bTemp1, bTemp2;

    // Calculate the checksum, see B.2 in EN 300 175-4
    // Step a)
    *(bDataPtr + bLength - 2) = 0;
    *(bDataPtr + bLength - 1) = 0;

    // Step b) and c)
    GetCheckSum_step_b_c(bDataPtr, bLength, &C0, &C1);

    // Step d)
    // Operation Mod255(C0 - C1)
    bTemp1 = (uint8) (C0 - C1);
    if(C0 < C1)   // Ex. C0 = 3, C1 = 4, C0 - C1 must be -1 (254) but
       bTemp1--;  // ACC after operation = 255 because of Mod256 => -1 from ACC

    *(bDataPtr + bLength - 2) = bTemp1;

    // Operation Mod255(C1 - (2*C0))
    bTemp1 = (uint8) (C0 << 1);   // Ex. C0 = 0x80, Mod255(C0 * 2) = 1, but
    if(C0 > 127)        // ACC after operation = 0x00
       bTemp1++;        // because of Mod256 that why +1 to ACC
    bTemp2 = (uint8) (C1 - bTemp1);
    if (C1 < bTemp1)    // modulus 255
       bTemp2--;

    *(bDataPtr + bLength - 1) = bTemp2;

    // Set link signature
    #ifdef FP_DLC_DEBUG
       printf("GetCheckSum, Mcei %d, length %d, %d %d\n", bMcei, bLength, bTemp1, bTemp2);
    #endif

    if ( bMcei)            
    {
        *( bDataPtr + bLength - 2) ^= DEFAULT_TPUI_1; 
        *( bDataPtr + bLength - 1) ^= DEFAULT_TPUI_2 | bMcei;
    }
}



/******************************************************************************
* Name       : LapcReceiveFrame                                               *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
static void LapcReceiveFrame(uint8 XDATA *bReceiveBuffer)
{
   uint8 bTempControl;
   uint8 bFrameFormat;
   uint8 n_r;

   #ifdef FP_DLC_DEBUG
      LogComment("LapcReceiveFrame");
   #endif

   bTempControl = bReceiveBuffer[1];  // Shadow of control field
   bFrameFormat = (uint8) (bTempControl&0x03);          // Format of frame

   switch(bFrameFormat)
   {
      case 0x00:  // I-Frame
      case 0x02:  // I-Frame
         #ifdef FP_DLC_DEBUG
            LogComment("I-Frame with N(s)=%d,N(r)=%d is received\n", (bTempControl >> 1) & 0x07,(bTempControl >> 5) & 0x07);
         #endif
         // compare N(s) in the received frame with the local value of V(r)
         if(((bTempControl >>1) & 0x07) == GET_VR(FpDlcPtr->bFlags))
         {
            // Store L2-Frame (else throw away L2-Frame and do nothing)
            FpDlcPtr->bFlags ^= FP_DLC_FLAGS_VR;
             
            LCE_SendPacket(bReceiveBuffer);
         }
         goto Label2; // continue with acknowledgement of own sent frames

      case 0x01:  // S-Frame
         if((bTempControl & 0x0C) == 0)
         {
            #ifdef FP_DLC_DEBUG
               printf("RR-Frame with N(r)=%d is received, Va %d, Vs %d\n", (bTempControl >> 5) & 0x07, GET_VA(FpDlcPtr->bFlags), GET_VS(FpDlcPtr->bFlags));
            #endif
            if(bReceiveBuffer[0] != 0x13)        // Address
            {
               #ifdef FP_DLC_DEBUG
                  printf("Error in address field in Dlc\n");
               #endif
               break;         // ignore invalid frame
            }

            Label2:
            // Compare N(r) (acknowleged rx frame) in the received frame with the local value of V(s)
            n_r = (uint8) ((bTempControl >>5) & 0x07);
            if(n_r == GET_VS(FpDlcPtr->bFlags)) // LAPC in FP has received frame with correct ack, no outstanding ack.
            {
               if(GET_VA(FpDlcPtr->bFlags) != GET_VS(FpDlcPtr->bFlags))
               {
                  // new acknowledgement of an unack. frame detected
//                  FpDlcPtr->bVa = n_r; // Receive ack
                  if(n_r)
                  {
                     SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_VA);
                  }
                  else
                  {
                     CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_VA);
                  }
                  StopTimer((uint8) (FP_DLC_TIMER_0 + bMcei)); // DL.04

                  // No segmenting, acknowledge the packet.
                  Queue_DeQueue(&FpDlcPtr->LapcQueue);

                  {
                     uint16 iTmp;

                     if(Queue_GetElement(&FpDlcPtr->LapcQueue, &iTmp, 0) != NULL)
                     {
                        LapcBuildIFrame(0);
                     }
                     else
                     {
                        if(bFrameFormat == 0x01) { // S-Frame
                           return;
                        }
                     }
                  }
               }
            }
            if(!(bFrameFormat & 0x01)) // I-Frame
            {
               Send_RR_Frame(0);
            }
            break;
         }

         #ifdef TNT_PRINT
            printf("Invalid Control-Field in Lapc\n");
         #endif
         break;
   }
}

static void DLC_ReceiveFrameBypassed( uint8 *receiveBuffer, uint8 receiveBufferLength, FpMacCoDataIndType_Extension *dataIndExt)
{
    switch ( receiveBuffer[1] & 0x03)
    {
        case 0x00 :  // I-Frame
        case 0x02 :  // I-Frame
            // DEB_ERR( "[%d, %*B] rec I frame %*B\n", dataIndExt->partToActAs, 3, dataIndExt->lsig, receiveBufferLength, receiveBuffer);

            switch ( receiveBuffer[3] & 0x0F)
            {
                case PROT_DIS_CC :
                    if ( receiveBuffer[4] != CC_SETUP)
                        break;
                    // CC_SETUP fall through to assign link signature for auth/crypt purpose in MM module

                case PROT_DIS_MM :
                    MM_ReceiveFrameBypassed( receiveBuffer, receiveBufferLength, dataIndExt);
                    break;

                case PROT_DIS_LCE :
                    break;
         
                case PROT_DIS_CISS :
                    break;
            }
            break;
    }
}

/******************************************************************************
* Name       : LapcBuildIFrame                                                *
* Input      :                                                                *
* Output     :                                                                *
* Modifies   :                                                                *
*-----------------------------------------------------------------------------*
* Description: Common call procedure                                          *
******************************************************************************/
void LapcBuildIFrame(uint8 bRetrans)
{
    uint8  XDATA *Ptr;
    uint16 bLength;
   
    Ptr = (uint8*) Queue_GetElement(&FpDlcPtr->LapcQueue, &bLength, 0);

    if(Ptr == NULL)
    {
        DEB_ERR("Queue is empty\n");
        return;
    }
    // Address field.
    *(Ptr) = 0x13; // NLF = 0, LLN = Class A, C/R = Command, SAPI = 0, RES = 1

    // Control field
    *(Ptr+1) = (uint8) ((GET_VS(FpDlcPtr->bFlags)<<1) | (GET_VR(FpDlcPtr->bFlags)<<5));
    if(bRetrans)
    {
       *(Ptr+1) ^= 0x02;    // Decrement bVs if retransmission.
    }
    
    GetCheckSum(Ptr, (uint8) bLength);

    // Print the data.
    #ifdef FP_DLC_DEBUG
    {
       uint8 i;

       printf("Length %d, Data: ", bLength);
       for(i=0; i<bLength; i++)
       {
          printf("%02X ", Ptr[i]);
       }
       printf("\n");
    }
    #endif

    {
       uint8 Index;

       if(FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == 0)
          Index = 0;
       else
          Index = 1;

       FpDlcPtr->LcQueuePtrArr[Index].bLength           = bLength;
       FpDlcPtr->LcQueuePtrArr[Index].bNumberOfSegments = (uint8) (bLength/SEGMENT_LENGTH);
       FpDlcPtr->LcQueuePtrArr[Index].DataPtr           = Ptr;

       PROTRACE_TraceData_DECT_DLC_Frame( PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                          PROTRACE_DECT_DLC_DIRECTION_SEND,
                                          PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED,
                                          bMcei, 
                                          0, // reserved
                                          FpDlcPtr->LcQueuePtrArr[Index].DataPtr,
                                          FpDlcPtr->LcQueuePtrArr[Index].bLength,
                                          FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig : 0, 
                                          FpDlcPtr->lastDataIndExtValid ? sizeof( FpDlcPtr->lastDataIndExt.lsig) : 0);
    }

    if ( FpDlcPtr->lastDataIndExtValid ? !( ( FpDlcPtr->lastDataIndExt.lsig[0] & 0x0F) == 0x0E) : 0)            
    {
        *( Ptr + bLength - 2) ^= FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig[1] : 0; 
        *( Ptr + bLength - 1) ^= FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig[2] : 0;
    }

    CheckForCsFragment();

    if(bRetrans == 0)
    {
//       FpDlcPtr->bVs ^= 0x01;
       FpDlcPtr->bFlags ^= FP_DLC_FLAGS_VS;
       FpDlcPtr->bRetrans = 0;
    }

    // Start the DL.04 timer.
    StartTimer((uint8) (FP_DLC_TIMER_0 + bMcei), DLC_04_TIMER_VALUE);
}

static void Send_RR_Frame(uint8 bNLF)
{
    // Address field.
    FpDlcPtr->bRrData[0] = 0x11;
    if(bNLF)
    {
        FpDlcPtr->bRrData[0] |= 0x80;
    }

    // Control field
//    FpDlcPtr->bRrData[1] = (uint8) (0x01 | (FpDlcPtr->bVr<<5));
    FpDlcPtr->bRrData[1] = (uint8) (0x01 | (GET_VR(FpDlcPtr->bFlags)<<5));

    // Length field
    FpDlcPtr->bRrData[2] = 0x01;

    #ifdef PROTOCOL_ADVANCED_CONNECTIONS
       FpDlcPtr->bRrData[3] = FpDlcPtr->bRrData[4] = FpDlcPtr->bRrData[5] = 0;
    #endif

    // Checksum.
    GetCheckSum(FpDlcPtr->bRrData, SEGMENT_LENGTH);

    {
       uint8 Index;

       if(FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == 0)
          Index = 0;
       else
          Index = 1;

       FpDlcPtr->LcQueuePtrArr[Index].bLength           = SEGMENT_LENGTH;
       FpDlcPtr->LcQueuePtrArr[Index].bNumberOfSegments = 1;
       FpDlcPtr->LcQueuePtrArr[Index].DataPtr           = FpDlcPtr->bRrData;

       PROTRACE_TraceData_DECT_DLC_Frame( PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                          PROTRACE_DECT_DLC_DIRECTION_SEND,
                                          PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED,
                                          bMcei, 
                                          0, // reserved
                                          FpDlcPtr->LcQueuePtrArr[Index].DataPtr,
                                          FpDlcPtr->LcQueuePtrArr[Index].bLength,
                                          FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig : 0, 
                                          FpDlcPtr->lastDataIndExtValid ? sizeof( FpDlcPtr->lastDataIndExt.lsig) : 0);
    }

    if ( FpDlcPtr->lastDataIndExtValid ? !( ( FpDlcPtr->lastDataIndExt.lsig[0] & 0x0F) == 0x0E) : 0)            
    {
        *( FpDlcPtr->bRrData + SEGMENT_LENGTH - 2) ^= FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig[1] : 0; 
        *( FpDlcPtr->bRrData + SEGMENT_LENGTH - 1) ^= FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig[2] : 0;
    }

    CheckForCsFragment();
}

static void HandleLcDataInd(uint8 XDATA *bReceiveBuffer)
{
   #ifdef FP_DLC_DEBUG
      LogComment("LC packet received, length %d\n", (uint8) (1 + 1 + 1 + (bReceiveBuffer[2] >> 2)));
   #endif
                     
   switch(FpDlcPtr->State)
   {
      case FP_DLC_STATE_INCOMMING_PENDING:
      case FP_DLC_STATE_INCOMMING_PENDING_PAGING:
         // The frame must be an I-frame with NLF set.
         if(((bReceiveBuffer[1]&0x01) == 0x00) && (bReceiveBuffer[0]&0x80))
         {
            // Reset class A sequence variables.
//            FpDlcPtr->bVs = 0;
//            FpDlcPtr->bVa = 0;
            CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_VA | FP_DLC_FLAGS_VS);
//            FpDlcPtr->bVr = 1;
            SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_VR);

            // Send a RR response frame.
            Send_RR_Frame(1);

            if ((bReceiveBuffer[2]>>2) > 0)      /* Laenge */
            {
               if(FpDlcPtr->State == FP_DLC_STATE_INCOMMING_PENDING_PAGING)
               {
                  uint8 *PortIdPtr;

                  PortIdPtr = infoseek_GetInfoElement(IE_PORT_ID, &bReceiveBuffer[5], (uint16) ((bReceiveBuffer[2]>>2) - 2));

                  // The packet must be a LCE_PAGE_RESPONSE, and wee can'nt receive unassigned page response.
                  if((PortIdPtr != NULL) && (bMcei != 0))
                  {
                     uint8 bIpuiLengthLength;
                     uint8 bTmpIpuiArr[5];

                     bIpuiLengthLength = (uint8) (((IePortIdType*) PortIdPtr)->bLength&0x7f);
                     EepromRead((uint16) (EEPROM_IPUI_1 + 5*(bMcei-1)), 5, bTmpIpuiArr);

                     if((bIpuiLengthLength != 40) || memcmp(bTmpIpuiArr, ((IePortIdType*) PortIdPtr)->bData, 5))
                     {

                        uint8 XDATA bDataArr[20];

                        DEB_WARN ("[%u]LCE_PAGE_RSP adr mismatch, %u, ee:%*B, pp:%*B\n",
                            bMcei,
                            bIpuiLengthLength, 5, bTmpIpuiArr, 5, ((IePortIdType*) PortIdPtr)->bData);
                        // Clear the LAPC queue.
                        {
                              uint16 iLength;

                           while(Queue_GetElement(&FpDlcPtr->LapcQueue, &iLength, 0) != NULL)
                           {
                              Queue_DeQueue(&FpDlcPtr->LapcQueue);
                           }
                        }
                        ReleaseUpperLayers();

                        ((FpLceNwlDataType*) bDataArr)->bLength = (uint8) (2 + ((IePortIdType*) PortIdPtr)->bInfoLength + 2);
                        ((FpLceNwlDataType*) bDataArr)->bTI_PD = 0x80 | PROT_DIS_LCE; // TF = 1
                        ((FpLceNwlDataType*) bDataArr)->bMessageType = LCE_PAGE_REJECT;
                        memcpy(((FpLceNwlDataType*) bDataArr)->InformationElements, PortIdPtr, ((IePortIdType*) PortIdPtr)->bInfoLength + 2);

                        StoreCcAndMmData(bDataArr);
                        LapcBuildIFrame(0);

                        DlReleaseReqNormal();
                        return;
                     }
                     else
                     {
                        FpDlcPtr->State = FP_DLC_STATE_ACTIVE;

                        LapcBuildIFrame(0);

                        StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
                        return;
                     }
                  }
               }
            }
            else
            {
               if(FpDlcPtr->State == FP_DLC_STATE_INCOMMING_PENDING)
               {
                  uint16 iTmp;

                  FpDlcPtr->State = FP_DLC_STATE_ACTIVE;

                  // If we setup from the base and handset at the same time
                  // If we receive a CC_DATA_REQ in FP_DLC_STATE_INCOMMING_PENDING
                  // it will be send here.
                  if(Queue_GetElement(&FpDlcPtr->LapcQueue, &iTmp, 0) != NULL)
                  {
                     if(GET_VS(FpDlcPtr->bFlags) == GET_VA(FpDlcPtr->bFlags))
                     {
                        // Ready to send a new L2 Frame
                        LapcBuildIFrame(0);
                     }
                  }
                  return;
               }
               else
               {
                  // This can happan if the handset makes an outgoing call
                  // at the same time as the base pages the handset.
                  DEB_WARN ("[%u]HandleLcDataInd, send FP_MAC_DIS_REQ, %u\n",
                     bMcei, FpDlcPtr->State);

                  // request MAC layer to disconnect
                  SendMailP1(FP_CCF_TASK, FP_MAC_DIS_REQ, bMcei);
                  if (FpDlcPtr->State == FP_DLC_STATE_INCOMMING_PENDING_PAGING) {
                      /* bestaetigendes DIS_IND als Trigger fuer den erneuten Page */
                      /* Testfall: Serviceverbindung vom Siemens steht, wenn dect_manager neu */
                      /* gestartet wird: initialen Servicecall kommt nicht durch (evtl., weil */
                      /* vorher noch eine Facilityverbindung aufgebaut wird */
                      FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_PAGING_REQUEST_PENDING;
                  } else {
                      FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_DISCONNECT_REQUESTED;
                  }

                  // but also set timer to page later
                  FpDlcPtr->State = FP_DLC_STATE_PAGING;
                  StartTimer((uint8) (FP_LCE_TIMER_0 + bMcei), LCE03_TIMER_VALUE);
                  return;
               }
            }

            // Not the correct respons, release the link.
            DlReleaseReqAbnormal(__LINE__);
         }
         else
         {
            DEB_WARN("[%u]Ill first frame %02X %02X %02X\n", 
                bMcei,
                bReceiveBuffer[0], bReceiveBuffer[1], bReceiveBuffer[2]);
            // Reject the frame.
         }
         break;

      case FP_DLC_STATE_ACTIVE:
         if(((bReceiveBuffer[1]&0x01) == 0x00) && (bReceiveBuffer[0]&0x80))
         {
            // Send a NLF response frame.
            Send_RR_Frame( 1);
         }
         else
         {
             LapcReceiveFrame(bReceiveBuffer);
             #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
                if(FpDlcPtr->bFlags&(FP_DLC_FLAGS_CC_SETUP_PARTIAL_RELEASE | FP_DLC_FLAGS_MM_SETUP_PARTIAL_RELEASE))
                {
                   CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_CC_SETUP_PARTIAL_RELEASE | FP_DLC_FLAGS_MM_SETUP_PARTIAL_RELEASE);
                   #ifdef FP_DLC_DEBUG
                      LogComment("SETUP PARTIAL RELEASE: Empty queue");
                   #endif
                   // Dequeue all queue'ed mails.
                   {
                      uint16 iMailLength;

                      while(Queue_GetElement(&FpDlcPtr->LapcQueueReleasePending, &iMailLength, 0) != NULL)
                      {
                         Queue_DeQueue(&FpDlcPtr->LapcQueueReleasePending);
                      }
                   }
                }
             #endif
         }
         break;
      case FP_DLC_STATE_RELEASE_PENDING:
         LapcReceiveFrame(bReceiveBuffer);
         CheckForReleasePending();
         break;
   }
}

static void CheckForCsFragment(void)
{
    uint8 txCsSegmentProcessed;

    do
    {
        txCsSegmentProcessed = 0;

        if ( ( FpDlcPtr->txCsSegmentQueueSize && ( FpDlcPtr->txCsSegmentsPending < FpDlcPtr->txCsSegmentQueueSize))
          || ( !FpDlcPtr->txCsSegmentQueueSize && ( FpDlcPtr->bFlags & FP_DLC_FLAGS_MAC_CO_DTR_IND)))
        {
/*
if ( FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == ( FpDlcPtr->LcQueuePtrArr[0].bLength / SEGMENT_LENGTH))
    PRINTF( "Frame: %d %d %d, %*B\n",
            FpDlcPtr->txCsSegmentsPending,
            FpDlcPtr->txCsSegmentQueueSize,
            FpDlcPtr->LcQueuePtrArr[0].bLength, 
            FpDlcPtr->LcQueuePtrArr[0].bLength, FpDlcPtr->LcQueuePtrArr[0].DataPtr);
*/
            if ( FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments > 0)
            {
                uint8 bSendFragments = 1;

                #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                if(SEGMENT_LENGTH == 8)
                {
                   if(FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments > 3)
                   {
                      bSendFragments = 4;
                   }
                   else
                   {
                      bSendFragments = FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments;
                   }

                   {
                      recFpMacCoDataCfReqType *NewMailPtr;

                      NewMailPtr = (recFpMacCoDataCfReqType*) AllocateMailPacket(FP_CCF_TASK, sizeof(recFpMacCoDataCfReqType));
                      NewMailPtr->PrimitiveIdentifier = FP_MAC_CF_DATA_REQ;
                      NewMailPtr->bInstance = bMcei;
                      NewMailPtr->bNumberOfSegments = bSendFragments;
                      NewMailPtr->bDataPtr = FpDlcPtr->LcQueuePtrArr[0].DataPtr;
                      DeliverMail((uint8*) NewMailPtr);
                   }
                }
                else
                #endif
#ifdef undef
                if ( !( ++swallow & 63)) {
                    DEB_ERR ("LapcReceiveFrame, swallow MAC-Frame\n");   /* testing!!! */
                } else
#endif
                {
                    if ( FpDlcPtr->txCsSegmentQueueSize)
                    {
                        FpMacTxMultipleSegmentDataReqType *NewMailPtr;

                        NewMailPtr = ( FpMacTxMultipleSegmentDataReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacTxMultipleSegmentDataReqType));
                        NewMailPtr->PrimitiveIdentifier = FP_MAC_TX_MULTIPLE_SEGMENT_DATA_REQ;
                        NewMailPtr->bInstance           = bMcei;
                        
                        bSendFragments = FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments;
                        if ( ( bSendFragments * SEGMENT_LENGTH) > FP_MAC_TX_MULTIPLE_SEGMENT_MAX_DATA_LENGTH)
                            bSendFragments = FP_MAC_TX_MULTIPLE_SEGMENT_MAX_DATA_LENGTH / SEGMENT_LENGTH;
                        if ( bSendFragments > ( FpDlcPtr->txCsSegmentQueueSize - FpDlcPtr->txCsSegmentsPending))
                            bSendFragments = FpDlcPtr->txCsSegmentQueueSize - FpDlcPtr->txCsSegmentsPending;

                        NewMailPtr->dataLength = bSendFragments * SEGMENT_LENGTH;
                        memcpy( NewMailPtr->dataBuffer, FpDlcPtr->LcQueuePtrArr[0].DataPtr, bSendFragments * SEGMENT_LENGTH);
/*
PRINTF( "Fragments: %d, %*B\n", 
        bSendFragments, 
        ( bSendFragments * SEGMENT_LENGTH), FpDlcPtr->LcQueuePtrArr[0].DataPtr);
*/
                        DeliverMail( ( uint8 *)NewMailPtr);
                    }
                    else
                    {
                        FpMacCoDataReqType *NewMailPtr;

                        NewMailPtr = ( FpMacCoDataReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacCoDataReqType));
                        NewMailPtr->PrimitiveIdentifier = FP_MAC_CO_DATA_REQ;
                        NewMailPtr->bInstance           = bMcei;
                        memcpy( NewMailPtr->bData, FpDlcPtr->LcQueuePtrArr[0].DataPtr, 5);
                        /*--- DEB_INFO ("MAC_CO_DATA_REQ: %*B\n", ---*/
                        /*--- 5, NewMailPtr->bData); ---*/
                        DeliverMail( ( uint8 *)NewMailPtr);
                    }
                }

                FpDlcPtr->txCsSegmentsPending += bSendFragments;
                CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_MAC_CO_DTR_IND);

                FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments -= bSendFragments;
                FpDlcPtr->LcQueuePtrArr[0].DataPtr += ( bSendFragments * SEGMENT_LENGTH);
                if ( FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == 0)
                {
                    if(FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments > 0)
                    {
                        FpDlcPtr->LcQueuePtrArr[0].bLength           = FpDlcPtr->LcQueuePtrArr[1].bLength;
                        FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments = FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments;
                        FpDlcPtr->LcQueuePtrArr[0].DataPtr           = FpDlcPtr->LcQueuePtrArr[1].DataPtr;

                        FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments = 0;
                    }
                }
                txCsSegmentProcessed++;
            }
        }
    } while ( txCsSegmentProcessed);
}

static void CheckForReleasePending(void)
{
/*   if(FpDlcPtr->bFlags&FP_DLC_FLAGS_LCE_PAGE_REJECT)
   {
      if((FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == 0) &&
         (FpDlcPtr->bFlags&FP_DLC_FLAGS_MAC_CO_DTR_IND))
      {
         CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_LCE_PAGE_REJECT);
         SendMailP1(FP_CCF_TASK, FP_MAC_DIS_REQ, bMcei);
      }
   }
   else*/ if(FpDlcPtr->State == FP_DLC_STATE_RELEASE_PENDING)
   {
      uint16 iTmp;

      #ifdef FP_DLC_DEBUG
         printf("Release pending %d %d %d\n", Queue_GetElement(&FpDlcPtr->LapcQueue, &iTmp, 0), FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments, (FpDlcPtr->bFlags&FP_DLC_FLAGS_MAC_CO_DTR_IND));
      #endif

      // Check if there are any data in the buffers.
      if( ( Queue_GetElement( &FpDlcPtr->LapcQueue, &iTmp, 0) == NULL) 
         && ( FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments == 0) 
         && ( /*( FpDlcPtr->txCsSegmentQueueSize && !FpDlcPtr->txCsSegmentsPending)
           ||*/ ( /*!FpDlcPtr->txCsSegmentQueueSize &&*/ ( FpDlcPtr->bFlags & FP_DLC_FLAGS_MAC_CO_DTR_IND))))
      {
         DlReleaseReqAbnormal(__LINE__);
      }
   }
}

void StoreCcAndMmData(uint8 *MailPtr)
{
//   uint8 bLength;
   uint8 bDataLength;
   uint8 bNumberOfFillBytes;
   uint8 *Ptr;
   _BIT fSetMoreBit;
   uint8 bPacketLength = ((FpLceNwlDataType*) MailPtr)->bLength;
   uint8 *DataPtr = &((FpLceNwlDataType*) MailPtr)->bTI_PD;

//   DEB_INFO("StoreCcAndMmData, %*B\n",  bPacketLength, DataPtr);
   do
   {
      if(bPacketLength > 63)
      {
         #ifdef PROTOCOL_ADVANCED_CONNECTIONS
         // For advanced/Cf connections it is most optimal to fill as many
         // fragments in each frame, i.e. avoiding frames with only
         // 1 segment. A datalength of 59 fills 2 segments.
         if(SEGMENT_LENGTH == 8)
         {
            bDataLength = 59;
         }
         else
         #endif
         {
            bDataLength = 63;
         }
         bPacketLength -= (uint8) bDataLength;
         fSetMoreBit = 1;
      }
      else
      {
         bDataLength = bPacketLength;
         bPacketLength = 0;
         fSetMoreBit = 0;
      }

      // Fill field.
      bNumberOfFillBytes = (uint8) ((bDataLength+5)%SEGMENT_LENGTH);
      if(bNumberOfFillBytes != 0)
         bNumberOfFillBytes = (uint8) (SEGMENT_LENGTH - bNumberOfFillBytes);

      // Not only the S-Format message (see chapter 7 in 300 175-5) but the complete
      // FA frame (see chapter 6 in 300 175-4) is stored in the queue. This makes it
      // easier to calculate the checksum and fragment the frame in Cs fragments.
      Ptr = Queue_EnQueue(&FpDlcPtr->LapcQueue, (uint8) (bDataLength + 5 + bNumberOfFillBytes), 
          DataPtr - 3);

      if(Ptr == NULL)
      {
        DEB_ERR("No space in queue\n");
        return;
      }
      DataPtr += bDataLength;

      Ptr[2] = (uint8) ((bDataLength<<2) | 0x01);
      if(fSetMoreBit)
      {
         Ptr[2] |= 0x02;
      }

      #ifdef FP_DLC_DEBUG
          printf("StoreCcAndMmData, %02X %02X %02X %02X %02X\n", Ptr[0], Ptr[1], Ptr[2], Ptr[3], Ptr[4]);
      #endif

      // Fill bytes
      {
         uint8 i;

         for(i=0; i<bNumberOfFillBytes; i++)
            Ptr[bDataLength + 3 + i] = 0xf0;
      }
   } while(bPacketLength > 0);
}


void HandleCcAndMmDataReq(uint8 *MailPtr)
{
   switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
   {
      case FP_CC_DATA_REQ:
         #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
            if((FpDlcPtr->iActiveCcTi == 0) && (FpDlcPtr->iActiveMmTi == 0) &&  (FpDlcPtr->bFlags&FP_DLC_FLAGS_PARTIAL_RELEASE))
            {
               // This is to catch the situation where we have a partial release, that runs out just
               // after we have started the call. In the situation the handset times out and releases
               // the call, before the message is transfered.
               SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_CC_SETUP_PARTIAL_RELEASE);
               #ifdef FP_DLC_DEBUG
                  LogComment("SETUP PARTIAL RELEASE: Initiate CC");
               #endif
               {
                  uint16 iMailLength;
                  TaskIdentifier Task;

                  os_GetMailInfo(MailPtr, &iMailLength, &Task, &Task);
                  Queue_EnQueue(&FpDlcPtr->LapcQueueReleasePending, iMailLength, MailPtr);
               }
            }
         #endif
         FpDlcPtr->iActiveCcTi |= (uint16) ((0x01<<((0x80 ^ ((FpLceNwlDataType*) MailPtr)->bTI_PD)>>4)));
         goto label_HandleUpperLayerData;
      case FP_MM_DATA_REQ:
         #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
            if((FpDlcPtr->iActiveCcTi == 0) && (FpDlcPtr->iActiveMmTi == 0) && (FpDlcPtr->bFlags&FP_DLC_FLAGS_PARTIAL_RELEASE))
            {
               SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_MM_SETUP_PARTIAL_RELEASE);
               #ifdef FP_DLC_DEBUG
                  LogComment("SETUP PARTIAL RELEASE: Initiate MM");
               #endif
               {
                  uint16 iMailLength;
                  TaskIdentifier Task;

                  os_GetMailInfo(MailPtr, &iMailLength, &Task, &Task);
                  Queue_EnQueue(&FpDlcPtr->LapcQueueReleasePending, iMailLength, MailPtr);
               }
            }
         #endif
         #ifdef FP_DLC_DEBUG
            DEB_TRC("[%u]FP_MM_DATA_REQ: Ti%d %d, %04X %04X,", 
                bMcei,
                ((0x80 ^ ((FpLceNwlDataType*) MailPtr)->bTI_PD)>>4),
                ((FpLceNwlDataType*) MailPtr)->bTI_PD>>4,
                FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         #endif
         FpDlcPtr->iActiveMmTi |= (uint16) ((0x01<<((0x80 ^ ((FpLceNwlDataType*) MailPtr)->bTI_PD)>>4)));
         #ifdef FP_DLC_DEBUG
            printf(" %04X %04X\n", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         #endif

         label_HandleUpperLayerData:

         #ifdef PROCESS_ADV_INFOELE
         switch( ( ( recDataType*)MailPtr)->PrimitiveIdentifier)
         {
             case FP_CC_DATA_REQ:
                 IE_CheckInfoElementBuffer( IE_INFORMATION_SOURCE_CALL_CONTROL,
                                            IE_TRAILER_MESSAGE_DIRECTION_OUTBOUND,
                                            ( ( FpLceNwlDataType *)MailPtr)->bMessageType,
                                            bMcei,
                                            ( ( FpLceNwlDataType *)MailPtr)->InformationElements,
                                            ( ( FpLceNwlDataType *)MailPtr)->bLength - 2);
                 break;
             case FP_MM_DATA_REQ:
                 IE_CheckInfoElementBuffer( IE_INFORMATION_SOURCE_MOBILITY_MANAGEMENT,
                                            IE_TRAILER_MESSAGE_DIRECTION_OUTBOUND,
                                            ( ( FpLceNwlDataType *)MailPtr)->bMessageType,
                                            bMcei,
                                            ( ( FpLceNwlDataType *)MailPtr)->InformationElements,
                                            ( ( FpLceNwlDataType *)MailPtr)->bLength - 2);
                 break;
         }
         #endif

         switch(FpDlcPtr->State)
         {
            case FP_DLC_STATE_IDLE:
               switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
               {
                  case FP_CC_DATA_REQ:
                     {
                       uint8 *BasicService;

                       if ((((FpLceNwlDataType *)MailPtr)->bMessageType == CC_SETUP) &&
                           (BasicService = infoseek_GetInfoElement (IE_BASIC_SER, 
                           ((FpLceNwlDataType *)MailPtr)->InformationElements, 
                           ((FpLceNwlDataType *)MailPtr)->bLength - 2)) &&
                           ((BasicService[1] & BASIC_SERVICE_MASK) == WIDEBAND_SPEECH_DEFAULTS)) {
                         /* for SETUP with Wideband speech defailt: long slot page */
                         FpDlcPtr->lce_header = LCE_HEAD_LONG_SLOT;
                       } else {
                         FpDlcPtr->lce_header = LCE_HEAD_MIN_DELAY;
                       }
                     }
                     break;
                  case FP_MM_DATA_REQ:
                     FpDlcPtr->lce_header = LCE_HEAD_NO_UPLANE;
                     break;
               }

               #ifdef PROTOCOL_ADVANCED_CONNECTIONS
                  // Connections initiated from the FP is always with Cs data.
                  SEGMENT_LENGTH = 5;
               #endif

               // Store the message.
               StoreCcAndMmData(MailPtr);

                // prevent MAC page request in MAC disconnect request state and perfom it later
                switch ( FpDlcPtr->MacSubLayerState)
                {
                    case MAC_SUB_LAYER_STATE_DISCONNECT_REQUESTED :
                        FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_PAGING_REQUEST_PENDING;
                        break;
                    default :
                        FpDlcPtr->bRetrans = 0;
                        if ( lastEcoLevelFromStub & 0x40)
                            pagingRetryN300ToUse = N300_NO_EMISSION;
                        else
                            pagingRetryN300ToUse = N300;
                        SendMacPage( __LINE__);
                        break;
                }
                FpDlcPtr->State = FP_DLC_STATE_PAGING;

               break;
            case FP_DLC_STATE_ACTIVE:

               // Queue the data
               StoreCcAndMmData(MailPtr);

               // Clear partial release.
               #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
               if(((recDataType*) MailPtr)->PrimitiveIdentifier == FP_MM_DATA_REQ)
               #endif
               {
                  CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_PARTIAL_RELEASE);
                  StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
               }

               #ifdef FP_DLC_DEBUG
                  printf("FP_CC_DATA_REQ, Vs %d Va %d\n", GET_VS(FpDlcPtr->bFlags), GET_VA(FpDlcPtr->bFlags));
               #endif

               if(GET_VS(FpDlcPtr->bFlags) == GET_VA(FpDlcPtr->bFlags))
               {
                  // Ready to send a new L2 Frame
                  LapcBuildIFrame(0);
               }
               break;
            case FP_DLC_STATE_INCOMMING_PENDING:
            case FP_DLC_STATE_INCOMMING_PENDING_PAGING:
            case FP_DLC_STATE_PAGING:
               // Queue the data
               StoreCcAndMmData(MailPtr);
               break;
            case FP_DLC_STATE_RELEASE_PENDING:
               {
                  uint16 iMailLength;
                  TaskIdentifier Task;

                  os_GetMailInfo(MailPtr, &iMailLength, &Task, &Task);
                  Queue_EnQueue(&FpDlcPtr->LapcQueueReleasePending, iMailLength, MailPtr);
               }
               break;
         }
         break;
   }
}


void FpLcTaskInit(void)
{
   uint8 i;

   for(i=0; i<PROJCFG_FP_DLC_INSTANCES; i++)
   {
      ASSIGN_FPDLCPTR(&FpDlcData[i]);  //FpDlcPtr = &FpDlcData[i];

      // initialize queue.
      Queue_QueueInit(&FpDlcPtr->LapcQueue);
      Queue_QueueInit(&FpDlcPtr->LapcQueueReleasePending);
      Queue_QueueInit(&FpDlcPtr->ReceiveQueue);

      FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments = 0;
      FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments = 0;

      FpDlcPtr->bReceivePtr   = NULL;
      FpDlcPtr->bReceiveIndex = 0;

      FpDlcPtr->State = FP_DLC_STATE_IDLE;
      
      memset( &FpDlcPtr->lastDataIndExt, 0, sizeof( FpMacCoDataIndType_Extension)); 
      FpDlcPtr->lastDataIndExtValid = 0;
   }

   #ifdef FP_DLC_DEBUG
      printf("Data size %d\n", sizeof(FpDlcData));
   #endif
}

static void FreeReceiveBuffer( void)
{
    if ( FpDlcPtr->bReceivePtr != NULL)
    {
        Free( FpDlcPtr->bReceivePtr);
        FpDlcPtr->bReceivePtr   = NULL;
        FpDlcPtr->bReceiveIndex = 0;
    }
}

static void ClearBuffers( void)
{
   uint16 Length;

   #ifdef FP_DLC_DEBUG
      printf("Clear buffers\n");
   #endif

   // Clear the receive buffer.
   FpDlcPtr->bReceiveIndex = 0;
   FreeReceiveBuffer();

   // Clear the LAPC queue.
   while(Queue_GetElement(&FpDlcPtr->LapcQueue, &Length, 0) != NULL)
   {
      Queue_DeQueue(&FpDlcPtr->LapcQueue);
   }

   // Clear the LAPC receive fragments buffers.
   while(Queue_GetElement(&FpDlcPtr->ReceiveQueue, &Length, 0) != NULL)
   {
      Queue_DeQueue(&FpDlcPtr->ReceiveQueue);
   }

   // Clear the Lc transmit queue
   FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments = 0;
   FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments = 0;

   FpDlcPtr->bFlags = 0;
  
   FpDlcPtr->txCsSegmentQueueSize = 0;
   FpDlcPtr->txCsSegmentsPending  = 0;
}

uint8 DLC_CheckForValidFrame( uint8                        bMcei, 
                              uint8                        *skipBuffer, 
                              uint8                        skipBufferLength, 
                              uint8                        *dataBuffer, 
                              uint8                        dataBufferLength, 
                              FpMacCoDataIndType_Extension *dataIndExt)
{
    uint8 dlcFrameLength, C0, C1;

    // is given buffer long enough for length information byte ?
    if ( dataBufferLength >= 3)
    {
        // suspect this byte to be the length...
        dlcFrameLength = dataBuffer[2] >> 2;
        
        // add + Address + Control + length-field + ( 2 * CRC)
        dlcFrameLength += 1 + 1 + 1 + 2 /* + EXTENDED_LENGTH_FIELD*/;
                      
        // intermediate length is multiple of SEGMENT_LENGTH
        while ( ( dlcFrameLength % SEGMENT_LENGTH) != 0)
            dlcFrameLength++;

        // is given buffer long enough for suspected DLC frame data?
        if ( dlcFrameLength <= dataBufferLength)
        {
            uint8 backupReceiveData[2];
            
            backupReceiveData[0] = dataBuffer[dlcFrameLength - 2];
            backupReceiveData[1] = dataBuffer[dlcFrameLength - 1];
            
            // remove link signature
            if ( dataIndExt ? !( ( dataIndExt->lsig[0] & 0x0F) == 0x0E) : bMcei)            
            {
                dataBuffer[dlcFrameLength - 2] ^= dataIndExt ? dataIndExt->lsig[1] : DEFAULT_TPUI_1; 
                dataBuffer[dlcFrameLength - 1] ^= dataIndExt ? dataIndExt->lsig[2] : DEFAULT_TPUI_2 | bMcei;
            }
            
            GetCheckSum_step_b_c( dataBuffer, dlcFrameLength, &C0, &C1);
            if ( !C0 && !C1) // CRC OK
            {
                // restore original frame for trace purpose (only for fixed part trace)
                if ( !dataIndExt && bMcei)            
                {
                    dataBuffer[dlcFrameLength - 2] = backupReceiveData[0];
                    dataBuffer[dlcFrameLength - 1] = backupReceiveData[1];
                }

                if ( skipBufferLength)
                {
                    DEB_ERR ("[%u] RX DLC drop segment(s) (resolve skip) %*B\n", bMcei, skipBufferLength, skipBuffer);

                    PROTRACE_TraceData_DECT_DLC_Frame( ( dataIndExt && bMcei) ? PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                                       PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                                       ( !dataIndExt || !dataIndExt->partToActAs) ?
                                                           PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED : PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE,
                                                       dataIndExt ? dataIndExt->combinedMcei : bMcei, 
                                                       0, // reserved 
                                                       skipBuffer,
                                                       skipBufferLength,
                                                       dataIndExt ? dataIndExt->lsig : 0, 
                                                       dataIndExt ? sizeof( dataIndExt->lsig) : 0);
                }          

                PROTRACE_TraceData_DECT_DLC_Frame( ( dataIndExt && bMcei) ? PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                                   PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                                   ( !dataIndExt || !dataIndExt->partToActAs) ?
                                                       PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED : PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE,
                                                   dataIndExt ? dataIndExt->combinedMcei : bMcei, 
                                                   0, // reserved 
                                                   dataBuffer,
                                                   dlcFrameLength,
                                                   dataIndExt ? dataIndExt->lsig : 0, 
                                                   dataIndExt ? sizeof( dataIndExt->lsig) : 0);

                // remove standard fixed part link signature again
                if ( !dataIndExt && bMcei)            
                {
                    dataBuffer[dlcFrameLength - 2] ^= DEFAULT_TPUI_1; 
                    dataBuffer[dlcFrameLength - 1] ^= DEFAULT_TPUI_2 | bMcei;
                }
                return 0; // valid frame
            }

            dataBuffer[dlcFrameLength - 2] = backupReceiveData[0];
            dataBuffer[dlcFrameLength - 1] = backupReceiveData[1];
            
            return 3; // CRC not valid 
        }
        return 2; // length error 2 (inherit frame length not possible in buffer length)
    }
    return 1; // length error 1 (no header)
}

// uint16 xxxxx = 0;
#define LAST_SEGMENTS_LENGTH (SEGMENT_LENGTH * 8)
// uint8 lastSegments[LAST_SEGMENTS_LENGTH];
// uint8 nextCount = 0;

/* for evaluation purpose only
#define R1_LEN          17
#define R2_LEN          19
#define R3_LEN          21
#define R4_LEN          23
#define R1_MASK         0x010020    // tap bits: 5, 16
#define R2_MASK         0x04100C    // tap bits: 2, 3, 12, 18
#define R3_MASK         0x100002    // tap bits: 1, 20
#define R4_MASK         0x400100    // tap bits: 8, 22
#define R1_CLKBIT       8
#define R2_CLKBIT       9
#define R3_CLKBIT       10
#define R1_R4_CLKBIT    0
#define R2_R4_CLKBIT    1
#define R3_R4_CLKBIT    2
#define OUTPUT_LEN      90          // 720 bits
#define TESTBIT(R, n)   (((R) & (1 << (n))) != 0)

uint32_t clock( uint32_t lfsr, uint32_t mask) 
{
    return ( lfsr >> 1) ^ ( - ( lfsr & 1) & mask);
}

uint32_t combine( uint32_t c, uint32_t r1, uint32_t r2, uint32_t r3) 
{
    uint32_t x10, x11, x20, x21, x30, x31;
    x10 = r1 & 1;
    x11 = ( r1 >> 1) & 1;
    x20 = r2 & 1;
    x21 = ( r2 >> 1) & 1;
    x30 = r3 & 1;
    x31 = ( r3 >> 1) & 1;
    return ( ( x11 & x10 & c) ^ ( x20 & x11 & x10) ^ ( x21 & x10 & c) ^ ( x21 & x20 & x10) 
         ^ ( x30 & x10&c) ^ ( x30 & x20 & x10) ^ ( x11 & c) ^ ( x11 & x10) 
         ^ ( x20 & x11) ^ ( x30 & c) ^ ( x31 & c) ^ ( x31 & x10) 
         ^ ( x21) ^ ( x31));
}

void dsc_keystream( uint8_t *key, uint32_t iv, uint8_t *output) 
{
    uint8_t  input[16];
    uint32_t R1, R2, R3, R4, N1, N2, N3, COMB;
    int      i, keybit;

    memset( output, 0, OUTPUT_LEN);

    input[0] = iv & 0xff;
    input[1] = ( iv >> 8) & 0xff;
    input[2] = ( iv >> 16) & 0xff;
    input[3] = ( iv >> 24) & 0x0f;

    for ( i = 4; i < 8; i++) 
    {
        input[i] = 0;
    }
    for ( i = 0; i < 8; i++) 
    {
        input[i+8] = key[i];
    }

    R1 = R2 = R3 = R4 = COMB = 0;

    // load IV || KEY
    for ( i = 0; i < 128; i++) 
    {
        keybit = ( input[ i / 8] >> ( ( i ) & 7)) & 1;
        R1 = clock( R1, R1_MASK) ^ ( keybit << ( R1_LEN - 1));
        R2 = clock( R2, R2_MASK) ^ ( keybit << ( R2_LEN - 1));
        R3 = clock( R3, R3_MASK) ^ ( keybit << ( R3_LEN - 1));
        R4 = clock( R4, R4_MASK) ^ ( keybit << ( R4_LEN - 1));
    }

    for ( i = 0; i < 40 + ( OUTPUT_LEN * 8); i++) 
    {
        // check whether any registers are zero after 11 pre-ciphering steps.
        // if a register is all-zero after 11 steps, set input bit to one
        // (see U.S. patent 5608802)
        if ( i == 11) 
        {
            if ( !R1) 
                R1 ^= ( 1 << ( R1_LEN - 1));
            if ( !R2) 
                R2 ^= ( 1 << ( R2_LEN - 1));
            if ( !R3) 
                R3 ^= ( 1 << ( R3_LEN - 1));
            if ( !R4) 
                R4 ^= ( 1 << ( R4_LEN - 1));
        }
        
        N1 = R1;
        N2 = R2;
        N3 = R3;
        COMB = combine( COMB, R1, R2, R3);
        
        if ( TESTBIT( R2, R2_CLKBIT) ^ TESTBIT( R3, R3_CLKBIT) ^ TESTBIT( R4, R1_R4_CLKBIT))
            N1 = clock( R1, R1_MASK);
        if ( TESTBIT( R1, R1_CLKBIT) ^ TESTBIT( R3, R3_CLKBIT) ^ TESTBIT( R4, R2_R4_CLKBIT))
            N2 = clock( R2, R2_MASK);
        if ( TESTBIT( R1, R1_CLKBIT) ^ TESTBIT( R2, R2_CLKBIT) ^ TESTBIT( R4, R3_R4_CLKBIT))
            N3 = clock( R3, R3_MASK);
        
        R1 = clock( clock(N1, R1_MASK), R1_MASK);
        R2 = clock( clock(N2, R2_MASK), R2_MASK);
        R3 = clock( clock(N3, R3_MASK), R3_MASK);
        R4 = clock( clock(clock(R4, R4_MASK), R4_MASK), R4_MASK);
        if ( i >= 40) 
        {
            output[ ( i - 40) / 8] |= ( ( COMB) << ( 7 - ( ( i - 40) & 7)));
        }
    }
}
*/

#define MAX_DLC_CHECK_FRAME_BUFFER_SIZE (20*SEGMENT_LENGTH)

#ifdef CPU_8051
void FpLcTask(void)
#else
void FpLcTask(uint8 *MailPtr, uint16 MailLength)
#endif
{
   bMcei = ( ( recDataType *)MailPtr)->bData[0];

   ASSIGN_FPDLCPTR(&FpDlcData[bMcei]); // FpDlcPtr = &FpDlcData[bMcei]

   switch(((recDataType*) MailPtr)->PrimitiveIdentifier)
   {
      case FP_MAC_CON_IND:
         if ((FpDlcPtr->State == FP_DLC_STATE_IDLE) || (FpDlcPtr->State == FP_DLC_STATE_PAGING))
         {
            FpDlcPtr->bReceiveIndex = 0;
            FreeReceiveBuffer();
            FpDlcPtr->bFlags = 0;   // This also clears Vs, Va and Vr

            #ifdef PROTOCOL_ADVANCED_CONNECTIONS
            if(((recDataType*) MailPtr)->bData[1])
            {
               // Advanced connection with Cf.
               SEGMENT_LENGTH = 8;
            }
            else
            {
               SEGMENT_LENGTH = 5;
            }
            #endif

            if(FpDlcPtr->State == FP_DLC_STATE_IDLE)
               FpDlcPtr->State = FP_DLC_STATE_INCOMMING_PENDING;
            else
               FpDlcPtr->State = FP_DLC_STATE_INCOMMING_PENDING_PAGING;

            // Set a flag, so that CC can start the encryption.
            #if defined(PROTOCOL_ADVANCED_CONNECTIONS) && defined(STEP5)
            // In the STEP5 BMC it is not possible to use encryption
            // at the same time as Cf data.
            if(SEGMENT_LENGTH == 8)
            {
               fStartEncryption[bMcei] = 0;
            }
            else
            #endif
            {
               fStartEncryption[bMcei] = 1;
            }
            DEB_TRC("[%u]FpLcTask, FP_MAC_CON_IND\n",
                bMcei);
         } else {
            DEB_TRC("[%u]FpLcTask, FP_MAC_CON_IND, ignored in state %u\n",
                bMcei, FpDlcPtr->State);
         }

         // and reset the request in the MAC sub layer state
         FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_IDLE;
         break;

      case FP_MAC_CO_DTR_IND:
         SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_MAC_CO_DTR_IND);
         CheckForCsFragment();
         CheckForReleasePending();
         break;

    case FP_MAC_TX_SEGMENT_QUEUE_STATE_IND :
/*
        DEB_TRC( "[%u]FpLcTask, FP_MAC_TX_SEGMENT_QUEUE_STATE_IND size: %u, ack: %u, pend:%u\n", 
                 bMcei, ( ( recDataType *)MailPtr)->bData[1], ( ( recDataType *)MailPtr)->bData[2], FpDlcPtr->txCsSegmentsPending);
*/        
        FpDlcPtr->txCsSegmentQueueSize = ( ( recDataType *)MailPtr)->bData[1];
        if ( FpDlcPtr->txCsSegmentsPending > ( ( recDataType *)MailPtr)->bData[2])
            FpDlcPtr->txCsSegmentsPending -= ( ( recDataType *)MailPtr)->bData[2];
        else    
            FpDlcPtr->txCsSegmentsPending = 0;

        CheckForCsFragment();
        CheckForReleasePending();
        break;

      case FP_MAC_ENC_EKS_IND :
        {
            uint8 instanceIndex;

            DEB_TRC( "[%u]FpLcTask, FP_MAC_ENC_EKS_IND\n", bMcei);
            for ( instanceIndex = 0; instanceIndex < 16; instanceIndex++)
            {
                if ( FpDlcPtr->iActiveCcTi & ( 0x01 << instanceIndex))
                {
                    // The instance is active.
                    SendMailP3( FP_CC_TASK, FP_MAC_ENC_EKS_IND, bMcei, 0, ( uint8)( instanceIndex << 4));
                }
            }
        }
        break;

      case FP_MAC_DIS_IND:
            DEB_TRC ("[%u]FpLcTask, FP_MAC_DIS_IND, st %u, subst %u, flags 0x%x\n", 
                bMcei, FpDlcPtr->State, FpDlcPtr->MacSubLayerState, FpDlcPtr->bFlags);
            switch (FpDlcPtr->MacSubLayerState)
            {
                case MAC_SUB_LAYER_STATE_PAGING_REQUEST_PENDING :
                    
                    // send the MAC paging request now
                    FpDlcPtr->bRetrans = 0;
                    if ( lastEcoLevelFromStub & 0x40)
                        pagingRetryN300ToUse = N300_NO_EMISSION;
                    else
                        pagingRetryN300ToUse = N300;
                    SendMacPage( __LINE__);
                    // and reset the request in the MAC sub layer state
                    FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_IDLE;
                    break;
                case MAC_SUB_LAYER_STATE_IDLE :
                    {   /* DLC has used still active MAC connection (e.g. for SETUP/FACILITY) */
                        /* while Handset just has disconnected the MAC Connection */
                      uint16 Length = 0;
                      uint8 *Ptr, init_cc_state = 0;

                      if (Queue_GetElement (&FpDlcPtr->LapcQueue, &Length, 0)) {
                        // Queue for mac establishing messages for unexpected remote disc
                        QueueRecord TempLapcQueue;

                        /* save mac connection establishing pending network messages */
                        Queue_QueueInit(&TempLapcQueue);
                        while ((Ptr = Queue_GetElement(&FpDlcPtr->LapcQueue, &Length, 0))) {
                          if ((Ptr[4] == CC_SETUP) || 
                              (Ptr[4] == CC_FACILITY) || 
                              (Ptr[4] == MM_ACC_RIGHTS_TERMINATE_REQ)) {
                            if (Ptr[4] == CC_SETUP) {
                              /* cc does state check for every rcvd msg after */
                              /* CC_SETUP is sent */
                              init_cc_state = 1;
                            }
                            Queue_EnQueue (&TempLapcQueue, Length, Ptr);
                          } else {
                            DEB_INFO ("FpDlcTask, MAC_DISC_IND: discard nwk msg 0x%x\n",
                                Ptr[4]);
                          }
                          Queue_DeQueue (&FpDlcPtr->LapcQueue);
                        }
                        if (Queue_GetElement (&TempLapcQueue, &Length, 0)) {
                          uint8 bHandsetNo = bMcei;
                         
                          if (!bHandsetNo) {
                            bHandsetNo = FpDlcPtr->bHandsetNo;
                          } else {
                            init_cc_state = 0; /* inform cc only for change !bMcei -> bHandsetNo */
                          }
                          ClearBuffers();
                          FpDlcPtr->State = FP_DLC_STATE_IDLE;
                          FpDlcPtr->bHandsetNo = 0;
                          if (bMcei != bHandsetNo) {
                            FpDlcPtr->iActiveCcTi = 0;
                            FpDlcPtr->iActiveMmTi = 0;
                            // to check: dequeue all queue'ed release pending mails?
                            while ((Ptr = Queue_GetElement(&FpDlcPtr->LapcQueueReleasePending, &Length, 0))) {
                              Queue_DeQueue(&FpDlcPtr->LapcQueueReleasePending);
                            }
                          }
                          // Stop all timers.
                          StopTimer((uint8) (FP_LCE_TIMER_0 + bMcei));
                          StopTimer((uint8) (FP_DLC_TIMER_0 + bMcei));
                          StopTimer((uint8) (FP_DLC_RESOLVER_TIMER_0 + bMcei));

                          /* cannot page initial bMcei == 0 -> change to bHandsetNo */
                          if (bHandsetNo && (bHandsetNo < PROJCFG_FP_DLC_INSTANCES) && 
                              ((FpDlcData[bHandsetNo].State == FP_DLC_STATE_IDLE) ||
                               (FpDlcData[bHandsetNo].State == FP_DLC_STATE_PAGING))) {
                            uint8 lce_header = LCE_HEAD_MIN_DELAY;

                            if (init_cc_state) {
                              SendMailP2 (FP_CC_TASK, FP_LCE_HANDSET_NR_CHANGE_IND, bHandsetNo, bMcei);
                            }
                            FpDlcData[bHandsetNo].MacSubLayerState = MAC_SUB_LAYER_STATE_REPAGE;
                            /* restore pending network messages */
                            while ((Ptr = Queue_GetElement(&TempLapcQueue, &Length, 0))) {
                              uint8 *BasicService;

                              /* etwas riskant bei 2. bis n. Ueberlange DLC-Frame */
                              if ((Ptr[4] == CC_SETUP) && ((Ptr[2] >> 2) >= 2) &&
                                  (BasicService = infoseek_GetInfoElement (IE_BASIC_SER, 
                                  &Ptr[5], (Ptr[2] >> 2)-2)) &&
                                  ((BasicService[1] & BASIC_SERVICE_MASK) == WIDEBAND_SPEECH_DEFAULTS)) {
                                lce_header = LCE_HEAD_LONG_SLOT;
                              }
                              Queue_EnQueue (&FpDlcData[bHandsetNo].LapcQueue, Length, Ptr);
                              Queue_DeQueue (&TempLapcQueue);
                            }
                            FpDlcData[bHandsetNo].State = FP_DLC_STATE_PAGING;
                            /* to do: handle collision with own long slot page */
                            FpDlcPtr->bRetrans = 0;
                            if ( lastEcoLevelFromStub & 0x40)
                                pagingRetryN300ToUse = N300_NO_EMISSION;
                            else
                                pagingRetryN300ToUse = N300;
                            SendMacPage2 (bHandsetNo, lce_header);    /* use CC lce header */
                            // to check: dequeue all queue'ed release pending mails?
                            while ((Ptr = Queue_GetElement(&FpDlcPtr->LapcQueueReleasePending, &Length, 0))) {
                              DEB_TRC ("[%u]FP_MAC_DIS_IND: delete msg %*B\n",
                                bHandsetNo, Length, Ptr);
                              Queue_DeQueue(&FpDlcPtr->LapcQueueReleasePending);
                            }
                            break;
                          } else {
                            if (!bHandsetNo || (bHandsetNo >= PROJCFG_FP_DLC_INSTANCES)) {
                              DEB_ERR ("[%u]FP_MAC_DIS_IND: unexpected handset\n",
                                bHandsetNo);
                            } else {
                              DEB_ERR ("[%u]FP_MAC_DIS_IND: unexpected state %u\n",
                                bHandsetNo, FpDlcData[bHandsetNo].State);
                            }
                            while ((Ptr = Queue_GetElement(&TempLapcQueue, &Length, 0))) {
                              Queue_DeQueue (&TempLapcQueue);
                            }
                          }
                        }
                      }
                    }
                    /* fall-through */

                default :
                    // Release the active instances.
                    #ifdef PROTOCOL_CORRECT_PARTIAL_RELEASE
                    if ( FpDlcPtr->bFlags & FP_DLC_FLAGS_CC_SETUP_PARTIAL_RELEASE)
                    {
                        #ifdef FP_DLC_DEBUG
                        LogComment("SETUP PARTIAL RELEASE: Start Cc call");
                        #endif
                        FpDlcPtr->iActiveCcTi = 0;
                    }
                    else 
                        if ( FpDlcPtr->bFlags & FP_DLC_FLAGS_MM_SETUP_PARTIAL_RELEASE)
                        {
                            #ifdef FP_DLC_DEBUG
                            LogComment("SETUP PARTIAL RELEASE: Start Mm call");
                            #endif
                            FpDlcPtr->iActiveMmTi = 0;
                        }
                    #endif
                    ReleaseUpperLayers();
                    ClearInstance();
                    // and reset the request in the MAC sub layer state
                    FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_IDLE;
                    break;
            }
            break;

      case FP_MAC_CO_DATA_IND:
// #ifdef undef
            {
                FpMacCoDataIndType_Extension *dataIndExt = 0;
                uint8                        indexSegment;
                uint8                        indexDlcFrameCheckStart;
                uint8                        indexDlcFrameCheckLength;
//                 uint8 dlcFrameLength;

                if ( MailLength >= ( 4 + ( ( ( FpMacCoDataIndType *)MailPtr)->bNumberOfSegments * SEGMENT_LENGTH) + sizeof( FpMacCoDataIndType_Extension)))
                { 
                    dataIndExt = ( FpMacCoDataIndType_Extension *)&( ( FpMacCoDataIndType *)MailPtr)->bData[( ( FpMacCoDataIndType *)MailPtr)->bNumberOfSegments * SEGMENT_LENGTH];
                    
                    // DEB_ERR( "Ext: %d, %d, %d, %x %x %x\n", bMcei, dataIndExt->directionSend, dataIndExt->partToActAs, dataIndExt->lsig[0], dataIndExt->lsig[1], dataIndExt->lsig[2]);
          
/* for evaluation purpose only                    
                    if ( MailLength >= ( 4 + ( ( ( FpMacCoDataIndType *)MailPtr)->bNumberOfSegments * SEGMENT_LENGTH) + sizeof( FpMacCoDataIndType_Extension) + 14))
                    {
                        uint8_t keystream[170];
                        uint8   indexDecode;
                        uint8   slotOffset = 0;

                        // DEB_ERR( "ext crypt: %*B\n", 14, dataIndExt->extCrypt);
    
                        if ( ( dataIndExt->extCrypt[0] & 0x7F) >= 12)
                        {
                            slotOffset += 45;
                            if ( dataIndExt->extCrypt[0] & 0x80)
                                slotOffset += 40;
                        }

                        dsc_keystream( ( uint8_t *)&dataIndExt->extCrypt[7], *( uint32_t *)&dataIndExt->extCrypt[3], keystream);
            
                        if ( dataIndExt->extCrypt[1] && ( ( dataIndExt->extCrypt[1] - 1) > ( dataIndExt->extCrypt[2] ^ keystream[slotOffset + 5])))
                            break;   

                        for ( indexDecode = 0; indexDecode < 5; indexDecode++)
                            ( ( FpMacCoDataIndType *)MailPtr)->bData[indexDecode] ^= keystream[slotOffset + dataIndExt->extCrypt[1] + indexDecode];
                        
                        // DEB_ERR( "decoded: %d, %d, %d, %*B\n", bMcei, dataIndExt->extCrypt[1], ( dataIndExt->extCrypt[2] ^ keystream[slotOffset + 5]), 5, ( ( FpMacCoDataIndType *)MailPtr)->bData);
                    }
*/

                }
      
                if ( dataIndExt)
                {
                    memcpy( &FpDlcPtr->lastDataIndExt, dataIndExt, sizeof( FpMacCoDataIndType_Extension)); 
                    FpDlcPtr->lastDataIndExtValid = 1;
                }
                else
                    FpDlcPtr->lastDataIndExtValid = 0;

                for ( indexSegment = 0; indexSegment < ( ( FpMacCoDataIndType *)MailPtr)->bNumberOfSegments; indexSegment++)
                {
                    if ( FpDlcPtr->bReceivePtr == NULL)
                    {
                        FpDlcPtr->bReceivePtr   = Alloc( MAX_DLC_CHECK_FRAME_BUFFER_SIZE);
                        FpDlcPtr->bReceiveIndex = 0;
                    }

                    if ( FpDlcPtr->bReceivePtr != NULL)
                    {
                        uint8 returnCode = 0;

                        if ( ( FpDlcPtr->bReceiveIndex + SEGMENT_LENGTH) > MAX_DLC_CHECK_FRAME_BUFFER_SIZE)
                        {
                            DEB_ERR ("[%u] RX DLC drop segment(s) (buffer ovl) %*B\n", bMcei, SEGMENT_LENGTH, FpDlcPtr->bReceivePtr);

                            PROTRACE_TraceData_DECT_DLC_Frame( ( dataIndExt && bMcei) ? 
                                                                   PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                                               PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                                               ( !dataIndExt || !dataIndExt->partToActAs) ?
                                                                   PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED : PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE,
                                                               dataIndExt ? dataIndExt->combinedMcei : bMcei, 
                                                               0, // reserved 
                                                               FpDlcPtr->bReceivePtr,
                                                               SEGMENT_LENGTH,
                                                               dataIndExt ? dataIndExt->lsig : 0, 
                                                               dataIndExt ? sizeof( dataIndExt->lsig) : 0);
                            
                            memcpy( FpDlcPtr->bReceivePtr, &FpDlcPtr->bReceivePtr[SEGMENT_LENGTH], FpDlcPtr->bReceiveIndex - SEGMENT_LENGTH);
                            FpDlcPtr->bReceiveIndex -= SEGMENT_LENGTH;
                        }
// PRINTF( "FR %d, %d: %*B\n", bMcei, indexSegment, 5, &( ( FpMacCoDataIndType *)MailPtr)->bData[SEGMENT_LENGTH*indexSegment]);
                        memmove( &FpDlcPtr->bReceivePtr[FpDlcPtr->bReceiveIndex], 
                                 &( ( FpMacCoDataIndType *)MailPtr)->bData[SEGMENT_LENGTH*indexSegment], 
                                 SEGMENT_LENGTH);
                        FpDlcPtr->bReceiveIndex += SEGMENT_LENGTH;

                        for ( indexDlcFrameCheckStart = 0; 
                              ( ( indexDlcFrameCheckStart < FpDlcPtr->bReceiveIndex) && ( returnCode != 2)); 
                              indexDlcFrameCheckStart += SEGMENT_LENGTH)
                        {
                            for ( indexDlcFrameCheckLength = SEGMENT_LENGTH; 
                                  ( indexDlcFrameCheckStart + indexDlcFrameCheckLength) <= FpDlcPtr->bReceiveIndex; 
                                  indexDlcFrameCheckLength += SEGMENT_LENGTH)
                            {
                                returnCode =  DLC_CheckForValidFrame( bMcei,
                                                                      FpDlcPtr->bReceivePtr, 
                                                                      indexDlcFrameCheckStart, 
                                                                      &FpDlcPtr->bReceivePtr[indexDlcFrameCheckStart], 
                                                                      indexDlcFrameCheckLength,
                                                                      dataIndExt); 
                                if ( !returnCode)
                                {
/*
                                    DEB_ERR( "[%u]DLC rec CRC OK s:%d, l:%d, b:%*B\n", 
                                              bMcei, 
                                              indexDlcFrameCheckStart, 
                                              indexDlcFrameCheckLength, 
                                              ( indexDlcFrameCheckStart + indexDlcFrameCheckLength), &FpDlcPtr->bReceivePtr[0]);
*/                                                    
                                    if ( dataIndExt && bMcei) 
                                        DLC_ReceiveFrameBypassed( &FpDlcPtr->bReceivePtr[indexDlcFrameCheckStart], 
                                                                  ( FpDlcPtr->bReceivePtr[indexDlcFrameCheckStart+2] >> 2) + 3, 
                                                                  dataIndExt);
                                    else
                                        HandleLcDataInd( &FpDlcPtr->bReceivePtr[indexDlcFrameCheckStart]);

                                    if ( FpDlcPtr->bReceivePtr != NULL)
                                    {
                                        memmove( FpDlcPtr->bReceivePtr, 
                                                 &FpDlcPtr->bReceivePtr[indexDlcFrameCheckStart + indexDlcFrameCheckLength], 
                                                 FpDlcPtr->bReceiveIndex - ( indexDlcFrameCheckStart + indexDlcFrameCheckLength));
                                        FpDlcPtr->bReceiveIndex -= ( indexDlcFrameCheckStart + indexDlcFrameCheckLength);
                                    }    
                                    
                                    indexDlcFrameCheckStart  = 0;
                                    indexDlcFrameCheckLength = SEGMENT_LENGTH;
                                }
                            }
                        }
                        if ( FpDlcPtr->bReceiveIndex)
                            StartTimer( ( uint8)( FP_DLC_RESOLVER_TIMER_0 + bMcei), DLC_RESOLVER_TIMER_VALUE);
                        else
                            StopTimer( ( uint8)( FP_DLC_RESOLVER_TIMER_0 + bMcei));
                    }
                }
            }
// #endif 
#ifdef undef
            /*--- DEB_INFO ("MAC_CO_DATA_IND: %*B\n", ---*/
             /*--- 5, ((FpMacCoDataIndType*) MailPtr)->bData); ---*/
         {
            uint8 bPacketLength;
            uint8 i;

            for(i=0; i<((FpMacCoDataIndType*) MailPtr)->bNumberOfSegments; i++)
            {
               if(FpDlcPtr->bReceiveIndex == 0)
               {
                  bPacketLength = ((FpMacCoDataIndType*) MailPtr)->bData[2];
               }
               else
               {
                  bPacketLength = FpDlcPtr->bReceivePtr[2];
                     //GetPacketLength(FpDlcPtr->bReceivePtr);
               }
               bPacketLength >>= 2;

               if(FpDlcPtr->bReceiveIndex == 0)
               {
                  FpDlcPtr->bBufferSize = (uint8) (bPacketLength + 5/* + EXTENDED_LENGTH_FIELD*/);
                  while((FpDlcPtr->bBufferSize) % SEGMENT_LENGTH != 0)    // length of CRC is added
                     FpDlcPtr->bBufferSize++;
                  FpDlcPtr->bReceivePtr = Alloc(FpDlcPtr->bBufferSize);

                  #ifdef FP_DLC_DEBUG
                     LogComment("Alloc buffer, size %d", FpDlcPtr->bBufferSize);
                  #endif
               }

               memcpy(&FpDlcPtr->bReceivePtr[FpDlcPtr->bReceiveIndex], &((FpMacCoDataIndType*) MailPtr)->bData[SEGMENT_LENGTH*i], SEGMENT_LENGTH);
               FpDlcPtr->bReceiveIndex += (uint8) SEGMENT_LENGTH;



               // Length indicator field at bRxBuffer[0]
               while(FpDlcPtr->bReceiveIndex >= bPacketLength + 5/* + EXTENDED_LENGTH_FIELD*/)    // if frame complete
               {
                  uint8 bLength, C0, C1, n;

                  // Data length + Adr. + Control + Field length + 2 * CRC
                  bLength = (uint8) (bPacketLength + 1 + 1 + 1 + 2/* + EXTENDED_LENGTH_FIELD*/);
                  // bLength = actual length of frame
                  while((bLength) % SEGMENT_LENGTH != 0)    // length of CRC is added
                     bLength++;

                  PROTRACE_TraceData_DECT_DLC_Frame( PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                                     PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                                     PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED,
                                                     bMcei, 
                                                     0, // reserved 
                                                     FpDlcPtr->bReceivePtr,
                                                     bLength,
                                                     0, 0);
                  
                  // Remove link signature, see 10.3.1 in EN 300 175-4
                  // if Mcei = 0 -> XOR LSIG 0x00 0x00 -> don't have to XOR,
                  //   else Pmid = 0xBBBx, where x = bLcLinkNo
                  if(bMcei)
                  {
                     FpDlcPtr->bReceivePtr[bLength - 2] ^= DEFAULT_TPUI_1;
                     FpDlcPtr->bReceivePtr[bLength - 1] ^= (uint8) (DEFAULT_TPUI_2 | bMcei);
                  }

                  // Calculate CRC
                  GetCheckSum_step_b_c(FpDlcPtr->bReceivePtr, bLength, &C0, &C1);

                  if(C0 != 0 || C1 != 0) // CRC error
                  {
                     DEB_ERR ("[%u]DLC rec CRC failed %d %d\n", bMcei, bLength, FpDlcPtr->bReceiveIndex);

                     // CRC error -> first fragment in buffer is removed -> while expression runs onces more ->
                     //   causing the length field of the next fragment is to be checked once more
                     FpDlcPtr->bReceiveIndex -= (uint8) SEGMENT_LENGTH;
                     if(FpDlcPtr->bReceiveIndex > 0)
                     {
                        for(n = 0; n < FpDlcPtr->bReceiveIndex; n++)
                        {
                           FpDlcPtr->bReceivePtr[n] = FpDlcPtr->bReceivePtr[n + SEGMENT_LENGTH];
                        }

                        bPacketLength = (uint8) (FpDlcPtr->bReceivePtr[2]>>2);

                        // Se if the buffer is large enough for the new buffer length.
                        {
                           uint8 bNewBufferLength;

                           bNewBufferLength = (uint8) (bPacketLength + 5/* + EXTENDED_LENGTH_FIELD*/);
                           while(bNewBufferLength%SEGMENT_LENGTH != 0)    // length of CRC is added
                              bNewBufferLength++;

                           if(bNewBufferLength > FpDlcPtr->bBufferSize)
                           {
                              uint8 *bNewBufferPtr;

                              bNewBufferPtr = Alloc(bNewBufferLength);

                              memcpy(bNewBufferPtr, FpDlcPtr->bReceivePtr, FpDlcPtr->bReceiveIndex);
                              Free(FpDlcPtr->bReceivePtr);
                              FpDlcPtr->bReceivePtr = bNewBufferPtr;
                              FpDlcPtr->bBufferSize = bNewBufferLength;

                              #ifdef FP_DLC_DEBUG
                                 LogComment("Re-Alloc buffer, size %d", FpDlcPtr->bBufferSize);
                              #endif
                           }
                        }
                     }
                     else
                     {
                        // Free the receive buffer.
                        FreeReceiveBuffer();
                        bPacketLength = 0;
                     }
                  }
                  else    // CRC ok
                  {
                     #ifdef FP_DLC_DEBUG
                        LogComment("CRC OK, LcDataInd is transmitted\n");
                     #endif
                     
         
                     if((FpDlcPtr->bReceivePtr[2]&0x01))    // no extended length field is accepted, i.e. the bit must be set
                     {
                        HandleLcDataInd(FpDlcPtr->bReceivePtr);
                     }
                     FpDlcPtr->bReceiveIndex = 0;
                     FreeReceiveBuffer();
                     return;
                  }
               }
            }
         }
#endif
        break;

      case FP_MAC_FRAME_TRACE_DATA_IND :
        {
            uint8  indexSlot;
            uint16 macBufferLength;

            macBufferLength = 1 + ( ( ( recDataType *)MailPtr)->bData[1] & 0x0F);
            for ( indexSlot = 0; indexSlot <  ( ( ( ( recDataType *)MailPtr)->bData[5] & 0xF0) >> 4); indexSlot++)
                macBufferLength += ( 1 + ( ( ( recDataType *)MailPtr)->bData[1+macBufferLength] & 0x0F));
            
            PROTRACE_TraceData_DECT_MAC_Frame( ( bMcei == 2) ? PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART, 
                                               &( ( ( recDataType *)MailPtr)->bData[1]), macBufferLength);
/*        
            if ( !( xxxxx++ % 49))
            {
                DEB_DLC( "ft l:%u m:%u p:%u n:%u ", 
                         ( ( recDataType *)MailPtr)->bData[1], 
                         ( ( recDataType *)MailPtr)->bData[2], 
                         ( ( recDataType *)MailPtr)->bData[6], 
                         ( ( recDataType *)MailPtr)->bData[7]);

                for ( indexSlot = 0; indexSlot <  ( ( recDataType *)MailPtr)->bData[7]; indexSlot++)
                    DEB_DLC( "st l:%u s:%u f:0x%x p:%u c:%u ", 
                             ( ( recDataType *)MailPtr)->bData[8+(indexSlot*13)],
                             ( ( recDataType *)MailPtr)->bData[9+(indexSlot*13)],
                             ( ( recDataType *)MailPtr)->bData[10+(indexSlot*13)],
                             ( ( recDataType *)MailPtr)->bData[11+(indexSlot*13)],
                             ( ( recDataType *)MailPtr)->bData[12+(indexSlot*13)]);

                DEB_DLC( "\n"); 
            }
*/            
        }
        break;

      case FP_LCE_MM_RELEASE_LINK_REQ:
         /*--- #ifdef FP_DLC_DEBUG ---*/
         DEB_TRC("[%u]FP_LCE_MM_RELEASE_LINK_REQ: %04X %04X\n", 
             bMcei, FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         /*--- #endif ---*/
         FpDlcPtr->iActiveMmTi &= (uint16) (~(0x01<<((0x80 ^ ((recDataType*) MailPtr)->bData[1])>>4)));
         #ifdef FP_DLC_DEBUG
            printf(" %04X %04X\n", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         #endif

         // Check for partial release.
         if(((recDataType*) MailPtr)->bData[2])
         {
            // Partial release.
            SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_PARTIAL_RELEASE);

            if(FpDlcPtr->State != FP_DLC_STATE_PAGING)
            {
               StartTimer((uint8) (FP_LCE_TIMER_0 + bMcei), LCE02_TIMER_VALUE);
            }
            break;
         }
         goto label_ReleaseLink;

      case FP_LCE_CC_RELEASE_LINK_REQ:
         /*--- #ifdef FP_DLC_DEBUG ---*/
         DEB_TRC("[%u]FP_LCE_CC_RELEASE_LINK_REQ, state:%u, %04X %04X\n", 
             bMcei, FpDlcPtr->State, FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         /*--- #endif ---*/
         FpDlcPtr->iActiveCcTi &= (uint16) (~(0x01<<((0x80 ^ ((recDataType*) MailPtr)->bData[1])>>4)));
         #ifdef FP_DLC_DEBUG
            printf(" %04X %04X\n", FpDlcPtr->iActiveMmTi, FpDlcPtr->iActiveCcTi);
         #endif

         // Release the link
         label_ReleaseLink:

         if((FpDlcPtr->State == FP_DLC_STATE_PAGING) || (FpDlcPtr->State == FP_DLC_STATE_INCOMMING_PENDING_PAGING))
         {
            // No bearer has been established, stop the paging, and go to idle.
            ClearInstance();
         }
         else if((FpDlcPtr->iActiveCcTi == 0) && (FpDlcPtr->iActiveMmTi == 0) && ((FpDlcPtr->bFlags&FP_DLC_FLAGS_PARTIAL_RELEASE) == 0))
         {
            // All higher layer instances are released and no partial release
            DlReleaseReqNormal();
         }
         break;

      case FP_TIMEOUT_LAPC:  // DL.04

        // PRINTF( "retransmit\n");          

        if ( FpDlcPtr->bReceivePtr && FpDlcPtr->bReceiveIndex)
        {
            DEB_ERR ("[%u] RX DLC drop segment(s) (timeout retransmit) %*B\n", bMcei, FpDlcPtr->bReceiveIndex, FpDlcPtr->bReceivePtr);

            PROTRACE_TraceData_DECT_DLC_Frame( ( FpDlcPtr->lastDataIndExtValid && bMcei) ? 
                                                   PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                               PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                               ( !FpDlcPtr->lastDataIndExtValid || !FpDlcPtr->lastDataIndExt.partToActAs) ?
                                                   PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED : PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE,
                                               FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.combinedMcei : bMcei, 
                                               0, // reserved 
                                               FpDlcPtr->bReceivePtr,
                                               FpDlcPtr->bReceiveIndex,
                                               FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig : 0, 
                                               FpDlcPtr->lastDataIndExtValid ? sizeof( FpDlcPtr->lastDataIndExt.lsig) : 0);
        }

         // drop received (but incomplete) segments
         FreeReceiveBuffer();
         
         // retransmit the I-frame.
         if ((FpDlcPtr->State == FP_DLC_STATE_ACTIVE) || (FpDlcPtr->State == FP_DLC_STATE_RELEASE_PENDING))
         {
            // Retransmit the first I-frame.
            if (FpDlcPtr->bRetrans >= (FpDlcPtr->bExtendedN250 ? N250_EXTENDED : N250)) {
               // Release the connection, abnormal.
               ReleaseUpperLayers();
               DlReleaseReqAbnormal(__LINE__);
            } else {
               if (FpDlcPtr->bRetrans >= N250) {
                 DEB_ERR ("[%u] DLC Timer04 extended retransmit: (%u)\n", 
                     bMcei, FpDlcPtr->bRetrans);
               }
               FpDlcPtr->bRetrans++;
               /* Verlust koennte u.U. lokal bedingt sein: daher hier MAC window reinit */
               /* und ggf. laufendes MAC Frame im maclayer ueberschreiben */
               FpDlcPtr->txCsSegmentsPending = 0;
               SET(FpDlcPtr->bFlags, FP_DLC_FLAGS_MAC_CO_DTR_IND);
               FpDlcPtr->LcQueuePtrArr[0].bNumberOfSegments = 0;
               FpDlcPtr->LcQueuePtrArr[1].bNumberOfSegments = 0;
               LapcBuildIFrame(1);
            }
         }
         break;

      case FP_TIMEOUT_LCE:   // LCE timers, i.e. LCE.01, LCE.02 and LCE.03
         switch(FpDlcPtr->State)
         {
            case FP_DLC_STATE_ACTIVE:       // LCE.02
               if(FpDlcPtr->bFlags & FP_DLC_FLAGS_PARTIAL_RELEASE)
               {
                  // LCE02, check if any higher instances active.
                  if((FpDlcPtr->iActiveCcTi == 0) && (FpDlcPtr->iActiveMmTi == 0))
                  {
                     DlReleaseReqAbnormal(__LINE__);
                  }
                  else
                  {
                     // Higher instances active.
                     CLR(FpDlcPtr->bFlags, FP_DLC_FLAGS_PARTIAL_RELEASE);
                  }
               }
               break;

            case FP_DLC_STATE_RELEASE_PENDING:   // LCE.01
               // Abnormal release of the link.
               DlReleaseReqAbnormal(__LINE__);
               break;

            case FP_DLC_STATE_PAGING:  // LCE.03
               if(FpDlcPtr->bRetrans < pagingRetryN300ToUse)
               {
                  FpDlcPtr->bRetrans++;
                  SendMacPage(__LINE__);
                  // and reset the request in the MAC sub layer state
                  FpDlcPtr->MacSubLayerState = MAC_SUB_LAYER_STATE_IDLE;
               }
               else
               {
                  DEB_INFO ("[%u]vor ReleaseUpperLayers, FP_DLC_STATE_PAGING\n",
                    bMcei); /* testing!!! */
                  ReleaseUpperLayers();
                  ClearInstance();
               }
         }
         break;

      case FP_TIMEOUT_DLC_RESOLVER :
         
        if ( FpDlcPtr->bReceivePtr && FpDlcPtr->bReceiveIndex)
        {
            DEB_ERR ("[%u] RX DLC drop segment(s) (timeout receive) %*B\n", bMcei, FpDlcPtr->bReceiveIndex, FpDlcPtr->bReceivePtr);
         
            PROTRACE_TraceData_DECT_DLC_Frame( ( FpDlcPtr->lastDataIndExtValid && bMcei) ? 
                                                   PROTRACE_ENDPOINT_TYPE_DECT_ANALYZER : PROTRACE_ENDPOINT_TYPE_DECT_FIXED_PART,
                                               PROTRACE_DECT_DLC_DIRECTION_RECEIVE,
                                               ( !FpDlcPtr->lastDataIndExtValid || !FpDlcPtr->lastDataIndExt.partToActAs) ?
                                                   PROTRACE_DECT_DLC_PART_TO_ACT_AS_FIXED : PROTRACE_DECT_DLC_PART_TO_ACT_AS_PORTABLE,
                                               FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.combinedMcei : bMcei, 
                                               0, // reserved 
                                               FpDlcPtr->bReceivePtr,
                                               FpDlcPtr->bReceiveIndex,
                                               FpDlcPtr->lastDataIndExtValid ? FpDlcPtr->lastDataIndExt.lsig : 0, 
                                               FpDlcPtr->lastDataIndExtValid ? sizeof( FpDlcPtr->lastDataIndExt.lsig) : 0);
        }

        // drop received (but incomplete) segments
        FreeReceiveBuffer();
        break;

      case FP_CC_DATA_REQ:
      case FP_MM_DATA_REQ:
         HandleCcAndMmDataReq(MailPtr);
         break;
   }
}

void PROTRACE_TraceCommand_DECT_MAC_Control( BYTE *macTraceControlData, WORD macTraceControlDataLength)
{
    FpMacTraceControlReqType *NewMailPtr;

    NewMailPtr = ( FpMacTraceControlReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacTraceControlReqType) + macTraceControlDataLength);
    NewMailPtr->PrimitiveIdentifier = FP_MAC_TRACE_CONTROL_REQ;
    NewMailPtr->bInstance           = 0;
    memcpy( NewMailPtr->bData, macTraceControlData, macTraceControlDataLength);
    DeliverMail( ( uint8 *)NewMailPtr);
}

