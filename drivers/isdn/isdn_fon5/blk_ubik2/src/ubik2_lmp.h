/*-----------------------------------------------------------------------------*\
	AR7 - UBIK2 Link Message Protocol
    content of message channel of UBIK2 Upper Layer Protocol

    dependencies: ubik2_ul.h
\*-----------------------------------------------------------------------------*/

#ifndef _UBIK2_LMP_H_
#define _UBIK2_LMP_H_

/* AR7 -> UBIK2:                                    */
/*   Byte 1: channel   (type: enum _logic_chan_ul)  */
/*   Byte 2: command   (type: enum _link_command)   */
/*   Byte 3: parameter (type: enum _link_parameter) */
/*   if parameter == link_param_extended:           */
/*   Byte 4,5:      length n of extended parameter  */
/*   Byte 6..(n+5): extended parameter data         */
/*                                                  */
/* UBIK2 -> AR7:                                    */
/*   Byte 1: channel   (type: enum _logic_chan_ul)  */
/*   Byte 2: command   (type: enum _link_command)   */
/*   Byte 3: parameter (type: enum _link_parameter) */
/*   Byte 4: reason    (type: enum _link_reason)    */
/*   if parameter == link_param_extended:           */
/*   Byte 5,6:      length n of extended parameter  */
/*   Byte 7..(n+6): extended parameter data         */

/* zulässige Parameter AR7 -> UBIK2                 */
/*   open:  proto_hdlc, proto_transp                */
/*   close: none                                    */
/*   flush: tx, rx, tx_rx                           */

enum _link_command {
    link_command_open  = 0,
    link_command_close = 1,
    link_command_flush = 2,
    link_command_global_start = 3,
    link_command_trace = 4
};

enum _link_param {
    link_param_none         = 0x00,
    link_param_proto_hdlc   = 0x01,
    link_param_proto_transp = 0x02,
    link_param_tx           = 0x03,
    link_param_rx           = 0x04,
    link_param_tx_rx        = 0x05,
    link_param_extended     = 0xFF
};

enum _link_reason {
    link_reason_success         = 0x00,
    link_reason_fail            = 0x01,
    link_reason_already_open    = 0x02,
    link_reason_already_closed  = 0x03,
    link_reason_pending         = 0x04,
    link_reason_unknown_param   = 0xFD,
    link_reason_unknown_command = 0xFE,
    link_reason_unknown_channel = 0xFF
};

struct _ar7ubik2_link_message_toubik2 {
    unsigned char Channel;
    unsigned char Command;
    unsigned char Param;
};

struct _ar7ubik2_link_message_toar7 {
    unsigned char Channel;
    unsigned char Command;
    unsigned char Param;
    unsigned char Reason;
};

#endif /* _UBIK2_LMP_H_ */

