/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997-1999 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: tracer.h                               */
/* Protocol: v8,v21,v22bis,v32,v32bis,v34,v90   */
/* Author: Vladimir Mints                       */
/* Comment: debug trace support                 */
/*                                              */
/************************************************/

#ifndef __TRACER__
#define __TRACER__

#include "vxx_targ.h"

                 /**** SCREEN TRACE SERVICE ***/
 
#ifdef ShowOnScreen  /*enable debugging graphical output*/
  /*ScrChanNum name must be defined to get number of trace channel*/
  /*ScrChan name must be defined to get access to screen tracer data 
   (#define ScrChan . . . ScrTrcDat) */
  #if (ShowOnScreen==1) /*use osc_server to plot points*/
    /*osc_server interface*/
    extern void __fastcall OscClientConnect1();
    extern void __fastcall OscClientConnect2();
    extern void __fastcall OscClientDisconnect1();
    extern void __fastcall OscClientDisconnect2();
    extern void __fastcall OscClientPlotPoint1(unsigned char Color, int x, int y);
    extern void __fastcall OscClientPlotPoint2(unsigned char Color, int x, int y);
    extern void __fastcall OscClientScanPoint1(unsigned char Color, int y);
    extern void __fastcall OscClientScanPoint2(unsigned char Color, int y);
    extern void __fastcall OscClientClrScr1();
    extern void __fastcall OscClientClrScr2();
    /*data types used by screen tracing*/
    typedef struct {
      unsigned char Color;
    } ScrTraceDescr;
    /*data to be added to channel descriptor*/
    #define ScrTraceData ScrTraceDescr ScrTrcDat;
    /*points plot service*/
    #define DbgInit \
       ScrChan.Color= 0; \
       if (ScrChanNum&1) OscClientConnect2(); \
       else              OscClientConnect1();
    #define DbgStop \
       if (ScrChanNum&1) OscClientDisconnect2(); \
       else              OscClientDisconnect1();
    #define DbgOut(X,Y) \
       if (ScrChanNum&1) OscClientPlotPoint2(ScrChan.Color,X,Y); \
       else              OscClientPlotPoint1(ScrChan.Color,X,Y);
    #define DbgScan(X) \
       if (ScrChanNum&1) OscClientScanPoint2(ScrChan.Color,X); \
       else              OscClientScanPoint1(ScrChan.Color,X);
    #define DbgClrScr \
       if (ScrChanNum&1) OscClientClrScr2(); \
       else              OscClientClrScr1(); 
    #define DbgNewColor  ScrChan.Color= (unsigned char)((ScrChan.Color+1)&3);

  #elif (ShowOnScreen==2) /*use dmd_plot to plot points*/
  
    void SetScreen();
    void ResetScreen();
    void PlotPoint(int x, int y, unsigned char Color);
    void PlotPoint2(int x, int y, unsigned char Color);
    void ClrScr();
    void ClrScr2();
  
    /*data types used by screen tracing*/
    typedef struct {
      unsigned char Color;
    } ScrTraceDescr;
    
    /*data to be added to channel descriptor*/
    #define ScrTraceData ScrTraceDescr ScrTrcDat;
    /*points plot service*/
    #define DbgInit                \
       ScrChan.Color= 0;           \
       SetScreen();                \
       if (ScrChanNum&1) ClrScr2();\
       else              ClrScr();
       
    #define DbgStop      ResetScreen();
    
    #define DbgOut(X,Y)                                 \
       if (ScrChanNum&1) PlotPoint2(X,Y,ScrChan.Color); \
       else              PlotPoint(X,Y,ScrChan.Color);

    #define DbgScan(X)
       
    #define DbgClrScr               \
       if (ScrChanNum&1) ClrScr2(); \
       else              ClrScr(); 
       
    #define DbgNewColor  ScrChan.Color= (unsigned char)((ScrChan.Color+1)&3);
 
  #else /* MTF_ACTIVE is defined - output to file through MTFLASH*/
    /*mtflash interface*/
    extern void mtOut(unsigned Type, void *Data, unsigned Size);
    /*data types used by screen tracing*/
#ifndef _NoPack_
    #pragma pack(push,1)
#endif
    typedef struct {
      unsigned char Code;
      short X, Y;
    } DbgComm, *DbgCommPtr;
    typedef struct {
      unsigned char Color;
      int DbgInd;
      int Enabled;
      DbgCommPtr DbgPtr;
      DbgComm DbgOutBuf[200];
    } ScrTraceDescr;
#ifndef _NoPack_
    #pragma pack(pop)
#endif
    /*data to be added to channel descriptor*/
    #define ScrTraceData ScrTraceDescr ScrTrcDat;
    /*points plot service*/
    #define DbgInit  ScrChan.DbgInd= ScrChan.Enabled= 0; ScrChan.DbgPtr= ScrChan.DbgOutBuf; ScrChan.Color= 0;
    #define DbgSend(code,x,y) \
      if (ScrChan.Enabled) { \
        ScrChan.DbgPtr->Code= code;  \
        ScrChan.DbgPtr->X= (short)x; \
        ScrChan.DbgPtr->Y= (short)y; \
        ScrChan.DbgPtr++; \
        if (++ScrChan.DbgInd >= 200) { \
          mtOut((ScrChanNum<<4)+3,ScrChan.DbgOutBuf,1000); \
          ScrChan.DbgInd= 0; ScrChan.DbgPtr= ScrChan.DbgOutBuf;\
        }/*if*/ \
      }/*if*/
    #define DbgOut(x,y) DbgSend(ScrChan.Color,x,y)
    #define DbgScan(X)
    #define DbgClrScr   DbgSend(0xff,0,0)
    #define DbgStop
    #define DbgNewColor  ScrChan.Color= (unsigned char)((ScrChan.Color+1)&3);
  #endif
#else
  /*no screen debugging*/
  #define ScrTraceData   /*no screen trace data*/
  #define DbgInit        /*no init*/
  #define DbgOut(X,Y)    /*no out*/
  #define DbgScan(X)
  #define DbgClrScr      /*no clear screen*/
  #define DbgStop        /*no stop*/
  #define DbgNewColor    /*no color change*/
#endif

          /*** TEXT TRACE SERVICE ***/

#if (LevelOfTrace>0)
  /*TxtChanNum name must be defined to get text trace channel number*/

  #define mtbeg(p)  mtbeginex(p,TxtChanNum)
  /*small trace set*/
  #define Mes2(Txt) mtbeg(2) mtstr(Txt) mtend
  #define Mes2Num1D(Txt,Num) mtbeg(2) mtstr(Txt) mtdwordD(Num) mtend
  #define Mes2Num1H(Txt,Num) mtbeg(2) mtstr(Txt) mtdwordH(Num) mtend
  #define Mes2Num2D(Txt,Num1,Num2) mtbeg(2) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtend
  #define Mes2Num2H(Txt,Num1,Num2) mtbeg(2) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtend
  #define Mes2Num3D(Txt,Num1,Num2,Num3) mtbeg(2) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtend
  #define Mes2Num3H(Txt,Num1,Num2,Num3) mtbeg(2) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtend
  #define Mes2Num4D(Txt,Num1,Num2,Num3,Num4) mtbeg(2) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtdwordD(Num4) mtend
  #define Mes2Num4H(Txt,Num1,Num2,Num3,Num4) mtbeg(2) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtdwordH(Num4) mtend
  #define Mes2Num6D(Txt,Num1,Num2,Num3,Num4,Num5,Num6) mtbeg(2) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtdwordD(Num4) mtdwordD(Num5) mtdwordD(Num6) mtend
  #define Mes2Num6H(Txt,Num1,Num2,Num3,Num4,Num5,Num6) mtbeg(2) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtdwordH(Num4) mtdwordH(Num5) mtdwordH(Num6) mtend
  #if (LevelOfTrace>1)
    /*big trace set*/
    #define Mes1(Txt) mtbeg(1) mtstr(Txt) mtend
    #define Mes1Num1D(Txt,Num) mtbeg(1) mtstr(Txt) mtdwordD(Num) mtend
    #define Mes1Num1H(Txt,Num) mtbeg(1) mtstr(Txt) mtdwordH(Num) mtend
    #define Mes1Num2D(Txt,Num1,Num2) mtbeg(1) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtend
    #define Mes1Num2H(Txt,Num1,Num2) mtbeg(1) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtend
    #define Mes1Num3D(Txt,Num1,Num2,Num3) mtbeg(1) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtend
    #define Mes1Num3H(Txt,Num1,Num2,Num3) mtbeg(1) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtend
    #define Mes1Num4D(Txt,Num1,Num2,Num3,Num4) mtbeg(1) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtdwordD(Num4) mtend
    #define Mes1Num4H(Txt,Num1,Num2,Num3,Num4) mtbeg(1) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtdwordH(Num4) mtend
    #define Mes1Num6D(Txt,Num1,Num2,Num3,Num4,Num5,Num6) mtbeg(1) mtstr(Txt) mtdwordD(Num1) mtdwordD(Num2) mtdwordD(Num3) mtdwordD(Num4) mtdwordD(Num5) mtdwordD(Num6) mtend
    #define Mes1Num6H(Txt,Num1,Num2,Num3,Num4,Num5,Num6) mtbeg(1) mtstr(Txt) mtdwordH(Num1) mtdwordH(Num2) mtdwordH(Num3) mtdwordH(Num4) mtdwordH(Num5) mtdwordH(Num6) mtend
  #else
    /*no big trace set*/
    #define Mes1(Txt)
    #define Mes1Num1D(Txt,Num)
    #define Mes1Num1H(Txt,Num)
    #define Mes1Num2D(Txt,Num1,Num2)
    #define Mes1Num2H(Txt,Num1,Num2)
    #define Mes1Num3D(Txt,Num1,Num2,Num3)
    #define Mes1Num3H(Txt,Num1,Num2,Num3)
    #define Mes1Num4D(Txt,Num1,Num2,Num3,Num4)
    #define Mes1Num4H(Txt,Num1,Num2,Num3,Num4)
    #define Mes1Num6D(Txt,Num1,Num2,Num3,Num4,Num5,Num6)
    #define Mes1Num6H(Txt,Num1,Num2,Num3,Num4,Num5,Num6)
  #endif
#else
  /*no text trace*/
  #define Mes1(Txt)
  #define Mes1Num1D(Txt,Num)
  #define Mes1Num1H(Txt,Num)
  #define Mes1Num2D(Txt,Num1,Num2)
  #define Mes1Num2H(Txt,Num1,Num2)
  #define Mes1Num3D(Txt,Num1,Num2,Num3)
  #define Mes1Num3H(Txt,Num1,Num2,Num3)
  #define Mes1Num4D(Txt,Num1,Num2,Num3,Num4)
  #define Mes1Num4H(Txt,Num1,Num2,Num3,Num4)
  #define Mes1Num6D(Txt,Num1,Num2,Num3,Num4,Num5,Num6)
  #define Mes1Num6H(Txt,Num1,Num2,Num3,Num4,Num5,Num6)

  #define Mes2(Txt)
  #define Mes2Num1D(Txt,Num)
  #define Mes2Num1H(Txt,Num)
  #define Mes2Num2D(Txt,Num1,Num2)
  #define Mes2Num2H(Txt,Num1,Num2)
  #define Mes2Num3D(Txt,Num1,Num2,Num3)
  #define Mes2Num3H(Txt,Num1,Num2,Num3)
  #define Mes2Num4D(Txt,Num1,Num2,Num3,Num4)
  #define Mes2Num4H(Txt,Num1,Num2,Num3,Num4)
  #define Mes2Num6D(Txt,Num1,Num2,Num3,Num4,Num5,Num6)
  #define Mes2Num6H(Txt,Num1,Num2,Num3,Num4,Num5,Num6)
#endif  

#endif
