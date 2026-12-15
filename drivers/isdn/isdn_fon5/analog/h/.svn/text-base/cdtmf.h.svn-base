/*=====================================================================*\
\*=====================================================================*/
#ifndef DTMF_H
#define DTMF_H
#if defined( RD_FRITZ )
#ifndef RD_LINUX
#pragma warning(disable:4711)
#endif
#endif

#include "analog.h"

/*----- RXDTMF.C ------------------------------------------------------*/
void	rxDTMFinitALL	( void );
void	rxDTMFinit		( int bKanal, int aLaw, int deleteSamples  );
void	rxDTMF			( int bKanal, unsigned char *rxbuf );

/*----- TXDTMF.C ------------------------------------------------------*/
void	txDTMFinitALL	( void );
void	txDTMFinit	( int bKanal, int aLaw );
int		txDTMF		( int bKanal, int ToneDuration,  int GapDuration,
					  unsigned char *Chars, int len );

/*---------------------------------------------------------------------*/


#endif
