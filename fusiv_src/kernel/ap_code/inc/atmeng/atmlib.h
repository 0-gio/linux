/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *  File name: atmlib.h
 *  Author: Vladimir Revzin ( Vladimir.Revzin@analog.com )
 *
 *  Info : This file contains necessary definitions for
 *                Net Management API for ATM Configuration,
 *                ATM Statistics and OAM
 *
 *  Created: Oct-08-2002
 *  Last modified: Oct-16-2002  Vladimir Revzin
 *
 *  History: Oct-09-2002 - Add ATM Auxiliary functions
 *                       - Add Global "Own" variables
 *           Oct-09-2002 - Add traffic counters Structure and
 *                         pointer to it to atmConfigLS
 *           Oct-14-2002 - Add TimerID and Sema4 Id into OAM Request structure
 *           Oct-15-2002 - Change names of typedefs and prototypes of functions
 *           Oct-16-2002 - Separate Global ( GS : Internal ) and Local ( LS: NMAPI) structures
 *           Oct-25-2002 - Fix file according to discussion with Pankaj
 *           Nov-05-2002 - Add new elements into atmConfigLS structure
 *
 *
 */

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

#ifndef _ATMLIB_H_
#define _ATMLIB_H_

/****** Global elements of ATMLib Module ******/

/****** Symbolic constant definitions ******/
#define NM_API_MESS_LEN                 80
#define MAX_SERVICE_NAME                8
#define MAX_USER_TYPE_NAME              4
#define MAX_OAMFLOW_NAME                3
#define MAX_LLID_STRING                 32

/* User types */
#define USER_AAL2               6    /* AAL2 */
#define USER_AAL5               3    /* AAL5 */
#define USER_UNKNOWN            5    /* unknown */
#define USER_OAM                7    /* OAM */

/* QOS types */
#define CLASS_CBR               2
#define CLASS_RTVBR             3
#define CLASS_NRTVBR            4
#define CLASS_ABR               5
#define CLASS_UBR               6
#define CLASS_GFR               7
#define CLASS_UBR_PLUS          (0x10 + CLASS_UBR)

/* OAM F5 types : End-to-End, Segment */
#define PLT_F5_SEG              0x04
#define PLT_F5_ETE              0x05

#define OAM_LOOPBACK_RESPONSE_TIMEOUT   8000  /* wait at most 8 seconds for
                                               * OAM loopback response */

// #define UI_ATM_MAX_PCR          3000            /* max cell rate: about 1.27 Mbps */
// #define UI_ATM_MAX_SCR          3000
// #define UI_ATM_MAX_MBS          60000000
// #define UI_ATM_MAX_CDVT         60000000        /* allow max CDVT of 60 second */

// #define UI_ATM_MAX_VPI          0xFF
// #define UI_ATM_MAX_VCI          0xFFFF
// #define UI_ATM_DEFAULT_PCR      3000           /* default PCR */
// #define UI_ATM_DEFAULT_MBS      45             /* default mbs (cells) */
// #define UI_ATM_DEFAULT_CDVT     500000         /* default cdvt (microseconds) */

#if (defined(IS_FALCON) && (IS_FALCON)) || (defined(IS_EXPLORER) && (IS_EXPLORER))
#define UI_ATM_MAX_PCR     3000            /* max cell rate: about 1.27 Mbps */
#define UI_ATM_MAX_SCR     3000
#define UI_ATM_MAX_MBS     60000000
#define UI_ATM_MAX_CDVT    60000000        /* allow max CDVT of 60 second */

#define MAXVCC 10
#define MAXVPC 10
#define MAXTRAFFICDESCRS 10
#define MAX_CONNECTIONS 10

#elif (defined(IS_NETPRO) && (IS_NETPRO))

#define UI_ATM_MAX_PCR     365566          /* max cell rate: about 155 Mbps */
#define UI_ATM_MAX_SCR     365566
#define UI_ATM_MAX_MBS     60000000
#define UI_ATM_MAX_CDVT    60000000        /* allow max CDVT of 60 second */

#define MAXVCC              NUM_NETPRO_ATM_VCC_SUPPORTED
#define MAXVPC              NUM_NETPRO_ATM_VCC_SUPPORTED
#define MAXTRAFFICDESCRS    NUM_NETPRO_ATM_VCC_SUPPORTED
#define MAX_CONNECTIONS     NUM_NETPRO_ATM_VCC_SUPPORTED
#endif


/****** Data Type definitions ******/

/* VC Connection Data Structure */
/*   Abbreviations : DS - Downstream ( WAN -> LAN ),
 *                   US - Upstream ( LAN -> WAN )
 *                   NCU - No current Usage
 */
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
                            * Value Range: USER_AAL2, USER_AAL5, USER_UNKNOWN, USER_OAM
                            * Important Note:
                            */
  UINT8         qosClass;  /* QOS class
                            * Value Range : 1, 2 or 3
                            * Important Note:
                            */
  UINT8         servType;  /* Type of Service
                            * Value Range : CLASS_CBR, CLASS_RTVBR, CLASS_NRTVBR, CLASS_ABR, CLASS_UBR, CLASS_GFR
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
  UINT32        mbs;       /* Maximum Burst Size (cells)
                            * Value Range :
                            * Important Note:
                            */
  UINT32        cdvt;      /* Cell Delay Variation Tolerance (usec) is Maximum time Atmeng will collect information
                            * at Upstream direction for future send
                            * Value Range (discrete with step 1000) :  1000 -...
                            * Important Note:
                            */
                            /* Traffic counters for particular VC Connection */
  UINT32        NumDSGoodCells; /* DS : Number of all cells transfered from Utopia to PVC queue */
  UINT32        NumDSFrames;    /* DS : Number of Eth Frames sent to CPE by WPE */
  UINT32        NumDSDiscardCells; /* DS : Number of cells discarded due wrong VPI/VCI or fullness of PVC */
  UINT32        NumUSGoodCells; /* NCU US : Number of all cells sent to Utopia */
  UINT32        NumUSFrames;    /* US : Number of Eth Frames transfered to WPE by CPE */

  UCHAR         service[MAX_SERVICE_NAME]; /* Type of Service
                            * Value Range : "cbr","rtvbr","nrtvbr","ubr"
                            * Important Note:
                            */
  UCHAR         usrconntype[MAX_USER_TYPE_NAME]; /* User type of connection
                            * Value Range : "aal2", "aal5"
                            * Important Note:
                            */
  INT32         module;
  INT8          encap;
  CHAR          ifname[8];
  UINT32        ipaddr;

} atmConfigLS, AtmConfigIpc_t;


/* Iterator for VC Connections Listing */
typedef struct
{
   UINT32   ptr2VCConnList;    /* Address of 1-st Connection of List ( ACTIVE or NOT) */
   UINT32   ptr2LastVCConn;    /* Address of Last Connection of List ( ACTIVE or NOT) */
   UINT32   ptr2CurrVCConn;    /* Address of Current ACTIVE Connection of List */
} atmIterVCConnLS;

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
  UINT32  PVCRx;                /* DS : Number of AAL5 and AAL2 cells sent to Mbuf or Cbuff */
  UINT32  IPCRx;                /* DS : Number of ETH Frames sent to CPE by WPE */
/* 2- Transmit direction */
  UINT32  UBRTx;                /* Number of ATM Cells sent to UTOPIA */
  UINT32  NumMbufsProcessed;    /* US : Number mbufs CPE provided to WPE */

  UINT32  NumInvalidLenErr;     /* DS : Error : Wrong length of AAL5 rx frame */
  UINT32  NumCRCErrFrames;      /* DS : Error : Number of IP frames from WPE to CPE dropped due to CRC error */

  UINT32  NumMbufsDropped;      /* US : Error : Number of times we received packets from CPE
                                 * that we can't handle due fullness of UBR queue */

  UINT32  NumOutBytes;          /* US : Num bytes sent to UTOPIA */
  UINT32  NumOutPackets;        /* US: Num successfully sent packets to UTOPIA*/
  UINT32  NumOutErrors;         /* US: Num errors at US datapath */

  UINT32  NumInBytes;           /* DS : Num bytes received from UTOPIA */
  UINT32  NumInPackets;         /* DS: Num successfully sent packets to CPE */
  UINT32  NumInErrors;          /* DS: Num errors at DS datapath */

} atmStatsLS;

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
   UINT32 ulLoopbackTime;  /* Output : time taken for loopback in msec
                            * Value Range: "PLT_F5_SEG" or "PLT_F5_ETE"
                            * Important Note:
                            */
   UCHAR  ucLLID[16];      /* Loopback location ID
                            * Value Range: 0x0000000000000000..0xFFFFFFFFFFFFFFFF
                            * Default Value : 0xFFFFFFFFFFFFFFFF
                            * Important Note:
                            */
   UCHAR ucOAMFlowTypeName[MAX_OAMFLOW_NAME]; /* OAM flow type
                            * Value Range: "seg", "ete"
                            * Important Note:
                            */
   UCHAR ucLLIDString[MAX_LLID_STRING+1]; /* Input string with possible Loopback location ID info
                            * Value Range: 0x0000000000000000..0xFFFFFFFFFFFFFFFF
                            * Default Value : 0xFFFFFFFFFFFFFFFF
                            * Important Note:
                            */
} atmOamRequestLS;

/****** Declarations of API Functions ******/

/******* atmStartListVCConn ***************************************************
 * Purpose : Initiate Iterator to VC Connection List
 * Input Parameters : 1. Address of Iterator
 * Fields of atmIterVCConnLS
 *   Used     : NONE
 *   Optional : NONE
 * Output :  Initiated Iterator structure
 * Return :  SUCCESS - If any connection defined
 *           FAILURE - No VC connections
 * Important Notes :
******** atmStartListVCConn **************************************************/
INT16     atmStartListVCConn ( atmIterVCConnLS  *iter);


/******* atmNextVCConn ********************************************************
 * Purpose : Get Next Active VC Connection information
 * Input Parameters : 1. Address of Iterator
 *                    2. Pointer to preallocated VC Connection Structure
 * Fields of atmIterVCConnLS
 *   Used     : NONE
 *   Optional : NONE
 * Output :  Filled VC Connection structure
 * Return :  SUCCESS - Next VC Connection found;
 *           FAILURE - No VC connection
 * Important Notes :
******** atmNextVCConn *******************************************************/
INT16   atmNextVCConn ( atmIterVCConnLS *iter, atmConfigLS  *ptr2VCConn);


/******* atmSetVCConn *********************************************************
 * Purpose : Add new VC Connection
 * Input Parameters : 1. Pointer to VC Connection Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmConfigLS
 *   Used     : vpi, vci, servType, usrType
 *   Optional : pcr, scr, mbs, cdvt
 * Output :  In FAILURE case Error message
 * Return :  SUCCESS - VC Connection had been added;
 *           FAILURE - Problem with VC Connection addition
 * Important Notes :
******** atmSetVCConn ********************************************************/
INT16   atmSetVCConn ( atmConfigLS  *ptr2VCConn, UCHAR paucAtmMessage[NM_API_MESS_LEN]);


/******* atmDeleteVCConn ******************************************************
 * Purpose : Delete existing VC Connection
 * Input Parameters : 1. Pointer to VC Connection Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmConfigLS
 *   Used     : vpi, vci
 *   Optional : NONE
 * Output :  In FAILURE case Error message
 * Return :  SUCCESS - VC Connection had been deleted;
 *           FAILURE - No Specific connection found
 * Important Notes :
******** atmDeleteVCConn *****************************************************/
INT16   atmDeleteVCConn ( atmConfigLS   *ptr2VCConn, UCHAR paucAtmMessage[NM_API_MESS_LEN]);


/******* atmGetStatistics *****************************************************
 * Purpose : Provide access to ATM Statistics
 * Input Parameters : 1. Pointer to preallocated ATM Statistics Structure
 *                    2. Pointer to AtmMessage
 * Output :  Filled PVCRx,IPCRx, UBRTx, NumMbufsProcessed, NumInvalidLenErr,NumCRCErrFrames,NumMbufsDropped
 * Return :  SUCCESS
 * Important Notes :
******** atmGetStatistics ****************************************************/
INT16   atmGetStatistics( atmStatsLS  *lsAtmCounters, UCHAR paucAtmMessage[NM_API_MESS_LEN]);


/******* atmInitiateF5OAMLoopback *********************************************
 * Purpose : Initiate OAM F5 Loopback from RT and get result of it
 * Input Parameters : 1. Pointer to preallocated OAM Request Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmOamRequestLS
 *   Used     : vpi, vci, ulOAMFlowType
 *   Optional : ucLLID
 * Output :  SUCCESS - Filled Loopbacktime
 * Return :  SUCCESS - ATmMessage with Loopbacktime
 *           FAILURE - Error message
 * Important Notes :
******** atmInitiateF5OAMLoopback ********************************************/
INT16   atmInitiateF5OAMLoopback( atmOamRequestLS *lsOAMRequest, UCHAR paucAtmMessage[NM_API_MESS_LEN]);

INT16 atmEndListVCConn(atmIterVCConnLS *iter);


/******* atmGetVCConnStatistics ***********************************************
 * Purpose : Provide access to ATM Statistics for specific VC Connection
 * Input Parameters : 1. Pointer to preallocated VC Connection Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmConfigLS
 *   Used     : vpi, vci
 *   Optional : NONE
 * Output :  SUCCESS - Filled NumDSGoodCells, NumDSFrames, NumDSDiscardCells, NumUSGoodCells, NumUSFrames
 *           FAILURE - Error message
 * Return :  SUCCESS - VC Connection had been found;
 *                     Possible to Extract VC Connection Statistic
 *           FAILURE - No Specific connection found
 * Important Notes :
******** atmGetVCConnStatistics **********************************************/
INT16   atmGetVCConnStatistics( atmConfigLS  *ptr2VCConn, UCHAR paucAtmMessage[NM_API_MESS_LEN]);


// Auxiliary functions for Net Management API for ATM Configuration

/******* atmCheckConnAlready **************************************************
 * Purpose : Find if specific VC Connection exists Already
 * Input Parameters : 1. Pointer to VC Connection Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmConfigLS
 *   Used     : vpi, vci
 *   Optional : NONE
 * Output :  SUCCESS - Fill all elements of structure + Message that connection is defined already
 *           FAILURE - Message that connection not found
 * Return :  SUCCESS - VC Connection had been found
 *           FAILURE - No Specific connection found
 * Important Notes :
******** atmCheckConnAlready **************************************************/
INT16   atmCheckConnAlready( atmConfigLS    *ptr2AskedVCConn, UCHAR paucAtmMessage[NM_API_MESS_LEN] );

/******* validateTrafficConfig **************************************************
 * Purpose : Validate all parameters
 * Input Parameters : 1. Pointer to VC Connection Structure
 *                    2. Pointer to AtmMessage
 * Fields of atmConfigLS
 *   Used     : vpi, vci, pcr, scr, mbs, cdvt
 *   Optional : NONE
 * Return :  SUCCESS - All parameters are valid
 *           FAILURE - Any parameter isn't valid
 * Important Notes :
******** validateTrafficConfig **************************************************/
INT16 validateTrafficConfig( atmConfigLS    *ptr2VCConn, UCHAR paucAtmMessage[NM_API_MESS_LEN] );


///// TEMPORARY TEMPORARYTEMPORARYTEMPORARYTEMPORARY UNTIL NMAPI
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

} AtmCounters_t,  *pAtmCounters_t;

#endif              // _ATMLIB_H_
