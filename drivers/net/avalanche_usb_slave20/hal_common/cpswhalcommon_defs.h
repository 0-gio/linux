/**@file*********************************************************************
 *  TNETDxxxx Software Support
 *  Copyright (c) 2003 Texas Instruments Incorporated. All Rights Reserved.
 *
 *  FILE: CPSWHALCOMMON_DEFS.H
 *
 *  DESCRIPTION:
 *      CPHAL typedefs needed for OS application
 *
 *  HISTORY:
 *      Date      Modifier              Ver    Notes
 *      14Nov03   Michael Hanrahan      1.00   from stddef.h
 *****************************************************************************/
#ifndef _CPSWHALCOMMON_DEFS_H
#define _CPSWHALCOMMON_DEFS_H

typedef const char HAL_CONTROL_KEY;

  #ifndef _INC_ADAM2

    typedef char           bit8;
    typedef short          bit16;
    typedef int            bit32;

    typedef unsigned char  bit8u;
    typedef unsigned short bit16u;
    typedef unsigned int   bit32u;

  #endif  /* _INC_ADAM2  */

#endif /* _CPSWHALCOMMON_DEFS_H */
