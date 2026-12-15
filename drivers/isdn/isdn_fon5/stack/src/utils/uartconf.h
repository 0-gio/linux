/*---------------------------------------------------------------------------*\

 * $Id: uartconf.h 1.1 1996/03/08 16:22:37Z HJORTMANN Rel $

 * $Log: uartconf.h $
 * Revision 1.1  1996/03/08 16:22:37Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*
//  initialisierung:	chan_out_word (....);
//			chan_out_word (....);
//			     .
//			     .
//			     .
//			chan_out_word (uartinit)
//
//
//  schreiben:		chan_out_word (byte), oder
//
//
//			chan_out_word (length | 0x20000000)
//			chan_out_message (length, msg)
//
//  lesen:		chan_in_word (&length)
//			chan_in_message (length, msg)
//
//
*/

#ifndef _uartconf_h
#define _uartconf_h

enum uartconfig {

    /*-----------------------------##########################*/
    uart50     = 0x40000000,
    uart110    = 0x40000100,
    uart134_5  = 0x40000200,
    uart150    = 0x40000300,
    uart300    = 0x40000400,
    uart600    = 0x40000500,
    uart1200   = 0x40000600,
    uart1800   = 0x40000700,
    uart2000   = 0x40000800,
    uart2400   = 0x40000900,
    uart3600   = 0x40000a00,
    uart4800   = 0x40000b00,
    uart7200   = 0x40000c00,
    uart9600   = 0x40000d00,
    uart19200  = 0x40000e00,
    uart38400  = 0x40000f00,

    /*-----------------------------##########################*/
    uartset_rts_cts	= 0x40001000,
    uartno_flow_control = 0x40001100,

    /*-----------------------------##########################*/
    uartstop1 = 0x40001200,
    uartstop2 = 0x40001300,

    /*-----------------------------##########################*/
    uartparityno   = 0x40001400,
    uartparityeven = 0x40001500,
    uartparityodd  = 0x40001600,

    /*-----------------------------##########################*/
    uartdbits7 = 0x40001700,
    uartdbits8 = 0x40001800,

    /*-----------------------------##########################*/
    uartinit = 0x40001900,

    /*-----------------------------##########################*/
    uartnomoredata   = 0x40002000,
    uartmoredata     = 0x40002100,

    /*-----------------------------##########################*/
    uartinblksize	= 0x40002200,
    uartoutblksize	= 0x40002300

    };

#endif
