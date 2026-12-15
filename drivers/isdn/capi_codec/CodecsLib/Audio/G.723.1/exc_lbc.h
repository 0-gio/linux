/*
**
** File:        "exc_lbc.h"
**
** Description:     Function prototypes for "exc_lbc.c"
**  
*/

/*
    ITU-T G.723 Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

struct SAudioCodecG7231;
struct SAudioEncoderG7231;

Word16 SHLIB_LOCAL_SYMBOL Estim_Pitch( Word16 *Dpnt, Word16 Start );
PWDEF SHLIB_LOCAL_SYMBOL Comp_Pw( Word16 *Dpnt, Word16 Start, Word16 Olp );
void  SHLIB_LOCAL_SYMBOL Filt_Pw( Word16 *DataBuff, Word16 *Dpnt, Word16 Start, PWDEF Pw );
void  SHLIB_LOCAL_SYMBOL Find_Fcbk( struct SAudioEncoderG7231 * const this, Word16 *Dpnt, Word16 *ImpResp, LINEDEF *Line, Word16 Sfc );
void  SHLIB_LOCAL_SYMBOL Fcbk_Unpk( const struct SAudioCodecG7231 * const this, Word16 *Tv, SFSDEF * Sfs, Word16 Olp, Word16 Sfc );
void  SHLIB_LOCAL_SYMBOL Find_Acbk( struct SAudioEncoderG7231 * const this, Word16 *Tv, Word16 *ImpResp, Word16 *PrevExc, LINEDEF
                                    *Line, Word16 Sfc );
void  SHLIB_LOCAL_SYMBOL Decod_Acbk( const struct SAudioCodecG7231 * const this, Word16 *Tv, Word16 *PrevExc, Word16 Olp, Word16 Lid,
                                    Word16 Gid );
Word16 SHLIB_LOCAL_SYMBOL Comp_Info( Word16 *Buff, Word16 Olp, Word16 *Gain, Word16 *ShGain);
void  SHLIB_LOCAL_SYMBOL Regen( Word16 *DataBuff, Word16 *Buff, Word16 Lag, Word16 Gain,
                               Word16 Ecount, Word16 *Sd );
PFDEF SHLIB_LOCAL_SYMBOL Comp_Lpf( const struct SAudioCodecG7231 * const this, Word16 *Buff, Word16 Olp, Word16 Sfc );
Word16 SHLIB_LOCAL_SYMBOL Find_B( Word16 *Buff, Word16 Olp, Word16 Sfc );
Word16 SHLIB_LOCAL_SYMBOL Find_F( Word16 *Buff, Word16 Olp, Word16 Sfc );
PFDEF SHLIB_LOCAL_SYMBOL Get_Ind( const struct SAudioCodecG7231 * const this, Word16 Ind, Word16 Ten, Word16 Ccr, Word16 Enr );
void  SHLIB_LOCAL_SYMBOL Filt_Lpf( Word16 *Tv, Word16 *Buff, PFDEF Pf, Word16 Sfc );
void  SHLIB_LOCAL_SYMBOL reset_max_time(struct SAudioEncoderG7231 * const this);
Word16 SHLIB_LOCAL_SYMBOL search_T0 ( Word16 T0, Word16 Gid, Word16 *gain_T0);
Word16 SHLIB_LOCAL_SYMBOL ACELP_LBC_code(struct SAudioEncoderG7231 * const this,
                                         Word16 X[], Word16 h[], Word16 T0, Word16 code[],
                                         Word16 *gain, Word16 *shift, Word16 *sign, Word16 gain_T0);
void SHLIB_LOCAL_SYMBOL Cor_h(Word16 *H, Word16 *rr);
void SHLIB_LOCAL_SYMBOL Cor_h_X(Word16 h[], Word16 X[], Word16 D[]);
Word16 SHLIB_LOCAL_SYMBOL D4i64_LBC(struct SAudioEncoderG7231 * const this,
                                    Word16 Dn[], Word16 rr[], Word16 h[], Word16 cod[],
                                    Word16 y[], Word16 *code_shift, Word16 *sign);
Word16 SHLIB_LOCAL_SYMBOL G_code(Word16 X[], Word16 Y[], Word16 *gain_q);
