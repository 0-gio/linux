/*------------------------------------------------------------------------*
 *                         COD_MAIN.C                                     *
 *------------------------------------------------------------------------*
 * Performs the main encoder routine                                      *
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
#include "g722_2_math_op.h"
#include "g722_2_cnst.h"
#include "g722_2_acelp.h"
#include "g722_2_cod_main.h"
#include "g722_2_bits.h"

#include "g722_2_main.h"

#include "g722_2_ham_wind.tab"

/* LPC interpolation coef {0.45, 0.8, 0.96, 1.0}; in Q15 */
static const Word16 interpol_frac[NB_SUBFR] = {14746, 26214, 31457, 32767};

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

/* High Band encoding */
static const Word16 HP_gain[16] =
{
   3624, 4673, 5597, 6479, 7425, 8378, 9324, 10264,
   11210, 12206, 13391, 14844, 16770, 19655, 24289, 32728
};

static Word16 synthesis(
     Word16 Aq[],                          /* A(z)  : quantized Az               */
     Word16 exc[],                         /* (i)   : excitation at 12kHz        */
     Word16 Q_new,                         /* (i)   : scaling performed on exc   */
     Word16 synth16k[],                    /* (o)   : 16kHz synthesis signal     */
     Coder_State * st                      /* (i/o) : State structure            */
);

static void Scale_sig_1(
     Word16 *x,                            /* (i/o) : signal to scale               */
     Word16 exp                            /* (i)   : exponent: x = round(x << exp) */
)
{
    *x = round(L_shl(*x, 16 + exp));    /* saturation can occur here */
}

/*-----------------------------------------------------------------*
 *   Funtion  init_coder                                           *
 *            ~~~~~~~~~~                                           *
 *   ->Initialization of variables for the coder section.          *
 *-----------------------------------------------------------------*/

void Init_coder(void **spe_state)
{
    Coder_State *st;

    *spe_state = NULL;

    /*-------------------------------------------------------------------------*
     * Memory allocation for coder state.                                      *
     *-------------------------------------------------------------------------*/

    if ((st = (Coder_State *) malloc(sizeof(Coder_State))) == NULL)
    {
        printf("Can not malloc Coder_State structure!\n");
        return;
    }
    st->vadSt = NULL;
    st->dtx_encSt = NULL;

    wb_vad_init(&(st->vadSt));
    dtx_enc_init(&(st->dtx_encSt), isf_init);

    Reset_encoder((void *) st, 1);

    *spe_state = (void *) st;

    return;
}


void Reset_encoder(void *st, Word16 reset_all)
{
    Word16 i;

    Coder_State *cod_state;

    cod_state = (Coder_State *) st;

    memset(cod_state->old_exc, 0, (PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));
    memset(cod_state->mem_syn, 0, M_G7222 * sizeof(Word16));
    memset(cod_state->past_isfq, 0, M_G7222 * sizeof(Word16));

    cod_state->mem_w0 = 0;
    cod_state->tilt_code = 0;
    cod_state->first_frame = 1;

    Init_gp_clip(cod_state->gp_clip);

    cod_state->L_gc_thres = 0;

    if (reset_all != 0)
    {
        /* Static vectors to zero */

        memset(cod_state->old_speech, 0, (L_TOTAL_G7222 - L_FRAME_G7222) * sizeof(Word16));
        memset(cod_state->old_wsp, 0, (PIT_MAX_G7222 / OPL_DECIM) * sizeof(Word16));
        memset(cod_state->mem_decim2, 0, 3 * sizeof(Word16));

        /* routines initialization */

        Init_Decim_12k8(cod_state->mem_decim);
        memset(cod_state->mem_sig_in, 0, sizeof cod_state->mem_sig_in);
        Init_Levinson(cod_state->mem_levinson);
        Init_Q_gain2(cod_state->qua_gain);
        Init_Hp_wsp(cod_state->hp_wsp_mem);

        /* isp initialization */

        memcpy( cod_state->ispold, isp_init, ( M_G7222) * sizeof(Word16));
        memcpy( cod_state->ispold_q, isp_init, ( M_G7222) * sizeof(Word16));

        /* variable initialization */

        cod_state->mem_preemph = 0;
        cod_state->mem_wsp = 0;
        cod_state->Q_old = 15;
        cod_state->Q_max[0] = 15;
        cod_state->Q_max[1] = 15;
        cod_state->old_wsp_max = 0;
        cod_state->old_wsp_shift = 0;

        /* pitch ol initialization */

        cod_state->old_T0_med = 40;
        cod_state->ol_gain = 0;
        cod_state->ada_w = 0;
        cod_state->ol_wght_flg = 0;
        for (i = 0; i < 5; i++)
        {
            cod_state->old_ol_lag[i] = 40;
        }
        memset(cod_state->old_hp_wsp, 0, ((L_FRAME_G7222 / 2) / OPL_DECIM + (PIT_MAX_G7222 / OPL_DECIM)) * sizeof(Word16));

        memset(cod_state->mem_syn_hf, 0, sizeof cod_state->mem_syn_hf);
        memset(cod_state->mem_syn_hi, 0, sizeof cod_state->mem_syn_hi);
        memset(cod_state->mem_syn_lo, 0, sizeof cod_state->mem_syn_lo);

        memset(cod_state->mem_sig_out, 0, sizeof cod_state->mem_sig_out);
        memset(cod_state->mem_hf, 0, sizeof cod_state->mem_hf);
        memset(cod_state->mem_hp400, 0, sizeof cod_state->mem_hp400);

        memcpy( cod_state->isfold, isf_init, ( M_G7222) * sizeof(Word16));

        cod_state->mem_deemph = 0;

        cod_state->seed2 = 21845;

        memset(cod_state->mem_hf2, 0, sizeof cod_state->mem_hf2);
        cod_state->gain_alpha = 32767;

        cod_state->vad_hist = 0;

        wb_vad_reset(cod_state->vadSt);
        dtx_enc_reset(cod_state->dtx_encSt, isf_init);
    }
    return;
}

void Close_coder(void *spe_state)
{
    wb_vad_exit(&(((Coder_State *) spe_state)->vadSt));
    dtx_enc_exit(&(((Coder_State *) spe_state)->dtx_encSt));
    free(spe_state);
}

static void Autocorr(
     Word16 x[],                           /* (i)    : Input signal                      */
     Word16 r_h[],                         /* (o) Q15: Autocorrelations  (msb)           */
     Word16 r_l[]                          /* (o)    : Autocorrelations  (lsb)           */
)
{
    Word16 i, norm, shift, y[L_WINDOW_G7222];
    Word32 L_sum;

    /* Windowing of signal */

    for (i = 0; i < L_WINDOW_G7222; i++)
        y[i] = mult_r(x[i], window[i]);

    /* calculate energy of signal */

    L_sum = L_deposit_h(16);               /* sqrt(256), avoid overflow after rounding */
    for (i = 0; i < L_WINDOW_G7222; i++)
        L_sum = L_add(L_sum, (y[i] * y[i]) >> 7);

    /* scale signal to avoid overflow in autocorrelation */

    norm = norm_l_p(L_sum);
    shift = 4 - (norm >> 1);
    if (shift > 0) {
        for (i = 0; i < L_WINDOW_G7222; i++)
            y[i] = shr_r(y[i], shift);
    }

    /* Compute and normalize r[0] */

    L_sum = 1;
    for (i = 0; i < L_WINDOW_G7222; i++)
        L_sum = L_mac(L_sum, y[i], y[i]);

    norm = norm_l_p(L_sum);
    L_Extract(L_sum << norm, &r_h[0], &r_l[0]);    /* Put in DPF format (see oper_32b) */

    /* Compute r[1] to r[m] */

    for (i = 1; i <= M_G7222; i++)
    {
        Word16 j;
        L_sum = 0;
        for (j = 0; j < L_WINDOW_G7222 - i; j++)
            L_sum = L_mac(L_sum, y[j], y[j + i]);

        L_Extract(L_shl(L_sum, norm), &r_h[i], &r_l[i]);
    }
}

/*-----------------------------------------------------------------*
 *   Funtion  coder                                                *
 *            ~~~~~                                                *
 *   ->Main coder routine.                                         *
 *                                                                 *
 *-----------------------------------------------------------------*/

void coder(
     Word16 * mode,                        /* input :  used mode                             */
     Word16 speech16k[],                   /* input :  320 new speech samples (at 16 kHz)    */
     Word16 prms[],                        /* output:  output parameters                     */
     Word16 * ser_size,                    /* output:  bit rate of the used mode             */
     void *spe_state,                      /* i/o   :  State structure                       */
     Word16 allow_dtx                      /* input :  DTX ON/OFF                            */
)
{

    /* Coder states */
    Coder_State *st;

    /* Speech vector */
    Word16 old_speech[L_TOTAL_G7222];
    Word16 *new_speech, *speech, *p_window;

    /* Weighted speech vector */
    Word16 old_wsp[L_FRAME_G7222 + (PIT_MAX_G7222 / OPL_DECIM)];
    Word16 *wsp;

    /* Excitation vector */
    Word16 old_exc[(L_FRAME_G7222 + 1) + PIT_MAX_G7222 + L_INTERPOL_G7222];
    Word16 *exc;

    /* LPC coefficients */

    Word16 r_h[M_G7222 + 1], r_l[M_G7222 + 1];         /* Autocorrelations of windowed speech  */
    Word16 rc[M_G7222];                          /* Reflection coefficients.             */
    Word16 Ap[M_G7222 + 1];                      /* A(z) with spectral expansion         */
    Word16 ispnew[M_G7222];                      /* immittance spectral pairs at 4nd sfr */
    Word16 ispnew_q[M_G7222];                    /* quantized ISPs at 4nd subframe       */
    Word16 isf[M_G7222];                         /* ISF (frequency domain) at 4nd sfr    */
    Word16 *p_A, *p_Aq;                    /* ptr to A(z) for the 4 subframes      */
    Word16 A[NB_SUBFR * (M_G7222 + 1)];          /* A(z) unquantized for the 4 subframes */
    Word16 Aq[NB_SUBFR * (M_G7222 + 1)];         /* A(z)   quantized for the 4 subframes */

    /* Other vectors */

    Word16 xn[L_SUBFR_G7222];                    /* Target vector for pitch search     */
    Word16 xn2[L_SUBFR_G7222];                   /* Target vector for codebook search  */
    Word16 dn[L_SUBFR_G7222];                    /* Correlation between xn2 and h1     */
    Word16 cn[L_SUBFR_G7222];                    /* Target vector in residual domain   */

    Word16 h1[L_SUBFR_G7222];                    /* Impulse response vector            */
    Word16 h2[L_SUBFR_G7222];                    /* Impulse response vector            */
    Word16 code[L_SUBFR_G7222];                  /* Fixed codebook excitation          */
    Word16 y1[L_SUBFR_G7222];                    /* Filtered adaptive excitation       */
    Word16 y2[L_SUBFR_G7222];                    /* Filtered adaptive excitation       */
    Word16 error[M_G7222 + L_SUBFR_G7222];             /* error of quantization              */
    Word16 synth[L_SUBFR_G7222];                 /* 12.8kHz synthesis vector           */
    Word16 exc2[L_FRAME_G7222];                  /* excitation vector                  */
    Word16 buf[L_FRAME_G7222];                   /* VAD buffer                         */

    /* Scalars */

    Word16 i, j, i_subfr, select, pit_flag, clip_gain, vad_flag;
    Word16 codec_mode;
    Word16 T_op, T_op2, T0, T0_min, T0_max, T0_frac, index;
    Word16 gain_pit, gain_code, g_coeff[4], g_coeff2[4];
    Word16 tmp, gain1, gain2, exp, Q_new, mu, shift, max;
    Word16 voice_fac;
    Word16 indice[8];

    Word32 L_tmp, L_gain_code, L_max;

    Word16 code2[L_SUBFR_G7222];                 /* Fixed codebook excitation  */
    Word16 stab_fac, fac, gain_code_lo;

    Word16 corr_gain;

    st = (Coder_State *) spe_state;

    *ser_size = nb_of_bits[*mode];
    codec_mode = *mode;

    /*--------------------------------------------------------------------------*
     *          Initialize pointers to speech vector.                           *
     *                                                                          *
     *                                                                          *
     *                    |-------|-------|-------|-------|-------|-------|     *
     *                     past sp   sf1     sf2     sf3     sf4    L_NEXT_G7222      *
     *                    <-------  Total speech buffer (L_TOTAL_G7222)   ------>     *
     *              old_speech                                                  *
     *                    <-------  LPC analysis window (L_WINDOW_G7222)  ------>     *
     *                    |       <-- present frame (L_FRAME_G7222) ---->             *
     *                   p_window |       <----- new speech (L_FRAME_G7222) ---->     *
     *                            |       |                                     *
     *                          speech    |                                     *
     *                                 new_speech                               *
     *--------------------------------------------------------------------------*/

    new_speech = old_speech + L_TOTAL_G7222 - L_FRAME_G7222 - L_FILT;         /* New speech     */
    speech = old_speech + L_TOTAL_G7222 - L_FRAME_G7222 - L_NEXT_G7222;     /* Present frame  */
    p_window = old_speech + L_TOTAL_G7222 - L_WINDOW_G7222;

    exc = old_exc + PIT_MAX_G7222 + L_INTERPOL_G7222;
    wsp = old_wsp + (PIT_MAX_G7222 / OPL_DECIM);

    /* copy coder memory state into working space (internal memory for DSP) */

    memcpy( old_speech, st->old_speech, ( L_TOTAL_G7222 - L_FRAME_G7222) * sizeof(Word16));
    memcpy( old_wsp, st->old_wsp, ( PIT_MAX_G7222 / OPL_DECIM) * sizeof(Word16));
    memcpy( old_exc, st->old_exc, ( PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));

    /*---------------------------------------------------------------*
     * Down sampling signal from 16kHz to 12.8kHz                    *
     * -> The signal is extended by L_FILT samples (padded to zero)  *
     * to avoid additional delay (L_FILT samples) in the coder.      *
     * The last L_FILT samples are approximated after decimation and *
     * are used (and windowed) only in autocorrelations.             *
     *---------------------------------------------------------------*/

    Decim_12k8(speech16k, L_FRAME16k, new_speech, st->mem_decim);

    /* last L_FILT samples for autocorrelation window */
    memcpy( code, st->mem_decim, ( 2 * L_FILT16k) * sizeof(Word16));
    memset(error, 0, L_FILT16k * sizeof(Word16));            /* set next sample to zero */
    Decim_12k8(error, L_FILT16k, new_speech + L_FRAME_G7222, code);

    /*---------------------------------------------------------------*
     * Perform 50Hz HP filtering of input signal.                    *
     *---------------------------------------------------------------*/

    HP50_12k8(new_speech, L_FRAME_G7222, st->mem_sig_in);

    /* last L_FILT samples for autocorrelation window */
    memcpy( code, st->mem_sig_in, ( 6) * sizeof(Word16));
    HP50_12k8(new_speech + L_FRAME_G7222, L_FILT, code);

    /*---------------------------------------------------------------*
     * Perform fixed preemphasis through 1 - g z^-1                  *
     * Scale signal to get maximum of precision in filtering         *
     *---------------------------------------------------------------*/

    mu = shr(PREEMPH_FAC, 1);              /* Q15 --> Q14 */

    /* get max of new preemphased samples (L_FRAME_G7222+L_FILT) */

    L_tmp = L_mult(new_speech[0], 16384);
    L_tmp = L_msu(L_tmp, st->mem_preemph, mu);
    L_max = L_abs(L_tmp);

    for (i = 1; i < L_FRAME_G7222 + L_FILT; i++)
    {
        L_tmp = L_mult(new_speech[i], 16384);
        L_tmp = L_msu(L_tmp, new_speech[i - 1], mu);
        L_tmp = L_abs(L_tmp);

        if (L_sub(L_tmp, L_max) > (Word32) 0)
        {
            L_max = L_tmp;
        }
    }

    /* get scaling factor for new and previous samples */
    /* limit scaling to Q_MAX to keep dynamic for ringing in low signal */
    /* limit scaling to Q_MAX also to avoid a[0]<1 in syn_filt_32 */
    tmp = extract_h(L_max);

    if (tmp == 0)
    {
        shift = Q_MAX;
    } else
    {
        shift = sub(norm_s(tmp), 1);

        if (shift < 0)
        {
            shift = 0;
        }

        if (sub(shift, Q_MAX) > 0)
        {
            shift = Q_MAX;
        }
    }
    Q_new = shift;

    if (sub(Q_new, st->Q_max[0]) > 0)
    {
        Q_new = st->Q_max[0];
    }

    if (sub(Q_new, st->Q_max[1]) > 0)
    {
        Q_new = st->Q_max[1];
    }
    exp = sub(Q_new, st->Q_old);
    st->Q_old = Q_new;
    st->Q_max[1] = st->Q_max[0];
    st->Q_max[0] = shift;

    /* preemphasis with scaling (L_FRAME_G7222+L_FILT) */

    tmp = new_speech[L_FRAME_G7222 - 1];

    for (i = L_FRAME_G7222 + L_FILT - 1; i > 0; i--)
    {
        L_tmp = L_mult(new_speech[i], 16384);
        L_tmp = L_msu(L_tmp, new_speech[i - 1], mu);
        L_tmp = L_shl(L_tmp, Q_new);
        new_speech[i] = round(L_tmp);
    }

    L_tmp = L_mult(new_speech[0], 16384);
    L_tmp = L_msu(L_tmp, st->mem_preemph, mu);
    L_tmp = L_shl(L_tmp, Q_new);
    new_speech[0] = round(L_tmp);

    st->mem_preemph = tmp;

    /* scale previous samples and memory */

    Scale_sig(old_speech, L_TOTAL_G7222 - L_FRAME_G7222 - L_FILT, exp);
    Scale_sig(old_exc, PIT_MAX_G7222 + L_INTERPOL_G7222, exp);

    Scale_sig(st->mem_syn, M_G7222, exp);
    Scale_sig(st->mem_decim2, 3, exp);
    Scale_sig_1(&(st->mem_wsp), exp);
    Scale_sig_1(&(st->mem_w0), exp);

    /*------------------------------------------------------------------------*
     *  Call VAD                                                              *
     *  Preemphesis scale down signal in low frequency and keep dynamic in HF.*
     *  Vad work slightly in futur (new_speech = speech + L_NEXT_G7222 - L_FILT).   *
     *------------------------------------------------------------------------*/

    memcpy( buf, new_speech, ( L_FRAME_G7222) * sizeof(Word16));

    Scale_sig(buf, L_FRAME_G7222, 1 - Q_new);

    vad_flag = wb_vad(st->vadSt, buf);
    if (vad_flag == 0)
    {
        ++st->vad_hist;
    } else
    {
        st->vad_hist = 0;
    }

    /* DTX processing */

    if (allow_dtx != 0)
    {
        /* Note that mode may change here */
        tx_dtx_handler(st->dtx_encSt, vad_flag, mode);
        *ser_size = nb_of_bits[*mode];
    }


    if (sub(*mode, MRDTX) != 0)
    {
        Parm_serial(vad_flag, 1, &prms);
    }
    /*------------------------------------------------------------------------*
     *  Perform LPC analysis                                                  *
     *  ~~~~~~~~~~~~~~~~~~~~                                                  *
     *   - autocorrelation + lag windowing                                    *
     *   - g722_2_Levinson-durbin algorithm to find a[]                              *
     *   - convert a[] to isp[]                                               *
     *   - convert isp[] to isf[] for quantization                            *
     *   - quantize and code the isf[]                                        *
     *   - convert isf[] to isp[] for interpolation                           *
     *   - find the interpolated ISPs and convert to a[] for the 4 subframes  *
     *------------------------------------------------------------------------*/

    /* LP analysis centered at 4nd subframe */
    Autocorr(p_window, r_h, r_l);       /* Autocorrelations */
    Lag_window(r_h, r_l);                  /* Lag windowing    */
    g722_2_Levinson(r_h, r_l, A, rc, st->mem_levinson);        /* g722_2_Levinson Durbin  */
    Az_isp(A, ispnew, st->ispold);         /* From A(z) to ISP */

    /* Find the interpolated ISPs and convert to a[] for all subframes */
    Int_isp(st->ispold, ispnew, interpol_frac, A);

    /* update ispold[] for the next frame */
    memcpy( st->ispold, ispnew, ( M_G7222) * sizeof(Word16));

    /* Convert ISPs to frequency domain 0..6400 */
    Isp_isf(ispnew, isf, M_G7222);

    /* check resonance for pitch clipping algorithm */
    Gp_clip_test_isf(isf, st->gp_clip);

    /*----------------------------------------------------------------------*
     *  Perform PITCH_OL analysis                                           *
     *  ~~~~~~~~~~~~~~~~~~~~~~~~~                                           *
     * - Find the residual res[] for the whole speech frame                 *
     * - Find the weighted input speech wsp[] for the whole speech frame    *
     * - scale wsp[] to avoid overflow in pitch estimation                  *
     * - Find open loop pitch lag for whole speech frame                    *
     *----------------------------------------------------------------------*/

    p_A = A;
    for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
    {
        Weight_a(p_A, Ap, GAMMA1, M_G7222);
        g722_2_Residu(Ap, &speech[i_subfr], &wsp[i_subfr], L_SUBFR_G7222);
        p_A += (M_G7222 + 1);
    }
    Deemph2(wsp, L_FRAME_G7222, &(st->mem_wsp));

    /* find maximum value on wsp[] for 12 bits scaling */
    max = 0;
    for (i = 0; i < L_FRAME_G7222; i++)
    {
        tmp = abs_s(wsp[i]);

        if (sub(tmp, max) > 0)
        {
            max = tmp;
        }
    }
    tmp = st->old_wsp_max;

    if (sub(max, tmp) > 0)
    {
        tmp = max;                         /* tmp = max(wsp_max, old_wsp_max) */

    }
    st->old_wsp_max = max;

    shift = sub(norm_s(tmp), 3);

    if (shift > 0)
        shift = 0;                         /* shift = 0..-3 */

    /* decimation of wsp[] to search pitch in LF and to reduce complexity */
    LP_Decim2(wsp, L_FRAME_G7222, st->mem_decim2);

    /* scale wsp[] in 12 bits to avoid overflow */
    Scale_sig(wsp, L_FRAME_G7222 / OPL_DECIM, shift);

    /* scale old_wsp (warning: exp must be Q_new-Q_old) */
    exp = add(exp, sub(shift, st->old_wsp_shift));
    st->old_wsp_shift = shift;
    Scale_sig(old_wsp, PIT_MAX_G7222 / OPL_DECIM, exp);
    Scale_sig(st->old_hp_wsp, PIT_MAX_G7222 / OPL_DECIM, exp);
    scale_mem_Hp_wsp(st->hp_wsp_mem, exp);

    /* Find open loop pitch lag for whole speech frame */


    if (sub(*ser_size, NBBITS_7k) == 0)
    {
        /* Find open loop pitch lag for whole speech frame */
        T_op = Pitch_med_ol(wsp, PIT_MIN_G7222 / OPL_DECIM, PIT_MAX_G7222 / OPL_DECIM,
            L_FRAME_G7222 / OPL_DECIM, st->old_T0_med, &(st->ol_gain), st->hp_wsp_mem, st->old_hp_wsp, st->ol_wght_flg);
    } else
    {
        /* Find open loop pitch lag for first 1/2 frame */
        T_op = Pitch_med_ol(wsp, PIT_MIN_G7222 / OPL_DECIM, PIT_MAX_G7222 / OPL_DECIM,
            (L_FRAME_G7222 / 2) / OPL_DECIM, st->old_T0_med, &(st->ol_gain), st->hp_wsp_mem, st->old_hp_wsp, st->ol_wght_flg);
    }


    if (sub(st->ol_gain, 19661) > 0)       /* 0.6 in Q15 */
    {
        st->old_T0_med = Med_olag(T_op, st->old_ol_lag);
        st->ada_w = 32767;
    } else
    {
        st->ada_w = mult(st->ada_w, 29491);
    }


    if (sub(st->ada_w, 26214) < 0)
        st->ol_wght_flg = 0;
    else
        st->ol_wght_flg = 1;

    wb_vad_tone_detection(st->vadSt, st->ol_gain);

    T_op *= OPL_DECIM;


    if (sub(*ser_size, NBBITS_7k) != 0)
    {
        /* Find open loop pitch lag for second 1/2 frame */
        T_op2 = Pitch_med_ol(wsp + ((L_FRAME_G7222 / 2) / OPL_DECIM), PIT_MIN_G7222 / OPL_DECIM, PIT_MAX_G7222 / OPL_DECIM,
            (L_FRAME_G7222 / 2) / OPL_DECIM, st->old_T0_med, &(st->ol_gain), st->hp_wsp_mem, st->old_hp_wsp, st->ol_wght_flg);


        if (sub(st->ol_gain, 19661) > 0)   /* 0.6 in Q15 */
        {
            st->old_T0_med = Med_olag(T_op2, st->old_ol_lag);
            st->ada_w = 32767;
        } else
        {
            st->ada_w = mult(st->ada_w, 29491);
        }


        if (sub(st->ada_w, 26214) < 0)
            st->ol_wght_flg = 0;
        else
            st->ol_wght_flg = 1;

        wb_vad_tone_detection(st->vadSt, st->ol_gain);

        T_op2 *= OPL_DECIM;

    } else
    {
        T_op2 = T_op;
    }


    /*----------------------------------------------------------------------*
     *                              DTX-CNG                                 *
     *----------------------------------------------------------------------*/


    if (sub(*mode, MRDTX) == 0)            /* CNG mode */
    {
        /* Buffer isf's and energy */
        g722_2_Residu(&A[3 * (M_G7222 + 1)], speech, exc, L_FRAME_G7222);

        for (i = 0; i < L_FRAME_G7222; i++)
        {
            exc2[i] = shr(exc[i], Q_new);
        }

        L_tmp = 0;
        for (i = 0; i < L_FRAME_G7222; i++)
            L_tmp = L_mac(L_tmp, exc2[i], exc2[i]);
        L_tmp = L_shr(L_tmp, 1);

        dtx_buffer(st->dtx_encSt, isf, L_tmp, codec_mode);

        /* Quantize and code the ISFs */
        dtx_enc(st->dtx_encSt, isf, exc2, &prms);

        /* Convert ISFs to the cosine domain */
        Isf_isp(isf, ispnew_q, M_G7222);
        Isp_Az(ispnew_q, Aq, M_G7222, 0);

        for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
        {
            corr_gain = synthesis(Aq, &exc2[i_subfr], 0, &speech16k[i_subfr * 5 / 4], st);
        }
        memcpy( st->isfold, isf, ( M_G7222) * sizeof(Word16));


        /* reset speech coder memories */
        Reset_encoder(st, 0);

        /*--------------------------------------------------*
         * Update signal for next frame.                    *
         * -> save past of speech[] and wsp[].              *
         *--------------------------------------------------*/

        memcpy( st->old_speech, &old_speech[L_FRAME_G7222], ( L_TOTAL_G7222 - L_FRAME_G7222) * sizeof(Word16));
        memcpy( st->old_wsp, &old_wsp[L_FRAME_G7222 / OPL_DECIM], ( PIT_MAX_G7222 / OPL_DECIM) * sizeof(Word16));

        return;
    }
    /*----------------------------------------------------------------------*
     *                               ACELP                                  *
     *----------------------------------------------------------------------*/

    /* Quantize and code the ISFs */


    if (sub(*ser_size, NBBITS_7k) <= 0)
    {
        Qpisf_2s_36b(isf, isf, st->past_isfq, indice, 4);

        Parm_serial(indice[0], 8, &prms);
        Parm_serial(indice[1], 8, &prms);
        Parm_serial(indice[2], 7, &prms);
        Parm_serial(indice[3], 7, &prms);
        Parm_serial(indice[4], 6, &prms);
    } else
    {
        Qpisf_2s_46b(isf, isf, st->past_isfq, indice, 4);

        Parm_serial(indice[0], 8, &prms);
        Parm_serial(indice[1], 8, &prms);
        Parm_serial(indice[2], 6, &prms);
        Parm_serial(indice[3], 7, &prms);
        Parm_serial(indice[4], 7, &prms);
        Parm_serial(indice[5], 5, &prms);
        Parm_serial(indice[6], 5, &prms);
    }

    /* Check stability on isf : distance between old isf and current isf */

    L_tmp = 0;
    for (i = 0; i < M_G7222 - 1; i++)
    {
        tmp = sub(isf[i], st->isfold[i]);
        L_tmp = L_mac(L_tmp, tmp, tmp);
    }

    tmp = extract_h(L_shl(L_tmp, 8));      /* saturation can occur here */

    tmp = mult(tmp, 26214);                /* tmp = L_tmp*0.8/256 */
    tmp = sub(20480, tmp);                 /* 1.25 - tmp (in Q14) */

    stab_fac = shl(tmp, 1);                /* saturation can occur here */


    if (stab_fac < 0)
    {
        stab_fac = 0;
    }
    memcpy( st->isfold, isf, ( M_G7222) * sizeof(Word16));

    /* Convert ISFs to the cosine domain */
    Isf_isp(isf, ispnew_q, M_G7222);


    if (st->first_frame != 0)
    {
        st->first_frame = 0;
        memcpy( st->ispold_q, ispnew_q, ( M_G7222) * sizeof(Word16));
    }
    /* Find the interpolated ISPs and convert to a[] for all subframes */

    Int_isp(st->ispold_q, ispnew_q, interpol_frac, Aq);

    /* update ispold[] for the next frame */
    memcpy( st->ispold_q, ispnew_q, ( M_G7222) * sizeof(Word16));

    p_Aq = Aq;
    for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
    {
        g722_2_Residu(p_Aq, &speech[i_subfr], &exc[i_subfr], L_SUBFR_G7222);
        p_Aq += (M_G7222 + 1);
    }

    /* Buffer isf's and energy for dtx on non-speech frame */


    if (vad_flag == 0)
    {
        for (i = 0; i < L_FRAME_G7222; i++)
        {
            exc2[i] = shr(exc[i], Q_new);
        }
        L_tmp = 0;
        for (i = 0; i < L_FRAME_G7222; i++)
            L_tmp = L_mac(L_tmp, exc2[i], exc2[i]);
        L_tmp = L_shr(L_tmp, 1);

        dtx_buffer(st->dtx_encSt, isf, L_tmp, codec_mode);
    }
    /* range for closed loop pitch search in 1st subframe */

    T0_min = sub(T_op, 8);

    if (sub(T0_min, PIT_MIN_G7222) < 0)
    {
        T0_min = PIT_MIN_G7222;
    }
    T0_max = add(T0_min, 15);

    if (sub(T0_max, PIT_MAX_G7222) > 0)
    {
        T0_max = PIT_MAX_G7222;
        T0_min = sub(T0_max, 15);
    }
    /*------------------------------------------------------------------------*
     *          Loop for every subframe in the analysis frame                 *
     *------------------------------------------------------------------------*
     *  To find the pitch and innovation parameters. The subframe size is     *
     *  L_SUBFR_G7222 and the loop is repeated L_FRAME_G7222/L_SUBFR_G7222 times.               *
     *     - compute the target signal for pitch search                       *
     *     - compute impulse response of weighted synthesis filter (h1[])     *
     *     - find the closed-loop pitch parameters                            *
     *     - encode the pitch dealy                                           *
     *     - find 2 lt prediction (with / without LP filter for lt pred)      *
     *     - find 2 pitch gains and choose the best lt prediction.            *
     *     - find target vector for codebook search                           *
     *     - update the impulse response h1[] for codebook search             *
     *     - correlation between target vector and impulse response           *
     *     - codebook search and encoding                                     *
     *     - VQ of pitch and codebook gains                                   *
     *     - find voicing factor and tilt of code for next subframe.          *
     *     - update states of weighting filter                                *
     *     - find excitation and synthesis speech                             *
     *------------------------------------------------------------------------*/

    p_A = A;
    p_Aq = Aq;

    for (i_subfr = 0; i_subfr < L_FRAME_G7222; i_subfr += L_SUBFR_G7222)
    {
        pit_flag = i_subfr;

        if ((sub(i_subfr, 2 * L_SUBFR_G7222) == 0) && (sub(*ser_size, NBBITS_7k) > 0))
        {
            pit_flag = 0;

            /* range for closed loop pitch search in 3rd subframe */

            T0_min = sub(T_op2, 8);

            if (sub(T0_min, PIT_MIN_G7222) < 0)
            {
                T0_min = PIT_MIN_G7222;
            }
            T0_max = add(T0_min, 15);

            if (sub(T0_max, PIT_MAX_G7222) > 0)
            {
                T0_max = PIT_MAX_G7222;
                T0_min = sub(T0_max, 15);
            }
        }
        /*-----------------------------------------------------------------------*
         *                                                                       *
         *        Find the target vector for pitch search:                       *
         *        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~                        *
         *                                                                       *
         *             |------|  res[n]                                          *
         * speech[n]---| A(z) |--------                                          *
         *             |------|       |   |--------| error[n]  |------|          *
         *                   zero -- (-)--| 1/A(z) |-----------| W(z) |-- target *
         *                   exc          |--------|           |------|          *
         *                                                                       *
         * Instead of subtracting the zero-input response of filters from        *
         * the weighted input speech, the above configuration is used to         *
         * compute the target vector.                                            *
         *                                                                       *
         *-----------------------------------------------------------------------*/

        for (i = 0; i < M_G7222; i++)
        {
            error[i] = sub(speech[i + i_subfr - M_G7222], st->mem_syn[i]);
        }
        g722_2_Residu(p_Aq, &speech[i_subfr], &exc[i_subfr], L_SUBFR_G7222);

        g722_2_Syn_filt(p_Aq, M_G7222, &exc[i_subfr], error + M_G7222, L_SUBFR_G7222, error, 0);

        Weight_a(p_A, Ap, GAMMA1, M_G7222);
        g722_2_Residu(Ap, error + M_G7222, xn, L_SUBFR_G7222);

        Deemph2(xn, L_SUBFR_G7222, &(st->mem_w0));

        /*----------------------------------------------------------------------*
         * Find approx. target in residual domain "cn[]" for inovation search.  *
         *----------------------------------------------------------------------*/

        /* first half: xn[] --> cn[] */
        memset(code, 0, M_G7222 * sizeof(Word16));
        memcpy( code + M_G7222, xn, ( L_SUBFR_G7222 / 2) * sizeof(Word16));
        tmp = 0;
        Preemph2(code + M_G7222, TILT_FAC, L_SUBFR_G7222 / 2, &tmp);
        Weight_a(p_A, Ap, GAMMA1, M_G7222);
        g722_2_Syn_filt(Ap, M_G7222, code + M_G7222, code + M_G7222, L_SUBFR_G7222 / 2, code, 0);
        g722_2_Residu(p_Aq, code + M_G7222, cn, L_SUBFR_G7222 / 2);

        /* second half: res[] --> cn[] (approximated and faster) */
        memcpy( cn + (L_SUBFR_G7222 / 2), &exc[i_subfr + (L_SUBFR_G7222 / 2)], ( L_SUBFR_G7222 / 2) * sizeof(Word16));

        /*---------------------------------------------------------------*
         * Compute impulse response, h1[], of weighted synthesis filter  *
         *---------------------------------------------------------------*/

        memset(error, 0, (M_G7222 + L_SUBFR_G7222) * sizeof(Word16));
        Weight_a(p_A, error + M_G7222, GAMMA1, M_G7222);

        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            L_tmp = L_mult(error[i + M_G7222], 16384);        /* x4 (Q12 to Q14) */
            for (j = 1; j <= M_G7222; j++)
                L_tmp = L_msu(L_tmp, p_Aq[j], error[i + M_G7222 - j]);

            h1[i] = error[i + M_G7222] = round(L_shl(L_tmp, 3));
        }
        /* deemph without division by 2 -> Q14 to Q15 */
        tmp = 0;
        Deemph2(h1, L_SUBFR_G7222, &tmp);   /* h1 in Q14 */

        /* h2 in Q12 for codebook search */
        memcpy( h2, h1, ( L_SUBFR_G7222) * sizeof(Word16));
        Scale_sig(h2, L_SUBFR_G7222, -2);

        /*---------------------------------------------------------------*
         * scale xn[] and h1[] to avoid overflow in dot_product12()      *
         *---------------------------------------------------------------*/

        Scale_sig(xn, L_SUBFR_G7222, shift);     /* scaling of xn[] to limit dynamic at 12 bits */
        Scale_sig(h1, L_SUBFR_G7222, shift + 1);  /* set h1[] in Q15 with scaling for convolution */

        /*----------------------------------------------------------------------*
         *                 Closed-loop fractional pitch search                  *
         *----------------------------------------------------------------------*/

        /* find closed loop fractional pitch  lag */


        if (sub(*ser_size, NBBITS_9k) <= 0)
        {
            T0 = Pitch_fr4(&exc[i_subfr], xn, h1, T0_min, T0_max, &T0_frac,
                pit_flag, PIT_MIN_G7222, PIT_FR1_8b);

            /* encode pitch lag */


            if (pit_flag == 0)             /* if 1st/3rd subframe */
            {
                /*--------------------------------------------------------------*
                 * The pitch range for the 1st/3rd subframe is encoded with     *
                 * 8 bits and is divided as follows:                            *
                 *   PIT_MIN_G7222 to PIT_FR1-1  resolution 1/2 (frac = 0 or 2)       *
                 *   PIT_FR1 to PIT_MAX_G7222    resolution 1   (frac = 0)            *
                 *--------------------------------------------------------------*/


                if (sub(T0, PIT_FR1_8b) < 0)
                {
                    index = sub(add(shl(T0, 1), shr(T0_frac, 1)), (PIT_MIN_G7222 * 2));
                } else
                {
                    index = add(sub(T0, PIT_FR1_8b), ((PIT_FR1_8b - PIT_MIN_G7222) * 2));
                }

                Parm_serial(index, 8, &prms);

                /* find T0_min and T0_max for subframe 2 and 4 */

                T0_min = sub(T0, 8);

                if (sub(T0_min, PIT_MIN_G7222) < 0)
                {
                    T0_min = PIT_MIN_G7222;
                }
                T0_max = add(T0_min, 15);

                if (sub(T0_max, PIT_MAX_G7222) > 0)
                {
                    T0_max = PIT_MAX_G7222;
                    T0_min = sub(T0_max, 15);
                }
            } else
            {                              /* if subframe 2 or 4 */
                /*--------------------------------------------------------------*
                 * The pitch range for subframe 2 or 4 is encoded with 5 bits:  *
                 *   T0_min  to T0_max     resolution 1/2 (frac = 0 or 2)       *
                 *--------------------------------------------------------------*/

                i = sub(T0, T0_min);
                index = add(shl(i, 1), shr(T0_frac, 1));

                Parm_serial(index, 5, &prms);
            }
        } else
        {
            T0 = Pitch_fr4(&exc[i_subfr], xn, h1, T0_min, T0_max, &T0_frac,
                pit_flag, PIT_FR2, PIT_FR1_9b);

            /* encode pitch lag */


            if (pit_flag == 0)             /* if 1st/3rd subframe */
            {
                /*--------------------------------------------------------------*
                 * The pitch range for the 1st/3rd subframe is encoded with     *
                 * 9 bits and is divided as follows:                            *
                 *   PIT_MIN_G7222 to PIT_FR2-1  resolution 1/4 (frac = 0,1,2 or 3)   *
                 *   PIT_FR2 to PIT_FR1-1  resolution 1/2 (frac = 0 or 1)       *
                 *   PIT_FR1 to PIT_MAX_G7222    resolution 1   (frac = 0)            *
                 *--------------------------------------------------------------*/


                if (sub(T0, PIT_FR2) < 0)
                {
                    index = sub(add(shl(T0, 2), T0_frac), (PIT_MIN_G7222 * 4));
                } else if (sub(T0, PIT_FR1_9b) < 0)
                {
                    index = add(sub(add(shl(T0, 1), shr(T0_frac, 1)), (PIT_FR2 * 2)), ((PIT_FR2 - PIT_MIN_G7222) * 4));
                } else
                {
                    index = add(add(sub(T0, PIT_FR1_9b), ((PIT_FR2 - PIT_MIN_G7222) * 4)), ((PIT_FR1_9b - PIT_FR2) * 2));
                }

                Parm_serial(index, 9, &prms);

                /* find T0_min and T0_max for subframe 2 and 4 */

                T0_min = sub(T0, 8);

                if (sub(T0_min, PIT_MIN_G7222) < 0)
                {
                    T0_min = PIT_MIN_G7222;
                }
                T0_max = add(T0_min, 15);

                if (sub(T0_max, PIT_MAX_G7222) > 0)
                {
                    T0_max = PIT_MAX_G7222;
                    T0_min = sub(T0_max, 15);
                }
            } else
            {                              /* if subframe 2 or 4 */
                /*--------------------------------------------------------------*
                 * The pitch range for subframe 2 or 4 is encoded with 6 bits:  *
                 *   T0_min  to T0_max     resolution 1/4 (frac = 0,1,2 or 3)   *
                 *--------------------------------------------------------------*/

                i = sub(T0, T0_min);
                index = add(shl(i, 2), T0_frac);

                Parm_serial(index, 6, &prms);
            }
        }

        /*-----------------------------------------------------------------*
         * Gain clipping test to avoid unstable synthesis on frame erasure *
         *-----------------------------------------------------------------*/

        clip_gain = Gp_clip(st->gp_clip);

        /*-----------------------------------------------------------------*
         * - find unity gain pitch excitation (adaptive codebook entry)    *
         *   with fractional interpolation.                                *
         * - find filtered pitch exc. y1[]=exc[] convolved with h1[])      *
         * - compute pitch gain1                                           *
         *-----------------------------------------------------------------*/

        /* find pitch exitation */

        Pred_lt4(&exc[i_subfr], T0, T0_frac, L_SUBFR_G7222 + 1);

        if (sub(*ser_size, NBBITS_9k) > 0)
        {
            Convolve(&exc[i_subfr], h1, y1);
            gain1 = g722_2_G_pitch(xn, y1, g_coeff, L_SUBFR_G7222);

            /* clip gain if necessary to avoid problem at g722_2_decoder */

            if ((clip_gain != 0) && (sub(gain1, GP_CLIP) > 0))
            {
                gain1 = GP_CLIP;
            }
            /* find energy of new target xn2[] */
            Updt_tar(xn, dn, y1, gain1, L_SUBFR_G7222);       /* dn used temporary */
        } else
        {
            gain1 = 0;
        }

        /*-----------------------------------------------------------------*
         * - find pitch excitation filtered by 1st order LP filter.        *
         * - find filtered pitch exc. y2[]=exc[] convolved with h1[])      *
         * - compute pitch gain2                                           *
         *-----------------------------------------------------------------*/

        /* find pitch excitation with lp filter */
        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            L_tmp = L_mult(5898, exc[i - 1 + i_subfr]);
            L_tmp = L_mac(L_tmp, 20972, exc[i + i_subfr]);
            L_tmp = L_mac(L_tmp, 5898, exc[i + 1 + i_subfr]);
            code[i] = round(L_tmp);
        }

        Convolve(code, h1, y2);
        gain2 = g722_2_G_pitch(xn, y2, g_coeff2, L_SUBFR_G7222);

        /* clip gain if necessary to avoid problem at g722_2_decoder */

        if ((clip_gain != 0) && (sub(gain2, GP_CLIP) > 0))
        {
            gain2 = GP_CLIP;
        }
        /* find energy of new target xn2[] */
        Updt_tar(xn, xn2, y2, gain2, L_SUBFR_G7222);

        /*-----------------------------------------------------------------*
         * use the best prediction (minimise quadratic error).             *
         *-----------------------------------------------------------------*/

        select = 0;

        if (sub(*ser_size, NBBITS_9k) > 0)
        {
            L_tmp = 0L;
            for (i = 0; i < L_SUBFR_G7222; i++)
                L_tmp = L_mac(L_tmp, dn[i], dn[i]);
            for (i = 0; i < L_SUBFR_G7222; i++)
                L_tmp = L_msu(L_tmp, xn2[i], xn2[i]);


            if (L_tmp <= 0)
            {
                select = 1;
            }
            Parm_serial(select, 1, &prms);
        }

        if (select == 0)
        {
            /* use the lp filter for pitch excitation prediction */
            gain_pit = gain2;
            memcpy( &exc[i_subfr], code, ( L_SUBFR_G7222) * sizeof(Word16));
            memcpy( y1, y2, ( L_SUBFR_G7222) * sizeof(Word16));
            memcpy( g_coeff, g_coeff2, ( 4) * sizeof(Word16));
        } else
        {
            /* no filter used for pitch excitation prediction */
            gain_pit = gain1;
            memcpy( xn2, dn, ( L_SUBFR_G7222) * sizeof(Word16));        /* target vector for codebook search */
        }

        /*-----------------------------------------------------------------*
         * - update cn[] for codebook search                               *
         *-----------------------------------------------------------------*/

        Updt_tar(cn, cn, &exc[i_subfr], gain_pit, L_SUBFR_G7222);

        Scale_sig(cn, L_SUBFR_G7222, shift);     /* scaling of cn[] to limit dynamic at 12 bits */

        /*-----------------------------------------------------------------*
         * - include fixed-gain pitch contribution into impulse resp. h1[] *
         *-----------------------------------------------------------------*/

        tmp = 0;
        Preemph(h2, st->tilt_code, L_SUBFR_G7222, &tmp);


        if (T0_frac > 2)
            T0 = add(T0, 1);
        Pit_shrp(h2, T0, PIT_SHARP, L_SUBFR_G7222);

        /*-----------------------------------------------------------------*
         * - Correlation between target xn2[] and impulse response h1[]    *
         * - Innovative codebook search                                    *
         *-----------------------------------------------------------------*/

        cor_h_x(h2, xn2, dn);


        if (sub(*ser_size, NBBITS_7k) <= 0)
        {
            ACELP_2t64_fx(dn, cn, h2, code, y2, indice);

            Parm_serial(indice[0], 12, &prms);
        } else if (sub(*ser_size, NBBITS_9k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 20, *ser_size, indice);

            Parm_serial(indice[0], 5, &prms);
            Parm_serial(indice[1], 5, &prms);
            Parm_serial(indice[2], 5, &prms);
            Parm_serial(indice[3], 5, &prms);
        } else if (sub(*ser_size, NBBITS_12k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 36, *ser_size, indice);

            Parm_serial(indice[0], 9, &prms);
            Parm_serial(indice[1], 9, &prms);
            Parm_serial(indice[2], 9, &prms);
            Parm_serial(indice[3], 9, &prms);
        } else if (sub(*ser_size, NBBITS_14k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 44, *ser_size, indice);

            Parm_serial(indice[0], 13, &prms);
            Parm_serial(indice[1], 13, &prms);
            Parm_serial(indice[2], 9, &prms);
            Parm_serial(indice[3], 9, &prms);
        } else if (sub(*ser_size, NBBITS_16k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 52, *ser_size, indice);

            Parm_serial(indice[0], 13, &prms);
            Parm_serial(indice[1], 13, &prms);
            Parm_serial(indice[2], 13, &prms);
            Parm_serial(indice[3], 13, &prms);
        } else if (sub(*ser_size, NBBITS_18k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 64, *ser_size, indice);

            Parm_serial(indice[0], 2, &prms);
            Parm_serial(indice[1], 2, &prms);
            Parm_serial(indice[2], 2, &prms);
            Parm_serial(indice[3], 2, &prms);
            Parm_serial(indice[4], 14, &prms);
            Parm_serial(indice[5], 14, &prms);
            Parm_serial(indice[6], 14, &prms);
            Parm_serial(indice[7], 14, &prms);
        } else if (sub(*ser_size, NBBITS_20k) <= 0)
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 72, *ser_size, indice);

            Parm_serial(indice[0], 10, &prms);
            Parm_serial(indice[1], 10, &prms);
            Parm_serial(indice[2], 2, &prms);
            Parm_serial(indice[3], 2, &prms);
            Parm_serial(indice[4], 10, &prms);
            Parm_serial(indice[5], 10, &prms);
            Parm_serial(indice[6], 14, &prms);
            Parm_serial(indice[7], 14, &prms);
        } else
        {
            ACELP_4t64_fx(dn, cn, h2, code, y2, 88, *ser_size, indice);

            Parm_serial(indice[0], 11, &prms);
            Parm_serial(indice[1], 11, &prms);
            Parm_serial(indice[2], 11, &prms);
            Parm_serial(indice[3], 11, &prms);
            Parm_serial(indice[4], 11, &prms);
            Parm_serial(indice[5], 11, &prms);
            Parm_serial(indice[6], 11, &prms);
            Parm_serial(indice[7], 11, &prms);
        }

        /*-------------------------------------------------------*
         * - Add the fixed-gain pitch contribution to code[].    *
         *-------------------------------------------------------*/

        tmp = 0;
        Preemph(code, st->tilt_code, L_SUBFR_G7222, &tmp);

        Pit_shrp(code, T0, PIT_SHARP, L_SUBFR_G7222);

        /*----------------------------------------------------------*
         *  - Compute the fixed codebook gain                       *
         *  - quantize fixed codebook gain                          *
         *----------------------------------------------------------*/


        if (sub(*ser_size, NBBITS_9k) <= 0)
        {
            index = Q_gain2(xn, y1, add(Q_new, shift), y2, code, g_coeff, L_SUBFR_G7222, 6,
                &gain_pit, &L_gain_code, clip_gain, st->qua_gain);
            Parm_serial(index, 6, &prms);
        } else
        {
            index = Q_gain2(xn, y1, add(Q_new, shift), y2, code, g_coeff, L_SUBFR_G7222, 7,
                &gain_pit, &L_gain_code, clip_gain, st->qua_gain);
            Parm_serial(index, 7, &prms);
        }

        /* test quantized gain of pitch for pitch clipping algorithm */
        Gp_clip_test_gain_pit(gain_pit, st->gp_clip);

        L_tmp = L_shl(L_gain_code, Q_new); /* saturation can occur here */
        gain_code = round(L_tmp);          /* scaled gain_code with Qnew */

        /*----------------------------------------------------------*
         * Update parameters for the next subframe.                 *
         * - tilt of code: 0.0 (unvoiced) to 0.5 (voiced)           *
         *----------------------------------------------------------*/

        /* find voice factor in Q15 (1=voiced, -1=unvoiced) */

        memcpy( exc2, &exc[i_subfr], ( L_SUBFR_G7222) * sizeof(Word16));
        Scale_sig(exc2, L_SUBFR_G7222, shift);

        voice_fac = voice_factor(exc2, shift, gain_pit, code, gain_code, L_SUBFR_G7222);

        /* tilt of code for next subframe: 0.5=voiced, 0=unvoiced */

        st->tilt_code = add(shr(voice_fac, 2), 8192);

        /*------------------------------------------------------*
         * - Update filter's memory "mem_w0" for finding the    *
         *   target vector in the next subframe.                *
         * - Find the total excitation                          *
         * - Find synthesis speech to update mem_syn[].         *
         *------------------------------------------------------*/

        /* y2 in Q9, gain_pit in Q14 */
        L_tmp = L_mult(gain_code, y2[L_SUBFR_G7222 - 1]);
        L_tmp = L_shl(L_tmp, add(5, shift));
        L_tmp = L_negate(L_tmp);
        L_tmp = L_mac(L_tmp, xn[L_SUBFR_G7222 - 1], 16384);
        L_tmp = L_msu(L_tmp, y1[L_SUBFR_G7222 - 1], gain_pit);
        L_tmp = L_shl(L_tmp, sub(1, shift));
        st->mem_w0 = round(L_tmp);

        if (sub(*ser_size, NBBITS_24k) >= 0)
            memcpy( exc2, &exc[i_subfr], ( L_SUBFR_G7222) * sizeof(Word16));

        for (i = 0; i < L_SUBFR_G7222; i++)
        {
            /* code in Q9, gain_pit in Q14 */
            L_tmp = L_mult(gain_code, code[i]);
            L_tmp = L_shl(L_tmp, 5);
            L_tmp = L_mac(L_tmp, exc[i + i_subfr], gain_pit);
            L_tmp = L_shl(L_tmp, 1);       /* saturation can occur here */
            exc[i + i_subfr] = round(L_tmp);
        }

        g722_2_Syn_filt(p_Aq, M_G7222, &exc[i_subfr], synth, L_SUBFR_G7222, st->mem_syn, 1);

        if (sub(*ser_size, NBBITS_24k) >= 0)
        {
            /*------------------------------------------------------------*
             * phase dispersion to enhance noise in low bit rate          *
             *------------------------------------------------------------*/

            /* L_gain_code in Q16 */
            L_Extract(L_gain_code, &gain_code, &gain_code_lo);

            /*------------------------------------------------------------*
             * noise enhancer                                             *
             * ~~~~~~~~~~~~~~                                             *
             * - Enhance excitation on noise. (modify gain of code)       *
             *   If signal is noisy and LPC filter is stable, move gain   *
             *   of code 1.5 dB toward gain of code threshold.            *
             *   This decrease by 3 dB noise energy variation.            *
             *------------------------------------------------------------*/

            tmp = sub(16384, shr(voice_fac, 1));        /* 1=unvoiced, 0=voiced */
            fac = mult(stab_fac, tmp);

            L_tmp = L_gain_code;

            if (L_sub(L_tmp, st->L_gc_thres) < 0)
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

            tmp = add(shr(voice_fac, 3), 4096); /* 0.25=voiced, 0=unvoiced */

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
                L_tmp = L_shl(L_tmp, 1);   /* saturation can occur here */
                exc2[i] = round(L_tmp);
            }

            corr_gain = synthesis(p_Aq, exc2, Q_new, &speech16k[i_subfr * 5 / 4], st);
            Parm_serial(corr_gain, 4, &prms);
        }
        p_A += (M_G7222 + 1);

        p_Aq += (M_G7222 + 1);


    }                                      /* end of subframe loop */

    /*--------------------------------------------------*
     * Update signal for next frame.                    *
     * -> save past of speech[], wsp[] and exc[].       *
     *--------------------------------------------------*/

    memcpy( st->old_speech, &old_speech[L_FRAME_G7222], ( L_TOTAL_G7222 - L_FRAME_G7222) * sizeof(Word16));
    memcpy( st->old_wsp, &old_wsp[L_FRAME_G7222 / OPL_DECIM], ( PIT_MAX_G7222 / OPL_DECIM) * sizeof(Word16));
    memcpy( st->old_exc, &old_exc[L_FRAME_G7222], ( PIT_MAX_G7222 + L_INTERPOL_G7222) * sizeof(Word16));

    return;
}

/*-----------------------------------------------------*
 * Function synthesis()                                *
 *                                                     *
 * Synthesis of signal at 16kHz with HF extension.     *
 *                                                     *
 *-----------------------------------------------------*/

static Word16 synthesis(
     Word16 Aq[],                          /* A(z)  : quantized Az               */
     Word16 exc[],                         /* (i)   : excitation at 12kHz        */
     Word16 Q_new,                         /* (i)   : scaling performed on exc   */
     Word16 synth16k[],                    /* (o)   : 16kHz synthesis signal     */
     Coder_State * st                      /* (i/o) : State structure            */
)
{
    Word16 i, fac, tmp, exp;
    Word16 ener, exp_ener;
    Word32 L_tmp;

    Word16 synth_hi[M_G7222 + L_SUBFR_G7222], synth_lo[M_G7222 + L_SUBFR_G7222];
    Word16 synth[L_SUBFR_G7222];
    Word16 HF[L_SUBFR16k];                 /* High Frequency vector      */
    Word16 Ap[M_G7222 + 1];

    Word16 HF_SP[L_SUBFR16k];              /* High Frequency vector (from original signal) */

    Word16 HP_est_gain, HP_calc_gain, HP_corr_gain;
    Word16 dist_min, dist;
    Word16 HP_gain_ind = 0;
    Word16 gain1, gain2;
    Word16 weight1, weight2;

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

    /* Original speech signal as reference for high band gain quantisation */
    memcpy(HF_SP, synth16k, sizeof HF_SP);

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
    Q_new = sub(Q_new, 3);

    ener = extract_h(Dot_product12(exc, exc, L_SUBFR_G7222, &exp_ener));
    exp_ener = sub(exp_ener, add(Q_new, Q_new));

    /* set energy of white noise to energy of excitation */

    tmp = extract_h(Dot_product12(HF, HF, L_SUBFR16k, &exp));


    if (tmp > ener)
    {
        tmp >>= 1;                 /* Be sure tmp < ener */
        ++exp;
    }
    L_tmp = L_deposit_h(div_s(tmp, ener)); /* result is normalized */
    exp = sub(exp, exp_ener);
    Isqrt_n(&L_tmp, &exp);
    L_tmp = L_shl(L_tmp, add(exp, 1));     /* L_tmp x 2, L_tmp in Q31 */
    tmp = extract_h(L_tmp);                /* tmp = 2 x sqrt(ener_exc/ener_hf) */

    for (i = 0; i < L_SUBFR16k; i++)
    {
        HF[i] = mult(HF[i], tmp);
    }

    /* find tilt of synthesis speech (tilt: 1=voiced, -1=unvoiced) */

    HP400_12k8(synth, L_SUBFR_G7222, st->mem_hp400);

    L_tmp = 1L;
    for (i = 0; i < L_SUBFR_G7222; i++)
        L_tmp = L_mac(L_tmp, synth[i], synth[i]);

    exp = norm_l(L_tmp);
    ener = extract_h(L_shl(L_tmp, exp));   /* ener = r[0] */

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
    gain1 = sub(32767, fac);
    gain2 = mult(sub(32767, fac), 20480);
    gain2 = shl(gain2, 1);


    if (st->vad_hist > 0)
    {
        weight1 = 0;
        weight2 = 32767;
    } else
    {
        weight1 = 32767;
        weight2 = 0;
    }
    tmp = mult(weight1, gain1);
    tmp = add(tmp, mult(weight2, gain2));


    if (tmp != 0)
    {
        tmp = add(tmp, 1);
    }
    HP_est_gain = tmp;


    if (HP_est_gain < 3277)
        HP_est_gain = 3277;                /* 0.1 in Q15 */

    /* synthesis of noise: 4.8kHz..5.6kHz --> 6kHz..7kHz */
    Weight_a(Aq, Ap, 19661, M_G7222);            /* fac=0.6 */
    g722_2_Syn_filt(Ap, M_G7222, HF, HF, L_SUBFR16k, st->mem_syn_hf, 1);

    /* noise High Pass filtering (1ms of delay) */
    Filt_6k_7k(HF, st->mem_hf);

    /* filtering of the original signal */
    Filt_6k_7k(HF_SP, st->mem_hf2);

    /* check the gain difference */
    Scale_sig(HF_SP, L_SUBFR16k, -1);

    ener = extract_h(Dot_product12(HF_SP, HF_SP, L_SUBFR16k, &exp_ener));

    /* set energy of white noise to energy of excitation */
    tmp = extract_h(Dot_product12(HF, HF, L_SUBFR16k, &exp));


    if (tmp > ener)
    {
        tmp >>= 1;                 /* Be sure tmp < ener */
        ++exp;
    }
    L_tmp = L_deposit_h(div_s(tmp, ener)); /* result is normalized */
    exp = sub(exp, exp_ener);
    Isqrt_n(&L_tmp, &exp);
    L_tmp = L_shl(L_tmp, exp);             /* L_tmp, L_tmp in Q31 */
    HP_calc_gain = extract_h(L_tmp);       /* tmp = sqrt(ener_input/ener_hf) */

    /* st->gain_alpha *= st->dtx_encSt->dtxHangoverCount/7 */
    L_tmp = L_shl(L_mult(st->dtx_encSt->dtxHangoverCount, 4681), 15);
    st->gain_alpha = mult(st->gain_alpha, extract_h(L_tmp));


    if (st->dtx_encSt->dtxHangoverCount > 6)
        st->gain_alpha = 32767;
    HP_est_gain = shr(HP_est_gain, 1);     /* From Q15 to Q14 */
    HP_corr_gain = add(mult(HP_calc_gain, st->gain_alpha), mult(sub(32767, st->gain_alpha), HP_est_gain));

    /* Quantise the correction gain */
    dist_min = 32767;
    for (i = 0; i < 16; i++)
    {
        Word16 s = sub(HP_corr_gain, HP_gain[i]);
        dist = mult(s, s);
        if (dist_min > dist)
        {
            dist_min = dist;
            HP_gain_ind = i;
        }
    }

    HP_corr_gain = HP_gain[HP_gain_ind];

    /* return the quantised gain index when using the highest mode, otherwise zero */
    return (HP_gain_ind);
}
