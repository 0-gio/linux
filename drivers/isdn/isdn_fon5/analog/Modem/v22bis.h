/*=====================================================================*\
\*=====================================================================*/
#ifndef V22BIS_H
#define V22BIS_H

#if defined( RD_FRITZ )
#ifndef RD_LINUX
#pragma warning(disable:4115)
#endif
#endif

typedef struct V22BIS
{
	int	EXTENDEDMODE;
	long	txScramBuf;
	long	rxScramBuf;
	int	txMODS;
	int	rxMODS;
	int	TXOLDPH;
	int	SIGMAX;
	int	AGCVAL;
	int	AGCCNT;
	int	AGCACT;
	int	AGCNEU;
	int	SP, CP;
	int	SNCWERT;
	int	carrier;
	int	OLDPHAS;
	int	Zaehler;
	int	restBits;
	int	StopBits;
	int	outByte;
	int	nCarrier;
	int	STATE;
	int	HP[ 17 ];
	long	IQ[ 2 * 25];
	int	ERG1;
	int	zwerte;
	int	lastDib, nS1;
	int	PHI_ERR_SIG, B_ERR_SIG;
	int	BPLL2, BPLL1, PLL2, PLL1;
	int	B_TRESH, P_TRESH;
	int	V22BIS;
	int	aussen;
	int	NUMBITS, MASK;
	int	*nextZwert;
	int	(*KanalFLT)( struct V22BIS *r );
	void	(*trn)	   ( void *vv, int bits );
	void	(*Decoder) ( void *vv );
	void	(*TX_V22 ) ( void *vv, int val );
    /*---------------------------------- zugefuegt von mb wg transmitter ----*/
    int ReTDL[3];
    int ImTDL[3];
    int InterpolStepSample;
    int phi,fc;
} V22BIS;

#endif
