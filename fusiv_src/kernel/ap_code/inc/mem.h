/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

/* empty file for compilation */


#ifdef VXWORKS

#define SETBIT(var, bit, val)        if (val) var |= (1 << bit ## _BIT ); else var &= ~(1 << bit ## _BIT)

#define GETBIT(var, bit)        (((var) >> bit ## _BIT) & 0x1)


#define ZEROMASK(fld)           ((1 << (fld ## _LEN)) - 1)
#define FLDMASK(fld)            (ZEROMASK(fld) << (fld ## _FST))
#define SETFIELD(var, fld, val) (var = (var & ~FLDMASK(fld)) | (((val) & ZEROMASK(fld)) << fld ## _FST))
#define GETFIELD(val, fld)      (((val) >> (fld ## _FST)) & ZEROMASK(fld))

// Local additions to make register setting simpler
#define VAL(bit)                (1 << (bit ## _BIT))
#define FIELD(fld, val)         ((val) << (fld ## _FST))

#endif
