/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/

/*-------------------------------------------------------------------*
 * Function  Qua_lsp:                                                *
 *           ~~~~~~~~                                                *
 *-------------------------------------------------------------------*/
#include "typedef.h"
#include "../basop.h"


#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k.h"
#include "tab_ld8k.h"

static void Relspwed_AnnA_opt(
  const Word16 lsp[],           /* (i) Q13 : unquantized LSP parameters */
  Word16 wegt[],                /* (i) norm: weighting coefficients     */
  Word16 lspq[],                /* (o) Q13 : quantized LSP parameters   */
  Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector        */
  Word16 code_ana[]             /* (o)     : codes of the selected LSP  */
);

#if NEVER_USE_THIS
static int Lsp_pre_select_AnnA_opt(
  const Word16 * restrict rbuf              /* (i) Q13 : target vetor             */
);
#endif

static int Lsp_pre_select_Bopt(
  const Word16 * restrict rbuf              /* (i) Q13 : target vetor             */
);

static void Lsp_select_AnnA_opt(
  const Word16 rbuf[],              /* (i) Q13 : target vector             */
  const Word16 *lspcb1,            /* (i) Q13 : first stage lsp codebook  */
  const Word16 wegt[],              /* (i) norm: weighting coefficients    */
  int pIndex[]
);

static Word32 Lsp_get_tdist_AnnA_opt(
  const Word16 * restrict wegt,        /* (i) norm: weight coef.                */
  const Word16 * restrict buf,         /* (i) Q13 : candidate LSP vector        */
  const Word16 * restrict rbuf,        /* (i) Q13 : target vector               */
  int mode
);


#if NEVER_USE_THIS
void Qua_lsp(
	Word16		lsp[],       /* (i) Q15 : Unquantized LSP            */	
	Word16		lsp_q[],     /* (o) Q15 : Quantized LSP              */	
	Word16		ana[],       /* (o)     : indexes                    */	
	SITUVAD   * pITUVAD													
	)
{
	Word16 lsf[M], lsf_q[M];  /* domain 0.0<= lsf <PI in Q13 */		
	/*Word16 wegt[M];       , Q11->normalized : weighting coefficients */
			
	/*printf( "in Qua_lsp\n" );*/
																
	Lsp_lsf2(lsp, lsf, M);											
	Lsp_qua_cs(lsf, lsf_q, ana, pITUVAD );							
	/* Convert LSFs to LSPs */										
	Lsf_lsp2(lsf_q, lsp_q, M);										
  return;
}
#endif /* NEVER_USE_THIS*/

void Qua_lsp_AnnA_opt(		/* used by VAD of DTX. Can not be replace by the*/
	  /* original function of G729A because this function used functions which */
	  /* exist only in this G792B project*/
	const Word16	lsp[],       /* (i) Q15 : Unquantized LSP            */
	Word16			lsp_q[],     /* (o) Q15 : Quantized LSP              */
	Word16			ana[],        /* (o)     : indexes                    */
	SITUVAD		  * pITUVAD													
)
{
  Word16 lsf[M], lsf_q[M];  /* domain 0.0<= lsf <PI in Q13 */
  Word16 wegt[M];       /* Q11->normalized : weighting coefficients */

  /* Convert LSPs to LSFs */
  Lsp_lsf2_AnnA_opt(lsp, lsf);
  /*Lsp_lsf2(lsp, lsf);*/

  Get_wegt( lsf, wegt );

  Relspwed_AnnA_opt( lsf, wegt, lsf_q, pITUVAD->quaLsp.freq_prev, ana);

  /* Convert LSFs to LSPs */
  /*Lsf_lsp2_AnnA_opt(lsf_q, lsp_q);										*/
  Lsf_lsp2_G729B(lsf_q, lsp_q);										
}


/* static memory */
/*static Word16  freq_prev[MA_NP][M];    , Q13:previous LSP vector       */

void Lsp_encw_reset(	/* used by VAD of DTX*/
  SITUVAD * pITUVAD
)
{
  Word16 i;

  for(i=0; i<MA_NP; i++)
    Copy( &freq_prev_reset[0], &(pITUVAD->quaLsp.freq_prev[i][0]), M );
    /*Copy( &freq_prev_reset[0], &freq_prev[i][0], M );*/
}

#if NEVER_USE_THIS
	void Lsp_qua_cs(
	Word16 flsp_in[M],    /* (i) Q13 : Original LSP parameters    */
	Word16 lspq_out[M],   /* (o) Q13 : Quantized LSP parameters   */
	Word16 *code,         /* (o) : codes of the selected LSP  */
	SITUVAD * pITUVAD
	)
	{
	Word16 wegt[M];       /* Q11->normalized : weighting coefficients */

	Get_wegt( flsp_in, wegt );

	Relspwed( flsp_in, wegt, lspq_out, lspcb1, lspcb2, fg,
		pITUVAD->quaLsp.freq_prev, fg_sum, fg_sum_inv, code);
	}
#endif /* NEVER_USE_THIS*/

/* was introduced by working with a transform function which was transformed*/
/*  from the orignal function to the function opimized by Werner and Olivier. */
/* It can not be replaced by the G729A equivalent because it uses function */
/*  which can not be replaced by the corresponding G729A functions.*/
static void Relspwed_AnnA_opt(	
  const Word16 lsp[],                 /* (i) Q13 : unquantized LSP parameters */
  Word16 wegt[],                /* (i) norm: weighting coefficients     */
  Word16 lspq[],                /* (o) Q13 : quantized LSP parameters   */
  Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector        */
  Word16 code_ana[]             /* (o)     : codes of the selected LSP  */
)
{
  int mode;
  int mode_index;
  int cand[MODE], cand_cur;
  int tindex[MODE][2];
  Word32 L_tdist[MODE];         /* Q26 */
	
  for(mode = 0; mode<MODE; mode++) {
    Word16 rbuf[M];               /* Q13 */
    Word16 buf[M];                /* Q13 */
    int j;
    const Word16 *p1, *p2;

	Lsp_prev_extract_AnnA_opt(lsp, rbuf, freq_prev, mode);
	/*Lsp_prev_extract(lsp, rbuf, freq_prev, mode);*/

    /*cand_cur = Lsp_pre_select_AnnA_opt(rbuf);*/
    cand_cur = Lsp_pre_select_Bopt(rbuf);
	/*printf( "cand_cur %d\n", cand_cur );*/
    cand[mode] = cand_cur;
    /*cand[mode] = 0;*/

    p1 = lspcb1[cand_cur];
    Lsp_select_AnnA_opt(rbuf, p1, wegt, tindex[mode]);

    p2 = lspcb2[tindex[mode][0]];
    for( j = 0 ; j < NC ; j++ )
        buf[j] = *p1++ + *p2++;
    p2 = lspcb2[tindex[mode][1]] + NC;
    for( j = NC ; j < M ; j++ )
        buf[j] = *p1++ + *p2++;

    Lsp_expand_AnnA_opt(buf);

    L_tdist[mode] = Lsp_get_tdist_AnnA_opt(wegt, buf, rbuf, mode);
  }

  mode_index = L_tdist[1] < L_tdist[0] ? 1 : 0;

  code_ana[0] = (Word16) ( ( mode_index << NC0_B ) | cand[mode_index] );
  code_ana[1] = (Word16) ( ( tindex[mode_index][0] << NC1_B ) | tindex[mode_index][1] );

  Lsp_get_quant_AnnA_opt(cand[mode_index], tindex[mode_index][0], tindex[mode_index][1],
                freq_prev, lspq, mode_index);
}




#if NEVER_USE_THIS
void Relspwed(	/* AnnB*/
  Word16 lsp[],                     /* (i) Q13 : unquantized LSP parameters */
  Word16 wegt[],                    /* (i) norm: weighting coefficients     */
  Word16 lspq[],                    /* (o) Q13 : quantized LSP parameters   */
  Word16 lspcb1[][M],            /* (i) Q13 : first stage LSP codebook   */
  Word16 lspcb2[][M],            /* (i) Q13 : Second stage LSP codebook  */
  Word16 fg[MODE][MA_NP][M],     /* (i) Q15 : MA prediction coefficients */
  Word16 freq_prev[MA_NP][M],    /* (i) Q13 : previous LSP vector        */
  Word16 fg_sum[MODE][M],        /* (i) Q15 : present MA prediction coef.*/
  Word16 fg_sum_inv[MODE][M],    /* (i) Q12 : inverse coef.              */
  Word16 code_ana[]                 /* (o)     : codes of the selected LSP  */
)
{
  Word16 mode, j;
  Word16	 index;
  Word16 mode_index;
  Word16 cand[MODE], cand_cur;
  Word16 tindex1[MODE], tindex2[MODE];
  Word32 L_tdist[MODE];         /* Q26 */
  Word16 rbuf[M];            /* Q13 */
  Word16 buf[M];             /* Q13 */

  for(mode = 0; mode<MODE; mode++) {
    Lsp_prev_extract_G729Borig(lsp, rbuf, fg[mode], freq_prev, fg_sum_inv[mode]);

    Lsp_pre_select(rbuf, lspcb1, &cand_cur );

	cand[mode] = cand_cur;

    Lsp_select_1(rbuf, lspcb1[cand_cur], wegt, lspcb2, &index);

    tindex1[mode] = index;

    for( j = 0 ; j < NC ; j++ )
      buf[j] = add( lspcb1[cand_cur][j], lspcb2[index][j] );

    Lsp_expand_1(buf, GAP1);

    Lsp_select_2(rbuf, lspcb1[cand_cur], wegt, lspcb2, &index);

    tindex2[mode] = index;

    for( j = NC ; j < M ; j++ )
      buf[j] = add( lspcb1[cand_cur][j], lspcb2[index][j] );

    Lsp_expand_2(buf, GAP1);

    Lsp_expand_1_2(buf, GAP2);

	Lsp_get_tdist(wegt, buf, &L_tdist[mode], rbuf, fg_sum[mode]);
  }

  Lsp_last_select(L_tdist, &mode_index);

  code_ana[0] = shl( mode_index,NC0_B ) | cand[mode_index];
  code_ana[1] = shl( tindex1[mode_index],NC1_B ) | tindex2[mode_index];

  Lsp_get_quant(lspcb1, lspcb2, cand[mode_index],
      tindex1[mode_index], tindex2[mode_index],
      fg[mode_index], freq_prev, lspq, fg_sum[mode_index]) ;

  return;
}
#endif /* NEVER_USE_THIS*/


#if 1
static int Lsp_pre_select_Bopt(
  const Word16 * restrict rbuf              /* (i) Q13 : target vetor             */
)
{
	int				i;
	Word32			L_dmin;              /* Q26 */
	int				cand;
	const Word16   *pLspcb1 = lspcb1[0];
	Word32			L_tmp;
	const Word16   *p		= rbuf;
	int				tmp1;
	int				tmp2;
	Word16			p0 = p[0], p1 = p[1], p2 = p[2], p3 = p[3], p4 = p[4];
	Word16			p5 = p[5], p6 = p[6], p7 = p[7], p8 = p[8], p9 = p[9];

	/* avoid the worst case. (all over flow) */
	cand	= 0;
	L_dmin	= MAX_32;
	p		= rbuf;


	for ( i = 0 ; i < NC0 ; i += 4 ) {
		L_tmp = 0;
		tmp1 = p0 - pLspcb1[0]; 	L_tmp += tmp1*tmp1; 	tmp2 = p1 - pLspcb1[1]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p2 - pLspcb1[2]; 	L_tmp += tmp1*tmp1; 	tmp2 = p3 - pLspcb1[3]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p4 - pLspcb1[4]; 	L_tmp += tmp1*tmp1; 	tmp2 = p5 - pLspcb1[5]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p6 - pLspcb1[6]; 	L_tmp += tmp1*tmp1; 	tmp2 = p7 - pLspcb1[7]; 	L_tmp += tmp2*tmp2;				
		tmp1 = p8 - pLspcb1[8]; 	L_tmp += tmp1*tmp1; 	tmp2 = p9 - pLspcb1[9]; 	L_tmp += tmp2*tmp2; 
		if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i; }

		L_tmp = 0;
		tmp1 = p0 - pLspcb1[10]; 	L_tmp += tmp1*tmp1; 	tmp2 = p1 - pLspcb1[11]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p2 - pLspcb1[12]; 	L_tmp += tmp1*tmp1; 	tmp2 = p3 - pLspcb1[13]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p4 - pLspcb1[14]; 	L_tmp += tmp1*tmp1; 	tmp2 = p5 - pLspcb1[15]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p6 - pLspcb1[16]; 	L_tmp += tmp1*tmp1; 	tmp2 = p7 - pLspcb1[17]; 	L_tmp += tmp2*tmp2;				
		tmp1 = p8 - pLspcb1[18]; 	L_tmp += tmp1*tmp1; 	tmp2 = p9 - pLspcb1[19]; 	L_tmp += tmp2*tmp2; 
		if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 1; }

		L_tmp = 0;
		tmp1 = p0 - pLspcb1[20]; 	L_tmp += tmp1*tmp1; 	tmp2 = p1 - pLspcb1[21]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p2 - pLspcb1[22]; 	L_tmp += tmp1*tmp1; 	tmp2 = p3 - pLspcb1[23]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p4 - pLspcb1[24]; 	L_tmp += tmp1*tmp1; 	tmp2 = p5 - pLspcb1[25]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p6 - pLspcb1[26]; 	L_tmp += tmp1*tmp1; 	tmp2 = p7 - pLspcb1[27]; 	L_tmp += tmp2*tmp2;				
		tmp1 = p8 - pLspcb1[28]; 	L_tmp += tmp1*tmp1; 	tmp2 = p9 - pLspcb1[29]; 	L_tmp += tmp2*tmp2; 
		if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 2; }

		L_tmp = 0;
		tmp1 = p0 - pLspcb1[30]; 	L_tmp += tmp1*tmp1; 	tmp2 = p1 - pLspcb1[31]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p2 - pLspcb1[32]; 	L_tmp += tmp1*tmp1; 	tmp2 = p3 - pLspcb1[33]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p4 - pLspcb1[34]; 	L_tmp += tmp1*tmp1; 	tmp2 = p5 - pLspcb1[35]; 	L_tmp += tmp2*tmp2;  			
		tmp1 = p6 - pLspcb1[36]; 	L_tmp += tmp1*tmp1; 	tmp2 = p7 - pLspcb1[37]; 	L_tmp += tmp2*tmp2;				
		tmp1 = p8 - pLspcb1[38]; 	L_tmp += tmp1*tmp1; 	tmp2 = p9 - pLspcb1[39]; 	L_tmp += tmp2*tmp2; 
		if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 3; }

		pLspcb1 += 40;
	}


	/*for ( i = 0 ; i < NC0 ; i += 4 ) {*/
	/*	L_tmp = 0;*/
	/*	tmp1 = p0 - pLspcb1[0]; 	tmp2 = p1 - pLspcb1[1]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p2 - pLspcb1[2]; 	tmp2 = p3 - pLspcb1[3]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p4 - pLspcb1[4]; 	tmp2 = p5 - pLspcb1[5]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p6 - pLspcb1[6]; 	tmp2 = p7 - pLspcb1[7]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p8 - pLspcb1[8]; 	tmp2 = p9 - pLspcb1[9]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p0 - pLspcb1[10]; 	tmp2 = p1 - pLspcb1[11]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p2 - pLspcb1[12]; 	tmp2 = p3 - pLspcb1[13]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p4 - pLspcb1[14]; 	tmp2 = p5 - pLspcb1[15]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p6 - pLspcb1[16]; 	tmp2 = p7 - pLspcb1[17]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p8 - pLspcb1[18]; 	tmp2 = p9 - pLspcb1[19]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 1; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p0 - pLspcb1[20]; 	tmp2 = p1 - pLspcb1[21]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p2 - pLspcb1[22]; 	tmp2 = p3 - pLspcb1[23]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p4 - pLspcb1[24]; 	tmp2 = p5 - pLspcb1[25]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p6 - pLspcb1[26]; 	tmp2 = p7 - pLspcb1[27]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p8 - pLspcb1[28]; 	tmp2 = p9 - pLspcb1[29]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 2; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p0 - pLspcb1[30]; 	tmp2 = p1 - pLspcb1[31]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p2 - pLspcb1[32]; 	tmp2 = p3 - pLspcb1[33]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p4 - pLspcb1[34]; 	tmp2 = p5 - pLspcb1[35]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p6 - pLspcb1[36]; 	tmp2 = p7 - pLspcb1[37]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p8 - pLspcb1[38]; 	tmp2 = p9 - pLspcb1[39]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 3; }*/

	/*	pLspcb1 += 40;*/
	/*}*/


	/*for ( i = 0 ; i < NC0 ; i += 4 ) {*/
	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[0]; 	tmp2 = p[1] - pLspcb1[1]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[2]; 	tmp2 = p[3] - pLspcb1[3]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[4]; 	tmp2 = p[5] - pLspcb1[5]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[6]; 	tmp2 = p[7] - pLspcb1[7]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[8]; 	tmp2 = p[9] - pLspcb1[9]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[10]; 	tmp2 = p[1] - pLspcb1[11]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[12]; 	tmp2 = p[3] - pLspcb1[13]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[14]; 	tmp2 = p[5] - pLspcb1[15]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[16]; 	tmp2 = p[7] - pLspcb1[17]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[18]; 	tmp2 = p[9] - pLspcb1[19]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 1; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[20]; 	tmp2 = p[1] - pLspcb1[21]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[22]; 	tmp2 = p[3] - pLspcb1[23]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[24]; 	tmp2 = p[5] - pLspcb1[25]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[26]; 	tmp2 = p[7] - pLspcb1[27]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[28]; 	tmp2 = p[9] - pLspcb1[29]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 2; }*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[30]; 	tmp2 = p[1] - pLspcb1[31]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[32]; 	tmp2 = p[3] - pLspcb1[33]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[34]; 	tmp2 = p[5] - pLspcb1[35]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[36]; 	tmp2 = p[7] - pLspcb1[37]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[38]; 	tmp2 = p[9] - pLspcb1[39]; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i + 3; }*/

	/*	pLspcb1 += 40;*/
	/*}*/

	/* keine Beschleunigung mit:*/
	/*tmp1 = p[0] - *pLspcb1++; 	tmp2 = p[1] - *pLspcb1++; 	L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/


	/*for ( i = 0 ; i < NC0 ; i++ ) {*/
	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[2]; tmp2 = p[3] - pLspcb1[3]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[4]; tmp2 = p[5] - pLspcb1[5]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[6]; tmp2 = p[7] - pLspcb1[7]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[8]; tmp2 = p[9] - pLspcb1[9]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i; }*/
	/*	i++;*/

	/*	L_tmp = 0;*/
	/*	tmp1 = p[0] - pLspcb1[10]; tmp2 = p[1] - pLspcb1[11]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[12]; tmp2 = p[3] - pLspcb1[13]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[14]; tmp2 = p[5] - pLspcb1[15]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[16]; tmp2 = p[7] - pLspcb1[17]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[18]; tmp2 = p[9] - pLspcb1[19]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand	= i; }*/

	/*	pLspcb1 += 20;*/

	/*}*/

	/*for ( i = 0 ; i < NC0 ; i++ ) {*/
	/*	L_tmp = 0;	*/
	/*	tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[2] - pLspcb1[2]; tmp2 = p[3] - pLspcb1[3]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[4] - pLspcb1[4]; tmp2 = p[5] - pLspcb1[5]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			*/
	/*	tmp1 = p[6] - pLspcb1[6]; tmp2 = p[7] - pLspcb1[7]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				*/
	/*	tmp1 = p[8] - pLspcb1[8]; tmp2 = p[9] - pLspcb1[9]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; */
	/*	pLspcb1 += 10;*/
	/*	if(L_tmp < L_dmin) { L_dmin	= L_tmp;	cand = i; }*/
	/*}*/


	return cand;
}
#endif


#if 0	/* 2004-01-04_1319*/
static int Lsp_pre_select_Bopt(
  const Word16 * restrict rbuf              /* (i) Q13 : target vetor             */
)
{
	int			i, j;
	Word32		L_dmin;              /* Q26 */
	int			cand;
	const		Word16 * pLspcb1 = lspcb1[0];
	unsigned	Mdiv2	= M/2;

	/* avoid the worst case. (all over flow) */
	cand	= 0;
	L_dmin	= MAX_32;
	for ( i = 0 ; i < NC0 ; i++ ) {

		Word32	L_tmp		= 0;
		const	Word16 *p	= rbuf;
		/*for ( j = 0 ; j < mdiv2 ; ++j) {*/
		/*	int tmp1 = p[0] - plspcb1[0]; */
		/*	int tmp2 = p[1] - plspcb1[1]; */
		/*	l_tmp   += tmp1*tmp1; */
		/*	l_tmp   += tmp2*tmp2; */
		/*	p       += 2; */
		/*	plspcb1 += 2;*/
		/*}*/
		int tmp1, tmp2;

		tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			
		tmp1 = p[2] - pLspcb1[2]; tmp2 = p[3] - pLspcb1[3]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			
		tmp1 = p[4] - pLspcb1[4]; tmp2 = p[5] - pLspcb1[5]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;  			
		tmp1 = p[6] - pLspcb1[6]; tmp2 = p[7] - pLspcb1[7]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2;				
		tmp1 = p[8] - pLspcb1[8]; tmp2 = p[9] - pLspcb1[9]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; 
		p		+= 10;	
		pLspcb1 += 10;


		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; p += 2; pLspcb1 += 2;*/
		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; p += 2; pLspcb1 += 2;*/
		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; p += 2; pLspcb1 += 2;*/
		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; p += 2; pLspcb1 += 2;*/
		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1; L_tmp += tmp2*tmp2; p += 2; pLspcb1 += 2;*/

		/*tmp1 = p[0] - pLspcb1[0]; tmp2 = p[1] - pLspcb1[1]; L_tmp += tmp1*tmp1 + tmp2*tmp2; p += 2; pLspcb1 += 2;*/
		/*4 mal*/

		if(L_tmp < L_dmin) {
			L_dmin	= L_tmp;
			cand	= i;
		}
	}
	return cand;
}
#endif


#if NEVER_USE_THIS	/* 2005-01-03_1730*/
static int Lsp_pre_select_AnnA_opt(
  const Word16 * restrict rbuf              /* (i) Q13 : target vetor             */
)
{
  int i, j;
  Word32 L_dmin;              /* Q26 */
  int cand;
  const Word16 * pLspcb1 = lspcb1[0];

  /* avoid the worst case. (all over flow) */
  cand = 0;
  L_dmin = MAX_32;
  for ( i = 0 ; i < NC0 ; i++ ) {
    Word32 L_tmp = 0;
    const Word16 *p = rbuf;
    for ( j = 0 ; j < M/2 ; ++j) {
      int tmp1 = p[0] - pLspcb1[0];
      int tmp2 = p[1] - pLspcb1[1];
      p += 2;
      pLspcb1 += 2;
      L_tmp += tmp1*tmp1;
      L_tmp += tmp2*tmp2;
    }
	if(L_tmp < L_dmin) {
      L_dmin = L_tmp;
      cand = i;
    }
  }
  return cand;
}
#endif

#if NEVER_USE_THIS
void Lsp_pre_select(
  Word16 rbuf[],              /* (i) Q13 : target vetor             */
  Word16 lspcb1[][M],      /* (i) Q13 : first stage LSP codebook */
  Word16 *cand                /* (o)     : selected code            */
)
{
  Word16 i, j;
  Word16 tmp;                 /* Q13 */
  Word32 L_dmin;              /* Q26 */
  Word32 L_tmp;               /* Q26 */
  Word32 L_temp;

                        /* avoid the worst case. (all over flow) */
  *cand = 0;
  L_dmin = MAX_32;
  for ( i = 0 ; i < NC0 ; i++ ) {
    L_tmp = 0;
    for ( j = 0 ; j < M ; j++ ) {
      tmp = sub(rbuf[j], lspcb1[i][j]);
      L_tmp = L_mac( L_tmp, tmp, tmp );
    }

    L_temp = L_sub(L_tmp,L_dmin);
    if (  L_temp< 0L) {
      L_dmin = L_tmp;
      *cand = i;
    }
  }
  return;
}
#endif /*NEVER_USE_THIS*/



#if NEVER_USE_THIS
void Lsp_select_1(
  Word16 rbuf[],              /* (i) Q13 : target vector             */
  Word16 lspcb1[],            /* (i) Q13 : first stage lsp codebook  */
  Word16 wegt[],              /* (i) norm: weighting coefficients    */
  Word16 lspcb2[][M],		  /* (i) Q13 : second stage lsp codebook */
  Word16 *index               /* (o)     : selected codebook index   */
  /*int *index               , (o)     : selected codebook index   */
)
{
  Word16 j, k1;
  Word16 buf[M];           /* Q13 */
  Word32 L_dist;              /* Q26 */
  Word32 L_dmin;              /* Q26 */
  Word16 tmp,tmp2;            /* Q13 */
  Word32 L_temp;

  for ( j = 0 ; j < NC ; j++ )
    buf[j] = sub(rbuf[j], lspcb1[j]);

                           /* avoid the worst case. (all over flow) */
  *index = 0;
  L_dmin = MAX_32;
  for ( k1 = 0 ; k1 < NC1 ; k1++ ) {
    L_dist = 0;
    for ( j = 0 ; j < NC ; j++ ) {
      tmp = sub(buf[j], lspcb2[k1][j]);
      tmp2 = mult( wegt[j], tmp );
      L_dist = L_mac( L_dist, tmp2, tmp );
    }

    L_temp =L_sub(L_dist,L_dmin);
    if ( L_temp <0L ) {
      L_dmin = L_dist;
      *index = k1;
    }
  }
  return;
}
#endif /*NEVER_USE_THIS*/


#if NEVER_USE_THIS
void Lsp_select_2(
  Word16 rbuf[],              /* (i) Q13 : target vector             */
  Word16 lspcb1[],            /* (i) Q13 : first stage lsp codebook  */
  Word16 wegt[],              /* (i) norm: weighting coef.           */
  Word16 lspcb2[][M],      /* (i) Q13 : second stage lsp codebook */
  Word16 *index               /* (o)     : selected codebook index   */
  /*int *index               , (o)     : selected codebook index   */
)
{
  Word16 j, k1;
  Word16 buf[M];           /* Q13 */
  Word32 L_dist;              /* Q26 */
  Word32 L_dmin;              /* Q26 */
  Word16 tmp,tmp2;            /* Q13 */
  Word32 L_temp;

  for ( j = NC ; j < M ; j++ )
    buf[j] = sub(rbuf[j], lspcb1[j]);

                            /* avoid the worst case. (all over flow) */
  *index = 0;
  L_dmin = MAX_32;
  for ( k1 = 0 ; k1 < NC1 ; k1++ ) {
    L_dist = 0;
    for ( j = NC ; j < M ; j++ ) {
      tmp = sub(buf[j], lspcb2[k1][j]);
      tmp2 = mult( wegt[j], tmp );
      L_dist = L_mac( L_dist, tmp2, tmp );
    }

    L_temp = L_sub(L_dist, L_dmin);
    if ( L_temp <0L ) {
      L_dmin = L_dist;
      *index = k1;
    }
  }
  return;
}
#endif /*NEVER_USE_THIS*/

static Word32 Lsp_get_tdist_AnnA_opt(	/* used by VAD of DTX*/
  const Word16 * restrict wegt,        /* (i) norm: weight coef.                */
  const Word16 * restrict buf,         /* (i) Q13 : candidate LSP vector        */
  const Word16 * restrict rbuf,        /* (i) Q13 : target vector               */
  int mode
)
{
  int j;
  Word32 res = 0;
  const Word16 * fgs = fg_sum[mode];

  for ( j = 0 ; j < M ; j++ ) {
    /* tmp = (buf - rbuf)*fg_sum */
    const int tmp = ((buf[j] - rbuf[j] ) * *fgs++) >> 15;

    /* *L_tdist += wegt * tmp * tmp */
    res += tmp * (Word16)((wegt[j] * tmp) >> 11);
  }

  return res;
}


#if NEVER_USE_THIS
void Lsp_get_tdist(
  Word16 wegt[],        /* (i) norm: weight coef.                */
  Word16 buf[],         /* (i) Q13 : candidate LSP vector        */
  Word32 *L_tdist,      /* (o) Q27 : distortion                  */
  Word16 rbuf[],        /* (i) Q13 : target vector               */
  Word16 fg_sum[]       /* (i) Q15 : present MA prediction coef. */
)
{
  Word16 j;
  Word16 tmp, tmp2;     /* Q13 */
  Word32 L_acc;         /* Q25 */

  *L_tdist = 0;
  for ( j = 0 ; j < M ; j++ ) {
    /* tmp = (buf - rbuf)*fg_sum */
    tmp = sub( buf[j], rbuf[j] );
    tmp = mult( tmp, fg_sum[j] );

    /* *L_tdist += wegt * tmp * tmp */
    L_acc = L_mult( wegt[j], tmp );
    tmp2 = extract_h( L_shl( L_acc, 4 ) );
    *L_tdist = L_mac( *L_tdist, tmp2, tmp );
  }

  return;
}
#endif /* NEVER_USE_THIS*/

#if NEVER_USE_THIS
void Lsp_last_select(
  Word32 L_tdist[],     /* (i) Q27 : distortion         */
  Word16 *mode_index    /* (o)     : the selected mode  */
)
{
    Word32 L_temp;
  *mode_index = 0;
  L_temp =L_sub(L_tdist[1] ,L_tdist[0]);
  if (  L_temp<0L){
    *mode_index = 1;
  }
  return;
}
#endif /*NEVER_USE_THIS*/

void Get_wegt(		/* used by VAD or DTX*/
  Word16 flsp[],    /* (i) Q13 : M LSP parameters  */
  Word16 wegt[]     /* (o) Q11->norm : M weighting coefficients */
)
{
  Word16 i;
  Word16 tmp;
  Word32 L_acc;
  Word16 sft;
  Word16 buf[M]; /* in Q13 */


  buf[0] = sub( flsp[1], (PI04+8192) );           /* 8192:1.0(Q13) */

  for ( i = 1 ; i < M-1 ; i++ ) {
    tmp = sub( flsp[i+1], flsp[i-1] );
    buf[i] = sub( tmp, 8192 );
  }

  buf[M-1] = sub( (PI92-8192), flsp[M-2] );

  /* */
  for ( i = 0 ; i < M ; i++ ) {
    if ( buf[i] > 0 ){
      wegt[i] = 2048;                    /* 2048:1.0(Q11) */
    }
    else {
      L_acc = L_mult( buf[i], buf[i] );           /* L_acc in Q27 */
      tmp = extract_h( L_shl( L_acc, 2 ) );       /* tmp in Q13 */

      L_acc = L_mult( tmp, CONST10 );             /* L_acc in Q25 */
      tmp = extract_h( L_shl( L_acc, 2 ) );       /* tmp in Q11 */

      wegt[i] = add( tmp, 2048 );                 /* wegt in Q11 */
    }
  }

  /* */
  L_acc = L_mult( wegt[4], CONST12 );             /* L_acc in Q26 */
  wegt[4] = extract_h( L_shl( L_acc, 1 ) );       /* wegt in Q11 */

  L_acc = L_mult( wegt[5], CONST12 );             /* L_acc in Q26 */
  wegt[5] = extract_h( L_shl( L_acc, 1 ) );       /* wegt in Q11 */

  /* wegt: Q11 -> normalized */
  tmp = 0;
  for ( i = 0; i < M; i++ ) {
    if ( sub(wegt[i], tmp) > 0 ) {
      tmp = wegt[i];
    }
  }

  sft = (Word16)norm_s(tmp);
  for ( i = 0; i < M; i++ ) {
    wegt[i] = shl(wegt[i], sft);                  /* wegt in Q(11+sft) */
  }

  return;
}

void Get_freq_prev(Word16 x[MA_NP][M], SITUVAD * pITUVAD)	/* used by VAD or DTX*/
{
  Word16 i;

  for (i=0; i<MA_NP; i++)
    Copy(&(pITUVAD->quaLsp.freq_prev[i][0]), &x[i][0], M);
    /*Copy(&freq_prev[i][0], &x[i][0], M);*/
}
  
#if PETERS_DEACTIVATE_CODER
void Update_freq_prev(Word16 x[MA_NP][M], SITUVAD * pITUVAD)	
{
  Word16 i;

  for (i=0; i<MA_NP; i++)
    Copy(&x[i][0], &(pITUVAD->quaLsp.freq_prev[i][0]), M);
    /*Copy(&x[i][0], &freq_prev[i][0], M);*/
}
#endif /*PETERS_DEACTIVATE_CODER*/


void Lsp_prev_extract_AnnA_opt(			/* used by VAD of DTX. Can not be */
   /* replaced by the G729A equivalent because G729A uses another array fg[]*/
  const Word16 lsp[M],					/* (i) Q13 : unquantized LSP parameters  */
  Word16 lsp_ele[M],					/* (o) Q13 : target vector               */
  /*const*/ Word16 freq_prev[MA_NP][M],		/* (i) Q13 : previous LSP vector         */
  int mode
)
{
  int j;
  const Word16 *pfgsi = fg_sum_inv[mode];
  const Word16 *pfg = fgAnnA[mode][0];
  for ( j = 0 ; j < M ; j++ ) {
    Word32 L_temp = lsp[j] << 15;
    const Word16 *pFreqPrev = &freq_prev[0][j];
    L_temp -= pFreqPrev[0  ] * pfg[0];
    L_temp -= pFreqPrev[  M] * pfg[1];
    L_temp -= pFreqPrev[2*M] * pfg[2];
    L_temp -= pFreqPrev[3*M] * pfg[3];
    pfg += 4;
    lsp_ele[j] = (Word16) ( ((L_temp >> 15) * *pfgsi++) >> 12 ); /* (Word16) by Peter Voigt*/
  }
}



static void Lsp_select_AnnA_opt(	/* Can not be replaced by the*/
	  /* original function of G729A because we want it to be static*/
  const Word16 rbuf[],              /* (i) Q13 : target vector             */
  const Word16 *lspcb1,            /* (i) Q13 : first stage lsp codebook  */
  const Word16 wegt[],              /* (i) norm: weighting coefficients    */
  int pIndex[]
)
{
  int j, k1;
  int buf[M];             /* Q13 */
  Word32 L_dmin1, L_dmin2;              /* Q26 */

  for ( j = 0 ; j < M; j++ )
    buf[j] = rbuf[j] - *lspcb1++;

  pIndex[0] = 0;
  pIndex[1] = 0;
  L_dmin1 = MAX_32;
  L_dmin2 = MAX_32;
  for ( k1 = 0 ; k1 < NC1 ; k1++ ) {
    const Word16 * pLspcb2 = lspcb2[k1];
    const int * pBuf = buf;
    Word32 L_dist1 = 0;
    Word32 L_dist2 = 0;
    for ( j = 0 ; j < NC ; j++ ) {
      int tmp1 = pBuf[0] - pLspcb2[0];
      int tmp2 = pBuf[NC] - pLspcb2[NC];
      ++pLspcb2;
      ++pBuf;
      L_dist1 += tmp1 * (Word16)(( wegt[j] * tmp1 )>>15);
      L_dist2 += tmp2 * (Word16)(( wegt[NC+j] * tmp2 )>>15);
    }

	if(unlikely(L_dist1 < L_dmin1)) {
      L_dmin1 = L_dist1;
      pIndex[0] = k1;
    }

	if(L_dist2 < L_dmin2) {
      L_dmin2 = L_dist2;
      pIndex[1] = k1;
    }
  }
}


void Lsp_expand_AnnA_opt(
  Word16 buf[]
)
{
  int j;
  for ( j = 1 ; j < M ; j++ ) {
    int tmp = buf[j-1] - buf[j] + GAP1;        /* Q13 */
   if ( tmp > 0 ) {
      tmp >>= 1;
#ifdef WIN32
#pragma warning( disable: 4244 )
#endif
	  buf[j-1] -= (Word16)tmp;		/* (Word16) by Peter Voigt*/
      buf[j]   += (Word16)tmp;		/* (Word16) by Peter Voigt*/
#ifdef WIN32
#pragma warning( default: 4244 )    
#endif
   }
  }
  for ( j = 1 ; j < M ; j++ ) {
    int tmp = buf[j-1] - buf[j] + GAP2;        /* Q13 */
    if ( tmp > 0 ) {
      tmp >>= 1;
#ifdef WIN32
#pragma warning( disable: 4244 )
#endif
	  buf[j-1] -= (Word16) tmp;		/* (Word16) by Peter Voigt*/
      buf[j]   += (Word16) tmp;		/* (Word16) by Peter Voigt*/
#ifdef WIN32
#pragma warning( default: 4244 )    
#endif   
	}
  }
}
