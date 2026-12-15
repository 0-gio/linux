#ifndef ECHOK_H_INCLUDED
#define ECHOK_H_INCLUDED

#ifdef ECHO_CANCEL

#ifdef VOIP_FPGA
typedef signed short tSample;
#define MAX_B_CHANNELS   2
#else /* VOIP_FPGA */
typedef unsigned char tSample;
#define MAX_B_CHANNELS   4
#endif /* VOIP_FPGA */

void EC_Init(void);

void EC_Reset(
	unsigned int bKanal, 
	unsigned int Reset, 
	int Delay
);

void EC_TxToAnalog(
	unsigned int bKanal, 
	const tSample *src, int src_incr,
	unsigned int len
);

void EC_RxFromAnalog(
	unsigned int bKanal, 
	const tSample *src, int src_incr,
	tSample *dst, int dst_incr, 
	unsigned int len
);

#endif /* #ifdef ECHO_CANCEL */

#endif /* ECHOK_H_INCLUDED */
