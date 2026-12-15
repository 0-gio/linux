


#include <stdio.h>
#include <stdlib.h>

#include "fftlib.h"
#include "ffttab128.h"
#include "echok.h"

#if PETERS_PLAYGROUND
static void Peters_Playground( void );

#	if defined(__TMS320C55X__)
		void ExploreIntrinsics();
#	endif
#endif

static void ScaleFrom16To12Bits( short * data, int N );
//static void ScaleFrom12To16Bits( short * data, int N );


#if !defined(__TMS320C55X__)

FILE *fo, *fpcmo, *fc55in;
extern int sample_load(char *file, unsigned int type, unsigned int blksize, void (*sample_parsed)(short *buf, unsigned smp_cnt));

/*--------------------------------------------------------------------------------*\
 * Format fuer C55
\*--------------------------------------------------------------------------------*/
void sample_write(int idx, short *buf, unsigned smp_cnt){
    FILE *fp;
    int i;
    fp = (idx == 0) ? fc55in : fo;
    /*--- if(idx != 0) fprintf(fp, "\n%d\n", idx); ---*/
    if(fp == NULL) {
        printf("error: %p %p\n", fc55in, fo);
    }
    if(idx == 2) {
        fwrite(buf, smp_cnt, sizeof(short), fp);
        return;
    }
    if(fpcmo && (fp == fo)) {
        fwrite(buf, smp_cnt, sizeof(short), fpcmo);
    }
    for(i = 0; i < smp_cnt; i++) {
        if(fp)fprintf(fp, "%d\r\n", buf[i]);
        /*--- fprintf(fp, "%d\r\n", bla++); ---*/
    }
}
#else/*--- #if !defined(__TMS320C55X__) ---*/

#pragma DATA_SECTION(sample_in,"data");
#pragma DATA_SECTION(sample_out,"data");
#pragma DATA_SECTION(sample_tmp,"data");
short sample_in[FIFO_SMPSIZE];
short sample_out[FIFO_SMPSIZE];
short sample_tmp[FIFO_SMPSIZE];
void out_trigger(void);
void in_trigger(void);


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int DebugPrintf(char *format, ...) {
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void sample_write(int idx, short *buf, unsigned smp_cnt){
    static int fillcnt = 0;
    int pos = 0;
    if(idx != 0) {
        while(smp_cnt) {
            int tail = smp_cnt;
            if(tail > FIFO_SMPSIZE - fillcnt) {
                tail = FIFO_SMPSIZE - fillcnt;
            }
            memcpy(&sample_out[fillcnt], &buf[pos], tail);
            fillcnt += tail;
            if(fillcnt == FIFO_SMPSIZE) {
                fillcnt = 0;
                out_trigger();
            }
            pos     += tail;
            smp_cnt -= tail;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int sample_load(char *file, unsigned int type, unsigned int blksize, void (*sample_parsed)(short *buf, unsigned smp_cnt)){
    for(;;) {
        in_trigger();
        sample_parsed(sample_in, blksize);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void out_trigger(void) {
    DebugPrintf("out_trigger");
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void in_trigger(void) {
    DebugPrintf("in_trigger");
}
#endif/*--- #else ---*//*--- #if !defined(__TMS320C55X__) ---*/

#if !defined(__TMS320C55X__)
#include <string.h>
#endif/*--- #if !defined(__TMS320C55X__) ---*/

#define DELAYBUF_LEN  (FIFO_SMPSIZE + FIFO_SMPSIZE * 2)
short delaybuf[DELAYBUF_LEN];
short destbuf[FIFO_SMPSIZE];

int delay = 64;         /*--- in sample ---*/
int attenuation = 50;    /*--- in percent ---*/
int delay_rpos   = 0;     /*--- in sample ---*/
int delay_wpos   = 0;     /*--- in sample ---*/
int convert     = 0;
int compare     = 0;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define DELAYFILL() delay_wpos >= delay_rpos ?  (delay_wpos - delay_rpos) : (DELAYBUF_LEN - delay_rpos + delay_wpos)

short tmpbuf[FIFO_SMPSIZE];
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if !PETERS_PLAYGROUND
static void sample_parsed(short *buf, unsigned smp_cnt){
    int i;
    if(smp_cnt < FIFO_SMPSIZE) return;
#if !defined(__TMS320C55X__)
    if(convert) {
        sample_write(2, buf, smp_cnt);
        return;
    }
    sample_write(0, buf, smp_cnt);             /*--- in.dat erzeugen  ---*/
#endif/*--- #if !defined(__TMS320C55X__) ---*/
    EC_TxToAnalogEx(0, buf, NULL, 1, FIFO_SMPSIZE);
    for(i = 0; i < smp_cnt; i++) {
        delaybuf[delay_wpos++] = (short)(((long)buf[i] * attenuation) / 100);
        if(delay_wpos >= DELAYBUF_LEN) {
            delay_wpos = 0;
        }
    }
    if(DELAYFILL() >= FIFO_SMPSIZE) {
        for(i = 0; i < FIFO_SMPSIZE; i++) {
            tmpbuf[i] = delaybuf[delay_rpos++];
            if(delay_rpos >= DELAYBUF_LEN) {
                /*--- printf("filled wrap delay_wpos %d delay_rpos %d\n", delay_wpos, delay_rpos); ---*/
                delay_rpos = 0;
            }
        }
#if !defined(__TMS320C55X__)
        {
        static FILE *fr;
        if(fr == NULL) fr = fopen("sample_reflect.pcm", "wb");
        if(fr) fwrite(tmpbuf,1, FIFO_SMPSIZE * sizeof(short), fr);
        }
#endif/*--- #if !defined(__TMS320C55X__) ---*/
        EC_RxFromAnalogEx( 0, 0, tmpbuf, NULL, 1, destbuf, NULL, 1, FIFO_SMPSIZE);
        sample_write(1, destbuf, smp_cnt);             /*--- outfile erzeugen  ---*/
    }
}
#endif
/*--------------------------------------------------------------------------------*\
gcc -Wall -DECHOC=1 -DECHO_TEST -DNUM_EC_INSTANCES -ggdb -Dprintk=printf -I include -I ../libs src/echok.c src/intecho.c src/echosim.c src/fft.c src/sample_parse.c -o echosim
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {

#if PETERS_PLAYGROUND
		Peters_Playground();
		return 0;
#else
    int type = 0;           /*--- infile-type 0 : ---*/
    int cnt;
    char *infile  = "sample.pcm";


#if !defined(__TMS320C55X__)
    int i = 1;
    char *outfile = NULL;
    char *c55in = "in.dat";
    argc--;
    while(argc--) {
        if(argv[i][0] == '-' && argv[i][1] && argv[i][2] == 0 && argc) {
            switch(argv[i][1]) {
                case 'i': infile  = argv[i+1]; break;
                case 'o': outfile = argv[i+1]; break;
                case 'd': sscanf(argv[i+1], "%d", &delay); break;
                case 'a': sscanf(argv[i+1], "%d", &attenuation); break;
                case 't': sscanf(argv[i+1], "%d", &type); break;
                case 'c': sscanf(argv[i+1], "%d", &convert); break;
                default:
                    printf("unknown param on cmdline '%s'\n use %s -i infile -o outfile -d <delay> -a <attenuation> (%%) -t <type> (0: bin, 1 txt)\n", argv[i], argv[0]);
                    return -1;
            }
        } else {
            printf("unknown option on cmdline '%s'\n use %s -i infile -o outfile -d <delay> -a <attenuation> (%%) -t <type> (0: bin, 1 txt)\n", argv[i], argv[0]);
            return -1;
        }
        i    += 2;
        argc--;
    }
    if(convert == 0) {
        if(outfile == NULL) {
            outfile = "hostout.dat";
        }
        fpcmo = fopen("hostout.pcm", "wb");
        fo    = fopen(outfile, "wb");
        fc55in = fopen(c55in, "wb");
        if(fpcmo == NULL || fo == NULL || fc55in == NULL) {
            printf("can't create files\n");
            exit(-1);
        }
        printf("--> create %s and %s\n", outfile, c55in);
        //fprintf(fc55in, "1651 2 0 1 %x\r\n", FIFO_SMPSIZE);	//orig
        //fprintf(fc55in, "1651 2 0 1 %d\r\n", FIFO_SMPSIZE);
		//fprintf(fc55in, "1651 2 0 0 1\r\n" );
        fprintf(fc55in, "1651 2 0 1 %x\r\n", FIFO_SMPSIZE);	// The fourth parameter "page number" must be equal to 0
       fprintf(fo, "1651 2 0 1 %x\r\n", FIFO_SMPSIZE);
    } else {
        if(outfile == NULL) {
            outfile = "hostout.pcm";
        }
        printf("--> convert %s to %s\n", infile, outfile);
        fo   = fopen(outfile, "wb");
    }
#endif/*--- #if !defined(__TMS320C55X__) ---*/
    if(delay > sizeof(delaybuf) / sizeof(short) - FIFO_SMPSIZE) {
        delay = sizeof(delaybuf) / sizeof(short) - FIFO_SMPSIZE;
    }
    memset(delaybuf, 0, sizeof(delaybuf));
    delay_wpos  = delay;
    //EC_AsyncReset( 0, 1, 0+20, 0); // orig
    EC_AsyncReset( 0, 1, 0, 0+20, 0);
    cnt = sample_load(infile, type, FIFO_SMPSIZE, sample_parsed);
#if !defined(__TMS320C55X__)
    printf("sample readed %d\n", cnt);
#endif/*--- #if !defined(__TMS320C55X__) ---*/
    return 0;

#endif
}


#if PETERS_PLAYGROUND
static void Peters_Playground( void )
{
	static const int	N		= FIFO_SMPSIZE;

#ifdef USE_AVM_FFT
	tFft *	fft	= FftInit( N/2, 1 );
#else
	tFft *	fft	= NULL;
#endif

	memset( sample_in, 0, sizeof( sample_in ) );
	memset( sample_out, 0, sizeof( sample_out ) );

	for(;;)
	{
        in_trigger();
		ScaleFrom16To12Bits( sample_in, N );
		ForwardRFft(	fft, (COMPLEX *)sample_tmp, (COMPLEX *)sample_in, N);
		InverseRFft(	fft, (COMPLEX *)sample_out, (COMPLEX *)sample_tmp, N);

		//memcpy( sample_in, sample_out, sizeof( sample_out ) );
		//InverseRFft(	fft, (COMPLEX *)sample_out, (COMPLEX *)sample_in, N);
		//ScaleFrom12To16Bits( sample_out, N );
		out_trigger();
    }
}

#endif



#if 0
//#if defined(__TMS320C55X__)
void ExploreIntrinsics()
{
//	long _smac(long src1, int src2, int src3);
//	MAC Returns the saturated sum of src1 and the fractional-mode product of src2 and src3.
// 		Mode bit SMUL is also set.
	long	r		= 0;

	{
		long	src1	= 1;
		int		src2	= 2;
		int		src3	= 2;
		r 				= _smac( src1, src2, src3 );
		r 				= _smac( src1 << 1, src2 , src3 ) >> 1;
	}

	{
		long	src1	= 0;
		int		src2	= 0x7fff;
		int		src3	= 0x7fff;
		r 				= _smac( src1, src2, src3 );
	}

	{
		long	src1	= 0;
		int		src2	= -1;
		int		src3	= -1;
		r 				= _smac( src1, src2, src3 );
	}

	{
		long	src1	= 0;
		int		src2	= -32768;
		int		src3	= -32768;
		r 				= _smac( src1, src2, src3 );
		r 				= _smac( src1, src2, src3 >> 1 ) << 1;
	}


	return;
}


#endif

static void ScaleFrom16To12Bits( short * data, int N )
{
	int i;
	for( i = 0; i < N; i++ )
	{
		data[i] >>= 4;
	}
	return;

}

#if 0
static void ScaleFrom12To16Bits( short * data, int N )
{
	int i;
	for( i = 0; i < N; i++ )
	{
		data[i] <<= 4;
	}
	return;

}
#endif

#if 0
static void	RightShiftData( COMPLEX *data, int N, int shift )
{
	int i;
	for( i = 0; i < N; i++ )
	{
		data[i].re >>= shift;
		data[i].im >>= shift;
	}
	return;
}
#endif

