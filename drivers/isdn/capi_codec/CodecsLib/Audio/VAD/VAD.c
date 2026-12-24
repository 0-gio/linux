#ifdef __KERNEL__
#else
#include <stdlib.h>
#include <stdio.h>
#endif

#ifdef WIN32
#include <assert.h>
#include <memory.h>
#endif

#include "Audio/typedef.h"
#include "VAD.h"
#include "VADGlobals.h"
#include "ld8k_VAD.h"
#include "ld8k.h"
#include "ShiUn.h"

#define USE_G729B_FOR_VAD
#undef USE_G729B_FOR_VAD

/* ********************************************************************************** */
/* Local structs */

struct SSmoothState {
	int			bSilenceState;			// current smoothed state (0: activity, 1: silence)
	unsigned	numConsecOppDecis;		// number of VAD decisions opposite to (smoothed) current state
	unsigned	requiredRecurrances;	// number of recurrances of the opposite state to switch the current state
};

struct SVAD {
	struct SSmoothState smoothState;		// smoothed state (silence or activity) for decision smoothing 
	unsigned			VADframeNum;		// frame number 	
	struct SShiUn		psEn;				// energy (sum of squares) as a "shifted unsigned"
	struct SShiUn	    psThresh;			// energy threshold as a "shifted unsigned"
	struct SITUVAD		sITUVad;			/* struct with data needed for VAD with G.729 Annex B*/
};

/* ********************************************************************************** */
/* Local functions */

/*-----------------------------------------------------------------------------------------------*/
/* initialises the struct for the state for decision smoothing									*/
/*-----------------------------------------------------------------------------------------------*/
static void InitSmoothState(struct SSmoothState * pSmoSta)
{
	pSmoSta->bSilenceState			= 0;
	pSmoSta->numConsecOppDecis		= 0;
	pSmoSta->requiredRecurrances	= 4;
}

/*-----------------------------------------------------------------------------------------------*/
/* Calculate the sum of squares (energy) */
/*-----------------------------------------------------------------------------------------------*/
static void CalcEn(struct SVAD *pThis, const __int16 * pData, size_t nSamplesIn ){
	size_t i;
	for(i = 0; i < nSamplesIn; ++i) {
		__int16 sample = pData[i];
		AddSquare( &pThis->psEn, sample );
		
	}
	DivideShiUn( &pThis->psEn, nSamplesIn );
}

/*-----------------------------------------------------------------------------------------------*/
/* updates the state of smoothing. If requiredRecurrances times the result of the VAD decision	 */
/*  is opposite to the current smoothed state, the currenct smoothed stated is switched.		 */
/* return: current smoothed state																 */	
/*-----------------------------------------------------------------------------------------------*/
static unsigned UpdateSmoothState( struct SSmoothState * pSmoSta, unsigned bCurrVADDecision){
	if( pSmoSta->bSilenceState )					// current smoothed state is silence
		if( !bCurrVADDecision ){					// current decision is activity
#if 1
			pSmoSta->numConsecOppDecis	= 0;
			pSmoSta->bSilenceState		= 0;	// switch to activity
			return 0;							// smoothed decision is activity
#else
			pSmoSta->numConsecOppDecis++;
			if( pSmoSta->numConsecOppDecis >= pSmoSta->requiredRecurrances ){
				pSmoSta->numConsecOppDecis	= 0;
				pSmoSta->bSilenceState		= 0;	// switch to activity
				return 0;							// smoothed decision is activity
			}
			else
				return 1;
#endif
		}
		else{
			pSmoSta->numConsecOppDecis	= 0;
			return 1;								// smoothed decision is silence
		}
	else{											// current smoothed state is silence
		if( bCurrVADDecision ){						// current decision is activity
			pSmoSta->numConsecOppDecis++;
			if( pSmoSta->numConsecOppDecis >= pSmoSta->requiredRecurrances ){
				pSmoSta->numConsecOppDecis	= 0;
				pSmoSta->bSilenceState		= 1;	// switch to silence
				return 1;							// smoothes decision is silence
			}
			else
				return 0;
		}
		else{
			pSmoSta->numConsecOppDecis	= 0;
			return 0;								// smoothed decision is activity
		}
	}
}

/*-----------------------------------------------------------------------------------------------*/
/* Distinguish noise from speech by a simple energy threshold with decision smoothing			 */
/*-----------------------------------------------------------------------------------------------*/
static int VAD_Decide_EnThreshSmooth(struct SVAD *pThis, const __int16 * pData, size_t nSamplesIn){
	int						curVADDecis;
	unsigned				smoothedVADDecis;

	CalcEn( pThis, pData, nSamplesIn );
	curVADDecis			= ShiUnSmallerThanShiUn( &pThis->psEn, &pThis->psThresh );
	/*printf( "%d ", curVADDecis );*/
	smoothedVADDecis	= UpdateSmoothState( &(pThis->smoothState), curVADDecis );

    return smoothedVADDecis;
}

static const unsigned long Energy_Threshold[128] = {
 956973407, 760150997, 603809400, 479622854,
 380977975, 302621562, 240380851, 190941297,
 151670063, 120475814,  95697340,  76015099,
  60380940,  47962285,  38097797,  30262156,
  24038085,  19094129,  15167006,  12047581,
   9569734,   7601509,   6038094,   4796228,
   3809779,   3026215,   2403808,   1909412,
   1516700,   1204758,    956973,    760150,
    603809,    479622,    380977,    302621,
    240380,    190941,    151670,    120475,
     95697,     76015,     60380,     47962,
     38097,     30262,     24038,     19094,
     15167,     12047,      9569,      7601,
      6038,      4796,      3809,      3026,
      2403,      1909,      1516,      1204,
       956,       760,       603,       479,
       380,       302,       240,       190,
       151,       120,        95,        76,
        60,        47,        38,        30,
        24,        19,        15,        12,
         9,         7,         6,         4,
         3,         3,         2,         1,
         1,         1,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0,
         0,         0,         0,         0
};

static unsigned char Energy2CNGLevel( unsigned long E )
{
    unsigned char Level=0;
	while( E < Energy_Threshold[Level] && Level<127 ) 
		Level++;
	/*{ */
	/*	unsigned cnt = 0	; */
	/*	if( !( cnt & ( ( 1 << 8 ) - 1 ) ) ) */
	/*		printf( "_E %d Level %d\n", E, Level );*/
	/*}*/

	return Level;
}

#ifdef USE_G729B_FOR_VAD
/**************************************************************************************/
/* purpose: make the VAD decision for von VAD frame											  */
/**************************************************************************************/
static int  CodeOneVADFrame( struct SVAD * pThis ){
#if COMPILE_FOR_G729FTEST
	Word16 nb_words;
#endif
	int bSilence;

	/*{ static Word32 count_frame = 0L;	printf("Frame = %ld\r", count_frame++);}*/

	if( pThis->sITUVad.frame == 32767) 
		pThis->sITUVad.frame = 256;
    else 
		pThis->sITUVad.frame++;

	/*Pre_Process_G729B( L_FRAME, pITUVAD );	// 2005-01-07*/
	Pre_Process_G729Bopt( &(pThis->sITUVad) );

    bSilence	= !Coder_ld8k( &pThis->sITUVad, &pThis->psEn );

	/* Umrechnung der 0. Autokorrelation in die Energie (Summe der Quadrate) mit*/
	/*  empirisch bestimmten Umrechnungsfaktor 1.67 = 5/3*/
	/*DivideShiUnByFloat( pThis->psEn, 1.67f );	wird emuliert: frißt viel Performance*/

	MultiplyShiUnByUnsigned( &pThis->psEn, 3 );	
	DivideShiUn( &pThis->psEn, 5 );	

#if 0 /* determination of calibration factor between sum of squares and the 0th */
	/* autocorrelation coefficient*/
	{
		static FILE *pFile	= NULL;
		SVAD *pCompVad		= VAD_new( 0 );
		float q;

		if( !pFile )
			pFile = fopen( "quotient.dat", "w" );

		CalcEn( pCompVad, pThis->sITUVad.ld8k.pWindow, L_WINDOW );
		printf( "r(0).man %d r(0).exp %d\tEn.man %d En.exp %d\n", 
			pThis->psEn->man, pThis->psEn->exp, pCompVad->psEn->man, pCompVad->psEn->exp );
		q	= (float)pThis->psEn->man / (float)pCompVad->psEn->man;
		printf( "q %f\n", q );
		if( pFile )
			fprintf( pFile, "%f\n", q );
	}
#endif

#if PETERS_DEACTIVATE_CODER    
	prm2bits_ld8k( pThis->sITUVad.prm, pThis->sITUVad.serial);
#endif /* PETERS_DEACTIVATE_CODER*/
#if COMPILE_FOR_G729FTEST
	nb_words = add((Word16)(pThis->sITUVad.serial[1]), 2);
	/*printf( "\npThis->sITUVad.serial %d\n", pThis->sITUVad.serial );*/
	/*if( pThis->sITUVad.serial )*/
	fwrite(pThis->sITUVad.serial, sizeof(Word16), nb_words, pThis->sITUVad.f_serial);
	/*else*/
	/*	printf( "voipd: ~~~~~~~~~~~~~~~~ COMPILE_FOR_BOX_ONLINE must be corrected!\n" );*/
#endif

 	return bSilence;
}

/*-----------------------------------------------------------------------------------------------*/
/* Distinguish noise from speech with the adapted G.729 Annex B code							 */
/*-----------------------------------------------------------------------------------------------*/
static int	VAD_Decide_G729(struct SVAD *pThis, const __int16 * pData, size_t nSamplesIn){

	unsigned	numVADFrames; 
	unsigned	VADFrameCnt; 
	int			bSilence		= 0;

	if( !( nSamplesIn == 2 * 80 || nSamplesIn == 3 * 80) ){
#ifdef WIN32
		assert( 0 );
        printf( "G.729-VAD: error in number of samples\n" );
#endif
		return 0;
	}
	
	numVADFrames	= (unsigned long)nSamplesIn / 80;
	/*printf( "numVADFrames %d\n", numVADFrames );*/

#ifdef WIN32
	for( VADFrameCnt = 0; VADFrameCnt < numVADFrames; VADFrameCnt++ ){
		memcpy( pThis->sITUVad.pNewSpeech, pData + VADFrameCnt * sizeof( __int16 ) * 80,
                sizeof( __int16 ) * 80 );
		bSilence						= CodeOneVADFrame( pThis );
	}
	return bSilence;
#else /*WIN32*/
#if CALL_VAD_NOT_EVERY_TIME		/* do VAD only for the last VAD frame of the current frame*/
	VADFrameCnt = numVADFrames - 1;
	memcpy( pThis->sITUVad.pNewSpeech, pData + VADFrameCnt * sizeof( __int16 ) * 80,
            sizeof( __int16 ) * 80 );
	bSilence	= CodeOneVADFrame( pThis );
	/*CalcEn( pThis, pData, nSamplesIn );	// uses the energy for CNG instead of calibrates autocorr coef.*/
#else /*CALL_VAD_NOT_EVERY_TIME	// do VAD only for each VAD frame of the current frame*/
	for( VADFrameCnt = 0; VADFrameCnt < numVADFrames; VADFrameCnt++ ){
		memcpy( pThis->sITUVad.pNewSpeech, pData + VADFrameCnt * sizeof( __int16 ) * 80,
                sizeof( __int16 ) * 80 );
		bSilence	= CodeOneVADFrame( pThis );
	}
#endif /*CALL_VAD_NOT_EVERY_TIME*/
	return bSilence;
#endif /*WIN32*/
}
#endif


/* ********************************************************************************** */
/* Exported functions */

struct SVAD *VAD_new( unsigned initThresh )
{
	struct SVAD * const p = malloc(sizeof(struct SVAD));
	if(p == NULL)
		return NULL;

	InitSmoothState( &(p->smoothState) ); 
	p->VADframeNum		= 0;
	SetShiUn(&p->psEn, 0, 0);
	//p->psThresh	= NewShiUn( 10000000, 0 );
	//p->psThresh	= NewShiUn( 5000000, 0 );
	//p->psThresh	= NewShiUn( 1000000, 0 );
	//p->psThresh	= NewShiUn( 2000000, 0 );
	SetShiUn(&p->psThresh, initThresh, 0);

	/* for VAD_Decide_G729*/

#ifdef USE_G729B_FOR_VAD
	InitITUVAD( &(p->sITUVad) );
#endif

    return p;
}

void VAD_delete(struct SVAD *pThis)
{
	if(pThis != NULL) {
		free(pThis);
	}
}

int VAD_Decide(struct SVAD *pThis, const __int16 * pData, size_t nSamplesIn)
{ 
	int rv;

#ifdef USE_G729B_FOR_VAD
	rv	= VAD_Decide_G729(pThis, pData, nSamplesIn);
#else
	rv	= VAD_Decide_EnThreshSmooth(pThis, pData, nSamplesIn);
#endif

	pThis->VADframeNum++;
	return rv;
}

unsigned char VAD_GetCNG(struct SVAD *pThis)
{
	if( pThis->psEn.exp > 1 )	/* The mantisse can always be right-shifted by one without overflow*/
		/*  but there will always be an overflow after right-shifting by two when the exponent is greater*/
		/*  than 1*/
		return 0xFF;		/* maximum number. When exp is greater than zero*/
	else
		return Energy2CNGLevel( pThis->psEn.man << pThis->psEn.exp );
}
