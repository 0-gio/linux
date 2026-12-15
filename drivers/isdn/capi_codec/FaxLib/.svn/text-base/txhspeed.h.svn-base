#ifndef TXHSPEED_H
#define TXHSPEED_H

/*=====================================================================*\
\*=====================================================================*/
typedef struct	tt
{
	unsigned int	magic;
	short	t[ 80 ][ 15 ][ 16 ];
}  T96TAB;

typedef struct	t14400
{
	unsigned int	magic;
	int	T[16][4][2][132];
}  T14TAB;

/*---------------------------------------------------------------------*/
void NOEXPORT generateTXv29Tab	( T3x *tp );
void NOEXPORT generateTXv17Tab	( T3x *tp );
#define txHighInit(a) { memset( &a->ms.txh, 0, sizeof( TXHSPEED ) );	/*tp->cModemTXBusy = 1;*/ }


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

#define MAGIC_29	0x839abd32
#define MAGIC_14	0x13df39a0

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#if 0
#define MAXINDEX		80
#define MAXIND14		40
#endif

#endif
