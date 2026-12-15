   
   /******************************************************************
   
       iLBC Speech Coder ANSI-C Source Code
   
       constants.h
   
       Copyright (C) The Internet Society (2004). 
       All Rights Reserved.  
   
   ******************************************************************/
   
   #ifndef __iLBC_CONSTANTS_H
   #define __iLBC_CONSTANTS_H
   
   #include "iLBC_define.h"
   
   
   /* ULP bit allocation */
   
   extern const iLBC_ULP_Inst_t SHLIB_LOCAL_SYMBOL ULP_20msTbl;
   extern const iLBC_ULP_Inst_t SHLIB_LOCAL_SYMBOL ULP_30msTbl;
   
   /* high pass filters */
   
#if V_FLOAT
   extern const float hpi_zero_coefsTbl[];
   extern const float hpi_pole_coefsTbl[];
   extern const float hpo_zero_coefsTbl[];
   extern const float hpo_pole_coefsTbl[];  
#endif

   /* low pass filters */
#if V_FLOAT
   extern const float lpFilt_coefsTbl[];
#endif

   /* LPC analysis and quantization */

#if V_FLOAT
   extern const float lpc_winTbl[];
   extern const float lpc_asymwinTbl[];
   extern const float lpc_lagwinTbl[];
#endif
   extern const int SHLIB_LOCAL_SYMBOL i_lpc_winTbl[];
   extern const int SHLIB_LOCAL_SYMBOL i_lpc_asymwinTbl[];

#if V_FLOAT
   extern const float lsfCbTbl[];
   extern const float lsfmeanTbl[];
#endif
#define LSFCB_FACTOR 32
   extern const int SHLIB_LOCAL_SYMBOL i_lsfCbTbl[];
   extern const int SHLIB_LOCAL_SYMBOL i_lsfmeanTbl[];
   extern const int SHLIB_LOCAL_SYMBOL   dim_lsfCbTbl[];
   extern const int SHLIB_LOCAL_SYMBOL   dim_size_lsfCbTbl[];

#if V_FLOAT
   extern const float lsf_weightTbl_30ms[]; 
   extern const float lsf_weightTbl_20ms[];
#endif
   extern const struct s_rational SHLIB_LOCAL_SYMBOL i_lsf_weightTbl_30ms[]; 
   extern const struct s_rational SHLIB_LOCAL_SYMBOL i_lsf_weightTbl_20ms[];

   /* state quantization tables */
   
#if V_FLOAT
   extern const float state_sq3Tbl[];
   extern const float state_frgqTbl[];
#endif
   extern const int SHLIB_LOCAL_SYMBOL i_state_frgqTbl[];

   /* gain quantization tables */
   
#if V_FLOAT
   extern const float gain_sq3Tbl[];
   extern const float gain_sq4Tbl[];
   extern const float gain_sq5Tbl[];
#endif

   extern const int SHLIB_LOCAL_SYMBOL i_gain_sq3Tbl[];
   extern const int SHLIB_LOCAL_SYMBOL i_gain_sq4Tbl[];
   extern const int SHLIB_LOCAL_SYMBOL i_gain_sq5Tbl[];

   /* adaptive codebook definitions */
   
#define	i_memLf		147
#define stMemLTbl	85
#if V_FLOAT
   extern const int SHLIB_LOCAL_SYMBOL memLfTbl[];
   extern const float SHLIB_LOCAL_SYMBOL cbfiltersTbl[CB_FILTERLEN];
#endif
      
   /* enhancer definitions */
   
#if V_FLOAT
   extern const float SHLIB_LOCAL_SYMBOL polyphaserTbl[];
   extern const float SHLIB_LOCAL_SYMBOL enh_plocsTbl[];
#endif

   /* math functions */
   extern const int SHLIB_LOCAL_SYMBOL i_cos_lsf[]; 

#if V_FLOAT
   extern const int size_lsfCbTbl[LSF_NSPLIT];
#endif

   #endif
