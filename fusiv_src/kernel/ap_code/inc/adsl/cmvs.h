/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

/*******************************************************
 * file: cmvs.h
 *******************************************************/
/* new cmv data structure */
#ifndef _CMVS_H_
#define	_CMVS_H_

typedef struct {
int				numberOfCMV;
#if defined(IS_EAGLEPLUS) && (IS_EAGLEPLUS)
short			group;
short			address;
unsigned short	index;
#else
unsigned char	cmv[4];
unsigned short	offset;
#endif

unsigned short	pad;
unsigned int	data;
}cmvHeader;

typedef struct {
#if defined(IS_EAGLEPLUS) && (IS_EAGLEPLUS)
short			group;
short			address;
unsigned short	index;
#else
unsigned char	cmv[4];
unsigned short	offset;
#endif
unsigned short	pad;
unsigned int	data;
}cmvCommand;

typedef struct msgData
{
    UCHAR  cmd;     //* Read or Write 
#if IS_EAGLEPLUS	// FFD102403
	UINT16 group;
	UINT16 address;	
	UINT16 index;
#else
   	UCHAR  cmv[4];  // CMV name 
    UINT16 offset;  // CMV offset 
#endif
    UINT32  data;    // data (to write) 
    UINT32  id;      // id - used to identify when reading /
} MSG_DATA;

#endif	
