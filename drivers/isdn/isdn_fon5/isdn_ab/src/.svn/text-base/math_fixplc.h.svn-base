/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * use fixcomma instead float
\*--------------------------------------------------------------------------------*/
#ifndef __math_plc_h__
#define __math_plc_h__

/*--- #define TEST ---*/
/*--- #define USE_FLOAT ---*/
#define USE_INT32

#ifndef min
#define min(a,b) (a) > (b) ? (b) : (a)
#endif/*--- #ifndef min ---*/

#ifndef max
#define max(a,b) (a) < (b) ? (b) : (a)
#endif/*--- #ifndef max ---*/

#define  INT16_MAX   0x7fff 
#define  INT16_MIN   (-INT16_MAX - 1)

#ifndef INT_MAX
#define  INT_MAX    0x7fffffff
#endif/*--- #ifndef INT_MAX ---*/

#define MUL_FIX32(a,b)      (sint32)(((slong)(a) * (slong)(b)) >> FRACTION_SHIFT32)
#define MUL_FIX32_LONG(a,b) (sint32)((sint32)((a)) * (sint32)((b)))
#define CONST_FIX32(a)      ((sint32)((a) * (1 << FRACTION_SHIFT32)))  
#if FRACTION_SHIFT32 > 15
#error FRACTION_SHIFT32 to big
#endif/*--- #if FRACTION_SHIFT32 > 15 ---*/

#define RECIPROCAL_FIX32(a)  (((short)1 << FRACTION_SHIFT32) / (a))

#define FIX32_TO_INT32(a)    (sint32)((a) >> FRACTION_SHIFT32) 
#define LONG_TO_FIX32(a)    ((sint32)(a) << FRACTION_SHIFT32)
#define ADD_FIX32(a,b)      ((a) + (b)) 
#define ADD3_FIX32(a,b,c)   ((a) + (b) + (c)) 
#define SUB_FIX32(a,b)      ((a) - (b)) 

#if defined(USE_FLOAT)
#if defined(TEST)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _mathtest {
    double dvar;
    long   lvar;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _operation_type { multest_type = 0, addtest_type = 1, subtest_type = 2, 
                       reciprocaltest_type = 3, longtorealtest_type = 4, realtolongtest_type = 5,
                       max_operation_type
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _stat_type {
    minval = 0, maxval = 1, maxabweich = 2, mul_maxbits = 3, max_stat_type
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _mathtest_triple {
    double dval;
    long   lval;
    unsigned int line;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _mathtest_entry {
    struct _mathtest_triple triple[max_stat_type];
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest_entry operation[max_operation_type];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static double inline mathstat_fillentry(struct _mathtest_entry *entry, struct _mathtest *a, unsigned int line) {
    double new = 0;
    double actlvar = (double)a->lvar / (double)(1 << FRACTION_SHIFT32);
    double abweich;
    if(entry->triple[minval].dval == 0) {
        entry->triple[minval].dval = 1;
    }
    if(a->dvar && (fabs(entry->triple[minval].dval) > fabs(a->dvar))){
        entry->triple[minval].dval = a->dvar;
        entry->triple[minval].lval = a->lvar;
        entry->triple[minval].line = line;
    } else if(entry->triple[maxval].dval < a->dvar){
        entry->triple[maxval].dval = a->dvar;
        entry->triple[maxval].lval = a->lvar;
        entry->triple[maxval].line = line;
    }
    abweich = fabs(fabs(actlvar) - fabs(a->dvar));
    if(entry->triple[maxabweich].dval < abweich) {
        entry->triple[maxabweich].dval = abweich;
        entry->triple[maxabweich].lval = a->lvar;
        entry->triple[maxabweich].line = line;
        new = abweich;
    }
    return new;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int lbit_test(long long a) {
    int bits;
    if(a < 0) {
        a = -a;
    }
    for(bits = 0; a ; a >>= 1, bits++);
    return bits;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest mullongtest(long a, struct _mathtest b, unsigned int line) {
    double diff; 
    struct _mathtest c;
    long long lc;
    int bits;
    c.dvar = (double)a * b.dvar;
    c.lvar = MUL_FIX32_LONG(a, b.lvar);
    lc =  (long long)a * (long long)b.lvar;
    bits =lbit_test(lc); 
    if(bits > operation[multest_type].triple[mul_maxbits].lval) {
        operation[multest_type].triple[mul_maxbits].lval  = bits;
        operation[multest_type].triple[mul_maxbits].line  = line;
    }
    if((diff = mathstat_fillentry(&operation[multest_type], &c, line))) {
        printf("mullongtest: %d: %ld:%d * %lf(%ld:%d) = %lf(%ld:%d) diff=%lf bits=%d\n", line, a, lbit_test(a) , b.dvar, b.lvar, lbit_test(b.lvar), c.dvar, c.lvar, lbit_test(c.lvar), diff, bits);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest divlongtest(struct _mathtest a, long b, unsigned int line) {
    double diff; 
    struct _mathtest c;
    int bits;
    c.dvar = (double)a.dvar / b;
    c.lvar = a.lvar / b;
    bits =lbit_test(c.lvar); 
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest multest(struct _mathtest a, struct _mathtest b, unsigned int line) {
    double diff; 
    struct _mathtest c;
    long long lc;
    int bits;
    c.dvar = a.dvar * b.dvar;
    c.lvar = MUL_FIX32(a.lvar, b.lvar);
    lc     = (long long)a.lvar * (long long)b.lvar;
    bits =lbit_test(lc); 
    if(bits > operation[multest_type].triple[mul_maxbits].lval) {
        operation[multest_type].triple[mul_maxbits].lval  = bits;
        operation[multest_type].triple[mul_maxbits].line  = line;
    }
    if((diff = mathstat_fillentry(&operation[multest_type], &c, line))) {
        printf("multest: %d: %lf(%ld:%d) * %lf(%ld:%d) = %lf(%ld:%d) diff=%lf bits=%d\n", line, a.dvar, a.lvar, lbit_test(a.lvar) , b.dvar, b.lvar, lbit_test(b.lvar), c.dvar, c.lvar, lbit_test(c.lvar), diff, bits);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest addtest(struct _mathtest a, struct _mathtest b, unsigned int line) {
    struct _mathtest c;
    double diff; 
    c.dvar = a.dvar + b.dvar;
    c.lvar = ADD_FIX32(a.lvar, b.lvar);
    if((diff = mathstat_fillentry(&operation[addtest_type], &c, line))) {
        printf("addtest: %d: %lf(%ld) + %lf(%ld) = %lf(%ld) diff: %lf\n", line, a.dvar, a.lvar, b.dvar, b.lvar, c.dvar, c.lvar, diff);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest add3test(struct _mathtest a, struct _mathtest b, struct _mathtest c, unsigned int line) {
    struct _mathtest d;
    double diff; 
    d.dvar = a.dvar + b.dvar + c.dvar;
    d.lvar = ADD3_FIX32(a.lvar, b.lvar, c.lvar);
    if((diff = mathstat_fillentry(&operation[addtest_type], &d, line))) {
        printf("add3test: %d: %lf(%ld) + %lf(%ld) + %lf(%ld) = %lf(%ld) diff: %lf\n", line, a.dvar, a.lvar, b.dvar, b.lvar, c.dvar, c.lvar, d.dvar, d.lvar, diff);
    }
    return d;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest subtest(struct _mathtest a, struct _mathtest b, unsigned int line) {
    struct _mathtest c;
    double diff; 
    c.dvar = a.dvar - b.dvar;
    c.lvar = SUB_FIX32(a.lvar, b.lvar);
    if((diff = mathstat_fillentry(&operation[subtest_type], &c, line))) {
        printf("subtest: %d: %lf(%ld) - %lf(%ld) = %lf(%ld) diff: %lf\n", line, a.dvar, a.lvar, b.dvar, b.lvar, c.dvar, c.lvar, diff);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest reciprocaltest(unsigned int a, unsigned int line) {
    struct _mathtest c;
    double diff; 
    c.dvar = 1.0 / (double)a;
    c.lvar = RECIPROCAL_FIX32(a); 
    if((diff = mathstat_fillentry(&operation[reciprocaltest_type], &c, line))) {
        printf("reciprocal: %d: 1/%d = %lf(%ld) diff: %lf\n", line, a, c.dvar, c.lvar, diff);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _mathtest longtoreal(long a, unsigned int line) {
    struct _mathtest c;
    double diff; 
    c.dvar = (double)a;
    c.lvar = LONG_TO_FIX32(a);
    if((diff = mathstat_fillentry(&operation[longtorealtest_type], &c, line))) {
        printf("longtoreal: %d: %lf(%ld) diff: %lf\n", line, c.dvar, c.lvar, diff);
    }
    return c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static long realtolongtest(struct _mathtest a, unsigned int line) {
    mathstat_fillentry(&operation[realtolongtest_type], &a, line);
    /*--- return a.dvar; ---*/
    return FIX32_TO_INT32(a.lvar);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static long isneg(struct _mathtest a, unsigned int line) {
    /*--- return a.dvar < 0.0f ? 1 : 0; ---*/
    return a.lvar < 0 ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static long gt_zero(struct _mathtest a, unsigned int line) {
    /*--- return a.dvar > 0.0f ? 1 : 0; ---*/
    return a.lvar > 0 ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int bit_test(long a) {
    int bits;
    if(a < 0) {
        a = -a;
    }
    for(bits = 0; a ; a >>= 1, bits++);
    return bits;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void display_stat(void) {
    int i;
    for(i = multest_type; i < max_operation_type; i++) {
        struct _mathtest_entry *entry = &operation[i];
        printf("%s:\n", i == multest_type ? "mul" :
                        i == addtest_type ? "add" :
                        i == subtest_type ? "sub" :
                        i == longtorealtest_type ? "longtoreal" :
                        i == reciprocaltest_type ? "reciprocal" :
                        i == realtolongtest_type ? "realtolong" : "??");
        printf("min: line: %d: %e(%ld/%lx))\n",
                        entry->triple[minval].line,
                        entry->triple[minval].dval,
                        entry->triple[minval].lval,
                        entry->triple[minval].lval
                        );
        printf("max: line: %d: %e(%ld/%lx) - Bits: %d)\n",
                        entry->triple[maxval].line,
                        entry->triple[maxval].dval,
                        entry->triple[maxval].lval,
                        entry->triple[maxval].lval,
                        bit_test(entry->triple[maxval].lval)
                        );
        printf("maxdiff: line: %d %e(%ld/%lx)\n",
                        entry->triple[maxabweich].line,
                        entry->triple[maxabweich].dval,
                        entry->triple[maxabweich].lval,
                        entry->triple[maxabweich].lval
                        );

        if(i == multest_type) {
            printf("max bits for multiplication: %ld\n", entry->triple[mul_maxbits].lval);
        }
    }
}

#define real struct _mathtest

#define MUL(a,b)        multest(a,b, __LINE__)
#define MUL_LR(a,b)     mullongtest(a,b, __LINE__)
#define DIV_RL(a,b)     divlongtest(a, b, __LINE__)

#define ADD(a,b)        addtest(a,b, __LINE__)
#define ADD3(a,b,c)     add3test(a,b,c, __LINE__)
#define SUB(a,b)        subtest(a,b, __LINE__)
#define CONST(a)        {a, (a) * (1<< FRACTION_SHIFT32)}
#define REALSET(a,b)    (a).dvar = b, (a).lvar = (b) * (1<< FRACTION_SHIFT32)
#define CONVERT_TOSAMPLE(a) (short)realtolongtest(a, __LINE__)

#define REAL_TO_LONG(a)         realtolongtest(a, __LINE__)
#define LONG_TO_REAL(a)         longtoreal(a, __LINE__)
#define RECIPROCAL_TO_REAL(a)   reciprocaltest(a, __LINE__)
#define IS_NEG(a)               isneg(a, __LINE__)
#define GT_ZERO(a)              gt_zero(a, __LINE__)
#else
#define real double

#define MUL(a,b)        ((a) * (b))
#define MUL_LR(a,b)     ((a) * (b))
#define DIV_RL(a,b)     ((a) / (b))
#define ADD(a,b)        ((a) + (b))
#define ADD3(a,b, c)    ((a) + (b) + (c))
#define SUB(a,b)        ((a) - (b))
#define CONST(a)        ((double)(a))
#define REALSET(a,b )   (a) = CONST(b)
#define CONVERT_TOSAMPLE(a) (short)(a)

#define REAL_TO_LONG(a)         (long)(a)
#define LONG_TO_REAL(a)         (double)(a)
#define RECIPROCAL_TO_REAL(a)   (1.0f / (a))
#define IS_NEG(a)               ((a) < 0.0f) ? 1 : 0
#define GT_ZERO(a)              ((a) > 0.0f) ? 1 : 0
#define  display_stat()
#endif/*--- #if defined(TEST) ---*/

#endif/*--- #if defined(USE_FLOAT) ---*/

/*-------------------------------------------------------------------------------------*\
   USE_32 BIT USE_32 BIT USE_32 BIT USE_32 BIT USE_32 BIT USE_32 BIT USE_32 BIT 
\*-------------------------------------------------------------------------------------*/
#if defined(USE_INT32)
#undef real
#define real     sint32

#define MUL(a,b)              MUL_FIX32(a,b)
#define MUL_LR(a,b)           MUL_FIX32_LONG(a,b)
#define DIV_RL(a,b)           ((a) / (b))
#define CONST(a)              CONST_FIX32(a)
#define REALSET(a,b )         ((a) = CONST_FIX32(b))

#define RECIPROCAL_TO_REAL(a) RECIPROCAL_FIX32(a)
#define REAL_TO_LONG(a)       FIX32_TO_INT32(a)
#define LONG_TO_REAL(a)       LONG_TO_FIX32(a)
#define ADD(a,b)              ADD_FIX32(a,b)
#define ADD3(a,b,c)           ADD3_FIX32(a,b,c)
#define SUB(a,b)              SUB_FIX32(a,b)
#define IS_NEG(a)             ((a) < 0) ? 1 : 0
#define GT_ZERO(a)            ((a) > 0) ? 1 : 0

#define CONVERT_TOSAMPLE(a) ((signed long)(a) >> FRACTION_SHIFT32)  
#define  display_stat()

#endif/*--- #if defined(USE_INT32) ---*/

#endif/*--- #ifndef __math_plc_h__ ---*/
