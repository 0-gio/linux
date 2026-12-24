/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: HDLC_CRC.h                             */
/* Protocol: LAPM                               */
/* Author: Andrew Dubovsky                      */
/* Corrected: Vladimir Mints                    */
/* Comment: CRC calculation service             */
/************************************************/
#ifndef __HDLC_CRC__
#define __HDLC_CRC__

   /*** CRC (x**16+x**12+x**5+1) calculation ***/

extern unsigned short const crcFullTable[256];

/*one step of byte CRC*/
#define CrcHdlcAddByte(crc,ByteValue) \
  (unsigned short)(crcFullTable[(ByteValue^crc)&0xff]^(crc>>8))

/*CRC for array of bytes*/
unsigned short __fastcall CrcHdlcCalc(unsigned char *ptr, unsigned short len);

/*CRC for bit string stored as array of words*/
unsigned short __fastcall BitCRC(unsigned short *data, int start_bit, int num_of_bits);

/*CRC for array of bytes stored as array of words*/
unsigned short __fastcall ByteCRC(unsigned short *data, int num_of_bytes);

#endif
