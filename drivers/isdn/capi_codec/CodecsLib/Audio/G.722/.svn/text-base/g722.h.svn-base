/*
  ============================================================================
   File: G722.H                                        
  ============================================================================

                            UGST/ITU-T G722 MODULE

                          GLOBAL FUNCTION PROTOTYPES

   History:
   14.Mar.95    v1.0    Released for use ITU-T UGST software package Tool
                        based on the CNET's 07/01/90 version 2.00
   01.Jul.95    v2.0    Changed function declarations to work with 
                        many compilers; reformated <simao@ctd.comsat.com>
  ============================================================================
*/
#ifndef G722_H
#define G722_H 200

/* DEFINITION FOR SMART PROTOTYPES */
#ifndef ARGS
#if (defined(__STDC__) || defined(VMS) || defined(__DECC)  || defined(MSDOS) || defined(__MSDOS__)) || defined (__CYGWIN__) || defined (_MSC_VER)
#define ARGS(x) x
#else /* Unix: no parameters in prototype! */
#define ARGS(x) ()
#endif
#endif

/* Include function prototypes for G722 operators and type definitions */
//#include "operg722.h"
#include "basop.h"

/* Define type for G.722 state structure */
typedef struct
{
  Word16          al[3];						/* second-order pole section coefficient buffer for lower band  */
  Word16          bl[7];						/* seventh-order zero section coefficient buffer for lower band  */
  Word16          detl;							/* Delayed quantizer scale factor for lower band */
  Word16          dlt[7]; /* dlt[0]=dlt */		/* Quantizer difference signal for the adaptive predictor */
  Word16          nbl;							/* Delayed logarithmic quantizer factor for lower band */
  Word16          plt[3]; /* plt[0]=plt */		/* Partially reconstructed signal memory for lower band */
  Word16          rlt[3];						/* Reconstructed signal memory for the adaptive predictor */
  Word16          ah[3];						/* second-order pole section coefficient buffer for higher band  */
  Word16          bh[7];						/* seventh-order zero section coefficient buffer for higher band  */
  Word16          deth;							/* Delayed quantizer scale factor for higher band */
  Word16          dh[7]; /* dh[0]=dh */			/* Quantizer difference signal memory */
  Word16          ph[3]; /* ph[0]=ph */			/* Partially reconstructed signal memory for higher band */
  Word16          rh[3];						/* Quantized reconstructed signal */
  Word16          sl;							/* Predictor output value for lower band */
  Word16          spl;							/* Pole section output signal for higher band */
  Word16          szl;							/* Zero section output signal for lower band */
  Word16          nbh;							/* Delayed logarithmic quantizer factor for higher band */
  Word16          sh;							/* Predictor output value for higher band */
  Word16          sph;							/* Pole section output signal for lower band */
  Word16          szh;							/* Zero section output signal for higher band */
  Word16          init_qmf_tx;
  Word16          qmf_tx_delayx[24];			/* Memory of past 24 transmitted (encoded) samples */
  Word16          init_qmf_rx;
  Word16          qmf_rx_delayx[24];			/* Memory of past 24 received (decoded) samples */
}          g722_state;

/* Include function prototypes for G722 functions */
#include "funcg722.h"

/* High-level (UGST) function prototypes for G722 functions */
void SHLIB_LOCAL_SYMBOL g722_reset_encoder ARGS((g722_state *encoder));
long SHLIB_LOCAL_SYMBOL g722_encode ARGS((short *incode, unsigned char *code, long nsmp, 
		       g722_state *encoder));
void SHLIB_LOCAL_SYMBOL g722_reset_decoder ARGS((g722_state *decoder));
long SHLIB_LOCAL_SYMBOL g722_decode ARGS((const unsigned char *code, short *outcode, Word16 mode, 
		       long nsmp, g722_state *decoder));

#endif /* G722_H */
/* ................. End of file g722.h .................................. */
