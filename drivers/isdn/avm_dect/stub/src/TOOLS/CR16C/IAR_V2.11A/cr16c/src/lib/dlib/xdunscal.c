/* _Dunscale function -- IEEE 754 version */
#define _FLOATING_NO_INLINES
#include "xmath.h"
_STD_BEGIN

/* Code moved to xxdunscal8.h */

#if __DOUBLE_SIZE__ == 4

 #include "xxtd.h"
 #include "xxdunscal4.h"

#elif __DOUBLE_SIZE__ == 8

 #include "xxtd.h"
 #include "xxdunscal8.h"

#else /* ! __DOUBLE_SIZE__ == 4 or 8 */
#error __DOUBLE_SIZE__ must be 4 or 8
#endif /* __DOUBLE_SIZE__ == 4 */

_STD_END
/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
