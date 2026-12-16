/*=====================================================================*\
	DEBUG Funktionen
\*=====================================================================*/
#ifndef DEBUG_H
#define DEBUG_H


unsigned long CA_MSEC( void );

#ifdef	FDEBUG
/*--------------------------------------------------------------------*/
void	CA_PUTS		( char *ttt );
void	CA_PRINTF	( char *fmt, ... );
void	debug_C 	( unsigned char c );
void	debug_S 	( char *s );
void	debug_KS	( int k, char *s );
void	debug_I 	( int i, int base );
void	OutDebugRx	( unsigned char *aux, int len );
void	OutDebugTx	( unsigned char *aux, int len );
void	RD_ASSERT	( const char *bedingung, const char *file, const int line );

#ifdef  RD_OFFLINE
    void    debug_Taste(char *);
    void    debug_Screentext(int x,int y,char *z);    
    void    debug_YIQ(int I,int Q,int Color);
#else
#ifdef ARM_CC
    #define debug_Taste(x);  
    void __swi(0x00) Monitor(unsigned int param);
#else
    #define debug_Taste(x);   
#endif
    #define debug_YIQ(x,y,z)
    #define debug_Screentext(x,y,z)    
#endif
#ifndef RD_B1
#define TRACE1(x) debug_S( x ) 
#define TRACE2(x,y)		{char _s_[100]; sprintf(_s_, x, y );		debug_S( _s_ ); }
#define TRACE3(x,y,z)	{char _s_[100]; sprintf(_s_, x, y, z );		debug_S( _s_ ); }
#define TRACE4(x,y,z,j) {char _s_[100]; sprintf(_s_, x, y, z, j );	debug_S( _s_ ); }
#else
 #define TRACE1(x)
 #define TRACE2(x,y)
 #define TRACE3(x,y,z)
 #define TRACE4(x,y,z,j)
#endif
#define assert(bed)	if (!(bed)) RD_ASSERT(#bed, __FILE__, __LINE__)

#else
/*--------------------------------------------------------------------*/
#ifdef CA_PRINTF
#undef CA_PRINTF
#endif
#define CA_PRINTF 1 ? ( void ) 0 : ( void )
#define CA_PUTS()
 #define debug_C(c)
 #define debug_S(s)
 #define debug_KS(k,s)
 #define debug_I(a,b)
 #define OutDebugRx(a)
 #define OutDebugTx(a)
 #define TRACE1(x)
 #define TRACE2(x,y)
 #define TRACE3(x,y,z)
 #define TRACE4(x,y,z,j)
 #define debug_Taste(x) 
 #define debug_Screentext(x,y,z);    
 #define assert(bed)
#endif

#endif
