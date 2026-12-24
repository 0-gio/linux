/*---------------------------------------------------------------------------*\

 * $Id: b2_const.h 1.8 2001/07/18 09:40:48Z mplein Exp $

 * $Log: b2_const.h $
 * Revision 1.8  2001/07/18 09:40:48Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.7  1998/08/14 14:53:57Z  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.6  1998/02/02 17:39:12  HJOrtmann
 * - HJO: f¸r Zulassung Timerwerte modifizieren
 * Revision 1.5  1998/01/16 15:23:21  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1996/07/18 16:39:48  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.3  1996/06/17 17:39:06  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/05/28 14:29:33  HJORTMANN
 * - HJO/MP: T1/N2 fÅr X.75 (B-Kanal) patchbar machen
 * Revision 1.1  1996/03/08 16:21:20  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_CONST_H
#define _B2_CONST_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef USHORT               B2T_Header;
/*-------------------------------------------------------------------------*\
 * Wieviel Framesnummern gibt es maximal fÅr N(S) und N(R)
\*-------------------------------------------------------------------------*/
#define B2CCo_X75MinimumWindowSize  1
#define B2CCo_X75MixChanWindowSize  3
#define B2CCo_X75NumberOfHandles    8
#define B2CCo_X75Modulo8            8
#define B2CCo_X75Modulo128          128
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
#define B2CCo_V42LapMParameterWindowSize 7
#define B2CCo_V42LapMDefaultDlci         0
#if defined(COMPRESSION)
#define B2CCo_V42LapMParameterDirection  0
#define B2CCo_V42LapMParameterP1         2048
#define B2CCo_V42LapMParameterP2         250
#endif /* defined(COMPRESSION) */
#endif /* defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
#define B2CCo_DataB3Ind_V120BreakBit 0x10
#define B2CCo_DataB3Ind_V120ErrorBit 0x80
#endif /* definded(V120) */
/*-------------------------------------------------------------------------*\
 * Header-Grî·en fÅr X75-LapB. (MODULO 8)
\*-------------------------------------------------------------------------*/
#define B2CCo_X75SizeOfSIUHeaderNonFrmr8 2
#define B2CCo_X75FrmrAdditionalSize8     3
#define B2CCo_X75SizeOfUHeaderFrmr8      ( B2CCo_X75SizeOfSIUHeaderNonFrmr8 \
                                           + B2CCo_X75FrmrAdditionalSize8 \
                                         )
/*-------------------------------------------------------------------------*\
 * Header-Grî·en fÅr X75-LapD. (MODULO 128)
\*-------------------------------------------------------------------------*/
#define B2CCo_X75SizeOfSIHeader128       4
#define B2CCo_X75SizeOfUHeaderNonFrmr128 3
#define B2CCo_X75FrmrAdditionalSize128   3
#define B2CCo_X75SizeOfUHeaderFrmr128    ( B2CCo_X75SizeOfUHeaderNonFrmr128 \
                                           + B2CCo_X75FrmrAdditionalSize128 \
                                         )
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
#define B2CCo_V120MinHeaderSize       1
#define B2CCo_V120MaxHeaderSize       2
#endif /* defined(V120) */
/*-------------------------------------------------------------------------*\
 * Maximalgrî·e der Iframes (ohne Ebene 2) im DKanal
\*-------------------------------------------------------------------------*/
#define B2CCo_LapDMaxIframeSizeN201 260
/*-------------------------------------------------------------------------*\
 * Timer und RepeatCounter fÅr den DKanal
\*-------------------------------------------------------------------------*/
#define B2CCo_LapdAckTimeoutT200      1
#define B2CCo_LapdAckTimeoutT202      2
#define B2CCo_LapdRetransCountN200    3
#define B2CCo_LapdRetransCountN202    3
#define B2CCo_LapdTeiCheckTimeoutT201 B2CCo_LapdAckTimeoutT200
/*-------------------------------------------------------------------------*\
 * Timer und RepeatCounter zur öberwachung ob Remote noch lebt.
\*-------------------------------------------------------------------------*/
#define B2C_LifeCheckTimeoutT203      10
#define B2C_LifeCheckRetransCountN203 1
/*-------------------------------------------------------------------------*\
 * X75-LapB. Defaultwerte der Adressen fÅr A und B.
\*-------------------------------------------------------------------------*/
#define B2CCo_B3DefaultAdresseB 0x01
#define B2CCo_B3DefaultAdresseA 0x03
/*-------------------------------------------------------------------------*\
 * Eine Zahl wird zu einer Sequenznummer geformt (unter Beachtung der
 * WindowSize).
\*-------------------------------------------------------------------------*/
#define B2MCo_SeqNo(SeqNo) \
        (BYTE) (((B2Vc_CountSeqNumbers) + (SeqNo)) % (B2Vc_CountSeqNumbers))
#define B2MCo_IncSeqNo(SeqNo) \
        SeqNo = B2MCo_SeqNo(SeqNo + 1)
/*-------------------------------------------------------------------------*\
 * PrÅft ob Zahlen in einem Intervall liegen oder nicht
\*-------------------------------------------------------------------------*/
#define B2MCo_InRange(Lo, Value, Hi) ( ((Lo) <= (Value))      \
                                       && ((Value) <= (Hi))   \
                                     )
#define B2MCo_OutOfRange(Lo, Value, Hi) (! B2MCo_InRange(Lo, Value, Hi))
/*-------------------------------------------------------------------------*\
 * Umwandlung Handle zu Byte-Offset und BitNummer und umgekehrt
\*-------------------------------------------------------------------------*/
#define B2MCo_ListenByte(Handle)          ((Handle) >> 3)
#define B2MCo_ListenBit(Handle)           ((BYTE) (1 << ((Handle) & 0x07)))
#define B2MCo_CreateHandle(ByteNr, BitNr) (((ByteNr) << 3) + (BitNr))
#define B2MCo_SetBit(BitNr)               (1 << (BitNr))

#endif /* _B2_CONST_H */
