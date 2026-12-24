   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       gainquant.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   #include "iLBC_define.h"
#if V_FLOAT
   #include <math.h>
   #include <limits.h>
#endif
   #include "constants.h"
   #include "iLBC_filter.h"
	#include "intops.h"
   #include "gainquant.h"

   /*----------------------------------------------------------------*
    *  quantizer for the gain in the gain-shape coding of residual
    *---------------------------------------------------------------*/
#if V_FLOAT_E   
   float gainquant(/* (o) quantized gain value */
       float in,       /* (i) gain value */
       float maxIn,/* (i) maximum of gain value */
       int cblen,      /* (i) number of quantization indices */
       int *index      /* (o) quantization index */
   ){
       int i, tindex;
       float minmeasure,measure, scale;
	   const float *cb;
   
       /* ensure a lower bound on the scaling factor */
   
       scale=maxIn;
       
       if (scale<0.1) {
           scale=(float)0.1;
       }
   
       /* select the quantization table */
       
       if (cblen == 8) {
           cb = gain_sq3Tbl;
       } else if (cblen == 16) {
           cb = gain_sq4Tbl;
       } else  {
           cb = gain_sq5Tbl;
       }
   
       /* select the best index in the quantization table */
       
       minmeasure=10000000.0;
       tindex=0;
       for (i=0; i<cblen; i++) {
           measure=(in-scale*cb[i])*(in-scale*cb[i]);
           
           if (measure<minmeasure) {
               tindex=i;
               minmeasure=measure;
           }
       }
       *index=tindex;
          
       /* return the quantized value */
       
       return scale*cb[tindex];
   }
#endif

   int i_gainquant(/* (o) quantized gain value */
	   int in,       /* (i) gain value */
	   int scale,/* (i) maximum of gain value */
	   int stage,      /* (i) number of quantization indices */
	   int *index      /* (o) quantization index */
	   )
   {
       static const int * const tables[] = { i_gain_sq5Tbl, i_gain_sq4Tbl, i_gain_sq3Tbl };
	   int i, tindex;
	   int minmeasure,measure;
	   const int *cb = tables[stage];
	   int res;
	   int exp;
       int cblen = 32 >> stage;

	   /* select the best index in the quantization table */

	   minmeasure=10000000;		// todo co
	   tindex=0;
	   exp=0;
	   i=0;
	   do {
		   res=((scale*cb[i])>>LSF_S_GAIN)>>exp;	
		   measure=((in>>exp)-res);
		   if ((measure)>LSF_CB || (measure)<-LSF_CB) {
				exp++;
				measure>>=1;
				minmeasure>>=2;
		   }
		   measure*=measure;
		   if (measure<minmeasure) {
			   tindex=i;
			   minmeasure=measure;
		   }
	   }while((++i)<cblen);

	   *index=tindex;

	   /* return the quantized value */
	   return (scale*cb[tindex])>>LSF_S_GAIN;
   }

   /*----------------------------------------------------------------*
    *  decoder for quantized gains in the gain-shape coding of 
    *  residual                          
    *---------------------------------------------------------------*/
#if V_FLOAT   
   float gaindequant(  /* (o) quantized gain value */
       int index,      /* (i) quantization index */
       float maxIn,/* (i) maximum of unquantized gain */
       int cblen       /* (i) number of quantization indices */
   ){
       float scale;
   
       /* obtain correct scale factor */
   
       scale=(float)fabs(maxIn);
       
       if (scale<0.1) {
           scale=(float)0.1;
       }
   
       /* select the quantization table and return the decoded value */
   
       if (cblen==8) {
           return scale*gain_sq3Tbl[index];
       } else if (cblen==16) {
           return scale*gain_sq4Tbl[index];
       }
       else if (cblen==32) {
           return scale*gain_sq5Tbl[index];
       }
   
       return 0.0;
   }
#endif   
