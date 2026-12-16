/*--------------------------------------------------------------------------------*\
#define NZEROS 10
#define NPOLES 10
#define GAIN   1.770870566e+03

static float xv[NZEROS+1], yv[NPOLES+1];

static void filterloop()
  { for (;;)
      { xv[0] = xv[1]; xv[1] = xv[2]; xv[2] = xv[3]; xv[3] = xv[4]; xv[4] = xv[5]; xv[5] = xv[6]; xv[6] = xv[7]; xv[7] = xv[8]; xv[8] = xv[9]; xv[9] = xv[10]; 
        xv[10] = next input value / GAIN;
        yv[0] = yv[1]; yv[1] = yv[2]; yv[2] = yv[3]; yv[3] = yv[4]; yv[4] = yv[5]; yv[5] = yv[6]; yv[6] = yv[7]; yv[7] = yv[8]; yv[8] = yv[9]; yv[9] = yv[10]; 
        yv[10] =   (xv[0] + xv[10]) + 10 * (xv[1] + xv[9]) + 45 * (xv[2] + xv[8])
                     + 120 * (xv[3] + xv[7]) + 210 * (xv[4] + xv[6]) + 252 * xv[5]
                     + ( -0.0001261071 * yv[0]) + (  0.0022738414 * yv[1])
                     + ( -0.0193581282 * yv[2]) + (  0.1001529944 * yv[3])
                     + ( -0.3633779734 * yv[4]) + (  0.9308504017 * yv[5])
                     + ( -1.8327994447 * yv[6]) + (  2.5521337755 * yv[7])
                     + ( -2.8158152831 * yv[8]) + (  1.8678192579 * yv[9]);
        next output value = yv[10];
      }
  }
\*--------------------------------------------------------------------------------*/
#if !defined(__KERNEL__)
#include <stdlib.h>
#include <string.h>
#endif/*--- #if !defined(__KERNEL__) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"
#if 0
#define FRACTION_SHIFT32     13
#include "math_fixplc.h"

#define TP10_NZEROS 10
#define TP10_NPOLES 10
#define GAIN   (real)(1.770870566e+03)

struct _tp_filter {
    real xv[TP10_NZEROS+1];
    real yv[TP10_NPOLES+1];
};
real tp_ycoeff[TP10_NPOLES] =  {
     CONST(-0.0001261071),
     CONST( 0.0022738414),  
     CONST(-0.0193581282),
     CONST( 0.1001529944),
     CONST(-0.3633779734),
     CONST( 0.9308504017),
     CONST(-1.8327994447),
     CONST( 2.5521337755),
     CONST(-2.8158152831),
     CONST( 1.8678192579)
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static short CALC_SAMPLE(struct _tp_filter *pf, short sample) {
        register real *xv, *yv, tmp1, tmp2, i;
        real ytmp[TP10_NZEROS];

        memcpy(&pf->xv[0], &pf->xv[1], sizeof(real) * TP10_NZEROS);
        xv = pf->xv;
        xv[10] = LONG_TO_REAL(sample) / GAIN;  /*--- xv[10] = next input value / GAIN; ---*/
        memcpy(&pf->yv[0], &pf->yv[1], sizeof(real) * TP10_NZEROS);
        yv = pf->yv;
        tmp1 = ADD(xv[0], xv[10]);
        tmp2 = MUL_LR((ADD(xv[1], xv[9])), 10);
        tmp1 = ADD(tmp1, tmp2);
        tmp2 = MUL_LR(ADD(xv[2], xv[8]), 45);
        tmp1 = ADD(tmp1, tmp2);
        tmp2 = MUL_LR(ADD(xv[3], xv[7]), 120);
        tmp1 = ADD(tmp1, tmp2);
        tmp2 = MUL_LR(ADD(xv[4], xv[6]), 210);
        tmp1 = ADD(tmp1, tmp2);
        tmp2 = MUL_LR(xv[5], 252);
        tmp1 = ADD(tmp1, tmp2);
        
        for(i = 0; i < TP10_NZEROS; i++){
            ytmp[i] = MUL(tp_ycoeff[i], yv[i]);
        }
        for(i = 0; i < TP10_NZEROS; i++){   
            tmp1 = ADD(tmp1, ytmp[i]);
        }
        yv[10] = tmp1;  /*--- next output value = yv[10]; ---*/
        return CONVERT_TOSAMPLE(tmp1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
short down_sample(struct _tp_filter *pf, short smp1, short smp2) {
    int smp_down;

    smp_down  = CALC_SAMPLE(pf, smp1);
    smp_down += CALC_SAMPLE(pf, smp2);
    return smp_down / 2;
    
}
#endif

#if defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _bob_g722 {
    /*--- struct _tp_filter tp; ---*/
    void   *g722_enc;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *open_bob_g722(void) {
    struct _bob_g722 *p; 
    /*--- int slen = sizeof(struct _tp_filter) + g722_allocsize(); ---*/
    int slen = g722_allocsize();
#if defined(__KERNEL__)
    p = kmalloc(slen, GFP_ATOMIC);
#else/*--- #if defined(__KERNEL__) ---*/
    p = malloc(slen);
#endif/*--- #else ---*//*--- #if defined(__KERNEL__) ---*/
    if(p == NULL) {
        return NULL;
    }
    memset(p, 0, slen); 
    p->g722_enc = (void *)(p + 1);
    g722_encoderinit(p->g722_enc);
    return p;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void close_bob_g722(void *handle) {
    if(handle) {
#if defined(__KERNEL__)
        kfree(handle);
#else/*--- #if defined(__KERNEL__) ---*/
        free(handle);
#endif/*--- #else ---*//*--- #if defined(__KERNEL__) ---*/
    }
}
/*--------------------------------------------------------------------------------*\
 * in: 128 Sample per 8 msec 
\*--------------------------------------------------------------------------------*/
void filter_bob_g722(void *handle, signed short *in, unsigned char *out) {
    struct _bob_g722 *p = (struct _bob_g722 *)handle; 
    signed short          xl, il;
    signed short          xh, ih;
    short i;
    if(p == NULL) {
        return;
    }
    for(i = 0; i < 128; i+=4) {
        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(in[i+1], in[i+0], &xl, &xh, p->g722_enc);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, p->g722_enc);
        ih = g722_hsbcod(xh, p->g722_enc);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
        * portion of the encoding, and bits 6 and 7 are the upper-band
        * portion of the encoding */
        out[0 ^ G722_ENDIAN_OFFSET] = out[2 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);

        /* Calculation of the synthesis QMF samples */
        g722_qmf_tx(in[i+3], in[i+2], &xl, &xh, p->g722_enc);

        /* Call the upper and lower band ADPCM encoders */
        il = g722_lsbcod(xl, p->g722_enc);
        ih = g722_hsbcod(xh, p->g722_enc);
        /* Mount the output G722 codeword: bits 0 to 5 are the lower-band
        * portion of the encoding, and bits 6 and 7 are the upper-band
        * portion of the encoding */
        out[1 ^ G722_ENDIAN_OFFSET] = out[3 ^ G722_ENDIAN_OFFSET] = (unsigned char)((ih << 6) + il);
        out += 4;
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/

#if defined(CEBIT09_TEST)
#include <stdio.h>
/*--------------------------------------------------------------------------------*\
gcc cebit09.c pcmroute_g722.c pcmroute_smpconv.c -DMAINTEST -Wall -Wextra -DCEBIT09_TEST -DPCMROUTE_SUPPORT_16KHZ -DPCMROUTE_SUPPORT_G722_64 -o cebit09
\*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
    char *file = "test.pcm";
    short in[128];
    unsigned char out[128];
    FILE *fp, *fw;
    short smp_in[2], smp_out;
    int i = 0;
    void *pbob; 
    pbob = open_bob_g722();

    if(argc >1) {
        file = argv[1];
    }
    fp = fopen(file, "rb");
    fw = fopen("out.pcm", "wb");
    if(fp == NULL || fw == NULL) {
        return -1;
    }
    while(fread(in, sizeof(short), 128, fp)) {
        filter_bob_g722(pbob, in, out);
        i += 64;
        fwrite(out, sizeof(char), 128, fw);
    }
    printf("sample written %d\n", i);
    close_bob_g722(pbob);
    return 0;
}
#endif/*--- #if defined(CEBIT09_TEST) ---*/
