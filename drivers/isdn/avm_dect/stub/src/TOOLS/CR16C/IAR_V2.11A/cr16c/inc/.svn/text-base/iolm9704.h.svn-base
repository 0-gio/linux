
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 * derivative SC14428. Information is based on the SC14428 Architecture
 * Specification V0.48.
 *
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001 - 2004 IAR Systems. All rights reserved.
 *
 * $Revision: 1.3 
 **************************************************/

#ifndef __IOLM9704_H
#define __IOLM9704_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOSC14428.H file for use with ICCCR16C/ACR16C only
#endif
 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Double buffered video processor registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char CP_MODE0;
  struct
  {
    unsigned char YCrCbMode      : 1;  
    unsigned char AvrCrCb        : 1;  
    unsigned char Lim2           : 1;  
    unsigned char YCrCbBypass    : 1;  
    unsigned char BiLinMode      : 1;  
    unsigned char SelScaleIn     : 1;  
    unsigned char BypassCl       : 1;  
    unsigned char Lim1           : 1;  
  } CP_MODE0_bit;
} @ 0xFFE002;
  
 

__no_init volatile union
{
  unsigned char CP_MODE1;
  struct
  {
    unsigned char MonoMode       : 1;  
    unsigned char BypassCC       : 1;  
    unsigned char SubMode        : 1;  
    unsigned char reserved       : 1;  
    unsigned char EdgeGain       : 4;  
  } CP_MODE1_bit;
} @ 0xFFE004;
  
 __no_init volatile unsigned char CP_EDGELIMIT @ 0xFFE006;  
  
 __no_init volatile unsigned char CP_CCRED1 @ 0xFFE008;  
  
 __no_init volatile unsigned char CP_CCRED2 @ 0xFFE00A;  
  
 __no_init volatile unsigned char CP_CCRED3 @ 0xFFE00C;  
  
 __no_init volatile unsigned char CP_CCGREEN1 @ 0xFFE00E;  
  
 __no_init volatile unsigned char CP_CCGREEN2 @ 0xFFE010;  
  
 __no_init volatile unsigned char CP_CCGREEN3 @ 0xFFE012;  
  
 __no_init volatile unsigned char CP_CCBLUE1 @ 0xFFE014;  
  
 __no_init volatile unsigned char CP_CCBLUE2 @ 0xFFE016;  
  
 __no_init volatile unsigned char CP_CCBLUE3 @ 0xFFE018;  
  
 

__no_init volatile union
{
  unsigned char CP_CCREDMSB;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char CcR3           : 2;  
    unsigned char CcR2           : 2;  
    unsigned char CcR1           : 2;  
  } CP_CCREDMSB_bit;
} @ 0xFFE01A;
  
 

__no_init volatile union
{
  unsigned char CP_CCGREENMSB;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char CcG3           : 2;  
    unsigned char CcG2           : 2;  
    unsigned char CcG1           : 2;  
  } CP_CCGREENMSB_bit;
} @ 0xFFE01C;
  
 

__no_init volatile union
{
  unsigned char CP_CCBLUEMSB;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char CcB3           : 2;  
    unsigned char CcB2           : 2;  
    unsigned char CcB1           : 2;  
  } CP_CCBLUEMSB_bit;
} @ 0xFFE01E;
  
 

__no_init volatile union
{
  unsigned char CP_EDGELIMITLSB;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char EdgeLimit      : 4;  
  } CP_EDGELIMITLSB_bit;
} @ 0xFFE020;
  
 __no_init volatile unsigned char CP_PWGAMBP1 @ 0xFFE06E;  
  
 __no_init volatile unsigned char CP_PWGAMBP2 @ 0xFFE070;  
  
 __no_init volatile unsigned char CP_PWGAMBP3 @ 0xFFE072;  
  
 __no_init volatile unsigned char CP_PWGAMBP4 @ 0xFFE074;  
  
 __no_init volatile unsigned char CP_PWGAMBP5 @ 0xFFE076;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE1 @ 0xFFE078;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE2 @ 0xFFE07A;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE3 @ 0xFFE07C;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE4 @ 0xFFE07E;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE5 @ 0xFFE080;  
  
 __no_init volatile unsigned char CP_PWGAMSLOPE6 @ 0xFFE082;  
  
 __no_init volatile unsigned char CP_PWGAMYINT1 @ 0xFFE084;  
  
 __no_init volatile unsigned char CP_PWGAMYINT2 @ 0xFFE086;  
  
 __no_init volatile unsigned char CP_PWGAMYINT3 @ 0xFFE088;  
  
 __no_init volatile unsigned char CP_PWGAMYINT4 @ 0xFFE08A;  
  
 __no_init volatile unsigned char CP_PWGAMYINT5 @ 0xFFE08C;  
  
 __no_init volatile unsigned char CP_PWGAMYINT6 @ 0xFFE08E;  
  
 

__no_init volatile union
{
  unsigned char CP_SCALEMODE;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char FrmtChngDis    : 1;  
    unsigned char SpScaleEn      : 1;  
    unsigned char VScale         : 2;  
    unsigned char HScale         : 2;  
  } CP_SCALEMODE_bit;
} @ 0xFFE096;
  
 __no_init volatile unsigned char CP_YGAIN @ 0xFFE098;  
  
 __no_init volatile unsigned char CP_CrGAIN @ 0xFFE09A;  
  
 

__no_init volatile union
{
  unsigned char CP_GAINLSB;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char Cb_Gain        : 2;  
    unsigned char Cr_Gain        : 2;  
    unsigned char Lum_Gain       : 2;  
  } CP_GAINLSB_bit;
} @ 0xFFE09E;
  
 

/*-------------------------------------------------------------------------
 *   Pre-processor registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char PP_ICAPMODE;
  struct
  {
    unsigned char FirstColor     : 2;  
    unsigned char BayerCFA       : 1;  
    unsigned char Color          : 1;  
    unsigned char WinBypass      : 1;  
    unsigned char FSkipBypass    : 1;  
    unsigned char DropEn         : 1;  
    unsigned char DistribMode    : 1;  
  } PP_ICAPMODE_bit;
} @ 0xFFE0E0;
  
 __no_init volatile unsigned char PP_ROWSKIP @ 0xFFE0E2;  
  
 __no_init volatile unsigned char PP_COLSKIP @ 0xFFE0E4;  
  
 

__no_init volatile union
{
  unsigned char PP_LSBSKIP;
  struct
  {
    unsigned char RowSkip        : 4;  
    unsigned char ColSkip        : 4;  
  } PP_LSBSKIP_bit;
} @ 0xFFE0E6;
  
 

__no_init volatile union
{
  unsigned char PP_BLKCOLS;
  struct
  {
    unsigned char BlkLeft        : 4;  
    unsigned char BlkRight       : 4;  
  } PP_BLKCOLS_bit;
} @ 0xFFE0E8;
  
 

__no_init volatile union
{
  unsigned char PP_BLKROWS;
  struct
  {
    unsigned char BlkTop         : 4;  
    unsigned char BlkBot         : 4;  
  } PP_BLKROWS_bit;
} @ 0xFFE0EA;
  
 __no_init volatile unsigned char PP_IPWCOLSTART @ 0xFFE0EC;  
  
 __no_init volatile unsigned char PP_IPWCOLEND @ 0xFFE0EE;  
  
 

__no_init volatile union
{
  unsigned char PP_IPWCOLLSB;
  struct
  {
    unsigned char ColEnd         : 4;  
    unsigned char ColStart       : 4;  
  } PP_IPWCOLLSB_bit;
} @ 0xFFE0F0;
  
 __no_init volatile unsigned char PP_IPWROWSTART @ 0xFFE0F2;  
  
 __no_init volatile unsigned char PP_IPWROWEND @ 0xFFE0F4;  
  
 

__no_init volatile union
{
  unsigned char PP_IPWROWLSB;
  struct
  {
    unsigned char RowEnd         : 4;  
    unsigned char RowStart       : 4;  
  } PP_IPWROWLSB_bit;
} @ 0xFFE0F6;
  
 __no_init volatile unsigned char PP_BRIGHTRED @ 0xFFE0F8;  
  
 __no_init volatile unsigned char PP_BRIGHTGRNR @ 0xFFE0FA;  
  
 __no_init volatile unsigned char PP_BRIGHTGRNB @ 0xFFE0FC;  
  
 __no_init volatile unsigned char PP_BRIGHTBLUE @ 0xFFE0FE;  
  
 

__no_init volatile union
{
  unsigned char PP_BRIGTLSB;
  struct
  {
    unsigned char GrBOffset      : 2;  
    unsigned char BlueOffset     : 2;  
    unsigned char GrROffset      : 2;  
    unsigned char RedOffset      : 2;  
  } PP_BRIGTLSB_bit;
} @ 0xFFE100;
  
 __no_init volatile unsigned char PP_REDGAIN @ 0xFFE102;  
  
 __no_init volatile unsigned char PP_GRNRGAIN @ 0xFFE104;  
  
 __no_init volatile unsigned char PP_GRNBGAIN @ 0xFFE106;  
  
 __no_init volatile unsigned char PP_BLUEGAIN @ 0xFFE108;  
  
 

__no_init volatile union
{
  unsigned char PP_GAINLSB;
  struct
  {
    unsigned char GrBGain        : 4;  
    unsigned char BlueGain       : 4;  
    unsigned char GrRGain        : 4;  
    unsigned char RedGain        : 4;  
  } PP_GAINLSB_bit;
} @ 0xFFE10A;
  
 __no_init volatile unsigned char PP_FRMSEQNUM @ 0xFFE10C;  
  
 __no_init volatile unsigned char PP_SKIPFRAME @ 0xFFE10E;  
  
 

__no_init volatile union
{
  unsigned char PP_STATCCU1CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 2;  
  } PP_STATCCU1CONFIG_bit;
} @ 0xFFE110;
  
 

__no_init volatile union
{
  unsigned char PP_ACCU1WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_ACCU1WINCONFIG_bit;
} @ 0xFFE112;
  
 __no_init volatile unsigned char PP_ACCU1THRESHOLD @ 0xFFE114;  
  
 

__no_init volatile union
{
  unsigned char PP_STATACCU2CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_STATACCU2CONFIG_bit;
} @ 0xFFE116;
  
 

__no_init volatile union
{
  unsigned char PP_ACCU2WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_ACCU2WINCONFIG_bit;
} @ 0xFFE118;
  
 __no_init volatile unsigned char PP_ACCU2THRESHOLD @ 0xFFE11A;  
  
 

__no_init volatile union
{
  unsigned char PP_STATACCU3CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_STATACCU3CONFIG_bit;
} @ 0xFFE11C;
  
 

__no_init volatile union
{
  unsigned char PP_ACCU3WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_ACCU3WINCONFIG_bit;
} @ 0xFFE11E;
  
 __no_init volatile unsigned char PP_ACCU3THRESHOLD @ 0xFFE120;  
  
 

__no_init volatile union
{
  unsigned char PP_STATACCU4CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_STATACCU4CONFIG_bit;
} @ 0xFFE122;
  
 

__no_init volatile union
{
  unsigned char PP_ACCU4WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_ACCU4WINCONFIG_bit;
} @ 0xFFE124;
  
 __no_init volatile unsigned char PP_ACCU4THRESHOLD @ 0xFFE126;  
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD1CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_SPREAD1CONFIG_bit;
} @ 0xFFE128;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD1WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_SPREAD1WINCONFIG_bit;
} @ 0xFFE12A;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD1THRESHOLD;
  struct
  {
    unsigned char SpreadThresh   : 8;  
  } PP_SPREAD1THRESHOLD_bit;
} @ 0xFFE12C;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD2CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_SPREAD2CONFIG_bit;
} @ 0xFFE12E;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD2WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_SPREAD2WINCONFIG_bit;
} @ 0xFFE130;
  
 __no_init volatile unsigned char PP_SPREAD2THRESHOLD @ 0xFFE132;  
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD3CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_SPREAD3CONFIG_bit;
} @ 0xFFE134;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD3WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_SPREAD3WINCONFIG_bit;
} @ 0xFFE136;
  
 __no_init volatile unsigned char PP_SPREAD3THRESHOLD @ 0xFFE138;  
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD4CONFIG;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char GreenOfBlue    : 1;  
    unsigned char Blue           : 1;  
    unsigned char GreenOfRed     : 1;  
    unsigned char Red            : 1;  
    unsigned char Source         : 1;  
  } PP_SPREAD4CONFIG_bit;
} @ 0xFFE13A;
  
 

__no_init volatile union
{
  unsigned char PP_SPREAD4WINCONFIG;
  struct
  {
    unsigned char Win4Out        : 1;  
    unsigned char Win3Out        : 1;  
    unsigned char Win2Out        : 1;  
    unsigned char Win1Out        : 1;  
    unsigned char Win4In         : 1;  
    unsigned char Win3In         : 1;  
    unsigned char Win2In         : 1;  
    unsigned char Win1In         : 1;  
  } PP_SPREAD4WINCONFIG_bit;
} @ 0xFFE13C;
  
 __no_init volatile unsigned char PP_SPREAD4THRESHOLD @ 0xFFE13E;  
  
 __no_init volatile unsigned char PP_STW1ROWSTART @ 0xFFE140;  
  
 __no_init volatile unsigned char PP_STW1ROWEND @ 0xFFE142;  
  
 

__no_init volatile union
{
  unsigned char PP_STW1ROWLSB;
  struct
  {
    unsigned char RowEnd         : 4;  
    unsigned char RowStart       : 4;  
  } PP_STW1ROWLSB_bit;
} @ 0xFFE144;
  
 __no_init volatile unsigned char PP_STW1COLSTART @ 0xFFE146;  
  
 __no_init volatile unsigned char PP_STW1COLEND @ 0xFFE148;  
  
 

__no_init volatile union
{
  unsigned char PP_STW1COLLSB;
  struct
  {
    unsigned char ColEnd         : 4;  
    unsigned char ColStart       : 4;  
  } PP_STW1COLLSB_bit;
} @ 0xFFE14A;
  
 __no_init volatile unsigned char PP_STW2ROWSTART @ 0xFFE14C;  
  
 __no_init volatile unsigned char PP_STW2ROWEND @ 0xFFE14E;  
  
 

__no_init volatile union
{
  unsigned char PP_STW2ROWLSB;
  struct
  {
    unsigned char RowEnd         : 4;  
    unsigned char RowStart       : 4;  
  } PP_STW2ROWLSB_bit;
} @ 0xFFE150;
  
 __no_init volatile unsigned char PP_STW2COLSTART @ 0xFFE152;  
  
 __no_init volatile unsigned char PP_STW2COLEND @ 0xFFE154;  
  
 

__no_init volatile union
{
  unsigned char PP_STW2COLLSB;
  struct
  {
    unsigned char ColEnd         : 4;  
    unsigned char ColStart       : 4;  
  } PP_STW2COLLSB_bit;
} @ 0xFFE156;
  
 __no_init volatile unsigned char PP_STW3ROWSTART @ 0xFFE158;  
  
 __no_init volatile unsigned char PP_STW3ROWEND @ 0xFFE15A;  
  
 

__no_init volatile union
{
  unsigned char PP_STW3ROWLSB;
  struct
  {
    unsigned char RowEnd         : 4;  
    unsigned char RowStart       : 4;  
  } PP_STW3ROWLSB_bit;
} @ 0xFFE15C;
  
 __no_init volatile unsigned char PP_STW3COLSTART @ 0xFFE15E;  
  
 __no_init volatile unsigned char PP_STW3COLEND @ 0xFFE160;  
  
 

__no_init volatile union
{
  unsigned char PP_STW3COLLSB;
  struct
  {
    unsigned char ColEnd         : 4;  
    unsigned char ColStart       : 4;  
  } PP_STW3COLLSB_bit;
} @ 0xFFE162;
  
 __no_init volatile unsigned char PP_STW4ROWSTART @ 0xFFE164;  
  
 __no_init volatile unsigned char PP_STW4ROWEND @ 0xFFE166;  
  
 

__no_init volatile union
{
  unsigned char PP_STW4ROWLSB;
  struct
  {
    unsigned char RowEnd         : 4;  
    unsigned char RowStart       : 4;  
  } PP_STW4ROWLSB_bit;
} @ 0xFFE168;
  
 __no_init volatile unsigned char PP_STW4COLSTART @ 0xFFE16A;  
  
 __no_init volatile unsigned char PP_STW4COLEND @ 0xFFE16C;  
  
 

__no_init volatile union
{
  unsigned char PP_STW4COLLSB;
  struct
  {
    unsigned char ColEnd         : 4;  
    unsigned char ColStart       : 4;  
  } PP_STW4COLLSB_bit;
} @ 0xFFE16E;
  
 

__no_init volatile union
{
  unsigned char PP_DPIXCONFIG;
  struct
  {
    unsigned char reserved       : 3;  
    unsigned char Compare        : 1;  
    unsigned char Bypass         : 1;  
    unsigned char SenType        : 1;  
    unsigned char Correct        : 1;  
    unsigned char Detect         : 1;  
  } PP_DPIXCONFIG_bit;
} @ 0xFFE172;
  
 __no_init volatile unsigned char PP_DPIXTHRESH @ 0xFFE174;  
  
 

__no_init volatile union
{
  unsigned char PP_DPIXNUM0;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char DPixNum        : 6;  
  } PP_DPIXNUM0_bit;
} @ 0xFFE176;
  
 

__no_init volatile union
{
  unsigned char PP_DPIXNUM1;
  struct
  {
    unsigned char DPixNumEn      : 1;  
    unsigned char reserved       : 1;  
    unsigned char DPixThresh     : 4;  
    unsigned char DPixNum        : 2;  
  } PP_DPIXNUM1_bit;
} @ 0xFFE178;
  
 __no_init volatile unsigned char PP_DPIXROWADJUST @ 0xFFE17A;  
  
 __no_init volatile unsigned char PP_DPIXCOLADJUST @ 0xFFE17C;  
  
 

__no_init volatile union
{
  unsigned char PP_DPIXLSBADJUST;
  struct
  {
    unsigned char DPixRowAdjust  : 3;  
    unsigned char DPixColAdjust  : 4;  
    unsigned char reserved       : 1;  
  } PP_DPIXLSBADJUST_bit;
} @ 0xFFE17E;
  
 

__no_init volatile union
{
  unsigned char PP_DPIXRAMCTRL;
  struct
  {
    unsigned char reserved       : 7;  
    unsigned char RamReq         : 1;  
  } PP_DPIXRAMCTRL_bit;
} @ 0xFFE420;
  
 

__no_init volatile union
{
  unsigned char PP_DPIXRAMSTAT;
  struct
  {
    unsigned char reserved       : 7;  
    unsigned char RamStat        : 1;  
  } PP_DPIXRAMSTAT_bit;
} @ 0xFFE586;
  
 

__no_init volatile union
{
  unsigned short PP_NUMBADPIX;
  struct
  {
    unsigned short reserved      : 6;  
    unsigned short NumBadPix     : 10;  
  } PP_NUMBADPIX_bit;
} @ 0xFFE59E;
  
 __no_init volatile unsigned short PP_ACCU1RES0 @ 0xFFE5A0;  
  
 __no_init volatile unsigned short PP_ACCU1RES1 @ 0xFFE5A2;  
  
 __no_init volatile unsigned short PP_ACCU2RES0 @ 0xFFE5A4;  
  
 __no_init volatile unsigned short PP_ACCU2RES1 @ 0xFFE5A6;  
  
 __no_init volatile unsigned short PP_ACCU3RES0 @ 0xFFE5A8;  
  
 __no_init volatile unsigned short PP_ACCU3RES1 @ 0xFFE5AA;  
  
 __no_init volatile unsigned short PP_ACCU4RES0 @ 0xFFE5AC;  
  
 __no_init volatile unsigned short PP_ACCU4RES1 @ 0xFFE5AE;  
  
 __no_init volatile unsigned short PP_SPREAD1RES0 @ 0xFFE5B0;  
  
 __no_init volatile unsigned char PP_SPREAD1RES1 @ 0xFFE5B2;  
  
 __no_init volatile unsigned short PP_SPREAD2RES0 @ 0xFFE5B4;  
  
 __no_init volatile unsigned char PP_SPREAD2RES1 @ 0xFFE5B6;  
  
 __no_init volatile unsigned short PP_SPREAD3RES0 @ 0xFFE5B8;  
  
 __no_init volatile unsigned char PP_SPREAD3RES1 @ 0xFFE5BA;  
  
 __no_init volatile unsigned short PP_SPREAD4RES0 @ 0xFFE5BC;  
  
 __no_init volatile unsigned char PP_SPREAD4RES1 @ 0xFFE5BE;  
  
 

/*-------------------------------------------------------------------------
 *   Direct access video processor registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char SYS_SETCLK;
  struct
  {
    unsigned char SetCpJpegClk   : 2;  
    unsigned char SetCR16CClk    : 2;  
    unsigned char SetSenClk      : 2;  
    unsigned char JpegPwrSaveEn  : 1;  
    unsigned char CpPerSaveEn    : 1;  
  } SYS_SETCLK_bit;
} @ 0xFFE1B8;
  
 

__no_init volatile union
{
  unsigned char SYS_REGMODE;
  struct
  {
    unsigned char reserved       : 3;  
    unsigned char ForceUpdate    : 1;  
    unsigned char CacheUpdate    : 1;  
    unsigned char BlockWrite     : 1;  
    unsigned char UpdatingRegs   : 1;  
    unsigned char UpdatingCache  : 1;  
  } SYS_REGMODE_bit;
} @ 0xFFE400;
  
 

__no_init volatile union
{
  unsigned char SYS_IOCONFIG1;
  struct
  {
    unsigned char reserved1      : 3;  
    unsigned char SenInifEn      : 1;  
    unsigned char reserved2      : 4;  
  } SYS_IOCONFIG1_bit;
} @ 0xFFE406;
  
 

__no_init volatile union
{
  unsigned char SYS_PLLCONFIG0;
  struct
  {
    unsigned char PwrDnPLL       : 1;  
    unsigned char Multiply       : 3;  
    unsigned char SetVcoVoltage  : 2;  
    unsigned char PLLTestEn      : 1;  
    unsigned char VCOTestEn      : 1;  
  } SYS_PLLCONFIG0_bit;
} @ 0xFFE408;
  
 

__no_init volatile union
{
  unsigned char SYS_PLLCONFIG1;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char CpoTestEn      : 1;  
    unsigned char OscTestEn      : 1;  
    unsigned char BGTestEn       : 1;  
    unsigned char PwrDnBg        : 1;  
    unsigned char SetLoopRes     : 2;  
  } SYS_PLLCONFIG1_bit;
} @ 0xFFE40A;
  
 

__no_init volatile union
{
  unsigned char SYS_PLLCTRL;
  struct
  {
    unsigned char reserved1      : 1;  
    unsigned char FrcXtalCrClk   : 1;  
    unsigned char SoftReset      : 1;  
    unsigned char reserved2      : 2;  
    unsigned char PwrDnOsc       : 1;  
    unsigned char ClkMux2        : 1;  
    unsigned char ClkMux1        : 1;  
  } SYS_PLLCTRL_bit;
} @ 0xFFE40C;
  
 

__no_init volatile union
{
  unsigned char SYS_ENCLKS;
  struct
  {
    unsigned char reserved1      : 1;  
    unsigned char EnConfigClk    : 1;  
    unsigned char EnBpRamClk     : 1;  
    unsigned char EnSensorClk    : 1;  
    unsigned char EnUSBClk       : 1;  
    unsigned char EnJPEGClk      : 1;  
    unsigned char reserved2      : 1;  
    unsigned char EnCPClk        : 1;  
  } SYS_ENCLKS_bit;
} @ 0xFFE40E;
  
 

__no_init volatile union
{
  unsigned char SYS_CLKSEL;
  struct
  {
    unsigned char reserved       : 5;  
    unsigned char TstClkSel      : 3;  
  } SYS_CLKSEL_bit;
} @ 0xFFE410;
  
 

__no_init volatile union
{
  unsigned char SYS_TESTMODE;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char DvpRamTstEn    : 1;  
    unsigned char OscTstEn       : 1;  
    unsigned char TstScalingRAMs : 1;  
    unsigned char PLLTestAnalogOutMode : 1;  
    unsigned char PLLTestAnalogMuxCtrl : 1;  
    unsigned char PLLTestDigitalInMuxCtrl : 1;  
    unsigned char PLLTestMode    : 1;  
  } SYS_TESTMODE_bit;
} @ 0xFFE41A;
  
 

/*-------------------------------------------------------------------------
 *   JPEG encoder registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short JPEG_CTRL0;
  struct
  {
    unsigned short reserved      : 15;  
    unsigned short StartStop     : 1;  
  } JPEG_CTRL0_bit;
} @ 0xFE0700;
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG0;
  struct
  {
    unsigned short reserved      : 13;  
    unsigned short Re            : 1;  
    unsigned short NCol          : 2;  
  } JPEG_MCUCFG0_bit;
} @ 0xFE0702;
  
 __no_init volatile unsigned short JPEG_MCUCFG1 @ 0xFE0704;  
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG2;
  struct
  {
    unsigned short reserved      : 6;  
    unsigned short NMCU          : 10;  
  } JPEG_MCUCFG2_bit;
} @ 0xFE0706;
  
 __no_init volatile unsigned short JPEG_MCUCFG3 @ 0xFE0708;  
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG4;
  struct
  {
    unsigned short reserved      : 9;  
    unsigned short Nblock0       : 4;  
    unsigned short QT0           : 2;  
    unsigned short HA0           : 1;  
    unsigned short HD0           : 1;  
  } JPEG_MCUCFG4_bit;
} @ 0xFE070A;
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG5;
  struct
  {
    unsigned short reserved      : 9;  
    unsigned short Nblock1       : 4;  
    unsigned short QT1           : 2;  
    unsigned short HA1           : 1;  
    unsigned short HD1           : 1;  
  } JPEG_MCUCFG5_bit;
} @ 0xFE070C;
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG6;
  struct
  {
    unsigned short reserved      : 9;  
    unsigned short Nblock2       : 4;  
    unsigned short QT2           : 2;  
    unsigned short HA2           : 1;  
    unsigned short HD2           : 1;  
  } JPEG_MCUCFG6_bit;
} @ 0xFE070E;
  
 

__no_init volatile union
{
  unsigned short JPEG_MCUCFG7;
  struct
  {
    unsigned short reserved      : 9;  
    unsigned short Nblock3       : 4;  
    unsigned short QT3           : 2;  
    unsigned short HA3           : 1;  
    unsigned short HD3           : 1;  
  } JPEG_MCUCFG7_bit;
} @ 0xFE0710;
  
 

__no_init volatile union
{
  unsigned short JPEG_CTRL1;
  struct
  {
    unsigned short ThOut         : 2;  
    unsigned short ThSrc         : 2;  
    unsigned short JPEGOut       : 2;  
    unsigned short JPEGSrc       : 2;  
    unsigned short ThDCK         : 1;  
    unsigned short JDCK          : 1;  
    unsigned short reserved      : 4;  
    unsigned short SW_RESET      : 1;  
  } JPEG_CTRL1_bit;
} @ 0xFE0712;
  
 

__no_init volatile union
{
  unsigned short JPEG_VIDCFG;
  struct
  {
    unsigned short ImageFormatHigh : 3;  
    unsigned short AutoStart     : 1;  
    unsigned short InsertEOI     : 1;  
    unsigned short ImageFormatLow : 2;  
    unsigned short HMCU          : 9;  
  } JPEG_VIDCFG_bit;
} @ 0xFE0714;
  
 __no_init volatile unsigned short JPEG_CIZL @ 0xFE0716;  
  
 __no_init volatile unsigned short JPEG_CIZM @ 0xFE0718;  
  
 __no_init volatile unsigned short JPEG_CIZH @ 0xFE071A;  
  
 __no_init volatile unsigned short JPEG_SWRWP @ 0xFE071C;  
  
 

__no_init volatile union
{
  unsigned short JPEG_SWSTAT;
  struct
  {
    unsigned short reserved1     : 12;  
    unsigned short Busy          : 1;  
    unsigned short ComprDone     : 1;  
    unsigned short reserved2     : 2;  
    unsigned short DataPortValid : 1;  
  } JPEG_SWSTAT_bit;
} @ 0xFE071E;
  
 

__no_init volatile union
{
  unsigned short JPEG_INTC;
  struct
  {
    unsigned short IRQ_G_En      : 1;  
    unsigned short reserved      : 7;  
    unsigned short IRQ_En        : 8;  
  } JPEG_INTC_bit;
} @ 0xFE0722;
  
 

__no_init volatile union
{
  unsigned short JPEG_INTS;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short IRQ           : 8;  
  } JPEG_INTS_bit;
} @ 0xFE0724;
  
 __no_init volatile unsigned short JPEG_BIUSTL @ 0xFE0740;  
  
 

__no_init volatile union
{
  unsigned short JPEG_BIUSTH;
  struct
  {
    unsigned short reserved      : 6;  
    unsigned short ZoneSelect    : 2;  
    unsigned short BaseAddr      : 8;  
  } JPEG_BIUSTH_bit;
} @ 0xFE0742;
  
 __no_init volatile unsigned short JPEG_BIUENDL @ 0xFE0744;  
  
 

__no_init volatile union
{
  unsigned short JPEG_BIUENDH;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short EndAddr       : 8;  
  } JPEG_BIUENDH_bit;
} @ 0xFE0746;
  
 

__no_init volatile union
{
  unsigned short JPEG_BIUSTAT;
  struct
  {
    unsigned short reserved      : 13;  
    unsigned short STAT          : 2;  
    unsigned short Rdy           : 1;  
  } JPEG_BIUSTAT_bit;
} @ 0xFE0748;
  
 

__no_init volatile union
{
  unsigned short JPEG_BIURB;
  struct
  {
    unsigned short reserved      : 12;  
    unsigned short BufRange      : 4;  
  } JPEG_BIURB_bit;
} @ 0xFE074A;
  
 __no_init volatile unsigned short Th_BIUSTL @ 0xFE0750;  
  
 

__no_init volatile union
{
  unsigned short Th_BIUSTH;
  struct
  {
    unsigned short reserved      : 6;  
    unsigned short ZoneSelect    : 2;  
    unsigned short BaseAddr      : 8;  
  } Th_BIUSTH_bit;
} @ 0xFE0752;
  
 __no_init volatile unsigned short Th_BIUENDL @ 0xFE0754;  
  
 __no_init volatile unsigned short Th_BIUENDH @ 0xFE0756;  
  
 

__no_init volatile union
{
  unsigned short Th_BIUSTAT;
  struct
  {
    unsigned short reserved      : 13;  
    unsigned short STAT          : 2;  
    unsigned short Rdy           : 1;  
  } Th_BIUSTAT_bit;
} @ 0xFE0758;
  
 

__no_init volatile union
{
  unsigned short Th_BIURB;
  struct
  {
    unsigned short reserved      : 12;  
    unsigned short BufRange      : 4;  
  } Th_BIURB_bit;
} @ 0xFE0758;
  
 

__no_init volatile union
{
  unsigned short JPEG_BIUCFG;
  struct
  {
    unsigned short reserved      : 15;  
    unsigned short Ewr           : 1;  
  } JPEG_BIUCFG_bit;
} @ 0xFE0760;
  
 

__no_init volatile union
{
  unsigned short JPEG_STATIC;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short Bw            : 1;  
    unsigned short               : 1;  
    unsigned short Hold          : 1;  
    unsigned short Wait          : 1;  
  } JPEG_STATIC_bit;
} @ 0xFE0762;
  
 

__no_init volatile union
{
  unsigned short Th_BIUCFG;
  struct
  {
    unsigned short reserved      : 15;  
    unsigned short Ewr           : 1;  
  } Th_BIUCFG_bit;
} @ 0xFE0770;
  
 

__no_init volatile union
{
  unsigned short Th_STATIC;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short Bw            : 1;  
    unsigned short               : 1;  
    unsigned short Hold          : 2;  
    unsigned short Wait          : 2;  
  } Th_STATIC_bit;
} @ 0xFE0772;
  
 

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short DMA_ADCA0L @ 0xFFF900;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA0H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA0H_bit;
} @ 0xFFF902;
  
 __no_init volatile unsigned short DMA_ADRA0L @ 0xFFF904;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA0H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA0H_bit;
} @ 0xFFF906;
  
 __no_init volatile unsigned short DMA_ADCB0L @ 0xFFF908;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB0H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdrCont   : 8;  
  } DMA_ADCB0H_bit;
} @ 0xFFF90A;
  
 __no_init volatile unsigned short DMA_ADRB0L @ 0xFFF90C;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB0H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADRB0H_bit;
} @ 0xFFF90C;
  
 __no_init volatile unsigned short DMA_BLTC0 @ 0xFFF90E;  
  
 __no_init volatile unsigned short DMA_BLTR0 @ 0xFFF914;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL0;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL0_bit;
} @ 0xFFF91C;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT0;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT0_bit;
} @ 0xFFF91E;
  
 __no_init volatile unsigned short DMA_ADCA1L @ 0xFFF920;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA1H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA1H_bit;
} @ 0xFFF922;
  
 __no_init volatile unsigned short DMA_ADRA1L @ 0xFFF924;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA1H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA1H_bit;
} @ 0xFFF926;
  
 __no_init volatile unsigned short DMA_ADCB1L @ 0xFFF928;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB1H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADCB1H_bit;
} @ 0xFFF92A;
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB1H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRB1H_bit;
} @ 0xFFF92C;
  
 __no_init volatile unsigned short DMA_ADRB1L @ 0xFFF92E;  
  
 __no_init volatile unsigned short DMA_BLTC1 @ 0xFFF930;  
  
 __no_init volatile unsigned short DMA_BLTR1 @ 0xFFF934;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL1;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL1_bit;
} @ 0xFFF93C;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT1;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT1_bit;
} @ 0xFFF93E;
  
 __no_init volatile unsigned short DMA_ADCA2L @ 0xFFF940;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA2H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA2H_bit;
} @ 0xFFF942;
  
 __no_init volatile unsigned short DMA_ADRA2L @ 0xFFF944;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA2H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA2H_bit;
} @ 0xFFF946;
  
 __no_init volatile unsigned short DMA_ADCB2L @ 0xFFF948;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB2H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdrCont   : 8;  
  } DMA_ADCB2H_bit;
} @ 0xFFF94A;
  
 __no_init volatile unsigned short DMA_ADRB2L @ 0xFFF94C;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB2H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADRB2H_bit;
} @ 0xFFF94E;
  
 __no_init volatile unsigned short DMA_BLTC2 @ 0xFFF950;  
  
 __no_init volatile unsigned short DMA_BLTR2 @ 0xFFF954;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL2;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL2_bit;
} @ 0xFFF95C;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT2;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT2_bit;
} @ 0xFFF95E;
  
 __no_init volatile unsigned short DMA_ADCA3L @ 0xFFF960;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA3H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA3H_bit;
} @ 0xFFF962;
  
 __no_init volatile unsigned short DMA_ADRA3L @ 0xFFF964;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA3H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA3H_bit;
} @ 0xFFF966;
  
 __no_init volatile unsigned short DMA_ADCB3L @ 0xFFF968;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB3H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdrCont   : 8;  
  } DMA_ADCB3H_bit;
} @ 0xFFF96A;
  
 __no_init volatile unsigned short DMA_ADRB3L @ 0xFFF96C;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB3H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADRB3H_bit;
} @ 0xFFF96E;
  
 __no_init volatile unsigned short DMA_BLTC3 @ 0xFFF970;  
  
 __no_init volatile unsigned short DMA_BLTR3 @ 0xFFF974;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL3;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL3_bit;
} @ 0xFFF97C;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT3;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT3_bit;
} @ 0xFFF97E;
  
 __no_init volatile unsigned short DMA_ADCA4L @ 0xFFF980;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA4H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA4H_bit;
} @ 0xFFF982;
  
 __no_init volatile unsigned short DMA_ADRA4L @ 0xFFF984;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA4H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA4H_bit;
} @ 0xFFF986;
  
 __no_init volatile unsigned short DMA_ADCB4L @ 0xFFF988;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB4H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdrCont   : 8;  
  } DMA_ADCB4H_bit;
} @ 0xFFF98A;
  
 __no_init volatile unsigned short DMA_ADRB4L @ 0xFFF98C;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB4H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADRB4H_bit;
} @ 0xFFF98E;
  
 __no_init volatile unsigned short DMA_BLTC4 @ 0xFFF990;  
  
 __no_init volatile unsigned short DMA_BLTR4 @ 0xFFF994;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL4;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL4_bit;
} @ 0xFFF99C;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT4;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT4_bit;
} @ 0xFFF99E;
  
 __no_init volatile unsigned short DMA_ADCA5L @ 0xFFF9A0;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCA5H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdrCont   : 8;  
  } DMA_ADCA5H_bit;
} @ 0xFFF9A2;
  
 __no_init volatile unsigned short DMA_ADRA5L @ 0xFFF9A4;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRA5H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevAAdr       : 8;  
  } DMA_ADRA5H_bit;
} @ 0xFFF9A6;
  
 __no_init volatile unsigned short DMA_ADCB5L @ 0xFFF9A8;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADCB5H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdrCont   : 8;  
  } DMA_ADCB5H_bit;
} @ 0xFFF9AA;
  
 __no_init volatile unsigned short DMA_ADRB5L @ 0xFFF9AC;  
  
 

__no_init volatile union
{
  unsigned short DMA_ADRB5H;
  struct
  {
    unsigned short reserved      : 8;  
    unsigned short DevBAdr       : 8;  
  } DMA_ADRB5H_bit;
} @ 0xFFF9AE;
  
 __no_init volatile unsigned short DMA_BLTC5 @ 0xFFF9B0;  
  
 __no_init volatile unsigned short DMA_BLTR5 @ 0xFFF9B4;  
  
 

__no_init volatile union
{
  unsigned short DMA_CNTL5;
  struct
  {
    unsigned short reserved      : 1;  
    unsigned short Incb          : 2;  
    unsigned short Adb           : 1;  
    unsigned short Inca          : 2;  
    unsigned short Ada           : 1;  
    unsigned short SwRq          : 1;  
    unsigned short Bpc           : 1;  
    unsigned short Ot            : 1;  
    unsigned short Dir           : 1;  
    unsigned short Ind           : 1;  
    unsigned short Tcs           : 1;  
    unsigned short Eovr          : 1;  
    unsigned short Etc           : 1;  
    unsigned short ChEn          : 1;  
  } DMA_CNTL5_bit;
} @ 0xFFF9BC;
  
 

__no_init volatile union
{
  unsigned char DMA_STAT5;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Vld            : 1;  
    unsigned char Chac           : 1;  
    unsigned char Ovr            : 1;  
    unsigned char Tc             : 1;  
  } DMA_STAT5_bit;
} @ 0xFFF9BE;
  
 

/*-------------------------------------------------------------------------
 *   BUI registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char BUI_BCFG;
  struct
  {
    unsigned char reserved       : 5;  
    unsigned char Istl           : 1;  
    unsigned char Obr            : 1;  
    unsigned char Ewr            : 1;  
  } BUI_BCFG_bit;
} @ 0xFFFA40;
  
 

__no_init volatile union
{
  unsigned short BUI_IOCFG;
  struct
  {
    unsigned short reserved      : 3;  
    unsigned short CF            : 1;  
    unsigned short               : 2;  
    unsigned short Ipst          : 1;  
    unsigned short               : 1;  
    unsigned short Bw            : 1;  
    unsigned short               : 2;  
    unsigned short Hold          : 2;  
    unsigned short Wait          : 2;  
  } BUI_IOCFG_bit;
} @ 0xFFFA42;
  
 

__no_init volatile union
{
  unsigned short BUI_SZCFG0;
  struct
  {
    unsigned short reserved      : 3;  
    unsigned short CF            : 1;  
    unsigned short Fre           : 1;  
    unsigned short Ipre          : 1;  
    unsigned short Ipst          : 1;  
    unsigned short               : 1;  
    unsigned short Bw            : 1;  
    unsigned short Wbr           : 1;  
    unsigned short Rbe           : 1;  
    unsigned short Hold          : 2;  
    unsigned short Wait          : 2;  
  } BUI_SZCFG0_bit;
} @ 0xFFFA44;
  
 

__no_init volatile union
{
  unsigned short BUI_SZCFG1;
  struct
  {
    unsigned short reserved      : 3;  
    unsigned short CF            : 1;  
    unsigned short Fre           : 1;  
    unsigned short Ipre          : 1;  
    unsigned short Ipst          : 1;  
    unsigned short               : 1;  
    unsigned short Bw            : 1;  
    unsigned short Wbr           : 1;  
    unsigned short Rbe           : 1;  
    unsigned short Hold          : 2;  
    unsigned short Wait          : 2;  
  } BUI_SZCFG1_bit;
} @ 0xFFFA46;
  
 

__no_init volatile union
{
  unsigned short BUI_SZCFG2;
  struct
  {
    unsigned short reserved      : 3;  
    unsigned short CF            : 1;  
    unsigned short Fre           : 1;  
    unsigned short Ipre          : 1;  
    unsigned short Ipst          : 1;  
    unsigned short               : 1;  
    unsigned short Bw            : 1;  
    unsigned short Wbr           : 1;  
    unsigned short Rbe           : 1;  
    unsigned short Hold          : 2;  
    unsigned short Wait          : 2;  
  } BUI_SZCFG2_bit;
} @ 0xFFFA48;
  
 

/*-------------------------------------------------------------------------
 *   USB node registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char USB_MCNTRL;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char Nat            : 1;  
    unsigned char                : 2;  
    unsigned char USBEn          : 1;  
  } USB_MCNTRL_bit;
} @ 0xFFFD00;
  
 

__no_init volatile union
{
  unsigned char XCVRDIAG;
  struct
  {
    unsigned char Vpin           : 1;  
    unsigned char Vmin           : 1;  
    unsigned char Rcv            : 1;  
    unsigned char reserved       : 1;  
    unsigned char Test           : 1;  
    unsigned char TxPlus         : 1;  
    unsigned char TxMinus        : 1;  
    unsigned char TxEn           : 1;  
  } XCVRDIAG_bit;
} @ 0xFFFD02;
  
 

__no_init volatile union
{
  unsigned char USB_TCR;
  struct
  {
    unsigned char Vadj           : 3;  
    unsigned char Cad            : 5;  
  } USB_TCR_bit;
} @ 0xFFFD04;
  
 

__no_init volatile union
{
  unsigned char USB_UTR;
  struct
  {
    unsigned char Diag           : 3;  
    unsigned char Ncrc           : 1;  
    unsigned char Sf             : 1;  
    unsigned char reserved       : 3;  
  } USB_UTR_bit;
} @ 0xFFFD06;
  
 

__no_init volatile union
{
  unsigned char USB_FAR;
  struct
  {
    unsigned char AdEn           : 1;  
    unsigned char Ad             : 7;  
  } USB_FAR_bit;
} @ 0xFFFD08;
  
 

__no_init volatile union
{
  unsigned char USB_NFSR;
  struct
  {
    unsigned char reserved       : 6;  
    unsigned char Nfs            : 2;  
  } USB_NFSR_bit;
} @ 0xFFFD0A;
  
 

__no_init volatile union
{
  unsigned char USB_MAEV;
  struct
  {
    unsigned char Intr           : 1;  
    unsigned char RxEv           : 1;  
    unsigned char Uld            : 1;  
    unsigned char Nak            : 1;  
    unsigned char Frame          : 1;  
    unsigned char TxEv           : 1;  
    unsigned char Alt            : 1;  
    unsigned char Warn           : 1;  
  } USB_MAEV_bit;
} @ 0xFFFD0C;
  
 

__no_init volatile union
{
  unsigned char USB_MAMSK;
  struct
  {
    unsigned char Intr           : 1;  
    unsigned char RxEv           : 1;  
    unsigned char Uld            : 1;  
    unsigned char Nak            : 1;  
    unsigned char Frame          : 1;  
    unsigned char TxEv           : 1;  
    unsigned char Alt            : 1;  
    unsigned char Warn           : 1;  
  } USB_MAMSK_bit;
} @ 0xFFFD0E;
  
 

__no_init volatile union
{
  unsigned char USB_ALTEV;
  struct
  {
    unsigned char Resume         : 1;  
    unsigned char Reset          : 1;  
    unsigned char Sd5            : 1;  
    unsigned char Sd3            : 1;  
    unsigned char Eop            : 1;  
    unsigned char DMA            : 1;  
    unsigned char reserved       : 1;  
  } USB_ALTEV_bit;
} @ 0xFFFD10;
  
 

__no_init volatile union
{
  unsigned char USB_ALTMSK;
  struct
  {
    unsigned char Resume         : 1;  
    unsigned char Reset          : 1;  
    unsigned char Sd5            : 1;  
    unsigned char Sd3            : 1;  
    unsigned char Eop            : 1;  
    unsigned char DMA            : 1;  
    unsigned char reserved       : 1;  
  } USB_ALTMSK_bit;
} @ 0xFFFD12;
  
 

__no_init volatile union
{
  unsigned char USB_TXEV;
  struct
  {
    unsigned char TxUndrRn       : 4;  
    unsigned char TxFifo         : 4;  
  } USB_TXEV_bit;
} @ 0xFFFD14;
  
 

__no_init volatile union
{
  unsigned char USB_TXMSK;
  struct
  {
    unsigned char TxUndrRn       : 4;  
    unsigned char TxFifo         : 4;  
  } USB_TXMSK_bit;
} @ 0xFFFD16;
  
 

__no_init volatile union
{
  unsigned char USB_RXEV;
  struct
  {
    unsigned char RxOvrRn        : 4;  
    unsigned char RxFifo         : 4;  
  } USB_RXEV_bit;
} @ 0xFFFD18;
  
 

__no_init volatile union
{
  unsigned char USB_RXMSK;
  struct
  {
    unsigned char RxOvrRn        : 4;  
    unsigned char RxFifo         : 4;  
  } USB_RXMSK_bit;
} @ 0xFFFD1A;
  
 

__no_init volatile union
{
  unsigned char USB_NAKEV;
  struct
  {
    unsigned char Out            : 4;  
    unsigned char In             : 4;  
  } USB_NAKEV_bit;
} @ 0xFFFD1C;
  
 

__no_init volatile union
{
  unsigned char USB_NAKMASK;
  struct
  {
    unsigned char Out            : 4;  
    unsigned char In             : 4;  
  } USB_NAKMASK_bit;
} @ 0xFFFD1E;
  
 

__no_init volatile union
{
  unsigned char USB_FWEV;
  struct
  {
    unsigned char RxWarn         : 3;  
    unsigned char                : 1;  
    unsigned char TxWarn         : 3;  
    unsigned char                : 1;  
  } USB_FWEV_bit;
} @ 0xFFFD20;
  
 

__no_init volatile union
{
  unsigned char USB_FWMSK;
  struct
  {
    unsigned char RxWarn         : 3;  
    unsigned char                : 1;  
    unsigned char TxWarn         : 3;  
    unsigned char                : 1;  
  } USB_FWMSK_bit;
} @ 0xFFFD22;
  
 

__no_init volatile union
{
  unsigned char USB_FNH;
  struct
  {
    unsigned char MF             : 1;  
    unsigned char UL             : 1;  
    unsigned char RFC            : 1;  
    unsigned char reserved       : 2;  
    unsigned char FN             : 2;  
  } USB_FNH_bit;
} @ 0xFFFD24;
  
 __no_init volatile unsigned char USB_FNL @ 0xFFFD26;  
  
 

__no_init volatile union
{
  unsigned char USB_DMACNTRL;
  struct
  {
    unsigned char Den            : 1;  
    unsigned char IgnRxTgl       : 1;  
    unsigned char Dtgl           : 1;  
    unsigned char Adma           : 1;  
    unsigned char DMOD           : 1;  
    unsigned char DSRC           : 3;  
  } USB_DMACNTRL_bit;
} @ 0xFFFD28;
  
 

__no_init volatile union
{
  unsigned char USB_DMAEV;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char NTGL           : 1;  
    unsigned char ARDY           : 1;  
    unsigned char DSIZ           : 1;  
    unsigned char DCNT           : 1;  
    unsigned char DERR           : 1;  
    unsigned char DSHLT          : 1;  
  } USB_DMAEV_bit;
} @ 0xFFFD2A;
  
 

__no_init volatile union
{
  unsigned char USB_DMAMSK;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char DSIZ           : 1;  
    unsigned char DCNT           : 1;  
    unsigned char DERR           : 1;  
    unsigned char DSHLT          : 1;  
  } USB_DMAMSK_bit;
} @ 0xFFFD2C;
  
 __no_init volatile unsigned char USB_MIR @ 0xFFFD2E;  
  
 __no_init volatile unsigned char USB_DMACNT @ 0xFFFD30;  
  
 

__no_init volatile union
{
  unsigned char USB_DMAERR;
  struct
  {
    unsigned char AEH            : 1;  
    unsigned char DMAerrCNT      : 7;  
  } USB_DMAERR_bit;
} @ 0xFFFD32;
  
 

__no_init volatile union
{
  unsigned char USB_EPCO;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char DEF            : 1;  
    unsigned char reserved       : 2;  
    unsigned char EP             : 4;  
  } USB_EPCO_bit;
} @ 0xFFFD40;
  
 __no_init volatile unsigned char USB_TXD0 @ 0xFFFD42;  
  
 

__no_init volatile union
{
  unsigned char USB_TXS0;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char AckStat1       : 1;  
    unsigned char AckStat2       : 1;  
    unsigned char TxDone         : 1;  
    unsigned char TxCount        : 4;  
  } USB_TXS0_bit;
} @ 0xFFFD44;
  
 

__no_init volatile union
{
  unsigned char USB_TXC0;
  struct
  {
    unsigned char reserved       : 3;  
    unsigned char IgnIn          : 1;  
    unsigned char Flush          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char                : 1;  
    unsigned char TxEn           : 1;  
  } USB_TXC0_bit;
} @ 0xFFFD46;
  
 __no_init volatile unsigned char USB_RXD0 @ 0xFFFD4A;  
  
 

__no_init volatile union
{
  unsigned char USB_RXS0;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char SetUp          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char RxLast         : 1;  
    unsigned char RCount         : 4;  
  } USB_RXS0_bit;
} @ 0xFFFD4C;
  
 

__no_init volatile union
{
  unsigned char USB_EPC1;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC1_bit;
} @ 0xFFFD50;
  
 __no_init volatile unsigned char USB_TXD1 @ 0xFFFD52;  
  
 

__no_init volatile union
{
  unsigned char USB_TXS1;
  struct
  {
    unsigned char TxRun          : 1;  
    unsigned char AckStat        : 1;  
    unsigned char TxDone         : 1;  
    unsigned char TxCount        : 5;  
  } USB_TXS1_bit;
} @ 0xFFFD54;
  
 

__no_init volatile union
{
  unsigned char USB_TXC1;
  struct
  {
    unsigned char IgnIsoMsk      : 1;  
    unsigned char Tfwl           : 2;  
    unsigned char RFF            : 1;  
    unsigned char Flush          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char Last           : 1;  
    unsigned char TxEn           : 1;  
  } USB_TXC1_bit;
} @ 0xFFFD56;
  
 

__no_init volatile union
{
  unsigned char USB_EPC2;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC2_bit;
} @ 0xFFFD58;
  
 __no_init volatile unsigned char USB_RXD1 @ 0xFFFD5A;  
  
 

__no_init volatile union
{
  unsigned char USB_RXS1;
  struct
  {
    unsigned char RxErr          : 1;  
    unsigned char SetUp          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char RxLast         : 1;  
    unsigned char RxCount        : 4;  
  } USB_RXS1_bit;
} @ 0xFFFD5C;
  
 

__no_init volatile union
{
  unsigned char USB_RXC1;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char Rfwl           : 1;  
    unsigned char                : 1;  
    unsigned char Flush          : 1;  
    unsigned char IgnSetup       : 1;  
    unsigned char                : 1;  
    unsigned char RxEn           : 1;  
  } USB_RXC1_bit;
} @ 0xFFFD5E;
  
 

__no_init volatile union
{
  unsigned char USB_EPC3;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC3_bit;
} @ 0xFFFD60;
  
 __no_init volatile unsigned char USB_TXD2 @ 0xFFFD62;  
  
 

__no_init volatile union
{
  unsigned char USB_TXS2;
  struct
  {
    unsigned char TxRun          : 1;  
    unsigned char AckStat        : 1;  
    unsigned char TxDone         : 1;  
    unsigned char TxCount        : 5;  
  } USB_TXS2_bit;
} @ 0xFFFD64;
  
 

__no_init volatile union
{
  unsigned char USB_TXC2;
  struct
  {
    unsigned char IgnIsoMsk      : 1;  
    unsigned char Tfwl           : 2;  
    unsigned char RFF            : 1;  
    unsigned char Flush          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char Last           : 1;  
    unsigned char TxEn           : 1;  
  } USB_TXC2_bit;
} @ 0xFFFD66;
  
 

__no_init volatile union
{
  unsigned char USB_EPC4;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC4_bit;
} @ 0xFFFD68;
  
 __no_init volatile unsigned char USB_RXD2 @ 0xFFFD6A;  
  
 

__no_init volatile union
{
  unsigned char USB_RXS2;
  struct
  {
    unsigned char RxErr          : 1;  
    unsigned char SetUp          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char RxLast         : 1;  
    unsigned char RxCount        : 4;  
  } USB_RXS2_bit;
} @ 0xFFFD6C;
  
 

__no_init volatile union
{
  unsigned char USB_RXC2;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char Rfwl           : 1;  
    unsigned char                : 1;  
    unsigned char Flush          : 1;  
    unsigned char IgnSetup       : 1;  
    unsigned char                : 1;  
    unsigned char RxEn           : 1;  
  } USB_RXC2_bit;
} @ 0xFFFD6E;
  
 

__no_init volatile union
{
  unsigned char USB_EPC5;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC5_bit;
} @ 0xFFFD70;
  
 __no_init volatile unsigned char USB_TXD3 @ 0xFFFD72;  
  
 

__no_init volatile union
{
  unsigned char USB_TXS3;
  struct
  {
    unsigned char TxRun          : 1;  
    unsigned char AckStat        : 1;  
    unsigned char TxDone         : 1;  
    unsigned char TxCount        : 5;  
  } USB_TXS3_bit;
} @ 0xFFFD74;
  
 

__no_init volatile union
{
  unsigned char USB_TXC3;
  struct
  {
    unsigned char IgnIsoMsk      : 1;  
    unsigned char Tfwl           : 2;  
    unsigned char RFF            : 1;  
    unsigned char Flush          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char Last           : 1;  
    unsigned char TxEn           : 1;  
  } USB_TXC3_bit;
} @ 0xFFFD76;
  
 

__no_init volatile union
{
  unsigned char USB_EPC6;
  struct
  {
    unsigned char Stall          : 1;  
    unsigned char reserved       : 1;  
    unsigned char ISO            : 1;  
    unsigned char EpEn           : 1;  
    unsigned char EP             : 4;  
  } USB_EPC6_bit;
} @ 0xFFFD78;
  
 __no_init volatile unsigned char USB_RXD3 @ 0xFFFD7A;  
  
 

__no_init volatile union
{
  unsigned char USB_RXS3;
  struct
  {
    unsigned char RxErr          : 1;  
    unsigned char SetUp          : 1;  
    unsigned char Toggle         : 1;  
    unsigned char RxLast         : 1;  
    unsigned char RxCount        : 4;  
  } USB_RXS3_bit;
} @ 0xFFFD7C;
  
 

__no_init volatile union
{
  unsigned char USB_RXC3;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char Rfwl           : 1;  
    unsigned char                : 1;  
    unsigned char Flush          : 1;  
    unsigned char IgnSetup       : 1;  
    unsigned char                : 1;  
    unsigned char RxEn           : 1;  
  } USB_RXC3_bit;
} @ 0xFFFD7E;
  
 

/*-------------------------------------------------------------------------
 *   Interrupt controller registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char ICU_IVCT;
  struct
  {
    unsigned char reserved       : 2;  
    unsigned char Intvect        : 4;  
  } ICU_IVCT_bit;
} @ 0xFFFE00;
  
 

__no_init volatile union
{
  unsigned short ICU_ISTAT0;
  struct
  {
    unsigned short Ist15         : 1;  
    unsigned short Ist14         : 1;  
    unsigned short Ist13         : 1;  
    unsigned short Ist12         : 1;  
    unsigned short Ist11         : 1;  
    unsigned short Ist10         : 1;  
    unsigned short Ist9          : 1;  
    unsigned short Ist8          : 1;  
    unsigned short Ist7          : 1;  
    unsigned short Ist6          : 1;  
    unsigned short Ist5          : 1;  
    unsigned short Ist4          : 1;  
    unsigned short Ist3          : 1;  
    unsigned short Ist2          : 1;  
    unsigned short Ist1          : 1;  
    unsigned short reserved      : 1;  
  } ICU_ISTAT0_bit;
} @ 0xFFFE0A;
  
 

__no_init volatile union
{
  unsigned short ICU_ISTAT1;
  struct
  {
    unsigned short Ist31         : 1;  
    unsigned short Ist30         : 1;  
    unsigned short Ist29         : 1;  
    unsigned short Ist28         : 1;  
    unsigned short Ist27         : 1;  
    unsigned short Ist26         : 1;  
    unsigned short Ist25         : 1;  
    unsigned short Ist24         : 1;  
    unsigned short Ist23         : 1;  
    unsigned short Ist22         : 1;  
    unsigned short Ist21         : 1;  
    unsigned short Ist20         : 1;  
    unsigned short Ist19         : 1;  
    unsigned short Ist18         : 1;  
    unsigned short Ist17         : 1;  
    unsigned short Ist16         : 1;  
  } ICU_ISTAT1_bit;
} @ 0xFFFE0C;
  
 

__no_init volatile union
{
  unsigned short ICU_IENA0;
  struct
  {
    unsigned short IEna15        : 1;  
    unsigned short IEna14        : 1;  
    unsigned short IEna13        : 1;  
    unsigned short IEna12        : 1;  
    unsigned short IEna11        : 1;  
    unsigned short IEna10        : 1;  
    unsigned short IEna9         : 1;  
    unsigned short IEna8         : 1;  
    unsigned short IEna7         : 1;  
    unsigned short IEna6         : 1;  
    unsigned short IEna5         : 1;  
    unsigned short IEna4         : 1;  
    unsigned short IEna3         : 1;  
    unsigned short IEna2         : 1;  
    unsigned short IEna1         : 1;  
    unsigned short reserved      : 1;  
  } ICU_IENA0_bit;
} @ 0xFFFE0E;
  
 

__no_init volatile union
{
  unsigned short ICU_IENA1;
  struct
  {
    unsigned short IEna31        : 1;  
    unsigned short IEna30        : 1;  
    unsigned short IEna29        : 1;  
    unsigned short IEna28        : 1;  
    unsigned short IEna27        : 1;  
    unsigned short IEna26        : 1;  
    unsigned short IEna25        : 1;  
    unsigned short IEna24        : 1;  
    unsigned short IEna23        : 1;  
    unsigned short IEna22        : 1;  
    unsigned short IEna21        : 1;  
    unsigned short IEna20        : 1;  
    unsigned short IEna19        : 1;  
    unsigned short IEna18        : 1;  
    unsigned short IEna17        : 1;  
    unsigned short IEna16        : 1;  
  } ICU_IENA1_bit;
} @ 0xFFFE10;
  
 

__no_init volatile union
{
  unsigned short ICU_IDBG;
  struct
  {
    unsigned short reserved      : 4;  
    unsigned short IrqVect       : 6;  
    unsigned short IntVect       : 6;  
  } ICU_IDBG_bit;
} @ 0xFFFE1A;
  
 

__no_init volatile union
{
  unsigned short ICU_ITEST0;
  struct
  {
    unsigned short Int           : 15;  
    unsigned short reserved      : 1;  
  } ICU_ITEST0_bit;
} @ 0xFFFE1C;
  
 

__no_init volatile union
{
  unsigned short ICU_ITEST1;
  struct
  {
    unsigned short Int           : 15;  
    unsigned short reserved      : 1;  
  } ICU_ITEST1_bit;
} @ 0xFFFE1E;
  
 

/*-------------------------------------------------------------------------
 *   MICROWIRE data registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short MW_DAT @ 0xFFFE40;  
  
 

__no_init volatile union
{
  unsigned short MW_CTL1;
  struct
  {
    unsigned short Scdv          : 9;  
    unsigned short Scidi         : 1;  
    unsigned short Scm           : 1;  
    unsigned short Eiw           : 1;  
    unsigned short Eir           : 1;  
    unsigned short Eio           : 1;  
    unsigned short Echo          : 1;  
    unsigned short Mns           : 1;  
    unsigned short Mwen          : 1;  
  } MW_CTL1_bit;
} @ 0xFFFE42;
  
 

__no_init volatile union
{
  unsigned short MW_STAT;
  struct
  {
    unsigned short reserved      : 13;  
    unsigned short Ovr           : 1;  
    unsigned short Rbf           : 1;  
    unsigned short Bsy           : 1;  
  } MW_STAT_bit;
} @ 0xFFFE44;
  
 

__no_init volatile union
{
  unsigned short MW_CTL2;
  struct
  {
    unsigned short reserved      : 9;  
    unsigned short Lepl0         : 1;  
    unsigned short Lend1         : 1;  
    unsigned short Lend0         : 1;  
    unsigned short Lee1          : 1;  
    unsigned short Lee0          : 1;  
    unsigned short Edw           : 1;  
    unsigned short Edr           : 1;  
  } MW_CTL2_bit;
} @ 0xFFFE46;
  
 

__no_init volatile union
{
  unsigned short MW_TEST;
  struct
  {
    unsigned short reserved      : 15;  
    unsigned short TB            : 1;  
  } MW_TEST_bit;
} @ 0xFFFE48;
  
 

/*-------------------------------------------------------------------------
 *   Access bus registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char ACB_SDA @ 0xFFFE50;  
  
 

__no_init volatile union
{
  unsigned char ACB_ST;
  struct
  {
    unsigned char SlvStp         : 1;  
    unsigned char SdaSt          : 1;  
    unsigned char Ber            : 1;  
    unsigned char NegAck         : 1;  
    unsigned char Stastr         : 1;  
    unsigned char Nmatch         : 1;  
    unsigned char Master         : 1;  
    unsigned char Xmit           : 1;  
  } ACB_ST_bit;
} @ 0xFFFE52;
  
 

__no_init volatile union
{
  unsigned char ACB_CST;
  struct
  {
    unsigned char ArpMatch       : 1;  
    unsigned char Matchaf        : 1;  
    unsigned char Tgscl          : 1;  
    unsigned char Tsda           : 1;  
    unsigned char GcMtch         : 1;  
    unsigned char Match          : 1;  
    unsigned char Bb             : 1;  
    unsigned char Busy           : 1;  
  } ACB_CST_bit;
} @ 0xFFFE54;
  
 

__no_init volatile union
{
  unsigned char ACB_CTL1;
  struct
  {
    unsigned char Stastre        : 1;  
    unsigned char Nminte         : 1;  
    unsigned char Gcmen          : 1;  
    unsigned char Ack            : 1;  
    unsigned char Dmaen          : 1;  
    unsigned char IntEn          : 1;  
    unsigned char Stop           : 1;  
    unsigned char Start          : 1;  
  } ACB_CTL1_bit;
} @ 0xFFFE56;
  
 

__no_init volatile union
{
  unsigned char ACB_ADDR;
  struct
  {
    unsigned char SaEn           : 1;  
    unsigned char Addr           : 7;  
  } ACB_ADDR_bit;
} @ 0xFFFE58;
  
 

__no_init volatile union
{
  unsigned char ACB_CTL2;
  struct
  {
    unsigned char SclFrq         : 7;  
    unsigned char Enable         : 1;  
  } ACB_CTL2_bit;
} @ 0xFFFE5A;
  
 

__no_init volatile union
{
  unsigned char ACB_ADDR2;
  struct
  {
    unsigned char SaEn           : 1;  
    unsigned char Addr           : 7;  
  } ACB_ADDR2_bit;
} @ 0xFFFE5C;
  
 

__no_init volatile union
{
  unsigned char ACB_CTL3;
  struct
  {
    unsigned char reserved       : 5;  
    unsigned char ArpMen         : 1;  
    unsigned char SclFrq         : 2;  
  } ACB_CTL3_bit;
} @ 0xFFFE5E;
  
 

/*-------------------------------------------------------------------------
 *   Versatile timer registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short VTU_MODE;
  struct
  {
    unsigned short TMode4        : 2;  
    unsigned short Trun8         : 1;  
    unsigned short Trun7         : 1;  
    unsigned short TMode3        : 2;  
    unsigned short Trun6         : 1;  
    unsigned short Trun5         : 1;  
    unsigned short TMode2        : 2;  
    unsigned short Trun4         : 1;  
    unsigned short Trun3         : 1;  
    unsigned short TMode1        : 2;  
    unsigned short Trun2         : 1;  
    unsigned short Trun1         : 1;  
  } VTU_MODE_bit;
} @ 0xFFFD80;
  
 

__no_init volatile union
{
  unsigned short VTU_IO1CTL;
  struct
  {
    unsigned short P4Pol         : 1;  
    unsigned short C4Edg         : 3;  
    unsigned short P3Pol         : 1;  
    unsigned short C3Edg         : 3;  
    unsigned short reserved      : 8;  
  } VTU_IO1CTL_bit;
} @ 0xFFFD82;
  
 

__no_init volatile union
{
  unsigned short VTU_IO2CTL;
  struct
  {
    unsigned short reserved      : 12;  
    unsigned short P5Pol         : 1;  
    unsigned short C5Edg         : 3;  
  } VTU_IO2CTL_bit;
} @ 0xFFFD84;
  
 

__no_init volatile union
{
  unsigned short VTU_INTCTL;
  struct
  {
    unsigned short I4Den         : 1;  
    unsigned short I4Cen         : 1;  
    unsigned short I4Ben         : 1;  
    unsigned short I4Aen         : 1;  
    unsigned short I3Den         : 1;  
    unsigned short I3Cen         : 1;  
    unsigned short I3Ben         : 1;  
    unsigned short I3Aen         : 1;  
    unsigned short I2Den         : 1;  
    unsigned short I2Cen         : 1;  
    unsigned short I2Ben         : 1;  
    unsigned short I2Aen         : 1;  
    unsigned short I1Den         : 1;  
    unsigned short I1Cen         : 1;  
    unsigned short I1Ben         : 1;  
    unsigned short I1Aen         : 1;  
  } VTU_INTCTL_bit;
} @ 0xFFFD86;
  
 

__no_init volatile union
{
  unsigned short VTU_INTPND;
  struct
  {
    unsigned short I4Dpd         : 1;  
    unsigned short I4Cpd         : 1;  
    unsigned short I4Bpd         : 1;  
    unsigned short I4Apd         : 1;  
    unsigned short I3Dpd         : 1;  
    unsigned short I3Cpd         : 1;  
    unsigned short I3Bpd         : 1;  
    unsigned short I3Apd         : 1;  
    unsigned short I2Dpd         : 1;  
    unsigned short I2Cpd         : 1;  
    unsigned short I2Bpd         : 1;  
    unsigned short I2Apd         : 1;  
    unsigned short I1Dpd         : 1;  
    unsigned short I1Cpd         : 1;  
    unsigned short I1Bpd         : 1;  
    unsigned short I1Apd         : 1;  
  } VTU_INTPND_bit;
} @ 0xFFFD88;
  
 

__no_init volatile union
{
  unsigned short VTU_CLK1PS;
  struct
  {
    unsigned short C2PrSc        : 8;  
    unsigned short C1PrSc        : 8;  
  } VTU_CLK1PS_bit;
} @ 0xFFFD8A;
  
 __no_init volatile unsigned short VTU_COUNT1 @ 0xFFFD8C;  
  
 __no_init volatile unsigned short VTU_PERCAP1 @ 0xFFFD8E;  
  
 __no_init volatile unsigned short VTU_DTYCAP1 @ 0xFFFD90;  
  
 __no_init volatile unsigned short VTU_COUNT2 @ 0xFFFD92;  
  
 __no_init volatile unsigned short VTU_PERCAP2 @ 0xFFFD94;  
  
 __no_init volatile unsigned short VTU_DTYCAP2 @ 0xFFFD96;  
  
 

__no_init volatile union
{
  unsigned short VTU_CLK2PS;
  struct
  {
    unsigned short C4PrSc        : 8;  
    unsigned short C3PrSc        : 8;  
  } VTU_CLK2PS_bit;
} @ 0xFFFD98;
  
 __no_init volatile unsigned short VTU_COUNT3 @ 0xFFFD9A;  
  
 __no_init volatile unsigned short VTU_PERCAP3 @ 0xFFFD9C;  
  
 __no_init volatile unsigned short VTU_DTYCAP3 @ 0xFFFD9E;  
  
 __no_init volatile unsigned short VTU_COUNT4 @ 0xFFFDA0;  
  
 __no_init volatile unsigned short VTU_PERCAP4 @ 0xFFFDA2;  
  
 __no_init volatile unsigned short VTU_DTYCAP4 @ 0xFFFDA4;  
  
 

/*-------------------------------------------------------------------------
 *   Multi input wakeup unit registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short WK_EDG;
  struct
  {
    unsigned short WkEdgJpeg     : 1;  
    unsigned short               : 1;  
    unsigned short WkEdgVsncSen  : 1;  
    unsigned short WkEdgVsncCp   : 1;  
    unsigned short               : 5;  
    unsigned short WkEdgGpio     : 1;  
    unsigned short WkEdgMwire    : 1;  
    unsigned short WkEdgRx       : 1;  
    unsigned short WkEdgCts      : 1;  
    unsigned short USB           : 1;  
    unsigned short I2C           : 1;  
    unsigned short               : 1;  
  } WK_EDG_bit;
} @ 0xFFFEB0;
  
 

__no_init volatile union
{
  unsigned short WK_ENA;
  struct
  {
    unsigned short EnWkJpeg      : 1;  
    unsigned short               : 1;  
    unsigned short EnWkVsncSen   : 1;  
    unsigned short EnWkVsncCp    : 1;  
    unsigned short               : 5;  
    unsigned short EnWkGpio      : 1;  
    unsigned short EnWkMwire     : 1;  
    unsigned short EnWkgRx       : 1;  
    unsigned short EnWkCts       : 1;  
    unsigned short EnWkUsb       : 1;  
    unsigned short EnWkI2c       : 1;  
    unsigned short               : 1;  
  } WK_ENA_bit;
} @ 0xFFFEB2;
  
 

__no_init volatile union
{
  unsigned short WK_ICT1;
  struct
  {
    unsigned short               : 2;  
    unsigned short WkIntrGpio    : 2;  
    unsigned short WkIntrMwire   : 2;  
    unsigned short WkIntrRx      : 2;  
    unsigned short WkIntrRts     : 2;  
    unsigned short WkIntrUsb     : 2;  
    unsigned short WkIntrIc2     : 2;  
    unsigned short               : 2;  
  } WK_ICT1_bit;
} @ 0xFFFEB4;
  
 

__no_init volatile union
{
  unsigned short WK_ICT2;
  struct
  {
    unsigned short WkIntrJpeg    : 2;  
    unsigned short               : 2;  
    unsigned short WkIntrVsncSen : 2;  
    unsigned short WkIntrVsncCp  : 2;  
    unsigned short               : 8;  
  } WK_ICT2_bit;
} @ 0xFFFEB6;
  
 

__no_init volatile union
{
  unsigned short WK_PND;
  struct
  {
    unsigned short WkPdJpeg      : 1;  
    unsigned short               : 1;  
    unsigned short WkPdVsncSen   : 1;  
    unsigned short WkPdVsncCp    : 1;  
    unsigned short               : 5;  
    unsigned short WkPdGpio      : 1;  
    unsigned short WkPdMwire     : 1;  
    unsigned short WkPdgRx       : 1;  
    unsigned short WkPdCts       : 1;  
    unsigned short WkPdUsb       : 1;  
    unsigned short WkPdI2c       : 1;  
    unsigned short WkPdInt       : 1;  
  } WK_PND_bit;
} @ 0xFFFEB8;
  
 

__no_init volatile union
{
  unsigned short WK_PCL;
  struct
  {
    unsigned short WkClJpeg      : 1;  
    unsigned short               : 1;  
    unsigned short WkClVsncSen   : 1;  
    unsigned short WkClVsncCp    : 1;  
    unsigned short               : 5;  
    unsigned short WkClGpio      : 1;  
    unsigned short WkClMwire     : 1;  
    unsigned short WkClgRx       : 1;  
    unsigned short WkClCts       : 1;  
    unsigned short WkClUsb       : 1;  
    unsigned short WkClI2c       : 1;  
    unsigned short               : 1;  
  } WK_PCL_bit;
} @ 0xFFFEBA;
  
 

__no_init volatile union
{
  unsigned short WK_IENA;
  struct
  {
    unsigned short WkIenJpeg     : 1;  
    unsigned short               : 1;  
    unsigned short WkIenVsncSen  : 1;  
    unsigned short WkIenVsncCp   : 1;  
    unsigned short               : 5;  
    unsigned short WkIenGpio     : 1;  
    unsigned short WkIenMwire    : 1;  
    unsigned short WkIengRx      : 1;  
    unsigned short WkIenCts      : 1;  
    unsigned short WkIenUsb      : 1;  
    unsigned short WkIenI2cm     : 1;  
    unsigned short               : 1;  
  } WK_IENA_bit;
} @ 0xFFFEBC;
  
 

/*-------------------------------------------------------------------------
 *   GPIO port alternate function registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short GPIO_ALT;
  struct
  {
    unsigned short Alt15         : 1;  
    unsigned short Alt14         : 1;  
    unsigned short Alt13         : 1;  
    unsigned short Alt12         : 1;  
    unsigned short Alt11         : 1;  
    unsigned short Alt10         : 1;  
    unsigned short Alt9          : 1;  
    unsigned short Alt8          : 1;  
    unsigned short Alt7          : 1;  
    unsigned short Alt6          : 1;  
    unsigned short Alt5          : 1;  
    unsigned short Alt4          : 1;  
    unsigned short Alt3          : 1;  
    unsigned short Alt2          : 1;  
    unsigned short Alt1          : 1;  
    unsigned short Alt0          : 1;  
  } GPIO_ALT_bit;
} @ 0xFFFEC0;
  
 

__no_init volatile union
{
  unsigned short GPIO_PADIR;
  struct
  {
    unsigned short Dir15         : 1;  
    unsigned short Dir14         : 1;  
    unsigned short Dir13         : 1;  
    unsigned short Dir12         : 1;  
    unsigned short Dir11         : 1;  
    unsigned short Dir10         : 1;  
    unsigned short Dir9          : 1;  
    unsigned short Dir8          : 1;  
    unsigned short Dir7          : 1;  
    unsigned short Dir6          : 1;  
    unsigned short Dir5          : 1;  
    unsigned short Dir4          : 1;  
    unsigned short Dir3          : 1;  
    unsigned short Dir2          : 1;  
    unsigned short Dir1          : 1;  
    unsigned short Dir0          : 1;  
  } GPIO_PADIR_bit;
} @ 0xFFFEC2;
  
 

__no_init volatile union
{
  unsigned short GPIO_PADIN;
  struct
  {
    unsigned short Din15         : 1;  
    unsigned short Din14         : 1;  
    unsigned short Din13         : 1;  
    unsigned short Din12         : 1;  
    unsigned short Din11         : 1;  
    unsigned short Din10         : 1;  
    unsigned short Din9          : 1;  
    unsigned short Din8          : 1;  
    unsigned short Din7          : 1;  
    unsigned short Din6          : 1;  
    unsigned short Din5          : 1;  
    unsigned short Din4          : 1;  
    unsigned short Din3          : 1;  
    unsigned short Din2          : 1;  
    unsigned short Din1          : 1;  
    unsigned short Din0          : 1;  
  } GPIO_PADIN_bit;
} @ 0xFFFEC4;
  
 

__no_init volatile union
{
  unsigned short GPIO_PADOUT;
  struct
  {
    unsigned short DOut15        : 1;  
    unsigned short DOut14        : 1;  
    unsigned short DOut13        : 1;  
    unsigned short DOut12        : 1;  
    unsigned short DOut11        : 1;  
    unsigned short DOut10        : 1;  
    unsigned short DOut9         : 1;  
    unsigned short DOut8         : 1;  
    unsigned short DOut7         : 1;  
    unsigned short DOut6         : 1;  
    unsigned short DOut5         : 1;  
    unsigned short DOut4         : 1;  
    unsigned short DOut3         : 1;  
    unsigned short DOut2         : 1;  
    unsigned short DOut1         : 1;  
    unsigned short DOut0         : 1;  
  } GPIO_PADOUT_bit;
} @ 0xFFFEC2;
  
 

__no_init volatile union
{
  unsigned short GPIO_ALTS;
  struct
  {
    unsigned short               : 1;  
    unsigned short Alts14        : 1;  
    unsigned short Alts12        : 1;  
    unsigned short               : 8;  
    unsigned short Alts4         : 1;  
    unsigned short Alts3         : 1;  
    unsigned short Alts2         : 1;  
    unsigned short Alts1         : 1;  
    unsigned short Alts0         : 1;  
  } GPIO_ALTS_bit;
} @ 0xFFFEC2;
  
 __no_init volatile unsigned short GPIO_IEN @ 0xFFFECE;  
  
 

/*-------------------------------------------------------------------------
 *   USART registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char USART_TBUF @ 0xFFFEE0;  
  
 __no_init volatile unsigned char USART_RBUF @ 0xFFFEE2;  
  
 

__no_init volatile union
{
  unsigned char USART_ICTRL;
  struct
  {
    unsigned char UnEei          : 1;  
    unsigned char UnEril         : 1;  
    unsigned char UnEti          : 1;  
    unsigned char UnEfci         : 1;  
    unsigned char UnCts          : 1;  
    unsigned char UnDcts         : 1;  
    unsigned char UnRbf          : 1;  
    unsigned char UnTbe          : 1;  
  } USART_ICTRL_bit;
} @ 0xFFFEE4;
  
 

__no_init volatile union
{
  unsigned char USART_STAT;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char UxXmip         : 1;  
    unsigned char UnRb9          : 1;  
    unsigned char UnBkd          : 1;  
    unsigned char UnErr          : 1;  
    unsigned char UnDoe          : 1;  
    unsigned char UnFe           : 1;  
    unsigned char UnPe           : 1;  
  } USART_STAT_bit;
} @ 0xFFFEE6;
  
 

__no_init volatile union
{
  unsigned char USART_FRS;
  struct
  {
    unsigned char reserved       : 1;  
    unsigned char UnPen          : 1;  
    unsigned char UnPsel         : 2;  
    unsigned char UnXb9          : 1;  
    unsigned char UnStp          : 1;  
    unsigned char UnChar         : 2;  
  } USART_FRS_bit;
} @ 0xFFFEE8;
  
 

__no_init volatile union
{
  unsigned char USART_MDSL;
  struct
  {
    unsigned char UnRts          : 1;  
    unsigned char UnFce          : 1;  
    unsigned char UnErdl         : 1;  
    unsigned char UnEtd          : 1;  
    unsigned char UnCks          : 1;  
    unsigned char UnBrk          : 1;  
    unsigned char UnAtn          : 1;  
    unsigned char UnMod          : 1;  
  } USART_MDSL_bit;
} @ 0xFFFEEA;
  
 __no_init volatile unsigned char USART_BAUD @ 0xFFFEEC;  
  
 

__no_init volatile union
{
  unsigned char USART_PSR;
  struct
  {
    unsigned char UnPcs          : 5;  
    unsigned char UnDiv          : 3;  
  } USART_PSR_bit;
} @ 0xFFFEEE;
  
 

__no_init volatile union
{
  unsigned char USART_OVR;
  struct
  {
    unsigned char reserved       : 4;  
    unsigned char UnOvsr         : 4;  
  } USART_OVR_bit;
} @ 0xFFFEF0;
  
 __no_init volatile unsigned char USART_MDSL2 @ 0xFFFEF2;  
  
 __no_init volatile unsigned char USART_SPOS @ 0xFFFEF4;  
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Double buffered video processor registers
 *-------------------------------------------------------------------------*/
CP_MODE0                  DEFINE 0xFFE002
CP_MODE1                  DEFINE 0xFFE004
CP_EDGELIMIT              DEFINE 0xFFE006
CP_CCRED1                 DEFINE 0xFFE008
CP_CCRED2                 DEFINE 0xFFE00A
CP_CCRED3                 DEFINE 0xFFE00C
CP_CCGREEN1               DEFINE 0xFFE00E
CP_CCGREEN2               DEFINE 0xFFE010
CP_CCGREEN3               DEFINE 0xFFE012
CP_CCBLUE1                DEFINE 0xFFE014
CP_CCBLUE2                DEFINE 0xFFE016
CP_CCBLUE3                DEFINE 0xFFE018
CP_CCREDMSB               DEFINE 0xFFE01A
CP_CCGREENMSB             DEFINE 0xFFE01C
CP_CCBLUEMSB              DEFINE 0xFFE01E
CP_EDGELIMITLSB           DEFINE 0xFFE020
CP_PWGAMBP1               DEFINE 0xFFE06E
CP_PWGAMBP2               DEFINE 0xFFE070
CP_PWGAMBP3               DEFINE 0xFFE072
CP_PWGAMBP4               DEFINE 0xFFE074
CP_PWGAMBP5               DEFINE 0xFFE076
CP_PWGAMSLOPE1            DEFINE 0xFFE078
CP_PWGAMSLOPE2            DEFINE 0xFFE07A
CP_PWGAMSLOPE3            DEFINE 0xFFE07C
CP_PWGAMSLOPE4            DEFINE 0xFFE07E
CP_PWGAMSLOPE5            DEFINE 0xFFE080
CP_PWGAMSLOPE6            DEFINE 0xFFE082
CP_PWGAMYINT1             DEFINE 0xFFE084
CP_PWGAMYINT2             DEFINE 0xFFE086
CP_PWGAMYINT3             DEFINE 0xFFE088
CP_PWGAMYINT4             DEFINE 0xFFE08A
CP_PWGAMYINT5             DEFINE 0xFFE08C
CP_PWGAMYINT6             DEFINE 0xFFE08E
CP_SCALEMODE              DEFINE 0xFFE096
CP_YGAIN                  DEFINE 0xFFE098
CP_CrGAIN                 DEFINE 0xFFE09A
CP_GAINLSB                DEFINE 0xFFE09E

/*-------------------------------------------------------------------------
 *   Pre-processor registers
 *-------------------------------------------------------------------------*/
PP_ICAPMODE               DEFINE 0xFFE0E0
PP_ROWSKIP                DEFINE 0xFFE0E2
PP_COLSKIP                DEFINE 0xFFE0E4
PP_LSBSKIP                DEFINE 0xFFE0E6
PP_BLKCOLS                DEFINE 0xFFE0E8
PP_BLKROWS                DEFINE 0xFFE0EA
PP_IPWCOLSTART            DEFINE 0xFFE0EC
PP_IPWCOLEND              DEFINE 0xFFE0EE
PP_IPWCOLLSB              DEFINE 0xFFE0F0
PP_IPWROWSTART            DEFINE 0xFFE0F2
PP_IPWROWEND              DEFINE 0xFFE0F4
PP_IPWROWLSB              DEFINE 0xFFE0F6
PP_BRIGHTRED              DEFINE 0xFFE0F8
PP_BRIGHTGRNR             DEFINE 0xFFE0FA
PP_BRIGHTGRNB             DEFINE 0xFFE0FC
PP_BRIGHTBLUE             DEFINE 0xFFE0FE
PP_BRIGTLSB               DEFINE 0xFFE100
PP_REDGAIN                DEFINE 0xFFE102
PP_GRNRGAIN               DEFINE 0xFFE104
PP_GRNBGAIN               DEFINE 0xFFE106
PP_BLUEGAIN               DEFINE 0xFFE108
PP_GAINLSB                DEFINE 0xFFE10A
PP_FRMSEQNUM              DEFINE 0xFFE10C
PP_SKIPFRAME              DEFINE 0xFFE10E
PP_STATCCU1CONFIG         DEFINE 0xFFE110
PP_ACCU1WINCONFIG         DEFINE 0xFFE112
PP_ACCU1THRESHOLD         DEFINE 0xFFE114
PP_STATACCU2CONFIG        DEFINE 0xFFE116
PP_ACCU2WINCONFIG         DEFINE 0xFFE118
PP_ACCU2THRESHOLD         DEFINE 0xFFE11A
PP_STATACCU3CONFIG        DEFINE 0xFFE11C
PP_ACCU3WINCONFIG         DEFINE 0xFFE11E
PP_ACCU3THRESHOLD         DEFINE 0xFFE120
PP_STATACCU4CONFIG        DEFINE 0xFFE122
PP_ACCU4WINCONFIG         DEFINE 0xFFE124
PP_ACCU4THRESHOLD         DEFINE 0xFFE126
PP_SPREAD1CONFIG          DEFINE 0xFFE128
PP_SPREAD1WINCONFIG       DEFINE 0xFFE12A
PP_SPREAD1THRESHOLD       DEFINE 0xFFE12C
PP_SPREAD2CONFIG          DEFINE 0xFFE12E
PP_SPREAD2WINCONFIG       DEFINE 0xFFE130
PP_SPREAD2THRESHOLD       DEFINE 0xFFE132
PP_SPREAD3CONFIG          DEFINE 0xFFE134
PP_SPREAD3WINCONFIG       DEFINE 0xFFE136
PP_SPREAD3THRESHOLD       DEFINE 0xFFE138
PP_SPREAD4CONFIG          DEFINE 0xFFE13A
PP_SPREAD4WINCONFIG       DEFINE 0xFFE13C
PP_SPREAD4THRESHOLD       DEFINE 0xFFE13E
PP_STW1ROWSTART           DEFINE 0xFFE140
PP_STW1ROWEND             DEFINE 0xFFE142
PP_STW1ROWLSB             DEFINE 0xFFE144
PP_STW1COLSTART           DEFINE 0xFFE146
PP_STW1COLEND             DEFINE 0xFFE148
PP_STW1COLLSB             DEFINE 0xFFE14A
PP_STW2ROWSTART           DEFINE 0xFFE14C
PP_STW2ROWEND             DEFINE 0xFFE14E
PP_STW2ROWLSB             DEFINE 0xFFE150
PP_STW2COLSTART           DEFINE 0xFFE152
PP_STW2COLEND             DEFINE 0xFFE154
PP_STW2COLLSB             DEFINE 0xFFE156
PP_STW3ROWSTART           DEFINE 0xFFE158
PP_STW3ROWEND             DEFINE 0xFFE15A
PP_STW3ROWLSB             DEFINE 0xFFE15C
PP_STW3COLSTART           DEFINE 0xFFE15E
PP_STW3COLEND             DEFINE 0xFFE160
PP_STW3COLLSB             DEFINE 0xFFE162
PP_STW4ROWSTART           DEFINE 0xFFE164
PP_STW4ROWEND             DEFINE 0xFFE166
PP_STW4ROWLSB             DEFINE 0xFFE168
PP_STW4COLSTART           DEFINE 0xFFE16A
PP_STW4COLEND             DEFINE 0xFFE16C
PP_STW4COLLSB             DEFINE 0xFFE16E
PP_DPIXCONFIG             DEFINE 0xFFE172
PP_DPIXTHRESH             DEFINE 0xFFE174
PP_DPIXNUM0               DEFINE 0xFFE176
PP_DPIXNUM1               DEFINE 0xFFE178
PP_DPIXROWADJUST          DEFINE 0xFFE17A
PP_DPIXCOLADJUST          DEFINE 0xFFE17C
PP_DPIXLSBADJUST          DEFINE 0xFFE17E
PP_DPIXRAMCTRL            DEFINE 0xFFE420
PP_DPIXRAMSTAT            DEFINE 0xFFE586
PP_NUMBADPIX              DEFINE 0xFFE59E
PP_ACCU1RES0              DEFINE 0xFFE5A0
PP_ACCU1RES1              DEFINE 0xFFE5A2
PP_ACCU2RES0              DEFINE 0xFFE5A4
PP_ACCU2RES1              DEFINE 0xFFE5A6
PP_ACCU3RES0              DEFINE 0xFFE5A8
PP_ACCU3RES1              DEFINE 0xFFE5AA
PP_ACCU4RES0              DEFINE 0xFFE5AC
PP_ACCU4RES1              DEFINE 0xFFE5AE
PP_SPREAD1RES0            DEFINE 0xFFE5B0
PP_SPREAD1RES1            DEFINE 0xFFE5B2
PP_SPREAD2RES0            DEFINE 0xFFE5B4
PP_SPREAD2RES1            DEFINE 0xFFE5B6
PP_SPREAD3RES0            DEFINE 0xFFE5B8
PP_SPREAD3RES1            DEFINE 0xFFE5BA
PP_SPREAD4RES0            DEFINE 0xFFE5BC
PP_SPREAD4RES1            DEFINE 0xFFE5BE

/*-------------------------------------------------------------------------
 *   Direct access video processor registers
 *-------------------------------------------------------------------------*/
SYS_SETCLK                DEFINE 0xFFE1B8
SYS_REGMODE               DEFINE 0xFFE400
SYS_IOCONFIG1             DEFINE 0xFFE406
SYS_PLLCONFIG0            DEFINE 0xFFE408
SYS_PLLCONFIG1            DEFINE 0xFFE40A
SYS_PLLCTRL               DEFINE 0xFFE40C
SYS_ENCLKS                DEFINE 0xFFE40E
SYS_CLKSEL                DEFINE 0xFFE410
SYS_TESTMODE              DEFINE 0xFFE41A

/*-------------------------------------------------------------------------
 *   JPEG encoder registers
 *-------------------------------------------------------------------------*/
JPEG_CTRL0                DEFINE 0xFE0700
JPEG_MCUCFG0              DEFINE 0xFE0702
JPEG_MCUCFG1              DEFINE 0xFE0704
JPEG_MCUCFG2              DEFINE 0xFE0706
JPEG_MCUCFG3              DEFINE 0xFE0708
JPEG_MCUCFG4              DEFINE 0xFE070A
JPEG_MCUCFG5              DEFINE 0xFE070C
JPEG_MCUCFG6              DEFINE 0xFE070E
JPEG_MCUCFG7              DEFINE 0xFE0710
JPEG_CTRL1                DEFINE 0xFE0712
JPEG_VIDCFG               DEFINE 0xFE0714
JPEG_CIZL                 DEFINE 0xFE0716
JPEG_CIZM                 DEFINE 0xFE0718
JPEG_CIZH                 DEFINE 0xFE071A
JPEG_SWRWP                DEFINE 0xFE071C
JPEG_SWSTAT               DEFINE 0xFE071E
JPEG_INTC                 DEFINE 0xFE0722
JPEG_INTS                 DEFINE 0xFE0724
JPEG_BIUSTL               DEFINE 0xFE0740
JPEG_BIUSTH               DEFINE 0xFE0742
JPEG_BIUENDL              DEFINE 0xFE0744
JPEG_BIUENDH              DEFINE 0xFE0746
JPEG_BIUSTAT              DEFINE 0xFE0748
JPEG_BIURB                DEFINE 0xFE074A
Th_BIUSTL                 DEFINE 0xFE0750
Th_BIUSTH                 DEFINE 0xFE0752
Th_BIUENDL                DEFINE 0xFE0754
Th_BIUENDH                DEFINE 0xFE0756
Th_BIUSTAT                DEFINE 0xFE0758
Th_BIURB                  DEFINE 0xFE0758
JPEG_BIUCFG               DEFINE 0xFE0760
JPEG_STATIC               DEFINE 0xFE0762
Th_BIUCFG                 DEFINE 0xFE0770
Th_STATIC                 DEFINE 0xFE0772

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/
DMA_ADCA0L                DEFINE 0xFFF900
DMA_ADCA0H                DEFINE 0xFFF902
DMA_ADRA0L                DEFINE 0xFFF904
DMA_ADRA0H                DEFINE 0xFFF906
DMA_ADCB0L                DEFINE 0xFFF908
DMA_ADCB0H                DEFINE 0xFFF90A
DMA_ADRB0L                DEFINE 0xFFF90C
DMA_ADRB0H                DEFINE 0xFFF90C
DMA_BLTC0                 DEFINE 0xFFF90E
DMA_BLTR0                 DEFINE 0xFFF914
DMA_CNTL0                 DEFINE 0xFFF91C
DMA_STAT0                 DEFINE 0xFFF91E
DMA_ADCA1L                DEFINE 0xFFF920
DMA_ADCA1H                DEFINE 0xFFF922
DMA_ADRA1L                DEFINE 0xFFF924
DMA_ADRA1H                DEFINE 0xFFF926
DMA_ADCB1L                DEFINE 0xFFF928
DMA_ADCB1H                DEFINE 0xFFF92A
DMA_ADRB1H                DEFINE 0xFFF92C
DMA_ADRB1L                DEFINE 0xFFF92E
DMA_BLTC1                 DEFINE 0xFFF930
DMA_BLTR1                 DEFINE 0xFFF934
DMA_CNTL1                 DEFINE 0xFFF93C
DMA_STAT1                 DEFINE 0xFFF93E
DMA_ADCA2L                DEFINE 0xFFF940
DMA_ADCA2H                DEFINE 0xFFF942
DMA_ADRA2L                DEFINE 0xFFF944
DMA_ADRA2H                DEFINE 0xFFF946
DMA_ADCB2L                DEFINE 0xFFF948
DMA_ADCB2H                DEFINE 0xFFF94A
DMA_ADRB2L                DEFINE 0xFFF94C
DMA_ADRB2H                DEFINE 0xFFF94E
DMA_BLTC2                 DEFINE 0xFFF950
DMA_BLTR2                 DEFINE 0xFFF954
DMA_CNTL2                 DEFINE 0xFFF95C
DMA_STAT2                 DEFINE 0xFFF95E
DMA_ADCA3L                DEFINE 0xFFF960
DMA_ADCA3H                DEFINE 0xFFF962
DMA_ADRA3L                DEFINE 0xFFF964
DMA_ADRA3H                DEFINE 0xFFF966
DMA_ADCB3L                DEFINE 0xFFF968
DMA_ADCB3H                DEFINE 0xFFF96A
DMA_ADRB3L                DEFINE 0xFFF96C
DMA_ADRB3H                DEFINE 0xFFF96E
DMA_BLTC3                 DEFINE 0xFFF970
DMA_BLTR3                 DEFINE 0xFFF974
DMA_CNTL3                 DEFINE 0xFFF97C
DMA_STAT3                 DEFINE 0xFFF97E
DMA_ADCA4L                DEFINE 0xFFF980
DMA_ADCA4H                DEFINE 0xFFF982
DMA_ADRA4L                DEFINE 0xFFF984
DMA_ADRA4H                DEFINE 0xFFF986
DMA_ADCB4L                DEFINE 0xFFF988
DMA_ADCB4H                DEFINE 0xFFF98A
DMA_ADRB4L                DEFINE 0xFFF98C
DMA_ADRB4H                DEFINE 0xFFF98E
DMA_BLTC4                 DEFINE 0xFFF990
DMA_BLTR4                 DEFINE 0xFFF994
DMA_CNTL4                 DEFINE 0xFFF99C
DMA_STAT4                 DEFINE 0xFFF99E
DMA_ADCA5L                DEFINE 0xFFF9A0
DMA_ADCA5H                DEFINE 0xFFF9A2
DMA_ADRA5L                DEFINE 0xFFF9A4
DMA_ADRA5H                DEFINE 0xFFF9A6
DMA_ADCB5L                DEFINE 0xFFF9A8
DMA_ADCB5H                DEFINE 0xFFF9AA
DMA_ADRB5L                DEFINE 0xFFF9AC
DMA_ADRB5H                DEFINE 0xFFF9AE
DMA_BLTC5                 DEFINE 0xFFF9B0
DMA_BLTR5                 DEFINE 0xFFF9B4
DMA_CNTL5                 DEFINE 0xFFF9BC
DMA_STAT5                 DEFINE 0xFFF9BE

/*-------------------------------------------------------------------------
 *   BUI registers
 *-------------------------------------------------------------------------*/
BUI_BCFG                  DEFINE 0xFFFA40
BUI_IOCFG                 DEFINE 0xFFFA42
BUI_SZCFG0                DEFINE 0xFFFA44
BUI_SZCFG1                DEFINE 0xFFFA46
BUI_SZCFG2                DEFINE 0xFFFA48

/*-------------------------------------------------------------------------
 *   USB node registers
 *-------------------------------------------------------------------------*/
USB_MCNTRL                DEFINE 0xFFFD00
XCVRDIAG                  DEFINE 0xFFFD02
USB_TCR                   DEFINE 0xFFFD04
USB_UTR                   DEFINE 0xFFFD06
USB_FAR                   DEFINE 0xFFFD08
USB_NFSR                  DEFINE 0xFFFD0A
USB_MAEV                  DEFINE 0xFFFD0C
USB_MAMSK                 DEFINE 0xFFFD0E
USB_ALTEV                 DEFINE 0xFFFD10
USB_ALTMSK                DEFINE 0xFFFD12
USB_TXEV                  DEFINE 0xFFFD14
USB_TXMSK                 DEFINE 0xFFFD16
USB_RXEV                  DEFINE 0xFFFD18
USB_RXMSK                 DEFINE 0xFFFD1A
USB_NAKEV                 DEFINE 0xFFFD1C
USB_NAKMASK               DEFINE 0xFFFD1E
USB_FWEV                  DEFINE 0xFFFD20
USB_FWMSK                 DEFINE 0xFFFD22
USB_FNH                   DEFINE 0xFFFD24
USB_FNL                   DEFINE 0xFFFD26
USB_DMACNTRL              DEFINE 0xFFFD28
USB_DMAEV                 DEFINE 0xFFFD2A
USB_DMAMSK                DEFINE 0xFFFD2C
USB_MIR                   DEFINE 0xFFFD2E
USB_DMACNT                DEFINE 0xFFFD30
USB_DMAERR                DEFINE 0xFFFD32
USB_EPCO                  DEFINE 0xFFFD40
USB_TXD0                  DEFINE 0xFFFD42
USB_TXS0                  DEFINE 0xFFFD44
USB_TXC0                  DEFINE 0xFFFD46
USB_RXD0                  DEFINE 0xFFFD4A
USB_RXS0                  DEFINE 0xFFFD4C
USB_EPC1                  DEFINE 0xFFFD50
USB_TXD1                  DEFINE 0xFFFD52
USB_TXS1                  DEFINE 0xFFFD54
USB_TXC1                  DEFINE 0xFFFD56
USB_EPC2                  DEFINE 0xFFFD58
USB_RXD1                  DEFINE 0xFFFD5A
USB_RXS1                  DEFINE 0xFFFD5C
USB_RXC1                  DEFINE 0xFFFD5E
USB_EPC3                  DEFINE 0xFFFD60
USB_TXD2                  DEFINE 0xFFFD62
USB_TXS2                  DEFINE 0xFFFD64
USB_TXC2                  DEFINE 0xFFFD66
USB_EPC4                  DEFINE 0xFFFD68
USB_RXD2                  DEFINE 0xFFFD6A
USB_RXS2                  DEFINE 0xFFFD6C
USB_RXC2                  DEFINE 0xFFFD6E
USB_EPC5                  DEFINE 0xFFFD70
USB_TXD3                  DEFINE 0xFFFD72
USB_TXS3                  DEFINE 0xFFFD74
USB_TXC3                  DEFINE 0xFFFD76
USB_EPC6                  DEFINE 0xFFFD78
USB_RXD3                  DEFINE 0xFFFD7A
USB_RXS3                  DEFINE 0xFFFD7C
USB_RXC3                  DEFINE 0xFFFD7E

/*-------------------------------------------------------------------------
 *   Interrupt controller registers
 *-------------------------------------------------------------------------*/
ICU_IVCT                  DEFINE 0xFFFE00
ICU_ISTAT0                DEFINE 0xFFFE0A
ICU_ISTAT1                DEFINE 0xFFFE0C
ICU_IENA0                 DEFINE 0xFFFE0E
ICU_IENA1                 DEFINE 0xFFFE10
ICU_IDBG                  DEFINE 0xFFFE1A
ICU_ITEST0                DEFINE 0xFFFE1C
ICU_ITEST1                DEFINE 0xFFFE1E

/*-------------------------------------------------------------------------
 *   MICROWIRE data registers
 *-------------------------------------------------------------------------*/
MW_DAT                    DEFINE 0xFFFE40
MW_CTL1                   DEFINE 0xFFFE42
MW_STAT                   DEFINE 0xFFFE44
MW_CTL2                   DEFINE 0xFFFE46
MW_TEST                   DEFINE 0xFFFE48

/*-------------------------------------------------------------------------
 *   Access bus registers
 *-------------------------------------------------------------------------*/
ACB_SDA                   DEFINE 0xFFFE50
ACB_ST                    DEFINE 0xFFFE52
ACB_CST                   DEFINE 0xFFFE54
ACB_CTL1                  DEFINE 0xFFFE56
ACB_ADDR                  DEFINE 0xFFFE58
ACB_CTL2                  DEFINE 0xFFFE5A
ACB_ADDR2                 DEFINE 0xFFFE5C
ACB_CTL3                  DEFINE 0xFFFE5E

/*-------------------------------------------------------------------------
 *   Versatile timer registers
 *-------------------------------------------------------------------------*/
VTU_MODE                  DEFINE 0xFFFD80
VTU_IO1CTL                DEFINE 0xFFFD82
VTU_IO2CTL                DEFINE 0xFFFD84
VTU_INTCTL                DEFINE 0xFFFD86
VTU_INTPND                DEFINE 0xFFFD88
VTU_CLK1PS                DEFINE 0xFFFD8A
VTU_COUNT1                DEFINE 0xFFFD8C
VTU_PERCAP1               DEFINE 0xFFFD8E
VTU_DTYCAP1               DEFINE 0xFFFD90
VTU_COUNT2                DEFINE 0xFFFD92
VTU_PERCAP2               DEFINE 0xFFFD94
VTU_DTYCAP2               DEFINE 0xFFFD96
VTU_CLK2PS                DEFINE 0xFFFD98
VTU_COUNT3                DEFINE 0xFFFD9A
VTU_PERCAP3               DEFINE 0xFFFD9C
VTU_DTYCAP3               DEFINE 0xFFFD9E
VTU_COUNT4                DEFINE 0xFFFDA0
VTU_PERCAP4               DEFINE 0xFFFDA2
VTU_DTYCAP4               DEFINE 0xFFFDA4

/*-------------------------------------------------------------------------
 *   Multi input wakeup unit registers
 *-------------------------------------------------------------------------*/
WK_EDG                    DEFINE 0xFFFEB0
WK_ENA                    DEFINE 0xFFFEB2
WK_ICT1                   DEFINE 0xFFFEB4
WK_ICT2                   DEFINE 0xFFFEB6
WK_PND                    DEFINE 0xFFFEB8
WK_PCL                    DEFINE 0xFFFEBA
WK_IENA                   DEFINE 0xFFFEBC

/*-------------------------------------------------------------------------
 *   GPIO port alternate function registers
 *-------------------------------------------------------------------------*/
GPIO_ALT                  DEFINE 0xFFFEC0
GPIO_PADIR                DEFINE 0xFFFEC2
GPIO_PADIN                DEFINE 0xFFFEC4
GPIO_PADOUT               DEFINE 0xFFFEC2
GPIO_ALTS                 DEFINE 0xFFFEC2
GPIO_IEN                  DEFINE 0xFFFECE

/*-------------------------------------------------------------------------
 *   USART registers
 *-------------------------------------------------------------------------*/
USART_TBUF                DEFINE 0xFFFEE0
USART_RBUF                DEFINE 0xFFFEE2
USART_ICTRL               DEFINE 0xFFFEE4
USART_STAT                DEFINE 0xFFFEE6
USART_FRS                 DEFINE 0xFFFEE8
USART_MDSL                DEFINE 0xFFFEEA
USART_BAUD                DEFINE 0xFFFEEC
USART_PSR                 DEFINE 0xFFFEEE
USART_OVR                 DEFINE 0xFFFEF0
USART_MDSL2               DEFINE 0xFFFEF2
USART_SPOS                DEFINE 0xFFFEF4


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/



#endif


