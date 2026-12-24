/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * File Name	:	gpioisr.h
 * Info		:	include file for gpio isr registering
 * CVS ID	:	$Id: gpioisr.h,v 1.2.88.1 2014/06/24 13:39:26 ppabba Exp $
 */

#ifndef _GPIOISR_H_
#define _GPIOISR_H_

#include "defines.h"

/* function prototype of the registered routine */
typedef void (*gpio_isr_fptr)(void *);

/* structure used to store the functions registered */
typedef struct gpio_isr_st_{
    gpio_isr_fptr       func;
    void                *param;
}gpio_isr_st;

/* general program to register a gpio interrupt service routine for
 * each gpio bit independent of other bits.
 * This routine will route the gpio interrupts to CPE and enable all gpio
 * polarity     - 1 means active low       
 *                0 means active high
 * trig         - 1 means edge
 *                0 means level
 * both         - 1 means yes
 *                0 means no
 */
void gpioAssignInterrupt(gpio_isr_fptr f, void *attr, int pinNum, int polarity, int trig, int both);

#endif /*  _GPIOISR_H_ */
