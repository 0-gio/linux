/*---------------------------------------------------------------------------*\

 * $Id: capierr.h 1.2 1999/03/01 16:36:58Z HJOrtmann Exp $

 * $Log: capierr.h $
 * Revision 1.2  1999/03/01 16:36:58Z  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.1  1996/05/28 11:06:59  HJORTMANN
 * Initial revision
 * Revision 1.1  1996/03/08 16:21:42  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#if !defined(CAPIERR_INC)
#define CAPIERR_INC

#define     E_NO_ERROR		    0

#define 	E_REGISTER				0x1001
#define 	E_ILLEGAL_APPLID		0x1002
#define 	E_MSG_TO_SMALL			0x1003
#define 	E_ILLEGAL_COMMAND		0x1004
#define 	E_QUEUE_FULL			0x1005
#define 	E_QUEUE_EMPTY			0x1006
#define 	E_MSG_LOST				0x1007
#define 	E_DEINSTALL_ERROR		0x1008

#define 	E_INV_CONTROLLER		0x2001
#define 	E_INV_PLCI				0x2002
#define 	E_INV_NCCI				0x2003

#define 	E_INV_B_CHANNEL			0x3101
#define 	E_INV_INFO_MASK			0x3102
#define     E_INV_SERVICED_EAZ_MASK 0x3103
#define     E_INV_SERVICED_SI_MASK  0x3104
#define     E_INV_B2_PROTOCOL	    0x3105
#define 	E_INV_DLPD				0x3106
#define     E_INV_B3_PROTOCOL	    0x3107
#define 	E_INV_FLAGS 			0x310A

#define 	E_CONTROLLER			0x3201
#define 	E_INV_LISTEN			0x3202
#define 	E_INV_FUNCTION			0x3203
#define     E_NOT_ACTIVE_PLCI	    0x3204
#define     E_NOT_ACTIVE_NCCI	    0x3205
#define     E_INV_PROTOCOL_B2	    0x3206
#define 	E_INV_SELECT_B2			0x3207
#define     E_INV_PROTOCOL_B3	    0x3208
#define 	E_INV_SELECT_B3			0x3209
#define 	E_DLPD_INV				0x320A
#define 	E_INV_NCPD				0x320B
#define 	E_INV_NCPI				0x320C
#define     E_INV_DATA_LENGTH	    0x320D
#define 	E_NO_FREE_PLCI			0x320E
#define 	E_NO_FREE_NCCI			0x320F

#define     E_D1_CONNECT_FAILED     0x3301
#define     E_D2_CONNECT_FAILED     0x3302
#define     E_B1_CONNECT_FAILED     0x3303
#define     E_B2_CONNECT_FAILED     0x3304
#define 	E_D1_DISC				0x3305
#define 	E_D2_DISC				0x3306
#define 	E_D3_DISC				0x3307
#define 	E_B1_DISC				0x3308
#define 	E_B2_DISC				0x3309
#define 	E_B3_DISC				0x330A
#define     E_B2_REESTABLISH	    0x330B
#define     E_B3_REESTABLISH	    0x330C

#define 	E_NETWORK				0x3400

#endif /* CAPIERR_INC */

