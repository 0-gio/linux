/*---------------------------------------------------------------------------*\

 * $Id: b3_mgt.h 1.15 2004/06/02 07:57:29Z MPlein Exp $

 * $Log: b3_mgt.h $
 * Revision 1.15  2004/06/02 07:57:29Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.14  2003/02/13 14:50:37Z  Mplein
 * -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
 * Revision 1.13  2002/06/11 09:57:04Z  hjortmann
 * - MP/HJO: NCCIAlloc Kollision behandeln
 * Revision 1.12  2001/05/08 15:36:58Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.11  2000/03/13 09:25:22Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.10  2000/02/02 14:48:52Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.9  1999/08/02 12:02:17Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.8  1999/06/11 09:21:04  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.7  1996/12/12 12:55:13  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.6  1996/10/24 12:24:24  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.5  1996/09/09 15:58:59  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.4  1996/09/05 17:54:16  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.3  1996/09/05 12:06:20  HJORTMANN
 * - HJO/JOSH: Parameter ApplId wurde bei NCCIAlloc nicht benutzt
 * Revision 1.2  1996/07/25 17:10:42  HJORTMANN
 * - HJO: ncpi handling unter CAPI Kontrolle
 * Revision 1.1  1996/03/08 16:21:33  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B3_MGT_H
#define _B3_MGT_H

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

extern void     B3_Init(void);
extern int  B3_SendFrame(BCHAN BChan, BDATA BData);
extern B3DATA   B3_MgtAllocEntry (BCHAN, NCCI ncci);
extern void     B3_MgtFreeEntry (BCHAN, B3DATA);
extern void     B3_MgtFreeEntries (BCHAN BChan, NCCI ncci);

extern NCCI     B3_NCCIAlloc (BCHAN BCh, int MultiplexBChanAllowed);
extern void     B3_NCCIFree (NCCI ncci);
extern NCCI     B3_NCCIGet (BCHAN);
extern void     B3_NCCISetInUse(NCCI ncci);
extern void     B3_NCCISetInRelease(NCCI ncci);
extern USHORT   B3_ProtocolActivate
                ( BCHAN                BChan,
                  _cap20_B3Protocol    B3Proto,
                  _cap20_protoB3Params *B3Params,
                  int                  MaxBlkSize
                );
#define B3_ProtocolTest(B3Proto, B3Params,MaxBlkSize) \
        B3_ProtocolActivate( UNDEF_BCHAN, B3Proto, B3Params,MaxBlkSize)

extern _cap20_B3Protocol B3_GetProtocol (BCHAN BChan);

#if defined(PPPoEther)
extern BYTE *B3_PPPoEGetLastRemoteNcpi
       ( BCHAN               BChan,
         BOOL                Destroy
       );
#endif /* defined(PPPoEther) */
#if defined(PPPoEther)
extern USHORT B3_PPPoESetNcpi
       ( BCHAN               BChan,
         PBYTE               Ncpi,
         USHORT              Reason
       );
#endif /* defined(PPPoEther) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FAX)
extern void B3_FaxFreePendingFrames
       (unsigned int         BChan);
#endif /* defined(FAX) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define CAPI_QUAL_BIT       0x01
#define CAPI_MORE_BIT       0x02

#define T70_MORE_BIT        0x80
#define T70_QUAL_BIT        0x40

#endif

#endif
