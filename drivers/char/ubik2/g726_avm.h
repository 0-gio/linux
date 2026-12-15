/*
  ============================================================================
   File: G726.H                                        28-Feb-1991 (18:00:00)
  ============================================================================

                            UGST/ITU-T G726 MODULE

                          GLOBAL FUNCTION PROTOTYPES

   History:
   28.Feb.92	v1.0	First version <simao@cpqd.br>
   06.May.94    v2.0    Smart prototypes that work with many compilers <simao> 
  ============================================================================
*/
#ifndef G726_defined
#define G726_defined

#ifdef __cplusplus
extern "C" {
#endif

/* Smart function prototypes: for [ag]cc, VaxC, and [tb]cc */
#if !defined(ARGS)
#if (defined(__STDC__) || defined(VMS) || defined(__DECC)  || defined(MSDOS) || defined(__MSDOS__)) || defined (__CYGWIN__) || defined (_MSC_VER)
#define ARGS(s) s
#else
#define ARGS(s) ()
#endif
#endif


extern const int * const SHLIB_LOCAL_SYMBOL G726_tab_reconst[4];
extern const int * const SHLIB_LOCAL_SYMBOL G726_tab_functw[4];
extern const short * const SHLIB_LOCAL_SYMBOL G726_tab_functf[4];

typedef int tG726Float;

/* State for G726 encoder and decoder */
typedef struct
{
  tG726Float        sr0, sr1;	/* Reconstructed signal with delays 0 and 1 */
  int           a1r, a2r;	/* Triggered 2nd order predictor coeffs. */
  int           b1r;		/* Triggered 6nd order predictor coeffs */
  int           b2r;
  int           b3r;
  int           b4r;
  int           b5r;
  int           b6r;
  tG726Float        dq5, dq4, dq3, dq2, dq1, dq0;
                            /* Quantized difference signal with delays 5 to 0 */
  int           dmsp;		/* Short term average of the F(I) sequence */
  int           dmlp;		/* Long term average of the F(I) sequence */
  int           apr;		/* Triggered unlimited speed control
				 * parameter */
  int           yup;		/* Fast quantizer scale factor */
  int           tdr;		/* Triggered tone detector */
  int           pk0, pk1;	/* sign of dq+sez with delays 0 and 1 */
  long            ylp;		/* Slow quantizer scale factor */

  const int *tab_reconst;
  const int *tab_functw;
  const short *tab_functf;
} G726_state;

/* Function prototypes */
void SHLIB_LOCAL_SYMBOL G726_encode ARGS((const unsigned char *inp_buf, short *out_buf, long smpno,
	int rate, int bReset, G726_state *state));
void SHLIB_LOCAL_SYMBOL G726_decode ARGS((const short *inp_buf, unsigned char *out_buf, long smpno,
	int rate, int bReset, G726_state *state));

void G726_init(G726_state *state, unsigned rate);
#ifdef __cplusplus
}
#endif

#endif
/* .......................... End of G726.H ........................... */
