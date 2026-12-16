#ifndef DSP_DAT_H
#define DSP_DAT_H
/****************************************************************************
*  Program/file: DSP_DAT.H   
*                                                                             
*  Copyright (C) by RTX TELECOM A/S, Denmark.                                 
*  These computer program listings and specifications, are the property of    
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in  
*  whole or in part without written permission from RTX TELECOM A/S, Denmark. 
*                                                                             
*  Programmer: RTX Telecom A/S
*                                                                             
*  MODULE:                                                                    
*  CONTROLLING DOCUMENT:                                                      
*  SYSTEM DEPENDENCIES:                                                       
*                                                                             
*  DESCRIPTION: DSP data-types.
*  GENERATOR  : GENDSPC V0.08
*                                                                            
****************************************************************************/



/****************************************************************************
* PVCS Info  
****************************************************************************/

/*
$Author:   jso  $
$Date:   Oct 13 2006 14:54:40  $     
$Revision:   1.2  $                 
$Modtime:   Oct 13 2006 13:44:46  $  
*/

#if defined(SC14488) || defined(SC14480) || defined(SC14441)

#define WRITE_DIP_BUF

#define _DSP_MAIN_SYNC0_REG             (0x00BFC0)  /* DSP main counter outputs selection register 0 */
#define _DSP_MAIN_SYNC1_REG             (0x00BFC1)  /* DSP main counter outputs selection register 1 */
#define _DSP_MAIN_CNT_REG               (0x00BFC2)  /* DSP main counter and reload register */
#define _DSP_ADC0S_REG                  (0x00BFC3)  /* ADC0 Input 2's Complement register */
#define _DSP_ADC1S_REG                  (0x00BFC4)  /* ADC1 Input 2's Complement register */
#define _DSP_CLASSD_REG                 (0x00BFC5)  /* CLASSD Output output data register */
#define _DSP_CODEC_MIC_GAIN_REG         (0x00BFC6)  /* CODEC MIC GAIN register */
#define _DSP_CODEC_OUT_REG              (0x00BFC7)  /* CODEC DATA register */
#define _DSP_CODEC_IN_REG               (0x00BFC8)  /* CODEC DATA register */
#define _DSP_RAM_OUT0_REG               (0x00BFC9)  /* Shared RAM 1 or 2 output register 0 */
#define _DSP_RAM_OUT1_REG               (0x00BFCA)  /* Shared RAM 1 or 2 output register 1 */
#define _DSP_RAM_OUT2_REG               (0x00BFCB)  /* Shared RAM 1 or 2 output register 2 */
#define _DSP_RAM_OUT3_REG               (0x00BFCC)  /* Shared RAM 1 or 2 output register 3 */
#define _DSP_RAM_IN0_REG                (0x00BFCD)  /* Shared RAM 1 or 2 input register 0 */
#define _DSP_RAM_IN1_REG                (0x00BFCE)  /* Shared RAM 1 or 2 input register 1 */
#define _DSP_RAM_IN2_REG                (0x00BFCF)  /* Shared RAM 1 or 2 input register 2 */
#define _DSP_RAM_IN3_REG                (0x00BFD0)  /* Shared RAM 1 or 2 input register 3 */
#define _DSP_ZCROSS1_OUT_REG            (0x00BFD1)  /* ZERO CROSSING 1 output register */
#define _DSP_ZCROSS2_OUT_REG            (0x00BFD2)  /* ZERO CROSSING 2 output register */
#define _DSP_PCM_OUT0_REG               (0x00BFD3)  /* PCM channel 0 output register */
#define _DSP_PCM_OUT1_REG               (0x00BFD4)  /* PCM channel 1 output register */
#define _DSP_PCM_OUT2_REG               (0x00BFD5)  /* PCM channel 2 output register */
#define _DSP_PCM_OUT3_REG               (0x00BFD6)  /* PCM channel 3 output register */
#define _DSP_PCM_IN0_REG                (0x00BFD7)  /* PCM channel 0 input register */
#define _DSP_PCM_IN1_REG                (0x00BFD8)  /* PCM channel 1 input register */
#define _DSP_PCM_IN2_REG                (0x00BFD9)  /* PCM channel 2 input register */
#define _DSP_PCM_IN3_REG                (0x00BFDA)  /* PCM channel 3 input register */
#define _DSP_PCM_CTRL_REG               (0x00BFDB)  /* PCM Control register */
#define _DSP_PHASE_INFO_REG             (0x00BFDC)  /* Phase information between PCM FSC 8/16/32 and main counter 8/16/32 kHz */
#define _DSP_VQI_REG                    (0x00BFDD)  /* BMC VQI register */
#define _DSP_MAIN_CTRL_REG              (0x00BFDE)  /* DSP Main counter control and preset value */
#define _DSP_CLASSD_BUZZOFF_REG         (0x00BFDF)  /* CLASSD Buzzer on/off controller, bit 15 */
#define _DSP_CTRL_REG                   (0x00BFE8)  /* DSP1 control register */
#define _DSP_PC_REG                     (0x00BFE9)  /* DSP1 Programma counter */
#define _DSP_PC_START_REG               (0x00BFEA)  /* DSP1 Programma counter start */
#define _DSP_IRQ_START_REG              (0x00BFEB)  /* DSP1 Interrupt vector start */
#define _DSP_INT_REG                    (0x00BFEC)  /* DSP1 to CR16 interrupt vector */
#define _DSP_INT_MASK_REG               (0x00BFED)  /* DSP1 to CR16 interrupt vector maks */
#define _DSP_INT_PRIO1_REG              (0x00BFEE)  /* DSP1 Interrupt source mux 1 register */
#define _DSP_INT_PRIO2_REG              (0x00BFEF)  /* DSP1 Interrupt source mux 2 register */
#define _DSP_OVERFLOW_REG               (0x00BFF0)  /* DSP1 to CR16 overflow register */
#define _DBG_IREG                       (0x00BFF8)  /* DSP1 JTAG instruction register */
#define _DBG_INOUT_REG_LSW              (0x00BFFA)  /*  */
#define _DBG_INOUT_REG_MSW              (0x00BFFB)  /*  */

#if defined(SC14488) || defined(SC14441)
#define _DSP_PCM_OUT4_REG               (0xBFE0)  /* PCM channel 2 output register */
#define _DSP_PCM_OUT5_REG               (0xBFE1)  /* PCM channel 3 output register */
#define _DSP_PCM_IN4_REG                (0xBFE2)  /* PCM channel 2 input register */
#define _DSP_PCM_IN5_REG                (0xBFE3)  /* PCM channel 3 input register */
#endif
#if defined(SC14441)
#define _DSP_CODEC2_IN_REG              (0xBFE4)  /* auxillary AD on pins PAOUTp, PAOUTn */ 
#endif

#endif

/****************************************************************************
* Macro Definitions  
****************************************************************************/
#define DSP_N_HW_REGS              8   /* number of used hardware registers inside HwRegCtrl  */ 

#define DSP_BLOCKDEF_VER 0001

#ifndef DSP_DATAINIT_CFG0_ENABLE
  #define DSP_DATAINIT_CFG0_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG1_ENABLE
#define DSP_DATAINIT_CFG1_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG2_ENABLE
#define DSP_DATAINIT_CFG2_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG3_ENABLE
  #define DSP_DATAINIT_CFG3_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG4_ENABLE
  #define DSP_DATAINIT_CFG4_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG5_ENABLE
  #define DSP_DATAINIT_CFG5_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG6_ENABLE
  #define DSP_DATAINIT_CFG6_ENABLE 0
#endif
#ifndef DSP_DATAINIT_CFG7_ENABLE
  #define DSP_DATAINIT_CFG7_ENABLE 0
#endif

/****************************************************************************
* Types  
****************************************************************************/

#ifndef DSP_TYPE_DEFINED
#define DSP_TYPE_DEFINED
/**************************************************************************** 
* DSP Initialization values 
****************************************************************************/ 
 
#define FSKDECOD_ERR_CNT 0x0004 
 
/**************************************************************************** 
* DSP Algorithm parameter types 
****************************************************************************/ 
 
typedef enum 
{ 
  DSP_PARAM_LAWB_ALAW = 0x0000, 
  DSP_PARAM_LAWB_ULAW = 0x8000  
 
} ENUM16(DspParamLawType); 
 
 
// --- ETSI (datasheet v0.87,p58) -------  
#define FSK_ETSI_SPACE_ACOS_0  0x7069 
#define FSK_ETSI_SPACE_ASIN_0  0x44e3 
#define FSK_ETSI_MARK_ACOS_1   0x7c46 
#define FSK_ETSI_MARK_ASIN_1   0x2c03 
 
// --- Bellcore (datasheet v0.87,p58) --- 
#define FSK_BELL_SPACE_ACOS_0  0x6e91 
#define FSK_BELL_SPACE_ASIN_0  0x47cf 
#define FSK_BELL_MARK_ASIN_1   0x7d62 
#define FSK_BELL_MARK_ACOS_1   0x28bd 
 
// --- FSKGEN.FSK_STATUS ---------------- 
#define DSP_FSKGEN_STATUS_IRQ          BIT15         
#define DSP_FSKGEN_STATUS_EN_BYTE_IRQ  BIT7 
#define DSP_FSKGEN_STATUS_ERROR        BIT2 
#define DSP_FSKGEN_STATUS_BUSY         BIT1 
#define DSP_FSKGEN_STATUS_START        BIT0 
 
 
 
 
/**************************************************************************** 
* Data-Types (block definition file)   
****************************************************************************/ 
 
 
typedef struct
{
    uint16  numerator;          // 000
    uint16  denominator;        // 001
    uint16  cnumerator;         // 002
    uint16  cnumerator_shift;   // 003
    uint16  interp_phase;       // 004
    uint16  output;             // 005
    uint16  bufferend_ptr;      // 006
    uint16  looppoint_ptr;      // 007
    uint16  bufferpos_ptr;      // 008
    uint16  lastsample;         // 009
    uint16  rightsample;        // 010
    uint16  dummy;              // 011
} DspParamInterpType;

 
typedef struct 
{ 
  uint16 Value;                // 000,  
 
} DspParamConstType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000,  
  uint16 In2;                  // 001,  
  uint16 Out1;                 // 002,  
 
} DspParamOrType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000,  
  uint16 In2;                  // 001,  
  uint16 Out1;                 // 002,  
 
} DspParamAndType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 Shift;                // 001,  
  uint16 Out;                  // 002,  
 
} DspParamShiftType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000,  
  uint16 In2;                  // 001,  
  uint16 Out1;                 // 002,  
 
} DspParamXorType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 Out;                  // 001,  
 
} DspParamIncType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 Out;                  // 001,  
 
} DspParamDecType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 Out;                  // 001,  
 
} DspParamIncOrDecType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000,  
  uint16 In2;                  // 001,  
  uint16 Out1;                 // 002,  
  uint16 Out2;                 // 003,  
 
} DspParamNShiftLeftType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000,  
  uint16 In2;                  // 001,  
  uint16 Out1;                 // 002,  
  uint16 Out2;                 // 003,  
 
} DspParamNShiftRightType; 
 
 
 
typedef struct 
{ 
  uint16 PIn;                  // 000,  
  uint16 PFall;                // 001,  
  uint16 PRise;                // 002,  
  uint16 POut;                 // 003,  
 
} DspParamPLevDetType; 
 
 
 
typedef struct 
{ 
  uint16 PNIn;                 // 000,  
  uint16 PNCntIni;             // 001,  
  uint16 PNFall;               // 002,  
  uint16 PNMax;                // 003,  
  uint16 PNRise;               // 004,  
  uint16 PNCnt;                // 005, actual value counter 
  uint16 PNOut;                // 006, actual noise level 
 
} DspParamNLevDetType; 
 
 
 
typedef struct 
{ 
  uint16 MultiIn1;             // 000,  
  uint16 MultiIn3;             // 001,  
  uint16 MultiIn4;             // 002,  
  uint16 Att1;                 // 003, in datasheet named MultiIn2 
  uint16 MacOut;               // 004,  
 
} DspParamSummType; 
 
 
 
typedef struct 
{ 
  uint16 PNSupTxIn;            // 000,  
  uint16 PSupRxIn;             // 001,  
  uint16 PSupTxIn;             // 002,  
  uint16 SupRxIn;              // 003,  
  uint16 CentcAtt;             // 004,  
  uint16 CentClip1;            // 005,  
  uint16 SPc2;                 // 006,  
  uint16 SPcntrini;            // 007,  
  uint16 SPcntrmin;            // 008,  
  uint16 SP1off;               // 009,  
  uint16 SP1on;                // 010,  
  uint16 SPratio1;             // 011,  
  uint16 SPrbetaoff;           // 012,  
  uint16 SPrbetaon;            // 013,  
  uint16 SPcntr1;              // 014,  
  uint16 SPsup1;               // 015,  
  uint16 SupRxOut;             // 016,  
 
} DspParamSuppType; 
 
 
 
typedef struct 
{ 
  uint16 Pecrxin;              // 000, input Power level input from line (after canceller) 
  uint16 Pectxin;              // 001, input Power level input from speech to line 
  uint16 Ecrxin;               // 002, input Pointer to Speech input from line 
  uint16 Ectxin;               // 003, input Pointer to Speech input to line 
  uint16 ECgains;              // 004, Gain of replicated echo (bit 13-15) and output gain (bit10-12) 
  uint16 ECnrtaps;             // 005, number of taps of the filter (1 < ECnrtaps < 256) 
  uint16 ecatt;                // 006, Attenuation factor for input ecrxin 
  uint16 ECc1;                 // 007, transmit level offset 
  uint16 ECcilocation;         // 008, start location of the filter coefficients (size = EC_nr_taps) 
  uint16 ECratio0;             // 009, decide ECmu0 or freeze: Prcv*Ratio0>Ptrx+ECc1 
  uint16 ECratio2;             // 010, decide ECmu0 or ECmu1/2/3: (Ptrx+ECc1)* 2*Ratio2 > Prcv 
  uint16 EClvl1;               // 011, threshold level to select ECmu0 or ECmu1 
  uint16 EClvl2;               // 012, threshold level to select ECmu1 or ECmu2 
  uint16 EClvl3;               // 013, threshold level to select ECmu2 or ECmu3 
  uint16 ECtrilocation;        // 014, start location of the circular delay line of the filter (size = EC_nr_taps) 
  uint16 ECmu0;                // 015, m in double speech mode 
  uint16 ECmu1;                // 016, m if Ptrx < EClvl2 
  uint16 ECmu2;                // 017, m if Ptrx < EClvl3 
  uint16 ECmu3;                // 018, 0, m if Ptrx > EClvl2 
  uint16 ECerr;                // 019, error feedback signal 
  uint16 ECtristart;           // 020, start pointer in the circular delay line of the filter (Between 0 and EC_NR_TAPS-1) 
  uint16 Ecrxout;              // 021, output of echo canceller 
 
} DspParamLecType; 
 
 
 
typedef struct 
{ 
  uint16 AEC_OutExtIn;         // 000, EC bypass input-ptr, not used 
  uint16 DoubleTalkExtIn;      // 001, HFREE bypass input-ptr, not used, I think.. 
  uint16 SWRxHFIn;             // 002, AECP Rx input-ptr 
  uint16 SWTxIn;               // 003, AECP Tx input-ptr 
  uint16 AEC_ByPass;           // 004, Enable/disable for EC bypass (0000h/8000h) 
  uint16 AEC_Gains;            // 005, AEC internal gain settings mode (like ECgains of LEC) 
  uint16 AEC_Nr_Taps;          // 006, Total number of FIR taps (EC0+EC1), also see <AECtri_start0> 
  uint16 AEC_Rcv_Att;          // 007, EC input att 
  uint16 AECc;                 // 008, EC tx level-offset 
  uint16 AECrat0;              // 009, mu0<>Freeze decision ratio 
  uint16 AECrat2;              // 010, mu0<>mu1/mu2/mu3 decision ratio 
  uint16 AECtl1;               // 011, mu0<>mu1 decision ratio 
  uint16 AECtl2;               // 012, mu0<>mu2 decision ratio 
  uint16 AECtl3;               // 013, mu0<>mu3 decision ratio 
  uint16 AECtl4;               // 014, Estimator freeze level (set near AECtrl1) 
  uint16 AECu0_0;              // 015, Update speed in double-talk mode, set0 
  uint16 AECu0_1;              // 016, Update speed in double-talk mode, set1 
  uint16 AECu1_0;              // 017, Update speed in single-talk mode, small signals, set0 
  uint16 AECu1_1;              // 018, Update speed in single-talk mode, small signals, set1 
  uint16 AECu2_0;              // 019, Update speed in single-talk mode, medium signals, set0 
  uint16 AECu2_1;              // 020, Update speed in single-talk mode, medium signals, set1 
  uint16 AECu3_0;              // 021, Update speed in single-talk mode, large signals, set0 
  uint16 AECu3_1;              // 022, Update speed in single-talk mode, large signals, set1 
  uint16 AGCRxMax;             // 023, Legacy Parameter, not used 
  uint16 AGCRxMin;             // 024, Legacy Parameter, not used 
  uint16 AGCTxMax;             // 025, Legacy Parameter, not used 
  uint16 AGCTxMin;             // 026, Legacy Parameter, not used 
  uint16 AGCOffCntIni;         // 027, Legacy Parameter, not used 
  uint16 AGCOnCntIni;          // 028, Legacy Parameter, not used 
  uint16 AGCRxClip;            // 029, Legacy Parameter, not used 
  uint16 AGCTOff;              // 030, Legacy Parameter, not used 
  uint16 AGCTOn;               // 031, Legacy Parameter, not used 
  uint16 AGCTxClip;            // 032, Legacy Parameter, not used 
  uint16 CODHiGain;            // 033, HFREE IO-gains mode, set to zero 
  uint16 CODLoGain;            // 034, HFREE IO-gains mode, set to zero 
  uint16 CentCAtt;             // 035, Legacy Parameter, not used 
  uint16 CentClip;             // 036, Legacy Parameter, not used 
  uint16 DivAGCTOff;           // 037, Legacy Parameter, not used 
  uint16 DivAGCTOn;            // 038, Legacy Parameter, not used 
  uint16 IdleCntIni;           // 039, HFREE switch to IDLE mode predelay 
  uint16 IdleCntIni2;          // 040, HFREE scalefactor for switch to idle attack/decay time 
  uint16 IdleRatio;            // 041, HFREE ratio determines switch from IDLE to RX/TX 
  uint16 NoiseMargin;          // 042, SNR for voice activity 
  uint16 OFFRX;                // 043, Absolute RX noise-floor VAD 
  uint16 OFFTX;                // 044, Absolute TX noise-floor VAD 
  uint16 PARX_fall;            // 045, Power detector of signal to speaker , decay 
  uint16 PARX_rise;            // 046, Power detector of signal to speaker , attack 
  uint16 PATX_fall;            // 047, Power detector of signal from mic, decay 
  uint16 PATX_rise;            // 048, Power detector of signal from mic, attack 
  uint16 PLRX_fall;            // 049, Power detector of signal from line, decay 
  uint16 PLRX_rise;            // 050, Power detector of signal from line, attack 
  uint16 PLRXscale;            // 051,  
  uint16 PLRXscale2;           // 052,  
  uint16 PLTX_fall;            // 053,  
  uint16 PLTX_rise;            // 054,  
  uint16 PNRX_cntini;          // 055,  
  uint16 PNRX_fall;            // 056,  
  uint16 PNRX_max;             // 057,  
  uint16 PNRX_rise;            // 058,  
  uint16 PNTX_cntini;          // 059,  
  uint16 PNTX_fall;            // 060,  
  uint16 PNTX_max;             // 061,  
  uint16 PNTX_rise;            // 062,  
  uint16 PRXaec_in_fall;       // 063,  
  uint16 PRXaec_in_rise;       // 064,  
  uint16 PRXaec_out_fall;      // 065,  
  uint16 PRXaec_out_rise;      // 066,  
  uint16 PTXaec_out_fall;      // 067,  
  uint16 PTXaec_out_rise;      // 068,  
  uint16 RXHFout_att;          // 069,  
  uint16 RXHFout_gain_shl;     // 070,  
  uint16 RXratio;              // 071,  
  uint16 Rxtxcntini;           // 072,  
  uint16 SWITCH_BYPASS;        // 073, Enable/disable for HFREE bypass in MSB, not used 
  uint16 SWRXHFin_att;         // 074,  
  uint16 SWRXHFin_gain_shl;    // 075,  
  uint16 SWTXin_att;           // 076,  
  uint16 SWTXin_gain_shl;      // 077,  
  uint16 SupMin;               // 078,  
  uint16 SupMin_AttAECP_Fall;  // 079,  
  uint16 SupMin_AttAECP_idle;  // 080,  
  uint16 SupMin_AttAECP_margin;  // 081,  
  uint16 SupMin_AttAECP_min;   // 082,  
  uint16 SupMin_AttAECP_rise;  // 083,  
  uint16 SuptIdleOff;          // 084,  
  uint16 SuptIdleOn;           // 085,  
  uint16 SuptOff;              // 086,  
  uint16 SuptOn;               // 087,  
  uint16 TXout_att;            // 088,  
  uint16 TXout_gain_shl;       // 089,  
  uint16 TXratio;              // 090,  
  uint16 VAD_BYPASS;           // 091, Enable/disable for VAD bypass in MSB (0000/8000h) 
  uint16 VAD_SELECT;           // 092, Selection for alternative VAD in MSB (0000/8000h) 
  uint16 peak_fall;            // 093,  
  uint16 peak_ratio;           // 094,  
  uint16 AECci_ptr;            // 095,  
  uint16 AECtri_ptr;           // 096,  
  uint16 PATX_input;           // 097,  
  uint16 PLRX_input;           // 098, Input for internal PLRX, connect to SWRXHFin_scale 
  uint16 AEC_err;              // 099, EC error signal 
  uint16 AEC_out;              // 100, EC output signal to HFREE 
  uint16 AECtri_start0;        // 101,  
  uint16 AECtri_start1;        // 102,  
  uint16 AGCRX;                // 103, Legacy Parameter, not used 
  uint16 AGCTX;                // 104, Legacy Parameter, not used 
  uint16 AGCoffcnt;            // 105, Legacy Parameter, not used 
  uint16 AGConcnt;             // 106, Legacy Parameter, not used 
  uint16 ATRX;                 // 107,  
  uint16 ATTX;                 // 108,  
  uint16 Cgain;                // 109,  
  uint16 DIVAGCRX;             // 110, Legacy Parameter, not used 
  uint16 DIVAGCTX;             // 111, Legacy Parameter, not used 
  uint16 idlecnt;              // 112,  
  uint16 PARXin;               // 113,  
  uint16 PATXin;               // 114,  
  uint16 PLRXin;               // 115,  
  uint16 PLTXin;               // 116,  
  uint16 PNRX_cnt;             // 117,  
  uint16 PNRXin;               // 118,  
  uint16 PNTX_cnt;             // 119,  
  uint16 PNTXin;               // 120,  
  uint16 PRX_gamma_fall;       // 121,  
  uint16 PRX_gamma_rise;       // 122,  
  uint16 PRXaec_in;            // 123,  
  uint16 PRXaec_out;           // 124,  
  uint16 PRXaec_out_exp;       // 125,  
  uint16 PRXaec_out_man;       // 126,  
  uint16 PTXaec_out;           // 127,  
  uint16 RXHFout;              // 128,  
  uint16 Rxtxcnt;              // 129,  
  uint16 SPRX;                 // 130,  
  uint16 SPTX;                 // 131,  
  uint16 SWRXHFin_scale;       // 132,  
  uint16 SWTXin_scale;         // 133,  
  uint16 Supmin_AttAECP;       // 134,  
  uint16 Supmin_AttApeak;      // 135,  
  uint16 Supmin_aec;           // 136,  
  uint16 Supmin_man;           // 137,  
  uint16 TXmode;               // 138,  
  uint16 TXout;                // 139,  
  uint16 RXHFout_scale;        // 140,  
  uint16 TXout_scale;          // 141,  
  uint16 AECci[512];           // 142,  
  uint16 AECtri[512];          // 654,  
 
} DspParamAecType; 
 
 
 
typedef struct 
{ 
  uint16 AEC_OutExtIn;         // 000, EC bypass input-ptr, not used 
  uint16 DoubleTalkExtIn;      // 001, HFREE bypass input-ptr, not used, I think.. 
  uint16 SWRxHFIn;             // 002, AECP Rx input-ptr 
  uint16 SWTxIn;               // 003, AECP Tx input-ptr 
  uint16 AEC_ByPass;           // 004, Enable/disable for EC bypass (0000h/8000h) 
  uint16 AEC_Gains;            // 005, AEC internal gain settings mode (like ECgains of LEC) 
  uint16 AEC_Nr_Taps;          // 006, Total number of FIR taps (EC0+EC1) 
  uint16 AEC_Rcv_Att;          // 007, EC input att 
  uint16 AECc;                 // 008, EC tx level-offset 
  uint16 AECrat0;              // 009, mu0<>Freeze decision ratio 
  uint16 AECrat2;              // 010, mu0<>mu1/mu2/mu3 decision ratio 
  uint16 AECtl1;               // 011, mu0<>mu1 decision ratio 
  uint16 AECtl2;               // 012, mu0<>mu2 decision ratio 
  uint16 AECtl3;               // 013, mu0<>mu3 decision ratio 
  uint16 AECtl4;               // 014, Estimator freeze level (set near AECtrl1) 
  uint16 AECu0_0;              // 015, Update speed in double-talk mode, set0 
  uint16 AECu0_1;              // 016, Update speed in double-talk mode, set1 
  uint16 AECu1_0;              // 017, Update speed in single-talk mode, small signals, set0 
  uint16 AECu1_1;              // 018, Update speed in single-talk mode, small signals, set1 
  uint16 AECu2_0;              // 019, Update speed in single-talk mode, medium signals, set0 
  uint16 AECu2_1;              // 020, Update speed in single-talk mode, medium signals, set1 
  uint16 AECu3_0;              // 021, Update speed in single-talk mode, large signals, set0 
  uint16 AECu3_1;              // 022, Update speed in single-talk mode, large signals, set1 
  uint16 AGCRxMax;             // 023, Legacy Parameter, not used 
  uint16 AGCRxMin;             // 024, Legacy Parameter, not used 
  uint16 AGCTxMax;             // 025, Legacy Parameter, not used 
  uint16 AGCTxMin;             // 026, Legacy Parameter, not used 
  uint16 AGCOffCntIni;         // 027, Legacy Parameter, not used 
  uint16 AGCOnCntIni;          // 028, Legacy Parameter, not used 
  uint16 AGCRxClip;            // 029, Legacy Parameter, not used 
  uint16 AGCTOff;              // 030, Legacy Parameter, not used 
  uint16 AGCTOn;               // 031, Legacy Parameter, not used 
  uint16 AGCTxClip;            // 032, Legacy Parameter, not used 
  uint16 CODHiGain;            // 033, HFREE IO-gains mode, set to zero 
  uint16 CODLoGain;            // 034, HFREE IO-gains mode, set to zero 
  uint16 CentCAtt;             // 035, Legacy Parameter, not used 
  uint16 CentClip;             // 036, Legacy Parameter, not used 
  uint16 DivAGCTOff;           // 037, Legacy Parameter, not used 
  uint16 DivAGCTOn;            // 038, Legacy Parameter, not used 
  uint16 IdleCntIni;           // 039, HFREE switch to IDLE mode predelay 
  uint16 IdleCntIni2;          // 040, HFREE scalefactor for switch to idle attack/decay time 
  uint16 IdleRatio;            // 041, HFREE ratio determines switch from IDLE to RX/TX 
  uint16 NoiseMargin;          // 042, SNR for voice activity 
  uint16 OFFRX;                // 043, Absolute RX noise-floor VAD 
  uint16 OFFTX;                // 044, Absolute TX noise-floor VAD 
  uint16 PARX_fall;            // 045, Power detector of signal to speaker , decay 
  uint16 PARX_rise;            // 046, Power detector of signal to speaker , attack 
  uint16 PATX_fall;            // 047, Power detector of signal from mic, decay 
  uint16 PATX_rise;            // 048, Power detector of signal from mic, attack 
  uint16 PLRX_fall;            // 049, Power detector of signal from line, decay 
  uint16 PLRX_rise;            // 050, Power detector of signal from line, attack 
  uint16 PLRXscale;            // 051,  
  uint16 PLRXscale2;           // 052,  
  uint16 PLTX_fall;            // 053,  
  uint16 PLTX_rise;            // 054,  
  uint16 PNRX_cntini;          // 055,  
  uint16 PNRX_fall;            // 056,  
  uint16 PNRX_max;             // 057,  
  uint16 PNRX_rise;            // 058,  
  uint16 PNTX_cntini;          // 059,  
  uint16 PNTX_fall;            // 060,  
  uint16 PNTX_max;             // 061,  
  uint16 PNTX_rise;            // 062,  
  uint16 PRXaec_in_fall;       // 063,  
  uint16 PRXaec_in_rise;       // 064,  
  uint16 PRXaec_out_fall;      // 065,  
  uint16 PRXaec_out_rise;      // 066,  
  uint16 PTXaec_out_fall;      // 067,  
  uint16 PTXaec_out_rise;      // 068,  
  uint16 RXHFout_att;          // 069,  
  uint16 RXHFout_gain_shl;     // 070,  
  uint16 RXratio;              // 071,  
  uint16 Rxtxcntini;           // 072,  
  uint16 SWITCH_BYPASS;        // 073, Enable/disable for HFREE bypass in MSB, not used 
  uint16 SWRXHFin_att;         // 074,  
  uint16 SWRXHFin_gain_shl;    // 075,  
  uint16 SWTXin_att;           // 076,  
  uint16 SWTXin_gain_shl;      // 077,  
  uint16 SupMin;               // 078,  
  uint16 SupMin_AttAECP_Fall;  // 079,  
  uint16 SupMin_AttAECP_idle;  // 080,  
  uint16 SupMin_AttAECP_margin;  // 081,  
  uint16 SupMin_AttAECP_min;   // 082,  
  uint16 SupMin_AttAECP_rise;  // 083,  
  uint16 SuptIdleOff;          // 084,  
  uint16 SuptIdleOn;           // 085,  
  uint16 SuptOff;              // 086,  
  uint16 SuptOn;               // 087,  
  uint16 TXout_att;            // 088,  
  uint16 TXout_gain_shl;       // 089,  
  uint16 TXratio;              // 090,  
  uint16 VAD_BYPASS;           // 091, Enable/disable for VAD bypass in MSB (0000/8000h) 
  uint16 VAD_SELECT;           // 092, Selection for alternative VAD in MSB (0000/8000h) 
  uint16 peak_fall;            // 093,  
  uint16 peak_ratio;           // 094,  
  uint16 AECci_ptr;            // 095,  
  uint16 AECtri_ptr;           // 096,  
  uint16 PATX_input;           // 097,  
  uint16 PLRX_input;           // 098, Input for internal PLRX, connect to SWRXHFin_scale 
  uint16 AEC_err;              // 099, EC error signal 
  uint16 AEC_out;              // 100, EC output signal to HFREE 
  uint16 AECtri_start0;        // 101,  
  uint16 AECtri_start1;        // 102,  
  uint16 AGCRX;                // 103, Legacy Parameter, not used 
  uint16 AGCTX;                // 104, Legacy Parameter, not used 
  uint16 AGCoffcnt;            // 105, Legacy Parameter, not used 
  uint16 AGConcnt;             // 106, Legacy Parameter, not used 
  uint16 ATRX;                 // 107,  
  uint16 ATTX;                 // 108,  
  uint16 Cgain;                // 109,  
  uint16 DIVAGCRX;             // 110, Legacy Parameter, not used 
  uint16 DIVAGCTX;             // 111, Legacy Parameter, not used 
  uint16 idlecnt;              // 112,  
  uint16 PARXin;               // 113,  
  uint16 PATXin;               // 114,  
  uint16 PLRXin;               // 115,  
  uint16 PLTXin;               // 116,  
  uint16 PNRX_cnt;             // 117,  
  uint16 PNRXin;               // 118,  
  uint16 PNTX_cnt;             // 119,  
  uint16 PNTXin;               // 120,  
  uint16 PRX_gamma_fall;       // 121,  
  uint16 PRX_gamma_rise;       // 122,  
  uint16 PRXaec_in;            // 123,  
  uint16 PRXaec_out;           // 124,  
  uint16 PRXaec_out_exp;       // 125,  
  uint16 PRXaec_out_man;       // 126,  
  uint16 PTXaec_out;           // 127,  
  uint16 RXHFout;              // 128,  
  uint16 Rxtxcnt;              // 129,  
  uint16 SPRX;                 // 130,  
  uint16 SPTX;                 // 131,  
  uint16 SWRXHFin_scale;       // 132,  
  uint16 SWTXin_scale;         // 133,  
  uint16 Supmin_AttAECP;       // 134,  
  uint16 Supmin_AttApeak;      // 135,  
  uint16 Supmin_aec;           // 136,  
  uint16 Supmin_man;           // 137,  
  uint16 TXmode;               // 138,  
  uint16 TXout;                // 139,  
  uint16 RXHFout_scale;        // 140,  
  uint16 TXout_scale;          // 141,  
  uint16 AECci[256];           // 142,  
  uint16 AECtri[256];          // 398,  
 
} DspParamAec256Type; 
 
 
 
typedef struct 
{ 
  uint16 Pagcin;               // 000, Level input pointer 
  uint16 AGCIN;                // 001, AGC input pointer 
  uint16 AGClvl5;              // 002, Threshold level to activate AGC 
  uint16 AGCrbetaoff;          // 003, Decay time AGC 
  uint16 AGCrbetaon;           // 004, Attack time AGC 
  uint16 Sagc;                 // 005, Scaling factor in MSB's 00=0dB,01=+12dB, 11=+18dB 
  uint16 AGCagc;               // 006, Actual attenuation factor 
  uint16 AGCOUT;               // 007, Output of AGC 
 
} DspParamAgcType; 
 
 
 
typedef struct 
{ 
  uint16 Filtin;               // 000, Filter input pointer 
  uint16 C0;                   // 001, Coefficient 0 
  uint16 C1;                   // 002, Coefficient 1 
  uint16 C2;                   // 003, Coefficient 2 
  uint16 C3;                   // 004, Coefficient 3 
  uint16 C4;                   // 005, Coefficient 4 
  uint16 Fin_Att;              // 006, Input attenuation factor 
  uint16 Foutgains;            // 007, Output Gain 
  uint16 Z1;                   // 008, Filter Delay element 
  uint16 Z1o;                  // 009, Filter Delay element 
  uint16 Z2;                   // 010, Filter Delay element 
  uint16 Z2o;                  // 011, Filter Delay element 
  uint16 Filtout;              // 012, Filter output 
 
} DspParamPFiltType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, Begin address of source-ptr list 
  uint16 SrcEndAddress;        // 001, End address of source-ptr list 
  uint16 DstBeginAddress;      // 002, Begin address of destination block 
 
} DspParamCopyP2BType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, Begin address of source block 
  uint16 SrcEndAddress;        // 001, End address of source block 
  uint16 DstBeginAddress;      // 002, Begin address of destination block 
 
} DspParamCopyB2BType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, Begin address of source ptr-list 
  uint16 SrcEndAddress;        // 001, End address of source ptr-list 
  uint16 DstBeginAddress;      // 002, Begin address of destination ptr-list 
 
} DspParamCopyP2PType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000, Input IN1 
  uint16 In2;                  // 001, Input IN2 
  uint16 Out1;                 // 002, Output = IN1-IN2 
 
} DspParamSubType; 
 
 
 
typedef struct 
{ 
  uint16 Mode;                 // 000, mode and status of buffer, b0:rec, b1:play, b15: IRQ 
  uint16 Input;                // 001, input 
  uint16 OutputPtr;            // 002, output ptr 
  uint16 BufferSize;           // 003, buffer size 
  uint16 BufferOffs;           // 004, buffer offset 
  uint16 ReadPtr;              // 005, relative read buffer-offset 
  uint16 WritePtr;             // 006, relative write buffer-offset 
  uint16 IRQSize;              // 007, size of buffer for generating IRQ 
#if defined(SC14488) || defined(SC14480) || defined(SC14441)
  uint16 irq;                  /* IRQ output signals 'buffer full' */ 
#endif
  uint16 Output;               // 008, buffer output (optional) 
 
} DspParamBufferType; 
 
typedef struct 
{ 
  uint16 FskIn;                // 000, FSK detection input-ptr 
  uint16 Attack;               // 001, Attack time for coef. averaging 
  uint16 CdOffStep;            // 002, CD counter step when carrier not detected, 10ms off-detect 
  uint16 CdOnStep;             // 003, CD counter step when carrier detected, 10ms on-detect 
  uint16 CdTrshold;            // 004, Threshold for carrier detection, -42dBm too high ?? 
  uint16 Decay;                // 005, Decay time for coef. averaging 
  uint16 Average;              // 006, Division factor for sum of coeff. 
  uint16 PDetWindowSz;         // 007, CHSZ/MARK detect window size 
  uint16 CHSZPMinCnt;          // 008, Min nr of 1's in a window for CHSZ pattern (01) detection 
  uint16 CHSZPMaxCnt;          // 009, Max nr of 1's in a window for CHSZ pattern (01) detection 
  uint16 CHSZDetOn;            // 010, Nr of '01' patterns until CHSZDet becomes active 
  uint16 CHSZDetOff;           // 011, CHSZ pattern counter modifier during CHSZ interruptions 
  uint16 CHSZTimeout;          // 012, Max CHSZ interruption duration (nr of windows ) 
  uint16 MARKPMinCnt;          // 013, Min nr of 1's in a window for MARK pattern ('11') detection 
  uint16 MARKDetOn;            // 014, Nr of '11' patterns until CHSZDet becones active 
  uint16 MARKDetOff;           // 015, MARK pattern counter modifier during MARK interruptions 
  uint16 MARKtimeout;          // 016, max MARK interruption duration (windows) 
  uint16 MARKsmpl0;            // 017,  
  uint16 MARKsmpl1;            // 018,  
  uint16 MARKsmpl2;            // 019,  
  uint16 MARKsmpl3;            // 020,  
  uint16 MARKsmpl4;            // 021,  
  uint16 MARKsmpl5;            // 022,  
  uint16 MARKsmpl6;            // 023,  
  uint16 MARKsmpl7;            // 024,  
  uint16 MARKsmpl8;            // 025,  
  uint16 MARKsmpl9;            // 026,  
  uint16 MARKsmpl10;           // 027,  
  uint16 MARKsmpl11;           // 028,  
  uint16 MARKsmpl12;           // 029,  
  uint16 MARKsmpl13;           // 030,  
  uint16 MARKsmpl14;           // 031,  
  uint16 SPACEsmpl0;           // 032,  
  uint16 SPACEsmpl1;           // 033,  
  uint16 SPACEsmpl2;           // 034,  
  uint16 SPACEsmpl3;           // 035,  
  uint16 SPACEsmpl4;           // 036,  
  uint16 SPACEsmpl5;           // 037,  
  uint16 SPACEsmpl6;           // 038,  
  uint16 SPACEsmpl7;           // 039,  
  uint16 SPACEsmpl8;           // 040,  
  uint16 SPACEsmpl9;           // 041,  
  uint16 SPACEsmpl10;          // 042,  
  uint16 SPACEsmpl11;          // 043,  
  uint16 SPACEsmpl12;          // 044,  
  uint16 SPACEsmpl13;          // 045,  
  uint16 SPACEsmpl14;          // 046,  
  uint16 cdcntr;               // 047, Carrier detect counter 
  uint16 fskin_start;          // 048, Start pointer of circular delay-line 
  uint16 windowcntr;           // 049, Counter for PDetWindowSz 
  uint16 p1cntr;               // 050, Counter for 1's in window 
  uint16 CHSZPcntr;            // 051, '01' CHSZ pattern counter 
  uint16 MARKPcntr;            // 052, '11' MARK pattern counter 
  uint16 CHSZtimeoutcntr;      // 053, counter for CHSZtimeout 
  uint16 MARKtimeoutcntr;      // 054, counter for MARKtimeout 
  uint16 bfskin0;              // 055, FSK demodulator correlation buffer entry 0 
  uint16 bfskin1;              // 056, FSK demodulator correlation buffer entry 1 
  uint16 bfskin2;              // 057, FSK demodulator correlation buffer entry 2 
  uint16 bfskin3;              // 058, FSK demodulator correlation buffer entry 3 
  uint16 bfskin4;              // 059, FSK demodulator correlation buffer entry 4 
  uint16 bfskin5;              // 060, FSK demodulator correlation buffer entry 5 
  uint16 bfskin6;              // 061, FSK demodulator correlation buffer entry 6 
  uint16 bfskin7;              // 062, FSK demodulator correlation buffer entry 7 
  uint16 avtot0;               // 063, FSK demodulator state parameter 
  uint16 avtot1;               // 064, FSK demodulator state parameter 
  uint16 totsub0;              // 065, FSK demodulator state parameter 
  uint16 totsub1;              // 066, FSK demodulator state parameter 
  uint16 totsub2;              // 067, FSK demodulator state parameter 
  uint16 RawData;              // 068, raw FSK bits (state/sign) 
  uint16 Cd;                   // 069, carrier detect (counter/sign) 
  uint16 MarkDet;              // 070, mark detect (0000/FFFF) 
  uint16 ChSzDet;              // 071, seizure detect (0000/FFFF) 
 
} DspParamFskDetType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, Analogue AGC input-ptr 
  uint16 GainDec;              // 001, Gain decrement value 
  uint16 GainInc;              // 002, Gain increment value 
  uint16 LvlMax;               // 003, Threshold for dec. mic gain 
  uint16 LvlMin;               // 004, Threshold for inc. mic gain 
  uint16 MicMax;               // 005, Maximum bound for  mic gain 
  uint16 MicMin;               // 006, Minimum bound for  mic gain 
  uint16 Out;                  // 007, Bit 14,13,12,11 is mic-gain output control 
 
} DspParamAnAgcType; 
 
 
 
typedef struct 
{ 
  uint16 In1;                  // 000, Conference channel 1 input-ptr 
  uint16 In2;                  // 001, Conference channel 2 input-ptr 
  uint16 In3;                  // 002, Conference channel 3 input-ptr 
  uint16 In4;                  // 003, Conference channel 4 input-ptr 
  uint16 Att1;                 // 004, Attenuation factor of In1 
  uint16 Att2;                 // 005, Attenuation factor of In2 
  uint16 Att3;                 // 006, Attenuation factor of In3 
  uint16 Att4;                 // 007, Attenuation factor of In4 
  uint16 Out1;                 // 008, Output of conference channel 1 
  uint16 Out2;                 // 009, Output of conference channel 2 
  uint16 Out3;                 // 010, Output of conference channel 3 
  uint16 Out4;                 // 011, Output of conference channel 4 
 
} DspParamConfType; 
 
 
 
typedef struct 
{ 
  uint16 ToneIn;               // 000, Tone-detect input-ptr 
  uint16 Attack;               // 001, Attack time for coeff. averaging 
  uint16 CasOffStep;           // 002, CAS detect-off time (FF3F=40ms) 
  uint16 CasOnStep;            // 003, CAS detect-on time  (00C0=40ms) 
  uint16 CasTrshold;           // 004, CAS detect threshold 
  uint16 CSpeed;               // 005, Value recommended by Dick Vonk 990813 (RAF) 
  uint16 Decay;                // 006,  
  uint16 DtmfOffStep;          // 007, DTMF detect-off time (FF25=35ms) 
  uint16 DtmfOnStep;           // 008, DTMF detect-on time  (00DB=35ms) 
  uint16 StOffStep;            // 009,  
  uint16 StOnStep;             // 010,  
  uint16 StTrshold;            // 011,  
  uint16 Average;              // 012,  
  uint16 DtmfTrshold;          // 013,  
  uint16 ArgSin1;              // 014,  
  uint16 ArgCos1;              // 015,  
  uint16 ArgSin2;              // 016,  
  uint16 ArgCos2;              // 017,  
  uint16 ArgSin3;              // 018,  
  uint16 ArgCos3;              // 019,  
  uint16 ArgSin4;              // 020,  
  uint16 ArgCos4;              // 021,  
  uint16 ArgSin5;              // 022, CAS low tone (7F57: from NS demo-src) 
  uint16 ArgCos5;              // 023, CAS low tone (F2F4: from NS demo-src) 
  uint16 ArgSin6;              // 024,  
  uint16 ArgCos6;              // 025,  
  uint16 ArgSin7;              // 026,  
  uint16 ArgCos7;              // 027,  
  uint16 ArgSin8;              // 028,  
  uint16 ArgCos8;              // 029,  
  uint16 ArgSin9;              // 030,  
  uint16 ArgCos9;              // 031,  
  uint16 ArgSin10;             // 032, CAS high tone (6A6F: from NS demo-src) 
  uint16 ArgCos10;             // 033, CAS high tone (B8E2: from NS demo-src) 
  uint16 ArgSin11;             // 034,  
  uint16 ArgCos11;             // 035,  
  uint16 CasCntr;              // 036,  
  uint16 CasInt;               // 037,  
  uint16 DtmfIndex;            // 038,  
  uint16 DtmfCntr;             // 039,  
  uint16 DtmfInt;              // 040,  
  uint16 StCntr;               // 041,  
  uint16 StInt;                // 042,  
  uint16 SCor1;                // 043,  
  uint16 CCor1;                // 044,  
  uint16 SCor2;                // 045,  
  uint16 CCor2;                // 046,  
  uint16 SCor3;                // 047,  
  uint16 CCor3;                // 048,  
  uint16 SCor4;                // 049,  
  uint16 CCor4;                // 050,  
  uint16 SCor5;                // 051,  
  uint16 CCor5;                // 052,  
  uint16 SCor6;                // 053,  
  uint16 CCor6;                // 054,  
  uint16 SCor7;                // 055,  
  uint16 CCor7;                // 056,  
  uint16 SCor8;                // 057,  
  uint16 CCor8;                // 058,  
  uint16 SCor9;                // 059,  
  uint16 CCor9;                // 060,  
  uint16 SCor10;               // 061,  
  uint16 CCor10;               // 062,  
  uint16 SCor11;               // 063,  
  uint16 CCor11;               // 064,  
  uint16 Sin1;                 // 065,  
  uint16 Cos1;                 // 066,  
  uint16 Sin2;                 // 067,  
  uint16 Cos2;                 // 068,  
  uint16 Sin3;                 // 069,  
  uint16 Cos3;                 // 070,  
  uint16 Sin4;                 // 071,  
  uint16 Cos4;                 // 072,  
  uint16 Sin5;                 // 073,  
  uint16 Cos5;                 // 074,  
  uint16 Sin6;                 // 075,  
  uint16 Cos6;                 // 076,  
  uint16 Sin7;                 // 077,  
  uint16 Cos7;                 // 078,  
  uint16 Sin8;                 // 079,  
  uint16 Cos8;                 // 080,  
  uint16 Sin9;                 // 081,  
  uint16 Cos9;                 // 082,  
  uint16 Sin10;                // 083,  
  uint16 Cos10;                // 084,  
  uint16 Sin11;                // 085,  
  uint16 Cos11;                // 086,  
  uint16 AvLevLow;             // 087,  
  uint16 AvLevHigh;            // 088,  
  uint16 TotSub;               // 089,  
 
} DspParamToneDetType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, Input ptr of zero-cross detector 
  uint16 Out;                  // 001, Output and threshold (positive/negative) parameter 
 
} DspParamZCrossType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, Input pointer of CAS input 
  uint16 argsin_l;             // 001, Sine constant for low tone 
  uint16 argcos_l;             // 002, Cosine constant for low tone 
  uint16 argsin_h;             // 003, Sine constant for high tone 
  uint16 argcos_h;             // 004, Cosine constant for high tone 
  uint16 cspeed;               // 005, Convergence speed of correlation 
  uint16 levtcnst;             // 006, Time constant low and high levels 
  uint16 bglevtcnst;           // 007, Time constant for background 
  uint16 bglevstepsz;          // 008, Step factor for background level 
  uint16 scale_tresh;          // 009, Scaling factor for level threshold 
  uint16 min_tresh;            // 010, Minimum threshold level 
  uint16 max_twist;            // 011, Maximum allowed twist low/high 
  uint16 levmmtwist;           // 012, Max twist of min/max of same tone 
  uint16 cnt_mint;             // 013, Min. counter length 
  uint16 cnt_maxt;             // 014, Max. counter length 
  uint16 cnt_diff;             // 015, Difference between low/high count 
  uint16 cnt_startmm;          // 016, Record dmax/dmin after counter 
  uint16 mag_034;              // 017, Magnitude multiplication constant 
  uint16 sin_low;              // 018, Actual sine value of low tone 
  uint16 cos_low;              // 019, Actual cos  value of low tone 
  uint16 sin_high;             // 020, Actual sine value of high tone 
  uint16 cos_high;             // 021, Actual cos  value of high tone 
  uint16 corr_sinl;            // 022, Sin correlation coeeff for low tone 
  uint16 corr_cosl;            // 023, Cos correlation coeeff for low tone 
  uint16 corr_sinh;            // 024, Sin correlation coeeff for high tone 
  uint16 corr_cosh;            // 025, Cos correlation coeeff for high tone 
  uint16 avglev_l;             // 026, Actual level of low tone 
  uint16 avglev_h;             // 027, Actual level of high tone 
  uint16 avglev_inp;           // 028, Actual background level 
  uint16 levmax_l;             // 029, Max level of low tone 
  uint16 levmin_l;             // 030, Min level of low tone 
  uint16 levmax_h;             // 031, Max level of high tone 
  uint16 levmin_h;             // 032, Min level of high tone 
  uint16 levdevmax_l;          // 033, Max of low level derivative 
  uint16 levdevmax_h;          // 034, Max of high level derivative 
  uint16 count_l;              // 035, Counter for low tone 
  uint16 count_h;              // 036, Counter for high tone 
  uint16 casd;                 // 037, Cas tone detection output 
  uint16 levdiff_l;            // 038, Level difference low tone 
  uint16 levdiff_h;            // 039, Level difference high tone 
  uint16 threshold;            // 040, Filtered input used for correlation hm.. 
  uint16 scaled_in;            // 041, Threshold value for decisions  hm.. 
  uint16 bool135;              // 042, Temporary value for a boolean 
  uint16 bool246;              // 043, Temporary value for a boolean 
 
} DspParamCasDetType; 
 
 
 
typedef struct 
{ 
  uint16 tones1;               // 000, MARK and SPACE samples 
  uint16 tones2;               // 001, MARK and SPACE samples 
  uint16 tones3;               // 002, MARK and SPACE samples 
  uint16 tones4;               // 003, MARK and SPACE samples 
  uint16 tones5;               // 004, MARK and SPACE samples 
  uint16 tones6;               // 005, MARK and SPACE samples 
  uint16 tones7;               // 006, MARK and SPACE samples 
  uint16 tones8;               // 007, MARK and SPACE samples 
  uint16 tones9;               // 008, MARK and SPACE samples 
  uint16 tones10;              // 009, MARK and SPACE samples 
  uint16 tones11;              // 010, MARK and SPACE samples 
  uint16 tones12;              // 011, MARK and SPACE samples 
  uint16 tones13;              // 012, MARK and SPACE samples 
  uint16 tones14;              // 013, MARK and SPACE samples 
  uint16 tones15;              // 014, MARK and SPACE samples 
  uint16 tones16;              // 015, MARK and SPACE samples 
  uint16 tones17;              // 016, MARK and SPACE samples 
  uint16 tones18;              // 017, MARK and SPACE samples 
  uint16 tones19;              // 018, MARK and SPACE samples 
  uint16 tones20;              // 019, MARK and SPACE samples 
  uint16 tones21;              // 020, MARK and SPACE samples 
  uint16 tones22;              // 021, MARK and SPACE samples 
  uint16 tones23;              // 022, MARK and SPACE samples 
  uint16 tones24;              // 023, MARK and SPACE samples 
  uint16 tones25;              // 024, MARK and SPACE samples 
  uint16 tones26;              // 025, MARK and SPACE samples 
  uint16 tones27;              // 026, MARK and SPACE samples 
  uint16 tones28;              // 027, MARK and SPACE samples 
  uint16 tones29;              // 028, MARK and SPACE samples 
  uint16 tones30;              // 029, MARK and SPACE samples 
  uint16 tones31;              // 030, MARK and SPACE samples 
  uint16 tones32;              // 031, MARK and SPACE samples 
 
} DspParamFskDecodMarkSpaceType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, FSK signal input 
  uint16 attackcd;             // 001, Attack Rate carrier detection 
  uint16 decaycd;              // 002, Decay rate carrier detection 
  uint16 diffpulse_fac;        // 003, !C!! Percentage of derivative above thershold to trigger start of cd 
  uint16 sublev_fac;           // 004, !C!! Max Twist-level 
  uint16 adaptmin_fac;         // 005, SNR threshold 
  uint16 threshmin;            // 006, adaptive threshold init-value (min-value) 
  uint16 detstart;             // 007, cdcounter init value; initial derivative estimation time before starting actual carrier detection 
  uint16 cadstepon;            // 008, !C!! Carrier ON Detection counter step , adjusted to 15ms 
  uint16 cadstepoff;           // 009, Carrier OFF Detection counter step 
  uint16 dropout_cur;          // 010, Maximum dropout counter time 
  uint16 dropout_tot;          // 011, Maximum total dropout counter time 
  uint16 attackrb;             // 012, Attack rate rawbit detection 
  uint16 decayrb;              // 013, Decay rate rawbit detection 
  uint16 levstep;              // 014, Step value for level adjustment (Twist compensation)Decay rate rawbit detection 
  uint16 avgscale;             // 015, Level averaging factor 
  uint16 symbolfreq;           // 016, Reference symbol frequency for baudrate compensation 
  uint16 adjustwidth;          // 017, Slice adjustment threshold 
  uint16 adjustspeed;          // 018, Slice adjustment step 
  uint16 equalbitcnt;          // 019, !C!! No. of equal FSK bits (samples?) that will force a resync of the bit slicer 
  uint16 chsz_deton;           // 020, No. of CHSZ bits for valid CHSZ detection 
  uint16 mark_deton;           // 021, No. of MARK bits for valid MARK detection 
  uint16 mext_deton;           // 022, !C!! No. of stuffed MARK bits for MEXT timeout detection (7FFF=disabled) 
  uint16 sync_delay;           // 023, Predelay before restarting CLIP detection after dropout 
  uint16 tones1;               // 024, MARK and SPACE samples 
  uint16 tones2;               // 025, MARK and SPACE samples 
  uint16 tones3;               // 026, MARK and SPACE samples 
  uint16 tones4;               // 027, MARK and SPACE samples 
  uint16 tones5;               // 028, MARK and SPACE samples 
  uint16 tones6;               // 029, MARK and SPACE samples 
  uint16 tones7;               // 030, MARK and SPACE samples 
  uint16 tones8;               // 031, MARK and SPACE samples 
  uint16 tones9;               // 032, MARK and SPACE samples 
  uint16 tones10;              // 033, MARK and SPACE samples 
  uint16 tones11;              // 034, MARK and SPACE samples 
  uint16 tones12;              // 035, MARK and SPACE samples 
  uint16 tones13;              // 036, MARK and SPACE samples 
  uint16 tones14;              // 037, MARK and SPACE samples 
  uint16 tones15;              // 038, MARK and SPACE samples 
  uint16 tones16;              // 039, MARK and SPACE samples 
  uint16 tones17;              // 040, MARK and SPACE samples 
  uint16 tones18;              // 041, MARK and SPACE samples 
  uint16 tones19;              // 042, MARK and SPACE samples 
  uint16 tones20;              // 043, MARK and SPACE samples 
  uint16 tones21;              // 044, MARK and SPACE samples 
  uint16 tones22;              // 045, MARK and SPACE samples 
  uint16 tones23;              // 046, MARK and SPACE samples 
  uint16 tones24;              // 047, MARK and SPACE samples 
  uint16 tones25;              // 048, MARK and SPACE samples 
  uint16 tones26;              // 049, MARK and SPACE samples 
  uint16 tones27;              // 050, MARK and SPACE samples 
  uint16 tones28;              // 051, MARK and SPACE samples 
  uint16 tones29;              // 052, MARK and SPACE samples 
  uint16 tones30;              // 053, MARK and SPACE samples 
  uint16 tones31;              // 054, MARK and SPACE samples 
  uint16 tones32;              // 055, MARK and SPACE samples 
  uint16 bfskin1;              // 056, Correlation Buffer 
  uint16 bfskin2;              // 057, Correlation Buffer 
  uint16 bfskin3;              // 058, Correlation Buffer 
  uint16 bfskin4;              // 059, Correlation Buffer 
  uint16 bfskin5;              // 060, Correlation Buffer 
  uint16 bfskin6;              // 061, Correlation Buffer 
  uint16 bfskin7;              // 062, Correlation Buffer 
  uint16 bfskin8;              // 063, Correlation Buffer 
  uint16 corr_mark;            // 064, MARK Correlation value 
  uint16 corr_space;           // 065, SPACE Correlation value 
  uint16 avtot1;               // 066, Average MARK and SPACE correlations 
  uint16 avtot2;               // 067, Average MARK and SPACE correlations 
  uint16 cadcnt;               // 068, Carrier Detection Counter 
  uint16 carrier_detect;       // 069, Carrier presence 
  uint16 rawbit;               // 070, Current raw bit 
  uint16 rawbit_signs;         // 071, Signs of previous rawbits 
  uint16 avgsumlev;            // 072, Average level of (Pmark + Pspace) 
  uint16 avgsublev;            // 073, Average level of abs(Pmark-Pspace) 
  uint16 maxlevdiff;           // 074, Maximum level of derivative 
  uint16 levdiff;              // 075, Derivative calculation delay tap 
  uint16 adapt_thresh;         // 076, Adaptive carrier threshold 
  uint16 freeze_thrs;          // 077, Carrier threshold adaptation freeze/unfreeze 
  uint16 dropout_cur_cnt;      // 078, Current Dropout time counter 
  uint16 dropout_tot_cnt;      // 079, Total Dropout time counter 
  uint16 sync_cnt;             // 080, Baudrate counter 
  uint16 equalbit_cnt;         // 081, Resync timer for slicer on long strings of equal FSK bits 
  uint16 lastrawbit;           // 082, rawbit delay tap 
  uint16 boolsync;             // 083, Baudrecovery resync 
  uint16 cidec_state;          // 084, CLIP state machine state 
  uint16 chsz_cnt_reg;         // 085, CHSZ bit counter 
  uint16 mark_cnt_reg;         // 086, MARK bit counter 
  uint16 mext_cnt_reg;         // 087, stuffed MARK bit counter 
  uint16 sync_bit;             // 088, Previous FSK symbol 
  uint16 data_byte;            // 089, FSK Data recovery working value 
  uint16 cidec_bit_cnt;        // 090, FSK symbol counter for data-recovery 
  uint16 cidec_error;          // 091, FSK CLIP error register 
  uint16 data_out;             // 092, FSK Data byte output (MSB signals new data) 
 
} DspParamFskDecodType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, FSK signal input 
  uint16 attackcd;             // 001, Attack Rate carrier detection 
  uint16 decaycd;              // 002, Decay rate carrier detection 
  uint16 diffpulse_fac;        // 003, !C!! Percentage of derivative above thershold to trigger start of cd 
  uint16 sublev_fac;           // 004, !C!! Max Twist-level 
  uint16 adaptmin_fac;         // 005, SNR threshold 
  uint16 threshmin;            // 006, adaptive threshold init-value (min-value) 
  uint16 detstart;             // 007, cdcounter init value; initial derivative estimation time before starting actual carrier detection 
  uint16 cadstepon;            // 008, !C!! Carrier ON Detection counter step 
  uint16 cadstepoff;           // 009, Carrier OFF Detection counter step 
  uint16 dropout_cur;          // 010, Maximum dropout counter time 
  uint16 dropout_tot;          // 011, Maximum total dropout counter time 
  uint16 attackrb;             // 012, !C!! Attack rate rawbit detection 
  uint16 decayrb;              // 013, !C!! Decay rate rawbit detection 
  uint16 levstep;              // 014, Step value for level adjustment (Twist compensation)Decay rate rawbit detection 
  uint16 avgscale;             // 015, Level averaging factor 
  uint16 symbolfreq;           // 016, Reference symbol frequency for baudrate compensation 
  uint16 adjustwidth;          // 017, Slice adjustment threshold 
  uint16 adjustspeed;          // 018, Slice adjustment step 
  uint16 equalbitcnt;          // 019, !C!! No. of equal FSK bits (samples?) that will force a resync of the bit slicer 
  uint16 chsz_deton;           // 020, No. of CHSZ bits for valid CHSZ detection 
  uint16 mark_deton;           // 021, No. of MARK bits for valid MARK detection 
  uint16 mext_deton;           // 022, !C!! No. of stuffed MARK bits for MEXT timeout detection (7FFF=disabled) 
  uint16 sync_delay;           // 023, Predelay before restarting CLIP detection after dropout 
  uint16 error_cnt_ini;        // 024, Predelay before restarting CLIP detection after dropout 
  uint16 tones1;               // 025, MARK and SPACE samples 
  uint16 tones2;               // 026, MARK and SPACE samples 
  uint16 tones3;               // 027, MARK and SPACE samples 
  uint16 tones4;               // 028, MARK and SPACE samples 
  uint16 tones5;               // 029, MARK and SPACE samples 
  uint16 tones6;               // 030, MARK and SPACE samples 
  uint16 tones7;               // 031, MARK and SPACE samples 
  uint16 tones8;               // 032, MARK and SPACE samples 
  uint16 tones9;               // 033, MARK and SPACE samples 
  uint16 tones10;              // 034, MARK and SPACE samples 
  uint16 tones11;              // 035, MARK and SPACE samples 
  uint16 tones12;              // 036, MARK and SPACE samples 
  uint16 tones13;              // 037, MARK and SPACE samples 
  uint16 tones14;              // 038, MARK and SPACE samples 
  uint16 tones15;              // 039, MARK and SPACE samples 
  uint16 tones16;              // 040, MARK and SPACE samples 
  uint16 tones17;              // 041, MARK and SPACE samples 
  uint16 tones18;              // 042, MARK and SPACE samples 
  uint16 tones19;              // 043, MARK and SPACE samples 
  uint16 tones20;              // 044, MARK and SPACE samples 
  uint16 tones21;              // 045, MARK and SPACE samples 
  uint16 tones22;              // 046, MARK and SPACE samples 
  uint16 tones23;              // 047, MARK and SPACE samples 
  uint16 tones24;              // 048, MARK and SPACE samples 
  uint16 tones25;              // 049, MARK and SPACE samples 
  uint16 tones26;              // 050, MARK and SPACE samples 
  uint16 tones27;              // 051, MARK and SPACE samples 
  uint16 tones28;              // 052, MARK and SPACE samples 
  uint16 tones29;              // 053, MARK and SPACE samples 
  uint16 tones30;              // 054, MARK and SPACE samples 
  uint16 tones31;              // 055, MARK and SPACE samples 
  uint16 tones32;              // 056, MARK and SPACE samples 
  uint16 bfskin1;              // 057, Correlation Buffer 
  uint16 bfskin2;              // 058, Correlation Buffer 
  uint16 bfskin3;              // 059, Correlation Buffer 
  uint16 bfskin4;              // 060, Correlation Buffer 
  uint16 bfskin5;              // 061, Correlation Buffer 
  uint16 bfskin6;              // 062, Correlation Buffer 
  uint16 bfskin7;              // 063, Correlation Buffer 
  uint16 bfskin8;              // 064, Correlation Buffer 
  uint16 corr_mark;            // 065, MARK Correlation value 
  uint16 corr_space;           // 066, SPACE Correlation value 
  uint16 avtot1;               // 067, Average MARK and SPACE correlations 
  uint16 avtot2;               // 068, Average MARK and SPACE correlations 
  uint16 cadcnt;               // 069, Carrier Detection Counter 
  uint16 carrier_detect;       // 070, Carrier presence 
  uint16 rawbit;               // 071, Current raw bit 
  uint16 rawbit_signs;         // 072, Signs of previous rawbits 
  uint16 avgsumlev;            // 073, Average level of (Pmark + Pspace) 
  uint16 avgsublev;            // 074, Average level of abs(Pmark-Pspace) 
  uint16 maxlevdiff;           // 075, Maximum level of derivative 
  uint16 levdiff;              // 076, Derivative calculation delay tap 
  uint16 adapt_thresh;         // 077, Adaptive carrier threshold 
  uint16 freeze_thrs;          // 078, Carrier threshold adaptation freeze/unfreeze 
  uint16 dropout_cur_cnt;      // 079, Current Dropout time counter 
  uint16 dropout_tot_cnt;      // 080, Total Dropout time counter 
  uint16 sync_cnt;             // 081, Baudrate counter 
  uint16 equalbit_cnt;         // 082, Resync timer for slicer on long strings of equal FSK bits 
  uint16 lastrawbit;           // 083, rawbit delay tap 
  uint16 boolsync;             // 084, Baudrecovery resync 
  uint16 cidec_state;          // 085, CLIP state machine state 
  uint16 chsz_cnt_reg;         // 086, CHSZ bit counter 
  uint16 mark_cnt_reg;         // 087, MARK bit counter 
  uint16 mext_cnt_reg;         // 088, stuffed MARK bit counter 
  uint16 sync_bit;             // 089, Previous FSK symbol 
  uint16 data_byte;            // 090, FSK Data recovery working value 
  uint16 cidec_bit_cnt;        // 091, FSK symbol counter for data-recovery 
  uint16 cidec_error;          // 092, FSK CLIP error register 
  uint16 data_out;             // 093, FSK Data byte output (MSB signals new data) 
  uint16 chsz_err_reg;         // 094, CHSZ period error counter 
  uint16 mark_err_reg;         // 095, MARK period error counter 
 
} DspParamFskDecodV2Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, input ptr 
  uint16 Edge;                 // 001, multiplication factor (rising edge : +1 =7FFF, falling edge: -1=8000) 
  uint16 Mask;                 // 002, mask anded with input (threshold : 1=8000, 0.5=c000, 0.25=e000 
  uint16 Delay;                // 003, previous value of the input 
  uint16 Out;                  // 004, actual noise level 
 
} DspParamEdgeDetType; 
 
typedef struct 
{ 
  uint16 TimerPreset1;         // 000,  
  uint16 TimerPreset2;         // 001,  
  uint16 argsin1_1;            // 002,  
  uint16 argcos1_1;            // 003,  
  uint16 T1ATT_1;              // 004,  
  uint16 argsin2_1;            // 005,  
  uint16 argcos2_1;            // 006,  
  uint16 T2ATT_1;              // 007,  
  uint16 argsin3_1;            // 008,  
  uint16 argcos3_1;            // 009,  
  uint16 T3ATT_1;              // 010,  
  uint16 Tone1_Cos;            // 011,  
  uint16 Tone2_Cos;            // 012,  
  uint16 Tone3_Cos;            // 013,  
  uint16 Tone1_Sin;            // 014,  
  uint16 Tone2_Sin;            // 015,  
  uint16 Tone3_Sin;            // 016,  
  uint16 Timer1;               // 017,  
  uint16 Timer2;               // 018,  
  uint16 argsin1_2;            // 019,  
  uint16 argcos1_2;            // 020,  
  uint16 T1ATT_2;              // 021,  
  uint16 argsin2_2;            // 022,  
  uint16 argcos2_2;            // 023,  
  uint16 T2ATT_2;              // 024,  
  uint16 argsin3_2;            // 025,  
  uint16 argcos3_2;            // 026,  
  uint16 T3ATT_2;              // 027,  
  uint16 ToneOut;              // 028,  
} DspParamToneGenType; 
 
typedef struct 
{ 
  uint16 LinIn;                // 000,  
  uint16 LawB;                 // 001,  
  uint16 LawOut;               // 002,  
} DspParamLin2LawType; 
 
 
 
typedef struct 
{ 
  uint16 LawIn;                // 000,  
  uint16 LawB;                 // 001,  
  uint16 LinOut;               // 002,  
} DspParamLaw2LinType; 
 
 
 
typedef struct 
{ 
  uint16 FskStatus;            // 000,  
  uint16 ChSzLen;              // 001,  
  uint16 MarkLen;              // 002,  
  uint16 MarkExtLen;           // 003,  
  uint16 PostMarkLen;          // 004,  
  uint16 SymbolLen;            // 005,  
  uint16 ArgCos0;              // 006,  
  uint16 ArgSin0;              // 007,  
  uint16 ArgCos1;              // 008,  
  uint16 ArgSin1;              // 009,  
  uint16 FskMsgLen;            // 010,  
  uint16 FskGenAtt;            // 011,  
  uint16 FskMsgAddr;           // 012,  
  uint16 FskGenOut;            // 013,  
  uint16 SinN;                 // 014,  
  uint16 CosN;                 // 015,  
  uint16 SampleCnt;            // 016,  
  uint16 BitCnt;               // 017,  
  uint16 ByteCnt;              // 018,  
  uint16 FskState;             // 019,  
 
} DspParamFskGenType; 
 
 
#define MAX_FIR_TAPS  82

typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 delayline[MAX_FIR_TAPS];
  uint16 coeffs[MAX_FIR_TAPS];
 
} DspParamPFirFiltType; 
 
#define MAX_FIR_TAPS_SIGMADELTA  42
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 delayline[MAX_FIR_TAPS_SIGMADELTA];
  uint16 coeffs[MAX_FIR_TAPS_SIGMADELTA];
 
} DspParamPFirFiltTypeForSigmaDelta; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, DTMF input pointer 
  uint16 Tones_Init1;          // 001, Sin0Lo arguments for internal tone generator 
  uint16 Tones_Init2;          // 002, Cos0Lo arguments for internal tone generator 
  uint16 Tones_Init3;          // 003,  
  uint16 Tones_Init4;          // 004,  
  uint16 Tones_Init5;          // 005,  
  uint16 Tones_Init6;          // 006,  
  uint16 Tones_Init7;          // 007,  
  uint16 Tones_Init8;          // 008,  
  uint16 Tones_Init9;          // 009,  
  uint16 Tones_Init10;         // 010,  
  uint16 Tones_Init11;         // 011,  
  uint16 Tones_Init12;         // 012,  
  uint16 Tones_Init13;         // 013,  
  uint16 Tones_Init14;         // 014,  
  uint16 Tones_Init15;         // 015,  
  uint16 Tones_Init16;         // 016,  
  uint16 attack;               // 017, Attack rate for level detections 
  uint16 decay;                // 018, !datasheet error! Decay rate for level detections 
  uint16 cspeed;               // 019, Tone correlation update factor 
  uint16 max_fac1;             // 020, Inband SNR running threshold (5999h=3dB) 
  uint16 max_fac2;             // 021, Inband SNR - peakhold threshold (4000h=6dB) 
  uint16 levinp_fac;           // 022, Outband SNR threshold to activate detection (6CCCh=1.5dB) 
  uint16 max_twist;            // 023, !datasheet error! 
  uint16 min_inplev;           // 024, Signal level threshold, avoids initial false detections 
  uint16 char_time;            // 025, DTMF symbol detection ON time (no. samples) 
  uint16 cease_time;           // 026, DTMF symbol detection OFF time (no. samples) 
  uint16 max_dur_diff;         // 027, Max diff (no. samples) between high-group and low-group detection counters 
  uint16 grpcnt_ini;           // 028, Predelay for signal counters 
  uint16 diffmax_fac;          // 029, Deriavative detection threshold 
  uint16 sincos[16];           // 030, Internal Tonegenerator working values 
  uint16 corr[16];             // 046, DTMF correlation coefficients 
  uint16 lev_inp;              // 062, Input signal level 
  uint16 lev_err;              // 063, Level of input-signal without cancelled tones 
  uint16 low_index;            // 064, DTMF low-group index working value 
  uint16 low_timer;            // 065, DTMF low-group activity timer 
  uint16 low_scndmax;          // 066, DTMF low-group 2nd largest correlation level, inband noise 
  uint16 high_index;           // 067, DTMF high-group index working value 
  uint16 high_timer;           // 068, DTMF high-group activity timer 
  uint16 high_scndmax;         // 069, DTMF high-group 2nd largest correlation level, inband noise 
  uint16 signal_timer;         // 070, DTMF symbol presence timer 
  uint16 silence_timer;        // 071, DTMF pause timer 
  uint16 last_code;            // 072, Detected DTMF index-value, bit0..3=low-freq, bit4..7 = high-freq 
  uint16 dtmf_err;             // 073, Input signal without cancelled tones 
  uint16 unused;               // 074,  
  uint16 index_cnt;            // 075, DTMF index working value 
  uint16 index_cur;            // 076, DTMF index working value 
  uint16 prevmax2;             // 077, Max of low_2ndmax,high_2ndma 
  uint16 adapt_timer;          // 078, Counter for the input level-dtmf error 
  uint16 diff_max;             // 079, Peak-hold of the input level derivative, recording during the beginning of the tone 
  uint16 index_out;            // 080, MSB signals new valid DTMF symbol detection 
 
} DspParamDtmfDetType; 
 
 
 
typedef struct 
{ 
  uint16 sample_ptr;           // 000, input signal pointer 
  uint16 silence_ptr;          // 001, external silence detection input 
  uint16 last_sample_ptr;      // 002, delay line pointer 
  uint16 average_ptr;          // 003, running average buffer pointer 
  uint16 last_average_ptr;     // 004, reference average buffer pointer 
  uint16 sil_det;              // 005, silence detection 0=internal, 8000h=ext 
  uint16 average_sum_min;      // 006, minimum deviation limit for silence detection 
  uint16 alpha_high;           // 007,  
  uint16 alpha_low;            // 008,  
  uint16 alpha_max_change;     // 009,  
  uint16 framelength;          // 010,  
  uint16 limit_diff_sum;       // 011,  
  uint16 unused1_0;            // 012,  
  uint16 unused1_1;            // 013,  
  uint16 unused1_2;            // 014,  
  uint16 unused1_3;            // 015,  
  uint16 output;               // 016, output of the RFI canceller 
  uint16 silence_out;          // 017,  
  uint16 average_sum;          // 018,  
  uint16 average_flag;         // 019,  
  uint16 alpha;                // 020,  
  uint16 average_sum_temp;     // 021,  
  uint16 diff_sum_msb;         // 022,  
  uint16 diff_sum_lsb;         // 023,  
  uint16 unused2;              // 024,  
  uint16 limit_frame_sample_sum;  // 025,  
  uint16 frame_sample_sum_msb;  // 026,  
  uint16 frame_sample_sum_lsb;  // 027,  
  uint16 unused3;              // 028,  
  uint16 unused4;              // 029, ? 
 
} DspParamNC100HzType; 
 
 
 
typedef struct 
{ 
  uint16 event_ptr;            // 000, input signal pointer 
  uint16 cntstep;              // 001, counter step (for count down use negative step) 
  uint16 saturate;             // 002, bit15=0: wrap cntr, bit15=1: saturate cntr 
  uint16 cnt_upb;              // 003, counter start value 
  uint16 cnt_lwb;              // 004, counter end value 
  uint16 irqval;               // 005, IRQOUT is set when counter == irqval 
  uint16 reset;                // 006, MSB=1 : reset counter to zero 
  uint16 counter;              // 007, actual counter value 
  uint16 irqout;               // 008, irq flag for use with SKP/SKN , is set when counter == irqval 
 
} DspParamCounterType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000, DTMF input pointer 
  uint16 Tones_Init1;          // 001, Sin0Lo arguments for internal tone generator 
  uint16 Tones_Init2;          // 002, Cos0Lo arguments for internal tone generator 
  uint16 Tones_Init3;          // 003,  
  uint16 Tones_Init4;          // 004,  
  uint16 Tones_Init5;          // 005,  
  uint16 Tones_Init6;          // 006,  
  uint16 Tones_Init7;          // 007,  
  uint16 Tones_Init8;          // 008,  
  uint16 Tones_Init9;          // 009,  
  uint16 Tones_Init10;         // 010,  
  uint16 Tones_Init11;         // 011,  
  uint16 Tones_Init12;         // 012,  
  uint16 Tones_Init13;         // 013,  
  uint16 Tones_Init14;         // 014,  
  uint16 Tones_Init15;         // 015,  
  uint16 Tones_Init16;         // 016,  
  uint16 attack;               // 017, Attack rate for level detections 
  uint16 cspeed;               // 018, Tone correlation update factor 
  uint16 max_fac1;             // 019, Inband SNR running threshold (5999h=3dB) 
  uint16 max_fac2;             // 020, Inband SNR - peakhold threshold (4000h=6dB) 
  uint16 levinp_fac;           // 021, Outband SNR threshold to activate detection (6CCCh=1.5dB) 
  uint16 min_inplev;           // 022, Signal level threshold, avoids initial false detections 
  uint16 char_time;            // 023, DTMF symbol detection ON time (no. samples) 
  uint16 cease_time;           // 024, DTMF symbol detection OFF time (no. samples) 
  uint16 max_dur_diff;         // 025, Max diff (no. samples) between high-group and low-group detection counters 
  uint16 grpcnt_ini;           // 026, Predelay for signal counters 
  uint16 diffmax_fac;          // 027, Deriavative detection threshold 
  uint16 sincos[16];           // 028, Internal Tonegenerator working values 
  uint16 corr[16];             // 044, DTMF correlation coefficients 
  uint16 lev_inp;              // 060, Input signal level 
  uint16 lev_err;              // 061, Level of input-signal without cancelled tones 
  uint16 low_index;            // 062, DTMF low-group index working value 
  uint16 low_timer;            // 063, DTMF low-group activity timer 
  uint16 low_scndmax;          // 064, DTMF low-group 2nd largest correlation level, inband noise 
  uint16 high_index;           // 065, DTMF high-group index working value 
  uint16 high_timer;           // 066, DTMF high-group activity timer 
  uint16 high_scndmax;         // 067, DTMF high-group 2nd largest correlation level, inband noise 
  uint16 signal_timer;         // 068, DTMF symbol presence timer 
  uint16 silence_timer;        // 069, DTMF pause timer 
  uint16 last_code;            // 070, Detected DTMF index-value, bit0..3=low-freq, bit4..7 = high-freq 
  uint16 dtmf_err;             // 071, Input signal without cancelled tones 
  uint16 unused;               // 072,  
  uint16 index_cnt;            // 073, DTMF index working value 
  uint16 index_cur;            // 074, DTMF index working value 
  uint16 prevmax2;             // 075, Max of low_2ndmax,high_2ndma 
  uint16 adapt_timer;          // 076, Counter for the input level-dtmf error 
  uint16 diff_max;             // 077, Peak-hold of the input level derivative, recording during the beginning of the tone 
  uint16 index_out;            // 078, MSB signals new valid DTMF symbol detection 
 
} DspParamDtmfDetV2Type; 
 
 
 
typedef struct 
{ 
  uint16 RND_IA;               // 000, multiplier for noise generation 
  uint16 RND_IC;               // 001, constant for noise generation 
  uint16 seed;                 // 002, noise generator output 
 
} DspParamRndGenType; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 Out;                  // 001,  
 
} DspParamAbsType; 
 
 
 
typedef struct 
{ 
  uint16 PARXIn;               // 000, Input pointer Receive power level on acousticside (to SPK) 
  uint16 PATXIn;               // 001, Input pointer Transmit power level on acoustic side (from Mic) 
  uint16 PLRXIn;               // 002, Input pointer Receive power level on line side (from ADPCM) 
  uint16 PLTXIn;               // 003, Input pointer Transmit power level on line side (to ADPCM) 
  uint16 PNRXIn;               // 004, Input pointer Receive noise level on line side (from ADPCM) 
  uint16 PNTXIn;               // 005, Input pointer Transmit noise level on acoustic side (from Mic) 
  uint16 HFRXIn;               // 006, RX Input pointer (from ADPCM) 
  uint16 HFTXIn;               // 007, Tx Input pointer (from CODEC) 
  uint16 AGCRXmax;             // 008, Threshold to activate AGC RX attack 
  uint16 AGCRXmin;             // 009, Threshold to activate AGC RX decay 
  uint16 AGCTXmax;             // 010, Threshold to activate AGC TX attack 
  uint16 AGCTXmin;             // 011, Threshold to activate AGC TX decay 
  uint16 AGCoffcntini;         // 012, Multiply factor for agc off time constants 
  uint16 AGConcntini;          // 013, Multiply factor for agc on time constants 
  uint16 AGCrxclip;            // 014, RX-AGC suppression range (20.00 = -12dB) 
  uint16 AGCtoff;              // 015, Decay time constant AGC 
  uint16 AGCton;               // 016, Attack time constant AGC 
  uint16 AGCtxclip;            // 017, TX-AGC suppression range (20.00 = -12dB) 
  uint16 CODhigain;            // 018, Hfree internal gains control word (see table 39) 
  uint16 CODlogain;            // 019, Hfree internal gains control word (see table 39) 
  uint16 DIVAGCtoff;           // 020, Decay time constant DIVAGC 
  uint16 DIVAGCton;            // 021, Attack time constant DIVAGC 
  uint16 Idlecntini;           // 022, Delay value to go to idle mode (00.50: 10ms) 
  uint16 Idlecntini2;          // 023, Multiply factor for idle suppression time constants 
  uint16 Idleratio;            // 024, Ratio to determine to switch from idle to RX / TX 
  uint16 Noisemargin;          // 025, Signal-to-Noise ratio for HFREE Voice detection 
  uint16 OFFRX;                // 026, RX noise-floor to determine RX speech 
  uint16 OFFTX;                // 027, TX noise-floor to determine TX speech 
  uint16 PLRXscale;            // 028, Scale factor PLRX/PLTX ratio (TXratio) 
  uint16 PLRXscale2;           // 029, Scale factor PLRX/PATX ratio 
  uint16 RXratio;              // 030, PARX/PATX Ratio for switch from RX to TX mode 
  uint16 Rxtxcntini;           // 031, Predelay for switch between RX / TX mode 
  uint16 Supmin;               // 032, HFREE Suppression range (01.47 = -40dB) 
  uint16 Suptidleoff;          // 033, Suppressor attack time (IDLE -> RX/TX) 
  uint16 Suptidleon;           // 034, Suppressor decay time (RX/TX -> IDLE) 
  uint16 Suptoff;              // 035, Suppressor attack time (RX <> TX) 
  uint16 Supton;               // 036, Suppressor decay time (RX <> TX) 
  uint16 TXratio;              // 037, Ratio PLRX/PLTX for switch TX to RX mode 
  uint16 AGCRX;                // 038, Actual value AGCRX 
  uint16 AGCTX;                // 039, Actual value AGCTX 
  uint16 AGCoffcnt;            // 040, Actual value of AGCoff delay counter 
  uint16 AGConcnt;             // 041, Actual value of AGCon delay counter 
  uint16 ATRX;                 // 042, Actual Suppressor attenuation factor for Rx. (init to 10.00: -18 dB) 
  uint16 ATTX;                 // 043, Actual Suppressor attenuation factor for Tx. (initto 10.00: -18 dB) 
  uint16 CGAIN;                // 044, Gain calculation working value 
  uint16 DIVAGCRX;             // 045, Actual value DIVAGCRX 
  uint16 DIVAGCTX;             // 046, Actual value DIVAGCTX 
  uint16 Idlecnt;              // 047, Actual value for idle counter 
  uint16 Rxtxcnt;              // 048, Actual value of delay counter 
  uint16 SPRX;                 // 049, Working value RX speech detection 
  uint16 SPTX;                 // 050, Working value TX speech detection 
  uint16 TXmode;               // 051, TX/RX mode indication. If < 0 Tx mode else Rx mode 
  uint16 HFRXout;              // 052, Handsfree output RX 
  uint16 HFTXout;              // 053, Handsfree output TX 
 
} DspParamHfreeType; 
 
 
 
typedef struct 
{ 
  DspParamSummType     Summ;                 // 000 
  uint16 Att3;                 // 005, Attenuation factor for MultiIn3 
 
} DspParamSummType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamSummType     Summ;                 // 003 
 
} DspParamVolCtrlType; 
 
 
 
typedef struct 
{ 
  DspParamSummType     Prx_Sub;              // 000 
  DspParamSummType     Ptx_Sub;              // 005 
  DspParamSummType     Prxtx_Mult;           // 010 
  DspParamSummType     Mu_SQR1;              // 015 
  DspParamSummType     Mu_SQR2;              // 020 
  DspParamSummType     MuMaxGain;            // 025 
  uint16 Silence;              // 030,  
  uint16 NegUnitConst;         // 031,  
 
} DspParamMuCtrlType; 
 
 
 
typedef struct 
{ 
  DspParamSummType     Prx_Sub;              // 000 
  DspParamSummType     Ptx_Sub;              // 005 
  DspParamSummType     Prxtx_Mult;           // 010 
  DspParamSummType     Mu_SQR1;              // 015 
  DspParamSummType     Mu_SQR2;              // 020 
  DspParamSummType     MuMaxGain;            // 025 
  DspParamSummType     SumEnable;            // 030 
  uint16 Silence;              // 035,  
  uint16 NegUnitConst;         // 036,  
 
} DspParamMuCtrlType1Type; 
 
 
 
typedef struct 
{ 
  uint16 a;                    // 000,  
  uint16 b;                    // 001,  
  uint16 Silence;              // 002,  
  DspParamSummType     Sum;                  // 003 
  DspParamSummType     SumEnable;            // 008 
  DspParamCopyB2BType  CopyB2BClampZero;     // 013 
 
} DspParamMuCtrlType2Type; 
 
 
 
typedef struct 
{ 
  uint16 a;                    // 000,  
  uint16 b;                    // 001,  
  uint16 Silence;              // 002,  
  DspParamSummType     Sum;                  // 003 
  DspParamCopyB2BType  CopyClamp;            // 008 
 
} DspParamMuCtrlType3Type; 
 
 
 
typedef struct 
{ 
  uint16 ConstUnit;            // 000,  
  DspParamPLevDetType  PLevDetRxIn;          // 001 
  DspParamPLevDetType  PLevDetRxOut;         // 005 
  DspParamSubType      PRxInSub;             // 009 
  DspParamSubType      PRxOutSub;            // 012 
  DspParamSummType     PRxIn_SQR;            // 015 
  DspParamSummType     PRxOut_SQR;           // 020 
  DspParamSubType      RatioSub;             // 025 
  DspParamSummType     RatioSumm1;           // 028 
  DspParamSummType     RatioSumm2;           // 033 
  DspParamSummType     RatioSumm3;           // 038 
  DspParamSubType      RatioPeakHold;        // 043 
 
} DspParamRatioCtrlType; 
 
 
 
typedef struct 
{ 
  uint16 RScale;               // 000,  
  uint16 RLocal;               // 001,  
  uint16 ROffset;              // 002,  
  uint16 RLowLimit;            // 003,  
  DspParamPLevDetType  PLevDetRxIn;          // 004 
  DspParamPLevDetType  PLevDetRxOut;         // 008 
  DspParamSummType     PRxSubSumm;           // 012 
  DspParamSubType      ROffsetSub;           // 017 
  DspParamSummType     CalcRLocal;           // 020 
  DspParamSubType      SubRLimit;            // 025 
  DspParamCopyB2BType  CopyRatioLimitValue;  // 028 
 
} DspParamRatioCtrlType2Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamSummType     SummGain;             // 003 
  DspParamSummType     SummAtt;              // 008 
  uint16 ConstLimit;           // 013,  
 
} DspParamHardLimitType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamSummType     SummGain;             // 003 
  DspParamSummType     SummAtt;              // 008 
  uint16 ConstLimit;           // 013,  
 
} DspParamHardLimitType2Type; 
 
 
 
typedef struct 
{ 
  uint16 ConstLimit;           // 000,  
  DspParamSubType      NegConstLimit;        // 001 
  DspParamOrType       Or;                   // 004 
  DspParamSubType      SubPos;               // 007 
  DspParamSummType     SummNeg;              // 010 
  DspParamCopyB2BType  CopyPosMax;           // 015 
  DspParamCopyB2BType  CopyNegMax;           // 018 
 
} DspParamHardLimitType3Type; 
 
 
 
typedef struct 
{ 
  DspParamLecType      Lec;                  // 000 
  DspParamSummType1Type SummTx;               // 022 
  DspParamNLevDetType  NLevDetTx;            // 028 
  DspParamPLevDetType  PLevDetTx;            // 035 
  DspParamPLevDetType  PLevDetRx;            // 039 
  DspParamSuppType     Supp;                 // 043 
  uint16 ECcibfr[64];          // 060, EC filter coefficients 
  uint16 ECtribfr[64];         // 124, EC tap-buffer (delay-line) 
 
} DspParamLecType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamPLevDetType  PLevDet;              // 003 
  DspParamNLevDetType  NLevDet;              // 007 
  DspParamAgcType      Agc;                  // 014 
  DspParamSubType      Sub;                  // 022 
  DspParamCopyB2BType  CopyB2B;              // 025 
 
} DspParamAgcType1Type; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr1 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 DstPtr1;              // 004,  
 
} DspParamCopyP2P1xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr2 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 DstPtr1;              // 005,  
  uint16 DstPtr2;              // 006,  
 
} DspParamCopyP2P2xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr3 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 SrcPtr3;              // 005,  
  uint16 DstPtr1;              // 006,  
  uint16 DstPtr2;              // 007,  
  uint16 DstPtr3;              // 008,  
 
} DspParamCopyP2P3xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr4 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 SrcPtr3;              // 005,  
  uint16 SrcPtr4;              // 006,  
  uint16 DstPtr1;              // 007,  
  uint16 DstPtr2;              // 008,  
  uint16 DstPtr3;              // 009,  
  uint16 DstPtr4;              // 010,  
 
} DspParamCopyP2P4xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr8 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 SrcPtr3;              // 005,  
  uint16 SrcPtr4;              // 006,  
  uint16 SrcPtr5;              // 007,  
  uint16 SrcPtr6;              // 008,  
  uint16 SrcPtr7;              // 009,  
  uint16 SrcPtr8;              // 010,  
  uint16 DstPtr1;              // 011,  
  uint16 DstPtr2;              // 012,  
  uint16 DstPtr3;              // 013,  
  uint16 DstPtr4;              // 014,  
  uint16 DstPtr5;              // 015,  
  uint16 DstPtr6;              // 016,  
  uint16 DstPtr7;              // 017,  
  uint16 DstPtr8;              // 018,  
 
} DspParamCopyP2P8xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr16 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 SrcPtr3;              // 005,  
  uint16 SrcPtr4;              // 006,  
  uint16 SrcPtr5;              // 007,  
  uint16 SrcPtr6;              // 008,  
  uint16 SrcPtr7;              // 009,  
  uint16 SrcPtr8;              // 010,  
  uint16 SrcPtr9;              // 011,  
  uint16 SrcPtr10;             // 012,  
  uint16 SrcPtr11;             // 013,  
  uint16 SrcPtr12;             // 014,  
  uint16 DstPtr1;              // 015,  
  uint16 DstPtr2;              // 016,  
  uint16 DstPtr3;              // 017,  
  uint16 DstPtr4;              // 018,  
  uint16 DstPtr5;              // 019,  
  uint16 DstPtr6;              // 020,  
  uint16 DstPtr7;              // 021,  
  uint16 DstPtr8;              // 022,  
  uint16 DstPtr9;              // 023,  
  uint16 DstPtr10;             // 024,  
  uint16 DstPtr11;             // 025,  
  uint16 DstPtr12;             // 026,  
 
} DspParamCopyP2P12xType; 
 
 
 
typedef struct 
{ 
  uint16 SrcBeginAddress;      // 000, = SrcPtr1 
  uint16 SrcEndAddress;        // 001, = SrcPtr16 
  uint16 DstBeginAddress;      // 002, = DstPtr1 
  uint16 SrcPtr1;              // 003,  
  uint16 SrcPtr2;              // 004,  
  uint16 SrcPtr3;              // 005,  
  uint16 SrcPtr4;              // 006,  
  uint16 SrcPtr5;              // 007,  
  uint16 SrcPtr6;              // 008,  
  uint16 SrcPtr7;              // 009,  
  uint16 SrcPtr8;              // 010,  
  uint16 SrcPtr9;              // 011,  
  uint16 SrcPtr10;             // 012,  
  uint16 SrcPtr11;             // 013,  
  uint16 SrcPtr12;             // 014,  
  uint16 SrcPtr13;             // 015,  
  uint16 SrcPtr14;             // 016,  
  uint16 SrcPtr15;             // 017,  
  uint16 SrcPtr16;             // 018,  
  uint16 DstPtr1;              // 019,  
  uint16 DstPtr2;              // 020,  
  uint16 DstPtr3;              // 021,  
  uint16 DstPtr4;              // 022,  
  uint16 DstPtr5;              // 023,  
  uint16 DstPtr6;              // 024,  
  uint16 DstPtr7;              // 025,  
  uint16 DstPtr8;              // 026,  
  uint16 DstPtr9;              // 027,  
  uint16 DstPtr10;             // 028,  
  uint16 DstPtr11;             // 029,  
  uint16 DstPtr12;             // 030,  
  uint16 DstPtr13;             // 031,  
  uint16 DstPtr14;             // 032,  
  uint16 DstPtr15;             // 033,  
  uint16 DstPtr16;             // 034,  
 
} DspParamCopyP2P16xType; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamCopyP2P8xType CopyP2P8x;            // 003 
  DspParamAecType      Aec;                  // 022 
 
} DspParamAecType1Type; 
 
 
 
typedef struct 
{ 
  DspParamCopyP2BType  CopyP2B;              // 000 
  uint16 SrcPointer;           // 003, Copy of Buffer Mode reg before change 
  uint16 ModeCopy;             // 004, Copy of Buffer Mode reg before change 
  uint16 IrqReverse;           // 005, Interrupt mode 
  DspParamCopyP2BType  CopyP2B_2;            // 006 
  uint16 SrcPointer2;          // 009, Copy of Buffer Mode reg before change 
  uint16 ModeCopy2;            // 010, Copy of Buffer Mode reg before change 
  DspParamBufferType   vBuff;                // 011 
  uint16 Buffer[256];          // 020,  
 
} DspParamBufferType1Type; 
 
 
 
typedef struct 
{ 
  DspParamCopyP2BType  CopyP2B;              // 000 
  uint16 SrcPointer;           // 003, Copy of Buffer Mode reg before change 
  uint16 ModeCopy;             // 004, Copy of Buffer Mode reg before change 
  uint16 IrqReverse;           // 005, Interrupt mode 
  DspParamCopyP2BType  CopyP2B_2;            // 006 
  uint16 SrcPointer2;          // 009, Copy of Buffer Mode reg before change 
  uint16 ModeCopy2;            // 010, Copy of Buffer Mode reg before change 
  DspParamBufferType   vBuff;                // 011 
  uint16 Buffer[50];           // 020,  
 
} DspParamBufferType2Type; 
 
 
 
typedef struct 
{ 
  DspParamBufferType   vBuff;                // 000 
  uint16 Buffer[32];           // 009,  
 
} DspParamDelayLineType1Type; 
 
 
 
typedef struct 
{ 
  DspParamPLevDetType  PLevDet;              // 000 
  DspParamAnAgcType    AnAgc;                // 004 
  DspParamSummType     Summ;                 // 012 
  DspParamSubType      Sub;                  // 017 
 
} DspParamAnAgcType1Type; 
 
 
 
typedef struct 
{ 
  DspParamPFiltType    PFilt;                // 000 
  DspParamToneDetType  ToneDet;              // 013 
  DspParamCopyP2BType  CopyP2B;              // 103 
  uint16 IntList0;             // 106, !!should be 1FCE 
  uint16 IntList1;             // 107, !!should be 1FCB 
  uint16 IntList2;             // 108, !!should be 1FD0 
  uint16 IntCopy0;             // 109,  
  uint16 IntCopy1;             // 110,  
  uint16 IntCopy2;             // 111,  
 
} DspParamToneDetType1Type; 
 
 
 
typedef struct 
{ 
  DspParamToneDetType  ToneDet;              // 000 
  DspParamCopyP2PType  CopyP2PInt;           // 090 
  uint16 IntList0;             // 093, !!should be 1FCE 
  uint16 IntList1;             // 094, !!should be 1FCB 
  uint16 IntList2;             // 095, !!should be 1FD0 
  uint16 IntCopy0;             // 096,  
  uint16 IntCopy1;             // 097,  
  uint16 IntCopy2;             // 098,  
  uint16 IntCopy0Dest;         // 099,  
  uint16 IntCopy1Dest;         // 100,  
  uint16 IntCopy2Dest;         // 101,  
 
} DspParamToneDetType2Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamPLevDetType  PLevDet;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamCopyB2BType  CopyB2B;              // 015 
 
} DspParamAgcType2Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevAgc;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamCopyB2BType  CopyB2B;              // 015 
  DspParamPLevDetType  PLevRx;               // 018 
  DspParamPLevDetType  PLevTx;               // 022 
  DspParamMuCtrlType   MuCtrl;               // 026 
  DspParamCopyP2P8xType CopyP2P8x;            // 058 
  DspParamAecType      Aec;                  // 077 
 
} DspParamAecType2Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  uint16 Silence;              // 003,  
 
} DspParamIoType; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevAgc;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamCopyB2BType  CopyB2B;              // 015 
  DspParamPLevDetType  PLevRx;               // 018 
  DspParamPLevDetType  PLevTx;               // 022 
  DspParamMuCtrlType   MuCtrl;               // 026 
  DspParamCopyP2P8xType CopyP2P8x;            // 058 
  DspParamSubType      SubAttx;              // 077 
  DspParamSubType      SubAtrx;              // 080 
  DspParamConstType    ConstUpperLimit;      // 083 
  DspParamCopyB2BType  CopyB2BATTX;          // 084 
  DspParamCopyB2BType  CopyB2BATRX;          // 087 
  DspParamAecType      Aec;                  // 090 
 
} DspParamAecType3Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevAgc;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamCopyB2BType  CopyB2B;              // 015 
  DspParamPLevDetType  PLevRx;               // 018 
  DspParamPLevDetType  PLevTx;               // 022 
  DspParamMuCtrlType   MuCtrl;               // 026 
  DspParamCopyP2P8xType CopyP2P8x;            // 058 
  DspParamSubType      SubAttx;              // 077 
  DspParamSubType      SubAtrx;              // 080 
  DspParamConstType    ConstUpperLimit;      // 083 
  DspParamCopyB2BType  CopyB2BATTX;          // 084 
  DspParamCopyB2BType  CopyB2BATRX;          // 087 
  DspParamAec256Type   Aec;                  // 090 
 
} DspParamAecType4Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevAgc;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamCopyB2BType  CopyB2B;              // 015 
  DspParamPLevDetType  PLevRx;               // 018 
  DspParamPLevDetType  PLevTx;               // 022 
  DspParamMuCtrlType   MuCtrl;               // 026 
  DspParamCopyP2P8xType CopyP2P8x;            // 058 
  DspParamAec256Type   Aec;                  // 077 
 
} DspParamAecType4MaximaType; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevAgc;              // 003 
  DspParamAgcType      Agc;                  // 007 
  DspParamHardLimitType3Type HardLimit;            // 015 
  DspParamCopyB2BType  CopyB2B;              // 036 
  DspParamPLevDetType  PLevTx;               // 039 
  DspParamPLevDetType  PLevRx;               // 043 
  DspParamMuCtrlType3Type Mu0Ctrl;              // 047 
  DspParamMuCtrlType3Type Mu2Ctrl;              // 058 
  DspParamCopyP2P4xType CopyP2P4x;            // 069 
  DspParamSubType      SubAttx;              // 080 
  DspParamSubType      SubAtrx;              // 083 
  DspParamConstType    ConstUpperLimit;      // 086 
  DspParamCopyB2BType  CopyB2BATTX;          // 087 
  DspParamCopyB2BType  CopyB2BATRX;          // 090 
  DspParamAecType      Aec;                  // 093 
 
} DspParamAecType5Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamPLevDetType  PLevDetRxA;           // 003 
  DspParamPLevDetType  PLevDetRxB;           // 007 
  DspParamAgcType      Agc;                  // 011 
  DspParamPLevDetType  PLevDetTx;            // 019 
  DspParamSubType      SubRx1;               // 023 
  DspParamSubType      SubRx2;               // 026 
  DspParamSubType      SubAgc;               // 029 
  DspParamSubType      SubTx;                // 032 
  DspParamSubType      SubPLevDetRxB;        // 035 
  DspParamCopyB2BType  CopyB2BBypass;        // 038 
  DspParamCopyB2BType  CopyB2B1;             // 041 
  DspParamCopyB2BType  CopyB2B2;             // 044 
  DspParamCopyB2BType  CopyB2B3;             // 047 
  DspParamCopyB2BType  CopyNLevLimit;        // 050 
  uint16 Silence;              // 053, Silence buffer 
  uint16 Silence1;             // 054, Silence buffer 
  DspParamConstType    PLevDetRxBThreshold;  // 055 
  DspParamConstType    RxThreshold;          // 056 
  DspParamConstType    AgcThreshold;         // 057 
  DspParamConstType    TxThreshold;          // 058 
  DspParamConstType    AGCrbetaOff;          // 059 
  DspParamConstType    AGCrbetaOn;           // 060 
 
} DspParamAgcType3Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamSubType      Sub;                  // 003 
  DspParamSummType     SummEnv;              // 006 
  DspParamSummType     SummInc;              // 011 
  DspParamSubType      SubDec;               // 016 
  DspParamCopyB2BType  CopyB2BZero;          // 019 
  DspParamCopyB2BType  CopyB2BBypass;        // 022 
  DspParamCopyB2BType  CopyB2BInc;           // 025 
  DspParamCopyB2BType  CopyB2BDec;           // 028 
  uint16 Silence;              // 031, Silence Buffer 
  DspParamConstType    PreEndTimer;          // 032 
  DspParamConstType    IncDecStep;           // 033 
 
} DspParamEnvelopeType; 
 
 
 
typedef struct 
{ 
  DspParamIncType      Inc;                  // 000 
  uint16 Dummy0;               // 002,  
  DspParamCasDetType   CasDet;               // 003 
 
} DspParamCasDetType1Type; 
 
 
 
typedef struct 
{ 
  uint16 ChszErrCntInit;       // 000, allowed number of CHSZ/MARK bit errors 
  uint16 Const_7fff;           // 001,  
  DspParamEdgeDetType  Mark_EdgeDet;         // 002 
  DspParamEdgeDetType  Chsz_EdgeDet;         // 007 
  DspParamDecType      Mark_Dec;             // 012 
  DspParamSubType      Mark_Sub;             // 014 
  DspParamDecType      Chsz_Dec;             // 017 
  DspParamSubType      Chsz_Sub;             // 019 
  DspParamCopyP2P2xType MarkChszReset_CopyP2P;  // 022 
  DspParamCopyB2BType  MarkResetFlag_CopyB2B;  // 029 
  DspParamCopyP2P2xType MarkReset_CopyP2P;    // 032 
  DspParamCopyB2BType  ChszResetFlag_CopyB2B;  // 039 
  DspParamCopyP2P2xType ChszReset_CopyP2P;    // 042 
  DspParamCopyB2BType  FixThresh_CopyB2B;    // 049 
  DspParamFskDecodType FskDecod;             // 052 
 
} DspParamFskDecodType1Type; 
 
 
 
typedef struct 
{ 
  uint16 ChszErrCntInit;       // 000, allowed number of CHSZ/MARK bit errors 
  uint16 Const_7fff;           // 001,  
  DspParamEdgeDetType  Mark_EdgeDet;         // 002 
  DspParamEdgeDetType  Chsz_EdgeDet;         // 007 
  DspParamDecType      Mark_Dec;             // 012 
  DspParamSubType      Mark_Sub;             // 014 
  DspParamDecType      Chsz_Dec;             // 017 
  DspParamSubType      Chsz_Sub;             // 019 
  DspParamCopyP2P2xType MarkChszReset_CopyP2P;  // 022 
  DspParamCopyB2BType  MarkResetFlag_CopyB2B;  // 029 
  DspParamCopyP2P2xType MarkReset_CopyP2P;    // 032 
  DspParamCopyB2BType  ChszResetFlag_CopyB2B;  // 039 
  DspParamCopyP2P2xType ChszReset_CopyP2P;    // 042 
  DspParamCopyB2BType  FixThresh_CopyB2B;    // 049 
  DspParamFskDecodType FskDecod;             // 052 
  uint16 IntCopy;              // 145,  
  DspParamCopyB2BType  CopyB2BInt;           // 146 
 
} DspParamFskDecodType2Type; 
 
 
 
typedef struct 
{ 
  uint16 Const_7fff;           // 000,  
  DspParamCopyB2BType  FixThresh_CopyB2B;    // 001 
  DspParamFskDecodV2Type FskDecod;             // 004 
  uint16 IntCopy;              // 100,  
  DspParamCopyB2BType  CopyB2BInt;           // 101 
 
} DspParamFskDecodV2Type1Type; 
 
 
 
typedef struct 
{ 
  DspParamFskGenType   FskGen;               // 000 
  uint16 TxBuffer[1];          // 020,  
  uint16 IntCopy;              // 021,  
  DspParamCopyB2BType  CopyB2BInt;           // 022 
 
} DspParamFskGenType1Type; 
 
 
 
typedef struct 
{ 
  DspParamToneGenType  ToneGen;              // 000 
  DspParamIncType      StateVar1;            // 029 
} DspParamToneGenType1Type; 
 
 
 
typedef struct 
{ 
  DspParamToneGenType  ToneGenA;             // 000 
  DspParamToneGenType  ToneGenB;             // 029 
  DspParamSummType     SumToneGen;           // 058 
  DspParamIncType      StateVar1;            // 063 
 
} DspParamToneGenType2Type; 
 
 
 
typedef struct 
{ 
  DspParamLin2LawType  Lin2Law;              // 000 
  DspParamLaw2LinType  Law2Lin;              // 003 
 
} DspParamLinLawType; 
 
 
 
typedef struct 
{ 
  uint16 Delay;                // 000, Delay Value 
  DspParamLin2LawType  Lin2Law;              // 001 
  DspParamCopyB2BType  CopyDelayInit;        // 004 
  DspParamDecType      DelayDec;             // 007 
 
} DspParamDelayType; 
 
 
 
typedef struct 
{ 
  DspParamCopyP2PType  CopyP2P_RegIn;      // 000 
  DspParamCopyP2PType  CopyP2P_RegOut;     // 003 
  uint16 RegOutSrcPtr[DSP_N_HW_REGS];      // 006,  
  uint16 RegInDstPtr[DSP_N_HW_REGS];       // 014,  
  uint16 RegOutDstPtr1;                    // 022,  
  uint16 RegOutDstPtr2;                    // 023,  
  uint16 RegOutDstPtr3;                    // 024,  
  uint16 RegOutDstPtr4;                    // 025,  
  uint16 RegOutDstPtr5;                    // 026,  
  uint16 RegOutDstPtr6;                    // 027,  
  uint16 RegOutDstPtr7;                    // 028,  
  uint16 RegOutDstPtr8;                    // 029,  
  uint16 RegIn[DSP_N_HW_REGS];             // 030, DSP-register switch-points 
  uint16 RegOut[DSP_N_HW_REGS];            // 038, DSP-register output 
 
} DspHwRegCtrlType2Type; 
 
 
typedef struct 
{ 
  DspParamCopyP2PType  CopyP2P_RegIn;        // 000 
  DspParamCopyP2PType  CopyP2P_RegOut;       // 003 
  uint16 RegOutSrcPtr[5];      // 006,  
  uint16 RegInDstPtr[5];       // 011,  
  uint16 RegOutDstPtr1;        // 016,  
  uint16 RegOutDstPtr2;        // 017,  
  uint16 RegOutDstPtr3;        // 018,  
  uint16 RegOutDstPtr4;        // 019,  
  uint16 RegOutDstPtr5;        // 020,  
  uint16 RegIn[5];             // 021, DSP-register switch-points 
  uint16 RegOut[5];            // 026, DSP-register output 
 
} DspHwRegCtrlType3Type; 
 
 
 
typedef struct 
{ 
  DspParamCopyP2PType  CopyP2P_Reg;          // 000 
  uint16 RegSrcPtr[10];        // 003,  
  uint16 RegDstPtr[10];        // 013, REL_OFFS(CopyP2P_Reg,RegOut[0]) 
  uint16 RegOut[5];            // 023, DSP-register output 
 
} DspHwRegCtrlType4Type; 
 
 
 
typedef struct 
{ 
  DspParamCopyP2PType  CopyP2P_RegIn;        // 000 
  DspParamCopyP2PType  CopyP2P_RegOut;       // 003 
  uint16 RegOutSrcPtr[10];     // 006,  
  uint16 RegInDstPtr[10];      // 016,  
  uint16 RegOutDstPtr1;        // 026,  
  uint16 RegOutDstPtr2;        // 027,  
  uint16 RegOutDstPtr3;        // 028,  
  uint16 RegOutDstPtr4;        // 029,  
  uint16 RegOutDstPtr5;        // 030,  
  uint16 RegOutDstPtr6;        // 031,  
  uint16 RegOutDstPtr7;        // 032,  
  uint16 RegOutDstPtr8;        // 033,  
  uint16 RegOutDstPtr9;        // 034,  
  uint16 RegOutDstPtr10;       // 035,  
  uint16 RegIn[10];            // 036, DSP-register switch-points 
  uint16 RegOut[10];           // 046, DSP-register output 
 
} DspHwRegCtrlType5Type; 
 
 
 
typedef struct 
{ 
  uint16 Pecrxin;              // 000, not used, input Power level input from line (after canceller) 
  uint16 Pectxin;              // 001, not used,  input Power level input from speech to line 
  uint16 Ecrxin;               // 002, not used,  input Pointer to Speech input from line 
  uint16 Ectxin;               // 003, input Pointer to Speech input to line 
  uint16 ECgains;              // 004, Gain of replicated echo (bit 13-15) and output gain (bit10-12) 
  uint16 ECnrtaps;             // 005, number of taps of the filter (1 < ECnrtaps <= 25) 
  uint16 ecatt;                // 006, Attenuation factor for input ecrxin 
  uint16 ECc1;                 // 007, transmit level offset 
  uint16 ECcilocation;         // 008, start location of the filter coefficients (size = EC_nr_taps) 
  uint16 ECratio0;             // 009, decide ECmu0 or freeze: Prcv*Ratio0>Ptrx+ECc1 
  uint16 ECratio2;             // 010, decide ECmu0 or ECmu1/2/3: (Ptrx+ECc1)* 2*Ratio2 > Prcv 
  uint16 EClvl1;               // 011, threshold level to select ECmu0 or ECmu1 
  uint16 EClvl2;               // 012, threshold level to select ECmu1 or ECmu2 
  uint16 EClvl3;               // 013, threshold level to select ECmu2 or ECmu3 
  uint16 ECtrilocation;        // 014, start location of the circular delay line of the filter (size = EC_nr_taps) 
  uint16 ECmu0;                // 015, m in double speech mode 
  uint16 ECmu1;                // 016, m if Ptrx < EClvl2 
  uint16 ECmu2;                // 017, m if Ptrx < EClvl3 
  uint16 ECmu3;                // 018, 0, m if Ptrx > EClvl2 
  uint16 ECerr;                // 019, error feedback signal 
  uint16 ECtristart;           // 020, start pointer in the circular delay line of the filter (Between 0 and EC_NR_TAPS-1) 
  uint16 Ecrxout;              // 021, output of echo canceller 
  uint16 Coeff1;               // 022, FIR coeff 1  use model-file! 
  uint16 Coeff2;               // 023, FIR coeff 2 
  uint16 Coeff3;               // 024, FIR coeff 3 
  uint16 Coeff4;               // 025, FIR coeff 4 
  uint16 Coeff5;               // 026, FIR coeff 5 
  uint16 Coeff6;               // 027, FIR coeff 6 
  uint16 Coeff7;               // 028, FIR coeff 7 
  uint16 Coeff8;               // 029, FIR coeff 8 
  uint16 Coeff9;               // 030, FIR coeff 9 
  uint16 Coeff10;              // 031, FIR coeff 10 
  uint16 Coeff11;              // 032, FIR coeff 11 
  uint16 Coeff12;              // 033, FIR coeff 12 
  uint16 Coeff13;              // 034, FIR coeff 13 
  uint16 Coeff14;              // 035, FIR coeff 14 
  uint16 Coeff15;              // 036, FIR coeff 15 
  uint16 Coeff16;              // 037, FIR coeff 16 
  uint16 Coeff17;              // 038, FIR coeff 17 
  uint16 Coeff18;              // 039, FIR coeff 18 
  uint16 Coeff19;              // 040, FIR coeff 19 
  uint16 Coeff20;              // 041, FIR coeff 20 
  uint16 Coeff21;              // 042, FIR coeff 21 
  uint16 Coeff22;              // 043, FIR coeff 22 
  uint16 Coeff23;              // 044, FIR coeff 23 
  uint16 Coeff24;              // 045, FIR coeff 24 
  uint16 Coeff25;              // 046, FIR coeff 25 
  uint16 FirTaps[25];          // 047, Filter Taps 
 
} DspParamLecFirFilt25Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 Coeff1;               // 006, FIR coeff 1 
  uint16 Coeff2;               // 007, FIR coeff 2 
  uint16 FirTaps[2];           // 008, Filter Taps 
 
} DspParamPFirFilt2Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 Coeff1;               // 006, FIR coeff 1 
  uint16 Coeff2;               // 007, FIR coeff 2 
  uint16 Coeff3;               // 008, FIR coeff 3 
  uint16 Coeff4;               // 009, FIR coeff 4 
  uint16 Coeff5;               // 010, FIR coeff 5 
  uint16 Coeff6;               // 011, FIR coeff 6 
  uint16 Coeff7;               // 012, FIR coeff 7 
  uint16 Coeff8;               // 013, FIR coeff 8 
  uint16 Coeff9;               // 014, FIR coeff 9 
  uint16 Coeff10;              // 015, FIR coeff 10 
  uint16 Coeff11;              // 016, FIR coeff 11 
  uint16 Coeff12;              // 017, FIR coeff 12 
  uint16 Coeff13;              // 018, FIR coeff 13 
  uint16 Coeff14;              // 019, FIR coeff 14 
  uint16 Coeff15;              // 020, FIR coeff 15 
  uint16 Coeff16;              // 021, FIR coeff 16 
  uint16 Coeff17;              // 022, FIR coeff 17 
  uint16 Coeff18;              // 023, FIR coeff 18 
  uint16 Coeff19;              // 024, FIR coeff 19 
  uint16 Coeff20;              // 025, FIR coeff 20 
  uint16 Coeff21;              // 026, FIR coeff 21 
  uint16 Coeff22;              // 027, FIR coeff 22 
  uint16 Coeff23;              // 028, FIR coeff 23 
  uint16 Coeff24;              // 029, FIR coeff 24 
  uint16 Coeff25;              // 030, FIR coeff 25 
  uint16 Coeff26;              // 031, FIR coeff 26 
  uint16 FirTaps[26];          // 032, Filter Taps 
 
} DspParamPFirFilt26Type; 
 
 
 
typedef struct 
{ 
  uint16 OnTime;               // 000, OnTime 
  uint16 OffTime;              // 001, Offtime 
  uint16 Duration;             // 002, Duration of tone/debug 
  uint16 NegUnit;              // 003, Duration of tone 
  uint16 PosUnit;              // 004, Duration of tone 
  uint16 Output;               // 005, Output val / State 
  DspParamDecType      PwmDec;               // 006 
  DspParamCopyB2BType  CopyB2BOnTime;        // 008 
  DspParamCopyB2BType  CopyB2BOffTime;       // 011 
  DspParamCopyB2BType  CopyB2BPosUnit;       // 014 
  DspParamCopyB2BType  CopyB2BNegUnit;       // 017 
  DspParamDecType      PwmDurationDec;       // 020 
 
} DspParamPwmGenType; 
 
 
 
typedef struct 
{ 
  uint16 Pecrxin;              // 000, not used, input Power level input from line (after canceller) 
  uint16 Pectxin;              // 001, not used,  input Power level input from speech to line 
  uint16 Ecrxin;               // 002, not used,  input Pointer to Speech input from line 
  uint16 Ectxin;               // 003, input Pointer to Speech input to line 
  uint16 ECgains;              // 004, Gain of replicated echo (bit 13-15) and output gain (bit10-12) 
  uint16 ECnrtaps;             // 005, number of taps of the filter (1 < ECnrtaps <= 64) 
  uint16 ecatt;                // 006, Attenuation factor for input ecrxin 
  uint16 ECc1;                 // 007, transmit level offset 
  uint16 ECcilocation;         // 008, start location of the filter coefficients (size = EC_nr_taps) 
  uint16 ECratio0;             // 009, decide ECmu0 or freeze: Prcv*Ratio0>Ptrx+ECc1 
  uint16 ECratio2;             // 010, decide ECmu0 or ECmu1/2/3: (Ptrx+ECc1)* 2*Ratio2 > Prcv 
  uint16 EClvl1;               // 011, threshold level to select ECmu0 or ECmu1 
  uint16 EClvl2;               // 012, threshold level to select ECmu1 or ECmu2 
  uint16 EClvl3;               // 013, threshold level to select ECmu2 or ECmu3 
  uint16 ECtrilocation;        // 014, start location of the circular delay line of the filter (size = EC_nr_taps) 
  uint16 ECmu0;                // 015, m in double speech mode 
  uint16 ECmu1;                // 016, m if Ptrx < EClvl2 
  uint16 ECmu2;                // 017, m if Ptrx < EClvl3 
  uint16 ECmu3;                // 018, 0, m if Ptrx > EClvl2 
  uint16 ECerr;                // 019, error feedback signal 
  uint16 ECtristart;           // 020, start pointer in the circular delay line of the filter (Between 0 and EC_NR_TAPS-1) 
  uint16 Ecrxout;              // 021, output of echo canceller 
  uint16 Coeff1;               // 022, FIR coeff 1 
  uint16 Coeff2;               // 023, FIR coeff 2 
  uint16 Coeff3;               // 024, FIR coeff 3 
  uint16 Coeff4;               // 025, FIR coeff 4 
  uint16 Coeff5;               // 026, FIR coeff 5 
  uint16 Coeff6;               // 027, FIR coeff 6 
  uint16 Coeff7;               // 028, FIR coeff 7 
  uint16 Coeff8;               // 029, FIR coeff 8 
  uint16 Coeff9;               // 030, FIR coeff 9 
  uint16 Coeff10;              // 031, FIR coeff 10 
  uint16 Coeff11;              // 032, FIR coeff 11 
  uint16 Coeff12;              // 033, FIR coeff 12 
  uint16 Coeff13;              // 034, FIR coeff 13 
  uint16 Coeff14;              // 035, FIR coeff 14 
  uint16 Coeff15;              // 036, FIR coeff 15 
  uint16 Coeff16;              // 037, FIR coeff 16 
  uint16 Coeff17;              // 038, FIR coeff 17 
  uint16 Coeff18;              // 039, FIR coeff 18 
  uint16 Coeff19;              // 040, FIR coeff 19 
  uint16 Coeff20;              // 041, FIR coeff 20 
  uint16 Coeff21;              // 042, FIR coeff 21 
  uint16 Coeff22;              // 043, FIR coeff 22 
  uint16 Coeff23;              // 044, FIR coeff 23 
  uint16 Coeff24;              // 045, FIR coeff 24 
  uint16 Coeff25;              // 046, FIR coeff 25 
  uint16 Coeff26;              // 047, FIR coeff 26 
  uint16 Coeff27;              // 048, FIR coeff 27 
  uint16 Coeff28;              // 049, FIR coeff 28 
  uint16 Coeff29;              // 050, FIR coeff 29 
  uint16 Coeff30;              // 051, FIR coeff 30 
  uint16 Coeff31;              // 052, FIR coeff 31 
  uint16 Coeff32;              // 053, FIR coeff 32 
  uint16 Coeff33;              // 054, FIR coeff 33 
  uint16 Coeff34;              // 055, FIR coeff 34 
  uint16 Coeff35;              // 056, FIR coeff 35 
  uint16 Coeff36;              // 057, FIR coeff 36 
  uint16 Coeff37;              // 058, FIR coeff 37 
  uint16 Coeff38;              // 059, FIR coeff 38 
  uint16 Coeff39;              // 060, FIR coeff 39 
  uint16 Coeff40;              // 061, FIR coeff 40 
  uint16 Coeff41;              // 062, FIR coeff 41 
  uint16 Coeff42;              // 063, FIR coeff 42 
  uint16 Coeff43;              // 064, FIR coeff 43 
  uint16 Coeff44;              // 065, FIR coeff 44 
  uint16 Coeff45;              // 066, FIR coeff 45 
  uint16 Coeff46;              // 067, FIR coeff 46 
  uint16 Coeff47;              // 068, FIR coeff 47 
  uint16 Coeff48;              // 069, FIR coeff 48 
  uint16 Coeff49;              // 070, FIR coeff 49 
  uint16 Coeff50;              // 071, FIR coeff 50 
  uint16 Coeff51;              // 072, FIR coeff 51 
  uint16 Coeff52;              // 073, FIR coeff 52 
  uint16 Coeff53;              // 074, FIR coeff 53 
  uint16 Coeff54;              // 075, FIR coeff 54 
  uint16 Coeff55;              // 076, FIR coeff 55 
  uint16 Coeff56;              // 077, FIR coeff 56 
  uint16 Coeff57;              // 078, FIR coeff 57 
  uint16 Coeff58;              // 079, FIR coeff 58 
  uint16 Coeff59;              // 080, FIR coeff 59 
  uint16 Coeff60;              // 081, FIR coeff 60 
  uint16 Coeff61;              // 082, FIR coeff 61 
  uint16 Coeff62;              // 083, FIR coeff 62 
  uint16 Coeff63;              // 084, FIR coeff 63 
  uint16 Coeff64;              // 085, FIR coeff 64 
  uint16 FirTaps[64];          // 086, Filter Taps 
 
} DspParamLecFirFilt64Type; 
 
 
 
typedef struct 
{ 
  DspParamLecType      Lec;                  // 000 
  DspParamSummType1Type SummTx;               // 022 
  DspParamNLevDetType  NLevDetTx;            // 028 
  DspParamPLevDetType  PLevDetTx;            // 035 
  DspParamPLevDetType  PLevDetRx;            // 039 
  DspParamSuppType     Supp;                 // 043 
  uint16 ECcibfr[128];         // 060, EC filter coefficients 
  uint16 ECtribfr[128];        // 188, EC tap-buffer (delay-line) 
 
} DspParamLecType2Type; 
 
 
 
typedef struct 
{ 
  uint16 Pecrxin;              // 000, not used, input Power level input from line (after canceller) 
  uint16 Pectxin;              // 001, not used,  input Power level input from speech to line 
  uint16 Ecrxin;               // 002, not used,  input Pointer to Speech input from line 
  uint16 Ectxin;               // 003, input Pointer to Speech input to line 
  uint16 ECgains;              // 004, Gain of replicated echo (bit 13-15) and output gain (bit10-12) 
  uint16 ECnrtaps;             // 005, number of taps of the filter (1 < ECnrtaps <= 44) 
  uint16 ecatt;                // 006, Attenuation factor for input ecrxin 
  uint16 ECc1;                 // 007, transmit level offset 
  uint16 ECcilocation;         // 008, start location of the filter coefficients (size = EC_nr_taps) 
  uint16 ECratio0;             // 009, decide ECmu0 or freeze: Prcv*Ratio0>Ptrx+ECc1 
  uint16 ECratio2;             // 010, decide ECmu0 or ECmu1/2/3: (Ptrx+ECc1)* 2*Ratio2 > Prcv 
  uint16 EClvl1;               // 011, threshold level to select ECmu0 or ECmu1 
  uint16 EClvl2;               // 012, threshold level to select ECmu1 or ECmu2 
  uint16 EClvl3;               // 013, threshold level to select ECmu2 or ECmu3 
  uint16 ECtrilocation;        // 014, start location of the circular delay line of the filter (size = EC_nr_taps) 
  uint16 ECmu0;                // 015, m in double speech mode 
  uint16 ECmu1;                // 016, m if Ptrx < EClvl2 
  uint16 ECmu2;                // 017, m if Ptrx < EClvl3 
  uint16 ECmu3;                // 018, 0, m if Ptrx > EClvl2 
  uint16 ECerr;                // 019, error feedback signal 
  uint16 ECtristart;           // 020, start pointer in the circular delay line of the filter (Between 0 and EC_NR_TAPS-1) 
  uint16 Ecrxout;              // 021, output of echo canceller 
  uint16 Coeff1;               // 022, FIR coeff 1 
  uint16 Coeff2;               // 023, FIR coeff 2 
  uint16 Coeff3;               // 024, FIR coeff 3 
  uint16 Coeff4;               // 025, FIR coeff 4 
  uint16 Coeff5;               // 026, FIR coeff 5 
  uint16 Coeff6;               // 027, FIR coeff 6 
  uint16 Coeff7;               // 028, FIR coeff 7 
  uint16 Coeff8;               // 029, FIR coeff 8 
  uint16 Coeff9;               // 030, FIR coeff 9 
  uint16 Coeff10;              // 031, FIR coeff 10 
  uint16 Coeff11;              // 032, FIR coeff 11 
  uint16 Coeff12;              // 033, FIR coeff 12 
  uint16 Coeff13;              // 034, FIR coeff 13 
  uint16 Coeff14;              // 035, FIR coeff 14 
  uint16 Coeff15;              // 036, FIR coeff 15 
  uint16 Coeff16;              // 037, FIR coeff 16 
  uint16 Coeff17;              // 038, FIR coeff 17 
  uint16 Coeff18;              // 039, FIR coeff 18 
  uint16 Coeff19;              // 040, FIR coeff 19 
  uint16 Coeff20;              // 041, FIR coeff 20 
  uint16 Coeff21;              // 042, FIR coeff 21 
  uint16 Coeff22;              // 043, FIR coeff 22 
  uint16 Coeff23;              // 044, FIR coeff 23 
  uint16 Coeff24;              // 045, FIR coeff 24 
  uint16 Coeff25;              // 046, FIR coeff 25 
  uint16 Coeff26;              // 047, FIR coeff 26 
  uint16 Coeff27;              // 048, FIR coeff 27 
  uint16 Coeff28;              // 049, FIR coeff 28 
  uint16 Coeff29;              // 050, FIR coeff 29 
  uint16 Coeff30;              // 051, FIR coeff 30 
  uint16 Coeff31;              // 052, FIR coeff 31 
  uint16 Coeff32;              // 053, FIR coeff 32 
  uint16 Coeff33;              // 054, FIR coeff 33 
  uint16 Coeff34;              // 055, FIR coeff 34 
  uint16 Coeff35;              // 056, FIR coeff 35 
  uint16 Coeff36;              // 057, FIR coeff 36 
  uint16 Coeff37;              // 058, FIR coeff 37 
  uint16 Coeff38;              // 059, FIR coeff 38 
  uint16 Coeff39;              // 060, FIR coeff 39 
  uint16 Coeff40;              // 061, FIR coeff 40 
  uint16 Coeff41;              // 062, FIR coeff 41 
  uint16 Coeff42;              // 063, FIR coeff 42 
  uint16 Coeff43;              // 064, FIR coeff 43 
  uint16 Coeff44;              // 065, FIR coeff 44 
  uint16 FirTaps[44];          // 066, Filter Taps 
 
} DspParamLecFirFilt44Type; 
 
 
 
typedef struct 
{ 
  uint16 Bypass;               // 000, 8000H = Bypass 
  uint16 Const_0000;           // 001,  
  DspParamOrType       Or;                   // 002 
  DspParamIncType      IncDec_State;         // 005 
  DspParamLecFirFilt44Type LecFirFilt;           // 007 
  DspParamCopyP2P2xType CopyP2P_Bypass;       // 117 
 
} DspParamDownSampler2xType; 
 
 
 
typedef struct 
{ 
  DspParamShiftType    Shift;                // 000 
  uint16 ShiftValue;           // 003, 0x0000 
 
} DspParamShiftType1Type; 
 
 
 
typedef struct 
{ 
  DspParamDtmfDetType  DtmfDet;              // 000 
  uint16 Const_4000;           // 081, Fixed to 4000h, if <0 the workaround is disabled! 
  DspParamOrType       Or;                   // 082 
  DspParamCopyB2BType  CopyB2B;              // 085 
 
} DspParamDtmfDetType2Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 Coeff1;               // 006, FIR coeff 1 
  uint16 Coeff2;               // 007, FIR coeff 2 
  uint16 Coeff3;               // 008, FIR coeff 3 
  uint16 Coeff4;               // 009, FIR coeff 4 
  uint16 Coeff5;               // 010, FIR coeff 5 
  uint16 Coeff6;               // 011, FIR coeff 6 
  uint16 Coeff7;               // 012, FIR coeff 7 
  uint16 Coeff8;               // 013, FIR coeff 8 
  uint16 Coeff9;               // 014, FIR coeff 9 
  uint16 Coeff10;              // 015, FIR coeff 10 
  uint16 Coeff11;              // 016, FIR coeff 11 
  uint16 Coeff12;              // 017, FIR coeff 12 
  uint16 Coeff13;              // 018, FIR coeff 13 
  uint16 Coeff14;              // 019, FIR coeff 14 
  uint16 Coeff15;              // 020, FIR coeff 15 
  uint16 Coeff16;              // 021, FIR coeff 16 
  uint16 Coeff17;              // 022, FIR coeff 17 
  uint16 Coeff18;              // 023, FIR coeff 18 
  uint16 Coeff19;              // 024, FIR coeff 19 
  uint16 Coeff20;              // 025, FIR coeff 20 
  uint16 Coeff21;              // 026, FIR coeff 21 
  uint16 Coeff22;              // 027, FIR coeff 22 
  uint16 Coeff23;              // 028, FIR coeff 23 
  uint16 Coeff24;              // 029, FIR coeff 24 
  uint16 Coeff25;              // 030, FIR coeff 25 
  uint16 Coeff26;              // 031, FIR coeff 26 
  uint16 Coeff27;              // 032, FIR coeff 27 
  uint16 Coeff28;              // 033, FIR coeff 28 
  uint16 FirTaps[28];          // 034, Filter Taps 
 
} DspParamPFirFilt28Type; 
 
 
 
typedef struct 
{ 
  uint16 Const_Mode;           // 000, Buffer mode, 0002h=playback 
  uint16 ModeCopy;             // 001, Copy of Buffer Mode reg before change 
  uint16 IrqReverse;           // 002, Interrupt mode (playback 8000h=IRQ when running empty, record 0001=IRQ when running full) 
  DspParamCopyB2BType  SaveMode_CopyB2B;     // 003 
  DspParamCopyB2BType  SetMode_CopyB2B;      // 006 
  DspParamBufferType   vBuff;                // 009 
 
} DspParamPlayBufferType3Type; 
 
 
 
typedef struct 
{ 
  uint16 Const_Mode;           // 000, Buffer mode, 0001h=record , 0003=delay line 
  uint16 BufferOffs;           // 001, set to -REL_OFFS(CopyP2P,Buffer) 
  uint16 ModeCopy;             // 002, Copy of Buffer Mode reg before change 
  uint16 IrqReverse;           // 003, Interrupt mode, 0001=IRQ when running full 
  DspParamOrType       Input_Or;             // 004 
  DspParamCopyP2PType  WrBuf_CopyP2P;        // 007 
  uint16 SrcPtr1;              // 010, input signal is src1 
  DspParamSubType      Offset_Sub;           // 011 
  DspParamCopyB2BType  SaveMode_CopyB2B;     // 014 
  DspParamCopyB2BType  SetMode_CopyB2B;      // 017 
  DspParamBufferType   vBuff;                // 020 
 
} DspParamRecBufferType3Type; 
 
 
 
typedef struct 
{ 
  DspParamSubType      Offset_Sub;           // 000 
  DspParamCopyP2P1xType WrBuf_CopyP2P;        // 003 
  DspParamBufferType   vBuff;                // 008 
  uint16 Buffer[1];            // 017, Buffer of size 1, must be last field!!! 
 
} DspParamDelayLineType2Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 Coeff1;               // 006, FIR coeff 1 
  uint16 Coeff2;               // 007, FIR coeff 2 
  uint16 Coeff3;               // 008, FIR coeff 3 
  uint16 Coeff4;               // 009, FIR coeff 4 
  uint16 Coeff5;               // 010, FIR coeff 5 
  uint16 Coeff6;               // 011, FIR coeff 6 
  uint16 Coeff7;               // 012, FIR coeff 7 
  uint16 Coeff8;               // 013, FIR coeff 8 
  uint16 Coeff9;               // 014, FIR coeff 9 
  uint16 Coeff10;              // 015, FIR coeff 10 
  uint16 Coeff11;              // 016, FIR coeff 11 
  uint16 Coeff12;              // 017, FIR coeff 12 
  uint16 Coeff13;              // 018, FIR coeff 13 
  uint16 Coeff14;              // 019, FIR coeff 14 
  uint16 Coeff15;              // 020, FIR coeff 15 
  uint16 Coeff16;              // 021, FIR coeff 15 
  uint16 FirTaps[16];          // 022, Filter Taps 
 
} DspParamPFirFilt16Type; 
 
 
 
typedef struct 
{ 
  DspParamPLevDetType  PLevDet;              // 000 
  DspParamAnAgcType    AnAgc;                // 004 
 
} DspParamAnAgcType2Type; 
 
 
 
typedef struct 
{ 
  uint16 In;                   // 000,  
  uint16 DelayLinePtr;         // 001,  
  uint16 CoefsPtr;             // 002,  
  uint16 Output;               // 003,  
  uint16 ntaps;                // 004,  
  uint16 offset;               // 005,  
  uint16 Coeff1;               // 006, FIR coeff 1 
  uint16 Coeff2;               // 007, FIR coeff 2 
  uint16 Coeff3;               // 008, FIR coeff 3 
  uint16 Coeff4;               // 009, FIR coeff 4 
  uint16 Coeff5;               // 010, FIR coeff 5 
  uint16 Coeff6;               // 011, FIR coeff 6 
  uint16 Coeff7;               // 012, FIR coeff 7 
  uint16 Coeff8;               // 013, FIR coeff 8 
  uint16 Coeff9;               // 014, FIR coeff 9 
  uint16 Coeff10;              // 015, FIR coeff 10 
  uint16 Coeff11;              // 016, FIR coeff 11 
  uint16 Coeff12;              // 017, FIR coeff 12 
  uint16 Coeff13;              // 018, FIR coeff 13 
  uint16 Coeff14;              // 019, FIR coeff 14 
  uint16 Coeff15;              // 020, FIR coeff 15 
  uint16 Coeff16;              // 021, FIR coeff 16 
  uint16 Coeff17;              // 022, FIR coeff 17 
  uint16 Coeff18;              // 023, FIR coeff 18 
  uint16 Coeff19;              // 024, FIR coeff 19 
  uint16 Coeff20;              // 025, FIR coeff 20 
  uint16 Coeff21;              // 026, FIR coeff 21 
  uint16 Coeff22;              // 027, FIR coeff 22 
  uint16 Coeff23;              // 028, FIR coeff 23 
  uint16 Coeff24;              // 029, FIR coeff 24 
  uint16 Coeff25;              // 030, FIR coeff 25 
  uint16 Coeff26;              // 031, FIR coeff 26 
  uint16 Coeff27;              // 032, FIR coeff 27 
  uint16 Coeff28;              // 033, FIR coeff 28 
  uint16 Coeff29;              // 034, FIR coeff 29 
  uint16 Coeff30;              // 035, FIR coeff 30 
  uint16 Coeff31;              // 036, FIR coeff 31 
  uint16 Coeff32;              // 037, FIR coeff 32 
  uint16 Coeff33;              // 038, FIR coeff 33 
  uint16 Coeff34;              // 039, FIR coeff 34 
  uint16 Coeff35;              // 040, FIR coeff 35 
  uint16 Coeff36;              // 041, FIR coeff 36 
  uint16 Coeff37;              // 042, FIR coeff 37 
  uint16 Coeff38;              // 043, FIR coeff 38 
  uint16 Coeff39;              // 044, FIR coeff 39 
  uint16 Coeff40;              // 045, FIR coeff 40 
  uint16 Coeff41;              // 046, FIR coeff 41 
  uint16 Coeff42;              // 047, FIR coeff 42 
  uint16 FirTaps[42];          // 048, Filter Taps 
 
} DspParamPFirFilt42Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamNC100HzType  RFI;                  // 003 
  DspParamCopyB2BType  CopyB2B;              // 033 
 
} DspParamNC100HzType1Type; 
 
 
 
typedef struct 
{ 
  DspParamPFiltType    PFilt1;               // 000 
  DspParamPFiltType    PFilt2;               // 013 
 
} DspParamPfilt2xType; 
 
 
 
typedef struct 
{ 
  DspParamPFiltType    PFilt1;               // 000 
  DspParamPFiltType    PFilt2;               // 013 
  DspParamPFiltType    PFilt3;               // 026 
 
} DspParamPfilt3xType; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamOrType       OrTx;                 // 003 
  DspParamNLevDetType  NLevDetRx;            // 006 
  DspParamPLevDetType  PLevDetRx;            // 013 
  DspParamPLevDetType  PLevDetTx;            // 017 
  DspParamSuppType     Supp;                 // 021 
 
} DspParamSuppType1Type; 
 
 
 
typedef struct 
{ 
  DspParamPLevDetType  PLevDet;              // 000 
  DspParamAnAgcType    AnAgc;                // 004 
  uint16 Const_0000;           // 012, must be zero 
  DspParamSummType     Summ;                 // 013 
  DspParamNShiftLeftType NShiftLeft;           // 018 
 
} DspParamAnAgcType3Type; 
 
 
 
typedef struct 
{ 
  DspParamLecType      Lec;                  // 000 
  DspParamSummType1Type SummTx;               // 022 
  DspParamPLevDetType  PLevDetTx;            // 028 
  DspParamPLevDetType  PLevDetRx;            // 032 
  uint16 ECcibfr[128];         // 036, EC filter coefficients 
  uint16 ECtribfr[128];        // 164, EC tap-buffer (delay-line) 
 
} DspParamEcType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or1;                  // 000 
 
} DspParamIo1xType; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or1;                  // 000 
  DspParamOrType       Or2;                  // 003 
 
} DspParamIo2xType; 
 
 
 
typedef struct 
{ 
  DspParamPFiltType    PFilt1;               // 000 
  DspParamPFiltType    PFilt2;               // 013 
  DspParamCasDetType   CasDet;               // 026 
 
} DspParamCasDetType2Type; 
 
 
 
typedef struct 
{ 
  DspParamIncType      Dummy_Inc;            // 000 
  DspParamPFiltType    PFilt1;               // 002 
  DspParamPFiltType    PFilt2;               // 015 
  DspParamCasDetType   CasDet;               // 028 
 
} DspParamCasDetType3Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Or;                   // 000 
  DspParamPLevDetType  PLevDetRxA;           // 003 
  DspParamNLevDetType  PnLevDetRx;           // 007 
  DspParamAgcType      Agc;                  // 014 
  DspParamPLevDetType  PLevDetTx;            // 022 
  DspParamSubType      SubRx1;               // 026 
  DspParamSubType      SubRx2;               // 029 
  DspParamSubType      SubAgc;               // 032 
  DspParamSubType      SubTx;                // 035 
  DspParamCopyB2BType  CopyB2BBypass;        // 038 
  DspParamCopyB2BType  CopyB2B1;             // 041 
  DspParamCopyB2BType  CopyB2B2;             // 044 
  DspParamCopyB2BType  CopyB2B3;             // 047 
  uint16 Silence;              // 050, Silence buffer 
  uint16 Silence1;             // 051, Silence buffer 
  DspParamConstType    RxThreshold;          // 052 
  DspParamConstType    AgcThreshold;         // 053 
  DspParamConstType    TxThreshold;          // 054 
  DspParamConstType    AGCrbetaOff;          // 055 
  DspParamConstType    AGCrbetaOn;           // 056 
 
} DspParamAgcType4Type; 
 
 
 
typedef struct 
{ 
  uint16 ChszErrCntInit;       // 000, allowed number of CHSZ/MARK bit errors 
  uint16 Const_7fff;           // 001,  
  uint16 Const_0000;           // 002,  
  uint16 Const_0001;           // 003,  
  DspParamEdgeDetType  Mark_EdgeDet;         // 004 
  DspParamEdgeDetType  Chsz_EdgeDet;         // 009 
  DspParamDecType      Mark_Dec;             // 014 
  DspParamSubType      Mark_Sub;             // 016 
  DspParamDecType      Chsz_Dec;             // 019 
  DspParamSubType      Chsz_Sub;             // 021 
  DspParamCopyP2P2xType MarkChszReset_CopyP2P;  // 024 
  DspParamCopyB2BType  MarkResetFlag_CopyB2B;  // 031 
  DspParamCopyP2P2xType MarkReset_CopyP2P;    // 034 
  DspParamCopyB2BType  ChszResetFlag_CopyB2B;  // 041 
  DspParamCopyP2P2xType ChszReset_CopyP2P;    // 044 
  DspParamCopyB2BType  FixThresh_CopyB2B;    // 051 
  DspParamFskDecodType FskDecod;             // 054 
  DspParamCopyB2BType  IrqMarkState_CopyB2B;  // 147 
  DspParamCopyB2BType  IrqLostCdState_CopyB2B;  // 150 
  DspParamCopyB2BType  IrqDataState_CopyB2B;  // 153 
  uint16 IrqState;             // 156, IrqState , 0000=mark-IRQ, FFFF=data-IRQ 
 
} DspParamFskDecodType3Type; 
 
 
 
typedef struct 
{ 
  uint16 Int_on;               // 000,  
  uint16 Int_off;              // 001,  
  DspParamOrType       OrIrq0;               // 002 
  DspParamCopyB2BType  Irq0Copy;             // 005 
  DspParamOrType       OrIrq1;               // 008 
  DspParamCopyB2BType  Irq1Copy;             // 011 
  DspParamOrType       OrIrq2;               // 014 
  DspParamCopyB2BType  Irq2Copy;             // 017 
  DspParamOrType       OrIrq3;               // 020 
  DspParamCopyB2BType  Irq3Copy;             // 023 
  DspParamOrType       OrIrq4;               // 026 
  DspParamCopyB2BType  Irq4Copy;             // 029 
  DspParamOrType       OrIrq5;               // 032 
  DspParamCopyB2BType  Irq5Copy;             // 035 
  DspParamOrType       OrIrq6;               // 038 
  DspParamCopyB2BType  Irq6Copy;             // 041 
  DspParamOrType       OrIrq7;               // 044 
  DspParamCopyB2BType  Irq7Copy;             // 047 
  DspParamOrType       OrIrq8;               // 050 
  DspParamCopyB2BType  Irq8Copy;             // 053 
  DspParamOrType       OrIrq9;               // 056 
  DspParamCopyB2BType  Irq9Copy;             // 059 
  DspParamOrType       OrIrq10;              // 062 
  DspParamCopyB2BType  Irq10Copy;            // 065 
  DspParamOrType       OrIrq11;              // 068 
  DspParamCopyB2BType  Irq11Copy;            // 071 
  DspParamOrType       OrIrq12;              // 074 
  DspParamCopyB2BType  Irq12Copy;            // 077 
  DspParamOrType       OrIrq13;              // 080 
  DspParamCopyB2BType  Irq13Copy;            // 083 
  DspParamOrType       OrIrq14;              // 086 
  DspParamCopyB2BType  Irq14Copy;            // 089 
  DspParamOrType       OrIrq16;              // 092 
  DspParamCopyB2BType  Irq16Copy;            // 095 
  DspParamOrType       OrIrq17;              // 098 
  DspParamCopyB2BType  Irq17Copy;            // 101 
  DspParamOrType       OrIrq18;              // 104 
  DspParamCopyB2BType  Irq18Copy;            // 107 
  DspParamOrType       OrIrq19;              // 110 
  DspParamCopyB2BType  Irq19Copy;            // 113 
  DspParamOrType       OrIrq20;              // 116 
  DspParamCopyB2BType  Irq20Copy;            // 119 
  DspParamOrType       OrIrq21;              // 122 
  DspParamCopyB2BType  Irq21Copy;            // 125 
  DspParamOrType       OrIrq22;              // 128 
  DspParamCopyB2BType  Irq22Copy;            // 131 
  DspParamOrType       OrIrq23;              // 134 
  DspParamCopyB2BType  Irq23Copy;            // 137 
  DspParamOrType       OrIrq24;              // 140 
  DspParamCopyB2BType  Irq24Copy;            // 143 
  DspParamOrType       OrIrq25;              // 146 
  DspParamCopyB2BType  Irq25Copy;            // 149 
  DspParamOrType       OrIrq26;              // 152 
  DspParamCopyB2BType  Irq26Copy;            // 155 
  DspParamOrType       OrIrq27;              // 158 
  DspParamCopyB2BType  Irq27Copy;            // 161 
  DspParamOrType       OrIrq28;              // 164 
  DspParamCopyB2BType  Irq28Copy;            // 167 
  DspParamOrType       OrIrq29;              // 170 
  DspParamCopyB2BType  Irq29Copy;            // 173 
  DspParamOrType       OrIrq30;              // 176 
  DspParamCopyB2BType  Irq30Copy;            // 179 
  uint16 Irq0;                 // 182, IrqStatus0 
  uint16 Irq1;                 // 183, IrqStatus1 
  uint16 Irq2;                 // 184, IrqStatus2 
  uint16 Irq3;                 // 185, IrqStatus3 
  uint16 Irq4;                 // 186, IrqStatus4 
  uint16 Irq5;                 // 187, IrqStatus5 
  uint16 Irq6;                 // 188, IrqStatus6 
  uint16 Irq7;                 // 189, IrqStatus7 
  uint16 Irq8;                 // 190, IrqStatus8 
  uint16 Irq9;                 // 191, IrqStatus9 
  uint16 Irq10;                // 192, IrqStatus10 
  uint16 Irq11;                // 193, IrqStatus11 
  uint16 Irq12;                // 194, IrqStatus12 
  uint16 Irq13;                // 195, IrqStatus13 
  uint16 Irq14;                // 196, IrqStatus14 
  uint16 IrqStatus1;           // 197, IrqStatus1 
  uint16 IrqStatus2;           // 198, IrqStatus2 
  DspParamOrType       OrIntRequest;         // 199 
  DspParamCopyB2BType  IrqOn;                // 202 
  DspParamCopyB2BType  IrqOff;               // 205 
  uint16 IntRequest;           // 208,  
 
} DspParamSlaveIntUnitType; 
 
 
 
typedef struct 
{ 
  DspParamLecType      Lec;                  // 000 
  DspParamOrType       OrTx;                 // 022 
  DspParamPLevDetType  PLevDetTx;            // 025 
  DspParamPLevDetType  PLevDetRx;            // 029 
  DspParamSuppType     Sup;                  // 033 
  uint16 ECcibfr[128];         // 050, EC filter coefficients 
  uint16 ECtribfr[128];        // 178, EC tap-buffer (delay-line) 
 
} DspParamEcType2Type; 
 
 
 
typedef struct 
{ 
  DspParamLecType      EC;                   // 000 
  DspParamSuppType     Sup;                  // 022 
  DspParamOrType       OrTx;                 // 039 
  DspParamPLevDetType  PLevDetTx;            // 042 
  DspParamPLevDetType  PLevDetRx;            // 046 
  DspParamMuCtrlType3Type Mu0Ctrl;              // 050 
  DspParamMuCtrlType3Type Mu2Ctrl;              // 061 
  DspParamCopyP2P2xType CopyP2P2x;            // 072 
  uint16 ECcibfr[128];         // 079, EC filter coefficients 
  uint16 ECtribfr[128];        // 207, EC tap-buffer (delay-line) 
 
} DspParamEcType3Type; 
 
 
 
typedef struct 
{ 
  uint16 SilenceInLevelMax;    // 000, max input signal level for accepting silence 
  uint16 VoiceInLevelMin;      // 001, min input signal level for accepting voice 
  uint16 VoiceOutLevelMax;     // 002, max output signal level for a allowing silence detection - if level is higher voice is immediately assumed 
  uint16 IntegratorOnTime;     // 003, integrator on time 
  uint16 IntegratorOffTime;    // 004, integrator off time 
  DspParamPLevDetType  PLevDetIn;            // 005 
  DspParamPLevDetType  PLevDetOut;           // 009 
  DspParamSubType      SubSilenceInThreshold;  // 013 
  DspParamSubType      SubVoiceInThreshold;  // 016 
  DspParamSubType      SubVoiceOutThreshold;  // 019 
  DspParamDecType      DecIntegrator;        // 022 
  DspParamDecType      IncState;             // 024 
  DspParamCopyB2BType  CopyIntegratorOnTime;  // 026 
  DspParamCopyB2BType  CopyIntegratorOffTime;  // 029 
 
} DspParamVoxDetType1; 
 
 
 
typedef struct 
{ 
  uint16 ConstNegUnit;         // 000, -1 
  uint16 Const1;               // 001,  
  DspParamToneGenType  ToneGen;              // 002 
  DspParamSummType     Summ;                 // 031 
  DspParamNShiftLeftType NShiftLeft1;          // 036 
  DspParamNShiftLeftType NShiftLeft2;          // 040 
 
} DspParamRandomType1; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrA;                  // 000 
  DspParamOrType       OrB;                  // 003 
  DspParamOrType       OrC;                  // 006 
  DspParamSummType     SummA;                // 009 
  DspParamSummType     SummB;                // 014 
  DspParamSummType     SummC;                // 019 
  uint16 AttB1;                // 024, Attenuation factor for SummA MultiIn3 
  uint16 AttA1;                // 025, Attenuation factor for SummB MultiIn3 
  uint16 AttA2;                // 026, Attenuation factor for SummC MultiIn3 
 
} DspParamConfType2; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrIn;                 // 000 
  DspParamNShiftRightType NShiftRight1;         // 003 
  DspParamNShiftRightType NShiftRight2;         // 007 
  DspParamOrType       OrOut;                // 011 
  DspParamIncOrDecType State;                // 014 
 
} DspParamBuffPackType1; 
 
 
 
typedef struct 
{ 
  uint16 LSBMask;              // 000,  
  DspParamOrType       OrIn;                 // 001 
  DspParamNShiftLeftType NShiftLeft1;          // 004 
  DspParamNShiftLeftType NShiftLeft2;          // 008 
  DspParamAndType      And;                  // 012 
  DspParamCopyB2BType  CopyShiftToAndOut;    // 015 
  DspParamIncOrDecType State;                // 018 
 
} DspParamBuffUnPackType1; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamPLevDetType  PLevDetTx;            // 003 
  DspParamPLevDetType  PLevDetRx;            // 007 
  DspParamSuppType     Sup;                  // 011 
 
} DspParamEsType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       Input_Or;             // 000 
  DspParamPFiltType    PFilt_BP1;            // 003 
  DspParamPFiltType    PFilt_BP2;            // 016 
  DspParamPLevDetType  PLevDet_BP;           // 029 
  DspParamAgcType      SNRctrl;              // 033 
  DspParamLin2LawType  Lin2Law2;             // 041 
  DspParamPFiltType    PFilt_BS1;            // 044 
  DspParamPFiltType    PFilt_BS2;            // 057 
  DspParamPLevDetType  PLevDet_BS;           // 070 
  DspParamLin2LawType  Lin2Law1;             // 074 
  DspParamConstType    Constant2;            // 077 
  DspParamSubType      Sub_Bs;               // 078 
  DspParamSubType      Sub_Bp;               // 081 
  DspParamSubType      Sub2;                 // 084 
  DspParamConstType    Constant1;            // 087 
  DspParamAndType      And;                  // 088 
  DspParamSubType      Sub1;                 // 091 
  DspParamPLevDetType  DetOn;                // 094 
  DspParamConstType    Constant3;            // 098 
  DspParamSubType      Sub3;                 // 099 
  DspParamZCrossType   ZCross;               // 102 
  DspParamEdgeDetType  Cpt_On;               // 104 
  DspParamEdgeDetType  Cpt_Off;              // 109 
 
} DspParamCptDetType1Type; 
 
 
 
typedef struct 
{ 
  uint16 Active;               // 000,  
  uint16 InActive;             // 001,  
  DspParamCopyP2P1xType CopyActiveECZ1;       // 002 
  DspParamCopyP2P1xType CopyDeactiveECZ2;     // 007 
  DspParamCopyP2P1xType CopyActiveECZ2;       // 012 
  DspParamCopyP2P1xType CopyDeactiveECZ1;     // 017 
 
} DspParamDebugPinsType1; 
 
 
 
typedef struct 
{ 
  uint16 Positive;             // 000,  
  uint16 Negative;             // 001,  
  uint16 Bypass;               // 002,  
  uint16 tOutput;              // 003,  
  DspParamOrType       Input_Or;             // 004 
  DspParamCopyB2BType  CopyPosOut;           // 007 
  DspParamCopyB2BType  CopyNegOut;           // 010 
  DspParamCopyB2BType  CopyBypass;           // 013 
  DspParamSummType     SummAtt;              // 016 
 
} DspParamSquareConvType1; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrRx;                 // 000 
  DspParamOrType       OrTx;                 // 003 
  DspParamPLevDetType  PLevDetPARX;          // 006 
  DspParamPLevDetType  PLevDetPATX;          // 010 
  DspParamPLevDetType  PLevDetPLRX;          // 014 
  DspParamPLevDetType  PLevDetPLTX;          // 018 
  DspParamNLevDetType  PLevDetPNRX;          // 022 
  DspParamNLevDetType  PLevDetPNTX;          // 029 
  DspParamPLevDetType  PLevAgc;              // 036 
  DspParamAgcType      Agc;                  // 040 
  DspParamCopyB2BType  CopyB2B;              // 048 
  DspParamHfreeType    Hfree;                // 051 
 
} DspParamHandsfreeType1Type; 
 
 
 
typedef struct 
{ 
  DspParamOrType       OrIn;                 // 000 
  DspParamPLevDetType  PLevDet;              // 003 
  DspParamSuppType     Sup;                  // 007 
 
} DspParamNGateType1Type; 

typedef struct
{
    uint16              Sub1_Delay;     // 0
    uint16              Sub2_Delay;     // 2
    uint32              Add1_Delay;     // 4
    uint32              Add2_Delay;     // 8
#ifdef DSP_DEBUG
    uint16              k;              // 12       ab hier für Debugging
    uint16              out;            // 14
    uint32              tmp32;          // 16
    uint16              comb2out;       // 20
    uint16              old_sub1delay;  // 22
    uint16              old_sub2delay;  // 24
#endif
} DspCiCType;
 
#ifdef USE_SIGMA_DELTA
typedef struct
{
    uint32              acc;            /* 0 */ 
    uint16              feedback;       /* 4 */ 
    uint16              dma_buf_idx;    /* 6 */ 
    uint16              out_lsb;        /* 8 */ 
    uint16              odd_even_byte;  /*10 */ 
#ifdef DSP_DEBUG
    uint32              out32;          /* 12 */ 
#endif
} DspSigmaDeltaType;

#ifdef SIGMA_DELTA_CCODE
typedef struct sigmadeltaargs 
{
    /* uint32 SigmaSum; */
    uint32 Delta1Sum;
    uint32 Delta2Sum;
    int16 sample;
    int16 addr_spi_dma_tx_buf;
    int32 Add1_Delay;
    int32 Add2_Delay;
    int32 Add3_Delay;
    int32 LatchMSB;
    int32 Sub1_Delay;
    int32 Sub2_Delay;
    int32 Sub3_Delay;
    int16 spi_index;
    int16 spi_val;
    int16 even_odd;
} DspSigmaDeltaCType;
#endif
#endif
#ifdef DSP_DEBUG
typedef struct
{
    uint16              p0;     /* 0 */ 
    uint16              p1;
    uint16              p2;
    uint16              p3;
    uint16              p4;
    uint16              p5;
    uint16              p6;
    uint16              p7;
} dsp_preg_t;

typedef struct
{
    uint16              d0;
    uint16              d1;
    uint16              d2;
    uint16              d3;
    uint16              d4;
    uint16              d5;
    uint16              d6;
    uint16              d7;
    uint16              d8;
    uint16              d9;
    uint16              d10;
    uint16              d11;
} dsp_dreg_t;

#endif
  
/**************************************************************************** 
* DSP-parameter types for logic DSP blocks  
****************************************************************************/ 
 
/**************************************************************************** 
* HW-REG Control Type 1 
****************************************************************************/ 
 
#define DSP_WRTOREG_PTR_SIZE    (0x09+0x08) 
#define DSP_REG_IN_PTR_SIZE     DSP_WRTOREG_PTR_SIZE 
 
#define DSP_RDFROMREG_PTR_SIZE  0x09 
#define DSP_REG_OUT_SIZE        DSP_RDFROMREG_PTR_SIZE 
 
// 
// note 1: cannot use a common WrTo/RdFrom register-ptr list because its contents is relative 
//         to either the LDO CopyP2P or CopyP2B parameter-address  
// note 2: the present implementation allows for the project to declare which DSP supporting  
//         hw-registers are needed - in order not to waste clock-cycles 
typedef struct 
{ 
  DspParamCopyP2PType CopyP2P;   // copies data from (RegIn)-list to (WrToRegPtr)-list 
  DspParamCopyB2BType CopyP2B;   // copies data from (WrToRegPtr)-list to RegOut 
 
  uint16 WrToRegPtr[DSP_WRTOREG_PTR_SIZE];  // SCP-program "write-to" registers (428 out) 
  uint16 RdFromRegPtr[DSP_RDFROMREG_PTR_SIZE];  // SCP-program "read-from" registers (428 in) 
 
  uint16 RegIn[DSP_REG_IN_PTR_SIZE];    // DSP register switch-points (428 output to external world)   
  uint16 RegOut[DSP_REG_OUT_SIZE];      // DSP register output (428 input from external world)  
   
} DspHwRegCtrlType1Type; 
 
#endif

#if defined(SC14434)
#define DSP_SHARED_RAM_BASE     ((uint16*)(0x8000L))
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
#define DSP_SHARED_RAM_BASE     ((uint16 __data24 *)(SHARED_RAM_START))
#define DSP_MCRAM_BASE          ((uint16 __data24 *)(0x1030000))
#define DSP_N_REGS          31  /* number of Gen2Dsp processor registers */ 

#define STACK_USAGE_ROM_ALG 50
#define N_DSP_REGISTER      31
#ifdef DSP_NESTED_INTS
#define N_DSP_CONTEXT_SAVES 1
#else
#define N_DSP_CONTEXT_SAVES 0
#endif
#define DSP_STACK_WORDS ( STACK_USAGE_ROM_ALG + N_DSP_CONTEXT_SAVES * ( N_DSP_REGISTER + STACK_USAGE_ROM_ALG ) + ( 2 * DSP_STACK_CHECK_WORDS ))
#endif

typedef struct 
{
  DspParamBufferType    Buffer; 
  uint16                data[PCM_BUF_SIZE];
} DspPcmBufferTypeTx;  

#if defined(USE_TEST_TONE) || defined(USE_SIGMA_DELTA)
typedef struct 
{
  DspParamBufferType    buf;
  uint16  test_tone[16];
} DspTestToneType;  

typedef struct 
{
  DspParamBufferType    buf;
  uint16  test_tone[0];
} DspTestToneTypeWdb;  

typedef struct 
{
  DspParamBufferType    buf;
  uint16  buffer[2];
} DspInterpBufferType;
#endif

#ifdef DSP_DEBUG
extern __no_init DspParamToneGenType DspTestToneGen; 
extern __no_init DspParamCopyB2BType DspDebugCopy; 
extern __no_init uint16              dbg_cnt;
#endif

#if defined(DSP_DEBUG)
typedef struct 
{
    DspParamCounterType Counter; 
    uint16              count;  /* < 0 --> count */ 
    uint16              reset;  /* MSB = 1: Reset counter to 0 */ 
} DspDebugCntType;

#define CNT_RUN         0x8000
#define CNT_HALT        0x0000
#define CNT_RESET       0x8000
#define CNT_RESET_OFF   0x0000
#endif

#define DSP_UNI_SILENCE                         ((uint16)0xfefe)

#define DSP_UNDEFINED                           ((uint16)0xffff)
#define DSP_ZERO_VALUE                          ((uint16)0x0000)
#define DSP_PLUS_ONE                            ((uint16)0x7fff)
#define DSP_MINUS_ONE                           ((uint16)0x8000)

typedef struct
{
  uint16   p_input;
  uint16   value;
} dsp_zero_t;

typedef struct
{
  uint16   p_input;
  uint16   value;
} dsp_plus_one_t;

typedef struct
{
  uint16   p_input;
  uint16   value;
} dsp_minus_one_t;

typedef struct
{
  uint16   p_input;
  uint16   value;
} dsp_thrash_t;

typedef struct
{
  uint16   CPY_SRC_begin;  /* pointer to start of source buffer            */
  uint16   CPY_SRC_end;    /* pointer to end   of source buffer            */
  uint16   CPY_DEST_begin; /* pointer to start of destination buffer       */
} dsp_copyb2b_t;

/*-------------------------------------------------------------------------------------*\
 * Line echo canceller 
\*-------------------------------------------------------------------------------------*/

#if defined(USE_LEC)

#define _OFF_ 0
#define _ON_  1

#define LEC_REPLICA_GAIN_MASK           ((uint16)0xe000)
#define LEC_REPLICA_GAIN_MINF           ((uint16)0x2000)
#define LEC_REPLICA_GAIN__0dB           ((uint16)0x0000)
#define LEC_REPLICA_GAIN__6dB           ((uint16)0x4000)
#define LEC_REPLICA_GAIN_12dB           ((uint16)0x8000)
#define LEC_REPLICA_GAIN_18dB           ((uint16)0xc000)

#define LEC_OUTPUT_GAIN_MASK            ((uint16)0x1c00)
#define LEC_OUTPUT_GAIN_MINF            ((uint16)0x0400)
#define LEC_OUTPUT_GAIN__0dB            ((uint16)0x0000)
#define LEC_OUTPUT_GAIN__6dB            ((uint16)0x0800)
#define LEC_OUTPUT_GAIN_12dB            ((uint16)0x1000)
#define LEC_OUTPUT_GAIN_18dB            ((uint16)0x1800)

#define LEC_NUMOF_TAPS                  32U

#define LEC_ECCILOCATION                ((uint16)22)
#define LEC_ECTRILOCATION               (LEC_ECCILOCATION + LEC_NUMOF_TAPS)

#define LEC_TX_LEVEL_OFFSET             ((uint16)0x0010)
#define LEC_ECRATIO0                    ((uint16)0x0010)
#define LEC_ECRATIO2                    ((uint16)0x0002)  /* aus dem trace zur laufzeit */ 
#define LEC_ECLVL1                      ((uint16)0x0020)
#define LEC_ECLVL2                      ((uint16)0x0800)
#define LEC_ECLVL3                      ((uint16)0x1000)
#define LEC_ECMU0                       ((uint16)0x0040)
#define LEC_ECMU1                       ((uint16)0x1000)
#define LEC_ECMU2                       ((uint16)0x0400)
#define LEC_ECMU3                       ((uint16)0x0000)

typedef struct
{
  uint16   IN;             /*  0   pointer to input value                  */
  uint16   OUT;            /*  1   output value                            */
} dsp_incr_t;

/*-------------------------------------------------------------------------------------*\
 * versatile buffer
\*-------------------------------------------------------------------------------------*/
#define BUFF_MODE_NONE                          ((uint16)0x0000)
#define BUFF_MODE_IRQ                           ((uint16)0x8000)
#define BUFF_MODE_PLAYBACK                      ((uint16)0x0002)
#define BUFF_MODE_RECORD                        ((uint16)0x0001)
#define BUFF_MODE_DELAY_LINE                    (BUFF_MODE_RECORD + BUFF_MODE_PLAYBACK)
#define BUFF_DEFAULT_OUT_PTR                    ((uint16)0x0008)
#define BUFF_DSP_FRAME_SIZE                     ((uint16)0x00f0)
#define BUFF_INTERRUPT_LATENCY_SIZE             ((uint16)0x0040)
#define BUFF_TOTAL_SIZE                         24
#define BUFF_TAPS_OFFSET                        ((uint16)0x0009)
#define BUFF_ZERO_POINTER                       ((uint16)0x0000)
#define BUFF_IRQ_SIZE_NONE                      ((uint16)0xffff)

typedef struct
{
  uint16   Mode;           /* operating mode                               */
  uint16   Input;          /* pointer to input                             */
  uint16   Outputptr;      /* pointer to the output location               */
  uint16   BufferSize;     /* the buffer size in words                     */
  uint16   BufferOffset;   /* offset to start of taps                      */
  uint16   Readptr;        /* read pointer                                 */
  uint16   Writeptr;       /* write pointer                                */
  uint16   IRQSize;        /* pointer difference for generating IRQ        */
#if defined(SC14488) || defined(SC14480) || defined(SC14441)
  uint16 irq;                  /* IRQ output signals 'buffer full' */ 
#endif
  uint16   Output;         /* the output location                          */
  uint16   Taps[BUFF_TOTAL_SIZE]; /* the actual buffer                     */
} dsp_buffer_t;

typedef struct
{
  uint16   IN1;            /*  0   pointer to input value                  */
  uint16   IN2;            /*  1   pointer to input value                  */
  uint16   OUT;            /*  2   output value                            */
} dsp_OR_t;

/*--------------------------------------------------------------------------*\
 * Power level (Voice Activity) detector
*/
#define VAD_TIME___1_ms                         ((uint16)0x70f4)
#define VAD_TIME___2_ms                         ((uint16)0x783d)
#define VAD_TIME___4_ms                         ((uint16)0x7c0e)
#define VAD_TIME___7_ms                         ((uint16)0x7dbc)
#define VAD_TIME___8_ms                         ((uint16)0x7e02)
#define VAD_TIME__10_ms                         ((uint16)0x7e67)
#define VAD_TIME__15_ms                         ((uint16)0x7edc)
#define VAD_TIME__20_ms                         ((uint16)0x7f32)
#define VAD_TIME__30_ms                         ((uint16)0x7f76)
#define VAD_TIME__40_ms                         ((uint16)0x7f98)
#define VAD_TIME__60_ms                         ((uint16)0x7fba)
#define VAD_TIME__80_ms                         ((uint16)0x7fcb)
#define VAD_TIME_100_ms                         ((uint16)0x7fd6)
#define VAD_TIME_110_ms                         ((uint16)0x7fd9)
#define VAD_TIME_120_ms                         ((uint16)0x7fdc)
#define VAD_TIME_140_ms                         ((uint16)0x7fe1)
#define VAD_TIME_160_ms                         ((uint16)0x7fe5)
#define VAD_TIME_180_ms                         ((uint16)0x7fe8)
#define VAD_TIME_200_ms                         ((uint16)0x7fea)
#define VAD_TIME_220_ms                         ((uint16)0x7fec)
#define VAD_TIME_240_ms                         ((uint16)0x7fed)
#define VAD_TIME_260_ms                         ((uint16)0x7fef)
#define VAD_TIME_300_ms                         ((uint16)0x7ff1)

typedef struct
{
  uint16   Pin;            /*  0   pointer to input value                  */
  uint16   Pfall;          /*  1   noise detector fall time                */
  uint16   Prise;          /*  2   noise detector rise time                */
  uint16   Pout;           /*  3   actual background noise level (from mic)*/
} dsp_pwr_det_t;

typedef struct
{
    dsp_incr_t          incr;
    dsp_buffer_t        buffer;
} dsp_delay_line_t;

typedef struct
{
  uint16   Pecrxin;        /*  0   pointer to input from ECrxout power detector */
  uint16   Pectxin;        /*  1   pointer to input from ECtxin  power detector */
  uint16   Ecrxin;         /*  2   pointer to input from line                   */
  uint16   Ectxin;         /*  3   pointer to signal to line                    */
  uint16   ECgains;        /*  4   gains of replicated echo and output          */
  uint16   ECnrtaps;       /*  5   number of filter taps                        */
  uint16   ecatt;          /*  6   attenuation factor for input Ecrxin          */
  uint16   ECc1;           /*  7   transmit level offset                        */
  uint16   ECcilocation;   /*  8   pointer to start of filter coefficients      */
  uint16   ECratio0;       /*  9   ECmu0/freeze boundary                        */
  uint16   ECratio2;       /* 10   ECmu0/ECmu1,2,3 boundary                     */
  uint16   EClvl1;         /* 11   ECmu0/ECmu1 boundary                         */
  uint16   EClvl2;         /* 12   ECmu1/ECmu2 boundary                         */
  uint16   EClvl3;         /* 13   ECmu2/ECmu3 boundary                         */
  uint16   ECtrilocation;  /* 14   pointer to start of tap buffers              */
  uint16   ECmu0;          /* 15   u in double speech mode                      */
  uint16   ECmu1;          /* 16   u if Pectxin < EClvl2                        */
  uint16   ECmu2;          /* 17   u if Pectxin < EClvl3                        */
  uint16   ECmu3;          /* 18   u if Pectxin > EClvl3                        */
  uint16   ECerr;          /* 19   error feedback signal                        */
  uint16   ECtristart;     /* 20   start pointer of the circular delay line     */
  uint16   Ecrxout;        /* 21   output of echo canceller                     */
  uint16   ECcibfr[LEC_NUMOF_TAPS];
  uint16   ECtribfr[LEC_NUMOF_TAPS];
} dsp_lec_t;

typedef struct
{
  dsp_OR_t              OR;
  dsp_lec_t             lec;
  dsp_pwr_det_t         pwr_det_rx;
  dsp_pwr_det_t         pwr_det_tx;
  dsp_delay_line_t      delay_line;
  uint16                rx_in;               /* enable sender to copy data to line_ec */ 
} dsp_line_ec_t;

void dsp_line_ec_onoff( uint16 lec_no, uint16 onoff );

#endif

#if defined(SC14488) || defined(SC14480) || defined(SC14441)

// ROM1/2 Data Table Addresses
#define _CFFT_TWIDDLE_128			          32768 
#define _CFFT_WINDOW_SINE128			      33024 
#define _CFFT_WINDOW_TRIANGLE128	      33152 
#define _DCT_QTABLE_ROM			            33280 
#define _DCT_ZIGZAG_ADDR_PTR		        33408 
#define _G726_TBL_INTLV			            33472
#define _G722_TX_TBL_Q6M8			          33520 
#define _G722_TX_TBL_MISIL			        33549	
#define _G722_TX_TBL_QQ4M8		          33613 
#define _G722_RX_TBL_QQ2M8_NOTPADDED    33629 
#define _G722_TX_TBL_WL				          33633 
#define _G722_RX_TBL_WH_NONPADDED	      33649 
#define _G722_TX_TBL_ILB			          33653 
#define _G722_TX_TBL_H				          33685 
#define _G722_RX_TBL_QQ6M8			        33697 

typedef struct
{
  /* G726 */ 
  uint16 g_in1_ptr;            // 
  uint16 g_mode;               // 
  uint16 g_out1;               // 
  uint16 g_sr1;                // 
  uint16 g_a2r;                // 
  uint16 g_a1r;                // 
  uint16 g_dq[6];              // 
  uint16 g_br[6];              // 
  uint16 g_dmsp;               // 
  uint16 g_dmlp;               // 
  uint16 g_apr;                // 
  uint16 g_yup;                // 
  uint16 g_ylp_lsb;            // 
  uint16 g_ylp_msb;            // 
  uint16 g_tdr;                // 
  uint16 g_pk0;                // 
  uint16 g_pk1;                // 
  uint16 g_sr0;                // 
  uint16 g_intlv_ptr;          // 
  /* PACK */ 
  uint16 b_in_ptr1;            // 
  uint16 b_in_ptr2;            // 
  uint16 b_nr_bits1;           // 
  uint16 b_nr_bits2;           // 
  uint16 b_nr_bits3;           // 
  uint16 b_swap_mode;          // 
  uint16 b_new_val;            // 
  uint16 b_new_bits;           // 
  uint16 b_buf_ptr;            // 
  uint16 b_buf_start;          // 
  uint16 b_buf_end;            // 
  uint16 b_flip_irq;           // 
} gdsp_adpcmnbencoder_t;


typedef struct
{
  /* UNPACK */ 
  uint16 b_nr_bits1;           // 
  uint16 b_nr_bits2;           // 
  uint16 b_nr_bits3;           // 
  uint16 b_swap_mode;          // 
  uint16 b_out_val;            // 
  uint16 b_out_bits;           // 
  uint16 b_buf_ptr;            // 
  uint16 b_buf_start;          // 
  uint16 b_buf_end;            // 
  uint16 b_flip_irq;           // 
  uint16 b_buffer_out1;        // 
  uint16 b_buffer_out2;        // 
  /* G726 */ 
  uint16 g_in1_ptr;            // 
  uint16 g_mode;               // 
  uint16 g_out1;               // 
  uint16 g_sr1;                // 
  uint16 g_a2r;                // 
  uint16 g_a1r;                // 
  uint16 g_dq[6];              // 
  uint16 g_br[6];              // 
  uint16 g_dmsp;               // 
  uint16 g_dmlp;               // 
  uint16 g_apr;                // 
  uint16 g_yup;                // 
  uint16 g_ylp_lsb;            // 
  uint16 g_ylp_msb;            // 
  uint16 g_tdr;                // 
  uint16 g_pk0;                // 
  uint16 g_pk1;                // 
  uint16 g_sr0;                // 
  uint16 g_intlv_ptr;          // 
} gdsp_adpcmnbdecoder_t;

#endif


extern uint16 _dsp_scp_code;  /* see dsp_prg.s45 */ 
extern uint16 _dsp_scp_loop;
extern uint16 _dsp_scp_end;

#ifdef SC14434

#define DSP_SRAM_BASE  (( uint16 ) 0x8000 )
#define DSP_OPCODE_NOP (( uint16 ) 0xc000 )
#define DSP_OPCODE_JSR (( uint16 ) 0x4000 )

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)

#define DSP_SRAM_BASE  0x10000
#define CR16_TO_DSP_ADDR( cr16_addr ) (( uint16 )(( uint16 * ) cr16_addr - ( uint16 * ) DSP_SRAM_BASE ))

extern uint16 _dsp_adpcm_encoder_0;
extern uint16 _dsp_adpcm_encoder_1;
extern uint16 _dsp_adpcm_encoder_2;

#endif

#ifdef USE_SIGMA_DELTA

#define TG_TIMER_IDLE           (( uint16 ) 0xffff )
#define TG_ARGSIN_IDLE          (( uint16 ) 0x0 )
#define TG_ARGCOS_IDLE          (( uint16 ) 0x8000 )
#define TG_ATT_MAX              (( uint16 ) 0x0 )
#define NO_ATT                  (( uint16 ) 0x7fff )
#endif

#if defined(USE_DTMF_GEN)
/* the CR16 - addr. of GenDSP code at label ... */ 
#define DSP_CODE_ADDR( label ) (( uint16 )(( uint32 ) &label ) - ( uint16 )(( uint32 ) &_dsp_scp_loop ))

#define DTMF_NO_KEY  (( uint8 ) 0xff )   /* nichts aendern */ 
#define DTMF_KEY_OFF (( uint8 ) 0x0 )    /* ToneGen ausschalten */ 

extern uint16 _dsp_jsr_dtmfgen;
extern uint16 _dsp_dtmf_gen_0_0;
/*-------------------------------------------------------------------------------------*\
 * ToneGen Settings
\*-------------------------------------------------------------------------------------*/
#define TG_TIME_100_MS          (( uint16 ) 0x320 )  /* tone gen. idle check key interval: 100 ms / 125 us = 800 */ 
#define TG_TIMER_IDLE           (( uint16 ) 0xffff )
#define TG_TIMER2_IDLE_TIMEOUT  TG_TIME_100_MS     
#define TG_ARGSIN_IDLE          (( uint16 ) 0x0 )
#define TG_ARGCOS_IDLE          (( uint16 ) 0x8000 )
#define DTMF_LOWGROUP_TWIST     0x3000
#define DTMF_HIGHGROUP_ATT      0x4000
#define TG_DTMF_ON_TIME         TG_TIME_100_MS        
#define TG_DTMF_OFF_TIME        TG_TIME_100_MS

#define TG_ATT_MAX              (( uint16 ) 0x0 )
#define NO_ATT                  (( uint16 ) 0x7fff )
#define DTMF_BACK_ATT_OFF       TG_ATT_MAX   /* block DTMF */ 
#define DTMF_BACK_ATT_ON        0x17ff       /* pass DTMF */ 

void dsp_dtmf_int_handler( void );
void dsp_dtmf_gen_init( void );
void dsp_dtmf_gen_set_key( uint8 dtmf );
void dsp_dtmf_gen_enqueue_key( uint8 dtmf, uint8 dest );

#if defined(USE_DTMF_GEN)
void dsp_dtmf_trigger( void );
#define DSP_TONEGEN1_INT_HANDLER()         dsp_dtmf_int_handler()
#endif

#endif

typedef enum
{   /* Reihenfolge nicht verändern! */ 
    CHN_ADPCM_0,
    CHN_ADPCM_1,
    CHN_ADPCM_2,
    CHN_ADPCM_3,
    /* CHN_PCM_0 ist reserviert fuer Signalisierung */ 
    CHN_PCM_1,
    CHN_PCM_2,
    CHN_PCM_3,

#if defined(CATIQ)
    CHN_WIDEBAND_0,  /* routes to CHN_PCM_1 */ 
    CHN_WIDEBAND_1,
    CHN_WIDEBAND_2,
#endif

    CHN_TRASH, /* alle channel bis hier können empfangen, die folgenden nur senden */ 

    CHN_DTMF_GEN,
    CHN_ZERO,
    CHN_PLUS_ONE,
    CHN_MINUS_ONE,
#if defined(USE_TEST_TONE)
    CHN_TEST_TONE,
    CHN_TEST_TONE_WDB,
#endif
    CHN_UNI_SILENCE,     /* 0xFeFe, for both G.722/G.726 */ 
    N_CHNS,
    N_RECEIVABLE_CHNS = CHN_TRASH + 1,  /* Anzahl der Channel auf die geroutet werden kann */ 
    NO_CHN 
} ENUM8(router_chn_t);

typedef struct 
{
    DspParamCopyP2PType copy;
    uint16              src_list[N_RECEIVABLE_CHNS];     /* CR16 addr. of DSP-register the block will receive from  */ 
    uint16              dst_list[N_RECEIVABLE_CHNS];     /* CR16 addresses of input of blocks */ 
} dsp_router_copy_t;

uint16 dsp_router_get_def_src( uint16 dst_chn );
uint16 dsp_router_connect( uint8 dst_chn, uint8 src_chn );
void dsp_router_dtmf_echo_onoff( uint16 adpcm_chn, uint16 onoff );

#if defined(SC14488) || defined(SC14441)
void pcmdrv_slic_handler( void );
#endif

extern volatile DspPcmBufferTypeTx * gp_pcm_tx_buf;

void dsp_init_alg( void );
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
#ifndef NO_PCM_DEBUG
extern  __no_init DspParamIncType        DspBufferRxBufferOverrunCntr;
#endif
#endif
extern  __no_init DspPcmBufferTypeTx     DspBufferRx0;
extern  __no_init DspPcmBufferTypeTx     DspBufferRx1;
extern  __no_init DspPcmBufferTypeTx     DspBufferRx2;
extern  __no_init DspPcmBufferTypeTx     DspBufferRx3;

#if 0

 *      PCM5   -->       POTS/SLIC                   7312
 *      ==================================================
 *      BIT0   -->       AB1_BOOST                   P3[5]
 *      BIT1   -->       AB1_RING_A                  ECZ2
 *      BIT2   -->       AB1_RING_B                  ECZ1
 *      BIT4   -->       POWER_BOOST   (SlicEn48V)   P3[7]
 *
 *      BIT9   -->       POTS_OFHK                   P1[2]
 *
 *      PCM5   <--       POTS/SLIC
 *      ==================================================
 *      BIT3   <--       AB1_OFFHOOK                 P3[6]
 *      BIT9   <--       POTS_LP                     P1[5]
 *      BIT10  <--       POTS_LINESTAT               P1[1]
 *      BIT11  <--       POTS_LIU                    P1[4]
 *      BIT12  <--       POTS_RNG                    P1[3]
#endif
typedef union 
{
    uint16 data;
    struct
    {
        uint16              : 3;
        uint16 ab1_offhook  : 1;   /* bit3 */ 
        uint16              : 5;
        uint16 pots_lp      : 1;   /* bit9 */ 
        uint16 pots_linestat: 1;   /* bit10 */ 
        uint16 pots_liu     : 1;   /* bit11 */ 
        uint16 pots_rng     : 1;   /* bit12 */ 
    } ;
} dsp_ab_ctrl_data_to_pcm_t;

typedef union 
{
    uint16 data;
    struct
    {
        uint16 ab1_boost    : 1;
        uint16 ab1_ringa    : 1;
        uint16 ab1_ringb    : 1;
        uint16              : 1;
        uint16 power_boost  : 1;  /* bit4 */ 
        uint16              : 4;
        uint16 pots_ofhk    : 1;  /* bit9 */ 
    } ;
} dsp_ab_ctrl_data_from_pcm_t;


extern  __no_init dsp_ab_ctrl_data_to_pcm_t dsp_ab_ctrl_data_to_pcm;
extern  __no_init dsp_ab_ctrl_data_from_pcm_t dsp_ab_ctrl_data_from_pcm;

#define N_PCM_SLOTS         3
#define WDB_BUF_SIZE_FULL   ( 40 / 2)   /* worte */ 
#define WDB_BUF_SIZE_LONG   ( 80 / 2)   /* worte */ 

typedef enum 
{
    SWITCH_OFF, 
    SWITCH_MUTE, 
    SWITCH_ADPCM,
    SWITCH_WIDEBAND,
    SWITCH_RX_ONLY_ADPCM,
    SWITCH_RX_ONLY_WIDEBAND,
#ifdef ANALYZER_MODE_FEATURE
    SWITCH_FULL,
    SWITCH_RX_ONLY_FULL,
#endif
    N_PCM_SWITCH_MODES
} pcm_switch_mode_t;

typedef enum 
{
    TO_PCM = 0,  /* must not be changed */ 
    FROM_PCM
} pcm_dir_t;

#if defined(CATIQ)
typedef enum 
{
    WDB_MODE_OFF = 0, 
    WDB_MODE_READ = 0x2, 
    WDB_MODE_WRITE = 0x1, 
} wdb_mode_t;

/* typedef struct  */
/* { */
/*     DspParamDecType decr;     */
/*     DspParamIncType incr;     */
/* } wdb_toggler_t; */

typedef struct 
{
    DspParamBufferType buf;  /* GenDSP BUFFER */ 
#ifndef ANALYZER_MODE_FEATURE
    uint16 data[2];
#endif
#ifdef ANALYZER_MODE_FEATURE
    uint16 data[12];
#endif
} wdb_toggler_t;

typedef struct _dip_if_buf_t
{
    DspParamBufferType buf;  /* GenDSP BUFFER */ 
    uint16 input;            /* nur fuer Emfpang vom PCM verwendet */ 
    uint16 dip_buf_offs;
} dip_if_buf_t;

typedef struct 
{
    dip_if_buf_t *p_buf[2]; 
    uint16 chn_id;
    uint16 chn_id_other;
} wdb_ctrl_t;

typedef struct 
{
    uint16 in1;
    uint16 in2;
    uint16 out1;
    uint16 out2;
} dsp_nibble_shift_t;

typedef struct 
{
    dsp_nibble_shift_t shift_left;
    uint16 v1;
    uint16 v2;
    uint16 v3;
} dsp_nibble_swap_t;

typedef struct 
{
    uint8 slot;
    uint16 ptr;
} wdb_debug_t;

#endif

#ifdef SC14434

#define DRAM_BASE 0x8000

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)

#define SWAP_BITS    BIT15
#define SWAP_NIBBLES BIT14 
#define SWAP_BYTES   BIT13
#define SWAP_WORDS   BIT12

#define DSP_OPCODE_NOP  0x7FFF    
#define DSP_OPCODE_JADR 0xBC00

#define DRAM_BASE 0x10000
#define DSP_DATA_ADDR( cr16_addr ) ((( unsigned short * )( cr16_addr ) - ( unsigned short * ) DSP_SRAM_BASE ))

#define DIP_BUF_SIZE   (40/2)

#define  DIP_BUF_TX_0  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_TX_MUTE_BUFFER_OFS )
#define  DIP_BUF_TX_1  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_TX_DATA_BUFFER_1_OFS )
#define  DIP_BUF_TX_2  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_TX_DATA_BUFFER_2_OFS )
#define  DIP_BUF_TX_3  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_TX_DATA_BUFFER_3_OFS )
/* received from air */ 
#define  DIP_BUF_RX_0  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_RX_MUTE_BUFFER_OFS )
#define  DIP_BUF_RX_1  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_RX_DATA_BUFFER_1_OFS )
#define  DIP_BUF_RX_2  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_RX_DATA_BUFFER_2_OFS )
#define  DIP_BUF_RX_3  DSP_DATA_ADDR( DSP_SRAM_BASE + FP_DECT_RX_DATA_BUFFER_3_OFS )
#endif

/*-------------------------------------------------------------------------------------*\
 * trigger fuer DSP-Sync. auf DECT-Frame, Aufruf bei Slot-Start RX
\*-------------------------------------------------------------------------------------*/
void dsp_conn_buf_rx_ready( uint8 pcm_slot );
/*-------------------------------------------------------------------------------------*\
 * trigger fuer DSP-Sync. auf DECT-Frame, Aufruf bei Slot-Start TX
\*-------------------------------------------------------------------------------------*/
void dsp_conn_buf_tx_ready( uint8 pcm_slot, uint16 offset );
#if defined(CATIQ)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_wdb_start_slot( uint16 slot );
void dsp_wdb_stop_slot( uint16 slot );
#endif
/*-------------------------------------------------------------------------------------*\
 * mode         Ziel/Quelle für PCM pcm_slot
 * pcm_slot:    1..3
 * buf_offs_rx: offset in shared RAM for RX-buffer, nur fuer mode SWITCH_WIDEBAND
 * buf_offs_tx: offset in shared RAM for TX-buffer, nur fuer mode SWITCH_WIDEBAND
 * 
\*-------------------------------------------------------------------------------------*/
#if defined(SC14488) || defined(SC14480)
void dsp_conn_states( void);
#endif
void dsp_conn_switch( pcm_switch_mode_t mode, uint8 pcm_slot, uint8 rxPayloadBuffer, uint8 txPayloadBuffer);
void dsp_wdb_loop( uint16 slot );
/**************************************************************************** 
* Interrupt vectors 
****************************************************************************/ 
//Best if mask is mod(2), otherwise ISR has to investigate where IRQ came from 
 
// to be moved to dsp_prg.h !!!! 
#define DSP_STDET1_OFF_INT   0x0001 
#define DSP_TONEGEN1_INT     0x0002 
#if defined(AVM_PCM_PORT)
#define DSP_PCM_TX_INT       0x0008    
#define DSP_PCM_RX_INT       0x0004
#if defined(CATIQ)
#define DSP_WDB_FROM_PCM_INT 0x0020    
#define DSP_WDB_TO_PCM_INT   0x0010    
#endif
#else
#define DSP_FSKGEN1_INT      0x0004  
#define DSP_DTMFDET1_ON_INT  0x0008 
#endif
#define DSP_CASDET1_ON_INT   0x0020 
#define DSP_CASDET1_OFF_INT  0x0040 
#define DSP_DTMFDET1_OFF_INT 0x0010 
#define DSP_BUFF1_INT        0x0080 
#define DSP_STDET1_ON_INT    0x0100 
#define DSP_TONEGEN2_INT     0x0200 
#define DSP_FSK_NULL_MSG_INT 0x0400 
 
// fixed interrupt vectors 
#define DSP_OVERFLOW_INT     0x8000 
          
//  
#define DSP_CASDET_INT       0x1000    
/****************************************************************************
* Configuration  
****************************************************************************/

#define DSP_NC100HZ_ENABLE        1

/****************************************************************************
* DSP-parameter RAM layout  
****************************************************************************/

/****************************************************************************
* DSP Parameter-RAM  
****************************************************************************/

#ifdef USE_SIGMA_DELTA
#define SPI_DMA_TX_BUF_SIZE (128) 
extern __no_init uint8 spi_dma_tx_buf[SPI_DMA_TX_BUF_SIZE];
#endif


/****************************************************************************
* END OF FILE  
****************************************************************************/

#endif // #ifndef DSP_DAT_H
