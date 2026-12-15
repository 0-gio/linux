/*
   ITU-T G.729 Speech Coder ANSI-C Source Code
   Version 3.3    Last modified: December 26, 1995

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies
   All rights reserved.
*/

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <stdio.h>
#include <memory.h>
#endif

#include "typedef.h"
#include "../basop.h"
#include "../basop.h"

#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k.h"
#include "tab_ld8k.h"

static void Lsp_prev_compose_AnnA_opt(
  const Word16 lsp_ele[],				/* (i) Q13 : LSP vectors                 */
  Word16 lsp[],							/* (o) Q13 : quantized LSP parameters    */
  /*const*/ Word16 freq_prev[MA_NP][M],        /* (i) Q13 : previous LSP vector         */
  int mode
);


void Lsp_get_quant_AnnA_opt(	/* used for VAD or DTX*/
  int code0,          			  /* (i)     : selected code of first stage  */
  int code1,          			  /* (i)     : selected code of second stage */
  int code2,          			  /* (i)     : selected code of second stage */
  Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector           */
  Word16 lspq[],           /* (o) Q13 : quantized LSP parameters      */
  int mode
)
{
  int    j;
  Word16 buf[M];           /* Q13 */

  for ( j = 0 ; j < NC ; j++ )
    buf[j] = lspcb1[code0][j] + lspcb2[code1][j];

  for ( j = NC; j < M ; j++ )
    buf[j] = lspcb1[code0][j] + lspcb2[code2][j];

  Lsp_expand_AnnA_opt(buf);

  Lsp_prev_compose_AnnA_opt(buf, lspq, freq_prev, mode);

  Lsp_prev_update_G729B(buf, freq_prev);

  Lsp_stability( lspq );
}

#if NEVER_USE_THIS
void Lsp_get_quant(
  Word16 lspcb1[][M],      /* (i) Q13 : first stage LSP codebook      */
  Word16 lspcb2[][M],      /* (i) Q13 : Second stage LSP codebook     */
  Word16 code0,               /* (i)     : selected code of first stage  */
  Word16 code1,               /* (i)     : selected code of second stage */
  Word16 code2,               /* (i)     : selected code of second stage */
  Word16 fg[][M],          /* (i) Q15 : MA prediction coef.           */
  Word16 freq_prev[][M],   /* (i) Q13 : previous LSP vector           */
  Word16 lspq[],              /* (o) Q13 : quantized LSP parameters      */
  Word16 fg_sum[]             /* (i) Q15 : present MA prediction coef.   */
)
{
  Word16 j;
  Word16 buf[M];           /* Q13 */


  for ( j = 0 ; j < NC ; j++ )
    buf[j] = add( lspcb1[code0][j], lspcb2[code1][j] );

  for ( j = NC ; j < M ; j++ )
    buf[j] = add( lspcb1[code0][j], lspcb2[code2][j] );

  Lsp_expand_1_2(buf, GAP1);
  Lsp_expand_1_2(buf, GAP2);

  Lsp_prev_compose(buf, lspq, fg, freq_prev, fg_sum);

  Lsp_prev_update_G729B(buf, freq_prev);

  Lsp_stability( lspq );

  return;
}
#endif /*NEVER_USE_THIS*/

#if NEVER_USE_THIS
void Lsp_get_quant_Transform(
  Word16 lspcb1[][M],      /* (i) Q13 : first stage LSP codebook      */
  Word16 lspcb2[][M],      /* (i) Q13 : Second stage LSP codebook     */
  Word16 code0,               /* (i)     : selected code of first stage  */
  Word16 code1,               /* (i)     : selected code of second stage */
  Word16 code2,               /* (i)     : selected code of second stage */
  Word16 fg[][M],          /* (i) Q15 : MA prediction coef.           */
  Word16 freq_prev[][M],   /* (i) Q13 : previous LSP vector           */
  Word16 lspq[],              /* (o) Q13 : quantized LSP parameters      */
  Word16 fg_sum[]             /* (i) Q15 : present MA prediction coef.   */
)
{
  Word16 j;
  Word16 buf[M];           /* Q13 */

/*	printf( "." ); */
	for ( j = 0 ; j < NC ; j++ )
		buf[j] = add( lspcb1[code0][j], lspcb2[code1][j] );

	for ( j = NC ; j < M ; j++ )
		buf[j] = add( lspcb1[code0][j], lspcb2[code2][j] );

#if 0
	Lsp_expand_1_2(buf, GAP1);
	Lsp_expand_1_2(buf, GAP2);
#else
  Lsp_expand_AnnA_opt(buf);
#endif
	Lsp_prev_compose(buf, lspq, fg, freq_prev, fg_sum);

	Lsp_prev_update_G729B(buf, freq_prev);

	Lsp_stability( lspq );

	return;
}
#endif /*NEVER_USE_THIS*/


#if NEVER_USE_THIS
void Lsp_expand_1(
  Word16 buf[],        /* (i/o) Q13 : LSP vectors */
  Word16 gap           /* (i)   Q13 : gap         */
)
{
  Word16 j, tmp;
  Word16 diff;        /* Q13 */

  for ( j = 1 ; j < NC ; j++ ) {
    diff = sub( buf[j-1], buf[j] );
    tmp = shr( add( diff, gap), 1 );

    if ( tmp >  0 ) {
      buf[j-1] = sub( buf[j-1], tmp );
      buf[j]   = add( buf[j], tmp );
    }
  }
  return;
}
#endif /*NEVER_USE_THIS*/

#if NEVER_USE_THIS
void Lsp_expand_2(
  Word16 buf[],       /* (i/o) Q13 : LSP vectors */
  Word16 gap          /* (i)   Q13 : gap         */
)
{
  Word16 j, tmp;
  Word16 diff;        /* Q13 */

  for ( j = NC ; j < M ; j++ ) {
    diff = sub( buf[j-1], buf[j] );
    tmp = shr( add( diff, gap), 1 );

    if ( tmp > 0 ) {
      buf[j-1] = sub( buf[j-1], tmp );
      buf[j]   = add( buf[j], tmp );
    }
  }
  return;
}
#endif /*NEVER_USE_THIS*/

void Lsp_expand_1_2(	/* used for VAD or DTX*/
  Word16 buf[],       /* (i/o) Q13 : LSP vectors */
  Word16 gap          /* (i)   Q13 : gap         */
)
{
  Word16 j, tmp;
  Word16 diff;        /* Q13 */

  for ( j = 1 ; j < M ; j++ ) {
    diff = sub( buf[j-1], buf[j] );
    tmp = shr( add( diff, gap), 1 );

    if ( tmp > 0 ) {
      buf[j-1] = sub( buf[j-1], tmp );
      buf[j]   = add( buf[j], tmp );
    }
  }
  return;
}


/*
  Functions which use previous LSP parameter (freq_prev).
*/


/*
  compose LSP parameter from elementary LSP with previous LSP.
*/
static void Lsp_prev_compose_AnnA_opt( /* This copy of the optimized G729A function*/
	/* must be compiled because it is used in G729B. It can not be replaced by the*/
	/* G729A original because in G729A Lsp_prev_compose() is static. */
  const Word16 lsp_ele[],             /* (i) Q13 : LSP vectors                 */
  Word16 lsp[],                 /* (o) Q13 : quantized LSP parameters    */
  Word16 freq_prev[MA_NP][M],        /* (i) Q13 : previous LSP vector         */
  int mode
)
{
  int j, k;
  Word32 L_acc;                 /* Q29 */

  const Word16 *pfgs = fg_sum[mode];
  const Word16 *p2 = fgAnnA[mode][0];
  for ( j = 0 ; j < M ; j++ ) {
    const Word16 *p1 = &freq_prev[0][j];
    L_acc = lsp_ele[j] * *pfgs++;
    for ( k = 0 ; k < MA_NP ; k++ ) {
      L_acc += *p1 * *p2++;
      p1 += M;
    }

    lsp[j] = (Word16)(L_acc >> 15);
  }
}

void Lsp_prev_compose(			/* used for VAD or DTX. Can not be */
  /* replaced by Lsp_prev_compose_AnnA_opt*/
  Word16 lsp_ele[],             /* (i) Q13 : LSP vectors                 */
  Word16 lsp[],                 /* (o) Q13 : quantized LSP parameters    */
  Word16 fg[][M],               /* (i) Q15 : MA prediction coef.         */
  Word16 freq_prev[][M],        /* (i) Q13 : previous LSP vector         */
  const Word16 fg_sum[]               /* (i) Q15 : present MA prediction coef. */
)
{
  Word16 j, k;
  Word32 L_acc;                 /* Q29 */

  for ( j = 0 ; j < M ; j++ ) {
    L_acc = L_mult( lsp_ele[j], fg_sum[j] );
    for ( k = 0 ; k < MA_NP ; k++ )
      L_acc = L_mac( L_acc, freq_prev[k][j], fg[k][j] );

    lsp[j] = extract_h(L_acc);
  }
  return;
}

/*
  extract elementary LSP from composed LSP with previous LSP
*/

void Lsp_prev_extract_G729Borig( /* used for VAD or DTX. Can not be replaced by optimized G729A-equivalent*/
  Word16 lsp[M],                 /* (i) Q13 : unquantized LSP parameters  */
  Word16 lsp_ele[M],             /* (o) Q13 : target vector               */
  Word16 fg[MA_NP][M],           /* (i) Q15 : MA prediction coef.         */
  Word16 freq_prev[MA_NP][M],    /* (i) Q13 : previous LSP vector         */
  const Word16 fg_sum_inv[M]           /* (i) Q12 : inverse previous LSP vector */
)
{
  Word16 j, k;
  Word32 L_temp;                    /* Q19 */
  Word16 temp;                      /* Q13 */


  for ( j = 0 ; j < M ; j++ ) {
    L_temp = L_deposit_h(lsp[j]);
    for ( k = 0 ; k < MA_NP ; k++ )
      L_temp = L_msu( L_temp, freq_prev[k][j], fg[k][j] );

    temp = extract_h(L_temp);
    L_temp = L_mult( temp, fg_sum_inv[j] );
    lsp_ele[j] = extract_h( L_shl( L_temp, 3 ) );

  }
  return;
}

/*
  update previous LSP parameter
*/
/*#ifdef WIN32*/
void Lsp_prev_update_G729B(			/* optimized G.729A version*/
  const Word16 lsp_ele[M],       /* (i)   Q13 : LSP vectors           */
  Word16 freq_prev[MA_NP][M]     /* (i/o) Q13 : previous LSP vectors  */
)
{
  int k;
  for ( k = MA_NP-1 ; k > 0 ; k-- )
    memcpy(freq_prev[k], freq_prev[k-1], sizeof freq_prev[k]);

  memcpy(freq_prev[0], lsp_ele, sizeof freq_prev[0]);
}
/*#endif*/

#if REPLACED_BY_G729A
void Lsp_prev_update(			/* used for VAD or DTX, original form G.729.B*/
  Word16 lsp_ele[M],             /* (i)   Q13 : LSP vectors           */
  Word16 freq_prev[MA_NP][M]     /* (i/o) Q13 : previous LSP vectors  */
)
{
  Word16 k;

  for ( k = MA_NP-1 ; k > 0 ; k-- )
    Copy(freq_prev[k-1], freq_prev[k], M);

  Copy(lsp_ele, freq_prev[0], M);
  return;
}
#endif /*REPLACED_BY_G729A*/

void Lsp_stability(				/* used for VAD or DTX*/
  Word16 buf[]       /* (i/o) Q13 : quantized LSP parameters      */
)
{
  Word16 j;
  Word16 tmp;
  Word32 L_diff;
  Word32 L_acc, L_accb;

  for(j=0; j<M-1; j++) {
    L_acc = L_deposit_l( buf[j+1] );
    L_accb = L_deposit_l( buf[j] );
    L_diff = L_sub( L_acc, L_accb );

    if( L_diff < 0L ) {
      /* exchange buf[j]<->buf[j+1] */
      tmp      = buf[j+1];
      buf[j+1] = buf[j];
      buf[j]   = tmp;
    }
  }


  if( sub(buf[0], L_LIMIT) <0 ) {
    buf[0] = L_LIMIT;
#ifndef __KERNEL__
    printf("lsp_stability warning Low \n");
#endif
  }
  for(j=0; j<M-1; j++) {
    L_acc = L_deposit_l( buf[j+1] );
    L_accb = L_deposit_l( buf[j] );
    L_diff = L_sub( L_acc, L_accb );

    if( L_sub(L_diff, GAP3)<0L ) {
      buf[j+1] = add( buf[j], GAP3 );
    }
  }

  if( sub(buf[M-1],M_LIMIT)>0 ) {
    buf[M-1] = M_LIMIT;
#ifndef __KERNEL__
    printf("lsp_stability warning High \n");
#endif
  }
  return;
}

