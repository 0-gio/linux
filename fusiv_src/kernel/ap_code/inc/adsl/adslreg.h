/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info : global registration list
 */

#ifndef _ADSLREG__H
#define _ADSLREG__H




#define ADSL_UP 	1              
#define ADSL_DOWN 	0              

typedef struct adslLinkRegister
{
    void (*pLinkUpHandler)(void *);
    void *pUpHandlerParm;
    void (*pLinkDownHandler)(void *);
    void *pDownHandlerParm;
    struct adslLinkRegister *pNextReg;
    struct adslLinkRegister *pPrevReg;
}adslLinkRegister;

extern adslLinkRegister *gAdslLinkRegList; /* global registration list  */

void processRegRequest(adslLinkRegister *);
void unregisterAdslHandler( adslLinkRegister *);
adslLinkRegister * registerAdslHandler(void (*)(void *), void *,
                                       void (*)(void *), void *);
#endif
