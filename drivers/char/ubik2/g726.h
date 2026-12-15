#ifndef __g726_h__
#define __g726_h__

#include "basop.h"
/**
 * G.726 11bit float.
 * G.726 Standard uses rather odd 11bit floating point arithmentic for
 * numerous occasions. It's a mistery to me why they did it this way
 * instead of simply using 32bit integer arithmetic.
 */
typedef struct Float11 {
    Word8 sign;   /**< 1bit sign */
    Word8 exp;    /**< 4bit exponent */
    Word8 mant;   /**< 6bit mantissa */
} Float11;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _g726_tables {
    const Word16* quant;         /**< quantization table */
    const Word16* iquant;    /**< inverse quantization table */
    const Word16* W;         /**< special table #1 ;-) */
    const Word8* F;         /**< special table #2 */
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _smp_g726_inst {
    struct _g726_tables tables;    /**< static tables needed for computation */

    int a[2];           /**< second order predictor coeffs */
    int b[6];           /**< sixth order predictor coeffs */
    int pk[2];          /**< signs of prev. 2 sez + dq */
    Float11 sr[2];      /**< prev. reconstructed samples */
    Float11 dq[6];      /**< prev. difference */

    int ap;             /**< scale factor control */
    int yu;             /**< fast scale factor */
    int yl;             /**< slow scale factor */
    int dms;            /**< short average magnitude of F[i] */
    int dml;            /**< long average magnitude of F[i] */
    int td;             /**< tone detect */

    int se;             /**< estimated signal for the next iteration */
    int sez;            /**< estimated second order prediction */
    int y;              /**< quantizer scaling factor for the next iteration */
    int code_size;
    int code_mask;
};

Word16 g726_encode(struct _smp_g726_inst *pg726, Word16 sample);
int g726_reset(struct _smp_g726_inst *pg726, int index);
Word16 g726_decode(struct _smp_g726_inst *pg726, int value);
#endif/*--- #define __g726_h__ ---*/
