/*------------------------------------------------------------------------*
 *                         C4T64FX.C									  *
 *------------------------------------------------------------------------*
 * Performs algebraic codebook search for higher modes	                  *
 *------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------*
 * Function  ACELP_4t64_fx()                                             *
 * ~~~~~~~~~~~~~~~~~~~~~~~~~                                             *
 * 20, 36, 44, 52, 64, 72, 88 bits algebraic codebook.                   *
 * 4 tracks x 16 positions per track = 64 samples.                       *
 *                                                                       *
 * 20 bits --> 4 pulses in a frame of 64 samples.                        *
 * 36 bits --> 8 pulses in a frame of 64 samples.                        *
 * 44 bits --> 10 pulses in a frame of 64 samples.                       *
 * 52 bits --> 12 pulses in a frame of 64 samples.                       *
 * 64 bits --> 16 pulses in a frame of 64 samples.                       *
 * 72 bits --> 18 pulses in a frame of 64 samples.                       *
 * 88 bits --> 24 pulses in a frame of 64 samples.                       *
 *                                                                       *
 * All pulses can have two (2) possible amplitudes: +1 or -1.            *
 * Each pulse can have sixteen (16) possible positions.                  *
 *-----------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"
#include "g722_2_math_op.h"
#include "g722_2_acelp.h"

#include "g722_2_cnst.h"

#include "g722_2_q_pulse.h"

static Word16 tipos[36] = {
    0, 1, 2, 3,                            /* starting point &ipos[0], 1st iter */
    1, 2, 3, 0,                            /* starting point &ipos[4], 2nd iter */
    2, 3, 0, 1,                            /* starting point &ipos[8], 3rd iter */
    3, 0, 1, 2,                            /* starting point &ipos[12], 4th iter */
    0, 1, 2, 3,
    1, 2, 3, 0,
    2, 3, 0, 1,
    3, 0, 1, 2,
    0, 1, 2, 3};                           /* end point for 24 pulses &ipos[35], 4th iter */

#define NB_PULSE_MAX  24

#define L_SUBFR_G7222   64
#define NB_TRACK  4
#define STEP      4
#define NB_POS    16
#define MSIZE     256
#define NB_MAX    8
#define NPMAXPT   ((NB_PULSE_MAX+NB_TRACK-1)/NB_TRACK)


/*-------------------------------------------------------------------*
 * Function  cor_h_vec()                                             *
 * ~~~~~~~~~~~~~~~~~~~~~                                             *
 * Compute correlations of h[] with vec[] for the specified track.   *
 *-------------------------------------------------------------------*/
static void cor_h_vec(
     const Word16 h[],                     /* (i) scaled impulse response                 */
     const Word16 vec[],                   /* (i) scaled vector (/8) to correlate with h[] */
     Word16 track,                         /* (i) track to use                            */
     const Word16 sign[],                  /* (i) sign vector                             */
     const Word16 * restrict rrixix,       /* (i) correlation of h[x] with h[x]      */
     Word16 cor[]                          /* (o) result of correlation (NB_POS elements) */
)
{
    int i;
    rrixix += track * NB_POS;
    for (i = 0; i < NB_POS; i++, track += STEP)
    {
        const Word16 *p1, *p2;
        int j;
        Word32 L_sum = 0;;
        p1 = h;
        p2 = &vec[track];
        for (j = track; j < L_SUBFR_G7222; j++)
            L_sum = L_add(L_sum, *p1++ * *p2++);

        cor[i] = add(mult(round(L_shl(L_sum, 2)), sign[track]), *rrixix++);
    }
}


/*-------------------------------------------------------------------*
 * Function  search_ixiy()                                           *
 * ~~~~~~~~~~~~~~~~~~~~~~~                                           *
 * Find the best positions of 2 pulses in a subframe.                *
 *-------------------------------------------------------------------*/

static void search_ixiy(
     Word16 nb_pos_ix,                     /* (i) nb of pos for pulse 1 (1..8)       */
     Word16 track_x,                       /* (i) track of pulse 1                   */
     Word16 track_y,                       /* (i) track of pulse 2                   */
     Word16 * ps,                          /* (i/o) correlation of all fixed pulses  */
     Word16 * alp,                         /* (i/o) energy of all fixed pulses       */
     int * ix,                             /* (o) position of pulse 1                */
     int * iy,                             /* (o) position of pulse 2                */
     Word16 dn[],                          /* (i) corr. between target and h[]       */
     Word16 dn2[],                         /* (i) vector of selected positions       */
     Word16 *restrict cor_x,               /* (i) corr. of pulse 1 with fixed pulses */
     Word16 *restrict cor_y,               /* (i) corr. of pulse 2 with fixed pulses */
     Word16 rrixiy[][MSIZE]                /* (i) corr. of pulse 1 with pulse 2   */
)
{
    int x;
    Word16 thres_ix, sqk, alpk;
    const Word16 *p2 = rrixiy[track_x];
    Word32 alp0;

    thres_ix = nb_pos_ix - NB_MAX;

    alp0 = (*alp << 16) + 0x8000L;

    sqk = -1;
    alpk = 1;

    for (x = track_x; x < L_SUBFR_G7222; x += STEP, cor_x++)
    {
        if (dn2[x] < thres_ix)
        {
            int y, pos;
            Word16 ps1 = *ps + dn[x];
            Word32 alp1 = L_add(alp0, *cor_x * 8192);

            pos = -1;
            for (y = track_y; y < L_SUBFR_G7222; y += STEP)
            {
                Word16 sq, ps2, alp_16;
                ps2 = ps1 + dn[y];
                alp_16 = extract_h(L_add(alp1, *cor_y++ * 8192 + *p2++ * 16384));

                sq = (ps2 * ps2) >> 15;
                if (alpk * sq > sqk * alp_16)
                {
                    sqk = sq;
                    alpk = alp_16;
                    pos = y;
                }
            }
            cor_y -= NB_POS;

            if (pos >= 0)
            {
                *ix = x;
                *iy = pos;
            }
        } else
        {
            p2 += NB_POS;
        }
    }

    *ps += dn[*ix] + dn[*iy];
    *alp = alpk;
}


void ACELP_4t64_fx(
     Word16 dn[],                          /* (i/o) <12b : correlation between target x[] and H[]      */
     const Word16 cn[],                          /* (i) <12b : residual after long term prediction         */
     const Word16 H[],                           /* (i) Q12: impulse response of weighted synthesis filter */
     Word16 code[],                        /* (o) Q9 : algebraic (fixed) codebook excitation         */
     Word16 y[],                           /* (o) Q9 : filtered fixed codebook excitation            */
     Word16 nbbits,                        /* (i) : 20, 36, 44, 52, 64, 72 or 88 bits                */
     Word16 ser_size,                      /* (i) : bit rate                                         */
     Word16 index_[]                       /* (o) : index (20): 5+5+5+5 = 20 bits.                   */
                                           /* (o) : index (36): 9+9+9+9 = 36 bits.                   */
                                           /* (o) : index (44): 13+9+13+9 = 44 bits.                 */
                                           /* (o) : index (52): 13+13+13+13 = 52 bits.               */
                                           /* (o) : index (64): 2+2+2+2+14+14+14+14 = 64 bits.       */
                                           /* (o) : index (72): 10+2+10+2+10+14+10+14 = 72 bits.     */
                                           /* (o) : index (88): 11+11+11+11+11+11+11+11 = 88 bits.   */
)
{
    int i, j, k, ix, iy, index, pos, pos1, pos2;
    Word16 st, track, nb_pulse, nbiter;
    Word16 psk, ps, alpk, alp, val, k_cn, k_dn, exp;
    Word16 *p0, *p1, *p2, *p3, *psign;
    Word16 *h, *h_inv, *ptr_h1, *ptr_hf, h_shift;
    Word32 s, cor, L_index;

    Word16 dn2[L_SUBFR_G7222], sign[L_SUBFR_G7222], vec[L_SUBFR_G7222];
    Word16 ind[NPMAXPT * NB_TRACK], codvec[NB_PULSE_MAX], nbpos[10];
    Word16 cor_x[NB_POS], cor_y[NB_POS], pos_max[NB_TRACK];
    Word16 h_buf[4 * L_SUBFR_G7222];
    Word16 rrixix[NB_TRACK][NB_POS], rrixiy[NB_TRACK][MSIZE];
    Word16 ipos[NB_PULSE_MAX];

    switch (nbbits)
    {
    case 20:                               /* 20 bits, 4 pulses, 4 tracks */
        nbiter = 4;                          /* 4x16x16=1024 loop */
        alp = 8192;                          /* alp = 2.0 (Q12) */
        nb_pulse = 4;
        nbpos[0] = 4;
        nbpos[1] = 8;
        break;
    case 36:                               /* 36 bits, 8 pulses, 4 tracks */
        nbiter = 4;                          /* 4x20x16=1280 loop */
        alp = 4096;                          /* alp = 1.0 (Q12) */
        nb_pulse = 8;
        nbpos[0] = 4;
        nbpos[1] = 8;
        nbpos[2] = 8;
        break;
    case 44:                               /* 44 bits, 10 pulses, 4 tracks */
        nbiter = 4;                          /* 4x26x16=1664 loop */
        alp = 4096;                          /* alp = 1.0 (Q12) */
        nb_pulse = 10;
        nbpos[0] = 4;
        nbpos[1] = 6;
        nbpos[2] = 8;
        nbpos[3] = 8;
        break;
    case 52:                               /* 52 bits, 12 pulses, 4 tracks */
        nbiter = 4;                          /* 4x26x16=1664 loop */
        alp = 4096;                          /* alp = 1.0 (Q12) */
        nb_pulse = 12;
        nbpos[0] = 4;
        nbpos[1] = 6;
        nbpos[2] = 8;
        nbpos[3] = 8;
        break;
    case 64:                               /* 64 bits, 16 pulses, 4 tracks */
        nbiter = 3;                          /* 3x36x16=1728 loop */
        alp = 3277;                          /* alp = 0.8 (Q12) */
        nb_pulse = 16;
        nbpos[0] = 4;
        nbpos[1] = 4;
        nbpos[2] = 6;
        nbpos[3] = 6;
        nbpos[4] = 8;
        nbpos[5] = 8;
        break;
    case 72:                               /* 72 bits, 18 pulses, 4 tracks */
        nbiter = 3;                          /* 3x35x16=1680 loop */
        alp = 3072;                          /* alp = 0.75 (Q12) */
        nb_pulse = 18;
        nbpos[0] = 2;
        nbpos[1] = 3;
        nbpos[2] = 4;
        nbpos[3] = 5;
        nbpos[4] = 6;
        nbpos[5] = 7;
        nbpos[6] = 8;
        break;
    case 88:                               /* 88 bits, 24 pulses, 4 tracks */

        if (sub(ser_size, 462) > 0)
            nbiter = 1;
        else
            nbiter = 2;                    /* 2x53x16=1696 loop */

        alp = 2048;                          /* alp = 0.5 (Q12) */
        nb_pulse = 24;
        nbpos[0] = 2;
        nbpos[1] = 2;
        nbpos[2] = 3;
        nbpos[3] = 4;
        nbpos[4] = 5;
        nbpos[5] = 6;
        nbpos[6] = 7;
        nbpos[7] = 8;
        nbpos[8] = 8;
        nbpos[9] = 8;
        break;
    default:
        nbiter = 0;
        alp = 0;
        nb_pulse = 0;
    }

    for (i = 0; i < nb_pulse; i++)
        codvec[i] = (Word16)i;

    /*----------------------------------------------------------------*
     * Find sign for each pulse position.                             *
     *----------------------------------------------------------------*/

    /* calculate energy for normalization of cn[] and dn[] */

    /* set k_cn = 32..32767 (ener_cn = 2^30..256-0) */
    s = Dot_product12(cn, cn, L_SUBFR_G7222, &exp);
    Isqrt_n(&s, &exp);
    k_cn = round(L_shl(s, exp + 5));    /* saturation can occur here */

    /* set k_dn = 32..512 (ener_dn = 2^30..2^22) */
    s = Dot_product12(dn, dn, L_SUBFR_G7222, &exp);
    Isqrt_n(&s, &exp);
    k_dn = (L_shl(s, exp + 5 + 3) + 0x8000) >> 16;    /* k_dn = 256..4096 */
    k_dn = (alp * k_dn + 0x00004000) >> 15; /* alp in Q12 */

    /* mix normalized cn[] and dn[] */
    for (i = 0; i < L_SUBFR_G7222; i++)
        dn2[i] = (k_cn * cn[i] + k_dn * dn[i]) >> 7;

    /* set sign according to dn2[] = k_cn*cn[] + k_dn*dn[]    */
    for (k = 0; k < NB_TRACK; k++)
    {
        i = k;
        do {
            val = dn[i];
            ps = dn2[i];

            if (ps >= 0)
            {
                sign[i] = 32767;             /* sign = +1 (Q12) */
                vec[i] = -32768;
            } else
            {
                sign[i] = -32768;            /* sign = -1 (Q12) */
                vec[i] = 32767;
                val = negate(val);
                ps = negate(ps);
            }
            dn[i] = val;                     /* modify dn[] according to the fixed sign */
            dn2[i] = ps;                     /* dn2[] = mix of dn[] and cn[]            */
            i += STEP;
        }while(i < L_SUBFR_G7222);
    }

    /*----------------------------------------------------------------*
     * Select NB_MAX position per track according to max of dn2[].    *
     *----------------------------------------------------------------*/

    pos = 0;
    for (i = 0; i < NB_TRACK; i++)
    {
        for (k = 0; k < NB_MAX; k++)
        {
            ps = -1;
            j = i;
            do {
                if (dn2[j] > ps)
                {
                    ps = dn2[j];
                    pos = j;
                }
                j += STEP;
            }while(j < L_SUBFR_G7222);

            dn2[pos] = k - NB_MAX;     /* dn2 < 0 when position is selected */
            if (k == 0)
            {
                pos_max[i] = pos;
            }
        }
    }

    /*--------------------------------------------------------------*
     * Scale h[] to avoid overflow and to get maximum of precision  *
     * on correlation.                                              *
     *                                                              *
     * Maximum of h[] (h[0]) is fixed to 2048 (MAX16 / 16).         *
     *  ==> This allow addition of 16 pulses without saturation.    *
     *                                                              *
     * Energy worst case (on resonant impulse response),            *
     * - energy of h[] is approximately MAX/16.                     *
     * - During search, the energy is divided by 8 to avoid         *
     *   overflow on "alp". (energy of h[] = MAX/128).              *
     *  ==> "alp" worst case detected is 22854 on sinusoidal wave.  *
     *--------------------------------------------------------------*/

    /* impulse response buffer for fast computation */

    h = h_buf;
    h_inv = h_buf + (2 * L_SUBFR_G7222);
    memset(h, 0, L_SUBFR_G7222 * sizeof h[0]);
    memset(h_inv, 0, L_SUBFR_G7222 * sizeof h_inv[0]);
    h += L_SUBFR_G7222;
    h_inv += L_SUBFR_G7222;

    /* scale h[] down (/2) when energy of h[] is high with many pulses used */
    h_shift = 0;
    if(nb_pulse >= 12) {
        Word32 L_tmp = 0;
        for (i = 0; i < L_SUBFR_G7222; i++)
            L_tmp = L_add(L_tmp, H[i] * H[i]);
        if((L_tmp >> 15) > 1024)
            h_shift = 1;
    }
    for (i = 0; i < L_SUBFR_G7222; i++)
    {
        h[i] = H[i] >> h_shift;
        h_inv[i] = negate(h[i]);
    }

    /*------------------------------------------------------------*
     * Compute rrixix[][] needed for the codebook search.         *
     * This algorithm compute impulse response energy of all      *
     * positions (16) in each track (4).       Total = 4x16 = 64. *
     *------------------------------------------------------------*/

    /* storage order --> i3i3, i2i2, i1i1, i0i0 */

    /* Init pointers to last position of rrixix[] */
    p0 = &rrixix[0][NB_POS - 1];

    ptr_h1 = h;
    cor = 0x8000;
    for (i = 0; i < NB_POS; i++)
    {
        cor = L_add(cor, (*ptr_h1 * *ptr_h1) << 1);   ++ptr_h1;
        p0[3*NB_POS] = extract_h(cor);
        cor = L_add(cor, (*ptr_h1 * *ptr_h1) << 1);   ++ptr_h1;
        p0[2*NB_POS] = extract_h(cor);
        cor = L_add(cor, (*ptr_h1 * *ptr_h1) << 1);   ++ptr_h1;
        p0[NB_POS] = extract_h(cor);
        cor = L_add(cor, (*ptr_h1 * *ptr_h1) << 1);   ++ptr_h1;
        p0[0] = extract_h(cor);
        --p0;
    }

    /*------------------------------------------------------------*
     * Compute rrixiy[][] needed for the codebook search.         *
     * This algorithm compute correlation between 2 pulses        *
     * (2 impulses responses) in 4 possible adjacents tracks.     *
     * (track 0-1, 1-2, 2-3 and 3-0).     Total = 4x16x16 = 1024. *
     *------------------------------------------------------------*/

    /* storage order --> i2i3, i1i2, i0i1, i3i0 */

    pos1 = MSIZE - 1;
    pos2 = MSIZE - 2;
    ptr_hf = h + 1;

    for (k = 0; k < NB_POS; k++)
    {
        Word32 cor1 = 0x8000;
        Word32 cor2 = 0x8000;
        Word16 *p0 = &rrixiy[2][pos1];
        Word16 *p1 = &rrixiy[2][pos2];
        const Word16 *ptr_h1 = h;
        const Word16 *ptr_h2 = ptr_hf;

        for (i = k + 1; i < NB_POS; i++)
        {
            cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[0]) << 1);
            cor2 = L_add(cor2, (*ptr_h1++ * ptr_h2[2]) << 1);
            p0[0] = extract_h(cor1);
            p1[MSIZE+1] = extract_h(cor2);

            cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[1]) << 1);
            cor2 = L_add(cor2, (*ptr_h1++ * ptr_h2[3]) << 1);
            p0[-MSIZE] = extract_h(cor1);
            p1[0] = extract_h(cor2);

            cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[2]) << 1);
            cor2 = L_add(cor2, (*ptr_h1++ * ptr_h2[4]) << 1);
            p0[-2*MSIZE] = extract_h(cor1);
            p1[-MSIZE] = extract_h(cor2);

            cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[3]) << 1);
            cor2 = L_add(cor2, (*ptr_h1++ * ptr_h2[5]) << 1);
            p0[MSIZE-NB_POS] = extract_h(cor1);
            p1[-2*MSIZE] = extract_h(cor2);

            p0 -= (NB_POS + 1);
            p1 -= (NB_POS + 1);
            ptr_h2 += 4;
        }
        cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[0]) << 1);
        cor2 = L_add(cor2, (*ptr_h1++ * ptr_h2[2+0]) << 1);
        p0[0] = extract_h(cor1);
        p1[MSIZE+1] = extract_h(cor2);

        cor1 = L_add(cor1, (*ptr_h1++ * ptr_h2[1]) << 1);
        p0[-MSIZE] = extract_h(cor1);
        cor1 = L_add(cor1, (*ptr_h1 * ptr_h2[2]) << 1);
        p0[-2*MSIZE] = extract_h(cor1);

        pos1 -= NB_POS;
        pos2--;
        ptr_hf += STEP;
    }

    /*------------------------------------------------------------*
     * Modification of rrixiy[][] to take signs into account.     *
     *------------------------------------------------------------*/

    p0 = &rrixiy[0][0];

    for (k = 0; k < NB_TRACK; k++)
    {
        i = k;
        do {
            psign = sign[i] < 0 ? vec : sign;
            j = (Word16) ((k + 1) % NB_TRACK);
            do {
                *p0 = mult(*p0, psign[j]);
				p0++;
                j += STEP;
            }while(j < L_SUBFR_G7222);
            i += STEP;
        }while(i < L_SUBFR_G7222);
    }

    /*-------------------------------------------------------------------*
     *                       Deep first search                           *
     *-------------------------------------------------------------------*/

    psk = -1;
    alpk = 1;

    for (k = 0; k < nbiter; k++)
    {
        memcpy(ipos, tipos + 4*k, nb_pulse * sizeof ipos[0]);

        if (nbbits == 20)
        {
            pos = 0;
            ps = 0;
            alp = 0;
            memset(vec, 0, sizeof vec);
        } else if (nbbits == 36  || nbbits == 44)
        {
            /* first stage: fix 2 pulses */
            pos = 2;

            ix = ind[0] = pos_max[ipos[0]];
            iy = ind[1] = pos_max[ipos[1]];
            ps = dn[ix] + dn[iy];
            i = ix >> 2;                /* ix / STEP */
            j = iy >> 2;                /* iy / STEP */
            s = (rrixix[ipos[0]][i] + rrixix[ipos[1]][j]) << 13;
            i = (i << 4) + j;         /* (ix/STEP)*NB_POS + (iy/STEP) */
            s += rrixiy[ipos[0]][i] << 14;
            alp = round(s);

            p0 = (sign[ix] < 0 ? h_inv : h) - ix;
            p1 = (sign[iy] < 0 ? h_inv : h) - iy;

            for (i = 0; i < L_SUBFR_G7222; i++)
                vec[i] = add(*p0++, *p1++);


            if (nbbits == 44)
            {
                ipos[8] = 0;
                ipos[9] = 1;
            }
        } else
        {
            Word32 L_tmp;
            /* first stage: fix 4 pulses */
            pos = 4;

            ix = ind[0] = pos_max[ipos[0]];
            iy = ind[1] = pos_max[ipos[1]];
            i = ind[2] = pos_max[ipos[2]];
            j = ind[3] = pos_max[ipos[3]];
            ps = add(add(add(dn[ix], dn[iy]), dn[i]), dn[j]);

            p0 = (sign[ix] < 0 ? h_inv : h) - ix;
            p1 = (sign[iy] < 0 ? h_inv : h) - iy;
            p2 = (sign[i] < 0 ? h_inv : h) - i;
            p3 = (sign[j] < 0 ? h_inv : h) - j;

            for (i = 0; i < L_SUBFR_G7222; i++)
                vec[i] = add(add(add(*p0++, *p1++), *p2++), *p3++);

            L_tmp = 0L;
            for (i = 0; i < L_SUBFR_G7222; i++)
                L_tmp = L_add(L_tmp, (vec[i] * vec[i]) << 1);

            alp = round(L_shr(L_tmp, 3));

            if (nbbits == 72)
            {
                ipos[16] = 0;
                ipos[17] = 1;
            }
        }

        /* other stages of 2 pulses */

        for (j = pos, st = 0; j < nb_pulse; j += 2, st++)
        {
            /*--------------------------------------------------*
            * Calculate correlation of all possible positions  *
            * of the next 2 pulses with previous fixed pulses. *
            * Each pulse can have 16 possible positions.       *
            *--------------------------------------------------*/

            cor_h_vec(h, vec, ipos[j], sign, rrixix[0], cor_x);
            cor_h_vec(h, vec, ipos[j + 1], sign, rrixix[0], cor_y);

            /*--------------------------------------------------*
            * Find best positions of 2 pulses.                 *
            *--------------------------------------------------*/

            search_ixiy(nbpos[st], ipos[j], ipos[j + 1], &ps, &alp,
                &ix, &iy, dn, dn2, cor_x, cor_y, rrixiy);

            ind[j] = ix;
            ind[j + 1] = iy;

            p0 = (sign[ix] < 0 ? h_inv : h) - ix;
            p1 = (sign[iy] < 0 ? h_inv : h) - iy;

            for (i = 0; i < L_SUBFR_G7222; i++)
            {
                vec[i] = add(vec[i], add(*p0++, *p1++));        /* can saturate here. */

            }
        }

        /* memorise the best codevector */

        ps = mult(ps, ps);
        if (alpk * ps > psk * alp)
        {
            psk = ps;
            alpk = alp;
            memcpy(codvec, ind, nb_pulse * sizeof ind[0]);
            memcpy(y, vec, L_SUBFR_G7222 * sizeof y[0]);
        }
    }

    /*-------------------------------------------------------------------*
     * Build the codeword, the filtered codeword and index of codevector.*
     *-------------------------------------------------------------------*/

    memset(ind, -1, NPMAXPT * NB_TRACK * sizeof ind[0]);
    memset(code, 0, L_SUBFR_G7222 * sizeof code[0]);
    for (i = 0; i < L_SUBFR_G7222; i++)
        y[i] = shr_r(y[i], 3);               /* Q12 to Q9 */

    val = 512 >> h_shift;               /* codeword in Q9 format */

    for (k = 0; k < nb_pulse; k++)
    {
        i = codvec[k];                       /* read pulse position */

        index = i >> 2;                      /* index = pos of pulse (0..15) */
        track = (Word16) (i & 0x03);         /* track = i % NB_TRACK (0..3)  */
        if (sign[i] > 0)
        {
            code[i] += val;
            codvec[k] += 2 * L_SUBFR_G7222;
        } else
        {
            code[i] -= val;
            index += NB_POS;
        }

        i = extract_l(track * NPMAXPT);
        while (ind[i] >= 0)
            ++i;
        ind[i] = index;
    }

    p0 = ind;
    /* Build index of codevector */
    switch(nbbits) {
    case 20:

        for (track = 0; track < NB_TRACK; track++)
        {
            index_[track] = extract_l(quant_1p_N1(p0[0], 4));
            p0 += NPMAXPT;
        }
        break;
    case 36:
        for (track = 0; track < NB_TRACK; track++)
        {
            index_[track] = extract_l(quant_2p_2N1(p0[0], p0[0 + 1], 4));
            p0 += NPMAXPT;
        }
        break;
    case 44:
        for (track = 0; track < NB_TRACK - 2; track++)
        {
            index_[track] = extract_l(quant_3p_3N1(p0[0], p0[0 + 1], p0[0 + 2], 4));
            p0 += NPMAXPT;
        }
        for (track = 2; track < NB_TRACK; track++)
        {
            index_[track] = extract_l(quant_2p_2N1(p0[0], p0[0 + 1], 4));
            p0 += NPMAXPT;
        }
        break;
    case 52:
        for (track = 0; track < NB_TRACK; track++)
        {
            index_[track] = extract_l(quant_3p_3N1(p0[0], p0[0 + 1], p0[0 + 2], 4));
            p0 += NPMAXPT;
        }
        break;
    case 64:
        for (track = 0; track < NB_TRACK; track++)
        {
            L_index = quant_4p_4N(&p0[0], 4);
            index_[track] = extract_l((L_index >> 14) & 3);
            index_[track + NB_TRACK] = extract_l(L_index & 0x3FFF);
            p0 += NPMAXPT;
        }
        break;
    case 72:
        for (track = 0; track < NB_TRACK - 2; track++)
        {
            L_index = quant_5p_5N(&p0[0], 4);
            index_[track] = extract_l((L_index >> 10) & 0x03FF);
            index_[track + NB_TRACK] = extract_l(L_index & 0x03FF);
            p0 += NPMAXPT;
        }
        for (track = 2; track < NB_TRACK; track++)
        {
            L_index = quant_4p_4N(&p0[0], 4);
            index_[track] = extract_l((L_index >> 14) & 3);
            index_[track + NB_TRACK] = extract_l(L_index & 0x3FFF);
            p0 += NPMAXPT;
        }
        break;
    case 88:
        for (track = 0; track < NB_TRACK; track++)
        {
            L_index = quant_6p_6N_2(&p0[0]);
            index_[track] = extract_l((L_index >> 11) & 0x07FF);
            index_[track + NB_TRACK] = extract_l(L_index & 0x07FF);
            p0 += NPMAXPT;
        }
        break;
    }
}
