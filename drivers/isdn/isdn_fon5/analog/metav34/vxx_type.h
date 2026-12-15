/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_types.h                            */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: widely used service                 */
/*                                              */
/************************************************/

#ifndef __vxx_types__
#define __vxx_types__

#include "vxx_targ.h"

       /*** stdlib replacement ***/

#define abs(x)    (((x)<0)?-(x):(x))
#define ABS(r,x)  { int32 _x= (int32)(x); r= abs(_x); }

#define fabs(x) (((x)<0.0f)?-(x):(x))
#define FABS(r,x) { float _x= x;  r= fabs(_x); }

#define usum_sq2(x,y) ( ((x)>=(y))?((x)+((y)>>1)):((y)+((x)>>1)) )
#define sum_sq2(x,y)  ( (abs(x)>=abs(y))?(abs(x)+(abs(y)>>1)):(abs(y)+(abs(x)>>1)) )
#define SUM_SQ2(r,x,y)  { int _x= abs(x); int _y= abs(y); r= usum_sq2(_x,_y); }
#define SUM_SQ32(r,x,y) { int32 _x= abs(x); int32 _y= abs(y); r= usum_sq2(_x,_y); }
#define FSUM_SQ2(r,x,y) { float _x= fabs(x); float _y= fabs(y); if (_x>=_y) r= _x+(_y*0.5f); else r= _y+(_x*0.5f); }

extern unsigned const mul_25[25];
#define ind_25_25(x,y) (mul_25[(x)]+(y))

	 /*** common types & definitions ****/

extern card32   const bits[32];      /*bit number => bit mask*/
extern unsigned const bits16[16];
extern card32   const used_bits[33]; /*number of bits => and mask*/
extern unsigned const used_bits16[17];


#define bit0  0x00000001
#define bit1  0x00000002
#define bit2  0x00000004
#define bit3  0x00000008
#define bit4  0x00000010
#define bit5  0x00000020
#define bit6  0x00000040
#define bit7  0x00000080
#define bit8  0x00000100
#define bit9  0x00000200
#define bit10 0x00000400
#define bit11 0x00000800
#define bit12 0x00001000
#define bit13 0x00002000
#define bit14 0x00004000
#define bit15 0x00008000
#define bit16 0x00010000
#define bit17 0x00020000
#define bit18 0x00040000
#define bit19 0x00080000
#define bit20 0x00100000
#define bit21 0x00200000
#define bit22 0x00400000
#define bit23 0x00800000
#define bit24 0x01000000
#define bit25 0x02000000
#define bit26 0x04000000
#define bit27 0x08000000
#define bit28 0x10000000
#define bit29 0x20000000
#define bit30 0x40000000
#define bit31 0x80000000


	     /*** useful operations ***/

/*fill*/
#if (USE_FLOAT)
void __fastcall Fillf (float *data, int Number, float fill);
#endif
void __fastcall Fill_int(int *data, int Number, int fill);
void __fastcall Fill_short(short *data, int Number, short fill);
void __fastcall Fill32(int32 *data, int Number, int32 fill);
void __fastcall Fill16(int16 *data, int Number, int16 fill);
void __fastcall Fill8 (int8  *data, int Number, int8  fill);

/*copy*/
#if (USE_FLOAT)
void __fastcall Movef (float *src, float *dst, int Number);
#endif
void __fastcall Move_int(int *src, int *dst, int Number);
void __fastcall Move_short(short *src, short *dst, int Number);
void __fastcall Move32(int32 *src, int32 *dst, int Number);
void __fastcall Move16(int16 *src, int16 *dst, int Number);
void __fastcall Move8(int8  *src, int8  *dst, int Number);


	      /*** bit strings manipulation service ***/

/*set one bit: BIS(unsigned short *_bitset, int _bit_number, int bit)*/
#define BIS(_bitset,_bit_number,_bit) \
  if (_bit) \
    _bitset[(_bit_number)>>4]= (unsigned short)((unsigned)_bitset[(_bit_number)>>4]|bits16[(_bit_number)&15]); \
  else \
    _bitset[(_bit_number)>>4]= (unsigned short)((unsigned)_bitset[(_bit_number)>>4]&(~bits16[(_bit_number)&15]))

/*check one bit: BIR(unsigned short *_bitset, int _bit_number)*/
#define BIR(_bitset,_bit_number) \
  (((unsigned)_bitset[(_bit_number)>>4]>>(unsigned)((_bit_number)&15))&1u)

/*set <=16 bits*/
void __fastcall LBIS(unsigned short *bitset, int from_bit, unsigned bit_str, int bit_str_size);

/*extract <=16 bits*/
unsigned __fastcall LBIR(unsigned short *bitset, int from_bit, int bit_str_size);

#endif
