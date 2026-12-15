/*
**
** File:        "cod_cng.h"
**
** Description:     Function prototypes for "cod_cng.c"
**
*/
/*
    ITU-T G.723 Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

struct SAudioEncoderG7231;

void SHLIB_LOCAL_SYMBOL Init_Cod_Cng(struct SAudioEncoderG7231 * const this);
void SHLIB_LOCAL_SYMBOL Cod_Cng(struct SAudioEncoderG7231 * const this, Word16 *DataExc, Word16 *Ftyp, LINEDEF *Line, Word16 *QntLpc);
void SHLIB_LOCAL_SYMBOL Update_Acf(struct SAudioEncoderG7231 * const this, Word16 *Acfsf, Word16 *Shsf);
