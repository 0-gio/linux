/*
  ============================================================================
   File: FUNCG722.H                                  Version: 2.00 - 01.Jul.95
  ============================================================================

			UGST/ITU-T G722 MODULE

		      GLOBAL FUNCTION PROTOTYPES

		 --------------------------------------
		  (C) Copyright CNET Lannion A TSS/CMC
		 --------------------------------------

   Original Author:
   
    J-P PETIT 
    CNET - Centre Lannion A
    LAA-TSS                         Tel: +33-96-05-39-41
    Route de Tregastel - BP 40      Fax: +33-96-05-13-16
    F-22301 Lannion CEDEX           Email: petitjp@lannion.cnet.fr
    FRANCE
    
   History:
   14.Mar.95    v1.0    Released for use ITU-T UGST software package Tool
                        based on the CNET's 07/01/90 version 2.00
   01.Jul.95    v2.0    Smart prototypes that work with many compilers; 
                        reformated; state variable structure added. 
  ============================================================================
*/
#ifndef FUNCG722_H
#define FUNCG722_H 200

#ifdef OLD_WAY
Word16 scalel();

Word16 quantl();

void uppol2();

void uppol1();

void upzero();

Word16 filtep();

Word16 filtez();

Word16 invqal();

Word16 limit();

Word16 invqbl();

Word16 invqah();

Word16 logsch();

Word16 scaleh();

Word16 quanth();

Word16 hsbdec();

Word16 hsbcod();

Word16 lsbdec();

Word16 lsbcod();

Word16 logscl();

void qmf_tx();

void qmf_rx();
#endif

/* DEFINITION FOR SMART PROTOTYPES */
#ifndef ARGS
#if (defined(__STDC__) || defined(VMS) || defined(__DECC)  || defined(MSDOS) || defined(__MSDOS__)) || defined (__CYGWIN__) || defined (_MSC_VER)
#define ARGS(x) x
#else /* Unix: no parameters in prototype! */
#define ARGS(x) ()
#endif
#endif


Word16 SHLIB_LOCAL_SYMBOL lsbcod ARGS((Word16 xl, Word16 rs, g722_state *s));
Word16 SHLIB_LOCAL_SYMBOL hsbcod ARGS((Word16 xh, Word16 rs, g722_state *s));
Word16 SHLIB_LOCAL_SYMBOL lsbdec ARGS((Word16 ilr, Word16 mode, Word16 rs, g722_state *s));
Word16 SHLIB_LOCAL_SYMBOL hsbdec ARGS((Word16 ih, Word16 rs, g722_state *s));
Word16 SHLIB_LOCAL_SYMBOL quantl ARGS((Word16 el, Word16 detl));
Word16 SHLIB_LOCAL_SYMBOL quanth ARGS((Word16 eh, Word16 deth));
Word16 SHLIB_LOCAL_SYMBOL filtep ARGS((Word16 rlt [], Word16 al []));
Word16 SHLIB_LOCAL_SYMBOL filtez ARGS((Word16 dlt [], Word16 bl []));
Word16 SHLIB_LOCAL_SYMBOL invqal ARGS((Word16 il, Word16 detl));
Word16 SHLIB_LOCAL_SYMBOL invqbl ARGS((Word16 ilr, Word16 detl, Word16 mode));
Word16 SHLIB_LOCAL_SYMBOL invqah ARGS((Word16 ih, Word16 deth));
Word16 SHLIB_LOCAL_SYMBOL limit ARGS((Word16 rl));
Word16 SHLIB_LOCAL_SYMBOL logsch ARGS((Word16 ih, Word16 nbh));
Word16 SHLIB_LOCAL_SYMBOL logscl ARGS((Word16 il, Word16 nbl));
Word16 SHLIB_LOCAL_SYMBOL scalel ARGS((Word16 nbpl));
Word16 SHLIB_LOCAL_SYMBOL scaleh ARGS((Word16 nbph));
void SHLIB_LOCAL_SYMBOL uppol1 ARGS((Word16 al [], Word16 plt []));
void SHLIB_LOCAL_SYMBOL uppol2 ARGS((Word16 al [], Word16 plt []));
void SHLIB_LOCAL_SYMBOL upzero ARGS((Word16 dlt [], Word16 bl []));
void SHLIB_LOCAL_SYMBOL qmf_tx ARGS((Word16 xin0, Word16 xin1, Word16 *xl, Word16 *xh, 
		  g722_state *s));
void SHLIB_LOCAL_SYMBOL qmf_rx ARGS((Word16 rl, Word16 rh, Word16 *xout1, Word16 *xout2, 
		  g722_state *s));

#endif /* FUNCG722_H */
/* ........................ End of file funcg722.h ......................... */
