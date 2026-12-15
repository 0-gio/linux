   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       iLBC_define.h    
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.
   
   ******************************************************************/
#ifndef __KERNEL__
   #include <assert.h>   
   #include <string.h>   
else
   #include <linux/string.h>
#endif
   #include <typedef.h>
   
   #ifndef __iLBC_ILBCDEFINE_H
   #define __iLBC_ILBCDEFINE_H
 
  	#define V_FLOAT_E	0
	#define V_INT_E 1
  	#define V_FLOAT_D	0
	#define V_INT_D 1
	#define V_FLOAT (V_FLOAT_D | V_FLOAT_E)
	#define V_INT (V_INT_D | V_INT_E)
   // Integer Version Tests
//	#if V_FLOAT 
	#if V_INT
	#define INT_TEST_DEC 0
	#define INT_TEST_ENC 0
	#endif
//	#endif
    #define EXACT_CALC 1

   /* general codec settings */
   #define FS                      (float)8000.0
   #define BLOCKL_20MS             160
   #define BLOCKL_30MS             240
   #define BLOCKL_MAX              240
   #define NSUB_20MS               4
   #define NSUB_30MS               6
   #define NSUB_MAX            6
   #define NASUB_20MS              2
   #define NASUB_30MS              4
   #define NASUB_MAX               4
   #define SUBL                40
   #define STATE_LEN               80
   #define STATE_SHORT_LEN_30MS    58
   #define STATE_SHORT_LEN_20MS    57
   
   /* LPC settings */
   
   #define LPC_FILTERORDER         10
   #define LPC_CHIRP_SYNTDENUM     (float)0.9025
   #define LPC_CHIRP_WEIGHTDENUM   (float)0.4222
   #define i_LPC_CHIRP_WEIGHTDENUM (int)(LPC_CHIRP_WEIGHTDENUM*(float)32767)
   #define LPC_LOOKBACK        60
   #define LPC_N_20MS              1
   #define LPC_N_30MS              2
   #define LPC_N_MAX               2
   #define LPC_ASYMDIFF        20
   #define LPC_BW                  (float)60.0
   #define LPC_WN                  (float)1.0001
   #define LSF_NSPLIT              3
   #define LSF_NUMBER_OF_STEPS     4
   #define LPC_HALFORDER           (LPC_FILTERORDER/2)
   
   /* cb settings */
   
   #define CB_NSTAGES              3
   #define CB_EXPAND               2
   #define CB_MEML                 147
   #define CB_FILTERLEN        2*4
   #define CB_HALFFILTERLEN    4
   #define CB_RESRANGE             34
   #define CB_RESRANGE_H           17
   #define CB_MAXGAIN              (float)1.3 
   
   /* enhancer */
   
   #define ENH_BLOCKL              80  /* block length */
   #define ENH_BLOCKL_HALF         (ENH_BLOCKL/2)
   #define ENH_HL                  3   /* 2*ENH_HL+1 is number blocks
                                          in said second sequence */
   #define ENH_SLOP            2   /* max difference estimated and
                                          correct pitch period */
   #define ENH_PLOCSL              20  /* pitch-estimates and pitch-
                                          locations buffer length */
   #define ENH_OVERHANG        2
   #define ENH_UPS0            4   /* upsampling rate */
   #define ENH_FL0                 3   /* 2*FLO+1 is the length of 
                                          each filter */
   #define ENH_VECTL               (ENH_BLOCKL+2*ENH_FL0)
   #define ENH_CORRDIM             (2*ENH_SLOP+1)
   #define ENH_NBLOCKS             (BLOCKL_MAX/ENH_BLOCKL)
   #define ENH_NBLOCKS_EXTRA       5
   #define ENH_NBLOCKS_TOT         8   /* ENH_NBLOCKS + 
                                          ENH_NBLOCKS_EXTRA */
   #define ENH_BUFL					(ENH_NBLOCKS_TOT)*ENH_BLOCKL
   #define ENH_ALPHA0				(float)0.05
   #define LSF_S_ALPHA				14
   #define LSF_ALPHA				(int)(1<<LSF_S_ALPHA)
   #define i_ENH_ALPHA0				(int)(0.05*LSF_ALPHA)
  
   /* Down sampling */
   
   #define FILTERORDER_DS          7
   #define DELAY_DS            3
   #define FACTOR_DS               2
   
   /* bit stream defs */
   
   #define NO_OF_BYTES_20MS    38
   #define NO_OF_BYTES_30MS    50
   #define NO_OF_WORDS_20MS    19
   #define NO_OF_WORDS_30MS    25
   #define STATE_BITS              3
   #define BYTE_LEN            8
   #define ULP_CLASSES             3
   
   /* help parameters */
      
   #define FLOAT_MAX               (float)1.0e37
   #define EPS                     (float)2.220446049250313e-016
   #define PI                      (float)3.14159265358979323846
   #define MIN_SAMPLE              -32768
   #define MAX_SAMPLE              32767
   #define TWO_PI                  (float)6.283185307
   #define PI2                     (float)0.159154943
   
    /* for integer version */
    #define LSF_ROOT_GRID  632
   	struct s_rational {
		int a;
		int b;
	};
	#define LSF_QUANT (1<<13)
	#define LSF_S_QUANT 13
	#define LSF_CORR (1<<12)
	#define LSF_S_CORR (12)
	#define LSF_LOG 2 
	#define LSF_S_LOG 1 
	#define LSF_CB ((1<<15)-1)
	#define LSF_S_CB 15
	#define LSF_S_W 13			// weighting coefficients
	#define LSF_GAIN (1<<14) //((1<<15)-1)/CB_MAXGAIN		// MAX Gain= ((1<<15)-1) // 25205
	#define LSF_S_GAIN 14 //((1<<15)-1)/CB_MAXGAIN		// MAX Gain= ((1<<15)-1) // 25205
	#define LSF_GAIN_10 (int)(LSF_GAIN/10) 
    #define i_CB_MAXGAIN ((int)(CB_MAXGAIN*LSF_GAIN) )      //     ((1<<15))		// todo co

	#define SGN(x) (x>=0 ?(x==0 ? 0 : 1) : -1) 
	//#define SGN(x) (x&0x80000000 ? -1  : (!x ? 0 : 1))

   /* type definition encoder instance */
   typedef struct iLBC_ULP_Inst_t_ {
       int lsf_bits[6];
       int start_bits;
       int startfirst_bits;
       int scale_bits;
       int state_bits[ULP_CLASSES+2];
       int extra_cb_index[CB_NSTAGES][ULP_CLASSES+2];
       int extra_cb_gain[CB_NSTAGES][ULP_CLASSES+2];
       int cb_index[4][CB_NSTAGES][ULP_CLASSES+2];
       int cb_gain[4][CB_NSTAGES][ULP_CLASSES+2];
   } iLBC_ULP_Inst_t;
   
   /* type definition encoder instance */
   typedef struct iLBC_Enc_Inst_t_ {
   
       /* flag for frame size mode */
       int mode;
   
       /* basic parameters for different frame sizes */
       int blockl;
       int nsub;
       int nasub;
       int no_of_bytes, no_of_words;
       int lpc_n;
       int state_short_len;
	   int diff;
       const iLBC_ULP_Inst_t *ULP_inst;
   
#if V_FLOAT_E
	   /* analysis filter state */
       float anaMem[LPC_FILTERORDER];
   
       /* old lsf parameters for interpolation */
       float lsfold[LPC_FILTERORDER];
       float lsfdeqold[LPC_FILTERORDER];
   
       /* signal buffer for LP analysis */
       float lpc_buffer[LPC_LOOKBACK + BLOCKL_MAX];
   
       /* state of input HP filter */
       float hpimem[4];
#endif
#if V_INT_E
	   //gd
       int i_anaMem[LPC_FILTERORDER];
       int i_lsfold[LPC_FILTERORDER];
       int i_lsfdeqold[LPC_FILTERORDER];
       int i_lpc_buffer[LPC_LOOKBACK + BLOCKL_MAX];
       int i_data[BLOCKL_MAX];
       int i_hpimem[4];
	   int norm_e;
       //Stack
       //iLBC_encode:
       int i_residual[BLOCKL_MAX];
       int i_reverseResidual[BLOCKL_MAX];
       int i_residual_squared[BLOCKL_MAX];
       int i_reverseDecresidual[BLOCKL_MAX];
       int i_mem[CB_MEML];
       int i_syntdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       int i_weightdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       int i_decresidual[BLOCKL_MAX];
       //i_iCBSearch
	   int exp_e[CB_EXPAND*128];    // 256
	   int target[SUBL];            // 40 
	   int buf[CB_MEML+SUBL+2*LPC_FILTERORDER];     // 207
	   int energy[CB_EXPAND*128];   // 256
	   int cbvectors[CB_MEML];      // 147
	   int cvec[SUBL];                  // 40
	   int aug_vec[SUBL];
       // i_StateConstructW:
	   int tmpbuf[LPC_FILTERORDER+2*STATE_LEN];
       int foutbuf[LPC_FILTERORDER+2*STATE_LEN];
       // i_getCBvec
       int tmpbuff1[CB_MEML];
       int tmpbuff2[CB_MEML+CB_FILTERLEN+1];
#endif
	   int idxVec[STATE_LEN];
   } iLBC_Enc_Inst_t;
   
   /* type definition decoder instance */
   typedef struct iLBC_Dec_Inst_t_ {
	   
       /* flag for frame size mode */
       int mode;
   
       /* basic parameters for different frame sizes */
       int blockl;
       int nsub;
       int nasub;
       int no_of_bytes, no_of_words;
       int lpc_n;
       int state_short_len;
	   int diff;
       const iLBC_ULP_Inst_t *ULP_inst;

#if V_FLOAT_D
       /* synthesis filter state */
       float syntMem[LPC_FILTERORDER];
       /* old LSF for interpolation */
       float lsfdeqold[LPC_FILTERORDER];
       float prevLpc[LPC_FILTERORDER+1];
       float prevResidual[NSUB_MAX*SUBL];
       float per;
       float old_syntdenum[(LPC_FILTERORDER + 1)*NSUB_MAX];
       float hpomem[4];
       float enh_buf[ENH_BUFL];
       float enh_period[ENH_NBLOCKS_TOT];
#endif   
       /* pitch lag estimated in enhancer and used in PLC */
       int last_lag;
   
       /* PLC state information */
       int prevLag, consPLICount, prevPLI, prev_enh_pl;
#if V_INT_D
       int i_lsfdeqold[LPC_FILTERORDER];
       int i_syntMem[LPC_FILTERORDER];
	   int i_prevLpc[LPC_FILTERORDER+1];
       int i_prevResidual[NSUB_MAX*SUBL];
	   int i_per;
       /* previous synthesis filter parameters */
       int i_old_syntdenum[(LPC_FILTERORDER + 1)*NSUB_MAX];
       /* state of output HP filter */
       int i_hpomem[4];
       int i_enh_buf[ENH_BUFL];
       int i_enh_period[ENH_NBLOCKS_TOT];
	   int norm_d[4];
#endif
	   unsigned long seed;
       //Stack
       //iLBCdecode
#if V_INT_D
       int i_data[BLOCKL_MAX];
	   int i_lsfdeq[LPC_FILTERORDER*LPC_N_MAX];
       int i_PLCresidual[BLOCKL_MAX];
       int i_zeros[BLOCKL_MAX];
       int i_weightdenum[(LPC_FILTERORDER + 1)*NSUB_MAX];
       int i_syntdenum[NSUB_MAX*(LPC_FILTERORDER+1)]; 
       int i_decresidual[BLOCKL_MAX];
       // i_Decode:
       int reverseDecresidual[BLOCKL_MAX];
       int mem[CB_MEML];
       // i_enhancer:
       int sseq[(2*ENH_HL+1)*ENH_BLOCKL];
       // enhancerInterface
       int i_plc_pred[ENH_BLOCKL];
       int i_downsampled[(ENH_NBLOCKS*ENH_BLOCKL+120)/2];
       // i_StateConstructW:
	   int tmpbuf[LPC_FILTERORDER+2*STATE_LEN];
       int foutbuf[LPC_FILTERORDER+2*STATE_LEN];
       // i_getCBvec
       int tmpbuff1[CB_MEML];
       int tmpbuff2[CB_MEML+CB_FILTERLEN+1];
#endif
       int idxVec[STATE_LEN];
       /* enhancer state information */
       int use_enhancer;
  
   } iLBC_Dec_Inst_t;
   
   #endif
   
   
