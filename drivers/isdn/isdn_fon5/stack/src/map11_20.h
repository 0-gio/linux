/*---------------------------------------------------------------------------*\

 * $Id: map11_20.h 1.6 1999/06/09 14:35:35Z MPommerenke Exp $

 * $Log: map11_20.h $
 * Revision 1.6  1999/06/09 14:35:35Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.5  1999/03/01 16:36:54  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.4  1997/01/30 14:59:57  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.3  1996/05/28 11:05:27  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.3  1996/05/23 13:37:15  HJORTMANN
 * - HJO: DDI fÅr CAPI 1.1 Anwendungen
 * Revision 1.2  1996/04/16 13:00:34  DFRIEDEL
 * - Diego, HJO: BerÅcksichtigung von ConnectInd-Broadcasts mit identischem
 *               PLCI-Werten fÅr unterschiedliche ApplIds durch Erkennung
 *               von konkurrienden Listens und speziellem Mapper-Ignore
 *               Cause 0x1001 im ConnectResp
 *               Korrektur bei der Initialisierung der Protokolle
 * Revision 1.1  1996/03/08 16:21:54  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef MAP11_20_INC
#define MAP11_20_INC

struct _CA_MAP_LocalMessageStruct;

typedef struct _CA_MAP_IDstruct {
    int                                 Is11; /* 0 : CAPI 2.0 */
                                              /* 1 : CAPI 1.1 */
                                              /*-1 : unknown  */

    struct _CA_MAP_LocalMessageStruct   *LocalMessage;
    USHORT				ServicedEAZmask_11;
    USHORT				ServicedSImask_11;
    ULONG				InfoMask_11;
} CA_MAP_IDstruct;

#endif /* MAP11_20_INC */

