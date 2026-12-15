/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/pcm_synth.c 1.6 2005/07/13 16:02:50Z strevisany Exp $

    $Id: pcm_synth.c 1.6 2005/07/13 16:02:50Z strevisany Exp $

    $Log: pcm_synth.c $
    Revision 1.6  2005/07/13 16:02:50Z  strevisany
    Revision 1.5  2004/11/23 18:33:29Z  strevisany
    Revision 1.4  2004/11/23 13:55:03Z  broesicke
    pcm_route_manhattan
    Revision 1.3  2004/11/22 11:09:23Z  broesicke
    Revision 1.2  2004/11/19 15:01:29Z  broesicke
    SoftOszillator optimiert
    Revision 1.1  2004/11/19 14:14:18Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/*
 * Echtzeitgenerierung von Sinus-Signalen mittels eines digitalen Oszillators 
 * 
 *
 */ 

/* digitaler Oszillator: 
 * zwei long Variablen: x und y 
 *
 * x((k+1)T) = x(kT) - y(kT) * F
 * y((k+1)T) = y(kT) + x((k+1)T) * F
 *
 * zwei digitale Integratoren mit Mitkopplung des zweiten auf den ersten
 * 
 * Abschätzung der Zeitkonstante:  tau = 8000 * F, w = 1 / tau; f = w / ( 2 * pi );
 *  F = 2 * pi * f / 8000
 *
 *  Bsp: f = 425 Hz -> F = 0,33379
 *
 *  da nur int Multiplikation: F = N / M  
 *  -4096 < x, y < 4096 ( 4096 = 2^12, d.h. höchstes Bit ist Bit 11 )
 *  aber wegen lin_to_alaw ( << 3 ) -> Bereich ist 2^15
 *  -> x,y vor der Multiplikation << 15 und dann teilen -> minimaler Fehler  
 *
 *  die Amplitude wird bestimmt durch den Startwert von x (in x steht cosinus- Schwingung)
 *  in y muss ein Wert stehen, der in etwa einem Wert entspricht, der beim nächsten Takt den 
 *  richtigen Abtastwert von x ergibt
 *
 *  --------------------------------------------------
 *  die Amplitude einer Schwingung lässt sich aus zwei benachbarten Abtastpunktern ermitteln aus:
 *  amp:=sqrt( qudrt(a-b*cos(pht)/sin(pht)) + a*a ))
 *
 *  --------------------------------------------------
 
 * !!!Achtung: wenn die Addition zweier Töne (mit gleicher Amplitude A) die gleiche 
              Ausgangsleistung ergeben soll wie ein Einzelton mit A0, so ergibt sich 
              die Amplitude zu A = A0 / sqrt( 2 )  == Effektivwert von A0  

              da: P0 = 2P
              
*  
* #if !defined(USE_DIV): ARM946TDMI hat keinen Divisionsbefehl -> Zurückführen auf Multiplikaiton und anschließendes >> 14  
*
*/

#include "ab_cpu.h"
#include "ab_ubik2.h"
#include "pcm_synth.h"
#include "v23pcm.h"

/* #define USE_DIV */ 

#define USE_REV_TABLE     1

#define DTMF_INIT       510  
#define RUFTON_INIT     1440        /* entspricht der Amplitude einer Einzelfrequenz */ 

typedef unsigned char  t_pcm;
typedef short t_lin;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(USE_DIV)
t_sinus_gen g_osz_425       = { RUFTON_INIT, 100, 98500 };
t_sinus_gen g_osz_450       = { RUFTON_INIT, 100, 92714 };
#else
t_sinus_gen g_osz_425       = { RUFTON_INIT, 0, 5472 };
t_sinus_gen g_osz_450       = { RUFTON_INIT, 0, 5770 };
#endif

/* see SetDTMF_TGS_UBIK2_AB( int slot, char DTMFTone )  */
#if defined(USE_DIV)
const t_gen_set g_dtmf_settings[] = 
{
    {  697, 60560, 350 },
    {  770, 54960, 350 },
    {  852, 49854, 370 },
    {  941, 45330, 370 },
    { 1209, 35818, 680 },
    { 1336, 32694, 680 },
    { 1477, 29884, 715 },
    { 1633, 27374, 800 },
    { 2130, 22060, 430 },
    { 2750, 18572, 430 }
};
#else
const t_gen_set g_dtmf_settings[] = 
{
    {  697, 8885 , 100 },
    {  770, 9769 , 100 },
    {  852, 10791, 100 },
    {  941, 11859, 200 },
    { 1209, 15001, 200 },
    { 1336, 16447, 300 },
    { 1477, 17978, 300 },
    { 1633, 19621, 300 },
    { 2130, 24339, 300 },
    { 2750, 28920, 430 }
};
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
                 /* 4 1209z 5  1336Hz 6 1477Hz 7 1633Hz */ 
/* 0  697Hz   {     1,     2,         3,      13 },  */
/* 1  770Hz   {     4,     5,         6,      14 },  */
/* 2  852Hz   {     7,     8,         9,      15 },  */
/* 3  941Hz   {    11,    10,        12,      16 }   */

/* see SetDTMF_TGS_UBIK2_AB( int slot, char DTMFTone )  */
const t_dtmf_freq g_dtmfs[1 + 16 + 1] = 
{
    {           0,  0, 0 },  /* left blank */
    { /* '1' */ 1,  0, 4 },
    { /* '2' */ 2,  0, 5 },
    { /* '3' */ 3,  0, 6 }, 
    { /* '4' */ 4,  1, 4 },
    { /* '5' */ 5,  1, 5 },
    { /* '6' */ 6,  1, 6 },
    { /* '7' */ 7,  2, 4 },
    { /* '8' */ 8,  2, 5 },
    { /* '9' */ 9,  2, 6 },
    { /* '0' */10,  3, 5 },
    { /* '*' */11,  3, 4 },
    { /* '#' */12,  3, 6 },
    { /* 'A' */13,  0, 7 },
    { /* 'B' */14,  1, 7 },
    { /* 'C' */15,  2, 7 },
    { /* 'D' */16,  3, 7 },
    { /* 'T' */17,  8, 9 }
};

#if USE_REV_TABLE==1
const t_pcm g_revbyte[256] =
{
	0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0,
	0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
	0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8,
	0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
	0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4,
	0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
	0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec,
	0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
	0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2,
	0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
	0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea,
	0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
	0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6,
	0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
	0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee,
	0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
	0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1,
	0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
	0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9,
	0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
	0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5,
	0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
	0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed,
	0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
	0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3,
	0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
	0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb,
	0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
	0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7,
	0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
	0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef,
	0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};
#endif

const t_pcm g_a_law_seg[128] = 
{
	0,	1,	2,	2,	3,	3,	3,	3,	4,	4,	4,	4,	4,	4,	4,	4,
	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,	5,
	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,
	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,	7,
};

/*--------------------------------------------------------------------------------------*\
 * Eingangsbereich -4096 < lin < 4096
\*-------------------------------------------------------------------------------------*/
__inline t_pcm lin_to_a_law( t_lin lin )
{
	unsigned char sign, seg;

	if(lin < 0)
	{
		lin = (short)~lin;
        sign = 0x55;
	} 
	else 
	{
        sign = 0xD5;
    }
	if( lin>>5 )
	{
        seg = g_a_law_seg[lin>>5];
        return ( t_pcm )(((seg << 4) | ((lin >> (seg)) & 0x0f)) ^ sign);
    } else {
        return ( t_pcm )(((lin >> (1)) & 0x0f) ^ sign);
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char get_rev_byte( unsigned char byte )
{
#if USE_REV_TABLE==1
    return g_revbyte[byte];
#else    
	unsigned i;
	unsigned char revbyte = 0;

	for ( i=0; i<8; i++ )
	{
		revbyte |= (( byte & ( 1 << i )) >> i ) << ( 7 - i );
	}
	return revbyte;
#endif    
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void gen_set_dtmf( unsigned slot_group, unsigned keycode )
{
    /* dual tone alerting */ 
    if ( keycode == 17 )
    {
        g_dtmf_clip[FIX_DTMF_IDX].osc.f1.x = DTMF_INIT;
        g_dtmf_clip[FIX_DTMF_IDX].osc.f1.y = g_dtmf_settings[g_dtmfs[keycode].f1_idx].y0;
        g_dtmf_clip[FIX_DTMF_IDX].osc.f1.ta = g_dtmf_settings[g_dtmfs[keycode].f1_idx].ta;
        g_dtmf_clip[FIX_DTMF_IDX].osc.f2.x = DTMF_INIT;
        g_dtmf_clip[FIX_DTMF_IDX].osc.f2.y = g_dtmf_settings[g_dtmfs[keycode].f2_idx].y0;
        g_dtmf_clip[FIX_DTMF_IDX].osc.f2.ta = g_dtmf_settings[g_dtmfs[keycode].f2_idx].ta;
    }
    else
    { /* hier slot beachten: 0,2 auf FIX.DTMF; 1,3 auf FIX.V23 */ 
        if ( slot_group ) /* slots 1,3 */ 
        {
            g_dtmf_clip[FIX_V23_IDX].osc.f1.x = DTMF_INIT;
            g_dtmf_clip[FIX_V23_IDX].osc.f1.y = g_dtmf_settings[g_dtmfs[keycode].f1_idx].y0;
            g_dtmf_clip[FIX_V23_IDX].osc.f1.ta = g_dtmf_settings[g_dtmfs[keycode].f1_idx].ta;
            g_dtmf_clip[FIX_V23_IDX].osc.f2.x = DTMF_INIT;
            g_dtmf_clip[FIX_V23_IDX].osc.f2.y = g_dtmf_settings[g_dtmfs[keycode].f2_idx].y0;
            g_dtmf_clip[FIX_V23_IDX].osc.f2.ta = g_dtmf_settings[g_dtmfs[keycode].f2_idx].ta;
        }
        else
        {
            g_dtmf_clip[FIX_DTMF_IDX].osc.f1.x = DTMF_INIT;
            g_dtmf_clip[FIX_DTMF_IDX].osc.f1.y = g_dtmf_settings[g_dtmfs[keycode].f1_idx].y0;
            g_dtmf_clip[FIX_DTMF_IDX].osc.f1.ta = g_dtmf_settings[g_dtmfs[keycode].f1_idx].ta;
            g_dtmf_clip[FIX_DTMF_IDX].osc.f2.x = DTMF_INIT;
            g_dtmf_clip[FIX_DTMF_IDX].osc.f2.y = g_dtmf_settings[g_dtmfs[keycode].f2_idx].y0;
            g_dtmf_clip[FIX_DTMF_IDX].osc.f2.ta = g_dtmf_settings[g_dtmfs[keycode].f2_idx].ta;
        }
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
__inline static long gen_get_next( t_sinus_gen *p_osc )
{
#if defined(USE_DIV)
    p_osc->x -= ( p_osc->y << 15 ) / p_osc->ta;
    p_osc->y += ( p_osc->x << 15 ) / p_osc->ta;
#else
    /* besser, da keine Divison notwendig */ 
    p_osc->x -= ( p_osc->y * p_osc->ta ) >> 14;
    p_osc->y += ( p_osc->x * p_osc->ta ) >> 14;
#endif    

    return p_osc->y;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_write_dtmf( void )
{
    long dtmf;
    
    FIXVAL_REG_SHADOW.b.DEFAULT_TONE = lin_to_a_law(( t_lin ) gen_get_next( &g_osz_425 ));
    FIXVAL_REG_SHADOW.b.SPECIAL_TONE = lin_to_a_law(( t_lin ) gen_get_next( &g_osz_450 ));

    if ( g_dtmf_clip[FIX_DTMF_IDX].ctr )
    {
		dtmf = gen_get_next( &g_dtmf_clip[FIX_DTMF_IDX].osc.f1 );
		dtmf += gen_get_next( &g_dtmf_clip[FIX_DTMF_IDX].osc.f2 );
		FIXVAL_REG_SHADOW.b._DTMF_ = lin_to_a_law(( t_lin ) dtmf );
		g_dtmf_clip[FIX_DTMF_IDX].ctr--;
    }
    else
        FIXVAL_REG_SHADOW.b._DTMF_ = 0x55;  /* Ruhe noch nicht gedreht */ 

    if ( g_dtmf_clip[FIX_V23_IDX].ctr )
    {
		if ( g_dtmf_clip[FIX_V23_IDX].ctr == (unsigned)-1)
		{
			V23sendFSK( ); /* set FIXVAL_REG_SHADOW.b.V23 */ 
		} else {
			dtmf = gen_get_next( &g_dtmf_clip[FIX_V23_IDX].osc.f1 );
			dtmf += gen_get_next( &g_dtmf_clip[FIX_V23_IDX].osc.f2 );
			FIXVAL_REG_SHADOW.b.V23 = lin_to_a_law(( t_lin ) dtmf );
			g_dtmf_clip[FIX_V23_IDX].ctr--; 
		}
    }
    else
        FIXVAL_REG_SHADOW.b.V23 = 0x55;  /* Ruhe noch nicht gedreht */ 
}
