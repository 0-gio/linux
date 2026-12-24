#ifdef GRAFIQ_H
#define GRAFIQ_H
#ifdef _FloatRechnung
#define _SkaleIQ 1024.0
#else
#define _SkaleIQ 1.0
#endif

/*############################################# Grafik!!!! ##################*/
#ifdef _DEBUG_GRAF
extern int	       EqzKoeffFlag;


extern void    openGraph       ( void );
extern void    closeGraph      ( void );
extern void    clear	       ( int );
extern void    dispIQ	       ( double I, double Q, int color );
extern void    lineiq	       ( double I, double Q, int color );
extern void    write_text      (short x,short y,char *z);
extern void    print_text      (char *x,int colormode) ;
extern void    init_text       (void);
extern void    write_textleft  (short x,short y,char *z);
extern void    ProcTaste(char *txt) ;
#ifdef _FloatRechnung
extern void    debug_eqzk(float *x,float *y,int len);
#else
extern void    debug_eqzk(long *x,long *y,int len);
#endif

extern int GraphLine;
extern int EqzKoeffFlag;
extern char	       debugtxt[100];

#define TRACE_BOX2(x,z)   { sprintf(debugtxt,(x)); write_text((z),1,debugtxt);}
#define TRACE_BOX3(x,y,z) { sprintf(debugtxt,(x),(y)); write_text((z),1,debugtxt);}

/*########################################### no Grafik!!!! ##################*/
#else
#define   openGraph()	   {}
#define   closeGraph()	    {}
#define   clear(x)	{}
#define   dispIQ(x,y,z) {}
#define   lineiq(x,y,z) {}
#define   write_text(x,y,z) {}
#define   print_text(x,y)     {}
#define   init_text()	   {}
#define   write_textleft(x,y,z) {}
#define   debug_eqzk(x,y,z) {}
#define   ProcTaste(x) {}
#define   TRACE_BOX2(x,z) {}
#define   TRACE_BOX3(x,y,z) {}
#endif

#endif

