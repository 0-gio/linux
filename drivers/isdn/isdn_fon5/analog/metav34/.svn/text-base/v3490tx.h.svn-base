/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v3490tx.h                              */
/* Protocol: v34,v90                            */
/* Author: Vladimir Mints                       */
/* Comment: v34,v90 transmitter/receiver common */
/*  definitions and data types                  */
/************************************************/

#ifndef __v3490tx__
#define __v3490tx__

#include "mtrace.h"
#include "cpu_spec.h"
#include "vxx_type.h"
#include "v34_base.h"
#include "vxx_code.h"
#if (_v90a_)
#include "v90dcdr.h"
#endif
#include "scram.h"
#include "vxx_tx.h"
#include "vxx_rx.h"
#include "vxx_rxsc.h"
#include "l_analys.h"
#include "ec.h"
#include "hdlc_crc.h"
#include "mtfstub.h"

#define TxtChanNum v34Cx->_TxtTraceChan
#define ScrChanNum TxtChanNum

#include "tracer.h"

typedef unsigned short word; /*very popular type*/

    /*samples number in trace (DEBUG only)*/
#if 0
#ifdef _DEBUG
#undef  mtbegin
#define mtbegin(p) mtbeginex(p,TxtChanNum) mtdwordD(TxSamNum) mtdwordD(RxSamNum)
#undef  mtbeg
#define mtbeg(p)   mtbeginex(p,TxtChanNum) mtdwordD(TxSamNum) mtdwordD(RxSamNum)
#endif
#endif
    /*global definitions*/
#define MaxSndRcvBalance (36u*8u)  /*desired reply delay*/
/*Each reply must be delayed to gurantee constant reply time idependent from
  i/o block alignment. Constant reply time is strongly required by some modems.
  In the MetaModem environment any input request may be delayed up to length
  (in time) of the input block (event may be located at the begining of block
  but we start block processing after receiving full block). Any output event
  may be also delayed.
  MetaModem maintains reply delay time automatically.
  This parameters gives min possible value of this delay in samples.
  Ideal value of this parameter for v34 is 40 mlsec (40*8 samples).
  In real life we must take into consideration:
  - additional delays within filters' TDL and hadrware (upper limit)
  - i/o buffering (size and number of i/o buffers) (lower limit)
  It is possible to set this value greater then 40 mlsec. In this case remote
  modem won't correctly calculate far echo delay (far echo delay != round trip delay)
  and cancell far echo. This won't disable normal work (if far echo is small enough).
  This configuration may cause a problem when either a) far echo isn't small
  or b) remote modem calculates both far and near echo delay on the base of round
  trip delay (we have never faced with such modem).
*/

#define MyTRN1size8000 12000u /*TRN1 length in 8kHz samples*/
#define MyTRN1sizeBauds       (((MyTRN1size8000*TxBaudSec)+4000u)/8000u)

 /*bps limits for all baud rates (implementation restrictions)*/
#define baud_2400_limit bit_21600
#define baud_3000_limit bit_26400
#define baud_3200_limit bit_31200
#define baud_3429_limit bit_31200

 /*INFO1 exchange gives projected max bit rate
   If Use_INFO1_Tx_Limit!=0 then we use min(this speed,MP speed) to
   select tx speed. This is compatible with all modems but may results
   in start at very low tx bit rate (follwed by rate renegotiation(s)).
   If Use_INFO1_Tx_Limit==0 we ignore this value and use data from MP
   frames to select tx bit rate. This gives fast start but may results
   in incompatibility with some modems
 */
#define Use_INFO1_Tx_Limit  0

    /*names*/

/*FlagSet fields*/
#define TxTrain4          0x0001  /*use 4-points train else 16-points*/
#define TxNonlinear       0x0002  /*use nonlinear encoder else not*/
#define TxExpanded        0x0004  /*use expanded shaping else not*/
#define RxTrain4          0x0008  /*use 4-points train else 16-points*/
#define RxNonlinear       0x0010  /*use nonlinear decoder else not*/
#define RxExpanded        0x0020  /*use expanded shaping else not*/
#define ClearDownRequest  0x0040  /*ClearDown in progress*/
#define RetrainInProgress 0x0080  /*retrain rather the initial handshaking*/
#define RateInProgress    0x0100  /*rate renegotiations in progress*/
#define Alaw              0x0200  /*use A rathet then u law (v90)*/
#define v90               0x0400  /*v90 connection rather then v34 mode of v90*/
#define v90a              0x0800  /*we are v90 analogue*/
#define v90d              0x1000  /*we are v90 digital*/
#define UseAuxChannel     0x2000  /*auxiliary channel is used*/

/*FlagSet2 fields*/
#define with_DIL          0x0001  /*v90d must generate DIL*/
#define v34_InitTrain4    0x0002  /*v34 handshaking constellation size*/
#define v90a_InitTrain4   0x0004  /*v90a handshaking constellation size = 4 else 16*/
#define v90a_RateTrain4   0x0008  /*v90a rate constellation size = 4 else 16*/
#define silence_request   0x0010  /*v90 rate renegotiation with silence*/
#define MP_CP_received    0x0020  /*MP/CP received*/
#define MPp_CPp_received  0x0040  /*MP'/CP' received*/
#define MP_CP_transmitted 0x0080  /*at least one MP_CP has been transmitted*/
#define CPs_sent          0x0100  /*rate with silence flag*/
#define RequestAuxChannel 0x0200  /*auxiliary channel is requested*/
#define Bit28_Sent        0x0400  /*phase 2 flag*/

/*FlagSet operations*/
#define fon(x)   (FlagSet&(x))
#define foff(x)  (!(FlagSet&(x)))
#define fset(x)  FlagSet|= (x)
#define fclr(x)  FlagSet&= ~(x)

/*FlagSet2 operations*/
#define f2on(x)   (FlagSet2&(x))
#define f2off(x)  (!(FlagSet2&(x)))
#define f2set(x)  FlagSet2|= (x)
#define f2clr(x)  FlagSet2&= ~(x)

/*names within channel context descriptor*/
#define FlagSet      v34Cx->_FlagSet
#define FlagSet2     v34Cx->_FlagSet2
#define UpperId      v34Cx->_UpperId
#define dBm          v34Cx->_dBm
#define dBm_Max2     v34Cx->_dBm_Max2
#define dBm_Red      v34Cx->_dBm_Red
/*Tx names redefinition*/
#define CallSide     v34Cx->_CallSide
#define vxxTx        v34Cx->_vxxTx
#define vxxRx        v34Cx->_vxxRx
#define EcCx         v34Cx->_EcCx
#define User2Line    v34Cx->_User2Line
#define User2Aux     v34Cx->_User2Aux
#define Line2User    v34Cx->_Line2User
#define Aux2User     v34Cx->_Aux2User
#define TxHsSeg      v34Cx->_TxHsSeg
#define TxHsCnt      v34Cx->_TxHsCnt
#define TxCp         v34Cx->_TxCp
#define TxGo         v34Cx->_TxGo
#define TxGoDelay    v34Cx->_TxGoDelay
#define TxRet        v34Cx->_TxRet
#define Tx_Caps      v34Cx->_Tx_Caps
#define TxDataSize   v34Cx->_TxDataSize
#define TxDataInd    v34Cx->_TxDataInd
#define TxFrame      v34Cx->_TxFrame
#define v34Ex        v34Cx->_Ex._v34Ex
#define v90Ex        v34Cx->_Ex._v90Ex
#define SndRcvBalance v34Cx->_SndRcvBalance
#define TxEcMark     v34Cx->_TxEcMark
#define TxBaudRate   v34Cx->_TxBaudRate
#define TxBitRate    v34Cx->_TxBitRate
#define TxMdLength   v34Cx->_TxMdLength
#define TxMdBauds    v34Cx->_TxMdBauds
#define TxBaudSec    v34Cx->_TxBaudSec
#define MyTRN1size   v34Cx->_MyTRN1size
#define TxCarrierFreq v34Cx->_TxCarrierFreq
#define TxScrm       v34Cx->_TxScrm
#define TxTrellis    v34Cx->_TxTrellis
#define TxRateMask   v34Cx->_TxRateMask
#define TxUserRateMask v34Cx->_TxUserRateMask
#define TxUserBpsLimit v34Cx->_TxUserBpsLimit
#define TxBitBuf     v34Cx->_TxBitBuf
#define TxBitLen     v34Cx->_TxBitLen
#define Txh1r        v34Cx->_Txh1r
#define Txh1i        v34Cx->_Txh1i
#define Txh2r        v34Cx->_Txh2r
#define Txh2i        v34Cx->_Txh2i
#define Txh3r        v34Cx->_Txh3r
#define Txh3i        v34Cx->_Txh3i


/*Rx names redefinition*/
#define RxHsSeg      v34Cx->_RxHsSeg
#define RxHsCnt      v34Cx->_RxHsCnt
#define RxHsCnt2     v34Cx->_RxHsCnt2
#define RxHsCnt3     v34Cx->_RxHsCnt3
#define RxRaiseCnt   v34Cx->_RxRaiseCnt
#define RxHsAmpl     v34Cx->_RxHsAmpl
#define RxGainEstim  v34Cx->_RxGainEstim
#define RxCp         v34Cx->_RxCp
#define RxRet        v34Cx->_RxRet
#define RxDpskSr     v34Cx->_RxDpskSr
#define RxDataSr     v34Cx->_RxDataSr
#define RxBitLen     v34Cx->_RxBitLen
#define Rx_Caps      v34Cx->_Rx_Caps
#define RxDataSize   v34Cx->_RxDataSize
#define RxDataInd    v34Cx->_RxDataInd
#define RxFrame      v34Cx->_RxFrame
#define last_CP_MP   v34Cx->_last_CP_MP
#define size_CP_MP   v34Cx->_size_CP_MP
#define RxGoDelay    v34Cx->_RxGoDelay
#define RxRTD600     v34Cx->_RxRTD600
#define RxRTD3600    v34Cx->_RxRTD3600
#define RxRTD8000    v34Cx->_RxRTD8000
#define RxRTD        v34Cx->_RxRTD
#define RxEcMark     v34Cx->_RxEcMark
#define RxEchoDelay  v34Cx->_RxEchoDelay
#define RxRateMask   v34Cx->_RxRateMask
#define v34Dx        v34Cx->_v34Dx
#define TxRxBaudDiffs v34Cx->_TxRxBaudDiffs
#define RxBaudRate   v34Cx->_RxBaudRate
#define RxBitRate    v34Cx->_RxBitRate
#define RxBestBitRate v34Cx->_RxBestBitRate
#define RxBitRateLimit v34Cx->_RxBitRateLimit
#define UserBitRateLimit v34Cx->_UserBitRateLimit
#define RxMdLength   v34Cx->_RxMdLength
#define RxBaudSec    v34Cx->_RxBaudSec
#define RxCarrierFreq v34Cx->_RxCarrierFreq
#define RxScrm       v34Cx->_RxScrm
#define Rs_Re        v34Cx->_Rs_Re
#define Rs_Im        v34Cx->_Rs_Im
#define Bind         v34Cx->_Bind
#define Btrc         v34Cx->_Btrc
#define hsize        v34Cx->_hsize
#define sch          v34Cx->_sch
#define ssh          v34Cx->_ssh
#define RxTrellis    v34Cx->_RxTrellis
#define Uinfo        v34Cx->_Uinfo
#define tsum         v34Cx->_tsum
#define Rx_b         v34Cx->_Rx_b
/*DFT service names*/
#define dftpc        RxChan->_dftc
#define Ampls        RxChan->_dftc.value
#define Ampls5Hz     RxChan->_dftc.value5Hz
/*vxxRx fields*/
#define EF           RxChan->_EF
#define ReVal        RxChan->_Re
#define ImVal        RxChan->_Im
#define Dp_Re        RxChan->_Dp_Re
#define Dp_Im        RxChan->_Dp_Im
#define Odd_Re       RxChan->_Odd_Re
#define Odd_Im       RxChan->_Odd_Im
#define Pr_Re        RxChan->_Pr_Re
#define Pr_Im        RxChan->_Pr_Im
#define Old_Re       RxChan->_Old_Re
#define Old_Im       RxChan->_Old_Im
#define Gainf        RxChan->_VxxRxData.VxxRxf._Gainf
#define Carrier      RxChan->_Carrier
#define MaxRe        RxChan->_Max_Re
#define MaxIm        RxChan->_Max_Im
#define MeanErr      RxChan->_MeanErr
#define MeanErr1     RxChan->_MeanErr1
#define Dt2          RxChan->_Dt2
#define RxSamNum     v34Cx->_vxxRx->_RxSamNum
#define RxBlockOffset v34Cx->_vxxRx->_RxBlockOffset
#define MeanAmpl     RxChan->_MeanAmpl
#define Tsum         RxChan->_Tsum
#define TK1          RxChan->_TK1
#define TK2          RxChan->_TK2
#define Mod3         RxChan->_Mod3

/*vxxTx fields*/
#define TxSamNum     v34Cx->_vxxTx->_TxSamNum


      /*internal v34,v90 procedures used by both transmitter and receiver*/

#define bps2caps(bps) (((((unsigned)bps)>>1u)+1u)<<12u);
/*bps => caps decoding*/

void __fastcall Fill_INFO1c(v34Chan v34Cx);
/*fill INFO1c frame*/

void __fastcall Fill_INFO1a(v34Chan v34Cx);
/*fill INFO1a frame*/

/*precoder estimation procedure, returns max gain or 0*/
int __fastcall EstimatePrecoder(short *ph);

v34_bit_rates __fastcall BpsLimit(v34_baud_rates rx_baud, v34_bit_rates rx_bit);
/*correct selected bit rate according to implementation restrictions*/

void __fastcall SetTxRxParameters(v34Chan v34Cx);
/*invoked after INFO1 echange to set negotiated parameters*/

int __fastcall BestBps(card32 RateMask, v34_bit_rates desirable);
/*select highest bit rate from set of supported (as v34_bit_rates constant) or
  -1 when no common speeds found
*/

unsigned __fastcall v90_drn2bps(int drn, int CP_not_CPt);
/*convert drn (v90 rate index) into bps*/

#endif
