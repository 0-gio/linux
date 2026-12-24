/*=====================================================================*\
	Modul : hdlc.c

	txHDLC( unsigned char *Buff, int  length )

	Buff  : 	     | CONTROL | CMD | INFO |
	TX/RX :| FLAG | ADDR | CONTROL | CMD | INFO | CRC1 | CRC2 | FLAG

	Bitstuffing : nach 5 x 1 wird eine 0 eingebaut oder weggenommen

\*=====================================================================*/
#include <stdio.h>
#include <string.h>
#include "faxcapi.h"
#include "hdlc.h"
#include "modkerne.h"

unsigned short CRCtable[256] =
{ 0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7, 
  0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef, 
  0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6, 
  0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de, 
  0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485, 
  0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d, 
  0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4, 
  0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc, 
  0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823, 
  0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b, 
  0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12, 
  0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a, 
  0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41, 
  0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49, 
  0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70, 
  0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78, 
  0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f, 
  0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067, 
  0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e, 
  0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256, 
  0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d, 
  0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405, 
  0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c, 
  0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634, 
  0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab, 
  0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3, 
  0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a, 
  0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92, 
  0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9, 
  0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1, 
  0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8, 
  0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0, 
};
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define CRC0	0x0000
#define CRC1	0x8000

/*=====================================================================*\
\*=====================================================================*/
void	 CRCinit       ( unsigned int *crc )
{
	*crc = 0xffff;
}
/*=====================================================================*\
\*=====================================================================*/
void	CRCupdate	( int val, unsigned int *iCRC )
{

	*iCRC  = (  CRCtable[ ( *iCRC >> 8 ) ^ val ] ^ ( *iCRC << 8 )) & 0x0ffff;
}
/*=====================================================================*\
\*=====================================================================*/
int	 CRCcompare    ( int crc, unsigned char *buff )
{
	int	fcs1, fcs2;

/*---------------------------------------------------------------------*/
	fcs1 =	( ~crc ) & 0x0ffff;
	fcs2 = (((int) buff[0] ) << 8 ) | buff[1];
	return( fcs1 != fcs2 );
}
/*=====================================================================*\
\*=====================================================================*/
int	 CRCcompareREV    ( int crc, unsigned char *buff )
{
	int	fcs1, fcs2;

/*---------------------------------------------------------------------*/
	fcs1 =	( ~crc ) & 0x0ffff;
	fcs2 = (((int) REVBYTE[ buff[0] ] ) << 8 ) | REVBYTE[ buff[1] ];
#ifdef FDEBUGyyy
	{ char s[100]; sprintf( s, "0x%04x - 0x%04x", fcs1, fcs2 ); debug_S( s );
	}
#endif
	return( fcs1 != fcs2 );
}

/*=====================================================================*\
\*=====================================================================*/
int	 CRCvalid	( unsigned char *buff, int len )
{
	int iCRC = 0xffff;
	int	txCRC, i;

/*---------------------------------------------------------------------*/
	for( i = 0; i <  len; i++ )
		iCRC  = (  CRCtable[ ( iCRC >> 8 ) ^ (buff[i] & 0x0ff ) ] ^ ( iCRC << 8 )) & 0x0ffff;

	iCRC  =	( ~iCRC ) & 0x0ffff;
	txCRC = (((int) buff[len] ) << 8 ) | buff[len + 1];
	return( iCRC == txCRC );
}
/*=====================================================================*\
	x^-16 + x^-12 + x^-5 + 1
	c entweder 0x8000 wenn Bit gesetzt oder 0
\*=====================================================================*/
static	void	 CalcCRC       ( unsigned int *iCRC, int c )
{
	unsigned int l;

	l	= (( *iCRC ^ c ) & CRC1 ) ? 0xffff : 0;
	*iCRC <<=  1;

/*----- Bit 0 = B15 ^ C -----------------------------------------------*/
	if( l ) *iCRC |= 1;
	l ^= *iCRC;

/*----- Bit 5 = B5 ^ B0 -----------------------------------------------*/
	if( l & 0x0020 ) *iCRC |= 0x0020;
	else		 *iCRC &= 0xffdf;

/*----- Bit 12 = B12 ^ B0 ---------------------------------------------*/
	if( l & 0x1000 ) *iCRC |= 0x1000;
	else		 *iCRC &= 0xefff;
}
/*=====================================================================*\

	Pr„ambel
	Bei 300 Baud 1 Sekunde ñ 15% lang Blockbegrenzer
		-> 300 Bits senden -> 37.5   mal FLAG
	  -15%	-> 255 Bits senden -> 31.875

\*=====================================================================*/
void	 txHDLCinit    ( int bKanal )
{
	memset( &T30pars[bKanal]->ms.t3, 0, sizeof( TX300 ) );
	T30pars[bKanal]->ms.t3.outMask = 0x80;
	TXBusy( bKanal ) = 1;
}
/*=====================================================================*\
\*=====================================================================*/
static	int	 xbuild1  ( TX300 *hx, int bKanal, int crc )
{
	int	bit;

/*---------------------------------------------------------------------*/
	bit = hx->outBYTE & hx->outMask;
	itx300( hx, bKanal, bit );

	if( bit )
	{ if( crc ) CalcCRC( &hx->iCRC,  CRC1 );

/*------- BitStuffing -------------------------------------------------*/
	  if( ++hx->COUNT1 == 5 )
	  { hx->COUNT1 = 0;
	    itx300( hx, bKanal, 0 );
	  }
	} else
	{ if( crc ) CalcCRC( &hx->iCRC,  CRC0 );
	  hx->COUNT1 = 0;
	}

/*---------------------------------------------------------------------*/
	hx->outMask >>= 1;
	if( !hx->outMask )
	{ hx->outMask = 0x80;
	  return( 0 );
	}
	return( 1 );
}
/*=====================================================================*\
	1 Bit raus
\*=====================================================================*/
static	int	 xbuild0  ( TX300 *hx, int bKanal )
{
	itx300( hx, bKanal, hx->outBYTE & hx->outMask );
	hx->outMask >>= 1;
	if( !hx->outMask )
	{ hx->outMask = 0x80;
	  return( 0 );
	}
	return( 1 );
}
/*=====================================================================*\
\*=====================================================================*/
int	tx300Hdlc ( int bKanal )
{
	TX300 hx;

	hx = T30pars[bKanal]->ms.t3;
	while( txAnalFill( bKanal ) < nMSIZE )
	{
	  switch( hx.phase )
	  { case 0 :
/*------------- 1 sek +- 15% FLAGS bei START --------------------------*/
		TXBusy( bKanal ) = 1;
		if( txDataFILL( bKanal ) < 3 ) return(1);
		hx.lastcmd = ( txDataDEQ1( bKanal ) == CONTROL1 );
		hx.len	   = txDataDEQ1( bKanal );
		hx.outBYTE = FLAG;
		hx.outMask = 0x80;
		hx.phase   = 1;
        hx.times   = 1;
        if( !hx.init ) hx.times = T30pars[bKanal]->useV34 ? 5 : 35; /* 33 */
		                                /* V.34 (mb)             */
		                                /* Panasonic UF-880 kommt bei multipages  */
		                                /* mit 2 flags aus dem Tritt              */
        hx.init    = 1;
		break;
/*--------- FLAGS ohne Bitstuffing ------------------------------------*/
	    case 1 :
		TXBusy( bKanal ) = 1;
		if( !xbuild0( &hx, bKanal ) )
		{ hx.times--;
		  if( !hx.times )
		  { hx.outBYTE = ADDRESS;
		    hx.phase   = 2;
		    hx.COUNT1  = 0;
		    hx.iCRC    = 0xffff;
		  }
		}
		break;
/*--------- ADDRESS mit Bitstuffing -----------------------------------*/
	    case 2 :
		TXBusy( bKanal ) = 1;
		if( !xbuild1( &hx, bKanal, 1 ) )
		{ hx.phase   = 3;
		  hx.outBYTE = (unsigned char)( hx.lastcmd ? CONTROL1 : CONTROL0 );
		}
		break;

/*--------- CONTROL ---------------------------------------------------*/
	    case 3 :
		TXBusy( bKanal ) = 1;
		if( !xbuild1( &hx, bKanal, 1 ) )
		{ hx.phase   = 4;
		  hx.outBYTE = (unsigned char) txDataDEQ1( bKanal );
		  hx.len--;
		}
		break;
/*--------- DATEN -----------------------------------------------------*/
	    case 4 :
		TXBusy( bKanal ) = 1;
		if( !xbuild1( &hx, bKanal, 1 ) )
		{ if( hx.len )
		  { hx.outBYTE = (unsigned char) txDataDEQ1( bKanal );
		    hx.len--;
		  } else
		  { hx.phase   = 5;
		    hx.len     = 1;
		    hx.outBYTE = (unsigned char) (( ~hx.iCRC ) >> 8 );
		  }
		}
		break;
/*--------- CRC -------------------------------------------------------*/
	    case 5 :	  /* CRC raus */
		TXBusy( bKanal ) = 1;
		if( !xbuild1( &hx, bKanal, 0 ) )
		{ if( hx.len-- )
		  { hx.outBYTE = (unsigned char) (( ~hx.iCRC ) & 0x0ff );
		  } else
		  { hx.outBYTE = FLAG;
#ifdef FAXGSM
		    hx.times   = 4; /*4*/
#else
		    hx.times   = 2;
#endif
		    hx.phase   = hx.lastcmd ? 6 : 0;
		  }
		}
		break;
/*--------- Schlussflags ohne Bitstuff --------------------------------*/
	    case 6 :	  /* Flag raus */
		if( !xbuild0( &hx, bKanal ) )
		{ hx.times--;
		  if( !hx.times )
		  { TXBusy( bKanal ) =	0;
		    hx.phase = -1;
		  }
		} else TXBusy( bKanal ) = 1;
		break;
/*---------------------------------------------------------------------*/
	    default:
		T30pars[bKanal]->ms.t3 = hx;
		return(1);
	  }
	}
	T30pars[bKanal]->ms.t3 = hx;
	return(0);
}
