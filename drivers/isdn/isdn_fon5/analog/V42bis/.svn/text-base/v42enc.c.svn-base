/*---------------------------------------------------------------------------*\
$Header$
$Log$
\*---------------------------------------------------------------------------*/
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "v42.h"
#include "v42macro.h"

#include "fdebug.h"

#ifdef DEBUG_LOW
static char msg[80];
static void debug_code( int code ) {
    switch( code ) {
	case V42_ETM   : debug_S( "ETM" ); break;
	case V42_FLUSH : debug_S( "FLUSH" ); break;
	case V42_STEPUP: debug_S( "STEPUP" ); break;
	default        :
	    if( code > V42_N5 ) {
		sprintf( msg, "<%d>", code ); debug_S(msg);
	    } else if( code >= V42_N6 ) {
		code-=V42_N6;
		if( isalnum(code) ) {
		    sprintf( msg, "<%c>", code ); debug_S(msg);
		} else {
		    sprintf( msg, "<%d>", code ); debug_S(msg);
		}
	    }
    }
}
#endif

#define TEST_CYCLE 200
/*---------------------------------------------------------------------------*\
    PROTOTYPES
\*---------------------------------------------------------------------------*/
#ifndef _ICC
static	int PackCodesEnhanced(struct V42Enc *enc);
static	int PackCodesNormal(struct V42Enc *enc);
static	int V42EncodeTestCompression(struct V42Enc *enc);
static void V42EncodeReset( V42enc *enc );
static	int V42EncodeFlush(struct V42Enc *enc);
#endif
static	int V42EncodeEnterCompressed(struct V42Enc *enc);
static	int V42EncodeEnterTransparent(struct V42Enc *enc);
static	int V42EncodeSignalReset(struct V42Enc *enc);
static	int V42EncodeTransparent(struct V42Enc *enc);
static	int V42EncodeCompressed(struct V42Enc *enc);

/*---------------------------------------------------------------------------*\
    MACROS (for Output)
\*---------------------------------------------------------------------------*/
#define _byte_output( b ) {		      \
    *bb = (unsigned char)b; bb++;	      \
}

#define _code_output( code ) {				   \
  /*----- debug um Aushandlung zu mit P1=512 zu testen -----*/\
  /*----- if( code > 512 ) debug_I(code,10); -----*/	   \
  CrntShiftDWord += (unsigned long)(code)<<CrntShiftState; \
  CrntShiftState += C2; 				   \
  do {							   \
    *bb = (unsigned char)CrntShiftDWord; bb++;		   \
    CrntShiftDWord >>= 8;				   \
    CrntShiftState  -= 8;				   \
  } while( CrntShiftState > 7 );			   \
}

#define _code_flush_bits( flush ) {		    \
    while( CrntShiftState > 0 ) {		    \
	*bb = (unsigned char)CrntShiftDWord; bb++;  \
	/*----- debug_S("\nBYTEALIGN"); -----*/     \
	/*----- debug_I(CrntShiftDWord,10); -----*/ \
	/*----- debug_I(CrntShiftState,10); -----*/ \
	CrntShiftDWord>>=8;			    \
	CrntShiftState -=8;			    \
    }						    \
    CrntShiftDWord = 0; 			    \
    CrntShiftState = 0; 			    \
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int PackCodesEnhanced( V42enc *enc )
{
    unsigned int  *ib;
    unsigned char *bb;
    int 	   C2;
    int 	   C3;
    int 	   CrntShiftState;
    unsigned long  CrntShiftDWord;
    int 	   Code;
    int 	   code_count;

    ib		   = enc->tmpBuf;
    code_count	   = enc->TmpOut - enc->tmpBuf;
    bb		   = enc->Out;
    C2		   = enc->C2;
    C3		   = enc->C3;
    CrntShiftState = enc->CrntShiftState;
    CrntShiftDWord = enc->CrntShiftDWord;

#ifdef DEBUG_LOW
debug_S( "\nPackCodes\n" );
#endif
    while( code_count ) {
	if( C2==V42_N1 )
	    break;
	Code = (int)*ib; ib++;
	while( Code > C3 ) {
#ifdef DEBUG_LOW
debug_S( "\nSTEPUP\n" ); debug_I(C2,10);
#endif
	    _code_output( V42_STEPUP );
	    C2++;
	    C3 = (1<<C2)-1;
	    /*----- C3 = (C3<<1)+1; -----*/
	}
	_code_output( Code );
	code_count--;
    }
    while( code_count ) {
	Code = (int)*ib; ib++;
	_code_output( Code );
	code_count--;
    }

    enc->C2		= C2;
    enc->C3		= C3;
    enc->CrntShiftState = CrntShiftState;
    enc->CrntShiftDWord = CrntShiftDWord;
    enc->Out		= bb;
    /*----- tmp buffer flushed -----*/
    enc->TmpOut 	= enc->tmpBuf;

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int PackCodesNormal( V42enc *enc )
{
    unsigned int  *ib;
    unsigned char *bb;
    int 	   C2;
    int 	   C3;
    int 	   CrntShiftState;
    unsigned long  CrntShiftDWord;
    int 	   Code;
    int 	   code_count;

    ib		   = (unsigned int*)(enc->tmpBuf);
    code_count	   = enc->TmpOut - (unsigned int*)(enc->tmpBuf);
    bb		   = (unsigned char*)(enc->Out);
    C2		   = enc->C2;
    C3		   = enc->C3;
    CrntShiftState = enc->CrntShiftState;
    CrntShiftDWord = enc->CrntShiftDWord;

#ifdef DEBUG_LOW
debug_S( "\nPackCodes\n" );
#endif
    while( code_count-- ) {
	Code = (int)*ib; ib++;
	while( Code > C3 ) {
#ifdef DEBUG_LOW
debug_S( "\nSTEPUP\n" ); debug_I(C2,10);
#endif
	    _code_output( V42_STEPUP );
	    C2++;
	    C3 = (1<<C2)-1;
	}
	if( Code>=V42_N6 ) {
	    _code_output( Code );
	}
	else if( Code==V42_ETM ) {
	    /*----- enter transparent mode -----*/
	    /*----- ETM / byte align -----*/
	    _code_output( V42_ETM );
	    _code_flush_bits( 1 );
#ifdef DEBUG_LOW
debug_S( "ETM\n" );
#endif
	}
	else if( Code==V42_FLUSH ) {
	    /*----- send flush code if not byte aligned -----*/
	    if( CrntShiftState ) {
		_code_output( V42_FLUSH )
#ifdef DEBUG_LOW
debug_S( "FLUSH\n" );
#endif
	    }
	    _code_flush_bits( 1 );
	}
    }
    /*----- immer byte aligned abschlieáen -----*/
    /*----- _code_flush_bits( 1 ); -----*/

    enc->C2		= C2;
    enc->C3		= C3;
    enc->CrntShiftState = CrntShiftState;
    enc->CrntShiftDWord = CrntShiftDWord;
    enc->Out		= bb;
    /*----- tmp buffer flushed -----*/
    enc->TmpOut 	= enc->tmpBuf;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V42EncRelease( V42enc *enc )
{
    if( enc->HTable ) {
	CA_FREE( enc->HTable );
	enc->HTable = NULL;
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
    Reset Dictionary
\*---------------------------------------------------------------------------*/
static void V42EncodeReset( V42enc *enc )
{
    int i;
    unsigned int *HPrev;
    unsigned int *HNext;

    HPrev = enc->HPrev;
    HNext = enc->HNext;

    enc->C1	       = FIRST_FREE;
    enc->C2	       = 8 + 1;        /* Number of bits per code */
    enc->C3	       = 0x01ff;       /* Mask Max. code of C2 */
    enc->AccuString    = EMPTY_STRING; /* Signal for first code */
    enc->AccuStringLen = 0;
    enc->LastNewCode   = NO_CODE;
    enc->exception     = 0;
    enc->escape        = 0;		 /* escape character */

    /*----- reset of dictionary -----*/
    enc->wrap = 0;
    /*----- memset( enc->HTable, 0xff, (unsigned int)(HT_CODES*sizeof(unsigned long)) ); -----*/
    memset( enc->HChildCount, 0x00, (unsigned int)(HT_CODES*sizeof(unsigned int)) );
    for( i=HT_SLOTS_OFFSET ; i<HT_SLOTS_OFFSET+HT_SLOTS ; i++ ) {
	HNext[i] = HPrev[i] = i;
    }
}
/*---------------------------------------------------------------------------*\
    negotiation parameter:
    P1 = Number of codewords
    P2 = Maximum string size
\*---------------------------------------------------------------------------*/
int V42EncInit( V42enc *enc, int osize, int P1, int P2 )
{
    unsigned int allocsize=0;

    enc->compressed	= 1;		/* 1 if compressed, 0 if transparent */
    enc->CrntShiftState = 0;
    enc->CrntShiftDWord = 0L;
    enc->N2 = P1;		/* Total number of codewords */
    enc->N7 = P2;		/* Maximum string length */

#ifdef DEBUG
debug_S( "EncInit" );
debug_S( "P1:" ); debug_I( P1, 10 );
debug_S( "P2:" ); debug_I( P2, 10 );
debug_S( "\n" );
#endif
    if( !enc->HTable ) {
	allocsize =   HT_CODES * sizeof( long )  /* HTable */
		    + HT_CODES * sizeof( int )	 /* HChildCount */
#if HT_SLOTS_OFFSET==0
		    + HT_CODES * sizeof( int )	 /* HPrev */
		    + HT_CODES * sizeof( int )	 /* HNext */
#else
		    + (HT_CODES+HT_SLOTS) * sizeof( int )   /* HPrev */
		    + (HT_CODES+HT_SLOTS) * sizeof( int )   /* HNext */
#endif
		    + osize * 2 * sizeof( int ); /* temp buffer */
#ifdef FDEBUG
debug_S( "ENC_ALLOC:" );
debug_I( allocsize, 16 );
debug_S( "\n" );
#endif
	enc->HTable = (unsigned long*)CA_MALLOC( allocsize );
	if( !enc->HTable )
	    return -1;
    }
    enc->HChildCount = (unsigned int *)(enc->HTable	 + HT_CODES);
    enc->HPrev	     = (unsigned int *)(enc->HChildCount + HT_CODES);
#if HT_SLOTS_OFFSET==0
    enc->HNext	     = (unsigned int *)(enc->HPrev	 + HT_CODES);
    enc->tmpBuf      = (unsigned int *)(enc->HNext	 + HT_CODES);
#else
    enc->HNext	     = (unsigned int *)(enc->HPrev	 + HT_CODES+HT_SLOTS);
    enc->tmpBuf      = (unsigned int *)(enc->HNext	 + HT_CODES+HT_SLOTS);
#endif

    enc->tmpBufLen   = osize * 2;
    enc->testbytes   = 0;
    enc->matches     = 0;
    enc->rehashes    = 0;
    enc->framematches	  = 0;
    enc->framerehashes	  = 0;
    enc->transp2comp = 0;
    enc->comp2transp = 0;
    enc->resets      = 0;

    /*----- Reset Hash Table -----*/
    V42EncodeReset( enc );

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeTestCompression( V42enc *enc )
{
    int iLen;
    int oLen;
    int reset = 0;

#ifdef DEBUG_LOW
/*----- #ifdef DEBUG -----*/
debug_S("Test:");
debug_S("match:"); debug_I(enc->matches,10);
debug_S("rehash:"); debug_I(enc->rehashes,10);
debug_S("\n");
#endif
    /*----- reset = enc->rehashes > TEST_CYCLE*4; -----*/
    reset = enc->rehashes > TEST_CYCLE*2;
    /*----- reset = 0; -----*/
#ifdef DEBUG_LOW
if( reset )
debug_S("->RESET");
#endif
    if( enc->compressed ) {
	if( reset ) {
	    V42EncodeEnterTransparent( enc );
	    V42EncodeSignalReset( enc );
	}
	else {
	    iLen = enc->In  - enc->iBuf;
	    oLen = enc->Out - enc->oBuf;
	    if( oLen > iLen ) {
#ifdef DEBUG_LOW
debug_S("->ETM");
#endif
		V42EncodeEnterTransparent( enc );
		enc->comp2transp++;
		/*----- test -----*/
		/*----- V42EncodeSignalReset( enc ); -----*/
	    }
	}
    }
    else {
	if( reset ) {
	    V42EncodeSignalReset( enc );
	}
	else if( enc->matches >= TEST_CYCLE*28/100 ) {
#ifdef DEBUG_LOW
debug_S("->ECM");
#endif
	    /*----- test -----*/
	    /*----- switch to compressed if 28% of chars matched -----*/
	    V42EncodeEnterCompressed( enc );
	    enc->transp2comp++;
	}
    }
    enc->matches=0;
    enc->rehashes=0;
#ifdef DEBUG_LOW
debug_S("\n");
#endif
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeEnterCompressed( V42enc *enc )
{
    unsigned char *bb;

    bb		   = enc->Out;

#ifdef DEBUG_LOW
debug_S("EnterCompressed\n");
#endif
    _byte_output( enc->escape );
    _byte_output( V42_ECM );
    /*----- Exception process next character -----*/
    if( enc->AccuString!=EMPTY_STRING ) /* nach reset ??? */
	enc->exception = 1;

    enc->compressed = 1;
    enc->Out	    = bb;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeEnterTransparent( V42enc *enc )
{
    int AccuString;
    unsigned int    *TmpOut;
#ifdef DEBUG_LOW
debug_S("EnterTransparent\n");
#endif
    /*----- Exception process next character -----*/

    AccuString = enc->AccuString;
    TmpOut     = enc->TmpOut;
#ifdef DEBUG_LOW
debug_S("ETM->");
#endif
    if( !enc->exception ) {
	if( AccuString!=EMPTY_STRING ) {
	    if( AccuString < V42_N4 )
		AccuString+=V42_N6;
	    *TmpOut = AccuString;  TmpOut++;
#ifdef DEBUG_LOW
debug_code( AccuString );
#endif
	}
    }
#ifdef DEBUG_LOW
debug_S("\n");
#endif
    *TmpOut = V42_ETM; TmpOut++;
    enc->TmpOut = TmpOut;

    enc->compressed = 0;
    enc->exception = 1;

    return PackCodesNormal( enc );
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeSignalReset( V42enc *enc )
{
    unsigned char *bb;

    bb		   = enc->Out;

#ifdef DEBUG_LOW
debug_S("SignalReset\n");
#endif
    _byte_output( enc->escape );
    _byte_output( V42_RESET );

    enc->resets++;
    enc->Out	    = bb;

    V42EncodeReset( enc );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeFlush( V42enc *enc )
{
    int AccuString;
    unsigned int    *TmpOut;

    /*----- Exception process next character -----*/

    if( !enc->compressed ) {
	enc->exception = 1;
	return 0;
    }

    AccuString = enc->AccuString;
    TmpOut     = enc->TmpOut;
#ifdef DEBUG_LOW
debug_S("V42EncodeFlush->"); debug_code( AccuString ); debug_S("\n");
#endif
    if( !enc->exception ) {
	if( AccuString!=EMPTY_STRING ) {
	    if( AccuString < V42_N4 )
		AccuString+=V42_N6;
	    *TmpOut = AccuString;  TmpOut++;
	}
    }
    *TmpOut = V42_FLUSH; TmpOut++;
    enc->TmpOut = TmpOut;

    enc->exception = 1;

    return PackCodesNormal( enc );
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V42Encode(
    V42enc *enc,
    unsigned char *iBuf,
    int iLen,
    unsigned char *oBuf,
    int oLen
)
{
    int rv=0;
    unsigned char *InEnd2;
    int nextcheck=0;

#ifdef DEBUG_LOW
debug_S("\nV42Encode:"); debug_I(iLen,10); debug_S("\n");
#endif
    if( iLen<=0 )
	return 0;
    enc->iBuf	    =
    enc->In	    = iBuf;
	 InEnd2     =
    enc->InEnd	    = iBuf + iLen;
    enc->oBuf	    =
    enc->Out	    = oBuf;
    enc->OutEnd     = oBuf + oLen;
    enc->TmpOut     = enc->tmpBuf;
    enc->TmpOutEnd  = enc->tmpBuf + enc->tmpBufLen;

    enc->framerehashes = 0;
    enc->framematches  = 0;

    /* start of frame, force compressed */
    /*----- enc->compressed = 1; -----*/

    nextcheck = enc->testbytes;
    enc->testbytes += iLen;
    while( (enc->In < InEnd2) && !rv ) {
#ifdef DEBUG_LOW
debug_S("testbytes"); debug_I(enc->testbytes,10); debug_S("\n");
debug_S("nextcheck"); debug_I(nextcheck,10); debug_S("\n");
#endif
	enc->InEnd = enc->In + TEST_CYCLE-nextcheck;
	nextcheck=0;

	if( enc->InEnd > InEnd2 )
	    enc->InEnd = InEnd2;

	while( (enc->In < enc->InEnd) && !rv ) {
	    if( enc->compressed )
		rv = V42EncodeCompressed( enc );
	    else
		rv = V42EncodeTransparent( enc );
	}

	enc->framerehashes += enc->rehashes;
	enc->framematches  += enc->matches;

	if( !rv && (enc->testbytes >= TEST_CYCLE) ) {
	    enc->testbytes -= TEST_CYCLE;
	    rv = V42EncodeTestCompression( enc );
	}
    }

    if( !rv )
	rv = V42EncodeFlush( enc );
    if( !rv )
	rv = enc->Out - enc->oBuf;

    return rv;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42EncodeTransparent( V42enc *enc )
{
    int 	    c1;
    int 	    AccuString;
    unsigned int    slot;
    unsigned int    entry;
    unsigned long   key;
    unsigned long   *HTable;
    unsigned int    *HChildCount;
    unsigned int    *HPrev;
    unsigned int    *HNext;
    int 	    Character;
    int 	    wrap;
    unsigned char   *In;
    unsigned char   *InEnd;
    unsigned char   *Out;
    int 	    exception;
    int 	    n2;
    int 	    n7;
    int 	    AccuStringLen;
    int 	    escape;
    int 	    matches;
    int 	    rehashes;
    int 	    LastNewCode;

    c1		  = enc->C1;
    HTable	  = enc->HTable;
    HChildCount   = enc->HChildCount;
    HPrev	  = enc->HPrev;
    HNext	  = enc->HNext;
    wrap	  = enc->wrap;
    AccuString	  = enc->AccuString;
    In		  = enc->In;
    InEnd	  = enc->InEnd;
    Out 	  = enc->Out;
    n2		  = enc->N2;
    n7		  = enc->N7;
    AccuStringLen = enc->AccuStringLen;
    LastNewCode   = enc->LastNewCode;
    exception	  = enc->exception;
    escape	  = enc->escape;
    matches	  = enc->matches;
    rehashes	  = enc->rehashes;

#ifdef DEBUG_LOW
debug_S("\nV42EncodeTransparent:"); debug_I(InEnd-In,10); debug_S("\n");
#endif
    if( AccuString==EMPTY_STRING ) {
	AccuString = *In; In++;
	*Out = (unsigned char)AccuString; Out++;
#ifdef DEBUG_LOW
debug_S("O1"); debug_code(AccuString+V42_N6);
#endif
	CHECKESCT(AccuString);
	AccuStringLen = 1;
    }
    while( In < InEnd ) {
	    Character  = *In; In++;
	    *Out   = (unsigned char)Character; Out++;
#ifdef DEBUG_LOW
debug_S("O"); debug_code(Character+V42_N6);
#endif
	    CHECKESCT(Character);
	    /*----- Search dictionary for string+character -----*/
	    key  = KEY( Character, AccuString );
	    /*----- slot = HASH( Character, AccuString ); -----*/
	    slot = HASH( key );
	    SEARCHNODE(slot,key);
new_code:
#ifdef DEBUG_LOW
debug_S("UD:"); debug_I(AccuString,10); debug_I(Character,10);
#endif
	    /*----- Add string+character to dictionary -----*/
	    if( AccuStringLen < n7 ) {
		INSERTNODE(slot,c1,AccuString,key);
		/*----- INSERTNODE(entry,c1,AccuString,key); -----*/
#ifdef DEBUG_LOW
debug_S("+");
debug_I(c1,10);
debug_I(slot,16);
debug_S("LEN"); debug_I(AccuStringLen+1,10);
#endif
		LastNewCode = c1;
		RECOVERNODE;
	    }
#ifdef DEBUG_LOW
else {
debug_S("-"); debug_I(c1,10);
debug_S("LEN"); debug_I(AccuStringLen+1,10);
}
#endif
		exception = 0;
		/*----- string = unmatched character -----*/
		AccuString = Character;
		AccuStringLen = 1;
#ifdef DEBUG_LOW
debug_S("\n");
#endif
		continue;
old_code:
		matches++;
		/*----- string+character found -----*/
		if( exception ) {
#ifdef DEBUG_LOW
debug_S("exception1");
#endif
		    exception = 0;
		    /*----- string = character -----*/
		    AccuString=Character;
		    AccuStringLen=1;
		    LastNewCode = NO_CODE;
		    continue;
		}
		AccuStringLen++;
		AccuString = entry;
		/*----- = last ? -----*/
		if( AccuString==LastNewCode ) {
#ifdef DEBUG_LOW
debug_S("\n");
#endif
		    /*----- string = unmatched character -----*/
		    AccuString=Character;
		    AccuStringLen=1;
		    LastNewCode = NO_CODE;
		}
    } /* while */

    enc->C1 = c1;
    enc->AccuString    = AccuString;
    enc->AccuStringLen = AccuStringLen;
    enc->LastNewCode   = LastNewCode;
    enc->wrap	       = wrap;
    enc->In	       = In;
    enc->Out	       = Out;
    enc->exception     = exception;
    enc->escape        = escape;
    enc->matches       = matches;
    enc->rehashes	= rehashes;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int V42EncodeCompressed( V42enc *enc )
{
    int 	    c1;
    int 	    AccuString;
    unsigned int    slot;
    unsigned int    entry;
    unsigned long   key;
    unsigned long   *HTable;
    unsigned int    *HChildCount;
    unsigned int    *HPrev;
    unsigned int    *HNext;
    int 	    Character;
    int 	    wrap;
    unsigned char   *In;
    unsigned char   *InEnd;
    unsigned int    *TmpOut;
    int 	    exception;
    int 	    n2;
    int 	    n7;
    int 	    AccuStringLen;
    int 	    LastCode;
    int 	    LastNewCode;
    int 	    escape;
    int 	    matches;
    int 	    rehashes;

    c1		  = enc->C1;
    HTable	  = enc->HTable;
    HChildCount   = enc->HChildCount;
    HPrev	  = enc->HPrev;
    HNext	  = enc->HNext;
    wrap	  = enc->wrap;
    AccuString	  = enc->AccuString;
    In		  = enc->In;
    InEnd	  = enc->InEnd;
    TmpOut	  = enc->TmpOut;
    n2		  = enc->N2;
    n7		  = enc->N7;
    AccuStringLen = enc->AccuStringLen;
    LastNewCode   = enc->LastNewCode;
    exception	  = enc->exception;
    escape	  = enc->escape;
    matches	  = enc->matches;
    rehashes	  = enc->rehashes;

#ifdef DEBUG_LOW
debug_S("\nV42EncodeCompressed:"); debug_I(InEnd-In,10); debug_S("\n");
debug_S("AccuStringLen:"); debug_I(AccuStringLen,10); debug_S("\n");
#endif
    if( AccuString==EMPTY_STRING ) {
	AccuString = *In; In++;
	CHECKESC(AccuString);
#ifdef DEBUG_LOW
debug_S("\nI1"); debug_code(AccuString+V42_N6);
#endif
	AccuStringLen = 1;
    }
    while( In < InEnd ) {
	    Character  = *In; In++;
	    CHECKESC(Character);
#ifdef DEBUG_LOW
debug_S("I"); debug_code(Character+V42_N6);
#endif
	    /*----- Search dictionary for string+character -----*/
	    key  = KEY( Character, AccuString );
	    /*----- slot = HASH( Character, AccuString ); -----*/
	    slot = HASH( key );
	    SEARCHNODE(slot,key);
new_code:
#ifdef DEBUG_LOW
debug_S("UD:"); debug_I(AccuString,10); debug_I(Character,10);
#endif
	    /*----- Add string+character to dictionary -----*/
	    if( AccuStringLen < n7 ) {
		INSERTNODE(slot,c1,AccuString,key);
		/*----- INSERTNODE(entry,c1,AccuString,key); -----*/
#ifdef DEBUG_LOW
debug_S("+");
debug_I(c1,10);
debug_I(slot,16);
debug_S("LEN"); debug_I(AccuStringLen+1,10);
#endif
		LastNewCode = c1;
		RECOVERNODE;
	    }
#ifdef DEBUG_LOW
else {
debug_S("-"); debug_I(c1,10);
debug_S("LEN"); debug_I(AccuStringLen+1,10);
}
#endif
	    if( !exception ) {
		/*----- Send codeword -----*/
		if( AccuString < V42_N4 )
		    AccuString+=V42_N6;
#ifdef DEBUG_LOW
debug_S("O"); debug_code(AccuString);
#endif
		*TmpOut = AccuString; TmpOut++;
	    }
#ifdef DEBUG_LOW
else debug_S("exception2");
debug_S("\n");
#endif
	    exception = 0;
	    /*----- string = unmatched character -----*/
	    AccuString	= Character;
	    AccuStringLen = 1;
	    continue;
old_code:
	    matches++;
	    /*----- string+character found -----*/
	    if( exception ) {
#ifdef DEBUG_LOW
debug_S("exception3\n");
#endif
		exception = 0;
		/*----- string = character -----*/
		AccuString=Character;
		AccuStringLen=1;
		LastNewCode = NO_CODE;
		continue;
	    }
	    AccuStringLen++;
	    LastCode = AccuString;
	    AccuString = entry;
	    /*----- = last ? -----*/
	    if( AccuString==LastNewCode ) {
#ifdef DEBUG_LOW
debug_C('!'); debug_code(AccuString);
#endif
		/*----- Send codeword -----*/
		if( LastCode < V42_N4 )
		    LastCode+=V42_N6;
#ifdef DEBUG_LOW
debug_S("O"); debug_code(LastCode); debug_S("\n");
#endif
		*TmpOut = LastCode; TmpOut++;
		/*----- string = unmatched character -----*/
		AccuString=Character;
		AccuStringLen=1;
		LastNewCode = NO_CODE;
	    }
    } /* while */

    enc->C1	       = c1;
    enc->AccuString    = AccuString;
    enc->AccuStringLen = AccuStringLen;
    enc->LastNewCode   = LastNewCode;
    enc->wrap	       = wrap;
    enc->In	       = In;
    enc->TmpOut        = TmpOut;
    enc->exception     = exception;
    enc->escape        = escape;
    enc->matches       = matches;
    enc->rehashes      = rehashes;
#ifdef DEBUG_LOW
debug_S("AccuStringLen:"); debug_I(AccuStringLen,10); debug_S("\n");
#endif

    return PackCodesEnhanced( enc );
}
