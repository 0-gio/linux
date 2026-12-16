/* Copyright (C) 2006 Ikanos Communications
 * See IKANOS_PROP_LICENSE.txt for license information. */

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
