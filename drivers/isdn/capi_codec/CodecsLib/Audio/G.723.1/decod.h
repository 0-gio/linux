/*
**
** File:        "decod.h"
**
** Description:     Function prototypes and external declarations 
**          for "decod.c"
**  
*/


/*
    ITU-T AV.25Y Speech Coder   ANSI-C Source Code     Version 5.00
    copyright (c) 1995, AudioCodes, DSP Group, France Telecom,
    Universite de Sherbrooke.  All rights reserved.
*/

struct SAudioDecoderG7231;

void SHLIB_LOCAL_SYMBOL Init_Decod(struct SAudioDecoderG7231 * const this);
void SHLIB_LOCAL_SYMBOL Decod(struct SAudioDecoderG7231 * const this, Word16 *DataBuff, char *Vinp, Word16 Crc );
