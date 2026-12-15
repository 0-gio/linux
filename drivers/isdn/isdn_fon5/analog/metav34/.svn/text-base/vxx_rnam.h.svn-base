/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_rnam.h                             */
/* Protocol: v8,v21,v22,v22bis,v32,v32bis,v34   */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Vladimir Mints                       */
/*                                              */
/************************************************/

#ifndef __vxx_rx_Names__
#define __vxx_rx_Names__

/*processor dependend entry point*/
#define Demodulate      RxChan->_Demodulate
/*echo canceller*/
#define EcCx            RxChan->_EcCx
/*status*/
#define RxSamNum        RxChan->_RxSamNum
#define RxBlockOffset   RxChan->_RxBlockOffset
#define Rx_Status       RxChan->_Rx_Status
#define std             RxChan->_std
#define EF              RxChan->_EF
#define mode            RxChan->_mode
#define SymCnt          RxChan->_SymCnt
#define GoodCnt         RxChan->_GoodCnt
/*interpolator*/
#define Int_Order       RxChan->_Int_Order
#define Int_Phase       RxChan->_Int_Phase
#define Int_Di          RxChan->_Int_Di
#define Icm             RxChan->_Icm
#define Dcm             RxChan->_Dcm
#define Cnt3            RxChan->_Cnt3
#define Mod3            RxChan->_Mod3
#define Pr_Sam          RxChan->_Pr_Sam
#define Pre_K           RxChan->_Pre_K
/*BECM*/
#define TimPhaseErr     RxChan->_TimPhaseErr
#define TK1             RxChan->_TK1
#define TK2             RxChan->_TK2
#define Tsum            RxChan->_Tsum
#define BECM_delay      RxChan->_BECM_delay
/*carrier DPLL*/
#define Dp2             RxChan->_Dp2
#define Dp2S            RxChan->_Dp2S
#define Dp1L            RxChan->_Dp1L
/*phase splitter*/
#define Spl_Order       RxChan->_Spl_Order
#define Spl_Di          RxChan->_Spl_Di
#define Carrier         RxChan->_Carrier
#define Car_Step        RxChan->_Car_Step
#define Tap_To_Adapt    RxChan->_Tap_To_Adapt
/*slicer*/
#define Re              RxChan->_Re
#define Im              RxChan->_Im
#define Dp_Re           RxChan->_Dp_Re
#define Dp_Im           RxChan->_Dp_Im
#define Odd_Re          RxChan->_Odd_Re
#define Odd_Im          RxChan->_Odd_Im
#define MeanAmpl        RxChan->_MeanAmpl
#define MeanErr         RxChan->_MeanErr
#define MeanErr1        RxChan->_MeanErr1
#define MaxErr          RxChan->_MaxErr
#define Pr_Re           RxChan->_Pr_Re
#define Pr_Im           RxChan->_Pr_Im
#define Old_Re          RxChan->_Old_Re
#define Old_Im          RxChan->_Old_Im
/*data processing*/
#define Acceptor        RxChan->_Acceptor
#define AcceptorChan    RxChan->_AcceptorChan
/*DFT*/
#define dftc            RxChan->_dftc
/*FSK*/
#define Spl_TDL_fsk     RxChan->_Spl_TDL_fsk
#define fsk_h1          RxChan->_fsk_h1
#define fsk_h2          RxChan->_fsk_h2
#define fsk_bit         RxChan->_fsk_bit
#define fsk_debounce    RxChan->_fsk_debounce
/*2-nd phase splitter*/
#define Carrier1        RxChan->_Carrier1
#define Car_Step1       RxChan->_Car_Step1
#define Ch2_Re          RxChan->_Ch2_Re
#define Ch2_Im          RxChan->_Ch2_Im
#define Pr_Ch2_Re       RxChan->_Pr_Ch2_Re
#define Pr_Ch2_Im       RxChan->_Pr_Ch2_Im
 
  /*** specific for float implementation ***/
/*interpolator*/
#define Int_TDL_float RxChan->_VxxRxData.VxxRxf._Int_TDL_float
#define Int_h_float   RxChan->_VxxRxData.VxxRxf._Int_h_float
/*AGC*/
#define Scalef        RxChan->_VxxRxData.VxxRxf._Scalef
#define Gainf         RxChan->_VxxRxData.VxxRxf._Gainf
#define Gainf_Update  RxChan->_VxxRxData.VxxRxf._Gainf_Update
#define Gainf_Norm    RxChan->_VxxRxData.VxxRxf._Gainf_Norm
#define Gainf_S       RxChan->_VxxRxData.VxxRxf._Gainf_S
#define Gainf_Up      RxChan->_VxxRxData.VxxRxf._Gainf_Up
#define Gainf_Down    RxChan->_VxxRxData.VxxRxf._Gainf_Down
#define Gainf_Limit   RxChan->_VxxRxData.VxxRxf._Gainf_Limit
/*BECM*/
#define Asf           RxChan->_VxxRxData.VxxRxf._Asf
#define Acf           RxChan->_VxxRxData.VxxRxf._Acf
#define A40f          RxChan->_VxxRxData.VxxRxf._A40f
#define Clf           RxChan->_VxxRxData.VxxRxf._Clf
#define m1lf          RxChan->_VxxRxData.VxxRxf._m1lf
#define m2lf          RxChan->_VxxRxData.VxxRxf._m2lf
#define m3lf          RxChan->_VxxRxData.VxxRxf._m3lf
#define m4lf          RxChan->_VxxRxData.VxxRxf._m4lf
#define Chf           RxChan->_VxxRxData.VxxRxf._Chf
#define m1hf          RxChan->_VxxRxData.VxxRxf._m1hf
#define m2hf          RxChan->_VxxRxData.VxxRxf._m2hf
#define m3hf          RxChan->_VxxRxData.VxxRxf._m3hf
#define m4hf          RxChan->_VxxRxData.VxxRxf._m4hf
#define Ccf           RxChan->_VxxRxData.VxxRxf._Ccf
#define m1cf          RxChan->_VxxRxData.VxxRxf._m1cf
#define m2cf          RxChan->_VxxRxData.VxxRxf._m2cf
#define m3cf          RxChan->_VxxRxData.VxxRxf._m3cf
#define m4cf          RxChan->_VxxRxData.VxxRxf._m4cf
/*nonlinear decoder*/
#define InvEmeanf     RxChan->_VxxRxData.VxxRxf._InvEmeanf
/*phase splitter*/
#define chf           RxChan->_VxxRxData.VxxRxf._chf
#define shf           RxChan->_VxxRxData.VxxRxf._shf
#define Spl_TDL_float RxChan->_VxxRxData.VxxRxf._Spl_TDL_float
#define EQU_mf_Normal RxChan->_VxxRxData.VxxRxf._EQU_mf_Normal
#define EQU_mf        RxChan->_VxxRxData.VxxRxf._EQU_mf
/*2-nd phase spitter*/
#define chf1          RxChan->_VxxRxData.VxxRxf._chf1
#define shf1          RxChan->_VxxRxData.VxxRxf._shf1
/*symbol rate equalizer*/
#define Crf           RxChan->_VxxRxData.VxxRxf._Crf
#define Cif           RxChan->_VxxRxData.VxxRxf._Cif
#define Yrf           RxChan->_VxxRxData.VxxRxf._Yrf
#define Yif           RxChan->_VxxRxData.VxxRxf._Yif

  /*** specific for MMX implementation ***/
/*interpolator*/
#define Int_TDL_mmx      RxChan->_VxxRxData.VxxRxx._Int_TDL_mmx
#define Int_TDL_mmx_area RxChan->_VxxRxData.VxxRxx._Int_TDL_mmx_area
#define Int_h_mmx        RxChan->_VxxRxData.VxxRxx._Int_h_mmx
/*AGC*/
#define Scalex        RxChan->_VxxRxData.VxxRxx._Scalex
#define Gainx         RxChan->_VxxRxData.VxxRxx._Gainx
#define Gainx_Scale   RxChan->_VxxRxData.VxxRxx._Gainx_Scale
#define Gainx_Update  RxChan->_VxxRxData.VxxRxx._Gainx_Update
#define Gainx_Norm    RxChan->_VxxRxData.VxxRxx._Gainx_Norm
#define Gainx_S       RxChan->_VxxRxData.VxxRxx._Gainx_S
#define Gainx_Up      RxChan->_VxxRxData.VxxRxx._Gainx_Up
#define Gainx_Down    RxChan->_VxxRxData.VxxRxx._Gainx_Down
#define Gainx_Limit   RxChan->_VxxRxData.VxxRxx._Gainx_Limit
/*BECM*/
#define Asx           RxChan->_VxxRxData.VxxRxx._Asx
#define Acx           RxChan->_VxxRxData.VxxRxx._Acx
#define A40x          RxChan->_VxxRxData.VxxRxx._A40x
#define Clx           RxChan->_VxxRxData.VxxRxx._Clx
#define m1lx          RxChan->_VxxRxData.VxxRxx._m1lx
#define m2lx          RxChan->_VxxRxData.VxxRxx._m2lx
#define m3lx          RxChan->_VxxRxData.VxxRxx._m3lx
#define m4lx          RxChan->_VxxRxData.VxxRxx._m4lx
#define Chx           RxChan->_VxxRxData.VxxRxx._Chx
#define m1hx          RxChan->_VxxRxData.VxxRxx._m1hx
#define m2hx          RxChan->_VxxRxData.VxxRxx._m2hx
#define m3hx          RxChan->_VxxRxData.VxxRxx._m3hx
#define m4hx          RxChan->_VxxRxData.VxxRxx._m4hx
#define Ccx           RxChan->_VxxRxData.VxxRxx._Ccx
#define m1cx          RxChan->_VxxRxData.VxxRxx._m1cx
#define m2cx          RxChan->_VxxRxData.VxxRxx._m2cx
#define m3cx          RxChan->_VxxRxData.VxxRxx._m3cx
#define m4cx          RxChan->_VxxRxData.VxxRxx._m4cx
/*nonlinear decoder*/
#define InvEmeanx     RxChan->_VxxRxData.VxxRxx._InvEmeanx
/*phase splitter*/
#define chx16            RxChan->_VxxRxData.VxxRxx._chx16
#define chx16_area       RxChan->_VxxRxData.VxxRxx._chx16_area
#define shx16            RxChan->_VxxRxData.VxxRxx._shx16
#define shx16_area       RxChan->_VxxRxData.VxxRxx._shx16_area
#define chx32            RxChan->_VxxRxData.VxxRxx._chx32
#define chx32_area       RxChan->_VxxRxData.VxxRxx._chx32_area
#define shx32            RxChan->_VxxRxData.VxxRxx._shx32
#define shx32_area       RxChan->_VxxRxData.VxxRxx._shx32_area
#define Spl_TDL_mmx      RxChan->_VxxRxData.VxxRxx._Spl_TDL_mmx
#define Spl_TDL_mmx_area RxChan->_VxxRxData.VxxRxx._Spl_TDL_mmx_area
#define EQU_mx_Normal    RxChan->_VxxRxData.VxxRxx._EQU_mx_Normal
#define EQU_mx           RxChan->_VxxRxData.VxxRxx._EQU_mx
/*2-nd phase splitter*/
#define chx1          RxChan->_VxxRxData.VxxRxx._chx1
#define shx1          RxChan->_VxxRxData.VxxRxx._shx1
/*symbol rate equalizer*/
#define Crx16         RxChan->_VxxRxData.VxxRxx._Crx16
#define Crx32         RxChan->_VxxRxData.VxxRxx._Crx32
#define Cix16         RxChan->_VxxRxData.VxxRxx._Cix16
#define Cix32         RxChan->_VxxRxData.VxxRxx._Cix32
#define Yrx           RxChan->_VxxRxData.VxxRxx._Yrx
#define Yix           RxChan->_VxxRxData.VxxRxx._Yix
/*MMX descriptors*/
#define IntMmxParam   RxChan->_VxxRxData.VxxRxx.IntMmxData
#define SplMmxParam   RxChan->_VxxRxData.VxxRxx.SplMmxData
#define Spl2MmxParam  RxChan->_VxxRxData.VxxRxx.Spl2MmxData

  /*** specific for int implementation ***/
/*interpolator*/
#define Int_TDL_int   RxChan->_VxxRxData.VxxRxi._Int_TDL_int
#define Int_h_int     RxChan->_VxxRxData.VxxRxi._Int_h_int
/*AGC*/
#define Scalei        RxChan->_VxxRxData.VxxRxi._Scalei
#define Gaini         RxChan->_VxxRxData.VxxRxi._Gaini
#define Gaini_Scale   RxChan->_VxxRxData.VxxRxi._Gaini_Scale
#define Gaini_Update  RxChan->_VxxRxData.VxxRxi._Gaini_Update
#define Gaini_Norm    RxChan->_VxxRxData.VxxRxi._Gaini_Norm
#define Gaini_S       RxChan->_VxxRxData.VxxRxi._Gaini_S
#define Gaini_Up      RxChan->_VxxRxData.VxxRxi._Gaini_Up
#define Gaini_Down    RxChan->_VxxRxData.VxxRxi._Gaini_Down
#define Gaini_Limit   RxChan->_VxxRxData.VxxRxi._Gaini_Limit
/*BECM*/
#define TtAgc         RxChan->_VxxRxData.VxxRxi._TtAgc
#define Asi           RxChan->_VxxRxData.VxxRxi._Asi
#define Aci           RxChan->_VxxRxData.VxxRxi._Aci
#define A40i          RxChan->_VxxRxData.VxxRxi._A40i
#define Cli           RxChan->_VxxRxData.VxxRxi._Cli
#define m1li          RxChan->_VxxRxData.VxxRxi._m1li
#define m2li          RxChan->_VxxRxData.VxxRxi._m2li
#define m3li          RxChan->_VxxRxData.VxxRxi._m3li
#define m4li          RxChan->_VxxRxData.VxxRxi._m4li
#define Chi           RxChan->_VxxRxData.VxxRxi._Chi
#define m1hi          RxChan->_VxxRxData.VxxRxi._m1hi
#define m2hi          RxChan->_VxxRxData.VxxRxi._m2hi
#define m3hi          RxChan->_VxxRxData.VxxRxi._m3hi
#define m4hi          RxChan->_VxxRxData.VxxRxi._m4hi
#define Cci           RxChan->_VxxRxData.VxxRxi._Cci
#define m1ci          RxChan->_VxxRxData.VxxRxi._m1ci
#define m2ci          RxChan->_VxxRxData.VxxRxi._m2ci
#define m3ci          RxChan->_VxxRxData.VxxRxi._m3ci
#define m4ci          RxChan->_VxxRxData.VxxRxi._m4ci
/*nonlinear decoder*/
#define InvEmeani     RxChan->_VxxRxData.VxxRxi._InvEmeani
/*phase splitter*/
#define chi16         RxChan->_VxxRxData.VxxRxi._chi16
#define shi16         RxChan->_VxxRxData.VxxRxi._shi16
#define chi32         RxChan->_VxxRxData.VxxRxi._chi32
#define shi32         RxChan->_VxxRxData.VxxRxi._shi32
#define Spl_TDL_int   RxChan->_Spl_TDL_fsk /*for int only implementation*/
#define EQU_mi_Normal RxChan->_VxxRxData.VxxRxi._EQU_mi_Normal
#define EQU_mi        RxChan->_VxxRxData.VxxRxi._EQU_mi
/*2-nd phase splitter*/
#define chi1          RxChan->_VxxRxData.VxxRxi._chi1
#define shi1          RxChan->_VxxRxData.VxxRxi._shi1
/*symbol rate equalizer*/
#define Cri16         RxChan->_VxxRxData.VxxRxi._Cri16
#define Cri32         RxChan->_VxxRxData.VxxRxi._Cri32
#define Cii16         RxChan->_VxxRxData.VxxRxi._Cii16
#define Cii32         RxChan->_VxxRxData.VxxRxi._Cii32
#define Yri           RxChan->_VxxRxData.VxxRxi._Yri
#define Yii           RxChan->_VxxRxData.VxxRxi._Yii

#endif
