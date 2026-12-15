/*------------------------------------------------------------------------*
 *                         DEC_MAIN.C                                     *
 *------------------------------------------------------------------------*
 * Performs the main g722_2_decoder routine                                      *
 *------------------------------------------------------------------------*/

/*___________________________________________________________________________
 |                                                                           |
 | Fixed-point C simulation of AMR WB ACELP coding algorithm with 20 ms      |
 | speech frames for wideband speech signals.                                |
 |___________________________________________________________________________|
*/


#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"
#include "g722_2_cnst.h"
#include "g722_2_acelp.h"
#include "g722_2_dec_main.h"
#include "g722_2_bits.h"

#include "g722_2_math_op.h"
#include "g722_2_main.h"


/* LPC interpolation coef {0.45, 0.8, 0.96, 1.0}; in Q15 */
static const Word16 interpol_frac[NB_SUBFR] = {14746, 26214, 31457, 32767};

/* High Band encoding */
static const Word16 HP_gain[16] =
{
   3624, 4673, 5597, 6479, 7425, 8378, 9324, 10264,
   11210, 12206, 13391, 14844, 16770, 19655, 24289, 32728
};

/* isp tables for initialization */

static const Word16 isp_init[M_G7222] =
{
   32138, 30274, 27246, 23170, 18205, 12540, 6393, 0,
   -6393, -12540, -18205, -23170, -27246, -30274, -32138, 1475
};

static const Word16 isf_init[M_G7222] =
{
   1024, 2048, 3072, 4096, 5120, 6144, 7168, 8192,
   9216, 10240, 11264, 12288, 13312, 14336, 15360, 3840
};

static void synthesis(
     Word16 Aq[],                          /* A(z)  : quantized Az               */
     Word16 exc[],                         /* (i)   : excitation at 12kHz        */
     Word16 Q_new,                         /* (i)   : scaling performed on exc   */
     Word16 synth16k[],                    /* (o)   : 16kHz synthesis signal     */
     Word16 prms,                          /* (i)   : parameter                  */
     Word16 HfIsf[],
     Word16 nb_bits,
     Word16 newDTXState,
     Decoder_State * st,                   /* (i/o) : State structure            */
     Word16 bfi                            /* (i)   : bad frame indicator        */
);

/*-----------------------------------------------------------------*
 *   Funtion  init_decoder	                                       *
 *            ~~~~~~~~~~~~                                         *
 *   ->Initialization of variables for the g722_2_decoder section.        *
 *-----------------------------------------------------------------*/

void Init_decoder(void **spd_state)
{
    /* Decoder states */
    Decoder_State *st;

    *spd_state = NULL;

    /*-------------------------------------------------------------------------*
     * Memory allocation for coder state.                                      *
     *-------------------------------------------------------------------------*/


    if ((st = (Decoder_State *) malloc(sizeof(Decoder_State))) == NULL)
    {
        printf("Can not malloc Decoder_State structure!\n");
        return;
    }
    st->dtx_decSt = NULL;
    dtx_dec_init(&st->dtx_decSt, isf_init);

    Reset_decoder((void *) st, 1);

    *spd_state = (void *) st;

    return;
}

void Reset_decoder(void *st, Word16 reset_all)
{
    Word16 i;

    Decoder_State *dec_state;

    dec_state = (Decoder_State *) st;

    memset(dec_state->old_exc, 0, (PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));
    memset(dec_state->past_isfq, 0, M_G7222 * sizeof(Word16));

    dec_state->old_T0_frac = 0;              /* old pitch value = 64.0 */
    dec_state->old_T0 = 64;
    dec_state->first_frame = 1;
    dec_state->L_gc_thres = 0;
    dec_state->tilt_code = 0;

    Init_Phase_dispersion(dec_state->disp_mem);

    /* scaling memories for excitation */
    dec_state->Q_old = Q_MAX;
    dec_state->Qsubfr[3] = Q_MAX;
    dec_state->Qsubfr[2] = Q_MAX;
    dec_state->Qsubfr[1] = Q_MAX;
    dec_state->Qsubfr[0] = Q_MAX;

    if (reset_all != 0)
    {
        /* routines initialization */

        Init_D_gain2(dec_state->dec_gain);
        Init_Oversamp_16k(dec_state->mem_oversamp);
        memset(dec_state->mem_sig_out, 0, sizeof dec_state->mem_sig_out);
        memset(dec_state->mem_hf, 0, sizeof dec_state->mem_hf);
        memset(dec_state->mem_hf3, 0, sizeof dec_state->mem_hf3);
        memset(dec_state->mem_hp400, 0, sizeof dec_state->mem_hp400);
        Init_Lagconc(dec_state->lag_hist);

        /* isp initialization */

        memcpy( dec_state->ispold, isp_init, ( M_G7222) * sizeof(Word16));
        memcpy( dec_state->isfold, isf_init, ( M_G7222) * sizeof(Word16));
        for (i = 0; i < L_MEANBUF; i++)
            memcpy( &dec_state->isf_buf[i * M_G7222], isf_init, ( M_G7222) * sizeof(Word16));
        /* variable initialization */

        dec_state->mem_deemph = 0;

        dec_state->seed = 21845;             /* init random with 21845 */
        dec_state->seed2 = 21845;
        dec_state->seed3 = 21845;

        dec_state->state = 0;
        dec_state->prev_bfi = 0;

        /* Static vectors to zero */
        memset(dec_state->mem_syn_hf, 0, sizeof dec_state->mem_syn_hf);
        memset(dec_state->mem_syn_hi, 0, sizeof dec_state->mem_syn_hi);
        memset(dec_state->mem_syn_lo, 0, sizeof dec_state->mem_syn_lo);

        dtx_dec_reset(dec_state->dtx_decSt, isf_init);
        dec_state->vad_hist = 0;

    }
}

void Close_decoder(void *spd_state)
{
    dtx_dec_exit(&(((Decoder_State *) spd_state)->dtx_decSt));
    free(spd_state);
    return;
}

static void agc2(
     Word16 * sig_in,
     Word16 * sig_out
)
{

    Word16 i, exp;
    Word16 gain_in, gain_out, g0;
    Word32 s;

    /* calculate gain_out with exponent */

    s = 0;
    for (i = 0; i < L_SUBFR_G7222; i++)
    {
        Word16 temp = sig_out[i] >> 2;
        s += temp * temp;
    }
    s <<= 1;
    if(unlikely(s == 0))
        return;
    if(unlikely(s < 0))
        s = MAX_32;
    exp = norm_l_p(s) - 1;
    gain_out = round(L_shl(s, exp));

    /* calculate gain_in with exponent */

    s = 0;
    for (i = 0; i < L_SUBFR_G7222; i++)
    {
        Word16 temp = sig_in[i] >> 2;
        s += temp * temp;
    }
    s <<= 1;
    if(unlikely(s == 0)) {
        g0 = 0;
    }
    else {
        if(unlikely(s < 0))
            s = MAX_32;
        i = norm_l_p(s);
        gain_in = round(s << i);
        exp -= i;

        /*---------------------------------------------------*
         *  g0 = sqrt(gain_in/gain_out);                     *
         *---------------------------------------------------*/

        s = L_shr(div_s(gain_out, gain_in) << 7, exp);

        g0 = round(Isqrt(s) << 9);
    }
    /* sig_out(n) = gain(n) sig_out(n) */

    for (i = 0; i < L_SUBFR_G7222; i++)
        sig_in[i] = (sig_out[i] * g0) >> 13;
}

/*-----------------------------------------------------------------*
 *   Funtion g722_2_decoder		                                       *
 *           ~~~~~~~	                                           *
 *   ->Main g722_2_decoder routine.                                       *
 *                                                                 *
 *-----------------------------------------------------------------*/

void g722_2_decoder(
     Word16 mode,                          /* input : used mode                     */
     Word16 prms[],                        /* input : parameter vector              */
     Word16 synth16k[],                    /* output: synthesis speech              */
     Word16 * frame_length,                /* output:  lenght of the frame          */
     void *spd_state,                      /* i/o   : State structure               */
     Word16 frame_type                     /* input : received frame type           */
)
{

    /* Decoder states */
    Decoder_State *st;

    /* Excitation vector */
    Word16 old_exc[(L_FRAME_G7222 + 1) + PIT_MAX_G7222 + L_INTERPOL_G7222];
    Word16 *exc;

    /* LPC coefficients */

    Word16 *p_Aq;                          /* ptr to A(z) for the 4 subframes      */
    Word16 Aq[NB_SUBFR * (M_G7222 + 1)];         /* A(z)   quantized for the 4 subframes */
    Word16 ispnew[M_G7222];                      /* immittance spectral pairs at 4nd sfr */
    Word16 isf[M_G7222];                         /* ISF (frequency domain) at 4nd sfr    */
    Word16 code[L_SUBFR_G7222];                  /* algebraic codevector                 */
    Word16 code2[L_SUBFR_G7222];                 /* algebraic codevector                 */
    Word16 exc2[L_FRAME_G7222];                  /* excitation vector                    */

    Word16 fac, stab_fac, voice_fac, Q_new = 0;
    Word32 L_tmp, L_gain_code;

    /* Scalars */

    Word16 i, j, i_subfr, index, ind[8], max, tmp;
    Word16 T0, T0_frac, pit_flag, T0_max, select, T0_min = 0;
    Word16 gain_pit, gain_code, gain_code_lo;
    Word16 newDTXState, bfi, unusable_frame, nb_bits;
    Word16 vad_flag;
    Word16 pit_sharp;
    Word16 excp[L_SUBFR_G7222];
    Word16 isf_tmp[M_G7222];
    Word16 HfIsf[M16k];

    Word16 corr_gain = 0;

    st = (Decoder_State *) spd_state;

    /* mode verification */

    nb_bits = nb_of_bits[mode];

    *frame_length = L_FRAME16k;

    /* find the new  DTX state  SPEECH OR DTX */
    newDTXState = rx_dtx_handler(st->dtx_decSt, frame_type);


    if (newDTXState != SPEECH)
    {
        dtx_dec(st->dtx_decSt, exc2, newDTXState, isf, &prms);
    }
    /* SPEECH action state machine  */

    if (frame_type == RX_SPEECH_BAD  ||
        frame_type == RX_SPEECH_PROBABLY_DEGRADED)
    {
        /* bfi for all index, bits are not usable */
        bfi = 1;
        unusable_frame = 0;
    } else if (frame_type == RX_NO_DATA ||
    		   frame_type == RX_SPEECH_LOST)
    {
        /* bfi only for lsf, gains and pitch period */
        bfi = 1;
        unusable_frame = 1;
    } else
    {
        bfi = 0;
        unusable_frame = 0;
    }

    if (bfi != 0)
    {
        st->state++;
        if (st->state > 6)
            st->state = 6;
    } else
    {
        st->state >>= 1;
    }

    /* If this frame is the first speech frame after CNI period,     */
    /* set the BFH state machine to an appropriate state depending   */
    /* on whether there was DTX muting before start of speech or not */
    /* If there was DTX muting, the first speech frame is muted.     */
    /* If there was no DTX muting, the first speech frame is not     */
    /* muted. The BFH state machine starts from state 5, however, to */
    /* keep the audible noise resulting from a SID frame which is    */
    /* erroneously interpreted as a good speech frame as small as    */
    /* possible (the g722_2_decoder output in this case is quickly muted)   */

    if (st->dtx_decSt->dtxGlobalState == DTX)
    {
        st->state = 5;
        st->prev_bfi = 0;
    } else if (st->dtx_decSt->dtxGlobalState == DTX_MUTE)
    {
        st->state = 5;
        st->prev_bfi = 1;
    }

    if (newDTXState == SPEECH)
    {
        vad_flag = Serial_parm(1, &prms);

        if (bfi == 0)
        {

            if (vad_flag == 0)
            {
                st->vad_hist = add(st->vad_hist, 1);
            } else
            {
                st->vad_hist = 0;
            }
        }
    }
    /*----------------------------------------------------------------------*
     *                              DTX-CNG                                 *
     *----------------------------------------------------------------------*/

    if (newDTXState != SPEECH)     /* CNG mode */
    {
        /* increase slightly energy of noise below 200 Hz */

        /* Convert ISFs to the cosine domain */
        Isf_isp(isf, ispnew, M_G7222);

        Isp_Az(ispnew, Aq, M_G7222, 1);

        memcpy( isf_tmp, st->isfold, ( M_G7222) * sizeof(Word16));

        for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
        {
            j = shr(i_subfr, 6);
            for (i = 0; i < M_G7222; i++)
            {
                L_tmp = L_mult(isf_tmp[i], sub(32767, interpol_frac[j]));
                L_tmp = L_mac(L_tmp, isf[i], interpol_frac[j]);
                HfIsf[i] = round(L_tmp);
            }
            synthesis(Aq, &exc2[i_subfr], 0, &synth16k[i_subfr * 5 / 4], (short) 1, HfIsf, nb_bits, newDTXState, st, bfi);
        }

        /* reset speech coder memories */
        Reset_decoder(st, 0);

        memcpy( st->isfold, isf, ( M_G7222) * sizeof(Word16));

        st->prev_bfi = bfi;
        st->dtx_decSt->dtxGlobalState = newDTXState;

        return;
    }
    /*----------------------------------------------------------------------*
     *                               ACELP                                  *
     *----------------------------------------------------------------------*/

    /* copy coder memory state into working space (internal memory for DSP) */

    memcpy( old_exc, st->old_exc, ( PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));
    exc = old_exc + PIT_MAX_G7222 + L_INTERPOL_G7222;

    /* Decode the ISFs */

    if (nb_bits <= NBBITS_7k)
    {
        ind[0] = Serial_parm(8, &prms);
        ind[1] = Serial_parm(8, &prms);
        ind[2] = Serial_parm(7, &prms);
        ind[3] = Serial_parm(7, &prms);
        ind[4] = Serial_parm(6, &prms);

        Dpisf_2s_36b(ind, isf, st->past_isfq, st->isfold, st->isf_buf, bfi, 1);
    } else
    {
        ind[0] = Serial_parm(8, &prms);
        ind[1] = Serial_parm(8, &prms);
        ind[2] = Serial_parm(6, &prms);
        ind[3] = Serial_parm(7, &prms);
        ind[4] = Serial_parm(7, &prms);
        ind[5] = Serial_parm(5, &prms);
        ind[6] = Serial_parm(5, &prms);

        Dpisf_2s_46b(ind, isf, st->past_isfq, st->isfold, st->isf_buf, bfi, 1);
    }

    /* Convert ISFs to the cosine domain */

    Isf_isp(isf, ispnew, M_G7222);

    if (st->first_frame != 0)
    {
        st->first_frame = 0;
        memcpy( st->ispold, ispnew, ( M_G7222) * sizeof(Word16));
    }
    /* Find the interpolated ISPs and convert to a[] for all subframes */
    Int_isp(st->ispold, ispnew, interpol_frac, Aq);

    /* update ispold[] for the next frame */
    memcpy( st->ispold, ispnew, ( M_G7222) * sizeof(Word16));

    /* Check stability on isf : distance between old isf and current isf */

    L_tmp = 0;
    for (i = 0; i < M_G7222 - 1; i++)
    {
        tmp = sub(isf[i], st->isfold[i]);
        L_tmp = L_mac(L_tmp, tmp, tmp);
    }
    tmp = extract_h(L_shl(L_tmp, 8));
    tmp = mult(tmp, 26214);                /* tmp = L_tmp*0.8/256 */

    tmp = sub(20480, tmp);                 /* 1.25 - tmp */
    stab_fac = shl(tmp, 1);                /* Q14 -> Q15 with saturation */

    if (stab_fac < 0)
    {
        stab_fac = 0;
    }
    memcpy( isf_tmp, st->isfold, ( M_G7222) * sizeof(Word16));
    memcpy( st->isfold, isf, ( M_G7222) * sizeof(Word16));

    /*------------------------------------------------------------------------*
     *          Loop for every subframe in the analysis frame                 *
     *------------------------------------------------------------------------*
     * The subframe size is L_SUBFR_G7222 and the loop is repeated L_FRAME_G7222/L_SUBFR_G7222  *
     *  times                                                                 *
     *     - decode the pitch delay and filter mode                           *
     *     - decode algebraic code                                            *
     *     - decode pitch and codebook gains                                  *
     *     - find voicing factor and tilt of code for next subframe.          *
     *     - find the excitation and compute synthesis speech                 *
     *------------------------------------------------------------------------*/

    p_Aq = Aq;                               /* pointer to interpolated LPC parameters */

    for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
    {
        pit_flag = i_subfr;


        if (i_subfr == 2 * L_SUBFR_G7222 && nb_bits > NBBITS_7k)
        {
            pit_flag = 0;
        }
        /*-------------------------------------------------*
         * - Decode pitch lag                              *
         * Lag indeces received also in case of BFI,       *
         * so that the parameter pointer stays in sync.    *
         *-------------------------------------------------*/

        if (pit_flag == 0)
        {

            if (nb_bits <= NBBITS_9k)
            {
                index = Serial_parm(8, &prms);

                if (index < (PIT_FR1_8b - PIT_MIN_G7222) * 2)
                {
                    T0 = add(PIT_MIN_G7222, shr(index, 1));
                    T0_frac = sub(index, shl(sub(T0, PIT_MIN_G7222), 1));
                    T0_frac = shl(T0_frac, 1);
                } else
                {
                    T0 = add(index, PIT_FR1_8b - ((PIT_FR1_8b - PIT_MIN_G7222) * 2));
                    T0_frac = 0;
                }
            } else
            {
                index = Serial_parm(9, &prms);

                if (index < (PIT_FR2 - PIT_MIN_G7222) * 4)
                {
                    T0 = add(PIT_MIN_G7222, shr(index, 2));
                    T0_frac = sub(index, shl(sub(T0, PIT_MIN_G7222), 2));
                } else if (index < (((PIT_FR2 - PIT_MIN_G7222) * 4) + ((PIT_FR1_9b - PIT_FR2) * 2)))
                {
                    index = sub(index, (PIT_FR2 - PIT_MIN_G7222) * 4);
                    T0 = add(PIT_FR2, shr(index, 1));
                    T0_frac = sub(index, shl(sub(T0, PIT_FR2), 1));
                    T0_frac = shl(T0_frac, 1);
                } else
                {
                    T0 = add(index, (PIT_FR1_9b - ((PIT_FR2 - PIT_MIN_G7222) * 4) - ((PIT_FR1_9b - PIT_FR2) * 2)));
                    T0_frac = 0;
                }
            }

            /* find T0_min and T0_max for subframe 2 and 4 */

            T0_min = sub(T0, 8);

            if (T0_min < PIT_MIN_G7222)
            {
                T0_min = PIT_MIN_G7222;
            }
            T0_max = add(T0_min, 15);

            if (T0_max > PIT_MAX_G7222)
            {
                T0_max = PIT_MAX_G7222;
                T0_min = sub(T0_max, 15);
            }
        } else
        {                                  /* if subframe 2 or 4 */

            if (nb_bits <= NBBITS_9k)
            {
                index = Serial_parm(5, &prms);

                T0 = add(T0_min, shr(index, 1));
                T0_frac = sub(index, shl(sub(T0, T0_min), 1));
                T0_frac = shl(T0_frac, 1);
            } else
            {
                index = Serial_parm(6, &prms);

                T0 = add(T0_min, shr(index, 2));
                T0_frac = sub(index, shl(sub(T0, T0_min), 2));
            }
        }

        /* check BFI after pitch lag decoding */

        if (bfi != 0)                      /* if frame erasure */
        {
            lagconc(&(st->dec_gain[17]), st->lag_hist, &T0, &(st->old_T0), &(st->seed3), unusable_frame);
            T0_frac = 0;
        }
        /*-------------------------------------------------*
         * - Find the pitch gain, the interpolation filter *
         *   and the adaptive codebook vector.             *
         *-------------------------------------------------*/

        Pred_lt4(&exc[i_subfr], T0, T0_frac, L_SUBFR_G7222 + 1);


        if (unusable_frame)
        {
            select = 1;
        } else
        {

            if (nb_bits <= NBBITS_9k)
            {
                select = 0;
            } else
            {
                select = Serial_parm(1, &prms);
            }
        }


        if (select == 0)
        {
            /* find pitch excitation with lp filter */
            for (i = 0; i < L_SUBFR_G7222; i++)
            {
                L_tmp = L_mult(5898, exc[i - 1 + i_subfr]);
                L_tmp = L_mac(L_tmp, 20972, exc[i + i_subfr]);
                L_tmp = L_mac(L_tmp, 5898, exc[i + 1 + i_subfr]);
                code[i] = round(L_tmp);
            }
            memcpy( &exc[i_subfr], code, ( L_SUBFR_G7222) * sizeof(Word16));
        }
        /*-------------------------------------------------------*
         * - Decode innovative codebook.                         *
         * - Add the fixed-gain pitch contribution to code[].    *
         *-------------------------------------------------------*/

        if (unusable_frame)
        {
            /* the innovative code doesn't need to be scaled (see Q_gain2) */
            for (i = 0; i < L_SUBFR_G7222; i++)
                code[i] = Random(&(st->seed)) >> 3;
        }
        else {
            switch(nb_bits) {
            case NBBITS_7k:
                ind[0] = Serial_parm(12, &prms);
                DEC_ACELP_2t64_fx(ind[0], code);
                break;
            case NBBITS_9k:
                for (i = 0; i < 4; i++)
                {
                    ind[i] = Serial_parm(5, &prms);
                }
                DEC_ACELP_4t64_fx(ind, 20, code);
                break;
            case NBBITS_12k:
                for (i = 0; i < 4; i++)
                {
                    ind[i] = Serial_parm(9, &prms);
                }
                DEC_ACELP_4t64_fx(ind, 36, code);
                break;
            case NBBITS_14k:
                ind[0] = Serial_parm(13, &prms);
                ind[1] = Serial_parm(13, &prms);
                ind[2] = Serial_parm(9, &prms);
                ind[3] = Serial_parm(9, &prms);
                DEC_ACELP_4t64_fx(ind, 44, code);
                break;
            case NBBITS_16k:
                for (i = 0; i < 4; i++)
                {
                    ind[i] = Serial_parm(13, &prms);
                }
                DEC_ACELP_4t64_fx(ind, 52, code);
                break;
            case NBBITS_18k:
                for (i = 0; i < 4; i++)
                {
                    ind[i] = Serial_parm(2, &prms);
                }
                for (i = 4; i < 8; i++)
                {
                    ind[i] = Serial_parm(14, &prms);
                }
                DEC_ACELP_4t64_fx(ind, 64, code);
                break;
            case NBBITS_20k:
                ind[0] = Serial_parm(10, &prms);
                ind[1] = Serial_parm(10, &prms);
                ind[2] = Serial_parm(2, &prms);
                ind[3] = Serial_parm(2, &prms);
                ind[4] = Serial_parm(10, &prms);
                ind[5] = Serial_parm(10, &prms);
                ind[6] = Serial_parm(14, &prms);
                ind[7] = Serial_parm(14, &prms);
                DEC_ACELP_4t64_fx(ind, 72, code);
                break;
            default:
                for (i = 0; i < 4; i++)
                {
                    ind[i] = Serial_parm(11, &prms);
                }
                for (i = 4; i < 8; i++)
                {
                    ind[i] = Serial_parm(11, &prms);
                }
                DEC_ACELP_4t64_fx(ind, 88, code);
                break;
            }
        }

        tmp = 0;
        Preemph(code, st->tilt_code, L_SUBFR_G7222, &tmp);

        tmp = T0;

        if (T0_frac > 2)
        {
            tmp++;
        }
        Pit_shrp(code, tmp, PIT_SHARP, L_SUBFR_G7222);

        /*-------------------------------------------------*
         * - Decode codebooks gains.                       *
         *-------------------------------------------------*/

        if (nb_bits <= NBBITS_9k)
        {
            index = Serial_parm(6, &prms); /* codebook gain index */

            D_gain2(index, 6, code, L_SUBFR_G7222, &gain_pit, &L_gain_code, bfi, st->prev_bfi, st->state, unusable_frame, st->vad_hist, st->dec_gain);
        } else
        {
            index = Serial_parm(7, &prms); /* codebook gain index */

            D_gain2(index, 7, code, L_SUBFR_G7222, &gain_pit, &L_gain_code, bfi, st->prev_bfi, st->state, unusable_frame, st->vad_hist, st->dec_gain);
        }

        /* find best scaling to perform on excitation (Q_new) */

        tmp = st->Qsubfr[0];
        for (i = 1; i < 4; i++)
        {

            if (st->Qsubfr[i] < tmp)
                tmp = st->Qsubfr[i];
        }

        /* limit scaling (Q_new) to Q_MAX: see cnst.h and syn_filt_32() */
        if (tmp > Q_MAX)
            tmp = Q_MAX;
        Q_new = 0;
        L_tmp = L_gain_code;                 /* L_gain_code in Q16 */


        while (L_tmp < 0x08000000L && Q_new < tmp)
        {
            L_tmp <<= 1;
            Q_new++;
        }
        gain_code = round(L_tmp);          /* scaled gain_code with Qnew */

        Scale_sig(exc + i_subfr - (PIT_MAX_G7222 + L_INTERPOL_G7222),
            PIT_MAX_G7222 + L_INTERPOL_G7222 + L_SUBFR_G7222, sub(Q_new, st->Q_old));
        st->Q_old = Q_new;


        /*----------------------------------------------------------*
         * Update parameters for the next subframe.                 *
         * - tilt of code: 0.0 (unvoiced) to 0.5 (voiced)           *
         *----------------------------------------------------------*/


        if (bfi == 0)
        {
            /* LTP-Lag history update */
            for (i = 4; i > 0; i--)
                st->lag_hist[i] = st->lag_hist[i - 1];
            st->lag_hist[0] = T0;

            st->old_T0 = T0;
            st->old_T0_frac = 0;             /* Remove fraction in case of BFI */
        }
        /* find voice factor in Q15 (1=voiced, -1=unvoiced) */

        memcpy( exc2, &exc[i_subfr], ( L_SUBFR_G7222) * sizeof(Word16));
        Scale_sig(exc2, L_SUBFR_G7222, -3);

        /* post processing of excitation elements */

        if (nb_bits <= NBBITS_9k)
        {
            pit_sharp = shl(gain_pit, 1);

            if (pit_sharp > 16384)
            {
                for (i = 0; i < L_SUBFR_G7222; i++)
                {
                    tmp = mult(exc2[i], pit_sharp);
                    L_tmp = L_mult(tmp, gain_pit);
                    L_tmp = L_shr(L_tmp, 1);
                    excp[i] = round(L_tmp);

                }
            }
        } else
        {
            pit_sharp = 0;
        }

        voice_fac = voice_factor(exc2, -3, gain_pit, code, gain_code, L_SUBFR_G7222);

        /* tilt of code for next subframe: 0.5=voiced, 0=unvoiced */

        st->tilt_code = add(shr(voice_fac, 2), 8192);

        /*-------------------------------------------------------*
         * - Find the total excitation.                          *
         * - Find synthesis speech corresponding to exc[].       *
         *-------------------------------------------------------*/

        memcpy( exc2, &exc[i_subfr], ( L_SUBFR_G7222) * sizeof(Word16));

        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            L_tmp = L_mult(code[i], gain_code);
            L_tmp = L_shl(L_tmp, 5);
            L_tmp = L_mac(L_tmp, exc[i + i_subfr], gain_pit);
            L_tmp = L_shl(L_tmp, 1);
            exc[i + i_subfr] = round(L_tmp);
        }

        /* find maximum value of excitation for next scaling */

        max = 1;
        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            tmp = abs_s(exc[i + i_subfr]);

            if (tmp > max)
                max = tmp;
        }

        /* tmp = scaling possible according to max value of excitation */
        st->Qsubfr[3] = st->Qsubfr[2];
        st->Qsubfr[2] = st->Qsubfr[1];
        st->Qsubfr[1] = st->Qsubfr[0];
        st->Qsubfr[0] = norm_s(max) + Q_new - 1;

        /*------------------------------------------------------------*
         * phase dispersion to enhance noise in low bit rate          *
         *------------------------------------------------------------*/

        /* L_gain_code in Q16 */
        L_Extract(L_gain_code, &gain_code, &gain_code_lo);

        if (nb_bits <= NBBITS_7k)
            j = 0;                         /* high dispersion for rate <= 7.5 kbit/s */
        else if (nb_bits <= NBBITS_9k)
            j = 1;                         /* low dispersion for rate <= 9.6 kbit/s */
        else
            j = 2;                         /* no dispersion for rate > 9.6 kbit/s */

        Phase_dispersion(gain_code, gain_pit, code, j, st->disp_mem);

        /*------------------------------------------------------------*
         * noise enhancer                                             *
         * ~~~~~~~~~~~~~~                                             *
         * - Enhance excitation on noise. (modify gain of code)       *
         *   If signal is noisy and LPC filter is stable, move gain   *
         *   of code 1.5 dB toward gain of code threshold.            *
         *   This decrease by 3 dB noise energy variation.            *
         *------------------------------------------------------------*/

        tmp = sub(16384, voice_fac >> 1);    /* 1=unvoiced, 0=voiced */
        fac = mult(stab_fac, tmp);

        L_tmp = L_gain_code;

        if (L_tmp < st->L_gc_thres)
        {
            L_tmp = L_add(L_tmp, Mpy_32_16(gain_code, gain_code_lo, 6226));

            if (L_sub(L_tmp, st->L_gc_thres) > 0)
            {
                L_tmp = st->L_gc_thres;
            }
        } else
        {
            L_tmp = Mpy_32_16(gain_code, gain_code_lo, 27536);

            if (L_sub(L_tmp, st->L_gc_thres) < 0)
            {
                L_tmp = st->L_gc_thres;
            }
        }
        st->L_gc_thres = L_tmp;

        L_gain_code = Mpy_32_16(gain_code, gain_code_lo, sub(32767, fac));
        L_Extract(L_tmp, &gain_code, &gain_code_lo);
        L_gain_code = L_add(L_gain_code, Mpy_32_16(gain_code, gain_code_lo, fac));

        /*------------------------------------------------------------*
         * pitch enhancer                                             *
         * ~~~~~~~~~~~~~~                                             *
         * - Enhance excitation on voice. (HP filtering of code)      *
         *   On voiced signal, filtering of code by a smooth fir HP   *
         *   filter to decrease energy of code in low frequency.      *
         *------------------------------------------------------------*/

        tmp = add(shr(voice_fac, 3), 4096);/* 0.25=voiced, 0=unvoiced */

        L_tmp = L_deposit_h(code[0]);
        L_tmp = L_msu(L_tmp, code[1], tmp);
        code2[0] = round(L_tmp);


        for (i = 1; i < L_SUBFR_G7222 - 1; i++)
        {
            L_tmp = L_deposit_h(code[i]);
            L_tmp = L_msu(L_tmp, code[i + 1], tmp);
            L_tmp = L_msu(L_tmp, code[i - 1], tmp);
            code2[i] = round(L_tmp);

        }

        L_tmp = L_deposit_h(code[L_SUBFR_G7222 - 1]);
        L_tmp = L_msu(L_tmp, code[L_SUBFR_G7222 - 2], tmp);
        code2[L_SUBFR_G7222 - 1] = round(L_tmp);


        /* build excitation */

        gain_code = round(L_shl(L_gain_code, Q_new));

        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            L_tmp = L_mult(code2[i], gain_code);
            L_tmp = L_shl(L_tmp, 5);
            L_tmp = L_mac(L_tmp, exc2[i], gain_pit);
            L_tmp = L_shl(L_tmp, 1);       /* saturation can occur here */
            exc2[i] = round(L_tmp);

        }

        if (nb_bits <= NBBITS_9k)
        {
            if (pit_sharp > 16384)
            {
                for (i = 0; i < L_SUBFR_G7222; i++)
                {
                    excp[i] = add(excp[i], exc2[i]);

                }
                agc2(exc2, excp);
            }
        }
        if (nb_bits <= NBBITS_7k)
        {
            j = shr(i_subfr, 6);
            for (i = 0; i < M_G7222; i++)
            {
                L_tmp = L_mult(isf_tmp[i], sub(32767, interpol_frac[j]));
                L_tmp = L_mac(L_tmp, isf[i], interpol_frac[j]);
                HfIsf[i] = round(L_tmp);
            }
        } else
        {
            memset(st->mem_syn_hf, 0, (M16k - M_G7222) * sizeof(Word16));
        }

        if (nb_bits >= NBBITS_24k)
        {
            corr_gain = Serial_parm(4, &prms);
            synthesis(p_Aq, exc2, Q_new, &synth16k[i_subfr * 5 / 4], corr_gain, HfIsf, nb_bits, newDTXState, st, bfi);
        } else
            synthesis(p_Aq, exc2, Q_new, &synth16k[i_subfr * 5 / 4], 0, HfIsf, nb_bits, newDTXState, st, bfi);

        p_Aq += (M_G7222 + 1);                   /* interpolated LPC parameters for next subframe */
    }

    /*--------------------------------------------------*
     * Update signal for next frame.                    *
     * -> save past of exc[].                           *
     * -> save pitch parameters.                        *
     *--------------------------------------------------*/

    memcpy( st->old_exc, &old_exc[L_FRAME_G7222], ( PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));

    Scale_sig(exc, L_FRAME_G7222, -Q_new);
    dtx_dec_activity_update(st->dtx_decSt, isf, exc);

    st->dtx_decSt->dtxGlobalState = newDTXState;

    st->prev_bfi = bfi;
}



/*-----------------------------------------------------*
 * Function synthesis()                                *
 *                                                     *
 * Synthesis of signal at 16kHz with HF extension.     *
 *                                                     *
 *-----------------------------------------------------*/

static void synthesis(
     Word16 Aq[],                          /* A(z)  : quantized Az               */
     Word16 exc[],                         /* (i)   : excitation at 12kHz        */
     Word16 Q_new,                         /* (i)   : scaling performed on exc   */
     Word16 synth16k[],                    /* (o)   : 16kHz synthesis signal     */
     Word16 prms,                          /* (i)   : parameter                  */
     Word16 HfIsf[],
     Word16 nb_bits,
     Word16 newDTXState,
     Decoder_State * st,                   /* (i/o) : State structure            */
     Word16 bfi                            /* (i)   : bad frame indicator        */
)
{
    Word16 i, fac, tmp, exp;
    Word16 ener, exp_ener;
    Word32 L_tmp;

    Word16 synth_hi[M_G7222 + L_SUBFR_G7222], synth_lo[M_G7222 + L_SUBFR_G7222];
    Word16 synth[L_SUBFR_G7222];
    Word16 HF[L_SUBFR16k];                 /* High Frequency vector      */
    Word16 Ap[M16k + 1];
    Word16 HfA[M16k + 1];
    Word16 gain1, gain2;

    /*------------------------------------------------------------*
     * speech synthesis                                           *
     * ~~~~~~~~~~~~~~~~                                           *
     * - Find synthesis speech corresponding to exc2[].           *
     * - Perform fixed deemphasis and hp 50hz filtering.          *
     * - Oversampling from 12.8kHz to 16kHz.                      *
     *------------------------------------------------------------*/

    memcpy( synth_hi, st->mem_syn_hi, sizeof st->mem_syn_hi);
    memcpy( synth_lo, st->mem_syn_lo, sizeof st->mem_syn_lo);

    Syn_filt_32(Aq, exc, Q_new, synth_hi + M_G7222, synth_lo + M_G7222);

    memcpy( st->mem_syn_hi, synth_hi + L_SUBFR_G7222, sizeof st->mem_syn_hi);
    memcpy( st->mem_syn_lo, synth_lo + L_SUBFR_G7222, sizeof st->mem_syn_lo);

    Deemph_32(synth_hi + M_G7222, synth_lo + M_G7222, synth, &st->mem_deemph);

    HP50_12k8(synth, L_SUBFR_G7222, st->mem_sig_out);

    Oversamp_16k(synth, synth16k, st->mem_oversamp);

    /*------------------------------------------------------*
    * HF noise synthesis                                   *
    * ~~~~~~~~~~~~~~~~~~                                   *
    * - Generate HF noise between 5.5 and 7.5 kHz.         *
    * - Set energy of noise according to synthesis tilt.   *
    *     tilt > 0.8 ==> - 14 dB (voiced)                  *
    *     tilt   0.5 ==> - 6 dB  (voiced or noise)         *
    *     tilt < 0.0 ==>   0 dB  (noise)                   *
    *------------------------------------------------------*/

    /* generate white noise vector */
    for (i = 0; i < L_SUBFR16k; i++)
        HF[i] = Random(&(st->seed2)) >> 3;

    /* energy of excitation */
    Scale_sig(exc, L_SUBFR_G7222, -3);
    Q_new -= 3;

    ener = extract_h(Dot_product12(exc, exc, L_SUBFR_G7222, &exp_ener));
    exp_ener -= 2 * Q_new;

    /* set energy of white noise to energy of excitation */

    tmp = extract_h(Dot_product12(HF, HF, L_SUBFR16k, &exp));

    if (tmp > ener)
    {
        tmp >>= 1;                 /* Be sure tmp < ener */
        ++exp;
    }
    L_tmp = L_deposit_h(div_s(tmp, ener)); /* result is normalized */
    exp -= exp_ener;
    Isqrt_n(&L_tmp, &exp);
    L_tmp = L_shl(L_tmp, exp + 1);     /* L_tmp x 2, L_tmp in Q31 */
    tmp = extract_h(L_tmp);                /* tmp = 2 x sqrt(ener_exc/ener_hf) */
    for (i = 0; i < L_SUBFR16k; i++)
        HF[i] = mult(HF[i], tmp);

    /* find tilt of synthesis speech (tilt: 1=voiced, -1=unvoiced) */

    HP400_12k8(synth, L_SUBFR_G7222, st->mem_hp400);

    L_tmp = 1L;
    for (i = 0; i < L_SUBFR_G7222; i++)
        L_tmp = L_mac(L_tmp, synth[i], synth[i]);

    exp = norm_l(L_tmp);
    ener = extract_h(L_tmp << exp);   /* ener = r[0] */

    L_tmp = 1L;
    for (i = 1; i < L_SUBFR_G7222; i++)
        L_tmp = L_mac(L_tmp, synth[i], synth[i - 1]);

    tmp = extract_h(L_shl(L_tmp, exp));    /* tmp = r[1] */
    if (tmp > 0)
    {
        fac = div_s(tmp, ener);
    } else
    {
        fac = 0;
    }

    /* modify energy of white noise according to synthesis tilt */
    gain1 = 32767 - fac;
    gain2 = shl((gain1 * 20480) >> 15, 1);

    if (st->vad_hist > 0)
        tmp = (32767 * gain2) >> 15;
    else
        tmp = (32767 * gain1) >> 15;

    if (tmp != 0)
        ++tmp;
    if (tmp < 3277)
        tmp = 3277;                        /* 0.1 in Q15 */

    if ((nb_bits >= NBBITS_24k) && (bfi == 0))
    {
        /* HF correction gain */
        const Word16 HF_corr_gain = HP_gain[prms];

        /* HF gain */
        for (i = 0; i < L_SUBFR16k; i++)
            HF[i] = shl(mult(HF[i], HF_corr_gain), 1);
    } else
    {
        for (i = 0; i < L_SUBFR16k; i++)
            HF[i] = mult(HF[i], tmp);
    }

    if ((nb_bits <= NBBITS_7k) && (newDTXState == SPEECH))
    {
        Isf_Extrapolation(HfIsf);
        Isp_Az(HfIsf, HfA, M16k, 0);

        Weight_a(HfA, Ap, 29491, M16k);    /* fac=0.9 */
        g722_2_Syn_filt(Ap, M16k, HF, HF, L_SUBFR16k, st->mem_syn_hf, 1);
    } else
    {
        /* synthesis of noise: 4.8kHz..5.6kHz --> 6kHz..7kHz */
        Weight_a(Aq, Ap, 19661, M_G7222);        /* fac=0.6 */
        g722_2_Syn_filt(Ap, M_G7222, HF, HF, L_SUBFR16k, st->mem_syn_hf + (M16k - M_G7222), 1);
    }

    /* noise High Pass filtering (1ms of delay) */
    Filt_6k_7k(HF, st->mem_hf);

    if (nb_bits >= NBBITS_24k)
    {
        /* Low Pass filtering (7 kHz) */
        Filt_7k(HF, st->mem_hf3);
    }
    /* add filtered HF noise to speech synthesis */
    for (i = 0; i < L_SUBFR16k; i++)
        synth16k[i] = add(synth16k[i], HF[i]);
}
