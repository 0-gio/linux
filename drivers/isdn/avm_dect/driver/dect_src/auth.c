/****************************************************************************
*  Program/file: AUHTH.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: KM
*
*  MODULE:
*  CONTROLLING DOCUMENT: ETS 300 175-3, ETS 300 175-4, ETS 300 175-5, ETS 300 444
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Task function for Transport layer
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
$Date:   07 Mar 2002 12:49:46  $
$Revision:   1.10  $
$Modtime:   07 Mar 2002 12:49:34  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// For time measuraments.
//#include "driver/os_src/portdef.h"

// Kernel
#include "driver/os_src/kernel.h"

// Interfaces
#include "driver/dect_src/iauth.h"

#include "driver/dect_src/auth.h"

// Standard Library
#include <linux/string.h>

/****************************************************************************
*                              Macro definitions
****************************************************************************/

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/



//static const uint8 xdata SBox[256]=
const uint8 CODE SBox[256]=
{
  176,104,111,246,125,232, 22,133, 57,124,127,222, 67,240, 89,169,
  251,128, 50,174, 95, 37,140,245,148,107,216,234,136,152,194, 41,
  207, 58, 80,150, 28,  8,149,244,130, 55, 10, 86, 44,255, 79,196,
   96,165,131, 33, 48,248,243, 40,250,147, 73, 52, 66,120,191,252,
   97,198,241,167, 26, 83,  3, 77,134,211,  4,135,126,143,160,183,
   49,179,231, 14, 47,204,105,195,192,217,200, 19,220,139,  1, 82,
  193, 72,239,175,115,221, 92, 46, 25,145,223, 34,213, 61, 13,163,
   88,129, 62,253, 98, 68, 36, 45,182,141, 90,  5, 23,190, 39, 84,
   93,157,214,173,108,237,100,206,242,114, 63,212, 70,164, 16,162,
   59,137,151, 76,110,116,153,228,227,187,238,112,  0,189,101, 32,
   15,122,233,158,155,199,181, 99,230,170,225,138,197,  7,  6, 30,
   94, 29, 53, 56,119, 20, 17,226,185,132, 24,159, 42,203,218,247,
  166,178,102,123,177,156,109,106,249,254,202,201,168, 65,188,121,
  219,184,103,186,172, 54,171,146, 75,215,229,154,118,205, 21, 31,
   78, 74, 87,113, 27, 85,  9, 81, 51, 12,180,142, 43,224,208, 91,
   71,117, 69, 64,  2,209, 60,236, 35,235, 11,210,161,144, 38, 18
};

//static const uint8 xdata BlockBPair1[6][4]=
const uint8 CODE BlockBPair1[6][4]=
{
  {0, 1, 2, 3},
  {0, 1, 4, 5},
  {0, 2, 4, 6},
  {0, 1, 2, 3},
  {0, 1, 4, 5},
  {0, 2, 4, 6}
};

//static const uint8 xdata BlockBPair2[6][4]=
const uint8 CODE BlockBPair2[6][4]=
{
  {4, 5, 6, 7},
  {2, 3, 6, 7},
  {1, 3, 5, 7},
  {4, 5, 6, 7},
  {2, 3, 6, 7},
  {1, 3, 5, 7}
};



// Prototypes
void F(uint8 M, uint8 N);
void Auth_E_to_KS(uint8 *bInputPtr);
void StartAuthentication(void);


void Auth_B2(uint8* pUak, uint8* pUpi, uint8 bUpiLength, uint8* AuthKey)
{
   uint8 i;

   for(i=0;i<AK_LEN;i++)
   {
      AuthKey[i] = pUak[i]^pUpi[i%bUpiLength];
      //(*AuthKey) = pUak[i]^pUpi[i%bUpiLength];
      //AuthKey++;
   }
}

void Auth_B1(uint8* pInput, uint8 bInputLength, uint8* AuthKey)
{
   uint8 i;

   for(i=0;i<AK_LEN;i++)
   {
      AuthKey[i] = pInput[i%bInputLength];
   }
}

// Auth state
AuthStateType XDATA state_AuthState;
// Authentication Key
uint8 XDATA D1[AK_LEN];
uint8 XDATA E[AK_LEN];
uint8 XDATA F_Key[F_KEY_LEN];
uint8 XDATA F_Input[F_INPUT_LEN];

uint8 * XDATA D2_Ptr;
AuthTypeType XDATA AuthType;

uint8 XDATA bRsArr[IE_RS_LEN];
uint8 XDATA bRandArr[IE_RAND_LEN];

uint8 XDATA bAcArr[AC_LEN];
uint8 XDATA bUpiArr[UPI_LEN];


uint8 XDATA bInstance;
uint8 XDATA InitiatingTask;
uint8 XDATA bRs[IE_RS_LEN];
uint8 XDATA bRand[IE_RAND_LEN];

void AuthTaskInit(void)
{
   state_AuthState = auth_state_IDLE;
}

#ifdef CPU_8051
void AuthTask(void)
#else
void AuthTask(uint8 *MailPtr)
#endif
{
/*#ifndef PCCOMPILE
PX1 = 1;
#endif
*/
   switch(((recAuthStartReqType*)MailPtr)->PrimitiveIdentifier)
   {
      case AUTH_START_REQ : // Make an authentication
         bInstance      = ((recAuthStartReqType*)MailPtr)->AuthData.bInstance;
         InitiatingTask = ((recAuthStartReqType*)MailPtr)->AuthData.InitiatingTask;
         AuthType       = ((recAuthStartReqType*)MailPtr)->AuthData.AuthType;

         memcpy(bRs,   ((recAuthStartReqType*)MailPtr)->AuthData.bRs,   IE_RS_LEN);
         memcpy(bRand, ((recAuthStartReqType*)MailPtr)->AuthData.bRand, IE_RAND_LEN);

         StartAuthentication();
         // OK, no break.
      case AUTH_LOOP_IND :
         switch(state_AuthState)
         {
            case auth_state_A11_F_6_11 :
            case auth_state_A12_F_6_11 :
            case auth_state_A21_F_6_11 :
            case auth_state_A22_F_6_11 :
               // Call F(M,N)
               F(6,11);

               // F function has finished change state
               state_AuthState++;
               // Setup F_Key and F_Input for F(9,15)
               memcpy(F_Key, F_Input, F_KEY_LEN);  // Output from F(6,11) is key in F(9,11)
               memcpy(F_Input, D2_Ptr, F_INPUT_LEN);

               // Make Loop
               SendMailP0(AUTH_TASK, AUTH_LOOP_IND);
               break;
            case auth_state_A11_F_9_15 :
            case auth_state_A12_F_9_15 :
            case auth_state_A21_F_9_15 :
            case auth_state_A22_F_9_15 :
               // Call F(M,N)
               F(9,15);

               // F function has finished change state
               state_AuthState++;
               // Save E2 in E
               memcpy(E+4, F_Input, F_INPUT_LEN);
               // Setup F_Key and F_Input for F(12,19)
               memcpy(F_Key, F_Input, F_INPUT_LEN);
               memcpy(F_Input, D1, F_INPUT_LEN/2);
               memcpy(F_Input+4, D1+12, F_INPUT_LEN/2);

               // Make Loop
               SendMailP0(AUTH_TASK, AUTH_LOOP_IND);
               break;
            case auth_state_A11_F_12_19 :
            case auth_state_A12_F_12_19 :
            case auth_state_A21_F_12_19 :
            case auth_state_A22_F_12_19 :
               // Call F(M,N)
               F(12,19);

               // F function has finished change state
               state_AuthState++;
               // Setup F_Key and F_Input for F(15,23)
               memcpy(F_Key, F_Input, F_KEY_LEN);  // Output from F(12,19) is key in F(15,23)
               memcpy(F_Input, E+4, F_INPUT_LEN);

               // Make Loop
               SendMailP0(AUTH_TASK, AUTH_LOOP_IND);
               break;
            case auth_state_A11_F_15_23 :
            case auth_state_A12_F_15_23 :
            case auth_state_A21_F_15_23 :
            case auth_state_A22_F_15_23 :
               // Call F(M,N)
               F(15,23);

               // F function has finished - Save output from F(15,23) in E
               memcpy(E, F_Input, F_INPUT_LEN/2);
               memcpy(E+12, F_Input+4, F_INPUT_LEN/2);
               switch(state_AuthState)
               {
                  case auth_state_A21_F_15_23 :
                     // Generate KS'
                     Auth_E_to_KS(E);
                     // NO BREAK - NO BREAK
                  case auth_state_A11_F_15_23 :
                     // Setup D1
                     memcpy(D1,E,AK_LEN);
                     // Setup D2
                     D2_Ptr = bRandArr;
                     // Set F_Key and F_Input for F(6,11)
                     memcpy(F_Key, D2_Ptr, F_KEY_LEN);
                     memcpy(F_Input, D1+4, F_INPUT_LEN);
                     // Change the Auth state
                     state_AuthState++;;
                     // Set flag for initialisation of static data in the F function
                     // Make first loop in second A function
                     SendMailP0(AUTH_TASK, AUTH_LOOP_IND);
                     break;
                  case auth_state_A22_F_15_23 :
                  case auth_state_A12_F_15_23 :
                     {
                       recAuthCompletionIndType *NewMailPtr;

                       // Authentication done - send respons to the initiating task
                       NewMailPtr = (recAuthCompletionIndType*)AllocateMailPacket(InitiatingTask, sizeof(recAuthCompletionIndType));
                       NewMailPtr->PrimitiveIdentifier = AUTH_COMPLETION_IND;
                       NewMailPtr->bInstance = bInstance;
                       memcpy(NewMailPtr->KS, D1, AK_LEN);
                       // Send RS and RAND
                       memcpy(NewMailPtr->bRs,   bRs, IE_RS_LEN);
                       memcpy(NewMailPtr->bRand, bRand, IE_RAND_LEN);

                       // Setup Res
                       //memcpy(NewMailPtr->recAuthCompletionInd.ResX, E, IE_RES_LEN);
                       {
                          uint8 i;

                          for(i=0;i<IE_RES_LEN;i++)
                          {
                             NewMailPtr->ResX[i] = *(((uint8*)E) + ((IE_RES_LEN - 1) - i));
                          }
                       }

                       // Setup Cipher Key
                       {
                          uint8 i;

                          for(i=0;i<DCK_LEN;i++)
                          {
                             NewMailPtr->Dck[i] = *((((uint8*)E) + IE_RES_LEN) + ((DCK_LEN - 1) - i));
                          }
                       }
                       DeliverMail((uint8*) NewMailPtr);

                       // Goto idle
                       state_AuthState = auth_state_IDLE;
                     }
                     break;
                  default:
                     break;
               }
               break;
            default:
               break;
         }
         break;
   }

/*#ifndef PCCOMPILE
PX1 = 0;
#endif  */
}

void StartAuthentication(void)
{
   // Flip RAND value
   {
      uint8 i;

      for(i=0;i<IE_RAND_LEN;i++)
      {
         bRandArr[i] = ((recAuthStartReqType*)MailPtr)->AuthData.bRand[(IE_RAND_LEN - 1) - i];
      }
   }

   // Flip RS value
   {
      uint8 i;

      for(i=0;i<IE_RS_LEN;i++)
      {
         bRsArr[i] = ((recAuthStartReqType*)MailPtr)->AuthData.bRs[(IE_RS_LEN - 1) - i];
      }
   }

   // store AuthType
   AuthType = ((recAuthStartReqType*)MailPtr)->AuthData.AuthType;

   // Generate D1
   switch(AuthType)
   {
      case FP_UPI_Authtication : // Make user authentication
         // Set the AuthState
         state_AuthState = auth_state_A21_F_6_11;
         goto Generate_UPI_K;
      case PP_UPI_Authtication : // Make user authentication
         // Set the AuthState
         state_AuthState = auth_state_A11_F_6_11;
         Generate_UPI_K:
         // Flip UPI code
         {
            uint8 i;

            for(i=0;i<UPI_LEN;i++)
            {
                 bUpiArr[i] = ((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Upi.bUpi[(UPI_LEN - 1) - i];
            }
         }

         // Generate AuthKey from UPI and UAK via process B2
         Auth_B2(((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Upi.bUak, bUpiArr, ((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Upi.bUpiLength, D1);
         break;
      case FP_UAK_Authtication : // Make PP or FP authentication using the UAK
         // Set the AuthState
         state_AuthState = auth_state_A21_F_6_11;
         goto Generate_UAK_K;
      case PP_UAK_Authtication : // Make PP or FP authentication using the UAK
         // Set the AuthState
         state_AuthState = auth_state_A11_F_6_11;
         Generate_UAK_K:
         // AuthKey is equal to UAK
         memcpy(D1, ((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Uak.bUak, AK_LEN);
         break;
      case FP_AC_Authtication :  // Make PP or FP authentication using the AC
         // Set the AuthState
         state_AuthState = auth_state_A21_F_6_11;
         goto Generate_AC_K;
      case PP_AC_Authtication :  // Make PP or FP authentication using the AC
         // Set the AuthState
         state_AuthState = auth_state_A11_F_6_11;
         Generate_AC_K:

         // Flip Ac code
         {
            uint8 i;

            for(i=0;i<AC_LEN;i++)
            {
               bAcArr[i] = ((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Ac.bAc[(AC_LEN - 1) - i];
            }
         }
         // Generate K with B1
         Auth_B1(bAcArr, ((recAuthStartReqType*)MailPtr)->AuthData.AuthUnion.Ac.bAcLength, D1);
         break;
      default:
         break;
   }
   // Set D2 pointers
   D2_Ptr = bRsArr;
   // Set F_Key and F_Input for F(6,11)
   memcpy(F_Key, D2_Ptr, F_KEY_LEN);
   memcpy(F_Input, D1+4, F_INPUT_LEN);
}


void F(uint8 M, uint8 N)
{
   uint8 BitCounter;
   uint8 Round;
   uint8 NextBit;
   uint8 KeyScheduleOutput[F_KEY_LEN];
   uint8 BlockBOutPut[F_INPUT_LEN];
   uint8 BlockACounter,BlockBCounter;

   for(Round=0; Round<6; Round++)
   {
      // Start Key Scheduler
      NextBit = M;
      for(BitCounter=0;BitCounter<64;BitCounter++)
      {
         // Find bit in input
         if(((F_Key[NextBit>>3])>>(NextBit & 0x07)) & 0x01)
         {
            // Bit was 1
            KeyScheduleOutput[BitCounter>>3] |= (uint8)(0x01 << (BitCounter&0x07));
         }
         else
         {
            // Bit was 0
            KeyScheduleOutput[BitCounter>>3] &= (uint8)(~(0x01 << (BitCounter&0x07)));
         }
         // Update NextBit ((NextBit + N) mod 64 )
         NextBit = (uint8)((NextBit + N) & 0x3F);
      }
      // End Key scheduler

      // Copy output into F_Key
      memcpy(F_Key, KeyScheduleOutput,F_KEY_LEN);

      // Start Round Function
      // Block A
      for(BlockACounter=0;BlockACounter<8;BlockACounter++)
      {
         // Do SBox
         F_Input[BlockACounter] = SBox[F_Input[BlockACounter]^F_Key[BlockACounter]];
      }

      // Block B
      for(BlockBCounter=0;BlockBCounter<4;BlockBCounter++)
      {
         uint8 Index1, Index2;

         Index1 = BlockBPair1[Round][BlockBCounter];
         Index2 = BlockBPair2[Round][BlockBCounter];

         BlockBOutPut[Index1] =(uint8)( 2*F_Input[Index1] + F_Input[Index2]);
         BlockBOutPut[Index2] =(uint8)( F_Input[Index1] + 3*F_Input[Index2]);
      }

      // Move BlockBOutput into F_Input
      memcpy(F_Input, BlockBOutPut, F_INPUT_LEN);

      // End Round Function
   }
}

void Auth_E_to_KS(uint8 *bInputPtr)
{
   uint8 bByteCount;

   for(bByteCount=0;bByteCount<AK_LEN;bByteCount++)
   {
      bInputPtr[bByteCount] ^= 0xAA;
   }
}

