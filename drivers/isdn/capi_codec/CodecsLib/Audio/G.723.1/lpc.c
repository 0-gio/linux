/*
**
** File:    lpc.c
**
** Description: Functions that implement linear predictive coding 
**      (LPC) operations.  
**
** Functions:
**
**  Computing LPC coefficients:
**
**      Comp_Lpc()
**      Durbin()
**
**  Perceptual noise weighting:
**
**      Wght_Lpc()
**      Error_Wght()
**
**  Computing combined impulse response:
**
**      Comp_Ir()
**
**  Computing ringing response:
**
**      Sub_Ring()
**      Upd_Ring()
**
**  Synthesizing speech:
**
**      Synt()
**      Spf()
*/

/*
    ITU-T G.723 Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

#include <stdio.h>

#include "stdafx.h"
#include "../typedef.h"
#include "../basop.h"
#include "cst_lbc.h"
#include "tab_lbc.h"
#include "coder.h"
#include "decod.h"
#include "util_lbc.h"
#include "lpc.h"
#include "cod_cng.h"
#include "AudioEncoderG7231.h"
#include "AudioDecoderG7231.h"

/*
**
** Function:        Comp_Lpc()
**
** Description:     Computes the tenth-order LPC filters for an
**          entire frame.  For each subframe, a
**          Hamming-windowed block of 180 samples,
**          centered around the subframe, is used to
**          compute eleven autocorrelation coefficients.
**          The Levinson-Durbin algorithm then generates
**          the LPC coefficients.  This function requires
**          a look-ahead of one subframe, and hence
**          introduces a 7.5 ms encoding delay.
**
** Links to text:   Section 2.4
**
** Arguments:
**
**  Word16 *UnqLpc      Empty Buffer
**  Word16 PrevDat[]    Previous 2 subframes of samples (120 words)
**  Word16 DataBuff[]   Current frame of samples (240 words)
**
** Outputs:

**
**  Word16 UnqLpc[]     LPC coefficients for entire frame (40 words)
**
** Return value:    None
**
*/
void  Comp_Lpc( struct SAudioEncoderG7231 * const this, Word16 *UnqLpc, Word16 *PrevDat, Word16 *DataBuff )
{
    int   i,j,k ;

    Word16   Dpnt[Frame+LpcFrame-SubFrLen] ;
    Word16   Vect[LpcFrame] ;
    Word16   Acf_sf[LpcOrderP1*SubFrames];
    Word16   ShAcf_sf[SubFrames];
    Word16   Exp   ;
    Word16   *curAcf;
    Word16   Pk2;

    Word32   Acc0,Acc1   ;

    /*
     * Generate a buffer of 360 samples.  This consists of 120 samples
     * from the previous frame and 240 samples from the current frame.
     */
    for ( i = 0 ; i < LpcFrame-SubFrLen ; i ++ )
        Dpnt[i] = PrevDat[i] ;
    for ( i = 0 ; i < Frame ; i ++ )
        Dpnt[i+LpcFrame-SubFrLen] = DataBuff[i] ;


    /*
     * Repeat for all subframes
     */
    curAcf = Acf_sf;
    for ( k = 0 ; k < SubFrames ; k ++ ) {


        /*
        * Do windowing
        */

        /* Get block of 180 samples centered around current subframe */
		Word16 shift;
		Word16 tmp1 = 0;

		//find maximum

		for( i = 0; i < LpcFrame; i++) {
			Word16 tmp0 = abs_s(Dpnt[k*SubFrLen+i]);
			if(tmp0 > tmp1) {
				tmp1 = tmp0;
			}
		}

		ShAcf_sf[k] = shift =  norm_s(tmp1) - (Word16)3;

        Acc1 = (Word32) 0 ;
		if(shift >= 0) {
			for ( i = 0 ; i < LpcFrame ; i ++ ) {
				Word16 temp = (Word16) (Dpnt[k*SubFrLen+i]<<(shift));
				temp = mult_r(temp, HammingWindowTable[i]) ;
				Vect[i] = temp;
				Acc1 += temp*temp; 
			}
		}
		else {
			for ( i = 0 ; i < LpcFrame ; i ++ ) {
				Word16 temp = (Word16) (Dpnt[k*SubFrLen+i]>>(-shift));
				temp = mult_r(temp, HammingWindowTable[i]) ;
				Vect[i] = temp;
				Acc1 += temp*temp; 
			}
		}
		
        /* Apply a white noise correction factor of (1025/1024) */
        Acc0 = L_shr( Acc1, (Word16) RidgeFact ) ;
        Acc1 = L_add( Acc1, Acc0 ) ;

        /* Normalize the energy */
        Exp = norm_l( Acc1 ) ;
        Acc1 = L_shl( Acc1, Exp ) ;

        curAcf[0] = round( Acc1 ) ;
        if(curAcf[0] == 0) {
            for ( i = 1 ; i <= LpcOrder ; i ++ )
                curAcf[i] = 0;
            ShAcf_sf[k] = 40;
        }
        else {
            /* Compute the rest of the autocorrelation coefficients.
               Multiply them by a binomial coefficients lag window. */
            for ( i = 1 ; i <= LpcOrder ; i ++ ) {
                Acc1 = (Word32) 0 ;
                for ( j = i ; j < LpcFrame ; j ++ ) {
                    Acc1 += Vect[j]*Vect[j-i] ;
				}
                Acc0 = L_shl( Acc1, Exp ) ;
                Acc0 = L_mls( Acc0, BinomialWindowTable[i-1] ) ;
                curAcf[i] = round(Acc0) ;
            }
            /* Save Acf scaling factor */
            ShAcf_sf[k] = add(Exp, shl(ShAcf_sf[k], 1));
        }

        /*
         * Apply the Levinson-Durbin algorithm to generate the LPC
         * coefficients
        */
        Durbin( &UnqLpc[k*LpcOrder], &curAcf[1], curAcf[0], &Pk2 );
        this->CodStat.SinDet <<= 1;
        if ( Pk2 > 0x799a ) {
            this->CodStat.SinDet ++ ;
        }
        curAcf += LpcOrderP1;
    }

    /* Update sine detector */
    this->CodStat.SinDet &= 0x7fff ;

    j = this->CodStat.SinDet ;
    k = 0 ;
    for ( i = 0 ; i < 15 ; i ++ ) {
        k += j & 1 ;
        j >>= 1 ;
    }
    if ( k >= 14 )
        this->CodStat.SinDet |= 0x8000 ;

    /* Update CNG Acf memories */
    Update_Acf(this, Acf_sf, ShAcf_sf);

}


/*
**
** Function:        Durbin()
**
** Description:     Implements the Levinson-Durbin algorithm for a
**          subframe.  The Levinson-Durbin algorithm
**          recursively computes the minimum mean-squared
**          error (MMSE) linear prediction filter based on the
**          estimated autocorrelation coefficients.
**
** Links to text:   Section 2.4
**
** Arguments:       
**
**  Word16 *Lpc Empty buffer
**  Word16 Corr[]   First- through tenth-order autocorrelations (10 words)
**  Word16 Err  Zeroth-order autocorrelation, or energy
**
** Outputs:     
**
**  Word16 Lpc[]    LPC coefficients (10 words)
**
** Return value:    The error
**
*/
Word16  Durbin( Word16 *Lpc, Word16 *Corr, Word16 Err, Word16 *Pk2 )
{
    int   i,j   ;

    Word16   Temp[LpcOrder] ;
    Word16   Pk ;

    Word32   Acc0,Acc1,Acc2 ;

 /*
  * Initialize the LPC vector
  */
    for ( i = 0 ; i < LpcOrder ; i ++ )
        Lpc[i] = (Word16) 0 ;

 /*
  * Do the recursion.  At the ith step, the algorithm computes the
  * (i+1)th - order MMSE linear prediction filter.
  */
    for ( i = 0 ; i < LpcOrder ; i ++ ) {

/*
 * Compute the partial correlation (parcor) coefficient
 */

        /* Start parcor computation */
        Acc0 = L_deposit_h( Corr[i] ) ;
        Acc0 = L_shr( Acc0, (Word16) 2 ) ;
        for ( j = 0 ; j < i ; j ++ )
            Acc0 = L_msu( Acc0, Lpc[j], Corr[i-j-1] ) ;
        Acc0 = L_shl( Acc0, (Word16) 2 ) ;

        /* Save sign */
        Acc1 = Acc0 ;
        Acc0 = L_abs( Acc0 ) ;

        /* Finish parcor computation */
        Acc2 = L_deposit_h( Err ) ;
        if ( Acc0 >= Acc2 ) {
            *Pk2 = 32767;
            break ;
        }

        Pk = div_l( Acc0, Err ) ;

        if ( Acc1 >= 0 )
            Pk = negate(Pk) ;

 /*
  * Sine detector
  */
        if ( i == 1 ) *Pk2 = Pk;

 /*
  * Compute the ith LPC coefficient
  */
        Acc0 = L_deposit_h( negate(Pk) ) ;
        Acc0 = L_shr( Acc0, (Word16) 2 ) ;
        Lpc[i] = round( Acc0 ) ;

 /*
  * Update the prediction error
  */
        Acc1 = L_mls( Acc1, Pk ) ;
        Acc1 = L_add( Acc1, Acc2 ) ;
        Err = round( Acc1 ) ;

 /*
  * Compute the remaining LPC coefficients
  */
        for ( j = 0 ; j < i ; j ++ )
            Temp[j] = Lpc[j] ;

        for ( j = 0 ; j < i ; j ++ ) {
            Acc0 = L_deposit_h( Lpc[j] ) ;
            Acc0 = L_mac( Acc0, Pk, Temp[i-j-1] ) ;
            Lpc[j] = round( Acc0 ) ;
        }
    }

    return Err ;
}

/*
**
** Function:        Wght_Lpc()
**
** Description:     Computes the formant perceptual weighting
**          filter coefficients for a frame.  These
**          coefficients are geometrically scaled versions
**          of the unquantized LPC coefficients.
**
** Links to text:   Section 2.8  
**
** Arguments:       
**
**  Word16 *PerLpc      Empty Buffer
**  Word16 UnqLpc[]     Unquantized LPC coefficients (40 words)
**
** Outputs:     

**
**  Word16 PerLpc[]     Perceptual weighting filter coefficients
**              (80 words)
**
** Return value:    None
**
*/
void  Wght_Lpc( Word16 *PerLpc, Word16 *UnqLpc )
{
    int   i,j   ;


 /*
  * Do for all subframes
  */
    for ( i = 0 ; i < SubFrames ; i ++ ) {


 /*
  * Compute the jth FIR coefficient by multiplying the jth LPC
  * coefficient by (0.9)^j.
  */
        for ( j = 0 ; j < LpcOrder ; j ++ )
            PerLpc[j] = mult_r( UnqLpc[j], PerFiltZeroTable[j] ) ;
        PerLpc += LpcOrder ;


/*
 * Compute the jth IIR coefficient by multiplying the jth LPC
 * coefficient by (0.5)^j.
 */
        for ( j = 0 ; j < LpcOrder ; j ++ )
            PerLpc[j] = mult_r( UnqLpc[j], PerFiltPoleTable[j] ) ;
        PerLpc += LpcOrder ;
        UnqLpc += LpcOrder ;
    }
}

/*
**
** Function:        Error_Wght()
**
** Description:     Implements the formant perceptual weighting
**          filter for a frame. This filter effectively
**          deemphasizes the formant frequencies in the
**          error signal.
**
** Links to text:   Section 2.8
**
** Arguments:
**
**  Word16 Dpnt[]       Highpass filtered speech x[n] (240 words)
**  Word16 PerLpc[]     Filter coefficients (80 words)
**
** Inputs:
**
**  this->CodStat.WghtFirDl[] FIR filter memory from previous frame (10 words)
**  this->CodStat.WghtIirDl[] IIR filter memory from previous frame (10 words)

**
** Outputs:
**
**  Word16 Dpnt[]       Weighted speech f[n] (240 words)
**
** Return value:    None
**
*/
void  Error_Wght( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *PerLpc )
{
    int   i,j,k ;
    Word32   Acc0  ;
	int index = Frame;
// we use the same buffer for iir and fir
// at the beginning :      ! Frame==240 bytes ! FIR (10 Bytes) ! IIR (10 Bytes) !
// for a given index :     ! index bytes ! FIR (10 Bytes) ! IIR (10 Bytes) !    !

	Word16 * firBuf = this->TempBuffer;
	Word16 * iirBuf = firBuf + LpcOrder;

	for(i=0; i<LpcOrder; i++) {
		firBuf[index + i] = this->CodStat.WghtFirDl[i];
		iirBuf[index + i] = this->CodStat.WghtIirDl[i];
	}

/*
 * Do for all subframes
 */
    for ( k = 0 ; k < SubFrames ; k ++ ) {

        for ( i = 0 ; i < SubFrLen ; i ++, index--  ) {

            /* FIR Filter */
            /* And IIR Filter */
			Acc0 = *Dpnt << 13 ;
            firBuf[index-1] = *Dpnt ;

			for ( j = 0 ; j < LpcOrder ; j ++ ) {
                Acc0 -= PerLpc[j] * firBuf[index+j] ;
                Acc0 += PerLpc[LpcOrder+j] * iirBuf[index+j] ;
			}

            *Dpnt ++ = iirBuf[index-1] = (Word16)( (Acc0 + 0x1000) >> 13 ) ;
        }
        PerLpc += 2*LpcOrder ;
    }

	for(i=0; i<LpcOrder; i++) {
		this->CodStat.WghtFirDl[i] = firBuf[i];
		this->CodStat.WghtIirDl[i] = iirBuf[i];
	}
}

/*
**
** Function:        Comp_Ir()
**
** Description:     Computes the combined impulse response of the
**          formant perceptual weighting filter, harmonic
**          noise shaping filter, and synthesis filter for
**          a subframe.
**
** Links to text:   Section 2.12
**
** Arguments:
**
**  Word16 *ImpResp     Empty Buffer
**  Word16 QntLpc[]     Quantized LPC coefficients (10 words)
**  Word16 PerLpc[]     Perceptual filter coefficients (20 words)
**  PWDEF Pw        Harmonic noise shaping filter parameters
**
** Outputs:
**
**  Word16 ImpResp[]    Combined impulse response (60 words)
**
** Return value:    None
**
*/
void  Comp_Ir( struct SAudioEncoderG7231 * const this, Word16 *ImpResp, Word16 *QntLpc, Word16 *PerLpc, PWDEF Pw )
{
    int   i,j   ;
	int index = SubFrLen;

	Word16 * FirDl = this->TempBuffer;
	Word16 * IirDl = FirDl + LpcOrder;
	Word16 * Temp = this->TempBuffer + (SubFrLen+LpcOrder) ;

    Word32   Acc0,Acc1 ;


 /*
  * Clear all memory.  Impulse response calculation requires
  * an all-zero initial state.
  */

    /* Perceptual weighting filter */
    for ( i = 0 ; i < LpcOrder ; i ++ )
        FirDl[index + i] = IirDl[index + i] = (Word16) 0 ;

    /* Harmonic noise shaping filter */
    for ( i = 0 ; i < PitchMax+SubFrLen ; i ++ )
        Temp[i] = (Word16) 0 ;


 /*
  * Input a single impulse
  */

    Acc0 = (Word32) 0x02000000L ;

 /*
  * Do for all elements in a subframe
  */
    for ( i = 0 ; i < SubFrLen ; i ++, index-- ) {

 /*
  * Synthesis filter
  */
        for ( j = 0 ; j < LpcOrder ; j ++ )
			Acc0 += QntLpc[j]*FirDl[index+j];

 /*
  * Perceptual weighting filter
  */
		FirDl[index-1] = (Word16)( (Acc0 + 0x1000)>>13 ) ;

		Acc1 = 0;

        /* FIR part */
        /* And Iir part */
		for ( j = 0 ; j < LpcOrder ; j ++ ) {
			Acc0 -= PerLpc[j]*FirDl[index+j] ;
            Acc1 += PerLpc[LpcOrder+j]*IirDl[index+j] ;
		}

		Acc0 = (Acc0<<1) + Acc1;

		Temp[PitchMax+i] = IirDl[index-1] = (Word16)( (Acc0 + 0x1000) >> 13);

 /*
  * Harmonic noise shaping filter
  */

		ImpResp[i] = (Word16)(((IirDl[index-1]<<15) - Pw.Gain*Temp[PitchMax-Pw.Indx+i] + 0x4000) >> 15 );

        Acc0 = (Word32) 0 ;
    }

}

/*
**
** Function:        Sub_Ring()
**
** Description:     Computes the zero-input response of the
**          combined formant perceptual weighting filter,
**          harmonic noise shaping filter, and synthesis
**          filter for a subframe.  Subtracts the
**          zero-input response from the harmonic noise
**          weighted speech vector to produce the target 
**          speech vector.
**
** Links to text:   Section 2.13
**
** Arguments:       
**
**  Word16 Dpnt[]       Harmonic noise weighted vector w[n] (60 words)
**  Word16 QntLpc[]     Quantized LPC coefficients (10 words)
**  Word16 PerLpc[]     Perceptual filter coefficients (20 words)
**  Word16 PrevErr[]    Harmonic noise shaping filter memory (145 words)
**  PWDEF Pw        Harmonic noise shaping filter parameters
**  
** Inputs:
**
**  this->CodStat.RingFirDl[] Perceptual weighting filter FIR memory from 
**               previous subframe (10 words)
**  this->CodStat.RingIirDl[] Perceptual weighting filter IIR memory from 
**               previous subframe (10 words)
**
** Outputs:     
**
**  Word16 Dpnt[]       Target vector t[n] (60 words)
**
** Return value:    None
**
*/
void  Sub_Ring( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *QntLpc, Word16 *PerLpc, Word16
*PrevErr, PWDEF Pw )
{
    int   i,j,index = SubFrLen;

	Word16 * FirDl = this->TempBuffer;
	Word16 * IirDl = FirDl + LpcOrder;
	Word16 * Temp = this->TempBuffer + SubFrLen + 2*LpcOrder;


 /*
  * Initialize the memory
  */
    for ( i = 0 ; i < PitchMax ; i ++ )
        Temp[i] = PrevErr[i] ;

    for ( i = 0 ; i < LpcOrder ; i ++ ) {
        FirDl[SubFrLen+i] = this->CodStat.RingFirDl[i] ;
        IirDl[SubFrLen+i] = this->CodStat.RingIirDl[i] ;
    }

 /*
  * Do for all elements in a subframe
  */
    for ( i = 0 ; i < SubFrLen ; i ++, index-- ) {

 /*
  * Input zero
  */
        Word32 Acc0 = 0 ;
 /*
  * Synthesis filter
  */
		for ( j = 0 ; j < LpcOrder ; j ++ )
            Acc0 += QntLpc[j] * FirDl[index+j] ;

		FirDl[index-1] = (Word16)( (Acc0 + 0x1000) >> 13 );
 /*
  * Perceptual weighting filter
  */

        /* Fir and Iir */
		for ( j = 0 ; j < LpcOrder ; j ++ ) {
            Acc0 -= PerLpc[j] * FirDl[index+j] ;
            Acc0 += PerLpc[LpcOrder+j] * IirDl[index+j] ;
		}

		Temp[PitchMax+i] = IirDl[index-1] = (Word16) (( Acc0 + 0x1000 ) >> 13);

 /*
  * Do the harmonic noise shaping filter and subtract the result
  * from the harmonic noise weighted vector.
  */
        Acc0 = L_deposit_h( sub( Dpnt[i], IirDl[index-1] ) ) ;
        Acc0 = L_mac( Acc0, Pw.Gain, Temp[PitchMax-(int)Pw.Indx+i] ) ;
        Dpnt[i] = round ( Acc0 ) ;
    }
}

/*
**
** Function:        Upd_Ring()
**
** Description:     Updates the memory of the combined formant
**          perceptual weighting filter, harmonic noise
**          shaping filter, and synthesis filter for a
**          subframe.  The update is done by passing the
**          current subframe's excitation through the
**          combined filter.
**
** Links to text:   Section 2.19
**
** Arguments:       
**
**  Word16 Dpnt[]       Decoded excitation for the current subframe e[n] 
**               (60 words)
**  Word16 QntLpc[]     Quantized LPC coefficients (10 words)
**  Word16 PerLpc[]     Perceptual filter coefficients (20 words)
**  Word16 PrevErr[]    Harmonic noise shaping filter memory (145 words)
**  
** Inputs:
**
**  this->CodStat.RingFirDl[] Perceptual weighting filter FIR memory from 

**               previous subframe (10 words)
**  this->CodStat.RingIirDl[] Perceptual weighting filter IIR memory from 
**               previous subframe (10 words)
**
** Outputs:     
**
**  Word16 PrevErr[]    Updated harmonic noise shaping filter memory 
**  this->CodStat.RingFirDl[] Updated perceptual weighting filter FIR memory 
**  this->CodStat.RingIirDl[] Updated perceptual weighting filter IIR memory 
**
** Return value:    None
**
*/
void  Upd_Ring( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *QntLpc, Word16 *PerLpc, Word16
*PrevErr )
{
    int   i,j   ;
	int index = SubFrLen;

	// !! : use of th same buffer for both
	Word16 * firBuffer = this->TempBuffer;
	Word16 * iirBuffer = this->TempBuffer + LpcOrder;

 /*
  * Shift the harmonic noise shaping filter memory
  */
    for ( i = SubFrLen ; i < PitchMax ; i ++ )
        PrevErr[i-SubFrLen] = PrevErr[i] ;

 /*
  * Init Buffer (double used)
  */
	for( i = 0; i < LpcOrder; i++) {
		firBuffer[index + i] = this->CodStat.RingFirDl[i];
		iirBuffer[index + i] = this->CodStat.RingIirDl[i];
	}

 /*
  * Do for all elements in the subframe
  */
    for ( i = 0 ; i < SubFrLen ; i ++, index-- ) {

 /*
  * Input the current subframe's excitation
  */
		Word32 Acc0 = Dpnt[i] << 12 ;

 /*
  * Synthesis filter
  */
        for ( j = 0 ; j < LpcOrder ; j ++ )
            Acc0 += QntLpc[j]*firBuffer[index+j];

		/* Update FIR memory */
        firBuffer[index-1] = (Word16) ( (Acc0 + 0x1000) >> 13 ) ;
        Dpnt[i] = shl( firBuffer[index-1], (Word16) 1 ) ;
 /*
  * Perceptual weighting filter
  */

        /* FIR part */
        /* And IIR part */
		for ( j = 0 ; j < LpcOrder ; j ++ ) {
			Acc0 -= PerLpc[j] * firBuffer[index+j];
            Acc0 += PerLpc[LpcOrder+j] * iirBuffer[index+j] ;
		}


        /* Update IIR memory */
        /* And Update harmonic noise shaping memory */
        PrevErr[PitchMax-SubFrLen+i] = iirBuffer[index-1] = (Word16)( (Acc0 + 0x1000) >> 13 ) ;
    }

	for( i = 0; i < LpcOrder; i++) {
		this->CodStat.RingFirDl[i] = firBuffer[i];
		this->CodStat.RingIirDl[i] = iirBuffer[i];
	}
}

/*
**
** Function:        Synt()
**
** Description:     Implements the decoder synthesis filter for a
**          subframe.  This is a tenth-order IIR filter.
**
** Links to text:   Section 3.7
**
** Arguments:       
**
**  Word16 Dpnt[]       Pitch-postfiltered excitation for the current
**               subframe ppf[n] (60 words)
**  Word16 Lpc[]        Quantized LPC coefficients (10 words)
**  
** Inputs:
**
**  this->DecStat.SyntIirDl[] Synthesis filter memory from previous
subframe (10 words)
**
** Outputs:     
**
**  Word16 Dpnt[]       Synthesized speech vector sy[n]
**  this->DecStat.SyntIirDl[] Updated synthesis filter memory 
**
** Return value:    None
**
*/
void     Synt( struct SAudioDecoderG7231 * const this, Word16 *Dpnt, Word16 *Lpc )
{
    int   i,j   ;
	int index = SubFrLen;

    Word32   Acc0  ;
	Word16   iirBuffer[SubFrLen+LpcOrder];

 /*
  * Init iirBuffer
  */
	for( i = 0 ; i < LpcOrder ; i ++ ) {
		iirBuffer[index + i] = this->DecStat.SyntIirDl[i];
	}

 /*
  * Do for all elements in the subframe
  */
    for ( i = 0 ; i < SubFrLen ; i ++, index -- ) {

 /*
  * Input the current subframe's excitation
  */
        Acc0 = Dpnt[i] << 12 ;
 /*
  * Synthesis
  */

        /* Filter */
        for ( j = 0 ; j < LpcOrder ; j ++ )
            Acc0 += Lpc[j] * iirBuffer[index+j] ;

        /* Update memory */
        Acc0 = L_shl( Acc0, (Word16) 3 ) ;
        Dpnt[i] = iirBuffer[index-1] = round( Acc0 ) ;

    }

 /*
  * Scale output if postfilter is off.  (Otherwise output is
  * scaled by the gain scaling unit.)
  */
	if(!this->UsePf) {
		for(i=0; i<SubFrLen; i++) {
			Dpnt[i] = shl(Dpnt[i], 1);
		}
	}

	for( i = 0 ; i < LpcOrder ; i ++ ) {
		this->DecStat.SyntIirDl[i] = iirBuffer[i] ;
	}
}

/*
**
** Function:        Spf()
**
** Description:     Implements the formant postfilter for a
**          subframe.  The formant postfilter is a
**          10-pole, 10-zero ARMA filter followed by a
**          single-tap tilt compensation filter.
**
** Links to text:   Section 3.8
**
** Arguments:
**
**  Word16 Tv[]     Synthesized speech vector sy[n] (60 words)
**  Word16 Lpc[]        Quantized LPC coefficients (10 words)
**
** Inputs:
**
**  this->DecStat.PostIirDl[] Postfilter IIR memory from previous
subframe (10 words)
**  this->DecStat.PostFirDl[] Postfilter FIR memory from previous
subframe (10 words)
**  this->DecStat.Park        Previous value of compensation filter parameter
**
** Outputs:
**
**  Word16 Tv[]     Postfiltered speech vector pf[n] (60 words)
**  this->DecStat.PostIirDl[] Updated postfilter IIR memory
**  this->DecStat.PostFirDl[] Updated postfilter FIR memory
**  this->DecStat.Park        Updated compensation filter parameter
**
** Return value: Input vector energy
**
*/
Word32  Spf( struct SAudioDecoderG7231 * const this, Word16 *Tv, Word16 *Lpc )
{
    int   i,j   ;

    Word32   Acc0,Acc1   ;
    Word32   Sen ;
    Word16   Tmp ;
    Word16   Exp ;

    Word16   FirCoef[LpcOrder] ;
    Word16   IirCoef[LpcOrder] ;

    Word16   TmpVect[SubFrLen] ;

 /*
  * Compute ARMA coefficients.  Compute the jth FIR coefficient by
  * multiplying the jth quantized LPC coefficient by (0.65)^j.
  * Compute the jth IIR coefficient by multiplying the jth quantized
  * LPC coefficient by (0.75)^j.  This emphasizes the formants in
  * the frequency response.
  */

// 441 < PostFiltZeroTable[i] <= 21299
// Overflow are not possible
    for ( i = 0 ; i < LpcOrder ; i ++ ) {
        FirCoef[i] = (Lpc[i] * PostFiltZeroTable[i] + 0x4000) >> 15 ;
        IirCoef[i] = (Lpc[i] * PostFiltPoleTable[i] + 0x4000) >> 15 ;
    }

 /*
  * Normalize the speech vector.
  */
	{
		Word16  tmp0, tmp1   ;

		/* Find absolute maximum */
		tmp1 = (Word16) 0 ;
		for ( i = 0 ; i < SubFrLen ; i ++ ) {
			tmp0 = abs_s( Tv[i] ) ;
			if ( tmp0 > tmp1 )
				tmp1 = tmp0 ;
		}

		/* Get the shift count */
		Exp = norm_s( tmp1 ) - 3;

		if(Exp >= 0) {
			for ( i = 0 ; i < SubFrLen ; i ++ ) {
				TmpVect[i] = (Word16) (Tv[i]<<(Exp));
			}
		}
		else {
			for ( i = 0 ; i < SubFrLen ; i ++ ) {
				TmpVect[i] = (Word16) (Tv[i]>>(-Exp));
			}
		}
	}
 /*
  * Compute the first two autocorrelation coefficients R[0] and R[1]
  */
    Acc0 = (Word32) 0 ;
    Acc1 = TmpVect[0] * TmpVect[0] ;
    for ( i = 1 ; i < SubFrLen ; i ++ ) {
        Acc0 += TmpVect[i] * TmpVect[i-1];
        Acc1 += TmpVect[i] * TmpVect[i]  ;
    }
	Acc0 <<= 1;
	Acc1 <<= 1;

 /*
  * Scale the energy for the later use.
  */
    Sen = L_shr( Acc1, (Word16)(2*Exp + 4) ) ;

 /*
  * Compute the first-order partial correlation coefficient of the
  * input speech vector.
  */
    Tmp = extract_h( Acc1 ) ;
    if ( Tmp != (Word16) 0 ) {

        /* Compute first parkor */
        Acc0 = L_shr( Acc0, (Word16) 1 ) ;
        Acc1 = Acc0 ;
        Acc0 = L_abs( Acc0 ) ;

        Tmp = div_l( Acc0, Tmp ) ;

        if ( Acc1 < (Word32) 0 )
            Tmp = negate( Tmp ) ;
    }
    else
        Tmp = (Word16) 0 ;

 /*
  * Compute the compensation filter parameter and update the memory
  */
    Acc0 = L_deposit_h( this->DecStat.Park ) ;
    Acc0 = L_msu( Acc0, this->DecStat.Park, (Word16) 0x2000 ) ;
    Acc0 = L_mac( Acc0, Tmp, (Word16) 0x2000 ) ;
    this->DecStat.Park = round( Acc0 ) ;

    Tmp  = (( this->DecStat.Park * PreCoef ) >> 15) & 0xfffc;


 /*
  *  Do for all elements in the subframe
  */
	{
		// we use the same buffer for IIR and FIR
		// IIR values always have an offset of 10 Word16 to FIR values
		Word16   FirBuf[SubFrLen+2*LpcOrder];
		Word16 * IirBuf = FirBuf + LpcOrder;
		int index = SubFrLen;

		for( i = 0; i < LpcOrder; i++) {
			FirBuf[SubFrLen+i] = this->DecStat.PostFirDl[i];
			IirBuf[SubFrLen+i] = this->DecStat.PostIirDl[i];
		}

		for ( i = 0 ; i < SubFrLen ; i ++ , index--) {

	/*
	* Input the speech vector
	*/
			Acc0 = Tv[i]<<13;
	/*
	* Formant postfilter
	*/

			/* FIR part */
			/* And IIR part */
			for ( j = 0 ; j < LpcOrder ; j ++ ) {
				Acc0 -= FirCoef[j] * FirBuf[index+j];
				Acc0 += IirCoef[j] * IirBuf[index+j];
			}

			/* Update FIR memory */
			FirBuf[index - 1] = Tv[i] ;

			/* Update IIR memory */

			Acc0 = L_shl( Acc0, (Word16) 3 ) ;
			IirBuf[index - 1] = round( Acc0 ) ;

	/*
	* Compensation filter
	*/
			Acc1 = L_mac( Acc0, IirBuf[index], Tmp ) ;

			Tv[i] = round( Acc1 ) ;
		}

		for( i = 0; i < LpcOrder; i++) {
			this->DecStat.PostFirDl[i] = FirBuf[i];
			this->DecStat.PostIirDl[i] = IirBuf[i];
		}
	}
    return Sen ;
}

