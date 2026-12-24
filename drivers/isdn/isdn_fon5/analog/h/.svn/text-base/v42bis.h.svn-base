#ifndef V42BIS_H
#define V42BIS_H
/*---------------------------------------------------------------------------*\

 * $Id: v42bis.h 1.10 1996/07/26 17:45:43 HJORTMANN Exp $

 * $Log: v42bis.h $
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


/*---------------------------------------------------------------------------*\
 * ôffnen der V.42bis Schnittstelle pro Kanal
 *
 * parameter:
 *  Direction, P1, P2 wie in CAPI 2.0 beschrieben. Werden auf aktuell
 *  gÅltige Werte gesetztm wenn NegotiationPossible ist.
 *
 * return: TRUE==error, FALSE=success
 *
\*---------------------------------------------------------------------------*/
extern int V42bis_Open(
    unsigned int	ChanId,
    int 	*Direction,
    int 	*ParameterP1,
    int 	*ParameterP2,
    int 	 Mode
);

/*-------------------------------------------------------------------------*\
 * Schlie·en der V.42bis Schnittstelle, Freigabe der Ressourcen
\*-------------------------------------------------------------------------*/
extern void V42bis_Close(unsigned int ChanId);

/*-------------------------------------------------------------------------*\
 * Test/Set Parameter
 *
 * parameter:
 *  prÅfen, ob Parameter der Anwendung mîglich sind, falls nîtig und mîglich,
 *  gÅltige Parameter zurÅckliefern. SpÑter werden die gÅltigen Werte durch
 *  V42bis_Open() festgesetzt.
 *
 *  Direction, P1, P2 wie in CAPI 2.0 beschrieben.
 *
 * return: TRUE==error, FALSE=success
 *
\*-------------------------------------------------------------------------*/
extern int V42bis_SetParams(
    unsigned int	ChanId,
    int 	*Direction,
    int 	*ParameterP1,
    int 	*ParameterP2
);


/*---------------------------------------------------------------------------*\
 * Komprimieren eines Speicherbereiches
 *
 * Parameter: Src, SrcLÑnge, Dest, DestLÑnge
 * return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
 *
 * wenn Src==NULL : 'flush' der Åbrigen bits nach Dest, falls Dest zu klein
 *		    war: return -1 (nur beim Flush!!!!)
 *
\*---------------------------------------------------------------------------*/
int V42bis_Compress(
    unsigned int	ChanId,
    unsigned char	*pSrc,
    unsigned int 	SrcLen,
    unsigned char	*pDest,
    unsigned int    DestMaxLen
);

/*---------------------------------------------------------------------------*\
 * Dekomprimieren eines kompletten Frames
 *
 * Parameter: Src, SrcLÑnge,
 *	      Dest, DestMaxLÑnge
 *
 * return: Anzahl der tatÑchlich nach Dest geschriebenen bytes
 *	   0 fÅr Fehler (z.B. Dest zu klein, oder ungÅltige V.42bis Kodierung)
\*---------------------------------------------------------------------------*/
extern int V42bis_Decompress(
    unsigned int	ChanId,
    unsigned char	*Src,
    unsigned	SrcLen,
    unsigned char	*Dest,
    unsigned	DestMaxLen
);

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern void V42bis_GetStatistics(
    unsigned int	    BChan,
    unsigned	    *Mode,  /* 0: compression not activ, 1: V.42bis */
    unsigned	    *P1,
    unsigned	    *P2,
    unsigned long   *TxTotal,
    unsigned long   *TxCompressed,
    unsigned long   *RxTotal,
    unsigned long   *RxUncompressed
);

#endif
