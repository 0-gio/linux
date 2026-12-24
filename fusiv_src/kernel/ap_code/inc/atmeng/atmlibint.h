/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *  File name: atmlib.h
 *  Author   : Vladimir Revzin 
 *
 *  Info     : This file contains necessary definitions for
 *                Net Management API for ATM Configuration,
 *                ATM Statistics and OAM
 *
 *  Created  : Oct-08-2002
 *  Last modified: Oct-15-2002  Vladimir Revzin
 *
 *  History  : Oct-09-2002 - Add ATM Auxiliary functions
 *                         - Add Global "Own" variables
 *             Oct-09-2002 - Add traffic counters Structure and
 *                           pointer to it to atmConfigLS
 *             Oct-14-2002 - Add TimerID and Sema4 Id into OAM Request structure
 *             Oct-15-2002 - Change names of typedefs and prototypes of functions
 */

#ifdef ATM_MODULE_LIBRARY
#define AtmVarVisibility
#else
#define AtmVarVisibility    extern;
#endif


/* ATTENTION !!! Many modules can use same definitions and
 *               these definitions HAS TO BE in one Header file.
 *
 *  Below assumed definitions for ATM  Configuration
 *
#define TRUE                                1
#define FALSE                               0

#define SUCCESS                             0
#define FAILURE                             1
*/

#ifndef _ATMLIBINT_H_
#define _ATMLIBINT_H_

/****** Global elements of ATMLibInt Module ******/


/****** Symbolic constant definitions ******/
// See symbolic definitions in the file "atmlib.h"

/****** Data Type definitions ******/
/* Traffic counters for particular VC Connection */
/*   Abbreviations : DS - Downstream ( WAN -> LAN ),
 *                   US - Upstream ( LAN -> WAN )
 *                   NCU - No current Usage
 */
typedef struct
{
  UINT32        NumDSGoodCells; /* DS : Number of all cells transfered from Utopia to PVC queue */
  UINT32        NumDSFrames;    /* DS : Number of Eth Frames sent to CPE by WPE */
  UINT32        NumDSDiscardCells; /* DS : Number of cells discarded due wrong VPI/VCI or fullness of PVC */
  UINT32        NumUSGoodCells; /* NCU US : Number of all cells sent to Utopia */
  UINT32        NumUSFrames;    /* US : Number of Eth Frames transfered to WPE by CPE */

} atmVCConnTrafCntsGS;

/* VC Connection Data Structure */
//typedef struct atmconfigIpc
typedef struct
{
  INT32         connId;    /* Index + 1 of connection in Array of VC connections.
                            * Value Range : 1 - "MAX_CONNECTIONS"
                            * Important Note:
                            */
  UINT8         fFree;     /* Indicator if this entry is used
                            * Value : "TRUE" - Entry is Free, "FALSE" - Entry is CURRENTLY Used
                            * Important Note:
                            */
  UINT8         vpi;       /* VPI number of connection
                            * Value Range: 0 - 255
                            * Important Note:
                            */
  UINT16        vci;       /* VCI number of connection
                            * Value Range: 16 - 65535
                            * Important Note: All reserved values would be added
                            */
  UINT16        usrType;   /* User type of connection
                            * Value Range: See above "User types"
                            * Important Note:
                            */
  UINT8         qosClass;  /* QOS class
                            * Value Range : 1, 2 or 3
                            * Important Note:
                            */
  UINT8         servType;  /* Type of Service
                            * Value Range : See above "QOS types"
                            * Important Note:
                            */
  UINT8         descType;  /* Traffic descriptor type
                            * Value Range : 0, 3 or 6
                            * Important Note:
                            */
  UINT32        pcr;       /* Peak Cell Rate ( cells / sec )
                            * Value Range :
                            * Important Note: Summary of PCR for CBR type connections
                            *  cannot exceed Upstream Link speed
                            */
  UINT32        scr;       /* Sustainable Cell Rate is an upper bound on the conforming average
                            * rate of an ATM connection
                            * Value Range :
                            * Important Note:
                            */
  UINT32        mcr;       /* Minimum Cell Rate is an minimum guaranteed cell rate for UBRplus 
                            * Value Range :
                            * Important Note: For now, this is used for only UBRPlus
                            */

  UINT32        mbs;       /* Maximum Burst Size (cells)
                            * Value Range :
                            * Important Note:
                            */
  UINT32        cdvt;      /* Cell Delay Variation Tolerance (usec) is Maximum time Atmeng will collect information
                            * at Upstream direction for future send
                            * Value Range (discrete with step 1000) :  1000 -...
                            * Important Note:
                            */
  INT32         state;     /* Status of Newly Open VC connection
                            * Value Range : "SUCCESS" or "FAILURE"
                            * Important Note:
                            */
  atmVCConnTrafCntsGS   *pTrafficCnts; /* Pointer to traffic counters */

  void                  *atmvcc;
  INT32                 module;
  INT8                  encap;
  CHAR                  ifname[8];
  UINT32        	ipaddr;

} atmConfigGS;


/* Iterator for VC Connections Listing */
typedef struct
{
   atmConfigGS  *ptr2VCConnList;    /* Pointer to 1-st Connection of List ( ACTIVE or NOT) */
   atmConfigGS  *ptr2LastVCConn;    /* Pointer to Last Connection of List ( ACTIVE or NOT) */
   atmConfigGS  *ptr2CurrVCConn;    /* Pointer to Current ACTIVE Connection of List */
} atmIterVCConnGS;

/* ATM Counters Structure type */
/* IMPORTANT NOTES :
 *   1. After System (Re)boot values of all fields equal 0
 *   2. Abbreviations : DS - Downstream ( WAN -> LAN ),
 *                      US - Upstream ( LAN -> WAN )
 *                      NCU - No Current Usage ( or Not Important )
 */
typedef struct
{
/* 1- Receive direction */
  UINT32  UtpRx;                /* NCU */
  UINT32  AtmRx;                /* DS : Number Valid Atm Cells received from UTOPIA */
  UINT32  PVCRx;                /* DS : Number of AAL5 and AAL2 cells sent to Mbuf or Cbuff */
  UINT32  IPCRx;                /* DS : Number of ETH Frames sent to CPE by WPE */

/* 2- Transmit direction */
  UINT32  IPCTx;                /* NCU */
  UINT32  UBRTx;                /* Number of ATM Cells sent to UTOPIA */
  UINT32  AtmTx;                /* NCU */
  UINT32  ReserveTx;            /* NCU */

/* 3- Auxiliary counters */
  UINT32  TotalRxTx;            /* DS + US : NCU */
  UINT32  TotalRx;              /* DS : NCU */
  UINT32  TotalTx;              /* US : NCU */
  UINT32  TotalReserve;         /* NCU */

/* 4- */
  UINT32  NumFramesDropped;     /* DS NCU : Error : Number of IP frames from CPE dropped due to
                                 * inavailability of AAL5 Tx DMA channel */
  UINT32  NumMbufListErr;       /* US : Error: trying to free a non-existent mbuf */
  UINT32  NumAAL5InstErr;       /* DS : Error: can't find AAL5 instance ID while attempting
                                 *  to IPC to CPE */
  UINT32  NumHdlrNotFound;      /* DS : Error : ATM Cell for non-existing connection
                                 * (vpi,vci) -> handle not found error */

  /* 5- */
  UINT32  NumMbufAllocErr;      /* DS : Error : No Mbuf Available - allocation failure */
  UINT32  NumInvalidLenErr;     /* DS : Error : Wrong length of AAL5 rx frame */
  UINT32  NumCellsDiscard;      /* DS : Error : Number of cells discarded when
                                 * transfering from ATMRxQ to PVC Q due fullness of PVC queue */
  UINT32  NumWpeSysErr;         /* NON-TRAFFIC Counter : unrecoverable WPE system error */

/* 6- */
  UINT32  NumCRCErrFrames;      /* DS : Error : Number of IP frames from WPE to CPE dropped due to CRC error */
  UINT32  NumMbufsDropped;      /* US : Error : Number of times we received packets from CPE
                                 * that we can't handle due fullness of UBR queue */
  UINT32  NumEth2UBRDropped;    /* US : Error : Number mbufs dropped due to DMA 5 channel busy */
  UINT32  NumIPCDropped;        /* DS : Error : Number mbufs dropped due to IPC queue overrun */

  /* 7- */

  UINT32  NumMbufsDiscard;      /* US : Error : Number mbufs dropped due to DMA 5 channel busy */
  UINT32  NumMbufsProcessed;    /* US : Number mbufs CPE provided to WPE */
  UINT32  NumInvalidCellErr;    /* DS : Error : Number invalid received ATM cells  */
  UINT32  NumNoMbuf;            /* NCU */

  /* 8- */

  UINT32  NumNoCluster;          /* NCU : CPE refuses WPE's request for clusters */
  UINT32  NumClusUnavailable;    /* DS : Error : Number no more clusters in cache */
  UINT32  NumMbufsUnavailable;   /* DS : Error : Number no more mbufs in cache */
  UINT32  NumNonConfFrames;      /* US : Error : Number of Frames (MBufs) dropped by traffic management module */

} atmStatsGS;

/* OAM Request structure */
typedef struct
{
  UINT8         vpi;       /* VPI number of connection
                            * Value Range: 0 - 255
                            * Important Note:
                            */
  UINT16        vci;       /* VCI number of connection
                            * Value Range: 16 - 65535
                            * Important Note: All reserved values would be added
                            */
   UINT32 ulOAMFlowType;   /* OAM flow type
                            * Value Range: "PLT_F5_SEG" or "PLT_F5_ETE"
                            * Important Note:
                            */
   INT32  lResult;         /* Output : result returned from WPE
                            * Value Range : "SUCCESS" or "FAILURE"
                            * Important Note:
                            */
   UINT32 ulLoopbackTime;  /* Output : time taken for loopback in msec
                            * Value Range: "PLT_F5_SEG" or "PLT_F5_ETE"
                            * Important Note:
                            */
   UCHAR  ucLLID[16];      /* Loopback location ID
                            * Value Range: 0x0000000000000000..0xFFFFFFFFFFFFFFFF
                            * Default Value : 0xFFFFFFFFFFFFFFFF
                            * Important Note:
                            */

   INT32  oamF5LBTimerID;  /* Timer Id for particular request
                            * Value Range :
                            * Important Note:
                            */
   UINT32 oamF5LBSema4;    /* Sema4 for particular OAM loopback
                            * Value Range :
                            * Important Note:
                            */

} atmOamRequestGS;

/****** Declarations of API Functions ******/


/****** Declarations of Auxiliary Functions ******/
void oamf5LoopbackTimeout( void *pParam );
void oamf5loopbackRWReply( void *p1, void *p2, void *p3 );

#endif              // _ATMLIBINT_H_
