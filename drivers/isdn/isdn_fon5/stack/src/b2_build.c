/*---------------------------------------------------------------------------*\

 * $Id: b2_build.c 1.8 2001/07/18 09:40:48Z mplein Exp $

 * $Log: b2_build.c $
 * Revision 1.8  2001/07/18 09:40:48Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.7  1999/09/06 13:10:35Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.6  1999/06/11 09:20:56  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.5  1998/01/16 15:23:19  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1997/03/14 14:48:26  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.3  1996/07/18 16:39:46  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/06/17 17:39:06  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:19  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bitmacro.h"
#include "b2_build.h"
#include "b2_scan.h"
#include "mem_sub.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BYTE B2Bu_Adresse
       (USHORT               PfAdr)
{
    if (PfAdr == B2BSc_Undef)
    {
        return B2Vc_CommandAdresse;
    }
    return (BYTE) ( (AreAllBits1((PfAdr), B2BSc_CBit))
                    ? B2Vc_CommandAdresse : B2Vc_ResponseAdresse
                  );
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BYTE B2Bu_PollFinal
       (USHORT               PfAdr)
{
    if (PfAdr == B2BSc_Undef)
    {
        return B2BSc_PBitZero;
    }
    return (BYTE) ( (AreAllBits1((PfAdr), B2BSc_PBitSet))
                    ? B2BSc_X75PfBit : B2BSc_PBitZero
                  );
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BYTE B2Bu_Command
       (USHORT               BitMask)
{
    switch (BitMask & (~ (B2BSc_Undef | B2BSc_PfBit | B2BSc_CrBit)))
    {
        case B2BSc_Rr :
            return B2BSc_X75Rr;
        case B2BSc_Rej :
            return B2BSc_X75Rej;
        case B2BSc_Rnr :
            return B2BSc_X75Rnr;
        case B2BSc_Sabm :
#           if ! defined(NO_BCHANNEL)
            if (B2M_IsModulo8)
            {
                return B2BSc_X75SabmLapB;
            }
#           endif /* ! defined(NO_BCHANNEL) */
            return B2BSc_X75SabmeLapD;
        case B2BSc_Dm :
            return B2BSc_X75Dm;
        case B2BSc_Frmr :
            return B2BSc_X75Frmr;
        case B2BSc_Ui :
            return B2BSc_Q921Ui;
        case B2BSc_Ua :
            return B2BSc_X75Ua;
#       if defined(COMPRESSION) || defined(B2V42LAPM)
        case B2BSc_Xid :
            return B2BSc_X75Xid;
#       endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
#       if defined(B2V42LAPM)
        case B2BSc_Test :
            return B2BSc_X75Test;
        case B2BSc_SRej :
            return B2BSc_X75SRej;
#       endif /* defined(B2V42LAPM) */
        case B2BSc_Disc :
        default:
            return B2BSc_X75Disc;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Bu_Q921SapiTeiHeader
     ( BYTE                  *Frame,
       USHORT                PfAdr
     )
{
    BOOL                     IsResponse;

    IsResponse = B2Bu_Adresse(PfAdr) != B2Vc_CommandAdresse;
    switch (B2Vc_Service)
    {
#       if defined(B2V42LAPM)
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(COMPRESSION) */
        case B2C_ServiceX75WithV42LapM :
            Frame[0] = B2MSc_MakeHighMod128Address(B2Vc_Dlci);
            Frame[1] = B2MSc_MakeLowMod128Address(B2Vc_Dlci);
            /* Kommando zu schicken ? */
            if (! IsResponse)
            {
                if (B2Vc_Initiator)
                {
                    Frame[0] = B2MSc_Q921MakeCrBit(Frame[0]);
                }
            }
            else
            {
                if (! B2Vc_Initiator)
                {
                    Frame[0] = B2MSc_Q921MakeCrBit(Frame[0]);
                }
            }
            return;
#       endif /* defined(B2V42LAPM) */
#       if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
            /* Mi·brauch des Macros <B2MSc_Q921MakeSapi> */
            Frame[0] = B2MSc_MakeHighMod128Address(B2Vc_Lli);
            Frame[1] = B2MSc_MakeLowMod128Address(B2Vc_Lli);
            break;
#       endif /* defined(V120) */
        default :
            Frame[0] = B2MSc_Q921MakeSapi(B2Vc_Sapi);
            Frame[1] = B2MSc_Q921MakeTei(B2Vc_Tei);
            break;
    }
    /* Q.921 (Userside) + V120 schickt Response immer mit C/R=1 */
    if (IsResponse)
    {
        Frame[0] = B2MSc_Q921MakeCrBit(Frame[0]);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
USHORT B2Bu_V120HCsByte
       (BYTE                 *Adresse)
{
    Adresse[0] = B2BSc_V120ExtensionBit | B2BSc_V120FrameBeginBit
                 | B2BSc_V120FrameEndBit;
    return B2CCo_V120MinHeaderSize;
}
#endif /* definded(V120) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT B2Bu_SFrameWithNr
       ( USHORT              BitMask,
         BYTE                X75TxNr
       )
{
    BYTE                     X75Command;
#   if ! defined(NO_BCHANNEL)
    BYTE                     X75Adresse;

    X75Adresse = B2Bu_Adresse(BitMask);
#   endif /* ! defined(NO_BCHANNEL) */
    X75Command = B2Bu_Command(BitMask);
#   if ! defined(NO_BCHANNEL)
    if (B2M_IsModulo8)
    {
        B2VcTx_SFrame[0] = X75Adresse;
        B2VcTx_SFrame[1] = (BYTE)
                           (X75Command | B2Bu_PollFinal(BitMask) | X75TxNr);
        return B2CCo_X75SizeOfSIUHeaderNonFrmr8;
    }
#   endif /* ! defined(NO_BCHANNEL) */
    B2Bu_Q921SapiTeiHeader(B2VcTx_SFrame, BitMask);
    B2VcTx_SFrame[2] = X75Command;
    B2VcTx_SFrame[3] = (BYTE) ( ( (AreAllBits1(BitMask, B2BSc_PBitSet))
                                  ? B2BSc_X75PfBit128 : B2BSc_PBitZero
                                ) | X75TxNr
                              );
    return B2CCo_X75SizeOfSIHeader128;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
USHORT B2Bu_SFrame
       (USHORT               BitMask)
{
#   if ! defined(NO_BCHANNEL)
    if (B2M_IsModulo8)
    {
        return B2Bu_SFrameWithNr(BitMask, B2MSc_X75MakeNr());
    }
#   endif /* ! defined(NO_BCHANNEL) */
    return B2Bu_SFrameWithNr(BitMask, B2MSc_X75MakeNr128());
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
USHORT B2Bu_SFrameSpecialNr
       ( USHORT              BitMask,
         BYTE                X75TxNr
       )
{
#   if ! defined(NO_BCHANNEL)
    if (B2M_IsModulo8)
    {
        return B2Bu_SFrameWithNr(BitMask, (BYTE) B2MSc_X75ConvertNr(X75TxNr));
    }
#   endif /* ! defined(NO_BCHANNEL) */
    return B2Bu_SFrameWithNr(BitMask, (BYTE) B2MSc_X75ConvertNr128(X75TxNr));
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
USHORT B2Bu_UFrame
       ( B2DATA              Handle,
         USHORT              Command,
         USHORT              PfAdr
       )
{
    BYTE                     X75Command;

    X75Command = B2Bu_Command(Command);
#   if ! defined(NO_BCHANNEL)
    if (B2M_IsModulo8)
    {
        B2MTx_UFrames(Handle)[0] = B2Bu_Adresse(PfAdr);
        B2MTx_UFrames(Handle)[1] = (BYTE)
                                   (X75Command | B2Bu_PollFinal(PfAdr));
        return (X75Command != B2BSc_X75Frmr)
               ? B2CCo_X75SizeOfSIUHeaderNonFrmr8
               : B2CCo_X75SizeOfUHeaderFrmr8;
    }
#   endif /* ! defined(NO_BCHANNEL) */
    B2Bu_Q921SapiTeiHeader(B2MTx_UFrames(Handle), PfAdr);
    B2MTx_UFrames(Handle)[2] = (BYTE)
                               (X75Command | B2Bu_PollFinal(PfAdr));
    return (X75Command != B2BSc_X75Frmr)
           ? B2CCo_X75SizeOfUHeaderNonFrmr128 : B2CCo_X75SizeOfUHeaderFrmr128;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
BYTE *B2Bu_CreateCapiXidV42PlusParameter
     ( int                   BlockSize,
       int                   WindowSize
     )
{
    BYTE                     *V42Xid;
    BYTE                     *StartAdresse;

    V42Xid = MEM_SubAlloc(NULL, B2CSc_V42XidFrameLength);
    /* Automat MU· XID-Platz haben */
    if (V42Xid == NULL)
    {
        return NULL;
    }
    StartAdresse = V42Xid;
    *(V42Xid++) = (BYTE) B2CSc_V42XidFormatIdGeneralPurpose;
    *(V42Xid++) = (BYTE) B2CSc_V42XidGroupIdParameterNegotiation;
    /* Anzahl folgender Byte ohne die ersten 3 Byte */
    *(V42Xid++) = (BYTE) B2CSc_V42XidFrameLength - 3;
    *(V42Xid++) = (BYTE) B2CSc_V42XidParameterIdHdlcOptionalFunction;
    *(V42Xid++)= (BYTE) 3; /* Anzahl folgender Byte */
    *(V42Xid++) = (BYTE) B2BSc_V42HdlcOptionFunctionMaskReqCrc;
    *(V42Xid++) = (BYTE) B2BSc_V42HdlcOptionFunctionMaskReqTest;
    *(V42Xid++) = (BYTE) B2BSc_V42HdlcOptionFunctionMaskReqSRej;
    *(V42Xid++) = (BYTE) B2CSc_V42XidParameterIdFrameLenTx;
    *(V42Xid++) = (BYTE) 2; /* Anzahl folgender Byte */
    *(V42Xid++) = (BYTE) (BlockSize && 0xff);
    *(V42Xid++) = (BYTE) (BlockSize >> 8);
    *(V42Xid++) = (BYTE) B2CSc_V42XidParameterIdFrameLenRx;
    *(V42Xid++) = (BYTE) 2; /* Anzahl folgender Byte */
    *(V42Xid++) = (BYTE) (BlockSize && 0xff);
    *(V42Xid++) = (BYTE) (BlockSize >> 8);
    *(V42Xid++) = (BYTE) B2CSc_V42XidParameterIdWindowSizeTx;
    *(V42Xid++) = (BYTE) 1; /* Anzahl folgender Byte */
    *(V42Xid++) = (BYTE) WindowSize;
    *(V42Xid++) = (BYTE) B2CSc_V42XidParameterIdWindowSizeRx;
    *(V42Xid++) = (BYTE) 1; /* Anzahl folgender Byte */
    *V42Xid = (BYTE) WindowSize;
    assert( ((((unsigned) V42Xid) - ((unsigned) StartAdresse)) + 1)
            == B2CSc_V42XidFrameLength
          );
    return StartAdresse;
}
#endif /* defined(B2V42LAPM) */
