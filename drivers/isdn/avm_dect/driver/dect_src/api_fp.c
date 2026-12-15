/****************************************************************************
*  Program/file: app_pp.c
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: SS
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: API Mapping interface between CVM module
*               and external MMI Microprocessor.
*
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   02 May 2005 11:26:30  $
$Revision:   1.16  $
$Modtime:   02 May 2005 11:26:18  $
$Archive:   J:/sw/natalie2/Modules/API_FP/vcs/api_fp.c_v  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
#include <linux/string.h>
#include <linux/slab.h>
#include <linux/avm_led_event.h>

// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/portdef.h"
//#include <rf_def_pp.h>

// Kernel
#include "driver/os_src/kernel.h"

#include "driver/os_src/eeprom.h"
// #include "driver/os_src/busmail.h"
#include "driver/dect_src/iswrtc.h"

#include "driver/dect_src/api_fp.h"

#ifdef USE_DECT_MONITOR
#include <dect_monitor.h> 
#endif

#ifdef PROTOCOL_AVM_EXT
#include "driver/dect_src/prot_int_fp.h"
#include "driver/dect_src/ccfp.h"
#include "driver/dect_src/mmfp.h"
#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/infoseek.h"
#endif

#include "driver/dect_src/protrace.h"

#include "driver/os_src/rdbg.h"
#include "driver/os_src/irtxeai.h"
//dsp #include "driver/dect_src/idspdrv.h"
#include "driver/dect_src/iswitchctrl.h"

#ifdef OPER_USE_OLD_BASECTRL
#include <modules/interfaces/basectrl/ibsswctrl.h>
#else
#include "driver/dect_src/iswitchctrl.h"
#endif

#ifdef PROTOCOL_AVM_EXT
#include "driver/dect_src/iprotocolmap.h"
#include "driver/dect_src/switchctrl.h"
#endif
#if defined(__KERNEL__)
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#include "driver/os_src/main.h"
#endif


#ifdef undef
/* testing!!! (reset des sc14434) */
#include <asm/mach_avm.h>
#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_uart.h>
#include <asm/mips-boards/ur8.h>
#include <asm/mips-boards/prom.h>
#endif

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#include <linux/pcmlink_ul.h>
#endif
#include <linux/env.h>

extern SwCcEIType EI2CCEI(SwCallEIType ei);

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#ifndef PCCOMPILE
#define printf DEB_TRC
#endif

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
#undef  DEBUGDISP
#define DEBUGDISP(s)  // DISABLED
// #define DEBUGDISP(s) s  // ENABLED

/* loop highspeed data locally (until stub is ready for it) */

typedef struct {
  ApiFpHighSpeedDataReqType *First;
  ApiFpHighSpeedDataReqType *Last;
  unsigned int local_pending_cnt;
} ApiFpListCntrlType;

typedef struct {
  ApiFpFastUotaDataReqType *First;
  ApiFpFastUotaDataReqType *Last;
} ApiFpFastUotaListType;

#define ISO3309_MAX_BLOCK_LENGTH 1024  /* maximale Blockgröße */

typedef enum {
    iso_first_byte = 0,
    iso_data,
    iso_esc,
    iso_crc2,
    iso_end_flag
} ApiFpFastUotaIso3309StateType;

typedef struct {
    unsigned char RxBuffer[ISO3309_MAX_BLOCK_LENGTH];
    unsigned char Last, LastLast, LastLastLast;
    unsigned int RxCrc, RxReadCrc;
    unsigned int RxFrameLen;
    unsigned int LastWasFlag;
    ApiFpFastUotaIso3309StateType RxState;
} ApiFpFastUotaIso3309CntrlType;

#define API_FP_MAX_FAST_UOTA_RX_SLOTS 65
#define API_FP_MAX_FAST_UOTA_RX_SLOT_LENGTH 64

typedef struct {
  unsigned char HandsetNo;
  unsigned char PcmIndex;
  void *PcmlinkHandle;
  volatile ApiFpFastUotaListType TxQueue;
  unsigned int RxReadIndex;
  unsigned int RxWriteIndex;
  ApiFpFastUotaIso3309CntrlType Iso3309Cntrl;
  unsigned char RxRingBuffer[API_FP_MAX_FAST_UOTA_RX_SLOTS][API_FP_MAX_FAST_UOTA_RX_SLOT_LENGTH];
} ApiFpFastUotaDescType;

/****************************************************************************
*                            Global variables/const
****************************************************************************/
uint8 XDATA bFixedPartCap[5]={0,0,0,0,0};
uint8 bDectStatus = 0;
uint8 bUleMode = 0;        /* off */

#ifdef CONFIG_AVM_POWERMETER
unsigned int power_conn_cnt;
unsigned int power_state = TRUE;
unsigned char ucTempIndCnt = 0;
#endif
                 
uint8 lastEcoLevelFromStub = 0;

unsigned char LastTxHandsetNo = 0;
unsigned int ApiFpHighSpeedPendingCnt;  /* global fuer alle handsets */
ApiFpListCntrlType ApiFpHighSpeedCntrl[PROJCFG_FP_MAX_HANDSETS+1];  /* Index 0 ist reserveirt */

/* max 3 nutzbare PCM Slots (Speicher jeweils mit GFP_ATOMIC alloziiert) */
ApiFpFastUotaDescType *ApiFpFastUotaDesc[3];
volatile unsigned int FastUotaRxTrigger;

uint8 lastMacStartStop = 0xFF;


#define ISO3309_InitCRC(CRC)   *CRC = 0xFFFF
#define ISO3309_DoCRC(CRC, c)  *CRC = (*CRC >> 8) ^ ISO3309_CrcTab16_8[ (*CRC ^ (~c)) & 0x00FF]
#define ISO3309_FinishCRC(CRC) *CRC = (~(*CRC)) & 0xFFFF

#define ISO3309_FLAG            0x7E
#define ISO3309_CTRL            0x7D
#define ISO3309_INVERT(ch)      ((ch) ^ (1 << 5))


unsigned short ISO3309_CrcTab16_8[256] = {
  0x0000,0x1189,0x2312,0x329B,0x4624,0x57AD,0x6536,0x74BF,
  0x8C48,0x9DC1,0xAF5A,0xBED3,0xCA6C,0xDBE5,0xE97E,0xF8F7,
  0x1081,0x0108,0x3393,0x221A,0x56A5,0x472C,0x75B7,0x643E,
  0x9CC9,0x8D40,0xBFDB,0xAE52,0xDAED,0xCB64,0xF9FF,0xE876,
  0x2102,0x308B,0x0210,0x1399,0x6726,0x76AF,0x4434,0x55BD,
  0xAD4A,0xBCC3,0x8E58,0x9FD1,0xEB6E,0xFAE7,0xC87C,0xD9F5,
  0x3183,0x200A,0x1291,0x0318,0x77A7,0x662E,0x54B5,0x453C,
  0xBDCB,0xAC42,0x9ED9,0x8F50,0xFBEF,0xEA66,0xD8FD,0xC974,
  0x4204,0x538D,0x6116,0x709F,0x0420,0x15A9,0x2732,0x36BB,
  0xCE4C,0xDFC5,0xED5E,0xFCD7,0x8868,0x99E1,0xAB7A,0xBAF3,
  0x5285,0x430C,0x7197,0x601E,0x14A1,0x0528,0x37B3,0x263A,
  0xDECD,0xCF44,0xFDDF,0xEC56,0x98E9,0x8960,0xBBFB,0xAA72,
  0x6306,0x728F,0x4014,0x519D,0x2522,0x34AB,0x0630,0x17B9,
  0xEF4E,0xFEC7,0xCC5C,0xDDD5,0xA96A,0xB8E3,0x8A78,0x9BF1,
  0x7387,0x620E,0x5095,0x411C,0x35A3,0x242A,0x16B1,0x0738,
  0xFFCF,0xEE46,0xDCDD,0xCD54,0xB9EB,0xA862,0x9AF9,0x8B70,
  0x8408,0x9581,0xA71A,0xB693,0xC22C,0xD3A5,0xE13E,0xF0B7,
  0x0840,0x19C9,0x2B52,0x3ADB,0x4E64,0x5FED,0x6D76,0x7CFF,
  0x9489,0x8500,0xB79B,0xA612,0xD2AD,0xC324,0xF1BF,0xE036,
  0x18C1,0x0948,0x3BD3,0x2A5A,0x5EE5,0x4F6C,0x7DF7,0x6C7E,
  0xA50A,0xB483,0x8618,0x9791,0xE32E,0xF2A7,0xC03C,0xD1B5,
  0x2942,0x38CB,0x0A50,0x1BD9,0x6F66,0x7EEF,0x4C74,0x5DFD,
  0xB58B,0xA402,0x9699,0x8710,0xF3AF,0xE226,0xD0BD,0xC134,
  0x39C3,0x284A,0x1AD1,0x0B58,0x7FE7,0x6E6E,0x5CF5,0x4D7C,
  0xC60C,0xD785,0xE51E,0xF497,0x8028,0x91A1,0xA33A,0xB2B3,
  0x4A44,0x5BCD,0x6956,0x78DF,0x0C60,0x1DE9,0x2F72,0x3EFB,
  0xD68D,0xC704,0xF59F,0xE416,0x90A9,0x8120,0xB3BB,0xA232,
  0x5AC5,0x4B4C,0x79D7,0x685E,0x1CE1,0x0D68,0x3FF3,0x2E7A,
  0xE70E,0xF687,0xC41C,0xD595,0xA12A,0xB0A3,0x8238,0x93B1,
  0x6B46,0x7ACF,0x4854,0x59DD,0x2D62,0x3CEB,0x0E70,0x1FF9,
  0xF78F,0xE606,0xD49D,0xC514,0xB1AB,0xA022,0x92B9,0x8330,
  0x7BC7,0x6A4E,0x58D5,0x495C,0x3DE3,0x2C6A,0x1EF1,0x0F78
};

/****************************************************************************
*                                Implementation
****************************************************************************/

#ifdef CONFIG_AVM_POWERMETER
void update_power_meter (void)
{
  int rate;

  if (power_state) {
    rate = 22;
    rate += (power_conn_cnt * 13);
  } else {
    rate = 0;
  }
  DEB_INFO ("update_power_meter, rate %u\n",
      rate);
  PowerManagmentRessourceInfo (powerdevice_dect, rate);
}
#endif

/****************************************************************************
****************************************************************************/
uint8 ApiFpEI2ConnectionEI (uint8 EI)
{
  uint8 HandsetNo;

  HandsetNo = SwGetHandsetNo(EI);
//  DEB_INFO ("ApiFpEI2ConnectionEI, EI is 0x%x, PpNr is: %u\n", EI, HandsetNo);
  return (EI & ~7) | HandsetNo;
}

/****************************************************************************
****************************************************************************/
void ApiFpEnqueueHighSpeedData (ApiFpListCntrlType *ListCntrl,
    ApiFpHighSpeedDataReqType *OrgData, unsigned int MailLength)
{
  ApiFpHighSpeedDataReqType *NewData, *CmpDataReq, *LastDataReq = NULL;

  /*--- DEB_TRC ("Enqueue: %u (0x%x)\n", ---*/
      /*--- OrgData->BlockNr, OrgData->Data[0]>>1); ---*/
  if ((NewData = (ApiFpHighSpeedDataReqType *)Alloc (MailLength))) {
    memcpy (NewData, OrgData, MailLength);
    CmpDataReq = ListCntrl->First;
    while (CmpDataReq) {
      LastDataReq = CmpDataReq;
      CmpDataReq = CmpDataReq->Next;
      /* Alte Laufnummern moeglichst schnell rueberschicken: sortieren */
      if ((int)(LastDataReq->BlockNr - NewData->BlockNr) > 0) {
        break;
      } else if (LastDataReq->BlockNr == NewData->BlockNr) {
        Free (NewData);
        return; /* dont queue double buffer */
      }
    }
    if (LastDataReq) {
      LastDataReq->Next = NewData;
    } else {
      ListCntrl->First = NewData;
    }
    if (!CmpDataReq) {
      ListCntrl->Last = NewData;
    }
  }
}

/****************************************************************************
****************************************************************************/
ApiFpHighSpeedDataReqType *ApiFpDequeueHighSpeedData (ApiFpListCntrlType *ListCntrl)
{
  ApiFpHighSpeedDataReqType *DataReq;
  
  if ((DataReq = ListCntrl->First)) {
    if (!(ListCntrl->First = DataReq->Next)) {
      ListCntrl->Last = NULL;
    }
  }
  return DataReq;
}

/****************************************************************************
****************************************************************************/
uint8 ApiFpGetNextTxHandset (void)
{
  unsigned int i;
  uint8 HandsetNo = LastTxHandsetNo;

  HandsetNo++;
  if (HandsetNo > 6) {
    HandsetNo = 0;
  }
  for (i=0; i<6; i++) {
    if (ApiFpHighSpeedCntrl[HandsetNo].First) {
      break;
    }
    HandsetNo++;
    if (HandsetNo > 6) {
      HandsetNo = 0;
    }
  }
  return HandsetNo;
}

/****************************************************************************
****************************************************************************/
void ApiFpTriggerHighSpeedDataReq (void)
{
  ApiFpHighSpeedDataReqType *MailPtr;
  uint8 HandsetNo = ApiFpGetNextTxHandset ();
  
  /* to check: how long does this queue need to be at least */
  if (ApiFpHighSpeedPendingCnt < STUB_HIGHSPEED_DATA_QUEUE_SIZE) {
    if ((MailPtr = ApiFpDequeueHighSpeedData (&ApiFpHighSpeedCntrl[HandsetNo]))) {
      ASSERT (HandsetNo == MailPtr->bHandsetNo);
      ApiFpHighSpeedPendingCnt++; /* global */
      ApiFpHighSpeedCntrl[HandsetNo].local_pending_cnt++;
      LastTxHandsetNo = HandsetNo;

      MailPtr->PrimitiveIdentifier = FP_MAC_HIGHSPEED_DATA_REQ;
      MailPtr->bHandsetNo = FpCcMapLinkNoToLowerStack (HandsetNo);
      SendMail (FP_CCF_TASK, sizeof (FpMacHighSpeedDataReqType),
        (uint8 *)MailPtr);
      Free (MailPtr);
    }
  }
}

/****************************************************************************
****************************************************************************/
void ApiFpFreeHighSpeedDataReq (uint8 HandsetNo)
{
  ApiFpHighSpeedDataReqType *MailPtr;

  /* to check: how long does this queue need to be at least */
  while ((MailPtr = ApiFpDequeueHighSpeedData (&ApiFpHighSpeedCntrl[HandsetNo]))) {
    ASSERT (HandsetNo == MailPtr->bHandsetNo);
    Free (MailPtr);
  }
}

/****************************************************************************
****************************************************************************/
void ApiFpFastUotaEnqueueTxData (volatile ApiFpFastUotaListType *List,
    ApiFpFastUotaDataReqType *OrgData, unsigned int MailLength)
{
  ApiFpFastUotaDataReqType *NewData, *CmpDataReq, *LastDataReq = NULL;

  if ((NewData = (ApiFpFastUotaDataReqType *)Alloc (MailLength))) {
    memcpy (NewData, OrgData, MailLength);
    /*--- DEB_TRC ("Enqueue: %u (0x%x), Length %u, Offset %u\n", ---*/
        /*--- NewData->BlockNr, NewData->Data[0], NewData->Length, NewData->Offset); ---*/   /* testing!!! */

    pcmlink_tasklet_control (pcmlink_tasklet_control_enter_critical);
    CmpDataReq = List->First;
    while (CmpDataReq) {
      LastDataReq = CmpDataReq;
      CmpDataReq = CmpDataReq->Next;
      /* Alte Laufnummern moeglichst schnell rueberschicken: sortieren */
      /* Wenn der erste Block bereits begonnen wurde, darf nicht mehr davor eingequeued werden */
      if (((int)(LastDataReq->BlockNr - NewData->BlockNr) > 0) && 
          ((LastDataReq != List->First) || !LastDataReq->Offset)) {
        break;
      } else if (LastDataReq->BlockNr == NewData->BlockNr) {
        pcmlink_tasklet_control (pcmlink_tasklet_control_leave_critical);
        Free (NewData);
        return; /* dont queue double buffer */
      }
    }
    if (LastDataReq) {
      NewData->Offset = 1;          /* doppeltes Flag eliminieren */
      LastDataReq->Next = NewData;
    } else {
      List->First = NewData;
    }
    if (!CmpDataReq) {
      List->Last = NewData;
    }
    pcmlink_tasklet_control (pcmlink_tasklet_control_leave_critical);
  } else {
    DEB_ERR ("ApiFpFastUotaEnqueueTxData: nomem for %u (0x%x)\n",
        OrgData->BlockNr, OrgData->Data[0]>>1);
  }
}

/****************************************************************************
****************************************************************************/
ApiFpFastUotaDataReqType *ApiFpFastUotaDequeueTxData (volatile ApiFpFastUotaListType *List)
{
  ApiFpFastUotaDataReqType *DataReq;
  
  if ((DataReq = List->First)) {
    if (!(List->First = DataReq->Next)) {
      List->Last = NULL;
    }
  }
  return DataReq;
}

/****************************************************************************
****************************************************************************/
void ApiFpFastUotaFreeTxDataReq (volatile ApiFpFastUotaListType *List)
{
  ApiFpFastUotaDataReqType *Data;

  /* to check: how long does this queue need to be at least */
  while ((Data = ApiFpFastUotaDequeueTxData (List))) {
    Free (Data);
  }
}

/****************************************************************************
****************************************************************************/
int ApiFpFastUotaIso3309DeformatData (ApiFpFastUotaIso3309CntrlType *Iso3309Cntrl, unsigned char ch, 
    unsigned char **OutgoingBuffer, unsigned int *Count) 
{
  *Count = 0;
  switch (Iso3309Cntrl->RxState) {
    case iso_first_byte:
      if (ch == ISO3309_FLAG) {
        Iso3309Cntrl->LastWasFlag = 1;
      } else if (Iso3309Cntrl->LastWasFlag) {
        Iso3309Cntrl->LastWasFlag = 0;
        ISO3309_InitCRC (&Iso3309Cntrl->RxCrc);
        if (ch == ISO3309_CTRL) {
          Iso3309Cntrl->RxState = iso_esc;
          Iso3309Cntrl->RxFrameLen = 0;
        } else {
          Iso3309Cntrl->RxFrameLen = 1;
          Iso3309Cntrl->RxState = iso_data;
          Iso3309Cntrl->LastLastLast = Iso3309Cntrl->LastLast;
          Iso3309Cntrl->LastLast = Iso3309Cntrl->Last;
          Iso3309Cntrl->Last = ch;
        }
      }
      break;

    case iso_data:
      if (ch == ISO3309_FLAG) {
        Iso3309Cntrl->RxReadCrc = (Iso3309Cntrl->LastLast << 8) | 
            (Iso3309Cntrl->Last & 0xFF);
        ISO3309_FinishCRC (&Iso3309Cntrl->RxCrc);
        Iso3309Cntrl->RxState = iso_first_byte;
        Iso3309Cntrl->LastWasFlag = 1;
        if (Iso3309Cntrl->RxReadCrc == Iso3309Cntrl->RxCrc) {
          *OutgoingBuffer = Iso3309Cntrl->RxBuffer;
          *Count = Iso3309Cntrl->RxFrameLen - 2;
          return 1;       /* Success */
        } else {
          return -1;      /* Error */
        }
      } else if (ch == ISO3309_CTRL) {
        Iso3309Cntrl->RxState = iso_esc;
      } else {
        goto No_esc;
      };
      break;

    case iso_esc:
      Iso3309Cntrl->RxState = iso_data;
      ch = (unsigned char)ISO3309_INVERT (ch);
No_esc:     
      Iso3309Cntrl->RxFrameLen++;
      Iso3309Cntrl->LastLastLast = Iso3309Cntrl->LastLast;
      Iso3309Cntrl->LastLast = Iso3309Cntrl->Last;
      Iso3309Cntrl->Last = ch;
      if (Iso3309Cntrl->RxFrameLen > 2) {
        ch = Iso3309Cntrl->LastLastLast;
        ISO3309_DoCRC (&Iso3309Cntrl->RxCrc, ch);
        if (Iso3309Cntrl->RxFrameLen < ISO3309_MAX_BLOCK_LENGTH+3) {
          Iso3309Cntrl->RxBuffer[Iso3309Cntrl->RxFrameLen - 3] = ch;
        } else {
          Iso3309Cntrl->RxState = iso_first_byte;
          return -1;
        }
      }
      break;

    default:
      break;
  }
  return 0;
}

/****************************************************************************
****************************************************************************/
void ApiFpFastUotaHandleRxTrigger (void)
{
  unsigned int PcmIndex;

  for (PcmIndex=0; PcmIndex<2; PcmIndex++) {
    ApiFpFastUotaDescType *FastUotaDesc = ApiFpFastUotaDesc[PcmIndex];

    if (FastUotaDesc) {
      while (FastUotaDesc->RxReadIndex != FastUotaDesc->RxWriteIndex) {
        unsigned int i, Length;
        int ret;
        unsigned char *Data = FastUotaDesc->RxRingBuffer[FastUotaDesc->RxReadIndex];
        unsigned char *OutBuffer;

        for (i=0; i<API_FP_MAX_FAST_UOTA_RX_SLOT_LENGTH; i++, Data++) {
          if ((ret = ApiFpFastUotaIso3309DeformatData (&FastUotaDesc->Iso3309Cntrl, *Data, 
              &OutBuffer, &Length)) == 1) {
            ApiFpFastUotaDataIndType *HostMail;

            if ((HostMail = (ApiFpFastUotaDataIndType *)Alloc (sizeof (ApiFpFastUotaDataIndType) + 
                Length - 1))) {
              HostMail->PrimitiveIdentifier = API_FP_FAST_UOTA_DATA_IND;
              HostMail->bHandsetNo = FastUotaDesc->HandsetNo;
              HostMail->Length = Length;
#ifdef undef
              DEB_TRC ("[%u]ApiFpFastUotaHandleRxTrigger, rx %*B\n", 
                  FastUotaDesc->HandsetNo, Length, OutBuffer);
#endif
              memcpy (HostMail->Data, OutBuffer, Length);
              DspSendMailToHost ((uint8 *)HostMail, sizeof (ApiFpFastUotaDataIndType) + Length - 1);
            }
          }
        }
        if (++FastUotaDesc->RxReadIndex == API_FP_MAX_FAST_UOTA_RX_SLOTS) {
          FastUotaDesc->RxReadIndex = 0;
        }
      }
    }
  }
  pcmlink_tasklet_control (pcmlink_tasklet_control_enter_critical);
  FastUotaRxTrigger = 1;
  pcmlink_tasklet_control (pcmlink_tasklet_control_leave_critical);
}

/****************************************************************************
****************************************************************************/
void ApiFpFastUotaRxTxCb (void *Ref, short SlotEntries __attribute__((unused)), 
    unsigned char *RxSlotTab[], unsigned char *TxSlotTab[], size_t OrgSlotLength)
{
  volatile ApiFpFastUotaDescType *FastUotaDesc;
  ApiFpFastUotaDataReqType *Data;
  unsigned int PartLength, SlotLength;

  /* Pruefen, ob der PcmSlot noch geoeffnet ist */
  if ((FastUotaDesc = *((ApiFpFastUotaDescType **)Ref))) {
    /* TxHandling */
    SlotLength = OrgSlotLength;
    while (SlotLength && (Data = FastUotaDesc->TxQueue.First)) {
      PartLength = min (SlotLength, (size_t)(Data->Length - Data->Offset));
      memcpy (&TxSlotTab[0][OrgSlotLength-SlotLength], &Data->Data[Data->Offset], PartLength);
      SlotLength -= PartLength;
      Data->Offset += PartLength;
      if (Data->Offset == Data->Length) {
        ApiFpFastUotaDequeueTxData (&FastUotaDesc->TxQueue);
        Free (Data);
      }
    }
    memset (&TxSlotTab[0][OrgSlotLength - SlotLength], 0xff, SlotLength);

    /* RxHandling */
    SlotLength = OrgSlotLength;
    memcpy ((unsigned char *)&FastUotaDesc->RxRingBuffer[FastUotaDesc->RxWriteIndex][0],
        RxSlotTab[0], min (OrgSlotLength, (size_t)API_FP_MAX_FAST_UOTA_RX_SLOT_LENGTH));
    if (++FastUotaDesc->RxWriteIndex == API_FP_MAX_FAST_UOTA_RX_SLOTS) {
      FastUotaDesc->RxWriteIndex = 0;
    }
    if (FastUotaRxTrigger) {
      FastUotaRxTrigger = 0;
      avm_dect_trigger_thread (AVM_DECT_SIGNAL_SRC_FAST_UOTA);
    }
  }
}

/****************************************************************************
*  FUNCTION: FpUIInit (API_FP taskinit)
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: FP UI Data Initiation
****************************************************************************/
void FpUIInit(void)
{
      StartTimer(USERINTERFACETIMER, 5*T1_SEC); // resend every 10 secs
}

/****************************************************************************
*  FUNCTION: FpUITask (API_FP task)
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Fp UI Task Function
****************************************************************************/
void FpUI( uint8 *MailPtr, uint16 MailLength)
{
  
  switch(((DebugKeyMessageType*) MailPtr)->bPrimitiveIdentifier)
  {
    /***************************************************************************
    *                           TASK INITIALIZATION
    ***************************************************************************/
    case INITTASK:
      // initialize broadcast unitdata
#ifdef undef
      memset(&UnidataGeneral[0], 0x11, 19);
      memset(&UnidataCvmGeneric, 0x22, sizeof(UnidataCvmGenericType));
      StartTimer(USERINTERFACETIMER, 10*T1_SEC); // used for unitdata broadcast

#endif
      Abs2RelTime(&RelativeTime, 100, 1, 1, 0, 0, 0); // Attempt to set time (1/1-2000 00:00)
#ifdef undef
      StartTimer(USERINTERFACETIMER, 5*T1_SEC); // resend every 10 secs
#endif
      break;

    case TIMEOUT: // timeouts
      StartTimer(USERINTERFACETIMER, T1_SEC); // resend every 10 secs
      break;

    case API_FP_MAC_START_STOP_REQ:
        
        DEB_ERR( "API_FP_MAC_START_STOP_REQ %d -> %d\n", lastMacStartStop, ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart);
/*
        if ( ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart == 2)
            ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart = 3;
*/
        if ( ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
          && ( ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart != lastMacStartStop))
            mmfp_ClearAllLockedHandsets();

        if ( ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
          && ( ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart != lastMacStartStop))        
        {
            if ( led_event_action)
                ( *led_event_action)( LED_EVENT_VERSION, event_dect_stick_and_surf_done, 1);
        }      

        lastMacStartStop = ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart;
#ifdef undef
      if (!((ApiFpMacStartStopReqType*) MailPtr)->bStart) {
        volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;

        hw_gpio->Direction.Bits.mii2td2 = GPIO_OUTPUT_PIN;
        hw_gpio->Enable.Bits.mii2td2 = GPIO_PIN;
        hw_gpio->OutputData.Bits.mii2td2 = 0; /*--- DECT-Reset ---*/
      }
#endif
#ifdef CONFIG_AVM_POWERMETER
      {
        unsigned int old_power_state = power_state;
        power_state = ((ApiFpMacStartStopReqType*) MailPtr)->bStart;
        //DEB_INFO("API_FP_MAC_START_STOP_REQ: Update the power_state to %s\n", power_state ? "ON":"OFF");
        if(!power_state){
            ucTempIndCnt = 0;
        }
        if (old_power_state != power_state) {
          update_power_meter();
        }
      }
#endif
      {
          FpMacGeneralDataType *startStopMailPtr;

          // extended format for start with native testmode parameters (will be ignored from stub if stub is not testmode version or not in "testMode")
          uint8 NativeTestMode      = 0;
          uint8 NativeTestCarrier   = 0;
          uint8 NativeTestAddParam0 = 0;
          uint8 NativeTestAddParam1 = 0;
          uint8 NativeTestAddParam2 = 0;
          uint8 NativeTestAddParam3 = 0;
          char  *oem;
          uint8 other_peer_rfpi[5];
       
          // set default values
          // EepromWrite( EEPROM_NATIVE_TEST_MODE, 1, &NativeTestMode);
          // EepromWrite( EEPROM_NATIVE_TEST_CARRIER, 1, &NativeTestCarrier);
          // EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_0, 1, &NativeTestAddParam0);
          // EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_1, 1, &NativeTestAddParam1);
          // EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_2, 1, &NativeTestAddParam2);
          // EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_3, 1, &NativeTestAddParam3);
          
          EepromRead( EEPROM_NATIVE_TEST_MODE, 1, &NativeTestMode);
          EepromRead( EEPROM_NATIVE_TEST_CARRIER, 1, &NativeTestCarrier);
          EepromRead( EEPROM_NATIVE_TEST_ADD_PARAM_0, 1, &NativeTestAddParam0);
          EepromRead( EEPROM_NATIVE_TEST_ADD_PARAM_1, 1, &NativeTestAddParam1);
          EepromRead( EEPROM_NATIVE_TEST_ADD_PARAM_2, 1, &NativeTestAddParam2);
          EepromRead( EEPROM_NATIVE_TEST_ADD_PARAM_3, 1, &NativeTestAddParam3);
          
          startStopMailPtr = ( FpMacGeneralDataType *)AllocateMailPacket( FP_CCF_TASK, sizeof( PrimitiveType) + 7);

          startStopMailPtr->PrimitiveIdentifier = FP_MAC_START_STOP_REQ;
          startStopMailPtr->bData[0]            = ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart;
          startStopMailPtr->bData[1]            = NativeTestMode;
          startStopMailPtr->bData[2]            = NativeTestCarrier;
          startStopMailPtr->bData[3]            = NativeTestAddParam0;
          startStopMailPtr->bData[4]            = NativeTestAddParam1;
          startStopMailPtr->bData[5]            = NativeTestAddParam2;
          startStopMailPtr->bData[6]            = NativeTestAddParam3;
          DeliverMail( ( MailType *)startStopMailPtr);

          // in case of "tcom" start trace late, because 127.0.0.1 is not available earlier
          if ( ( oem = prom_getenv( "firmware_version"))
            && ( !strncmp( oem, "tcom", sizeof( "tcom") - 1) 
              || !strncmp( oem, "congstar", sizeof( "congstar") - 1))) 
              PROTRACE_Init();

          if ( ( ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart == 2) || ( ( ( ApiFpMacStartStopReqType *)MailPtr)->bStart == 3))
          {
              FpMacTraceControlReqType *traceControlMailPtr;

              traceControlMailPtr = ( FpMacTraceControlReqType *)AllocateMailPacket( FP_CCF_TASK, sizeof( FpMacTraceControlReqType) + 8);
              traceControlMailPtr->PrimitiveIdentifier = FP_MAC_TRACE_CONTROL_REQ;
              traceControlMailPtr->bInstance           = 0;
              traceControlMailPtr->bData[0]            = 7;
              EepromRead( EEPROM_OTHER_PEER_RFPI, 5, other_peer_rfpi);
              DEB_ERR( "other peer RFPI %*B\n", 5, other_peer_rfpi);
              if ( memcmp( other_peer_rfpi, "\x00\x00\x00\x00\x00", 5)
                && memcmp( other_peer_rfpi, "\xFF\xFF\xFF\xFF\xFF", 5))
              {
                  // search persistent base from EEPROM
                  traceControlMailPtr->bData[1] = 1;
                  traceControlMailPtr->bData[2] = 5;
                  memcpy( &traceControlMailPtr->bData[3], other_peer_rfpi, 5);
              }
              else
              {
                  // search base in pairing mode
                  traceControlMailPtr->bData[1] = 0;
                  traceControlMailPtr->bData[2] = 5;
                  memset( &traceControlMailPtr->bData[3], 0, 5);
              }
              DeliverMail( ( uint8 *)traceControlMailPtr);
          }       
      }
      break;

#ifdef CONFIG_AVM_POWERMETER
    case PCMLINK_UPDATE_TIMEOUT:
    if(!power_state){
        //DEB_INFO("PCMLINK_UPDATE_TIMEOUT: switch pcmlink on\n");
        pcmlink_ul_activity(PCMLINK_ACTIVITY_DECT, 1); // switch pcmlink driver on for sending the temp message
    }
    break;
#endif

    case API_FP_MAC_SET_REPEATER_MODE:
      SendMailP1 (FP_CCF_TASK, FP_MAC_SET_REPEATER_MODE, 
        ((ApiFpMacSetRepeaterModeType*) MailPtr)->bMode);
      SendMailP0(FP_CCF_TASK, RFPI_REQ);    /* RFPI:RPN aendert sich ggf. */
      break;

    case API_FP_MAC_SET_ECO_MODE:
      SendMailP1 (FP_CCF_TASK, FP_MAC_SET_ECO_MODE, 
        ((ApiFpMacSetEcoModeType*) MailPtr)->u.bMode);
      break;

    case API_FP_MAC_SET_CATIQ20_MODE:
      SendMailP1 (FP_CCF_TASK, FP_MAC_SET_CATIQ20_MODE,
        ((ApiFpMacSetCatiq20ModeType*) MailPtr)->bFeatures);
      break;

    case API_FP_MAC_RESYNC_AUDIO:
      SendMailP1 (FP_CCF_TASK, FP_MAC_RESYNC_AUDIO,
        FpCcMapLinkNoToLowerStack (((ApiFpMacResyncAudioType*)MailPtr)->bHandsetNo));
      break;

    case API_FP_SET_TERMINAL_CAPABILITIES:
      {
        uint8              TerminalCapValid, HandsetNo;

        HandsetNo = ((ApiFpSetTerminalCapabilitiesType *) MailPtr)->bHandsetNo;
        EepromRead ((uint16)(EENIR_OFFS(TerminalCapValid)), sizeof (TerminalCapValid), 
            &TerminalCapValid);
        if (TerminalCapValid & (1 << (HandsetNo-1))) {
          uint8 terminalCapAdditionalOptions = DECT_PP_CAPABILITIES_NONE;
          recDataType *newMailPtr;
          uint8 NewOptions = ((ApiFpSetTerminalCapabilitiesType *) MailPtr)->bCapabilities;

          EepromRead ((uint16)(EE_TERMINAL_CAP_ADDITIONAL_OPTIONS (HandsetNo - 1)), sizeof (uint8),
              &terminalCapAdditionalOptions);
          terminalCapAdditionalOptions |= NewOptions;
          EepromWrite ((uint16)(EE_TERMINAL_CAP_ADDITIONAL_OPTIONS (HandsetNo - 1)), sizeof (uint8),
              &terminalCapAdditionalOptions);

          if ((newMailPtr = (recDataType*) AllocateMailPacket (FP_CCF_TASK, sizeof( PrimitiveType) + 3))) {
            newMailPtr->PrimitiveIdentifier = FP_MAC_NO_EMISSION_REQ;
            newMailPtr->bData[0] = HandsetNo;
            newMailPtr->bData[1] = 1;
            newMailPtr->bData[2] = terminalCapAdditionalOptions;
            DeliverMail( ( uint8 *)newMailPtr);
          }
        }
      }
      break;

    case API_FP_UNITDATA_REQ: // broadcast customer data to PP's via CLMS-Fixed
      if(((ApiFpUnitdataReqType*) MailPtr)->bDataLength <= UNITDATA_MAX_LENGTH)
      {
          FpSwUnitDataReqType *lp;

          lp = (FpSwUnitDataReqType*)AllocateMailPacket( BASECTRL_TASK, sizeof(FpSwUnitDataReqType)+((ApiFpUnitdataReqType*) MailPtr)->bDataLength);

          lp->Primitive = FP_SW_UNITDATA_req;
          lp->Length = ((ApiFpUnitdataReqType*) MailPtr)->bDataLength;
          lp->Discriminator = ((ApiFpUnitdataReqType*) MailPtr)->bDiscriminator;
          lp->Addr = ((ApiFpUnitdataReqType*) MailPtr)->wAddr;
          memcpy (lp->Info, ((ApiFpUnitdataReqType*) MailPtr)->bData, 
              ((ApiFpUnitdataReqType*) MailPtr)->bDataLength);
          DeliverMail((MailType *) lp);
      } else {
          DEB_INFO ("API_FP_UNITDATA_REQ: ignore ill data length:%u\n", 
              ((ApiFpUnitdataReqType*) MailPtr)->bDataLength);
      }
      break;

    case API_FP_ESC_TO_PROP_DATA_REQ:
      DEBUGDISP (printf("->API_FP_ESC_TO_PROP_DATA_REQ: %x\n", 
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength));
      SwSendIwuToIwuReq (SwMapHandsetToEI (((ApiFpIwuDataReqType*) MailPtr)->bConnectionEI),
        1,
        ((ApiFpIwuDataReqType*) MailPtr)->wEmc,
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength,
        ((ApiFpIwuDataReqType*) MailPtr)->bData);
      break;

    case API_FP_CC_DATA_REQ:
      DEBUGDISP (printf("->API_FP_CC_DATA_REQ: %x\n", 
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength));
      SwSendIwuToIwuReq (SwMapHandsetToEI (((ApiFpIwuDataReqType*) MailPtr)->bConnectionEI),
        0,
        ((ApiFpIwuDataReqType*) MailPtr)->wEmc,
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength,
        ((ApiFpIwuDataReqType*) MailPtr)->bData);
      break;

    case API_FP_FACILITY_REQ:
      DEBUGDISP (printf("->API_FP_FACILITY_REQ: %x\n", 
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength));
      SwSendIwuToIwuReq (((ApiFpIwuDataReqType*) MailPtr)->bConnectionEI,
        2,
        ((ApiFpIwuDataReqType*) MailPtr)->wEmc,
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength,
        ((ApiFpIwuDataReqType*) MailPtr)->bData);
      break;

    case API_FP_IWU_DATA_REQ:
      DEBUGDISP (printf("->API_FP_IWU_DATA_REQ: %x\n", 
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength));
      SwSendIwuToIwuReq (SwMapHandsetToEI (((ApiFpIwuDataReqType*) MailPtr)->bConnectionEI),
        3,
        ((ApiFpIwuDataReqType*) MailPtr)->wEmc,
        ((ApiFpIwuDataReqType*) MailPtr)->bDataLength,
        ((ApiFpIwuDataReqType*) MailPtr)->bData);
      break;

    case FP_SW_FACILITY_ind:
      {
        uint16 MailLength;
        ApiFpFacilityIndType *HostMail;

        MailLength = sizeof (ApiFpFacilityIndType) - 1 +
          ((FpSwFacilityIndType *)MailPtr)->Length;
        if ((HostMail = (ApiFpFacilityIndType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_FACILITY_IND;
          HostMail->HandsetNo = (((FpSwFacilityIndType *)MailPtr)->HandsetNo);
          HostMail->Length = ((FpSwFacilityIndType *)MailPtr)->Length;
          HostMail->Emc = ((FpSwFacilityIndType *)MailPtr)->Emc;
          memcpy (HostMail->Data,
            ((FpSwFacilityIndType *)MailPtr)->Data,
            ((FpSwFacilityIndType *)MailPtr)->Length);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;

    case FP_SW_CC_INFO_ind:
    case FP_SW_IWU_INFO_ind:
      {
        uint16 MailLength;
        ApiFpIwuDataIndType *HostMail;

        MailLength = sizeof (ApiFpIwuDataIndType) - 1 +
          ((FpSwIwuToIwuIndType *)MailPtr)->Length;
        if ((HostMail = (ApiFpIwuDataIndType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_DATA_IND;
          HostMail->bConnectionEI = ApiFpEI2ConnectionEI (((FpSwIwuToIwuIndType *)MailPtr)->ei);
          HostMail->bDataLength = ((FpSwIwuToIwuIndType *)MailPtr)->Length;
          HostMail->wEmc = ((FpSwIwuToIwuIndType *)MailPtr)->Emc;
          memcpy (HostMail->bData,
            ((FpSwIwuToIwuIndType *)MailPtr)->IwuData,
            ((FpSwIwuToIwuIndType *)MailPtr)->Length);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;

    case API_FP_DELETE_SUBS_REQ:
      if ((((ApiFpDeleteSubsReqType*) MailPtr)->bBaseNo >= 1) &&
          (((ApiFpDeleteSubsReqType*) MailPtr)->bBaseNo <= 6)) {
        SendMailP2(FP_MM_TASK, FP_MNMM_FT_TERM_ACC_RIGHTS_REQ, 
            ((ApiFpDeleteSubsReqType*) MailPtr)->bBaseNo,       /* entspr. bMmei */
            ((ApiFpDeleteSubsReqType*) MailPtr)->bBaseNo-1);    /* entspr. bEnrollIndex */
      }
      break;

    case RFPI_REQ_TRIGGER_TIMOUT :
      SendMailP0(FP_CCF_TASK, RFPI_REQ);
      StartTimer (RFPI_REQ_TIMER, 2 * T1_SEC); //2 Sekunden
      break;

    case RFPI_CFM :
      StopTimer(RFPI_REQ_TIMER);
      if (memcmp (((ApiFpRfpiCnfType*) MailPtr)->Rfpi, "\xff\xff\xff\xff\xff", 5)) {
        unsigned char OldRfpi[5];

        EepromRead((uint16) EEPROM_RFPI, 5, OldRfpi);
        if (memcmp (((ApiFpRfpiCnfType*) MailPtr)->Rfpi, OldRfpi, 5)) {
          ApiFpSysInfoIndType *HostMail;

          MailLength = sizeof (ApiFpSysInfoIndType);
          if ((HostMail = (ApiFpSysInfoIndType *)Alloc (MailLength))) {
            HostMail->PrimitiveIdentifier = API_FP_SYS_INFO_IND;
            HostMail->bDectStatus = bDectStatus;
            memcpy (HostMail->Rfpi, ((ApiFpRfpiCnfType*) MailPtr)->Rfpi, 5);
            DUMP_BUF( "RFPI_CFM, RFPI is ", ((ApiFpRfpiCnfType*) MailPtr)->Rfpi, 5 );
            DspSendMailToHost ((uint8 *)HostMail, MailLength);
          }
        }
      } else {
        DEB_WARN ("!!! NO DECT RFPI SET !!! (please do DECT config of board, first)\n");
      }
      EepromWrite((uint16) EEPROM_RFPI, 5, ((ApiFpRfpiCnfType*) MailPtr)->Rfpi);
      break;
    
    case RFPI_IND :
        if ( !( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiOperationFlags & RFPI_OPERATION_IND_FLAG_SEARCH))
            DEB_ERR( "RFPI_IND, RFPI type %d, oFlags %x, inst %d, rfpi %*B, ver %*B, rFlags %x\n", 
                     ( ( ApiFpRfpiIndType *)MailPtr)->rfpiType, 
                     ( ( ApiFpRfpiIndType *)MailPtr)->rfpiOperationFlags, 
                     ( ( ApiFpRfpiIndType *)MailPtr)->rfpiInstance, 
                     5, ( ( ApiFpRfpiIndType *)MailPtr)->rfpi,
                     4, ( ( ApiFpRfpiIndType *)MailPtr)->rfpiVersion,
                     ( ( ApiFpRfpiIndType *)MailPtr)->rfpiFlags); 
      
        switch ( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiType)
        {
            case RFPI_TYPE_ANALYZED_OR_REPEATED_FIXED_PART :
                if ( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiOperationFlags & RFPI_OPERATION_IND_FLAG_PROPAGATE)
                    mmfp_LockRepeatedFixedPart( ( ( ApiFpRfpiIndType*) MailPtr)->rfpi, 0);

                if ( ( lastMacStartStop == 2) || ( lastMacStartStop == 3))
                {
                    if ( led_event_action)
                    {
                        if ( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiOperationFlags & RFPI_OPERATION_IND_FLAG_SEARCH)
                            ( *led_event_action)( LED_EVENT_VERSION, event_dect_stick_and_surf_start, 1);
                        else
                            ( *led_event_action)( LED_EVENT_VERSION, event_dect_stick_and_surf_done, 1);
                    }
                }      
                break;

            case RFPI_TYPE_REPEATER :
                if ( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiInstance < 6)
                    mmfp_LockRepeater( ( ( ApiFpRfpiIndType*) MailPtr)->rfpiInstance + 1, 
                                       ( ( ApiFpRfpiIndType*) MailPtr)->rfpi,
                                       ( uint32)( ( ApiFpRfpiIndType *)MailPtr)->rfpiVersion[0]
                                     | ( ( uint32)( ( ApiFpRfpiIndType *)MailPtr)->rfpiVersion[1] << 8)
                                     | ( ( uint32)( ( ApiFpRfpiIndType *)MailPtr)->rfpiVersion[2] << 16)
                                     | ( ( uint32)( ( ApiFpRfpiIndType *)MailPtr)->rfpiVersion[3] << 24),
                                       REPEATER_FLAGS_LONG_SLOTS_SUPPORTED);
                break;
        }
        break;

    case STUB_FP_CAP_IND :
      memcpy(&bFixedPartCap[3], ((ApiFpStubCapIndType*) MailPtr)->Cap, 2);

// bFixedPartCap[3] &= ~0x04;

      if (MailLength > (sizeof (PrimitiveType) + sizeof (((ApiFpStubCapIndType *)MailPtr)->Cap))) {
        ApiFpSysInfoIndType *HostMail;

        if (bDectStatus != ((ApiFpStubCapIndType*) MailPtr)->DectStatus) {
          bDectStatus = ((ApiFpStubCapIndType*) MailPtr)->DectStatus;
          MailLength = sizeof (ApiFpSysInfoIndType);
          if ((HostMail = (ApiFpSysInfoIndType *)Alloc (MailLength))) {
            HostMail->PrimitiveIdentifier = API_FP_SYS_INFO_IND;
            HostMail->bDectStatus = bDectStatus;
            EepromRead((uint16) EEPROM_RFPI, 5, HostMail->Rfpi);
            DUMP_BUF( "CAP_IND, RFPI is: ", HostMail->Rfpi, 5 );
            DspSendMailToHost ((uint8 *)HostMail, MailLength);
          }
        }
      }
      break;
    
    case UI_ENROLLMENT_TIMEOUT :
        SendMailP0( FP_CCF_TASK, FP_MAC_CLEAR_ENROLL_BIT); // disable AccessRights
        break;

    case API_FP_INVOKE_ACCESS_RIGHTS_REQ:  
        if (((ApiFpInvokeAccessRightsReqType *)MailPtr)->wTimeout) {
          FpMacGeneralDataType *Mail;

          if ((Mail = (FpMacGeneralDataType *)AllocateMailPacket (FP_CCF_TASK, 
              MailLength - 2 + 3))) {
            Mail->PrimitiveIdentifier = FP_MAC_SET_ENROLL_BIT;
            Mail->bData[0] = IE_NETW_PARAM;
            Mail->bData[1] = MailLength - sizeof (PrimitiveType) - 2 + 1;   /* +1: DeviceName */
            Mail->bData[2] = 0x10;  /* Device Name */
            memcpy (&Mail->bData[3], ((ApiFpInvokeAccessRightsReqType *)MailPtr)->BaseName,
                MailLength - sizeof (PrimitiveType) - 2);
            DeliverMail ((uint8 *)Mail);
          }
        } else {
          StopTimer(UI_ENROLLMENT_TIMER);
          SendMailP0( FP_CCF_TASK, FP_MAC_CLEAR_ENROLL_BIT); // disable AccessRights
        }
        break;

    case API_FP_LOCKED_REQ:
      mmfp_SendAllLockedHandsets();
      break;

    case API_FP_UNLOCKED_REQ:
      mmfp_SendHandsetUnlockedInd( ( ( ApiFpUnlockedReqType *)MailPtr)->bHandsetNo);
      break;

    case API_FP_ULE_MODE:
      bUleMode = ((ApiFpUleModeType *)MailPtr)->UleMode;
      break;

    case API_FP_ULE_LOCKED_REQ:
      mmfp_SendAllLockedUles ();
      break;

    case API_FP_ULE_UNLOCKED_REQ:
      mmfp_UnlockUle (((ApiFpUleUnlockedReqType *)MailPtr)->Number);
      break;

    case API_FP_ULE_DATA_REQ:
      /* to do */
      break;

    case API_FP_REPEATER_LOCKED_REQ:
      mmfp_SendAllLockedRepeater();
      break;

    case API_FP_REPEATER_UNLOCKED_REQ:
      mmfp_UnlockRepeater( ( ( ApiFpRepeaterUnlockedReqType *)MailPtr)->repeaterNumber);
      break;

    case API_FP_REPEATED_FIXED_PART_LOCKED_REQ :
      mmfp_LockRepeatedFixedPart( 0, 1);
      break;
    
    case API_FP_REPEATED_FIXED_PART_UNLOCKED_REQ:
      mmfp_UnlockRepeatedFixedPart( ( ( ApiFpRepeatedFixedPartUnlockedReqType *)MailPtr)->rfpi);
      break;

    case FP_SW_LOCATE_ind:
      {
        ApiFpLocateIndType *HostMail;
        unsigned int EscToPropLength = 
            ((FpMnmmLocateIndType *)MailPtr)->bEscToPropDataArr[1] + 2;

        MailLength = sizeof (ApiFpLocateIndType) - 1 + EscToPropLength + 2 + 1;
        if ((HostMail = (ApiFpLocateIndType *) Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_LOCATE_IND;
          HostMail->bLocalNo = ((FpMnmmLocateIndType *)MailPtr)->bLocalNo;
          HostMail->codec_list_capabilities = 
              ((FpMnmmLocateIndType *)MailPtr)->codec_list_capabilities;
          memcpy (HostMail->bEscToPropDataArr,
              ((FpMnmmLocateIndType *)MailPtr)->bEscToPropDataArr, EscToPropLength);
          HostMail->bEscToPropDataArr[EscToPropLength] = 
              ((FpMnmmLocateIndType *)MailPtr)->TerminalCap.max_row;
          HostMail->bEscToPropDataArr[EscToPropLength+1] = 
              ((FpMnmmLocateIndType *)MailPtr)->TerminalCap.max_col;
          HostMail->bEscToPropDataArr[EscToPropLength+2] = 
              ((FpMnmmLocateIndType *)MailPtr)->TerminalCapAdditionalOptions;
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;

    case API_FP_SETUP_ADVANCED_REQ:
      /* host signals incoming call (with clip) */
      {
        if (!SwGetPcmCallerId ()) {
          uint16 MailLength;
          ApiFpRejectIndType *HostMail;

          MailLength = sizeof (ApiFpRejectIndType);
          if ((HostMail = (ApiFpRejectIndType *)Alloc (MailLength))) {
            HostMail->PrimitiveIdentifier = API_FP_REJECT_IND;
            HostMail->bConnectionEI =
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bConnectionEI;
            DspSendMailToHost ((uint8 *)HostMail, MailLength);
          }
        } else if (SwIdentifyCcLinkFromEi (((ApiFpSetupAdvancedReqType *)MailPtr)->bConnectionEI)) {
          uint16 MailLength;
          ApiFpRejectIndType *HostMail;

          /* es haengt bereits ein altes SETUP: Abbauen, da Parameter unterschiedlich */
          /* sein koennten */
          SendMailP2 (SW_TASKID_BSSW, FP_SW_REJECT_req,
            ((ApiFpRejectReqType*) MailPtr)->bConnectionEI,
            RR_USER_DETACHED);
          DEB_WARN ("FpUI->API_FP_SETUP_ADVANCE_REQ, conn for hnd: 0x%x already pending, reject\n", 
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bConnectionEI);
          MailLength = sizeof (ApiFpRejectIndType);
          if ((HostMail = (ApiFpRejectIndType *)Alloc (MailLength))) {
            HostMail->PrimitiveIdentifier = API_FP_REJECT_IND;
            HostMail->bConnectionEI = ((ApiFpSetupAdvancedReqType *)MailPtr)->bConnectionEI;
            DspSendMailToHost ((uint8 *)HostMail, MailLength);
          }
        } else {
          FpSwSetupReqType *Mail;
          
          if ((Mail = (FpSwSetupReqType *)AllocateMailPacket (BASECTRL_TASK,
              sizeof (FpSwSetupReqType) + ((ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength +
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength +
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength))) {
            Mail->Primitive= FP_SW_SETUP_req;
            Mail->ei = ((ApiFpSetupAdvancedReqType *)MailPtr)->bConnectionEI;
            Mail->DstCallerId = ((ApiFpSetupAdvancedReqType *)MailPtr)->bCallerDst;
            Mail->SrcCallerId = SW_CALLER_ID_UI;
            Mail->Signal = ((ApiFpSetupAdvancedReqType *)MailPtr)->bSignal;
            Mail->CallType = ((ApiFpSetupAdvancedReqType *)MailPtr)->bCallClass;
            Mail->IwuLength =
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength;
            Mail->MultikeypadLength =
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength;
            Mail->ClipLength =
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength;
#ifdef CATIQ
            DEB_INFO( "FpUI->API_FP_SETUP_ADVANCE_REQ: MailLength:%d ExpectedLength:%d\n", 
                      MailLength, 
                      ( sizeof( ApiFpSetupAdvancedReqType) - 1) 
                    + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                    + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                    + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength
                    + sizeof( ApiFpCodecListSubType));
            if ( ( MailLength >= ( ( sizeof( ApiFpSetupAdvancedReqType) - 1) 
                                 + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                                 + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                                 + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength
                                 + sizeof( ApiFpCodecListSubType)))
              && ( ( ( ApiFpCodecListSubType *)&( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuData[ ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                                                                                                    + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                                                                                                    + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength])->length >= ( sizeof( ApiFpCodecListSubType) - 1))) {
                Mail->codec_list_capabilities = ( ( ApiFpCodecListSubType *)&( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuData[ ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                                                                                                                               + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                                                                                                                               + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength])->codec_list; 
            } else {
                Mail->codec_list_capabilities = 0;
            }
            if( MailLength >= (sizeof( ApiFpSetupAdvancedReqType) - 1
                              + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                              + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                              + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength
                              + ( ( ApiFpCodecListSubType *)&( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuData[ ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bIwuLength
                                      + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bMultikeypadLength
                                      + ( ( ApiFpSetupAdvancedReqType *)MailPtr)->bClipLength])->length
                              + sizeof( ApiFpCodecListSubType) - 1
                              + sizeof(ApiFpCallInfoType)))
            {
                uint8 *pos = MailPtr + sizeof(ApiFpSetupAdvancedReqType) - 1
                                     + ((ApiFpSetupAdvancedReqType*)MailPtr)->bIwuLength
                                     + ((ApiFpSetupAdvancedReqType*)MailPtr)->bMultikeypadLength
                                     + ((ApiFpSetupAdvancedReqType*)MailPtr)->bClipLength
                                     + ((ApiFpCodecListSubType*)&((ApiFpSetupAdvancedReqType*)MailPtr)->bIwuData[((ApiFpSetupAdvancedReqType*)MailPtr)->bIwuLength
                                                                                                                +((ApiFpSetupAdvancedReqType*)MailPtr)->bMultikeypadLength
                                                                                                                +((ApiFpSetupAdvancedReqType*)MailPtr)->bClipLength])->length
                                     + sizeof( ApiFpCodecListSubType) - 1;
                Mail->callId = *(pos++);
                Mail->lineId = *(pos++);
                Mail->delayType = *(pos++);
                Mail->callState = *(pos);
                DEB_INFO( "API_FP_SETUP_ADVANCED_REQ: Get call info %d %d %d %d\n", 
                    Mail->callId, Mail->lineId, Mail->delayType, Mail->callState);
            }
            else
            {
                Mail->callId = 0xFF;
                Mail->lineId = 0xFF;
                Mail->delayType = 0xFF;
                Mail->callState = 0xFF;
            }
#ifdef TEST
            Mail->codec_list_capabilities = ( unsigned char ) ( CODEC_ID_AVM_722 | ( CODEC_ID_AVM_726 << 2 ) | ( 2 << 6 ));
#endif
            TRC_CATIQ( "API_FP_SETUP_ADVANCED_REQ: codec_list = 0x%02x\n", Mail->codec_list_capabilities );
#endif
            memcpy (Mail->Data,
              ((ApiFpSetupAdvancedReqType *)MailPtr)->bIwuData,
              Mail->IwuLength + Mail->MultikeypadLength + Mail->ClipLength);
            DeliverMail ((uint8 *)Mail);
#ifdef CONFIG_AVM_POWERMETER
            if (power_conn_cnt < MAX_PROTOCOL_MAP_CONNECTIONS) {
              power_conn_cnt++;
              update_power_meter();
            }
#endif
          }
        }
      }
      break;

    case FP_SW_SETUP_ind:
      {
        uint16                    MailLength;
        ApiFpSetupAdvancedIndType *HostMail;
#ifdef CATIQ
        ApiFpCodecListSubType     *codec_list_capabilities;
        uint8                     *pLineId;
#endif

#ifdef CONFIG_AVM_POWERMETER
        if (power_conn_cnt < MAX_PROTOCOL_MAP_CONNECTIONS) {
          power_conn_cnt++;
          update_power_meter();
        }
#endif
        MailLength = ( sizeof( ApiFpSetupAdvancedIndType) - 1)
                   + ( ( FpSwSetupIndType *)MailPtr)->IwuLength 
                   + ( ( FpSwSetupIndType *)MailPtr)->MultikeypadLength
                   + ( ( FpSwSetupIndType *)MailPtr)->ClipLength
#ifdef CATIQ
                   + sizeof( ApiFpCodecListSubType)
                   + 1 // LineID
#endif
                   ;
        if (( HostMail = ( ApiFpSetupAdvancedIndType *)Alloc( MailLength))) 
        {
            HostMail->PrimitiveIdentifier = API_FP_SETUP_ADVANCED_IND;
            HostMail->bConnectionEI       = ApiFpEI2ConnectionEI (((FpSwSetupIndType *)MailPtr)->ei);
            HostMail->bCallClass          = ( ( FpSwSetupIndType *)MailPtr)->CallType;
            HostMail->bFlags              = ( ( FpSwSetupIndType *)MailPtr)->Signal;
            HostMail->bIwuLength          = ( ( FpSwSetupIndType *)MailPtr)->IwuLength;
            HostMail->bMultikeypadLength  = ( ( FpSwSetupIndType *)MailPtr)->MultikeypadLength;
            HostMail->bClipLength         = ( ( FpSwSetupIndType *)MailPtr)->ClipLength;
            memcpy( HostMail->bIwuData,
                    ( ( FpSwSetupIndType *)MailPtr)->IwuData,
                    MailLength - sizeof( ApiFpSetupAdvancedIndType));
#ifdef CATIQ
            codec_list_capabilities = ( ApiFpCodecListSubType * )( ( ( uint8 *)HostMail) 
                                    + ( sizeof( ApiFpSetupAdvancedIndType) - 1)
                                    + ( ( FpSwSetupIndType *)MailPtr)->IwuLength 
                                    + ( ( FpSwSetupIndType *)MailPtr)->MultikeypadLength 
                                    + ( ( FpSwSetupIndType *)MailPtr)->ClipLength);
            codec_list_capabilities->length     = sizeof( ApiFpCodecListSubType) - 1;
            codec_list_capabilities->codec_list = ( ( FpSwSetupIndType *)MailPtr)->codec_list_capabilities;
            TRC_CATIQ( "FP_SW_SETUP_ind: codec_list = 0x%02X\n", ( ( FpSwSetupIndType *)MailPtr)->codec_list_capabilities);
            pLineId = (uint8*)codec_list_capabilities + codec_list_capabilities->length + 1; 
            pLineId[0] = ( ( FpSwSetupIndType *)MailPtr)->lineId;
/*T*/
/* SET_CODEC( codec_list_capabilities->codec_list, 0, CODEC_ID_AVM_722) */
/* TRC_CATIQ( "FP_SW_SETUP_ind 2: codec_list = 0x%02X\n", codec_list_capabilities->codec_list); */
/*T*/
#endif
#ifndef CATIQ
            TRC_CATIQ( "FP_SW_SETUP_ind\n");
#endif
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
      }
      break;

    case TEST_CMD_req:
      {
          _TestCmdReqType *pMail;
        
          pMail = ( _TestCmdReqType *)AllocateMailPacket( PROD_TEST_TASK, MailLength);

          switch ( ( ( _TestCmdReqType *)MailPtr)->Function) 
          {
              case TESTCMD_ENTER_NATIVE_TESTMODE :
                  if ( ( ( _TestCmdReqType *)MailPtr)->Parm[0])
                  {
                      uint8 NativeTestMode      = 0;
                      uint8 NativeTestCarrier   = 0;
       
                      DEB_INFO( "Native Testmode length %u, mode %x, carrier %u, addParams %x %x %x %x\n", 
                                MailLength,
                                ( ( _TestCmdReqType *)MailPtr)->Parm[0], 
                                ( ( _TestCmdReqType *)MailPtr)->Parm[1],
                                ( ( _TestCmdReqType *)MailPtr)->Parm[2],
                                ( ( _TestCmdReqType *)MailPtr)->Parm[3],
                                ( ( _TestCmdReqType *)MailPtr)->Parm[4],
                                ( ( _TestCmdReqType *)MailPtr)->Parm[5]);

                      // store native testmode permanentely
                      NativeTestMode    = ( ( _TestCmdReqType *)MailPtr)->Parm[0];
                      NativeTestCarrier = ( ( _TestCmdReqType *)MailPtr)->Parm[1];
                      EepromWrite( EEPROM_NATIVE_TEST_MODE, 1, &NativeTestMode);
                      EepromWrite( EEPROM_NATIVE_TEST_CARRIER, 1, &NativeTestCarrier);
                      
                      if ( MailLength >= 7)
                      {
                          uint8 NativeTestAddParam0 = 0;
                          uint8 NativeTestAddParam1 = 0;
                          uint8 NativeTestAddParam2 = 0x7F;
                          uint8 NativeTestAddParam3 = 0;

                          NativeTestAddParam0 = ( ( _TestCmdReqType *)MailPtr)->Parm[2];
                          NativeTestAddParam1 = ( ( _TestCmdReqType *)MailPtr)->Parm[3];
                          EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_0, 1, &NativeTestAddParam0);
                          EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_1, 1, &NativeTestAddParam1);
                          
                          if ( MailLength >= 9)
                          {

                              NativeTestAddParam2 = ( ( _TestCmdReqType *)MailPtr)->Parm[4];
                              NativeTestAddParam3 = ( ( _TestCmdReqType *)MailPtr)->Parm[5];
                          }
                          EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_2, 1, &NativeTestAddParam2);
                          EepromWrite( EEPROM_NATIVE_TEST_ADD_PARAM_3, 1, &NativeTestAddParam3);
                      }
                  }
                  break;
          }

          memcpy( pMail, MailPtr, MailLength);
          DeliverMail( ( uint8 *)pMail);
      }
      break;

    case TEST_CMD_cfm:
      {
        MailQueueType* MailHdr;
        uint8 *HostMail;

        MailHdr = (MailQueueType*) (((uint8 *)MailPtr) - sizeof(MailQueueType));
        if ((HostMail = (uint8 *)Alloc (MailHdr->w16MailLength))) {
          memcpy (HostMail, MailPtr, MailHdr->w16MailLength);
//          DEB_INFO ("TEST_CMD_cfm: %*B\n", MailHdr->w16MailLength, HostMail);
          DspSendMailToHost((uint8 *)HostMail, MailHdr->w16MailLength);
        }
      }
      break;

    case API_FP_SETUP_ACK_REQ :
      { /* host acks data connection */
        FpSwSetupAckType *pMail;

        pMail = ( FpSwSetupAckType *)AllocateMailPacket( SW_TASKID_BSSW, ( sizeof( FpSwSetupAckType) - 1) + ( ( ApiFpSetupAckReqType*)MailPtr)->bIwuLength);
        pMail->Primitive = FP_SW_SETUP_ACK_req; 
        pMail->ei        = SwMapHandsetToEI( ( ( ApiFpSetupAckReqType*)MailPtr)->bConnectionEI);
#ifdef CATIQ
        DEB_INFO( "FpUI->API_FP_SETUP_ACK_REQ: MailLength:%d ExpectedLength:%d\n", 
                  MailLength, 
                  ( sizeof( ApiFpSetupAckReqType) - 1) 
                + ( ( ApiFpSetupAckReqType *)MailPtr)->bIwuLength
                + sizeof( ApiFpCodecListSubType));
        if ((MailLength >= ((sizeof(ApiFpSetupAckReqType) - 1) + ((ApiFpSetupAckReqType *)MailPtr)->bIwuLength + sizeof(ApiFpCodecListSubType)))
          && (((ApiFpCodecListSubType*)&((ApiFpSetupAckReqType*)MailPtr)->bIwuData[((ApiFpSetupAckReqType*)MailPtr)->bIwuLength])->length >= (sizeof(ApiFpCodecListSubType) - 1)))
        {
            pMail->codec_in_use = ( ( ApiFpCodecListSubType *)&( ( ApiFpSetupAckReqType *)MailPtr)->bIwuData[ ( ( ApiFpSetupAckReqType *)MailPtr)->bIwuLength])->codec_list; 
        }
        else
        {
            pMail->codec_in_use = 0;
        }
        if(MailLength >= ((sizeof(ApiFpSetupAckReqType) - 1) 
                        + ((ApiFpSetupAckReqType *)MailPtr)->bIwuLength 
                        + sizeof(ApiFpCodecListSubType) - 1
                        + ((ApiFpCodecListSubType*)&((ApiFpSetupAckReqType*)MailPtr)->bIwuData[((ApiFpSetupAckReqType*)MailPtr)->bIwuLength])->length
                        + sizeof(ApiFpCallInfoType)))
        {
            uint8 *pos = MailPtr 
                        + sizeof(ApiFpSetupAckReqType) - 1
                        + ((ApiFpSetupAckReqType *)MailPtr)->bIwuLength
                        + sizeof(ApiFpCodecListSubType) - 1
                        + ((ApiFpCodecListSubType*)&((ApiFpSetupAckReqType*)MailPtr)->bIwuData[((ApiFpSetupAckReqType*)MailPtr)->bIwuLength])->length;
            pMail->callId = *(pos++);
            pMail->lineId = *(pos++);
            pMail->delayType = *(pos++);
            pMail->callState = *(pos);
        }
        else
        {
            pMail->callId = 0xFF;
            pMail->lineId = 0xFF;
            pMail->delayType = 0xFF;
            pMail->callState = 0xFF;
        }

        TRC_CATIQ( "API_FP_SETUP_ACK_REQ: codec_list = 0x%02x\n", pMail->codec_in_use);
#endif

        pMail->IwuLength = ( ( ApiFpSetupAckReqType*)MailPtr)->bIwuLength;
        memcpy( pMail->IwuData, 
                ( ( ApiFpSetupAckReqType *)MailPtr)->bIwuData,
                ( ( ApiFpSetupAckReqType *)MailPtr)->bIwuLength);
        DeliverMail( ( uint8 *)pMail);
      }
      break;

    case FP_SW_SETUP_ACK_ind:
      { /* from PCM: handset accepts setup */
        uint16 MailLength;
        ApiFpSetupAckIndType *HostMail;

        MailLength = sizeof (ApiFpSetupAckIndType);
        if ((HostMail = (ApiFpSetupAckIndType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_SETUP_ACK_IND;
          HostMail->bConnectionEI = ApiFpEI2ConnectionEI (((FpSwSetupAckType *)MailPtr)->ei);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;

    case API_FP_CALL_PROC_REQ:
#ifdef CATIQ
      { /* host alerts */
        FpSwCallProcType *pMail;

        pMail = ( FpSwCallProcType *)AllocateMailPacket( SW_TASKID_BSSW, sizeof( FpSwCallProcType));
        pMail->Primitive = FP_SW_CALL_PROC_req; 
        pMail->ei        = SwMapHandsetToEI( ( ( ApiFpCallProcReqType*)MailPtr)->bConnectionEI);
        DEB_INFO( "FpUI->API_FP_CALL_PROC_REQ: MailLength:%d ExpectedLength:%d\n", 
                  MailLength, 
                  sizeof( ApiFpCallProcReqType) 
                + sizeof( ApiFpCodecListSubType));
        if ( ( MailLength >= ( sizeof( ApiFpCallProcReqType) + sizeof( ApiFpCodecListSubType)))
          && ( ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpCallProcReqType)))->length >= ( sizeof( ApiFpCodecListSubType) - 1)))
            pMail->codec_in_use = ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpCallProcReqType)))->codec_list; 
        else
            pMail->codec_in_use = 0;
        
        if(MailLength >= (sizeof(ApiFpCallProcReqType)
                         + sizeof(ApiFpCodecListSubType) - 1
                         + ((ApiFpCodecListSubType*)((((uint8 *)MailPtr)) + sizeof(ApiFpCallProcReqType)))->length
                         + sizeof(ApiFpCallInfoType)))
        {
            uint8 *pos = MailPtr 
                         + sizeof(ApiFpCallProcReqType) 
                         + sizeof(ApiFpCodecListSubType) - 1
                         + ((ApiFpCodecListSubType*)((((uint8 *)MailPtr)) + sizeof(ApiFpCallProcReqType)))->length;
            pMail->callId = *(pos++);
            pMail->lineId = *(pos++);
            pMail->delayType = *(pos++);
            pMail->callState = *(pos);
        }
        else
        {
            pMail->callId = 0xFF;
            pMail->lineId = 0xFF;
            pMail->delayType = 0xFF;
            pMail->callState = 0xFF;
        }

        TRC_CATIQ( "API_FP_CALL_PROC_REQ: codec_list = 0x%02x\n", pMail->codec_in_use);

        DeliverMail( ( uint8 *)pMail);
      }
#else
      SendMailP1( SW_TASKID_BSSW, 
                  FP_SW_CALL_PROC_req,
                  SwMapHandsetToEI( ( ( ApiFpCallProcReqType *)MailPtr)->bConnectionEI));
#endif
      break;

    case API_FP_ALERT_REQ:
#ifdef CATIQ
      { /* host alerts */
        FpSwAlertType *pMail;

        pMail = ( FpSwAlertType *)AllocateMailPacket( SW_TASKID_BSSW, sizeof( FpSwAlertType));
        pMail->Primitive = FP_SW_ALERT_req; 
        pMail->ei        = SwMapHandsetToEI( ( ( ApiFpAlertReqType*)MailPtr)->bConnectionEI);
        DEB_INFO( "FpUI->API_FP_ALERT_REQ: MailLength:%d ExpectedLength:%d\n", 
                  MailLength, 
                  sizeof( ApiFpAlertReqType) 
                + sizeof( ApiFpCodecListSubType));
        if ( ( MailLength >= ( sizeof( ApiFpAlertReqType) + sizeof( ApiFpCodecListSubType)))
          && ( ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpAlertReqType)))->length >= ( sizeof( ApiFpCodecListSubType) - 1)))
            pMail->codec_in_use = ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + sizeof( ApiFpAlertReqType)))->codec_list; 
        else
            pMail->codec_in_use = 0;

        TRC_CATIQ( "API_FP_ALERT_REQ: codec_list = 0x%02x\n", pMail->codec_in_use);

        DeliverMail( ( uint8 *)pMail);
      }
#endif
#ifndef CATIQ
      SendMailP1( SW_TASKID_BSSW, 
                  FP_SW_ALERT_req,
                  SwMapHandsetToEI( ( ( ApiFpAlertReqType *)MailPtr)->bConnectionEI));
#endif
      break;

    case FP_SW_ALERT_ind:
      { /* from PCM: handset is alerting */
        uint16                MailLength;
        ApiFpCallProcIndType  *HostMail;
#ifdef CATIQ
        ApiFpCodecListSubType *codec_in_use;

        MailLength = sizeof ( ApiFpCallProcIndType) + sizeof( ApiFpCodecListSubType);
        if (( HostMail = ( ApiFpCallProcIndType *)Alloc( MailLength)))
        {
            HostMail->PrimitiveIdentifier = API_FP_CALL_PROC_IND;
            HostMail->bConnectionEI       = ApiFpEI2ConnectionEI( ( ( FpSwAlertType *)MailPtr)->ei);
            codec_in_use = ( ApiFpCodecListSubType * )((( uint8 *)HostMail) + sizeof( ApiFpCallProcIndType));
            codec_in_use->length     = sizeof( ApiFpCodecListSubType) - 1;
            codec_in_use->codec_list = ( ( FpSwAlertType *)MailPtr)->codec_in_use;
            TRC_CATIQ( "ei:%d bConnEI:%d FP_SW_ALERT_ind: codec_list = 0x%02X\n", 
                       ( ( FpSwAlertType *)MailPtr)->ei, 
                       HostMail->bConnectionEI, 
                       ( ( FpSwAlertType *)MailPtr)->codec_in_use);
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
#endif
#ifndef CATIQ
        MailLength = sizeof ( ApiFpCallProcIndType);
        if ( HostMail = ( ApiFpCallProcIndType *)Alloc( MailLength))
        {
            HostMail->PrimitiveIdentifier = API_FP_CALL_PROC_IND;
            HostMail->bConnectionEI       = ApiFpEI2ConnectionEI( ( ( FpSwAlertType *)MailPtr)->ei);
            TRC_CATIQ( "ei:%d bConnEI:%d FP_SW_ALERT_ind\n", ( ( FpSwAlertType *)MailPtr)->ei, HostMail->bConnectionEI);
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
#endif
      }
      break;

    case API_FP_CONNECT_REQ:
      /* host accepts outgoing call */
      {
        FpSwConnectType *pMail;

        pMail = ( FpSwConnectType *)AllocateMailPacket( SW_TASKID_BSSW, ( sizeof( FpSwConnectType) - 1) + ( ( ApiFpConnectReqType*)MailPtr)->bLength);
        pMail->Primitive = FP_SW_CONNECT_req; 
        pMail->ei        = SwMapHandsetToEI( ( ( ApiFpConnectReqType*)MailPtr)->bConnectionEI);
        pMail->flags     = ( ( ApiFpConnectReqType*)MailPtr)->bFlags;
        pMail->Length    = ( ( ApiFpConnectReqType*)MailPtr)->bLength;
        memcpy( pMail->Data, 
                ( ( ApiFpConnectReqType *)MailPtr)->bData,
                ( ( ApiFpConnectReqType *)MailPtr)->bLength);

        DEB_INFO( "FpUI->API_FP_CONNECT_REQ: MailLength:%d ExpectedLength:%d\n", 
                  MailLength, 
                  ( sizeof( ApiFpConnectReqType) - 1)
                + ( ( ApiFpConnectReqType*)MailPtr)->bLength
                + sizeof( ApiFpCodecListSubType));
        if ( ( MailLength >= ( ( sizeof( ApiFpConnectReqType) - 1) + ( ( ApiFpConnectReqType*)MailPtr)->bLength + sizeof( ApiFpCodecListSubType)))
          && ( ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + ( sizeof( ApiFpConnectReqType) - 1) + ( ( ApiFpConnectReqType*)MailPtr)->bLength))->length >= ( sizeof( ApiFpCodecListSubType) - 1)))
            pMail->codec_in_use = ( ( ApiFpCodecListSubType *)( ( ( ( uint8 *)MailPtr)) + ( sizeof( ApiFpConnectReqType) - 1) + ( ( ApiFpConnectReqType*)MailPtr)->bLength))->codec_list; 
        else
            pMail->codec_in_use = 0;

        if(MailLength >= (sizeof(ApiFpConnectReqType) - 1 
                           + ((ApiFpConnectReqType*)MailPtr)->bLength 
                           + sizeof(ApiFpCodecListSubType) - 1
                           + ((ApiFpCodecListSubType*)((((uint8 *)MailPtr)) + (sizeof(ApiFpConnectReqType) - 1) + ((ApiFpConnectReqType*)MailPtr)->bLength))->length
                           + sizeof(ApiFpCallInfoType)))
        {
            uint8 *pos = MailPtr 
                         + sizeof(ApiFpConnectReqType) - 1
                         + ((ApiFpConnectReqType*)MailPtr)->bLength 
                         + sizeof(ApiFpCodecListSubType) - 1
                         + ((ApiFpCodecListSubType*)((((uint8 *)MailPtr)) + (sizeof(ApiFpConnectReqType) - 1) + ((ApiFpConnectReqType*)MailPtr)->bLength))->length;
            pMail->callId = *(pos++);
            pMail->lineId = *(pos++);
            pMail->delayType = *(pos++);
            pMail->callState = *(pos);
        }
        else
        {
            pMail->callId = 0xFF;
            pMail->lineId = 0xFF;
            pMail->delayType = 0xFF;
            pMail->callState = 0xFF;
        }

        TRC_CATIQ( "API_FP_CONNECT_REQ: codec_list = 0x%02x\n", pMail->codec_in_use);
        DeliverMail( ( uint8 *)pMail);
      }
      break;

    case FP_SW_CONNECT_ind:
      { /* from PCM: handset accepts setup */
        uint16                MailLength;
        ApiFpConnectIndType   *HostMail;
#ifdef CATIQ
        ApiFpCodecListSubType *codec_in_use;

        MailLength = sizeof( ApiFpConnectIndType) + sizeof( ApiFpCodecListSubType);
        if ( (HostMail = ( ApiFpConnectIndType *)Alloc( MailLength)))
        {
            HostMail->PrimitiveIdentifier = API_FP_CONNECT_IND;
            HostMail->bConnectionEI       = ApiFpEI2ConnectionEI( ( ( FpSwConnectType *)MailPtr)->ei);
            codec_in_use = ( ApiFpCodecListSubType * )((( uint8 *)HostMail) + sizeof( ApiFpConnectIndType));
            codec_in_use->length     = sizeof( ApiFpCodecListSubType) - 1;
            codec_in_use->codec_list = ( ( FpSwConnectType *)MailPtr)->codec_in_use;
            TRC_CATIQ( "ei:%d bConnEI:%d FP_SW_CONNECT_ind: codec_list = 0x%02X\n", 
                       ( ( FpSwConnectType *)MailPtr)->ei, 
                       HostMail->bConnectionEI, 
                       ( ( FpSwConnectType *)MailPtr)->codec_in_use);
/*T*/
// SET_CODEC( codec_in_use->codec_list, 0, CODEC_ID_AVM_726)
// TRC_CATIQ( "FP_SW_CONNECT_ind 2: codec_list = 0x%02X\n", codec_in_use->codec_list);
/*T*/
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
#endif
#ifndef CATIQ
        MailLength = sizeof( ApiFpConnectIndType);
        if ( (HostMail = ( ApiFpConnectIndType *)Alloc( MailLength)))
        {
            HostMail->PrimitiveIdentifier = API_FP_CONNECT_IND;
            HostMail->bConnectionEI       = ApiFpEI2ConnectionEI( ( ( FpSwConnectIndType *)MailPtr)->ei);
            DspSendMailToHost( ( uint8 *)HostMail, MailLength);
        }
#endif
      }
      break;

    case API_FP_ALERT_ON_REQ:
      /* from PCM: start ring handset */
      SendMailP2 (SW_TASKID_BSSW, FP_SW_SIGNAL_USER_req,
        SwMapHandsetToEI (((ApiFpAlertOnReqType*) MailPtr)->bConnectionEI),
        ALERTING_ON_CONTINUOUS);
      break;

    case API_FP_ALERT_OFF_REQ:
      /* from PCM: stop ring handset */
      SendMailP2 (SW_TASKID_BSSW, FP_SW_SIGNAL_USER_req,
        SwMapHandsetToEI (((ApiFpAlertOffReqType*) MailPtr)->bConnectionEI),
        ALERTING_OFF);
      break;

    case API_FP_SET_PCM_SLOT:
        {
#ifdef undef
            SwCallControlType *tmpCc;

            if ( ( tmpCc = SwIdentifyCcLinkFromEi( SwMapHandsetToEI( ( ( ApiFpSetPcmSlotType *)MailPtr)->bConnectionEI)))) 
            {
                if ( tmpCc->OtherCcPtr) 
                {
                    ApiFpSetPcmSlotType *hostMail;

                    // forward mail to PROTOCOLMAPTASK
                    hostMail = ( ApiFpSetPcmSlotType *)Alloc( MailLength);
                    if ( hostMail)
                    {
                        memcpy( hostMail, MailPtr, MailLength);
                        hostMail->bConnectionEI = tmpCc->OtherCcPtr->ei;
                        SendMail( PROTOCOLMAPTASK, MailLength, ( uint8 * ) hostMail);
                    }
                } 
#if !defined(NDEBUG)
                else 
                    DEB_WARN ("API_FP_SET_PCM_SLOT, cant find other ctx for SET_PCM_SLOT");
#endif
            } 
#if !defined(NDEBUG)
            else
                DEB_WARN ("API_FP_SET_PCM_SLOT, cant find ctx for SET_PCM_SLOT");
#endif
#else
          FpSwSetPcmSlotType *pMail;

          if ((pMail = (FpSwSetPcmSlotType *)AllocateMailPacket (SW_TASKID_BSSW, MailLength))) {
            memcpy (pMail, MailPtr, MailLength);
            pMail->Primitive = FP_SW_SET_PCM_SLOT_req; 
            pMail->ei = SwMapHandsetToEI (((ApiFpSetPcmSlotType*)MailPtr)->bConnectionEI);
            DeliverMail ((uint8 *)pMail);
          }
#endif
        }
        break;

    case FP_SW_CONNECT_cfm:
      { /* to PCM: ack for connect */
        uint16 MailLength;
        ApiFpConnectCfmType *HostMail;

        MailLength = sizeof (ApiFpConnectCfmType);
        if ((HostMail = (ApiFpConnectCfmType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_CONNECT_CFM;
          HostMail->bConnectionEI =
            ApiFpEI2ConnectionEI (((FpSwConnectCfmType *)MailPtr)->ei);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;

    case FP_SW_MULTIKEYPAD_ind:
      if (((FpSwMultiKeyPadIndType*) MailPtr)->InfoLength) {
        uint16 MailLength;
        ApiFpKeypadIndType *HostMail;
#ifdef undef
        static unsigned char DipCmd;
#endif

        MailLength = sizeof (ApiFpKeypadIndType) +
          ((FpSwMultiKeyPadIndType*) MailPtr)->InfoLength;
        if ((HostMail = (ApiFpKeypadIndType*) Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_KEYPAD_IND;
          HostMail->bConnectionEI =
            ApiFpEI2ConnectionEI (((FpSwMultiKeyPadIndType *)MailPtr)->ei);
          HostMail->bLength = ((FpSwMultiKeyPadIndType*) MailPtr)->InfoLength;
          memcpy (HostMail->bData,
            ((FpSwMultiKeyPadIndType*) MailPtr)->KeyPadInfo,
            ((FpSwMultiKeyPadIndType*) MailPtr)->InfoLength);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
#ifdef undef
        if (((FpSwMultiKeyPadIndType*) MailPtr)->KeyPadInfo[0] == '#') {
          DipCmd = 1;
        } else if (DipCmd) {
          DipCmd = 0;
#define DIP_TEST_CMD_OFFSET 6
          SendMailP1 (FP_CCF_TASK, FP_MAC_DIP_DEBUG_CMD,
            DIP_TEST_CMD_OFFSET + ((FpSwMultiKeyPadIndType*) MailPtr)->KeyPadInfo[0] - '0');
        }
#endif
      }
      break;

    case FP_SW_CC_CALL_INFO_ind: {
        uint16 MailLength;
        ApiFpCallInfoIndType *HostMail;

        MailLength = sizeof (ApiFpCallInfoIndType);
        if ((HostMail = (ApiFpCallInfoIndType*) Alloc (MailLength))) {
            HostMail->PrimitiveIdentifier = API_FP_CALL_INFO_IND;
            HostMail->bConnectionEI = ApiFpEI2ConnectionEI (((FpSwCallInfoIndType *)MailPtr)->ei);
            HostMail->callId = ((FpSwCallInfoIndType*) MailPtr)->CallId;
            HostMail->lineId = ((FpSwCallInfoIndType*) MailPtr)->LineId;
            DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
    }
    break;

#if defined(CATIQ)
    case FP_SW_CODEC_ind:
      TRC_CATIQ( "FP_SW_CODEC_ind: codec_list = 0x%02x\n", ((FpSwCodecIndType*) MailPtr)->codec_list );
      break;
#endif

    case API_FP_DATA_SEND_REQ:
      {
        FpSwDataSendReqType * NewMailPtr;

        NewMailPtr = (FpSwDataSendReqType*) Alloc (sizeof(FpSwDataSendReqType) +
            (((ApiFpDataSendReqType*)MailPtr)->bLength));

        if (NewMailPtr) {
          NewMailPtr->ei = SwMapHandsetToEI (((ApiFpDataSendReqType*) MailPtr)->bConnectionEI);
          NewMailPtr->Length = (((ApiFpDataSendReqType*) MailPtr)->bLength+1);
          memcpy (NewMailPtr->Data,
              ((ApiFpDataSendReqType*) MailPtr)->bData,
              ((ApiFpDataSendReqType*) MailPtr)->bLength);

          FpSwDataSendReq (NewMailPtr->ei, NewMailPtr->Length, NewMailPtr->Data);
          Free (NewMailPtr);
        }
      }
      break;

    case API_FP_DATA_MODE_CNTRL_REQ:
      DEB_TRC ("FpUi, DATA_MODE_CNTRL, Mode %u\n",
          ((ApiFpDataModeCntrlReqType*) MailPtr)->bMode);
      switch (((ApiFpDataModeCntrlReqType*) MailPtr)->bMode) {
        case DECT_DATA_MODE_FAST_UOTA_START:
          {
            uint8 HandsetNo = ((ApiFpDataModeCntrlReqType *) MailPtr)->bHandsetNo;
            uint8 PcmSlot = ((ApiFpDataModeCntrlReqType *) MailPtr)->bPcmSlot;

            if ((HandsetNo >= 1) && (HandsetNo <= 6) && (PcmSlot >= 1) && (PcmSlot <= 3)) {
              uint32 SlotMask = 1 << PcmSlot;
              ApiFpFastUotaDescType *FastUotaDesc;
             
              if ( ( FastUotaDesc = ApiFpFastUotaDesc[PcmSlot - 1])) {
                volatile ApiFpFastUotaListType *TxQueue = &FastUotaDesc->TxQueue;

                DEB_ERR ("FpUi, DATA_MODE_CNTRL_REQ, FAST_UOTA_START, Handset %u, PcmSlot %u, missing close, close now\n",
                    HandsetNo, PcmSlot);
                pcmlink_ul_closeslots (ApiFpFastUotaDesc[PcmSlot-1]->PcmlinkHandle);
                pcmlink_tasklet_control (pcmlink_tasklet_control_enter_critical);
                ApiFpFastUotaDesc[PcmSlot - 1] = NULL;
                pcmlink_tasklet_control (pcmlink_tasklet_control_leave_critical);
                ApiFpFastUotaFreeTxDataReq (TxQueue);
                Free (FastUotaDesc);
              }
              if ( ( FastUotaDesc = Alloc (sizeof (ApiFpFastUotaDescType)))) {
                ApiFpFastUotaDesc[PcmSlot - 1] = FastUotaDesc;

                memset (FastUotaDesc, 0, sizeof (ApiFpFastUotaDescType));
                FastUotaDesc->HandsetNo = HandsetNo;
                FastUotaDesc->PcmIndex = PcmSlot - 1;
                FastUotaRxTrigger = 1;
                FastUotaDesc->PcmlinkHandle = 
                    pcmlink_ul_openslots ((void *)SlotMask, &ApiFpFastUotaDesc[PcmSlot - 1], 
                    ApiFpFastUotaRxTxCb, 1);
#ifdef undef
                DEB_TRC ("FpUi, DATA_MODE_CNTRL_REQ, FAST_UOTA_START, Handset %u, PcmSlot %u, LinkHnd: 0x%x\n",
                    HandsetNo, PcmSlot,
                    FastUotaDesc->PcmlinkHandle);
#endif
              } else {
                DEB_ERR ("FpUI, DATA_MODE_CNTRL_REQ, FAST_UOTA_START, ill handset/pcm slot %u/%u\n",
                    HandsetNo, PcmSlot);
              }
            } else {
              DEB_ERR ("FpUI, DATA_MODE_CNTRL_REQ, FAST_UOTA_START, ill handset/pcm slot %u/%u\n",
                  HandsetNo, PcmSlot);
            }
          }
          break;
        case DECT_DATA_MODE_FAST_UOTA_STOP:
          {
            uint8 HandsetNo = ((ApiFpDataModeCntrlReqType *) MailPtr)->bHandsetNo;
            uint8 PcmSlot = ((ApiFpDataModeCntrlReqType *) MailPtr)->bPcmSlot;

            if ((HandsetNo >= 1) && (HandsetNo <= 6) && (PcmSlot >= 1) && (PcmSlot <= 3)) {
              ApiFpFastUotaDescType *FastUotaDesc = ApiFpFastUotaDesc[PcmSlot-1];

              if (FastUotaDesc) {
                volatile ApiFpFastUotaListType *TxQueue = &FastUotaDesc->TxQueue;

                pcmlink_ul_closeslots (ApiFpFastUotaDesc[PcmSlot-1]->PcmlinkHandle);
                pcmlink_tasklet_control (pcmlink_tasklet_control_enter_critical);
                ApiFpFastUotaDesc[PcmSlot - 1] = NULL;
                pcmlink_tasklet_control (pcmlink_tasklet_control_leave_critical);
                ApiFpFastUotaFreeTxDataReq (TxQueue);
                Free (FastUotaDesc);
#ifdef undef
                DEB_TRC ("FpUi, DATA_MODE_CNTRL_REQ, FAST_UOTA_STOP, Handset %u, PcmSlot %u\n",
                    HandsetNo, PcmSlot);
#endif
              } else {
                DEB_ERR ("FpUI, DATA_MODE_CNTRL_REQ, FAST_UOTA_STOP, pcm slot %u already closed\n",
                    PcmSlot);
              }
            } else {
              DEB_ERR ("FpUI, DATA_MODE_CNTRL_REQ, FAST_UOTA_STOP, ill handset/pcm slot %u/%u\n",
                  HandsetNo, PcmSlot);
            }
          }
          break;
        default:
          {
            uint8 HandsetNo = ((ApiFpDataModeCntrlReqType *) MailPtr)->bHandsetNo;

            ASSERT (HandsetNo <= 6);
            if ((((ApiFpDataModeCntrlReqType*) MailPtr)->bMode == DECT_DATA_MODE_UOTA_STOP) ||
                (((ApiFpDataModeCntrlReqType*) MailPtr)->bMode == DECT_DATA_MODE_UOTA_ABORT)) {
              ApiFpFreeHighSpeedDataReq (HandsetNo);
              ApiFpHighSpeedPendingCnt -= 
                min (ApiFpHighSpeedPendingCnt, ApiFpHighSpeedCntrl[HandsetNo].local_pending_cnt);
              ApiFpHighSpeedCntrl[HandsetNo].local_pending_cnt = 0;
            }
            if (((ApiFpDataModeCntrlReqType*) MailPtr)->bMode != DECT_DATA_MODE_UOTA_ABORT) {
                SendMailP2 (FP_CCF_TASK, FP_MAC_START_STOP_HIGHSPEED_DATA_REQ,
                  FpCcMapLinkNoToLowerStack (((ApiFpDataModeCntrlReqType *) MailPtr)->bHandsetNo),
                  ((ApiFpDataModeCntrlReqType*) MailPtr)->bMode);
            }
          }
          break;
      }
      break;

    case FP_MAC_START_STOP_HIGHSPEED_DATA_CFM:
      {
        ApiFpDataModeCntrlCfmType *HostMail;
        uint8 HandsetNo = FpCcMapLinkNoToUpperStack (((FpMacStartStopHighSpeedDataCfmType *)MailPtr)->bHandsetNo);

        ASSERT (HandsetNo <= 6);

DEB_INFO( "INFO INFO INFO start-stop-conf mode %x %x\n", 
         ( ( FpMacStartStopHighSpeedDataCfmType *)MailPtr)->bOrgMode, 
         ( ( FpMacStartStopHighSpeedDataCfmType *)MailPtr)->bStatus);

        if ((HostMail = (ApiFpDataModeCntrlCfmType *)Alloc (sizeof (*HostMail)))) {
          HostMail->PrimitiveIdentifier = API_FP_DATA_MODE_CNTRL_CFM;
          HostMail->bHandsetNo = HandsetNo;
          HostMail->bOrgMode = ((FpMacStartStopHighSpeedDataCfmType *)MailPtr)->bOrgMode;
          HostMail->bStatus = ((FpMacStartStopHighSpeedDataCfmType *)MailPtr)->bStatus;
          DspSendMailToHost ((uint8 *)HostMail, sizeof (*HostMail));
        }
      }
      break;

    case API_FP_HIGHSPEED_DATA_REQ:
      ASSERT (((ApiFpHighSpeedDataReqType*)MailPtr)->bHandsetNo <= 6);
      ApiFpEnqueueHighSpeedData (&ApiFpHighSpeedCntrl[
          ((ApiFpHighSpeedDataReqType*)MailPtr)->bHandsetNo],
          (ApiFpHighSpeedDataReqType *)MailPtr, MailLength);
      ApiFpTriggerHighSpeedDataReq ();
      break;

    case FP_MAC_HIGHSPEED_DATA_CFM:
      {
        uint8 HandsetNo = FpCcMapLinkNoToUpperStack (((FpMacHighSpeedDataCfmType *)MailPtr)->bHandsetNo);

        ASSERT (HandsetNo <= 6);
        if (ApiFpHighSpeedCntrl[HandsetNo].local_pending_cnt) {
          ApiFpHighSpeedCntrl[HandsetNo].local_pending_cnt--;
          if (ApiFpHighSpeedPendingCnt) {
            ApiFpHighSpeedPendingCnt--;
          }
        } else {
          DEB_WARN ("[%u]FP_MAC_HIGHSPEED_DATA_CFM, ill cfm\n", 
              HandsetNo);
        }
        ApiFpTriggerHighSpeedDataReq ();
      }
      break;

    case FP_MAC_HIGHSPEED_DATA_IND:
      {
        ApiFpHighSpeedDataIndType *HostMail;
        uint8 HandsetNo = FpCcMapLinkNoToUpperStack (((FpMacHighSpeedDataIndType *)MailPtr)->bHandsetNo);

        ASSERT (HandsetNo <= 6);
        if ((HostMail = (ApiFpHighSpeedDataIndType *)Alloc (sizeof (ApiFpHighSpeedDataIndType)))) {
          HostMail->PrimitiveIdentifier = API_FP_HIGHSPEED_DATA_IND;
          HostMail->bHandsetNo = HandsetNo;
          /*--- DEB_TRC ("[%u]FP_MAC_HIGHSPEED_DATA_IND, %*B\n", ---*/ 
              /*--- HandsetNo, 40, ((FpMacHighSpeedDataIndType *)MailPtr)->Data); ---*/
          memcpy (HostMail->Data, ((FpMacHighSpeedDataIndType *)MailPtr)->Data, 
              MailLength - 3);
          DspSendMailToHost ((uint8 *)HostMail, sizeof (ApiFpHighSpeedDataIndType));
        }
      }
      break;

    case API_FP_FAST_UOTA_DATA_REQ:
      {
        uint8 PcmSlot = ((ApiFpFastUotaDataReqType*)MailPtr)->PcmSlot;
        ApiFpFastUotaDescType *FastUotaDesc;

        if ((PcmSlot < 1) && (PcmSlot > 3)) {
          DEB_ERR ("FpUI, FAST_UOTA_DATA_REQ, ill pcm slot %u\n",
              PcmSlot);
        } else if (!(FastUotaDesc = ApiFpFastUotaDesc[PcmSlot-1])) {
          DEB_ERR ("FpUI, FAST_UOTA_DATA_REQ, ill pcm slot %u\n",
              PcmSlot);
        } else {
          volatile ApiFpFastUotaListType *TxQueue = &FastUotaDesc->TxQueue;

          /*--- DEB_TRC ("FpUi, DATA_MODE_CNTRL, FAST_UOTA_DATA_REQ, PcmSlot %u\n", ---*/
              /*--- PcmSlot); ---*/
          ApiFpFastUotaEnqueueTxData (TxQueue, (ApiFpFastUotaDataReqType *)MailPtr, MailLength);
        }
      }
      break;

    case API_FP_RELEASE_REQ:
      /* host wants to terminate call */
      SendMailP2 (SW_TASKID_BSSW, FP_SW_RELEASE_req,
        SwMapHandsetToEI (((ApiFpReleaseReqType*) MailPtr)->bConnectionEI),
        ((ApiFpReleaseReqType*) MailPtr)->bReason);
      break;

    case FP_SW_RELEASE_ind:
      {
        uint16 MailLength;
        ApiFpReleaseIndType *HostMail;
        uint8 *InfoPtr = infoseek_GetInfoElement (IE_REL_REASON,
          ((FpMnccGeneralDataType *) MailPtr)->bData,
          (uint16) ((FpMnccGeneralDataType *) MailPtr)->bPacketLength);

        MailLength = sizeof (ApiFpReleaseIndType);
        if ((HostMail = (ApiFpReleaseIndType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_RELEASE_IND;
          HostMail->bConnectionEI =
            ApiFpEI2ConnectionEI (((FpSwReleaseIndType *)MailPtr)->ei);
          HostMail->bReason = InfoPtr ? *(InfoPtr+1) : RR_NORMAL;
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
#ifdef CONFIG_AVM_POWERMETER
        if (power_conn_cnt) {
          power_conn_cnt--;
          update_power_meter();
        }
#endif
      }
      break;

    case FP_SW_RELEASE_cfm:
      { /* ack for hosts terminate */
        uint16 MailLength;
        ApiFpReleaseCfmType *HostMail;

        DEB_WARN ("FP_SW_RELEASE_cfm ei:%02X\n", ( ( FpSwReleaseCfmType *)MailPtr)->ei);
        MailLength = sizeof (ApiFpReleaseCfmType);
        if ((HostMail = (ApiFpReleaseCfmType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_RELEASE_CFM;
          HostMail->bConnectionEI =
            ApiFpEI2ConnectionEI (((FpSwReleaseCfmType *)MailPtr)->ei);
          SwFreeCcs (((FpSwReleaseCfmType *)MailPtr)->ei);
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
#ifdef CONFIG_AVM_POWERMETER
        if (power_conn_cnt) {
          power_conn_cnt--;
          update_power_meter();
        }
#endif
      }
      break;

    case API_FP_RELEASE_RES:
      /* host acks termination from handset */
      SendMailP1 (SW_TASKID_BSSW, FP_SW_RELEASE_res,
        SwMapHandsetToEI (((ApiFpReleaseResType*) MailPtr)->bConnectionEI));
      break;

    case API_FP_REJECT_REQ:
      /* host rejects outgoing call */
      SendMailP2 (SW_TASKID_BSSW, FP_SW_REJECT_req,
        SwMapHandsetToEI (((ApiFpRejectReqType*) MailPtr)->bConnectionEI),
        ((ApiFpRejectReqType*) MailPtr)->bReason);
#ifdef CONFIG_AVM_POWERMETER
      if (power_conn_cnt) {
        power_conn_cnt--;
        update_power_meter();
      }
#endif
      break;

    case FP_SW_REJECT_ind:
      { /* reject from module */
        uint16 MailLength;
        ApiFpRejectIndType *HostMail;

        DEB_WARN ("FP_SW_REJECT_ind ei:%02X reason:%02X\n", ( ( FpSwRejectIndType *)MailPtr)->ei, ( ( FpSwRejectIndType *)MailPtr)->Reason);
        MailLength = sizeof (ApiFpRejectIndType);
        if ((HostMail = (ApiFpRejectIndType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_REJECT_IND;
          HostMail->bReason =
            ((FpSwRejectIndType *)MailPtr)->Reason;
          if (((FpSwRejectIndType *)MailPtr)->Reason == SW_RR_SETUP) {
            /* beim Setup keine Resourcen fuer ctx */
            HostMail->bConnectionEI = ((FpSwRejectIndType *)MailPtr)->ei;
          } else {
            HostMail->bConnectionEI =
              ApiFpEI2ConnectionEI (((FpSwRejectIndType *)MailPtr)->ei);
            SwFreeCcs (((FpSwRejectIndType *)MailPtr)->ei);
          }
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
#ifdef CONFIG_AVM_POWERMETER
        if (power_conn_cnt) {
          power_conn_cnt--;
          update_power_meter();
        }
#endif
      }
      break;
    case API_FP_KEYPAD_REQ:
      {
        FpSwMultiKeyPadReqType *lp;

        if ((lp = (FpSwMultiKeyPadReqType*)AllocateMailPacket( BASECTRL_TASK,
            sizeof(FpSwMultiKeyPadReqType) - 1 + ((ApiFpKeypadReqType*) MailPtr)->bLength))) {
          lp->Primitive = FP_SW_MULTIKEYPAD_req;
          lp->ei = SwMapHandsetToEI (((ApiFpKeypadReqType*) MailPtr)->bConnectionEI);
          lp->InfoLength = ((ApiFpKeypadReqType*) MailPtr)->bLength;
          memcpy (lp->KeyPadInfo,
            (((ApiFpKeypadReqType*) MailPtr)->bData),
            ((ApiFpKeypadReqType*) MailPtr)->bLength);
          DeliverMail((MailType *) lp);
        }
      }
      break;
    case API_FP_DISPLAY_REQ:
      {
        FpSwMultiDisplayReqType *lp;

        if ((lp = (FpSwMultiDisplayReqType*)AllocateMailPacket( BASECTRL_TASK,
            sizeof(FpSwMultiDisplayReqType) - 1 + ((ApiFpDisplayReqType*) MailPtr)->bLength))) {
          lp->Primitive = FP_SW_MULTIDISPLAY_req;
          lp->ei = SwMapHandsetToEI (((ApiFpDisplayReqType*) MailPtr)->bConnectionEI);
          lp->InfoLength = ((ApiFpDisplayReqType*) MailPtr)->bLength;
          memcpy (lp->DisplayInfo,
            (((ApiFpDisplayReqType*) MailPtr)->bData),
            ((ApiFpDisplayReqType*) MailPtr)->bLength);
          DeliverMail((MailType *) lp);
        }
      }
      break;
    case API_FP_CALL_INFO_REQ:
      {
        FpSwCallInfoReqType *lp;
        if ((lp = (FpSwCallInfoReqType*)AllocateMailPacket( BASECTRL_TASK, sizeof(FpSwCallInfoReqType)))) {
          lp->Primitive = FP_SW_CC_CALL_INFO_req;
          lp->ei = SwMapHandsetToEI (((ApiFpCallInfoReqType*) MailPtr)->bConnectionEI);
          lp->CallId = ((ApiFpCallInfoReqType*) MailPtr)->callId;
          lp->LineId = ((ApiFpCallInfoReqType*) MailPtr)->lineId;
          lp->CallStatus = 0xFF;
          lp->LineType = ((ApiFpCallInfoReqType*) MailPtr)->delayType;
          lp->CodecInUse = ((ApiFpCallInfoReqType*) MailPtr)->codecInUse;
          DeliverMail((MailType *) lp);
        }
      }
      break;
    case API_FP_SET_PIN:
      EepromWrite (EEPROM_AC, 2, ((ApiFpSetPinType *)MailPtr)->bAc);
      break;
    case API_FP_SYS_INFO_REQ:
      {
        ApiFpSysInfoCfmType *HostMail;

        if (MailLength >= (sizeof (PrimitiveType) + 4)) {
          EepromWrite (EEPROM_BASE_HW_VERSION, 2, 
              &((ApiFpSysInfoReqType *)MailPtr)->bHwMinorVersion);
          EepromWrite (EEPROM_BASE_FW_VERSION, 2,
              &((ApiFpSysInfoReqType *)MailPtr)->bFwMinorVersion);
        }
        MailLength = sizeof (ApiFpSysInfoCfmType);
        if ((HostMail = (ApiFpSysInfoCfmType *)Alloc (MailLength))) {
          HostMail->PrimitiveIdentifier = API_FP_SYS_INFO_CFM;
          HostMail->bAcLength = 4;
          EepromRead (EEPROM_AC, 2, HostMail->bAc);
          EepromRead (EEPROM_RFPI, 5, HostMail->bRfpi);
          HostMail->bDectStatus = bDectStatus;
          DspSendMailToHost ((uint8 *)HostMail, MailLength);
        }
      }
      break;
    case API_FP_PAGE_REQ:
      ProtocolMapCcSendAlertBroadCastMail (
          ((ApiFpPageReqType *)MailPtr)->bRingTone, 
          ((ApiFpPageReqType *)MailPtr)->bHandsetMask);
      break;
      /* codec change procedure */ 
#if defined(CATIQ)
#if defined(CATIQ_HOSTIF)
    /* HOST -> PP */ 
    case API_FP_SERVICE_CHANGE_REQ:         /* codec change req. by host */ 
      {
        FpSwServiceChangeType *p_mail; 
        p_mail = ( FpSwServiceChangeType * ) AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwServiceChangeType ));
        p_mail->PrimitiveIdentifier = FP_SW_SERVICE_CHANGE_req;
        p_mail->bConnectionEI = (( ApiFpServiceChangeReqType * ) MailPtr )->bConnectionEI;
        p_mail->SubType = SERVCHG_REQUEST;
        p_mail->codec_list = (( ApiFpServiceChangeReqType * ) MailPtr )->codec_list;
        DeliverMail((MailType *) p_mail );
      }
      break;
    case API_FP_SERVICE_CHANGE_ACC:         
      {
        FpSwServiceChangeType *p_mail; 
        p_mail = ( FpSwServiceChangeType * ) AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwServiceChangeType ));
        p_mail->PrimitiveIdentifier = FP_SW_SERVICE_CHANGE_req;
        p_mail->bConnectionEI = (( ApiFpServiceChangeReqType * ) MailPtr )->bConnectionEI;
        p_mail->SubType = SERVCHG_ACCEPT;
        p_mail->codec_list = 0;   /* not used */ 
        DeliverMail((MailType *) p_mail );
      }
      break;
    case API_FP_SERVICE_CHANGE_REJ:        
      {
        FpSwServiceChangeType *p_mail; 
        p_mail = ( FpSwServiceChangeType * ) AllocateMailPacket( BASECTRL_TASK, sizeof( FpSwServiceChangeType ));
        p_mail->PrimitiveIdentifier = FP_SW_SERVICE_CHANGE_req;
        p_mail->bConnectionEI = (( ApiFpServiceChangeReqType * ) MailPtr )->bConnectionEI;
        p_mail->SubType = SERVCHG_REJECT;
        p_mail->codec_list = 0;   /* not used */ 
        DeliverMail((MailType *) p_mail );
      }
      break;
#endif
    case FP_SW_SERVICE_CHANGE_ind:             /* codec change request by PP */ 
#if defined(CATIQ_HOSTIF)
      { /* reject from module */
        uint16 len, pri;
        uint8 *HostMail;
        uint8 codec_list = 0;

        switch ((( FpSwServiceChangeType * ) MailPtr )->SubType )
        {
            case SERVCHG_REQUEST:
                len = sizeof( ApiFpServiceChangeReqType );
                pri = API_FP_SERVICE_CHANGE_REQ;
                codec_list = (( FpSwServiceChangeType * ) MailPtr )->codec_list; 
                break;
            case SERVCHG_ACCEPT:
                len = sizeof( ApiFpServiceChangeAcceptType );
                pri = API_FP_SERVICE_CHANGE_ACC;
                break;
            case SERVCHG_REJECT:
                len = sizeof( ApiFpServiceChangeRejectType );
                pri = API_FP_SERVICE_CHANGE_REJ;
                break;
            default:
                ASSERT( 0 );
                return ;
        }
        HostMail = Alloc( len );
        if ( NULL == HostMail )
        {
             DEB_ERR( "{%s} no memory\n", __func__ );
             return ;
        }
        (( ApiFpGenType * ) HostMail )->PrimitiveIdentifier = pri;
        if ( codec_list )
            (( ApiFpGenType * ) HostMail )->data[0] = codec_list;
        DspSendMailToHost ((uint8 *)HostMail, len );
      }
#endif
        break;
#endif

#ifdef CATIQ
    case API_FP_CODEC_CHANGE_REQ :
        // pass through from API to PROTOCOLMAP
        {
            SwCallControlType *tmpCc;

            if ( ( tmpCc = SwIdentifyCcLinkFromEi( SwMapHandsetToEI( ( ( ApiFpCodecChangeReqType *)MailPtr)->bConnectionEI)))) 
            {
                if ( tmpCc->OtherCcPtr) 
                {
                    ApiFpCodecChangeReqType *hostMail;

                    // forward mail to PROTOCOLMAPTASK
                    hostMail = ( ApiFpCodecChangeReqType *)Alloc( MailLength);
                    if ( hostMail)
                    {
                        TRC_CATIQ( "API_FP_CODEC_CHANGE_REQ\n");
                        memcpy( hostMail, MailPtr, MailLength);
                        hostMail->bConnectionEI = tmpCc->OtherCcPtr->ei;
                        SendMail( PROTOCOLMAPTASK, MailLength, ( uint8 * )hostMail);
                    }
                } 
#if !defined(NDEBUG)
                else 
                    DEB_WARN ("API_FP_CODEC_CHANGE_REQ, cant find other ctx");
#endif
            } 
#if !defined(NDEBUG)
            else
                DEB_WARN ("API_FP_CODEC_CHANGE_REQ, cant find ctx");
#endif
        }
        break;

    case API_FP_CODEC_CHANGE_IND :
        // pass through from PROTOCOLMAP to API
        {
            ApiFpCodecChangeIndType *hostMail;

            hostMail = ( ApiFpCodecChangeIndType *)Alloc( MailLength);
            if ( hostMail)
            {
                TRC_CATIQ( "API_FP_CODEC_CHANGE_IND ei: %d, bConnectionEI: %d\n", 
                           ( ( ApiFpCodecChangeIndType *)MailPtr)->bConnectionEI, 
                           ApiFpEI2ConnectionEI( ( ( ApiFpCodecChangeIndType *)MailPtr)->bConnectionEI));
                memcpy( hostMail, MailPtr, MailLength);
                hostMail->bConnectionEI = ApiFpEI2ConnectionEI( ( ( ApiFpCodecChangeIndType *)MailPtr)->bConnectionEI);
                DspSendMailToHost( ( uint8 *)hostMail, MailLength);
            }
        }
        break;

    case API_FP_PCM_SLOT_IND :
        // pass through from PROTOCOLMAP to API
        {
            ApiFpPcmSlotIndType *hostMail;

            hostMail = ( ApiFpPcmSlotIndType *)Alloc( MailLength);
            if ( hostMail)
            {
                TRC_CATIQ( "API_FP_PCM_SLOT_IND ei: %d, bConnectionEI: %d\n", 
                           ( ( ApiFpPcmSlotIndType *)MailPtr)->bConnectionEI, 
                           ApiFpEI2ConnectionEI( ( ( ApiFpPcmSlotIndType *)MailPtr)->bConnectionEI));
                memcpy( hostMail, MailPtr, MailLength);
                hostMail->bConnectionEI = ApiFpEI2ConnectionEI( ( ( ApiFpPcmSlotIndType *)MailPtr)->bConnectionEI);
                DspSendMailToHost( ( uint8 *)hostMail, MailLength);
            }
        }
        break;

    case API_FP_MUTE_MODE_REQ :
        // pass through from API to PROTOCOLMAP
        {
            SwCallControlType *tmpCc;

            if ( ( tmpCc = SwIdentifyCcLinkFromEi( SwMapHandsetToEI( ( ( ApiFpMuteModeReqType *)MailPtr)->bConnectionEI)))) 
            {
                if ( tmpCc->OtherCcPtr) 
                {
                    ApiFpMuteModeReqType *hostMail;

                    // forward mail to PROTOCOLMAPTASK
                    hostMail = ( ApiFpMuteModeReqType *)Alloc( MailLength);
                    if ( hostMail)
                    {
                        TRC_CATIQ( "API_FP_MUTE_MODE_REQ\n");
                        memcpy( hostMail, MailPtr, MailLength);
                        hostMail->bConnectionEI = tmpCc->OtherCcPtr->ei;
                        SendMail( PROTOCOLMAPTASK, MailLength, ( uint8 * )hostMail);
                        Free(hostMail);
                    }
                } 
#if !defined(NDEBUG)
                else 
                    DEB_WARN ("API_FP_MUTE_MODE_REQ, cant find other ctx");
#endif
            } 
#if !defined(NDEBUG)
            else
                DEB_WARN ("API_FP_MUTE_MODE_REQ, cant find ctx");
#endif
        }
        break;
    case API_FP_MUTE_MODE_IND :
        // pass through from PROTOCOLMAP to API
        {
            ApiFpMuteModeIndType *hostMail;

            hostMail = ( ApiFpMuteModeIndType *)Alloc( MailLength);
            if ( hostMail)
            {
                TRC_CATIQ( "API_FP_MUTE_MODE_IND ei: %d, bConnectionEI: %d\n", 
                           ( ( ApiFpMuteModeIndType *)MailPtr)->bConnectionEI, 
                           ApiFpEI2ConnectionEI( ( ( ApiFpMuteModeIndType *)MailPtr)->bConnectionEI));
                memcpy( hostMail, MailPtr, MailLength);
                hostMail->bConnectionEI = ApiFpEI2ConnectionEI( ( ( ApiFpMuteModeIndType *)MailPtr)->bConnectionEI);
                DspSendMailToHost( ( uint8 *)hostMail, MailLength);
            }
        }
        break;
#endif

#ifdef USE_DECT_MONITOR
    case API_MONITOR_CONN_STATUS_REQ:
        dect_mon_conn_status_req (&((monitor_drv_stub_conn_status_req_t *)MailPtr)->data);
        break;
    case MONITOR_DRV_STUB_CONN_STATUS_CFM:
        api_monitor_conn_status_cfm (&((monitor_drv_stub_conn_status_cfm_t *)MailPtr)->data);
        break;
    case API_MONITOR_DECT_STATUS_REQ:
        dect_mon_dect_status_req ();
        break;
    case MONITOR_DRV_STUB_DECT_STATUS_CFM:
        dect_mon_dect_status_cfm(&((( monitor_drv_stub_dect_status_cfm_t * ) MailPtr )->data ));
        lastEcoLevelFromStub = ( ( monitor_drv_stub_dect_status_cfm_t *)MailPtr)->data.eco_level;
/*        
        DEB_INFO( "dect_status_cfm %x %x %x\n", 
                 ( ( monitor_drv_stub_dect_status_cfm_t *)MailPtr)->data.dummy_bearer_carrier,
                 ( ( monitor_drv_stub_dect_status_cfm_t *)MailPtr)->data.dummy_bearer_slot,
                 ( ( monitor_drv_stub_dect_status_cfm_t *)MailPtr)->data.eco_level);
*/
        break;
    case API_MONITOR_TESTMODE_REQ:
        dect_mon_testmode_req (&((monitor_drv_stub_testmode_req_t *)MailPtr)->data);
        break;
    case MONITOR_DRV_STUB_TESTMODE_CFM:
        api_monitor_testmode_cfm (&((monitor_drv_stub_testmode_cfm_t *)MailPtr)->data);
        break;
#endif

#ifdef CONFIG_AVM_POWERMETER
    case API_TEMPERATURE_IND:{
        //DEB_INFO ("API_TEMPERATURE_IND: %d\n", (( ApiFpTemperatureIndType * ) MailPtr )->temperature );
        PowerManagmentRessourceInfo( powerdevice_temperature, (( ApiFpTemperatureIndType * ) MailPtr )->temperature );
        if(!power_state && ucTempIndCnt > 1){
            if ( !( ( ApiFpTemperatureIndType *)MailPtr )->keepPcmlinkActive)
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DECT, 0);
            StopTimer(PCMLINK_UPDATE_TIMER);
            StartTimer(PCMLINK_UPDATE_TIMER, (4 * T1_SEC));
            //DEB_INFO("API_TEMPERATURE_IND: send pcmlink off and start timer\n");
        }
        else{
            ucTempIndCnt++;
        }
        break;
    }
#endif
  }
}
