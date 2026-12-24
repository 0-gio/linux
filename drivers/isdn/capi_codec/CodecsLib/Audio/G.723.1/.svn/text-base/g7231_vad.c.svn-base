/*
**

** File:        "vad.c"
**
** Description:     Voice Activity Detection
**
** Functions:       Init_Vad()
**                  Vad()
**
**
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
#include "lsp.h"
#include "g7231_vad.h"
#include "coder.h"
#include "AudioEncoderG7231.h"

void    Init_Vad(struct SAudioEncoderG7231 * const this)
{
    int i ;
    this->VadStat.Hcnt = 3 ;
    this->VadStat.Vcnt = 0 ;
    this->VadStat.Penr = 0x00000400L ;
    this->VadStat.Nlev = 0x00000400L ;

    this->VadStat.Aen = 0 ;

    this->VadStat.Polp[0] = 1 ;
    this->VadStat.Polp[1] = 1 ;
    this->VadStat.Polp[2] = SubFrLen ;
    this->VadStat.Polp[3] = SubFrLen ;

    for(i=0; i < LpcOrder; i++) this->VadStat.NLpc[i] = 0;

}

Flag Comp_Vad(struct SAudioEncoderG7231 * const this, Word16 *Dpnt)
{
    int i,j ;

    Word32  Acc0,Acc1 ;
    Word16  Tm0, Tm1, Tm2 ;
    Word16  Minp ;

    Flag    VadState = 1 ;

    static  Word16  ScfTab[11] = {
         9170 ,
         9170 ,
         9170 ,
         9170 ,
        10289 ,
        11544 ,
        12953 ,
        14533 ,
        16306 ,
        18296 ,
        20529 ,
    } ;

    if ( !this->UseVx )
        return VadState ;

    /* Find Minimum pitch period */
    Minp = PitchMax ;
    for ( i = 0 ; i < 4 ; i ++ ) {
        if ( Minp > this->VadStat.Polp[i] )
            Minp = this->VadStat.Polp[i] ;
    }

    /* Check that all are multiplies of the minimum */
    Tm2 = 0 ;
    for ( i = 0 ; i < 4 ; i ++ ) {
        Tm1 = Minp ;
        for ( j = 0 ; j < 8 ; j ++ ) {
            Tm0 = Tm1 - this->VadStat.Polp[i];
            Tm0 = abs_s( Tm0 ) ;
            if ( Tm0 <= 3 )
                Tm2 ++ ;
            Tm1 = Tm1 + Minp ;
        }
    }

    /* Update adaptation enable counter if not periodic and not sine */
    if ( (Tm2 == 4) || (this->CodStat.SinDet < 0) )
        this->VadStat.Aen += 2 ;
    else
        this->VadStat.Aen -- ;

    /* Clip it */
    if ( this->VadStat.Aen > 6 )
        this->VadStat.Aen = 6 ;
    if ( this->VadStat.Aen < 0 )
        this->VadStat.Aen = 0 ;

    /* Inverse filter the data */
    Acc1 = 0L ;
    for ( i = SubFrLen ; i < Frame ; i ++ ) {
		Acc0 = Dpnt[i] << 13;
        for ( j = 0 ; j < LpcOrder ; j ++ )
            Acc0 -= Dpnt[i-j-1] * this->VadStat.NLpc[j];
        Tm0 = round ( Acc0<<1 ) ;
        Acc1 = L_mac( Acc1, Tm0, Tm0 ) ;
	}

    /* Scale the rezidual energy */
    Acc1 = L_mls( Acc1, (Word16) 2913 ) ;

    /* Clip noise level in any case */
    if ( this->VadStat.Nlev > this->VadStat.Penr ) {
        Acc0 = L_sub( this->VadStat.Penr, L_shr( this->VadStat.Penr, 2 ) ) ;
        this->VadStat.Nlev = L_add( Acc0, L_shr( this->VadStat.Nlev, 2 ) ) ;
    }


    /* Update the noise level, if adaptation is enabled */
    if ( !this->VadStat.Aen ) {
        this->VadStat.Nlev = L_add( this->VadStat.Nlev, L_shr( this->VadStat.Nlev, 5 ) ) ;
    }
    /* Decay Nlev by small amount */
    else {
        this->VadStat.Nlev = L_sub( this->VadStat.Nlev, L_shr( this->VadStat.Nlev,11 ) ) ;
    }

    /* Update previous energy */
    this->VadStat.Penr = Acc1 ;

    /* CLip Noise Level */
    if ( this->VadStat.Nlev < 0x00000080L )
        this->VadStat.Nlev = 0x00000080L ;
    if ( this->VadStat.Nlev > 0x0001ffffL )
        this->VadStat.Nlev = 0x0001ffffL ;

    /* Compute the treshold */
    Acc0 = L_shl( this->VadStat.Nlev, 13 ) ;
    Tm0 = norm_l( Acc0 ) ;
    Acc0 = L_shl( Acc0, Tm0 ) ;
    Acc0 &= 0x3f000000L ;
    Acc0 <<= 1 ;
    Tm1 = extract_h( Acc0 ) ;
    Acc0 = L_deposit_h( ScfTab[Tm0] ) ;
    Acc0 = L_mac( Acc0, Tm1, ScfTab[Tm0-1] ) ;
    Acc0 = L_msu( Acc0, Tm1, ScfTab[Tm0] ) ;
    Tm1 = extract_h( Acc0 ) ;
    Tm0 = extract_l( L_shr( this->VadStat.Nlev, 2 ) ) ;
    Acc0 = L_mult( Tm0, Tm1 ) ;
    Acc0 >>= 11 ;

    /* Compare with the treshold */
    if ( Acc0 > Acc1 )
        VadState = 0 ;

    /* Do the various counters */
    if ( VadState ) {
        this->VadStat.Vcnt ++ ;
        this->VadStat.Hcnt ++ ;
    }
    else {
        this->VadStat.Vcnt -- ;
        if ( this->VadStat.Vcnt < 0 )
            this->VadStat.Vcnt = 0 ;
    }

    if ( this->VadStat.Vcnt >= 2 ) {
        this->VadStat.Hcnt = 6 ;
        if ( this->VadStat.Vcnt >= 3 )
            this->VadStat.Vcnt = 3 ;
    }

    if ( this->VadStat.Hcnt ) {
        VadState = 1 ;
        if ( this->VadStat.Vcnt == 0 )
            this->VadStat.Hcnt -- ;
    }

    /* Update Periodicy detector */
    this->VadStat.Polp[0] = this->VadStat.Polp[2] ;
    this->VadStat.Polp[1] = this->VadStat.Polp[3] ;

    return VadState ;
}







