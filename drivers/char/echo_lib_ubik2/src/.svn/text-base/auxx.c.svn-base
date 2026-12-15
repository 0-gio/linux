#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "config.h"
#include "ecdebug.h"
#include "ec_output.h"
#include "intecho.h"
#include "auxx.h"

#if SOCKET_SNIFFER
#	include "pcmlink_main.h"
	extern const int	logN_lifeSign;
	static const int	handleFilteredEnInWin		= 3;	// Vorsicht doppelt
	static const int	handleEnergyInWindow		= 4;
#endif

#if CALC_ENERGY_64_SAMPLE_BLOCKS
	static void EnInWin_RingBuf_Reset(	RingBuf * ringBuf );
	static void EnInWin_RingBuf_Add(	RingBuf * ringBuf, unsigned int en );
	static void EnInWin_RingBuf_Calc(	RingBuf * ringBuf );
#endif

#if CALC_ENERGY_64_SAMPLE_BLOCKS
	void EnInWin_Reset( EnergyInWindow * pEnWin )
	{
		pntsn( ResetEnergyInWindow0() );
		memset( pEnWin->cyclicEnergyBuf, 	0, sizeof( pEnWin->cyclicEnergyBuf ) );
		memset( pEnWin->windowedEnergies, 	0, sizeof( pEnWin->windowedEnergies ) );
		pEnWin->iLast	= 0;
		pEnWin->curEn	= 0;
		EnInWin_RingBuf_Reset( &pEnWin->ringBuf );
	}

	void EnInWin_Update( EnergyInWindow * pEnWin, const tReal * pSamples, int nSamples )
	{
		// calculated the power of the signal over 64 samples
		int i;
		EnergyInWindow * 	p		= pEnWin;
		unsigned int *		ceb		= p->cyclicEnergyBuf;
		unsigned int *		wne		= p->windowedEnergies;
		int					j		= p->iLast;

		for( i = 0; i < nSamples; i++ )
		{
			tReal 			x	= pSamples[i];
			unsigned int 	en 	= ( x * (tReal2)x ) >> 5;
			//EC_DBG( ( "x %d en %d ", x, en ) );

			p->curEn	-= ceb[j];		// subtract oldest enery contribution
			p->curEn	+= en;			// add current enery contribution
			ceb[j]		= en;
			wne[j]		= p->curEn;

			EnInWin_RingBuf_Add( &p->ringBuf, p->curEn );

			j++;
			if( j == NSAMPLES_IN_ENERGY_WINDOW )
			{
				j	= 0;
				SNIFF( handleEnergyInWindow, (const tReal *)wne, 2 * NSAMPLES_IN_ENERGY_WINDOW, "sniff write energy in window\n", SNIFF_ENERGY_IN_WINDOW, 1 );
			}
		}
		p->iLast	= j;
	}

	static void EnInWin_RingBuf_Reset(	RingBuf * ringBuf )
	{
		RingBuf *	p	= ringBuf;

		p->iWriteRingBuf	= 0;
		p->iWriteWinEnFilt	= 0;
		memset( p->ringBuf_windowedEnergies, 	0, sizeof( p->ringBuf_windowedEnergies ) );
		memset( p->winEn_Filtered, 				0, sizeof( p->winEn_Filtered ) );
	}

	static void EnInWin_RingBuf_Add( RingBuf * ringBuf, unsigned int en )
	{
		RingBuf *	p	= ringBuf;

		p->ringBuf_windowedEnergies[p->iWriteRingBuf]	= en;

		EnInWin_RingBuf_Calc( p );

		p->iWriteRingBuf++;
		if( p->iWriteRingBuf == NSAMPLES_IN_ENERGY_RING_BUFFER )
		{
			p->iWriteRingBuf	= 0;
		}
	}

	static void EnInWin_RingBuf_Calc( RingBuf * ringBuf )
	{
		RingBuf *				p		= ringBuf;
		int 					i0		= p->iWriteRingBuf;
		int 					i64		= i0 - 64;
		int 					i127	= i0 - 127;
		const unsigned int * 	buf		= p->ringBuf_windowedEnergies;
		unsigned int 			x0;
		unsigned int 			x64;
		unsigned int 			x127;
		unsigned int			minShoulders;
		int						nShifts	= 0;

		if( i64 < 0 )
		{
			i64	+= NSAMPLES_IN_ENERGY_RING_BUFFER;
		}

		if( i127 < 0 )
		{
			i127	+= NSAMPLES_IN_ENERGY_RING_BUFFER;
		}

		buf		= p->ringBuf_windowedEnergies;
		x0		= buf[i0];
		x64		= buf[i64];
		x127	= buf[i127];

		minShoulders = x0; if( x127 < x0 ) { minShoulders	= x127; }

		while( x64 < minShoulders )
		{
			x64 <<= 1;
			nShifts++;
		}

		p->winEn_Filtered[p->iWriteWinEnFilt]	= nShifts;

		p->iWriteWinEnFilt++;

		if( p->iWriteWinEnFilt == NSAMPLES_IN_ENERGY_RING_BUFFER )
		{
			p->iWriteWinEnFilt	= 0;
			SNIFF( handleFilteredEnInWin, (const tReal *)p->winEn_Filtered, 2 * NSAMPLES_IN_ENERGY_RING_BUFFER, "sniff write filtered en in win\n", SNIFF_FILTERED_EN_IN_WIN, 1 );
		}
	}
#endif


#if EXPLORE_PCMA
unsigned char const	revByte[256]  =
{
	0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0,
	0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
	0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8,
	0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
	0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4,
	0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
	0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec,
	0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
	0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2,
	0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
	0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea,
	0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
	0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6,
	0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
	0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee,
	0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
	0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1,
	0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
	0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9,
	0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
	0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5,
	0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
	0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed,
	0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
	0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3,
	0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
	0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb,
	0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
	0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7,
	0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
	0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef,
	0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};

void ALawPlayground( void )
{
	tReal  	i;
	tReal  	ir;
	tReal  	ix;
	tReal	i16;
	EC_DBG(("error hallo\n" ));
	pntsn( Hallo );
	for( i = 0; i < 256; i++ )
	{
#if 0
		ix	= i^0x55;	
		ir	= revByte[ix];
		tReal i16	= convpcm_8to16[ ir ];
#endif
#if 0
		ir	= revByte[i];
		ix	= ir^0x55;	
		tReal i16	= convpcm_8to16[ ix ];
#endif	
#if 0
		ir	= revByte[i];
		tReal i16	= convpcm_8to16[ ir ];
#endif	
#if 1
		ix	= i^0x55;	
		tReal i16	= convpcm_8to16[ ix ];
#endif	
		pntx( i );
		pntx( ir );
		pntx( ix );
		pntn( i16 );
	}
}

#endif