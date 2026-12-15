#include "modemprot.h"
#include "T30Modem.h"
#include "HDLC.h"


#define nRX_2400  		0x00	/* 0000 */		// V.27ter fallback mode
#define nRX_4800  		0x04	/* 0100 */		// V.27ter
#define nRX_9600  		0x0c	/* 1100 */		// V.27ter and V.29
#define nRX_14400 		0x0d	/* 1101  V27ter, V29, V33, V17 */
#define nRX_14400V33	0x0e	/* 1110  V27ter, V29, V33 */

enum
{
	V17				= 17,
	V27				= 27,
	V29				= 29,
	MAX_NUM_REPS	= 2,
	DCS_V27_2400	= 0x00,		// 0000
	DCS_V27_4800	= 0x04,		// 0100
	DCS_V29_9600	= 0x08,		// 1000
	DCS_V29_7200	= 0x0c,		// 1100
	DCS_V17_14400	= 0x01,		// 0001
	DCS_V17_12000	= 0x05,		// 0101
	DCS_V17_9600	= 0x09,		// 1001
	DCS_V17_7200	= 0x0d,		// 1101

	DIS_V27_2400	= nRX_2400,  		/* 0000 */		// V.27ter fallback mode
	DIS_V27_4800	= nRX_4800,  		/* 0100 */		// V.27ter
	DIS_V29			= 0x08,				// 1000
	DIS_V27_V29		= nRX_9600,  		/* 1100 */		// V.27ter and V.29
	DIS_V27_V29_V17	= nRX_14400, 		/* 1101  V27ter, V29, V33, V17 */
	DIS_V33_V29_V27	= 0x0000000e,		// 1110 V.33, V.29, V27 according to Telegra. In the specification this is invalid.

	RATE_14400		= 14400, 
	RATE_12000		= 12000, 
	RATE_9600		= 9600,
	RATE_7200		= 7200,
	RATE_4800		= 4800,
	RATE_2400		= 2400
};

static void	DeleteModem(	SModem * p );
static void	DtorModem(		SModem * p );

static void InitModem_V17_14400(	SModem * p, SModemFactory * mf );
static void InitModem_V17_12000(	SModem * p, SModemFactory * mf );
static void InitModem_V17_9600(	    SModem * p, SModemFactory * mf );
static void InitModem_V17_7200(	    SModem * p, SModemFactory * mf );
static void InitModem_V29_9600( 	SModem * p, SModemFactory * mf );
static void InitModem_V29_7200( 	SModem * p, SModemFactory * mf );
static void InitModem_V27_4800( 	SModem * p, SModemFactory * mf );
//static void InitModem_V27_2400( 	SModem * p, SModemFactory * mf );
#if 0
static void InitModem_NullPointer(  SModem * p, SModemFactory * mf );
#endif





static void		DtorModemFactory(		SModemFactory * p );
static void		CtorModemFactory(		SModemFactory * p );
static SModem *	MDF_GetCurrent(			const SModemFactory * p );
static int		MDF_FallBack(			SModemFactory * p );
static void		MDF_MakeModemFromDIS(	SModemFactory * p, int DISBits );

void InitModem(	SModem *		p,
			    int				_vxx,			
				int				_rate,			
				const char *	_name,
				int				_DCSBits,		
				int				_nMaxRep,		
				SModem *		_fallBackModem,
				FP_VoidFct		_TrainFct );	



void InitModem(	SModem *		p,
				int				_vxx,			
				int				_rate,			
				const char *	_name,
				int				_DCSBits,		
				int				_nMaxRep,		
				SModem *		_fallBackModem,
				FP_VoidFct		_TrainFct ){
	memset( p, 0, sizeof( *p ) ); 

	p->vxx				= _vxx;
	p->rate				= _rate;
	p->name				= _name;
	p->minBitsPerLine	= 0;
	p->DCSBits			= _DCSBits;
	p->nMaxRep			= _nMaxRep;
	p->nRep				= 0;
	p->pFallBackModem	= _fallBackModem;
	p->TrainFct			= _TrainFct;
	p->Dtor				= DtorModem;
}

static void DtorModem( SModem * p )
{
	return;
}

static void DeleteModem( SModem * p )
{
	p->Dtor( p );
	//free( p );
}

const unsigned char * GetModemName( const SModem * p )
{
	if( p )
	{
		return p->name;
	}
	else
	{
		infomsg( "GetModemName() error null pointer\n" );
		return "no modem";
	}
}

const unsigned char * GetModemName_tp( const T3x * tp )
{
	const SModemFactory	*		mf			= tp->pModemFactory;
	const unsigned char *		modemName	= "no modem";
	const SModem *		 		modem		= NULL;

	if( mf )
	{
		modem		= mf->GetCurrent( mf );
	
		if( modem )
		{
			modemName	= modem->name;
		}
		return modemName;
	}
	else
	{
		return "no modem";
	}

}

static void InitModem_V17_14400( SModem * p, SModemFactory * mf )
{
	//infomsg( "InitModem_V17_14400()\n" );
	InitModem( p, 	V17,			RATE_14400,			"V.17 14400 bit/s",		DCS_V17_14400, 
					MAX_NUM_REPS,	&mf->modem_V17_12000,	txV17Train );
}


static void InitModem_V17_12000( SModem * p, SModemFactory * mf )
{
	//infomsg( "InitModem_V17_12000()\n" );
	InitModem( p, 	V17,			RATE_12000,			"V.17 12000 bit/s",		DCS_V17_12000, 
					MAX_NUM_REPS,	&mf->modem_V17_9600,	txV17Train );
}
#if 0
static void InitModem_NullPointer( SModem * p, SModemFactory * mf )
{
	msgNoArg( "InitModem_NullPointer()\n" );
}
#endif
static void InitModem_V17_9600( SModem * p, SModemFactory * mf )
{
	InitModem( p, 	V17,			RATE_9600,				"V.17 9600 bit/s",		DCS_V17_9600, 
					MAX_NUM_REPS,	&mf->modem_V17_7200,    txV17Train );
}

static void InitModem_V17_7200( SModem * p, SModemFactory * mf )
{
	InitModem( p, 	V17,			RATE_7200,				"V.17 7200 bit/s",		DCS_V17_7200, 
					MAX_NUM_REPS,	&mf->modem_V29_9600,    txV17Train );
}

static void InitModem_V29_9600( SModem * p, SModemFactory * mf )
{
	//infomsg( "InitModem_V29_9600()\n" );
	InitModem( p, 	V29,			RATE_9600,				"V.29 9600 bit/s",		DCS_V29_9600, 
					MAX_NUM_REPS,	&mf->modem_V29_7200,	txV29_9600_7200_Train );
}

static void InitModem_V29_7200( SModem * p, SModemFactory * mf )
{
	//infomsg( "InitModem_V29_7200()\n" );
	InitModem( p, 	V29,			RATE_7200,				"V.29 7200 bit/s",		DCS_V29_7200, 
					MAX_NUM_REPS,	&mf->modem_V27_4800,		txV29_9600_7200_Train );
}

static void InitModem_V27_4800( SModem * p, SModemFactory * mf )
{
	InitModem( p, 	V27,			RATE_4800,				"V.27 4800 bit/s",		DCS_V27_4800, 
					MAX_NUM_REPS,	NULL,    txV27Train);
}

//static void InitModem_V27_2400( SModem * p, SModemFactory * mf )
//{
//	InitModem( p, 	V27,			RATE_2400,				"V.27 2400 bit/s",		DCS_V27_2400, 
//					MAX_NUM_REPS,	NULL,		NULL );
//}


static void DtorModemFactory( SModemFactory * p )
{
	infomsg( "DtorModemFactory\n" );
	
	//assert( p );
	//
	//if( p->pCurr )
	//{
	//	infomsg( " p->pCurr\n" );
	//	p->pCurr->Dtor( p->pCurr );
	//}
	//p->pCurr	= NULL;
}



void InitModemFactory( SModemFactory * p )
{
	memset( p, 0, sizeof( *p ) );
	p->Ctor	= CtorModemFactory;
	p->Ctor( p );
}

static void CtorModemFactory( SModemFactory * p )
{
	p->Dtor					= DtorModemFactory;
	p->MakeModemFromDIS		= MDF_MakeModemFromDIS;
	p->GetCurrent			= MDF_GetCurrent;
	p->FallBack				= MDF_FallBack;

	p->pCurr				= NULL;
	
	InitModem_V17_14400(	&p->modem_V17_14400,	p );
	InitModem_V17_12000(	&p->modem_V17_12000,	p );
	InitModem_V17_9600 (	&p->modem_V17_9600, 	p );
	InitModem_V17_7200 (	&p->modem_V17_7200, 	p );
	InitModem_V29_7200 ( 	&p->modem_V29_7200,		p );
	InitModem_V29_9600 (	&p->modem_V29_9600,		p );
	InitModem_V27_4800 (	&p->modem_V27_4800,		p );

}

static SModem * MDF_GetCurrent( const SModemFactory * p )
{
	return p->pCurr;
}

static void  MDF_MakeModemFromDIS( SModemFactory * p, int DISBits )
{

	//msgNoArg( "MDF_MakeModemFromDIS()" );

	if( p->pCurr )
	{
		msgNoArg( "MDF_MakeModemFromDIS(): deleting old modem" );
		DeleteModem( p->pCurr );

		p->pCurr	= NULL;
	}

	switch( DISBits )
	{
	case DIS_V27_2400:
		p->pCurr	= NULL;
		break;	// V.27, 2400 baud is not implemented

	case DIS_V27_4800:
    	p->pCurr	= &p->modem_V27_4800;
		break;

	case DIS_V29:
		p->pCurr	= &p->modem_V29_9600;
		break;

	case DIS_V27_V29:
	case DIS_V33_V29_V27:
		p->pCurr	= &p->modem_V29_9600;
		break;

	case DIS_V27_V29_V17:
#if CONFIG_FOR_CHECK_IN
		p->pCurr	= &p->modem_V17_14400;		// Don't touch this!!!
#else
		p->pCurr	= &p->modem_V17_14400;
		//p->pCurr	= &p->modem_V17_12000;
	    //p->pCurr	= &p->modem_V17_9600;
		//p->pCurr	= &p->modem_V17_7200;
		//p->pCurr	= &p->modem_V29_9600;
		//p->pCurr	= &p->modem_V29_7200;
    	//p->pCurr	= &p->modem_V27_4800;
#endif
		break;

	default:
		assert( 0 );
		p->pCurr	= NULL;
		infomsg( "MDF_MakeModemFromDIS() unexpected DISBits 0x%08x\n", DISBits );
	}
}


static int MDF_FallBack( SModemFactory * p )
{
	SModem *	cur			= p->pCurr;
	SModem *	next		= NULL;
	int			bFallBack	= 0;

	assert( cur );

	cur->nRep++;

	if( cur->nRep < cur->nMaxRep )
	{
		next		= cur;
		bFallBack	= 1;
	}
	else
	{
		next		= cur->pFallBackModem;
		bFallBack	= ( next != NULL );

		DeleteModem( cur );
		p->pCurr	= NULL;
		p->pCurr	= next;
	}
	return bFallBack;
}

