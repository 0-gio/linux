/**
 *  Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *  File name : adsllib.h
 *  Author    : Vladimir Revzin 
 *
 *  Info      : This file contains necessary definitions for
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

#ifndef _ADSLLIB_H_
#define _ADSLLIB_H_

/****** Global elements of ADSLLib Module ******/
/****** Symbolic constant definitions ******/

#define NM_API_MESS_LEN					80
		/* PHY ADSL MODE */

/* Adsl macro values are modified for adsl default configuration by sairam */

#define PHY_MODE_T1413                 1 
#define PHY_MODE_GDMT                  2 
#define PHY_MODE_GLITE                 3 
#define PHY_MODE_MULTI                 4 

/* PHY driver states */
#define STATE_HARD_RESET                0
#define STATE_SETUP                     1
#define STATE_UNTRAINED                 2
#define STATE_OPERATIONAL               3
#define STATE_RETRAIN		            5

//SL9112003: Add a new state to support Aware's ATE test
#define STATE_WINHOST_CTL                               6
//FFD052804: added to read LP in EaglePlus
#define STATE_PRE_OPERATIONAL                   7    


/* CMV operations : Should be 2 definitions ONLY */
#define  CMV_READ    					0
#define  CMV_WRITE   					1

//edward: fpga read, write
#define	READ_FPGA				0
#define	WRITE_FPGA				1

// Operational and Administrative State of ADSL Link
#define  ADSL_UP                        1
#define  ADSL_DOWN                      0


/****** Data Type definitions ******/

/* ADSL Configuration and Run-Time Information Data Structure */
#ifndef __GNUC__
#pragma pack(4)
#endif
typedef struct
{
#if defined(IS_ADSL_BONDING) && (IS_ADSL_BONDING)
	 UINT32 FPGAVer;			/* FFD040105: FPGA version number */
#endif
    UINT32 RTFirmwareVer;      	/* Version of Eagle F/W (dspVersion) 8 digits HEX number
     							 * Value : 8 digits HEX number
    							 */
	UINT32 ucAdminLinkPermition; /* Administrative Status of ADSL Link
     							 * Value : "SETUP" - 1 or "SETDOWN" - 0 (enable)
    							 */
	UCHAR ucAdslLinkStatus;     /* Operational Status of ADSL Link
     							 * Value : "UP" - 1 or "DOWN" (connected)
    							 */
	UCHAR ucAdslLinkState;      /* Current State of ADSL Link
    							 * Value Range: See above "PHY driver states"
    							 */
//	UCHAR *ptr2AdslLinkStateName; /* Pointer to name of Current State of ADSL Link
//								   * Value Range: See above "adslStateNames"
//								   */
#if defined(IS_ADSL_BONDING) && (IS_ADSL_BONDING)
	UCHAR adslLinkStateName[12+3]; // FFD040105: added 3 spaces for bonding.
#else
	UCHAR adslLinkStateName[12]; /* String contains info about Current State of ADSL Link
								   * Value Range: "HARD_RESET", "SETUP", "UNTRAINED", "OPERATIONAL"
								   */
#endif
    UINT32 ulAdslModeInFlash;   /* Adsl mode In the Flash at moment of Reboot
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
	UINT32 ulAdslModeDesired;   /* Adsl mode what User set for next Reboot if User will save it
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
	UINT32 ulAdslModeTrained;   /* Real Adsl mode after Training
							   	 *  Value Range : See above "PHY ADSL MODE"
							   	 */
//	UCHAR *ptr2AdslModeName;    /*  Pointer to name of Current ADSL mode
//								 * Value Range: See above "adslModeNames"
//								 * Important : Uf UnTrained provides name of "ulAdslModeDesired"
//								 */
	UCHAR adslModeName[7];      /*  String contains name of Current ADSL mode
								 * Value Range: "T1.413", "G.DMT", "G.LITE", "MULTI"
								 * Important : Uf UnTrained provides name of "ulAdslModeDesired"
								 */
    UINT32 ulAdslRateActual;    /* Actual Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateActual) */
    UINT32 ulAdslRateMax;       /* Maximum Adsl rate 16 MSB Downstream; 16 LSB Upstream (rateMax) */

    UINT32 ulAdslDSRateActual;  /* Actual Downstream Adsl rate in Kbps */
    UINT32 ulAdslUSRateActual;  /* Actual Upstream Adsl rate in Kbps */
    UINT32 ulAdslDSRateMax;     /* Maximum Downstream Adsl rate in Kbps */
    UINT32 ulAdslUSRateMax;     /* Maximum Upstream Adsl rate in Kbps */

    UINT32 rxBlocks;            /* TBD : Number of ATM cells sent to Utopia (Downstream) */
    UINT32 txBlocks;            /* TBD : Number of ATM cells sent to CO (Upstream) */
    UINT32 corrBlocks;          /* TBD : Number of corrected blocks since beginning of link */
    UINT32 uncorrBlocks;        /* TBD : Number of Uncorrected blocks since beginning of link */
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

//	UCHAR  *ptr2DSPathType;     /* Pointer to sting presenting DownStream Path type */
	UCHAR  DSPathType[11];      /* DownStream Path type : "Interleave", "Fastpath" */
//	UCHAR  *ptr2USPathType;     /* Pointer to sting presenting UpStream Path type */
	UCHAR  USPathType[11];      /* UpStream Path type : "Interleave", "Fastpath" */


    UINT16 losCount;            /* Number of LOS Defects from Power On */
    UINT16 crcCount;            /* "Floating" Counter of consecutive CRC errors */
    UINT32  numCRCErrors;       /* Number CRC Errors from Power ON Reset */
}
#ifdef __GNUC__
__attribute__ ((aligned(4)))
#endif
adslInfoLS;

typedef struct
{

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
  //================================================================
  //SL1012003: Add a raw CMV MP field.
  //================================================================
  UINT16  msg_out[16];
 
}adslCmvLS;


/******edward (20050428) data structure for cmv real/write op *******/
typedef struct {
	UCHAR	cmvName[8];
	UINT16	address;
	UINT16	index;
	UINT16	value;
	UCHAR	op;
}adslCMVRW_s;

/******* adslGetInfo **********************************************************
 * Purpose : Read ADSL Information
 * Input Parameters : 1. Pointer to preallocated adslInfoLS Structure
 *                    2. Pointer to AtmMessage
 * Output :  SUCCESS - filled allfields of Info Structure
 *           FAILURE - Error message
 * Return :  SUCCESS
 *           FAILURE
 * Important Notes :
******** adslGetInfo *********************************************************/
INT16 adslGetInfo( adslInfoLS *pAdslInfo, UCHAR paucAtmMessage[NM_API_MESS_LEN] );


/******* adslSetAdminStatus ***************************************************
 * Purpose : Set Administrative Status of ADSL Link
 * Input Parameters : 1. Pointer to AdslInfo Structure
 *                    2. Pointer to AtmMessage
 * Fields of adslInfoLS
 *   Used     : ucAdminLinkPermition  ( "ADSL_UP" or "ADSL_DOWN")
 *   Optional :
 * Output :  SUCCESS - filled "ucAdminLinkPermition" at Global Info Structure
 *           FAILURE - Error message
 * Return :  SUCCESS
 *           FAILURE
 * Important Notes :
******** adslSetAdminStatus **************************************************/
INT16 adslSetAdminStatus   ( adslInfoLS *pAdslInfo, UCHAR paucAtmMessage[NM_API_MESS_LEN] );

/******* adslGetAdminStatus ***************************************************
 * Purpose : Get Administrative Status of ADSL Link
 * Input Parameters : 1. Pointer to preallocated AdslInfo Structure
 *                    2. Pointer to AtmMessage
 * Output :  SUCCESS - filled "ucAdminLinkPermition" field inside of structure
 * Return :  SUCCESS
 * Important Notes :
******** adslGetAdminStatus **************************************************/
INT16 adslGetAdminStatus   ( adslInfoLS *pAdslInfo, UCHAR paucAtmMessage[NM_API_MESS_LEN] );

/******* adslGetOperationalStatus *********************************************
 * Purpose : Get Operational Status of ADSL Link
 * Input Parameters : 1. Pointer to preallocated AdslInfo Structure
 *                    2. Pointer to AtmMessage
 * Output :  SUCCESS - filled "ucAdslLinkStatus" field inside of structure
 * Return :  SUCCESS
 * Important Notes :
******** adslGetOperationalStatus ********************************************/
INT16 adslGetOperationalStatus   ( adslInfoLS *pAdslInfo, UCHAR paucAtmMessage[NM_API_MESS_LEN] );

// Auxiliary functions for Net Management API for ADSL Configuration

/// TEMPORARY TEMPORARY TEMPORARY TEMPORARY TEMPORARY TEMPORARY
typedef struct
{
  UINT16  status;               /* Status of CMV Data Exchange
								 * Value : "SUCCESS" or "FAILURE"
								 */
#if IS_EAGLEPLUS // FFD102703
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
}AdslCMV_t;

typedef AdslCMV_t   MC_CMV_t;
typedef AdslCMV_t   CMV_t;

#define  READ_CMV                       CMV_READ
#define  WRITE_CMV                      CMV_WRITE
#define  MC_CMV_READ                    CMV_READ
#define  MC_CMV_WRITE                   CMV_WRITE

// Constants for definition about types of Downstream and Upstream ( Interleave of Fastpath )
#define DOWNSTREAM_SHIFT		        16
#define UPSTREAM_SHIFT                  0

#define FASTPATH			     		0xFA00
#define INTERLEAVEPATH  		    	0xEE00

#endif			                        // _ADSLLIB_H_
