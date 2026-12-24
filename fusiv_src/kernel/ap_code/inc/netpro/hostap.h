/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef _HOSTAP_H_
#define _HOSTAP_H_

void rdApIntrptStatusReg(unsigned char apId, unsigned short *val);
void clearApIntrptStatusReg(unsigned char apId, unsigned short val);

void rdApIntrptMaskReg(unsigned char apId, unsigned short *val);

void disableApIntrpt(unsigned char apId, unsigned short val);
void enableApIntrpt(unsigned char apId, unsigned short val);

void clearApEventOutReg(unsigned char apId, unsigned short val);

void *getCluster(void);
void putCluster(void *ulPtr);
void *mallocSlaveMem(unsigned long size);

#endif /* _HOSTAP_H_ */
