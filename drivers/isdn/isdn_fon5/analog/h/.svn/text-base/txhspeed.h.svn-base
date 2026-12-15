#ifndef TXHSPEED_H
#define TXHSPEED_H
#include "globals.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/
#define AMP	      0x08
#define PHASE0		 1
#define PHASE45 	 0
#define PHASE90 	 2
#define PHASE135	 3
#define PHASE180	 7
#define PHASE225	 6
#define PHASE270	 4
#define PHASE315	 5
#define TRAIN_A       PHASE180		/* 180 Grad Amplitude innen  0-111 */
#define TRAIN_B       PHASE315		/* 315 Grad Amplitude innen  0-101 */
#define TRAIN_C       PHASE0		/*   0 Grad Amplitude innen  0-001 */
#define TRAIN_D       PHASE135		/* 135 Grad Amplitude innen  0-011 */
#define TRAIN_BA    ( PHASE315 | AMP )	/* 315 Grad Amplitude aussen 1-101 */
#define TRAIN_DA    ( PHASE135 | AMP )	/* 135 Grad Amplitude aussen 1-011 */

/*=====================================================================*\
\*=====================================================================*/
typedef struct	tt
{
	short	t[ 80 ][ 15 ][ 16 ];
}  T96TAB;

typedef struct	t14400
{
	int	T[16][4][2][132];
}  T14TAB;

/*---------------------------------------------------------------------*/
void	gen14400	( T14TAB *t );
int	nround		( int val );

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define MAXINDEX		80
extern	T96TAB *t9;
extern	T14TAB *t14;
#define MAXIND14		40


#endif
