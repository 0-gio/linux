/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_v8.c                               */
/* Protocol: v8,v34,v90                         */
/* Author: Vladimir Mints                       */
/* Comment: common v8,v34,v90 interface for AVM */
/************************************************/
#include <stdio.h>
#include <string.h>


#include "vxx_targ.h"
#include "v34_v8.h"
#include "cpu_spec.h"
#include "mtrace.h"
#include "tracer.h"
/*#include "modutil.h"*/
#include "alaw.h"
#include "vxx_code.h"
#include "vxx_rx.h"
#include "vxx_tx.h"
#include "v8.h"
#include "vxx_fdx.h"
#include "v3490.h"

#if (_v34h_)
#include "v34hd.h"
#endif

#ifdef FDEBUG
char YuriDebugBuf[1024],*pYuriDebugBuf=YuriDebugBuf;

#define hexdig(_x_) ( (((_x_) & 15)>9) ? (((_x_)&15)+'A' - 10) : (((_x_)&15)+'0') )
  static char Buf[4*RD_MAX_FIFO_SIZE + 16];
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void mbOutDebugRx(unsigned char *aux,int len ) {
  int i,k,l;
    for(l=0;l<(len>>4);l++) 
    {   
        memcpy(Buf,"!!rxDaten!!:",12); i = 12;
        Buf[i++] = ' ';
        Buf[i++] = hexdig(16>>12);    
        Buf[i++] = hexdig(16>>8);    
        Buf[i++] = hexdig(16>>4);    
        Buf[i++] = hexdig(16);    
        for(k=0;k<16;k++) 
        {   Buf[i++] = ' ';
            Buf[i++] = (char)hexdig(*aux>>4);    
            Buf[i++] = (char)hexdig(*aux);
            aux++;    
        }
    Buf[i++] = 13;  
    Buf[i++] = 10;  
    Buf[i++] = 0;  
    debug_S(Buf);   
}
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void mbOutDebugTx(unsigned char *aux,int len ) {
  int i,k,l;
    for(l=0;l<(len>>4);l++) 
    {   
        memcpy(Buf,"!!txDaten!!:",12); i = 12;
        Buf[i++] = ' ';
        Buf[i++] = hexdig(16>>12);    
        Buf[i++] = hexdig(16>>8);    
        Buf[i++] = hexdig(16>>4);    
        Buf[i++] = hexdig(16);    
        for(k=0;k<16;k++) 
        {   Buf[i++] = ' ';
            Buf[i++] = (char)hexdig(*aux>>4);    
            Buf[i++] = (char)hexdig(*aux);
            aux++;    
        }
    Buf[i++] = 13;  
    Buf[i++] = 10;  
    Buf[i++] = 0;  
    debug_S(Buf);   
    }
}
int StoreSamples = 0;
#endif

/*for single sample*/



#define Alaw2Lin(alaw)    (AlawValues[alaw])
#define Mlaw2Lin(mlaw)    (MlawValues[mlaw])

/*v8 capabilities - set of supported standards declared at v8 level (see v8.h)*/
/*please correct these set of bits*/
static card32 __fastcall v8_capabilities(card32 init) {
  if (!(init&(v8cap_T30_t|v8cap_T30_r))) init|= v8cap_data;
#if (_v21_)
  init|= v8cap_v21;
#endif
#if (_v23_)
  init|= v8cap_v23_fdx;
#endif
#if (_v22_)
  init|= v8cap_v22;
#endif
#if (_v32_)
  init|= v8cap_v32;
#endif
#if (_v34_)
  init|= v8cap_v34_fdx;
#endif
#if (_v17_)
  init|= v8cap_v17;
#endif
#if (_v29_)
  init|= v8cap_v29;
#endif
#if (_v27_)
  init|= v8cap_v27_ter;
#endif
#if (_v34h_)
  init|= v8cap_v34_hdx;
#endif


  return init;
}/*v8_capabilities*/
/*type codec*/
typedef void ( *TxCoderType)(short *src, unsigned char *dst, int Size, int Nrm1024);
typedef void ( *RxCoderType)(unsigned char *src, short *dst, int Size);


 /*MetaModem channel descriptor*/
typedef struct {
  int           _TraceChanNum;/*trace channel number*/
  int           _Status;     /*current connection status*/
  void         *_UpperId;    /*upper layer identifier*/
  int           _Alaw;       /*use U rather then A law coding*/
  int           _mode;       /*v34_v8_mode flags*/
  int           _dBm0_mul;   /*dBm scale factor*/
  int           _dBm0_org;   /*original dBm scale factor (before power manipulation)*/
  TxCoderType   _TxCoder;    /*procedure to encode tx data into A/u law*/
  RxCoderType   _RxCoder;    /*procedure to decode rx data from A/u law*/
  InputStream_t  _fdx_User2Line; /*bit stream user=>line*/
  InputStream_t  _fdx_User2Aux;  /*bit stream user=>auxiliary channel*/
  OutputStream_t _fdx_Line2User; /*bit stream line=>user*/
  OutputStream_t _fdx_Aux2User;  /*bit stream auxiliary channel=>user*/
  vxx_mdm_type  _mdm;        /*current modulator*/
  vxx_mdm_type  _cmdm;       /*delayed modulator change*/
  int           _dBm_Change; /*to change dBm0_mul*/
  vxx_dmd_type  _dmd;        /*current demodulator*/
  v8Descr       _v8Dx;       /*v8 data*/
  union {
#if (_v34_|_v90d_|_v90a_)
    struct {
      v34Descr  _v34Dx;      /*v34/v90 data*/
      EcDescr   _EcD;        /*echo canceller data*/
    } _Dx;
#endif
#if(_v34h_)
    v34hDescr   _v34Hx;      /*v34hd data*/
#endif
  } _Ex;
  VxxTxDescr    _vxxTxD;     /*transmitter data*/
  VxxRxDescr    _vxxRxD;     /*receiver data*/
  /*Tx buffering*/
  short         _TxData[RD_MAX_FIFO_SIZE];/*internal output linearly coded buffer*/
  /*Rx buffering*/
  int           _RxLength;    /*number of samples in the input buffer*/
  int           _RxHandled;   /*number of processed sample in the input buffer*/
  short         _RxData[RD_MAX_FIFO_SIZE];/*input linearly coded buffer*/
#if (USE_FLOAT|USE_MMX)
  FpuContext    _SavedFpu;   /*FPU context of other thread*/
#endif
} FdxDescr, *FdxChan;

#define TxtChanNum     vctx->_TraceChanNum
#define Status         vctx->_Status
#define UpperId        vctx->_UpperId
#define SavedFpu       vctx->_SavedFpu
#define Alaw           vctx->_Alaw
#define mode           vctx->_mode
#define dBm0_mul       vctx->_dBm0_mul
#define dBm0_org       vctx->_dBm0_org
#define fdx_User2Line  vctx->_fdx_User2Line
#define fdx_User2Aux   vctx->_fdx_User2Aux
#define fdx_Line2User  vctx->_fdx_Line2User
#define fdx_Aux2User   vctx->_fdx_Aux2User
#define mdm            vctx->_mdm
#define cmdm           vctx->_cmdm
#define dBm_Change     vctx->_dBm_Change
#define dmd            vctx->_dmd
#define v8Dx           vctx->_v8Dx
#define EcD            vctx->_Ex._Dx._EcD
#define v34Dx          vctx->_Ex._Dx._v34Dx
#define v34Hx          vctx->_Ex._v34Hx
#define vxxTxD         vctx->_vxxTxD
#define vxxRxD         vctx->_vxxRxD
#define TxData         vctx->_TxData
#define RxLength       vctx->_RxLength
#define RxHandled      vctx->_RxHandled
#define RxData         vctx->_RxData
#define TxCoder        vctx->_TxCoder
#define RxCoder        vctx->_RxCoder

/*output signal power normalization multipliers*/
static int const Alaw_dBm_table[]={
    355,316,282,251,224,200,178,159,141,126,112,100, 89, 79, 71, 63, 56,
     50, 45, 40, 36, 32, 28, 25, 22, 20, 18, 16, 14, 13, 11, 10,  9};

static int const Neg_dBm[17]= { 16384,
    14602,13014,11599,10338, 9213, 8211, 7318, 6523,
     5813, 5181, 4618, 4115, 3668, 3269, 2914, 2597};

#define NewStatus(x) Status= (Status&0xffffff00)|((int)x&0xff)


    /**** modulation ****/

/*modulator retcode analysis. low 8 bits - command, high - event flags*/
static void __fastcall mdm_retcode(FdxChan vctx, int rc) {
 vxx_mdm_type mdm_next;
  mdm_next= (vxx_mdm_type)(rc&31);
  switch (mdm_next) {
  case dBm_mdm: /*change output signal power level (level+=(rc>>8))*/
    cmdm= dBm_mdm; dBm_Change= (rc>>5)&0xff; 
    mdm_next= same_mdm; rc= 0;
    break;
  case uPCM_mdm: /*switch transmitter to v90 style ucode*/
    cmdm= uPCM_mdm; mdm_next= same_mdm; 
    break;
  case amPCM_mdm: /*switch transmitter ti v34 style A/m code (retrain)*/
    cmdm= amPCM_mdm; mdm_next= same_mdm; 
    break;
  default: /*modulator change request*/
    break;
  }/*switch*/
  if (mdm_next!=same_mdm) mdm= mdm_next;
  if (rc>>5) { /*any flag*/
    if (rc&vxx_event_CD_OFF)  { Status= v34_cleardown; mdm= cleardown_mdm; }
    if (rc&vxx_event_RTS_ON)   Status|=  v34_Tx_Active;
    if (rc&vxx_event_RTS_OFF)  Status&= ~v34_Tx_Active;
    if (rc&vxx_event_RTR_ON)   Status|=  v34_Rx_Active;
    if (rc&vxx_event_RTR_OFF)  Status&= ~v34_Rx_Active;
    if (mdm==v34h_mdm) {
      if (rc&vxx_event_CRTS_ON)  Status|=  v34_Ctx_Active;
      if (rc&vxx_event_CRTS_OFF) Status&= ~v34_Ctx_Active;
      if (rc&vxx_event_CRTR_ON)  Status|=  v34_Crx_Active;
      if (rc&vxx_event_CRTR_OFF) Status&= ~v34_Crx_Active;
    }/*if*/
    if ((Status&v34_Tx_Active)&&(Status&v34_Rx_Active)&&((Status&0xff)==(int)v34_handshaking)) NewStatus(v34_connection);
    if ((Status&(v34_Tx_Active|v34_Rx_Active|v34_Ctx_Active|v34_Crx_Active))&&((Status&0xff)==(int)v34h_handshaking)) NewStatus(v34h_connection);
  }/*if*/
  if (mdm>=cleardown_mdm) {
    mdm= cleardown_mdm; Status= v34_cleardown;
  }/*if*/
}/*mdm_retcode*/

/*modulate block of samples*/
static int __fastcall vxxModulate(FdxChan vctx, int size, int *processed) {
 int rc, handled= 0;
  switch (mdm) {
  case v8_mdm: /*v8 transmitter is active*/
    mdm_retcode(vctx,v8_Modulate(&v8Dx,TxData,size,&handled)); /*modulate in v8*/
    *processed= handled; rc= 0;
    /*check next modulation mode*/
    switch (mdm) {
    case v8_mdm:  /*v8 continue to work*/
      break;
#if (_v34_|_v90d_|_v90a_)
    case v34_mdm:  /*v8 results in full duplex v34*/
      rc= 1;
    case v90a_mdm: /*v8 results in v90 analogue*/
      rc|= 2;
    case v90d_mdm: /*v8 results in v90 digital*/
      rc|= 4;
      if      (rc==7) { rc= 0; } /*v34*/
      else if (rc==6) { rc= 1; } /*v90a*/
      else            { rc= 2; } /*v90d*/
      v34_tx_Init(&v34Dx,mode&v34_v8_mode_calling,rc); /*start v34 transmitter*/
      v34_SetUser2Line(&v34Dx,fdx_User2Line); /*set transmission bit stream*/
      if (mode&v34_v8_mode_AuxChannel) v34_SetUser2Aux(&v34Dx,fdx_User2Aux);
      if ((Status&0xff)!=(int)v34_handshaking) { NewStatus(v34_handshaking); }
      break;
#endif
#if (_v34h_)
    case v34h_mdm: /*v8 results in v34h*/
      v34hd_tx_Init(&v34Hx,mode&v34_v8_mode_calling,mode&v34_v8_mode_source);
      v34hd_SetUser2Line(&v34Hx,fdx_User2Line,0);
      v34hd_SetUser2Line(&v34Hx,fdx_User2Aux,1);
      if ((Status&0xff)!=(int)v34h_handshaking) { NewStatus(v34h_handshaking); }
      break;
#endif
    default: /*v8 results in neither v90 nor v34*/
      if (dmd==cleardown_dmd) { /*receiver already stopped*/
        switch (mdm) {
        case v32_auto_mdm:  /*no v8 (ANS rather then ANSam)*/
          NewStatus(v8_no_answer); break;
        case v32_mdm: /*AA detected*/
          NewStatus(v8_AA);        break;
        case v22_mdm: /*nothing detected, v22/v22bis ???*/
          NewStatus(v8_nothing);   break;
        case v32_v8_mdm: /*v8 results in v32*/
          NewStatus(v8_nothing);   break;
        case v22_v8_mdm: /*v8 results in v22/v22bis*/
          NewStatus(v8_give_v22);  break;
        case v21_mdm: /*v8 results in v21*/
          NewStatus(v8_give_v21);  break;
        case v23_mdm: /*v8 results in v23*/
          NewStatus(v8_give_v23);  break;
        case v17_mdm: /*v8 results in v17*/
          NewStatus(v8_give_v17);  break;
        case v29_mdm: /*v8 results in v29*/
          NewStatus(v8_give_v29);  break;
        case v27_mdm: /*v8 results in v27*/
          NewStatus(v8_give_v27);  break;
        default: /*nothing*/
          Status= (int)v34_cleardown; break;
        }/*switch*/
      }/*if*/
      mdm= cleardown_mdm; /*stop transmitter*/
    }/*switch*/
    break;
#if (_v34h_)
  case v34h_mdm: /*v34h transmitter is active*/
    mdm_retcode(vctx,v34hd_Modulate(&v34Hx,TxData,size,&handled));
    *processed= handled;
    break;
#endif
#if (_v34_|_v90d_|_v90a_)
  case v34_mdm: /*v90/v34 transmitter is active*/
  case v90a_mdm:
  case v90d_mdm:
    mdm_retcode(vctx,v34_Modulate(&v34Dx,TxData,size,&handled));
    *processed= handled;
    break;
#endif
  case cleardown_mdm: /*empty transmitter*/
  default:
    *processed= size; rc= 0;
    while (--size>=0) TxData[rc++]= 0; size= 0; rc= 0;
    break;
  }/*switch*/
  return Status;
}/*vxxModulate*/

/*interface procedure implementation*/
int __fastcall v34_v8_Modulate(v34_v8_Chan context,
                               unsigned char *Output_Data,
                               int Output_Data_Size, int *Filled) {
 FdxChan vctx= (FdxChan)context;
 int rc,handled;

  SetMyFpuContext(&SavedFpu);    /*switch FPU/MMX context*/
  if (Output_Data_Size>_MdmBlockSize) Output_Data_Size= _MdmBlockSize;


  rc= vxxModulate(vctx,Output_Data_Size,&handled);
  *Filled= handled;
  if (handled) {
    /*into A/U-law*/
    (*TxCoder)(TxData,Output_Data,handled,dBm0_mul);
    /*EC multiplexing standard, load into echo canceller*/
#if (_v34_|_v90d_|_v90a_)
    if (!(mode&(v34_v8_mode_recipient|v34_v8_mode_source)))
      EcLoadTxBlock(&EcD,Output_Data,handled);
#endif
  }/*if*/

  if (cmdm) { /*postmodulation command*/
    if (cmdm==dBm_mdm) {
      /*command to change tx power level*/
      if (dBm_Change>16) dBm_Change= 16;
      dBm0_mul= (dBm0_mul*Neg_dBm[dBm_Change])>>14; /*new dBm0 factor*/
#if (_v34_|_v90d_|_v90a_)
      if (!(mode&(v34_v8_mode_recipient|v34_v8_mode_source)))
        EcSetNrm(&EcD,dBm0_mul<<3);                   /*change echo canceller scaling*/
#endif
#if (_v90d_)
    }else if (cmdm==uPCM_mdm) {
      /*command to select v90 style (baseband ucode) transmission*/
      unsigned short Uinfo; unsigned char uinfo; int ampl;
      Uinfo= (unsigned short)vctx->_Ex._Dx._v34Dx._Uinfo; Uinfo<<=1; /*TRN1d amplitude*/
      if (Alaw) {
        TxCoder= (TxCoderType)Ucode2Alaws;
        Ucode2Alaws((short*)&Uinfo,&uinfo,1,0);
        ampl= Alaw2Lin(uinfo);
      }else {
        TxCoder= (TxCoderType)Ucode2Mlaws;
        Ucode2Mlaws((short*)&Uinfo,&uinfo,1,0);
        ampl= Mlaw2Lin(uinfo);
      }/*if*/
      /*set echo canceller scaling*/
      ampl= abs(ampl); EcSetNrm(&EcD,ampl+ampl);
#endif
    }else if (cmdm==amPCM_mdm) {
      /*command to select normal style (passband A/m code) transmission*/
      dBm0_mul= dBm0_org; /*restore initial output power level*/
      if (Alaw) TxCoder= (TxCoderType)Lin2Alaws; /*restore output coder*/
      else      TxCoder= (TxCoderType)Lin2Mlaws;

#if (_v34_|_v90d_|_v90a_)
      if (!(mode&(v34_v8_mode_recipient|v34_v8_mode_source)))
        EcSetNrm(&EcD,dBm0_mul<<3);                /*change echo canceller scaling*/
#endif
    }/*if*/
    cmdm= same_mdm;
  }/*if*/

#ifdef FDEBUG
  if (StoreSamples&2) mbOutDebugTx(Output_Data,Output_Data_Size );
#endif
  RestoreOldFpuContext(&SavedFpu); /*restore saved FPU/MMX context*/
  return rc;
}/*v34_v8_Modulate*/



      /**** demodulation ****/

/*retcode analysis*/
static int __fastcall dmd_retcode(FdxChan vctx, int rc) {
 vxx_dmd_type dmd_next; int ret= 0;
  dmd_next= (vxx_dmd_type)(rc&31);
  if (dmd_next!=same_dmd) dmd= dmd_next;
  if (rc>>5) { /*any flag*/ ret= 1;
    if (rc&vxx_event_CD_OFF)  { Status= v34_cleardown; dmd= cleardown_dmd; mdm= cleardown_mdm; }
    if (rc&vxx_event_RTS_ON)   Status|=  v34_Tx_Active;
    if (rc&vxx_event_RTS_OFF)  Status&= ~v34_Tx_Active;
    if (rc&vxx_event_RTR_ON)   Status|=  v34_Rx_Active;
    if (rc&vxx_event_RTR_OFF)  Status&= ~v34_Rx_Active;
    if (dmd==v34h_dmd) {
      if (rc&vxx_event_CRTS_ON)  Status|=  v34_Ctx_Active;
      if (rc&vxx_event_CRTS_OFF) Status&= ~v34_Ctx_Active;
      if (rc&vxx_event_CRTR_ON)  Status|=  v34_Crx_Active;
      if (rc&vxx_event_CRTR_OFF) Status&= ~v34_Crx_Active;
    }else {
      if (rc&vxx_event_LAPM)     Status|=  v8_LAPM_Negotiated; 
      if (rc&vxx_event_SIG0)     Status|=  v8_CI_ANSam;
      if (rc&vxx_event_SIG1)     Status|=  v8_Flags;
    }/*if*/
    if ((Status&v34_Tx_Active)&&(Status&v34_Rx_Active)&&((Status&0xff)==(int)v34_handshaking)) NewStatus(v34_connection);
    if ((Status&(v34_Tx_Active|v34_Rx_Active|v34_Ctx_Active|v34_Crx_Active))&&((Status&0xff)==(int)v34h_handshaking)) NewStatus(v34h_connection);
  }/*if*/
  if (dmd>=cleardown_dmd) { dmd= cleardown_dmd; mdm= cleardown_mdm; }
  return ret;
}/*dmd_retcode*/

/*demodulate block of samples*/
static int __fastcall vxxDemodulate(FdxChan vctx) {
 int size,rc,handled;
  size= RxLength;
  while (size>0) {
    switch (dmd) {
    case v8_dmd: /*v8 is active*/
      rc= dmd_retcode(vctx,v8_Demodulate(&v8Dx,&RxData[RxHandled],size,&handled));
      size-= handled; RxLength= size; RxHandled+= handled;
      if ((dmd==v8_dmd)&&(rc)) return 1;
      rc= 0;
      /*check next demodulation mode*/
      switch (dmd) {
      case v8_dmd: /*v8 continue to work*/
        break;
#if (_v34_|_v90d_|_v90a_)
      case v34_dmd: /*v8 results in full duplex v34*/
        rc= 1;
      case v90a_dmd: /*v8 results in v90 analogue*/
        rc|= 2;
      case v90d_dmd: /*v8 results in v90 digital*/
        rc|= 4;
        if      (rc==7) { rc= 0; } /*v34*/
        else if (rc==6) { rc= 1; } /*v90a*/
        else            { rc= 2; } /*v90d*/
        v34_rx_Init(&v34Dx,mode&v34_v8_mode_calling,rc,v8_GetRxAmpl(&v8Dx)); /*init v34/v90 receiver*/
        v34_SetLine2User(&v34Dx,fdx_Line2User); /*set receiving bit stream*/
        if (mode&v34_v8_mode_AuxChannel) v34_SetAux2User(&v34Dx,fdx_Aux2User);
        if ((Status&0xff)!=(int)v34_handshaking) { NewStatus(v34_handshaking); return 1; }
        break;
#endif
#if (_v34h_)
      case v34h_dmd: /*v8 results in v34h*/
        v34hd_rx_Init(&v34Hx,mode&v34_v8_mode_calling,mode&v34_v8_mode_source,v8_GetRxAmpl(&v8Dx));
        v34hd_SetLine2User(&v34Hx,fdx_Line2User,0);
        v34hd_SetLine2User(&v34Hx,fdx_Aux2User,1);
        if ((Status&0xff)!=(int)v34h_handshaking) { NewStatus(v34h_handshaking); return 1; }
        break;
#endif
      default: /*v8 results in neither v34 nor v90*/
        if (mdm==cleardown_mdm) { /*transmitter already stopped*/ 
          switch (dmd) {
          case v32_auto_dmd: /*v8 not supported (ANS rather then ANSam)*/
            NewStatus(v8_no_answer); break;
          case v32_dmd:      /*AA found, automode*/
            NewStatus(v8_AA);        break;
          case v22_dmd:      /*nothing detected, v22/v22bis???*/
            NewStatus(v8_nothing);   break;
          case v32_v8_dmd:   /*v8 results in v32*/
            NewStatus(v8_give_v32);  break;
          case v22_v8_dmd:   /*v8 results in v22/v22bis*/
            NewStatus(v8_give_v22);  break;
          case v21_dmd:      /*v8 results in v21*/
            NewStatus(v8_give_v21);  break;
          case v23_dmd:      /*v8 results in v23*/
            NewStatus(v8_give_v23);  break;
          case v17_dmd:      /*v8 results in v17*/
            NewStatus(v8_give_v17);  break;
          case v29_dmd:      /*v8 results in v29*/
            NewStatus(v8_give_v29);  break;
          case v27_dmd:      /*v8 results in v27*/
            NewStatus(v8_give_v27);  break;
          default: /*no common capabilities found, cleardown*/ 
            Status= (int)v34_cleardown; break;
          }/*switch*/
        }/*if*/
        dmd= cleardown_dmd; return 1; /*stop receiver*/
      }/*switch*/
      break;
#if (_v34h_)
    case v34h_dmd: /*v34h receiver is active*/
      rc= dmd_retcode(vctx,v34hd_Demodulate(&v34Hx,&RxData[RxHandled],size,&handled));
      size-= handled; RxLength= size; RxHandled+= handled; 
      if (rc) return 1;
      break;
#endif
#if (_v34_|_v90d_|_v90a_)
    case v34_dmd: /*v34 receiver is active*/
    case v90a_dmd:
    case v90d_dmd:
      rc= dmd_retcode(vctx,v34_Demodulate(&v34Dx,&RxData[RxHandled],size,&handled));
      size-= handled; RxLength= size; RxHandled+= handled; 
      if (rc) return 1;
      break;
#endif
    case cleardown_dmd: /*empty receiver*/
    default:
      RxHandled+= size; size= 0; RxLength= 0;
      break;
    }/*switch*/
  }/*while*/

  return 0;
}/*vxxDemodulate*/


/*interface procedure implementation*/
int __fastcall v34_v8_Demodulate(v34_v8_Chan context, unsigned char *Input_Data,
                                 int Input_Data_Size, int *Processed) {
 FdxChan vctx= (FdxChan)context;
 int length, rc;
  SetMyFpuContext(&SavedFpu); /*switch FPU/MMX context*/
  *Processed= 0; Status&= ~(v8_CI_ANSam|v8_Flags);
#ifdef FDEBUG
if(StoreSamples&1) mbOutDebugRx(Input_Data,Input_Data_Size );
#endif
  for (;;) {
    /*demodulate block of buffered linearly coded samples*/
    while (RxLength>0) {
      rc= vxxDemodulate(vctx);
      if (rc) { /*Status change*/
        RestoreOldFpuContext(&SavedFpu); /*restore saved FPU/MMX context*/
        return Status;
      }/*if*/
    }/*while*/
    if (Input_Data_Size>0) {
      /*fill next buffer*/
      length= Input_Data_Size;
      if (length>_DmdBlockSize) length= _DmdBlockSize;
      (*RxCoder)(Input_Data,RxData,length); /*into linear scale*/
      RxHandled= 0; RxLength= length;
      /*update parameters*/
      *Processed+= length; Input_Data_Size-= length;
      Input_Data+= length;
      /*subtract echo*/
#if (_v34_|_v90d_|_v90a_)
      if (!(mode&(v34_v8_mode_recipient|v34_v8_mode_source)))
        (*EcLoadRxBlock)(&EcD,RxData,RxLength);
#ifdef FDEBUG
        if(StoreSamples&4) mbOutDebugRx((unsigned char*)RxData,RxLength<<1);
#endif
#endif
    }else { /*input buffer is empty*/
      break;
    }/*if*/
  }/*for*/

  RestoreOldFpuContext(&SavedFpu); /*restore saved FPU/MMX context*/
  return Status;

}/*v34_v8_Demodulate*/


     /**** upper layer ==> modem tranmitter data stream ****/

void __fastcall SetUserToLineStream(v34_v8_Chan context, FromUserToLine Stream) {
 FdxChan vctx= (FdxChan)context;
  fdx_User2Line= Stream;
#if (_v34_|_v90d_|_v90a_)
  if (mdm==v34_mdm) v34_SetUser2Line(&v34Dx,fdx_User2Line);
#endif
#if (_v34h_)
  if (mdm==v34h_mdm) v34hd_SetUser2Line(&v34Hx,fdx_User2Line,0);
#endif
}/*SetUserToLineStream*/

void __fastcall SetUserToAuxStream(v34_v8_Chan context, FromUserToLine Stream) {
 FdxChan vctx= (FdxChan)context;
  fdx_User2Aux= Stream;
#if (_v34_|_v90d_|_v90a_)
  if ((mode&v34_v8_mode_AuxChannel)&&(mdm==v34_mdm)) v34_SetUser2Aux(&v34Dx,fdx_User2Aux);
#endif
#if (_v34h_)
  if (mdm==v34h_mdm) v34hd_SetUser2Line(&v34Hx,fdx_User2Aux,1);
#endif
}/*SetUserToAuxStream*/


      /**** modem receiver ==> upper layer data stream ****/

void __fastcall SetLineToUserStream(v34_v8_Chan context, FromLineToUser Stream) {
 FdxChan vctx= (FdxChan)context;
  fdx_Line2User= Stream;
#if (_v34_|_v90d_|_v90a_)
  if (dmd==v34_dmd) v34_SetLine2User(&v34Dx,fdx_Line2User);
#endif
#if (_v34h_)
  if (dmd==v34h_dmd) v34hd_SetLine2User(&v34Hx,fdx_Line2User,0);
#endif
}/*SetLineToUserStream*/

void __fastcall SetAuxToUserStream(v34_v8_Chan context, FromLineToUser Stream) {
 FdxChan vctx= (FdxChan)context;
  fdx_Aux2User= Stream;
#if (_v34_|_v90d_|_v90a_)
  if ((mode&v34_v8_mode_AuxChannel)&&(dmd==v34_dmd)) v34_SetAux2User(&v34Dx,fdx_Aux2User);
#endif
#if (_v34h_)
  if (dmd==v34h_dmd) v34hd_SetLine2User(&v34Hx,fdx_Aux2User,1);
#endif
}/*SetAuxToUserStream*/


      /**** connection status ****/

void __fastcall v34_v8_ConnectionInfo(v34_v8_Chan context, int *Tx_Bit_Rate, int *Rx_Bit_Rate, int *Round_Trip_Delay, int *Aux) {
 FdxChan vctx= (FdxChan)context;
  *Rx_Bit_Rate= *Tx_Bit_Rate= 300; *Round_Trip_Delay= 500; *Aux= 0; /*default (v8) values*/
#if (_v34_|_v90d_|_v90a_)
  if ((mdm==v34_mdm)||(mdm==v90d_mdm)) v34_ConnectionInfo(&v34Dx,Tx_Bit_Rate,Rx_Bit_Rate,Round_Trip_Delay,Aux);
#endif
#if (_v34h_)
  if (mdm==v34h_mdm) {
    v34hd_ConnectionInfo(&v34Hx,Tx_Bit_Rate,Aux,Round_Trip_Delay);
    *Rx_Bit_Rate= *Tx_Bit_Rate;
  }/*if*/
#endif
}/*v34_v8_ConnectionInfo*/
  

      /**** local disconnect request ****/

void __fastcall v34_v8_ForceClearDown(v34_v8_Chan context) {
 FdxChan vctx= (FdxChan)context;
  mtbegin(2) mtstr("v34/v8. Cleardown requested") mtend 
  if ((mdm==v34_mdm)||(dmd==v34_dmd)) { /*v34 is active*/
#if (_v34_|_v90d_|_v90a_)
    v34_ForceClearDown(&v34Dx);
#endif
  }else { /*v34 not active, stop*/
    mdm= cleardown_mdm; dmd= cleardown_dmd; Status= v34_cleardown;
  }/*if*/
}/*v34_v8_ForceClearDown*/



      /**** init all ****/

int  v34_v8_Init(v34_v8_Chan context, int nMalloc, void *Upper_Id,
                           int Trace_Channel_Id, 
                           int v34_v8_mode,
                           unsigned max_desirable_rate,
                           int dBm,
                           int dBm_Max2,
                           int A_not_U_law) {

 FdxChan vctx;
 unsigned i;
  vctx= (FdxChan)context;
#ifdef FDEBUG
  CA_PRINTF("v34_v8 : malloced %d needed %d\n",nMalloc,sizeof(FdxDescr));
#endif
  if (nMalloc<sizeof(FdxDescr)) return 1;

  /*to overcome fritz!com settings*/
  dBm= 16; dBm_Max2= 28;
  if (max_desirable_rate>33600) max_desirable_rate= 44000;
  else                          max_desirable_rate= 33600;


  /*size check*/
  i= sizeof(FdxDescr); /*debug*/
/*if (sizeof(v34_v8_Descr)<i) return 1;*/

  /*select CPU using mode (int,float,MMX)*/
  SetCpuCapabilities(UseInt);
  SetMyFpuContext(&SavedFpu); /*switch FPU/MMX context*/
  /*trace message*/
  TxtChanNum= Trace_Channel_Id; /*trace channel Id*/
  mtbegin(2)
    mtstr("v34/v8. Init. Upper_Id,Trace_Channel,mode,max_desirable_rate,dBm,Law,CpuUse:")
    mtdwordH((unsigned)Upper_Id) mtdwordD(Trace_Channel_Id)
    mtdwordH(v34_v8_mode)
    mtdwordD(max_desirable_rate)
    mtdwordD(dBm)
    mtdwordD(dBm_Max2)
    mtdwordD(A_not_U_law)
    mtdwordD(CpuUse)
  mtend
  mtbegin(1) mtstr("v34/v8. Build date: ") mtstr(__DATE__) mtend

  /*fill channel descriptor fields*/
  mode= v34_v8_mode;            /*mode flags*/
  UpperId= Upper_Id;            /*upper layer Id*/
  Status= v8_in_progress;       /*connection status*/

  dBm= abs(dBm);                /*output power level*/
  if (dBm>21) dBm= 21;          /*v90 limit*/
  dBm_Max2= abs(dBm_Max2);      /*max v90 digital power level*/
  dBm_Max2--;
  if (dBm_Max2<0) dBm_Max2= 0;  /*v90 limit*/
  if (dBm_Max2>31) dBm_Max2= 31;/*v90 limit*/

  dBm0_mul= Alaw_dBm_table[dBm];
  Alaw= A_not_U_law;            /*CODEC type*/
  if (Alaw) { /*A law*/
    TxCoder= (TxCoderType)Lin2Alaws;
    RxCoder= (RxCoderType)Alaw2Lins;
  }else { /*u law*/
    dBm0_mul<<= 1;     /*ignore small difference in A/U power level*/
    TxCoder= (TxCoderType)Lin2Mlaws;
    RxCoder= (RxCoderType)Mlaw2Lins;
  }/*if*/
  dBm0_org= dBm0_mul;           /*save original scale factor*/
  RxLength= RxHandled= 0;       /*input buffer is empty*/

  /*initialization*/
  vxx_rx_Reset(&vxxRxD,TxtChanNum); /*reset QAM demodulator*/
  vxx_tx_Reset(&vxxTxD,TxtChanNum); /*reset QAM modulator*/
#if (_v34_|_v90d_|_v90a_)
  if (!(mode&(v34_v8_mode_recipient|v34_v8_mode_source)))
    EcInit(&EcD,Alaw,dBm0_mul<<3);  /*init echo canceller*/
#endif

  /*init v8, please correct set of capabities declared at v8 level*/

  i= 0; /*set of capabilities declared at v8 level*/
  if (mode&(v34_v8_mode_recipient|v34_v8_mode_source)) {
    /*half-duplex v34 (FAX) connection request*/
    int v8_call= 0;
    if (mode&v34_v8_mode_calling) v8_call= 1;
    if ((v8_call)&&(v34_v8_mode&v34_v8_mode_CI)) v8_call= 2;
#if (_v34h_)
    if (max_desirable_rate>33600) max_desirable_rate= 33600;

    if (((mode&v34_v8_mode_calling)&&(mode&v34_v8_mode_source)) ||
        (!(mode&v34_v8_mode_calling)&&(mode&v34_v8_mode_recipient))) i|= v8cap_T30_t;
    else i|= v8cap_T30_r;
    
    v8_Init(&v8Dx,&vxxRxD,&vxxTxD,v8_call,v8_capabilities(i),TxtChanNum);
    v34hd_Reset(&v34Hx,UpperId,&vxxRxD,&vxxTxD,max_desirable_rate,(v34_v8_mode&v34_v8_mode_control_2400),dBm,TxtChanNum);
    mdm= v8_mdm; dmd= v8_dmd; cmdm= same_mdm;
#else
    return 1;
#endif
  }else {
    /*v34/v90 full-duplex connection request*/
#if (_v34_|_v90d_|_v90a_)
    if (v34_v8_mode&v34_v8_mode_LAPM) i|= v8cap_LAPM; /*declare LAPM at the v8 level*/
#if ((_v90d_)||(_v90a_))
    if (max_desirable_rate>56000) max_desirable_rate= 56000;
#else
    if (max_desirable_rate>33600) max_desirable_rate= 33600;
#endif
#if (_v90d_)
    if ((max_desirable_rate>33600)&&(!(v34_v8_mode&v34_v8_mode_v90a))) i|= v8cap_v90_d;
#endif
#if (_v90a_)
    if ((max_desirable_rate>33600)&&(v34_v8_mode&v34_v8_mode_v90a)) i|= v8cap_v90_a;
#endif
    v8_Init(&v8Dx,&vxxRxD,&vxxTxD,mode&v34_v8_mode_calling,v8_capabilities(i),TxtChanNum);
    v34_Reset(&v34Dx,UpperId,&vxxRxD,&vxxTxD,&EcD,max_desirable_rate,dBm,dBm_Max2,A_not_U_law,TxtChanNum);
    mdm= v8_mdm; dmd= v8_dmd; cmdm= same_mdm;
#else
    return 1;
#endif
  }/*if*/

  /*restore saved FPU/MMX context*/
  RestoreOldFpuContext(&SavedFpu);

  return 0;
}/*v34_v8_Init*/


