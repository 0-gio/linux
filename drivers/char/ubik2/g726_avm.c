/*                                                           v2.0 24.Jan.2000
=============================================================================

                          U    U   GGG    SSSS  TTTTT
                          U    U  G       S       T
                          U    U  G  GG   SSSS    T
                          U    U  G   G       S   T
                           UUU     GG     SSS     T

                   ========================================
                    ITU-T - USER'S GROUP ON SOFTWARE TOOLS
                   ========================================


       =============================================================
       COPYRIGHT NOTE: This source code, and all of its derivations,
       is subject to the "ITU-T General Public License". Please have
       it  read  in    the  distribution  disk,   or  in  the  ITU-T
       Recommendation G.191 on "SOFTWARE TOOLS FOR SPEECH AND  AUDIO
       CODING STANDARDS".
       =============================================================


MODULE:         G726.C ADPCM AT 40, 32, 24, AND 16 KBIT/S MODULE

ORIGINAL BY:
   Jose' Sindi Yamamoto (Fortran version of the G.721)
       <tdsindi@venus.cpqd.ansp.br>
   Simao Ferraz de Campos Neto (C translation, adaptation&testing of the G.721)
       <simao@venus.cpqd.ansp.br>
   Fernando Tofolli Queiroz (Extension of the G.721 to the other rates=>G.726)
       <tofolli@venus.cpqd.ansp.br>
   Simao Ferraz de Campos Neto (Adaptation and testing of the G.726)
       <simao@venus.cpqd.ansp.br>

HISTORY:
28.Feb.1994 v1.0c Version 1.0 in C, by translating Fortran to C (f2c)
24.Jan.2000 v2.0  Corrected bug G726_compress() that caused incorrect 
                  processing of test vector ri40fa. Corrected code
                  provided by Jayesh Patel <jayesh@dspse.com>. 
		  Verified by <simao.campos@labs.comsat.com>

FUNCTIONS:
Public:
  G726_encode ..... G726 encoder function;

  G726_decode ..... G726 decoder function;

Private:
  G726_accum ...... addition of predictor outputs to form the partial
                    signal estimate (from the sixth order predictor) and
                    the signal estimate.

  G726_adda ....... addition of scale factor to logarithmic version of
                    quantized difference signal.

  G726_addb ....... addition of quantized difference signal and signal
                    estimate to form reconstructed signal.

  G726_addc....... obtain sign of addition of quantized difference signal
                    and partial signal estimate.

  G726_antilog .... convert quantized difference signal from the
                    logarithmic to the linear domain.

  G726_compress ... convert from uniform pcm to either a-law or u-law pcm.

  G726_delaya ..... memory block.

  G726_delayb ..... memory block.

  G726_delayc ..... memory block.

  G726_delayd ..... memory block.

  G726_expand ..... convert either a-law (law=1) or u-law (law=0) to
                    uniform pcm.

  G726_filta ...... update of short term average of f(i).

  G726_filtb ...... update of long term average of f(i).

  G726_filtc ...... low pass filter of speed control parameter.

  G726_filtd ...... update of fast quantizer scale factor.

  G726_filte ...... update of slow quantizer scale factor.

  G726_floata ..... convert 15-bit signed magnitude to floating point.

  G726_floatb ..... convert 16-bit two's complement to floating point.

  G726_fmult ...... multiply predictor coefficients with corresponding
                    quantized difference signal or reconstructed signal.
                    Multiplication is done in floating point format.

  G726_functf ..... map quantizer output into the f(i) function.

  G726_functw ..... map quantizer output into logarithmic version of scale
                    factor multiplier.

  G726_lima ....... limit speed control parameter.

  G726_limb ....... limit quantizer scale factor.

  G726_limc ....... limits on a2 coefficient of second order predictor.

  G726_limd ....... limits on a1 coefficient of second order predictor.

  G726_log ........ convert difference signal from linear to the
                    logarithmic domain.

  G726_mix ........ form linear combination of fast and slow quantizer
                    scale factors.

  G726_quan ....... quantize difference signal in logarithmic domain.

  G726_reconst .... reconstruction of quantized difference signal in the
                    logarithmic domain.

  G726_subta ...... compute difference signal by subtracting signal
                    estimate from input signal (or quantized reconstructed
                    signal in decoder).

  G726_subtb ...... scale logarithmic version of difference signal by
                    subtracting scale factor.

  G726_subtc ...... compute magnitude of the difference of short and
                    long-term function of quantizer output sequence and
                    then perform threshold comparison for quantizing speed
                    control parameter.

  G726_sync ....... re-encode output pcm sample in decoder for synchronous
                    tandem coding.

  G726_tone ....... partial band signal detection.

  G726_trans ...... transition detector.

  G726_triga ...... speed control trigger block.

  G726_trigb ...... predictor trigger block.

  G726_upa1 ....... update a1 coefficient of second order predictor.

  G726_upa2 ....... update a2 coefficient of second order predictor.

  G726_upb ........ update for coefficients of sixth order predictor.

  G726_xor ........ one bit "exclusive or" of sign of difference  signal
                    and sign of delayed difference signal.

=============================================================================
*/

/*
 *  .................. INCLUDES ..................
 */
#ifdef WIN32
#include <assert.h>
#endif
#include "basop.h"

#include "g726_avm.h"

static int G726_expand ARGS((int s /*, char law*/));
static int G726_subta ARGS((int sl, int se));
static void G726_log ARGS((int d, int *dl, int *ds));
static int G726_quan ARGS((int rate, int dln, int ds));
static int G726_subtb ARGS((int dl, int y));
static int G726_adda ARGS((int dqln, int y));
static int G726_antilog ARGS((int dql, int dqs));
static void G726_reconst ARGS((G726_state *state, int rate, int i, int *dqln, int *dqs));
static int G726_filtd ARGS((int wi, int y));
static long G726_filte ARGS((int yup, long yl));
static int G726_functw ARGS((G726_state *state, int i));
static int G726_limb ARGS((int yut));
static int G726_mix ARGS((int al, int yu, long yl));
static int G726_filta ARGS((int fi, int dms));
static int G726_filtb ARGS((int fi, int dml));
static int G726_filtc ARGS((int ax, int ap));
static short G726_functf ARGS((G726_state *state, int i));
static int G726_lima ARGS((int ap));
static int G726_subtc ARGS((int dmsp, int dmlp, int tdp, int y));
static void G726_accum ARGS((int wa, int wb, int *se, int *sez));
static int G726_addb ARGS((int dq, int se));
static void G726_addc ARGS((int dq, int sez, int *pk0, int *sigpk));
static tG726Float G726_floata ARGS((int dq));
static tG726Float G726_floatb ARGS((int sr));
static int G726_fmult ARGS((int An, tG726Float SRn));
static int G726_limc ARGS((int a2t));
static int G726_limd ARGS((int a1t, int a2p));
static int G726_upa1 ARGS((int pk0, int pk1, int a1, int sigpk));
static int G726_upa2(int pk0, int pk1, int pk2, int a2, int a1, int sigpk);
static int G726_xor ARGS((tG726Float dqn, int dq));
static int G726_tone ARGS((int a2p));
static int G726_trans ARGS((int td, long yl, int dq));
static int G726_compress ARGS((int sr /*, char law */));
static unsigned char G726_sync ARGS((int rate, int i, int sp, int dlnx, int dsx /*, char law*/));

static const int tab_reconst5[32] = {2048, 4030, 28, 104, 169, 224, 274, 318, 358, 395, 429, 459, 488, 514, 539, 566, 566, 539, 514, 488, 459, 429, 395, 358, 318, 274, 224, 169, 104, 28, 4030, 2048};
static const int tab_reconst4[16] = {2048, 4, 135, 213, 273, 323, 373, 425, 425, 373, 323, 273, 213, 135, 4, 2048};
static const int tab_reconst3[8] = {2048, 135, 273, 373, 373, 273, 135, 2048};
static const int tab_reconst2[4] = {116, 365, 365, 116};
const int * const G726_tab_reconst[4] = { tab_reconst2, tab_reconst3, tab_reconst4, tab_reconst5 };

static const int tab_functw5[16] = {14<<5, 14<<5, 24<<5, 39<<5, 40<<5, 41<<5, 58<<5, 100<<5, 141<<5, 179<<5, 219<<5, 280<<5, 358<<5, 440<<5, 529<<5, 696<<5,};
static const int tab_functw4[8] = {4084<<5, 18<<5, 41<<5, 64<<5, 112<<5, 198<<5, 355<<5, 1122<<5,};
static const int tab_functw3[4] = {4092<<5, 30<<5, 137<<5, 582<<5,};
static const int tab_functw2[2] = {4074<<5, 439<<5,};
const int * const G726_tab_functw[4] = { tab_functw2, tab_functw3, tab_functw4, tab_functw5 };

static const short tab_functf5[16] = {0<<9, 0<<9, 0<<9, 0<<9, 0<<9, 1<<9, 1<<9, 1<<9, 1<<9, 1<<9, 2<<9, 3<<9, 4<<9, 5<<9, 6<<9, 6<<9,};
static const short tab_functf4[8] = {0<<9, 0<<9, 0<<9, 1<<9, 1<<9, 1<<9, 3<<9, 7<<9,};
static const short tab_functf3[4] = {0<<9, 1<<9, 2<<9, 7<<9,};
static const short tab_functf2[2] = {0<<9, 7<<9,};
const short * const G726_tab_functf[4] = { tab_functf2, tab_functf3, tab_functf4, tab_functf5 };

/*
  ----------------------------------------------------------------------

        void G726_expand (short s, char *law, short *sl);
        ~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert either a-law (law=1) or u-law (law=0)  to uniform pcm.

 	Inputs: s (sp in decoder), law
 	Output: sl (slx in decoder)

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
static const short c_expand_enc[256] = {
     -2,    -6,   -10,   -14,   -18,   -22,   -26,   -30,
    -34,   -38,   -42,   -46,   -50,   -54,   -58,   -62,
    -66,   -70,   -74,   -78,   -82,   -86,   -90,   -94,
    -98,  -102,  -106,  -110,  -114,  -118,  -122,  -126,
   -132,  -140,  -148,  -156,  -164,  -172,  -180,  -188,
   -196,  -204,  -212,  -220,  -228,  -236,  -244,  -252,
   -264,  -280,  -296,  -312,  -328,  -344,  -360,  -376,
   -392,  -408,  -424,  -440,  -456,  -472,  -488,  -504,
   -528,  -560,  -592,  -624,  -656,  -688,  -720,  -752,
   -784,  -816,  -848,  -880,  -912,  -944,  -976, -1008,
  -1056, -1120, -1184, -1248, -1312, -1376, -1440, -1504,
  -1568, -1632, -1696, -1760, -1824, -1888, -1952, -2016,
  -2112, -2240, -2368, -2496, -2624, -2752, -2880, -3008,
  -3136, -3264, -3392, -3520, -3648, -3776, -3904, -4032,
  -4224, -4480, -4736, -4992, -5248, -5504, -5760, -6016,
  -6272, -6528, -6784, -7040, -7296, -7552, -7552, -7552,
      2,     6,    10,    14,    18,    22,    26,    30,
     34,    38,    42,    46,    50,    54,    58,    62,
     66,    70,    74,    78,    82,    86,    90,    94,
     98,   102,   106,   110,   114,   118,   122,   126,
    132,   140,   148,   156,   164,   172,   180,   188,
    196,   204,   212,   220,   228,   236,   244,   252,
    264,   280,   296,   312,   328,   344,   360,   376,
    392,   408,   424,   440,   456,   472,   488,   504,
    528,   560,   592,   624,   656,   688,   720,   752,
    784,   816,   848,   880,   912,   944,   976,  1008,
   1056,  1120,  1184,  1248,  1312,  1376,  1440,  1504,
   1568,  1632,  1696,  1760,  1824,  1888,  1952,  2016,
   2112,  2240,  2368,  2496,  2624,  2752,  2880,  3008,
   3136,  3264,  3392,  3520,  3648,  3776,  3904,  4032,
   4224,  4480,  4736,  4992,  5248,  5504,  5760,  6016,
   6272,  6528,  6784,  7040,  7296,  7552,  7552,  7552,
};

static const short c_expand[256] = {
     -2,    -6,   -10,   -14,   -18,   -22,   -26,   -30,
    -34,   -38,   -42,   -46,   -50,   -54,   -58,   -62,
    -66,   -70,   -74,   -78,   -82,   -86,   -90,   -94,
    -98,  -102,  -106,  -110,  -114,  -118,  -122,  -126,
   -132,  -140,  -148,  -156,  -164,  -172,  -180,  -188,
   -196,  -204,  -212,  -220,  -228,  -236,  -244,  -252,
   -264,  -280,  -296,  -312,  -328,  -344,  -360,  -376,
   -392,  -408,  -424,  -440,  -456,  -472,  -488,  -504,
   -528,  -560,  -592,  -624,  -656,  -688,  -720,  -752,
   -784,  -816,  -848,  -880,  -912,  -944,  -976, -1008,
  -1056, -1120, -1184, -1248, -1312, -1376, -1440, -1504,
  -1568, -1632, -1696, -1760, -1824, -1888, -1952, -2016,
  -2112, -2240, -2368, -2496, -2624, -2752, -2880, -3008,
  -3136, -3264, -3392, -3520, -3648, -3776, -3904, -4032,
  -4224, -4480, -4736, -4992, -5248, -5504, -5760, -6016,
  -6272, -6528, -6784, -7040, -7296, -7552, -7808, -8064,
      2,     6,    10,    14,    18,    22,    26,    30,
     34,    38,    42,    46,    50,    54,    58,    62,
     66,    70,    74,    78,    82,    86,    90,    94,
     98,   102,   106,   110,   114,   118,   122,   126,
    132,   140,   148,   156,   164,   172,   180,   188,
    196,   204,   212,   220,   228,   236,   244,   252,
    264,   280,   296,   312,   328,   344,   360,   376,
    392,   408,   424,   440,   456,   472,   488,   504,
    528,   560,   592,   624,   656,   688,   720,   752,
    784,   816,   848,   880,   912,   944,   976,  1008,
   1056,  1120,  1184,  1248,  1312,  1376,  1440,  1504,
   1568,  1632,  1696,  1760,  1824,  1888,  1952,  2016,
   2112,  2240,  2368,  2496,  2624,  2752,  2880,  3008,
   3136,  3264,  3392,  3520,  3648,  3776,  3904,  4032,
   4224,  4480,  4736,  4992,  5248,  5504,  5760,  6016,
   6272,  6528,  6784,  7040,  7296,  7552,  7808,  8064,
};

static int G726_expand_enc(int s)
{
	/* clipping for errornous in decoder */
    /*--- printf("%d \n", c_expand[s]); ---*/
	return c_expand_enc[s];
}

static int G726_expand(int s)
{
	return c_expand[s];
}
/* ...................... end of g726_expand() ...................... */


/*
 ----------------------------------------------------------------------

        void G726_subta (short *sl, short *se, short *d);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Compute difference signal by subtracting  signal estimate from
        input signal (or  quantized reconstructed signal in decoder).

 	Inputs: sl (slx in decoder), se
 	Output: d  (dx in decoder)


        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>


 ----------------------------------------------------------------------
*/
int G726_subta(int sl, int se)
{
  /* 16 bit TC */
  return (short) (sl - se);
}
/* ......................... end of G726_subta() ......................... */


/*
  --------------------------------------------------------------------------

        void G726_log (short *d, short *dl, short *ds);
        ~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert difference signal from linear to the logarithmic domain.

        Prototype: in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f 1st release to UGST, in Fortran.
                        <tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c release of 1st version, in C.
 	                <tdsimao@venus.cpqd.ansp.br>

  --------------------------------------------------------------------------
*/
void            G726_log(int d, int *dl, int *ds)
{
  long            dqm, exp_;
#ifdef BASOP_MIPS_OPTIMIZE
  long            dqm_2;
#endif

  *ds = (unsigned short)(d >> 15);

  /* Convert from 2-complement to signed magnitude */
  dqm = (d < 0) ? -d & 0x7fff : d;

#ifdef BASOP_MIPS_OPTIMIZE
  dqm_2 = dqm/2;
  asm ("CLZ %0, %1" : "=r" (exp_) : "r" (dqm_2) );
  exp_ = 32 - exp_;
#else
  /* Compute exponent */
  if (dqm >= 16384)
    exp_ = 14;
  else if (dqm >= 8192)
    exp_ = 13;
  else if (dqm >= 4096)
    exp_ = 12;
  else if (dqm >= 2048)
    exp_ = 11;
  else if (dqm >= 1024)
    exp_ = 10;
  else if (dqm >= 512)
    exp_ = 9;
  else if (dqm >= 256)
    exp_ = 8;
  else if (dqm >= 128)
    exp_ = 7;
  else if (dqm >= 64)
    exp_ = 6;
  else if (dqm >= 32)
    exp_ = 5;
  else if (dqm >= 16)
    exp_ = 4;
  else if (dqm >= 8)
    exp_ = 3;
  else if (dqm >= 4)
    exp_ = 2;
  else if (dqm >= 2)
    exp_ = 1;
  else
    exp_ = 0;
#endif

  /* Compute approximation log2(1+x) = x */
  /* Combine mantissa and exponent (7 and 4) bits into a 11-bit word */
  *dl = (exp_ << 7) + (((dqm << 7) >> exp_) & 0x7f);
}
/* ........................ end of G726_log() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_quan (short rate, short *dln, short *ds, short *i);
        ~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Quantize difference signal in logarithmic
 	domain.

 	Inputs: dln, ds, rate
 	Output: i


        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_quan(int rate, int dln, int ds)
{
  if (rate == 4)
  {
	int i;
    if(dln >= 349)
        if(dln >= 2048)
            if(dln >= 3972)
                i = 1;
            else
                return 15;
        else
            if(dln >= 400)
                i = 7;
            else
                i = 6;
    else
        if(dln >= 246)
            if(dln >= 300)
                i = 5;
            else
                i = 4;
        else
            if(dln >= 178)
                i = 3;
            else
                if(dln >= 80)
                    i = 2;
                else
                    i = 1;

    /* Adjust for sign */
    if (ds)
      i = 15 - i;

	return i;
  }				/* ......... end of 32 kbit part ........... */

  else if (rate == 3)
  {
	int  i;
	if(dln >= 331) {
		if(dln >= 2048)
			return 7;
		else
			i = 3;
	}
	else {
		if(dln >= 218)
			i = 2;
		else if(dln >= 8)
			i = 1;
		else {
#ifdef WIN32
			assert(dln >= 0);
#endif
			return 7;
		}
	}

    /* Adjust for sign */
    if (ds)
      i = 7 - i;

    return i;
  }				/* ......... end of 24 kbit part ........... */

  else if (rate == 2)
  {
    int i;
    if (dln >= 2048)
      i = 0;
    else if (dln >= 261)
      i = 1;
    else
      i = 0;

    /* Adjust for sign */
    if (ds)
      i = 3 - i;
	return i;
  }				/* ......... end of 16 kbit part ........... */

  else
  {
    int i;
    if(dln >= 445)
        if(dln >= 553)
            if(dln >= 3974)
                if(dln >= 4080)
                    i = 2;
                else
                    i = 1;
            else
                if(dln >= 2048)
                    return 31;
                else
                    i = 15;
        else
            if(dln >= 502)
                if(dln >= 528)
                    i = 14;
                else
                    i = 13;
            else
                if(dln >= 475)
                    i = 12;
                else
                    i = 11;
    else
        if(dln >= 298)
            if(dln >= 378)
                if(dln >= 413)
                    i = 10;
                else
                    i = 9;
            else
                if(dln >= 339)
                    i = 8;
                else
                    i = 7;
        else
            if(dln >= 198)
                if(dln >= 250)
                    i = 6;
                else
                    i = 5;
            else
                if(dln >= 139)
                    i = 4;
                else
                    if(dln >= 68)
                        i = 3;
                    else {
#ifdef WIN32
                        assert(dln >= 0);
#endif
                        i = 2;
                    }

    if (ds)
      i = 31 - i;

	return i;
  }				/* ......... end of 40 kbit part ........... */
}
/* ........................ end of G726_quan() ........................ */


/*
        Scale logarithmic version of difference signal  by subtracting
        scale factor.
 	Inputs:   dl (dlx no decodificador), y
 	Output:   dln (dlnx no decodificador)
*/
int G726_subtb(int dl, int y)
{
  return (dl - (y >> 2)) & 4095;
}


/*
        Addition of scale factor to logarithmic  version of quantized
        difference signal.
*/
int G726_adda(int dqln, int y)
{
	return (dqln + (y >> 2)) & 4095;
}


/*
 ----------------------------------------------------------------------

        void G726_antilog (short *dql, short *dqs, short *dq);
        ~~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert quantized difference signal from the  logarithmic to
        the linear domain.

 	Inputs:   dql, dqs
 	Output:   dq

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_antilog(int dql, int dqs)
{
  /* Extract 4-bit exponent */
  /* Extract 7-bit mantissa */
  /* Convert mantissa to linear using the approx. 2**x = 1+x */
  return (short)(dqs << 15) +
         (dql >> 11 ? 0 : (((dql & 0x7f) + 0x80) << 7) >> (14 - (dql >> 7)));
}
/* ..................... end of G726_antilog() ..................... */


/*
 ----------------------------------------------------------------------

        void G726_reconst (short rate, short *i, short *dqln, short *dqs);
        ~~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Reconstruction of quantized difference signal  in the
        logarithmic domain.

 	Inputs:   i, rate
 	Outputs:  dqln, dqs

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
void            G726_reconst(G726_state *state, int rate, int i, int *dqln, int *dqs)
{
	*dqs = i >> (rate - 1);
    *dqln = state->tab_reconst[i];
}
/* ....................... end of G726_reconst() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_filtd (short *wi, short *y, short *yut);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Update of fast quantizer scale factor.

 	Inputs: wi, y
 	Output: yut

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_filtd(int wi, int y)
{
  /* Compute difference */
  /* Time constant is 1/32; sign extension */
  long dif = (wi - y) << 15 >> 20;

  return (y + dif) & 0x1fff;
}
/* ....................... end of G726_filtd() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_filte (short *yup, long *yl, long *ylp);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Update of slow quantizer scale factor.


 	Inputs:  yup, yl
 	Output:  ylp

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
long G726_filte(int yup, long yl)
{
  long            dif, dif1;

  /* Compute difference */
  /* Sign extension */
  dif1 = 0x100000 - yl;
  dif = (yup + (dif1 >> 6)) << 18 >> 18;

  return (yl + dif) & 0x7ffff;
}
/* ....................... end of G726_filte() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_functw (short rate, short *i, short *wi);
        ~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Map quantizer output into logarithmic version  of scale factor
        multiplier.

 	Inputs: i, rate
 	Output: wi

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_functw(G726_state *state, int i)
{
    return state->tab_functw[i];
}
/* ....................... end of G726_functw() ....................... */


/*
        Limit quantizer scale factor.

*/
int G726_limb(int yut)
{
#ifdef WIN32
    assert(0 <= yut  &&  yut <= 0x1fff);
#endif

    if(yut <= 544)
        return 544;			/* Lower limit is 1.06 */
    if(yut >= 5120)
        return 5120;		/* Upper limit is 10.0 */
    return yut;
}


/*
 ----------------------------------------------------------------------

        void G726_mix (short *al, short *yu, long *yl, short *y);
        ~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Form linear combination of fast and slow  quantizer scale
        factors.

 	Inputs:    al, yu, yl
 	Output:    y


        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_mix(int al, int yu, long yl)
{
  long dif;

  yl >>= 6;
  /* Compute difference */
  dif = yu - yl;

  if(dif & 0x2000) {
    /* Compute magnitude of difference */
	dif = (0x4000 - dif) & 0x1fff;

	/* Compute magnitude of product */
	/* Convert magnitude to two's complement */
    return yl - ((dif * al) >> 6);
  }
  else {
    /* Compute magnitude of difference */
	/* Compute magnitude of product */
	/* Convert magnitude to two's complement */
    return yl + ((dif * al) >> 6);
  }
}

/* ....................... end of G726_mix() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_filta (short *fi, short *dms, short *dmsp);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Update of short term average of f(i).

 	Inputs:   fi, dms
 	Output:   dmsp

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_filta(int fi, int dms)
{
  /* Compute difference */
  /* Time constant is 1/32, sign extension */
  int dif = ((fi - dms) << 19) >> 24;

  return (dif + dms) & 0xfff;
}
/* ....................... end of G726_filta() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_filtb (short *fi, short *dml, short *dmlp);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Update of long term average of f(i).

 	Inputs:    fi, dml
 	Output:    dmlp

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_filtb(int fi, int dml)
{
  /* Compute difference */
  /* Time constant is 1/28, sign extension */
  int dif = (((fi << 2) - dml) << 17) >> 24;

  return (dif + dml) & 0x3fff;
}

/* ....................... end of G726_filtb() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_filtc (short *ax, short *ap, short *app);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Low pass filter of speed control parameter.

 	Inputs:   ax, ap
 	Output:   app

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_filtc(int ax, int ap)
{
  /* Compute difference */
  /* Time constant is 1/16, sign extension */
  int dif = (ax + 2048 - ap) << 21 >> 25;

  return (dif + ap) & 0x3ff;
}
/* .................... end of G726_filtc() .................... */


/*
 ----------------------------------------------------------------------

        void G726_functf (short rate, short *i, short *fi);
        ~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Map quantizer output into the f(i) function.

 	Inputs:   i, rate
 	Output:   fi

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
short G726_functf(G726_state *state, int i)
{
	return state->tab_functf[i];
}
/* ...................... end of G726_functf() ...................... */


/*
        Limit speed control parameter.
*/
int G726_lima(int ap)
{
  return (ap >= 256) ? 64 : (ap >> 2);
}

/*
 ----------------------------------------------------------------------

        void G726_subtc (short *dmsp, short *dmlp, short *tdp,
        ~~~~~~~~~~~~~~~  short *y, short *ax);

        Description:
        ~~~~~~~~~~~~

        Functions of quantizer output sequence  and then perform
        threshold comparison for  quantizing speed control parameter.
        compute magnitude of the difference of short and  long-term

 	Inputs:   dmsp, dmlp, tdp, y
 	Output:   ax

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_subtc(int dmsp, int dmlp, int tdp, int y)
{
  long            dthr;
  long            dif;

  //if(!(y >= 1536 && tdp == 0))
  if(y < 1536  ||  tdp)
	  return 0x200;

  /* Compute difference */
  dif = ((dmsp << 2) - dmlp) & 0x7fff;

  /* Compute magnitude of difference */
  if(dif >> 14)
      dif = (0x8000 - dif) & 0x3fff;

  /* Compute threshold */
  dthr = (dmlp >> 3);

  /* Quantize speed control parameter */
  return (dif < dthr) ? 0 : 0x200;
}
/* ....................... end of G726_subtc() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_accum (short *wa1, short *wa2, short *wb1,
        ~~~~~~~~~~~~~~~  short *wb2, short *wb3, short *wb4,
                        short *wb5, short *wb6, short *se, short *sez);

        Description:
        ~~~~~~~~~~~~

        Addition of predictor outputs to form the partial  signal
        estimate (from the sixth order predictor)  and the signal
        estimate.

 	Inputs:   wa1, wa2, wb1, wb2, wb3, wb4, wb5, wb6
 	Output:   se, sez

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
void            G726_accum(int wa, int wb, int *se, int *sez)
{
  /* Sum of partial signal estimate */
  /* Complete sum for signal estimate */
  *se = (short)(wa + wb) >> 1;
  *sez = (short)wb >> 1;
}
/* ....................... end of G726_accum() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_addb (short *dq, short *se, short *sr);
        ~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Addition of quantized difference signal and  signal estimate
        to form reconstructed signal.

 	Inputs:   dq, se
 	Output:   sr

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

  ----------------------------------------------------------------------
*/
int G726_addb(int dq, int se)
{
  /* Convert signed magnitude to 2's complement */
  if(dq < 0)
      dq = -(dq & 0x7fff);

  return (short)(dq + se);
}
/* ....................... end of G726_addb() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_addc (short *dq, short *sez, short *pk0,
        ~~~~~~~~~~~~~~  short *sigpk);

        Description:
        ~~~~~~~~~~~~

        Obtain sign of addition of quantized difference  signal and
        partial signal estimate.

 	Inputs:   dq, sez
 	Outputs:   pk0, sigpk

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
void            G726_addc(int dq, int sez, int *pk0, int *sigpk)
{
  int dqsez;

  /* Convert signed magnitude to 2's compelemnent */
  if(dq < 0)
	  dq = -(dq & 0x7fff);

  dqsez = (unsigned short)(dq + sez);

  *pk0 = dqsez >> 15;
  *sigpk = dqsez == 0;
}
/* ....................... end of G726_addc() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_floata (short *dq, short *dq0);
        ~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert 16-bit signed magnitude to floating  point.

 	Inputs:  dq
 	Output:  dq0

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
tG726Float G726_floata(int dq)
{
  long            mant;
  long            mag, exp_;
  int dqs = (unsigned short)dq >> 15 << 10;

  /* Compute magnitude */
  mag = dq & 0x7fff;

  /* Exponent */
#ifdef BASOP_MIPS_OPTIMIZE
  asm ("CLZ %0, %1" : "=r" (exp_) : "r" (mag) );
  exp_ = 32 - exp_;
#else
  if (mag >= 16384)
    exp_ = 15;
  else if (mag >= 8192)
    exp_ = 14;
  else if (mag >= 4096)
    exp_ = 13;
  else if (mag >= 2048)
    exp_ = 12;
  else if (mag >= 1024)
    exp_ = 11;
  else if (mag >= 512)
    exp_ = 10;
  else if (mag >= 256)
    exp_ = 9;
  else if (mag >= 128)
    exp_ = 8;
  else if (mag >= 64)
    exp_ = 7;
  else if (mag >= 32)
    exp_ = 6;
  else if (mag >= 16)
    exp_ = 5;
  else if (mag >= 8)
    exp_ = 4;
  else if (mag >= 4)
    exp_ = 3;
  else if (mag >= 2)
    exp_ = 2;
  else if (mag == 1)
    exp_ = 1;
  else
    exp_ = 0;
#endif

  /* Compute mantissa w/a 1 in the most sig. bit */
  mant = (mag == 0) ? (1 << 5) : ((mag << 6) >> exp_);
  /* Combine sign, exponent and mantissa (1,4,6) bits in a word */
  return dqs + (exp_ << 6) + mant;
}
/* ....................... end of G726_floata() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_floatb (short *sr, short *sr0);
        ~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert 16-bit two's complement to floating point.

 	Inputs:   sr
 	Output:   sr0

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
tG726Float G726_floatb(int sr)
{
  long            mant;
  long            mag, exp_, srs;

  /* Sign */
  srs = (unsigned short)sr >> 15;

  /* Compute magnitude */
  mag = (srs == 0) ? (long)(unsigned short)sr : (- (long)(unsigned short)sr & 0x7fff);

  /* Exponent */
#ifdef BASOP_MIPS_OPTIMIZE
  asm ("CLZ %0, %1" : "=r" (exp_) : "r" (mag) );
  exp_ = 32 - exp_;
#else
  if (mag >= 16384)
    exp_ = 15;
  else if (mag >= 8192)
    exp_ = 14;
  else if (mag >= 4096)
    exp_ = 13;
  else if (mag >= 2048)
    exp_ = 12;
  else if (mag >= 1024)
    exp_ = 11;
  else if (mag >= 512)
    exp_ = 10;
  else if (mag >= 256)
    exp_ = 9;
  else if (mag >= 128)
    exp_ = 8;
  else if (mag >= 64)
    exp_ = 7;
  else if (mag >= 32)
    exp_ = 6;
  else if (mag >= 16)
    exp_ = 5;
  else if (mag >= 8)
    exp_ = 4;
  else if (mag >= 4)
    exp_ = 3;
  else if (mag >= 2)
    exp_ = 2;
  else if (mag == 1)
    exp_ = 1;
  else
    exp_ = 0;
#endif

  /* Compute mantissa w/a 1 in the most sig. bit */
  mant = (mag == 0) ? (1 << 5) : ((mag << 6) >> exp_);

  /* Combine sign, exponent and mantissa (1,4,6) bits in a word */
  return (srs << 10) + (exp_ << 6) + mant;
}
/* ....................... end of G726_floatb() ....................... */


/*
        Multiply predictor coefficients with corresponding  quantized
        difference signal or reconstructed  signal. multiplication is
        done in floating piont format

 	Inputs:  a (or b), srn (or dqn)
 	Outputs:  wa (or wb)
*/
int G726_fmult(int An, tG726Float SRn)
{
  long            anmag, anexp, wanmag, anmant;
  long            wanexp, wanmant;
  long            wans;

  /* Convert 2's complement to signed magnitude */
  anmag = (An >= 0) ? (An >> 2) : (-(An >> 2) & 0x1fff);

  /* Exponent */
#ifdef BASOP_MIPS_OPTIMIZE
  asm ("CLZ %0, %1" : "=r" (anexp) : "r" (anmag) );
  anexp = 32 - anexp;
#else
  if (anmag >= 4096)
    anexp = 13;
  else if (anmag >= 2048)
    anexp = 12;
  else if (anmag >= 1024)
    anexp = 11;
  else if (anmag >= 512)
    anexp = 10;
  else if (anmag >= 256)
    anexp = 9;
  else if (anmag >= 128)
    anexp = 8;
  else if (anmag >= 64)
    anexp = 7;
  else if (anmag >= 32)
    anexp = 6;
  else if (anmag >= 16)
    anexp = 5;
  else if (anmag >= 8)
    anexp = 4;
  else if (anmag >= 4)
    anexp = 3;
  else if (anmag >= 2)
    anexp = 2;
  else if (anmag == 1)
    anexp = 1;
  else
    anexp = 0;
#endif

  /* Compute mantissa w/a 1 in the most sig. bit */
  anmant = (anmag == 0) ? (1 << 5) : ((anmag << 6) >> anexp);

  /* Split floating point word into sign, exponent and mantissa */
  /* Floating point multiplication */
#ifdef WIN32
  assert(!(SRn & ~0x07ff));
#endif
  wans = (SRn >> 10) ^ (An < 0 ? 1 : 0);
  wanexp = ((unsigned)(SRn << 22) >> 28) + anexp;
  wanmant = (((SRn & 0x3f) * anmant) + 0x30) >> 4 << 7;

  /* Convert floating point to magnitude */
  wanmag = (wanexp <= 26) ?
    wanmant >> (26 - wanexp) :
    (wanmant << (wanexp - 26)) & 0x7fff;

  /* Convert mag. to 2's complement */
  return (wans == 0) ? wanmag : -wanmag;
}
/* ....................... end of G726_fmult() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_limc (short *a2t, short *a2p);
        ~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Limits on a2 coefficient of second order  predictor.

 	Inputs:   a2t
 	Output:   a2p

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/

int G726_limc(int a2t)
{
  const int a2ul = 0x00003000,			/* Upper limit of +.75 */
		    a2ll = 0xffffd000;			/* Lower limit of -.75 */

  if(a2t < a2ll)
      return a2ll;
  if(a2t > a2ul)
      return a2ul;
  return a2t;
}

/* ....................... end of G726_limc() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_limd (short *a1t, short *a2p, short *a1p);
        ~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Limits on a1 coefficient of second order  predictor.

 	Inputs:   a1t, a2p
 	Output:   a1p

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_limd(int a1t, int a2p)
{
  /* (1-epsilon), where epsilon = (1/16) */
  /*ome = 15360;*/

  /* Compute lower limit */
  if(a1t < 0) {
    int a1l = (short)(a2p - 0x3c00);
    if ((long)(unsigned short)a1t <= a1l)
        return a1l;
    else
        return a1t;
  }
  else {
    /* Compute upper limit */
    int a1u = (short)(0x3c00 - a2p);
    if ((long)(unsigned short)a1t >= a1u)
        return a1u;
    else
        return a1t;
  }
}
/* ....................... end of G726_limd() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_upa1 (short *pk0, short *pk1, short *a1,
        ~~~~~~~~~~~~~~  short *sigpk, short *a1t);

        Description:
        ~~~~~~~~~~~~

        Update a1 coefficient of second order predictor.

 	Inputs:   pk0, pk1, a1, sigpk
 	Output:   a1t

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_upa1(int pk0, int pk1, int a1, int sigpk)
{
  /* Gain is +/- (3/256) */
  long uga1 = sigpk ? 0 : ((pk0 ^ pk1) ? 0xff40 : 0xc0);

  /* Leak factor is (1/256) */
  unsigned ash = a1 >> 8;

  /* Compute update */
  return (short)(a1 + uga1 - ash);
}
/* ....................... end of G726_upa1() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_upa2 (short *pk0, short *pk1, short *pk2,
        ~~~~~~~~~~~~~~  short *a2, short *a1, short *sigpk, short *a2t);

        Description:
        ~~~~~~~~~~~~

        Update a2 coefficient of second order predictor.

 	Inputs:   pk0, pk1, pk2, a2, a1, sigpk
 	Output:   a2t

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_upa2(int pk0, int pk1, int pk2, int a2, int a1, int sigpk)
{
  long uga2b;
  long fa;

  a2 -= a2 >> 7;

  if(sigpk)
	  return a2;

  /* Implement f(a1) w/ limiting at +/-(1/2) */
  if(a1 > 0x1fff)
      a1 = 0x1fff;
  else if(a1 < -0x1fff)
      a1 = -0x1fff;
  fa = a1 << 2;

  /* Attach sign to the result of f(a1) */
  if(!(pk0 ^ pk1))
      fa = -fa;

  uga2b = ((((pk0 ^ pk2) ? 0x1c000 : 0x4000) + fa) & 0x1ffff) << 15 >> 22;

  /* Compute update */
  return (short)(a2 + uga2b);
}
/* ....................... end of G726_upa2() ....................... */


/*
        One bit "exclusive or" of sign of difference  signal and sign
        of delayed difference signal.
*/
int G726_xor(tG726Float dqn, int dq)
{
    return (dq ^ (dqn >> 10)) ? 0xff80 : 0x80;
}

/*
        Partial band signal detection.
*/
int G726_tone(int a2p)
{
  return a2p < (int)0xffffd200;
}

/*
 ----------------------------------------------------------------------

        void G726_trans (short *td, long *yl, short *dq, short *tr);
        ~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Transition detector.

 	Inputs: td, yl, dq
 	Output: tr

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
int G726_trans(int td, long yl, int dq)
{
  long            dqthr;
  int           ylint;
  long            thr2;

  if(!td)
	  return 0;

  ylint = yl >> 15;

  thr2 = (ylint > 9) ? 0x7c00 : (((yl >> 10) & 0x1f) + 0x20) << ylint;

  dqthr = (thr2 + (thr2 >> 1)) >> 1;

  return (dq & 0x7fff) > dqthr;
}
/* ....................... end of G726_trans() ....................... */


/*
 ----------------------------------------------------------------------

        void G726_compress (short *sr, char *law, short *sp);
        ~~~~~~~~~~~~~~~~~~

        Description:
        ~~~~~~~~~~~~

        Convert from uniform pcm  to either a-law or u-law pcm

        Inputs:   sr, law
        Output:   sp

        Return value:  none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
                        <tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
                        <tdsimao@venus.cpqd.ansp.br>
        24.Jan.00 v2.0  Corrected im calculation that caused incorrect 
                        processing of test vector ri40fa. Corrected
                        code provided by Jayesh Patel <jayesh@dspse.com>. 
			Verified by <simao.campos@labs.comsat.com>
 ----------------------------------------------------------------------
*/
int G726_compress(int sr)
{
    int imag;
#ifdef BASOP_MIPS_OPTIMIZE
    int nlz;
#else
    int i, iesp;
#endif

    /* Next line added by J.Patel to fix a with test vector ri40fa.o */
    if(sr == -32768)
        return 0;

    /* Compress ... */
    /* Convert 2-complement to signed magnitude */
    if(sr >= 0)
        imag = sr >> 1;
    else
        imag = (((-sr & 0x7fff) + 1) >> 1) - 1;

    /* Saturation */
    if (imag > 0xfff)
        imag = 0xfff;

#ifdef BASOP_MIPS_OPTIMIZE
    asm ("CLZ %0, %1" : "=r" (nlz) : "r" (imag) );
    if(nlz <= 26) {
        nlz = 27 - nlz;
        imag = (nlz << 4) + ((imag >> nlz) & 0xf);
    }
    else {
        imag >>= 1;
    }
#else
    iesp = 7;
    for (i = 1; i <= 7; ++i)
    {
        imag += imag;
        if (imag >= 0x1000)
            break;
        --iesp;
    }
    imag = (iesp << 4) + ((imag & 0xfff) >> 8);
#endif

    return (sr >= 0) ? imag ^ 0x80 : imag;
    /* Sign bit inversion */
}
/* ....................... end of G726_compress()....................... */


/*
 ----------------------------------------------------------------------

        void G726_sync (short rate, short *i, short *sp, short *dlnx,
        ~~~~~~~~~~~~~~  short *dsx, char *law, short *sd);

        Description:
        ~~~~~~~~~~~~

        Re-encode output pcm sample in decoder for  synchronous tandem
        coding.

 	Inputs:   i, sp, dlnx, dsx, law, rate
 	Output:   sd

        Return value:          none.
        ~~~~~~~~~~~~~

        Prototype:   in g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Release of 1st Fortran version to UGST.
        		<tdsindi@venus.cpqd.ansp.br>
        13.Feb.92 v1.0c 1st version in C translated from Fortran (f2c)
        		<tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------
*/
unsigned char G726_sync(int rate, int i, int sp, int dlnx, int dsx)
{
  int id, im;

  if (rate == 4)
  {
    /* Find value of `id' as in Table 17/G.726 */
    if(dlnx >= 349)
        if(dlnx >= 2048)
            if(dlnx >= 3972)
                id = 9;
            else
                id = 7;
        else
            if(dlnx >= 400)
                id = 15;
            else
                id = 14;
    else
        if(dlnx >= 246)
            if(dlnx >= 300)
                id = 13;
            else
                id = 12;
        else
            if(dlnx >= 178)
                id = 11;
            else
                if(dlnx >= 80)
                    id = 10;
                else
                    id = 9;

    /* Account for the negative part of the table */
    if (dsx)
      id = 15 - id;

    if (id == 8)
      id = 7;
  }				/* ............... end of 32 kbit part
				 * ................. */
  else if (rate == 3)
  {
    /* Find value of `id' as in the Table 18/G.726 */
	if(dlnx >= 331) {
		if(dlnx >= 2048)
			id = 3;
		else
			id = 7;
	}
	else {
		if(dlnx >= 218)
			id = 6;
		else if(dlnx >= 8)
			id = 5;
		else {
#ifdef WIN32
			assert(dlnx >= 0);
#endif
			id = 3;
		}
	}

    if (dsx)
      id = 7 - id;

    if (id == 4)
      id = 3;
  }				/* ............... end of 24 kbit part
				 * ................. */
  else if (rate == 2)
  {
    /* Find value of `id' as in the Table 19/G.726 */
    if (dlnx >= 2048)
      id = 2;
    else if (dlnx >= 261)
      id = 3;
	else {
#ifdef WIN32
		assert(dlnx >= 0);
#endif
      id = 2;
	}

    if (dsx)
      id = 3 - id;
  }				/* ............... end of 16 kbit part
				 * ................. */
  else
  {
    /* Find value of `id' as in the Table 16/G.726 */

    if(dlnx >= 445)
        if(dlnx >= 553)
            if(dlnx >= 3974)
                if(dlnx >= 4080)
                    id = 18;
                else
                    id = 17;
            else
                if(dlnx >= 2048)
                    id = 15;
                else
                    id = 31;
        else
            if(dlnx >= 502)
                if(dlnx >= 528)
                    id = 30;
                else
                    id = 29;
            else
                if(dlnx >= 475)
                    id = 28;
                else
                    id = 27;
    else
        if(dlnx >= 298)
            if(dlnx >= 378)
                if(dlnx >= 413)
                    id = 26;
                else
                    id = 25;
            else
                if(dlnx >= 339)
                    id = 24;
                else
                    id = 23;
        else
            if(dlnx >= 198)
                if(dlnx >= 250)
                    id = 22;
                else
                    id = 21;
            else
                if(dlnx >= 139)
                    id = 20;
                else
                    if(dlnx >= 68)
                        id = 19;
                    else {
#ifdef WIN32
                        assert(dlnx >= 0);
#endif
                        id = 18;
                    }
    if (dsx)
      id = 31 - id;

    if (id == 16)
      id = 15;
  }				/* ............... end of 40 kbit part
				 * ................. */

  im = i ^ (1 << (rate - 1));

  if(id == im)
	  return (unsigned char)sp;

  /* Choose sd as sp, sp+ or sp- */
  {
    int ss = sp & 0x80;
    int mask = sp & 0x7f;
    int tt = id < im ? 0x80 : 0x00;
    if(ss != tt) {
      if(mask == 0)
        return (unsigned char)(tt);
      mask--;
    }
    else {
      if(mask != 0x7f)
        mask++;
    }
    return (unsigned char)(mask | ss);
  }
}
/* ........................ end of G726_sync() ........................  */





/*
 *  .................. FUNCTIONS ..................
 */

/*
  ----------------------------------------------------------------------------

        void G726_encode (short *inp_buf, short *out_buf, long smpno,
        ~~~~~~~~~~~~~~~~  char *law, short rate, short bReset, G726_state *state);

        Description:
        ~~~~~~~~~~~~

        Simulation of the ITU-T G.726 ADPCM encoder. Takes the A or mu
        law input array of shorts `inp_buf' (16 bit, right- justified,
        without sign extension) of length `smpno', and saves the
        encoded samples in the array of shorts `out_buf', with the
        same number of samples and right-justified.

        The state variables are saved in the structure `state', and the
        reset can be stablished by making bReset equal to 1. The law is A if
        `law'=='1', and mu law if `law'=='0'.

	
        Return value:
        ~~~~~~~~~~~~~
        None.

        Prototype:      in file g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Version 1.0 in Fortran
                        <tdsindi@venus.cpqd.ansp.br>
        05.Feb.92 v1.0c Version 1.0 in C, by translating Fortran to C (f2c)
                        <tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------------
*/
void            G726_encode(const unsigned char *inp_buf, short *out_buf, long smpno,
							int rate, int bReset, G726_state *state)
{
  /* Process all desired samples in inp_buf to out_buf; The comments about
   * general blocks are given as in G.726, and refer to: 4.1.1 Input PCM
   * format conversion and difference signal computation    4.1.2 Adaptive
   * quantizer 4.1.3 Inverse adaptive quantizer 4.1.4 Quantizer scale factor
   * adaptation 4.1.5 Adaptation speed control 4.1.6 Adaptive predictor and
   * reconstructed signal calculator 4.1.7 Tone and transition detector 4.1.8
   * (Only in the decoder) */
  for (; smpno; --smpno, bReset = 0)
  {
    int d, i, i2, y, sigpk, tr, fi, dl, dq, ds, se, pk2, dqln, dqs, sez;
    tG726Float dq6;

    if(bReset) {
        /* Process `known-state' part of 4.2.6 */
        state->a2r = 0;
        state->a1r = 0;
        state->sr1 = 32;
        dq6 = 32;
        state->dq5 = state->dq4 = state->dq3 = state->dq2 = state->dq1 = 32;
        state->b1r = state->b2r = state->b3r = state->b4r = state->b5r = state->b6r = 0;
        se = 0;

        /* Process delays and `know-state' part of 4.2.5 */
        state->dmsp = 0;
        state->dmlp = 0;
        state->apr = 0;

        /* Process `know-state' parts of 4.2.4 */
        state->ylp = 0x8800;
        y = 544;
    }
    else {
        int wa, wb;

        /* Process `known-state' part of 4.2.6 */
        wa = G726_fmult(state->a2r, state->sr1) + G726_fmult(state->a1r, state->sr0);
        state->sr1 = state->sr0;

        dq6 = state->dq5;
        state->dq5 = state->dq4;
        state->dq4 = state->dq3;
        state->dq3 = state->dq2;
        state->dq2 = state->dq1;
        state->dq1 = state->dq0;

        wb = G726_fmult(state->b1r, state->dq1) + 
             G726_fmult(state->b2r, state->dq2) +
             G726_fmult(state->b3r, state->dq3) +
             G726_fmult(state->b4r, state->dq4) +
             G726_fmult(state->b5r, state->dq5) +
             G726_fmult(state->b6r, dq6);

        G726_accum(wa, wb, &se, &sez);

        /* Process delays and `know-state' part of 4.2.5 */

        /* Process `know-state' parts of 4.2.4 */
        y = G726_mix(G726_lima(state->apr), state->yup, state->ylp);
    }

    /* Process 4.2.1 */
	/* Invert even bits if A law */
    d = G726_subta(G726_expand_enc(*inp_buf++ ^ 0x55), se);

    /* Process 4.2.2 */
    G726_log(d, &dl, &ds);
    i = G726_quan(rate, G726_subtb(dl, y), ds);

    /* Save ADPCM quantized sample into output buffer */
    *out_buf++ = (short)i;

    /* Process 4.2.3 */
    G726_reconst(state, rate, i, &dqln, &dqs);
    dq = G726_antilog(G726_adda(dqln, y), dqs);

    /* 4.2.6: find dq0 */
    state->dq0 = G726_floata(dq);

    /* Part of 4.2.5 */
    i2 = i >> (rate - 1) ? ((1 << rate) - 1 - i) : i;
    fi = G726_functf(state, i2);
    state->dmsp = G726_filta(fi, state->dmsp);
    state->dmlp = G726_filtb(fi, state->dmlp);

    /* 4.2.6: find sr0 */
    state->sr0 = G726_floatb(G726_addb(dq, se));

    if(bReset) {
        /* More `known-state' parts of 4.2.6: update of `pk's */
        pk2 = 0;
        state->pk1 = 0;
        G726_addc(dq, 0, &state->pk0, &sigpk);

        /* Process `known-state' part of 4.2.7 */
        tr = 0;
    }
    else {
        /* More `known-state' parts of 4.2.6: update of `pk's */
        pk2 = state->pk1;
        state->pk1 = state->pk0;
        G726_addc(dq, sez, &state->pk0, &sigpk);

        /* Process `known-state' part of 4.2.7 */
        tr = G726_trans(state->tdr, state->ylp, dq);
    }

    if(tr) {
        /* 4.2.6: prepar a2(bReset) */
        state->a2r = 0;

        /* 4.2.6: prepar a1(bReset) */
        state->a1r = 0;

        /* Remaining of 4.2.7 */
        state->tdr = 0;

        /* Remaining of 4.2.5 */
        state->apr = 256;

        /* Remaining of 4.2.6: update of all `b's */
        state->b1r = 0;
        state->b2r = 0;
        state->b3r = 0;
        state->b4r = 0;
        state->b5r = 0;
        state->b6r = 0;
    }
    else {
        /* 4.2.6: prepar a2(bReset) */
        state->a2r = G726_limc(G726_upa2(state->pk0, state->pk1, pk2, state->a2r, state->a1r, sigpk));

        /* 4.2.6: prepar a1(bReset) */
        state->a1r = G726_limd(G726_upa1(state->pk0, state->pk1, state->a1r, sigpk), state->a2r);

        /* Remaining of 4.2.7 */
        state->tdr = G726_tone(state->a2r);

        /* Remaining of 4.2.5 */
        state->apr = G726_filtc(G726_subtc(state->dmsp, state->dmlp, state->tdr, y), state->apr);

        /* Remaining of 4.2.6: update of all `b's */
        /* Preamble */
        /* Leak factor is (1/256 or 1/512 for 40 kbit/s) */
        if (rate != 5) {
	        state->b1r -= (state->b1r >> 8);
	        state->b2r -= (state->b2r >> 8);
	        state->b3r -= (state->b3r >> 8);
	        state->b4r -= (state->b4r >> 8);
	        state->b5r -= (state->b5r >> 8);
	        state->b6r -= (state->b6r >> 8);
        }
        else {
	        state->b1r -= (state->b1r >> 9);
	        state->b2r -= (state->b2r >> 9);
	        state->b3r -= (state->b3r >> 9);
	        state->b4r -= (state->b4r >> 9);
	        state->b5r -= (state->b5r >> 9);
	        state->b6r -= (state->b6r >> 9);
        }

        if(dq & 0x7fff) {
            state->b1r = (short)(state->b1r + G726_xor(state->dq1, dqs));
            state->b2r = (short)(state->b2r + G726_xor(state->dq2, dqs));
            state->b3r = (short)(state->b3r + G726_xor(state->dq3, dqs));
            state->b4r = (short)(state->b4r + G726_xor(state->dq4, dqs));
            state->b5r = (short)(state->b5r + G726_xor(state->dq5, dqs));
            state->b6r = (short)(state->b6r + G726_xor(dq6, dqs));
        }
    }

    /* Remaining part of 4.2.4 */
    state->yup = G726_limb(G726_filtd(G726_functw(state, i2), y));
    state->ylp = G726_filte(state->yup, state->ylp);
  }
}
/* ........................ end of G726_encode() ....................... */


/*
  ----------------------------------------------------------------------------

        void G726_decode (short *inp_buf, short *out_buf, long smpno,
        ~~~~~~~~~~~~~~~~  char *law, short rate, short bReset, G726_state *state);

        Description:
        ~~~~~~~~~~~~

        Simulation of the ITU-T G.726 ADPCM decoder. Takes the ADPCM
        input array of shorts `inp_buf' (16 bit, right- justified,
        without sign extension) of length `smpno', and saves the
        decoded samples (A or mu law) in the array of shorts
        `out_buf', with the same number of samples and
        right-justified.

        The state variables are saved in the structure `state', and the
        reset can be stablished by making r equal to 1. The law is A if
        `law'=='1', and mu law if `law'=='0'.

	
        Return value:
        ~~~~~~~~~~~~~
        None.

        Prototype:      in file g726.h
        ~~~~~~~~~~

        History:
        ~~~~~~~~
        31.Jan.91 v1.0f Version 1.0 in Fortran
                        <tdsindi@venus.cpqd.ansp.br>
        05.Feb.92 v1.0c Version 1.0 in C, by translating Fortran to C (f2c)
                        <tdsimao@venus.cpqd.ansp.br>

 ----------------------------------------------------------------------------
*/
void            G726_decode(const short *inp_buf, unsigned char *out_buf, long smpno,
							int rate, int bReset, G726_state *state)
{
  /* Process all desired samples in inp_buf to out_buf; The comments about
   * general blocks are given as in G.726, and refer to: 4.1.1 Input PCM
   * format conversion and difference signal computation    4.1.2 Adaptive
   * quantizer 4.1.3 Inverse adaptive quantizer 4.1.4 Quantizer scale factor
   * adaptation 4.1.5 Adaptation speed control 4.1.6 Adaptive predictor and
   * reconstructed signal calculator 4.1.7 Tone and transition detector 4.1.8
   * Output PCM format conversion and synchronous coding adjustment */
  for (; smpno; --smpno, bReset = 0)
  {
    int i, i2, y, sigpk, sr, tr, fi, dq, se, pk2, dqln, dqs, sez;
    int sp, dlnx, dsx, dlx;	/* these are unique to the decoder */
    tG726Float dq6;

    if(bReset) {
        /* Process `known-state' part of 4.2.6 */
        state->a2r = 0;
        state->a1r = 0;
        state->sr1 = 32;
        dq6 = 32;
        state->dq5 = state->dq4 = state->dq3 = state->dq2 = state->dq1 = 32;
        state->b1r = state->b2r = state->b3r = state->b4r = state->b5r = state->b6r = 0;
        se = 0;

        /* Process delays and `know-state' part of 4.2.5 */
        state->dmsp = 0;
        state->dmlp = 0;
        state->apr = 0;

        /* Process `know-state' parts of 4.2.4 */
        state->ylp = 34816;
        y = 544;
    }
    else {
        int wa, wb;

        /* Process `known-state' part of 4.2.6 */
        wa = G726_fmult(state->a2r, state->sr1) + G726_fmult(state->a1r, state->sr0);
        state->sr1 = state->sr0;

        dq6 = state->dq5;
        state->dq5 = state->dq4;
        state->dq4 = state->dq3;
        state->dq3 = state->dq2;
        state->dq2 = state->dq1;
        state->dq1 = state->dq0;

        wb = G726_fmult(state->b1r, state->dq1) +
             G726_fmult(state->b2r, state->dq2) +
             G726_fmult(state->b3r, state->dq3) +
             G726_fmult(state->b4r, state->dq4) +
             G726_fmult(state->b5r, state->dq5) +
             G726_fmult(state->b6r, dq6);

        G726_accum(wa, wb, &se, &sez);

        /* Process delays and `know-state' part of 4.2.5 */

        /* Process `know-state' parts of 4.2.4 */
        y = G726_mix(G726_lima(state->apr), state->yup, state->ylp);
    }

    /* Retrieve ADPCM sample from input buffer */
    i = *inp_buf++;

    /* Process 4.2.3 */
    G726_reconst(state, rate, i, &dqln, &dqs);
    dq = G726_antilog(G726_adda(dqln, y), dqs);

    /* Part of 4.2.5 */
    i2 = i >> (rate - 1) ? ((1 << rate) - 1 - i) : i;
    fi = G726_functf(state, i2);
    state->dmsp = G726_filta(fi, state->dmsp);
    state->dmlp = G726_filtb(fi, state->dmlp);

    /* 4.2.6: find sr0 */
    sr = G726_addb(dq, se);
    state->sr0 = G726_floatb(sr);

    /* 4.2.6: find dq0 */
    state->dq0 = G726_floata(dq);

    /* Process 4.2.8 */
    sp = G726_compress(sr);
    G726_log(G726_subta(G726_expand(sp), se), &dlx, &dsx);
    dlnx = G726_subtb(dlx, y);

    /* Save output PCM word in output buffer */
	/* Invert even bits if A law */
	*out_buf++ = (unsigned char)(G726_sync(rate, i, sp, dlnx, dsx) ^ 0x55);

    if(bReset) {
        /* More `known-state' parts of 4.2.6: update of `pk's */
        pk2 = 0;
        state->pk1 = 0;
        G726_addc(dq, 0, &state->pk0, &sigpk);

        /* Process `known-state' part of 4.2.7 */
        tr = 0;
    }
    else {
        /* More `known-state' parts of 4.2.6: update of `pk's */
        pk2 = state->pk1;
        state->pk1 = state->pk0;
        G726_addc(dq, sez, &state->pk0, &sigpk);

        /* Process `known-state' part of 4.2.7 */
        tr = G726_trans(state->tdr, state->ylp, dq);
    }

    if(tr) {
        /* 4.2.6: prepar a2(bReset) */
        state->a2r = 0;

        /* 4.2.6: prepar a1(bReset) */
        state->a1r = 0;

        /* Remaining of 4.2.7 */
        state->tdr = 0;

        /* Remaining of 4.2.5 */
        state->apr = 256;

        /* Remaining of 4.2.6: update of all `b's */
        state->b1r = 0;
        state->b2r = 0;
        state->b3r = 0;
        state->b4r = 0;
        state->b5r = 0;
        state->b6r = 0;
    }
    else {
        /* 4.2.6: prepar a2(bReset) */
        state->a2r = G726_limc(G726_upa2(state->pk0, state->pk1, pk2, state->a2r, state->a1r, sigpk));

        /* 4.2.6: prepar a1(bReset) */
        state->a1r = G726_limd(G726_upa1(state->pk0, state->pk1, state->a1r, sigpk), state->a2r);

        /* Remaining of 4.2.7 */
        state->tdr = G726_tone(state->a2r);

        /* Remaining of 4.2.5 */
        state->apr = G726_filtc(G726_subtc(state->dmsp, state->dmlp, state->tdr, y), state->apr);

        /* Remaining of 4.2.6: update of all `b's */
        /* Preamble */
        /* Leak factor is (1/256 or 1/512 for 40 kbit/s) */
        if (rate != 5) {
	        state->b1r -= (state->b1r >> 8);
	        state->b2r -= (state->b2r >> 8);
	        state->b3r -= (state->b3r >> 8);
	        state->b4r -= (state->b4r >> 8);
	        state->b5r -= (state->b5r >> 8);
	        state->b6r -= (state->b6r >> 8);
        }
        else {
	        state->b1r -= (state->b1r >> 9);
	        state->b2r -= (state->b2r >> 9);
	        state->b3r -= (state->b3r >> 9);
	        state->b4r -= (state->b4r >> 9);
	        state->b5r -= (state->b5r >> 9);
	        state->b6r -= (state->b6r >> 9);
        }

        if(dq & 0x7fff) {
            state->b1r = (short)(state->b1r + G726_xor(state->dq1, dqs));
            state->b2r = (short)(state->b2r + G726_xor(state->dq2, dqs));
            state->b3r = (short)(state->b3r + G726_xor(state->dq3, dqs));
            state->b4r = (short)(state->b4r + G726_xor(state->dq4, dqs));
            state->b5r = (short)(state->b5r + G726_xor(state->dq5, dqs));
            state->b6r = (short)(state->b6r + G726_xor(dq6, dqs));
        }
     }

    /* Remaining part of 4.2.4 */
    state->yup = G726_limb(G726_filtd(G726_functw(state, i2), y));
    state->ylp = G726_filte(state->yup, state->ylp);
  }
}
void G726_init(G726_state *state, unsigned rate) {
    state->tab_reconst = G726_tab_reconst[rate- 2];
    state->tab_functw = G726_tab_functw[rate - 2];
    state->tab_functf = G726_tab_functf[rate - 2];
}
/* ...................... end of G726_decode() ...................... */
