   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       createCB.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #ifndef __iLBC_CREATECB_H
   #define __iLBC_CREATECB_H
	
	#include "basop.h"
   
#if V_FLOAT
   void filteredCBvecs(
       float *cbvectors,   /* (o) Codebook vector for the 
                                  higher section */
       float *mem,         /* (i) Buffer to create codebook 
                                  vectors from */
       int lMem        /* (i) Length of buffer */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_filteredCBvecs(
       int *cbvectors,   /* (o) Codebook vector for the 
                                  higher section */
       const int *mem,         /* (i) Buffer to create codebook 
                                  vectors from */
       int lMem        /* (i) Length of buffer */
   );

#if V_FLOAT
   void searchAugmentedCB(
       int low,        /* (i) Start index for the search */
       int high,           /* (i) End index for the search */
       int stage,          /* (i) Current stage */
       int startIndex,     /* (i) CB index for the first 
                                  augmented vector */
       float *target,      /* (i) Target vector for encoding */
       float *buffer,      /* (i) Pointer to the end of the 
                                  buffer for augmented codebook 
                                  construction */
       float *max_measure, /* (i/o) Currently maximum measure */
       int *best_index,/* (o) Currently the best index */
       float *gain,    /* (o) Currently the best gain */
       float *energy,      /* (o) Energy of augmented 
                                  codebook vectors */
       float *invenergy/* (o) Inv energy of aug codebook 
                                  vectors */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_searchAugmentedCB(
       int low,        /* (i) Start index for the search */
       int high,           /* (i) End index for the search */
       int stage,          /* (i) Current stage */
       int startIndex,     /* (i) CB index for the first 
                                  augmented vector */
       const int *target,      /* (i) Target vector for encoding */
       const int *buffer,      /* (i) Pointer to the end of the 
                                  buffer for augmented codebook 
                                  construction */
       int *max_measure, /* (i/o) Currently maximum measure */
       int *best_index,/* (o) Currently the best index */
       int *gain,    /* (o) Currently the best gain */
       int *energy,      /* (o) Energy of augmented 
                                  codebook vectors */
       int *pexp_e,	/* (o) Inv energy of aug codebook 
                                  vectors */
	   int *exp_cross				/* Exponent of crossDot */
   );

#if V_FLOAT
   void createAugmentedVec(
       int index,          /* (i) Index for the aug vector 
                                  to be created */
       float *buffer,      /* (i) Pointer to the end of the 
                                  buffer for augmented codebook 
                                  construction */
       float *cbVec    /* (o) The construced codebook vector */
   );
#endif

   void SHLIB_LOCAL_SYMBOL i_createAugmentedVec(
       int index,			/* (i) Index for the aug vector 
                                  to be created */
       const int *buffer,   /* (i) Pointer to the end of the 
                                  buffer for augmented codebook 
                                  construction */
       int *cbVec			/* (o) The construced codebook vector */
   );

   
/* Get gain and measure (stage=0) */
//void i_getMeasureAndFtp_0(int *measure, int *ftmp, int ppe, int *pCrossDot, int *exp_e, int *pexp_cross);
/* Get gain and measure (stage>0) */
//void i_getMeasureAndFtp(int *measure, int *ftmp, int ppe, int *pCrossDot, int *exp_e, int *pexp_cross);
/* Get crossDot */
//void i_GetCrossDot(int *pCrossDot, int *pexp_cross, int*pa, int *pb, int len);
/* Shift the value into short range */
//void i_AlignShort(int *pVal, int *pexp);
/* Correct exponents for measure and max_measure */
//void i_correctExp(int exp_cross, int *pexp_mes, int *pmax_measure, int *pmeasure);

/*
	Get current measure and gain 
*/
static inline int i_getMeasureAndFtp(int *measure, int ppe, int crossDot, int exp_e, int exp_cross, int state)
{
	if (unlikely(ppe==0)) {
		*measure=0;
        return 0;
	}
	else {
        int ftmp;
        int exp=exp_cross-exp_e;

        if (exp>=0) {
			ppe>>=exp;
			if (ppe==0)
				ppe=1;
		}
		else {
			crossDot>>=-exp;
		}

	   	ftmp = (((crossDot)<<LSF_S_GAIN)/ppe);
        if(state == 0)
            *measure = -10000000;
		if ((state  ||  likely(crossDot > 0))  &&  
            (ftmp<i_CB_MAXGAIN) && (ftmp>-i_CB_MAXGAIN)) {
			*measure=(ftmp)*(crossDot);
		}
	    return ftmp;
	}
}

   /* crossDot calculation */
static inline int i_GetCrossDot(const int*pa, const int *pb, int len)
{
		int j=0, crossDot=0;
		do {
   			crossDot+=(*pa++)*(*pb++);
		}while((++j)<len);

		return crossDot;
}

	/* Shift the value into short range */
#if 0
extern inline int i_AlignShort(int val, int *pexp) {
	if ((val>MAX_16) || (val<MIN_16)) {
		int	sign = val>>31;
		val=L_abs(val);
		if (val>(1<<23)) {
			(*pexp)+=7;
			val>>=7;
		}
		while (val>LSF_CB) 
		{
			(*pexp)++;
			val>>=1;
		}
		val^=sign;
	}
	return val;
}

#else

/* Shift the value into short range */
static inline int i_AlignShort(int val, int *pexp) {
	if ((val>MAX_16) || (val<MIN_16)) {
		int	exp=16-norm_l(val);
		val>>=exp;
		*pexp+=exp;
	}
	return val;
}
#endif

/* Correct exponents and measure */
static inline void i_correctExp(int exp_cross, int *pexp_mes, int *pmax_measure, int *pmeasure){
		if (exp_cross>(*pexp_mes)) {
			(*pmax_measure)>>=(exp_cross-(*pexp_mes));
			(*pexp_mes)=exp_cross;
		}
		else {
			*pmeasure >>= (*pexp_mes-exp_cross);
		}
	}

#endif
   
   
