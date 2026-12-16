/*-----------------------------------------------------------------------------
 *       This file contains modules floating point exception flags.
 *
 *       Copyright 2001 IAR Systems. All rights reserved.
 *
 *       $Id: mathfloatflags.h 1.2 2001/11/14 09:30:17Z IASL Patch $
 *-----------------------------------------------------------------------------
 */
 
#ifndef MATHFLOATFLAGS_H
#define MATHFLOATFLAGS_H

#ifdef __IAR_SYSTEMS_ICC__
extern volatile unsigned char __FloatingPointFlags;
#endif

#define kFeInvalid      0     // Invalid Operation
#define kFeDivByZero    1     // Division By Zero
#define kFeOverflow     2     // Overflow
#define kFeUnderflow    3     // Underflow
#define kFeInexact      4     // Inexact

#endif
