#ifndef RXDEBUG_H
#define RXDEBUG_H

#ifndef _SOLO
/*--------------------------------------------------------- eingebaut !!!!! --*/
/*----- TRACE1..3 in fdebug.h !!!!!  -----*/
  #define merror(x) {debug_S("\n merror: ");debug_S((x));debug_S("\n");}
  #define   openGraph()      {}
  #define   closeGraph()      {}
  #define   clear(x)	  {}
  #define   dispIQ(x,y,z) {}
  #define   lineiq(x,y,z) {}
  #define   write_text(x,y,z) {}
  #define   print_text(x,y)	{}
  #define   init_text()      {}
  #define   write_textleft(x,y,z) {}
  #define   debug_eqzk(x,y,z) {}
  #define   TRACE_BOX2(x,z) {}
  #define   TRACE_BOX3(x,y,z) {}
  #define   TRACE_COL2(x,y)  {}
#endif

#ifdef _SOLO
/*------------------------------------------------------------ SOLO !!!!! --*/
  #include <stdio.h>
  #define merror(x) {printf("\n\nmerror ocurred: %s\n",(x)); exit(1);}
  #include "grafiq.h"

  extern FILE *fpIN;
  extern long  fpINcount;
  extern FILE *fpBIT;
  extern FILE *fpBYTE;
  extern FILE *fpDEBUG;
  extern int dummi2[2];
  extern float dummi3;

  #ifdef _DEBUG
/*------------------------------------------------------------ DEBUG !!!!! --*/
    #ifdef _DEBUG_GRAF
      #define TRACE1(x)       {fprintf(fpDEBUG,(x));  sprintf(debugtxt,(x)); print_text(debugtxt,0);}
      #define TRACE2(x,y)     {fprintf(fpDEBUG,(x),(y));  sprintf(debugtxt,(x),(y)); print_text(debugtxt,0);}
      #define TRACE3(x,y,z)   {fprintf(fpDEBUG,(x),(y),(z));  sprintf(debugtxt,(x),(y),(z)); print_text(debugtxt,0);}
      #define TRACE4(x,y,z,k) {fprintf(fpDEBUG,(x),(y),(z),(k));  sprintf(debugtxt,(x),(y),(z),(k)); print_text(debugtxt,0);}

      #define TRACE_COL2(x,y)  { sprintf(debugtxt,(x),(y)); print_text(debugtxt,2);\
			     fprintf(fpBYTE,(x),(y)); }
    #else
      #define TRACE1(x)       { printf((x));}
      #define TRACE2(x,y)     { printf((x),(y)); }
      #define TRACE3(x,y,z)   { printf((x),(y),(z));}
      #define TRACE4(x,y,z,k) { printf((x),(y),(z),(k));}

      #define TRACE_COL2(x,y)  {}
    #endif
/*------------------------------------------------------------ DEBUG !!!!! --*/
  #else
/*--------------------------------------------------------- NO DEBUG !!!!! --*/
    #define TRACE1(x)	  {}
    #define TRACE2(x,y)   {}
    #define TRACE3(x,y,z) {}
    #define TRACE4(x,y,z,k) {}
    #define TRACE_COL2(x,y)  {}
/*--------------------------------------------------------- NO DEBUG !!!!! --*/
  #endif
/*------------------------------------------------------------ SOLO !!!!! --*/
#endif
#endif
