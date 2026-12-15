/*
**
** File:        "lpc.h"
**
** Description:     Function prototypes for "lpc.c"
**  
*/

/*
    ITU-T G.723 Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

struct SAudioDecoderG7231;
struct SAudioEncoderG7231;

void    SHLIB_LOCAL_SYMBOL Comp_Lpc( struct SAudioEncoderG7231 * const this, Word16 *UnqLpc, Word16 *PrevDat, Word16 *DataBuff );
Word16  SHLIB_LOCAL_SYMBOL Durbin( Word16 *Lpc, Word16 *Corr, Word16 Err, Word16 *Pk2 );
void    SHLIB_LOCAL_SYMBOL Wght_Lpc( Word16 *PerLpc, Word16 *UnqLpc );
void    SHLIB_LOCAL_SYMBOL Error_Wght( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *PerLpc );
void    SHLIB_LOCAL_SYMBOL Comp_Ir( struct SAudioEncoderG7231 * const this, Word16 *ImpResp, Word16 *QntLpc, Word16 *PerLpc, PWDEF Pw );
void    SHLIB_LOCAL_SYMBOL Sub_Ring( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *QntLpc, Word16 *PerLpc, Word16 *PrevErr, PWDEF Pw );
void    SHLIB_LOCAL_SYMBOL Upd_Ring( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *QntLpc, Word16 *PerLpc, Word16 *PrevErr );
void    SHLIB_LOCAL_SYMBOL Synt( struct SAudioDecoderG7231 * const this, Word16 *Dpnt, Word16 *Lpc );
Word32  SHLIB_LOCAL_SYMBOL Spf( struct SAudioDecoderG7231 * const this, Word16 *Tv, Word16 *Lpc );
