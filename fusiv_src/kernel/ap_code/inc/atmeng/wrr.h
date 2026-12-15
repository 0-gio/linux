/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *      File Name : wrrutil.c
 *        Created : Oct-23-2000  Ramana Yarlagadda
 *  Last modified : Nov-10-2000  Ramana Yarlagadda
 *
 *  Info          : Traffic Management.
 */
//RVRV-#define   MAX_CLASSES_SUPPORTED     4  /* CBR, rt-VBR, nrt-VBR and UBR    */
#define   MAX_CLASSES_SUPPORTED     8  /* started from 2 : CBR, rt-VBR, nrt-VBR and UBR    */
#if defined(IS_NETPRO) && (IS_NETPRO)
//#define   MAX_CONNS_SUPPORTED      64  /* Number of connections supported; */
#define   MAX_CONNS_SUPPORTED      MAX_VCC   /* Number of connections supported; */
#else
#define   MAX_CONNS_SUPPORTED      10  /* Number of connections supported; */
#endif
                                       /* should be 32 */
#define   MAX_FIFO_Q_SIZE         800  /* Incoming Q Size                 */
#define   NUM_CONNS_NOT_INITIALIZED     0xC0C0C0C0

#if !(defined(IS_NETPRO) && (IS_NETPRO))
  /*
   * some error numbers are defined as followed ... it will be good if we can
   * put all the error numbers in a single file
   */
#define   CLASS_INVALID            -1
#define   CLASS_NOT_SUPPORTED      -2
#define   BW_NOT_AVAILABLE         -3


#define   BW_OUT_CELLS          28981  /* @12mpbs # of out going cells */
#define   BW_IN_CELLS            1932  /* @800kbps # of incoming cells */


  /*
   * The total bandwidth is devided into 32kbps slots. And that is the
   * granularity that the software supports.  And so the bandwidth is
   * allocated in multiples of 32kbp slots only
   * In the cuurent implementation the traffic scheduler is scheduled
   * for every ONE msec. Considering one slot(of 32kbps), cell can be
   * sent out for every 13msecs.
   */
#define   SCHED_TIME                1  /* shecdule time in milli secs */
#define   CELLS_IN_SLOT            77  /* No of cells in a slot /sec  */
#define   CELLS_PER_SEC         28981  /* no of cells/sec at 12mbps   */
#define   WRR_CNTR                 13  /* cntr for 32kbps slot        */


  /*
   * When the traffic scheduler runs for every 1msec, it can pump out
   * at most 118 cells (50 Mbps).
   */
#define   NUM_DELIVER_CELLS         4  /* 4000 cells/s max upstream;
                                        * change this value for higher rate */
#define   NUM_TAKE_CELLS           29


   /*
    * This structure is used to hold the information required by the
    *
    */
typedef struct wrrconn
{
  UCHAR      *pAtmHdr;        /* pointer to pre-calculated ATM header */
  UCHAR      *pAtmHdrAal5EOF; /* pointer to pre-calculated ATM header
							   * (AAL5 end-of-frame)*/
  FastCirQueue_t *pQ;
  BOOL       bPSCR;        /* is at PCT or SCR? */
                           /* values at Peak cell rate */
  UINT16     uiPQuota;
  UINT8      ucPRemain;
                           /* Values at sustain cell rate */
  UINT16     uiSQuota;
  UINT8      ucSRemain;
  UINT16     uiMaxBurst;   /* Max burst in no of cells */
  UINT8      ucToServe;
  BOOL       bCanSend;
  struct wrrconn *pNext;
  struct wrrconn *pPrev;
}WrrConn_t;

typedef struct classt
{
  UINT32         ulBWinC;
  UINT16         uiSlots;  /* Slots allocated for this class */
  WrrConn_t     *pConns;   /* Linked list of connections     */
  UINT8          ucClass;  /* Service Type                   */
  UINT8          bInUse;
  struct classt *pNext;
}Class_t;

  /*
   * This structure holds the information regarding the Q and
   * allocated BW for each connection and available Band Width
   *
   */
typedef struct wrrt
{
  UINT32         ulBW;         /* Total BW in no of Cells     */
  UINT32         ulAvailSlots; /* Total no of slots available */
  Class_t       *pClass;       /* list of classes             */
//  CirQueue_t     fifo;
  /* AtmTxQueue_t     fifo;  separate from wrr_t */
  UINT16         uiSchedule;   /* #of cells pumped out by the scheduler */
}Wrr_t;

typedef struct ready
{
  UINT16         uiCount;
  WrrConn_t     *pCon;
  struct ready  *pNext;
}Ready_t;


   /* Utility functions */
INT32       wrrAddClass(Wrr_t  *inWrr, UCHAR  inClass, Class_t *pInClass);
INT32       wrrAddConn(Class_t *pInClass, WrrConn_t *pInConn);
Class_t*    wrrNewClass(UCHAR  ucInClass);
VOID        wrrDeleteClass(UCHAR  ucInClass);
WrrConn_t*  wrrNewConn();
VOID        wrrDeleteConn( Wrr_t *pWrr, UINT32 ulBeFreeElemIndex );

   /* Functions of wrr.c */
INT32  wrrInit (
                 Wrr_t   *pWrr,
                 UINT32   ulInBWinC,
                 UINT32  ulInSlots
                );

INT32  wrrCreateConn(
                      Wrr_t      *pWrr,
                      UINT8       ucInServ,
                      UINT32      ulInPcr,
                      UINT16      uiInMaxBurst,
                      UINT32      ulInScr,
                      FastCirQueue_t  *pQ,
		              UCHAR       *pAtmHdr,
        	          UCHAR       *pAtmHdrAal5EOF,
					  WrrConn_t   *pConn
                     );

VOID   wrrAtWork();

INT32  wrrOAMOut( UINT16 *uiLeftOvers );

INT32  wrrCBROut(
                  Wrr_t     *pWrr,
                  WrrConn_t *pCbrConns,
                  UINT16    *pIOCells
                 );

INT32  wrrRtVbrOut(
                    Wrr_t      *pWrr,
                    WrrConn_t  *pRtVbrConns,
                    UINT16* pIOCells
                  );

INT32   wrrUBROut (
                    Wrr_t     *pWrr,
                    WrrConn_t *pConns,
                    UINT16     uiLeftOvers
                   );

INT32  wrrUBRInOrder (
                       Ready_t  **pHead,
                       Ready_t   *pReady,
                       INT8       index
                      );

INT32  wrrChkCAC (
                   Wrr_t       *pInWrr,
                   Class_t     *pInClass,
                   WrrConn_t   *pInConn,
                   UINT8        ucInCls,
                   UINT16       uiInCdvt,
                   UINT32       ulInPcr,
                   UINT32       ulInScr
                  );
INT32  wrrPump(Wrr_t *pWrr, Ready_t *pHead, UINT16 *pLeftOvers);

VOID   initZeroClasses();

VOID   utopiaSend();
#endif
