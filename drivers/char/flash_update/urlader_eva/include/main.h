/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1996-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*   NOTE: THIS VERSION OF CODE IS MAINTAINED BY TELOGY NETWORKS AND NOT TI!   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef _MAIN_H_
#define _MAIN_H_


void _start(void);
void reboot(void);
void delay(unsigned int units);

void init_power(void);
void init_platform(void);
void init_led(void); 
void init_phy(void); 
#if defined(ARM1176)
void shutdown_phy(void);
#endif
void xilinx_reset(void); 
void reset_device(unsigned int bit, unsigned int reset);
int  is_Vlynq_Boot(void);

void print_config_info(void);

unsigned int GetCPU_Clock(void); 
unsigned int GetSystem_Clock(void);
unsigned int t_get(void);

unsigned int change_firmware(void);

#endif /* _MAIN_H_ */
