/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_base.h                             */
/* Protocol: v34                                */
/* Author: Vladimir Mints                       */
/* Comment: v34 data base                       */
/*                                              */
/************************************************/

#ifndef __v34_base__
#define __v34_base__

#include "vxx_type.h"

#if 0
/*Re,Im coordinates table*/
extern int const v34_ReCoord[256];
extern int const v34_ImCoord[256];
#endif

 /*PP generator data*/
extern short const PI12_Re[12];      /*possible PP Re values*/
extern short const PI12_Im[12];      /*possible PP Im values*/
extern short const PP_Re[12];        /*possible Rx_PP Re values*/
extern short const PP_Im[12];        /*possible Rx_PP Im values*/
extern card8 const PP_sequence[288]; /*PP*/

 /*L1/L2 data*/
extern short const L1_L2[160];  /*3 periods of L2*/

typedef enum { /*all possible baud rates*/
  baud_2400, baud_2743, baud_2800,
  baud_3000, baud_3200, baud_3429
} v34_baud_rates;

typedef enum { /*all possible bit rates*/
  bit_02400, bit_02600, bit_04800, bit_05000, bit_07200, bit_07400, bit_09600, bit_09800,
  bit_12000, bit_12200, bit_14400, bit_14600, bit_16800, bit_17000, bit_19200, bit_19400,
  bit_21600, bit_21800, bit_24000, bit_24200, bit_26400, bit_26600, bit_28800, bit_29000,
  bit_31200, bit_31400, bit_33600, bit_33800
} v34_bit_rates;

    /*baud rates characteristics*/
extern int const baud_sec[6];         /*bauds per second for each Fs*/
extern int const high_carrier[6];     /*higher carrier in Hz for each Fs*/
extern int const low_carrier[6];      /*lower carrier in Hz for each Fs*/
extern v34_bit_rates const MaxBps[6]; /*max allowed bit rate for each Fs*/
extern v34_bit_rates const MinBps[6]; /*min allowed bit rate for each Fs*/
extern card32 const baud_rate_mask[6];/*bit rate mask (for MP/CP frames) fro each Fs*/

    /*bit rate characteristics*/
extern unsigned const bit_sec[28];         /*v43_bit_rate => bits per second table*/
extern card32 const bit_rate_mask[17];     /*bits_per_second/2400 => rate mask table*/
extern v34_bit_rates const bps_to_std[15]; /*bits_per_second/2400 => v34_bit_rate table*/


#ifndef _NoPack_
#pragma pack(push,1)
#endif

typedef struct { /*v34 signal parameters descriptor*/
  card8  M;   /*shell mapper parameter*/
  card16 L;   /*number of points used*/
  card32 Pav; /*average power at nonlinear enocoder input*/
  card16 Aav; /*average amplitude at nonlinear encoder input*/
  card16 Ane; /*average amplitude at nonlinear encoder output*/
} v34_sig_descr;

typedef struct { /*v34 mode descriptor*/
  card8         B;   /*bits per mapping frame*/
  card16        SWP; /*switching pattern*/
  card8         K;   /*shell mapper parameter*/
  v34_sig_descr Ms;  /*min configuration*/
  v34_sig_descr Es;  /*expanded configuration*/
} v34_descr;

extern card16 const v34_J[6];   /*J - data frames per superframe*/
extern card16 const v34_P[6];   /*P - mapping frames per data frame*/
extern card16 const v34_AMP[6]; /*AMP - auxiliary channel multiplexing parameter*/
extern v34_descr const v34_data[6][28];

#ifndef _NoPack_
#pragma pack(pop)
#endif

#endif

