/*--------------------------------------------------------------------------*
 *                         Q_PULSE.C										*
 *--------------------------------------------------------------------------*
 * Coding and decodeing of algebraic codebook                               *
 *--------------------------------------------------------------------------*/

#include <stdio.h>

#include "typedef.h"
#include "basop.h"


#include "g722_2_q_pulse.h"


#define NB_POS 16                          /* pos in track, mask for sign bit */


Word32 quant_1p_N1(                        /* (o) return N+1 bits             */
     Word16 pos,                           /* (i) position of the pulse       */
     Word16 N)                             /* (i) number of bits for position */
{
    const Word16 mask = (1 << N) - 1;   /* mask = ((1<<N)-1); */
    Word32 index;

    /*-------------------------------------------------------*
     * Quantization of 1 pulse with N+1 bits:                *
     *-------------------------------------------------------*/
    index = pos & mask;

    if ((pos & NB_POS) != 0)
        index += 1 << N;   /* index += 1 << N; */

    return index;
}

void dec_1p_N1(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    /*-------------------------------------------------------*
     * Decode 1 pulse with N+1 bits:                         *
     *-------------------------------------------------------*/
    const Word32 mask = (1 << N) - 1;   /* mask = ((1<<N)-1); */
    Word16 pos1 = (index & mask) + offset;        /* pos1 = ((index & mask) + offset); */

    if ((index >> N) & 1)
        pos1 += NB_POS;
    pos[0] = pos1;
}


Word32 quant_2p_2N1(                       /* (o) return (2*N)+1 bits         */
     Word16 pos1,                          /* (i) position of the pulse 1     */
     Word16 pos2,                          /* (i) position of the pulse 2     */
     Word16 N)                             /* (i) number of bits for position */
{
    const Word16 mask = (1 << N) - 1;
    Word32 index;

    /*-------------------------------------------------------*
     * Quantization of 2 pulses with 2*N+1 bits:             *
     *-------------------------------------------------------*/

    if (((pos2 ^ pos1) & NB_POS) == 0)
    {
        /* sign of 1st pulse == sign of 2th pulse */

        if (pos1 <= pos2)          /* ((pos1 - pos2) <= 0) */
        {
            /* index = ((pos1 & mask) << N) + (pos2 & mask); */
            index = L_deposit_l(((pos1 & mask) << N) + (pos2 & mask));
        } else
        {
            /* ((pos2 & mask) << N) + (pos1 & mask); */
            index = L_deposit_l(((pos2 & mask) << N) + (pos1 & mask));
        }

        if (pos1 & NB_POS)
            index += 1 << (2 * N);       /* index += 1 << (2*N); */
    } else
    {
        /* sign of 1st pulse != sign of 2th pulse */

        if ((pos1 & mask) <= (pos2 & mask))
        {
            /* index = ((pos2 & mask) << N) + (pos1 & mask); */
            index = L_deposit_l(((pos2 & mask) << N) + (pos1 & mask));

            if (pos2 & NB_POS)
                index += 1 << (2 * N);
        } else
        {
            /* index = ((pos1 & mask) << N) + (pos2 & mask);	 */
            index = L_deposit_l(((pos1 & mask) << N) + (pos2 & mask));

            if (pos1 & NB_POS)
                index += 1 << (2 * N);    /* index += 1 << (2*N); */
        }
    }
    return (index);
}

void dec_2p_2N1(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    const Word32 mask = (1 << N) - 1, i = (index >> (N << 1)) & 1;
    Word16 pos1, pos2;

    /*-------------------------------------------------------*
     * Decode 2 pulses with 2*N+1 bits:                      *
     *-------------------------------------------------------*/
    /* pos1 = (((index >> N) & mask) + offset); */
    pos1 = ((index >> N) & mask) + offset;
    pos2 = (index & mask) + offset;        /* pos2 = ((index & mask) + offset); */

    if (pos2 < pos1)               /* ((pos2 - pos1) < 0) */
    {
        if (i)
            pos1 += NB_POS;      /* pos1 += NB_POS; */
        else
            pos2 += NB_POS;      /* pos2 += NB_POS;	 */
    } else
    {
        if (i)
        {                                  /* (i == 1) */
            pos1 += NB_POS;      /* pos1 += NB_POS; */
            pos2 += NB_POS;      /* pos2 += NB_POS; */
        }
    }

    pos[0] = pos1;
    pos[1] = pos2;
}


Word32 quant_3p_3N1(                       /* (o) return (3*N)+1 bits         */
     Word16 pos1,                          /* (i) position of the pulse 1     */
     Word16 pos2,                          /* (i) position of the pulse 2     */
     Word16 pos3,                          /* (i) position of the pulse 3     */
     Word16 N)                             /* (i) number of bits for position */
{
    const Word16 nb_pos = 1 << (N - 1);
    Word32 index;

    /*-------------------------------------------------------*
     * Quantization of 3 pulses with 3*N+1 bits:             *
     *-------------------------------------------------------*/

    if (((pos1 ^ pos2) & nb_pos) == 0)
    {
        index = quant_2p_2N1(pos1, pos2, N - 1);    /* index = quant_2p_2N1(pos1, pos2, (N-1)); */
        /* index += (pos1 & nb_pos) << N; */
        index += (pos1 & nb_pos) << N;
        /* index += quant_1p_N1(pos3, N) << (2*N); */
        index += quant_1p_N1(pos3, N) << (2 * N);

    } else if (((pos1 ^ pos3) & nb_pos) == 0)
    {
        index = quant_2p_2N1(pos1, pos3, N - 1);    /* index = quant_2p_2N1(pos1, pos3, (N-1)); */
        index += (pos1 & nb_pos) << N;
        /* index += (pos1 & nb_pos) << N; */
        index += quant_1p_N1(pos2, N) << (2 * N);
        /* index += quant_1p_N1(pos2, N) <<
                                                                         * (2*N); */
    } else
    {
        index = quant_2p_2N1(pos2, pos3, N - 1);    /* index = quant_2p_2N1(pos2, pos3, (N-1)); */
        /* index += (pos2 & nb_pos) << N;			 */
        index += (pos2 & nb_pos) << N;
        /* index += quant_1p_N1(pos1, N) << (2*N);	 */
        index += quant_1p_N1(pos1, N) << (2 * N);
    }
    return index;
}

void dec_3p_3N1(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    /*-------------------------------------------------------*
     * Decode 3 pulses with 3*N+1 bits:                      *
     *-------------------------------------------------------*/
    const Word16 j = offset + (((index >> (2 * N - 1)) & 1) << (N - 1));
    Word32 idx;

#ifdef WIN32
    assert(N == 4 || N == 3 || N == 2);
    assert(!(offset & ~0xff));
    assert(!(index & ~0x003fffff));
#endif

    idx = index & ((1 << (2 * N - 1)) - 1);
    dec_2p_2N1(idx, (Word16) (N - 1), j, pos);

    idx = (index >> (2 * N)) & ((1 << (2 * N + 1)) - 1);
    dec_1p_N1(idx, N, offset, pos + 2);
}


/*static*/ Word32 quant_4p_4N1(                       /* (o) return (4*N)+1 bits         */
     Word16 pos1,                          /* (i) position of the pulse 1     */
     Word16 pos2,                          /* (i) position of the pulse 2     */
     Word16 pos3,                          /* (i) position of the pulse 3     */
     Word16 pos4,                          /* (i) position of the pulse 4     */
     Word16 N)                             /* (i) number of bits for position */
{
    const Word16 nb_pos = 1 << (N - 1);
    Word32 index;

    /*-------------------------------------------------------*
     * Quantization of 4 pulses with 4*N+1 bits:             *
     *-------------------------------------------------------*/

    if (((pos1 ^ pos2) & nb_pos) == 0)
    {
        index = quant_2p_2N1(pos1, pos2, N - 1);    /* index = quant_2p_2N1(pos1, pos2, (N-1)); */
        /* index += (pos1 & nb_pos) << N;	 */
        index += (pos1 & nb_pos) << N;
        /* index += quant_2p_2N1(pos3, pos4, N) << (2*N); */
        index += quant_2p_2N1(pos3, pos4, N) << (2 * N);
    } else if (((pos1 ^ pos3) & nb_pos) == 0)
    {
        index = quant_2p_2N1(pos1, pos3, N - 1);
        /* index += (pos1 & nb_pos) << N; */
        index += (pos1 & nb_pos) << N;
        /* index += quant_2p_2N1(pos2, pos4, N) << (2*N); */
        index += quant_2p_2N1(pos2, pos4, N) << (2 * N);
    } else
    {
        index = quant_2p_2N1(pos2, pos3, N - 1);
        /* index += (pos2 & nb_pos) << N; */
        index += (pos2 & nb_pos) << N;
        /* index += quant_2p_2N1(pos1, pos4, N) << (2*N); */
        index += quant_2p_2N1(pos1, pos4, N) << (2 * N);
    }
    return index;
}

static void dec_4p_4N1(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    /*-------------------------------------------------------*
     * Decode 4 pulses with 4*N+1 bits:                      *
     *-------------------------------------------------------*/
    const Word16 j = offset + (((index >> (2 * N - 1)) & 1) << (N - 1));
    Word32 idx;

#ifdef WIN32
    assert(N == 3 || N == 2);
    assert(!(offset & ~0xff));
    assert(!(index & ~0x003fffff));
#endif

    idx = index & ((1 << (2 * N - 1)) - 1);
    dec_2p_2N1(idx, (Word16) (N - 1), j, pos);

    idx = (index >> (2 * N)) & ((1 << (2 * N + 1)) - 1);  /* idx = (index >> (2*N)) & mask; */
    dec_2p_2N1(idx, N, offset, pos + 2);     /* dec_2p_2N1(idx, N, offset, pos+2); */
}


Word32 quant_4p_4N(                        /* (o) return 4*N bits             */
     Word16 pos[],                         /* (i) position of the pulse 1..4  */
     Word16 N)                             /* (i) number of bits for position */
{
    int i, j, k;
    Word16 nb_pos, n_1;
    Word16 posA[4], posB[4];
    Word32 index;

    n_1 = (Word16) (N - 1);
    nb_pos = 1 << n_1;                  /* nb_pos = (1<<n_1); */

    i = j = 0;
    for (k = 0; k < 4; k++)
    {
        if ((pos[k] & nb_pos) == 0)
            posA[i++] = pos[k];
        else
            posB[j++] = pos[k];
    }

    switch (i)
    {
    case 0:
        index = 1 << (4 * N - 3);
        /* index += quant_4p_4N1(posB[0], posB[1], posB[2], posB[3], n_1); */
        index += quant_4p_4N1(posB[0], posB[1], posB[2], posB[3], n_1);
        break;
    case 1:
        /* index = quant_1p_N1(posA[0], n_1) << ((3*n_1)+1); */
        index = quant_1p_N1(posA[0], n_1) << (3 * N - 2);
        /* index += quant_3p_3N1(posB[0], posB[1], posB[2], n_1); */
        index += quant_3p_3N1(posB[0], posB[1], posB[2], n_1);
        break;
    case 2:
        index = quant_2p_2N1(posA[0], posA[1], n_1) << (2 * N - 1);
        /* index += quant_2p_2N1(posB[0], posB[1], n_1); */
        index += quant_2p_2N1(posB[0], posB[1], n_1);
        break;
    case 3:
        /* index = quant_3p_3N1(posA[0], posA[1], posA[2], n_1) << N; */
        index = quant_3p_3N1(posA[0], posA[1], posA[2], N - 1) << N;
        index += quant_1p_N1(posB[0], n_1);        /* index += quant_1p_N1(posB[0], n_1); */
        break;
    case 4:
        index = quant_4p_4N1(posA[0], posA[1], posA[2], posA[3], n_1);
        break;
    }
    return index + ((i & 3) << (4 * N - 2));
}

void dec_4p_4N(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    /*-------------------------------------------------------*
     * Decode 4 pulses with 4*N bits:                        *
     *-------------------------------------------------------*/
    const Word16 j = offset + (1 << (N - 1));          /* j = offset + (1 << n_1); */

#ifdef WIN32
    assert(N == 4 || N == 3);
    assert(offset == 0 || offset == 8);
    assert(!(index & ~0x003fffff));
#endif

    switch ((index >> (4 * N - 2)) & 3)
    {                                      /* ((index >> ((4*N)-2)) & 3) */
    case 0:
        dec_4p_4N1(index, N - 1, offset + (((index >> (4 * N - 3)) & 1) << (N - 1)), pos);
        break;
    case 1:
        dec_1p_N1(index >> (3 * N - 2), N - 1, offset, pos);
        dec_3p_3N1(index, N - 1, j, pos + 1);
        break;
    case 2:
        dec_2p_2N1(index >> (2 * N - 1), N - 1, offset, pos);
        dec_2p_2N1(index, N - 1, j, pos + 2);
        break;
    case 3:
        dec_3p_3N1(index >> N, N - 1, offset, pos);
        dec_1p_N1(index, N - 1, j, pos + 3);
        break;
    }
}

Word32 quant_5p_5N(                        /* (o) return 5*N bits             */
     Word16 pos[],                         /* (i) position of the pulse 1..5  */
     Word16 N)                             /* (i) number of bits for position */
{
    int i, j, k;
    Word16 nb_pos, n_1;
    Word16 posA[5], posB[5];
    Word32 index;

    n_1 = (Word16) (N - 1);
    nb_pos = 1 << n_1;                  /* nb_pos = (1<<n_1); */

    i = j = 0;
    for (k = 0; k < 5; k++)
    {
        if ((pos[k] & nb_pos) == 0)
            posA[i++] = pos[k];
        else
            posB[j++] = pos[k];
    }

    switch (i)
    {
    case 0:
        index = 1 << (5 * N - 1);
        index += quant_3p_3N1(posB[0], posB[1], posB[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posB[3], posB[4], N);        /* index += quant_2p_2N1(posB[3], posB[4], N); */
        break;
    case 1:
        index = 1 << (5 * N - 1);
        index += quant_3p_3N1(posB[0], posB[1], posB[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posB[3], posA[0], N);        /* index += quant_2p_2N1(posB[3], posA[0], N); */
        break;
    case 2:
        index = 1 << (5 * N - 1);
        index += quant_3p_3N1(posB[0], posB[1], posB[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posA[0], posA[1], N);        /* index += quant_2p_2N1(posA[0], posA[1], N); */
        break;
    case 3:
        index = quant_3p_3N1(posA[0], posA[1], posA[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posB[0], posB[1], N);        /* index += quant_2p_2N1(posB[0], posB[1], N); */
        break;
    case 4:
        index = quant_3p_3N1(posA[0], posA[1], posA[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posA[3], posB[0], N);        /* index += quant_2p_2N1(posA[3], posB[0], N); */
        break;
    case 5:
        index = quant_3p_3N1(posA[0], posA[1], posA[2], n_1) << (2 * N + 1);
        index += quant_2p_2N1(posA[3], posA[4], N);        /* index += quant_2p_2N1(posA[3], posA[4], N); */
        break;
    }

    return index;
}

void dec_5p_5N(Word32 index, Word16 N, Word16 offset, Word16 pos[])
{
    /*-------------------------------------------------------*
     * Decode 5 pulses with 5*N bits:                        *
     *-------------------------------------------------------*/
#ifdef WIN32
    assert(N == 4 || N == 3);
    assert(offset == 0 || offset == 8);
    assert(!(index & ~0x003fffff));
#endif

    dec_3p_3N1(index >> (2 * N + 1), N - 1,
               offset + (((index >> (5 * N - 1)) & 1) << (N - 1)), pos);
    dec_2p_2N1(index, N, offset, pos + 3);
}

Word32 quant_6p_6N_2(                      /* (o) return (6*N)-2 bits         */
     Word16 pos[])                         /* (i) position of the pulse 1..6  */
{
    int i, j, k;
    Word16 posA[6], posB[6];
    Word32 index;

    i = j = 0;
    for (k = 0; k < 6; k++)
    {
        if ((pos[k] & 8) == 0)
            posA[i++] = pos[k];
        else
            posB[j++] = pos[k];
    }

    switch (i)
    {
    case 0:
        index = 1 << 19;        /* index = 1 << ((6*4)-5); */
        index += quant_5p_5N(posB, 3) << 4; /* index += quant_5p_5N(posB, 3) << 4; */
        index += quant_1p_N1(posB[5], 3);        /* index += quant_1p_N1(posB[5], 3); */
        break;
    case 1:
        index = 1 << 19;        /* index = 1 << ((6*4)-5); */
        index += quant_5p_5N(posB, 3) << 4; /* index += quant_5p_5N(posB, 3) << 4; */
        index += quant_1p_N1(posA[0], 3);        /* index += quant_1p_N1(posA[0], 3); */
        break;
    case 2:
        index = 1 << 19;        /* index = 1 << ((6*4)-5); */
        index += quant_4p_4N(posB, 3) << 7;       /* index += quant_4p_4N(posB, 3) << ((2*3)+1); */
        index += quant_2p_2N1(posA[0], posA[1], 3);      /* index += quant_2p_2N1(posA[0], posA[1], 3); */
        break;
    case 3:
        index = quant_3p_3N1(posA[0], posA[1], posA[2], 3) << 10;    /* index = quant_3p_3N1(posA[0], posA[1], posA[2], 3) << ((3*3)+1); */
        index += quant_3p_3N1(posB[0], posB[1], posB[2], 3);     /* index += quant_3p_3N1(posB[0], posB[1], posB[2], 3); */
        break;
    case 4:
        i = 2;
        index = quant_4p_4N(posA, 3) << 7;  /* index = quant_4p_4N(posA, 3) << ((2*3)+1); */
        index += quant_2p_2N1(posB[0], posB[1], 3);      /* index += quant_2p_2N1(posB[0], posB[1], 3); */
        break;
    case 5:
        i = 1;
        index = quant_5p_5N(posA, 3) << 4;       /* index = quant_5p_5N(posA, 3) << 4; */
        index += quant_1p_N1(posB[0], 3);        /* index += quant_1p_N1(posB[0], 3); */
        break;
    case 6:
        i = 0;
        index = quant_5p_5N(posA, 3) << 4;       /* index = quant_5p_5N(posA, 3) << 4; */
        index += quant_1p_N1(posA[5], 3);        /* index += quant_1p_N1(posA[5], 3); */
        break;
    }
    return index + (i << 20);   /* index += (i & 3) << ((6*4)-4); */
}

void dec_6p_6N_2(Word32 index, Word16 pos[])
{
    Word16 offsetA, offsetB;

#ifdef WIN32
    assert(!(index & ~0x003fffff));
#endif

    offsetA = (index >> 16) & 8;
    offsetB = 8 - offsetA;

    switch ((index >> 20) & 3)
    {                                      /* (index >> ((6*N)-4)) & 3 */
    case 0:
        dec_5p_5N(index >> 4, 3, offsetA, pos);  /* dec_5p_5N(index>>N, n_1, offsetA, pos); */
        dec_1p_N1(index, 3, offsetA, pos + 5);
        break;
    case 1:
        dec_5p_5N(index >> 4, 3, offsetA, pos);  /* dec_5p_5N(index>>N, n_1, offsetA, pos); */
        dec_1p_N1(index, 3, offsetB, pos + 5);
        break;
    case 2:
        dec_4p_4N(index >> 7, 3, offsetA, pos); /* dec_4p_4N(index>>((2*n_1)+1 ), n_1, offsetA, pos); */
        dec_2p_2N1(index, 3, offsetB, pos + 4);
        break;
    case 3:
        dec_3p_3N1(index >> 10, 3, 0, pos); /* dec_3p_3N1(index>>((3*n_1)+ 1), n_1, offset, pos); */
        dec_3p_3N1(index, 3, 8, pos + 3);
        break;
    }
}
