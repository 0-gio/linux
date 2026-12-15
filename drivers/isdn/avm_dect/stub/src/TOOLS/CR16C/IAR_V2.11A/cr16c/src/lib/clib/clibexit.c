/**************************************************
 *
 * Stubs used by CLIB to when used with a DLIB run-time environment.
 *
 * Copyright 2001 IAR Systems. All rights reserved.
 *
 * $Revision: 1.2 $
 **************************************************/

/* Declarations of functions written in assembler. */

void __exit(int);


/* Implementation of function expected to be present. */

void exit(int error_code)
{
  __exit(error_code);
}
