/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *  File name  : adsllib.h
 *  Author     : Vladimir Revzin 
 *
 *  Info       : This file contains necessary definitions for
 *                Net Management API for ADSL Configuration
 *
 *  Created: Oct-09-2002
 *  Last modified: Oct-05-2002  Vladimir Revzin
 *
 *  History: Oct-15-2002 - Change names of typedefs and prototypes of functions
 */

#ifdef ADSL_MODULE_LIBRARY
#define AdslVarVisibility
#else
#define AdslVarVisibility	extern;
#endif

/* ATTENTION !!! Many modules can use same definitions and
 *               these definitions HAS TO BE in one Header file.
 *
 *  Below assumed definitions for ATM  Configuration
 *
#define TRUE	 							1
#define FALSE 	        					0

#define SUCCESS 							0
#define FAILURE         					1
*/

#ifndef _ADSLLIBINT_H_
#define _ADSLLIBINT_H_

/****** Global elements of ADSLLib Module ******/

/****** Symbolic constant definitions ******/
// Constants for definition about types of Downstream and Upstream ( Interleave of Fastpath )
#define DOWNSTREAM_SHIFT		        16
#define UPSTREAM_SHIFT                  0

#define FASTPATH			     		0xFA00
#define INTERLEAVEPATH  		    	0xEE00

// Definitions below are TEMPORARY HERE UNTIL COMMON USAGE OF NMAPI
//has to be inside of "cmvrw.c" file

#if 0
		/* CMV Read / Write sema4 */
AdslVarVisibility UINT32 cmvRWSem;
		/* CMV Read / Write response timer */
AdslVarVisibility INT32 gCmvTimerId;
		/* ADSL Monitoring sema4 */
AdslVarVisibility UINT32 adslMonSem;
		/* ADSL Monitoring response timer */
AdslVarVisibility INT32 gAdslMonTimerId;
		/* ADSL Monitoring Timeout Flag */
AdslVarVisibility UINT32 adslMonTimeoutFlag;

#endif

//has to be inside of "cmvrw.c" file


/****** Symbolic constant definitions ******/
/****** Data Type definitions ******/

/* ADSL Configuration and Run-Time Information Data Structure */
/* IMPORTANT NOTES :
 *   1. Abbreviations : TE - Temporary element to prvide compatibility with Old functions
 *                      which are not using yet NMAPI of ADSL
 */

#ifndef __GNUC__
#pragma pack(4)
#endif
typedef struct
{
#if defined(IS_ADSL_BONDING) && (IS_ADSL_BONDING)
	UINT32 FPGAVer;			/* FFD040105: FPGA version number */
#endif
//
/*TE*/    UINT32 dspVersion;         /* Version of Eagle F/W (dspVersion); */
    UINT32 RTFirmwareVer;      	/* Version of Eagle F/W (dspVersion) 8 digits HEX number
     							 * Value : 8 digits HEX number
    							 */
	volatile UINT32 ucAdminLinkPermition;	/* Administrative Status of ADSL Link
     							 * Value : "SETUP" - 1 or "SETDOWN" - 0 (enable)
    							 */
	UCHAR ucAdslLinkStatus;     /* Operational Status of ADSL Link
     							 * Value : "UP" - 1 or "DOWN" (connected)
    							 */
	UCHAR ucAdslLinkState;      /* Current State of ADSL Link
    							 * Value Range: See above "PHY driver states"
    							 */


	UCHAR *ptr2AdslLinkStateName; /* Pointer to name of Current State of ADSL Link
								   * Value Range: See above "adslStateNames"
								   */
/*TE*/  UCHAR  enable;
/*TE*/	UCHAR  connected;

    UCHAR  enableClearCapList;  /* Clear capabilites list (G.lite and G.dmt) */
    UCHAR  enableImedFastRt;    /* Enable immediate fast retrain in G.lite mode */
/*TE*/	UINT32 adslMode;
    UINT32 ulAdslModeInFlash;   /* Adsl mode In the Flash at moment of Reboot
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
	UINT32 ulAdslModeDesired;   /* Adsl mode what User set for next Reboot if User will save it
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
	UINT32 ulAdslModeTrained;   /* Real Adsl mode after Training
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
	UCHAR *ptr2AdslModeName;    /*  Pointer to name of Current ADSL mode
								 * Value Range: See above "adslModeNames"
								 * Important : Uf UnTrained provides name of "ulAdslModeDesired"
								 */
    UINT32 cprOptions;          /* Value for user programmed register ( OPTN 5 )
     							 * Value : 8 digits HEX number
    							 */
/*TE*/    UINT32 rateActual;          /* Actual Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateActual) */
    UINT32 ulAdslRateActual;    /* Actual Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateActual) */
/*TE*/    UINT32 rateMax;             /* Maximum Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateActual) */
    UINT32 ulAdslRateMax;       /* Maximum Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateMax) */

    UINT32 ulAdslDSRateActual;  /* Actual Downstream Adsl rate in Kbps */
    UINT32 ulAdslUSRateActual;  /* Actual Upstream Adsl rate in Kbps */
    UINT32 ulAdslDSRateMax;     /* Maximum Downstream Adsl rate in Kbps */
    UINT32 ulAdslUSRateMax;     /* Maximum Upstream Adsl rate in Kbps */

/*TE*/    UINT32 statCmv;

/*TE*/    UINT32 flags;

/*TE*/    UINT32 esCount;

/*TE*/    UINT32 curAtten;

/*TE*/    UINT32 curSnr;
    UINT32 rxBlocks;            /* TBD : Number of ATM cells sent to Utopia (Downstream) */
    UINT32 txBlocks;            /* TBD : Number of ATM cells sent to CO (Upstream) */
    UINT32 corrBlocks;          /* TBD : Number of corrected blocks since beginning of link */
    UINT32 uncorrBlocks;        /* TBD : Number of Uncorrected blocks since beginning of link */
    UINT32 initFailCode;

    UINT32 esNECount15min;      /* Number of Error seconds at RT in last 15 minutes */
    UINT32 esFECount15min;      /* Number of Error seconds at CO in last 15 minutes */
    UINT32 esNECount1day;       /* Number of Error seconds at RT in last 1 day (24 hours) */
    UINT32 esFECount1day;       /* Number of Error seconds at CO in last 1 day (24 hours) */

    UINT32 localCurAtten;       /* Number : RT Curr Attenuation in dB */
    UINT32 remoteCurAtten;      /* Number : CO Curr Attenuation in dB */

    UINT16 localCurAttenHalf;   /* Presents 1/2 dB step
     							 * Value : 0 or 5
    							 */
    UINT16 remoteCurAttenHalf;  /* Presents 1/2 dB step
     							 * Value : 0 or 5
    							 */
    UINT32 localCurSnr;         /* RT Curr SNR margin */
    UINT32 remoteCurSnr;        /* CO Curr SNR margin */

    UINT32 interleaveHEC;       /* Number of Interleave HEC errors */
    UINT32 fastpathHEC;         /* Number of Fastpath HEC errors */
    UINT32 commonHEC;           /* Sum of interleaveHEC and fastpathHEC */

/*TE*/    UINT32 pathtype;            // 16 MS bits: downstream; 16 LS bits : upstream
	UCHAR  *ptr2DSPathType;     /* Pointer to sting presenting DownStream Path type */
	UCHAR  *ptr2USPathType;     /* Pointer to sting presenting UpStream Path type */


    UINT16 losCount;            /* Number of LOS Defects from Power On */
/*TE*/    UINT16 sefCount;
    UINT16 crcCount;            /* "Floating" Counter of consecutive CRC errors */
    volatile UCHAR status;      /* Status of eagle S/W */

    UINT32  numCRCErrors;       /* Number CRC Errors from Power ON Reset */
}
#ifdef __GNUC__
__attribute__ ((aligned(4)))
#endif
adslInfoGS;

//CMV operations
#define CMV_OP_CMVHEX                   2
#define CMV_OP_MODEM_RESET              3
#define CMV_OP_WINHOST_CTRL_ENABLE      4
#define CMV_OP_WINHOST_CTRL_DISABLE     5
#define CMV_OP_MEM_DUMP_ENABLE          6
#define CMV_OP_MEM_DUMP_DISABLE         7
#define CMV_OP_MEM_SNAPSHOT             8
#define CMV_OP_HDLC_MSG_SUPPORT_ENABLE  9
#define CMV_OP_HDLC_MSG_SUPPORT_DISABLE 10
#define CMV_OP_HDLC_MSG_SUPPORT_STATE   11
#define CMV_OP_DATA_LOGGING_ENABLE		12
#define CMV_OP_DATA_LOGGING_DISABLE		13
#define CMV_OP_DATA_LOGGING_TRACE		14
#define CMV_OP_AUTOREBOOT_ENABLE		15
#define CMV_OP_AUTOREBOOT_DISABLE		16
#define CMV_OP_ACTIVATE_DSL				17
#define CMV_OP_COLLECT_QLN_DATA			18
#define CMV_OP_SETUP_CMV_DEBUG          100
#define CMV_OP_BONDING_DEBUG            101
#define CMV_OP_BONDING_ASM_SM_VER       102
#define CMV_OP_BONDING_FPGA_READ_DEBUG  150
#define CMV_OP_BONDING_FPGA_WRITE_DEBUG 151
#define CMV_OP_BONDING_MODEM_SELECT     152
#define CMV_OP_BONDING_ASM_TIMER_DEBUG  153
#define CMV_OP_BONDING_FPGA_DEBUG       200
#define CMV_OP_MEM_WRITE_DEBUG          253
#define CMV_OP_MEM_READ_DEBUG           254
#define CMV_OP_MEM_READ_WRITE_TEST      255

typedef struct
{
  UINT16  status;               /* Status of CMV Data Exchange
								 * Value : "SUCCESS" or "FAILURE"
								 */
#if IS_EAGLEPLUS        // FFD102403
        UINT16 group;
        UINT16 address;
        UINT16 index;
#else   
  UCHAR   cmvIndex[4];          /* Name of CMV
								 * Value : See above "cmvIndex"
								 */
  UINT16  offset;               /* CMV Offset
								 * Value : 0 ..
								 */
#endif
  UINT32  data;                 /* Data for Write or from Read CMV Operation
								 * Value : 0 .. 0xFFFFFFFF
								 */
  UINT16  op;                   /* Type of CMV Operation
								 * Value : See above "CMV operations"
								 */
  //SL9302003: Add a raw CMV MP field
  UINT16  msg_out[16];  

}adslCmvGS;


/****** Declarations of Auxiliary Functions ******/

void cmvRWReply(void *p1, void *p2, void *p3);
void cmvTimeout(void *ptr);
void adslMonReply(void *p1, void *p2, void *p3);
void adslMonTimeout(void *ptr);
UINT16 cmvCommandValidation( UCHAR *cmvCommand );

#endif			                        // _ADSLLIBINT_H_
