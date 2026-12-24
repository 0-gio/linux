#ifndef ECHOK_H_INCLUDED
#define ECHOK_H_INCLUDED

#include "ec_common.h"
#include "ec_types.h"

enum
{
	rst_keepCoefs	 	= RST_KEEP_COEFS,			// reset ohne neue koeffizienten
	rst_complete 		= RST_COMPLETE,				// reset mit komplett neuem training
	rst_delayBufferOnly = RST_DELAY_BUFFER_ONLY,	// nur delaybuffer initialisieren (z.b. xdus), ced status bleibt erhalten !
	rst_coefsOnly 		= RST_COEFS_ONLY			// nur koeffizienten auf null setzen
};




#define ISDN_DELAY            ( 0  +   64)

#if TEST_WNLMS
#	define ANALOG_DELAY   	128				// for WNLMS
#else
#	define ANALOG_DELAY		(20  +   64)	// for FMLS
#endif
#define ANALOG_DELAY_16KHZ	(20  +   64)

#if defined(__TMS320C55X__)
	void 	C55_SendFilterCoefsToMIPS( 				unsigned int bKanal, unsigned int CodecChannel);
#elif defined(__KERNEL__) || defined(MAINTEST) && MIPS_OUTPUT_FILTER_COEFS_C55
	void 	PrintFilterCoefs_C55(	unsigned int codecChannel, unsigned short *pEC_DSP_src_us, unsigned int size_in_short, unsigned short bDSPIsC55, unsigned short bDSPIsBigEndian );
#else
#endif

void PrintFilterCoefs( unsigned int bKanal, unsigned short codecChannel );



/*--------------------------------------------------------------------------*\
	Reset=0 : Reset ohne neue koeffizienten
	Reset=1 : Reset mit komplett neuem Training
	Reset=2 : nur Delaybuffer initialisieren (z.B. XDUs),
	          CED status bleibt erhalten !

    bUseG711Quant=0 : SLIC/ISDN
    bUseG711Quant=1 : POTS

    verodert: bUseG711Quant=2: G711-Quelle (ISDN bzw. Loesungen mit G711 Daten)
\*--------------------------------------------------------------------------*/
void EC_AsyncReset(
	unsigned int bKanal,
	unsigned short codecChannel,
	unsigned int Reset,
	int Delay,
	unsigned int bUseG711Quant
);

int EC_InitOneInstance_FLMS( unsigned short bKanal );

int EC_Init( void );

void EC_Reset(
	unsigned int bKanal,
	unsigned short 	codecChannel,
	unsigned int Reset,
	int Delay,
	unsigned int bUseG711Quant
);

void EC_TxToAnalogEx(
	unsigned int bKanal,
	const tSample *src,
	const tSample *src2,
	int src_incr,
	unsigned int len
);

int EC_RxFromAnalogEx(
	unsigned int bKanal,
	const tSample *src,
	const tSample *src2,
    int src_incr,
	tSample *dst,
	tSample *dst2,
    int dst_incr,
	unsigned int len
);

/*
	\param violation  1=XDU  2=OVERRUN else 0
*/
void EC_Violation(unsigned int bKanal, unsigned int violation);

#endif /* ECHOK_H_INCLUDED */
