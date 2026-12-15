/*=====================================================================*\
\*=====================================================================*/
#ifndef _CLIP_RX_H_
#define _CLIP_RX_H_

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/

#if defined(_UBIK2_) || defined(_USE_FPGA_)
void do_noisetrace(int count);
void tuut_filter_init(unsigned int Chan);
int tuut_filter(unsigned int Chan, unsigned char *fifo, int len);
#define CLIP_TEST_AFTER_EVERY_RING 1
#endif /*--- #if defined(_UBIK2_) || defined(_USE_FPGA_) ---*/

char* Block_RxCLIP(unsigned int Chan, volatile unsigned char *fifo,int fifolen);
void Block_InitCLIP (unsigned int Chan);
void Block_InitDTMF(unsigned int Chan);
char Block_RxDTMF(unsigned int Chan, long rxdat); 


#endif

