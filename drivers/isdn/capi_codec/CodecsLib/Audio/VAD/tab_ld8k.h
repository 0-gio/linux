#ifndef TAB_LD8K_H_INCLUDED
#define TAB_LD8K_H_INCLUDED
/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/

#include "../G.729.a/tab_ld8a.h"

#define b140_0	 1899	/*b140[0]*/
#define b140_1	-3798	/*b140[1]*/
#define b140_2	 1899	/*b140[2]*/
#define a140_1	 7807	/*a140[1]*/
#define a140_2	-3733	/*a140[2]*/

extern const Word16 SHLIB_LOCAL_SYMBOL lag_h_G729B[M+2];
extern const Word16 SHLIB_LOCAL_SYMBOL lag_l_G729B[M+2];
extern const Word16 SHLIB_LOCAL_SYMBOL table[65];
extern const Word16 SHLIB_LOCAL_SYMBOL slope[64];
#if NEVER_USE_THIS
	extern const Word16 SHLIB_LOCAL_SYMBOL table2[64];
#endif /* NEVER_USE_THIS*/
extern const Word16 SHLIB_LOCAL_SYMBOL slope_cos[64];
#if NEVER_USE_THIS
	extern const Word16 SHLIB_LOCAL_SYMBOL slope_acos[64];
#endif /* NEVER_USE_THIS*/
extern const Word16 SHLIB_LOCAL_SYMBOL lspcb1[NC0][M];
extern const Word16 SHLIB_LOCAL_SYMBOL lspcb2[NC1][M];
extern /*const*/ Word16 fg[2][MA_NP][M];
extern const Word16 SHLIB_LOCAL_SYMBOL fgAnnA[2][M][MA_NP];

#if NEVER_USE_THIS
	extern const Word16 SHLIB_LOCAL_SYMBOL fg_sum[2][M];
#endif /* NEVER_USE_THIS*/
extern const Word16 SHLIB_LOCAL_SYMBOL fg_sum_inv[2][M];
extern const Word16 SHLIB_LOCAL_SYMBOL grid_G729B[GRID_POINTS+1];
extern const Word16 SHLIB_LOCAL_SYMBOL freq_prev_reset[M];
extern const Word16 SHLIB_LOCAL_SYMBOL inter_3[FIR_SIZE_ANA];
extern const Word16 SHLIB_LOCAL_SYMBOL inter_3l[FIR_SIZE_SYN];
extern const Word16 SHLIB_LOCAL_SYMBOL pred[4];
#if NEVER_USE_THIS
	extern const Word16 SHLIB_LOCAL_SYMBOL gbk1[NCODE1][2];
	extern const Word16 SHLIB_LOCAL_SYMBOL gbk2[NCODE2][2];
#endif /* NEVER_USE_THIS*/

extern const Word16 SHLIB_LOCAL_SYMBOL map1[NCODE1];
extern const Word16 SHLIB_LOCAL_SYMBOL map2[NCODE2];
extern const Word16 SHLIB_LOCAL_SYMBOL coef[2][2];
extern Word32 SHLIB_LOCAL_SYMBOL L_coef[2][2];
extern const Word16 SHLIB_LOCAL_SYMBOL thr1[NCODE1-NCAN1];
extern const Word16 SHLIB_LOCAL_SYMBOL thr2[NCODE2-NCAN2];
extern const Word16 SHLIB_LOCAL_SYMBOL imap1[NCODE1];
extern const Word16 SHLIB_LOCAL_SYMBOL imap2[NCODE2];
extern const Word16 SHLIB_LOCAL_SYMBOL tab_hup_s[SIZ_TAB_HUP_S];
extern const Word16 SHLIB_LOCAL_SYMBOL tab_hup_l[SIZ_TAB_HUP_L];
extern const Word16 SHLIB_LOCAL_SYMBOL b100[3];
extern const Word16 SHLIB_LOCAL_SYMBOL a100[3];
extern const Word16 SHLIB_LOCAL_SYMBOL b140[3];
extern const Word16 SHLIB_LOCAL_SYMBOL a140[3];
extern const Word16 SHLIB_LOCAL_SYMBOL bitsno[PRM_SIZE];
extern const Word16 SHLIB_LOCAL_SYMBOL bitsno2[4]; 
extern const Word16 SHLIB_LOCAL_SYMBOL tabpow[33];
extern const Word16 SHLIB_LOCAL_SYMBOL tabsqr[49];
extern const Word16 SHLIB_LOCAL_SYMBOL tab_zone[PIT_MAX+L_INTERPOL-1];



#endif /* TAB_LD8K_H_INCLUDED*/
