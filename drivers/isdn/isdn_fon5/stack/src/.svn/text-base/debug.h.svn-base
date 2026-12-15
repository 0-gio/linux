/*---------------------------------------------------------------------------*\

 * $Id: debug.h 1.20 2006/05/30 10:12:36Z strevisany Exp $

 * $Log: debug.h $
 * Revision 1.20  2006/05/30 10:12:36Z  strevisany
 * - Sourceabgleich
 * Revision 1.19  2006/04/19 06:33:22Z  strevisany
 * Revision 1.18  2006/02/16 18:00:20Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.17  2005/10/20 12:18:02Z  strevisany
 * Revision 1.16  2005/07/28 08:09:18Z  strevisany
 * Revision 1.15  2005/05/20 08:39:30Z  strevisany
 * Revision 1.14  2005/05/18 13:31:27Z  strevisany
 * Revision 1.13  2005/02/23 10:11:01Z  strevisany
 * Revision 1.12  2005/02/23 07:21:01Z  strevisany
 * Revision 1.11  2005/02/08 15:06:08Z  MPlein
 * -KL: D2l debugs
 * Revision 1.10  2004/05/25 11:04:01Z  ugillieron
 * Revision 1.9  2003/08/06 09:02:59Z  strevisany
 * Revision 1.8  2003/07/31 13:12:22Z  Mplein
 * .MP: Nicht B1 sonder _transputer
 * Revision 1.7  2003/07/16 09:20:41Z  mpommerenke
 * Revision 1.6  2003/07/14 14:46:08Z  mpommerenke
 * Revision 1.5  1999/03/01 15:51:49Z  HJOrtmann
 * - HJO: Anpassung ARM_CC
 * Revision 1.4  1998/01/16 15:25:38  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)

\*---------------------------------------------------------------------------*/
#ifndef DEBUG_H_
#define DEBUG_H_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(DSL_2AB) || defined(ALADIN3) || defined(ALADIN4) || defined(BT_ACCESS)
#include "..\include\debug.h"
#else /*--- #if defined(DSL_2AB) || defined(ALADIN3) || defined(BT_ACCESS) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define DEBUG_ID_INIT                  0
#define DEBUG_ID_CAPI                  1
#define DEBUG_ID_CAPI_B                2
#define DEBUG_ID_CAPI_D                3
#define DEBUG_ID_B3                    4
#define DEBUG_ID_B2                    5
#define DEBUG_ID_B1                    6
#define DEBUG_ID_D3                    7
#define DEBUG_ID_D2                    8
#define DEBUG_ID_D1                    9
#define DEBUG_LC_TEI                   10
#define DEBUG_ID_MANU                  11
#define DEBUG_ID_ATM                   12
#define DEBUG_ID_D2L                   13
#define DEBUG_ID_BLK                   14
#define DEBUG_ID_AB                    15
#define MAX_DEBUG_ID                   16
#define MAX_DEBUG_SUBID                32

/*-------------------------------------------------------------------------------------*\
    #define DEBUG_ID_MANU               10
\*-------------------------------------------------------------------------------------*/
#define DEBUG_SUBID_MANU_MAIN           0
#define DEBUG_SUBID_MANU_1              1
#define DEBUG_SUBID_MANU_2              2
#define DEBUG_SUBID_MANU_3              3
#define DEBUG_SUBID_MANU_4              4
#define DEBUG_SUBID_MANU_5              5
#define DEBUG_SUBID_MANU_6              6
#define DEBUG_SUBID_MANU_7              7
#define DEBUG_SUBID_MANU_8              8
#define DEBUG_SUBID_MANU_9              9
#define DEBUG_SUBID_MANU_10             10
#define DEBUG_SUBID_MANU_11             11
#define DEBUG_SUBID_MANU_12             12
#define DEBUG_SUBID_MANU_13             13

#define DEBUG_SUBID_AB                  20

#define DEBUG_SUBID_MANU_97             29
#define DEBUG_SUBID_MANU_98             30
#define DEBUG_SUBID_MANU_99             31   /*--- Troja ---*/

/*-------------------------------------------------------------------------------------*\
    DEBUG_ID_D3
\*-------------------------------------------------------------------------------------*/
enum _debug_subid_d3n {
    DEBUG_SUBID_D3N_BCHANNEL,
    DEBUG_SUBID_D3N_EVENTS_CC,
    DEBUG_SUBID_D3N_EVENTS_D2,
    DEBUG_SUBID_D3N_EVENTS_D3,
    DEBUG_SUBID_D3N_EVENTS_INT,
    DEBUG_SUBID_D3N_HANDLER,
    DEBUG_SUBID_D3N_INTERFACE,
    DEBUG_SUBID_D3N_LISTE,
    DEBUG_SUBID_D3N_RESSOURCE,
    DEBUG_SUBID_D3N_SCAN,
    DEBUG_SUBID_D3N_SEND,
    DEBUG_SUBID_D3N_TIMER,
    DEBUG_SUBID_D3N_TONE,
    DEBUG_SUBID_D3N_CAPI,
    DEBUG_SUBID_D3N_FACILITY,
    /* Zähler */
    DEBUG_SUBID_D3N_MAX
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define DEBUG_SUBID_D2L_GLOBAL          0

/*-------------------------------------------------------------------------------------*\
 * BLK SubIDs
\*-------------------------------------------------------------------------------------*/
#define DEBUG_SUBID_BLK_MAIN          0
#define DEBUG_SUBID_BLK_MSG           1
#define DEBUG_SUBID_BLK_ANALOGAB      2
#define DEBUG_SUBID_BLK_LAYER1        3
#define DEBUG_SUBID_BLK_SPI           4
#define DEBUG_SUBID_BLK_SPILAYER2     5

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define DEBUG_LEVEL_ERROR             1
#define DEBUG_LEVEL_WARNING           2
#define DEBUG_LEVEL_INFO              3
#define DEBUG_LEVEL_TRACE             4


enum _debug_level {
    DebugLevel_Off     = 0,
    DebugLevel_Error   = DEBUG_LEVEL_ERROR,
    DebugLevel_Warning = DEBUG_LEVEL_WARNING,
    DebugLevel_Info    = DEBUG_LEVEL_INFO,
    DebugLevel_Trace   = DEBUG_LEVEL_TRACE
};

enum _debug_id {
    DebugId_INIT       = DEBUG_ID_INIT,
    DebugId_CAPI       = DEBUG_ID_CAPI,
    DebugId_CAPI_B     = DEBUG_ID_CAPI_B,
    DebugId_CAPI_D     = DEBUG_ID_CAPI_D,
    DebugId_B3         = DEBUG_ID_B3,
    DebugId_B2         = DEBUG_ID_B2,
    DebugId_B1         = DEBUG_ID_B1,
    DebugId_D3         = DEBUG_ID_D3,
    DebugId_D2         = DEBUG_ID_D2,
    DebugId_D1         = DEBUG_ID_D1,
    DebugId_TEI        = DEBUG_LC_TEI,
    DebugId_MANU       = DEBUG_ID_MANU,
    DebugId_ATM        = DEBUG_ID_ATM,
    DebugId_BLK        = DEBUG_ID_BLK,
    /*--- nicht verändern ---*/
    DebugId_Last
};

extern unsigned char BT_DebugLevel[MAX_DEBUG_ID][MAX_DEBUG_SUBID];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(NDEBUG) || defined(_transputer)

#define D_PRINTF(id, subid, level, params)
#define D_PRINTF_CAPI(subid, level, params)
#define D_PRINTF_CAPI_B(subid, level, params)
#define D_PRINTF_CAPI_D(subid, level, params)
#define D_PRINTF_B3(subid, level, params)
#define D_PRINTF_B2(subid, level, params)
#define D_PRINTF_B1(subid, level, params)
#define D_PRINTF_D3(subid, level, params)
#define D_PRINTF_D2(subid, level, params)
#define D_PRINTF_D2L(subid, level, params)
#define D_PRINTF_D1(subid, level, params)
#define D_PRINTF_TEI(subid, level, params)
#define D_PRINTF_MANU(subid, level, params)
#define D_PRINTF_ATM(subid, level, params)
#define D_PRINTF_BLK(subid, level, params)

#else /*--- #if defined(NDEBUG) ---*/

#define DebugPrintf CA_PRINTF

#define D_PRINTF(id, subid, level, params)      if(BT_DebugLevel[id][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_CAPI(subid, level, params)     if(BT_DebugLevel[DEBUG_ID_][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_CAPI_B(subid, level, params)   if(BT_DebugLevel[DEBUG_ID_][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_CAPI_D(subid, level, params)   if(BT_DebugLevel[DEBUG_ID_][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_B3(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_B3][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_B2(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_B2][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_B1(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_B1][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_D3(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_D3][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_D2(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_D2][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_D2L(subid, level, params)      if(BT_DebugLevel[DEBUG_ID_D2L][subid] >= (level)) { CA_PRINTF params; } 
#define D_PRINTF_D1(subid, level, params)       if(BT_DebugLevel[DEBUG_ID_D1][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_TEI(subid, level, params)      if(BT_DebugLevel[DEBUG_ID_TEI][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_MANU(subid, level, params)     if(BT_DebugLevel[DEBUG_ID_MANU][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_ATM(subid, level, params)      if(BT_DebugLevel[DEBUG_ID_ATM][subid] >= (level)) { CA_PRINTF params; }
#define D_PRINTF_BLK(subid, level, params)      if(BT_DebugLevel[DEBUG_ID_BLK][subid] >= (level)) { CA_PRINTF params; } 

#endif /*--- #else ---*/ /*--- #if defined(NDEBUG) ---*/
#endif /*--- else ---*/ /*--- #if defined(DSL_2AB) || defined(ALADIN3) || defined(BT_ACCESS) ---*/
#if defined(__linux__)
#if CONFIG_FBOX_UBIK2 == 4 
extern void avm_DebugPrintf(const char *format, ...);
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include "linux/ubik2_debug.h"
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#endif/*--- #if defined(__linux__) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(NDEBUG)

#define MSGTYPE(t)              ""
#define CAPIMSGTYPE(t)          ""
#define CAPIMSGREQTYPE(t)       ""
#define CAPI11MSGTYPE(t)        ""
#define CAPI11MSGREQTYPE(t)     ""
#else

extern char *MSGTYPE(int Typ);
extern char *CAPIMSGTYPE(int Typ);
extern char *CAPIMSGREQTYPE(int Typ);
extern char *CAPI11MSGTYPE(int Typ);
extern char *CAPI11MSGREQTYPE(int Typ);

#include "basetype.h"
#include "lower.h"

#endif
#endif /*--- #ifndef DEBUG_H_ ---*/

