/*
 * G.726 ADPCM audio codec
 * Copyright (c) 2004 Roman Shaposhnik
 *
 * This is a very straightforward rendition of the G.726
 * Section 4 "Computational Details".
 *
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */
#include <limits.h>
#include <stdio.h>
#include "g726.h"

#ifndef BASOP_MIPS_OPTIMIZE
static const Word8 log2_tab[256] = {
        0,0,1,1,2,2,2,2,3,3,3,3,3,3,3,3,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
        5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
        6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
        6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
};
#endif/*--- #ifndef BASOP_MIPS_OPTIMIZE ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int log2_16bit(unsigned short v) {
#ifdef BASOP_MIPS_OPTIMIZE
    return norm_s(v);
#else
    int n = 0;
    if (v & 0xff00) {
        v >>= 8;
        n += 8;
    }
    n += log2_tab[v];
    return n;
#endif/*--- #else ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Float11* i2f(int i, Float11* f) {
    f->sign = (i < 0);
    if (f->sign)
        i = -i;
    f->exp = log2_16bit(i) + !!i;
    f->mant = i ? (i<<6) >> f->exp : 1<<5;
    return f;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline Word16 fmult(Float11* f1, Float11* f2) {
        int res, exp;

        exp = f1->exp + f2->exp;
        res = (((f1->mant * f2->mant) + 0x30) >> 4);
        res = exp > 19 ? res << (exp - 19) : res >> (19 - exp);
/*--- printf("exp %d(%d,%d) res %d(%d, %d)\n", exp, f1->exp, f2->exp, res, f1->mant, f2->mant); ---*/
        return (f1->sign ^ f2->sign) ? -res : res;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int sature_def(int a, int amin, int amax) {
    if      (a < amin) return amin;
    else if (a > amax) return amax;
    else               return a;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int sgn(int value) {
    return (value < 0) ? -1 : 1;
}

#define G726_2BIT_SUPPORT
#define G726_3BIT_SUPPORT
#define G726_4BIT_SUPPORT
#define G726_5BIT_SUPPORT

#if defined(G726_2BIT_SUPPORT)
static const Word16 g726_quant_table2bit[]     = { 260, 2048 };
static const Word16 g726_iquant_table2bit[] = { 116, 365, 365, 116 };
static const Word16 g726_W_table2bit[]      = { -22, 439, 439, -22 };
static const Word8 g726_F_table2bit[]       = { 0, 7, 7, 0 };
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/

#if defined(G726_3BIT_SUPPORT)
static const Word16 g726_quant_table3bit[]     = {  7, 217, 330, 2048 };
static const Word16 g726_iquant_table3bit[] = { -2048, 135, 273, 373, 373, 273, 135, -2048};
static const Word16 g726_W_table3bit[]      = { -4,  30, 137, 582, 582, 137,  30, -4 };
static const Word8  g726_F_table3bit[]      = { 0, 1, 2, 7, 7, 2, 1, 0 };
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/

#if defined(G726_4BIT_SUPPORT)
static const Word16 g726_quant_table4bit[]  = { -125,  79, 177, 245, 299, 348, 399, 2048 };
static const Word16 g726_iquant_table4bit[] = { -2048, 4, 135, 213, 273, 323, 373, 425, 
                                                425, 373, 323, 273, 213, 135, 4, -2048 };
static const Word16 g726_W_table4bit[]      = { -12,  18,  41,  64, 112, 198, 355, 1122,
                                                1122, 355, 198, 112,  64,  41,  18, -12};
static const Word8 g726_F_table4bit[]       =  { 0, 0, 0, 1, 1, 1, 3, 7, 7, 3, 1, 1, 1, 0, 0, 0 };
#endif/*--- #if defined(G726_3BIT_SUPPORT) ---*/

#if defined(G726_5BIT_SUPPORT)
static const Word16 g726_quant_table5bit[]  = { -122, -16,  67, 138, 197, 249, 297, 338,
                                                 377, 412, 444, 474, 501, 527, 552, 2048 };
static const Word16 g726_iquant_table5bit[] =
                                             { -2048, -66,  28, 104, 169, 224, 274, 318,
                                                 358, 395, 429, 459, 488, 514, 539, 566,
                                                 566, 539, 514, 488, 459, 429, 395, 358,
                                                 318, 274, 224, 169, 104,  28, -66, -2048 };
static const Word16 g726_W_table5bit[] =
                                             {   14,  14,  24,  39,  40,  41,   58,  100,
                                                 141, 179, 219, 280, 358, 440,  529,  696,
                                                 696, 529, 440, 358, 280, 219,  179,  141,
                                                 100,  58,  41,  40,  39,  24,   14,   14 };
static const Word8 g726_F_table5bit[] =
                                            { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 3, 4, 5, 6, 6,
                                              6, 6, 5, 4, 3, 2, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
#endif/*--- #if defined(G726_5BIT_SUPPORT) ---*/

static const struct _g726_tables gG726_table[] = {
#if defined(G726_2BIT_SUPPORT)
            { g726_quant_table2bit, g726_iquant_table2bit, g726_W_table2bit, g726_F_table2bit },
#else
            { NULL, NULL, NULL, NULL},
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/
#if defined(G726_3BIT_SUPPORT)
            { g726_quant_table3bit, g726_iquant_table3bit, g726_W_table3bit, g726_F_table3bit },
#else
            { NULL, NULL, NULL, NULL},
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/
#if defined(G726_4BIT_SUPPORT)
            { g726_quant_table4bit, g726_iquant_table4bit, g726_W_table4bit, g726_F_table4bit },
#else
            { NULL, NULL, NULL, NULL},
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/
#if defined(G726_5BIT_SUPPORT)
            { g726_quant_table5bit, g726_iquant_table5bit, g726_W_table5bit, g726_F_table5bit },
#else
            { NULL, NULL, NULL, NULL},
#endif/*--- #if defined(G726_2BIT_SUPPORT) ---*/
};

/*--------------------------------------------------------------------------------*\
 * Para 4.2.2 page 18: Adaptive quantizer.
\*--------------------------------------------------------------------------------*/
static inline Word8 quant(struct _smp_g726_inst *pg726, int d) {
    int sign, exp, i, dln, mant;

    sign = i = 0;
    if (d < 0) {
        sign = 1;
        d = -d;
    }
    exp  = log2_16bit(d);
    mant = ((d << 7) >> exp) & 0x7F;
    dln  = ((exp << 7) + mant) - (pg726->y>>2);

    while((pg726->tables.quant[i] <= 2048) && ((int)pg726->tables.quant[i] < dln)) {
        ++i;
    }
    if (sign)
        i = ~i;
    if ((pg726->code_size != 2) && (i == 0)) /* I'm not sure this is a good idea */
        i = 0xff;

    return i;
}
/*--------------------------------------------------------------------------------*\
 * Para 4.2.3 page 22: Inverse adaptive quantizer.
\*--------------------------------------------------------------------------------*/
static inline Word16 inverse_quant(struct _smp_g726_inst *pg726, int i) {
    int dql, dex, dqt;

    dql = pg726->tables.iquant[i] + (pg726->y >> 2);
    dex = (dql>>7) & 0xf;        /* 4bit exponent */
    dqt = (1<<7) + (dql & 0x7f); /* log2 -> linear */
    return (dql < 0) ? 0 : ((dqt<<dex) >> 7);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
Word16 g726_decode(struct _smp_g726_inst *pg726, int value) {
    int dq, re_signal, pk0, fa1, i, tr, ylint, ylfrac, thr2, al, dq0;
    Float11 f;
    int I_sig= value >> (pg726->code_size - 1);

    dq = inverse_quant(pg726, value);

    /* Transition detect */
    ylint = (pg726->yl >> 15);
    ylfrac = (pg726->yl >> 10) & 0x1f;
    thr2 = (ylint > 9) ? 0x1f << 10 : (0x20 + ylfrac) << ylint;
    tr= (pg726->td == 1 && dq > ((3*thr2)>>2));

    if (I_sig)  /* get the sign */
        dq = -dq;
    re_signal = pg726->se + dq;

    /* Update second order predictor coefficient A2 and A1 */
    pk0 = (pg726->sez + dq) ? sgn(pg726->sez + dq) : 0;
    dq0 = dq ? sgn(dq) : 0;
    if (tr) {
        pg726->a[0] = 0;
        pg726->a[1] = 0;
        for (i=0; i<6; i++)
            pg726->b[i] = 0;
    } else {
        /* This is a bit crazy, but it really is +255 not +256 */
        fa1 = sature_def((-pg726->a[0]*pg726->pk[0]*pk0)>>5, -256, 255);

        pg726->a[1] += 128*pk0*pg726->pk[1] + fa1 - (pg726->a[1]>>7);
        pg726->a[1] = sature_def(pg726->a[1], -12288, 12288);
        pg726->a[0] += 64*3*pk0*pg726->pk[0] - (pg726->a[0] >> 8);
        pg726->a[0] = sature_def(pg726->a[0], -(15360 - pg726->a[1]), 15360 - pg726->a[1]);

        for (i=0; i<6; i++)
            pg726->b[i] += 128*dq0*sgn(-pg726->dq[i].sign) - (pg726->b[i]>>8);
    }

    /* Update Dq and Sr and Pk */
    pg726->pk[1] = pg726->pk[0];
    pg726->pk[0] = pk0 ? pk0 : 1;
    pg726->sr[1] = pg726->sr[0];
    i2f(re_signal, &pg726->sr[0]);
    for (i=5; i>0; i--)
        pg726->dq[i] = pg726->dq[i-1];
    i2f(dq, &pg726->dq[0]);
    pg726->dq[0].sign = I_sig; /* Isn't it crazy ?!?! */

    pg726->td = pg726->a[1] < -11776;

    /* Update Ap */
    pg726->dms += (pg726->tables.F[value]<<4) + ((- pg726->dms) >> 5);
    pg726->dml += (pg726->tables.F[value]<<4) + ((- pg726->dml) >> 7);
    if (tr)
        pg726->ap = 256;
    else {
        pg726->ap += (-pg726->ap) >> 4;
        if (pg726->y <= 1535 || pg726->td || L_abs((pg726->dms << 2) - pg726->dml) >= (pg726->dml >> 3))
            pg726->ap += 0x20;
    }

    /* Update Yu and Yl */
    pg726->yu = sature_def(pg726->y + pg726->tables.W[value] + ((-pg726->y)>>5), 544, 5120);
    pg726->yl += pg726->yu + ((-pg726->yl)>>6);

    /* Next iteration for Y */
    al = (pg726->ap >= 256) ? 1<<6 : pg726->ap >> 2;
    pg726->y = (pg726->yl + (pg726->yu - (pg726->yl>>6))*al) >> 6;

    /* Next iteration for SE and SEZ */
    pg726->se = 0;
    for (i=0; i<6; i++)
        pg726->se += fmult(i2f(pg726->b[i] >> 2, &f), &pg726->dq[i]);
    pg726->sez = pg726->se >> 1;
    for (i=0; i<2; i++)
        pg726->se += fmult(i2f(pg726->a[i] >> 2, &f), &pg726->sr[i]);
    pg726->se >>= 1;

    return sature(re_signal << 2);
}

#define DIM(a) sizeof(a) / sizeof(a[0])
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int g726_reset(struct _smp_g726_inst *pg726, int rate) {
    int i;
    unsigned int idx = rate - 2;

    pg726->code_size = rate;
    pg726->code_mask = ((1 << pg726->code_size) - 1);
    if((idx) >= DIM(gG726_table)) {
        return 1;
    }
    pg726->tables = gG726_table[idx];
    for (i=0; i<2; i++) {
        pg726->sr[i].mant = 1<<5;
        pg726->pk[i] = 1;
    }
    for (i=0; i<6; i++) {
        pg726->dq[i].mant = 1<<5;
    }
    pg726->yu = 544;
    pg726->yl = 34816;

    pg726->y = 544;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
Word16 g726_encode(struct _smp_g726_inst *pg726, Word16 sample) {
    Word8 qsmp;

    qsmp = quant(pg726, (sample / 4 - pg726->se) / 1) & pg726->code_mask;
    g726_decode(pg726, qsmp);
    return qsmp;
}
