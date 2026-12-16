/* Copyright (C) 2006 Ikanos Communications 
 * See IKANOS_PROP_LICENSE.txt for license information. */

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
