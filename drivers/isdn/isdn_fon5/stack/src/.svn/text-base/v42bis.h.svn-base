/*---------------------------------------------------------------------------*\

 * $Id: v42bis.h 1.13 1999/06/09 14:35:36Z MPommerenke Exp $

 * $Log: v42bis.h $
 * Revision 1.13  1999/06/09 14:35:36Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.12  1997/09/25 13:19:42  hjortmann
 * - HJO/MP: V.42bis Unterst¸tzung f¸r X.25; Fehler in V42bisInterface
 * Revision 1.11  1997/04/02 10:59:30  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.10  1996/07/26 17:45:43  HJORTMANN
 * - HJO: V.42bis statistics extended
 * Revision 1.9  1996/07/26 16:24:51  HJORTMANN
 * - HJO: V.42bis statistics added
 * Revision 1.8  1996/07/10 11:51:30  HJORTMANN
 * - HJO: V.42bis Decompress mu· kompletten Buffer erhalten
 * Revision 1.7  1996/06/27 08:50:59  HJORTMANN
 * - HJO/MP: Freigabe V.42bis Schnittstelle
 * Revision 1.6  1996/06/21 16:15:09  HJORTMANN
 * - HJO: Compress kann auch -1 liefern, deswegen int
 * Revision 1.5  1996/06/21 16:13:27  HJORTMANN
 * - HJO: Decompress liefert return value
 * Revision 1.4  1996/06/21 16:05:02  HJORTMANN
 * - HJO: neu: Schnittstelle zu AKO

\*---------------------------------------------------------------------------*/
#ifndef V42BIS_H_
#define V42BIS_H_


/*---------------------------------------------------------------------------*\
 * ôffnen der V.42bis Schnittstelle pro Kanal
 *
 * parameter:
 *  Direction, P1, P2 wie in CAPI 2.0 beschrieben
 *
 * return: TRUE==error, FALSE=success
 *
\*---------------------------------------------------------------------------*/
extern BOOL V42bis_Open(
    BCHAN       ChanId,
    int         *Direction,
    int         *ParameterP1,
    int         *ParameterP2,
    int 	Mode
		/* 0 : initial outgoing (send XID)			    */
		/*     get params from last SetParams, allocate ressources  */
		/*     ignore params (pointer might be NULL !!) 	    */
		/* 1 : initial incoming (receive XID)			    */
		/*     negotiate and set params, allocate ressources	    */
		/* 2 : interpret negotiated response (UA received)	    */
		/*     check and adjust params, free unused ressources	    */
);

/*-------------------------------------------------------------------------*\
 * Schlie·en der V.42bis Schnittstelle, Freigabe der Ressourcen
\*-------------------------------------------------------------------------*/
extern void V42bis_Close(BCHAN ChanId);

/*-------------------------------------------------------------------------*\
 * Test/Set Parameter
 *
 * parameter:
 *  prÅfen, ob Parameter der Anwendung mîglich sind, falls nîtig und mîglich,
 *  gÅltige Parameter zurÅckliefern. SpÑter werden die gÅltigen Werte durch
 *  V42bis_Open() festgesetzt.
 *
 *  Direction, P1, P2 wie in CAPI 2.0 beschrieben.
 *  ChanId UNDEF_BCHAN: Parameter prÅfen, ansonsten merken
 *
 * return: TRUE==error, FALSE=success
 *
\*-------------------------------------------------------------------------*/
extern BOOL V42bis_SetParams(
    BCHAN       ChanId,
    int         *Direction,
    int         *ParameterP1,
    int         *ParameterP2
);


/*---------------------------------------------------------------------------*\
 * Komprimieren eines Speicherbereiches
 *
 * Parameter: Src, SrcLÑnge, Dest, DestLÑnge
 * return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
 *
 * wenn Src==NULL : 'flush' der Åbrigen bits nach Dest, falls Dest zu klein
 *                  war: return -1 (nur beim Flush!!!!)
 *
\*---------------------------------------------------------------------------*/
extern int V42bis_Compress(
    BCHAN       ChanId,
    BYTE        *pSrc,
    unsigned    SrcLen,
    BYTE        *pDest,
    unsigned    DestMaxLen
);

/*---------------------------------------------------------------------------*\
 * Dekomprimieren eines kompletten Frames
 *
 * Parameter: Src, SrcLÑnge,
 *            Dest, DestMaxLÑnge
 *
 * return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
 *	   < 0 fÅr Fehler (z.B. Dest zu klein, ungÅltige V.42bis Kodierung)
\*---------------------------------------------------------------------------*/
extern int V42bis_Decompress(
    BCHAN       ChanId,
    BYTE        *Src,
    unsigned    SrcLen,
    BYTE        *Dest,
    unsigned    DestMaxLen
);

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern void V42bis_GetStatistics(
    BCHAN	    BChan,
    unsigned	    *Mode,  /* 0: compression not activ, 1: V.42bis */
    unsigned	    *P1,
    unsigned	    *P2,
    unsigned long   *TxTotal,
    unsigned long   *TxCompressed,
    unsigned long   *RxTotal,
    unsigned long   *RxUncompressed
);

#endif /*--- #ifndef V42BIS_H_ ---*/
