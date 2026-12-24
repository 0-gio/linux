/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: vxx_types.c                            */
/* Protocol: all                                */
/* Author: Vladimir Mints                       */
/* Comment: widely used service                 */
/*                                              */
/************************************************/

#include "vxx_targ.h"
#include "vxx_type.h"

card32 const bits[32] = {
 0x00000001, 0x00000002,  0x00000004, 0x00000008,
 0x00000010, 0x00000020,  0x00000040, 0x00000080,
 0x00000100, 0x00000200,  0x00000400, 0x00000800,
 0x00001000, 0x00002000,  0x00004000, 0x00008000,
 0x00010000, 0x00020000,  0x00040000, 0x00080000,
 0x00100000, 0x00200000,  0x00400000, 0x00800000,
 0x01000000, 0x02000000,  0x04000000, 0x08000000,
 0x10000000, 0x20000000,  0x40000000, 0x80000000 };

unsigned const bits16[16] = {
 0x0001u, 0x0002u,  0x0004u, 0x0008u,
 0x0010u, 0x0020u,  0x0040u, 0x0080u,
 0x0100u, 0x0200u,  0x0400u, 0x0800u,
 0x1000u, 0x2000u,  0x4000u, 0x8000u };

card32 const used_bits[33] = { 
 0x00000000,
 0x00000001,  0x00000003, 0x00000007, 0x0000000f,
 0x0000001f,  0x0000003f, 0x0000007f, 0x000000ff,
 0x000001ff,  0x000003ff, 0x000007ff, 0x00000fff,
 0x00001fff,  0x00003fff, 0x00007fff, 0x0000ffff,
 0x0001ffff,  0x0003ffff, 0x0007ffff, 0x000fffff,
 0x001fffff,  0x003fffff, 0x007fffff, 0x00ffffff,
 0x01ffffff,  0x03ffffff, 0x07ffffff, 0x0fffffff,
 0x1fffffff,  0x3fffffff, 0x7fffffff, 0xffffffff };

unsigned const used_bits8[17] = {
 0x0000u,
 0x0001u,  0x0003u, 0x0007u, 0x000fu,
 0x001fu,  0x003fu, 0x007fu, 0x00ffu,
 0x01ffu,  0x03ffu, 0x07ffu, 0x0fffu,
 0x1fffu,  0x3fffu, 0x7fffu, 0xffffu };

unsigned const mul_25[25] = {
  0*25,  1*25,  2*25,  3*25,  4*25,  5*25,  6*25,  7*25,  8*25,  9*25,
 10*25, 11*25, 12*25, 13*25, 14*25, 15*25, 16*25, 17*25, 18*25, 19*25,
 20*25, 21*25, 22*25, 23*25, 24*25};

#if (USE_FLOAT)
/*fill*/
void __fastcall Fillf (float *data, int Number, float fill) {
  while (--Number>=0) *data++= fill;
}/*Fillf*/
#endif

void __fastcall Fill_int(int *data, int Number, int fill) {
  while (--Number>=0) *data++= fill;
}/*Fill_int*/

void __fastcall Fill_short(short *data, int Number, short fill) {
  while (--Number>=0) *data++= fill;
}/*Fill_short*/

void __fastcall Fill32(int32 *data, int Number, int32 fill) {
  while (--Number>=0) *data++= fill;
}/*Fill32*/

void __fastcall Fill16(int16 *data, int Number, int16 fill) {
  while (--Number>=0) *data++= fill;
}/*Fill16*/

void __fastcall Fill8 (int8  *data, int Number, int8  fill) {
  while (--Number>=0) *data++= fill;
}/*Fill8*/

#if (USE_FLOAT)
/*copy*/
void __fastcall Movef (float *src, float *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Movef*/
#endif

void __fastcall Move_int(int *src, int *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Move_int*/

void __fastcall Move_short(short *src, short *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Move_short*/

void __fastcall Move32(int32 *src, int32 *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Move32*/

void __fastcall Move16(int16 *src, int16 *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Move16*/

void __fastcall Move8 (int8  *src, int8  *dst, int Number) {
  while (--Number>=0) *dst++= *src++;
}/*Move8*/

void __fastcall LBIS(unsigned short *bitset, int from_bit, unsigned bit_str, int bit_str_size) {
 int nw, nb;
  nw= from_bit>>4; nb= from_bit&15;
  while (--bit_str_size>=0) {
    if (bit_str&1u) bitset[nw]= (unsigned short)((unsigned)bitset[nw]|bits16[nb]);
    else            bitset[nw]= (unsigned short)((unsigned)bitset[nw]&(~bits16[nb]));
    bit_str>>= 1u;
    if (++nb>=16) { nb= 0; nw++; }
  }/*while*/
}/*LBIS*/

unsigned __fastcall LBIR(unsigned short *bitset, int from_bit, int bit_str_size) {
 int i, nw, nb; unsigned r;
  nw= from_bit>>4; nb= from_bit&15; r= 0u; i= bit_str_size;
  while (--i>=0) { r>>=1u;
    if ((unsigned)bitset[nw]&bits16[nb]) r|= 0x8000u;
    if (++nb>=16) { nb= 0; nw++; }
  }/*while*/
  return (r>>(16-bit_str_size));
}/*LBIR*/
