/*=====================================================================*\
\*=====================================================================*/
#ifdef	FDEBUG

/*--- #include "stdio.h" ---*/
#if 0
// #include <stdlib.h>
//#include <string.h>
#endif
#include "fdebug.h"

/*=====================================================================*\
\*=====================================================================*/
void RD_ASSERT(const char *bedingung, const char *file, const int line)
{
	char s[100];
	sprintf(s, "ASSERTION '%s' in File %s, Line %d nicht erfuellt!\n",
			bedingung, file, line);
	CA_PUTS( s );
}
/*=====================================================================*\
\*=====================================================================*/
void	debug_C 	( unsigned char c )
{
	char s[2];
	s[0] = c; s[1] = '\0';
	CA_PUTS( s );
}
/*=====================================================================*\
\*=====================================================================*/
void	debug_S( char *s )
{
	CA_PUTS( s );
}
/*=====================================================================*\
\*=====================================================================*/
void	debug_I( int i, int base )
{
	char s[20];
	sprintf( s, base == 16 ? "%x " : "%d ", i );
	CA_PUTS( s );
}
/*=====================================================================*\
\*=====================================================================*/
void	debug_KS	( int bKanal, char *s )
{
	unsigned long msec = CA_MSEC();
#if defined(  RD_B1 )
{
  char t[200];
	sprintf( t, "B%d %4d : %s", bKanal, msec, s );
	CA_PUTS( t );
}
#else
#if defined( ARM_CC )
	DebugPrintf( "B%d %4d.%03d : %s", bKanal, msec / 1000, msec % 1000,  s );
#else
	CA_PRINTF( "B%d %4d.%03d : %s", bKanal, msec / 1000, msec % 1000,  s );
#endif
#endif
}
#endif

/*=====================================================================*\
	Versionen :
	03.08.98  1  : 1. Version mit Versionsstring
\*=====================================================================*/
static	char	AKOVER[] __attribute__((unused)) = "UTIVersion 1" 
" " __DATE__
#ifdef FDEBUG
" DEBUG Version"
#endif
;
