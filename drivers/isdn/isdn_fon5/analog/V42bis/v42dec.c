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

#define FLUSHON 1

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

/*---------------------------------------------------------------------------*\
    PROTOTYPES
\*---------------------------------------------------------------------------*/
#ifndef _ICC
static	int UpdateDictionary(struct V42Dec *dec,int AccuString,int AccuStringLen,int Character);
static	int V42DecodeFlush( V42dec *dec );
#endif
static	int V42DecodeTransparent(struct V42Dec *dec);
static	int V42DecodeCompressed(struct V42Dec *dec);
static	void V42DecodeReset( V42dec *dec );

/*---------------------------------------------------------------------------*\
    MACROS
    printf( "[%x,%x,%d]", Code, C3, C2 ); \
\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW
#define DecInput( Code )					\
{   do								\
    {	if( In>=InEnd ) goto no_input;				\
debug_S("IN:");                                                 \
debug_I(*In,16);						\
	CrntShiftDWord += (unsigned long)*In << CrntShiftState; \
	In++;							\
	CrntShiftState += 8;					\
    }								\
    while( CrntShiftState < C2 );				\
    (Code) = (int)(CrntShiftDWord & C3);			\
    CrntShiftDWord >>= C2;					\
    CrntShiftState -= C2;					\
}
#else
#define DecInput( Code )					\
{   do								\
    {	if( In>=InEnd ) goto no_input;				\
	CrntShiftDWord += (unsigned long)*In << CrntShiftState; \
	In++;							\
	CrntShiftState += 8;					\
    }								\
    while( CrntShiftState < C2 );				\
    (Code) = (int)(CrntShiftDWord & C3);			\
    CrntShiftDWord >>= C2;					\
    CrntShiftState -= C2;					\
}
#endif

#define DecInputAlign { 					\
    CrntShiftDWord = 0; 					\
    CrntShiftState = 0; 					\
}

#ifdef XDEBUG
#define DecPeekInput(Code)				 \
{							 \
    int ShiftState = CrntShiftState;			 \
    unsigned long ShiftDWord = CrntShiftDWord;		 \
    unsigned char *In2 = In;				 \
							 \
    do							 \
    {	if( In2>=InEnd ) goto no_input; 		 \
	ShiftDWord += (unsigned long)*In2 << ShiftState; \
	In2++;						 \
	ShiftState += 8;				 \
    }							 \
    while( ShiftState < C2 );				 \
    (Code) = (int)(ShiftDWord & C3);			 \
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int UpdateDictionary(
    V42dec *dec,
    int AccuString,
    int AccuStringLen,
    int Character
)
{
    unsigned int    slot;
    unsigned int    entry;
    unsigned long   key;
    unsigned long   *HTable;
    unsigned int    *HChildCount;
    unsigned int    *HPrev;
    unsigned int    *HNext;
    int 	    wrap;
    int 	    c1;
    int 	    n2;
    int 	    rehashes = 0;
    int 	    LastNewCode;

#ifdef DEBUG_LOW
int check = 0;
#endif

#ifdef DEBUG_LOW
debug_S("UD:"); debug_I(AccuString,10); debug_I(Character,10);
debug_S("LL:"); debug_I(AccuStringLen,10);
#endif
    if( AccuStringLen >= dec->N7 ) {
#ifdef DEBUG_LOW
debug_S("-"); debug_I(dec->C1,10); debug_S("\n");
#endif
	return 0;
    }

    c1		  = dec->C1;
    n2		  = dec->N2;
    HTable	  = dec->HTable;
    HChildCount   = dec->HChildCount;
    HPrev	  = dec->HPrev;
    HNext	  = dec->HNext;
    wrap	  = dec->wrap;
    LastNewCode   = dec->LastNewCode;

    /*----- Search dictionary for string+character -----*/
    key  = KEY( Character, AccuString );
    /*----- slot = HASH( Character, AccuString ); -----*/
    slot = HASH( key );
    SEARCHNODE(slot,key);
new_code:
    /*----- Add string+character to dictionary -----*/
    INSERTNODE(slot,c1,AccuString,key);
    /*----- INSERTNODE(entry,c1,AccuString,key); -----*/
#ifdef DEBUG_LOW
debug_S("+");
debug_I(c1,10);
debug_I(slot,16);
debug_S("LEN"); debug_I(AccuStringLen+1,10);
#endif
    dec->LastNewCode = c1;
    RECOVERNODE;
    dec->C1=c1;
    dec->wrap = wrap;
    return 0;

old_code:
    /*----- if string exist, do nothing -----*/
#ifdef DEBUG_LOW
debug_S( "!string vorhanden!" );
#endif
    /*----- LastNewCode = 0; -----*/
    dec->LastNewCode = 0;
    dec->wrap = wrap;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static	int V42DecodeFlush( V42dec *dec )
{
    /*----- Exception process next character -----*/
    dec->exception = 1;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V42Decode(
    V42dec *dec,
    unsigned char *iBuf,
    int iLen,
    unsigned char *oBuf,
    int oLen
)
{
    int rv=0;

    /* start of frame, force compressed */
    /*----- MultiData -----*/
    /*----- dec->compressed = 1; -----*/
    dec->iBuf	    =
    dec->In	    = iBuf;
    dec->InEnd	    = iBuf + iLen;
    dec->oBuf	    =
    dec->Out	    = oBuf;
    dec->OutEnd     = oBuf + oLen;

#ifdef XDEBUG
    while( (dec->In<dec->InEnd) && dec->Out< dec->OutEnd && !rv ) {
#else
    while( (dec->In<dec->InEnd) && !rv ) {
#endif
	if( dec->compressed )
	    rv = V42DecodeCompressed( dec );
	else
	    rv = V42DecodeTransparent( dec );
    }
    if( !rv )
	rv = V42DecodeFlush( dec );

    if( !rv )
	rv = dec->Out - dec->oBuf;

    return rv;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int V42DecodeTransparent( V42dec *dec )
{
    /*----- for encode part -----*/
    int 	    c1;
    int 	    AccuString;
    int 	    AccuStringLen;
    unsigned int    slot;
    unsigned int    entry;
    unsigned long   key;
    int 	    wrap;
    /*----- for encode part -----*/
    unsigned long   *HTable;
    unsigned int    *HChildCount;
    unsigned int    *HPrev;
    unsigned int    *HNext;

    int Character;
    unsigned char *In;
    unsigned char *InEnd;
    unsigned char *Out;
    unsigned char *OutEnd;
    int escape;
    int escdetect;

    int 	    exception;
    int 	    n2;
    int 	    n7;
    int 	    rehashes = 0;
    int 	    LastNewCode;

    In		   = dec->In;
    InEnd	   = dec->InEnd;
    Out 	   = dec->Out;
    OutEnd	   = dec->OutEnd;
    escape	   = dec->escape;
    escdetect	   = dec->escdetect;

    /*----- for encode part -----*/
    c1		   = dec->C1;
    AccuString	   = dec->AccuString;
    AccuStringLen  = dec->AccuStringLen;
    n2		   = dec->N2;
    n7		   = dec->N7;
    HTable	   = dec->HTable;
    HChildCount    = dec->HChildCount;
    HPrev	   = dec->HPrev;
    HNext	   = dec->HNext;
    wrap	   = dec->wrap;
    exception	   = dec->exception;
    LastNewCode    = dec->LastNewCode;

#ifdef DEBUG_LOW
debug_S("\nV42DecodeTransparent:"); debug_I(InEnd-In,10); debug_S("\n");
#endif
    /*----- main loop -----*/

#ifdef XDEBUG
    while( In < InEnd && Out < OutEnd ) {
#else
    while( In < InEnd ) {
#endif
	Character = (int)*In; In++;
#ifdef DEBUG_LOW
debug_S("I"); debug_I(Character,10);
#endif
process:;
	if( !escdetect ) {
	    if( Character==escape ) {
		escdetect = 1;
		continue;
	    }

	    /*----- Process Character for Dictionary Update -----*/
	    if( Out>=OutEnd )
		return -80;
#ifdef DEBUG_LOW
debug_S("O"); debug_I(Character,10);
#endif
	    *Out = (unsigned char)Character; Out++;

	    /*----- Dictionary -----*/
	    if( AccuString==EMPTY_STRING ) {
		AccuString = Character;
		AccuStringLen = 1;
		continue;
	    }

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
	     continue;
	}
	else {
	    escdetect=0;
#ifdef DEBUG_LOW
debug_S("COM"); debug_I(Character,10);
#endif
	    switch( Character ) {
		case V42_ECM   :
#ifdef DEBUG_LOW
debug_S("ECM\n");
#endif
		    dec->compressed = 1;
		    goto no_input;
		    break;
		case V42_EID   :
#ifdef DEBUG_LOW
debug_S("EID:");
#endif
		    Character = escape;
		    CYCLEESC;
		    /*----- process character -----*/
		    goto process;
		    break;
		case V42_RESET :
#ifdef DEBUG_LOW
debug_S("RESET\n");
#endif
		    V42DecodeReset( dec );
		    c1		   = dec->C1;
		    AccuString	   = dec->AccuString;
		    AccuStringLen  = dec->AccuStringLen;
		    LastNewCode    = dec->LastNewCode;
		    exception	   = dec->exception;
		    escape	   = dec->escape;
		    escdetect	   = dec->escdetect;
		    wrap	   = dec->wrap;
		    continue;
		    break;
		default :
#ifdef FDEBUG
debug_S("DecTransp: illegal command:"); debug_I(Character,10); debug_S("\n");
#endif
		    return -81;
		    break;
	    }
	}
    } /* while */

no_input:;
    dec->escape 	= escape;
    dec->escdetect	= escdetect;
    dec->In		= In;
    dec->Out		= Out;

    /*----- for encode part -----*/
    dec->C1		= c1;
    dec->wrap		= wrap;
    dec->LastNewCode	= LastNewCode;
    dec->AccuString	= AccuString;
    dec->AccuStringLen	= AccuStringLen;
    dec->exception	= exception;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int V42DecodeCompressed( V42dec *dec )
{
    int C2;
    int AccuString;
    int CrntShiftState;
    unsigned long CrntShiftDWord;
    int CrntPrefix;
    int CrntCode;
    int C3;
    unsigned char *In;
    unsigned char *InEnd;
    unsigned char *Out;
    unsigned char *OutEnd;
    unsigned char *Stack;
    unsigned char *StackPtr;
    unsigned long key;
    unsigned long *HTable;
    int escape;
    int strlength;
    int AccuStringLen;
    int n7;

    C2		   = dec->C2;
    C3		   = dec->C3;
    AccuString	   = dec->AccuString;
    AccuStringLen  = dec->AccuStringLen;
    CrntShiftState = dec->CrntShiftState;
    CrntShiftDWord = dec->CrntShiftDWord;
    In		   = dec->In;
    InEnd	   = dec->InEnd;
    Out 	   = dec->Out;
    OutEnd	   = dec->OutEnd;
    Stack	   = dec->Stack;
    StackPtr	   = dec->StackPtr;
    HTable	   = dec->HTable;
    escape	   = dec->escape;
    n7		   = dec->N7;

#ifdef DEBUG_LOW
debug_S("\nV42DecodeCompressed:"); debug_I(InEnd-In,10); debug_S("\n");
#endif

/*----- main loop -----*/
WHILE:;
#ifdef XDEBUG
    DecPeekInput( CrntCode );
    if( CrntCode!=V42_FLUSH && Out>=OutEnd )
	goto no_input;
#endif
    DecInput( CrntCode );
#ifdef DEBUG_LOW
debug_S("\nI"); debug_code(CrntCode);
#endif
    if( CrntCode>=FIRST_FREE ) {
	if( CrntCode>C3 ) {
#ifdef DEBUG_LOW
debug_S("Encoder using too large codes !\n");
#endif
	    return -5;
	}
	/*----- exception handler, in encoder -----*/
	CrntPrefix = CrntCode;
	/*----- decode string -----*/
	while( CrntPrefix>=FIRST_FREE ) {
	    key = HTable[CrntPrefix];
	    *StackPtr = (unsigned char)CHARACTER(key);
	    StackPtr++;
	    CrntPrefix = (unsigned int)(PARENT(key));
	    if( CrntPrefix==NO_CODE ) return -33;
#ifdef DEBUG_LOW
	    if( StackPtr-Stack > n7 ) return -34;
#endif
	}
	*StackPtr = (unsigned char)CrntPrefix; StackPtr++;
	strlength = StackPtr-Stack;
#ifdef DEBUG_LOW
debug_S("strlen:");debug_I(strlength,10);
	if( strlength > n7 ) return -36;
#endif
	/*----- output buffer overflow -----*/
	/*----- if( (Out+(StackPtr-Stack)) > OutEnd ) { -----*/
	if( (Out+strlength) > OutEnd ) {
#ifdef DEBUG_LOW
debug_S( "OutBuf overflow:"); debug_I(StackPtr-Stack,10); debug_I(OutEnd-Out,10);
debug_S("\n");
while( StackPtr>Stack ) { --StackPtr; debug_code( *StackPtr + V42_N6 ); }
debug_S("\n");
#endif
	    return -2;
	}
	/*----- flush stack -----*/
#ifdef DEBUG_LOW
debug_S( "O2" );
#endif
	while( StackPtr>Stack ) {
	    --StackPtr;
#ifdef DEBUG_LOW
debug_code( *StackPtr + V42_N6 );
#endif
	    CHECKESC(*StackPtr);
	    *Out = *StackPtr; Out++;
	}
	/*----- generate new code -----*/
	/*----- update dictionary -----*/
	if( UpdateDictionary( dec, AccuString, AccuStringLen, CrntPrefix ) )
	    return -7;
	AccuString = CrntCode;
	AccuStringLen = strlength;
    }
    else if( CrntCode>=V42_N6 ) {
#ifdef DEBUG_LOW
debug_S( "O1" );
debug_code( CrntCode );
#endif
	CrntCode-=V42_N6;
	CHECKESC(CrntCode);
	if( Out>=OutEnd ) return -2;
	*Out = (unsigned char)CrntCode; Out++;
	/*----- generate new code -----*/
	if( AccuString!=NO_CODE )
	    if( UpdateDictionary( dec, AccuString, AccuStringLen, CrntCode ) )
		return -8;
	AccuString    = CrntCode;
	AccuStringLen  = 1;
    }
    else if (CrntCode == V42_FLUSH ) {
#ifdef DEBUG_LOW
debug_S("FLUSH:");
debug_code(AccuString<FIRST_FREE ? AccuString+V42_N6 : AccuString );
#endif
	/* nach flush bytealigned !!! */
	DecInputAlign;
#ifdef XDEBUG
	goto no_input;
#endif
    }
    else if( CrntCode == V42_STEPUP ) {
	C2++;
#ifdef DEBUG_LOW
debug_S("C2:"); debug_I(C2,10);
#endif
	C3 = C3*2 + 1;
    }
    else if( CrntCode == V42_ETM ) {
#ifdef DEBUG_LOW
debug_S("!!! Enter Transp mode !!!\n");
#endif
	DecInputAlign;
	dec->compressed = 0;
	dec->exception = 1;
	goto no_input;
    }
goto WHILE;

no_input:;
    dec->C2		= C2;
    dec->C3		= C3;
    dec->AccuString	  = AccuString;
    dec->AccuStringLen	   = AccuStringLen;
    dec->CrntShiftState = CrntShiftState;
    dec->CrntShiftDWord = CrntShiftDWord;
    dec->StackPtr	= StackPtr;
    dec->escape 	= escape;
    dec->In		= In;
    dec->Out		= Out;

    return 0;
}
/*---------------------------------------------------------------------------*\
    Reset Dictionary
\*---------------------------------------------------------------------------*/
static void V42DecodeReset( V42dec *dec )
{
    int i;
    unsigned int *HPrev;
    unsigned int *HNext;

    HPrev = dec->HPrev;
    HNext = dec->HNext;

    dec->C1	       = FIRST_FREE;
    dec->C2	       = 8 + 1;        /* Number of bits per code */
    dec->C3	       = 0x01ff;       /* Mask Max. code of C2 */
    dec->AccuString    = EMPTY_STRING; /* Signal for first code */
    dec->AccuStringLen = 0;
    dec->LastNewCode   = NO_CODE;
    dec->exception     = 0;
    dec->escape        = 0;		 /* escape character */
    dec->escdetect     = 0;

    /*----- reset of HTable -----*/
    /*----- memset( dec->HTable, 0xff, (unsigned int)(HT_CODES*sizeof(unsigned long)) ); -----*/
    memset( dec->HChildCount, 0x00, (unsigned int)(HT_CODES*sizeof(unsigned int)) );
    dec->wrap = 0;
    for( i=HT_SLOTS_OFFSET ; i<HT_SLOTS_OFFSET+HT_SLOTS ; i++ ) {
	HNext[i] = HPrev[i] = i;
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V42DecInit( V42dec *dec, int osize, int P1, int P2 )
{
    unsigned int allocsize=0;

    dec->compressed	= 1;		/* force compressed */
    dec->CrntShiftState = 0;		/* No information in CrntShiftDWord */
    dec->CrntShiftDWord = 0;
    osize = osize;

    dec->N2 = P1;		/* Total number of codewords */
    dec->N7 = P2;		/* Maximum string length */

#ifdef DEBUG
debug_S( "DecInit" );
debug_S( "P1:" ); debug_I( P1, 10 );
debug_S( "P2:" ); debug_I( P2, 10 );
#endif
    if( !dec->HTable ) {
	allocsize =   HT_CODES * sizeof( long )  /* HTable */
		    + HT_CODES * sizeof( int )	 /* HChildCount */
#if HT_SLOTS_OFFSET==0
		    + HT_CODES * sizeof( int )	 /* HPrev */
		    + HT_CODES * sizeof( int )	 /* HNext */
#else
		    + (HT_CODES+HT_SLOTS) * sizeof( int )   /* HPrev */
		    + (HT_CODES+HT_SLOTS) * sizeof( int )   /* HNext */
#endif
		    + 256;			 /* Stack sp„ter vieleicht P2 */
#ifdef FDEBUG
debug_S( "DEC_ALLOC:" );
debug_I( allocsize, 16 );
debug_S( "\n" );
#endif
	dec->HTable = (unsigned long*)CA_MALLOC( allocsize );
	if( !dec->HTable )
	    return -1;
    }
    dec->HChildCount = (unsigned int *)(dec->HTable	 + HT_CODES);
    dec->HPrev	     = (unsigned int *)(dec->HChildCount + HT_CODES);
#if HT_SLOTS_OFFSET==0
    dec->HNext	     = (unsigned int *)(dec->HPrev	 + HT_CODES);
    dec->Stack	     = (unsigned char*)(dec->HNext	 + HT_CODES);
#else
    dec->HNext	     = (unsigned int *)(dec->HPrev	 + HT_CODES+HT_SLOTS);
    dec->Stack	     = (unsigned char*)(dec->HNext	 + HT_CODES+HT_SLOTS);
#endif

    /*----- No pixels on the pixel stack -----*/
    dec->StackPtr    = dec->Stack;

    V42DecodeReset( dec );

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V42DecRelease( V42dec *dec )
{
    if( dec->HTable ) {
	CA_FREE( (char*)dec->HTable );
	dec->HTable=NULL;
    }

    return 0;
}

