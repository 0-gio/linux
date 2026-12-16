#ifndef TXV32_H
#define TXV32_H
/*---------------------------------------------------------------*\
*
*   MODUL	txv32.h
*
*   Created	:   22.01.1998	by  mb
*   Last Change :   00.00.1992	by  ...
*
\*---------------------------------------------------------------*/

/*---------------------------------------------------------- Prototypen -----*/
static int    TxV32_Scram	 ( MODEMS *ax, TXFILTER *t, int sex ) ;
static int    TxABCD		 ( MODEMS *ax, TXFILTER *t,int x);
static void   TxSetBaudRate	 ( MODEMS *ax, TXFILTER *t);
static int    ScramblerV32	 ( int Initiator,TXFILTER *t,unsigned int six, int bitanz);

/*------------------------------------------------------------- Defines -----*/
#define _Signal_A 0
#define _Signal_B 1
#define _Signal_C 2
#define _Signal_D 3

/*---------------------------------------------------------------------------*\
	       Signalnummer ----> ABCD Konvertierung fÅr 4800 Baud
\*---------------------------------------------------------------------------*/
static int DiffSig48[4][4] = {	_Signal_B,_Signal_C,_Signal_A,_Signal_D
			,_Signal_A,_Signal_B,_Signal_D,_Signal_C
			,_Signal_C,_Signal_D,_Signal_B,_Signal_A
			,_Signal_D,_Signal_A,_Signal_C,_Signal_B } ;

/*---------------------------------------------------------------------------*\
  Differential Quadrant Coding Tabelle fÅr QuamCodierung (4800 . 9600 bps)
\*---------------------------------------------------------------------------*/
static	int	DIFFC_Quam[4][4] =
{
/* inp | prev - out */
/* 1 2 | 1 2  - 1 2 */
/*-----+------------*/
/* 0 0 | 0 0  - 0 0 */	0x1,
/* 0 0 | 0 1  - 0 1 */	0x3,
/* 0 0 | 1 0  - 1 0 */	0x0,
/* 0 0 | 1 1  - 1 1 */	0x2,

/* 0 1 | 0 0  - 0 1 */	0x0,
/* 0 1 | 0 1  - 0 0 */	0x1,
/* 0 1 | 1 0  - 1 1 */	0x2,
/* 0 1 | 1 1  - 1 0 */	0x3,

/* 1 0 | 0 0  - 1 0 */	0x3,
/* 1 0 | 0 1  - 1 1 */	0x2,
/* 1 0 | 1 0  - 0 1 */	0x1,
/* 1 0 | 1 1  - 0 0 */	0x0,

/* 1 1 | 0 0  - 1 1 */	0x2,
/* 1 1 | 0 1  - 1 0 */	0x0,
/* 1 1 | 1 0  - 0 0 */	0x3,
/* 1 1 | 1 1  - 0 1 */	0x1,
};

/*---------------------------------------------------------------------------*\
  Differential Quadrant Coding Tabelle fÅr TrellisCodierung (7200 -14400 bps)
\*----------------------------------------------------------------------------*/
static	int	DIFFC[16] =
{
/* inp | prev - out */
/* 1 2 | 1 2  - 1 2 */
/*-----+------------*/
/* 0 0 | 0 0  - 0 0 */	0x0,
/* 0 0 | 0 1  - 0 1 */	0x1,
/* 0 0 | 1 0  - 1 0 */	0x2,
/* 0 0 | 1 1  - 1 1 */	0x3,

/* 0 1 | 0 0  - 0 1 */	0x1,
/* 0 1 | 0 1  - 0 0 */	0x0,
/* 0 1 | 1 0  - 1 1 */	0x3,
/* 0 1 | 1 1  - 1 0 */	0x2,

/* 1 0 | 0 0  - 1 0 */	0x2,
/* 1 0 | 0 1  - 1 1 */	0x3,
/* 1 0 | 1 0  - 0 1 */	0x1,
/* 1 0 | 1 1  - 0 0 */	0x0,

/* 1 1 | 0 0  - 1 1 */	0x3,
/* 1 1 | 0 1  - 1 0 */	0x2,
/* 1 1 | 1 0  - 0 0 */	0x0,
/* 1 1 | 1 1  - 0 1 */	0x1,
};
#endif

