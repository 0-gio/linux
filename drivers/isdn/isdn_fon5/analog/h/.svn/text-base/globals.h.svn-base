/*=====================================================================*\
\*=====================================================================*/
#ifndef GLOBALS_H
#define GLOBALS_H

void	*CA_MALLOC	( unsigned a);
void	*CA_FREE	( void *a);

#ifdef RD_FRITZ
#ifndef RD_LINUX 
#pragma warning(disable:4711)
#endif
#endif

/*-----  fifosize muss n*32 sein !!!! (mb)-*/
#ifdef RD_FRITZ
#define RD_MAX_FIFO_SIZE 512 
#else
#ifdef RD_B1
#define RD_MAX_FIFO_SIZE 32 
#else
#define RD_MAX_FIFO_SIZE 128 
#endif
#endif

#if defined( T1 )
#define MAX_CHANNELS	 30	/* Maximale Anzahl B-Kanäle	       */
#elif  defined( ARM_CC )
#define MAX_CHANNELS	 8
#elif defined( FAXGSM )
#define MAX_CHANNELS	 1
#else
#ifdef RD_LINUX
#if defined(__AR7__)
#include "bconsts.h"
#define MAX_CHANNELS	 B_MAXCHANNEL
#else
#define MAX_CHANNELS	 10
#endif
#else
#define MAX_CHANNELS	 2
#endif
#endif

extern int nFIFOSIZE;
int	FAXisHardWorking	( void );
#endif
