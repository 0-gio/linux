/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_rxsc.h                             */
/* Protocol: v8,v22,v22bis,v32,v32bis,v34,v90   */
/* Protocol: v27ter,v29,v17,v33                 */
/* Author: Vladimir Mints                       */
/* Comment: scaling constants for vxx_rx        */
/*                                              */
/************************************************/

#ifndef __vxx_rx_Scaling__
#define __vxx_rx_Scaling__

#include "vxx_type.h"
#include "cpu_spec.h"

       /*normalization constatnts*/
#define Powf32               4294967296.0f
#define Nrm2p32              (1.0f/Powf32)
#define Nrm32768             (1.0f/32768.0f)
#define Nrm16384             (1.0f/16384.0f)
#define Nrm8192              (1.0f/8192.0f)
#define sqf2                 1.414213562373f
/*nominal levels*/
#define Nominal_Ampl         (int32)16384
#define Nominal_Amplf        16384.0f         /*at system input*/
#define Grid_Unit            (int32)  256
#define Grid_Unitf             256.0f         /*one step of grid unit*/

#define Nominal_Ampl2        (Nominal_Ampl*Nominal_Ampl)
#define Nominal_Amplf2       (Nominal_Amplf*Nominal_Amplf)
#define Grid_Unitf2          (Grid_Unitf*Grid_Unitf)
#define Grid_Unit2           (Grid_Unit*Grid_Unit)

       /*phase constants*/
#define pow21 ((card32)1<<(card32)21)
#define pow22 ((card32)1<<(card32)22)
#define pow23 ((card32)1<<(card32)23)

#define Ps_6000_1500 (card32)1073741824u
#define Ps_6000_1700 (card32)1216907401u
#define Ps_6000_1800 (card32)1288490189u
#define Ps_7200_0600 (card32)357913941u
#define Ps_7200_0800 (card32)477218588u
#define Ps_7200_1000 (card32)596523236u
#define Ps_7200_1200 (card32)715827883u
#define Ps_7200_1300 (card32)775480206u
#define Ps_7200_1600 (card32)954437177u
#define Ps_7200_1700 (card32)1014089500u
#define Ps_7200_1800 (card32)1073741824u
#define Ps_7200_1829 (card32)1091040998u
#define Ps_7200_1920 (card32)1145324612u
#define Ps_7200_1959 (card32)1168589018u
#define Ps_7200_2000 (card32)1193046471u
#define Ps_7200_2400 (card32)1431655765u
#define Ps_8000_0420 (card32)225485783u
#define Ps_8000_1080 (card32)579820585u
#define Ps_8000_1750 (card32)939524096u
#define Ps_8000_1800 (card32)966367642u
#define Ps_9000_1800 (card32)858993459u
#define Ps_9000_2000 (card32)954437177u
#define Ps_9600_1829 (card32)818089009u
#define Ps_9600_1920 (card32)858993459u
#define Ps_10286_1959 (card32)818089009u

       /*BECM BPF constants*/
/*symbol rate  3429, carrier  1959*/
#define A_3429    305
#define Cl_3429_1959  32402
#define Ch_3429_1959 -20431
#define Cc_3429_1959 -16384
/*symbol rate  3200, carrier  1829*/
#define A_3200    327
#define Cl_3200_1829  32402
#define Ch_3200_1829 -20431
#define Cc_3200_1829 -16384
/*symbol rate  3200, carrier  1920*/
#define Cl_3200_1920  32052
#define Ch_3200_1920 -21926
#define Cc_3200_1920 -16384
/*symbol rate  3000, carrier  1800*/
#define A_3000    348
#define Cl_3000_1800  32052
#define Ch_3000_1800 -21926
#define Cc_3000_1800 -16384
/*symbol rate  3000, carrier  2000*/
#define Cl_3000_2000  30792
#define Ch_3000_2000 -25102
#define Cc_3000_2000 -16384
/*symbol rate  2400, carrier  1600*/
#define A_2400    433
#define Cl_2400_1600  30792
#define Ch_2400_1600 -25102
#define Cc_2400_1600 -16384
/*symbol rate  2400, carrier  1800*/
#define Cl_2400_1800  28378
#define Ch_2400_1800 -28378
#define Cc_2400_1800 -16384
/*symbol rate  2400, carrier  1700*/
#define Cl_2400_1700  29698
#define Ch_2400_1700 -26842
#define Cc_2400_1700 -16384
/*symbol rate   600, carrier  1200*/
#define A_0600    433
#define Cl_0600_1200  23170
#define Ch_0600_1200   8481
#define Cc_0600_1200  28378
/*symbol rate   600, carrier  2400*/
#define Cl_0600_2400  -8481
#define Ch_0600_2400 -23170
#define Cc_0600_2400  28378
/*symbol rate  1200, carrier  1800*/
#define A_1200    516
#define Cl_1200_1800  10126
#define Ch_1200_1800 -26510
#define Cc_1200_1800  10126
/*symbol rate  1600, carrier  1800*/
#define A_1600    390
#define Cl_1600_1800  23170
#define Ch_1600_1800 -14876
#define Cc_1600_1800  10126

       /*constant tables*/
extern card16 const Odd_Dv_Table[625];  /*inverse magnitudes for odd labeled grid*/

#if (USE_INT|USE_MMX)
extern int16 const Odd_Dgi_Table[625];  /*inverse amplitudes for odd labeled grid*/
#endif
#if (USE_FLOAT)
extern float const Odd_Dgf_Table[625];  /*inverse amplitudes for odd labeled grid*/
#endif

       /*v34 nonlinear decoder tables*/
#if ((USE_INT|USE_MMX)&(_v34_|_v34h_))
extern card16 const NdLowi[769];        /*nonlinear decoder low table*/
extern card16 const NdHighi[769];       /*nonlinear decoder high table*/
#endif
#if (USE_FLOAT&(_v34_|_v34h_))
extern float const NdLowf[769];         /*nonlinear decoder low table*/
extern float const NdHighf[769];        /*nonlinear decoder high table*/
#endif

#endif
