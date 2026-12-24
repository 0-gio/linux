/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 */

#ifndef _CBUFF_H_
#define _CBUFF_H_

/* #include <extvar.h> */
#ifndef _BITMAP_H


/* bitmap .h */
#ifndef _BITMAP_H
#define _BITMAP_H

#ifdef __ghs__
#include "ghsdefines.h"
#endif

#ifdef __GNUC__
//#include "defines.h"
#include <defines.h>
#endif


# define ELE_ALLOCATED  1
# define ELE_FREE       0

# define BitmapSize(size) (size % 8 == 0) ? (size/8) : (size/8 + 1)

#endif

#endif

typedef struct cbufft
{
  UCHAR          cell[53];
  /*
  UCHAR          dummycell[53];
  struct cbufft* next_1;
  struct cbufft* prev_1;
  */
  struct cbufft* next;
  struct cbufft* prev;
  UCHAR          AUU;

}CBuff_t;

INT32  cbufInit( UINT32 numCells );
CBuff_t*  cbufNew( VOID );
VOID cbufDelete( CBuff_t* pDelete);

#define CSIZE (sizeof(struct cbufft))

#define MAXINDEXCBUF 200
extern UCHAR cbufBit[BitmapSize(MAXINDEXCBUF)];
extern struct cbufft *cbufPool;

#endif
