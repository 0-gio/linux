   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       getCBvec.c 
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
   
   #include "basop.h"
   #include "iLBC_define.h"
   #include "constants.h"
   #include "basop.h"
   #include "getCBvec.h"
   
   /*----------------------------------------------------------------*
    *  Construct codebook vector for given index.
    *---------------------------------------------------------------*/
#if V_FLOAT
   void getCBvec(
       float *cbvec,   /* (o) Constructed codebook vector */
       float *mem,     /* (i) Codebook buffer */
       int index,      /* (i) Codebook index */
       int lMem,       /* (i) Length of codebook buffer */
       int cbveclen/* (i) Codebook vector length */
   ){
       int j, k, n, memInd, sFilt;
       float tmpbuf[CB_MEML];
       int base_size;
       int ilow, ihigh;
       float alfa, alfa1;
   
       /* Determine size of codebook sections */
   
       base_size=lMem-cbveclen+1;
       
       if (cbveclen==SUBL) {
           base_size+=cbveclen/2;
       }
   
       /* No filter -> First codebook section */   
       
       if (index<lMem-cbveclen+1) {
   
           /* first non-interpolated vectors */
   
           k=index+cbveclen;
           /* get vector */
           memcpy(cbvec, mem+lMem-k, cbveclen*sizeof(float));
   
       } else if (index < base_size) {
   
           k=2*(index-(lMem-cbveclen+1))+cbveclen;
       
           ihigh=k/2;
           ilow=ihigh-5;
   
           /* Copy first noninterpolated part */
   
           memcpy(cbvec, mem+lMem-k/2, ilow*sizeof(float));
   
           /* interpolation */
   
           alfa1=(float)0.2;
           alfa=0.0;
           for (j=ilow; j<ihigh; j++) {
               cbvec[j]=((float)1.0-alfa)*mem[lMem-k/2+j]+
                   alfa*mem[lMem-k+j];
               alfa+=alfa1;
           }
   
           /* Copy second noninterpolated part */
   
           memcpy(cbvec+ihigh, mem+lMem-k+ihigh, 
               (cbveclen-ihigh)*sizeof(float));
   
       }
   
       /* Higher codebbok section based on filtering */
   
       else {
   
           /* first non-interpolated vectors */
   
           if (index-base_size<lMem-cbveclen+1) {
               float tempbuff2[CB_MEML+CB_FILTERLEN+1];
               float *pos;
               float *pp; 
			   const float *pp1;
   
               memset(tempbuff2, 0,
                   CB_HALFFILTERLEN*sizeof(float));
               memcpy(&tempbuff2[CB_HALFFILTERLEN], mem,
                   lMem*sizeof(float));
               memset(&tempbuff2[lMem+CB_HALFFILTERLEN], 0,
                   (CB_HALFFILTERLEN+1)*sizeof(float));   
   
               k=index-base_size+cbveclen;
               sFilt=lMem-k;
               memInd=sFilt+1-CB_HALFFILTERLEN;
   
               /* do filtering */
               pos=cbvec;
               memset(pos, 0, cbveclen*sizeof(float));
               for (n=0; n<cbveclen; n++) {
                   pp=&tempbuff2[memInd+n+CB_HALFFILTERLEN];
                   pp1=&cbfiltersTbl[CB_FILTERLEN-1];
                   for (j=0; j<CB_FILTERLEN; j++) {
                       (*pos)+=(*pp++)*(*pp1--);
                   }
                   pos++;
               }
           }
   
           /* interpolated vectors */
   
           else {
               float tempbuff2[CB_MEML+CB_FILTERLEN+1];
   
               float *pos;
               float *pp;
			   const float *pp1;
               int i;
   
               memset(tempbuff2, 0,
                   CB_HALFFILTERLEN*sizeof(float));
               memcpy(&tempbuff2[CB_HALFFILTERLEN], mem,
                   lMem*sizeof(float));
               memset(&tempbuff2[lMem+CB_HALFFILTERLEN], 0,
                   (CB_HALFFILTERLEN+1)*sizeof(float));
   
               k=2*(index-base_size-
                   (lMem-cbveclen+1))+cbveclen;
               sFilt=lMem-k;
               memInd=sFilt+1-CB_HALFFILTERLEN;
   
               /* do filtering */
               pos=&tmpbuf[sFilt];
               memset(pos, 0, k*sizeof(float));
               for (i=0; i<k; i++) {
                   pp=&tempbuff2[memInd+i+CB_HALFFILTERLEN];
                   pp1=&cbfiltersTbl[CB_FILTERLEN-1];
                   for (j=0; j<CB_FILTERLEN; j++) {
                       (*pos)+=(*pp++)*(*pp1--);
                   }
                   pos++;
               }
   
               ihigh=k/2;
               ilow=ihigh-5;
      
               /* Copy first noninterpolated part */
   
               memcpy(cbvec, tmpbuf+lMem-k/2, 
                   ilow*sizeof(float));
   
               /* interpolation */
   
               alfa1=(float)0.2;
               alfa=0.0;
               for (j=ilow; j<ihigh; j++) {
                   cbvec[j]=((float)1.0-alfa)*
                       tmpbuf[lMem-k/2+j]+alfa*tmpbuf[lMem-k+j];
                   alfa+=alfa1;
               }
   
               /* Copy second noninterpolated part */
   
               memcpy(cbvec+ihigh, tmpbuf+lMem-k+ihigh, 
                   (cbveclen-ihigh)*sizeof(float));
           }
       }
   }
 #endif

   void i_getCBvec(
       int *cbvec,   /* (o) Constructed codebook vector */
       const int *mem,     /* (i) Codebook buffer */
       int index,      /* (i) Codebook index */
       int lMem,       /* (i) Length of codebook buffer */
       int cbveclen,/* (i) Codebook vector length */
       int* tmpbuf,
       int* tempbuff2
   ){
       /*--- int tmpbuf[CB_MEML]; ---*/
       int base_size;
  
       /* Determine size of codebook sections */
   
       base_size=lMem-cbveclen+1;
       
       memset(tmpbuf, 0, CB_MEML*sizeof(int));
       memset(tempbuff2, 0, (CB_MEML+CB_FILTERLEN+1)*sizeof(int));

       if (cbveclen==SUBL) {
           base_size+=cbveclen>>1;
       }
   
       /* No filter -> First codebook section */   
       
       if (index<lMem-cbveclen+1) {
   
           /* first non-interpolated vectors */
           int k=index+cbveclen;

           /* get vector */
           memcpy(cbvec, mem+lMem-k, cbveclen*sizeof(int));
   
       } else if (index < base_size) {
           int idx1, idx2, k, ilow, ihigh, alfa, j;
   
           k=((index-(lMem-cbveclen+1))<<1)+cbveclen;
       
           ihigh=k>>1;
           ilow=ihigh-5;
   
           /* Copy first noninterpolated part */
   
           memcpy(cbvec, mem+lMem-ihigh, ilow*sizeof(int));
   
           /* interpolation */
   
           alfa=0;
		   j=ilow;
		   idx1=lMem-(k>>1);
		   idx2=lMem-k;
		   do {
               cbvec[j]=((10-alfa)*mem[idx1+j]+alfa*mem[idx2+j])/10;
               alfa+=2;
		   } while((++j)<ihigh);
   
           /* Copy second noninterpolated part */
   
           memcpy(cbvec+ihigh, mem+idx2+ihigh,(cbveclen-ihigh)*sizeof(int));
       }
   
       /* Higher codebook section based on filtering */
   
       else {  
           /*--- int tempbuff2[CB_MEML+CB_FILTERLEN+1]; ---*/
           int memInd;

#ifdef WIN32
           {
               /* ">> LSF_S_QUANT" auch nach Summe möglich */
               int k;
               for(k = 0; k < lMem; ++k)
                   assert(L_abs(mem[k]) <= 325228/8);
           }
#endif

           memset(tempbuff2, 0, CB_HALFFILTERLEN*sizeof(int));
           memcpy(&tempbuff2[CB_HALFFILTERLEN], mem, lMem*sizeof(int));
           memset(&tempbuff2[lMem+CB_HALFFILTERLEN], 0, (CB_HALFFILTERLEN+1)*sizeof(int));

           memInd = lMem-cbveclen+1-index+base_size;

           /* first non-interpolated vectors */
           if (memInd > 0) {
               int n;
   
               /* do filtering */
           n=0;
           do {
                   const int *pp=&tempbuff2[memInd+n];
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
                   *cbvec++ = (hi << (32 - LSF_S_QUANT)) | (lo >> LSF_S_QUANT);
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
                   *cbvec++ = v;
#endif
               }while((++n)<cbveclen);
           }
   
           /* interpolated vectors */
           else {
               int i, k, sFilt, ilow, ihigh, alfa, idx1, idx2;

               k=(-memInd << 1)+cbveclen;
               sFilt=lMem-k;
               memInd=sFilt+1;

               /* do filtering */
               for (i=0; i<k; i++) {
                   const int *pp=&tempbuff2[memInd+i];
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
                   tmpbuf[sFilt++] = (hi << (32 - LSF_S_QUANT)) | (lo >> LSF_S_QUANT);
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
                   tmpbuf[sFilt++] = v;
#endif
               }

               ihigh=k>>1;
               ilow=ihigh-5;

               /* Copy first noninterpolated part */

               memcpy(cbvec, tmpbuf+lMem-ihigh, ilow*sizeof(int));

               /* interpolation */

               alfa=0;
			   i=ilow;
               idx1 = lMem - ihigh;
               idx2 = lMem - k;
			   do {
                   cbvec[i]=((10-alfa)*tmpbuf[idx1+i]+alfa*tmpbuf[idx2+i])/10;
                   alfa+=2;
			   }while((++i)<ihigh);
   
               /* Copy second noninterpolated part */
   
               memcpy(cbvec+ihigh, tmpbuf+idx2+ihigh, (cbveclen-ihigh)*sizeof(int));
           }
       }
   }
