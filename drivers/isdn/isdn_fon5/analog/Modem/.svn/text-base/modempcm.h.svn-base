#ifndef MODEMPCM_H
#define MODEMPCM_H

#if 0
static int	revByte ( int val ) ;

/*=====================================================================*\
\*=====================================================================*/
static int     revByte( int val )
{
	int	i;
	char	ret;

	ret = 0;
	for( i = 0; i < 8; i++ )
	{ ret <<= 1;
	  if( val & 0x01 ) ret |= 0x01;
	  val >>= 1;
	}
	return( ( int )  ret );
}
#endif
/*=====================================================================*\
	A-LAW PCM Coder
	fr ISDN BitOrder drehen und mit 0xaa XORen
\*=====================================================================*/
int    PCMgen ( int iVal )
{
	int sign, seg, off;

/*---------------------------------------------------------------------*/
#ifdef FDEBUG
/*----- static const stoer[8] = {-2,5,-3,-2,7,-8,2,1}; -----*/
/*----- static int count = 0; -----*/
/*----- if(tttSignal) { -----*/
    /*----- iVal = iVal + tttSignal * stoer[count]; -----*/
    /*----- if(iVal>4095)  iVal = 4095; -----*/
    /*----- if(iVal<-4094) iVal = -4094; -----*/
    /*----- count++; -----*/
    /*----- if (count>7) count = 0; -----*/
    /*----- } -----*/
#endif

/*---------------------------------------------------------------------*/
	if( iVal < 0 )
	{ sign = 0x80;
	  iVal = -iVal;
	} else sign = 0;

/*---------------------------------------------------------------------*/
	       if( iVal >= 2048 )
	{ seg = 7; off = ( iVal >> 7 ) & 0x0f;
	} else if( iVal >= 1024 )
	{ seg = 6; off = ( iVal >> 6 ) & 0x0f;
	} else if( iVal >=  512 )
	{ seg = 5; off = ( iVal >> 5 ) & 0x0f;
	} else if( iVal >=  256 )
	{ seg = 4; off = ( iVal >> 4 ) & 0x0f;
	} else if( iVal >=  128 )
	{ seg = 3; off = ( iVal >> 3 ) & 0x0f;
	} else if( iVal >=   64 )
	{ seg = 2; off = ( iVal >> 2 ) & 0x0f;
	} else if( iVal >=  32 )
	{ seg = 1; off = ( iVal >> 1 ) & 0x0f;
	} else
	{ seg = 0; off = ( iVal >> 1 ) & 0x0f;
	}
	iVal = REVBYTE[ (sign | ( seg << 4 ) | off ) ];
	return( ( unsigned char ) ( iVal ^ 0x0aa ));
}

#endif
