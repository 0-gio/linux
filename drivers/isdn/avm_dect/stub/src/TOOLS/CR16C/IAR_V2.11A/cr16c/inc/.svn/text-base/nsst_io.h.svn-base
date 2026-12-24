#ifndef IO_H_INCLUDED
#define IO_H_INCLUDED
/*
 *-----------------------------------------------------------------------------
 *                    NNN
 *           NN     N   NN
 *         NNNNN   N    NNN
 *        NNNNNNN       NNN      N a t i o n a l
 *       NNNN NNNN     NNNN
 *      NNNN   NNNN   NNNN     S e m i c o n d u c t o r   B. V.   (S i t e l)
 *     NNNN     NNNN NNNN
 *     NNN       NNNNNNN     T h e   N e t h e r l a n d s
 *     NNN    N   NNNNN
 *      NNN  N     NN
 *        NNN
 *
 * (C) Copyright National Semiconductor B.V., unpublished work.
 * This computer program includes Confidential, Proprietary Information and
 * is a Trade Secret of National Semiconductor B.V.
 * All use, disclosure, and/or reproduction is prohibited unless authorized
 * in writing. All Rights Reserved.
 *
 *
 * $Workfile$
 * Purpose:		IO and memory map selector
 * Created:		12-12-2000
 * By:			G. Wolters
 * Country:		The Netherlands
 *
 * $Revision: 1.8 $
 *	
 *    V0.2/HS/28-sep-04 : Added for SC14451:
 *                            #elif defined SC14451
 *                              #include "ns14451.h"
 *                              #include "simul451.h"
 *                           //   #message "Building target for SC14451"
 *    V0.1/HS/26-sep-04 : Copied from 470 'nsst_io.h' and added for SC14451:
 *                          #include "simul470.h"
 * $Author: Mikael $		GW
 */

typedef unsigned char      BYTE;
typedef unsigned short     WORD;
typedef unsigned long int  DWORD;
typedef enum
{
    FALSE  = 0,
    TRUE   = 1
} BOOLEAN, BOOL;

#ifdef IAR
#define  __far
#define inline	
#endif

#ifndef NULL
#define NULL (BYTE*)(-1)
#endif

#if defined SC14408
   #include "ns14408.h"
//   #message "Building target for SC14408"
#elif defined SC14428
   #include "ns14428.h"
//   #message "Building target for SC14428"
#elif defined SC14429
   #include "ns14429.h"
//   #message "Building target for SC14429"
#elif defined SC14430
   #include "ns14430.h"
//   #message "Building target for SC14430"
#elif defined SC14434
   #include "ns14434.h"
//   #message "Building target for SC14434"
#elif defined SC14438
   #include "ns14438.h"
//   #message "Building target for SC14438"
#elif defined SC14470
   #include "nsl4470.h"
//   #message "Building target for SC14470"
#elif defined SC14451
   #include "ns14451.h"
//   #message "Building target for SC14451"
#else
#error NO device IO include file
#endif

#endif
