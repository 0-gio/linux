/*=====================================================================*\
modem.c :	ModemInterface
\*=====================================================================*/
#include <stdio.h>
#include "faxcapi.h"
#include "modkerne.h"
#include "sff.h"
#include "fdebug.h"
#ifdef RD_V34
#include "Yurihdx.h"
#endif

/*=====================================================================*\
\*=====================================================================*/
static	void setTrainMode( int bKanal, int TrainMode )
{ 

	if( TrainMode )
	{ TRAIN_TCF(   bKanal )  = TrainMode > 1 ? 2 : 0;
	  TRAIN_PHASE( bKanal )  = 0;
	  RXBusy(      bKanal )  = 1;
	  RX_TRAIN(    bKanal )  = 1;
	  RX_TRAIN_OK( bKanal )  = 0;
	  T30pars[ bKanal ]->dochKeinFax = 0;
	}
}
/*=====================================================================*\
\*=====================================================================*/
static	void setV34Modem( T30PARAMS *tp, int mode )
{
	tp->maxBytesPerLine = 19630;
#ifdef RD_V34
    v34initHighSpeed( tp->bKanal, mode);  
#else
debug_S("Da ist was faul mit V34!!!!");
#endif
}
/*=====================================================================*\
\*=====================================================================*/
static void setTxTraininsgmode	( int bKanal, int mode )
{
	TRAIN_PHASE( bKanal )  = 0;
	TXBusy( bKanal )       = 1;
	TX_FUNK[bKanal]		   = TX_TRAIN[bKanal];
	TRAIN_TCF(   bKanal )  = mode == TX_HALF_DUPLEX ? 0 : 1;
}

/*=====================================================================*\
\*=====================================================================*/
void	SetModem300	( int bKanal, int mode, int hdlc )
{
	ResetModem( bKanal );
	if( T30pars[ bKanal ]->useV34 )
	{ 
#ifdef FDEBUG
		char s[100]; sprintf( s, "SetModem300 %s", mode == TX_HALF_DUPLEX ? "TXhdx" : "RXhdx" ); debug_S( s );
#endif
      rxHDLCV34init( T30pars[ bKanal ] );
      T30pars[ bKanal ]->ctrV34mode = mode;
      T30pars[ bKanal ]->dataV34mode = 0;
  return;
	}

/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{
	  rx300init( bKanal );
	  RX_FUNK[bKanal]  = rx300;
	}

	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX )
	{ tx300init( bKanal );
	  if( hdlc ) txHDLCinit( bKanal );
	  TX_FUNK[bKanal] = tx300Hdlc;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModem2400	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );

	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem2400 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}
/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ rx2400init( bKanal );
	  RX_FUNK[bKanal] = rx2400;
	}

	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF )
	{ txBaseInit( bKanal );
	  TX_TRAIN[ bKanal ] = tx2400TrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}

}
/*=====================================================================*\
\*=====================================================================*/
void	SetModem4800	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
   	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem4800 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ rx4800init( bKanal );
	  RX_FUNK[ bKanal ] = rx4800;
	}

	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF)
	{ txBaseInit( bKanal );
	  TX_TRAIN[ bKanal ] = tx4800TrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModem7200	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
   	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem7200 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ rxV29init( bKanal, 0 );
	  RX_FUNK[ bKanal ] = rx9600;
	}
/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF )
	{ TX_TRAIN[ bKanal ] = tx7200TrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModem9600	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
   	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem9600 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ rxV29init( bKanal, 1 );
	  RX_FUNK[ bKanal ] = rx9600;
	}
/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF )
	{ TX_TRAIN[ bKanal ] = tx9600TrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModem14400	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );

	setTrainMode( bKanal, TrainMode );


	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem14400 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

/*---------------------------------------------------------------------*/
#if !defined( FAXGSM ) && !defined( RD_B1 )
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ RxV17init( bKanal, _BAUD_T14400 );
	  RX_FUNK[ bKanal ] = RxV17;
	}
#endif
	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF )
	{ TX_TRAIN[ bKanal ] = tx14400TrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}
}
/*=====================================================================*\
\*=====================================================================*/
#if !defined( FAXGSM )  && !defined( RD_B1 )
void	SetModem12000	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem12000 V34" );
      T30pars[ bKanal ]->ctrV34mode = mode;
      return;
	}

/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ RxV17init( bKanal, _BAUD_T12000 );
	  RX_FUNK[ bKanal ] = RxV17;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModemT9600	( int bKanal, int mode, int TrainMode )
{
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModemT9600 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ RxV17init( bKanal, _BAUD_T9600 );
	  RX_FUNK[ bKanal ] = RxV17;
	}
}
/*=====================================================================*\
\*=====================================================================*/
void	SetModemT7200	( int bKanal, int mode, int TrainMode )
{
	setTrainMode( bKanal, TrainMode );
	ResetModem( bKanal );

/*---------------------------------------------------------------------*/
	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModemT7200 V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ RxV17init( bKanal, _BAUD_T7200 );
	  RX_FUNK[ bKanal ] = RxV17;
	}
}
#endif
/*=====================================================================*\
\*=====================================================================*/
void	SetModemTonal	( int bKanal, int mode )
{
	ResetModem( bKanal );
	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModemTONAL V34 do nothing" );
TRACE2("Txbusy is %d",TXBusy(bKanal));        
TRACE2("DCNsendet is %d",T30pars[bKanal]->DCNsended);        
      return;
	}

	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ RxTonalInit( bKanal);
	  RX_FUNK[ bKanal ] = RxTonal;
	}
/*---------------------------------------------------------------------*/
	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX )
		TX_FUNK[ bKanal ] = txTonal;
}
/*=====================================================================*\
\*=====================================================================*/
#ifdef RD_64KB
void	SetModem64kb	( int bKanal, int mode, int TrainMode )
{
#ifdef FDEBUG
	char s[100];sprintf( s, "SetModem64K Mode %d. Train %d\n", mode, TrainMode );
	debug_KS( bKanal, s );
#endif
	ResetModem( bKanal );
	setTrainMode( bKanal, TrainMode );
	if( T30pars[ bKanal ]->useV34 )
	{ debug_S( "SetModem64kb V34" );
      setV34Modem( T30pars[ bKanal ], mode );
      return;
	}

/*---------------------------------------------------------------------*/
#if !defined( FAXGSM ) && !defined( RD_B1 )
	if( mode == FULL_DUPLEX || mode == RX_HALF_DUPLEX )
	{ rx64kbInit( bKanal );
	  RX_FUNK[ bKanal ] = rx64kb;
	}
#endif
	if( mode == FULL_DUPLEX || mode == TX_HALF_DUPLEX || mode == TX_HALF_DUPLEX_TCF )
	{ TX_TRAIN[ bKanal ] = tx64kbTrainCont;
	  setTxTraininsgmode( bKanal, mode );
	}
}
#endif
/*=====================================================================*\
	Check ob Transmitter noch arbeitet
\*=====================================================================*/
int	txWorking	( int bKanal )
{
    if( T30pars[bKanal]->useV34 ) return( TXBusy( bKanal ) );
    else return( TXBusy( bKanal ) || !txAnalLeer( bKanal ) );
}
