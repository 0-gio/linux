/*---------------------------------------------------------------------------*\
*
*	MODUL v23.c    V.23 Sender und EmpfÑnger
*                                 nur CALLING MODE !!!!!
*	Created :	8.7.1998      by      mb
*	Last Change :	00.00.1989	by	...
*
\*---------------------------------------------------------------------------*/
#include "ab_cpu.h"
#if !defined(_UBIK2_)
#include "blk_priv.h"
/*--- #include "blk.h" ---*/
/*--- #include "lower.h" ---*/
#endif /*--- #if !defined(_UBIK2_) ---*/
#include "clip_rx.h"
#include "ab_timer.h"

#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif

#define SYNCTIME   50   //  stopbits
/* V23 Timings */
#define CLIP_TIME_RING_TO_FSK		2000 /* Spec. sagt 2s */
#define CLIP_TIME_ADDON				 600 /* Zur Sicherheit T-Bloed macht an einigen Vst's 3s!!!! */
#define CLIP_TIME_START_FSK			(CLIP_TIME_RING_TO_FSK + CLIP_TIME_ADDON) /* Die Zeit warten wir min. */
#define CLIP_TIME_MARK_SEIZURE_TYPE	 500 /* Seizure+Mark+1.Byte */
#define CLIP_TIME_START_DATA		(CLIP_TIME_START_FSK + CLIP_TIME_MARK_SEIZURE_TYPE) /* Die Zeit ist Timeout */ 
#define CLIP_TIME_START_DATA_OH		(400) /* Mark+1.Byte ~100ms + 300ms Timeout*/ 

#define CLIP_NUM_LEN 20

#if (defined(DEBUG) || !defined(NDEBUG)) && !defined(NO_ANALOG_DEBUG)
#define CLIP_DEBUG
#define CLIP_ERROR
#if defined(_USE_FPGA_) || defined(_USE_DELIC_)
#if defined(DebugPrintf)
#undef DebugPrintf
#endif
#define DebugPrintf CA_PRINTF 
#endif
#endif

extern int sprintf( char *, const char *, ... );
static char tmp_trc_buffer[128];
#if defined(__linux__)
/*--- #define TraceCLIP(a,b,c) SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, sprintf(tmp_trc_buffer, a,b,c)) ---*/
static inline void TraceCLIP(char *string, unsigned int param1, unsigned int param2) {
    SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, sprintf(tmp_trc_buffer, string, param1,param2));
}
#else /*--- #if defined(__linux__) ---*/
#define TraceCLIP(a,b,c) {sprintf(tmp_trc_buffer, a,b,c); SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, strlen(tmp_trc_buffer));}
#endif /*--- #else ---*/ /*--- #if defined(__linux__) ---*/


#if !defined(_UBIK2_)
extern int const revPCMtab[ 256 ]; 
extern unsigned char const REVBYTE[256];
extern const int CosTab80[80];
extern const int SinTab80[80];
#else
/*----- reverse PCM Tabelle -------------------------------------------*/
static int const revPCMtab[ 256 ] =
{
   688,   -688,     43,    -43,   2752,  -2752,    172,   -172, 
   344,   -344,     11,    -11,   1376,  -1376,     86,    -86, 
   944,   -944,     59,    -59,   3776,  -3776,    236,   -236, 
   472,   -472,     27,    -27,   1888,  -1888,    118,   -118, 
   560,   -560,     35,    -35,   2240,  -2240,    140,   -140, 
   280,   -280,      3,     -3,   1120,  -1120,     70,    -70, 
   816,   -816,     51,    -51,   3264,  -3264,    204,   -204, 
   408,   -408,     19,    -19,   1632,  -1632,    102,   -102, 
   752,   -752,     47,    -47,   3008,  -3008,    188,   -188, 
   376,   -376,     15,    -15,   1504,  -1504,     94,    -94, 
  1008,  -1008,     63,    -63,   4032,  -4032,    252,   -252, 
   504,   -504,     31,    -31,   2016,  -2016,    126,   -126, 
   624,   -624,     39,    -39,   2496,  -2496,    156,   -156, 
   312,   -312,      7,     -7,   1248,  -1248,     78,    -78, 
   880,   -880,     55,    -55,   3520,  -3520,    220,   -220, 
   440,   -440,     23,    -23,   1760,  -1760,    110,   -110, 
   656,   -656,     41,    -41,   2624,  -2624,    164,   -164, 
   328,   -328,      9,     -9,   1312,  -1312,     82,    -82, 
   912,   -912,     57,    -57,   3648,  -3648,    228,   -228, 
   456,   -456,     25,    -25,   1824,  -1824,    114,   -114, 
   528,   -528,     33,    -33,   2112,  -2112,    132,   -132, 
   264,   -264,      1,     -1,   1056,  -1056,     66,    -66, 
   784,   -784,     49,    -49,   3136,  -3136,    196,   -196, 
   392,   -392,     17,    -17,   1568,  -1568,     98,    -98, 
   720,   -720,     45,    -45,   2880,  -2880,    180,   -180, 
   360,   -360,     13,    -13,   1440,  -1440,     90,    -90, 
   976,   -976,     61,    -61,   3904,  -3904,    244,   -244, 
   488,   -488,     29,    -29,   1952,  -1952,    122,   -122, 
   592,   -592,     37,    -37,   2368,  -2368,    148,   -148, 
   296,   -296,      5,     -5,   1184,  -1184,     74,    -74, 
   848,   -848,     53,    -53,   3392,  -3392,    212,   -212, 
   424,   -424,     21,    -21,   1696,  -1696,    106,   -106, 
};

/*=====================================================================*\
	Bit reverse Tabelle
\*=====================================================================*/
static unsigned char const	REVBYTE[256]  =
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
	

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static const int SinTab80[80] = {
	0, 	80, 	160, 	239, 	316, 
	391, 	464, 	535, 	601, 	665, 
	724, 	778, 	828, 	873, 	912, 
	946, 	973, 	995, 	1011, 	1020, 
	1024, 	1020, 	1011, 	995, 	973, 
	946, 	912, 	873, 	828, 	778, 
	724, 	665, 	601, 	535, 	464, 
	391, 	316, 	239, 	160, 	80, 
	0, 	-80, 	-160, 	-239, 	-316, 
	-391, 	-464, 	-535, 	-601, 	-665, 
	-724, 	-778, 	-828, 	-873, 	-912, 
	-946, 	-973, 	-995, 	-1011, 	-1020, 
	-1024, 	-1020, 	-1011, 	-995, 	-973, 
	-946, 	-912, 	-873, 	-828, 	-778, 
	-724, 	-665, 	-601, 	-535, 	-464, 
	-391, 	-316, 	-239, 	-160, 	-80, 
};

static const int CosTab80[80] = {
	1024, 	1020, 	1011, 	995, 	973, 
	946, 	912, 	873, 	828, 	778, 
	724, 	665, 	601, 	535, 	464, 
	391, 	316, 	239, 	160, 	80, 
	0, 	-80, 	-160, 	-239, 	-316, 
	-391, 	-464, 	-535, 	-601, 	-665, 
	-724, 	-778, 	-828, 	-873, 	-912, 
	-946, 	-973, 	-995, 	-1011, 	-1020, 
	-1024, 	-1020, 	-1011, 	-995, 	-973, 
	-946, 	-912, 	-873, 	-828, 	-778, 
	-724, 	-665, 	-601, 	-535, 	-464, 
	-391, 	-316, 	-239, 	-160, 	-80, 
	0, 	80, 	160, 	239, 	316, 
	391, 	464, 	535, 	601, 	665, 
	724, 	778, 	828, 	873, 	912, 
	946,	973,	995,	1011,	1020
};
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#if defined(_USE_FPGA_)
#undef CHAN_MAX
#define CHAN_MAX 5
#endif

typedef struct V23
{
 /*----------------------------------------------- Receiver -----*/
 long RecI,RecQ,IQArray[64],Sindex;
 int RxState;
 int count;
 int RxBitCount;
 int RxByte;
 int EffBits;
 int CLIPState;
 unsigned long CLIPTime;
 int CLIPlen;
 int CLIPnumlen;
 int CLIPcount;
 char CLIPcrc;
 char Number[CLIP_NUM_LEN+2]; /* 1 f¸r \0 und 1 f¸r ersten DTMF bei DTMF-Clip */
} V23;

static V23 v23[CHAN_MAX - 1];
#if defined(_UBIK2_) || defined(_USE_FPGA_)
/*-------------------------- Dualtone anfang ------*/

static int tdl[6];
static int DT_Cnt;
static int DT_Flag;
static int DT_SumSq;

/*-----------------------------------------*\
    2 modified Goertzel f¸r 2750,2130 Hz
\*-----------------------------------------*/
void DualtoneFilt(int in){
    int y,y2;
#define Koeff2130 3340    // normiert auf 16384, fT = 8000 Hz
#define Koeff2750 18205
    //y = in - tdl[0] - (int) (3340.*(float)tdl[1]/16384.); //2130 Hz
	if (DT_Cnt < 125*8) {
	    DT_Cnt++;
	}
	if (DT_Flag==0) {
	    y = in - tdl[0]; 
	    y -= (tdl[1]>>14) * Koeff2750  + (((tdl[1]&0x3fff)*Koeff2750)>>14); //2750 Hz 
	    tdl[0]=tdl[1]; tdl[1] = y;
	    y2 = in - tdl[2];
	    y2 -= (tdl[3]>>14) * Koeff2130  + (((tdl[3]&0x3fff)*Koeff2130)>>14); //2130 Hz 
	    tdl[2]=tdl[3]; tdl[3] = y2;
	    if(tdl[4] < y) tdl[4]=y;
	    if(tdl[5] < y2) tdl[5]=y2;
	}
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int DualtoneDecode(int IsSilence) {

	if(IsSilence) {
		memset(tdl,0,sizeof(tdl));
		DT_SumSq = 0;
		if(DT_Flag) {
			DT_Flag=0;
			if(DT_Cnt < 125*8) { ;//Sucess
				// hier sits fertig    
#if defined(CLIP_DEBUG)
				DebugPrintf("\r\nDT-AS %dms",DT_Cnt/8);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
				TraceCLIP("POTS(%d):DT-AS %dms", clock(), DT_Cnt/8);
				DT_Cnt = 0;
				return 1;
			}
		} 
		DT_Cnt = 0;
	}
	else if((DT_Flag==0) && (DT_Cnt > 70*8) && (DT_Cnt < 80*8)) {
		int i,j;
		i = (tdl[4]>>8);
		i = i*i;
		j = (tdl[5]>>8);
		j = j*j;

#if defined(CLIP_DEBUG)
        DebugPrintf("(%d:%d<%d=%d)\n", DT_Cnt, DT_SumSq, i, j );
#endif /*--- #if defined(CLIP_DEBUG) ---*/
        /*--- TraceCLIP("POTS(%d):DT-AS?(%d)", clock(), DT_SumSq); ---*/
        /*--- TraceCLIP("POTS():[(%d)(%d)]", i, j); ---*/
		if((i > DT_SumSq) && (j > DT_SumSq)) { // Bedingung   vergleich tdl4,5 (sqrt(DT_Sumsq))
            /*--- DT_SumSq muss ca. 1/4 von (i+j) sein ---*/
			DT_Flag = 1;
		} else {
			DT_Cnt = 125*8;// No Sucess
		}
	}
	return 0;
}

/*-------------------------------------------------------------------------------------*\
%svent430hz

fT = 8000
f  = 437.5
BW = 35    % +-

r = 1 -(2*pi*BW/fT);


B = [1 0 -1]

A = poly([r*exp(sqrt(-1)*2*pi*f/fT) r*exp(-sqrt(-1)*2*pi*f/fT)])


plot(abs(freqz(B,A,fT/2)))

max(abs(freqz(B,A,fT/2)))


B
A
\*-------------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*\
    2nd order filter
    maximale Eingangsamplitude +- 4096 
    bufferlen 32
	filterbandbreite 15 Hz, bei 30 Hz sichere nichterkennung    
    1100Hz Filter 0,5s Ton 3s Pause +-15%:
	f -= (-41392 * fax_p[0] + 30991 * fax_p[1])>>15;
    2100Hz Filter 2,6s-4s:
	f -= (5082 * fax_p[0] + 32005 * fax_p[1])>>15;
    filterbandbreite 35 Hz , detektorbandbreite etwa 50 Hz   
    Returns:   Quadrat des Effektivamplitude des Eingangssignals, falls Ton erkannt
               anderenfalls 0
               
    required static RAM (4*sizeof(int))  muss in *tuut_p  zur verf¸gung gestellt werden.            
\*------------------------------------------------------------------------------*/
static int tuut_p[CHAN_MAX - 1][4];
static int tuut_Sum;
static int tuut_SumY;    
static int tuut_Count;
static int tuut_Ret;
static int tuut_NoiseTrace;
#if defined(_USE_FAX_WEICHE_)
static int fax_p[CHAN_MAX - 1][2];
static int fax_SumF;    
static int fax_len[CHAN_MAX - 1];
static int fax_last_len[CHAN_MAX - 1];
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
void tuut_filter_init(unsigned int Chan) {
    int i;
    /*--- DebugPrintf("\ntuut_chan %d init\n", Chan); ---*/
	if (Chan < (CHAN_MAX - 1)) {
        for(i=0;i<4;i++) tuut_p[Chan][i] = 0;
        tuut_Sum=0;
        tuut_SumY=0;    
        tuut_Count=0;    
        tuut_Ret=0;
        tuut_NoiseTrace = 0;
#if defined(_USE_FAX_WEICHE_)
    	for(i=0;i<2;i++) fax_p[Chan][i] = 0;
		fax_SumF=0;    
		fax_len[Chan] = 0;
		fax_last_len[Chan] = 0;
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
    }
}

void do_noisetrace(int count) {
	tuut_NoiseTrace = count;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int tuut_filter(unsigned int Chan, unsigned char *fifo, int len) {
    int y;
#if defined(_USE_FAX_WEICHE_)
    int f;
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
    int In;
	if (Chan < (CHAN_MAX - 1)) {
		while (len--) {
#if defined(_UBIK2_)
			In = (int)revPCMtab[ *fifo ];
#elif defined(_USE_FPGA_)
			In = (int)( *(( short * ) fifo ) >> 3 );
			fifo += sizeof(short);
#else /*--- #if defined(_UBIK2_) ---*/
			In = (int)revPCMtab[ fifo ];
			fifo++;
#endif /*--- #else ---*/ /*--- #if defined(_UBIK2_) ---*/
			y = (In - tuut_p[Chan][1])/4;    // Aussteuereserve f¸r PCM Daten
#if defined(_USE_FAX_WEICHE_)
			f = y - ((-41392 * fax_p[Chan][0] + 30991 * fax_p[Chan][1])>>15);
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
			// 20-70Hz:	-64676                     31930
			y -= (-60009 * tuut_p[Chan][2] + 30991 * tuut_p[Chan][3])>>15;
			tuut_p[Chan][3] = tuut_p[Chan][2];
			tuut_p[Chan][1] = tuut_p[Chan][0];
			tuut_p[Chan][0] = In;
			tuut_p[Chan][2] = y;
			tuut_Sum +=  (In*In);
			tuut_SumY += (y*y)/16;     
#if defined(_USE_FAX_WEICHE_)
			fax_p[Chan][1] = fax_p[Chan][0];
			fax_p[Chan][0] = f;
			fax_SumF += (f*f)/16;     
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
			DualtoneFilt(In);

            if (++tuut_Count >= 32) {
		
                tuut_Sum  >>= 5;    // output normieren: 
                tuut_SumY >>= 5;
                tuut_SumY -= tuut_Sum;
#if defined(_USE_FAX_WEICHE_)
				fax_SumF >>= 5;
				fax_SumF -= tuut_Sum;
				if((fax_SumF > 0) && (tuut_Sum > (100*100))) {
					if (fax_len[Chan] <= 0) {
						if ((fax_len[Chan] <= -2500) && (fax_len[Chan] >= -3500)) {
                            /*--- DebugPrintf( "1100Hz off %dms [%d;%d]\n",-fax_len[Chan],fax_SumF, tuut_Sum); ---*/
							fax_last_len[Chan] = 3000;
						}
						fax_len[Chan] = (32/8);
					} else 
						fax_len[Chan] += (32/8);
				} else {
					if (fax_len[Chan] > 0) {
                        /*--- DebugPrintf( "1100Hz on %dms; [%d]\n",fax_len[Chan], tuut_Sum); ---*/
						if ((fax_len[Chan] >= (500-100)) && (fax_len[Chan] <= (500 + 100))) { /* 1100Hz 0,5s 3s Pause */
							if (fax_last_len[Chan] == 3000) { /* 1100Hz 0,5s 3s Pause */
								/*  in millisekunden ca 250/450 msec max filterdelay experimentell ermittelt */
                        		TraceCLIP("POTS(%d): FAX_CNG", clock(),0);
								fax_last_len[Chan] = 0;
								fax_len[Chan] = -(32/8);
								tuut_Ret = 32;
								tuut_Sum=0;
								tuut_SumY=0;    
								tuut_Count=0;    
								fax_SumF = 0;
								return 35;
							} else {
								fax_len[Chan] = -(32/8);
							}
						} else {
                            /*--- DebugPrintf( "1100Hz reseted1 %dms; [%d]\n",fax_len[Chan], tuut_Sum); ---*/
							fax_last_len[Chan] = 0;
							fax_len[Chan] = 0;
						}
					} else if (fax_len[Chan] < 0) {
						if (fax_len[Chan] < -4000) {
                            /*--- DebugPrintf( "1100Hz reseted2 %dms; [%d]\n",-fax_len[Chan], tuut_Sum); ---*/
							fax_last_len[Chan] = 0;
							fax_len[Chan] = 0;
						} else {
							fax_len[Chan] -= (32/8);
						}
					}
				}
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/

                /* DebugPrintf("<%d>", tuut_Sum );  */
                if((tuut_SumY > 0) && (tuut_Sum > (200*200))) {
                    /*--- DebugPrintf("<%d>", tuut_Sum ); ---*/
                    tuut_Ret = 33;
                } else if (tuut_Sum > (100*100)) { /* irgend ein Signal */
					DT_SumSq += tuut_Sum>>5; // Ueberlauf kann bei +-4096 und max. 80ms eigenlich nicht auftreten
					DualtoneDecode(0);
                /*--- DebugPrintf("(%d)", tuut_Sum ); ---*/
                    tuut_Ret = 32;
				} else if (DualtoneDecode(1)) {
					Block_InitCLIP(Chan);
					v23[Chan].CLIPState = -1;
                    tuut_Ret = 32;
					tuut_Sum=0;
					tuut_SumY=0;    
					tuut_Count=0;    
#if defined(_USE_FAX_WEICHE_)
					fax_SumF = 0;
                	/* Achtung oben auch ein return!!!! */
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
					return 34;
                } else {
                /*--- DebugPrintf("[%d]", tuut_Sum ); ---*/
                    if (tuut_NoiseTrace) {
                        if (tuut_Ret <= 0) tuut_NoiseTrace += 3;
                        else tuut_NoiseTrace--;
                        tuut_Ret = 31;
                        TraceCLIP("POTS(%d):{%x}", clock(), tuut_Sum);
                    } else if (tuut_Ret < -2) {
                        if (tuut_Sum > (40)) { /* zus‰tzliche Hysterese; irgend etwas mehr als Rauschen */
                /*--- DebugPrintf("(%d)", tuut_Sum ); ---*/
                            tuut_Ret = 31;
                        }
                /*--- else DebugPrintf("[%d]", tuut_Sum ); ---*/
                    } else if (tuut_Ret > 8) {
                        if (tuut_Sum > (150)) { /* irgend etwas mehr als Rauschen */
                /*--- if (tuut_Ret != 31) DebugPrintf("<%d>", tuut_Sum ); ---*/
                            tuut_Ret = 31;
                        } else {
                            if (tuut_Ret >= 31) {
                                tuut_Ret=15;
                            } else {
                                tuut_Ret--;
                            }
                /*--- if (tuut_Ret == 0) DebugPrintf("[%d]", tuut_Sum ); ---*/
                /*--- else DebugPrintf("{%d}", tuut_Sum ); ---*/
                        }
                    } else if (tuut_Ret > 0) {
                        if ((tuut_Ret < 6) && (tuut_Sum > (100))) { /* irgend etwas mehr als Rauschen */
                /*--- DebugPrintf("<%d>", tuut_Sum ); ---*/
                            tuut_Ret = 31;
                        } else if ((tuut_Sum > (10000))) { /* irgend etwas mehr als Rauschen */
                /*--- DebugPrintf("<%d>", tuut_Sum ); ---*/
                            tuut_Ret = 31;
                        } else {
                            tuut_Ret--;
                /*--- if (tuut_Ret == 0) DebugPrintf("[%d]", tuut_Sum ); ---*/
                /*--- else DebugPrintf("{%d}", tuut_Sum ); ---*/
                        }
                    } else {
                        if (tuut_Sum > (10000)) {
                /*--- DebugPrintf("<%d>", tuut_Sum ); ---*/
                            tuut_Ret = 31;
                        } else {
                            tuut_Ret--;
                        }
                    }
                }
                tuut_Sum=0;
                tuut_SumY=0;    
                tuut_Count=0;    
#if defined(_USE_FAX_WEICHE_)
				fax_SumF = 0;
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
                /* Achtung oben auch ein return!!!! */
            }
		}

		/* Achtung oben auch ein return!!!! */
		return tuut_Ret;
	}
    return 0;   
}
#endif /*--- #if defined(_UBIK2_) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
    asynchroner Empfang: Symboltimer wird mit Startbit gestartet
     input  < 0  :   2100 Hz (0)
     input >= 0  :   1300 Hz (1)
     return Zeichen falls eins da
	    -1 bei nix da
	    -2 bei training geschafft
\*---------------------------------------------------------------------------*/
static int RxAsyncron(V23 *v,long RxCorr) {
    int erg;
    int BIT;
    erg = -1;

    BIT = (RxCorr < 0) ;
    switch(v->RxState) {
	case 0: if( !BIT && RxCorr > 10) v->count++;  /*----- -----*/
		else v->count=0;
		if(v->count > SYNCTIME) {    // anzahl der nullbits werden hier eingestellt
#if defined(CLIP_DEBUG)
			DebugPrintf("\r\n{%x}",RxCorr);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
			if ((clock() - v->CLIPTime) > CLIP_TIME_START_FSK) {
				v->CLIPTime += CLIP_TIME_MARK_SEIZURE_TYPE; /* ab jetzt kann es noch 500ms dauern bis die Daten kommen */
			}
			TraceCLIP("POTS(%d):V23{%x}", clock(),RxCorr);
		    v->RxState = 1;
		    erg = -2;
		    //debug_S("V23:(State1)\n");
		}
		break;
	case 1: /*----------------------------------- Warte auf Startbit -----*/
		if(BIT) {
		    v->count = -3;
		    v->RxState = 2;
		    /*----- TRACE1("State 2"); -----*/
		    v->RxBitCount=0;
		}
		break;
	case 2: /*------------------------------------------- Bits holen -----*/
		v->count++;
		if(v->count >= 0) {
		    if((v->count * 3)%20 <= 2) {
				v->RxBitCount ++;
				if(BIT) v->RxByte = ((v->RxByte << 1) | 0) & 0x1ff;
				else	v->RxByte = ((v->RxByte << 1) | 1) & 0x1ff;
				if(v->RxBitCount > v->EffBits) {
				    v->RxState = 3;
				    v->RxBitCount = 0;
            	    if(v->EffBits == 9) v->RxByte>>=1;  /*--- Parity bei 8 bit wegschmeissen --*/ 
				    /*----- TRACE1("State3\n"); -----*/
			    }
			}
		}
		break;
	case 3: /*---------------------------------------- PrÅfe Stopbit -----*/
	    v->count++;
	    if((v->count * 3)%20 == 0) {
		    v->count = 0;
		    if(BIT) {
			//debug_S("Framing error Stopbitist keines -> State 2\n");
			    v->RxState = 2;
			    v->RxBitCount = 0;
		    	erg = -3;
			} else {
			    v->RxState = 1;
			    erg = REVBYTE[v->RxByte & 0xff];
			}
		}
	}
	return erg;
}


/*---------------------------------------------------------------------------*\
	[3;10HType = TP: 
	vc= 0.100 KAnz= 32  
	r = 0.600 
	[4;10HFiltergrad = 31 
	[5;5H
\*---------------------------------------------------------------------------*/
static int koeff600[32] =   {
-  25, 30, 97, 144, 139, 63, -	75, - 235, - 349, - 342, - 161, 204,
  705, 1246, 1703, 1965, 1965, 1703, 1246, 705, 204, - 161, - 342, - 349,
- 235, -  75, 63, 139, 144, 97, 30, -  25 };

/*---------------------------------------------------------------------------*\
   IQ Detektor mit 1700 Hz Traeger und Rxfilter (800 Hz)
\*---------------------------------------------------------------------------*/
static int RxIQ600(V23 *r,int RxData) {
    long I,Q,oldI,oldQ,Imag;
    int i;

    /*---------------------------------------------------- Demodulator	-----*/
    memcpy(r->IQArray,r->IQArray+1,63*sizeof(long));
    r->IQArray[31]  =  ((long)RxData * (long)SinTab80[r->Sindex]) >> 10;
    r->IQArray[63]  =  ((long)RxData * (long)CosTab80[r->Sindex]) >> 10;
    r->Sindex += 17;
    if(r->Sindex >= 80l) r->Sindex -= 80l;
    /*---------------------------------------------------- Filter ----- -----*/
    oldI = r->RecI;
    oldQ = r->RecQ;
    Q = 0l;
    I = 0l;
    for(i=0; i<32; i++) {
		I += koeff600[i] * r->IQArray [31 -i];
		Q += koeff600[i] * r->IQArray [63 -i];
	}
    r->RecI = I / 8192;
    r->RecQ = Q / 8192;
    /*----------------------------------- drehwinkel pos oder negativ ?-----*/
    Imag =   r->RecI * oldQ - r->RecQ * oldI;

  return (int)(Imag >> 7); /* war 10; Schift um 2 entspricht 6dB */
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char* Block_RxCLIP(unsigned int Chan, volatile unsigned char *fifo,int fifolen) {

	if (Chan < (CHAN_MAX - 1)) {
    	int i,erg;
		for(i=0;i<fifolen;i++) {
			V23 *v = &(v23[Chan]);
#if defined(_UBIK2_)
			int linvalue = revPCMtab[ *fifo ];
#elif defined(_USE_FPGA_)
			int linvalue = (( short * ) fifo )[i] >> 3;
#else /*--- #if defined(_UBIK2_) ---*/
			int linvalue = revPCMtab[ fifo[i] ];
#endif /*--- #else ---*/ /*--- #if defined(_UBIK2_) ---*/
			if (v->CLIPState == 0) { 
				if ((i & 1) == 0) { 
					erg = Block_RxDTMF(Chan, linvalue);
					if (erg > 0) {
#if defined(CLIP_DEBUG)
						if (v->CLIPcount == 0) DebugPrintf("\r\nDTMF CLIP(%d): [%c]", clock(), erg);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
						if (((erg == '#') && (v->Number[0] == 'A')) || /* daenemark */
							((erg == 'C') && (v->Number[0] == 'D')) || /* Holland */
							((erg == 'B') && (v->Number[0] == 'D')) || /* ETSI 300 659 */
							((erg == 'D') && (v->Number[0] == 'A')) || /* ETSI 300 659 */
							((erg == 'C') && (v->Number[0] == 'A')) || /* ETSI 300 659 */
							((erg == 'B') && (v->Number[0] == 'A'))) { /* ETSI 300 659 */
#if defined(CLIP_DEBUG)
							DebugPrintf("Num(%d): '%s'\r\n", clock(),&(v->Number[1]));
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("DTMFCLIP:%s",(unsigned int)&(v->Number[1]),0);
							TraceCLIP("POTS(%d):CLIPEND", clock(),0);
							if (v->Number[1] == 0) v->Number[1] = 'U'; 
							v->CLIPState = 10;
							return &(v->Number[1]);
						}
						if (v->CLIPcount < (CLIP_NUM_LEN + 1)) {
							v->Number[v->CLIPcount++] = (char)erg;
						}
						v->CLIPTime = clock();
						continue;
					}
				}
				if (v->CLIPcount > 0) {
					if ((clock() - v->CLIPTime) > 500) {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
						DebugPrintf("\r\nDTMF TimeoutError(%d): '%s'\r\n", clock(), v->Number);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
						TraceCLIP("DTMFCLIP:%s",(unsigned int)&(v->Number[0]),0);
						TraceCLIP("POTS(%d):DTMFTIMEOUT", clock(),0);
						v->CLIPState = 10;
						return "U";
					}
					continue;
				}	
			}
			if (v->CLIPState < 10) {
		    	erg = RxIQ600(v, linvalue);
		    	erg = RxAsyncron(v,erg);
                /*--- if (erg == -2) { ---*/
//	        	    MODEMestablish( ax, 1200,"V.23 1200");
                /*--- } ---*/
    	    	if (erg >= 0) {
					v->CLIPcrc += (char)erg;
					switch (v->CLIPState) {
					case -1:
					case 0:
						if (erg == 0x80) { /* Callsetup */
#if defined(CLIP_DEBUG)
							DebugPrintf("\r\nV23(%d) CALL", clock());
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("POTS(%d):V23_CALL", clock(),0);
							v->CLIPState = 1;
							v->CLIPlen = 3;
						} else {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
							DebugPrintf("\r\nV23(%d) [%x]?", clock(),erg);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("POTS(%d):V23[%x]?", clock(),erg);
						    v->RxState = 0;
							v->CLIPcrc = 0;
#if defined(CLIP_TEST_AFTER_EVERY_RING)
							if (++(v->CLIPlen) >= 3) {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
								DebugPrintf("\r\nCLIPRing(%d)\r\n", clock());
#endif /*--- #if defined(CLIP_DEBUG) ---*/
								TraceCLIP("POTS(%d):V23RING", clock(),0);
								v->CLIPState = 10;
                        		return "";
							}
#endif /*--- #if defined(CLIP_TEST_AFTER_EVERY_RING) ---*/
							v->CLIPlen++; /* wir unten wieder decrementiert */
						}
						break;
					case 1:
						v->CLIPlen = (erg + 2);
						v->CLIPState++;
						break;
					case 2:
						if (erg == 0x02) { /* Calling Number */
#if defined(CLIP_DEBUG)
							DebugPrintf(" CPN");
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("POTS(%d):V23_CPN", clock(),0);
							v->CLIPState = 5;
						} else if (erg == 0x04) {/* Absent Number */
#if defined(CLIP_DEBUG)
							DebugPrintf(" Absent");
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("POTS(%d):V23_ABSENT", clock(),0);
							v->CLIPState = 5;
						} else {
#if defined(CLIP_DEBUG)
							if (erg == 0x01) /* Date/Time */
								DebugPrintf(" Time");
							else if (v->CLIPlen > 1) DebugPrintf("[%x]?",erg);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							v->CLIPState++;
						}
						break;
					case 3:
					case 5:
						v->CLIPcount = 0;
						v->CLIPnumlen = erg;
						v->CLIPState++;
						break;
					case 4:
						if (--(v->CLIPnumlen) <= 0) {
							v->CLIPState = 2;
						}
						break;
					case 6:
						v->Number[v->CLIPcount++] = (char)erg;
						if ((--(v->CLIPnumlen) <= 0) || (v->CLIPcount >= CLIP_NUM_LEN))  {
							v->CLIPState++;
						}
						break;
					default:
						break;
					}
					if (--(v->CLIPlen) <= 0) {
#if defined(CLIP_DEBUG)
						DebugPrintf("(%d):'%s'", clock(), v->Number);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
						TraceCLIP("V23CLIP:%s", (unsigned int)&(v->Number[0]),0);
						if (v->CLIPcrc != 0) {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
							DebugPrintf("CRC-Error(%d): %x\r\n", clock(), v->CLIPcrc);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
							TraceCLIP("POTS(%d):V23CRCERR", clock(),0);
							v->CLIPState = 10;
							return "U";
						}
						TraceCLIP("POTS(%d):CLIPEND", clock(),0);
						if (v->Number[0] == 0) v->Number[0] = 'U'; 
						v->CLIPState = 10;
						return v->Number;
					}
				} else if (v->CLIPState == 0) {
					if ((clock() - v->CLIPTime) > CLIP_TIME_START_DATA) {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
						DebugPrintf("\r\nCLIPTimeout(%d): '%s'\r\n", clock(), v->Number);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
						TraceCLIP("POTS(%d):V23TIMEOUT", clock(),0);
						v->CLIPState = 10;
                        return "";
					}
				} else if (v->CLIPState == -1) {
					if ((clock() - v->CLIPTime) > CLIP_TIME_START_DATA_OH) {
#if defined(CLIP_DEBUG) || defined(CLIP_ERROR)
						DebugPrintf("\r\nCLIPTimeout(%d): '%s'\r\n", clock(), v->Number);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
						TraceCLIP("POTS(%d):V23TIMEOUT", clock(),0);
						v->CLIPState = 10;
                        return "";
					}
				}
			}
		}
	}
	return NULL;
}

/*=====================================================================*\
\*=====================================================================*/
void Block_InitCLIP(unsigned int Chan) {
	if (Chan < (CHAN_MAX - 1)) {
		memset( &(v23[Chan]), 0, sizeof( V23 ));
    	v23[Chan].EffBits = 8;  // parity wird mitgez‰hlt
		v23[Chan].CLIPTime = clock();
#if defined(CLIP_DEBUG)
		DebugPrintf("\r\nInitCLIPDetect(%d)", v23[Chan].CLIPTime);
#endif /*--- #if defined(CLIP_DEBUG) ---*/
		Block_InitDTMF(Chan);
	}
}


/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define debug_C(a)

/*---------------------------------------------------------------------------*\
    _TWISTMAX:     3^2 ->  9.5 dB ::: 2^2 -> 6 dB maximaler Twist
                   3.5^2-> 10,8 dB
    _NOISE:        6^2 -> 15.6 dB minimaler Signal/Rauschabstand
			       4^2 -> 12 dB minimaler Signal/Rauschabstand
    _SIGTHRES:  7000 => Signale  (Normpegel -20 dB) werden detektiert
    			1000 => Signale  (Normpegel -28 dB) werden detektiert
    			7000 => Signale  (Normpegel -20 dB) werden detektiert
              700000 => Normpegel - 0 dB  (quadratische Kennlinie!)
\*---------------------------------------------------------------------------*/

/*--- #define MAX_FREQS 7 ---*/ /*--- ohne A,B,C,D ---*/
#define MAX_FREQS 8 /*--- mit A,B,C,D ---*/
#define ASCII_OUTPUT

#define _TWISTMAX_HighLow 4 /* obere Frequenz lauter als untere -> nur ca. 6 dB Twist zulassen */
#define _TWISTMAX_LowHigh 12/* untere Frequenz lauter als obere -> nur ca. 10,8 dB Twist zulassen */
#define _NOISE_46         8        /* ca. 9dB SNR als minimum, wird nur bei 46-er Goerzel benutzt */
#define _NOISE_103        6 /* wegen DC-Offset-Problemen bei 7140 */       /* ca. 9dB SNR als minimum bei Durchwahl, wird nur bei 103-er Goerzel benutzt */
/*--- #define _NOISE_103        12 ---*/       /* ca. 10,8dB SNR als minimum bei CLIP, wird nur bei 103-er Goerzel benutzt */
/*--- #define _NOISE_103        32 ---*/        /* ca. 15dB SNR als minimum bei Durchwahl, wird nur bei 103-er Goerzel benutzt */
#define _SIGTHRES   7000l

/*---------------------------------------------------------------------------*\
             Koeffizienten fÅr Goertzel
\*---------------------------------------------------------------------------*/
#define _SKALE_SHIFT 10l /* div 1024 */

#define _C46_0  (  920130l/976l)
#define _C46_1  (  669759l/976l)
#define _C46_2  (  406912l/976l)
#define _C46_3  (  136485l/976l)
#define _C46_4  ( -669759l/976l)
#define _C46_5  ( -920130l/976l)
#define _C46_6  (-1365106l/976l)
#define _C46_7  (-1708839l/976l)

#define _C103_0 (  910698l/976l)
#define _C103_1 (  687224l/976l)
#define _C103_2 (  453534l/976l)
#define _C103_3 (  213101l/976l)
#define _C103_4 ( -629626l/976l)
#define _C103_5 ( -964576l/976l)
#define _C103_6 (-1359280l/976l)
#define _C103_7 (-1673454l/976l)

/*---------------------------------------------------------------------------*\
            Variablen fÅr DTMF EmpfÑnger
\*---------------------------------------------------------------------------*/
typedef struct DTMF_S
{
	long Qn_1[MAX_FREQS],Qn_2[MAX_FREQS];
	int  Status;
	long RxSignal[MAX_FREQS];
	long Lastdecode;
	long SampleCount;
	int  Last_f1 , Last_f2;
	long Last_V1, Last_V2;
} DTMF_T;

static DTMF_T dtmf[CHAN_MAX - 1];

/*---------------------------------------------------------------------------*\
             Feedforward Schleife
\*---------------------------------------------------------------------------*/
#if (MAX_FREQS == 8)
#define FeedForward46() { \
    d->RxSignal[0] =  d->Qn_1[0] * d->Qn_1[0]  + d->Qn_2[0]*d->Qn_2[0] -d->Qn_1[0] * ((d->Qn_2[0] * _C46_0)>>_SKALE_SHIFT);\
    d->RxSignal[1] =  d->Qn_1[1] * d->Qn_1[1]  + d->Qn_2[1]*d->Qn_2[1] -d->Qn_1[1] * ((d->Qn_2[1] * _C46_1)>>_SKALE_SHIFT);\
    d->RxSignal[2] =  d->Qn_1[2] * d->Qn_1[2]  + d->Qn_2[2]*d->Qn_2[2] -d->Qn_1[2] * ((d->Qn_2[2] * _C46_2)>>_SKALE_SHIFT);\
    d->RxSignal[3] =  d->Qn_1[3] * d->Qn_1[3]  + d->Qn_2[3]*d->Qn_2[3] -d->Qn_1[3] * ((d->Qn_2[3] * _C46_3)>>_SKALE_SHIFT);\
    d->RxSignal[4] =  d->Qn_1[4] * d->Qn_1[4]  + d->Qn_2[4]*d->Qn_2[4] -d->Qn_1[4] * ((d->Qn_2[4] * _C46_4)>>_SKALE_SHIFT);\
    d->RxSignal[5] =  d->Qn_1[5] * d->Qn_1[5]  + d->Qn_2[5]*d->Qn_2[5] -d->Qn_1[5] * ((d->Qn_2[5] * _C46_5)>>_SKALE_SHIFT);\
    d->RxSignal[6] =  d->Qn_1[6] * d->Qn_1[6]  + d->Qn_2[6]*d->Qn_2[6] -d->Qn_1[6] * ((d->Qn_2[6] * _C46_6)>>_SKALE_SHIFT);\
    d->RxSignal[7] =  d->Qn_1[7] * d->Qn_1[7]  + d->Qn_2[7]*d->Qn_2[7] -d->Qn_1[7] * ((d->Qn_2[7] * _C46_7)>>_SKALE_SHIFT);}
#else /*--- #if (MAX_FREQS == 8) ---*/
#define FeedForward46() { \
    d->RxSignal[0] =  d->Qn_1[0] * d->Qn_1[0]  + d->Qn_2[0]*d->Qn_2[0] -d->Qn_1[0] * ((d->Qn_2[0] * _C46_0)>>_SKALE_SHIFT);\
    d->RxSignal[1] =  d->Qn_1[1] * d->Qn_1[1]  + d->Qn_2[1]*d->Qn_2[1] -d->Qn_1[1] * ((d->Qn_2[1] * _C46_1)>>_SKALE_SHIFT);\
    d->RxSignal[2] =  d->Qn_1[2] * d->Qn_1[2]  + d->Qn_2[2]*d->Qn_2[2] -d->Qn_1[2] * ((d->Qn_2[2] * _C46_2)>>_SKALE_SHIFT);\
    d->RxSignal[3] =  d->Qn_1[3] * d->Qn_1[3]  + d->Qn_2[3]*d->Qn_2[3] -d->Qn_1[3] * ((d->Qn_2[3] * _C46_3)>>_SKALE_SHIFT);\
    d->RxSignal[4] =  d->Qn_1[4] * d->Qn_1[4]  + d->Qn_2[4]*d->Qn_2[4] -d->Qn_1[4] * ((d->Qn_2[4] * _C46_4)>>_SKALE_SHIFT);\
    d->RxSignal[5] =  d->Qn_1[5] * d->Qn_1[5]  + d->Qn_2[5]*d->Qn_2[5] -d->Qn_1[5] * ((d->Qn_2[5] * _C46_5)>>_SKALE_SHIFT);\
    d->RxSignal[6] =  d->Qn_1[6] * d->Qn_1[6]  + d->Qn_2[6]*d->Qn_2[6] -d->Qn_1[6] * ((d->Qn_2[6] * _C46_6)>>_SKALE_SHIFT);}
#endif /*--- #else ---*/ /*--- #if (MAX_FREQS == 8) ---*/
#if (MAX_FREQS == 8)
#define FeedForward103() { \
    d->RxSignal[0] =  d->Qn_1[0] * d->Qn_1[0]  + d->Qn_2[0]*d->Qn_2[0] -d->Qn_1[0] * ((d->Qn_2[0] * _C103_0)>>_SKALE_SHIFT);\
    d->RxSignal[1] =  d->Qn_1[1] * d->Qn_1[1]  + d->Qn_2[1]*d->Qn_2[1] -d->Qn_1[1] * ((d->Qn_2[1] * _C103_1)>>_SKALE_SHIFT);\
    d->RxSignal[2] =  d->Qn_1[2] * d->Qn_1[2]  + d->Qn_2[2]*d->Qn_2[2] -d->Qn_1[2] * ((d->Qn_2[2] * _C103_2)>>_SKALE_SHIFT);\
    d->RxSignal[3] =  d->Qn_1[3] * d->Qn_1[3]  + d->Qn_2[3]*d->Qn_2[3] -d->Qn_1[3] * ((d->Qn_2[3] * _C103_3)>>_SKALE_SHIFT);\
    d->RxSignal[4] =  d->Qn_1[4] * d->Qn_1[4]  + d->Qn_2[4]*d->Qn_2[4] -d->Qn_1[4] * ((d->Qn_2[4] * _C103_4)>>_SKALE_SHIFT);\
    d->RxSignal[5] =  d->Qn_1[5] * d->Qn_1[5]  + d->Qn_2[5]*d->Qn_2[5] -d->Qn_1[5] * ((d->Qn_2[5] * _C103_5)>>_SKALE_SHIFT);\
    d->RxSignal[6] =  d->Qn_1[6] * d->Qn_1[6]  + d->Qn_2[6]*d->Qn_2[6] -d->Qn_1[6] * ((d->Qn_2[6] * _C103_6)>>_SKALE_SHIFT);\
    d->RxSignal[7] =  d->Qn_1[7] * d->Qn_1[7]  + d->Qn_2[7]*d->Qn_2[7] -d->Qn_1[7] * ((d->Qn_2[7] * _C103_7)>>_SKALE_SHIFT);}
#else /*--- #if (MAX_FREQS == 8) ---*/
#define FeedForward103() { \
    d->RxSignal[0] =  d->Qn_1[0] * d->Qn_1[0]  + d->Qn_2[0]*d->Qn_2[0] -d->Qn_1[0] * ((d->Qn_2[0] * _C103_0)>>_SKALE_SHIFT);\
    d->RxSignal[1] =  d->Qn_1[1] * d->Qn_1[1]  + d->Qn_2[1]*d->Qn_2[1] -d->Qn_1[1] * ((d->Qn_2[1] * _C103_1)>>_SKALE_SHIFT);\
    d->RxSignal[2] =  d->Qn_1[2] * d->Qn_1[2]  + d->Qn_2[2]*d->Qn_2[2] -d->Qn_1[2] * ((d->Qn_2[2] * _C103_2)>>_SKALE_SHIFT);\
    d->RxSignal[3] =  d->Qn_1[3] * d->Qn_1[3]  + d->Qn_2[3]*d->Qn_2[3] -d->Qn_1[3] * ((d->Qn_2[3] * _C103_3)>>_SKALE_SHIFT);\
    d->RxSignal[4] =  d->Qn_1[4] * d->Qn_1[4]  + d->Qn_2[4]*d->Qn_2[4] -d->Qn_1[4] * ((d->Qn_2[4] * _C103_4)>>_SKALE_SHIFT);\
    d->RxSignal[5] =  d->Qn_1[5] * d->Qn_1[5]  + d->Qn_2[5]*d->Qn_2[5] -d->Qn_1[5] * ((d->Qn_2[5] * _C103_5)>>_SKALE_SHIFT);\
    d->RxSignal[6] =  d->Qn_1[6] * d->Qn_1[6]  + d->Qn_2[6]*d->Qn_2[6] -d->Qn_1[6] * ((d->Qn_2[6] * _C103_6)>>_SKALE_SHIFT);}
#endif /*--- #else ---*/ /*--- #if (MAX_FREQS == 8) ---*/
/*---------------------------------------------------------------------------*\
            FeedBack Schleife
\*---------------------------------------------------------------------------*/
#if (MAX_FREQS == 8)
#define FeedBack46(x) { \
    Qn  = ((_C46_0 * d->Qn_1[0] )>>_SKALE_SHIFT) - d->Qn_2[0] + (x); d->Qn_2[0] = d->Qn_1[0];  d->Qn_1[0] = Qn;\
    Qn  = ((_C46_1 * d->Qn_1[1] )>>_SKALE_SHIFT) - d->Qn_2[1] + (x); d->Qn_2[1] = d->Qn_1[1];  d->Qn_1[1] = Qn;\
    Qn  = ((_C46_2 * d->Qn_1[2] )>>_SKALE_SHIFT) - d->Qn_2[2] + (x); d->Qn_2[2] = d->Qn_1[2];  d->Qn_1[2] = Qn;\
    Qn  = ((_C46_3 * d->Qn_1[3] )>>_SKALE_SHIFT) - d->Qn_2[3] + (x); d->Qn_2[3] = d->Qn_1[3];  d->Qn_1[3] = Qn;\
    Qn  = ((_C46_4 * d->Qn_1[4] )>>_SKALE_SHIFT) - d->Qn_2[4] + (x); d->Qn_2[4] = d->Qn_1[4];  d->Qn_1[4] = Qn;\
    Qn  = ((_C46_5 * d->Qn_1[5] )>>_SKALE_SHIFT) - d->Qn_2[5] + (x); d->Qn_2[5] = d->Qn_1[5];  d->Qn_1[5] = Qn;\
    Qn  = ((_C46_6 * d->Qn_1[6] )>>_SKALE_SHIFT) - d->Qn_2[6] + (x); d->Qn_2[6] = d->Qn_1[6];  d->Qn_1[6] = Qn;\
    Qn  = ((_C46_7 * d->Qn_1[7] )>>_SKALE_SHIFT) - d->Qn_2[7] + (x); d->Qn_2[7] = d->Qn_1[7];  d->Qn_1[7] = Qn;}
#else /*--- #if (MAX_FREQS == 8) ---*/
#define FeedBack46(x) { \
    Qn  = ((_C46_0 * d->Qn_1[0] )>>_SKALE_SHIFT) - d->Qn_2[0] + (x); d->Qn_2[0] = d->Qn_1[0];  d->Qn_1[0] = Qn;\
    Qn  = ((_C46_1 * d->Qn_1[1] )>>_SKALE_SHIFT) - d->Qn_2[1] + (x); d->Qn_2[1] = d->Qn_1[1];  d->Qn_1[1] = Qn;\
    Qn  = ((_C46_2 * d->Qn_1[2] )>>_SKALE_SHIFT) - d->Qn_2[2] + (x); d->Qn_2[2] = d->Qn_1[2];  d->Qn_1[2] = Qn;\
    Qn  = ((_C46_3 * d->Qn_1[3] )>>_SKALE_SHIFT) - d->Qn_2[3] + (x); d->Qn_2[3] = d->Qn_1[3];  d->Qn_1[3] = Qn;\
    Qn  = ((_C46_4 * d->Qn_1[4] )>>_SKALE_SHIFT) - d->Qn_2[4] + (x); d->Qn_2[4] = d->Qn_1[4];  d->Qn_1[4] = Qn;\
    Qn  = ((_C46_5 * d->Qn_1[5] )>>_SKALE_SHIFT) - d->Qn_2[5] + (x); d->Qn_2[5] = d->Qn_1[5];  d->Qn_1[5] = Qn;\
    Qn  = ((_C46_6 * d->Qn_1[6] )>>_SKALE_SHIFT) - d->Qn_2[6] + (x); d->Qn_2[6] = d->Qn_1[6];  d->Qn_1[6] = Qn;}
#endif /*--- #else ---*/ /*--- #if (MAX_FREQS == 8) ---*/
#if (MAX_FREQS == 8)
#define FeedBack103(x) { \
    Qn  = ((_C103_0 * d->Qn_1[0] )>>_SKALE_SHIFT) - d->Qn_2[0] + (x); d->Qn_2[0] = d->Qn_1[0];  d->Qn_1[0] = Qn;\
    Qn  = ((_C103_1 * d->Qn_1[1] )>>_SKALE_SHIFT) - d->Qn_2[1] + (x); d->Qn_2[1] = d->Qn_1[1];  d->Qn_1[1] = Qn;\
    Qn  = ((_C103_2 * d->Qn_1[2] )>>_SKALE_SHIFT) - d->Qn_2[2] + (x); d->Qn_2[2] = d->Qn_1[2];  d->Qn_1[2] = Qn;\
    Qn  = ((_C103_3 * d->Qn_1[3] )>>_SKALE_SHIFT) - d->Qn_2[3] + (x); d->Qn_2[3] = d->Qn_1[3];  d->Qn_1[3] = Qn;\
    Qn  = ((_C103_4 * d->Qn_1[4] )>>_SKALE_SHIFT) - d->Qn_2[4] + (x); d->Qn_2[4] = d->Qn_1[4];  d->Qn_1[4] = Qn;\
    Qn  = ((_C103_5 * d->Qn_1[5] )>>_SKALE_SHIFT) - d->Qn_2[5] + (x); d->Qn_2[5] = d->Qn_1[5];  d->Qn_1[5] = Qn;\
    Qn  = ((_C103_6 * d->Qn_1[6] )>>_SKALE_SHIFT) - d->Qn_2[6] + (x); d->Qn_2[6] = d->Qn_1[6];  d->Qn_1[6] = Qn;\
    Qn  = ((_C103_7 * d->Qn_1[7] )>>_SKALE_SHIFT) - d->Qn_2[7] + (x); d->Qn_2[7] = d->Qn_1[7];  d->Qn_1[7] = Qn;}
#else /*--- #if (MAX_FREQS == 8) ---*/
#define FeedBack103(x) { \
    Qn  = ((_C103_0 * d->Qn_1[0] )>>_SKALE_SHIFT) - d->Qn_2[0] + (x); d->Qn_2[0] = d->Qn_1[0];  d->Qn_1[0] = Qn;\
    Qn  = ((_C103_1 * d->Qn_1[1] )>>_SKALE_SHIFT) - d->Qn_2[1] + (x); d->Qn_2[1] = d->Qn_1[1];  d->Qn_1[1] = Qn;\
    Qn  = ((_C103_2 * d->Qn_1[2] )>>_SKALE_SHIFT) - d->Qn_2[2] + (x); d->Qn_2[2] = d->Qn_1[2];  d->Qn_1[2] = Qn;\
    Qn  = ((_C103_3 * d->Qn_1[3] )>>_SKALE_SHIFT) - d->Qn_2[3] + (x); d->Qn_2[3] = d->Qn_1[3];  d->Qn_1[3] = Qn;\
    Qn  = ((_C103_4 * d->Qn_1[4] )>>_SKALE_SHIFT) - d->Qn_2[4] + (x); d->Qn_2[4] = d->Qn_1[4];  d->Qn_1[4] = Qn;\
    Qn  = ((_C103_5 * d->Qn_1[5] )>>_SKALE_SHIFT) - d->Qn_2[5] + (x); d->Qn_2[5] = d->Qn_1[5];  d->Qn_1[5] = Qn;\
    Qn  = ((_C103_6 * d->Qn_1[6] )>>_SKALE_SHIFT) - d->Qn_2[6] + (x); d->Qn_2[6] = d->Qn_1[6];  d->Qn_1[6] = Qn;}
#endif /*--- #else ---*/ /*--- #if (MAX_FREQS == 8) ---*/

/*---------------------------------------------------------------------------*\
          decode(): Ausgabe ASCII-Code bzw. Null bei error
\*---------------------------------------------------------------------------*/
#if defined(ASCII_OUTPUT)
static int decode(int f1, int f2) {

    switch(f1) {
    case 0:  switch(f2) { case 4: return (int)'1'; 
                  case 5: return (int)'2'; 
                  case 6: return (int)'3'; 
#if (MAX_FREQS == 8)
                  case 7: return (int)'A'; 
#endif /*--- #if (MAX_FREQS == 8) ---*/
                  default: break;}
         break;
    case 1:  switch(f2) { case 4: return (int)'4'; 
                  case 5: return (int)'5'; 
                  case 6: return (int)'6'; 
#if (MAX_FREQS == 8)
                  case 7: return (int)'B'; 
#endif /*--- #if (MAX_FREQS == 8) ---*/
                  default: break;}
         break;
    case 2:  switch(f2) { case 4: return (int)'7'; 
                  case 5: return (int)'8'; 
                  case 6: return (int)'9'; 
#if (MAX_FREQS == 8)
                  case 7: return (int)'C'; 
#endif /*--- #if (MAX_FREQS == 8) ---*/
                  default: break;}
         break;
    case 3:  switch(f2) { case 4: return (int)'*'; 
                  case 5: return (int)'0'; 
                  case 6: return (int)'#'; 
#if (MAX_FREQS == 8)
                  case 7: return (int)'D'; 
#endif /*--- #if (MAX_FREQS == 8) ---*/
                  default: break;}
         break;
    default: break;
    }
    return 0;
}
#endif /*--- #if defined(ASCII_OUTPUT) ---*/

/*---------------------------------------------------------------------------*\
                Decision46
     in:  RxSignal[i] , Status
     ret: ASCII-Code bei gÅltigem Signal, sonst 0
      oder bei Status=5:  0 kein DTMF mehr, sonst 1
      ( Kriterium:  ca. 9dB Abfall bei f1 und f2)
\*---------------------------------------------------------------------------*/
#if defined(_M_I86)
#pragma warning(disable:4701) /* local variable 'f1', 'f2' may be used without having been initialized */
#endif /*--- #if defined(_M_I86) ---*/
static int Decision(DTMF_T *d) {
    int i,f1,f2,f3;
    long tmp;
    f2 = f3 = MAX_FREQS;
    f1 = i = 0; /*--- erste Freq brauchen wir nicht testen ---*/
    while(++i < MAX_FREQS) {            /*----- finde die 3 grîssten Amplituden -----*/
        tmp=d->RxSignal[i];
        if(f3 == MAX_FREQS || d->RxSignal[f3] < tmp) {
        	if(f2 == MAX_FREQS || d->RxSignal[f2] < tmp ) {
        		if( d->RxSignal[f1] < tmp ) { f3 = f2; f2 = f1; f1 = i; }
        		else 						{ f3 = f2; f2 = i; }
        	} else 							{ f3 = i; }
        }
    }

    tmp = d->RxSignal[f1];
    if((tmp + d->RxSignal[f2]) < _SIGTHRES) return 0;        /*-- Signal zu klein ---*/
	if (f1 > f2) { /* obere Frequenz lauter als untere -> nur ca. 6 dB Twist zulassen */
    	tmp = (tmp/_TWISTMAX_HighLow);
	} else {
    	tmp = (tmp/_TWISTMAX_LowHigh);
	}
    if( d->RxSignal[f2] < tmp )             return 0;        /*----- Twist zu gro· -----*/
	tmp = (d->RxSignal[f2]/2);			
	if( tmp < d->RxSignal[f3])              return 0;        /*----- S/N zu klein -----*/
	if (d->Status == 1) {
        tmp = (d->RxSignal[f1]/_NOISE_46);
	} else {
        tmp = (d->RxSignal[f1]/_NOISE_103);
	}
    if( tmp < d->RxSignal[f3])              return 0;        /*----- S/N zu klein -----*/

#if defined(ASCII_OUTPUT)
    if (f2 > f1) i = decode(f1,f2);
	else         i = decode(f2,f1);
#else /*--- #if defined(ASCII_OUTPUT) ---*/
    if (f2 > f1) {
	    if( (f1 > 3) || (f2 <= 3) )      return 0;        /*----- kein DTMF -----*/
#if (MAX_FREQS == 8)
        if (f2 == 7)
            i = f1 + 13;
        else
#endif /*--- #if (MAX_FREQS == 8) ---*/
            i = f1 + (f1<<1) + (f2 - 3);
    } else {
	    if( (f2 > 3) || (f1 <= 3) )      return 0;        /*----- kein DTMF -----*/
#if (MAX_FREQS == 8)
        if (f1 == 7)
            i = f2 + 13;
        else
#endif /*--- #if (MAX_FREQS == 8) ---*/
            i = f2 + (f2<<1) + (f1 - 3);
    }
    if ((i | 1) == 11) i ^= 1;
#endif /*--- #else ---*/ /*--- #if defined(ASCII_OUTPUT) ---*/
    if((d->Status == 3) && (i != d->Lastdecode)) return 0;
    d->Lastdecode = i;
    d->Last_f1 = f1; d->Last_f2 = f2;
    d->Last_V1 = d->RxSignal[f1]/3;
    d->Last_V2 = d->RxSignal[f2]/3;
    return i;
}
#if defined(_M_I86)
#pragma warning(default:4701) /* local variable 'f1', 'f2' may be used without having been initialized */
#endif /*--- #if defined(_M_I86) ---*/

/*=====================================================================*\
               Initialisierung
\*=====================================================================*/
void Block_InitDTMF(unsigned int Chan) {
    if (Chan < (CHAN_MAX - 1)) {
        memset( &(dtmf[Chan]), 0, sizeof( DTMF_T ));
    }
}

/*=====================================================================*\
\*=====================================================================*/
char Block_RxDTMF(unsigned int Chan, long RxData) {
    long Qn;
    int erg,i;
    DTMF_T *d;
    if (Chan >= (CHAN_MAX - 1)) return 0;

    erg = 0;
 	d = &(dtmf[Chan]);
/*----------------------------------------------------------------------------*/
    switch(d->Status) {
    /*---------------------------------------------  Warte auf DTMF -----*/
    case 0:                              /*----- 46 Punkte Goertzel -----*/
        FeedBack46(RxData);
        if(++(d->SampleCount) == 46) d->Status++;
        break;
    /*--------------------------------------------------------------------*/
    case 1:                      /*----- Auswertung Goertzel 46 Pkte -----*/
        for(i=0;i<MAX_FREQS;i++)   {d->Qn_1[i] >>=5; d->Qn_2[i] >>= 5;}
        FeedForward46();
        if((Decision(d))==0) d->Status = 0;  else d->Status++;
        for(i=0;i<MAX_FREQS;i++) { d->Qn_1[i] = d->Qn_2[i] = 0; }
        d->SampleCount = 0;
        break;
    /*-------------------------------------------  Verifikation DTMF -----*/
    case 2:                              /*----- 103 Punkte Goertzel -----*/
    case 4:                       /*----- Warte bis Ende Tastendruck -----*/
        FeedBack103(RxData);
        if(++(d->SampleCount) == 103) d->Status++;
        break;
    /*--------------------------------------------------------------------*/
    case 3:
        debug_C('?');
        for(i=0;i<MAX_FREQS;i++) { d->Qn_1[i] >>=5; d->Qn_2[i] >>= 5; }
        FeedForward103();
        if((erg=Decision(d))==0) d->Status = 0;  else d->Status++;
        if(erg!=0) {
            debug_C(erg);
        }
        for(i=0;i<MAX_FREQS;i++) { d->Qn_1[i] = d->Qn_2[i] = 0; }
        d->SampleCount = 0;
        break;

    /*--------------------------------------------------------------------*/
    case 5:
        debug_C('_');
        for(i=0;i<MAX_FREQS;i++) { d->Qn_1[i] >>=5; d->Qn_2[i] >>= 5; }
        FeedForward103();
        /*----- Taste noch gedrÅckt ??? -----*/
        if (   (d->RxSignal[d->Last_f1] < d->Last_V1)
             &&(d->RxSignal[d->Last_f2] < d->Last_V2) )  d->Status = 0; /*----- Taste losgelassen ----*/
        else d->Status--;
        for(i=0;i<MAX_FREQS;i++) { d->Qn_1[i] = d->Qn_2[i] = 0; }
        d->SampleCount = 0;
        break;
    /*--------------------------------------------------------------------*/
    default: break;
    }
/*--------------------------------------------- Ende 4 kHz -------------------*/
	return (char)erg;
}
