#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/

#include "config.h"
#include "ecdebug.h"
#include "ec_types.h"
#include "adaptor_statemachine.h"
#include "ec_output.h"

#if SOCKET_SNIFFER
#	include "pcmlink_main.h"
#endif

#if defined(NUM_EC_INSTANCES) || defined(WIN32)
#if NUM_EC_INSTANCES!=0

#include "intecho.h"
#include "fftlib.h"
#if defined(__TMS320C55X__)
#	include "messageBox.h"
#endif

/*#define FLMS_BLOCK_LEN  64*/
/*#define FLMS_FFT_LEN      (2*FLMS_BLOCK_LEN)*/
#define Lxx  (FLMS_BLOCK_LEN)
#define Cxx  (FLMS_FFT_LEN)
#define Nxx  ( FLMS_FFT_LEN - FLMS_BLOCK_LEN )  // maximale Koeffizientenlaenge // 256 - 128 = 128

#define ShiftW  15
#define SkaleW  (1L << (ShiftW-1))
#define W0 		0 // Acoustic coupling ???
#ifndef NULL
#	define NULL (void *)0
#endif

static void	FLMS_ClearH(		INT_ECHO_FLMS *p );


#if COMPILE_PLAYGROUND
	static void Playground_01( void );
	static void Playground_02( void );
	static void Playground_03( void );
	static void Playground_04( void );
	static void Playground_05( void );
	static void Playground_06( void );
	static void Playground_07( void );
	static void Playground_08( void );
#endif //COMPILE_PLAYGROUND


#if defined(__TMS320C55X__) && !defined(ECHO_SIM)
#	pragma DATA_SECTION( X,			"tdm_section");
#	pragma DATA_SECTION( ypsilon,	"tdm_section");
#	pragma DATA_SECTION( errstab,	"tdm_section");
#endif

static COMPLEX	X[COMPLEX_FFT_LEN];     // FFT of tx samples

#if ERRSTAB_4BYTE_ALIGNED
	static COMPLEX 	ypsilon[FLMS_BLOCK_LEN];        /*--- Achtung! C55 TI-FFT: alle FFT Buffer muessen 32 Bit aligned sein! ---*/
#else
	static tReal  	ypsilon[FLMS_FFT_LEN];        /*--- Achtung! C55 TI-FFT: alle FFT Buffer muessen 32 Bit aligned sein! ---*/
#endif

//#error
#if ERRSTAB_4BYTE_ALIGNED
	static COMPLEX errstab[FLMS_BLOCK_LEN];
#else
	#if defined(__TMS320C55X__)
		static tReal errstab[FLMS_FFT_LEN + 1];
	#else
		static tReal errstab[FLMS_FFT_LEN];
	#endif/*--- #if defined(__TMS320C55X__) ---*/

#endif



#if 0
void Playground()
{
	//EC_DBG(("\nPlayground() %s\n", gProcessorName ));
	//Playground_01();
	//Playground_02();
	//Playground_03();
	//Playground_04();
	//Playground_05();
	//Playground_06();
	//Playground_07();
	//Playground_08();
	//EC_DBG(("\n"));

#if COMPILE_PLAYGROUND
	if( 0 )
	{
		Playground_01();
		Playground_02();
		Playground_03();
		Playground_04();
		Playground_05();
		Playground_06();
		Playground_07();
		Playground_08();
	}
#endif
}
#endif

#if COMPILE_PLAYGROUND
static void Playground_01()
{
	tReal2 	s0		= 0x20000000;
	int		ns_s0	= 16;
	tReal2 	a0		= 0x2f001000;
	int		ns_a0	= 4;

	PNT_FCT;
	{

		tReal2 	s		= s0;
		int		ns_s	= ns_s0;
		tReal2 	a		= a0;
		int		ns_a	= ns_a0;

		int		na		= 0;
		int		ns		= 0;
		int		diff	= 0;
		int		ns1		= 0;

		NORM32( a, na );
		na--;
		NORM32( s, ns );
		ns--;
		diff	= ns_a - ns_s;
		ns1		= 0;

		EC_DBG(("\n")); pntx( s ); pnt( ns_s ); pnt( ns ); pntx( a ); pnt( ns_a ); pntn( na );

		if( ns )
		{
			EC_DBG(("error sum is not normated ")); pntxn( s );
		}

		if( diff > 0 )
		{
			a 		>>= diff;
			ns_a 	-= diff;
		}
		else
		{
			diff = -diff;
			s 		>>= diff;
			ns_s 	-= diff;
		}
		if( ns_a != ns_s )
		{
			EC_DBG(("error one element is not normated ")); pnt( ns ); pntn( na );
		}


		pntx( s ); pnt( ns_s ); pnt( ns ); pntx( a ); pnt( ns_a ); pntn( na ); EC_DBG(("\n"));

		s 		+= a;
		NORM32( s, ns1 );
		ns1--;
		s 		<<= ns1;
		ns_s	+= ns1;

		pntx( s ); pnt( ns_s ); pnt( ns ); pntx( a ); pnt( ns_a ); pntn( na );

		s0	= s;
		ns_s0	= ns_s;
	}
		pntx( s0 ); pntn( ns_s0 );
}


static void Playground_02()
{
	tReal x	= 0x7fff;
	tReal y	= 0x8000;
	tReal xs	= x >> 2 ;
	tReal ys	= y >> 2 ;
	tReal2 xsc	= (tReal2)( x >> 2 );
	tReal2 ysc	= (tReal2)( y >> 2 );

	tReal2 xsq	= xsc * xsc;
	tReal2 ysq	= ysc * ysc;

	PNT_FCT;
	EC_DBG(("x %d %x\n", x, x ));
	EC_DBG(("xs %d %x\n", xs, xs ));
	EC_DBG(("xsc "D8" "X8"\n", xsc, xsc ));
	EC_DBG(("xsq "D8" "X8"\n", xsq, xsq ));

	EC_DBG(("y %d %x\n", y, y ));
	EC_DBG(("ys %d %x\n", ys, ys ));
	EC_DBG(("ysc "D8" "X8"\n", ysc, ysc ));
	EC_DBG(("ysq "D8" "X8"\n", ysq, ysq ));

}



static void Playground_03()
{
	tReal x	= 0;
	tReal y	= 0x13fe;

	tReal nx	= 0;
	tReal ny	= 0;

	tReal nmx	= 0;
	tReal nmy	= 0;

	tReal xn	= 0;
	tReal yn	= 0;

	tReal2 xn2	= 0;
	tReal2 yn2	= 0;

	PNT_FCT;
	NORM16( x, nx );
	NORM16( y, ny );

	nmx	= nx;
	nmy	= ny;

	xn	= x << nmx;
	yn	= y << nmy;

	xn2	= (tReal2)( xn >> 2 ) * (tReal2)( xn >> 2 );
	yn2	= (tReal2)( yn >> 2 ) * (tReal2)( yn >> 2 );



	EC_DBG(("x %d %x\n", x, x ));
	EC_DBG(("nx %d\n", nx));
	EC_DBG(("nmx %d\n", nmx ));
	EC_DBG(("xn %d %x\n", xn, xn ));
	EC_DBG(("xn2 "D8" "X8"\n", xn2, xn2 ));
	EC_DBG(("\n"));

	EC_DBG(("y %d %x\n", y, y ));
	EC_DBG(("ny %d\n", ny));
	EC_DBG(("nmy %d\n", nmy ));
	EC_DBG(("yn %d %x\n", yn, yn ));
	EC_DBG(("yn2 "D8" "X8"\n", yn2, yn2 ));
	EC_DBG(("\n"));
}


static void Playground_04()
{
	tReal2			sum 	= 0x0800000;
	tReal		wr		= 0x0001;
	tReal		wi		= 0x0001;
	tReal		vr		= 0x0001;
	tReal		vi		= 0x0001;

	int 		nwr 	= 0;
	int 		nwi 	= 0;
	int 		nvr 	= 0;
	int 		nvi 	= 0;
	int 		nw		= 0;
	int 		nv		= 0;
	tReal2	wrn		= 0; 	// >> 1 to avoid overflow when squaring
	tReal2	win		= 0;
	tReal2	vrn		= 0;
	tReal2	vin		= 0;
	tReal2 	pw		= 0;  // power
	tReal2 	pv		= 0;  // power
	int		npw		= 0;
	int		npv		= 0;
	tReal2	pwn		= 0;
	tReal2	pvn		= 0;

	tReal2			a		= 0;
	int	 			ns_a	= 0; 	// number of total shifts, the shifts
	// the 4 shifts >> 1 are ignored because this shift is
	// performed on every element
	int na1		= 0;
	int nsum1	= 0;

	PNT_FCT;

	NORM16( wr, nwr );
	NORM16( wi, nwi  );
	NORM16( vr, nvr );
	NORM16( vi, nvi );
	nw		= MIN( nwr, nwi );
	nv		= MIN( nvr, nvi );
	wrn		= (tReal2)( ( wr << nw ) >> 1 );	// >> 1 to avoid overflow when squaring
	win		= (tReal2)( ( wi << nw ) >> 1 );
	vrn		= (tReal2)( ( vr << nv ) >> 1 );
	vin		= (tReal2)( ( vi << nv ) >> 1 );
	pw		= wrn * wrn + win * win;  // power
	pv		= vrn * vrn + vin * vin;  // power
	NORM32( pw, npw );
	NORM32( pv, npv );
	pwn		= ( pw << npw ) >> 16;
	pvn		= ( pv << npv ) >> 16;

	a		= pwn * pvn;
	ns_a	= 2 * nw + npw + 2 * nv + npv; 	// number of total shifts, the shifts
	// the 4 shifts >> 1 are ignored because this shift is
	// performed on every element
	NORM32( a, na1 );
	na1--;
	NORM32( sum, nsum1 );
	nsum1--;

	if( na1 < 0 )
	{
		EC_DBG(("error: na1 negative ")); pntxn( na1 );
	}

	if( nsum1 )
	{
		EC_DBG(("error sum is not normated")); pntxn( sum );
	}

	UNUSED_VAR( ns_a );

	EC_DBG(("\n"));
	pntx( wr );	pnt( nwr );	pnt( nw );	pntxn( wrn );
	pntx( wi );	pnt( nwi ); pnt( nw );	pntx( win ); pntx( pw ); pnt( npw ); pntxn( pwn );
	EC_DBG(("\n"));
	pntx( vr );	pnt( nvr );	pnt( nv );	pntxn( vrn );
	pntx( vi );	pnt( nvi ); pnt( nv );	pntx( vin ); pntx( pv ); pnt( npv ); pntxn( pvn );
	pntx( a); pntn( na1 );
	EC_DBG(("\n"));


}

static void Playground_05()
{
	tReal2 w = 0;//0x0001;
	tReal2 v = 2;//0x7fff;
	short xtmp	= 0x7fff;
	tReal2 x = (tReal2)xtmp;

	short 	nw	= 0;
	short 	nv	= 0;
	short 	nx	= 0;
	tReal2	wn	= 0;
	tReal2	vn	= 0;
	tReal2	xn	= 0;

	tReal2	wm	= 0;
	tReal2	vm	= 0;
	tReal2	xm	= 0;

	PNT_FCT;
	NORM32( w, nw );
	NORM32( v, nv );
	NORM32( x, nx );

	wn	= w << nw;
	vn	= v << nv;
	xn	= x << nx;

	wm	= wn >> nw;
	vm	= vn >> nv;
	xm	= xn >> nx;

	EC_DBG((" v "X8" nv %d vn "X8" vm "X8"\n", v, nv, vn, vm));
	EC_DBG((" w "X8" nw %d wn "X8" wm "X8"\n", w, nw, wn, wm));
	EC_DBG((" x "X8" nx %d xn "X8" xm "X8"\n", x, nx, xn, xm));
}


void Playground_06( void )
{
#ifdef CONFIG_MIPS_UR8
	int x0 = 0x00000000;
	int x1 = 0x00001000;
	int x2 = 0xffffffff;
	int x3 = 0xff0f0000;

	int y0	= x0;
	int y1	= x1;
	int y2	= x2;
	int y3	= x3;

	int z0	= x0;
	int z1	= x1;
	int z2	= x2;
	int z3	= x3;

	int n0	= 0;
	int n1	= 0;
	int n2	= 0;
	int n3	= 0;

	int s0	= 0;
	int s1	= 0;
	int s2	= 0;
	int s3	= 0;

	PNT_FCT;
	NORM32MIN2( x0, n0 );
	NORM32MIN2( x1, n1 );
	NORM32MIN2( x2, n2 );
	NORM32MIN2( x3, n3 );

	s0 = x0 << n0;
	s1 = x1 << n1;
	s2 = x2 << n2;
	s3 = x3 << n3;

	CLZ( y0 ); CLZ( y1 ); CLZ( y2 ); CLZ( y3 );
	CLO( z0 ); CLO( z1 ); CLO( z2 ); CLO( z3 );

	pntx( x0 ); pnt( y0 );	pnt( z0 );	pnt( n0 );	pntxn( s0 );
	pntx( x1 ); pnt( y1 );	pnt( z1 );	pnt( n1 );	pntxn( s1 );
	pntx( x2 ); pnt( y2 );	pnt( z2 );	pnt( n2 );	pntxn( s2 );
	pntx( x3 ); pnt( y3 );	pnt( z3 );	pnt( n3 );	pntxn( s3 );

#endif
}


void Playground_07( void )
{
	tReal2 w = -1;//0x0001;
	tReal2 v = 2;//0x7fff;
	short xtmp	= 0x7fff;
	tReal2 x = (tReal2)xtmp;

	short nw	= 0;
	short nv	= 0;
	short nx	= 0;

	tReal2		wn	= 0;
	tReal2		vn	= 0;
	tReal2		xn	= 0;

	tReal2		wm	= 0;
	tReal2		vm	= 0;
	tReal2		xm	= 0;

	PNT_FCT;
	NORM32( w, nw );
	NORM32( v, nw );
	NORM32( x, nx );

	wn	= w << nw;
	vn	= v << nv;
	xn	= x << nx;

	wm	= wn >> nw;
	vm	= vn >> nv;
	xm	= xn >> nx;

	EC_DBG((" v "X8" nv %d vn "X8" vm "X8"\n", v, nv, vn, vm));
	EC_DBG((" w "X8" nw %d wn "X8" wm "X8"\n", w, nw, wn, wm));
	EC_DBG((" x "X8" nx %d xn "X8" xm "X8"\n", x, nx, xn, xm));

	//EC_DBG((" v "X8" nv %d vn "X8" vm "X8"\n", v, nv, vn, vm));
	//EC_DBG((" w "X8" nw %d wn "X8" wm "X8"\n", w, nw, wn, wm));
	//EC_DBG((" x "X8" nx %d xn "X8" xm "X8"\n", x, nx, xn, xm));
}

void Playground_08( void )
{
#if CONFIG_MIPS
	int x0 = 0x00000000;
	int x1 = 0xffffffff;
	int x2 = 0xffff0000;
	int x3 = 0xff0f0000;

	short y0 = 0x0000;
	short y1 = 0xffff;
	short y2 = 0xffff;
	short y3 = 0xff0f;

	int n16_0	= 0;
	int n16_1	= 0;
	int n16_2	= 0;
	int n16_3	= 0;
	int n32_0	= 0;
	int n32_1	= 0;
	int n32_2	= 0;
	int n32_3	= 0;
	int n32_min2_0	= 0;
	int n32_min2_1	= 0;
	int n32_min2_2	= 0;
	int n32_min2_3	= 0;

	PNT_FCT;
	NORM16( y0, n16_0);
	NORM16( y1, n16_1);
	NORM16( y2, n16_2);
	NORM16( y3, n16_3);
	NORM32( x0, n32_0);
	NORM32( x1, n32_1);
	NORM32( x2, n32_2);
	NORM32( x3, n32_3);
	NORM32MIN2( x0, n32_min2_0);
	NORM32MIN2( x1, n32_min2_1);
	NORM32MIN2( x2, n32_min2_2);
	NORM32MIN2( x3, n32_min2_3);

	pntx( x0 ); pnt( n32_0 );	pntn( n32_min2_0 );
	pntx( x1 ); pnt( n32_1 );	pntn( n32_min2_1 );
	pntx( x2 ); pnt( n32_2 );	pntn( n32_min2_2 );
	pntx( x3 ); pnt( n32_3 );	pntn( n32_min2_3 );

	pntx( y0 ); pntn( n16_0 );
	pntx( y1 ); pntn( n16_1 );
	pntx( y2 ); pntn( n16_2 );
	pntx( y3 ); pntn( n16_3 );
#endif //CONFIG_MIPS
}
#endif




void FLMS_ResetCoefs( INT_ECHO_FLMS * p )
{
    int i;

	for (i=0;i < (Cxx>>1); i++) {
		p->W[i].re = 0;
		p->W[i].im = 0;

		p->WAct[i].re = 0;
		p->WAct[i].im = 0;
	}
}

/*---------------------------------------------------------------------------*\
	reset > 0: new_coeffs
\*---------------------------------------------------------------------------*/
static void FLMS_ClearH( INT_ECHO_FLMS * p )
{
    int i;

	FLMS_ResetCoefs( p );

	for (i=0;i < FLMS_FFT_LEN; i++) {
        p->x[i] = 0;
    }
	p->cntDown_PrintCoefsMIPS	= 0;
}


void FLMS_Reset( INT_ECHO_FLMS *pEC, unsigned int bResetCoefs )
{
	/* set memory to zero except W */
	/* int memsize = sizeof(INT_ECHO_FLMS) - sizeof(pEC->W);*/
	/* unsigned char *pcc = (unsigned char *)pEC;*/

	if( bResetCoefs ) {
		FLMS_ClearH( pEC );
	}

#if !defined(__TMS320C55X__) || defined(USE_AVM_FFT)
	pEC->fft = FftInit( FLMS_BLOCK_LEN, 1 );
	if( !pEC->fft ) {
		EC_DBG(("[ECHO][ERR] Echo FFT length %d not supported\n",FLMS_BLOCK_LEN));
	}
#endif/*--- #if !defined(__TMS320C55X__) ---*/
}


void FLMS_CopyCoefs_ActToExp( INT_ECHO_FLMS * p )
{
#	if SUPPRESS_COPY_ACT_TO_EXP
		UNUSED_VAR( p );
		return;
#	else
	    int i;
		for (i=0;i < (Cxx>>1); i++)
		{
			p->W[i].re = p->WAct[i].re;
			p->W[i].im = p->WAct[i].im;
		}
#	endif
}


void FLMS_CopyCoefs_ExpToAct( INT_ECHO_FLMS * p )
{
    int i;
	//EC_DBG(("XYZ FLMS_CopyCoefs_ExpToAct\n"));
	for (i=0;i < (Cxx>>1); i++)
	{
		const tReal	reAct	= p->WAct[i].re;
		const tReal	imAct	= p->WAct[i].im;
		const int	s		= adaptorConsts.partialUpdateShift;

		p->WAct[i].re = reAct - ( reAct >> s ) + ( p->W[i].re >> s );
		p->WAct[i].im = imAct - ( imAct >> s ) + ( p->W[i].im >> s );
	}
}


#if TWIDDLE_FILTER_ADAPTATION
#	define ShiftP  8	// step size bestimmt Adaptionsgeschwindigkeit
//#	define ShiftP  4	// step size bestimmt Adaptionsgeschwindigkeit
#else
//#	define MU_SHIFT	1
//#	define ShiftP	( 16 - MU_SHIFT )
#	define ShiftP  15	// step size bestimmt Adaptionsgeschwindigkeit
#endif


#define EPSILON 2 // division overflow inhibit

//#define PPP(p) ((((tReal2)(p))>>ShiftP) + (tReal2)EPSILON)
#define PPP( p ) ( ( ( p ) >> ShiftP ) + EPSILON )

#define FREQ_TO_IDX(freq)  ((freq) / (4000 / 256 * 2))
/*--------------------------------------------------------------------------------*\
 * wenn das Signal im Bereich von (Dialtone-Range - div. Laender)
 * erkannt wird, sofort NLP ausschalten
 * Verhaeltnis TxPower zu Spektralpower experimentell
 * ret: 0 keine Aenderung
\*--------------------------------------------------------------------------------*/
int FLMS_DialtoneDetector( tReal2 TxPower) {
    int ret;
    tReal2 pow[6];
    int idx = FREQ_TO_IDX(425) - 3;
    unsigned int i;
    for(i = 0; i < sizeof(pow) / sizeof(pow[0]); i++) {
        pow[i] = X[idx].re * (tReal2)X[idx].re + X[idx].im * (tReal2)X[idx].im;
        idx++;
    }
    if(
        /*--- Dialtone im Bereich 410 - 460 Hz ---*/
        (pow[3] > pow[1]) &&
        (pow[3] > pow[5]) &&
        (pow[2] > pow[1]) &&
        (pow[3] > pow[4]) &&
        (pow[2] + pow[3] + pow[4] > TxPower / 2)) {
        /*--- EC_DBG(("<NLP off>")); ---*/
        ret = 1;
    }else if(
        /*--- Dialtone im 350 Hz und 440 Hz ---*/
        (pow[3] > pow[1]) &&
        (pow[3] > pow[5]) &&
        (pow[4] > pow[5]) &&
        (pow[0] > pow[1]) &&
        (pow[0] + pow[3] > TxPower / 2)) {
        ret = 2;
    } else {
        ret = 0;
    }
#if !defined(NDEBUG)
    {
    static int disp = 0;
    if(disp++ > 100) {
        disp = 0;
        //EC_DBG(("pow "D8" "D8" "D8" "D8" "D8" "D8" TxPower "D8" nlp-off: %d\n", pow[0] / 256, pow[1] / 256, pow[2] / 256, pow[3] / 256, pow[4] / 256, pow[5] / 256,  TxPower / 256, ret));
   }
   }
#endif/*--- #if !defined(NDEBUG) ---*/
    return ret;
}

tReal * FLMS_Filter( INT_ECHO_FLMS *pEC, int bUseActiveFilter )
{
	int 		i = 0;
#if ERRSTAB_4BYTE_ALIGNED
	tReal *		y = (tReal *)Get_y();
#else
	tReal *		y = Get_y();
#endif
	COMPLEX *	Y = (COMPLEX *)y;	// Korrekturterm im Frequenzbereich
	COMPLEX *	W = NULL;			// Filterkoeffizienten


	if( bUseActiveFilter )
	{
		W	= pEC->WAct;
	}
	else
	{
		W	= pEC->W;
	}
    /*------------------------------------ x array füllen X berechnen ---------*/
	/* 50% Overlap of tx, if not done by caller */
    /* for(i=0;i<Nxx;i++) {x[i] = x[i+Lxx]; } */
    /* for(k=0;i<Cxx;i++) {x[i] = tx[k++];}   */
	/*-------------------------------------------------------------------------------*/

    for (i=1;i<(Cxx>>1);i++) {	// 128
		/* CMULT(Y[i],X[i],W[i]); */
        Y[i].re = (tReal)((X[i].re * (tReal2)W[i].re - X[i].im * (tReal2)W[i].im + (tReal2)SkaleW)>>ShiftW);
        Y[i].im = (tReal)((X[i].re * (tReal2)W[i].im + X[i].im * (tReal2)W[i].re + (tReal2)SkaleW)>>ShiftW);


		/*------------------------------ powermessung hier !!! -----*/
/*      Px[i] >>= 1;
        Px[i] += (X[i].re * X[i].re + X[i].im * X[i].im)>>1;
        pEC->P += pEC->Px[i]>>8; */
    }
    /*------------------------------- Gleichspannung + Nyqist extra ------------*/
    Y[0].re = (X[0].re * (tReal2)W[0].re + (tReal2)SkaleW)>>ShiftW;
    Y[0].im = (X[0].im * (tReal2)W[0].im + (tReal2)SkaleW)>>ShiftW;

    /*------------------------------ powermessung hier !!! -----*/
/*    Px[0]      >>= 1;
      Px[0]      += (X[0].re*X[0].re)>>1;
      Px[Cxx>>1] >>= 1;
      Px[Cxx>>1] += (X[0].im*X[0].im)>>1;
*/
	if(InverseRFft( pEC->fft, (COMPLEX*)(y),Y, FLMS_FFT_LEN)) {
		// y: Korrekturterm im Zeitbereich
        /*--- ovr aufgetreten ---*/
        EC_DBG(("EC reset"));
        FLMS_ClearH(pEC);
    }

	return &y[Nxx];  // Nxx = 128
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define WSHIFT 9
#define WSHIFT_CORR		( 1 << ( WSHIFT - 1 ) )


#define SH 15


#if NO_DIVISION
static tReal2 NewCoefExp( tReal w_old, tReal2 c, tReal2 P, int i )
{
	tReal2 	w_orig	= w_old + (tReal2)(((tReal2)c/( ( ( P ) >> ShiftP ) + EPSILON )));
	tReal2	K_orig	= (tReal2)(((tReal2)c/( ( ( P ) >> ShiftP ) + EPSILON )));
	//float	K_exact	= ( (float)c / (float)P ) * (float)( 1 << ShiftP );
	float	K_exact	= ( (float)c * (float)( 1 << ShiftP ) )/ (float)P;
	tReal2	w_noDiv	= 0;
	tReal2	w_exact	= 0;
	tReal2	w;
	tReal	w_new;


	UNUSED_VAR( w_exact );
	UNUSED_VAR( w_orig );
	UNUSED_VAR( K_exact );
	UNUSED_VAR( K_orig );

	{
		tReal2	clz;
		tReal2	nBits;
		clz		= ( P >> ShiftP ) + 2;
		CLZ( clz );
		nBits	= 32 - clz;
		w_noDiv	= w_old + ( c >> nBits );
	}

	{
		int 		cP		= P;
		tReal2		K;			// Korrekturterm
		int 		nBitsP;
		tReal		nRShifts;

		CLZ( cP );
		nBitsP		= 32 - cP;
		nRShifts	= nBitsP - ShiftP;

		if( nRShifts > 31 )
		{
			K = 0;
		}
		else
		{
			if( nRShifts >= 0 ) { 	K	= c >> nRShifts; }
			else { 					K	= c << -nRShifts; }
		}

		{
			//float x;
			//pnt( w_old );
			//pnt( c ); pnt( K ); pnt( K_orig );
			//EC_DBG(("K_exact % 10.3f  ", K_exact ));
			//pnt( nRShifts ); pnt( P ); pnt( K );
			//pnt( P  >> ShiftP );
			if( w_old )
			{
				//float x_orig	= (float)K_orig / (float)w_old;
				//float x_exact	= (float)K_exact / (float)w_old;
				//EC_DBG(("x_orig % 8.3f ", x_orig ));
				//EC_DBG(("x_exact % 8.3f\n", x_exact ));
			}
			else
			{
				//EC_DBG(("\n"));
			}
			//EC_DBG(("\n"));
		}

		w_noDiv	= w_old + K;
		w_exact	= w_old + (tReal2)K_exact;
	}

	//{
	//	clz		= P;
	//	CLZ( clz );
	//	nBits	= 32 - clz;
	//	w_noDiv	= w_old + ( ( c >> nBits ) << ShiftP );
	//}

	//w	= w_orig;
	w	= w_noDiv;
	//w	= w_exact;

	if( w >  32767 )
	{
		EC_DBG(("NewCoefExp() overflow,  \ti %8d, w 0x%08x %8d\n", i, w, w ));
		w =  32767;
	}
	if( w < -32768 )
	{
		EC_DBG(("NewCoefExp() underflow, \ti %8d, w 0x%08x %8d\n", i, w, w));
		w = -32768;
	}

	w_new =  (tReal)(w);

	return w_new;
}

#define NEW_COEFF_EXP( w_new, w_old, c, P, i ) {\
		tReal2 w = NewCoefExp( w_old, c, P, i );\
		w_new =  (tReal)(w);\
}
#endif


#if NO_DIVISION
#define NEW_COEFF	NEW_COEFF_EXP
#else
#define NEW_COEFF	NEW_COEFF_ORIG
#endif

#define NEW_COEFF_ORIG( w_new, w_old, c, P, i ) {\
		tReal2 w = w_old + (tReal2)(((tReal2)c/PPP(P)));\
		if( w >  32767 ) w =  32767;\
		if( w < -32768 ) w = -32768;\
		w_new =  (tReal)(w);\
}


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int FLMS_Adaptor(const tReal *ex, ECVARS *p )
{
	INT_ECHO_FLMS *		pEC	= &p->flms;
	int i,k, adapt = 0;
    tReal2 cxRe,cxIm;

#if ERRSTAB_4BYTE_ALIGNED
	tReal * errs_tReal 	= (tReal *)errstab;
	COMPLEX *E 			= errstab;
	COMPLEX *W 			= pEC->W;			// Filterkoeffizienten, Frequenzbereich
	tReal2 P;

	// 128 Nullen in errs_tReal, dann 128 ex-Werte
    for (i=0;i<Nxx;i++) { errs_tReal[i] = 0; }			// Nxx	= 128
    for (k=0;i<Cxx;i++) { errs_tReal[i] = ex[k++]; }	// Cxx	= 256

	ForwardRFft( pEC->fft, E ,E , FLMS_FFT_LEN);
	//korrigiertes Signal von der Echoquelle, Frequenzbereich
	// FFT der Error-Werte
#else
	#if defined(__TMS320C55X__)
		tReal *errs = (tReal *)((long)&errstab[1] & ~0x1); /*--- 32 Bit aligned when using TI FFT (obsolete)! ---*/
	#else
		tReal *errs = errstab;
	#endif/*--- #if defined(__TMS320C55X__) ---*/
	COMPLEX *E = (COMPLEX *)errs;
	COMPLEX *W = pEC->W;			// Filterkoeffizienten, Frequenzbereich
	tReal2 P;

	/*-------------------------------------- error berechnung ---------------*/
    for (i=0;i<Nxx;i++)  errs[i] = 0;			// Nxx	= 128
    for (k=0;i<Cxx;i++) {errs[i] = ex[k++];}	// Cxx	= 256
	// 128 Nullen in errs, dann 128 ex-Werte

	ForwardRFft( pEC->fft, E,(COMPLEX*)(errs), FLMS_FFT_LEN);
#endif

	/*-------------------------- Leistungsabschätzung Gamma = 0.5 -----------*/
    for (i=1;i<((Cxx>>1));i++) {
		/* CMULTCONJ(cx,E[i],X[i]); */
        cxRe = (E[i].re * (tReal2)X[i].re + E[i].im * (tReal2)X[i].im);	// e(n)*x(n), re
        cxIm = (E[i].im * (tReal2)X[i].re - E[i].re * (tReal2)X[i].im);	// e(n)*x(n), im


		/* TD:             mu * e(n)*x(n) */
		/* w(n+1) = w(n) + -------------- */
		/*                 x(n)*x(n) +eps */
		P 		= (X[i].re * (tReal2)X[i].re + X[i].im * (tReal2)X[i].im);	// Energie des Signals der Echoquelle
		NEW_COEFF(E[i].re,W[i].re,cxRe,P, i);		//
		NEW_COEFF(E[i].im,W[i].im,cxIm,P, i);

//#define NEW_COEFF( w_new, w_old, c, P ) {
//		tReal2 w	= w_old + (tReal2)( ( (tReal2)c / PPP( P ) ) );

					//= w_old + (tReal2)( ( (tReal2)c / ( ( ( (tReal2)( P ) ) >> ShiftP ) + (tReal2)EPSILON ) ) );



					//= w_old + (tReal2)( ( (tReal2)c / ( ( ( (tReal2)( P ) ) >> ( 16 - MU_SHIFT ) ) + (tReal2)EPSILON ) ) );

		//if( w >  32767 ) w =  32767;
		//if( w < -32768 ) w = -32768;
		//w_new =  (tReal)(w);
//}

//#define PPP(p) ((((tReal2)(p))>>ShiftP) + (tReal2)EPSILON)
//#define EPSILON 2 // division overflow inhibit


		/*
		E	= W + cx / ( P >> ShiftP );
			= W + E * X / ( P >> ShiftP ); // alte Filerkoefizienten +
			= W + E * X / ( P >> ( 16 - MU_SHIFT ) ); // alte Filerkoefizienten +

																Fehlersignal * Signal der Echoquelle * mu
		neue Filterkoeffizienten = alte Filterkoeffizienten + -----------------------------------------
																     Energie der Echoquelle


		neue Filterkoeffizienten = alte Filterkoeffizienten + relative Projektion des Fehlersignals auf das
																Signal der Echoquelle * mu
		*/

    }

    /*--------- Gleichspannung + Nyqist extra ---*/
	cxRe = (E[0].re * (tReal2)X[0].re);
    cxIm = (E[0].im * (tReal2)X[0].im);

	P = (X[0].re * (tReal2)X[0].re);
	NEW_COEFF(E[0].re,W[0].re,cxRe,P, 0);

	P = (X[0].im * (tReal2)X[0].im);
	NEW_COEFF(E[0].im,W[0].im,cxIm,P, 0);

	{
		Adaptor	*	a			= &pEC->adaptor;
		AdSM_DoubleTalkDetection( a, E, LOG2_COMPLEX_FFT_LEN );

		if( AdSM_BUpdateFilterCoefs( a ) )  // für IGNORE_STATE_MACHINE dies durch 1 ersetzen
		{
			for (i=0;i<((Cxx>>1));i++) {
				W[i]=E[i];
			}
	        adapt =  1;
		}
	}

	PRINT_PROPOSED_FILTER_COEFS(( p, E ));


#if !defined(NDEBUG) && 0
    /*------------------------------ prevent cycl. convolution --------------*/
    {
	tReal *w = errs;
	COMPLEX *tt = (COMPLEX*)w;
	static int k=0;
	for(i=0;i<FLMS_BLOCK_LEN;i++) {
		tt[i].re = W[i].re>>5;
		tt[i].im = W[i].im>>5;
	}

	InverseRFft( pEC->fft, tt, tt, FLMS_FFT_LEN);
	k++;
    }
#endif

    return adapt;
}


#ifndef NLP
/* Postfilter */
void FDPostFilter(tReal *txData, COMPLEX *pE, INT_ECHO_FLMS *pEC) {
    tReal   data[FLMS_FFT_LEN];
	int i, j;
	int muq=pEC->muq>>7;;

	pE[0].re = (tReal)((((int)pE[0].re * (int)((1<<SHIFT)-muq)))>>SHIFT);
	pE[0].im = (tReal)((((int)pE[0].im * (int)((1<<SHIFT)-muq)))>>SHIFT);

    for (i=1;i<((Cxx>>1));i++) {
		pE[i].re = (tReal)(((int)pE[i].re * (int)((1<<SHIFT)-muq))>>SHIFT);
		pE[i].im = (tReal)(((int)pE[i].im * (int)((1<<SHIFT)-muq))>>SHIFT);
	}
	InverseRFft( pEC->fft, (COMPLEX*)(data),pE, FLMS_FFT_LEN);

	j=Nxx;
	for (i=0; i<(Cxx>>1); i++)
		txData[i]=data[j++];
}
#endif	/* NLP */




void WD_PublishEventToWatchdog( WatchDog * wd,  const Event * ev )
{
	EC_ASSERT( !wd->event );

	CND_AWK_LINE( wd->pAwkLine->eventID_watchdog	= ev->id; )

#	if OUTPUT_EVENTS
		SM_DBG( "pEvW", ev->name, ev  );
#	endif
	wd->event	= ev;
}


void TxFFT( INT_ECHO_FLMS * pEC )
{
	ForwardRFft( pEC->fft, X,(COMPLEX*)(pEC->x), FLMS_FFT_LEN );
}


void CallBack_Init( INT_ECHO_FLMS * flms )
{
	WatchDog *	wd	= &flms->watchDog;
	CallBack *	cb	= &flms->callBack;

	cb->watchDog			= wd;
	cb->stateVars_AC		= &flms->adaptor.stateVarsAutoCorr;
	cb->PublishToWatchdog	= WD_PublishEventToWatchdog;
	cb->PublishToAdaptor	= AdSM_PublishEvent;
}


void WD_Init( INT_ECHO_FLMS * flms )
{
	WatchDog *	wd	= &flms->watchDog;

	memset( wd, 0, sizeof( *wd ) );

	CND_AWK_LINE( wd->pAwkLine = &flms->adaptor.awkLine );
}

#if ERRSTAB_4BYTE_ALIGNED
COMPLEX * Get_y( void )
#else
tReal * Get_y( void )
#endif
{
	return ypsilon;
}

#if SOCKET_SNIFFER
	void Sniff( int handle, const tSample *src1, unsigned int len, const unsigned char * lifeSignText, int bSwitchOn0, int bSwitchOn1 )
	{
		if ( bSwitchOn0 && bSwitchOn1 )
		{
				pcmlink_socket_writebuffer( handleTx, src1, len );
				LIFE_SIGN( logN_lifeSign,  lifeSignText )
		}
	}
#endif

#endif /* #if NUM_EC_INSTANCES!=0 */
#endif /* #ifdef NUM_EC_INSTANCES */

