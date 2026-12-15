/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/pcm_synth.h 1.1 2004/11/22 10:07:33Z broesicke Draft $

    $Id: pcm_synth.h 1.1 2004/11/22 10:07:33Z broesicke Draft $

    $Log: pcm_synth.h $
    Revision 1.1  2004/11/22 10:07:33Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _PCM_SYNTH_H 
#define _PCM_SYNTH_H

#ifdef __cplusplus
extern "C" {
#endif


/* Parameter für eine Oszillator */ 
typedef struct _gen_set
{
   unsigned f;            /* Zielfrequenz */ 
   int      ta;          /* Teiler bei x <<= 15 */ 
   int      y0;           /* Startwert von y */
} t_gen_set;
/* Definition der DTMF- Frequenzen */ 
typedef struct _dtmf_freq
{
    unsigned key; 
    unsigned f1_idx;
    unsigned f2_idx;
} t_dtmf_freq;

void gen_set_dtmf( unsigned slot_group, unsigned keycode );

#ifdef __cplusplus
}
#endif

#endif 
 
