
/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2006 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation version 2 of the License.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
\*------------------------------------------------------------------------------------------*/
#ifndef _CPMAC_PRIORITY_H
#define _CPMAC_PRIORITY_H

#define CPPHY_PRIO_QUEUES 3

typedef struct {
  unsigned int HNext;
  unsigned int BufPtr;
  unsigned int Off_BLen;
  unsigned int mode;
  volatile void *Next;
  volatile struct sk_buff *skb;
  unsigned int start_time;
} cpphy_tcb_t;

typedef struct {
  volatile unsigned int Free;
  unsigned int MaxSize;
  volatile unsigned int DMAFree;
  unsigned int Pause;
  unsigned int PauseInit;
  volatile cpphy_tcb_t *First;
  volatile cpphy_tcb_t *Last;
} cpphy_tcb_queue_t;

typedef struct {
  unsigned int NumberOfPrioQueues;
  cpphy_tcb_queue_t q[CPPHY_PRIO_QUEUES];
} cpphy_tcb_prio_queues_t;

#endif /*--- #ifndef _CPMAC_PRIORITY_H ---*/

