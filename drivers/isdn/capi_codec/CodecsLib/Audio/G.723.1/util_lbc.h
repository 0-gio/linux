/*
**
** File:        "util_lbc.h"
**
** Description:     Function prototypes for "util_lbc.c"
**  
*/

/*
    ITU-T G.723 Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

struct SAudioEncoderG7231;
struct SAudioDecoderG7231;
struct SAudioCodecG7231;

void    SHLIB_LOCAL_SYMBOL Read_lbc( Word16 *Dpnt, int Len, FILE *Fp );
void    SHLIB_LOCAL_SYMBOL Write_lbc( Word16 *Dpnt, int Len, FILE *Fp );
void    SHLIB_LOCAL_SYMBOL Rem_Dc( struct SAudioEncoderG7231 * const this, Word16 *Dpnt );
Word16  SHLIB_LOCAL_SYMBOL Vec_Norm( Word16 *Vect, Word16 Len );
void    SHLIB_LOCAL_SYMBOL Mem_Shift( Word16 *PrevDat, Word16 *DataBuff );
void    SHLIB_LOCAL_SYMBOL Line_Pack( const struct SAudioCodecG7231 * const this, LINEDEF *Line, char *Vout, Word16 Ftyp );
Word16* SHLIB_LOCAL_SYMBOL Par2Ser( Word32 Inp, Word16 *Pnt, int BitNum );
LINEDEF SHLIB_LOCAL_SYMBOL Line_Unpk( struct SAudioCodecG7231 * const this, char *Vinp, Word16 *Ftyp, Word16 Crc );
Word32  SHLIB_LOCAL_SYMBOL Ser2Par( Word16 **Pnt, int Count );
Word32  SHLIB_LOCAL_SYMBOL Comp_En( Word16 *Dpnt );
Word16  SHLIB_LOCAL_SYMBOL Sqrt_lbc( Word32 Num );
Word16  SHLIB_LOCAL_SYMBOL Rand_lbc( Word16 *p );
void    SHLIB_LOCAL_SYMBOL Scale( struct SAudioDecoderG7231 * const this, Word16 *Tv, Word32 Sen );

void    SHLIB_LOCAL_SYMBOL Line_Wr( char *, FILE * ) ;
int     SHLIB_LOCAL_SYMBOL Line_Rd( char *, FILE * ) ;
