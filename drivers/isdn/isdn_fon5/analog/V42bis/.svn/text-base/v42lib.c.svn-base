/*---------------------------------------------------------------------------*\

 * $Id$

 * $Log$

\*---------------------------------------------------------------------------*/
#ifdef ARM_CC
#include "memory.h"
#include "stdio.h"
#else
#include "stdlib.h"
#include "string.h"
#endif

#include "globals.h"
#include "v42.h"
#include "v42bis.h"
#include "fdebug.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define COMPRESS_BOTH	0
#define COMPRESS_RX	1
#define COMPRESS_TX	2

static int	IsOpen[MAX_CHANNELS] = {0};
static int  CompError[MAX_CHANNELS] = {0};


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MAXULONG (0xffffffffUL)
#define CHECKOVERFLOW(val1,add,val2) {\
    if( val1 > MAXULONG-add ) {     \
	val1 = val2 = 0l;	    \
    }				    \
}

#define ENC_MAXBUFLEN (4096)

typedef struct s_v42_coder
{
    V42enc	    V42_Enc;
    int 	    oMaxLen;
    V42dec	    V42_Dec;
    int 	    iMaxLen;
    int 	    direction;
    int 	    numCodeWords;
    int 	    maxStringLength;
    int 	    inUse;

    char	    *EncBuf;
    int 	    EncLen;
    unsigned long   txbytes;
    unsigned long   txbytescomp;
    unsigned long   rxbytes;
    unsigned long   rxbytesdecomp;
#ifdef DEBUG_LTEST
    unsigned char   txnr;
    unsigned char   rxnr;
#endif
} V42_CODER;

static	V42_CODER  v42coder[ MAX_CHANNELS ] = { 0 };

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int		V42bis_SetParams( unsigned int       ChanId,
int	    *Direction,
int	      *ParameterP1,
int	      *ParameterP2 )
{
#ifdef	FDEBUG
    CA_PRINTF ("\n[%x]V42bis_SetParams: %d %d %d ",
    ChanId, *Direction, *ParameterP1, *ParameterP2);
#   endif

    if( *ParameterP1 < 512 )	*ParameterP1=512;
    if( ChanId!=((unsigned int )(-1)) ) {
	v42coder[ ChanId ].numCodeWords    = *ParameterP1;
	v42coder[ ChanId ].maxStringLength = *ParameterP2;
	v42coder[ ChanId ].direction	   = *Direction;
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int 	V42bis_Open   ( unsigned int	    ChanId,
int	    *Direction,
int	    *ParameterP1,
int	    *ParameterP2,
int	    Mode )
{
#ifdef	FDEBUG
    switch (Mode) {
    case 0:
	CA_PRINTF ("\n[%x]V42bis_Open - Initial Outgoing: %d %d %d ",
		    ChanId,
		    v42coder[ ChanId ].direction,
		    v42coder[ ChanId ].numCodeWords,
		    v42coder[ ChanId ].maxStringLength);
	break;
    case 1:
	CA_PRINTF ("\n[%x]V42bis_Open - Initial Incoming: %d %d %d ",
	    ChanId, *Direction, *ParameterP1, *ParameterP2);
	break;
    case 2:
	CA_PRINTF ("\n[%x]V42bis_Open - Negotiated Params: %d %d %d ",
	    ChanId, *Direction, *ParameterP1, *ParameterP2);
	break;
    }
#   endif

    switch (Mode) {
    case 0:
	break;
    case 1:
	if (*Direction < 0) return 1;
	if (*Direction > 2) return 1;
	switch( v42coder[ ChanId ].direction ) {
	case COMPRESS_BOTH :
	    if( *Direction!=COMPRESS_BOTH ) {
		v42coder[ ChanId ].direction = *Direction;
	    }
	    break;
	case COMPRESS_RX   :
	    if( *Direction==COMPRESS_TX ) return 1;
	    *Direction=COMPRESS_RX;
	    break;
	case COMPRESS_TX   :
	    if( *Direction==COMPRESS_RX ) return 1;
	    *Direction=COMPRESS_TX;
	    break;
	}

	if( *ParameterP1 < 512 ) return 1;
/*----- debug um Aushandlung zu mit P1=512 zu testen -----*/
/*----- if( Mode==1 ) *ParameterP1 = 512; -----*/
	if( *ParameterP1 > v42coder[ ChanId ].numCodeWords )
	    *ParameterP1 = v42coder[ ChanId ].numCodeWords;
	else
	    v42coder[ ChanId ].numCodeWords = *ParameterP1;

	if( *ParameterP2 < 6 ) return 1;
	if( *ParameterP2 > v42coder[ ChanId ].maxStringLength )
	    *ParameterP2 = v42coder[ ChanId ].maxStringLength;
	else
	    v42coder[ ChanId ].maxStringLength = *ParameterP2;
	break;
    case 2:
	if (*Direction < 0) return 1;
	if (*Direction > 2) return 1;
	switch( v42coder[ ChanId ].direction ) {
	case COMPRESS_BOTH :
	    if( *Direction!=COMPRESS_BOTH ) {
		v42coder[ ChanId ].direction = *Direction;
	    }
	    break;
	case COMPRESS_RX   :
	    if( *Direction!=COMPRESS_RX ) return 1;
	    break;
	case COMPRESS_TX   :
	    if( *Direction!=COMPRESS_TX ) return 1;
	    break;
	}

	if( *ParameterP1 > v42coder[ ChanId ].numCodeWords ) return 1;
	if( *ParameterP2 < 6 ) return 1;
	if( *ParameterP2 > v42coder[ ChanId ].maxStringLength ) return 1;

	v42coder[ ChanId ].numCodeWords = *ParameterP1;
	v42coder[ ChanId ].maxStringLength = *ParameterP2;

#	if 0
	V42EncRelease(&(v42coder[ ChanId ].V42_Enc));
	if( v42coder[ ChanId ].EncBuf ) {
	    par_free( v42coder[ ChanId ].EncBuf );
	    v42coder[ ChanId ].EncBuf = 0;
	}
	V42DecRelease(&(v42coder[ ChanId ].V42_Dec));
#	endif

	break;
    }

#ifdef	FDEBUG
    CA_PRINTF ("\n[%x]V42bis_Open (Checked): %d %d %d ",
		ChanId,
		v42coder[ ChanId ].direction,
		v42coder[ ChanId ].numCodeWords,
		v42coder[ ChanId ].maxStringLength);
    /*----- ????????? -----*/
    /*----- if (Mode == 2) return 0; -----*/
#   endif


    /*----- Kompressor -----*/
    v42coder[ ChanId ].iMaxLen = ENC_MAXBUFLEN;
    v42coder[ ChanId ].oMaxLen = ENC_MAXBUFLEN;
    if( v42coder[ ChanId ].direction==COMPRESS_BOTH ||
	v42coder[ ChanId ].direction==COMPRESS_TX )
    {
	if( V42EncInit( &(v42coder[ ChanId ].V42_Enc),
			v42coder[ ChanId ].oMaxLen,
			v42coder[ ChanId ].numCodeWords,
			v42coder[ ChanId ].maxStringLength
	   ))
	{
	    return 1;
	}
	if( Mode!=2 ) {
	    /*----- alloc of EncBuf -----*/
	    v42coder[ ChanId ].EncLen = 0;
	    v42coder[ ChanId ].EncBuf = CA_MALLOC( ENC_MAXBUFLEN );
	    if( !v42coder[ ChanId ].EncBuf )
	    {
		V42bis_Close( ChanId );
		return 1;
	    }
	}
    }

    /*----- DeKompressor -----*/
    if( v42coder[ ChanId ].direction==COMPRESS_BOTH ||
	v42coder[ ChanId ].direction==COMPRESS_RX )
    {
	if( V42DecInit( &(v42coder[ ChanId ].V42_Dec),
			v42coder[ ChanId ].iMaxLen,
			v42coder[ ChanId ].numCodeWords,
			v42coder[ ChanId ].maxStringLength
	    ))
	{
	    V42bis_Close( ChanId );
	    return 1;
	}
    }

    /*----- Reset Statistik -----*/
    v42coder[ ChanId ].txbytes	   = 0l;
    v42coder[ ChanId ].txbytescomp = 0l;
    v42coder[ ChanId ].rxbytes	   = 0l;
    v42coder[ ChanId ].rxbytesdecomp = 0l;
#ifdef DEBUG_LTEST
    v42coder[ ChanId ].txnr=1;
    v42coder[ ChanId ].rxnr=1;
#endif
    v42coder[ ChanId ].inUse = 1;
    IsOpen[ChanId] = 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
	Schlie·en der V.42bis Schnittstelle, Freigabe der Ressourcen
\*---------------------------------------------------------------------------*/
void	V42bis_Close	( unsigned int ChanId )
{
    V42_CODER	*coder;
    V42enc	    *enc;
    V42dec	    *dec;

#ifdef	FDEBUG
    CA_PRINTF ("\n[%x]V42bis_Close ", ChanId);
#   endif
    IsOpen[ChanId] = 0;

    coder = &(v42coder[ ChanId ]);
    enc   = &(coder->V42_Enc);
    V42EncRelease( enc );
    if( v42coder[ ChanId ].EncBuf ) {
	CA_FREE( v42coder[ ChanId ].EncBuf );
	v42coder[ ChanId ].EncBuf = 0;
    }
    dec   = &(coder->V42_Dec);
    V42DecRelease( dec );
    memset( coder, 0, sizeof( V42_CODER ));
    v42coder[ ChanId ].inUse = 0;
}
/*---------------------------------------------------------------------------*\
	Komprimieren eines Speicherbereiches
	Parameter: Src, SrcLÑnge, Dest, DestLÑnge
	return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
	wenn Src==NULL : flush der Åbrigen bits nach Dest,
			 falls Dest zu klein war :
				return -1 (nur beim Flush!!!!)
\*---------------------------------------------------------------------------*/
int	V42bis_Compress ( unsigned int  ChanId,
					  unsigned char *pSrc,
					  unsigned int    SrcLen,
					  unsigned char *pDest,
					  unsigned int    DestMaxLen )
{
    V42_CODER	*coder;
    V42enc	    *enc;
    int     reset_flag;
    int     len;
    int     rv=0;

    CompError[ChanId] = 0;
    coder = &(v42coder[ChanId]);
    enc   = &(coder->V42_Enc);

#ifdef DEBUG_LOW
    CA_PRINTF ("\n[%x]V42bis_Compress SrcLen=%d ", ChanId, SrcLen);
#endif

    CHECKOVERFLOW(coder->txbytes,SrcLen,coder->txbytescomp);
    coder->txbytes+=SrcLen;
    if( v42coder[ ChanId ].direction==COMPRESS_RX )
    {
	/*----- wenn nicht outgoing nur kopieren -----*/
	len = SrcLen;
	if( len > DestMaxLen ) len = DestMaxLen;
	if( len && pSrc )
	    memcpy( pDest, pSrc, len );
	return len;
    }

    /*----- flush -----*/
    if( pSrc == NULL ) {
	/*----- wirklich kompremieren -----*/
	reset_flag = len = 0;
	if( coder->EncLen )
	{
#ifdef DEBUG
	    CA_PRINTF ("[");
#endif
	    len = V42Encode( enc, (unsigned char *)coder->EncBuf, coder->EncLen, pDest, DestMaxLen );
#ifdef DEBUG
	    CA_PRINTF ("]");
#endif
#ifdef FDEBUG
	    if( len<=0 ) {
		CA_PRINTF ("!!! Encode->%d ", len);
	    }
#endif
#ifdef DEBUG_LOW
	    CA_PRINTF ("Encode->%d ", len);
#endif
	    if( len <= 0 )
	    {
		reset_flag = 1;
		V42EncInit( enc,
		coder->oMaxLen,
		coder->numCodeWords,
		coder->maxStringLength
		    );
		/*----- signal error -----*/
		rv=-1;
	    }
	    else {
		CHECKOVERFLOW(coder->txbytescomp,len,coder->txbytes);
		coder->txbytescomp+=len;
		rv = len;
	    }
	}
	coder->EncLen = 0;
    }
    /*----- more calls -----*/
    else {
	/*----- copy into local buffer -----*/
	if( SrcLen > ENC_MAXBUFLEN - coder->EncLen )
	{
	    CompError[ChanId] = -1;  /* FÅr Flush spÑter */
	}
	else
	{
	    memcpy( coder->EncBuf+coder->EncLen, pSrc, SrcLen );
	    coder->EncLen+=SrcLen;
	}
#ifdef DEBUG_LOW
	CA_PRINTF ("akku %d ", coder->EncLen);
#endif
	rv=0;
    }
#ifdef DEBUG_LOW
    CA_PRINTF (" %d ", rv);
    CA_PRINTF ("tx %lx ", coder->txbytes);
    CA_PRINTF ("txc %lx ", coder->txbytescomp);
#endif

    return rv;
}
/*---------------------------------------------------------------------------*\
	Dekomprimieren eines fortlaufenden Speicherbereiches
	wird mehrmals pro Srcbuffer aufgerufen, in SrcOffset steht, ab
	welchem BYTE weiter komprimiert wird. Der Parameter SrcOffset
	ist reiner Durchgangsparameter, d.h. die Funktion Decompress
	erhÑlt beim erneueten Aufruf den (geÑnderten) SrcOffset wieder
	neu. Wenn SrcOffset==SrcLen, wird danach der nÑchste SrcBuffer
	mit neuem Offset 0 Åbergeben.

	Parameter: Src, SrcLÑnge, SrcOffset
		   Dest, DestMaxLÑnge
	return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
\*---------------------------------------------------------------------------*/
int	V42bis_Decompress     ( unsigned int	    ChanId,
unsigned char *Src,
unsigned    SrcLen,
unsigned char *Dest,
unsigned    DestMaxLen )
{
    V42_CODER	*coder;
    V42dec	    *dec;
    int     len = 0;
    int     rv = 0;

    /*----- assert (*SrcOffset < SrcLen); -----*/

#ifdef DEBUG_LOW
    CA_PRINTF ("\n[%x]V42bis_Decompress SrcLen=%d ", ChanId, SrcLen);
#endif
    coder = &(v42coder[ChanId]);
    dec   = &(coder->V42_Dec);

    CHECKOVERFLOW(coder->rxbytes,len,coder->rxbytesdecomp);
    coder->rxbytes+=SrcLen;

    if( v42coder[ ChanId ].direction==COMPRESS_TX )
    {
	/*----- wenn nicht incoming nur kopieren -----*/
	len = SrcLen;
	if( len > DestMaxLen ) len = DestMaxLen;
	if( len && Src )
	    memcpy( Dest, Src, len );
	return len;
    }

    len = 0;
    if( SrcLen && Src )
    {
#ifdef DEBUG
	CA_PRINTF ("{");
#endif
	len = V42Decode( dec, Src, SrcLen, Dest, DestMaxLen );
#ifdef DEBUG
	CA_PRINTF ("}");
#endif
#ifdef FDEBUG
	if( len<=0 ) {
	    CA_PRINTF ("!!!Decode-> %d ", len);
	}
#endif
/*----- #ifdef DEBUG_LOW -----*/
#ifdef FDEBUG
	CA_PRINTF ("Decode-> %d ", len);
	debug_S("Decode->");
	debug_I(len,10);
#endif
	if( len < 0 )
	{
	    V42DecInit(
	    dec,
	    coder->iMaxLen,
	    coder->numCodeWords,
	    coder->maxStringLength
		);
	    rv=-1;
	}
	else {
	    CHECKOVERFLOW(coder->rxbytesdecomp,len,coder->rxbytes);
	    coder->rxbytesdecomp+=len;
	    rv=len;
	}
    }
#ifdef DEBUG_LOW
    CA_PRINTF (" %d ", rv);
    CA_PRINTF ("rx %lx ", coder->rxbytes);
    CA_PRINTF ("rxc %lx ", coder->rxbytesdecomp);
#endif
    return rv;
}
/*=====================================================================*\
\*=====================================================================*/
void V42bis_GetStatistics(
unsigned int	    bKanal,
unsigned	    *Mode,  /* 0: compression not activ, 1: V.42bis */
unsigned	    *P1,
unsigned	    *P2,
unsigned long	*TxTotal,
unsigned long	*TxCompressed,
unsigned long	*RxTotal,
unsigned long	*RxUncompressed
)
{
    *Mode		= v42coder[ bKanal ].inUse;
    *P1 	= v42coder[ bKanal ].numCodeWords;
    *P2 	= v42coder[ bKanal ].maxStringLength;
    *TxTotal	= v42coder[ bKanal ].txbytes;
    *TxCompressed	= v42coder[ bKanal ].txbytescomp;
    *RxTotal	= v42coder[ bKanal ].rxbytes;
    *RxUncompressed = v42coder[ bKanal ].rxbytesdecomp;
}
/*=====================================================================*\
	Versionen :
	1  : 1. Version mit Versionsstring
	2  : Zi -> Z7
\*=====================================================================*/
static	char AKOVER[]= "[V42bis= 2 : "
__DATE__
#ifdef FDEBUG
" DEBUG"
#endif
" ]";
