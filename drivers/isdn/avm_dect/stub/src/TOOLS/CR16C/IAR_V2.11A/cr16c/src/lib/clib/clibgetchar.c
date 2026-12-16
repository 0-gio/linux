/**************************************************
 *
 * Stubs used by CLIB to when used with a DLIB run-time environment.
 *
 * Copyright 2001 IAR Systems. All rights reserved.
 *
 * $Revision: 1.2 $
 **************************************************/

/* Declarations of functions written in assembler. */

int __getchar(void);


/* Implementation of function expected to be present. */

int getchar()
{
  return __getchar();
}
