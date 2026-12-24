/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_fdx.h                              */
/* Protocol: all full-duplex standards          */
/* Author: Vladimir Mints                       */
/* Comment: all supported standard/rate pairs   */
/*                                              */
/************************************************/
#ifndef __vxx_fdx__
#define __vxx_fdx__

#include "vxx_targ.h"

typedef enum {
/* 0*/ std_nil,
#if (_v21_)
/* 1*/ std_v21,
#endif
#if (_v23_)
/* 2*/ std_v23_600,
/* 3*/ std_v23_1200,
#endif
#if (_v22_)
/* 4*/ std_v22,
/* 5*/ std_v22bis,
#endif
#if (_v32_)
/* 6*/ std_v32qam_4800,
/* 7*/ std_v32qam_9600,
/* 8*/ std_v32bis_7200,
/* 9*/ std_v32tcm_9600,
/*10*/ std_v32bis_12000,
/*11*/ std_v32bis_14400,
#endif
#if (_v34_)
/*12*/ std_v34_2400,
/*13*/ std_v34_4800,
/*14*/ std_v34_7200,
/*15*/ std_v34_9600,
/*16*/ std_v34_12000,
/*17*/ std_v34_14400,
/*18*/ std_v34_16800,
/*19*/ std_v34_19200,
/*20*/ std_v34_21600,
/*21*/ std_v34_24000,
/*22*/ std_v34_26400,
/*23*/ std_v34_28800,
/*24*/ std_v34_31200,
/*25*/ std_v34_33600,
#endif
#if (_v90d_|_v90a_)
/*26*/ std_v90_28000,
/*27*/ std_v90_29333,
/*28*/ std_v90_30667,
/*29*/ std_v90_32000,
/*30*/ std_v90_33333,
/*31*/ std_v90_34667,
/*32*/ std_v90_36000,
/*33*/ std_v90_37333,
/*34*/ std_v90_38667,
/*35*/ std_v90_40000,
/*36*/ std_v90_41333,
/*37*/ std_v90_42667,
/*38*/ std_v90_44000,
/*39*/ std_v90_45333,
/*40*/ std_v90_46667,
/*41*/ std_v90_48000,
/*42*/ std_v90_49333,
/*43*/ std_v90_50667,
/*44*/ std_v90_52000,
/*45*/ std_v90_53333,
/*46*/ std_v90_54667,
/*47*/ std_v90_56000,
#endif
  std_max
} modem_std, modem_std_t;

#define misc_CallingMode            0x000001 /*1-calling, 0-answering */
#define misc_GuardTone550           0x000002 /*550Hz guard tone (v22bis only) */
#define misc_GuardTone1800          0x000004 /*1800Hz guard tone (v22bis only) */
#define misc_OnWrongQualityStop     0x000008 /*stop when demodulation quality is bad*/
#define misc_OnWrongQualityRetrain  0x000010 /*intiate retrtain when -----"------*/
#define misc_OnWrongQualityFallBack 0x000020 /*fallback when ------"------ (v32bis only)*/
#define misc_OnLongFallBackRetrain  0x000040 /*initiate retrain when renegotiations can't help*/
#define misc_CanSkipANS             0x000080 /*enable handshaking without ANS*/
#define misc_DisableANSinversions   0x000100 /*disables phase inversions in ANS*/
#define misc_FskReverse             0x000200 /*reverse FSK channel assignment*/
#define misc_v32bisConnection       0x000400 /*use v32bis protocol rather then v32 (for 4800,9600 bps)*/
#define misc_Ulaw                   0x000800 /*use U rather then A coding*/
#define misc_v8_LAPM                0x001000 /*declare LAPM at the v8 level*/
#define misc_v90aConnection         0x002000 /*use v90a rather then v90d*/

/*internal flags*/
#define misc_After_v8               0x010000 /* modem starts after succesfull v8 negotiations*/
#define misc_ANS_Absent             0x020000 /* Calling: v8 detects that ANS is absent*/
                                               /* Answering: ANS already sent by v8*/
#define misc_v22bisAfterAutomode    0x040000 /* Calling: USB1 alredy detected*/
                                               /* Answering: part of USB1 alredy sent and S1 is detected*/
#define misc_v22AfterAutomode       0x080000 /* Answering: part of USB1 alredy sent and SB1 is detected*/

/*default*/
#define mdm_misc_default  (misc_OnWrongQualityFallBack|misc_v32bisConnection|misc_OnLongFallBackRetrain)

#endif
