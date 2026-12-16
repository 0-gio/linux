/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * File Name     : oamgdef.h
 * Author        : Sathesh Babu E., Neelima A.
 * Info          : This file consists OAM module data structures and variables
 *                  definitions.
 */
#ifndef _OAMGDEF_H_
#define _OAMGDEF_H_


//RVRV + TEMPORARY
#include <atmeng/atmlib.h>
#include <atmeng/atmlibint.h>

#define MAX_CHANNELS   64
#define OAMCELL_SIZE   48
#define TIMER_1SEC     1000
#define TIMER_2_5SEC   2500
#define TIMER_3_5SEC   3500
#define TIMER_5SEC     5000
#define TIMER_6SEC     6000
#define TIMER1         5000
#define TIMER2         2000
#define TIMER3         5000
#define CPID_SIZE      16

#define FAULT	       0x01
#define ACT_DEACT      0x08

#define AIS_FUNC_TYPE  0x00
#define RDI_FUNC_TYPE  0x01
#define CC_FUNC_TYPE   0x04
#define LB_FUNC_TYPE   0x08

#define LB_INDICATION  0x01

#define ACT_FPMBR      0x00
#define ACT_CC         0x01
#define ACT_FPM        0x02

#define ACTIVATE       1
#define ACT_CON        2
#define ACT_REQ_DEN    3
#define DEACTIVATE     5
#define DEACT_CON      6

#define AIS            0
#define RDI            1
#define CC             2
#define LB             3
#define READY          4
#define WAIT_ACT_CON   5
#define WAIT_ACT_RES   6
#define WAIT_DEACT_CON 7
#define OAM_ACTIVE         8

#define SOURCE         0
#define SINK           1

#define CLEAR          0
#define SET            1

#define KO             0
#define OAMOK          1

#define COUNTER1       3
#define COUNTER2       3

#define DEFAULT_DOA    0
#define BA_DOA         1
#define AB_DOA         2
#define ABA_DOA        3

#define BLK_UNUSED     0
#define BLK_32768      7
#define BLK_16384      11
#define BLK_8192       3
#define BLK_4096       5
#define BLK_2048       9
#define BLK_1024       1
#define BLK_512        2
#define BLK_256        4
#define BLK_128        8

#define PLT_F4_SEG     0x30
#define PLT_F4_ETE     0x40
#define PLT_F5_SEG     0x04
#define PLT_F5_ETE     0x05

#define ZERO           0
#define PRESET        -1
/* Used by ipc to indicated wpe about oam cli */
#define OAM_LOOPBACK   1
#define OAM_ACT        2
#define OAM_AIS        3
#define OAM_SET        4

typedef struct Par
{
    UCHAR   ucFuncType;     /*OAM function type i.e fault,performance and ACT */
    UCHAR   ucCorrTag;      /* Correlation tag */
    UCHAR   ucDOA;          /* Direction of action */
    UCHAR   ucABBlkSz;      /* PM Block size A to B */
    UCHAR   ucBABlkSz;      /* PM Block size B to A */
}OAMActDeactPar_t;

typedef struct statistics
{
    UINT32  ulInCountAIS;    /* Counts number of AIS cells came at
                                ingress point*/
    UINT32  ulOutCountAIS;   /* Counts number of AIS cells went out the
                                egress point*/
}Statistics_t;


typedef struct
{
  UINT16 vpi;
  UINT16 vci;
  UCHAR  ucPLT;
} oamConnInfo_t;



typedef struct OAMCntl
{
    UCHAR   ucPLT;          /* Payload type associated with a connection*/
    INT32   lAIS_1_Tid;     /* 1 Second AIS timer ID */
    INT32   lAIS_2_5_Tid;   /* 2.5 Seconds AIS timer ID */
    INT32   lRDI_1_Tid;     /* 1 Second RDI timer ID */
    INT32   lRDI_2_5_Tid;   /* 2.5 Seconds RDI timer ID */
    INT32   lCC_1_Tid;      /* 1 Second CC timer ID */
    INT32   lLB_6_Tid;      /* 6 Second LB timer ID */
    INT32   lLB_5_Tid;      /* 5 Second LB timer ID */
    INT32   lUC_3_5_Tid;    /* 3.5 Seconds User cell timer ID */
    INT32   lTimerId1;      /* Timer ID is for wait_active_confirm state */
    INT32   lTimerId2;      /* Timer ID is for wait_active_response state */
    INT32   lTimerId3;      /* Timer ID is for wait_deactive_confirm state */
    UINT16  uiState;        /* This contains the bits pertaining to each
                               and every state */
    UINT16  uiCounter1;     /* Counter used in wait_active_confirm state */
    UINT16  uiCounter2;     /* Counter used in wait_deactive_confirm state */
    UINT32  ulCorrTag;      /* Correlation Tag used in LB cell */
    INT32   lTimeLBSent;    /* time (in ms) when a LB cell is sent */
    UCHAR   ucActCorrTag;   /* Correlation Tag used in Activation/Deactivation */
    OAMActDeactPar_t OAMActParm;
#if defined(IS_NETPRO) && (IS_NETPRO)
    UINT8   vpi;            /* VPI */
    UINT16  vci;            /* VCI */
    UINT16  phy;            /* Phy */
#else
    struct atmdesctable *pATMDesc;  /* Pointer to ATM descriptor structure */
#endif
    Statistics_t Statistics;/* Collects the statistics */
    atmOamRequestGS* pOAMReq;  /* pointer to request structure from CLI/Http */
}OAMCntlBlk_t;


//UCHAR gaucCPID[CPID_SIZE];


#endif
