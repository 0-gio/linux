#ifndef MODEMPROT_INCLUDED
#define MODEMPROT_INCLUDED

struct T3x_;

struct SModem_;
struct SModemFactory_;

typedef struct SModem_ *		( * FP_MD_New )					( void );
typedef void					( * FP_MD_CDtor )				( struct SModem_ * );
typedef void					( * FP_MDF_CDtor )				( struct SModemFactory_ * );
typedef int						( * FP_MDF_FallBack )			( struct SModemFactory_ * );
typedef struct SModem_ *		( * FP_MDF_GetModem )			( const struct SModemFactory_ * );
typedef void					( * FP_MDF_CreateModemFromDIS )	( struct SModemFactory_ *, int );
typedef void					( * FP_VoidFct )				( struct T3x_ * );	



enum
{
	DCS_INVALID		= 0x02,
};

struct SModem_;

typedef struct SModem_
{
	int						vxx;			// 17, 27 or 29
	int						rate;			// rate in bit/s
	const char *			name;
	int						minBitsPerLine;	
	int						DCSBits;		// bits b11,b12,b13,b14 in DSC command
	int						nMaxRep;		// maximal number of trainings before fall back
	int						nRep;			// number of accomplished trainings
	struct SModem_ *		pFallBackModem;
	FP_VoidFct				TrainFct;		// training function
	FP_MD_CDtor				Dtor;			// destructor

}SModem;


typedef struct SModemFactory_
{
	// public
	FP_MDF_CDtor				Ctor;
	FP_MDF_CDtor				Dtor;
	FP_MDF_GetModem				GetCurrent;
	FP_MDF_FallBack				FallBack;
	FP_MDF_CreateModemFromDIS	MakeModemFromDIS;

	// private
	SModem *					pCurr;
	SModem						modem_V17_14400;				
	SModem						modem_V17_12000;				
	SModem						modem_V17_9600;				
	SModem						modem_V17_7200;				
	SModem						modem_V29_9600;				
	SModem						modem_V29_7200;				
	SModem						modem_V27_4800;				

	int							minBitsPerLine_at9600;

}SModemFactory;

void					InitModemFactory(		SModemFactory * p );
const unsigned char *	GetModemName(			const SModem * p );
const unsigned char *	GetModemName_tp(		const struct T3x_ * tp );

#endif // MODEMPROT_INCLUDED 
