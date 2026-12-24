/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_v8.h                               */
/* Protocol: v8,v34,v90                         */
/* Author: Vladimir Mints                       */
/* Comment: common v8,v34 interface for AVM     */
/************************************************/
#ifndef __v34_v8__
#define __v34_v8__

#include "vxx_targ.h"

  /*** channel work area (descriptor) ***/
#if 1
#if   (V34_Enable64States)
  #define v34_v8_channel_size  (1024*39) /*bytes reserved for v34,v8*/
#elif (V34_Enable32States)
  #define v34_v8_channel_size  (1024*31) /*bytes reserved for v34,v8*/
#else
  #define v34_v8_channel_size  (1024*27) /*bytes reserved for v34,v8*/
#endif
#else
#define v34_v8_channel_size (1024*31)
#endif

typedef struct {
  int Gap;
  unsigned char Reserved[v34_v8_channel_size];
} v34_v8_Descr, *v34_v8_Chan;


  /*** return codes ***/

/*Return code consists of 2 parts:
    low 8 bits - v34,v8 current status (see v34_v8_Status type)
    bit 8      - v34 transmitter is active i.e. transmits user data
                 else inactive (handshaking/rate renegotiations/retrain)
    bit 9      - v34 receiver is active i.e. receives user data
                 else inactive (handshaking/rate renegotiations/retrain)
    bit 10     - LAPM negotiated at the v8 level else not
 */

#define v34_Tx_Active      0x0100
#define v34_Rx_Active      0x0200
#define v8_LAPM_Negotiated 0x0400
#define v34_Ctx_Active     0x0800
#define v34_Crx_Active     0x1000
#define v8_CI_ANSam        0x2000
#define v8_Flags           0x4000

typedef enum {
  /*v8,v34 states*/
  v8_in_progress,    /*v8 works*/
  v34_handshaking,   /*v34/v90 handshaking in progress*/
  v34_connection,    /*v34/v90 in data exchange mode,
                       flags v34_Rx_Active/v34_Tx_Active show details*/
  v34_cleardown,     /*v34/v90 or v8 detects cleardown situation*/

  v34h_handshaking,  /*half-duplex v34 handshaking in [rogress*/
  v34h_connection,   /*half duplex v34 in data exchange mode, flags
                       v34_Rx_Active/v34_Tx_Active/v34_Crx_Active/v34_Ctx_Active
                       show details*/

  /*v8 not supported states*/
  v8_no_answer,      /*we are calling side: v8 detects ANS rather then ANSam,
                       remote modem doesn't support v8, please go to automode
                       (v8 requires ~500 mlsec of ANS to detect this situation)*/
  v8_AA,             /*we are answering side: v8 detects AA rather then CM,
                       remote modem doesn't support v8, please go to automode*/
  v8_nothing,        /*we are answering side: v8 can't recognize any answer,
                       probably v22/v22bis, go to v22bis or automode
                       (ANSam is already sent)
                       v34hd: remote FAX doesn't support v8/v34 (probably)
                       */

  /*v8 suported but v34 not*/
  v8_give_v32,       /*v8 handshaking results in v32/v32bis*/
  v8_give_v22,       /*v8 handshaking results in v22/v22bis*/
  v8_give_v23,       /*v8 handshaking results in duplex v23*/
  v8_give_v21,       /*v8 handshaking results in duplex v21*/

  v8_give_v17,       /*v8 handshaking results in FAX v17*/
  v8_give_v29,       /*v8 handshaking results in FAX v29*/
  v8_give_v27       /*v8 handshaking results in FAX v27ter*/

} v34_v8_Status;



   /*** user data streams ***/

typedef unsigned (__fastcall *FromUserToLine)(void *Upper_Id);
/*v34 uses this call to get (from user) 32/8 bits of data to be sent to remote
  modem. LSB is transmitted first.
 */

typedef void  (__fastcall *FromLineToUser)(void *Upper_Id, unsigned Bits16);
/*v34 uses this call to put 16/8 bits of data (received from remote modem) to user.
  LSB is first in time.
 */



   /*** procedures ***/
#define v34_v8_mode_calling      0x0001
#define v34_v8_mode_LAPM         0x0002
#define v34_v8_mode_v90a         0x0004
#define v34_v8_mode_AuxChannel   0x0008
#define v34_v8_mode_recipient    0x0010
#define v34_v8_mode_source       0x0020
#define v34_v8_mode_control_2400 0x0040
#define v34_v8_mode_CI           0x0080

int __fastcall v34_v8_Init(v34_v8_Chan context,int nMalloc, void *Upper_Id,
                          int Trace_Channel_Id,
                          int v34_v8_mode,
                          unsigned max_desirable_rate,
                          int dBm_Nominal,
                          int dBm_Max2,
                          int A_not_U_law);
/*v34/v8 channel init.
  context            - current connection context

  Upper_Id           - upper level context indentifier (v34 will call upper
                       layer using this identifier)

  Trace_Channel_Id   - v34/v90/v8 channel identifier used for trace purposes
                       only

  v34_v8_mode        - set of v34_v8_mode_... flags
                       if (v34_v8_mode&v34_v8_mode_calling) { start as calling }
                       else                                 { start as answering }
                       if (v34_v8_mode&v34_v8_mode_LAPM) { declare LAPM at v8 level }
                       else                              { don't do this }
                       if (v34_v8_mode&v34_v8_mode_v90a) { enable  v90 analogue connection }
                       else                              { disable v90 digital connection }
                       if (v34_v8_mode&v34_v8_mode_AuxChannel) {
                         enable v34 auxiliary channel
                       }
                       v34_v8_mode_recipiet - use half-duplex v34 in recipient mode
                       v34_v8_mode_source   - use half_duplex v34 in source mode
                       v34_v8_mode_control_2400 - use half-duplex 2400 BPS control
                                                  channel else 1200 BPS
                       v34_v8_mode_CI       - half-duplex (FAX) call starts from
                                              the CI-signal (else from the CNG)

  max_desirable_rate - max desirable v34/v90 rate in bits per second (<=56000)
                       v34 also uses this value to select set of possible
                       baud rates
                       if (bit rate > 21600) { symbol rate 3000 is enabled }
                       if (bit rate > 26400) { symbol rate 3200 is enabled }
                       if (bit rate > 31200) { symbol rate 3429 is enabled }
                       Symbol rate 2400 is always enabled.
                       if (bit rate > 33600) { v90 tx and v34 rx mode is enabled }

  dBm_Nominal        - desirable output signal power level in dBm as positive
                       number from 6 to 31. v34,v8 will maitain this level.

  dBm_Max2           - max possible output signal power level in 1/2 dBm
                       units 1<=dBm_Max2<=32. v90 (unlike v34/v8) maintains
                       nominal output signal power level during handshaking only.
                       In data transmission mode v90 uses another output signal
                       power. This parameters limits this power. The greater
                       power the greater possible transmission speed.

  A_not_U_law        - use A or u-law coding

  return code: !=0 - error detected
 */


void __fastcall SetUserToLineStream(v34_v8_Chan context, FromUserToLine Stream);
/*Set user => line data stream. v34/v90 will use this entry point to get data 
  to be sent to line. v34hd will use this entry point to get page data to be sent
  to line. Procedure may be called after v34_v8_Init call.
 */

void __fastcall SetUserToAuxStream(v34_v8_Chan context, FromUserToLine Stream);
/*Set user => auxiliary channel data stream. v34 will use this entry point to get
  one data bit to be sent through auxiliary channel.v34hd will use this entry point
  to get 8 data bits to be sent through control channel.
  Procedure may be called after v34_v8_Init call.
 */

void __fastcall SetLineToUserStream(v34_v8_Chan context, FromLineToUser Stream);
/*Set line => user data stream. v34/v90 will use this entry point to send received
  from remote modem data to user. v34hd will use this entry point to received from
  remote FAX page data to user. Procedure may be called after v34_v8_Init call.
 */

void __fastcall SetAuxToUserStream(v34_v8_Chan context, FromLineToUser Stream);
/*Set auxiliary channel => user data stream. v34 will use this entry point to send
  one data bit (received from remote modem through auxuliary channel) to user.
  v34hd will use this entry point to send 8 control channel data bits to user.
  Procedure may be called after v34_v8_Init call.
 */

int __fastcall v34_v8_Modulate(v34_v8_Chan context,
                               unsigned char *Output_Data,
                               int Output_Data_Size,
                               int *Filled);
/*v34/v90/v8 modulator. Procedure fills output buffer by A/U coded v8/v34/v90 data.
   context          - current connection context (open by v34_v8_Init)
   Output_Data      - address of output data buffer
   Output_Data_Size - size of this buffer (Output_Data_Size>=_MdmBlockSize (see vxx_targ.h))
   Filled           - number of bytes actually placed into output data buffer
                      (procedure may remain output buffer nonfull if it wants
                       to send signal to upper layer through return code)
   return code:     - see return codes.
 */


int __fastcall v34_v8_Demodulate(v34_v8_Chan context,
                                 unsigned char *Input_Data,
                                 int Input_Data_Size,
                                 int *Processed);
/*v34/v8 demodulator. Procedure reads input buffer filled by A/U coded
  v8/v34 data and demodulates them.
    context         - current connection context (open by v34_v8_Init)
    Input_Data      - address of input data buffer
    Input_Data_Size - size of this buffer (may have any size but more preferable
                      to have Input_Data_Size=_DmdBlockSize)
    Filled          - number of bytes actually processed (procedure may remain
                      input buffer nonempty if it wants to send signal to upper
                      layer through return code)
    return code:    - see return codes.
 */


void __fastcall v34_v8_ConnectionInfo(v34_v8_Chan context,
                                      int *Tx_Bit_Rate,
                                      int *Rx_Bit_Rate,
                                      int *Round_Trip_Delay,
                                      int *AuxEnabled);
/*Procedure returns v34/v34h/v90 connection parameters.
  Procedure may be called at any
  time after end of handshaking.
    context          - current connection context (open by v34_v8_Init)
    Tx_Bit_Rate      - current transmission bit rate (in BPS)
    Rx_Bit_Rate      - current receiving bit rate (in BPS)
    Round_Trip_Delay - round-trip delay in mlsec
    if (standard!=v34h) { //modem (duplex) standards
      AuxEnabled       - 1: auxiliary channel is active
                         0: auxiliary channel is disabled
    } else { //FAX v34h connection
      AuxEnabled       - control channel bit rate (in BPS)
    }
 */

void __fastcall v34_v8_ForceClearDown(v34_v8_Chan context);
/*Procedure forces v34/v90 to start clear down procedure. End of clear down procedure
  may be detected through return code
 */

#endif
