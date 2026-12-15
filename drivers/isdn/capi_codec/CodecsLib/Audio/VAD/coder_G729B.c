/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.4    Last modified: November 2000

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/


/*-------------------------------------------------------------------*
 * Main program of the ITU-T G.729  8 kbit/s encoder.                *
 *                                                                   *
 *    Usage : coder speech_file  bitstream_file                      *
 *-------------------------------------------------------------------*/

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <stdio.h>
#include <stdlib.h>
#include "memory.h"
#endif

#include "typedef.h"
#include "../basop.h"

#include "VADGlobals.h"
#include "ld8k.h"

#include "dtx_G729B_VAD.h"
#include "octet.h"

void InitITUVAD( SITUVAD * pITUVad ){
    Word16 i;					        /* frame counter */

    pITUVad->frame			= 0;
    pITUVad->vad_enable		= 1;
#if COMPILE_FOR_G729FTEST
    pITUVad->f_serial		= NULL;
#endif
    pITUVad->pNewSpeech		= NULL;


    /*--------------------------------------------------------------------------*
    * Initialization of the coder.                                             *
    *--------------------------------------------------------------------------*/
    /*printf( "voipd: InitG729Coder\n" );*/
    Init_Pre_Process( pITUVad );
    Init_Coder_ld8k( pITUVad );
    for(i=0; i<PRM_SIZE; i++) 
        pITUVad->prm[i] = (Word16)0;

    /* for G.729B */
#if PETERS_DEACTIVATE_CODER    
#if OMIT_COD_CNG
    Init_Cod_cng( pITUVad );
#endif /* OMIT_COD_CNG*/
#endif /* PETERS_DEACTIVATE_CODER*/
}

void ITUVAD_delete( SITUVAD *pThis )
{
	if(pThis != NULL) {
		free(pThis);
		pThis = NULL;
	}
}
