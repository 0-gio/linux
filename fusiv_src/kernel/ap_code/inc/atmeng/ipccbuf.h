/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef _IPCCBUF_H
#define _IPCCBUF_H

typedef struct _cbuf_t
{
  UCHAR          cell[53];
  struct _cbuf_t* next;
}Cbuf_t;

Cbuf_t *CbufAllocate( void );
Cbuf_t *CbufFree( Cbuf_t *pcbuf );
void CbufsReceived( void *p1, void *p2, void *p3 );
void CbufReturn( void );

#endif
