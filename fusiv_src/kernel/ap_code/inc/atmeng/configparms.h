/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info: VPN encapsulation;  config parameters for RIP
 */


#define IF_NAME_SIZE 10
#define MAX_USER_LEN 60  //32    /* Rafiq: earlier it was MAX_LEN */
#define MAX_CONN 32
#define ITS_AAL2_PVC  -1  /* Rafiq: added for bug#527. */

/* VPN encapsulation */
#define MAX_VPNOUI_VALUE 16777215   /* 24 bit max value */ 
#define MAX_VPNID_VALUE  2147483647 /* 32 bit max value */ 
#define CHECK_VPNOUI(x)  ((((x) >= 0) && ((x) < MAX_VPNOUI_VALUE)) ? SUCCESS: FAILURE)
#define CHECK_VPNID(x)   ((((x) >= 0) && ((x) < MAX_VPNID_VALUE)) ? SUCCESS: FAILURE)

typedef struct
{
  UCHAR  aucIfName[IF_NAME_SIZE];
  INT16  uiIfUnit;
  UINT32 uiMTU;
  UINT32 ulIPAddr;
  UINT32 ulNetMask;
  UCHAR ucDhcpEnable;
}ifParms_t;

typedef struct
{
  UCHAR  ucTag;
  unsigned int ulDstIP;
  unsigned int ulGwIP;
  unsigned int ulNetMask;
  UCHAR aucMacAddr[6];
  /*UCHAR  aucIfName[4];*/
  UINT16 uiHopCount; 
}routeTable_t;

typedef struct
{
     INT16 connId;
     UINT16 vpi;
     UINT16 vci;
     BOOL  enable;
     INT16  iDefault; //snaidu 11/02/2002
     INT16  iStatic;   //snaidu 11/02/2002       
     UCHAR ifname[10];
     INT16 ifunit;
     INT16 encap;
     INT16 openmode;
     INT32 timeout;
     UINT32 ulMRU;               /* Maximum Receive Unit, negotiated in LCP */
     UINT32 ulMTU;               /* Maximum Transmission Unit   */
     UINT32 ulAuthProto;         /* Client authenticates to peer using this */
     struct in_addr ipAddr;      /* IP address to be negotiated in IPCP */
     struct in_addr nhpAddr;    //snaidu 11/02/2002 
     INT16  module;             /* Module name (routed bridge, ipoa) */
     UINT32   vpnId;          /* VPN Index */
     UINT32   vpnOUI;         /* VPN Organizationally Unique Identifier */
     CHAR     vpnEnable;      /* If 1 then VPN Encapsulation is enabled */

} sndcpVar_t;

typedef struct
{
     UINT16 vpi;
     UINT16 vci;
     UINT32 ulPktsDropped;
     UINT32 ulPktsRcvd;
     UINT32 ulPktsSent;
     UINT32 ulPktsBridged;
} sndcpStat_t;


/*
   This structure holds interfaces index and the state of the PVC on which it is running. The state of the PVC is updated when an atm PVC of aal5 is created. The index of this array represents PVC id. */

typedef struct 
{
  INT32 ifIndex;
  INT32 pvcState;
  INT32 module;   //MPSP
  CHAR  ifCount;  //MPSP
  struct ifnet *ifp;  
} conn_t;

/* config parameters for RIP */
typedef struct ripConfig_t {
    UINT32 ulTid;
    CHAR  cRIPEnable;
    CHAR  cRIPVersion;
}ripConfig_t;

