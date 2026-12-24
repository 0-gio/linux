/*---------------------------------------------------------------------------*\
 *
 *  $Id: port_io.h 1.1 2004/01/26 12:22:15Z mpommerenke Exp $
 *
 *  $Log: port_io.h $
 *  Revision 1.1  2004/01/26 12:22:15Z  mpommerenke
 *  Initial revision
 *  Revision 1.1  2000/04/06 07:55:06Z  NPansch
 *  Initial revision
 *
\*---------------------------------------------------------------------------*/
#ifndef __PORT_IO_H_
#define __PORT_IO_H_

#include "basetype.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * einzelner Zugriff, byte
\*---------------------------------------------------------------------------*/
unsigned char __fastcall InpByte(unsigned Port);
void 		  __fastcall OutpByte(unsigned Port, unsigned char Data);

/*---------------------------------------------------------------------------*\
 * einzelner Zugriff, double word (32 Bit)
\*---------------------------------------------------------------------------*/
unsigned long __fastcall InpDWord(unsigned Port);
void          __fastcall OutpDWord(unsigned Port, unsigned long Data);

/*---------------------------------------------------------------------------*\
 * mehrfacher Zugriff, byte
 * - Zugriff erfolgt wiederholt byteweise
 * - BuffLen: Anzahl der zu ¸bergebenden Bytes
 * - Buffer:  Grˆﬂe muﬂ mindestens BuffLen entsprechen: sizeof(Buffer) == BuffLen
\*---------------------------------------------------------------------------*/
void __fastcall InpByteBlock(unsigned Port, unsigned char *Buffer, unsigned BuffLen);
void __fastcall OutpByteBlock(unsigned Port, unsigned char *Buffer, unsigned BuffLen);

/*---------------------------------------------------------------------------*\
 * mehrfacher Zugriff, double word (32 Bit)
 * - Zugriff erfolgt wiederholt jeweils in 32-Bit-Breite
 * - BuffLen: Anzahl der zu ¸bergebenden Bytes
 *            Ist Bufflen nicht durch 4 teilbar, wird die Anzahl der Zugriffe
 *            aufgerundet: Anzahl_Zugriffe = (BuffLen + 3) >> 2
 *            z.B.: BuffLen == 6 -> 2 Zugriffe 
 * - Buffer:  Grˆﬂe muﬂ mindestens BuffLen entsprechen, aufgerundet auf die
 *            n‰chste DWord-Grenze:
 *            z.B.: BuffLen == 6 -> Buffer muﬂ 8 Byte groﬂ sein
\*---------------------------------------------------------------------------*/
void __fastcall InpDWordBlock(unsigned Port, unsigned char *Buffer, unsigned BuffLen);
void __fastcall OutpDWordBlock(unsigned Port, unsigned char *Buffer, unsigned BuffLen);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#endif /*--- #ifndef __PORT_IO_H_ ---*/
