#ifndef DELIC_H
#define DELIC_H

#if !defined( __GNUC__ )
#error to be compiled with GNU C only
#endif

#include "capidef.h"
#include "delicvar.cfg.h"

#if defined(TRACE)
#define TRACE_S0_STATEMACHINE
#endif

/* #define TEST 1 */
/* #define NDEBUG */
#if !defined( NDEBUG )
#define SHOW_DSP_STATISTIC
#endif
#if defined( SHOW_DSP_STATISTIC )
#define TIMEOUT_DSP_PERFORMANCE_MS 10000
#endif
/* #define TEST_SO_CONN */

/* #define _USE_DELIC_MOH_ */ /* music on hold functions */ 

/*-------------------------------------------------------------------------------------*\
 * types 
\*-------------------------------------------------------------------------------------*/
typedef unsigned int bitfield_t; 

typedef unsigned short WORD;
typedef unsigned int DWORD; 
#if !defined(FALSE)
#define FALSE 0
#endif
#if !defined(TRUE)
#define TRUE 1
#endif

/* #define NULL    ((void *)0) */
#define XXX 0   /* don't care */ 

/* FIXME */ 
#define POLL_CYCLE_MB_WRITE_MS 0

/*-------------------------------------------------------------------------------------*\
 * BOOT
\*-------------------------------------------------------------------------------------*/
#define MS_POLL_FOR_BOOT_IND                     10             /* polling cycle for boot ind from DELIC */ 
#define TIMEOUT_IND_START_LOADING_PROGRAM_RAM    100            /* time to wait for DELIC sending indication */ 
#define TIMEOUT_IND_START_LOADING_DATA_RAM       10             /* time to wait for DELIC sending indication */ 
#define TIMEOUT_IND_FIRMWARE                     10 
#define TIMEOUT_WRITE                            100            /* time to wait for free MBOX on writing */ 
#define TIMEOUT_READ                             0              /* time to wait for indication in MBOX */ 

/*-------------------------------------------------------------------------------------*\
 * mailbox data type
\*-------------------------------------------------------------------------------------*/
#define N_MB_DT_WORDS 16     /* max. 8(16) 16-bit values for mailbox data registers, if DMA is used 8 */ 

typedef struct 
{
    unsigned int n;   
    WORD data[N_MB_DT_WORDS];
} mailbox_data_t;

typedef struct 
{
    int            f_used;             /* 1 if in use */ 
    WORD           cmd;                /* bit 31 = value is valid */ 
    WORD           gen_data;           /* bit 31 = value is valid */ 
    mailbox_data_t data;  
} mailbox_t;

extern mailbox_t * const gp_mail_ind;

mailbox_t *mailb_alloc( WORD cmd );
void mailb_free( mailbox_t *p_mailb );

#define N_MAILBOXES 20
#define MAILB_ALLOC( cmd )  mailb_alloc( cmd )
#define MAILB_FREE( p_mb )  mailb_free( p_mb )

/*-------------------------------------------------------------------------------------*\
 * basic control of DELIC
\*-------------------------------------------------------------------------------------*/
typedef void ( *on_read_reg_t )( mailbox_t *p_mailb );  

typedef enum 
{
    DELIC_S_INITIAL = 1,
    DELIC_S_AUTOPOLL, 
    DELIC_S_IRQ, 

} delic_state_t;

typedef struct  
{
    delic_state_t state;
    on_read_reg_t pf_on_read_reg;                           
    unsigned int on_read_reg_n;    /* number of register words has been reqested */ 
    int loopfix_conn_id;
} delic_ctrl_t;

#define SET_STATE( s )  { g_delic_ctrl.state = (s); DBG( TRC, ( HEAD_F "SET_STATE: %s" _LF_, HEAD, dbg_get_delic_state( ))); }
#define GET_STATE( )  g_delic_ctrl.state 

/*-------------------------------------------------------------------------------------*\
 * subscriber address
\*-------------------------------------------------------------------------------------*/
#define SAD_GET_VIP(sad)        (((sad) & 0x18 ) >> 3 )                     /* VIP number of subscriber address (SAD) */ 
#define SAD_GET_CHN(sad)        ((sad) & 0x7 )                              /* channel number of subscriber address (SAD) */ 
#define SAD_SET_VIP(sad, vipno) (((sad) & ~0x18)|(((vipno) & 0x3) << 3 ))   /* VIP in SAD setzen */ 
#define SAD_SET_CHAN(sad,chan)  (((sad) & ~0x7 )|((chan)&0x7))              /* chan in SAD */ 
#define SAD_BUILD(vip,chan)     ((((vip) & 0x3 )<<3)|((chan)&0x7))          

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define _RX_ 0 
#define _TX_ 1 

/*-------------------------------------------------------------------------------------*\
 * commands and indications are coded internally in a DWORD
 *
 * coding of indicationsa
 * 10          9..8         7..0
 * mailbox     cmd/ind      ind
\*-------------------------------------------------------------------------------------*/

#define F_CMD                                       ( 0x100 )  
#define F_IND                                       ( 0x200 )
#define IS_CMD( cmd )                               ((( cmd ) & F_CMD ) == F_CMD )   
#define IS_IND( ind )                               ((( ind ) & F_IND ) == F_IND )   
#define IS_FREE( p_mb  )                            (( p_mb )->f_used == FALSE )
#define RELEASE_MAILBOX( p_mb  )                    (( p_mb )->f_used = FALSE ) 
#define RESERVE_MAILBOX( p_mb  )                    (( p_mb )->f_used = TRUE )

#define IND_IS_HDLC( x )    (((x)&0xf0)==0x30)
#define IND_IS_PB( x )      (((x)&0xf0)==0x80)

#define I_CMD( x )          ((WORD)((x)|F_CMD))        /* makes internal command / indication from external byte  */ 
#define I_IND( x )          ((WORD)((x)|F_IND))
#define X_CMDIND( x )       ((x)&~(F_CMD|F_IND))       /* pure mailbox command/indication */

/* #define READ_ALL             0xff                   [+ read all mailbox bytes +]  */
/* #define READ_X               0xfe                   [+ read as given in gen_data +]  */
/* #define IREAD( n )          (((n)&0xff)<<16) */
/* #define GET_READ_TYPE( xci ) (((xci)&(0xff<<16))>>16) */

#define NO_CMD_IND                                  0xFF

/* Boot */ 
#define CMD_START_BOOT                              I_CMD( 0x55 )
#define CMD_WRITE_PROGRAM_MEMORY                    I_CMD( 0xA0 )   /* | n, n = Amount, Start Address, Data */ 
#define CMD_WRITE_DATA_MEMORY                       I_CMD( 0xE0 )   /* | n, n = Amount, Start Address, Data */ 
#define CMD_FINISH_BOOT                             I_CMD( 0x1F )     
#define IND_START_LOADING_PROGRAM_RAM               I_IND( 0x1F )
#define IND_START_LOADING_DATA_RAM                  I_IND( 0xEF )       
#define IND_ERROR                                   I_IND( 0x70 )   /* 0b011100XX XX = Error Code  */ 
#define IND_FIRMWARE_VERSION                        I_IND( 0x00 )   /* FW Version Number ROM Version Number  */ 

/* General */ 
#define CMD_WRITE_REGISTER                          I_CMD( 0x01 )    /* Size MDT0: Destination address MDTx: Register value(s) */ 
#define CMD_READ_REGISTER                           I_CMD( 0x02 )    /* Size MDT0: Start address for read */ 
#define IND_READ_REGISTER                           I_IND( 0x01 )    /* Size Value(s) read from register */ 
#define IND_QUEUE_OVERFLOW                          I_IND( 0x05 )
#define IND_COMMAND_ERROR                           I_IND( 0x06 )

/* Configuration */ 
#define CMD_IOM_2000_REFERENCE_CHANNEL_SELECT       I_CMD( 0x05 )  /* IOM-2000 VIP and channel no.  */ 
#define CMD_IOM_2000_DELAY_MEASUREMENT              I_CMD( 0x04 )  /* IOM-2000 VIP and channel no.  */ 
#define CMD_IOM_2000_VIP_CHANNEL_CONFIGURATION      I_CMD( 0x03 )  /* -MDT0 H= TICCMR[31..24] MDT0 L= TICCMR[23..16] MDT1 H= TICCMR[15..8] MDT1 L= TICCMR[7..0]  */ 
#define CMD_FINISH_INITIALIZATION                   I_CMD( 0x06 )         
#define IND_IOM_2000_DELAY                          I_IND( 0x04 )  /* Delay Value */ 
#define IND_FINISH_VIP_CHANNEL_CONFIGURATION        I_IND( 0x02 )  /* ODT0 H = TICSTR[31..24] ODT0 L = TICSTR[23..16] ODT1 H = TICSTR[15..8] ODT1 L = TICSTR[7..0] */ 

/* IOM-2 C/I */ 
#define CMD_IOM2_WRITE_CI_VALUE                     I_CMD( 0x23 )  /* Size IOM-2 port and channel no.  C/I value  */ 
#define IND_IOM2_CHANGE_DETECTED                    I_IND( 0x41 )  /* Size IOM-2 port and channel no.  new C/I value  */ 
                                                    
/* IOM-2 Monitor Channel */ 
#define CMD_IOM2_SEARCH_ON 	                        I_CMD( 0x2B )
#define CMD_IOM2_SEARCH_RESET 	                    I_CMD( 0x2C )
#define CMD_IOM2_MONITOR_RESET 	                    I_CMD( 0x2D )
#define CMD_IOM2_TRANSMIT_CONTINUOUS 	            I_CMD( 0x29 )  /* IOM-2 port and channel no. 	Size 	Data */ 
#define CMD_IOM2_TRANSMIT 	                        I_CMD( 0x28 )  /* IOM-2 port and channel no. 	Size 	Data */ 
#define CMD_IOM2_TRANSMIT_RECEIVE_RECEIVE_ONLY 	    I_CMD( 0x2A )  /* IOM-2 port and channel no. 	Size 	Data */ 

#define IND_IOM2_TRANSFER_READY 	                I_IND( 0x53 )  /* -	-	-	         */ 
#define IND_IOM2_RECEIVE_CONTINUOUS 	            I_IND( 0x52 )  /* -	Size 	Data 	 */ 
#define IND_IOM2_RECEIVE 	                        I_IND( 0x51 )  /* -	Size 	Data 	 */ 
#define IND_IOM2_TRANSMIT_ABORT 	                I_IND( 0x55 )  /* -	-	-	 */ 
#define IND_IOM2_MONITOR_ACTIVE 	                I_IND( 0x54 )  /* IOM-2 port and channel no. 	-	-	 */ 
                                                    
/* IOM-2000 C/I Channels */ 
#define CMD_IOM2000_WRITE_CI_VALUE                  I_CMD( 0x0B )   /* Size IOM-2000 VIP and channel no. */ 
#define IND_IOM2000_CHANGE_DETECTED                 I_IND( 0x11 )   /* Size IOM-2000 VIP and channel no. new C/I value */ 

/* HDLC Channel */ 
#define CMD_HDLC_RESET                              I_CMD( 0x1F )   /* -	Size 	HDLC No. 	*/ 
#define CMD_HDLC_TRANSMIT                           I_CMD( 0x1D )   /* HDLC No. 	Size 	Data */ 
#define CMD_HDLC_TRANSMIT_CONTINUOUS                I_CMD( 0x1E )   /* HDLC No. 	Size 	Data */ 
#define CMD_HDLC_ACTIVATION_DEACTIVATION            I_CMD( 0x20 )   /* -	Size 	HDLC No. and activation information*/ 
#define IND_HDLC_ERROR                              I_IND( 0x34 )   /* HDLC No. 	0x01 	ODT0 L: Error Code */ 
#define IND_HDLC_TRANSMIT_READY                     I_IND( 0x38 )   /* HDLC No. 	-	-	 */ 
#define IND_HDLC_RECEIVE                            I_IND( 0x31 )   /* HDLC No. 	Size 	Data */ 
#define IND_HDLC_RECEIVE_CONTINUOUS 	            I_IND( 0x32 )   /* HDLC No. 	Size 	Data */ 

/* GHDLC Channel */ 
#define CMD_GHDLC_TRANSMIT                          I_CMD( 0x11 )   /* GHDLC No. 	Size 	Data 	*/
#define CMD_GHDLC_TRANSMIT_CONTINUOUS               I_CMD( 0x12 )   /* GHDLC No. 	Size 	Data 	*/
#define CMD_GHDLC_ADDRESS_SELECTION                 I_CMD( 0x13 )   /* Address Low 	Address High 	-*/
#define CMD_GHDLC_MODE_SELECTION                    I_CMD( 0x14 )   /* Mode 	-	-	*/
#define IND_GHDLC_RECEIVE                           I_IND( 0x21 )   /* GHDLC No. 	Size 	Data 	*/
#define IND_GHDLC_RECEIVE_CONTINUOUS                I_IND( 0x22 )   /* GHDLC No. 	Size 	Data 	*/
#define IND_GHDLC_TRANSMIT_READY                    I_IND( 0x23 )   /* GHDLC No. 	-	-	*/
#define IND_GHDLC_ERROR                             I_IND( 0x24 )   /* GHDLC No. 	-	ODT0 L: Error Code 	*/
#define IND_GHDLC_FATAL_ERROR                       I_IND( 0x25 )   /* GHDLC No. 	-	ODT0: Status Word 	*/

/* Multipoint Switching */ 
#define CMD_MULTIPOINT_SETUP                        I_CMD( 0x1B )   /* -	Size 	x: Conference No. x+1: Subscriber No.	*/
#define CMD_MULTIPOINT_SUBSCRIBER_CONNECT           I_CMD( 0x21 )   /* Sub-scriber ID 	Size 	x: Input Address x+1: Output Addre */
#define CMD_MULTIPOINT_ID_CHANGE                    I_CMD( 0x22 )   /* -	Size 	x: Subscriber No. x+1: New ID of next subscriber */
/* Multiswitch, e.g. switching of consecutive bits */ 
#define CMD_MULTI_SWITCH_CONNECT                    I_CMD( 0x19 )   /* -	Size x[Low]: Connection Identifier  x[High]: Source/Destination Type 		 x+1[Low]: Source TS 		 x+1[High] Destination TS 		 x+2[Low]: Mask Value 		 x+2[High]: Shift Value */
#define CMD_MULTI_SWITCH_DISCONNECT                 I_CMD( 0x1A )   /* -	Size 	Connection Identifier 	91 	  */

/* Multipoint Switching */ 
#define CMD_CONNECT                                 I_CMD( 0x17 )   /* -	Size 	x[Low]: Connection Identifier x[High]: Source/Destination Interface Type x+1[Low]: Source TS x+1[High]: Destination TS  */	
#define CMD_DISCONNECT                              I_CMD( 0x18 )   /* -	Size 	MDT0-7 (15): Connection Identifier 	 */
#define CMD_CONNECT_WITH_ATTENUATION                I_CMD( 0x08 )   /* -	Size 	x[Low]: Connection Identifier x[High]: Source/Destination Type x+1[Low]: Source TS x+1[High] Destination TS x+2: Attenuation */
#define CMD_DISCONNECT_WITH_ATTENUATION             I_CMD( 0x09 )   /* -	Size 	MDT0-7 (15 ): Connection Identifier */
#define CMD_LAW_SETTING_SWITCH_WITH_ATTENUATION     I_CMD( 0x0C )   /* Law Setting 	-	-	 */

/* PB Commands */ 
#define CMD_PB_TONE_GENERATION                      I_CMD( 0x07 )   /* Ch. No. 	Size 	x: Status x+1: Frequency x+2: Output TS Address x+3: Pulse Length x+4: Pause Length x+5: Attenuation */ 	
#define CMD_PB_START_TONE_DETECTION                 I_CMD( 0x24 )   /* Ch. No. 	Size 	x: Center Frequency x+1: Bandwidth x+2: Level Reduction x+3: Minimum Level for Detection x+4: Level Difference x+5: Start Time x+6: End Time x+7: Time Slot Address */
#define CMD_PB_RESET_TONE_DETECTION                 I_CMD( 0x25 )   /* Ch. No. 	-	-	 */
#define CMD_PB_DTMF_GENERATION                      I_CMD( 0x0A )   /* Ch. No. 	Size 	x: Status x+1: 1st Frequency x+2: 2nd Frequency x+3: Output TS Address x+4: 1st Attenuation x+5: 2nd Attenuation x+6: Length */
#define CMD_PB_DTMF_DETECTION                       I_CMD( 0x27 )   /* -	Size 	x: Status x+1: Time Slot Address x+2: Pass Level x+3: Twist */
#define CMD_PB_MUSIC_ON_HOLD                        I_CMD( 0x26 )   /* -	Size 	x: Status x+1: Output Time Slot Address x+2: Attenuation x+3: Music Speed */
#define IND_PB_TONE_DETECT                          I_IND( 0x80 )   /* Ch. No. 	Length 	*/
#define IND_PB_DTMF_TONE_START_DETECT               I_IND( 0x83 )   /* Ch. No. 	Symbol Code */
#define IND_PB_DTMF_TONE_END_DETECT                 I_IND( 0x84 )   /* Ch. No. 	-	  */
#define IND_PB_NO_DELIC_PB_CHIP_DETECT              I_IND( 0x0B )   /* if attempt to load PB firmware to LC chip */

/* Conference */ 
#define CMD_CONF_SETUP                              I_CMD( 0x0E )   /* -	Size 	x: Conference No. 	x+1: Subscriber No. 		  */
#define CMD_CONF_SUBSCRIBER_CONNECT                 I_CMD( 0x0F )   /* Sub. 	Size 	x: Source Time Slot Address 	No. 		x+1: Noise Level 		 x+2: Input Attenuation x+3: Destination Time Slot Address 		 x+4: Output Attenuation 		  */
#define CMD_CONF_ID_CHANGE                          I_CMD( 0x10 )   /* -	Size 	x: Subscriber No. 	x+1: New ID of next subscriber 		  */
#define CMD_CONF_SETTING                            I_CMD( 0x0D )   /* Law 	Inv 	-	 */
#define IND_CONF_OVERFLOW_INDICATION 		        I_IND( 0x85 )   /* Conf# 	-	- */ 

/* ------- END of cmds/inds -------------- */ 

/*-------------------------------------------------------------------------------------*\
 * CI values for s/T state machine
\*-------------------------------------------------------------------------------------*/
#define CI_MODE_LT_T        0
#define CI_MODE_LT_S        1
#define CI_MODE_UPN         2
#define NON_CI              3                     /* used to enable handling of other not CI indications in state machine */ 

#define CI_NO_CMD_IND       0
#define CI_CMD              ( 1 << 0 )
#define CI_IND              ( 1 << 1 )

/* 
 * internal representation of CI values 
 *   11/10        9/8       3..0   bits 
 *    S/T       cmd/ind      ci
 */ 
#define BUILD_CI( cmd, ci, mode )       ((cmd)|(((ci)&3)<< 8)|((mode)<<10))
#define EXTRACT_CI( x_ci )              ((x_ci)&0xf)
#define EXTRACT_CMD_IND_FLAG( x_ci )    (((x_ci)&(3<<8))>>8)
#define EXTRACT_ST_MODE( x_ci )         (((x_ci)&(3<<10))>>10)

#define CI_INVALID          BUILD_CI( 0, CI_NO_CMD_IND, 0 )

/* C/I for vip state machine */ 
/* LT-S */ 
#define CI_LT_S_CMD_DR      BUILD_CI(0x0,CI_CMD,CI_MODE_LT_S) /* Initiates a complete deactivation from the exchange side by transmitting INFO 0 (x)  */ 	 
#define CI_LT_S_CMD_RES     BUILD_CI(0x1,CI_CMD,CI_MODE_LT_S) /* Reset                                                                                */
#define CI_LT_S_CMD_TM1     BUILD_CI(0x2,CI_CMD,CI_MODE_LT_S) /* Transmission of pseudo-ternary pulses at 2 kHz frequency (x) 	                      */
#define CI_LT_S_CMD_TM2     BUILD_CI(0x3,CI_CMD,CI_MODE_LT_S) /* Transmission of pseudo-ternary pulses at 96 kHz frequency (x) 	                      */
#define CI_LT_S_CMD_AR      BUILD_CI(0x8,CI_CMD,CI_MODE_LT_S) /* Used to start an exchange initiated activation 	                                  */
#define CI_LT_S_CMD_DC      BUILD_CI(0xf,CI_CMD,CI_MODE_LT_S) /* Deactivation acknowledgement, quiescent 	                                          */
                    
#define CI_LT_S_IND_TIM 	BUILD_CI(0x0,CI_IND,CI_MODE_LT_S)   /* Timing 	                		  */
#define CI_LT_S_IND_RSY 	BUILD_CI(0x4,CI_IND,CI_MODE_LT_S)   /* Resynchronizing 	    	Receiver is not synchronous 	  */
#define CI_LT_S_IND_AR 	    BUILD_CI(0x8,CI_IND,CI_MODE_LT_S)   /* Activate request 	    	INFO 0 received 	  */
#define CI_LT_S_IND_CVR 	BUILD_CI(0xb,CI_IND,CI_MODE_LT_S)   /* Code violation received 	After each multi-frame the reception of at least one illegal code violati on is indicated four times */
#define CI_LT_S_IND_AI 	    BUILD_CI(0xc,CI_IND,CI_MODE_LT_S)   /* Activate indication 		Receiver synchronous, i.e., activation completed 	  */
#define CI_LT_S_IND_DI 	    BUILD_CI(0xf,CI_IND,CI_MODE_LT_S)   /* Deactivate indication 	Timer (32 ms) expired or INFO 0 received after deactivation request 	  */
                    
/* LT-T */ 
#define CI_LT_T_CMD_TIM 	BUILD_CI(0x0,CI_CMD,CI_MODE_LT_T)  /* Timing Request 	             Requests the line interface to change into power-up state 	                                                                                                                                                                              */  
#define CI_LT_T_CMD_RES 	BUILD_CI(0x1,CI_CMD,CI_MODE_LT_T)  /* Reset 	                     Reset of state machine. Transmission of Info 0. No reaction to incoming infos (x) 	                                                                                                                                                  */
#define CI_LT_T_CMD_TM1 	BUILD_CI(0x2,CI_CMD,CI_MODE_LT_T)  /* Test mode 1 	                 Transmission of single pulses on the S/T-interface. The pulses are transmitted with alternating polarity at a frequency of 2kHz. (x) 	                                                                                                  */
#define CI_LT_T_CMD_TM2 	BUILD_CI(0x3,CI_CMD,CI_MODE_LT_T)  /* Test mode 2 	                 Transmission of continuous pulses on the S/T-interface. The pulses are sent with alternating polarity at a rate of 96 kHz. TM2 is an unconditional command (x). 	                                                                      */
#define CI_LT_T_CMD_AR8 	BUILD_CI(0x8,CI_CMD,CI_MODE_LT_T)  /* Activate request, priority 8   Activation Request with priority 8 for D-channel transmission. This command is used to start a LT-T initiated activation. D-channel priority 8 is the highest priority. It should be used to request signaling information transfer. 	  */
#define CI_LT_T_CMD_AR10 	BUILD_CI(0x9,CI_CMD,CI_MODE_LT_T)  /* Activate request, priority 10  Activation request with priority 10 for D-channel transmission. This command is used to start a LT-T initiated activation. D-channel priority 10 is a lower priority. It should be used to request packet data transfer. 	              */
#define CI_LT_T_CMD_ARL 	BUILD_CI(0xa,CI_CMD,CI_MODE_LT_T)  /* Activate request loop 	     Activation of loop 3 (x) 	 */
#define CI_LT_T_CMD_DI 	    BUILD_CI(0xf,CI_CMD,CI_MODE_LT_T)  /* Deactivate indication 	     This command forces the line interface into ¿F3 power down¿ mode. 	 */

#define CI_LT_T_IND_DR 	    BUILD_CI(0x0,CI_IND,CI_MODE_LT_T)  /*  Deactivate request            Deactivation request if left from F7/F8 	                                                                     */ 
#define CI_LT_T_IND_RES 	BUILD_CI(0x1,CI_IND,CI_MODE_LT_T)  /*  Reset                         Reset acknowledge 	                                                                                         */
#define CI_LT_T_IND_TM1 	BUILD_CI(0x2,CI_IND,CI_MODE_LT_T)  /*  Test mode 1                   TM1 acknowledge 	                                                                                             */
#define CI_LT_T_IND_TM2 	BUILD_CI(0x3,CI_IND,CI_MODE_LT_T)  /*  Test mode 2                   TM2 acknowledge 	                                                                                             */
/* Achtung: == */ 
#define CI_LT_T_IND_SLIP 	BUILD_CI(0x3,CI_IND,CI_MODE_LT_T)  /*  Slip detected                 Frame wander larger than +/- 25 ¿s 	                                                                         */
#define CI_LT_T_IND_RSY 	BUILD_CI(0x4,CI_IND,CI_MODE_LT_T)  /*  Re-synchronization during level detect      Signal received, receiver not synchronous 	                                                                 */
#define CI_LT_T_IND_PU 	    BUILD_CI(0x7,CI_IND,CI_MODE_LT_T)  /*  Power up                                    Line interface is powered up 	                                                                             */
#define CI_LT_T_IND_AR 	    BUILD_CI(0x8,CI_IND,CI_MODE_LT_T)  /*  Activate request                            INFO 2 received 	                                                                                             */
#define CI_LT_T_IND_ARL 	BUILD_CI(0xa,CI_IND,CI_MODE_LT_T)  /*  Activate request loop                       Loop 3 closed 	                                                                                             */
#define CI_LT_T_IND_CVR 	BUILD_CI(0xb,CI_IND,CI_MODE_LT_T)  /*  Code violation received                     After each multiframe the reception of at least one illegal code violation is indicated four times. 	         */
#define CI_LT_T_IND_AIL 	BUILD_CI(0xe,CI_IND,CI_MODE_LT_T)  /*  Activate indication loop                    Loop 3 activated 	                                                                                         */
#define CI_LT_T_IND_AI8 	BUILD_CI(0xc,CI_IND,CI_MODE_LT_T)  /*  Activate indication with priority class 8 	INFO 4 received, D-channel priority is 8 or 9 	                                                             */
#define CI_LT_T_IND_AI10 	BUILD_CI(0xd,CI_IND,CI_MODE_LT_T)  /*  Activate indication with priority class 10 	INFO 4 received, D-channel priority is 10 or 11 	                                                         */
#define CI_LT_T_IND_DC 	    BUILD_CI(0xf,CI_IND,CI_MODE_LT_T)  /*  Deactivate confirmation 	                Line interface is powered down 	                                                                                 */

/* HDLC */ 
#define HDLC_ACTIVATE       0
#define HDLC_DEACTIVATE     1

#define HDLC_ERR_CAUSE_RX_ABORT     1
#define HDLC_ERR_CAUSE_RX_CRC       2
#define HDLC_ERR_CAUSE_RX_NON_OCTET 3
#define HDLC_ERR_CAUSE_RX_OVERFLOW  6
#define HDLC_ERR_CAUSE_TX_UNDERRUN  1

/* error codes coded in bit 0/1 of IND_ERROR */ 
#define WRONG_COMMAND_ERROR                 0x00 
#define DATA_VERIFICATION_FAILURE           0x01 
#define INCORRECT_AMOUNT_OF_DATA            0x02 
#define GET_BOOT_ERROR( IND_ERROR )         (( IND_ERROR ) & 0x3 )

/* firmware indication */ 
#define DELIC_VERSION_2_x  0x00
#define DELIC_VERSION_2_3  0x03
#define DELIC_VERSION_3_1  0x05
 
/*-------------------------------------------------------------------------------------*\
 * MP - Address space
\*-------------------------------------------------------------------------------------*/

/* #define REG_BASE_MP            0xBE000000L */
#define REG_BASE_MP            g_isdn_base 
#define MP_ADDR( offs )     ( REG_BASE_MP | ( offs ))

#define REG_OFFS_MP_MP_MDTX    0x00
#define REG_OFFS_MP_MCMD       0x40
#define REG_OFFS_MP_MBUSY      0x41
#define REG_OFFS_MP_MGEN       0x42

#define REG_OFFS_MP_ODTX       0x20
#define REG_OFFS_MP_OCMD       0x60
#define REG_OFFS_MP_OBUSY      0x61
#define REG_OFFS_MP_OGEN       0x62

#define REG_OFFS_MP_MCFG       0x48
#define REG_OFFS_MP_IVEC       0x68

/*-------------------------------------------------------------------------------------*\
 * DSP Address space
\*-------------------------------------------------------------------------------------*/
/* register */ 
#define REG_BASE_DSP        0xD000
#define DSP_ADDR( offs )     ( REG_BASE_DSP | ( offs ))

#define REG_OFFS_DCU        0x000
#define REG_OFFS_A_U_LAW    0x020
#define REG_OFFS_IOMU       0x040
#define REG_OFFS_PCMU       0x060
#define REG_OFFS_CLKS       0x080
#define REG_OFFS_TRANSIU    0x0A0
#define REG_OFFS_GHDLC      0x0C0
#define REG_OFFS_MAIL       0x100 
#define REG_OFFS_HDLCU      0x180 

/* DSP Data Address Space */ 
#define INTERNAL_XRAM                     0x0000	
#define GHDLC_DATA_BUFFER                 0x2000	
#define HDLCU_RECEIVE_OUTPUT_BUFFER       0x4000	
#define HDLCU_TRANSMIT_INPUT_BUFFER       0x4020	
#define HDLCU_COMMAND_RAM                 0x4040	
#define HDLCU_RECEIVE_INPUT_BUFFER        0x4060	
#define HDLCU_TRANSMIT_OUTPUT_BUFFER      0x4080	
#define HDLCU_STATUS_BUFFER               0x40A0	
#define TRANSIU_RECEIVE_DATA_BUFFER       0x6000	
#define TRANSIU_TRANSMIT_DATA_BUFFER      0x6080	
#define IOMU_RECEIVE_DATA_BUFFER          0x8000	
#define IOMU_TRANSMIT_DATA_BUFFER         0x8040	
#define HRAM_FOR_U_PN_SCRAMBLER           0x9000	
#define HRAM_FOR_U_PN_DESCRAMBLER         0x9020	
#define PCMU_RECEIVE_DATA_BUFFER          0xA000	
#define PCMU_TRANSMIT_DATA_BUFFER         0xA080	
#define OAK_MEMORY_MAPPED_REGISTERS       0xD000	
#define AM_LAW_ROM                        0xE000	
#define EMULATION_MAIL_BOX                0xF400	
#define OCEM_REGISTERS                    0xF7F0	
#define INTERNAL_YRAM                     0xFC00	

/*-------------------------------------------------------------------------------------*\
 * REGISTERS in DSP address space can be accessed by READ_REGISTER command only  
\*-------------------------------------------------------------------------------------*/
/* TRANSIU */ 
#define REG_TICR 		0xD0A0  /* RD/WR, 0000H IOM-2000 global configuration 161  */
#define REG_TCCR0 		0xD0A1  /* RD/WR, FFFFH Channel 7..0 configuration 162  */
#define REG_TCCR1 		0xD0A2  /* RD/WR, FFFFH Channel 15..8 configuration 162  */
#define REG_TCCR2 		0xD0A3  /* RD/WR, FFFFH Channel 23..16 configuration 162  */
#define REG_VIPCMR0 	0xD0A8  /* WR, 0000H VIP_0 command registers 164  */
#define REG_VIPCMR1 	0xD0A9  /* WR, 0000H VIP_1 command registers 164  */
#define REG_VIPCMR2 	0xD0AA  /* WR, 0000H VIP_2 command registers 164  */
#define REG_VIPSTR0 	0xD0AC /* RD, 0000H VIP_0 status register 167  */
#define REG_VIPSTR1 	0xD0AD  /* RD, 0000H VIP_1 status register 167  */
#define REG_VIPSTR2 	0xD0AE  /* RD, 0000H VIP_2 status register 167  */
#define REG_TICCMR 		0xD0B0  /* WR, (LS-word) D0B1H (MS-word) 0000H 0000H Channel initialization command 168  */
#define REG_TICSTR 		0xD0B2  /* RD, (LS-word) D0B3H (MS-word) 0000H 0000H Channel initialization status 173  */
#define REG_TUTLR 		0xD0B4  /* RD/WR, (LS-word) D0B5H (MS-word) 0000H 0000H Up test loop register 174  */
/* Scrambler Register Map */ 
#define REG_SCMOD 		0xD010  /* RD/WR, 0003H Scrambler mode 175  */
#define REG_SCSTA 		0xD011  /* RD/WR, undef. Scrambler status 176  */
/* IOMU Register Map */ 
#define REG_ICR 		0xD040  /* R/W, 0002H IOMU Control 177  */
#define REG_ISR 		0xD041  /* R, undef. IOMU Status 178  */
#define REG_ITSCR_SET 	0xD042  /* Set, Tri-State Control 179  */
#define REG_ITSCR_RST 	0xD043  /* Reset */
#define REG_ITSCR_RD 	0xD044  /* Read access  */
#define REG_IDRDYR 		0xD045  /* R, undef. IOMU DRDY 181  */
#define REG_IDPR 		0xD046  /* R/W, 00E0H IOMU Data Prefix 182  */

#define REG_SW_IOM_CHN_ACTIVE 0xFC0F    /* software register: activation of IOM-2 channels */ 
#define REG_SW_IOM_CI_WIDTH   0xFC0E

/* PCMU */ 
#define REG_PCR 		0xD060  /* RD/WR, 00H PCMU Control 183  */
#define REG_PSR 		0xD061  /* RD, undef. PCMU Status 184  */
#define REG_PTSC0 		0xD062  /* RD/WR, (read/set) D063H (read/reset) 00H PCMU Tristate control 0 185  */
#define REG_PTSC1 		0xD064  /* RD/WR, (read/set) D065H (read/reset) 00H PCMU Tristate control 1 185  */
#define REG_PTSC2 		0xD066  /* RD/WR, (read/set) D067H (read/reset) 00H PCMU Tristate control 2 185  */
#define REG_PTSC3 		0xD068  /* RD/WR, (read/set) D069H (read/reset) 00H PCMU Tristate control 3 185  */
#define REG_PTSC4 		0xD06A  /* RD/WR, (read/set) D06BH (read/reset) 00H PCMU Tristate control 4 185  */
#define REG_PTSC5 		0xD06C  /* RD/WR, (read/set) D06DH (read/reset) 00H PCMU Tristate control 5 185  */
#define REG_PTSC6 		0xD06E  /* RD/WR, (read/set) D06FH (read/reset) 00H PCMU Tristate control 6 185  */
#define REG_PTSC7 		0xD070  /* RD/WR, (read/set) D071H (read/reset) 00H PCMU Tristate control 7 185  */
#define REG_PDPR 		0xD072  /* RD/WR, E0H PCMU Data Prefix 187  */
/* u/A-law */ 
#define REG_AMCR 		0xD020  /* R/W, 00H A/u-law Unit Control 188  */
#define REG_AMIR 		0xD021  /* W, undefin A/u-law Unit Input 189  */
#define REG_AMOR 		0xD022  /* R, undefin A/u-law Output 190  */
/* HDLCU */ 
#define REG_HCR 		0xD180  /* W, 0001H HDLC Control 191  */
#define REG_HSTA 		0xD180  /* R, 0001H HDLC Status 192  */
#define REG_HCCV 		0x4040  /* R/W, undefined Channel Command Vector 193  */
#define REG_HCSV 		0x40A0  /* R, undefined Channel Status Vector 195  */
/* GHDLC Register Map */ 
#define REG_GTEST 		0xD0C0  /* W, 0001H GHDLC Test/ Normal Mode 197  */
#define REG_GCHM 		0xD0C1  /* W, 0000H GHDLC Channel Mode 198  */
#define REG_GINT 		0xD0D4  /* R, 0000H GHDLC Interrupt 199  */
#define REG_GFINT 		0xD0D3  /* R/W, 0000H GHDLC Frame Interrupt 200  */
#define REG_GRSTA0 		0xD0C2  /* R, 001FH GHDLC Receive Status cha. 0 201  */
#define REG_GRSTA1 		0xD0C3  /* R, 001FH GHDLC Receive Status cha. 1 201  */
#define REG_GRSTA2 		0xD0C4  /* R, 001FH GHDLC Receive Status cha. 2 201  */
#define REG_GRSTA3 		0xD0C5  /* R, 001FH GHDLC Receive Status cha. 3 201  */
#define REG_RXDAT 		0x2000  /* RD, -203FH 0000H Receive data and status 203  */
#define REG_GMOD0 		0xD0C6  /* W, 0140H GHDLC Mode cha. 0 204  */
#define REG_GMOD1 		0xD0C7  /* W, 0140H GHDLC Mode cha. 1 204  */
#define REG_GMOD2 		0xD0C8  /* W, 0140H GHDLC Mode cha. 2 204  */
#define REG_GMOD3 		0xD0C9  /* W, 0140H GHDLC Mode cha. 3 204  */
#define REG_GTCMD0 		0xD0CA  /* W, 0000H GHDLC TX Command cha. 0 206  */
#define REG_GTCMD1 		0xD0CC  /* W, 0000H GHDLC TX Command cha. 1 206  */
#define REG_GTCMD2 		0xD0CE  /* W, 0000H GHDLC TX Command cha. 2 206  */
#define REG_GTCMD3 		0xD0D0  /* W, 0000H GHDLC TX Command cha. 3 206  */
#define REG_GASYNC 		0xD0D2  /* R/W, 0000H ASYNC Control/ Status 207  */
#define REG_GLCLK0 		0xD08A  /* R/W, 0000H LCLK0 Control Register 208  */
#define REG_GLCLK1 		0xD08B  /* R/W, 0000H LCLK1 Control Register 209  */
#define REG_GLCLK2 		0xD08C  /* R/W, 0000H LCLK2 Control Register 210  */
#define REG_GLCLK3 		0xD08D  /* R/W, 0000H LCLK3 Control Register 211  */
#define REG_MUXCTRL 	0xD14A  /* R/W, 0000H Multiplexer Control 212  */
#define REG_ST2 		
/* DCU Register Map */ 
#define REG_IMASK 		0xD002  /* R/W, 0000H Interrupt Mask 214  */
#define REG_STEVE 		0xD003  /* R, 0000H Status Event 215  */
#define REG_STATC 		0xD004  /* R, unchan. Statistics Counter 216  */
#define REG_STATI 		0xD005  /* R, 0000H Statistics 217  */

/* Clock Generator Register Map */ 
#define REG_CPDC 		0xD080  /* R/W, 0000H PDC Control 232  */
#define REG_CPFS 		0xD081  /* R/W, 0001H PFS Control 233  */
#define REG_CLKOUT 		0xD082  /* R/W, 0008H CLKOUT Control 234  */
#define REG_CREFSEL 	0xD083  /* R/W, 0000H DCXO Reference Clock Selection 235  */
#define REG_CREFCLK 	0xD084  /* R/W, 0003H REFCLK Control 236  */
#define REG_CDCL2 		0xD085  /* R/W, 0004H DCL_2000 Control 236  */
#define REG_CDCL 		0xD086  /* R/W, 000BH DCL Control 238  */
#define REG_CFSC 		0xD087  /* R/W, 0002H FSC Control 239  */
#define REG_CL1CLK 		0xD088  /* R/W, 0000H L1_CLK Control 240  */
#define REG_CPFSSY 		0xD089  /* R/W, 0000H PFS Synchronization Mode 241  */
#define REG_CRTCNT 		0xD08E  /* R, 0000H Real-time Counter 242  */
#define REG_CSTRAP 		0xD08F  /* R/W, xxxx xxxx Strap Status Register 243  */

#define REG_IMIRSW      0xFC06  /* IOM2000 Mirroring Software Register, information of one VIP is mirrored to IOM-2 for debug purposes */ 


#define ADDR_SWITCHING_TABLE 0xFC0C  /* here the address of the switching table is stored */ 

/*-------------------------------------------------------------------------------------*\
 * bitfield register definitions
\*-------------------------------------------------------------------------------------*/
typedef union /* MP Interface Configuration Register */ 
{
    struct 
    {
        bitfield_t DMA:1;     /* DMA Mode Enabled */
        bitfield_t FB:1;      /* Fly-by Mode */
        bitfield_t PEC:1;     /* PEC Transfers Enable */
        bitfield_t IACK:1;    /* Interrupt Acknowledge Mode */
        bitfield_t IMASK:1;   /* Interrupt Mask */
        bitfield_t IRQMO:1;   /* IREQ Pin Mode */
        bitfield_t IRQLV:1;   /* IREQ Pin Level */
        bitfield_t DRQLV:1;   /* DREQR/DREQT Pins Level */
        bitfield_t MODE:1;    /* mP Interface Mode */
    };
    WORD r;
} MCFG_t;

/*-------------------------------------------------------------------------------------*\
 * HDLCU
\*-------------------------------------------------------------------------------------*/
/* HDLCU Control Register
 * HCR Register write Address: D180H
 * Reset value: 0001H
 * Note: Each time DSPCTRL is set, HPRS is also set.
 * */ 
typedef struct 
{
    bitfield_t DSPCTRL:1; /* DSP Access Control to the HDLCU, 1 = The DSP may access the HDLCU buffers */ 
    bitfield_t HPRS:6;    /* HDLCU Channel Preset */ 
    bitfield_t :7;
    bitfield_t BITOR:1;   /* order of bits inside one HDLC data byte, 0 = MSB first (default) */ 
    bitfield_t :1;
} reg_HCR_t;

/* HDLC Status Register read Address: D180H 
 * Reset value: 0001H
 */ 
typedef struct 
{
    bitfield_t DSPCTRL:1; /* DSP Access Control to the HDLCU */ 
    bitfield_t HPRS:6;    /* Channel Preset */ 
    bitfield_t CHCNT:5;   /* Channel Count, channels that have already been processed, FIXME: siehe Doku S. 209 6? */ 
    bitfield_t :1;        /* order of bits inside one HDLC data byte, 0 = MSB first (default) */ 
    bitfield_t BITOR:1;   /* order of bits inside one HDLC data byte, 0 = MSB first (default) */ 
    bitfield_t HHOLD:1;   /* Busy Indicator, 1 = HDLCU has finished processing the current frame */ 
} reg_HSTA_t;

/* Channel Command Vector */
/* HCCV Registers read/ write Address: 4040H - 405FH */
/* Each of the 32 HDLC channels has a 7-bit command vector that resides in the */
/* corresponding address of the command RAM.  */
/* Note: Accesses to these registers are possible only if register bit HCR:DSPCTRL = 1 */
typedef struct 
{
    bitfield_t IDLE:1;      /* Inter Frame Timefill IDLE Mode, 0 = ones are transmitted over idle channel, else flags */ 
    bitfield_t CRC:1;       /* CRC Enable, 0 = off */ 
    bitfield_t TXCMD:3;     /* Transmit Command */ 
    bitfield_t RECRES:1;    /* Receiver Reset, 0 = Normal operation, 1 = Reset the HDLC receiver */
    bitfield_t DBSEL:1;     /* D- or B-Channel Select, 0 = B-channel (all 8 data bits), 1 = D-channel (only on the 2 MSB data bit) */
} reg_HCCV_t;

typedef enum 
{
    TXCMD_END = 0, 
    TXCMD_START_FIRST_BIT,
    TXCMD_START_SECOND_BIT,
    TXCMD_START_FIFTH_BIT,
    TXCMD_ABORT_TRANSMISSION
} HDLC_TXCMD_e;
/* Channel Status Vector */
/* HCSV Registers read Addresses: 40A0H - 40BFH */
/* Reading a channel from the Receive Output Buffer and Writing to a channel in the Transmit Input Buffer is done according to the 
 * channel¿s status vector in the Transmit Output Buffer. 
 * */
typedef struct 
{
    bitfield_t NO:1;        /* Not Octet, 1 = The last bits of a message have not filled an octet (8 bits) */
    bitfield_t CRC:1;       /* CRC Error, 0 = No CRC error in received message */ 
    bitfield_t STOP:1;      /* Stop Indication, 1 = HDLCU has detected an end of message flag in the receive */ 
    bitfield_t ABORT:1;     /* Abort Indication, The DSP has detected an incoming abort message (7 consecutive ¿1s¿). */ 
    bitfield_t FULL:1;      /*  Receive Buffer Full Indication */ 
    bitfield_t EMPTY:1;     /*  Transmit Buffer Empty, 1 = The transmit buffer is empty */ 
    bitfield_t FLAG:1;      /*  Status Vector Flag, 0 = Ignore the status vector and do not read or write, 1 = Read the channel¿s status vector and process, Note: FLAG will go to ¿1¿ as soon as EMPTY or FULL go to ¿1¿. */ 
} reg_HCSV_t;

typedef union 
{
    struct 
    {
        reg_HCR_t   HCR;
        reg_HSTA_t  HSTA;
        reg_HCCV_t  HCCV;
        reg_HCSV_t  HCSV;
    } b;
    WORD r[4];
} regs_HDLC_t;

void delic_hdlc_chn_act_deact( int chn, WORD chn_def, int onoff );

/*-------------------------------------------------------------------------------------*\
 * STRAP Register
 *
\*-------------------------------------------------------------------------------------*/
typedef union
{
    struct 
    {
        bitfield_t INTERNAL_SOURCE_CLOCK_STRAP:1;
        bitfield_t DCXO_FAST_SYNC:1;
        bitfield_t RESET_COUNTER_BYPASS_STRAP:1;
        bitfield_t BOOT_STRAP:1;
        bitfield_t DSP_PLL_POWER_DOWN_STRAP:1;
        bitfield_t PLL_BYPASS_STRAP:1;
        bitfield_t EMULATION_BOOT_STRAP:1;
        bitfield_t TEST_MODE_STRAP:3;
        bitfield_t PCM_CLOCK_MASTER_STRAP:1;
    };
    WORD r;
} CSTRAP_t;

#define STRAP_REGISTER_MASK 0x3   /* dont compare bit 0..1 of strap register, they are not influenced by STRAP pins */ 

/*-------------------------------------------------------------------------------------*\
 * TRANSIU IOM-2000 Configuration Register
\*-------------------------------------------------------------------------------------*/
/* TRANSIU Channel Configuration Registers */ 
typedef union 
{
    struct 
    {
        bitfield_t C0M:2;
        bitfield_t C1M:2;
        bitfield_t C2M:2;
        bitfield_t C3M:2;
        bitfield_t C4M:2;
        bitfield_t C5M:2;
        bitfield_t C6M:2;
        bitfield_t C7M:2;
    };
    WORD r;
} TCCR0_t;

#define CXM_LT_S        0x00
#define CXM_LT_T        0x01
#define CXM_UPN         0x10  
#define CXM_DISABLED    0x11
#define ALL_DISABLED    ( CXM_DISABLED | CXM_DISABLED<<2 | CXM_DISABLED<<4| CXM_DISABLED<<6 | CXM_DISABLED<<8 | CXM_DISABLED<<10 | CXM_DISABLED<<12 | CXM_DISABLED<<14 )

/* VIP Command Registers */ 
typedef union 
{
    struct 
    {
        bitfield_t WR_N:1;      /* Write Command to VIP_n (S/T, UPN) */ 
        bitfield_t REFSEL:3;    /*  Reference Clock Channel Select (LT-T) */ 
        bitfield_t EXREF:1;     /* External Reference Clock Selection (LT-T) */ 
        bitfield_t DELCH:3;     /* Delay Measurement Channel Selection (UPN) */ 
        bitfield_t DELRE:1;     /* Delay Counter Resolution (UPN) */ 
        bitfield_t SH_FSC:1;    /*  Short FSC Pulse */ 
        bitfield_t PLLPPS:1;    /* PLL Positive Pulse Sensing */ 
        bitfield_t RD_U:1;      /* Read Request to VIP Status Register S_n (S/T, UPN) */ 
    };
    WORD r;
} VIPCMR_t;
/* VIP Status Registers */ 
typedef union 
{
    struct 
    {
        bitfield_t DELAY:8; /* Line Delay Value (UPN) */ 
        bitfield_t :1;
        bitfield_t VIPVNR:2; /* VIP Version Number */ 
    };
    WORD r;
} VIPSTR_t;
/* TRANSIU IOM-2000 Configuration Register */ 
typedef union 
{
    struct 
    {
        bitfield_t DR:2;    /* IOM-2000 Data Rate and Channel Number */ 
        bitfield_t DXEN:1;  /* DX Line Enable */ 
        bitfield_t CMDEN:1; /* CMD Line Enable */ 
        bitfield_t _4KFSC:1; /* 4 kHz FSC (read only) */ 
    };
    WORD r;
} TICR_t;

#define DR_3_072  0
#define DR_6_144  1
#define DR_12_288 2

/* TRANSIU Initialization Channel Command Register */ 
typedef union 
{
    struct 
    {
        bitfield_t WR:1;      /* Write Command (S/T, UPN)     */
        bitfield_t RD:1;      /* Read Request to VIP Command Bits (S/T, UPN) */
        bitfield_t MOSEL:2;   /* Interface Mode Selection (S/T, UPN)*/ 
        bitfield_t MODE:3;    /* Mode Configuration (S/T, UPN) */
        bitfield_t MF_EN:1;   /* Multiframe Enable (S/T) */ 
        bitfield_t OWIN:3;    /* Oversampling Window Size (S/T, UPN) */ 
        bitfield_t BBC:2;     /* Balancing Bit Control (UPN) */ 
        bitfield_t AAC:2;     /* Adaptive Amplifier Control (S/T, UPN)  */ 
        bitfield_t PLLINT:1;  /* Receive PLL Integrator (UPN) */ 
        bitfield_t TX_EN:1;   /* Transmitter Enable (S/T, UPN) */ 
        bitfield_t LOOP:1;    /* Loop-back Mode in VIP Enable (S/T, UPN) */ 
        bitfield_t PDOWN:1;   /* Power Down Mode (S/T, UPN) */ 
        bitfield_t FIL1:1;    
        bitfield_t :1;
        bitfield_t DHEN:1;    /* D-channel Handling Enable (LT-T) */ 
        bitfield_t PD:1;      /*  Phase Deviation Selection (LT-T) */ 
        bitfield_t PLLS:1;    /* Receive PLL Adjustment (S/T, UPN) */ 
        bitfield_t EXLP:1;    /*  External Loop (S/T, UPN) */ 
        bitfield_t FIL:1;     /*  Filter Enable (UPN only) */ 
        bitfield_t CHADR:3;   /*  Channel_m Address for Commands */ 
        bitfield_t VIPADR:2;  /*  VIP_n Address for Commands */ 
        bitfield_t :1;
    };
    WORD r[2];
} TICCMR_t;

extern const TICCMR_t g_ticcmr_default;

#define MOSEL_S_T_MODE  0
#define MOSEL_UPN_MODE  1  
#define MODE_LT_T       1  /* Note: IOM-2000 cha. 0 and 1 are restricted to LT-S and UPN.  */ 
#define MODE_LT_S_PP    3  /* (point-to-point or extended passive bus configuration) */ 
#define MODE_LT_S_SP    7  /* (short passive bus mode) */ 
#define BBC_ADAPTIVE                   0
#define BBC_DISABLED_NO_BIT_ADDED      2
#define BBC_DISABLED_BIT_ADDED         3
#define AAC_ENABLED                    0
#define AAC_DISABLED_OFF               2
#define AAC_DISABLED_ON                3

/*=====================================================================================*\
 * configuration parameters 
\*=====================================================================================*/

#if ( CONFIG_DELIC == PB )
#define HDLC_N_CHNS 32
#else
#define HDLC_N_CHNS 24
#endif

#define CFG_N_VIPS     1                /* number of vips */ 
#define VIP_N_CHNS     8                /* number of channels per vip */ 

#define CFG_N_IOM      0
#define CFG_VIP_ADDR   0                /* address of vip on IOM-2000 */ 

#define CFG_REFCLK_VIP 0                /* vip/channel delivers ref. clock to DELIC */ 
#define CFG_REFCLK_CHN 4

#define N_VCHNS (CFG_N_VIPS*(VIP_N_CHNS))

/*-------------------------------------------------------------------------------------*\
 * processor interface  
\*-------------------------------------------------------------------------------------*/
#define SETUP_MCFG 0x0010 
#define MCFG_IMASK 0x10
/*-------------------------------------------------------------------------------------*\
 * IOM 2000, TRANSIU  
\*-------------------------------------------------------------------------------------*/
#define SETUP_TICR    0x0c       /* ..x.1100 , CMD Line Enabled, DX line to VIP enabled, 3.072 Mbit/s */ 
/* TRANSIU Channel Configuration Registers, for VIP only channel 1,3,5,7 can work in S/T mode */ 
#define SETUPT_CCR_0  (( ALL_DISABLED & ~(0x3<<2)) | CXM_LT_S<<2 )
#define SETUPT_CCR_1  ALL_DISABLED 
#define SETUPT_CCR_2  ALL_DISABLED 

/*-------------------------------------------------------------------------------------*\
 * HDLC
\*-------------------------------------------------------------------------------------*/
#define HDLC_N_CHANS        N_VCHNS  /* number of used HDLC-chans */ 
#define HDLC_BITOR          0

#define HDLC_DBSEL          1  /* D-channel */ 

#define TXCMD_END           0  
#define TXCMD_START_BIT_1   1 /* Start transmission at the first bit of the D-channel 	  */
#define TXCMD_START_BIT_2   2 /* Start transmission at the second bit of the D-channel 	  */
#define TXCMD_START_FLAG    3 /* Start transmitting a flag (beginning with the fifth bit of the flag, since ¿0111¿ is automatically inserted) 	  */
#define TXCMD_ABORT         4

/* software register array */ 
#define SRA_BASE            0xFC10
#define N_SRA_ENTRY         13
#define SRA_RX_ADDR_OFFS    1
#define SRA_TX_ADDR_OFFS    3
#define SRA_SRC_ADDR( chan ) (( SRA_BASE + N_SRA_ENTRY * chan ) + SRA_RX_ADDR_OFFS )
#define SRA_DST_ADDR( chan ) (( SRA_BASE + N_SRA_ENTRY * chan ) + SRA_TX_ADDR_OFFS )
/* Channel Definition Software Register */ 
#define CHDEF_ADDR_START    ( SRA_BASE + HDLC_N_CHANS * N_SRA_ENTRY )
#define CHDEF_ADDR( chan )  ( CHDEF_ADDR_START + chan )

#define NO_ADDR_RECOG       0
#define ADDR_RECOG          1

#define NON_AUTO_MODE       1    /* HDLC Mode Select */ 
#define TRANSP_MODE         2    /* no address recognition */ 
#define EXT_TRANSP_MODE     3

#define PEER_IOM_2          0
#define PEER_IOM_2000       1

#define CHN_NOT_ACTIVE      0
#define CHN_ACTIVE          1

#define CHDEF_DEF_GEN       ( WORD )( NO_ADDR_RECOG << 13 | TRANSP_MODE << 10 | PEER_IOM_2000 << 5 | CHN_NOT_ACTIVE << 4 )
                              /*                  collis.  IOM-2000  active */ 
#define CHDEF_DEF_LT_S      ( TRANSP_MODE << 10 | 0 << 6 | 1 << 5 | 1 << 4 )
#define CHDEF_DEF_LT_T      ( TRANSP_MODE << 10 | 1 << 6 | 1 << 5 | 1 << 4 )

/* Address Recognition Software Register (CHADR) */ 
#define CHADR_ADDR_START    ( CHDEF_ADDR_START + HDLC_N_CHANS )
#define CHADR_ADDR          ( CHADR_ADDR_START + chan )
/* receive/transmit time slot address, written to SRA_RX_ADDR/SRA_TX_ADDR  */ 

#define REG_SW_IOM2000_N_CHANS          0xFC01
#define IOM2000_N_CHANS_SETUP           8       /* number of IOM-2000 channels used */ 

#define SETUP_HCR           (( HDLC_BITOR << 14 ) | ( HDLC_N_CHANS << 1 ) | ( 1 << 0 )) /* HDLCU control register */ 
                             /* D-channel,          normal op.,   End transmission,   CRC         ones between frames  */ 
#define SETUP_HCCV          (( HDLC_DBSEL << 6 ) | ( 0 << 5 ) | ( TXCMD_END << 2 ) | ( 1 << 1 ) | ( 0 << 0 ))

/*-------------------------------------------------------------------------------------*\
 * PCM
\*-------------------------------------------------------------------------------------*/
#define PDC_2048            0       /* PCM data clock settings in REG_CPDC */ 
#define PDC_4096            1
#define PDC_8192            2
#define PDC_16384           3

typedef enum     /* modes of operation of the four possible ports */ 
{
    PCM_MODE_4_32 = 1,  /* 4 * 32 timeslots */ 
    PCM_MODE_2_64,
    PCM_MODE_1_128,
}  pcm_mode_e;

#define PCM_MODE PCM_MODE_4_32 
#define CFG_USED_PCM_PORT  0       /* the PCM port the OHIO is connected to */ 
#define CFG_PCM_PORT_TEL_TONES 0

#if ( PCM_MODE == PCM_MODE_4_32 )
#define PDC_USED PDC_2048   /* must be set in SETUP_CPD and SETUP_PCR !*/ 
#elif ( PCM_MODE == PCM_MODE_2_64 ) 
#define PDC_USED PDC_4096   /* must be set in SETUP_CPD and SETUP_PCR !*/ 
#elif ( PCM_MODE == PCM_MODE_1_128 ) 
#define PDC_USED PDC_8192   /* must be set in SETUP_CPD and SETUP_PCR !*/ 
#endif

#define PCM_ACTIVE      1
#define SETUP_PCR 		(( PCM_ACTIVE << 3 ) | ( 0 << 2 ) | PDC_USED )       /* PCMU control register, enabled, single clock, 2048 kBit/s */ 

/*-------------------------------------------------------------------------------------*\
 * clock system 
\*-------------------------------------------------------------------------------------*/
#define CLKOUT_2048         0
#define CLKOUT_4096         1
#define CLKOUT_8192         2
#define CLKOUT_1536         3
#define CLKOUT_16384        4

#define REFSEL_DXCLK_192 0
#define REFSEL_XCLK_256  1	 
#define REFSEL_XCLK_1 	 2
#define REFSEL_REFCLK_1  3
#define REFSEL_REFCLK_64 4
#define REFSEL_PFS       5

#define CDCL2_3072  0 	 
#define CDCL2_6144  1
#define CDCL2_12288 2

#define CDCL_384 	0 
#define CDCL_768 	1
#define CDCL_1536 	2
#define CDCL_2048   3 
#define CDCL_4096 	4 

#define CL1CLK_768  0	 
#define CL1CLK_1536 1	 

#define GPIO_DELIC_RESET   17
#define GPIO_DELIC_IREQ    19
#define GPIO_DELIC_TEST     6


/* settings for all registers */ 
#define SETUP_CPFS        1                                 /* PCM frame sync: 8 kHz */ 
#define SETUP_CPDC        PDC_USED 
#define SETUP_CLKOUT      (( 0 << 3 ) | CLKOUT_16384 )      /* don't care, can be used for testing function of PLL */ 
#define SETUP_CREFSEL     (( 1 << 3 ) | REFSEL_DXCLK_192 )     /* enabled for 1.536 MHz from VIP */
#define SETUP_CREFCLK     (( 1 << 3 ) | 0x4 )               /* FIXME: enable? refclk is output, div by 1 */
/* #define SETUP_CREFSEL     (( 1 << 3 ) | REFSEL_XCLK_1 )     [+ enabled for 1.536 MHz from VIP +] */
/* #define SETUP_CREFCLK     (( 1 << 3 ) | 0x4 )               [+ disabled not connected, div by 1 +] */
#define SETUP_CDCL2       (( 1 << 2 ) | CDCL2_3072 )        /* IOM 2000 DCL: enabledm one VIP -> 3072 kHz */
#define SETUP_CDCL        (( 0 << 3 ) | CDCL_2048 )         /* FIXME: required for IOM 2000 mirroring? IOM-2 DCL */
#define SETUP_CFSC        (( 0 << 3 ) | ( 0 << 2 ) | ( 1 << 1 ) | 0 )   /* FSC enabled, short, no delay */
#define SETUP_CL1CLK      (( 0 << 1 ) | CL1CLK_1536 )       /* L1_CLK selection, disabled, 15.36 MHz */ 
#define SETUP_CPFSSY      XXX                               /* PFSSYNC has to written once during initialization (value don¿t care) to bring the rising edge of FSC close to PFS. */ 

/*-------------------------------------------------------------------------------------*\
 * IOM-2
\*-------------------------------------------------------------------------------------*/
/* FIXME: #define SETUP_ICR         0x02       [+ 2.048 MBit, Single clock, PushPull, IDLE +]  */
#define SETUP_ICR         0x05       /* 1.536 MHz on DCL */ 
#define SETUP_ITSCR 	 	 0       /* IOMU tristate control register, all in tristate */ 

/*-------------------------------------------------------------------------------------*\
 * GHDLC
\*-------------------------------------------------------------------------------------*/
#define SETUP_MUXCTRL   0       /* disable all GHDLC pins */ 


/*-------------------------------------------------------------------------------------*\
 * NON hardware specific but general definitions used by all units 
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
    NO_UNIT         = 0,
    UNIT_IOM_2      = ( 1 << 0 ),
    UNIT_IOM_2000   = ( 1 << 1 ),
    UNIT_PCM        = ( 1 << 2 )
} unit_t;

/*-------------------------------------------------------------------------------------*\
 * def. of blk channels ( mode, addr, ...
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
    TYPE_D,         /* do not change: index */ 
    TYPE_B1,
    TYPE_B2,
    N_TYPES
} chn_type_t;

typedef enum   /* internally used as mode description of vip channel */ 
{
    CTRLR_MODE_UNUSED = 0,
    CTRLR_MODE_UPN       = ( 1 << 0 ),
    CTRLR_MODE_LT_T      = ( 1 << 1 ),  /* TE */ 
    CTRLR_MODE_LT_S_PP   = ( 1 << 2 ),  /* NT */ 
    CTRLR_MODE_LT_S_SP   = ( 1 << 3 ),  /* NT short passive */ 
    CTRLR_MODE_PCM       = ( 1 << 4 )
} ctrlr_mode_t;

#define CTRLR_MODE_LT_S_MASK ( CTRLR_MODE_LT_S_PP | CTRLR_MODE_LT_S_SP )
#define CTRLR_MODE_S0 ( CTRLR_MODE_LT_S_PP | CTRLR_MODE_LT_S_SP | CTRLR_MODE_LT_T )

/* channel mode as coded in register TCCR */ 
typedef enum 
{
    TCCR_MODE_LT_S = 0,
    TCCR_MODE_LT_T,
    TCCR_MODE_UPN,
    TCCR_MODE_DISABLED,
} tccr_mode_t;

/*-------------------------------------------------------------------------------------*\
 * software events for IOM-2000 state machine
\*-------------------------------------------------------------------------------------*/
typedef enum 
{ /* mapping of non ci ind/cmds (delic cmds/ind) to state machine */ 
    E_SEND_VCHN_CONFIG    =  BUILD_CI(0x1,CI_CMD,NON_CI ),       /* send channel configuration command generated programmaticly */
    E_FINISH_VCHN_CONFIG  =  BUILD_CI(0x2,CI_IND,NON_CI ),       /* IND_FINISH_VIP_CHANNEL_CONFIGURATION received */
    E_DEACT_REQ           =  BUILD_CI(0x3,CI_CMD,NON_CI ),       /* change state of layer 1 to DEACTIVATED/POWER down */
    E_ACT_REQ             =  BUILD_CI(0x4,CI_CMD,NON_CI ),       /* change state of layer 1 to ACTIVATED */ 
    E_RESET               =  BUILD_CI(0x5,CI_CMD,NON_CI ),       /*  */ 
    E_TM_1                =  BUILD_CI(0x6,CI_CMD,NON_CI ),       /*  */ 
    E_TM_2                =  BUILD_CI(0x7,CI_CMD,NON_CI ),       /*  */ 

    E_VIP_EXT_LOOP        =  BUILD_CI(0x10,CI_CMD,NON_CI ),      /* data to be send is returned via ext. loop to delic */ 

    E_SEND_DST_CMD        =  BUILD_CI(0xfe,CI_CMD,NON_CI ),
    E_NONE                =  BUILD_CI(0xff,CI_CMD,NON_CI ),
} vchn_sw_evts_t;


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern delic_ctrl_t g_delic_ctrl;
extern unsigned int g_isdn_base; 
extern unsigned int g_irq; 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

void delic_hw_init( void );
int delic_init( void );
void delic_exit( void );
mailbox_t *delic_mbox_read( unsigned int timeout );
int delic_ind_hdlr( mailbox_t *p_mailb );

BYTE delic_get_iom2000_ts( int dir/*_RX_|_TX_*/, int port /*VIPNO|IOMNO*/, int chan, int type /* B1|B2|D */ );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_register_ticcmr( mailbox_t *p_mailb );

/*-------------------------------------------------------------------------------------*\
 * handling of connection ids for switching commands
\*-------------------------------------------------------------------------------------*/
#define MAX_ROUTING_SLOTS               maxRoutingSlots  /* FIXME */
#define N_CONN_ID  Max_Channel_To_Switch
#define CONN_ID_INVALID -1

#define CHAN_RESERVED ( NO_CHAN - 1 )

int conn_id_alloc( void *p_data );
int conn_id_free( int conn_id );

#if defined( _USE_3PTY_ )

#if defined( _USE_DYN_CONF_  )
#   if !defined( _USE_CONF_ )
#       error invalid configuration
#   endif 
#endif 

/* multipoint */ 
#define N_MP_SWITCHES   42
#define N_MP_SUBSCR     24

#define MP_OFF_IDX      0xffff
#define DUMMY_ADDR      (( WORD ) 0xE1FF )                 /* input: does not contribute to other outputs, output: is not changed by other inputs */ 
#define IDX_INVALID     (( int ) -1 )

#if defined ( _USE_CONF_ )

/* conferencing module */ 
#define N_MAX_SUBSCR_PER_CONF 3   

#if defined( _USE_DYN_CONF_  )
#define N_CONF          4
#define N_CONF_SUBSCR   N_CONF * N_MAX_SUBSCR_PER_CONF 
#if defined( NUMBER_OF_CONFERENCES )
#   if ( N_CONF > NUMBER_OF_CONFERENCES )
#       error invalid configuration 
#   endif
#endif /* defined( NUMBER_OF_CONFERENCES ) */ 
#if defined( MAX_SUBSCRIBER )
#   if ( N_CONF_SUBSCR > MAX_SUBSCRIBER )
#       error invalid configuration 
#   endif
#endif /* defined( MAX_SUBSCRIBER ) */ 
#else  /* defined( _USE_DYN_CONF_  ) */ 
#define CHAN_TO_SUBSCR_IDX( chan ) mp_chan_to_subscr_idx( chan )
#define SLOT_TO_CONF_IDX( slot ) (( unsigned int )( slot ))
#define N_CONF          8
#define N_CONF_SUBSCR   N_SUBSCR 
#endif /* defined( _USE_DYN_CONF_  ) */ 

/*-------------------------------------------------------------------------------------*\
 * multipoint switching and conferncing
\*-------------------------------------------------------------------------------------*/
typedef struct 
{
    unsigned short in_addr;
    unsigned short noise_level;
    unsigned short in_att;
    unsigned short out_addr;
    unsigned short out_att;
}  conf_subscr_params_t;

typedef struct 
{
    unsigned short changed_idx;
    unsigned short linked_to;
}  conf_id_change_t;


typedef struct _subscr_table
{
    int chan;                /* NO_CHAN : entry not used  */ 
    int next_st_idx;   
} subscr_table_t;

typedef struct _conf_table
{
    int first_st_idx;       /* first index in ST */ 
} conf_table_t;

extern subscr_table_t g_st_mirror[N_CONF_SUBSCR];
extern conf_table_t g_ct_mirror[N_CONF];

void delic_conf_handle_overflow( int conf_idx );
BOOL delic_conf_init( void );
int delic_conf_activate( int n, BCHAN *p_bchans );
void delic_conf_release( int ct_idx );

#endif /* defined ( _USE_CONF_ ) */ 

BOOL delic_conf_init( void );
BOOL delic_conf_switch( int slot, unsigned int n, int *ptys, int onoff );

#endif /* defined( _USE_3PTY_ ) */ 

/*-------------------------------------------------------------------------------------*\
 * multiswiching, switching bits from a timeslot
\*-------------------------------------------------------------------------------------*/
#if defined(_USE_ISDN_PASS_THROUGH_)
#define N_MULTI_SWITCH_CONNS 16   /* 8 D-channel bidirectional */ 
#if ( MaxMultiCh < N_MULTI_SWITCH_CONNS )
#error invalid DELIC configuration
#endif

typedef int ( *conn_id_release_func_t )( int conn_id );

int multi_switch_conn_id_alloc( conn_id_release_func_t conn_id_release_func );
int multi_switch_conn_id_free( int conn_id );
int delic_cmd_multi_switch_conn( int src_unit, int src_ts, int dst_unit, int dst_ts, int src_shift, int src_mask );
int delic_cmd_multi_switch_disconn( int conn_id );
#else
#if ( MaxMultiCh != 0 )  /* waste of resources */ 
#warning wasting DELIC resources ..
#endif
#endif

/*-------------------------------------------------------------------------------------*\
 * DTMF/TONE generation/detection handling
\*-------------------------------------------------------------------------------------*/

/* check consistency of configuration, see delicvar.cfg.h */ 

#define N_DTMF_GENERATION_CHNS 0
#if ( DTMFAmount < N_DTMF_GENERATION_CHNS )
#error invalid DELIC configuration
#endif

#define N_DTMF_DETECTION_CHNS  0
#if ( DTMFRecAmount < N_DTMF_DETECTION_CHNS )
#error invalid DELIC configuration
#endif

#define N_TONE_GENERATION_CHNS 0
#if ( MAX_NUMBER_OF_TONEGEN < N_TONE_GENERATION_CHNS )
#error invalid DELIC configuration
#endif

#define N_TONE_DETECTION_CHNS  1
#if ( ToneDetAmount < N_TONE_DETECTION_CHNS )
#error invalid DELIC configuration
#endif

/* 
 * telefone tones (425/400/425+400 Hz) are expected on PCM-slots n..m, from there they may be switched to other PCM/IOM-2000 slots
 * generation may be done in OHIO DSP or in DELIC (one PCM port is to be looped externally)
 */ 

/* #define _GENERATE_TELEFONE_TONES_      [+ generate telefone tones in DELIC, otherwise in OHIO +]  */
#if defined( _VERIFY_TELEFONE_TONES_ )          /* verify the function of the loop of pcm channels used as tone gen. */ 
#define VERIFY_TELEFONE_TONES_CHN          0
#define VERIFY_TELEFONE_TONES_TIMEOUT_MS 3000
#endif

/* DTMF-gen. and tone generator: register value =  8,192 * F [0x0000..0x7FFF]*/ 
#define FRQ_0_HZ     0
#define FRQ_400_HZ   0xccc
#define FRQ_450_HZ   0xe76
#define FRQ_697_HZ   0x164D
/* #define FRQ_425_HZ   0xd99 */
#define FRQ_425_HZ   FRQ_697_HZ
#define FRQ_1209_HZ  0x26B0
#define FRQ_725_HZ   5993
#define FRQ_700_HZ   5734
#define ATT_0_dB     0x4000
#define ATT_3_dB     0x2013
#define ATT_5_dB     0x143d

#if ( N_TONE_GENERATION_CHNS > 0 ) 
/*-------------------------------------------------------------------------------------*\
 * tone generation: 
\*-------------------------------------------------------------------------------------*/
typedef struct 
{
    union 
    {
        struct 
        {
            unsigned short act_tone:1;
            unsigned short act_att:1;
            unsigned short restart_mode:1;
        } bits;
        unsigned short word;
    } activation;
    unsigned short freq;
    unsigned short out_addr;
    unsigned short pulse_length;  /* resolution: 0.5 ms */ 
    unsigned short pause;         /* resolution: 0.5 ms */ 
    unsigned short att;           /* 16384 * 10 exp { -att(dB) / 10 }*/ 
} delic_tone_params_t;

typedef enum 
{
    IDX_425 = 0,    /* don't change */ 
    IDX_400,
    N_TONE_CHNS
} idx_tone_chns_t;

#if ( N_TONE_GENERATION_CHNS < N_TONE_CHNS )
#error invalid DELIC configuration
#endif

#endif

#if ( N_TONE_DETECTION_CHNS > 0 )
typedef struct 
{
    unsigned short cf;            /* center freq.: CF = 32768*cos(2*pi*cf[Hz]/8000) */ 
    unsigned short bw;            /* bandwidth: 65536*a/(1+a); a = tan(pi*bw[Hz]/8000) */ 
    unsigned short lim;           /* noise reduction (limit of noise) */ 
    unsigned short level;         /* Detection level (inband level), LEV = 32768*10**((lim[dB]-lev[dB])/20) */ 
    unsigned short delta;         /* 16384 * 10 exp { -att(dB) / 10 }*/ 
    unsigned char  rtim;          /* tone recognition time in 8 ms */ 
    unsigned char  rbrk;          /* tone recognition break time in ms */ 
    unsigned char  etim;          /* tone end time in 8 ms, time for no tone to considered to be ended */ 
    unsigned char  ebrk;          /* tone end break time in ms, time of tone which is max. ignored */ 
    unsigned short  in_addr;       /* Input time slot address */ 
} delic_tone_detect_params_t;

typedef struct 
{
    int chn;                                /* the used tone detection channel */ 
    int is_running;
    delic_tone_detect_params_t params;      /* tone detection params as sent by delic cmd */ 
    unsigned long timeout_ms;               /* time to wait for tone, 0 == forever */ 
    struct timer_list timer_timeout;
    void ( *tone_detect_hdlr)( int detect_chn, int found );
} tone_detect_ctrl_t;

BOOL delic_cmd_tone_detect_start( unsigned short chn, delic_tone_detect_params_t *p_params );
BOOL delic_cmd_tone_detect_reset( unsigned short chn );
void tone_detect_start( int chn, delic_tone_detect_params_t *p_params, unsigned long timeout_ms, void ( *hdlr )( int chn, int found ));
void tone_detect_stop( int chn );
void tone_detect_exit( void );
#endif 

#if defined( _USE_IMPUSLE_GEN_ )
#define N_IMPULSE_GEN 1
typedef enum
{
    IMPULSE_GEN_STATE_OFF = 0,
    IMPULSE_GEN_STATE_TONE,
    IMPULSE_GEN_STATE_BREAK,
} impulse_gen_state_t;

typedef struct 
{
    int idx;                          /* index */ 
    int chan;                         /* the dest. blk channel */ 
    int tone_id;                /* the tone to be used */ 
    int repeat;                       /* number of impulses to send, -1 forever */ 
    unsigned long on_ms;
    unsigned long off_ms;
    int state;                        /* which gen. phase */ 
    struct timer_list timer;
} impulse_gen_t;

impulse_gen_t *impulse_gen_start( int chan, int tone_id, unsigned long on_ms, unsigned long off_ms, int repeat );
void impulse_gen_stop( impulse_gen_t *p_impulse_gen );

#endif

typedef enum 
{
    TEL_TONE_425,   
    TEL_TONE_400,   
    TEL_TONE_950,
    TEL_TONE_SPECIAL,
    /* DTMF_CHN_SILENCE, */

    N_TELEFONE_TONES,
    TEL_TONE_INVALID,
} tone_id_t;

#define TONE_GEN_NO -1

#if ( N_DTMFS_GENERATION_CHNS > 0 )

#if ( N_TELEFONE_TONES > N_DTMFS_GENERATION_CHNS )
#error invalid DELIC configuration
#endif

#define DTMF_LEN_CONTINOUS 0x00

typedef struct 
{
    unsigned char value[2];
    char symbol;
    unsigned short freqs[2];
} dtmf_symbol_t;

typedef struct 
{
    tone_id_t id;                /* unique id  */ 
    union 
    {
        struct 
        {
            unsigned short act:1;
            unsigned short att:1;
        } ;
        unsigned short word;
    } activation;
    unsigned short freq0;
    unsigned short freq1;
    unsigned short out_addr;       /* Output time slot address */
    unsigned short att0;           /* 16384 * 10 exp { -att(dB) / 10 }*/ 
    unsigned short att1;           /* 16384 * 10 exp { -att(dB) / 10 }*/ 
    unsigned short len;            /* resolution: 0.5 ms */ 
} delic_dtmf_params_t;

#endif

#if defined(_USE_DTMF_DETECTION_)

#define N_DTMF_DETECT_CHNS 4      /* from HW */ 
#define NO_SYMBOL (( char ) 0 )

typedef struct 
{
    tone_id_t id;                /* unique id  */ 
    union 
    {
        struct 
        {
            unsigned short act:1;
            unsigned short tbl:1;   /* DTMF Code Table Selection */ 
        } ;
        unsigned short word;
    } activation;
    unsigned short in_addr;        /* input time slot address */
    unsigned short pass_level;     /* detection level in dB 0..-93 dB, -45 dB = 0xffd3 */
    unsigned short twist;          /* Twist (i.e. attenuation difference between row and column frequency)*/ 
                                   /* TWST = 32768*10**((-|twist[dB]|-0.5)/10) */
                                   /* Example:twist = 8 dB => TWST = 0x1214 */
    unsigned short tcmin;          /* minimum burst duration time in ms */ 
    unsigned short tbmax;          /* Maximum Interruption Time in ms */ 
    unsigned short tpmin;          /* Minimum Pause Duration Time in ms */ 
} delic_dtmf_detect_params_t;

typedef struct 
{
    delic_dtmf_detect_params_t params;
    unsigned short detected_symbol;      /* the currently pending detection */ 
} dtmf_detect_chn_t;

void dtmf_detect_init( void );
int dtmf_ind_hdlr( mailbox_t *p_mailb );

#endif /* defined( _USE_DTMF_DETECTION_ ) */ 

#if defined( _VERIFY_TELEFONE_TONES_ )                      /* verify the function of the loop of pcm channels used as tone gen.  */ 
#define DTMF_DETECT_CHN (( unsigned short ) 0 )
#define USED_VERIFY_SYMBOL '#'
typedef enum 
{
    VERIFY_PCM_LOOP_CAUSE_SUCCESS = 0, 
    VERIFY_PCM_LOOP_CAUSE_TIMEOUT,
} verify_pcm_loop_cause_t;
#endif /* defined( _VERIFY_TELEFONE_TONES_ ) */ 


#if !defined( CFG_PCM_PORT_TEL_TONES )
#error invalid configuration
#endif

#if defined( _USE_DTMF_DETECTION_ )
int dtmf_verify_pcm_loop( void );
#endif

typedef struct 
{
    tone_id_t tone_id;  /* the id (tone) is assigned to this generator */ 
    int pcm_slot;       
    /* int dtmf_gen;       [+ the generator number is statically assigned to this slot +]  */
} pcm_tel_tone_t;

#define PCM_SLOT_TONE_OFFSET 24              /* the pcm slot the looped tone channels start  */ 

#define PCM_SLOT_TONE_GEN_425       (( CFG_PCM_PORT_TEL_TONES ) * 32 + PCM_SLOT_TONE_OFFSET + 0 )
#define PCM_SLOT_TONE_GEN_400       (( CFG_PCM_PORT_TEL_TONES ) * 32 + PCM_SLOT_TONE_OFFSET + 1 )
#define PCM_SLOT_TONE_GEN_950       (( CFG_PCM_PORT_TEL_TONES ) * 32 + PCM_SLOT_TONE_OFFSET + 2 )
#define PCM_SLOT_TONE_GEN_SPECIAL   (( CFG_PCM_PORT_TEL_TONES ) * 32 + PCM_SLOT_TONE_OFFSET + 3 )
/* #define PCM_SLOT_TONE_GEN_SILENCE   (( CFG_PCM_PORT_TEL_TONES ) * 32 + PCM_SLOT_TONE_OFFSET + 3 ) */

extern struct timer_list timer_vchn_config;   /* timeout to response to vip channel config. cmd */ 

typedef enum 
{
    VIP_TYPE_PENDING = -2,
    VIP_TYPE_INVALID = -1,
    VIP_TYPE_VIP_8 = 1,
    VIP_TYPE_VIP
} vip_type_e;

#if defined( _USE_DELIC_MOH_ )
typedef enum 
{
    MOH_SPEED_MAX = 72, 
    MOH_SPEED_MODERATO = 150,
    MOH_SPEED_MIN = 312   
} moh_speed_t; 
BOOL delic_cmd_moh( int onoff, unsigned short out_addr, unsigned short att, unsigned short speed );
#endif

#if defined(_USE_PROC_FS_)

#define PROC_MAGIC 4536U
/* errors caused with ind_... */ 
typedef struct 
{
    unsigned long command_error;
    unsigned long queue_overflow;
    unsigned long hdlc_error;
    unsigned long conf_overflow;
} delic_ind_errors_t;

#define FW_VERSION_LEN 0x20

#if defined(PROCFS_PRINT_CONN_STAT)
typedef struct 
{
    unsigned long n_conn;
    unsigned long n_open_conn;
    unsigned long n_max_simult_conn;           /* max. number of simultaneous connections */ 
    unsigned long n_3pty_conn;
    unsigned long n_open_3pty_conn;
    unsigned long n_max_simult_3pty_conn;
} conn_stat_t;
#endif

typedef struct 
{
    unsigned long last_reset_jiffies;
    char fw_version[FW_VERSION_LEN];
    unsigned short stati;
    delic_ind_errors_t ind_errors;
#if defined(PROCFS_PRINT_CONN_STAT)
    conn_stat_t conn;
#endif
} delic_proc_info_t; 

extern delic_proc_info_t g_delic_proc_info;
int delic_proc_init( void );
void delic_proc_exit( void );

#if defined(USE_SUPPORT_DATA)
void support_phone_hw_print( void );
#endif

#endif /* defined(_USE_PROC_FS_) */ 

extern vip_type_e g_vip_type;

#if defined(_USE_IOM_2000_MIRROR_)
void delic_enable_switch_iom2k_mirror( int onoff );
#endif

void delic_disable_irq( void );

const pcm_tel_tone_t *get_tel_tone( int tone_id );
void tone_init( void );
void tone_switch( int chan, int dtmf_chn );

int delic_cmd_conn( int conn_id, int src_unit, int src_ts, int dst_unit, int dst_ts );
int delic_conn_bchan( int conn_id, int src_chn, int dst_chn );
int delic_cmd_disconn( int conn_id );

BOOL delic_cmd_read_register( WORD reg, unsigned int n, void ( *on_read_register )( mailbox_t *p_mailb ));
BOOL delic_cmd_write_register( WORD reg_addr, WORD reg_val  );
BOOL delic_cmd_write_register_block( WORD reg, unsigned n, WORD *p_data );
BOOL delic_cmd_iom2000_write_ci( int vip, int chan, BYTE ci );
BOOL delic_cmd_hdlc_act_deact( int chn, int act_deact );
/* BOOL delic_cmd_iom2000_write_cfg( int vip, int vchn, TICCMR_t ticcmr, BOOL mirror ); */
BOOL delic_cmd_hdlc_send( int chn, unsigned char *p_buf, unsigned int n, unsigned int cmd );
BOOL delic_cmd_hdlc_reset( int chn );

WORD delic_setup_hdlc_chn( int chn, WORD subs_addr_rx, WORD subs_addr_tx, ctrlr_mode_t ctrl_mode );
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline void delic_loopfix_off( void )
{
    if ( unlikely( CONN_ID_INVALID != g_delic_ctrl.loopfix_conn_id ))
    { /*--- Loop-Mode mit erster Verbindung abschalten ---*/
        delic_cmd_disconn( g_delic_ctrl.loopfix_conn_id );
        conn_id_free( g_delic_ctrl.loopfix_conn_id );
        g_delic_ctrl.loopfix_conn_id = CONN_ID_INVALID;
    }
}
#endif /* DELIC_H */ 
