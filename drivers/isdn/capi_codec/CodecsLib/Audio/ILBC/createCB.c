   
   
   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       createCB.c
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "basop.h"
   #include "iLBC_define.h"
   #include "constants.h"
   #include "createCB.h"
   #include "intops.h" 
#if V_FLOAT_E
   #include <math.h>
   #include <limits.h>
#endif

   /*----------------------------------------------------------------*
    *  Construct an additional codebook vector by filtering the
    *  initial codebook buffer. This vector is then used to expand
    *  the codebook with an additional section.
    *---------------------------------------------------------------*/
   
#if V_FLOAT_E
   void filteredCBvecs(
       float *cbvectors,   /* (o) Codebook vectors for the 
                                  higher section */
       float *mem,         /* (i) Buffer to create codebook 
                                  vector from */
       int lMem        /* (i) Length of buffer */
   ){
       int j, k;
       const float *pp, *pp1;
       float tempbuff2[CB_MEML+CB_FILTERLEN];
       float *pos;
       memset(tempbuff2, 0, (CB_HALFFILTERLEN-1)*sizeof(float));
       memcpy(&tempbuff2[CB_HALFFILTERLEN-1], mem, lMem*sizeof(float));
       memset(&tempbuff2[lMem+CB_HALFFILTERLEN-1], 0,(CB_HALFFILTERLEN+1)*sizeof(float));
   
       /* Create codebook vector for higher section by filtering */
   
       /* do filtering */
       pos=cbvectors;
       memset(pos, 0, lMem*sizeof(float));
	   k=0;
	   do {
		   pp=&tempbuff2[k];
           pp1=&cbfiltersTbl[CB_FILTERLEN-1];
           for (j=0;j<CB_FILTERLEN;j++) {
				(*pos)+=(*pp++)*(*pp1--);
           }
           pos++;
       }
	   while ((++k)<lMem);
   }
#endif

   void i_filteredCBvecs(
       int *cbvectors,   /* (o) Codebook vectors for the 
                                  higher section */
       const int *mem,         /* (i) Buffer to create codebook 
                                  vector from */
       int lMem        /* (i) Length of buffer */
   ){
       int tempbuff2[CB_MEML+CB_FILTERLEN], k;

	   memset(tempbuff2, 0, (CB_HALFFILTERLEN-1)*sizeof(int));
       memcpy(&tempbuff2[CB_HALFFILTERLEN-1], mem, lMem*sizeof(int));
       memset(&tempbuff2[lMem+CB_HALFFILTERLEN-1], 0, (CB_HALFFILTERLEN+1)*sizeof(int));

       /* Create codebook vector for higher section by filtering */
   
       /* do filtering */
#ifdef WIN32
       /* ">> LSF_S_QUANT" auch nach Summe möglich */
       for(k = 0; k < lMem; ++k)
           assert(L_abs(mem[k]) <= 325228/8);
#endif

       k=0;
       do {
           const int *pp=&tempbuff2[k];
#ifdef BASOP_MIPS_OPTIMIZE
           int hi;
           unsigned int lo;
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           asm __volatile__ ("madd %0, %1" :: "r" (pp[0]), "r" (-276));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[1]), "r" (686));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[2]), "r" (-1180));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[3]), "r" (5843));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[4]), "r" (6603));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[5]), "r" (-1510));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[6]), "r" (892));
           asm __volatile__ ("madd %0, %1" :: "r" (pp[7]), "r" (-280));
           asm __volatile__ ("mflo %0" : "=r" (lo));
           asm __volatile__ ("mfhi %0" : "=r" (hi));
           *cbvectors++ = (hi << (32 - LSF_S_QUANT)) | (lo >> LSF_S_QUANT);
#else
           int v;
           v =((pp[0])*(-276))>>LSF_S_QUANT;
           v+=((pp[1])*(686))>>LSF_S_QUANT;
           v+=((pp[2])*(-1180))>>LSF_S_QUANT;
           v+=((pp[3])*(5843))>>LSF_S_QUANT;
           v+=((pp[4])*(6603))>>LSF_S_QUANT;
           v+=((pp[5])*(1510))>>LSF_S_QUANT;
           v+=((pp[6])*(892))>>LSF_S_QUANT;
           v+=((pp[7])*(-280))>>LSF_S_QUANT;
           *cbvectors++ = v;
#endif
       }while((++k)<lMem);
   }
      
   /*----------------------------------------------------------------*
    *  Search the augmented part of the codebook to find the best
    *  measure.
    *----------------------------------------------------------------*/
   
#if V_FLOAT_E
   void searchAugmentedCB(
       int low,        /* (i) Start index for the search */
       int high,           /* (i) End index for the search */
       int stage,          /* (i) Current stage */
       int startIndex,     /* (i) Codebook index for the first 
                                  aug vector */
       float *target,      /* (i) Target vector for encoding */
       float *buffer,      /* (i) Pointer to the end of the buffer for
                                  augmented codebook construction */
       float *max_measure, /* (i/o) Currently maximum measure */
       int *best_index,/* (o) Currently the best index */
       float *gain,    /* (o) Currently the best gain */
       float *energy,      /* (o) Energy of augmented codebook 
                                  vectors */
       float *invenergy/* (o) Inv energy of augmented codebook 
                                  vectors */
   ) {
       int icount, ilow, j, tmpIndex;
       float *pp, *ppo, *ppi, *ppe, crossDot, alfa; 
       float weighted, measure, nrjRecursive;
       float ftmp;
   
       /* Compute the energy for the first (low-5) 
          noninterpolated samples */
       nrjRecursive = (float) 0.0;
       pp = buffer - low + 1;
       for (j=0; j<(low-5); j++) {
           nrjRecursive += ( (*pp)*(*pp) );
           pp++;
       }
       ppe = buffer - low;
   
   
       for (icount=low; icount<=high; icount++) {
   
           /* Index of the codebook vector used for retrieving 
              energy values */
           tmpIndex = startIndex+icount-20;
   
           ilow = icount-4;
               
           /* Update the energy recursively to save complexity */
           nrjRecursive = nrjRecursive + (*ppe)*(*ppe);
           ppe--;
           energy[tmpIndex] = nrjRecursive;
   
           /* Compute cross dot product for the first (low-5) 
              samples */
           crossDot = (float) 0.0;
           pp = buffer-icount;
           for (j=0; j<ilow; j++) {
               crossDot += target[j]*(*pp++);
           }
   
           /* interpolation */
           alfa = (float) 0.2;
           ppo = buffer-4;
           ppi = buffer-icount-4;
           for (j=ilow; j<icount; j++) {
               weighted = ((float)1.0-alfa)*(*ppo)+alfa*(*ppi);
               ppo++;
               ppi++;
               energy[tmpIndex] += weighted*weighted;
               crossDot += target[j]*weighted;
               alfa += (float)0.2;
           }
   
           /* Compute energy and cross dot product for the 
              remaining samples */
           pp = buffer - icount;
           for (j=icount; j<SUBL; j++) {
               energy[tmpIndex] += (*pp)*(*pp);
   	   		   if ((energy[tmpIndex] > (1<<30))&& stage>0) {
				   energy[tmpIndex]=energy[tmpIndex];
			   }

               crossDot += target[j]*(*pp++);
           }
           
           if (energy[tmpIndex]>0.0) {
               //invenergy[tmpIndex]=(float)1.0/(energy[tmpIndex]+EPS);
				invenergy[tmpIndex]=(energy[tmpIndex]+EPS);
		  } else {
               invenergy[tmpIndex] = (float) 0.0;
           }
           
           if (stage==0) {
               measure = (float)-10000000.0;
               
               if (crossDot > 0.0) {
				   if (invenergy[tmpIndex]==0)
					   measure=0;
				   else
						measure = crossDot*crossDot/invenergy[tmpIndex];
               }
           }
           else {
				   if (invenergy[tmpIndex]==0)
					   measure=0;
				   else
						measure = crossDot*crossDot/invenergy[tmpIndex];
           }
       
           /* check if measure is better */
			if (invenergy[tmpIndex]==0)
				ftmp=0;
			else
				ftmp = crossDot/invenergy[tmpIndex];
           
           if ((measure>*max_measure) && (fabs(ftmp)<CB_MAXGAIN)) {
               *best_index = tmpIndex;
               *max_measure = measure;
               *gain = ftmp;
           }
       }
   }
#endif

   /*----------------------------------------------------------------*
    *  Search the augmented part of the codebook to find the best
    *  measure.
    *----------------------------------------------------------------*/
   
   void i_searchAugmentedCB(
		int low,        /* (i) Start index for the search */
		int high,           /* (i) End index for the search */
		int stage,          /* (i) Current stage */
		int startIndex,     /* (i) Codebook index for the first 
						   aug vector */
		const int *target,      /* (i) Target vector for encoding */
		const int *buffer,      /* (i) Pointer to the end of the buffer for augmented codebook construction */
		int *max_measure, /* (i/o) Currently maximum measure */
		int *best_index,/* (o) Currently the best index */
		int *gain,    /* (o) Currently the best gain */
		int *energy,      /* (o) Energy of augmented codebook vectors */
		int *pexp_e,	/* (o) Exponent of energy of augmented codebook vectors */
	    int *pexp_cross				/* Exponent of crossDot */
 )
   {
	   int icount, measure=0, nrjRecursive, exp_0=0;
       const int *pp, *ppe;

	   /* Compute the energy for the first (low-5) 
	   noninterpolated samples */
	   nrjRecursive = 0;
	   pp = buffer - low + 1;
	   ppe = pp+1;

#ifdef BASOP_MIPS_OPTIMIZE
       {
           int hi;
           unsigned int lo;
           int j;
           asm __volatile__ ("mthi $0");
           asm __volatile__ ("mtlo $0");
           for (j=0; j<(low-5); j++)
               asm __volatile__ ("madd %0, %0" :: "r" (*pp++));
           asm __volatile__ ("MFLO %0" : "=r" (lo));
           asm __volatile__ ("MFHI %0" : "=r" (hi));
           if(hi == 0) {
               if(lo & 0x80000000) {
                   nrjRecursive = lo >> 1;
                   exp_0 = 1;
               }
               else {
                   nrjRecursive = lo;
                   exp_0 = 0;
               }
           }
           else {
               exp_0 = norm_l_p(hi);
               nrjRecursive = hi << exp_0;
               exp_0 = 32 - exp_0;
               nrjRecursive |= lo >> exp_0;
           }
       }
#else
       {
           int j;
           for (j=0; j<(low-5); j++) {
               nrjRecursive += ( (*pp)*(*pp) )>>exp_0;
               if (unlikely(nrjRecursive & 0x80000000)) {
                   nrjRecursive=(unsigned)nrjRecursive>>1;
                   exp_0++;
               }
               pp++;
           }
       }
#endif

       pexp_e += startIndex;
       energy += startIndex;
       icount=low;
       do {
           int j, ener, exp_e, crossDot, alfa, ftmp, exp_cross;
           const int *ppi;
           /* Index of the codebook vector used for retrieving 
           energy values */

           /* Update the energy recursively to save complexity */
           nrjRecursive = nrjRecursive + (((*ppe)*(*ppe))>>exp_0);
           if (unlikely(nrjRecursive & 0x80000000)) {
               exp_0++;
               nrjRecursive=(unsigned)nrjRecursive>>1;
           }
           ppe--;
           ener = nrjRecursive;
           exp_e = exp_0;

           /* Compute cross dot product for the first (low-5) samples */
		   j=0;
           crossDot=0;
           do {
               crossDot += target[j] * buffer[j-icount];
           }while(++j < icount-4);

           /* interpolation */
           alfa = 2;
           ppi = buffer-icount-4;
           for (j=-4; j<0; j++) {
               int weighted = (buffer[j] * (10-alfa) + *ppi++ * alfa)/10;
               ener +=((weighted*weighted)>> exp_e);  //+(exp_w<<1)
               if (unlikely(ener & 0x80000000)) {
                   ener=(unsigned)ener>>1;
                   exp_e++;
               }
               crossDot+=target[j+icount]*weighted;		// +exp_w
               alfa += 2;
           }

           /* Compute energy and cross dot product for the 
           remaining samples */
           for (j=icount; j<SUBL; j++) {
               ener += ((*ppi)*(*ppi))>> exp_e;
               if (unlikely(ener & 0x80000000)) {
                   ener=(unsigned)ener>>1;
                   exp_e++;
               }
               crossDot+=target[j]*(*ppi++);
           }
           exp_cross = 0;
           crossDot=i_AlignShort(crossDot, &exp_cross);

           *pexp_e = exp_e;
           ftmp=i_getMeasureAndFtp(&measure, ener, crossDot, exp_e, exp_cross, stage);
           i_correctExp(exp_cross, pexp_cross, max_measure, &measure);

           if (measure>*max_measure) {
               *best_index = startIndex;
               *max_measure = measure;
               *gain = ftmp;
           }
           startIndex++;
           pexp_e++;
           *energy++ = ener;
       }while(++icount<=high);
   }
   
#if V_FLOAT
   /*----------------------------------------------------------------*
    *  Recreate a specific codebook vector from the augmented part.
    *
    *----------------------------------------------------------------*/
   
   void createAugmentedVec(
       int index,      /* (i) Index for the augmented vector 
                              to be created */
       float *buffer,  /* (i) Pointer to the end of the buffer for
                              augmented codebook construction */
       float *cbVec/* (o) The construced codebook vector */
   ) {
       int ilow, j;
       float *pp, *ppo, *ppi, alfa, alfa1, weighted;
   
       ilow = index-5;
               
       /* copy the first noninterpolated part */
   
       pp = buffer-index;
       memcpy(cbVec,pp,sizeof(float)*index);
   
       /* interpolation */
   
       alfa1 = (float)0.2;
       alfa = 0.0;
       ppo = buffer-5;
       ppi = buffer-index-5;
       for (j=ilow; j<index; j++) {
           weighted = ((float)1.0-alfa)*(*ppo)+alfa*(*ppi);
           ppo++;
           ppi++;
           cbVec[j] = weighted;
           alfa += alfa1;
       }
   
       /* copy the second noninterpolated part */
   
       pp = buffer - index;
       memcpy(cbVec+index,pp,sizeof(float)*(SUBL-index));
   }
#endif

    /*----------------------------------------------------------------*
    *  Recreate a specific codebook vector from the augmented part.
    *
    *----------------------------------------------------------------*/
   
   void i_createAugmentedVec(
       int index,      /* (i) Index for the augmented vector 
                              to be created */
       const int *buffer,  /* (i) Pointer to the end of the buffer for
                              augmented codebook construction */
       int *cbVec/* (o) The construced codebook vector */
   ) {
       int j, alfa;
       const int *pp, *ppi;

       /* copy the first noninterpolated part */

       pp = buffer-index;
       memcpy(cbVec,pp,sizeof(int)*index);

       /* interpolation */

       alfa = 0;
       ppi = buffer-5-index;
	   j=index-5;
	   do {
           cbVec[j] = ((10-alfa)*(ppi[index])+alfa*(*ppi))/10;
           ppi++;
//		   i_CLIP_16(&cbVec[j]);
           alfa += 2;
       }while((++j)<index);

       /* copy the second noninterpolated part */

       pp = buffer - index;
       memcpy(cbVec+index,pp,sizeof(int)*(SUBL-index));
   }
