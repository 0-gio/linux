/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 *      File name: atm.h
 *         Author: Andy Chong
 *        Created: Oct-13-2000
 *  Last modified: Apr-12-2001  Andy Chong
 *
 */

#include <atmeng/atmlib.h>
#include <atmeng/oamgdef.h>

/* Contains pointers to most recently and oldest received mbufs so mbufs
 * received from CPE are freed in order */
typedef struct _mbuf_rec_fifo
{
    struct phmbuf *head;        /* points to oldest mbuf received from CPE */
    struct phmbuf *tail;        /* points to most recently received mbuf */
} mbufReceivedFifo_t;

#define MAX_ATM_TX_Q_SIZE  2510  /* Increase queue size to handle 64000-byte
                                    ping, and 200-user bursts */

/* Circular queue info block */
typedef struct fastcirqueue
{
   UINT32        ulRead;          /* read pointer */
   UINT32        ulWrite;         /* write pointer */
   UINT32        ulTmpCurrRead;   /* temp current read pointer */
   UINT32        ulTmpCurrWrite;  /* temp current write pointer */
   UINT32        ulMaxQueueSize;  /* max circular queue size */
   /* UINT32        MbufsCnt2Free;  Number of Mbufs to be free after UTP intrpt */
   mbufReceivedFifo_t MbufsToFreeList;   /* linked-list of mbufs to be freed */
   /* Bit number 27 presents if this Cell is Last in the Frame */
   UINT32 /*Payload_t*/     PayloadAddr[MAX_ATM_TX_Q_SIZE]; /* circular queue */
} FastCirQueue_t;
