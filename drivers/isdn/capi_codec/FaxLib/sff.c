/*=====================================================================*\
\*=====================================================================*/
#include "T30Modem.h"
#include "sff.h"
#include "hufman.h"
#include <linux/zugriff.h>


//==== Prototypen =============================================================
void		checkEOL			( T3x *tp );

static void InitHuffmanDecoder2D( T3x *tp );
static void	SFFenqError			( T3x *tp );
static void	SFFenqLine			( T3x *tp, int len, int leer );
static void decoder1D			( T3x *tp, int token );
static void decoder2D			( T3x *tp, int token );
static void HuffmanDecoder2D	( T3x *tp, int bit );


//====== Macros ===============================================================
#define _SFFINITLINE(){\
 tcsff->curNode  = WhiteHUFS;	       \
 tcsff->white    = tcsff->EmptyLine  = 1;\
 tcsff->curInd   = tcsff->numBytes   =   \
 tcsff->run0     = tcsff->run1       =   \
 tcsff->EOLfound = tcsff->EOLcount0  =   \
 tcsff->HUFBitPos = tcsff->HUFactByte = tp->HUFbuffPos = 0;\
 tp->LineBuffPtr = tp->LineBuff; }

#define GETLOCALS(){\
		EOLfound  = tcsff->EOLfound;	\
		lineValid = tp->lineValid;	\
		curInd	  = tcsff->curInd;		\
		curNode   = tcsff->curNode;	\
		white	  = tcsff->white;		\
		run0	  = tcsff->run0;		\
		run1	  = tcsff->run1;		\
		}

#define SAVELOCALS(){\
		tcsff->EOLfound  = EOLfound;	\
		tp->lineValid = lineValid;	\
		tcsff->curInd	  = curInd;		\
		tcsff->curNode   = curNode;	\
		tcsff->white	  = white;		\
		tcsff->run0	  = run0;		\
		tcsff->run1	  = run1;		\
		}

#define decodeHufman() {		\
	tcsff->curInd = tcsff->curNode[ tcsff->curInd ].next[ bit ];	\
	huf	   = (int)tcsff->curNode[ tcsff->curInd ].token;			\
	if( huf >= 0 )										\
	{	if( huf == EOL ) tcsff->EOLfound = 1;				\
		else											\
		{	tcsff->run0 += huf;							\
			if( huf < TCLIM )							\
			{	RXencodeRun( tp, tcsff->white, tcsff->run0 );	\
				if( !tcsff->white && tcsff->run0 ) tcsff->EmptyLine = 0;	\
				tcsff->white = !tcsff->white;							\
				tcsff->curNode = tcsff->white ? WhiteHUFS : BlackHUFS;\
				tcsff->run1 += tcsff->run0;					\
				tcsff->run0  = 0;							\
				if( tcsff->numEOL )						\
				{	tp->numErrs++; tcsff->actCum++;		\
				}										\
				if( tcsff->numEOL	< 3 ) tcsff->numEOL  = 0;	\
			}											\
			tcsff->curInd  = 0;							\
		}												\
	}													\
}

				//infomsg( "dH run1 %d\n", tcsff->run1 );

#define LEN_READY() {														\
	    if( !tcsff->white && tcsff->run0 ) tcsff->EmptyLine = 0;						\
		if (tcsff->white || tcsff->run0) RXencodeRun( tp, tcsff->white, tcsff->run0 );	\
		if (tcsff->blackZero) {												\
			tcsff->blackZero = 0;												\
			if (tcsff->pNRL > tcsff->pStartNRL) tcsff->pNRL--;						\
			else tcsff->pStartNRL[0] = 0;										\
			*tcsff->pNRL += tcsff->run0; tcsff->pNRL++;								\
		} else { if (tcsff->run0 == 0 && !tcsff->white) tcsff->blackZero = 1;		\
			else {															\
				*tcsff->pNRL = tcsff->run0;										\
				if( tcsff->pNRL - tcsff->pStartNRL < MAX_LINE_LEN + 1  ) tcsff->pNRL++;\
			}																\
		}																	\
		tcsff->run1 += tcsff->run0;												\
		if( a->T6 )											\
			if (tcsff->run1 >= MAX_LINE_LEN &&	tcsff->DecodeMode != DECODE_1D_2X)	\
				tcsff->wait = EOL_INIT;										\
		tcsff->run0 = 0;														\
		tcsff->white = !tcsff->white; }

		//if( tcsff->run1 < 10 ) infomsg( "LR run1 %d\n", tcsff->run1 );	

/*===========================================================================*\
	Decoder 1D
\*===========================================================================*/
static void decoder1D( T3x *tp, int token )
{
    CSFF *tcsff = tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;
	
	//infomsg( "1D " );

	tcsff->run0 += token;
	tcsff->a0   += token;
	if (token < TCLIM)
	{
		LEN_READY();
		tcsff->curHUFS = tcsff->white ? WhiteHUFS : BlackHUFS;
		if (tcsff->DecodeMode == DECODE_1D_2X)
			tcsff->DecodeMode = DECODE_1D_1X;
		else if ( tcsff->DecodeMode == DECODE_1D_1X)
		{
			tcsff->DecodeMode = DECODE_2D;
			tcsff->decoder = decoder2D;
			tcsff->curHUFS = HUFS_2D;
		}
	}
}

/*=====================================================================*\
\*=====================================================================*/
void decodeT4Data	( T3x *tp, unsigned char *bb, int len )
{
	int i, bit, val;
    CSFF *tcsff = tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;

	infomsg( "T4 " );

	if( a->JBIG )
	{
		if( !tp->lineValid ) checkEOL( tp );
		//jbig2sff(tp, &(tp->sd), bb, len); TODO JBIG!"!!!
	}
	else if( a->T6 )
	{
		infomsg( "T6 " );
		while( len-- )
		{
			val = *bb++;
			for( i = 0; i < 8; i++ )
			{
				bit = val & 0x80 ? 1 : 0; val <<= 1;
				if( !tp->lineValid ) 
				{
					infomsg( "decodeT4Data() T6\n" );
					checkEOL( tp);
				}
				HuffmanDecoder2D( tp, bit );
			}
		}
	}
	else if( a->_2D )
	{
		infomsg( "2D_Dec " );

		while( len-- )
		{
			val = *bb++;
			for( i = 0; i < 8; i++ )
			{
				bit = val & 0x80 ? 1 : 0; val <<= 1;
				if( !tcsff->EOLfound && tp->lineValid && tcsff->EOLstate == 0 )
					HuffmanDecoder2D( tp, bit );

				/*- EOL parallel checken ----------------------------------------------*/
				if( tcsff->EOLstate ) /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
				{
					tcsff->Comp2D = !bit;
					tcsff->EOLstate = 0;
				} else
				{
					if( bit )
					{
						if( tcsff->EOLcount0 >= 11 ) 
						{
							checkEOL( tp );
							tcsff->EOLstate = 1;
						}
						tcsff->EOLcount0 = 0;
					}
					else tcsff->EOLcount0++;
				}
			}
		}
	} else
	{
		int	huf;
		int EOLfound, lineValid, curInd, run0, run1, white;
		const INODE *curNode;

		GETLOCALS();
		while( len-- ) /* 1D !!!*/
		{
			val = *bb++;
			for( i = 0; i < 8; i++ )
			{
				bit = val & 0x80 ? 1 : 0; val <<= 1;
				if( !EOLfound && lineValid ) 
				{
					decodeHufman();
					infomsg( "dch" );
				}

				/*- EOL parallel checken ----------------------------------------------*/
				if( bit )
				{
					if( tcsff->EOLcount0 >= 11 )
					{
						SAVELOCALS();
						checkEOL( tp );
						infomsg( "ceol" );
						GETLOCALS();
					}
					tcsff->EOLcount0 = 0;
				}
				else tcsff->EOLcount0++;
			}
		}
		SAVELOCALS();
	}
}
/*===========================================================================*\
	Decoder 2D
\*===========================================================================*/
static void decoder2D( T3x *tp, int token )
{
    CSFF *tcsff = tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;
	
	//infomsg( "2D " );

	if (tcsff->a0 > MAX_LINE_LEN ) 
	{ 
		if( a->T6 )
		{
			//infomsg( "decoder2D() T6 tcsff->a0 (%d) > MAX_LINE_LEN\n", tcsff->a0 );
			return;
		}
	}
	/*---------- Detect b1 and b2 ----------------------------------------*/
	else if(tcsff->a0 == -1)
	{

		tcsff->RefColor	= WHITE;
		tcsff->b1			= *tcsff->pRL;
		tcsff->pRL++;
		tcsff->b2			= tcsff->b1 + *tcsff->pRL;
		tcsff->pRL++;
		tcsff->a0			= 0;
	} else
	{
		if (tcsff->pRL - tcsff->pStartRL > 1)
		{
			tcsff->b2  = tcsff->b1;
			tcsff->pRL--;
			tcsff->b1 -= *(tcsff->pRL - 1);
			tcsff->RefColor = !tcsff->RefColor;
		}
		while (tcsff->b1 <= tcsff->a0 || tcsff->RefColor == tcsff->white)
		{
			tcsff->b1 = tcsff->b2;
			tcsff->b2 = tcsff->b1 + *tcsff->pRL;
			tcsff->pRL++;
			tcsff->RefColor = !tcsff->RefColor;
		}
	}
	/*--------------------------------------------------------------------------*/
	if (token == PASS)
	{
		tcsff->run0 += tcsff->b2 - tcsff->a0;
		tcsff->a0 = tcsff->b2;
	}
	else if (token == HORZ)
	{
		tcsff->DecodeMode = DECODE_1D_2X;
		tcsff->decoder = decoder1D;
		tcsff->curHUFS = tcsff->white ? WhiteHUFS : BlackHUFS;
	}
	else 
	{	/* token == V... */
		tcsff->a1 = (token - V0) + tcsff->b1;
//infomsg( "dec2D ver a1 (%d) = token (%d) - V0 (%d) + b1 (%d)\n", tcsff->a1, token, V0, tcsff->b1 );
		tcsff->run0 += tcsff->a1 - tcsff->a0;
		tcsff->a0 = tcsff->a1;
		//infomsg( "LEN_READY no error\n" );
		LEN_READY();
	}
}
/*===========================================================================*\
	Huffman Decoder fuer 2D-Modus
\*===========================================================================*/
static void HuffmanDecoder2D ( T3x *tp, int bit )
{
	int		token;
    CSFF *tcsff = tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;
    
/*---------- auf Tag-Bit oder letztes EOL-Bit warten ------------------------*/
	if( tcsff->wait != NO_WAIT)
	{

	  if( tcsff->wait == EOL_ENDBIT )
	  {
		if (bit)
		{
			if( a->T6 ) tcsff->wait = NO_WAIT;
			else
			{
				tcsff->wait = EOL_INIT;
				tcsff->EOLfound = 1;
			}
		}
		return;
	  } else if( tcsff->wait == EOL_INIT )
	  {
		*tcsff->pNRL		= 0;  /* set last len to Zero */
		tcsff->pRL			= tcsff->pStartNRL;
		tcsff->pNRL			= tcsff->pStartRL;
		tcsff->pStartRL		= tcsff->pRL;
		tcsff->pStartNRL	= tcsff->pNRL;
		tcsff->wait			= NO_WAIT;
		tcsff->a0			= -1;
		if(!a->T6 )
		{
		   if( tcsff->Comp2D )
		   { 
			 tcsff->DecodeMode = DECODE_2D;
		     tcsff->decoder    = decoder2D;
			 tcsff->curHUFS    = HUFS_2D;
		   } else
		   { 
			 tcsff->DecodeMode = DECODE_1D;
		     tcsff->decoder    = decoder1D;
			 tcsff->curHUFS    = WhiteHUFS;
		   }
		}
		else checkEOL( tp );
	  }
	}

/*---------- Token auswerten ------------------------------------------------*/
	tcsff->curInd	= tcsff->curHUFS[tcsff->curInd].next[bit];
	token			= (int)tcsff->curHUFS[tcsff->curInd].token;

	if (token != EMPTY)
	{
#ifdef FDEBUG
		int oldRun = tcsff->run0;
#endif
		tcsff->curInd = 0;
		if (token == EOL) tcsff->wait = EOL_ENDBIT;
		else tcsff->decoder( tp, token );

	}
}
#if 0
/*=====================================================================*\
	T6 nur mit ECM !!!!
\*=====================================================================*/
static	void generateT6	( T3x *tp, int maske, int val )
{
	int bit;

	infomsg( "generateT6 \n" );
		
	do
	{ bit = val & maske ? 1 : 0;
	  if( !tp->lineValid ) checkEOL(tp );
		HuffmanDecoder2D( tp, bit );
	  maske >>=1;
	} while( maske );
}
#endif
/*=====================================================================*\
\*=====================================================================*/
void generate2D	( T3x *tp, int maske, int val )
{
	int bit, token;
    CSFF *tcsff = tp->pCsff;

	//infomsg( "generate2D \n" );

	do
	{
		bit = val & maske ? 1 : 0;
		maske >>=1;
		if( tcsff->EOLstate == 0 )
		{
			if( !tcsff->EOLfound && tp->lineValid )
			{
				if( tcsff->wait != NO_WAIT)
				{
					if( tcsff->wait == EOL_ENDBIT )
					{
						if (bit)
						{
							tcsff->wait = EOL_INIT;
							tcsff->EOLfound = 1;
						}
						goto CHECK;
					}
					else if( tcsff->wait == EOL_INIT )
					{
						*tcsff->pNRL		= 0;  /* set last len to Zero */
						tcsff->pRL			= tcsff->pStartNRL;
						tcsff->pNRL		= tcsff->pStartRL;
						tcsff->pStartRL	= tcsff->pRL;
						tcsff->pStartNRL	= tcsff->pNRL;
						tcsff->wait		= NO_WAIT;
						tcsff->a0			= -1;
						if( tcsff->Comp2D )
						{
							tcsff->DecodeMode = DECODE_2D;
							tcsff->decoder    = decoder2D;
							tcsff->curHUFS    = HUFS_2D;
						} else
						{
							tcsff->DecodeMode = DECODE_1D;
							tcsff->decoder    = decoder1D;
							tcsff->curHUFS    = WhiteHUFS;
						}
					}
				}

				/*---------- Token auswerten ------------------------------------------------*/
				tcsff->curInd	= tcsff->curHUFS[tcsff->curInd].next[bit];
				token		= (int)tcsff->curHUFS[tcsff->curInd].token;
				if (token != EMPTY)
				{
					tcsff->curInd = 0;
					if (token == EOL) tcsff->wait = EOL_ENDBIT;
					else tcsff->decoder( tp, token );
				}
			}
CHECK:
			/*- EOL parallel checken ----------------------------------------------*/
			if( bit )
			{
				if( tcsff->EOLcount0 >= 11 )
				{
					checkEOL( tp );
					tcsff->EOLstate = 1;
				}
				tcsff->EOLcount0 = 0;
			} else tcsff->EOLcount0++;
		} else /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
		{
			tcsff->Comp2D = !bit;
			//infomsg( "Comp2D_%d ", tcsff->Comp2D );

			tcsff->EOLstate = 0;
		}
	} while( maske );
}

/*=====================================================================*\
EOL dekodiert !!
\*=====================================================================*/
void	checkEOL	( T3x *tp )
{
    CSFF *tcsff = tp->pCsff;


	if( !tp->lineValid )
	{ 
		tp->lineValid = 1;
		//infomsg( "checkEOL() !tp->lineValid\n" );
		SetLineValid( tp, 1, CDS( "checkEOL" ) );

		tp->actLine = tcsff->numEOL = tp->cumErrs = tcsff->actCum  = 0;
		msgNoArg( "SFF line valid........." );
		if( !tp->SFFHeaderWritten )
		{
			SFFpageHeader( tp, 0 );  // Document and page header
		}
		_SFFINITLINE();
		return;
	}
	else
	{
		//infomsg( "checkEOL() tp->lineValid\n" );
	}

	/*- Zeile korrekt ?? --------------------------------------------------*/
	if( tcsff->run1 && tcsff->run1 != MAX_LINE_LEN )
	{

		tp->numErrs++;
		tp->numErrsInPage++;
		tcsff->actCum++;
		infomsg( "SFF line nicht ok: actLine %4d run1 %4d <%d>  !!!!\n", tp->actLine, tcsff->run1, tcsff->Comp2D );

		SFFenqError( tp );
	} else if( !tcsff->run1 )
	{
		tcsff->numEOL++;
		if( !tp->actualCaps.ECM && tcsff->numEOL > 2 ) tp->RXfinish = 1;
	}
	else
	{
		RXEncodeFlush( tp );
		SFFenqLine( tp, tp->HUFbuffPos - 1, tcsff->EmptyLine );
		if( tcsff->actCum > tp->cumErrs ){
			tp->cumErrs = tcsff->actCum;
		}
		tcsff->actCum = 0;
	}
	tp->actLine++;
	//infomsg( "%d ", tp->actLine );
	_SFFINITLINE();
}

/*=====================================================================*\
Peter:	val carries the bits, but not all bits of val are data bits
		maske slides along the data bits
\*=====================================================================*/
void generate1D	( T3x *tp, int maske, int val )
{
	int bit, huf;
    CSFF *tcsff = tp->pCsff;
	//static int cnt	= 0;

	if( tp->RXfinish ) return;
	do
	{
		bit = val & maske ? 1 : 0;	// Peter : mask = 0x20 für 14

		//cnt++;
		//if( !(cnt & 0xf ) )
		//{
		//	bit &= 0;
		//}

		if( !tcsff->EOLfound && tp->lineValid )  
			decodeHufman();

		/*- EOL parallel checken ----------------------------------------------*/
		if( bit )
		{
			if( tcsff->EOLcount0 >= 11 )
			{
				checkEOL( tp );
			}
			tcsff->EOLcount0 = 0;
		} else tcsff->EOLcount0++;
		maske >>=1;
	} while( maske );
}

/*=====================================================================*\
\*=====================================================================*/
#if 0
static	void generate1D_debug	( T3x *tp, int maske, int val )
{
	int bit, huf;
    CSFF *tcsff = tp->pCsff;
	static int k	= 0;

	if( tp->tmpCntOmitted > tp->tmpThresh - 5 )
	{
		//__printk( "generate1D(): cnt %d k %d\n", tp->tmpCntOmitted, k );
		//return;
		//return habe ich als letztes herausgenommen.
	}


	if( tp->RXfinish ) return;
	do
	{
		k++;
		if( tp->tmpFlag )
		{
			//__printk( "do: k %d \n", k );
		}

		bit = val & maske ? 1 : 0;	// Peter : mask = 0x20 für 14
		if( !tcsff->EOLfound && tp->lineValid )  
			//decodeHufman();
		{		
			tcsff->curInd = tcsff->curNode[ tcsff->curInd ].next[ bit ];	
			huf	   = tcsff->curNode[ tcsff->curInd ].token;			
			if( huf >= 0 )										
			{	if( huf == EOL ) tcsff->EOLfound = 1;				
				else											
				{	tcsff->run0 += huf;							
					if( huf < TCLIM )							
					{	
		 				RXencodeRun( tp, tcsff->white, tcsff->run0 );	
						if( !tcsff->white && tcsff->run0 ) tcsff->EmptyLine = 0;	
						tcsff->white = !tcsff->white;							
						tcsff->curNode = tcsff->white ? WhiteHUFS : BlackHUFS;
						tcsff->run1 += tcsff->run0;					
						tcsff->run0  = 0;							
						if( tcsff->numEOL )						
						{	tp->numErrs++; tcsff->actCum++;		
						}										
						if( tcsff->numEOL	< 3 ) tcsff->numEOL  = 0;	
					}											
					tcsff->curInd  = 0;							
				}												
			}													
		}

		/*- EOL parallel checken ----------------------------------------------*/
		if( bit )
		{
			if( tcsff->EOLcount0 >= 11 )
			{
				checkEOL( tp );
			}
			tcsff->EOLcount0 = 0;
		} else tcsff->EOLcount0++;
		maske >>=1;
	} while( maske );
}
#endif


#if 0
#ifdef JBIG_T85 // todo co
    if (NCPDactJBIG( tp->bKanal )) {
        if( !tp->lineValid ) checkEOL(tp, pr);
        jbig2sff(tp, pr, &(tp->sd), bb, len);
    }
    else
#endif
#endif


void DecodeECM_1D( T3x *tp, unsigned char *bb, int len )
{
    int i, bit, val, huf;
    CSFF *			tcsff	= tp->pCsff;
	
	while( len-- ) /* 1D !!!*/
    {
        val = *bb++;
        for( i = 0; i < 8; i++ )
        {
            bit = val & 0x01;
            val >>= 1;
            if( !tcsff->EOLfound && tp->lineValid ) decodeHufman();

            /*- EOL parallel checken ----------------------------------------------*/
            if( bit )
            {	if( tcsff->EOLcount0 >= 11 )
                { 
                    checkEOL( tp);
                }
                tcsff->EOLcount0 = 0;
            }
            else tcsff->EOLcount0++;
        }

    }
}


void DecodeECM_2DnoT6( T3x *tp, unsigned char *bb, int len )
{
    int i, bit, val;
    CSFF *			tcsff	= tp->pCsff;
	
	//infomsg( "DecodeECM_2DnoT6 len %d\n", len );

	while( len-- )
    {
        val = *bb++;
        for( i = 0; i < 8; i++ )
        {
            bit = val & 0x01;
            val >>= 1;
            if( !tcsff->EOLfound && tp->lineValid && tcsff->EOLstate == 0 )
			{
                HuffmanDecoder2D( tp, bit );
			}

            /*- EOL parallel checken ----------------------------------------------*/
            if( tcsff->EOLstate ) /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
            { 
                tcsff->Comp2D = !bit;
                tcsff->EOLstate = 0;
            } 
            else
            {
                if( bit )
                {
                    if( tcsff->EOLcount0 >= 11 )
                    {
                        checkEOL( tp);
                        tcsff->EOLstate = 1;
                    }
                    tcsff->EOLcount0 = 0;
                }
				else
				{
					tcsff->EOLcount0++;
				}
            }
        }
    }
}


void DecodeECM_T6( T3x *tp, unsigned char *bb, int len )
{
    int i, bit, val;
    /*--- CSFF *			tcsff	= tp->pCsff; ---*/
	
	//infomsg( "DecodeECM_T6()\n" );

    while( len-- )
    { 
        val = *bb++;
        for( i = 0; i < 8; i++ )
        {
            bit = val & 0x01; val >>= 1;
            if( !tp->lineValid )
			{
				infomsg( "C5" );
				checkEOL(tp);
			}
			HuffmanDecoder2D( tp, bit );
        }
    }
}


void EnqJPEG( T3x *tp, unsigned char *bb, int len )
{
	SFF_ENQUEUE( tp, bb, len );		// direct enqueueing for JPEG
}


/*=====================================================================*\
  Interpretiert ECM Daten im Scheduler
\*=====================================================================*/
void generateSFFbuffOrJPEG( T3x *tp, unsigned char *bb, int len )
{
	tp->fctCollRx->ECM_Decode( tp, bb, len );
}


/*=====================================================================*\
  Interpretiert ECM Daten im Scheduler
  \*=====================================================================*/
void generateSFFbuff	( T3x *tp, unsigned char *bb, int len ) // todo co 1D und _2D testen
{
    int i, bit, val;
    CSFF *			tcsff	= tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;

    if(a->T6)
    {
		//infomsg( "T6b " );
        while( len-- )
        { 
            val = *bb++;
            for( i = 0; i < 8; i++ )
            {
                bit = val & 0x01; val >>= 1;
                if( !tp->lineValid ) checkEOL(tp);
                HuffmanDecoder2D( tp, bit );
            }
        }
    }
    else if( a->_2D )
    {
		//infomsg( "genSFFBuff_2D " );

        while( len-- )
        {
            val = *bb++;
            for( i = 0; i < 8; i++ )
            {
                bit = val & 0x01;
                val >>= 1;
                if( !tcsff->EOLfound && tp->lineValid && tcsff->EOLstate == 0 )
                    HuffmanDecoder2D( tp, bit );

                /*- EOL parallel checken ----------------------------------------------*/
                if( tcsff->EOLstate ) /* im 2D Fall 2d extension checken !! 1 bei 1dim 0 bei 2Dim */
                { 
                    tcsff->Comp2D = !bit;
					//infomsg( "gS Comp2D_%d ", tcsff->Comp2D );
                    tcsff->EOLstate = 0;
                } 
                else
                {
                    if( bit )
                    {
                        if( tcsff->EOLcount0 >= 11 )
                        {
                            checkEOL( tp);
                            tcsff->EOLstate = 1;
                        }
                        tcsff->EOLcount0 = 0;
                    }
                    else tcsff->EOLcount0++;
                }
            }
        }
    }
    else
    {
        int	huf;

        while( len-- ) /* 1D !!!*/
        {
            val = *bb++;
            for( i = 0; i < 8; i++ )
            {
                bit = val & 0x01;
                val >>= 1;
                if( !tcsff->EOLfound && tp->lineValid ) decodeHufman();

                /*- EOL parallel checken ----------------------------------------------*/
                if( bit )
                {	if( tcsff->EOLcount0 >= 11 )
                    { 
                        checkEOL( tp);
                    }
                    tcsff->EOLcount0 = 0;
                }
                else tcsff->EOLcount0++;
            }

        }
    }
}
/*=====================================================================*\
  \*=====================================================================*/
void SFFdecodeBufInit( CSFF * tcsff )
{
    tcsff->white2D    = 1;
    tcsff->curInd2D   = 0;
    tcsff->runs2D     = 0;
}


/*===========================================================================*\
  \*===========================================================================*/
static void InitHuffmanDecoder2D( T3x *tp )
{
    CSFF *tcsff = tp->pCsff;
	SActualCaps	*	a	= &tp->actualCaps;

	//infomsg( "InitHuffmanDecoder2D no error\n" );

    if( a->T6 )
    {
        infomsg( "[T30]--- INIT T6 Decoder !!\n!");
        tcsff->DecodeMode = DECODE_2D;
        tcsff->decoder = decoder2D;
        tcsff->curHUFS = HUFS_2D;
    }
    else
    {
        infomsg("[T30]--- INIT 2D Decoder !!!\n");
        tcsff->DecodeMode = DECODE_1D;
        tcsff->decoder = decoder1D;
        tcsff->curHUFS = WhiteHUFS;
        tcsff->Comp2D  = 0;
    }
    tcsff->RefColor		= WHITE;
    tp->RefLenBuf1[0]	= MAX_LINE_LEN;
    tp->RefLenBuf1[1]	= 0;
    tp->RefLenBuf2[0]	= MAX_LINE_LEN;
    tp->RefLenBuf2[1]	= 0;
    tcsff->pStartRL		= tp->RefLenBuf1;
    tcsff->pStartNRL	= tp->RefLenBuf2;
    tcsff->pRL			= tcsff->pStartRL;
    tcsff->pNRL			= tcsff->pStartNRL;
    tcsff->a0			= -1;
    tcsff->wait			= NO_WAIT;
}
/*=====================================================================*\
 \*=====================================================================*/
void	SFFpageHeader	( T3x *tp, int lastPage )
{
    SFF_PAGE sp;
    int	 len;


	if( !lastPage )
	{
		tp->nReceivedPages++;
		tp->pRxECM->blockIdx	= 0;
		//infomsg( "SFFpageHeader no error npages %d\n", tp->nReceivedPages );
	}

    /*- Wird auch bei JPEG aufgerufen -------------------------------------*/
	if( tp->actualCaps.JPEG )
    {	
        if( lastPage )
        {
            tp->rxFAXcompleted = 1;
            infomsg( "SFF JPEG EnfOfDokument\n" );
        }
        return;
    }

    /*- Check DokuHeader --------------------------------------------------*/
    if( lastPage && ( !tp->SFFHeaderWritten || tp->rxFAXcompleted ) ) return;

    if( !tp->SFFHeaderWritten )
    {
        SFF_HEADER  header;
        msgNoArg( "SFF DokumentHeader generiert" );
        len    = sizeof( SFF_HEADER );
        memset( ( char * ) &header, 0, len );
        memcpy( header.Kennung,  SFFID, 4 );
        header.Version	 =   1;

#if ROBUST_ENDIANESS
		{
			unsigned short nPages	= 0;	/* Weisnix erst am Ende */
			set_le_unaligned_word( (void *)&header.numPages, nPages );
		}

#else
		header.numPages  =   0;        /* Weisnix erst am Ende */
#endif



#if ROBUST_ENDIANESS
		{
			unsigned short lenUS	= (unsigned short)len;
			set_le_unaligned_word( (void *)&header.firstPage, lenUS );
		}
#else
		header.firstPage = (unsigned short) len;
#endif

        memcpy( header.ID, "(c) AVM ", 8 );

        SFF_ENQUEUE( tp, (unsigned char * ) &header, len );

        tp->SFFHeaderWritten = 1;
		tp->actualCaps.fileFormat = SFF_FORMAT;
    }
    /*---------------------------------------------------------------------*/
    if( tp->EmptyLines )SFF_ENQUEUE1( tp, 216 + tp->EmptyLines );
    tp->EmptyLines = 0;

    /*---------------------------------------------------------------------*/
    SFF_ENQUEUE1( tp, 254 );
    SFF_ENQUEUE1( tp, lastPage ? 0 : sizeof( SFF_PAGE ));

    if( lastPage )
    {
        tp->rxFAXcompleted = 1;
        infomsg( "SFF - EndOfDokument mit %d Lines generiert\n", tp->actLine );
        return;
    }
    /*---------------------------------------------------------------------*/
    len = sizeof(SFF_PAGE);
    memset( &sp, 0, len );
    //sp.vert_res  =	(unsigned char) ( tp->remoteCaps.fine ? FEIN_VER_RES : STANDARD_VER_RES );
	sp.vert_res  =	(unsigned char) ( tp->actualCaps.fine ? FEIN_VER_RES : STANDARD_VER_RES );

    sp.horiz_res = STANDARD_HOR_RES;
    sp.coding    = MH_CODING;

#if ROBUST_ENDIANESS
	{
		const unsigned short xsize	= 1728;
		set_le_unaligned_word( (void *)&sp.xsize, xsize );
	}
#else
    sp.xsize     = 1728;

#endif
    SFF_ENQUEUE( tp, ( unsigned char * ) &sp, len );
	tp->numErrsInPage	= 0;
    //infomsg( "SFF PageHeader generiert\n" );
}


/*=====================================================================*\
  Fehlerhafte Zeile 0xff 0x00
  \*=====================================================================*/
static	void	SFFenqError ( T3x *tp )
{
    if( !tp->SFFHeaderWritten )
	{
        infomsg( "SFF noch kein header geschrieben (EnqError)!!!!!!!!!!\n" );
	}
    if( tp->EmptyLines )
    {
        SFF_ENQUEUE1( tp, 216 + tp->EmptyLines );
        tp->EmptyLines = 0;
    }
    SFF_ENQUEUE1( tp, 0x0ff );
    SFF_ENQUEUE1( tp, 0x000 );
}
/*=====================================================================*\
  \*=====================================================================*/
static	void	SFFenqLine  ( T3x *tp, int len, int leer )
{
    if( !tp->SFFHeaderWritten )
	{
        infomsg( "noch kein header geschrieben (EnqLine)!!!!!!!!!!\n" );
	}
    if( len <= 0 )
    {
        if( tp->EmptyLines )
        {
            SFF_ENQUEUE1( tp, 216 + tp->EmptyLines );
            tp->EmptyLines = 0;
        }
        return;
    }

    /*----- Leerzeilenbehandlung ------------------------------------------*/
    if( leer )
    {
        if( ++tp->EmptyLines >= 37 )
        {
            SFF_ENQUEUE1( tp, 216 + tp->EmptyLines );
            tp->EmptyLines = 0;
        }
        return;
    }

    /*---------------------------------------------------------------------*/
    len++;
    if( tp->EmptyLines )
    {
        SFF_ENQUEUE1( tp, 216 + tp->EmptyLines );
        tp->EmptyLines = 0;
    }
    if( len > 216 )
    { 
        SFF_ENQUEUE1( tp, 0x00 );
        SFF_ENQUEUE1( tp, len & 0x0ff	);
        SFF_ENQUEUE1( tp, len >> 8	);
    } else SFF_ENQUEUE1( tp, len );
    SFF_ENQUEUE( tp, tp->LineBuff, len );
    tp->LineBuffPtr = tp->LineBuff;
}
/*=====================================================================*\
  \*=====================================================================*/
void	SFFinitDecoder	( T3x *tp, int first )
{
    CSFF *			tcsff	= tp->pCsff;
	SActualCaps	*	a		= &tp->actualCaps;
   	SRxECM *		e		= tp->pRxECM;

	//infomsg( "SFFinitDecoder\n" );

    if( first )
    {
        infomsg( "[T30] SFFinitDecoder Ptp %d PPSCMD %d\n", e->numConseqAnsweredPPRs, e->PPScmd );
        tp->RXfinish = 0;
        tcsff->ECMcrc 	 = 0xffff;
        tcsff->ECMnBytes	 = tcsff->ECMnumBits = tcsff->ECMbyte = tcsff->ECMrun1 	 = 0;
        if (!e->numConseqAnsweredPPRs && e->PPScmd != PPS_NULL )
        {
            memset( tcsff, 0, sizeof(CSFF ));
			//infomsg( "no error SFFinitDecoder memset tcsff\n" );
			//infomsg( "  " );
            tp->cumErrs = 0;
            tp->numErrs = 0;
			tp->numErrsInPage	= 0;
            tp->actLine = 0;
        }
		else
		{

//            memset( tcsff, 0, sizeof(CSFF ));
			memset( tcsff->ECMauxBuff, 0, sizeof( tcsff->ECMauxBuff ) );
			tcsff->ECMsync	= 0;		// added by Peter, otherwise there will be problems in generateECM()
										//  (Vodafon bug, reading data as RCP which is not valid)
		}

		// future nur dies bleibt
        if( a->ECM )
		{ 
			ECMresetdata( tp );
		}


  //      if( a->ECM )
		//{ 
		//	tp->generateSFF = generateECM; infomsg( "[T30]---- generateECM\n" );
		//	ECMresetdata( tp );
		//}
  //      else if( a->T6 )
		//{ 
		//	tp->generateSFF = generateT6;  infomsg( "[T30]---- generateT6\n" ); 
		//}
  //      else if( a->_2D )
		//{ 
		//	tp->generateSFF = generate2D;  infomsg( "[T30]---- generate2D\n" ); 
		//}
  //      else
		//{
		//	tp->generateSFF = generate1D;  infomsg( "[T30]---- generate1D\n" ); 
		//}

        if( ( !e->numConseqAnsweredPPRs && e->PPScmd != PPS_NULL ) ) //  || !tp->RemoteECM ) todo co sonst kein InitHuffmannDecoder2D()
        {
            //	if( a->JBIG ){ InitJBIGDecoder(&(tp->sd));   infomsg(  "!!! INIT T.85 Decoder !!!\n"); }
            //	else
            if( a->_2D || a->T6 ) InitHuffmanDecoder2D( tp );
        }
    }
    if( !e->numConseqAnsweredPPRs && e->PPScmd != PPS_NULL ) _SFFINITLINE();
}

//void SFFInitEncoder( T3x *tp )
//{
//    CSFF *tcsff	= tp->pCsff;
//	SActualCaps	*	a	= &tp->actualCaps;
//
////#warning SFFInitEncoder
//	/*if( a->ECM )
//	{ 
//		infomsg( "SFFInitEncoder() no error ECM EnqRTC_1D\n" );
//		tp->EnqRTC		= EnqRTC_1D;
//	}
//    else */
//#if 0
//
//	if( a->T6 )
//	{ 
//		infomsg( "SFFInitEncoder() no error EnqRTC_T6 \n" );
//		tp->EnqRTC		= EnqRTC_T6;
//	}
//    else if( a->_2D )
//	{ 
//		infomsg( "SFFInitEncoder() no error EnqRTC_2D \n" );
//		tp->EnqRTC		= EnqRTC_2DnoT6;
//		//infomsg( "SFFInitEncoder no error EnqRTC_2D\n" );
//	}
//    else
//	{
//		infomsg( "SFFInitEncoder() no error EnqRTC_1D \n" );
//		tp->EnqRTC		= EnqRTC_1D;
//	}
//
//#endif
//}

void SetLineValid( T3x *tp, int lineValid, const unsigned char * name )
{
	tp->lineValid	= lineValid;
	//infomsg( name );
	//infomsg( " calls no error SetLineValid() " );
	//infomsg( " %d", lineValid );
	//infomsg( "\n" );

}
