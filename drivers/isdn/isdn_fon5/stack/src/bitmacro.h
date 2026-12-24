/*---------------------------------------------------------------------------*\

 * $Id: bitmacro.h 1.1 1996/03/08 16:21:36Z HJORTMANN Rel $

 * $Log: bitmacro.h $
 * Revision 1.1  1996/03/08 16:21:36Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _BITMACRO_H_
#define _BITMACRO_H_

/*-------------------------------------------------------------------------*\
 * L”scht alle Bits
\*-------------------------------------------------------------------------*/
#define ClearAllBits(Ziel)        (Ziel) = 0
/*-------------------------------------------------------------------------*\
 * Setzt in "Ziel" alle Bits die in "BitMask" gesetzt sind
\*-------------------------------------------------------------------------*/
#define SetBits(Ziel, BitMask)    (Ziel) |= (BitMask)
/*-------------------------------------------------------------------------*\
 * L”scht in "Ziel" alle Bits die in "BitMask" gesetzt sind
\*-------------------------------------------------------------------------*/
#define ClearBits(Ziel, BitMask)  (Ziel) &= (~BitMask)
/*-------------------------------------------------------------------------*\
 * TRUE, wenn in "Obj" MINDESTENS EIN Bit aus der "BitMask" gesetzt ist
\*-------------------------------------------------------------------------*/
#define IsAnyBit1(Obj, BitMask)     ((Obj) & (BitMask))
/*-------------------------------------------------------------------------*\
 * Liefert TRUE, wenn in "Obj" ALLE Bits aus der "BitMask" gesetzt sind
\*-------------------------------------------------------------------------*/
#define AreAllBits1(Obj, BitMask)    (((Obj) & (BitMask)) == (BitMask))
/*-------------------------------------------------------------------------*\
 * Liefert TRUE, wenn in "Obj" ALLE Bits aus der "BitMask" gel”scht sind
\*-------------------------------------------------------------------------*/
#define AreAllBits0(Obj, BitMask)    (((Obj) & (BitMask)) == 0)

#endif /* _BITMACRO_H_ */
