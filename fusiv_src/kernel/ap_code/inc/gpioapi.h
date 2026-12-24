/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * File Name	:	$RCSfile: gpioapi.h,v $
 * Info		:       gpioApi header file	
 * CVS ID	:	$Id: gpioapi.h,v 1.3.12.1 2014/06/24 13:39:25 ppabba Exp $
 */

#ifndef _GPIO_API_H
#define _GPIO_API_H

/* 
 * The return status from gpioApi can have the following states 
 */
typedef enum gpioApiResult
{ 
    GPIO_API_DONE,      /* if done ok */
    GPIO_API_ERROR,     /* if done with error */
    GPIO_API_NOT_IMPLEMENTED  /* if not implemented on board */

} gpioApiResult ;

/* 
 * gpioApi can be asked to set the following modes
 * Note that the term activity in the following enum
 * can be implemented differently -
 * blink the LED at fixed rate or
 * just turn ON-OFF the LED.
 */
typedef enum gpioSetModes
{ 
    CONFIG_BOARD_STATUS_LED_ACTIVITY,   /* To display board's status Led Activity*/
    CONFIG_USB_PHY_CONTROL,             /* To set/reset the usb Phy */ 
    CONFIG_USB_LINK_STATE,              /* To display usb link up/down */
    CONFIG_USB_LINK_ACTIVITY,           /* To display usb link activity */
    CONFIG_ADSL_LINK_STATE,             /* To display adsl link up/down */
    CONFIG_ADSL_RX_LED_ACTIVITY,        /* To display adsl rx activity */
    CONFIG_ADSL_TX_LED_ACTIVITY,        /* To display adsl tx activity */
    CONFIG_CODEC_CS0,                   /* To enable/disable codec CS0 */
    CONFIG_CODEC_CS1,                   /* To enable/disable codec CS1 */
    CONFIG_PPPOE_LINK_ACTIVITY,         /* To display pppoe link activity*/
    CONFIG_PPPOE_LINK_ERROR,            /* To display pppoe link error */
    CONFIG_USB_PORT0_STATE,
    CONFIG_USB_PORT1_STATE
}gpioSetModes;

/*  Name  : gpioApiSetMode()
 *  params: mode - can have values from gpioSetModes enum
 *          value - Non-Zero for start of activity / set / enable
 *                  Zero for stop of activity / reset / disable
 *  output: GPIO_API_DONE, GPIO_API_ERROR, GPIO_API_NOT_IMPLEMENTED
 */
gpioApiResult gpioApiSetMode(gpioSetModes mode, int value);

/* 
 * getting information from gpioApi module 
 */
typedef enum gpioGetInfoModes
{
    FACTORY_RESET_SW_STATUS,    /* Gives the factory reset button state */
    USB_CABLE_SENSE_STATUS,     /* Gives the usb cable sense state */
    EAGLE_PF4_STATUS            /* reads the pf4 status which is a gpio
                                 * in case of falcon based boards */  
}gpioGetInfoModes;

/*  Name  : gpioApiGetStatus()
 *  params: mode - can have values from gpioGetInfoModes enum
 *          value - Non-Zero for present/yes/up/on
 *                  Zero for not-present/no/off/down
 *  output: GPIO_API_DONE, GPIO_API_ERROR, GPIO_API_NOT_IMPLEMENTED
 */
gpioApiResult gpioApiGetStatus(gpioGetInfoModes mode, int *value);

/* 
 * using the gpios as their interrupt sources
 */
typedef enum gpioIsrModes 
{
    CONFIG_VOICE_DSP,   /* To configure the voice dsp intr */
    CONFIG_DYING_GASP,  /* To configure the dying gasp intr */
    CONFIG_PCMCIA       /* To configure the pcmcia intr */
}gpioIsrModes;

/* function prototype of the registering routine */
typedef void (*gpioIsr)(void *);
    
/*  Name  : gpioApiRegisterIsr()
 *  params: mode - can have values from gpioIsrModes enum
 *          routine - to be registered with the system
 *          attr - attribute needed for the function "routine"
 *  output: GPIO_API_DONE, GPIO_API_ERROR, GPIO_API_NOT_IMPLEMENTED
 */
gpioApiResult gpioApiRegisterIsr(gpioIsrModes mode, gpioIsr routine, void *attr);

/* 
 * reset functionality controlled by gpios
 */
typedef enum gpioResetDevices
{
    CONFIG_PCMCIA_HARD_RESET,        /* Do a pcmcia reset operation */
    CONFIG_EAGLE_SOFT_RESET,         /* Do a eagle reset operation */
    CONFIG_VOICE_DSP_SOFT_RESET,     /* Do a voice dsp reset operation */
    CONFIG_ETH_PHY_RESET,            /* Do a eth phy reset operation */
}gpioResetDevices;

/*  Name  : gpioApiResetDevices()
 *  params: device - can have values from gpioResetDevices enum
 *  output: GPIO_API_DONE, GPIO_API_ERROR, GPIO_API_NOT_IMPLEMENTED
 */
gpioApiResult gpioApiResetDevices(gpioResetDevices device);

/*
 * Addressing controlled by gpios
 */
typedef enum gpioAddressDevices
{
    CONFIG_FLASH_ADDR,          /* To get the flash address mask */
    CONFIG_PCMCIA_IO_ADDR,      /* To get the pcmcia io base address mask */
}gpioAddressDevices;

/*  Name  : gpioApiGetAddrMask()
 *  params: device - can have values from gpioAddressDevices enum
 *          value - Zero - clear the gpios used by the device
 *                  Non-Zero - create a address mask
 *          mask - returns the valid addr mask        
 *  output: GPIO_API_DONE, GPIO_API_ERROR, GPIO_API_NOT_IMPLEMENTED
 */

gpioApiResult gpioApiGetAddrMask(gpioAddressDevices device, void *addr, void **mask);

void gpioApiInitialize(void);
/* gpio_rg.c */

gpioApiResult gpioSetUsbPhy(int value);
gpioApiResult gpioSetUsbLinkState(int value);
gpioApiResult gpioSetUsbLinkActivity(int value);
gpioApiResult gpioSetAdslLink(int value);
gpioApiResult gpioSetStatusLedActivity(int value);
gpioApiResult gpioSetCodecCS0(int value);
gpioApiResult gpioSetCodecCS1(int value);
gpioApiResult gpioSetpppoeLinkActivity(int value);
gpioApiResult gpioSetpppoeLinkError(int value);
gpioApiResult gpioGetUsbCableSenseStatus(int *status);
gpioApiResult gpioGetFactoryResetStatus(int *status);
gpioApiResult gpioResetDsp(void);
gpioApiResult gpioResetPcmcia(void);
gpioApiResult gpioRegisterDyingGaspIsr(gpioIsr routine, void *attr);
gpioApiResult gpioRegiserVoiceDspIsr(gpioIsr routine, void *attr);
gpioApiResult gpioRegisterPcmciaIsr(gpioIsr routine, void *attr);
gpioApiResult gpioGenPcmciaIoAddr(void *addr, void **mask);
gpioApiResult gpioGenFlashAddr(void *pAddr, void **mask);
gpioApiResult gpioSetAdslRxActivity(int value);
gpioApiResult gpioSetAdslTxActivity(int value);
gpioApiResult gpioGetEaglePF4Status(int *status);
gpioApiResult gpioResetEagle(void);
gpioApiResult gpioGetEaglePF4Status(int *status);
gpioApiResult gpioResetEagle(void);


#endif  /* _GPIO_API_H */
