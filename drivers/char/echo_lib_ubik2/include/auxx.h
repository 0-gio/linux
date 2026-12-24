#ifndef AUXX_H_INCLUDED
#define AUXX_H_INCLUDED

#include "config.h"
#include "ffttypes.h"

#if CALC_ENERGY_64_SAMPLE_BLOCKS
	#define NSAMPLES_IN_ENERGY_WINDOW		64
	#define NSAMPLES_IN_ENERGY_RING_BUFFER	( 2 * NSAMPLES_IN_ENERGY_WINDOW )
#endif

#if CALC_ENERGY_64_SAMPLE_BLOCKS
	typedef struct RingBuf_
	{
		unsigned int 	ringBuf_windowedEnergies[NSAMPLES_IN_ENERGY_RING_BUFFER];
		int 			iWriteRingBuf;
		unsigned int 	winEn_Filtered[NSAMPLES_IN_ENERGY_RING_BUFFER];
		int 			iWriteWinEnFilt;
	}RingBuf;

	typedef struct EnInWin_
	{
		unsigned int 	cyclicEnergyBuf[NSAMPLES_IN_ENERGY_WINDOW];		// contains the power of the last 
																		//  NSAMPLES_IN_ENERGY_WINDOW samples
		int				iLast;
		unsigned int 	curEn;
		unsigned int 	windowedEnergies[NSAMPLES_IN_ENERGY_WINDOW];	// sum of power over the last 
																		//  NSAMPLES_IN_ENERGY_WINDOW samples
		RingBuf			ringBuf;																		
	}EnergyInWindow;
#endif


#if CALC_ENERGY_64_SAMPLE_BLOCKS
	void EnInWin_Reset(		EnergyInWindow * pEnWin );
	void EnInWin_Update(	EnergyInWindow * pEnWin, const tReal * pSamples, int nSamples );
#endif	

#if EXPLORE_PCMA
	extern unsigned char const	revByte[256]; 
#endif	

#if EXPLORE_PCMA
	#include "pcma.h"
	void ALawPlayground( void );
#endif

#endif /* AUXX_H_INCLUDED */
