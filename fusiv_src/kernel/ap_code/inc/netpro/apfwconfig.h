/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef _APFWCONFIG_H_
#define _APFWCONFIG_H_

typedef struct {
    unsigned char ucStatus;      /* Attack Enable/Disable config */
} apAttacksConfig_t;

/* AP Firewall configuration */
typedef struct {
    unsigned int  ucFwStatus;   /* Device in router or firewall mode */
} apFwConfig_t;

#endif /* _APFWCONFIG_H_ */
