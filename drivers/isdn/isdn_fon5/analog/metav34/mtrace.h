/*---------------------------------------------------------------------------*\
                   Zentrale von Yuris debug ausgaben
\*---------------------------------------------------------------------------*/
#ifndef MTRACE_H
#define MTRACE_H
#include "fdebug.h"
#include <stdio.h>
 

#ifdef  FDEBUG
 #ifndef MTRACE_ACTIVE
 #define MTRACE_ACTIVE
 #endif
#else
 #ifdef MTRACE_ACTIVE
 #undef MTRACE_ACTIVE
 #endif
#endif

/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: mtrace.h                               */
/* Protocol: all                                */
/* Author: Andrew Dubovsky                      */
/* Comment: data trace debug service interface  */
/*                                              */
/************************************************/

/*
 * Debug macros
 *
 * mtbegin(MASK)
 *   mtstr(STR)
 *   mtbyte(BYTE)
 *   mtword(WORD)
 *   mtdword(DWORD)
 *   mtmem(MEM, LEN)
 * mtend
 */



#define mtStr(mk,st)        mtbegin(mk) mtstr(st) mtend
#define mtStrNum(mk,st,a)   mtbegin(mk) mtstr(st) mtdword(a)  mtend
#define mtStrNumD(mk,st,a)  mtbegin(mk) mtstr(st) mtdwordD(a) mtend
#define mtStrNumH(mk,st,a)  mtbegin(mk) mtstr(st) mtdwordH(a) mtend

#ifdef MTRACE_ACTIVE
/*#define _MTRACE_OLDSTYLE*/

#include    "mtrid.h"

#if 0
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
                Alte Sachen von Yuri.. lauft nicht auf strong arm
                daher erst mal ersetzt !!!!
\*---------------------------------------------------------------------------*/
/*enable all logging if mask undefined*/
#ifndef MTRACE_MASK
#define mtMask      0xffffffff
#else
#define mtMask      MTRACE_MASK
#endif

typedef unsigned long   mtdword;


#define mtbeginex(mask, channel)  {         \
          if ((mtMask) & (mtdword)(mask)) { \
            mtdword mtParams[] = {          \
              (mtdword) (channel),          \
              (mtdword) (mask),
#define mtend           mtend_sym           \
            };                              \
            mtDbgOut(mtParams);             \
          }                                 \
        }

#define mtbegin(mask)       mtbeginex(mask,TxtChanNum)



#define mtstr(val)      mtstr_sym,   (mtdword)(char*) (val),
#define mtmem(val, len) mtmem_sym,   (mtdword)(char*) (val), (mtdword) len,
#define mtbyte(val)     mtbyte_sym,  (mtdword)(val),
#define mtbyteH(val)    mtbyteH_sym, (mtdword)(val),
#define mtbyteD(val)    mtbyteD_sym, (mtdword)(val),
#define mtword(val)     mtword_sym,  (mtdword)(val),
#define mtwordH(val)    mtwordH_sym, (mtdword)(val),
#define mtwordD(val)    mtwordD_sym, (mtdword)(val),
#define mtdword(val)    mtdword_sym, (mtdword)(val),
#define mtdwordH(val)   mtdwordH_sym,(mtdword)(val),
#define mtdwordD(val)   mtdwordD_sym,(mtdword)(val),

/*Data types*/
#define     mttime_sym      (mtdword) 0x5454DDDD    /*TT*/
#define     mtbyte_sym      (mtdword) 0x4242AAAA    /*BB*/
#define     mtword_sym      (mtdword) 0x5757AAAA    /*WW*/
#define     mtdword_sym     (mtdword) 0x4444AAAA    /*DD*/
#define     mtstr_sym       (mtdword) 0x4343BBBB    /*CC*/
#define     mtmem_sym       (mtdword) 0x4D4DBBCC    /*MM*/
#define     mtend_sym       (mtdword) 0x4545CCCC    /*EE*/
#define     mthome_sym      (mtdword) 0x4848EEEE    /*HH*/

#define     mtbyteH_sym     (mtdword) 0x4248AAAA    /*BH*/
#define     mtbyteD_sym     (mtdword) 0x4230AAAA    /*B0*/
#define     mtwordH_sym     (mtdword) 0x5748AAAA    /*WH*/
#define     mtwordD_sym     (mtdword) 0x5730AAAA    /*W0*/
#define     mtdwordH_sym    (mtdword) 0x4448AAAA    /*DH*/
#define     mtdwordD_sym    (mtdword) 0x4430AAAA    /*D0*/

/*
 * Function mtDbgOut
 *
 * Store data in trace buffer
 *
 * Data format:
 *   MASK,
 *   VALUE_1_TYPE, VALUE_1,
 *   ............, .......,
 *   VALUE_N_TYPE, VALUE_N
 *   END_FLAG
 *
 */

#ifdef __cplusplus
extern "C" void mtDbgOut(mtdword *Params);
#else
extern     void mtDbgOut(mtdword *Params);
#endif
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
      schneller Hack mit CAprintf !!!!! wg armcc
\*---------------------------------------------------------------------------*/
#else


extern char YuriDebugBuf[1024],*pYuriDebugBuf;

#define mtbegin(mask)  { pYuriDebugBuf = YuriDebugBuf;
#define mtbeginex(mask,channel)  { pYuriDebugBuf = YuriDebugBuf;

#define mtstr(val)          pYuriDebugBuf+=sprintf(pYuriDebugBuf," %s",val);
#define mtmem(val, len)
#define mtbyte(val)         pYuriDebugBuf+=sprintf(pYuriDebugBuf," 0x%02x",(char)val);
#define mtbyteH(val)        pYuriDebugBuf+=sprintf(pYuriDebugBuf," %02x",(char)val);
#define mtbyteD(val)        pYuriDebugBuf+=sprintf(pYuriDebugBuf," %d",(char)val);
#define mtword(val)         pYuriDebugBuf+=sprintf(pYuriDebugBuf," 0x%d",(short)val);
#define mtwordH(val)        pYuriDebugBuf+=sprintf(pYuriDebugBuf," 0x%x",(short)val);
#define mtwordD(val)        pYuriDebugBuf+=sprintf(pYuriDebugBuf," %d",(short)val);
#define mtdword(val)        pYuriDebugBuf+=sprintf(pYuriDebugBuf," 0x%x",val);
#define mtdwordH(val)       pYuriDebugBuf+=sprintf(pYuriDebugBuf," 0x%x",val);
#define mtdwordD(val)       pYuriDebugBuf+=sprintf(pYuriDebugBuf," %d",val);
#define mtend               pYuriDebugBuf+=sprintf(pYuriDebugBuf,"\n"); debug_S(YuriDebugBuf);}

/*
extern char YuriDebugBuf[1024],*pYuriDebugBuf;
#define mtbegin(mask)  {
#define mtbeginex(mask, channel) { 
#define mtstr(val)          CA_PRINTF(" %s",val);
#define mtmem(val, len)
#define mtbyte(val)         CA_PRINTF(" 0x%02x",(char)val);
#define mtbyteH(val)        CA_PRINTF(" %02x",(char)val);
#define mtbyteD(val)        CA_PRINTF(" %d",(char)val);
#define mtword(val)         CA_PRINTF(" 0x%d",(short)val);
#define mtwordH(val)        CA_PRINTF(" 0x%x",(short)val);
#define mtwordD(val)        CA_PRINTF(" %d",(short)val);
#define mtdword(val)        CA_PRINTF(" 0x%x",val);
#define mtdwordH(val)       CA_PRINTF(" 0x%x",val);
#define mtdwordD(val)       CA_PRINTF(" %d",val);
#define mtend               CA_PRINTF("\n"); }
*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
            endenendnenendnendnendnenddnendnene
\*---------------------------------------------------------------------------*/
#endif





#else   /*MTRACE_ACTIVE*/

#define mtbegin(mask)  {
#define mtbeginex(mask, channel) {
#define mtstr(val)
#define mtmem(val, len)
#define mtbyte(val)
#define mtbyteH(val)
#define mtbyteD(val)
#define mtword(val)
#define mtwordH(val)
#define mtwordD(val)
#define mtdword(val)
#define mtdwordH(val)
#define mtdwordD(val)
#define mtend          }



#endif  /*MTRACE_ACTIVE*/
#endif /*__MTRACE__*/

