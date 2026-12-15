#ifndef RXV32_H
#define RXV32_H

/*-----  Sigthresholds immer in int-----*/

#define _SIG_THRES_ON  50
#define _SIG_THRES_OFF 30


#define _EqzDelay 12
#define _EqzLen   25

#define TRN_INIT   -1
#define TRN0	    0
#define TRN1	    1
#define TRN2	    2
#define TRN3	    3
#define TRN4	    4
#define TRN5	    5
#define TRN6	    6
#define TRN7	    7
#define TRN8	    8
#define _TRNDUMM     9
#define _DATAPHASE  20

/*---------------------------------------------------------------------------*\
		  Defines fr RX -> TX und umgedreht
\*---------------------------------------------------------------------------*/
/*----------------------------	Initiator Mode -----*/
#define _GOT_V25Signal 1
#define _GOT_ACCA      2
#define _GOT_CAAC      3
#define _GOT_R1Signal  4
#define _GOT_R3Signal  5
#define _GOT_E3Signal  6

#define _SendeAAACC    7
#define _SendeR2       8
#define _SendeDATA     9


/*------------------------------  Answer Mode -----*/
#define _GOT_R2Signal	10
#define _GOT_E2Signal	11
#define _GOT_AA_Retrain 12
#define _GOT_AAA	13
#define _GOT_AAACC	14
#define _GOT_CC_OFF	15
#define _SearchV32	16
#define _GOT_V32sigANS	17

#define _SendeACCA     18
#define _SendeTRN1     19
#define _SendeTRN2     20
#define _SendeR1       21
#define _SendeNIX      22
#define _SendeV32ANS   23
#define _SendeR3       24
#define _SendeE3       25

/*----------------------------------------------------------------------------*/
#define _SendeR4      26
#define _GOT_FastRetrainInitiator    27
#define _GOT_R4       28
#define _GOT_E4       29
#define _GOT_FastRetrainAnswer	  30
#define _GOT_R5       31
#define _GOT_E5       32


/*-------------------------------------------------- Prototypen (V.32) -------*/
void	TxV32_ACCA		(MODEMS *ax);
void	TxV32_AAACC		(MODEMS *ax);
void	TxV32Train		(MODEMS *ax);
void	TxV32Data		(MODEMS *ax);
void	TxV32init		(MODEMS *ax);
void	TxV32FastFallBackCaller (MODEMS *ax);

void	RxV32init      (MODEMS *ax);
void	RxV32Training  (MODEMS *ax,unsigned char *fifo,int fifolen);
void	RxV32_ACCA     (MODEMS *ax,unsigned char *fifo,int fifolen);
void	RxV32_AAACC    (MODEMS *ax, unsigned char *fifo,int fifolen);
void	RxV32TrainEcho (MODEMS *ax,unsigned char *fifo,int fifolen);

void	TestACCA(RXV32 *r) ;

unsigned short getRateR(int BaudRate);

#endif
