   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       enhancer.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   #include "basop.h"
   #include "iLBC_define.h"

#if V_FLOAT_D
   #include <math.h>
#endif
   #include "constants.h"
   #include "iLBC_filter.h"
	#include "intops.h"
   #include "enhancer.h"

static const int i_polyphaserTbl[ENH_UPS0][(2*ENH_FL0+1)]={	// 1<<13-1
    {     0,     0,     0,  8191,     0,     0,      0},
    {   128,  -630,  2362,  7061,  -872,   154,   -128},
    {   194, -1018,  4927,  4927, -1018,   194,   -194},
    {   154,  -872,  7061,  2362,  -630,   128,   -154}
};
static const int i_enh_plocsTbl[ENH_NBLOCKS_TOT] = {
    40, 120, 200, 280, 360, 440, 520, 600
};


 static int i_NearestNeighbor(
       const int *array,   /* (i) data array */
       int value/* (i) value */
   );
 static void i_enhancer(
       int *odata,       /* (o) smoothed block, dimension blockl */
       int *idata,       /* (i) data buffer used for enhancing */
       int centerStartPos, /* (i) first sample current block  */
       int *period,      /* (i) pitch period array */
       iLBC_Dec_Inst_t *iLBCdec_inst   /* (i) buffers etc */
   );
static void i_mycorr1( 
       int* corr,    /* (o) correlation of seq1 and seq2 */
       const int* seq1,    /* (i) first sequence */
       int dimDiff,           /* (i) dimension first seq1 */
       const int *seq2  /* (i) second sequence */
   );

static void i_mycorr2( 
       int* corr,    /* (o) correlation of seq1 and seq2 */
       const int* seq1,    /* (i) first sequence */
       const int *seq2  /* (i) second sequence */
   );
static void i_refiner(
       int *seg,         /* (o) segment array */
       int *updStartPos, /* (o) updated start point */
       const int* idata,       /* (i) original data buffer */
       int centerStartPos, /* (i) beginning center segment */
       int estSegPos/* (i) estimated beginning other segment */
   );

#if V_FLOAT
   /*----------------------------------------------------------------*
    * Find index in array such that the array element with said
    * index is the element of said array closest to "value" 
    * according to the squared-error criterion
    *---------------------------------------------------------------*/
   
   void NearestNeighbor(
       int   *index,   /* (o) index of array element closest 
                              to value */
       const float *array,   /* (i) data array */
       float value,/* (i) value */
       int arlength/* (i) dimension of data array */
   ){
       int i;
       float bestcrit,crit;
   
       crit=array[0]-value;
       bestcrit=crit*crit;
       *index=0;
       for (i=1; i<arlength; i++) {
           crit=array[i]-value;
           crit=crit*crit;
           
           if (crit<bestcrit) {
               bestcrit=crit;
               *index=i;
           }
       }
   }
#endif

      int i_NearestNeighbor(
       const int *array,   /* (i) data array */
       int value/* (i) value */
   ){
       int i;
       int bestcrit,crit;
	   int index=0;
   
       bestcrit=L_abs(*array++-value);
	   i=1;
	   do {
           crit=L_abs(*array++-value);
           if (crit<bestcrit) {
               bestcrit=crit;
               index=i;
           }
       } while((++i)<ENH_NBLOCKS_TOT);
	   return index;
   }

   /*----------------------------------------------------------------*
    * compute cross correlation between sequences
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   void mycorr1( 
       float* corr,    /* (o) correlation of seq1 and seq2 */
       float* seq1,    /* (i) first sequence */
       int dim1,           /* (i) dimension first seq1 */
       const float *seq2,  /* (i) second sequence */
       int dim2        /* (i) dimension seq2 */
   ){
       int i,j;
   
       for (i=0; i<=dim1-dim2; i++) {
           corr[i]=0.0;
           for (j=0; j<dim2; j++) {
               corr[i] += seq1[i+j] * seq2[j];
           }
       }
   }
#endif   
    /*----------------------------------------------------------------*
    * compute cross correlation between sequences
    *---------------------------------------------------------------*/
   
   void i_mycorr1( 
       int* corr,    /* (o) correlation of seq1 and seq2 */
       const int* seq1,    /* (i) first sequence */
       int dimDiff,           /* (i) dimension first seq1 */
       const int *seq2  /* (i) second sequence */
   ){
       int i,j;
	   int exp=7,maxVal=0;


       for (i=0; i<=dimDiff; i++, seq1++) {
           int c = 0;
		   j=0;
		   do {
              c+= (seq1[j] * seq2[j])>>exp;
           } while ((++j)<ENH_BLOCKL);
           corr[i] = c;
		   if (L_abs(c)>maxVal) {
				maxVal=L_abs(c);
		   }
       }
	   if (unlikely(maxVal>MAX_16)) {
			int norm_e=16-norm_l_p(maxVal);
			for (i=0; i<=dimDiff; i++) {
				corr[i]>>=norm_e;
			}		
	   }
   }

      void i_mycorr2(
       int* corr,    /* (o) correlation of seq1 and seq2 */
       const int* seq1,    /* (i) first sequence */
       const int *seq2  /* (i) second sequence */
   ){
       int i;
   
	   i=0;
	   do {
           int c;
           c  = seq1[i  ] * seq2[0];
           c += seq1[i+1] * seq2[1];
           c += seq1[i+2] * seq2[2];
           c += seq1[i+3] * seq2[3];
           c += seq1[i+4] * seq2[4];
           c += seq1[i+5] * seq2[5];
           c += seq1[i+6] * seq2[6];
           corr[i] = c >> LSF_S_QUANT;
       }while((++i)<=ENH_VECTL-7);
   }

#if V_FLOAT_E
   /*----------------------------------------------------------------*
    * upsample finite array assuming zeros outside bounds
    *---------------------------------------------------------------*/
   
   void enh_upsample( 
       float* useq1,   /* (o) upsampled output sequence */
       float* seq1,/* (i) unupsampled sequence */
       int dim1,       /* (i) dimension seq1 */
       int hfl         /* (i) polyphase filter length=2*hfl+1 */
   ){
       float *pu,*ps;
       int i,j,k,q,filterlength,hfl2;
       const float *polyp[ENH_UPS0]; /* pointers to 
                                        polyphase columns */
       const float *pp;
   
       /* define pointers for filter */
   
       filterlength=2*hfl+1;
       
       if ( filterlength > dim1 ) {
           hfl2=(int) (dim1/2);
           for (j=0; j<ENH_UPS0; j++) {
               polyp[j]=polyphaserTbl+j*filterlength+hfl-hfl2;
           }
           hfl=hfl2;
           filterlength=2*hfl+1;
       }
       else {
           for (j=0; j<ENH_UPS0; j++) {
               polyp[j]=polyphaserTbl+j*filterlength;
           }
       }
   
       /* filtering: filter overhangs left side of sequence */
   
       pu=useq1;
       for (i=hfl; i<filterlength; i++) { 
           for (j=0; j<ENH_UPS0; j++) {
               *pu=0.0;
               pp = polyp[j];
               ps = seq1+i;
               for (k=0; k<=i; k++) {
                   *pu += *ps-- * *pp++;
               }
               pu++;
           }
       }
   
       /* filtering: simple convolution=inner products */
   
       for (i=filterlength; i<dim1; i++) {
           for (j=0;j<ENH_UPS0; j++){
               *pu=0.0;
               pp = polyp[j];
               ps = seq1+i;
               for (k=0; k<filterlength; k++) {
                   *pu += *ps-- * *pp++;
               }
               pu++;
           }
       }
   
       /* filtering: filter overhangs right side of sequence */
   
       for (q=1; q<=hfl; q++) { 
           for (j=0; j<ENH_UPS0; j++) {
               *pu=0.0;
               pp = polyp[j]+q;
               ps = seq1+dim1-1;
               for (k=0; k<filterlength-q; k++) {
                   *pu += *ps-- * *pp++;
               }
               pu++;
           }
       }
   }
#endif

   /*----------------------------------------------------------------*
    * upsample finite array assuming zeros outside bounds
    *---------------------------------------------------------------*/
   
   static void i_enh_upsample( 
       int* useq1,   /* (o) upsampled output sequence */
       int* seq1,/* (i) unupsampled sequence */
       int dim1       /* (i) dimension seq1 */
   ){
       int *pu,*ps;
       int i,j,k,q,filterlength,hfl2,hfl;
       const int (*polyp)[2*ENH_FL0+1]; /* pointers to 
                                        polyphase columns */
       const int *pp;

       /* define pointers for filter */
       if ( (2*ENH_FL0+1) > dim1 ) {
           hfl2=(dim1>>1);
		   polyp=(const int(*)[2*ENH_FL0+1])((const int*)i_polyphaserTbl+(ENH_FL0-hfl2));
           hfl=hfl2;
           filterlength=(hfl<<1)+1;
       }
       else {
			polyp=i_polyphaserTbl;
            hfl=ENH_FL0;
            filterlength=2*ENH_FL0+1;
       }

       /* filtering: filter overhangs left side of sequence */

       pu=useq1;
       i=hfl;
       do { 
           for(j = 0; j < ENH_UPS0; ++j) {
               int s = 0;
               pp = polyp[j];
               ps = seq1+i;
               k = i;
               do {
				   s += (*ps-- * *pp++)>>LSF_S_QUANT;
               }while(--k >= 0);
               *pu++ = s;
           }
       }while(++i<filterlength);

       /* filtering: simple convolution=inner products */

       while(i<dim1) {
           for(j = 0; j < ENH_UPS0; ++j) {
               int s = 0;
               pp = polyp[j];
               ps = seq1+i;
               k = filterlength;
               do {
				   s += (*ps-- * *pp++)>>LSF_S_QUANT;
               }while(--k > 0);
               *pu++ = s;
           }
           ++i;
       }

       /* filtering: filter overhangs right side of sequence */

       seq1 += dim1-1;
       for (q=1; q<=hfl; q++) {
           for(j = 0; j < ENH_UPS0; ++j) {
               int s = 0;
               pp = &polyp[j][q];
               ps = seq1;
               for (k=0; k<filterlength-q; k++) {
                   s += (*ps-- * *pp++)>>LSF_S_QUANT;
			   }
               *pu++ = s;
           }
       }
   }
   
   
   /*----------------------------------------------------------------*
    * find segment starting near idata+estSegPos that has highest 
    * correlation with idata+centerStartPos through 
    * idata+centerStartPos+ENH_BLOCKL-1 segment is found at a 
    * resolution of ENH_UPSO times the original of the original 
    * sampling rate
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   void refiner(
       float *seg,         /* (o) segment array */
       float *updStartPos, /* (o) updated start point */
       float* idata,       /* (i) original data buffer */
       int idatal,         /* (i) dimension of idata */
       int centerStartPos, /* (i) beginning center segment */
       float estSegPos,/* (i) estimated beginning other segment */
       float period    /* (i) estimated pitch period */
   ){
       int estSegPosRounded,searchSegStartPos,searchSegEndPos,corrdim;
       int tloc,tloc2,i,st,en,fraction;
       float vect[ENH_VECTL],corrVec[ENH_CORRDIM],maxv;
       float corrVecUps[ENH_CORRDIM*ENH_UPS0];
   
       /* defining array bounds */
       
       estSegPosRounded=(int)(estSegPos - 0.5);
   
       searchSegStartPos=estSegPosRounded-ENH_SLOP;
       
       if (searchSegStartPos<0) { 
           searchSegStartPos=0;
       }
       searchSegEndPos=estSegPosRounded+ENH_SLOP;
       
       if (searchSegEndPos+ENH_BLOCKL >= idatal) { 
           searchSegEndPos=idatal-ENH_BLOCKL-1;
       }
       corrdim=searchSegEndPos-searchSegStartPos+1;
       
       /* compute upsampled correlation (corr33) and find 
          location of max */
   
       mycorr1(corrVec,idata+searchSegStartPos,
           corrdim+ENH_BLOCKL-1,idata+centerStartPos,ENH_BLOCKL);
       enh_upsample(corrVecUps,corrVec,corrdim,ENH_FL0);
       tloc=0; maxv=corrVecUps[0];
       for (i=1; i<ENH_UPS0*corrdim; i++) {
           
           if (corrVecUps[i]>maxv) {
               tloc=i;
               maxv=corrVecUps[i];
           }
       }
       
       /* make vector can be upsampled without ever running outside 
          bounds */
       
       *updStartPos= (float)searchSegStartPos + 
           (float)tloc/(float)ENH_UPS0+(float)1.0;
       tloc2=(int)(tloc/ENH_UPS0);
       
       if (tloc>tloc2*ENH_UPS0) {
           tloc2++;
       }
       st=searchSegStartPos+tloc2-ENH_FL0;
       
       if (st<0) {
           memset(vect,0,-st*sizeof(float));
           memcpy(&vect[-st],idata, (ENH_VECTL+st)*sizeof(float));
       }
       else {
           en=st+ENH_VECTL;
           
           if (en>idatal) {
               memcpy(vect, &idata[st], 
                   (ENH_VECTL-(en-idatal))*sizeof(float));
               memset(&vect[ENH_VECTL-(en-idatal)], 0, 
                   (en-idatal)*sizeof(float));
           }
           else {
               memcpy(vect, &idata[st], ENH_VECTL*sizeof(float));
           }
       }
       fraction=tloc2*ENH_UPS0-tloc;
       
       /* compute the segment (this is actually a convolution) */
   
       mycorr1(seg,vect,ENH_VECTL,polyphaserTbl+(2*ENH_FL0+1)*fraction,
           2*ENH_FL0+1);
   }
#endif
      /*----------------------------------------------------------------*
    * find segment starting near idata+estSegPos that has highest 
    * correlation with idata+centerStartPos through 
    * idata+centerStartPos+ENH_BLOCKL-1 segment is found at a 
    * resolution of ENH_UPSO times the original of the original 
    * sampling rate
    *---------------------------------------------------------------*/
   
   void i_refiner(
       int *seg,         /* (o) segment array */
       int *updStartPos, /* (o) updated start point */
       const int* idata,       /* (i) original data buffer */
       int centerStartPos, /* (i) beginning center segment */
       int estSegPos/* (i) estimated beginning other segment */
   ){
       int searchSegStartPos,corrdim;
       int tloc,tloc2,i,st,en,fraction;
       int vect[ENH_VECTL],corrVec[ENH_CORRDIM],maxv;
       int corrVecUps[ENH_CORRDIM*ENH_UPS0];
   
       /* defining array bounds */

       searchSegStartPos=(((estSegPos -ENH_SLOP)<<1)- 1)>>1;

       if (searchSegStartPos<0) { 
           searchSegStartPos=0;
		   corrdim=((((estSegPos+ENH_SLOP)<<1)+1)>>1);
	   }
	   else if (estSegPos>557)
		    corrdim=(ENH_BUFL-ENH_BLOCKL)-searchSegStartPos;
	   else
			corrdim=2*ENH_SLOP+1;

       /* compute upsampled correlation (corr33) and find 
          location of max */

       i_mycorr1(corrVec,idata+searchSegStartPos, corrdim-1,idata+centerStartPos);
       i_enh_upsample(corrVecUps,corrVec,corrdim);
       tloc=0; maxv=corrVecUps[0];
       for (i=1; i<(corrdim<<2); i++) {           
           if (corrVecUps[i]>maxv) {
               tloc=i;
               maxv=corrVecUps[i];
           }
       }

       /* make vector can be upsampled without ever running outside 
          bounds */

       tloc2=(tloc>>2);
       *updStartPos= searchSegStartPos + tloc2+1;

       if (tloc>(tloc2<<2)) {
           tloc2++;
       }
       st=searchSegStartPos+tloc2-ENH_FL0;
       
       if (st<0) {
           memset(vect,0,-st*sizeof(int));
           memcpy(&vect[-st],idata, (ENH_VECTL+st)*sizeof(int));
       }
       else {
           en=st+ENH_VECTL;
           
           if (en>ENH_BUFL) {
               memcpy(vect, &idata[st], (ENH_VECTL+ENH_BUFL-en)*sizeof(int));
               memset(&vect[ENH_VECTL+ENH_BUFL-en], 0, (en-ENH_BUFL)*sizeof(int));
           }
           else {
               memcpy(vect, &idata[st], ENH_VECTL*sizeof(int));
           }
       }
       fraction=(tloc2<<2)-tloc;
       
       /* compute the segment (this is actually a convolution) */
   
       i_mycorr2(seg,vect,(int*)i_polyphaserTbl+(fraction<<3)-fraction);
   }

   /*----------------------------------------------------------------*
    * find the smoothed output data
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   void smath(
       float *odata,   /* (o) smoothed output */
       float *sseq,/* (i) said second sequence of waveforms */
       int hl,         /* (i) 2*hl+1 is sseq dimension */
       float alpha0/* (i) max smoothing energy fraction */
   ){
       int i,k;
       float w00,w10,w11,A,B,C,*psseq,err,errs;
       float surround[BLOCKL_MAX]; /* shape contributed by other than 
                                      current */
       float wt[2*ENH_HL+1];       /* waveform weighting to get 
                                      surround shape */
       float denom;
       
       /* create shape of contribution from all waveforms except the
          current one */
   
       for (i=1; i<=2*hl+1; i++) {
           wt[i-1] = (float)0.5*(1 - (float)cos(2*PI*i/(2*hl+2))); 
       }
       wt[hl]=0.0; /* for clarity, not used */
       for (i=0; i<ENH_BLOCKL; i++) {
           surround[i]=sseq[i]*wt[0];
       }
       for (k=1; k<hl; k++) {
           psseq=sseq+k*ENH_BLOCKL;
           for(i=0;i<ENH_BLOCKL; i++) {
               surround[i]+=psseq[i]*wt[k];
           }
       }
       for (k=hl+1; k<=2*hl; k++) {
           psseq=sseq+k*ENH_BLOCKL;
           for(i=0;i<ENH_BLOCKL; i++) {
               surround[i]+=psseq[i]*wt[k];
           }
       }
       
       /* compute some inner products */
   
       w00 = w10 = w11 = 0.0;
       psseq=sseq+hl*ENH_BLOCKL; /* current block  */
       for (i=0; i<ENH_BLOCKL;i++) {
           w00+=psseq[i]*psseq[i];
           w11+=surround[i]*surround[i];
           w10+=surround[i]*psseq[i];
       }
       
       if (fabs(w11) < 1.0) {
           w11=1.0;
       }
       C = (float)sqrt( w00/w11);
       
       /* first try enhancement without power-constraint */
   
       errs=0.0;
       psseq=sseq+hl*ENH_BLOCKL;
       for (i=0; i<ENH_BLOCKL; i++) {
           odata[i]=C*surround[i];
           err=psseq[i]-odata[i];
           errs+=err*err;
       }
       
       /* if constraint violated by first try, add constraint */ 
       
       if (errs > alpha0 * w00) {
           if ( w00 < 1) {
               w00=1;
           }
           denom = (w11*w00-w10*w10)/(w00*w00);
           
           if (denom > 0.0001) { /* eliminates numerical problems 
                                    for if smooth */
               A = (float)sqrt( (alpha0- alpha0*alpha0/4)/denom);
               B = -alpha0/2 - A * w10/w00;
               B = B+1;
           }
           else { /* essentially no difference between cycles; 
                     smoothing not needed */
               A= 0.0;
               B= 1.0;
           }
           
           /* create smoothed sequence */
   
           psseq=sseq+hl*ENH_BLOCKL;
           for (i=0; i<ENH_BLOCKL; i++) {
               odata[i]=A*surround[i]+B*psseq[i];
           }
       }
   }
#endif
   /*----------------------------------------------------------------*
    * find the smoothed output data
    *---------------------------------------------------------------*/
   
   static void i_smath(		// todo co
       int *odata,   /* (o) smoothed output */
       int *sseq/* (i) said second sequence of waveforms */
   ){
       int i;
       int w00,w10,w11,A,B,C1,*psseq,err,errs;
       int surround[BLOCKL_MAX]; /* shape contributed by other than 
                                      current */
       int denom1, denom2;
	   int exp, exp_err;

       /* create shape of contribution from all waveforms except the
          current one */
       i=0;
       do {
           int s;
           s = (sseq[i] + sseq[6*ENH_BLOCKL + i]) * 19;
           s += (sseq[2*ENH_BLOCKL + i] + sseq[4*ENH_BLOCKL + i]) * 109;
           s >>= 6;
           s += sseq[1*ENH_BLOCKL + i] + sseq[5*ENH_BLOCKL + i];
           surround[i] = s >> 1;
       }while((++i)<ENH_BLOCKL);

       /* compute some inner products */
   
       w00 = w10 = w11 = 0;
	   exp=0;
       psseq=sseq+240; /* current block  */
	   i=0;
       do{
           w00+=(psseq[i]*psseq[i])>>exp;  // todo co
           w11+=(surround[i]*surround[i])>>exp;
		   if (unlikely((w00&0x80000000) || (w11&0x80000000))) {
				exp++;
				w00=(unsigned)w00>>1;
				w11=(unsigned)w11>>1;
				w10=(w10>>1);
		   }
           w10+=(surround[i]*psseq[i])>>exp;
       }while((++i)<ENH_BLOCKL);

	   while(w00 > LSF_CB || w11 > LSF_CB ) {      // LSF_CB/5
			exp++;
			w00>>=1;
			w11>>=1;
			w10>>=1;
	   }
       
       if (unlikely(w11==0)) {
           w11=1;
       }

       C1 = I_SQRT( w00/w11);			// todo co
       /* first try enhancement without power-constraint */
   
       errs=0;
	   exp_err=0;
       psseq=sseq+240;
	   i=0;
       do {
           odata[i]=C1*surround[i];
           err=(psseq[i]-odata[i]);
           errs+=(err*err)>>exp_err;
		   if (unlikely(errs & 0x80000000)) {
			   exp_err++;
			   errs=(unsigned)errs>>1;
		   }
       }while((++i)<ENH_BLOCKL);
       
       /* if constraint violated by first try, add constraint */ 
       
       if ((errs>>exp) >  ((i_ENH_ALPHA0*(w00>>exp_err))>>LSF_S_ALPHA)) {
           if (unlikely(w00 == 0)) {
               w00=1;
           }
           denom1 = (w11*w00-w10*w10);
		   denom2 = (w00*w00);
           
         if (denom1 > 0) { /* eliminates numerical problems 
                                    for if smooth */
//               A = I_SQRT(((alpha0*(1<<14))- ((alpha0*alpha0)>>2)));
			   A = 3641*I_SQRT(denom2)/I_SQRT(denom1);					//alpha=819,2(1<<14)
               B = (((-i_ENH_ALPHA0*w00)>>1) - (w10*A))/w00+LSF_ALPHA;
				/* create smoothed sequence */			
        	    i=0;
			    do {
					odata[i]=i_CLIP_16((surround[i]*A+B*psseq[i])>>LSF_S_ALPHA);
				}while((++i)<ENH_BLOCKL);

           }
           else { /* essentially no difference between cycles; 
                     smoothing not needed */
			   memcpy(odata,psseq,sizeof(int)*ENH_BLOCKL);
          }
       }
   }

   /*----------------------------------------------------------------*
    * get the pitch-synchronous sample sequence
    *---------------------------------------------------------------*/
#if V_FLOAT_D  
   void getsseq(
       float *sseq,    /* (o) the pitch-synchronous sequence */
       float *idata,       /* (i) original data */
       int idatal,         /* (i) dimension of data */
       int centerStartPos, /* (i) where current block starts */
       float *period,      /* (i) rough-pitch-period array */
       const float *plocs,       /* (i) where periods of period array 
                                  are taken */
       int periodl,    /* (i) dimension period array */
       int hl              /* (i) 2*hl+1 is the number of sequences */
   ){
       int i,centerEndPos,q;
       float blockStartPos[2*ENH_HL+1];
       int lagBlock[2*ENH_HL+1];
       float plocs2[ENH_PLOCSL]; 
       float *psseq;
   
       centerEndPos=centerStartPos+ENH_BLOCKL-1;
       
       /* present */
   
       NearestNeighbor(lagBlock+hl,plocs,
           (float)0.5*(centerStartPos+centerEndPos),periodl);
       
       blockStartPos[hl]=(float)centerStartPos;
       psseq=sseq+ENH_BLOCKL*hl;
       memcpy(psseq, idata+centerStartPos, ENH_BLOCKL*sizeof(float));
       
       /* past */
   
       for (q=hl-1; q>=0; q--) {
           blockStartPos[q]=blockStartPos[q+1]-period[lagBlock[q+1]];
           NearestNeighbor(lagBlock+q,plocs,
               blockStartPos[q]+
               ENH_BLOCKL_HALF-period[lagBlock[q+1]], periodl);
                               
           
           if (blockStartPos[q]-ENH_OVERHANG>=0) {
               refiner(sseq+q*ENH_BLOCKL, blockStartPos+q, idata,
                   idatal, centerStartPos, blockStartPos[q], period[lagBlock[q+1]]);
           } else {
               psseq=sseq+q*ENH_BLOCKL;
               memset(psseq, 0, ENH_BLOCKL*sizeof(float));
           }
       }
       
       /* future */
   
       for (i=0; i<periodl; i++) {
           plocs2[i]=plocs[i]-period[i];
       }
       for (q=hl+1; q<=2*hl; q++) { 
           NearestNeighbor(lagBlock+q,plocs2,
               blockStartPos[q-1]+ENH_BLOCKL_HALF,periodl);
   
           blockStartPos[q]=blockStartPos[q-1]+period[lagBlock[q]];
           if (blockStartPos[q]+ENH_BLOCKL+ENH_OVERHANG<idatal) {
               refiner(sseq+ENH_BLOCKL*q, blockStartPos+q, idata,
                   idatal, centerStartPos, blockStartPos[q],
                   period[lagBlock[q]]);
           }
           else {
               psseq=sseq+q*ENH_BLOCKL;
               memset(psseq, 0, ENH_BLOCKL*sizeof(float));
           }
       }
   }
#endif

   /*----------------------------------------------------------------*
    * get the pitch-synchronous sample sequence
    *---------------------------------------------------------------*/
   
   static void i_getsseq(
       int *sseq,    /* (o) the pitch-synchronous sequence */
       const int *idata,       /* (i) original data */
       int centerStartPos, /* (i) where current block starts */
       const int *period      /* (i) rough-pitch-period array */
   ){
       int i,centerEndPos,q;
       int blockStartPos[2*ENH_HL+1];
       int lagBlock[2*ENH_HL+1];
       int plocs2[ENH_PLOCSL]; 
       int *psseq;
   
       centerEndPos=centerStartPos+ENH_BLOCKL-1;
       
       /* present */
   
       *(lagBlock+ENH_HL)=i_NearestNeighbor(i_enh_plocsTbl, (centerStartPos+centerEndPos)>>1);
       
       blockStartPos[ENH_HL]=centerStartPos;
       psseq=sseq+ENH_BLOCKL*ENH_HL;
       memcpy(psseq, idata+centerStartPos, ENH_BLOCKL*sizeof(int));
       
       /* past */
       q=ENH_HL-1;
       do {
           blockStartPos[q]=blockStartPos[q+1]-period[lagBlock[q+1]];
           *(lagBlock+q)=i_NearestNeighbor(i_enh_plocsTbl, blockStartPos[q]+ENH_BLOCKL_HALF-period[lagBlock[q+1]]);    
           
           if (blockStartPos[q]-ENH_OVERHANG>=0) {
               i_refiner(sseq+ENH_BLOCKL*q, blockStartPos+q, idata, centerStartPos, blockStartPos[q]);
           } else {
               psseq=sseq+q*ENH_BLOCKL;
               memset(psseq, 0, ENH_BLOCKL*sizeof(int));
           }
       } while((--q)>=0);
       
       /* future */
       i=0;
	   do {
           plocs2[i]=i_enh_plocsTbl[i]-period[i];
       }while((++i)<ENH_NBLOCKS_TOT);
	   q=ENH_HL+1;
	   do {
           *(lagBlock+q)=i_NearestNeighbor(plocs2, blockStartPos[q-1]+ENH_BLOCKL_HALF);
   
           blockStartPos[q]=blockStartPos[q-1]+period[lagBlock[q]];
           if (blockStartPos[q]<ENH_BUFL-ENH_BLOCKL-ENH_OVERHANG) {
               i_refiner(sseq+ENH_BLOCKL*q, blockStartPos+q, idata, centerStartPos, blockStartPos[q]);
           }
           else {
               psseq=sseq+q*ENH_BLOCKL;
               memset(psseq, 0, ENH_BLOCKL*sizeof(int));
           }
       }while ((++q)<=ENH_HL<<1);
   }

   /*----------------------------------------------------------------*
    * perform enhancement on idata+centerStartPos through 
    * idata+centerStartPos+ENH_BLOCKL-1
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   void enhancer(
       float *odata,       /* (o) smoothed block, dimension blockl */
       float *idata,       /* (i) data buffer used for enhancing */
       int idatal,         /* (i) dimension idata */
       int centerStartPos, /* (i) first sample current block 
                                  within idata */
       float alpha0,       /* (i) max correction-energy-fraction 
                                 (in [0,1]) */
       float *period,      /* (i) pitch period array */
       const float *plocs,       /* (i) locations where period array 
                                  values valid */
       int periodl         /* (i) dimension of period and plocs */
   ){
       float sseq[(2*ENH_HL+1)*ENH_BLOCKL];
   
       /* get said second sequence of segments */
   
       getsseq(sseq,idata,idatal,centerStartPos,period,
           plocs,periodl,ENH_HL);
   
       /* compute the smoothed output from said second sequence */
   
       smath(odata,sseq,ENH_HL,alpha0);
   
   }
#endif
      /*----------------------------------------------------------------*
    * perform enhancement on idata+centerStartPos through 
    * idata+centerStartPos+ENH_BLOCKL-1
    *---------------------------------------------------------------*/
   
   void i_enhancer(
       int *odata,       /* (o) smoothed block, dimension blockl */
       int *idata,       /* (i) data buffer used for enhancing */
       int centerStartPos, /* (i) first sample current block  */
       int *period,      /* (i) pitch period array */
       iLBC_Dec_Inst_t *iLBCdec_inst   /* (i) buffers etc */
   ){
       int* sseq=iLBCdec_inst->sseq;
   
       memset(sseq, 0, sizeof(int)*(2*ENH_HL+1)*ENH_BLOCKL);
       /* get said second sequence of segments */
   
       i_getsseq(sseq,idata,centerStartPos,period);
   
       /* compute the smoothed output from said second sequence */
   
       i_smath(odata,sseq);
   
   }
   
   /*----------------------------------------------------------------*
    * cross correlation
    *---------------------------------------------------------------*/
#if V_FLOAT_D   
   float xCorrCoef( 
       float *target,      /* (i) first array */
       float *regressor,   /* (i) second array */
       int subl        /* (i) dimension arrays */
   ){
       int i;
       float ftmp1, ftmp2;
           
       ftmp1 = 0.0;
       ftmp2 = 0.0;
       for (i=0; i<subl; i++) {
           ftmp1 += target[i]*regressor[i];
           ftmp2 += regressor[i]*regressor[i]; 
       }
       
       if (ftmp1 > 0.0) {
           return (float)(ftmp1*ftmp1/ftmp2);
       }
       else {
           return (float)0.0;
       }
   }
#endif

#if V_INT_D
   /*----------------------------------------------------------------*
    * cross correlation
    *---------------------------------------------------------------*/
    static unsigned int i_GetFtmpRes(int ftmp2, int ftmp1, int exp)
    {
        if (likely(ftmp1 > 0)) {
           ftmp2 >>= exp;
		   if (likely(ftmp1>0xffff)) {
    		   int exp1;
#ifdef BASOP_MIPS_OPTIMIZE
               int var_out;
               asm("CLZ %0, %1" : "=r" (var_out) : "r" (ftmp1));
               exp1 = 17 - var_out;
#else
               exp1=16-norm_l_p(ftmp1);
#endif
               ftmp1>>=exp1;                 // & 0x7fffffff
               ftmp2>>=2*exp1;
		   }
		   ftmp2++;
           return ((unsigned)ftmp1*ftmp1/ftmp2);
       }
       else {
           return 0;
       }    
   }


   unsigned int i_xCorrCoef( 
       const int *target,      /* (i) first array */
       const int *regressor,   /* (i) second array */
       int subl        /* (i) dimension arrays */
   ){
       int i, ftmp1, ftmp2, exp;

       ftmp1 = 0;
       ftmp2 = 0;
       exp=0;
	   i=0;
	   do {
           ftmp2 += ((*regressor)*(*regressor))>>exp;
		   if (unlikely(ftmp2 & 0x80000000)) {
				exp++;
     			ftmp2=(unsigned)ftmp2>>1;
				ftmp1>>=1;
		   }
		   ftmp1 += (*target*(*regressor))>>exp;
		   regressor++;
		   target++;
	   }while ((i+=2)<subl);

       if (likely(ftmp1 > 0)) {
		   ftmp2>>=exp;
		   if (likely(ftmp1>0xffff)) {
				int exp1;
#ifdef BASOP_MIPS_OPTIMIZE
                int var_out;
                asm("CLZ %0, %1" : "=r" (var_out) : "r" (ftmp1));
                exp1 = 17 - var_out;
#else
                exp1=16-norm_l_p(ftmp1);
#endif
				ftmp1>>=exp1;                 // & 0x7fffffff
				ftmp2>>=2*exp1;
		   }
		   ftmp2++;
           return ((unsigned)ftmp1*ftmp1/ftmp2);
       }
       else {
           return 0;
       }
   }

   /*----------------------------------------------------------------*
    * cross correlation
    *---------------------------------------------------------------*/
   static unsigned int i_xCorrCoef1( 
       const int *target,      /* (i) first array */
       const int *regressor,   /* (i) second array */
	   int *pftmp2,
	   int *pexp
   ){
       int i, ftmp1, ftmp2, exp;

       ftmp1 = 0;
       ftmp2 = 0;
       exp=0;

       for(i=0; i < ENH_BLOCKL_HALF; ++i) {
           ftmp2 += ((*regressor)*(*regressor))>>exp;
		   if (unlikely(ftmp2 & 0x80000000)) {
     			ftmp2=(unsigned)ftmp2>>1;
				ftmp1>>=1;
				exp++;
		   }
		   ftmp1 += (*target*(*regressor))>>exp;
		   regressor++;
		   target++;
	   }

       *pexp = exp;
       *pftmp2 = ftmp2;
       return  i_GetFtmpRes(ftmp2, ftmp1, exp);
   }


   /* Optimization Get Ftmp2 */
   static unsigned int i_xCorrCoef2(
	   const int *target,
       const int *regressor,  /* (i) second array */
	   int *pftmp2,		/* ftmp2 */
	   int *pexp		/* Exponent */
   ){
       int i, ftmp1, exp;

       exp = *pexp;
       *pftmp2 += ((regressor[0]*regressor[0])>>exp)-((regressor[ENH_BLOCKL_HALF]*regressor[ENH_BLOCKL_HALF])>>exp);
       if (unlikely(*pftmp2 & 0x80000000)) {
           *pftmp2=(unsigned)*pftmp2>>1;
           exp++;
       }
       *pexp = exp;

       i=0;
       ftmp1 = 0;
       do {
		   ftmp1 += ((target[0])*(regressor[0]))>>exp;
		   ftmp1 += ((target[1])*(regressor[1]))>>exp;
		   regressor+=2;
		   target+=2;
	   }while((i += 2) < ENH_BLOCKL_HALF);

       return  i_GetFtmpRes(*pftmp2, ftmp1, exp);
   }
#endif

   /*----------------------------------------------------------------*
    * interface for enhancer
    *---------------------------------------------------------------*/
   
   int enhancerInterface(
#if V_FLOAT_D
       float *out,                     /* (o) enhanced signal */
       float *in,                      /* (i) unenhanced signal */
#endif
#if V_INT_D
       int *i_out,                     /* (o) enhanced signal */
       int *i_in,                      /* (i) unenhanced signal */
#endif
       iLBC_Dec_Inst_t *iLBCdec_inst   /* (i) buffers etc */
   ){
#if V_FLOAT_D
       float *enh_buf, *enh_period;
       float cc, maxcc;
       float ftmp1, ftmp2;
       float *inPtr, *enh_bufPtr1, *enh_bufPtr2;
       float plc_pred[ENH_BLOCKL];
       float lpState[6], downsampled[(ENH_NBLOCKS*ENH_BLOCKL+120)/2];
	   int   flag=0;
#endif
	   int inLen=ENH_NBLOCKS*ENH_BLOCKL+120;
       int start, plc_blockl, inlag;
       int iblock, isample;
       int lag=0, ilag, i, ioffset;
#if V_INT_D
       int *i_enh_buf, *i_enh_period;
       unsigned int i_cc, i_maxcc;
       int i_ftmp1, i_ftmp2, i_ftmp3;
       int *i_inPtr, *i_enh_bufPtr1, *i_enh_bufPtr2;
       int* i_plc_pred=iLBCdec_inst->i_plc_pred;
       int i_lpState[6];
       int *i_downsampled=iLBCdec_inst->i_downsampled;
	   int *p_iDS, *p_iDSmL;
	   int idx, exp, a, b, c;
	   int len=(ENH_BUFL-iLBCdec_inst->blockl);
#endif

#if V_FLOAT_D     
       enh_buf=iLBCdec_inst->enh_buf;
       enh_period=iLBCdec_inst->enh_period;

       memmove(enh_buf, &enh_buf[iLBCdec_inst->blockl], (ENH_BUFL-iLBCdec_inst->blockl)*sizeof(float));
       memcpy(&enh_buf[ENH_BUFL-iLBCdec_inst->blockl], in, iLBCdec_inst->blockl*sizeof(float));
#endif

#if V_INT_D
       memset(i_plc_pred, 0, sizeof(int)*ENH_BLOCKL);
       memset(i_downsampled, 0, sizeof(int)*(ENH_NBLOCKS*ENH_BLOCKL+120)/2);
      
       i_enh_buf=iLBCdec_inst->i_enh_buf;
       i_enh_period=iLBCdec_inst->i_enh_period;
       
       memmove(i_enh_buf, &i_enh_buf[iLBCdec_inst->blockl], len*sizeof(int));
	   i=0;
	   i_enh_bufPtr1=&i_enh_buf[len];
	   if (iLBCdec_inst->norm_d[3]) {
			do {
				*i_enh_bufPtr1=L_shl(i_in[i],iLBCdec_inst->norm_d[3]);
					i_enh_bufPtr1++;
			}while((++i)<iLBCdec_inst->blockl);
	   }
	   else
	       memcpy(&i_enh_buf[len], i_in, iLBCdec_inst->blockl*sizeof(int));
#endif

	   if (iLBCdec_inst->mode==30) {
#if V_INT_D
		   iLBCdec_inst->norm_d[0]=0;
#endif
           plc_blockl=ENH_BLOCKL;
	       ioffset=0;          /* when 20 ms frame, move processing one block */  

	   }
	   else {
		   plc_blockl=ENH_BLOCKL_HALF;
		   ioffset=1;
	   }
       i=3-ioffset;

#if V_FLOAT_D     
       memmove(enh_period, &enh_period[i], (ENH_NBLOCKS_TOT-i)*sizeof(float));
#endif
#if V_INT_D     
       memmove(i_enh_period, &i_enh_period[i], (ENH_NBLOCKS_TOT-i)*sizeof(int));
#endif
   
       /* Set state information to the 6 samples right before 
          the samples to be downsampled. */
#if V_FLOAT_D     
       memcpy(lpState, enh_buf+(ENH_NBLOCKS_EXTRA+ioffset)*ENH_BLOCKL-126, 6*sizeof(float));
#endif
#if V_INT_D
	   memcpy(i_lpState, i_enh_buf+(ENH_NBLOCKS_EXTRA+ioffset)*ENH_BLOCKL-126, 6*sizeof(int));
#endif
       /* Down sample a factor 2 to save computations */
#if V_FLOAT_D      
       DownSample(enh_buf+(ENH_NBLOCKS_EXTRA+ioffset)*ENH_BLOCKL-120,
                   lpFilt_coefsTbl, inLen-ioffset*ENH_BLOCKL, lpState, downsampled);
#endif
#if V_INT_D
	   i_DownSample(i_enh_buf+(ENH_NBLOCKS_EXTRA+ioffset)*ENH_BLOCKL-120,
                   inLen-ioffset*ENH_BLOCKL, i_lpState, iLBCdec_inst->norm_d, i_downsampled);
#endif

       /* Estimate the pitch in the down sampled domain. */
	   iblock=0;
	   do {
           lag = 10;
#if V_FLOAT_D     
           maxcc = xCorrCoef(downsampled+60+iblock*ENH_BLOCKL_HALF, downsampled+60+iblock*
               ENH_BLOCKL_HALF-lag, ENH_BLOCKL_HALF);
#endif
#if V_INT_D
           p_iDS=i_downsampled+60+iblock*ENH_BLOCKL_HALF;
           p_iDSmL=p_iDS-lag;
		   // Get Ftmp2
		   i_maxcc = i_xCorrCoef1(p_iDS, p_iDSmL, &i_ftmp3, &exp);

#endif
		   ilag=11;
		   do {
#if V_FLOAT_D     
               cc = xCorrCoef(downsampled+60+iblock*ENH_BLOCKL_HALF, downsampled+60+iblock*
                   ENH_BLOCKL_HALF-ilag, ENH_BLOCKL_HALF);
               if (cc > maxcc) {
                   maxcc = cc;
                   lag = ilag;
               }
#endif
#if V_INT_D
   			   p_iDSmL--;
			   i_cc = i_xCorrCoef2(p_iDS, p_iDSmL, &i_ftmp3, &exp);
			   if (i_cc > i_maxcc) {
                   i_maxcc = i_cc;
                   lag = ilag;
               }
#endif		
		   } while((++ilag)<60);
   
           /* Store the estimated lag in the non-downsampled domain */
#if V_FLOAT_D     
           enh_period[iblock+ENH_NBLOCKS_EXTRA+ioffset] = (float)lag*2;
#endif
#if V_INT_D
           i_enh_period[iblock+ENH_NBLOCKS_EXTRA+ioffset] = lag<<1;
#endif
       } while ((++iblock)<ENH_NBLOCKS-ioffset);
   
   
       /* PLC was performed on the previous packet */
       if (unlikely(iLBCdec_inst->prev_enh_pl==1)) {

#if V_FLOAT_D
           inlag=(int)enh_period[ENH_NBLOCKS_EXTRA+ioffset];
#endif
#if V_INT_D
		   inlag=i_enh_period[ENH_NBLOCKS_EXTRA+ioffset];
#endif
           lag = inlag-1;
#if V_FLOAT_D     
           maxcc = xCorrCoef(in, in+lag, plc_blockl);
#endif
#if V_INT_D
           i_maxcc = i_xCorrCoef(i_in, i_in+lag, plc_blockl);
#endif
#if V_FLOAT_D     
		   for (ilag=inlag; ilag<=inlag+1; ilag++) {

               cc = xCorrCoef(in, in+ilag, plc_blockl);
			   if (cc > maxcc) {
                   maxcc = cc;
                   lag = ilag;
               }
		   }
#endif
#if V_INT_D
			   i_cc = i_xCorrCoef(i_in, i_in+inlag, plc_blockl);
               if (i_cc > i_maxcc) {
                   i_maxcc = i_cc;
                   lag = inlag;
               }
   			   i_cc = i_xCorrCoef(i_in, i_in+inlag+1, plc_blockl);
               if (i_cc > i_maxcc) {
                   i_maxcc = i_cc;
                   lag = inlag+1;
               }

#endif
   
#if V_FLOAT_D     
           enh_period[ENH_NBLOCKS_EXTRA+ioffset-1]=(float)lag;
#endif
#if V_INT_D
		   i_enh_period[ENH_NBLOCKS_EXTRA+ioffset-1]=(int)lag;
#endif
           
		   /* compute new concealed residual for the old lookahead,
              mix the forward PLC with a backward PLC from 
              the new frame */

#if V_FLOAT_D           
           inPtr=&in[lag-1];
           enh_bufPtr1=&plc_pred[plc_blockl-1];
#endif
#if V_INT_D
		   i_inPtr=&i_in[lag-1];       
           i_enh_bufPtr1=&i_plc_pred[plc_blockl-1];
#endif
           
           if (lag>plc_blockl) {
               start=plc_blockl;
           } else {
               start=lag;
           }
   
           for (isample = start; isample>0; isample--) {
#if V_FLOAT_D
			   *enh_bufPtr1-- = *inPtr--;
#endif
#if V_INT_D
			   *i_enh_bufPtr1-- = L_shl(*i_inPtr,iLBCdec_inst->norm_d[3]);
			   i_inPtr--;
#endif
           }
#if V_FLOAT_D           
           enh_bufPtr2=&enh_buf[ENH_BUFL-1-iLBCdec_inst->blockl];
#endif
#if V_INT_D
		   i_enh_bufPtr2=&i_enh_buf[ENH_BUFL-1-iLBCdec_inst->blockl];
#endif
           for (isample = (plc_blockl-1-lag); isample>=0; isample--) 
			{
#if V_FLOAT_D
				*enh_bufPtr1-- = *enh_bufPtr2--;
#endif
#if V_INT_D
				*i_enh_bufPtr1-- = *i_enh_bufPtr2--;
#endif
          }
   
           /* limit energy change */
#if V_FLOAT_D
		   ftmp2=0.0;
           ftmp1=0.0;
           for (i=0;i<plc_blockl;i++) {
               ftmp2+=enh_buf[ENH_BUFL-1-iLBCdec_inst->blockl-i]*enh_buf[ENH_BUFL-1-iLBCdec_inst->blockl-i];
               ftmp1+=plc_pred[i]*plc_pred[i];
           }
#endif
#if V_INT_D
		   exp=0;
		   idx=len-1;
		   i_ftmp2=(i_enh_buf[idx]*i_enh_buf[idx]);
           i_ftmp1=(i_plc_pred[0]*i_plc_pred[0]);
		   idx--;
		   i=1;
		   do {
               i_ftmp2+=(i_enh_buf[idx]*i_enh_buf[idx])>>exp;
               i_ftmp1+=(i_plc_pred[i]*i_plc_pred[i])>>exp;
			   idx--;
			   if (i_ftmp1&0x80000000 || i_ftmp2&0x80000000) {
				   exp++;
				   i_ftmp1=(unsigned)i_ftmp1>>1;
				   i_ftmp2=(unsigned)i_ftmp2>>1;
			   }
           }while((++i)<plc_blockl);
#endif
#if V_FLOAT_D
           ftmp1=(float)sqrt(ftmp1/(float)plc_blockl);
           ftmp2=(float)sqrt(ftmp2/(float)plc_blockl);
           if (ftmp1>(float)2.0*ftmp2 && ftmp1>0.0) {
               for (i=0;i<plc_blockl-10;i++) {
                   plc_pred[i]*=(float)2.0*ftmp2/ftmp1;
               }
               for (i=plc_blockl-10;i<plc_blockl;i++) {
                   plc_pred[i]*=(float)(i-plc_blockl+10)*((float)1.0-(float)2.0*ftmp2/ftmp1)/(float)(10)+(float)2.0*ftmp2/ftmp1;
               }
           }
#endif

#if V_INT_D

		   i_ftmp1=I_SQRT(i_ftmp1/plc_blockl);
           i_ftmp2=I_SQRT(i_ftmp2/plc_blockl);
           if ((i_ftmp1>(i_ftmp2<<1)) && i_ftmp1>0) {
			   i_ftmp2<<=1;
			   i=0;
			   do {
				   i_plc_pred[i]*=i_ftmp2;
				   i_plc_pred[i]/=i_ftmp1;
               }while((++i)<plc_blockl-10);
			   a=(i_ftmp1-i_ftmp2);
			   b=10*i_ftmp2;
			   c=10*i_ftmp1;
			   do {
                   i_plc_pred[i]*=(i-plc_blockl+10)*a+b;
				   i_plc_pred[i]/=c;
               } while((++i)<plc_blockl);
           }
#endif    
#if V_FLOAT_D
		   enh_bufPtr1=&enh_buf[ENH_BUFL-1-iLBCdec_inst->blockl];
           for (i=0; i<plc_blockl; i++) {
               ftmp1 = (float) (i+1) / (float) (plc_blockl+1);
               *enh_bufPtr1 *= ftmp1;
               *enh_bufPtr1 += ((float)1.0-ftmp1)*plc_pred[plc_blockl-1-i];
               enh_bufPtr1--;
           }
#endif
#if V_INT_D
		   i_enh_bufPtr1=&i_enh_buf[len-1];
		   i=0;
		   do {
			     *i_enh_bufPtr1=((*i_enh_bufPtr1*(i+1))+(plc_blockl-i)*i_plc_pred[plc_blockl-1-i])/(plc_blockl+1);
                 i_enh_bufPtr1--;
           }while((++i)<plc_blockl);
#endif
       }
	   iblock=0;
       if (iLBCdec_inst->mode==20) {
           /* Enhancer with 40 samples delay */
		   do {
#if V_FLOAT_D
			   enhancer(out+iblock, enh_buf, ENH_BUFL, 5*ENH_BLOCKL+iblock+40,
                   ENH_ALPHA0, enh_period, enh_plocsTbl, ENH_NBLOCKS_TOT);
#endif
#if V_INT_D
			   i_enhancer(i_out+iblock, i_enh_buf, 5*ENH_BLOCKL+40+iblock, i_enh_period, iLBCdec_inst);
#endif		
			   iblock+=ENH_BLOCKL;
           } while((iblock)<2*ENH_BLOCKL);
       } else if (iLBCdec_inst->mode==30) {
           /* Enhancer with 80 samples delay */
		   do {
#if V_FLOAT_D
			   enhancer(out+iblock, enh_buf, ENH_BUFL, 4*ENH_BLOCKL+iblock,
                   ENH_ALPHA0, enh_period, enh_plocsTbl, ENH_NBLOCKS_TOT);
#endif
#if V_INT_D
			   i_enhancer(i_out+iblock, i_enh_buf, 4*ENH_BLOCKL+iblock, i_enh_period, iLBCdec_inst);
#endif
			   iblock+=ENH_BLOCKL;
           } while (iblock<3*ENH_BLOCKL);
       }
#if INT_TEST_DEC
	   {	int i;// int --> float
		for (iblock=0; iblock<iLBCdec_inst->mode/10; iblock++) {
				for (i=iblock*ENH_BLOCKL; i<(iblock+1)*ENH_BLOCKL; i++) {
						out[i]=(float)((int)i_out[i]);
				}
			}
	   }
#endif
       return (lag<<1);
   }
