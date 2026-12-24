#ifndef __basopg722_h__
#define __basopg722_h__
#include "basop.h"

/*--------------------------------------------------------------------------------*\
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
\*--------------------------------------------------------------------------------*/

/*--- #define G722_MAXTEST ---*/
#if defined(G722_MAXTEST)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void max_mincheck(char *file, unsigned line, short val) {
    static short max_val = 0, min_val = 0;
    static unsigned long smp;
    if(val > max_val) {
        max_val = val;
        printf("[%u]%s:%d:maxval = %d\n", smp, file, line, max_val);
    } else if(val < min_val) {
        min_val = val;
        printf("[%u]%s:%d:minval = %d\n", smp, file, line, min_val);
    }
    smp++;
}
#endif/*--- #if defined(G722_MAXTEST) ---*/

/*--------------------------------------------------------------------------------*\
 * 7 Params
 * die Ueberlaeufe sind bewusst einkalkuliert !
 * bei Verwendung von madd etc. (Saturierung erst am Schluss) gibt es fieses Nebengeraeusche
\*--------------------------------------------------------------------------------*/
static inline Word16 g722_filtez(Word16 dlt[], Word16 bl[]) {
#if defined(G722_UNOPTIMIZED_REFERENCE)
    Word16          i;
    Word16          szl, wd[7];
    for (i = 6, szl = 0; i > 0; i--) {
        /*--- sat(sat(2 * dlt[i]) * bli[i]), szl = sat(szl, dlt[i])  ---*/
        wd[i] = add (dlt[i], dlt[i]);
        wd[i] = mult (wd[i], bl[i]);
        szl = add (szl, wd[i]);
        /*--- printf("szl = %d (%d * 2  * %d) >> 15 wd=%d(%x)\n", szl, dlt[i], bl[i], wd[i], wd[i]);  ---*/
    }
#elif 0 && defined(__mips_dsp)
#error leider wegen Mul-Rundung unbrauchbar!
    Word32 wd, i;
    Word16 szl;
    Word32 Dlt, Bl, Ml;

    for(i = 6, szl = 0; i > 0; i-=2) {
        Dlt = (unsigned short)dlt[i] | ((__int32)(unsigned short)dlt[i-1] << 16);
        wd = (Word32)__builtin_mips_addq_s_ph((v2q15)Dlt, (v2q15)Dlt);
        Bl = (unsigned short)bl[i] | ((__int32)(unsigned short)bl[i-1] << 16);
        Ml = (Word32)__builtin_mips_mulq_rs_ph((v2q15)wd, (v2q15)Bl);
        szl = add(szl, Ml);
        szl = add(szl, (Ml>>16));
    }
#elif defined(BASOP_MIPS_OPTIMIZE) && !defined(__mips_dsp)
    register __int16 szl, i;
    register __int32 acc;
    for(i = 6, szl = 0; i > 0; i--) {
        acc = dlt[i] + dlt[i];
        if(acc < 0) {
            acc = (acc <= MIN_16) ? -bl[i] :  (acc * bl[i]) >> 15;
        } else {
           acc = acc >= MAX_16  ? (bl[i] - 1) : (acc * bl[i]) >> 15;
        }    
        szl = add(szl, acc);
        /*--- printf("szl = %d (%d * %d) >> 14, acc %d\n", szl, dlt[i], bl[i], acc);  ---*/
    }
#else
    Word16          i;
    Word16          szl;
    for (i = 6, szl = 0; i > 0; i--) {
        /*--- 2 * dlt[i] * bli[i], szl += dlt[i]  ---*/
        szl = mac (szl, add(dlt[i], dlt[i]), bl[i]);
        /*--- printf("szl = %d (%d * 2  * %d) >> 15 wd=%d\n", szl, dlt[i], bl[i], wd[i]);  ---*/
    }
#endif
#if defined(G722_MAXTEST)
    {
    int i;
    for(i = 0; i < 7; i++) max_mincheck(__FILE__, __LINE__, dlt[i]);
    for(i = 0; i < 7; i++) max_mincheck(__FILE__, __LINE__, bl[i]);
    }
#endif/*--- #if defined(MAXTEST) ---*/
    return (szl);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void g722_upzero (Word16 dlt [], Word16 bl []) {
#if defined(G722_UNOPTIMIZED_REFERENCE)
    Word16          sg0, sgi, wd1, wd2, wd3;
    Word16          i;

    /* shift of the dlt line signal and update of bl */
    wd1 = (dlt[0] == 0) ? 0 : 128;
    sg0 = shr (dlt[0], 15);

    for (i = 6; i > 0; i--) {
        sgi = shr (dlt[i], 15);
        wd2 = (sg0 == sgi) ? add (0, wd1) : sub (0, wd1);
        wd3 = mult (bl[i], 32640);
/*--- printf("dlt[0] %d sg0 %d sgi %d wd2 %x wd3 %x bl[%d]=%x\n", dlt[0], sg0, sgi, wd2, wd3, i, bl[i]);  ---*/
        bl[i] = add (wd2, wd3);
        dlt[i] = dlt[i - 1];
    }
#elif 0 && defined(__mips_dsp)
#error leider wegen Mul-Rundung unbrauchbar!
    register Word16  sg0, sgi, i;
    register Word32 Wd, Bl, Ml, Coeff= 32640 | (32640 << 16);
    static Word32 tablelo[8] = { 128, (-128) & 0xFFFF, (-128 & 0xFFFF), 128, 0, 0, 0, 0 };
    static Word32 tablehi[8] = { 128 << 16, -128 << 16, -128 << 16, 128 << 16, 0, 0, 0, 0 };
    /* shift of the dlt line signal and update of bl */
    if(likely(dlt[0] > 0)) {
        sg0 = 0x0;
    } else if(likely(dlt[0] < 0)){
        sg0 = 0x2;
    } else {
        sg0 = 0x4;
    }
    for (i = 6; i > 0; i -= 2) {
        sgi = dlt[i] < 0 ?  0x1 : 0x0;
        Wd = tablelo[sg0 | sgi];

/*--- printf("---->%d/%d sg0|sgi %x wd1 %x\n", dlt[0], dlt[i], sg0 | sgi, Wd);  ---*/
        sgi = dlt[i-1] < 0 ?  0x1 : 0x0;
        Wd |= (unsigned __int32)tablehi[sg0 | sgi];
/*--- printf(" %d/%d sg0|sgi %x Wd %x\n", dlt[0], dlt[i-1], sg0 | sgi, Wd);  ---*/

        Bl = (unsigned short)bl[i] | ((__int32)(unsigned short)bl[i-1] << 16);
        Ml = (Word32)__builtin_mips_mulq_rs_ph((v2q15)Bl, (v2q15)Coeff);
/*--- printf("Bl %x Ml %x\n", Bl, Ml);  ---*/
        Bl = (Word32)__builtin_mips_addq_s_ph((v2q15)Ml, (v2q15)Wd);
/*--- printf("Bl %x Wd %x\n", Bl, Wd);  ---*/
        bl[i]   = Bl, bl[i-1] = Bl >> 16;
        dlt[i] = dlt[i - 1];
    }
#else /*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    register Word16  sg0, sgi, wd1, wd2;
    /* shift of the dlt line signal and update of bl */
    if(likely(dlt[0] > 0)) {
        wd1 = 128, sg0 = 0;
    } else if(likely(dlt[0] < 0)){
        wd1 = 128, sg0 = 1;
    } else {
        wd1 = 0, sg0 = 0;
    }
#define BLI_SET(a) sgi    = (dlt[(a)] < 0) ? 1 : 0; \
                   wd2    = (sg0 == sgi) ? wd1 : -wd1; \
                   bl[a]  = mac(wd2, bl[a], 32640); \
                   dlt[a] = dlt[a - 1]
    {
    Word16          i;
    for (i = 6; i > 0; i--) {
        BLI_SET(i);
    }
    }
#endif/*--- #else  ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
}
/*--------------------------------------------------------------------------------*\
 * hier scheinen die Ueberlaeufe bewusst einkalkuliert zu sein!
 * bei Verwendung von madd etc. (Saturierung erst am Schluss) gibt es ein fieses fiepsen
\*--------------------------------------------------------------------------------*/
static inline Word16 g722_filtep (Word16 rlt[], Word16 al[]) {
#if defined(G722_UNOPTIMIZED_REFERENCE)
    Word16          wd1, wd2, spl;
    /* shift of rlt */
    rlt[2] = rlt[1];
    rlt[1] = rlt[0];		
    /*--- 2 * rlt[1] * al[1] + 2 * rlt[2] * al[2] ---*/
    wd1 = add (rlt[1], rlt[1]);
    wd1 = mult (al[1], wd1);
    wd2 = add (rlt[2], rlt[2]);
    wd2 = mult (al[2], wd2);
    spl = add (wd1, wd2);
    /*--- printf("Rlt=%x/%x, Al=%x/%x, wd=%x/%x, Ml=%x, spl=%d\n", rlt[1], rlt[2], al[1], al[2], wd1, wd2, spl); ---*/
#elif 0 && defined(__mips_dsp)
#error leider wegen Mul-Rundung unbrauchbar!
    Word16 spl;
    Word32 wd, Rlt, Al, Ml;

    /* shift of rlt */
    rlt[2] = rlt[1];
    rlt[1] = rlt[0];		

    Rlt = (unsigned short)rlt[1] | ((__int32)(unsigned short)rlt[2] << 16);
    wd = (Word32)__builtin_mips_addq_s_ph((v2q15)Rlt, (v2q15)Rlt);
    Al = (unsigned short)al[1] | ((__int32)(unsigned short)al[2] << 16);
    Ml = (Word32)__builtin_mips_mulq_rs_ph((v2q15)wd, (v2q15)Al);
    spl = add(Ml, Ml>>16);
    /*--- printf("Rlt=%08x, Al=%08x, wd=%08x, Ml=%08x, spl=%d\n", Rlt, wd, Al, Ml, spl); ---*/
#elif defined(BASOP_MIPS_OPTIMIZE) & !defined(__mips_dsp)
    Word16 spl;
    Word32 wd1, wd2;
    /* shift of rlt */
    rlt[2] = rlt[1];		
    rlt[1] = rlt[0];		
    wd1 = rlt[1] + rlt[1];
    if(wd1 < 0) {
        wd1 = (wd1 <= MIN_16) ? -al[1] :  (wd1 * al[1]) >> 15;
    } else {
       wd1 = wd1 >= MAX_16  ? (al[1] - 1) : (wd1 * al[1]) >> 15;
    }
    wd2 = rlt[2] + rlt[2];
    if(wd2 < 0) {
        wd2 = (wd2 <= MIN_16) ? -al[2] :  (wd2 * al[2]) >> 15;
    } else {
       wd2 = wd2 >= MAX_16  ? (al[2] - 1) : (wd2 * al[2]) >> 15;
    }
    spl = add(wd1, wd2);
#else
    Word16          wd1, wd2, spl;
    /* shift of rlt */
    rlt[2] = rlt[1];		
    rlt[1] = rlt[0];		
    wd1 = add(rlt[1], rlt[1]);
    wd1 = mult(al[1], wd1);
    wd2 = add (rlt[2], rlt[2]);
    spl = mac (wd1, al[2], wd2);
#endif/*--- #else ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    return (spl);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void g722_uppol1 (Word16 al[], Word16 plt[]) {
#if defined(G722_UNOPTIMIZED_REFERENCE)
    Word16 sg0, sg1, wd1, wd2, wd3, apl1;

    sg0 = shr (plt[0], 15);
    sg1 = shr (plt[1], 15);
    wd1 = (sg0 == sg1) ? 192 : -192;
    wd2 = mult (al[1], 32640);
    apl1 = add (wd1, wd2);
    wd3 = sub (15360, al[2]);
    apl1 = (apl1 > wd3) ? wd3 : ((apl1 < -wd3) ? negate (wd3) : apl1);

    /* Shift of the plt signals */
    plt[2] = plt[1];
    plt[1] = plt[0];

    al[1] = apl1;
#else /*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    register Word16 sg0, sg1, wd3, apl1;
    sg0 = shr (plt[0], 15);
    sg1 = shr (plt[1], 15);

    if(sg0 == sg1) {
        apl1 = mac(192, al[1], 32640);
    } else {
        apl1 = mac(-192, al[1], 32640);
    }
    wd3 = sub (15360, al[2]);
    apl1 = (apl1 > wd3) ? wd3 : ((apl1 < -wd3) ? negate (wd3) : apl1);

    /* Shift of the plt signals */
    plt[2] = plt[1];
    plt[1] = plt[0];

    al[1] = apl1;
#endif/*--- #else  ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void g722_uppol2(Word16 al[], Word16 plt[]) {
#if defined(G722_UNOPTIMIZED_REFERENCE)
    Word16          sg0, sg1, sg2, wd1, wd2, wd3, wd4, wd5, apl2;
#if defined(G722_MAXTEST)
    int i;
    for(i = 0; i < 3; i++) max_mincheck(__FILE__, __LINE__, al[i]);
    for(i = 0; i < 3; i++) max_mincheck(__FILE__, __LINE__, plt[i]);
#endif/*--- #if defined(MAXTEST) ---*/

    sg0 = shr (plt[0], 15);
    sg1 = shr (plt[1], 15);
    sg2 = shr (plt[2], 15);
    /*--- wd2 = 4 * al[1] ---*/
    wd1 = add (al[1], al[1]);
    wd1 = add (wd1, wd1);
    wd2 = (sg0 == sg1) ? sub (0, wd1) : add (0, wd1);
    wd2 = shr (wd2, 7);
    wd3 = (sg0 == sg2) ? 128 : -128;
    wd4 = add (wd2, wd3);
    wd5 = mult (al[2], 32512);
    apl2 = add (wd4, wd5);
    apl2 = (apl2 > 0) ? ((apl2 > 12288) ? 12288 : apl2) : 
                      ((apl2 < -12288) ? -12288 : apl2);
    al[2] = apl2;
#else /*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    Word16          sg0, sg1, sg2, wd2, wd3, wd4, apl2;

    sg0 = plt[0] & (0x1 << 15);
    sg1 = plt[1] & (0x1 << 15);

    if(sg0 == sg1) {
        wd2 = shl(-al[1], 2) >> 7;
    } else {
        wd2 = shl(al[1], 2) >> 7;
    }
    sg2 = plt[2] & (0x1 << 15);
    wd3 = (sg0 == sg2) ? 128 : -128;
    wd4 = add (wd2, wd3);
    apl2 = mac (wd4, al[2], 32512);
    apl2 = (apl2 > 0) ? ((apl2 > 12288) ? 12288 : apl2) : 
                      ((apl2 < -12288) ? -12288 : apl2);
    al[2] = apl2;
#endif/*--- #else  ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
}
/*--------------------------------------------------------------------------------*\
    Function Name : quantl                                                  
\*--------------------------------------------------------------------------------*/
static inline Word16 g722_quantl (Word16 el, Word16 detl) {
    /* table to read IL frorm SIL and MIL: misil(sil(0,1),mil(1,31)) */
    static Word16   misil[2][32] =
    {
    {0x0000, 0x003F, 0x003E, 0x001F, 0x001E, 0x001D, 0x001C, 0x001B,
     0x001A, 0x0019, 0x0018, 0x0017, 0x0016, 0x0015, 0x0014, 0x0013,
     0x0012, 0x0011, 0x0010, 0x000F, 0x000E, 0x000D, 0x000C, 0x000B,
     0x000A, 0x0009, 0x0008, 0x0007, 0x0006, 0x0005, 0x0004, 0x0000},
    {0x0000, 0x003D, 0x003C, 0x003B, 0x003A, 0x0039, 0x0038, 0x0037,
     0x0036, 0x0035, 0x0034, 0x0033, 0x0032, 0x0031, 0x0030, 0x002F,
     0x002E, 0x002D, 0x002C, 0x002B, 0x002A, 0x0029, 0x0028, 0x0027,
     0x0026, 0x0025, 0x0024, 0x0023, 0x0022, 0x0021, 0x0020, 0x0000}
    };

#if defined(G722_UNOPTIMIZED_REFERENCE)
    /* 6 levels quantizer level od decision */
    static Word16   q6[31] =
    {
    0, 35, 72, 110, 150, 190, 233, 276,
    323, 370, 422, 473, 530, 587, 650, 714,
    786, 858, 940, 1023, 1121, 1219, 1339, 1458,
    1612, 1765, 1980, 2195, 2557, 2919, 3200
    };
    Word16          sil, mil, wd, val;

    sil = shr (el, 15);
    wd = (sil == 0) ? el : sub (MAX_16, (el & MAX_16));

    mil = 0;
    val = mult (q6[mil] * 8, detl);
    while (val <= wd) {
        if (mil == 30) {
            break;
        } else {
          ++mil;
            val = mult (q6[mil] * 8, detl);
        }
    }
#else/*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    /* 6 levels quantizer level od decision */
    static Word16   q6[31] __attribute__((aligned(32))) =
    {
    0 * 8, 35 * 8, 72 * 8, 110 * 8, 150 * 8, 190 * 8, 233 * 8, 276 * 8,
    323 * 8, 370 * 8, 422 * 8, 473 * 8, 530 * 8, 587 * 8, 650 * 8, 714 * 8,
    786 * 8, 858 * 8, 940 * 8, 1023 * 8, 1121 * 8, 1219 * 8, 1339 * 8, 1458 * 8,
    1612 * 8, 1765 * 8, 1980 * 8, 2195 * 8, 2557 * 8, 2919 * 8, 3200 * 8
    };
    Word16 sil, mil;
    Word32 val, wd;

    sil = shr (el, 15);
    wd = (sil == 0) ? el : sub (MAX_16, (el & MAX_16));
    
    mil = sizeof(q6) / sizeof(q6[0]) / 2;
    val = (q6[mil] * (Word32) detl) >> 15;
    if(val >= wd) {
        mil = 0, val = 0;
    }
    while (val <= wd) {
        if (mil == 30) {
            break;
        } else {
          ++mil;
            val = (q6[mil] * (Word32) detl) >> 15;
        }
    }
#endif/*--- #else ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    return (misil[++sil][mil]);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void g722_qmf_filter(Word32 *paccuma, Word32 *paccumb, Word16 delayx[]) {
    /* **** Coefficients for both transmission and reception QMF **** */
    static Word16   coef_qmf[24] =
      {
        3 * 2, -11 * 2, -11 * 2, 53 * 2, 12 * 2, -156 * 2,
        32 * 2, 362 * 2, -210 * 2, -805 * 2, 951 * 2, 3876 * 2,
        3876 * 2, 951 * 2, -805 * 2, -210 * 2, 362 * 2, 32 * 2,
        -156 * 2, 12 * 2, 53 * 2, -11 * 2, -11 * 2, 3 * 2};
    /* ..................... End of table coef_qmf[] ..................... */
#if defined(G722_UNOPTIMIZED_REFERENCE) 
    unsigned int i, j;
    /* QMF filtering */
    register Word32 accuma = 0L;
    register Word32 accumb = 0L;

    for (i = 0, j = 0; i < 12; i++) {
        accuma = accuma + (Word32) coef_qmf[j] * delayx[j];
/*--- printf("### %d * %d = %d\n", coef_qmf[j], delayx[j], accuma); ---*/
        j++;
        accumb = accumb + (Word32) coef_qmf[j] * delayx[j];
        j++;
    }
    *paccuma = accuma;
    *paccumb = accumb;
#elif defined(BASOP_MIPS_OPTIMIZE)
#define G722_QMF_UNROLL
#if !defined(G722_QMF_UNROLL)
    unsigned int i;
#else
#define QMF_MADD(i) \
        rcoeff_qmf = (__int32)coef_qmf[i], rdelayx = (__int32)delayx[i]; \
        asm __volatile__ ("madd %0, %1" :: "r" (rcoeff_qmf), "r" (rdelayx) : "cc");
#endif
    unsigned int j;
    Word32 lo;
    register Word32 rcoeff_qmf, rdelayx;

    rcoeff_qmf = (__int32)coef_qmf[0], rdelayx = (__int32)delayx[0];
    asm __volatile__ ("mult %0, %1" :: "r" (rcoeff_qmf), "r" (rdelayx) : "cc");
#if !defined(G722_QMF_UNROLL)
    for (i = 2 ; i < 24; i +=2) {
        rcoeff_qmf = (__int32)coef_qmf[i], rdelayx = (__int32)delayx[i];
        asm __volatile__ ("madd %0, %1" :: "r" (rcoeff_qmf), "r" (rdelayx) : "cc");
    }
#else
    QMF_MADD(2); QMF_MADD(4); QMF_MADD(6); QMF_MADD(8); QMF_MADD(10); QMF_MADD(12);
    QMF_MADD(14); QMF_MADD(16); QMF_MADD(18); QMF_MADD(20); QMF_MADD(22);
#endif
    asm __volatile__ ("mflo %0" : "=r" (lo));
    *paccuma = lo;

    rcoeff_qmf = (__int32)coef_qmf[1], rdelayx = (__int32)delayx[1];
    asm __volatile__ ("mult %0, %1" :: "r" (rcoeff_qmf), "r" (rdelayx) : "cc");
#if !defined(G722_QMF_UNROLL)
    for (i = 3 ; i < 24; i +=2) {
        rcoeff_qmf = (__int32)coef_qmf[i], rdelayx = (__int32)delayx[i];
        asm __volatile__ ("madd %0, %1" :: "r" (rcoeff_qmf), "r" (rdelayx) : "cc");
    }
#else
    QMF_MADD(2+1); QMF_MADD(4+1); QMF_MADD(6+1); QMF_MADD(8+1); QMF_MADD(10+1); QMF_MADD(12+1);
    QMF_MADD(14+1); QMF_MADD(16+1); QMF_MADD(18+1); QMF_MADD(20+1); QMF_MADD(22+1);
#endif
    asm __volatile__ ("mflo %0" : "=r" (lo));
    *paccumb = lo;
#elif defined(__armv6_dsp)
    unsigned int i, j;
    register int accuma;
    register int accumb;
    register Word32 rcoeff_qmf, rdelayx;
    Word16 *pcoeff_qmf = &coef_qmf[0], *pdelayx = &delayx[0];
    rcoeff_qmf = *pcoeff_qmf++, rdelayx = *pdelayx++;
    asm __volatile__ ("mul %0, %1, %2\n\t" 
                                    :   "=r" (accuma)
                                    :   "r" (rcoeff_qmf), "r" (rdelayx) 
                                    : "cc");
    rcoeff_qmf = *pcoeff_qmf++, rdelayx = *pdelayx++;
    asm __volatile__ ("mul %0, %1, %2\n\t" 
                                    :   "=r" (accumb)
                                    :   "r" (rcoeff_qmf), "r" (rdelayx) 
                                    : "cc");
    for (i = 0; i < 11; i++) {
        rcoeff_qmf = *pcoeff_qmf++, rdelayx = *pdelayx++;
        asm __volatile__ ("mla %0, %1, %2, %3\n\t" 
                                    :
                                    :  "r" (accuma), "r" (rcoeff_qmf), "r" (rdelayx), "r" (accuma)
                                    : "cc");
        rcoeff_qmf = *pcoeff_qmf++, rdelayx = *pdelayx++;
        asm __volatile__ ("mla %0, %1, %2, %3\n\t" 
                                    :
                                    :  "r" (accumb), "r" (rcoeff_qmf), "r" (rdelayx), "r" (accumb)
                                    : "cc");
    }
    *paccuma = accuma;
    *paccumb = accumb;
#else
    unsigned int i, j;
    /* QMF filtering */
    register Word32 accuma = 0L;
    register Word32 accumb = 0L;
    Word16 *pcoeff_qmf = &coef_qmf[0], *pdelayx = &delayx[0];

    for (i = 0; i < 12; i++) {
        accuma = accuma + (Word32) *pcoeff_qmf++ * *pdelayx++;
        accumb = accumb + (Word32) *pcoeff_qmf++ * *pdelayx++;
    }
    *paccuma = accuma;
    *paccumb = accumb;
#endif/*--- #else ---*//*--- #if defined(G722_UNOPTIMIZED_REFERENCE) ---*/
    /* Descaling and shift of the delay line */
    for (j = 0; j < 22; j++) {
        delayx[23 - j] = delayx[21 - j];
    }
}
#endif/*--- #ifndef __basopg722_h__ ---*/
