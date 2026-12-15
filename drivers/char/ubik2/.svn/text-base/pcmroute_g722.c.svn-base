/*--------------------------------------------------------------------------------*\
 IP=192.168.178.20
 TFTP_GET=tftp -g \$IP -r
 TFTP_PUT=tftp -p \$IP -l
 G722TEST=cd /var\n\$TFTP_GET g722host -l /var/g722 \$IP\nchmod 777 /var/g722\n
 G22REFERENCE=\$G722TEST\n\$TFTP_GET F22.pcm -l /var/F22.pcm \$IP\n./g722 -e F22.pcm ref.g722\n./g722 -d ref.g722 ref.pcm\n
 G722CHECK=\$G722TEST\n./g722 -t F22.pcm o.pcm\n\$TFTP_PUT o.pcm -l o.pcm \$IP\

 * DSL & ISDN entladen
 * optimiert 1.0:  nur Makros ersetzt
 * optimiert 2.0:  Filterroutinen optimiert
 *
 * ( usec / Sample)      Encoder         Decoder     
 * Ur8 (als Referenz)     3.71             3.43
 * Ur8 optimiert 2.0      2.98  (80 %)     2.80 (82 %)
 * Ikanos                 2.76             2.53
 * Ikanos optimiert 2.0   2.41  (87 %)     2.28 (90 %)
 * puma unoptimiert:      2.81             2.54 
 * puma optimiert 1.0:    2.76  (98 %)     2.46 (97 %)
 * puma optimiert 2.0:    2.51  (89 %)     2.32 (91 %)
 * Ar9 unoptimiert:       2.83             2.48 
 * Ar9 optimiert 1.0:     2.18  (77 %)     1.87 (75 %)
 * Ar9 optimiert 2.0:     1.74  (61 %)     1.54 (62 %)
 *
 * im Praxiseinsatz:
 *  2b <- 0f ff: Rx1: BCHAN_VOIP1 [0F(FF)] LIN16                    PLC(12) ->             DECT1       [2b] G722     
 *  0f <- 2b ff: Rx1: DECT1       [2B(FF)] G722                            ->              BCHAN_VOIP1 [0f] LIN16    
 *  UR8:
 *  max consumption  1242 usec (alt: 1400)
 *  avg consumption  1144 usec (measurement period 93 sec) (alt: 1330 ) -> 86 % (Gesamtlast: 16,6 % - 2,32 % )
 *  Ikanos:
 *  max consumption  1097 usec (alt: 1241)
 *  avg consumption  1013 usec (measurement period sec)    (alt: 1139 ) -> 89 % (Gesamtlast: 14,2 % - 1,57 % )
 *  Puma:
 *  max consumption 967 usec   (alt: 1145)
 *  avg consumption 904 usec   (measurement period 62 sec) (alt: 1086 ) -> 83 % (Gesamtlast: 13,6 % - 2,27 % )
 *  AR9:
 *  max consumption 750 usec   (alt: 1020)
 *  avg consumption 700 usec   (measurement period 73 sec) (alt: 960 )  -> 72 % (Gesamtlast: 12,0 % - 3,25 % )
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/kernel.h>
#include <linux/string.h>
#endif/*--- #if defined(__KERNEL__) ---*/

/*--- #define G722_UNOPTIMIZED_REFERENCE ---*/

#if defined(TESTG722)
#define MAINTEST
#define PCMROUTE_SUPPORT_G722_64 1
#define PCMROUTE_SUPPORT_16KHZ
#endif/*--- #if defined(TESTG722) ---*/


#include "pcmroute.h"
#include "pcmroute_intern.h"

/*--- #define DBG_TRC     DBG_ERR ---*/
#define DBG_TRC(arg)

#if defined(PCMROUTE_SUPPORT_G722_64)
#include "basop.h"
#include "basopG722.h"

/*--------------------------------------------------------------------------------*\
Define type for G.722 state structure Encoder
\*--------------------------------------------------------------------------------*/
struct _smp_g722_enc {
  Word16 al[3];						/* second-order pole section coefficient buffer for lower band  */
  Word16 bl[7];						/* seventh-order zero section coefficient buffer for lower band  */
  Word16 detl;							/* Delayed quantizer scale factor for lower band */
  Word16 dlt[7]; /* dlt[0]=dlt */		/* Quantizer difference signal for the adaptive predictor */
  Word16 nbl;							/* Delayed logarithmic quantizer factor for lower band */
  Word16 plt[3]; /* plt[0]=plt */		/* Partially reconstructed signal memory for lower band */
  Word16 rlt[3];						/* Reconstructed signal memory for the adaptive predictor */
  Word16 ah[3];						/* second-order pole section coefficient buffer for higher band  */
  Word16 bh[7];						/* seventh-order zero section coefficient buffer for higher band  */
  Word16 deth;							/* Delayed quantizer scale factor for higher band */
  Word16 dh[7]; /* dh[0]=dh */			/* Quantizer difference signal memory */
  Word16 ph[3]; /* ph[0]=ph */			/* Partially reconstructed signal memory for higher band */
  Word16 rh[3];						/* Quantized reconstructed signal */
  Word16 sl;							/* Predictor output value for lower band */
  Word16 spl;							/* Pole section output signal for higher band */
  Word16 szl;							/* Zero section output signal for lower band */
  Word16 nbh;							/* Delayed logarithmic quantizer factor for higher band */
  Word16 sh;							/* Predictor output value for higher band */
  Word16 sph;							/* Pole section output signal for lower band */
  Word16 szh;							/* Zero section output signal for higher band */
  /*--- Word16 init_qmf_tx; ---*/
  Word16 qmf_tx_delayx[24];			/* Memory of past 24 transmitted (encoded) samples */
};
/*--------------------------------------------------------------------------------*\
Define type for G.722 state structure Decoder
\*--------------------------------------------------------------------------------*/
struct _smp_g722_dec {
  Word16 al[3];						/* second-order pole section coefficient buffer for lower band  */
  Word16 bl[7];						/* seventh-order zero section coefficient buffer for lower band  */
  Word16 detl;							/* Delayed quantizer scale factor for lower band */
  Word16 dlt[7]; /* dlt[0]=dlt */		/* Quantizer difference signal for the adaptive predictor */
  Word16 nbl;							/* Delayed logarithmic quantizer factor for lower band */
  Word16 plt[3]; /* plt[0]=plt */		/* Partially reconstructed signal memory for lower band */
  Word16 rlt[3];						/* Reconstructed signal memory for the adaptive predictor */
  Word16 ah[3];						/* second-order pole section coefficient buffer for higher band  */
  Word16 bh[7];						/* seventh-order zero section coefficient buffer for higher band  */
  Word16 deth;							/* Delayed quantizer scale factor for higher band */
  Word16 dh[7]; /* dh[0]=dh */			/* Quantizer difference signal memory */
  Word16 ph[3]; /* ph[0]=ph */			/* Partially reconstructed signal memory for higher band */
  Word16 rh[3];						/* Quantized reconstructed signal */
  Word16 sl;							/* Predictor output value for lower band */
  Word16 spl;							/* Pole section output signal for higher band */
  Word16 szl;							/* Zero section output signal for lower band */
  Word16 nbh;							/* Delayed logarithmic quantizer factor for higher band */
  Word16 sh;							/* Predictor output value for higher band */
  Word16 sph;							/* Pole section output signal for lower band */
  Word16 szh;							/* Zero section output signal for higher band */
  /*--- Word16 init_qmf_rx; ---*/
  Word16 qmf_rx_delayx[24];			/* Memory of past 24 received (decoded) samples */
  Word16 prepared;
  Word16 nullcount;
  unsigned char decbuf[LIN16KHZ_TRANSFER_SIZE];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _smp_g722_inst {
    struct _smp_g722_enc enc;
    struct _smp_g722_dec dec;
} gSmp_g722Inst[PCMROUTE_SUPPORT_G722_64];

unsigned gSmp_g722Inst_idx;

static Word16 quanth (Word16 eh, Word16 deth);
static Word16 invqal (Word16 il, Word16 detl);
static Word16 invqbl (Word16 ilr, Word16 detl, Word16 mode);
static Word16 logsch ( Word16 ih, Word16 nbh);
static Word16 logscl (Word16 il, Word16 nbl);

/* Local pseudo-functions */
#define parrec( a, b)  add( a, b )
#define recons( a, b)  add( a, b )
#define subtra( a, b)  sub( a, b )
#define predic( a, b)  add( a, b )

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *g722_newinst(void) {
    if(gSmp_g722Inst_idx >= PCMROUTE_SUPPORT_G722_64) {
        return NULL;
    }
    return &gSmp_g722Inst[gSmp_g722Inst_idx++];
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int g722_allocsize(void) {
    return sizeof(struct _smp_g722_inst); 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void g722_freeallinst(void) {
    gSmp_g722Inst_idx = 0;
}
/* ************** Table ILA used by scalel and scaleh ******************** */
static Word16 ila[353] =
  {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 4, 4, 4, 4, 4,
    4, 4, 4, 5, 5, 5, 5, 5,
    5, 5, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 8, 8,
    8, 8, 8, 9, 9, 9, 9, 10,
    10, 10, 10, 11, 11, 11, 11, 12,
    12, 12, 13, 13, 13, 13, 14, 14,
    15, 15, 15, 16, 16, 16, 17, 17,
    18, 18, 18, 19, 19, 20, 20, 21,
    21, 22, 22, 23, 23, 24, 24, 25,
    25, 26, 27, 27, 28, 28, 29, 30,
    31, 31, 32, 33, 33, 34, 35, 36,
    37, 37, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 49, 50, 51,
    52, 54, 55, 56, 57, 58, 60, 61,
    63, 64, 65, 67, 68, 70, 71, 73,
    75, 76, 78, 80, 82, 83, 85, 87,
    89, 91, 93, 95, 97, 99, 102, 104,
    106, 109, 111, 113, 116, 118, 121, 124,
    127, 129, 132, 135, 138, 141, 144, 147,
    151, 154, 157, 161, 165, 168, 172, 176,
    180, 184, 188, 192, 196, 200, 205, 209,
    214, 219, 223, 228, 233, 238, 244, 249,
    255, 260, 266, 272, 278, 284, 290, 296,
    303, 310, 316, 323, 331, 338, 345, 353,
    361, 369, 377, 385, 393, 402, 411, 420,
    429, 439, 448, 458, 468, 478, 489, 500,
    511, 522, 533, 545, 557, 569, 582, 594,
    607, 621, 634, 648, 663, 677, 692, 707,
    723, 739, 755, 771, 788, 806, 823, 841,
    860, 879, 898, 918, 938, 958, 979, 1001,
    1023, 1045, 1068, 1092, 1115, 1140, 1165, 1190,
    1216, 1243, 1270, 1298, 1327, 1356, 1386, 1416,
    1447, 1479, 1511, 1544, 1578, 1613, 1648, 1684,
    1721, 1759, 1797, 1837, 1877, 1918, 1960, 2003,
    2047, 2092, 2138, 2185, 2232, 2281, 2331, 2382,
    2434, 2488, 2542, 2598, 2655, 2713, 2773, 2833,
    2895, 2959, 3024, 3090, 3157, 3227, 3297, 3370,
    3443, 3519, 3596, 3675, 3755, 3837, 3921, 4007,
    4095};
/* ************************* End of Table ILA **************************** */
static inline Word16 scalel (Word16 nbpl) {
    Word16          wd1, wd2;

    wd1 = (nbpl >> 6) & 511;
    wd2 = wd1 + 64;
    if(wd2 > (Word16)(sizeof(ila) / sizeof(Word16)) - 1) {
        wd2 = sizeof(ila) / sizeof(Word16) - 1;
    }
    return ((ila[wd2] + 1) << 2);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 scaleh (Word16 nbph) {
    Word16          wd;

    wd = (nbph >> 6) & 511;
    if(wd > (Word16)(sizeof(ila) / sizeof(Word16)) - 1) {
        wd = sizeof(ila) / sizeof(Word16) - 1;
    }
    return ((ila[wd] + 1) << 2);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 invqah( Word16 ih, Word16 deth) {
    static Word16   ih2[4] = {2, 1, 2, 1};
    static Word16   sih[4] = {-1, -1, 0, 0};
    static Word16   oq2[3] = {0, 202, 926};
    Word16          wd1, wd2;

    wd1 = shl (oq2[ih2[ih]], 3);
    wd2 = (sih[ih] == 0) ? wd1 : negate (wd1);

    return mult (wd2, deth);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 limit(Word16 rl) {
    Word16          yl;
    yl = (rl > 16383) ? 16383 : ((rl < -16384) ? -16384 : rl);
    return (yl);
}
/*--------------------------------------------------------------------------------*\
    Function Name : lsbcod                                                  
                                                                            
    Purpose :                                                               
                                                                            
     Encode lower subband of incomung speech/music.                         
                                                                            
    Inputs :                                                                
      xh - Low sub-band portion of the input sample                         
      s  - pointer to state variable (read/write)                           
                                                                            
    Return Value :                                                          
     Encoded sample as a 16-bit word                                        
\*--------------------------------------------------------------------------------*/
#define AL   s->al
#define BL   s->bl
#define DETL s->detl
#define DLT  s->dlt
#define NBL  s->nbl
#define PLT  s->plt
#define RLT  s->rlt
#define SL   s->sl
#define SPL  s->spl
#define SZL  s->szl
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lsbres(struct _smp_g722_inst *s) {
    DETL = 32;
    SL = SPL = SZL = NBL = 0;
    AL[1] = AL[2] = 0;
    BL[1] = BL[2] = BL[3] = BL[4] = BL[5] = BL[6] = 0;
    DLT[0] = DLT[1] = DLT[2] = DLT[3] = DLT[4] = DLT[5] = DLT[6] = 0;
    PLT[0] = PLT[1] = PLT[2] = 0;
    RLT[0] = RLT[1] = RLT[2] = 0;
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
Word16 g722_lsbcod(Word16 xl, void *_s) {
    struct _smp_g722_enc *s = &((struct _smp_g722_inst *)_s)->enc;
    Word16 el, nbpl, il;

    el = subtra (xl, SL);			// difference lower band value and its predictor
    il = g722_quantl (el, DETL);		// 60-level adaptive quantizer
    DLT[0] = invqal (il, DETL);	
    nbpl = logscl (il, NBL);
    NBL = nbpl;
    DETL = scalel (nbpl);
    PLT[0] = parrec (DLT[0], SZL);
    RLT[0] = recons (SL, DLT[0]);
    g722_upzero (DLT, BL);
    g722_uppol2 (AL, PLT);
    g722_uppol1 (AL, PLT);
    SZL = g722_filtez (DLT, BL);
    SPL = g722_filtep (RLT, AL);
    SL = predic (SPL, SZL);
    /* Return encoded sample */
    return (il);
}
#undef AL
#undef BL
#undef DETL
#undef DLT
#undef NBL
#undef PLT
#undef RLT
#undef SL
#undef SPL
#undef SZL

/*--------------------------------------------------------------------------------*\
    Function Name : hsbcod                                                  
                                                                            
    Purpose :                                                               
                                                                            
     Encode upper sub-band of incoming speech or music.                     
                                                                            
    Inputs :                                                                
      xh - High sub-band portion of the input sample                        
      rs - reset flag (read-only)                                           
      s  - pointer to state variable (read/write)                           
                                                                            
    Return Value :                                                          
     ADPCM code for the high-band portion of the input sample as a          
     16-bit word.                                                           
\*--------------------------------------------------------------------------------*/
#define AH   s->ah
#define BH   s->bh
#define DETH s->deth
#define DH  s->dh 
#define NBH  s->nbh
#define PH  s->ph 
#define RH  s->rh 
#define SH   s->sh
#define SPH  s->sph 
#define SZH  s->szh

#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void hsbres(struct _smp_g722_inst *s) {
    DETH = 8;
    SH = SPH = SZH = NBH = 0;
    AH[1] = AH[2] = 0;
    BH[1] = BH[2] = BH[3] = BH[4] = BH[5] = BH[6] = 0;
    DH[0] = DH[1] = DH[2] = DH[3] = DH[4] = DH[5] = DH[6] = 0;
    PH[0] = PH[1] = PH[2] = 0;
    RH[0] = RH[1] = RH[2] = 0;
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
Word16 g722_hsbcod(Word16 xh,  void *_s) {
    struct _smp_g722_enc *s = &((struct _smp_g722_inst *)_s)->enc;
    Word16 eh, nbph, ih;

    eh = subtra (xh, SH);
    ih = quanth (eh, DETH);
    DH[0] = invqah (ih, DETH);
    nbph = logsch (ih, NBH);
    NBH = nbph;
    DETH = scaleh (nbph);
    PH[0] = parrec (DH[0], SZH);
    RH[0] = recons (SH, DH[0]);
    g722_upzero (DH, BH);
    g722_uppol2 (AH, PH);
    g722_uppol1 (AH, PH);
    SZH = g722_filtez (DH, BH);
    SPH = g722_filtep (RH, AH);
    SH = predic (SPH, SZH);
    return (ih);
}
#undef AH
#undef BH
#undef DETH
#undef DH
#undef NBH
#undef PH
#undef RH
#undef SH
#undef SPH
#undef SZH
/*--------------------------------------------------------------------------------*\
    Function Name : lsbdec                                                  
                                                                            
    Purpose :                                                               
                                                                            
     Decode lower subband of incomung speech/music.                         
                                                                            
    Inputs :                                                                
      ilr - ADPCM encoding of the low sub-band                              
      mode - G.722 operation mode                                           
      rs  - reset flag (read-only)                                          
      s   - pointer to state variable (read/write)                          
                                                                            
    Return Value :                                                          
     Decoded low-band portion of the recovered sample as a 16-bit word      
\*--------------------------------------------------------------------------------*/
#define AL   s->al
#define BL   s->bl
#define DETL s->detl
#define DLT  s->dlt
#define NBL  s->nbl
#define PLT  s->plt
#define RLT  s->rlt
#define SL   s->sl
#define SPL  s->spl
#define SZL  s->szl
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 lsbdec(Word16 ilr, Word16 mode, struct _smp_g722_dec *s){
    Word16          dl, rl, nbpl, yl;

    dl = invqbl (ilr, DETL, mode);
    rl = recons (SL, dl);
    yl = limit (rl);
    DLT[0] = invqal (ilr, DETL);
    nbpl = logscl (ilr, NBL);
    NBL = nbpl;
    DETL = scalel (nbpl);
    PLT[0] = parrec (DLT[0], SZL);
    RLT[0] = recons (SL, DLT[0]);
    g722_upzero (DLT, BL);
    g722_uppol2 (AL, PLT);
    g722_uppol1 (AL, PLT);
    SZL = g722_filtez (DLT, BL);
    SPL = g722_filtep (RLT, AL);
    SL = predic (SPL, SZL);
    return (yl);
}
#undef AL
#undef BL
#undef DETL
#undef DLT
#undef NBL
#undef PLT
#undef RLT
#undef SL
#undef SPL
#undef SZL
/*--------------------------------------------------------------------------------*\
    Function Name : hsbdec                                                  
                                                                            
    Purpose :                                                               
                                                                            
     Decode lower subband of incomung speech/music.                         
                                                                            
    Inputs :                                                                
      ih  - ADPCM encoding of the high sub-band                             
      rs  - reset flag (read-only)                                          
      s   - pointer to state variable (read/write)                          
                                                                            
    Return Value :                                                          
     Decoded high-band portion of the recovered sample as a 16-bit word     
\*--------------------------------------------------------------------------------*/
#define AH   s->ah
#define BH   s->bh
#define DETH s->deth
#define DH  s->dh 
#define NBH  s->nbh
#define PH  s->ph 
#define RH  s->rh 
#define SH   s->sh
#define SPH  s->sph 
#define SZH  s->szh
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void hsbdec_reset(struct _smp_g722_inst *s) {
    DETH = 8;
    SH = SPH = SZH = NBH = 0;
    AH[1] = AH[2] = 0;
    BH[1] = BH[2] = BH[3] = BH[4] = BH[5] = BH[6] = 0;
    DH[0] = DH[1] = DH[2] = DH[3] = DH[4] = DH[5] = DH[6] = 0;
    PH[0] = PH[1] = PH[2] = 0;
    RH[0] = RH[1] = RH[2] = 0;
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 hsbdec(Word16 ih, struct _smp_g722_dec *s) {
    Word16 nbph, yh;

    DH[0] = invqah (ih, DETH);
    nbph = logsch (ih, NBH);
    NBH = nbph;
    DETH = scaleh (nbph);
    PH[0] = parrec (DH[0], SZH);
    RH[0] = recons (SH, DH[0]);
    g722_upzero (DH, BH);
    g722_uppol2 (AH, PH);
    g722_uppol1 (AH, PH);
    SZH = g722_filtez (DH, BH);
    SPH = g722_filtep (RH, AH);
    SH = predic (SPH, SZH);
    yh = limit (RH[0]);
    return (yh);
}
#undef AH
#undef BH
#undef DETH
#undef DH
#undef NBH
#undef PH
#undef RH
#undef SH
#undef SPH
#undef SZH

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static Word16 quanth (Word16 eh, Word16 deth) {
    static Word16   misih[2][3] =
    {
    {0, 1, 0},
    {0, 3, 2}
    };
    static Word16   q2 = 564;
    Word16          sih, mih, wd;

    sih = shr (eh, 15);
    wd = (sih == 0) ? eh : sub (MAX_16, (eh & MAX_16));
    if (wd >= mult (shl (q2, 3), deth)) {
        mih = 2;
    } else {
        mih = 1;
    }
    return (misih[++sih][mih]);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static Word16 invqal (Word16 il, Word16 detl) {
    /* inverse quantizer 4 bits for encoder or decoder */
    static Word16   ril4[16] =
    {0, 7, 6, 5, 4, 3, 2, 1, 7, 6, 5, 4, 3, 2, 1, 0};
    static Word16   risil[16] =
    {0, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0};
    static Word16   oq4[8] =
    {0, 150, 323, 530, 786, 1121, 1612, 2557};

    /* Local variables */
    Word16          ril, wd1, wd2;


    ril = shr (il, 2);
    wd1 = shl (oq4[ril4[ril]], 3);
    wd2 = (risil[ril] == 0) ? wd1 : negate (wd1);

    return (mult (detl, wd2));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static Word16 invqbl (Word16 ilr, Word16 detl, Word16 mode) {

  /* Inverse quantizer 4, 5, and 6 bit tables for the decoder */
  static Word16   ril4[16] = {0, 7, 6, 5, 4, 3, 2, 1, 7, 6, 5, 4, 3, 2, 1, 0};
  static Word16   risi4[16] = {0, -1, -1, -1, -1, -1, -1, -1, 
                               0, 0, 0, 0, 0, 0, 0, 0};
  static Word16   oq4[8] = {0, 150, 323, 530, 786, 1121, 1612, 2557};
  static Word16   ril5[32] = {
    1, 1, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2,
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 1};

  static Word16   risi5[32] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1};

  static Word16   oq5[16] = {
    0, 35, 110, 190, 276, 370, 473, 587,
    714, 858, 1023, 1219, 1458, 1765, 2195, 2919};

  static Word16   ril6[64] = {
    1, 1, 1, 1, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20,
    19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3,
    30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20,
    19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 2, 1};

  static Word16   risi6[64] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1};

  static Word16   oq6[31] = {
    0, 17, 54, 91, 130, 170, 211, 254, 300, 347, 396, 447, 501,
    558, 618, 682, 750, 822, 899, 982, 1072, 1170, 1279, 1399,
    1535, 1689, 1873, 2088, 2376, 2738, 3101};

  /* Local variables */
  Word16          ril, wd1, wd2;

  switch (mode)
  {
  case 0:
  case 1:
      /*--- 64  ---*/
    ril = ilr;
    wd1 = shl (oq6[ril6[ril]], 3);
    wd2 = (risi6[ril] == 0) ? add (0, wd1) : sub (0, wd1);
    break;

  case 2:
    /*--- 56 ---*/
    ril = shr (ilr, 1);
    wd1 = shl (oq5[ril5[ril]], 3);
    wd2 = (risi5[ril] == 0) ? add (0, wd1) : sub (0, wd1);
    break;

  case 3:
    /*--- 48 ---*/
    ril = shr (ilr, 2);
    wd1 = shl (oq4[ril4[ril]], 3);
    wd2 = (risi4[ril] == 0) ? add (0, wd1) : sub (0, wd1);
    break;

  default:
    /* default to mode 3 */
    ril = shr (ilr, 2);
    wd1 = shl (oq4[ril4[ril]], 3);
    wd2 = (risi4[ril] == 0) ? add (0, wd1) : sub (0, wd1);
    break;
  }

  return (mult (detl, wd2));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static Word16 logsch ( Word16 ih, Word16 nbh) {
    static Word16   ih2[4] = {2, 1, 2, 1};
    static Word16   wh[3] = {0, -214, 798};
    Word16          wd, nbph;

    wd = mult (nbh, 32512);
    nbph = add (wd, wh[ih2[ih]]);
    nbph = (nbph < 0) ? 0 : ((nbph > 22528) ? 22528 : nbph);
    return (nbph);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static Word16 logscl (Word16 il, Word16 nbl){
    static Word16   ril4[16] = {0, 7, 6, 5, 4, 3, 2, 1, 7, 6, 5, 4, 3, 2, 1, 0};
    static Word16   wl[8] = {-60, -30, 58, 172, 334, 538, 1198, 3042};
    Word16          ril, wd, nbpl, il4;

    ril = shr (il, 2);
    wd = mult (nbl, 32512);
    il4 = ril4[ril];
    nbpl = add (wd, wl[il4]);
    nbpl = (nbpl < 0) ? 0 : ((nbpl > 18432) ? 18432 : nbpl);
    return (nbpl);
}
/*--------------------------------------------------------------------------------*\
    Function Name : qmf_tx                                                  
                                                                            
    Purpose :                                                               
                                                                            
     G722 QMF analysis (encoder) filter. Uses coefficients in array         
     coef_qmf[] defined above.                                              
                                                                            
    Inputs :                                                                
     xin0 - first sample for the QMF filter (read-only)                     
     xin1 - secon sample for the QMF filter (read-only)                     
     xl   - lower band portion of samples xin0 and xin1 (write-only)        
     xh   - higher band portion of samples xin0 and xin1 (write-only)       
     s    - pointer to state variable structure (read/write)                
                                                                            
    Return Value :                                                          
     None.                                                                  
\*--------------------------------------------------------------------------------*/
#define delayx s->qmf_tx_delayx
void g722_qmf_tx(Word16 xin0, Word16 xin1, Word16 *xl, Word16 *xh, void *_s){
    struct _smp_g722_enc *s = &((struct _smp_g722_inst *)_s)->enc;
    /* Local variables */
    Word32          accuma, accumb;
    Word32          comp_low, comp_high;

    /* Saving past samples in delay line */
#if defined(G722_NO_ITU) 
    delayx[1] = xin1;
    delayx[0] = xin0;
#else 
	/* CATI-eigenschaft beachten nur 14 Bit + Vorzeichen, daher -5 statt -4 */
    delayx[1] = xin1>>1;
    delayx[0] = xin0>>1;
#endif

    /* QMF filtering */
    g722_qmf_filter(&accuma, &accumb, delayx);

    comp_low = L_add (accuma, accumb);
    comp_low = L_add (comp_low, comp_low);
    comp_high = L_add (accuma, (-accumb));
    comp_high = L_add (comp_high, comp_high);
    *xl = limit ((Word16) L_shr (comp_low, (Word16) 16));
    *xh = limit ((Word16) L_shr (comp_high, (Word16) 16));
}
#undef delayx
/*--------------------------------------------------------------------------------*\
    Function Name : qmf_rx                                                  
                                                                            
     G722 QMF synthesis (decoder) filter. Uses coefficients in array        
     coef_qmf[] defined above.                                              
                                                                            
    Inputs :                                                                
     xout0 - first sample out of the QMF filter (write-only)                
     xout1 - secon sample out of the QMF filter (write-only)                
     rl    - lower band portion of a sample (read-only)                     
     rh    - higher band portion of a sample (read-only)                    
     s     - pointer to state variable structure (read/write)               
                                                                            
    Return Value :                                                          
     None.                                                                  
\*--------------------------------------------------------------------------------*/
#define delayx s->qmf_rx_delayx
static void qmf_rx( Word16 rl, Word16 rh, Word16 *xout1, Word16 *xout2, struct _smp_g722_dec *s){
    /* definition of the local variables */
    Word32          accuma, accumb;
    Word32          comp_low, comp_high;
    Word16          xd, xs;

    /* calcul de xs et xd … partir de rl et rh */
    xd = sub (rl, rh);
    xs = add (rl, rh);

    /* ecriture dans la ligne a retard */
    delayx[1] = xs;
    delayx[0] = xd;

    /* filtrage qmf_rx */
    g722_qmf_filter(&accuma, &accumb, delayx);

#if defined(G722_NO_ITU) 
    comp_low = L_add (accuma, accuma);
    comp_low = L_add (comp_low, comp_low);
    comp_low = L_add (comp_low, comp_low);
    comp_low = L_add (comp_low, comp_low);

    comp_high = L_add (accumb, accumb);
    comp_high = L_add (comp_high, comp_high);
    comp_high = L_add (comp_high, comp_high);
    comp_high = L_add (comp_high, comp_high);
#else 
	/* einfacher weg für Saturierung und CATI-eigenschaft beachten nur 14 Bit + Vorzeichen, daher 5 statt 4 */
    comp_low  = L_shl (accuma, (Word16) 5);
    comp_high = L_shl (accumb, (Word16) 5);
#endif
    /* calcul de xout1 et xout2 */
    *xout1 = (Word16) L_shr (comp_low, (Word16) 16);
    *xout2 = (Word16) L_shr (comp_high, (Word16) 16);
}

/*--- #define DECTFILTER_KALIB ---*/

#if defined(DECTFILTER_KALIB)
struct _calib {
    unsigned int calset, calsmpcnt, calmax, last;
} gcalib[PCMROUTE_SUPPORT_G722_64];

#define TIME_DIFF(act, last) (act - last)
/*--------------------------------------------------------------------------------*\
 * Verzoegerung ermitteln: gesetzter gpio zu ruhe-frame ermitteln
 * ruhe-frame: 10 msec Mute - Routine wird nur bei HD funktionieren
\*--------------------------------------------------------------------------------*/
void calibrate_gpio(void *s, unsigned char in1, unsigned char in2) {
    unsigned int FrameFailed = c55xdectframe_gpioread();
    unsigned int idx = (struct _smp_g722_inst *)s - &gSmp_g722Inst[0] - 4;
    struct _calib *calib = &gcalib[idx];
    {
        static unsigned int old;
        if(TIME_DIFF(jiffies, old) > 5 * HZ) {
            printk("[%s][%d] %x %x -gpio %x\n", __func__, idx, in1, in2, FrameFailed);
            old = jiffies;
        }
    }
    if(((1 << idx) & FrameFailed) == (1 << idx)) {
        if((calib->calset == 0) && (calib->last > 500)) {
            printk("[%d]last=%d FrameFailed %x\n", idx, calib->last, FrameFailed);
            calib->calset = 0x1;
        }
    }
    calib->last++;
    if(calib->calset) {
        if((in1 == (unsigned char)0xFE) && (in2 == (unsigned char)0xFE)) {
            calib->calsmpcnt++;
            if(calib->calsmpcnt >= 40 -2 ) {
                /*--- ca. 10 msec Ruhe detektiert ---*/
                printk("[%d]delay: %d smp (%d msec) last Mute %d msec\n", idx, calib->calset, calib->calset /4, calib->last /4);
                calib->calset    = 0;
                calib->calsmpcnt = 0;
                calib->last      = 0;
                return;
            }
        } else {
            if(calib->calsmpcnt > calib->calmax) {
                calib->calmax = calib->calsmpcnt;
                printk("[%d]delay %d calmax=%d\n", idx, calib->calset, calib->calmax);
            }
            calib->calsmpcnt = 0;
        }
        calib->calset++;
        /*--- printk(" %x %x", in1, in2); ---*/
        if(calib->calset > 80 * 50) {
            printk("[%s][%d] no detection %x %x -gpio %x\n", __func__, idx, in1, in2, FrameFailed);
            calib->calset = 0;
            calib->calmax = 0;
        }
    }
}
#endif/*--- #if defined(DECTFILTER_KALIB) ---*/
/*--------------------------------------------------------------------------------*\
 * len: Laenge des Inputbuffers
 * Achtung! kein echter G722-Bytestrom (jedes zweite 16-Bit Wort doppelt!)
\*--------------------------------------------------------------------------------*/
signed short *g722_decode_lin16(unsigned char *src, unsigned short inlen, void *_s, void *_dectfilter
#if !defined(PCMROUTE_SUPPORT_DECTFILTER)
        __attribute__((unused))
#endif/*--- #if !defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
        ){
    struct _smp_g722_dec *s = &((struct _smp_g722_inst *)_s)->dec;
    /* Decoder variables */
    Word16          il, ih;
    Word16          rl, rh;
    signed short *send;
    unsigned char local_src[2];
    signed short *dst = (signed short *)s->decbuf;

    if(s->prepared) {
        /*--- wenn der Buffer schon vorbereitet wurde ! ---*/
        return dst;
    }
    assert(inlen == LIN_TRANSFER_SIZE);
    s->prepared = 1;
    send = dst + inlen;
    while(dst < send) {
		local_src[0] = src[0 ^ G722_ENDIAN_OFFSET];
		local_src[1] = src[1 ^ G722_ENDIAN_OFFSET];
#if defined(DECTFILTER_KALIB) 
        calibrate_gpio(_s, local_src[0], local_src[1]);
#endif/*--- #if defined(DECTFILTER_KALIB)  ---*/
		if (s->nullcount >= PCMROUTE_FILTER_G722_MAX_NULL_BYTES) {
    		if (((unsigned short *)local_src)[0] != 0) {
    			s->nullcount = 0;
			} else {
				local_src[0] = local_src[1] = (unsigned char)0xFE;
            }
		} else {
    		if (((unsigned short *)local_src)[0] == 0) s->nullcount++;
        }
        /* Separate the input G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
          il = (local_src[0]) & 0x003F;	/* 6 bits of low SB */
          ih = ((local_src[0]) >> 6) & 0x0003;/* 2 bits of high SB */
         /* Call the upper and lower band ADPCM decoders */
          rl = lsbdec (il, 0 /* 64 */, s);
          rh = hsbdec (ih, s);
          /* Calculation of output samples from QMF filter */
          qmf_rx(rl, rh, dst, dst+1, s);
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
        if(_dectfilter)dectfilter_modify_two_samples(_dectfilter, dst);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
        /* Separate the input G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
          il = (local_src[1]) & 0x003F;	/* 6 bits of low SB */
          ih = ((local_src[1]) >> 6) & 0x0003;/* 2 bits of high SB */
         /* Call the upper and lower band ADPCM decoders */
          rl = lsbdec (il, 0 /* 64 */, s);
          rh = hsbdec (ih, s);
          /* Calculation of output samples from QMF filter */
          qmf_rx(rl, rh, dst+2, dst+3, s);
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
        if(_dectfilter)dectfilter_modify_two_samples(_dectfilter, dst+2);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
          src +=4;  /*--- naechsten 16 Bit ueberspringen ---*/
          dst +=4;
    }
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    if(_dectfilter)dectfilter_epilog(_dectfilter, (short *)s->decbuf);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    return (signed short *)s->decbuf;
}

/*--------------------------------------------------------------------------------*\
 * prepared-Flag ruecksetzen
\*--------------------------------------------------------------------------------*/
void g722_freeprepared(void) {
    short i;
    for( i = 0; i < PCMROUTE_SUPPORT_G722_64; i++) {
        gSmp_g722Inst[i].dec.prepared = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * len: Laenge des Inputbuffers
 * Achtung! kein echter G722-Bytestrom die Bytes sind vom FPGA linear "aufgeblaeht" 
\*--------------------------------------------------------------------------------*/
signed short *i722_decode_lin16(short *src, unsigned short inlen, void *_s){
    struct _smp_g722_dec *s = &((struct _smp_g722_inst *)_s)->dec;
    /* Decoder variables */
    Word16          il, ih;
    Word16          rl, rh;
    signed short *end;
    signed short *dst = (signed short *)s->decbuf;
    assert(inlen == LIN_TRANSFER_SIZE);
    if(s->prepared) {
        /*--- wenn der Buffer schon vorbereitet wurde ! ---*/
        return dst;
    }
    s->prepared = 1;
    end = dst + inlen;
    while(dst < end) {
        short lin_smp   = *src++;
        unsigned char pcm_smp;
		if (s->nullcount >= PCMROUTE_FILTER_G722_MAX_NULL_BYTES) {
    		if (lin_smp != -5504) {
    			s->nullcount = 0;
				pcm_smp =  pcm4ALaw(lin_smp);
			} else {
				pcm_smp = (unsigned char)0xFE;
            }
		} else {
    		if (lin_smp == -5504) s->nullcount++;
			pcm_smp =  pcm4ALaw(lin_smp);
        }
        /* Separate the input G722 codeword: bits 0 to 5 are the lower-band
         * portion of the encoding, and bits 6 and 7 are the upper-band
         * portion of the encoding */
          il = (pcm_smp) & 0x003F;	/* 6 bits of low SB */
          ih = ((pcm_smp) >> 6) & 0x0003;/* 2 bits of high SB */
         /* Call the upper and lower band ADPCM decoders */
          rl = lsbdec (il, 0 /* 64 */, s);
          rh = hsbdec (ih, s);
          /* Calculation of output samples from QMF filter */
          qmf_rx(rl, rh, dst, dst+1, s);
          dst +=2;
    }
    return (signed short *)s->decbuf;
}
#undef delayx
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void g722_decoderinit(void *_s) {
    /*--- struct _smp_g722_dec *s = &((struct _smp_g722_inst *)_s)->dec; ---*/
    /*--- memset(s, 0, sizeof(struct _smp_g722_dec)); ---*/
    /*--- s->init_qmf_rx = 10;      ---*//*--- ? msec Ruhe ---*/
    _s = _s;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void g722_encoderinit(void *_s) {
    /*--- struct _smp_g722_enc *s = &((struct _smp_g722_inst *)_s)->enc; ---*/
    /*--- memset(s, 0, sizeof(struct _smp_g722_enc)); ---*/
    /*--- s->init_qmf_tx = 1;      ---*//*---  hier auch Ruhe ?---*/
    _s = _s;
}
#if defined(TESTG722)
#include <time.h>
/*--- #include <sys/time.h> ---*/

/*--------------------------------------------------------------------------------*\
 * ret: Zeit in usec
\*--------------------------------------------------------------------------------*/
long long timer_start(void) {
#if !defined(WIN32)
    struct timespec tv;
    long long ta;
    clock_gettime(CLOCK_MONOTONIC, &tv);  
    ta = ((long long)tv.tv_sec * (long long)(1000 * 1000)) + (long long)tv.tv_nsec / 1000;
    /*--- printf("##a %lu sec %lu nsec: %lld\n", tv.tv_sec, tv.tv_nsec, ta); ---*/
    return ta;
#else/*--- #if !defined(WIN32) ---*/
    return 0;
#endif/*--- #else ---*//*--- #if !defined(WIN32) ---*/
}
/*--------------------------------------------------------------------------------*\
 * ret: Differenz in nsec
\*--------------------------------------------------------------------------------*/
long long timer_end(long long ta) {
#if !defined(WIN32)
    struct timespec tv;
    long long te, tdiff;
    clock_gettime(CLOCK_MONOTONIC, &tv);  
    te = ((long long)tv.tv_sec * (long long)(1000 * 1000)) + (long long)tv.tv_nsec / 1000;
    tdiff = te - ta;
    /*--- printf("##e %lu sec %lu nsec %lld = %lld usec\n", tv.tv_sec, tv.tv_nsec, te, tdiff); ---*/
    return tdiff;
#else/*--- #if !defined(WIN32) ---*/
    return 0;
#endif/*--- #else ---*//*--- #if !defined(WIN32) ---*/
}
/*--------------------------------------------------------------------------------*\
gcc -Wall pcmroute_g722.c pcmroute_smpconv.c -O2 -DTESTG722 -DMAINTEST -lrt -o g722
Ur8: 
../../../../../../archiv/tmp-0-gcc_x86_64/bin/mipsel-linux-uclibc-gcc -O2 -Wall pcmroute_g722.c pcmroute_smpconv.c -DTESTG722 -DMAINTEST -o g722host
Ikanos:
../../../../../../archiv/tmp-0-gcc_x86_64/bin/mipsbe-linux-uclibc-gcc -O2 -Wall pcmroute_g722.c pcmroute_smpconv.c -DTESTG722 -DMAINTEST -o g722host
AR9: 
../../../../../../archiv/tmp-0-gcc_x86_64/usr/bin/mips-linux-gcc -O2 -Wall pcmroute_g722.c pcmroute_smpconv.c -mdsp -march=mips32r2 -DTESTG722 -DMAINTEST -o g722host
ARM:
../../../../../../archiv/tmp-0-gcc_x86_64/usr/bin/armeb-linux-gcc -O2 -Wall pcmroute_g722.c pcmroute_smpconv.c  -D__armv6_dsp -DTESTG722 -DMAINTEST -o g722host
\*--------------------------------------------------------------------------------*/
#define MESSURE_COUNT       1000000
int main(int argc, char *argv[]) {
    long long tta, tte;
    unsigned long decoder_failed = 0;
    unsigned long encoder_failed = 0;
    struct _smp_g722_inst s;
    char *p = argv[1];
    FILE *fr = NULL, *fw = NULL;
    unsigned mode = 0, i = 0, measure = 0;
    tta = timer_start();

    if((argc >= 2) && (p[0] == '-') && (p[1] != 0)) {
        mode  = p[1];
        measure = p[2];
        if((argc == 4) && (mode == 'e' || mode == 'E' || mode == 'd' || mode == 'D' || mode == 't')) {
            fr = fopen(argv[2], "rb");
            if(fr)fw = fopen(argv[3], "wb");
        }
    }
    if(measure) {
        short lin_smp2, lin_smp1;
        signed short xl, il;
        signed short xh, ih;
        Word16 rl, rh;
        unsigned int src;
        short dst[2] = {0, 0};

        tta = timer_start();
        if((mode == 'e') || (mode == 'E')) {
            for(i = 0; i < MESSURE_COUNT; i++) {
                /* Calculation of the synthesis QMF samples */
                lin_smp1 = i, lin_smp2 = i;
                g722_qmf_tx(lin_smp1, lin_smp2, &xl, &xh, &s);

                /* Call the upper and lower band ADPCM encoders */
                il = g722_lsbcod(xl, &s);
                ih = g722_hsbcod(xh, &s);
            }
        } else {
            for(i = 0; i < MESSURE_COUNT; i++) {
                src = i;
                il = (src) & 0x003F;	/* 6 bits of low SB */
                ih = ((src) >> 6) & 0x0003;/* 2 bits of high SB */
                /* Call the upper and lower band ADPCM decoders */
                rl = lsbdec (il, 0 /* 64 */, &s.dec);
                rh = hsbdec (ih, &s.dec);
                /* Calculation of output samples from QMF filter */
                qmf_rx(rl, rh, dst, dst+1, &s.dec);
            }
        }
        tte = timer_end(tta);
#if !defined(WIN32)
        printf("%d bytes %s: (%c) %llu usec %ld nsec/sample\n", i, (mode == 'e') ? "encodemeasure" : "decodemeasure" , mode, tte, (long)((tte * 1000) / ((i *2) | 1)));
#else/*--- #if !defined(WIN32) ---*/
        printf("%d bytes %s: (%c)\n", i, (mode == 'e') ? "encodemeasure" : "decodemeasure" , mode);
#endif/*--- #else ---*//*--- #if !defined(WIN32) ---*/
        return 0;
    }
    if(!(fr && fw)){
        printf("use g722 -e[1]/-E/-d[1]/-D infile outfile (%p/%p)\n", fr, fw);
        return 1;
    }
    memset(&s, 0, sizeof(s));
    tta = timer_start();
    if((mode == 'e') || (mode == 'E')) {
        /*--- Encoder ---*/
        for(;;) {
            short lin_smp2, lin_smp1, len;
            unsigned char src[4];
            signed short xl, il;
            signed short xh, ih;
            unsigned char erg = 0;

            len = fread(&src[0], 1, 4, fr);
            lin_smp2 =  src[0] | ((unsigned short)(src[1]) << 8);
            lin_smp1 =  src[2] | ((unsigned short)(src[3]) << 8);
            if(len == 0) {
                break;
            }
            /* Calculation of the synthesis QMF samples */
            g722_qmf_tx(lin_smp1, lin_smp2, &xl, &xh, &s);

            /* Call the upper and lower band ADPCM encoders */
            il = g722_lsbcod(xl, &s);
            ih = g722_hsbcod(xh, &s);
            /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
             * portion of the encoding, and bits 6 and 7 are the upper-band
             * portion of the encoding */
            erg = (unsigned char)((ih << 6) + il);
            fputc(erg, fw);
            /*--- printf("lin_smp %d %d - %02x %02x %02x %02x -> %x\n", lin_smp1, lin_smp2, src[0], src[1], src[2], src[3], erg); ---*/
            i++;
        }
    } else if(mode == 'd' || (mode == 'D')) {
        /* Decoder variables */
        Word16 il, ih;
        Word16 rl, rh;
        unsigned int src, ignore_word = 0;
        short dst[2] = {0, 0};
        unsigned char outdst[4];
        while((src = fgetc(fr)) != EOF) {
            /* Separate the input G722 codeword: bits 0 to 5 are the lower-band
             * portion of the encoding, and bits 6 and 7 are the upper-band
             * portion of the encoding */
              ignore_word++;
              if(mode == 'D') {
                  if(ignore_word > 2) {
                      if(ignore_word >= 4) {
                          ignore_word = 0;
                      }
                      continue;
                  }
              }
              il = (src) & 0x003F;	/* 6 bits of low SB */
              ih = ((src) >> 6) & 0x0003;/* 2 bits of high SB */
             /* Call the upper and lower band ADPCM decoders */
              rl = lsbdec (il, 0 /* 64 */, &s.dec);
              rh = hsbdec (ih, &s.dec);
              /* Calculation of output samples from QMF filter */
              qmf_rx(rl, rh, dst, dst+1, &s.dec);
              /*--- printf("lin_smp %d %d <- %x\n", dst[0], dst[1],  src); ---*/
              outdst[0] = (unsigned char)dst[0], outdst[1] = (unsigned char)(dst[0] >> 8);
              outdst[2] = (unsigned char)dst[1], outdst[3] = (unsigned char)(dst[1] >> 8);
              /*--- printf("%02x: %d(%02x %02x) %d(%02x %02x)\n", src, dst[0], outdst[0], outdst[1], dst[1], outdst[2], outdst[3]); ---*/
              fwrite(outdst, 1, sizeof(outdst), fw);
              i++;
        }
    } else if(mode == 't') {
        FILE *fte = NULL, *ftd = NULL;
        fte = fopen("ref.g722", "rb");
        ftd = fopen("ref.pcm", "rb");
        for(;;) {
            short lin_smp2, lin_smp1, len;
            unsigned char src[4];
            signed short xl, il;
            signed short xh, ih;
            Word16 rl, rh;
            short dst[2] = {0, 0};
            unsigned char outdst[4];
            unsigned char erg = 0;

            /*--------------------------------------------------------------------------------*\
             * Encoder 
            \*--------------------------------------------------------------------------------*/
            len = fread(&src[0], 1, 4, fr);
            lin_smp2 =  src[0] | ((unsigned short)(src[1]) << 8);
            lin_smp1 =  src[2] | ((unsigned short)(src[3]) << 8);
            if(len == 0) {
                break;
            }
            /*--- printf("lin_smp %d %d - %02x %02x %02x %02x - %x\n", lin_smp1, lin_smp2, src[0], src[1], src[2], src[3], G722_ENDIAN_OFFSET); ---*/
            /* Calculation of the synthesis QMF samples */
            g722_qmf_tx(lin_smp1, lin_smp2, &xl, &xh, &s);

            /* Call the upper and lower band ADPCM encoders */
            il = g722_lsbcod(xl, &s);
            ih = g722_hsbcod(xh, &s);
            /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
             * portion of the encoding, and bits 6 and 7 are the upper-band
             * portion of the encoding */
            erg = (unsigned char)((ih << 6) + il);
            /*--- printf("lin_smp %d %d - %02x %02x %02x %02x -> %x\n", lin_smp1, lin_smp2, src[0], src[1], src[2], src[3], erg); ---*/
            if(fte) {
                unsigned int mref = fgetc(fte);
                if(mref != EOF) {
                    if((unsigned char)mref != erg) {
                        encoder_failed++;
                        /*--- printf("[%d] %02x != %02x\n", i, mref, erg); ---*/
                    }
                } else {
                    printf("Referenz-Datei ref.g722 zu kurz\n");
                    fte = NULL;
                }
            }
            /*--------------------------------------------------------------------------------*\
             * Decoder
            \*--------------------------------------------------------------------------------*/
            il = (erg) & 0x003F;	/* 6 bits of low SB */
            ih = ((erg) >> 6) & 0x0003;/* 2 bits of high SB */
            /* Call the upper and lower band ADPCM decoders */
            rl = lsbdec (il, 0 /* 64 */, &s.dec);
            rh = hsbdec (ih, &s.dec);
            /* Calculation of output samples from QMF filter */
            qmf_rx(rl, rh, dst, dst+1, &s.dec);
            /*--- printf("lin_smp %d %d <- %x\n", dst[0], dst[1],  erg); ---*/
            if(ftd) {
                unsigned char ref[2];
                signed short lsref[2];
                unsigned int diff;
                len = fread(&ref[0], 1, 4, ftd);
                if(len == 4) {
                    lsref[0] =  ref[0] | ((unsigned short)(ref[1]) << 8);
                    lsref[1] =  ref[2] | ((unsigned short)(ref[3]) << 8);
                    if((diff = L_abs(lsref[0] - dst[0])) > 500){
                        decoder_failed++;
                        printf("%d: %d %d diff %d\n", i , lsref[0], dst[0], diff);
                    }
                    if((diff = L_abs(lsref[1] - dst[1])) > 500){
                        decoder_failed++;
                        printf("%d: %d %d diff %d\n", i , lsref[1], dst[1], diff);
                    }
                } else {
                    printf("Referenz-Datei ref.pcm zu kurz\n");
                    ftd = NULL;
                }
            }
            outdst[0] = (unsigned char)dst[0], outdst[1] = (unsigned char)(dst[0] >> 8);
            outdst[2] = (unsigned char)dst[1], outdst[3] = (unsigned char)(dst[1] >> 8);
            /*--- printf("%02x: %d(%02x %02x) %d(%02x %02x)\n", erg, dst[0], outdst[0], outdst[1], dst[1], outdst[2], outdst[3]); ---*/
            fwrite(outdst, 1, sizeof(outdst), fw);
            i++;
        }
        if(ftd) {
            if(decoder_failed) {
                printf("Fehler Decoder-Referenz: %lu/%d\n", decoder_failed, i);
            } else {
                printf("[%d]Decoder-Referenz: identisch\n", i);
            }
        }
        if(fte) {
            if(encoder_failed) {
                printf("Encoder-Referenz-Vergleich: %lu/%d\n", encoder_failed, i);
            } else {
                printf("[%d]Encoder-Referenz: identisch\n", i);
            }
        }
    }
    tte = timer_end(tta);
    fclose(fr);
    fclose(fw);
    if(mode == 'E') mode = 'e';
#if !defined(WIN32)
    printf("%d bytes %s: %llu usec %ld nsec/sample\n", i, mode =='e' ? "encoded" : "decoded", tte, (long)((tte * 1000) / ((i *2) | 1)));
#else/*--- #if !defined(WIN32) ---*/
    printf("%d bytes %s\n", i, mode =='e' ? "encoded" : "decoded");
#endif/*--- #else ---*//*--- #if !defined(WIN32) ---*/
    return 0;
}
#endif/*--- #if defined(TESTG722) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
