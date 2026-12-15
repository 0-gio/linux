/*---------------------------------------------------------------------------*\
*									      *
*   MODUL								      *
*									      *
*   Created	:   01.01.1994	by  -gs-				      *
*   Last Change :   01.01.1994	by  ... 				      *
*									      *
\*---------------------------------------------------------------------------*/
#ifndef V42_H
#define V42_H
#if defined ( RD_FRITZ )
#ifndef RD_LINUX
#pragma warning( disable: 4711)
#endif
#endif

void	*CA_MALLOC	( unsigned a);
void	*CA_FREE	( void *a);


/*---------------------------------------------------------------------------*\
    COMMON
\*---------------------------------------------------------------------------*/

/* Impossible code, to signal first. */
#define FIRST_CODE	    HT_CODES
#define NO_CODE 	    -1
#define EMPTY_STRING	    -1
#define FIRST_FREE	    V42_N5

/*---------------------------------------------------------------------------*\
    V42bis definitions
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
    control codewords used in compressed mode
\*---------------------------------------------------------------------------*/
#define V42_ETM     0	/* enter transparent mode */
#define V42_FLUSH   1	/* flush data		  */
#define V42_STEPUP  2	/* step up codeword size  */
/*---------------------------------------------------------------------------*\
    command codes used in transparent mode
\*---------------------------------------------------------------------------*/
#define V42_ECM     0	/* enter compression mode   */
#define V42_EID     1	/* escape character in data */
#define V42_RESET   2	/* force reinitialize	    */
/*---------------------------------------------------------------------------*\
    common
\*---------------------------------------------------------------------------*/
#define V42_N1		     11 	     /* max. codeword size */
#define V42_N3		     8		     /* character size (bits) */
#define V42_N4		     256	     /* alphabet size = 2^N3 */
#define V42_N5		     (V42_N4+V42_N6) /* index of first entry */
#define V42_N6		     3		     /* number of control codewords */
#define V42_ESCCYCLE	     51 	     /* cycle offset for escape character */

/*---------------------------------------------------------------------------*\
    ENCODER
\*---------------------------------------------------------------------------*/
typedef struct V42Enc
{
    /*----- v42bis parameter -----*/
    int      compressed;	    /* 1 if in compressed mode */
				    /* 0 if in transparent mode */
    int      C1;		    /* next free code */
    int      C2;		    /* The number of bits required to represent C1 */
    int      C3;		    /* max. possible code+1 */
    int      N2;		    /* Total number of codewords */
    int      N7;		    /* Maximum string length */
    int      escape;		    /* escape character */

    /*----- current string and character -----*/
    int      AccuString;	    /* accumulated string */
    int      AccuStringLen;	    /* ... and it's length */

    /*----- current state bit shift -----*/
    int      CrntShiftState;	    /* Number of bits in CrntShiftDWord */
    unsigned long CrntShiftDWord;   /* For bytes decomposition into codes */

    /*----- In- and Output Buffer -----*/
    unsigned char    *iBuf;
    unsigned char    *oBuf;
    unsigned int     *tmpBuf;
    unsigned int      tmpBufLen;

    unsigned char    *In;
    unsigned char    *InEnd;
    unsigned char    *Out;
    unsigned char    *OutEnd;
    unsigned int     *TmpOut;
    unsigned int     *TmpOutEnd;

    /*----- Dictionary -----*/
    int      exception; 	    /* Exception process next character */
    int      LastNewCode;
    unsigned long    *HTable;
    unsigned int     *HChildCount;
    unsigned int     *HPrev;
    unsigned int     *HNext;
    int      wrap;

    /*----- statistik -----*/
    int      testbytes; /*----- for TESTCYCLE -----*/
    int      framematches;
    int      framerehashes;
    int      matches;
    int      rehashes;
    int      transp2comp;
    int      comp2transp;
    int      resets;
} V42enc;

/*----- encode.c ------------------------------------------------------*/
int	V42EncInit( V42enc *enc, int osize, int P1, int P2 );
int	V42EncRelease( V42enc *enc );
int	V42Encode( V42enc *enc, unsigned char *iBuf, int iLen, unsigned char *oBuf, int oLen );

/*---------------------------------------------------------------------------*\
    DECODER
\*---------------------------------------------------------------------------*/
typedef struct V42Dec
{
    /*----- v42bis parameter -----*/
    int      compressed;	    /* 1 if in compressed mode */
				    /* 0 if in transparent mode */
    int      C1;		    /* next free code */
    int      C2;		    /* The number of bits required to represent C1 */
    int      C3;		    /* max. possible code+1 */
    int      N2;		    /* Total number of codewords */
    int      N7;		    /* Maximum string length */
    int      escape;		    /* escape character */
    int      escdetect;

    /*----- current string and character -----*/
    int      AccuString;	    /* accumulated string */
    int      AccuStringLen;	    /* ... and it's length */

    /*----- current state bit shift -----*/
    int      CrntShiftState;	    /* Number of bits in CrntShiftDWord */
    unsigned long CrntShiftDWord;   /* For bytes decomposition into codes */

    /*----- In- and Output Buffer -----*/
    unsigned char    *iBuf;
    unsigned char    *oBuf;
    unsigned char    *In;
    unsigned char    *InEnd;
    unsigned char    *Out;
    unsigned char    *OutEnd;

    /*----- Dictionary -----*/
    int      LastNewCode;
    int      exception; 	    /* Exception process next character */
    unsigned long    *HTable;
    unsigned int     *HChildCount;
    unsigned int     *HPrev;
    unsigned int     *HNext;
    int      wrap;

    /*----- stack for string expansion -----*/
    unsigned char    *StackPtr;     /* For character stack (see below) */
    unsigned char    *Stack;
} V42dec;

/*----- decode.c ------------------------------------------------------*/
int	V42DecInit( V42dec *dec, int osize, int P1, int P2 );
int	V42DecRelease( V42dec *dec );
int	V42Decode( V42dec *dec, unsigned char *iBuf, int iLen, unsigned char *oBuf, int oLen );

#endif
