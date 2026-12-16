/*---------------------------------------------------------------------------*\

 * $Id: x25_scan.c 1.17 2006/02/16 18:00:47Z strevisany Exp $

 * $Log: x25_scan.c $
 * Revision 1.17  2006/02/16 18:00:47Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.16  2002/01/17 12:14:59Z  mplein
 * -MP: Kosmetik
 * Revision 1.15  2002/01/11 13:16:02Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.14  2001/01/23 10:18:13Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.13  2000/07/10 14:22:58Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.12  2000/03/10 13:38:23Z  HJOrtmann
 * - MP: X.25 mit Unterstützung Kanalnummern 0..4095 incl. PVC
 * Revision 1.11  1999/03/11 10:03:35Z  HJOrtmann
 * - HJO: Compilerspezifische optimierungen entfernt
 * Revision 1.10  1999/03/03 11:10:39  HJOrtmann
 * - HJO: Anpassungen ARM_CC
 * Revision 1.9  1999/03/02 13:02:14  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.8  1999/02/04 15:09:45  DFriedel
 * - Diego: keine Optimierungen im Debug-Fall, sonst kann Soft-ICE nicht
 *                  debuggen
 * Revision 1.7  1998/06/25 07:48:16  HJOrtmann
 * - MP: Längenberechnung bei Facilities korrigiert
 * Revision 1.6  1998/05/20 08:08:24  HJOrtmann
 * - MP: Fehler bei ignorierten Facilities korrigiert
 * Revision 1.5  1998/01/16 15:26:26  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1997/06/03 14:25:12  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.3  1996/09/18 15:04:46  HJORTMANN
 * - HJO/MP: Namensgebung besser: Nibble statt Byte fr 4 bit...
 * Revision 1.2  1996/09/09 10:48:49  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/03/08 16:22:19  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include "x25_rmac.h"
#include "x25_scan.h"
/*-------------------------------------------------------------------------*\
 * Lokale Daten
\*-------------------------------------------------------------------------*/
static X25TSc_Paket          *X25_Paket; /* !!! nur fr die static-Fkts */
/*---------------------------------------------------------------------------*\
 * Paket-Initialisierung
\*---------------------------------------------------------------------------*/
static void X25Sc_InitPaket
       (X25TSc_Paket         *X25_Paket)
{
    memset(X25_Paket, 0, sizeof(X25TSc_Paket));
    X25VSc_pPaketTyp = X25C_Empty;
    X25VSc_pFormatMod8 = TRUE;
}
/*---------------------------------------------------------------------------*\
 *
\*---------------------------------------------------------------------------*/
USHORT X25Sc_GetHeaderLen
       ( BYTE __far          *X25Msg,
         USHORT              SchonGelesen
       )
{
    USHORT                   Laenge;
    BYTE                     PaketTyp;

    /* Ist Bit MOD128 gesetzt */
    if ((X25Msg[0] & X25B_BitMod128) == X25B_BitMod128)
    {
        /* Modulo128 wird nicht untersttzt. L„nge auf gelesenes begrenzen. */
        /* Der Scanner soll sp„ter eine Diagnose erstellen. */
        /* Der Interrupthandler soll folgende Octets ignorieren */
        return SchonGelesen;
    }
    PaketTyp = (BYTE) (X25Msg[2] & 0xff);
    if ((PaketTyp & X25B_DataId) == 0)
    {
        PaketTyp = X25C_Data;
    }
    switch (PaketTyp & X25B_RrRnrRej)
    {
        case X25C_Data :
        case X25C_Rej :
        case X25C_Rr :
        case X25C_Rnr :
            return ((X25Msg[0] & X25B_BitMod8) == 0)
                   ? 4 : X25CSc_MinPaketSize;
    }
    switch (PaketTyp)
    {
        case X25C_RestartConf :
        case X25C_ClearConf :
        case X25C_ResetConf :
            return X25CSc_MinPaketSize;
        case X25C_CallReq_IncomingCall :
        case X25C_CallConnectedAccepted :
            Laenge = ( X25MSc_LowNibble(X25Msg[3])
                       + X25MSc_HighNibble(X25Msg[3]) + 1
                     ) >> 1;
            Laenge += X25Msg[4 + Laenge] + 5 + 128;
            if (Laenge > (3 + 31 + 64 + 128))
            {
                Laenge = 3 + 31 + 64 + 128;
            }
            return Laenge;
        case X25C_ClearReqInd :
            Laenge = ( X25MSc_LowNibble(X25Msg[5])
                       + X25MSc_HighNibble(X25Msg[5]) + 1
                     ) >> 1;
            Laenge += X25Msg[6 + Laenge] + 7 + 128;
            if (Laenge > (5 + 31 + 64 + 128))
            {
                Laenge = 5 + 31 + 64 + 128;
            }
            return Laenge;
        case X25C_RestartReqInd :
        case X25C_ResetReqInd :
            return 5;
        case X25C_Diagnostic :
            return 7;
    }
    return SchonGelesen;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static int X25Sc_NextOctet(void)
{
    if (X25VSc_pNextByte >= X25VSc_pPaketLength)
    {
        return X25CSc_NextOctectMissing;
    }
    return (int) X25VSc_pQuellBuffer[X25VSc_pNextByte++];
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadModuloLBitDBitChannelNumbers(void)
{
    int                      Octet;
    X25TBu_Lgcn              Lgcn;

    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        X25VSc_pScanError = X25CBu_PaketTooShortDiag;
        return;
    }
    X25VSc_pFormatMod8 = (Octet & X25B_BitMod8) == X25B_BitMod8;
    if ( (! X25VSc_pFormatMod8)
       || ( ((Octet & 0xf0) & (~ (X25B_BitL | X25B_BitQ | X25B_BitD)))
            != X25B_BitMod8
          )
       )
    {
        X25VSc_pScanError = X25CBu_PaketTypInvalidDiag;
        return;
    }
    Lgcn = (BYTE) X25MSc_LowNibble(Octet);
    X25VSc_pLBitSet = (Octet & X25B_BitL) == X25B_BitL;
    X25VSc_pDBitSet = (Octet & X25B_BitD) == X25B_BitD;
    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        X25VSc_pScanError = X25CBu_PaketTooShortDiag;
        return;
    }
    X25VSc_pChannelNumber = X25MSc_KonvertToChannelNumber(Octet, Lgcn);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadTypSeqNumbersMBit(void)
{
    int                      Octet;
    BYTE                     PaketTyp;

    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        X25VSc_pScanError = X25CBu_UnidentifiablePaketDiag;
        return;
    }
    PaketTyp = (BYTE) (Octet & 0xff);
    if ((PaketTyp & X25B_DataId) == 0)
    {
        PaketTyp = X25C_Data;
    }
    switch (PaketTyp & X25B_RrRnrRej)
    {
        case X25C_Data :
            X25VSc_pSendSeqNo = (BYTE) (X25MSc_LowNibble(Octet) >> 1);
            /* Wird behandelt wie X25C_Rr, ... */
        case X25C_Rr :
        case X25C_Rnr :
        case X25C_Rej :
            PaketTyp &= X25B_RrRnrRej;
            X25VSc_pReceSeqNo = (BYTE) (Octet >> 5);
            /* Falls X25C_Data, Teste MBit */
            X25VSc_pMBitSet = (BYTE) (Octet & X25B_BitM) == X25B_BitM;
            break;
    }
    X25VSc_pPaketTyp = (X25T_PaketTyp) PaketTyp;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadDiagnosticCode(void)
{
    int                      Octet;

    Octet = X25Sc_NextOctet();
    if (Octet != X25CSc_NextOctectMissing)
    {
        X25VSc_pDiagnostic.Diag = (BYTE) Octet;
        return;
    }
    if (X25VSc_pPaketTyp == X25C_Diagnostic)
    {
        X25VSc_pScanError = X25CBu_PaketTooShortDiag;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadDiagExplanation(void)
{
    int                      Index;
    int                      Octet;

    for (Index = 0; Index < X25CSc_DiagnosticExplLength; Index++)
    {
        Octet = X25Sc_NextOctet();
        if (Octet == X25CSc_NextOctectMissing)
        {
           break;
        }
        X25VSc_pDiagnostic.Explanation[Index] = (BYTE) Octet;
    }
    X25VSc_pDiagnostic.LengthExplanation = (BYTE) Index;
}

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadAddressField(void)
{
    USHORT                   CallingLength;
    USHORT                   CalledLength;
    int                      Octet;
    char                     *NextByte;
    USHORT                   Index;
    BOOL                     HighBcd;

    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        return;
    }
    CalledLength = X25MSc_LowNibble(Octet);
    CallingLength = X25MSc_HighNibble(Octet);
    NextByte = X25VSc_pCalledAddr;
    HighBcd = TRUE;
    for (Index = 0; Index < (CalledLength + CallingLength); Index++)
    {
        if (Index == CalledLength)
        {
            *NextByte = '\0';
            NextByte = X25VSc_pCallingAddr;
        }
        if (HighBcd)
        {
            Octet = X25Sc_NextOctet();
            if (Octet == X25CSc_NextOctectMissing)
            {
                X25VSc_pScanError = X25CBu_PaketTooShortDiag;
                return;
            }
            *(NextByte++) = X25MSc_BcdToChar(X25MSc_HighNibble(Octet));
            HighBcd = FALSE;
        }
        else
        {
            *(NextByte++) = X25MSc_BcdToChar(X25MSc_LowNibble(Octet));
            HighBcd = TRUE;
        }
    }
    *NextByte = '\0';
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT X25Sc_FacilityPaketSize(void)
{
    int                      Octet;

    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        X25VSc_pScanError = X25CBu_PaketTooShortDiag;
        return 0;
    }
    if ((Octet < 0x04) || (Octet > 0x0c))
    {
        X25VSc_pScanError = X25CBu_FacilityParamNotAllowedDiag;
        return 0;
    }
    return 1 << Octet;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT X25Sc_FacilityWindowSize(void)
{
    int                      Octet;

    Octet = X25Sc_NextOctet();
    if (Octet == X25CSc_NextOctectMissing)
    {
        X25VSc_pScanError = X25CBu_PaketTooShortDiag;
        return 0;
    }
    if ((Octet < 1) || (Octet > 7))
    {
        X25VSc_pScanError = X25CBu_FacilityParamNotAllowedDiag;
        return 0;
    }
    return (Octet & 0x7f);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_DecodeFacilities(void)
{
    int                      FacilityTyp;
    int                      Index;
    int                      CountOctects;

    Index = 0;
    X25VSc_pFacility.Indication = X25B_FacilityNoIndication;
    while ( (((USHORT) Index) < X25VSc_pFacility.Length)
            && (X25VSc_pScanError == X25CSc_Okay)
          )
    {
        FacilityTyp = X25Sc_NextOctet();
        if (FacilityTyp == X25CSc_NextOctectMissing)
        {
            X25VSc_pScanError = X25CBu_FacilityCodeDiag;
            return;
        }
        switch (FacilityTyp)
        {
            case X25B_FacilityCodePaketSize :
                X25VSc_pFacility.Indication  = (X25T_FacilityIndication)
                                               ( X25VSc_pFacility.Indication
                                                 | X25B_FacilityPaketSize
                                               );
                X25VSc_pFacility.TxPaketSize = X25Sc_FacilityPaketSize();
                X25VSc_pFacility.RxPaketSize = X25Sc_FacilityPaketSize();
                Index += X25CSc_FacilitySize;
                continue;
            case X25B_FacilityCodeWindowSize :
                X25VSc_pFacility.Indication   = (X25T_FacilityIndication)
                                                ( X25VSc_pFacility.Indication
                                                  | X25B_FacilityWindowSize
                                                );
                X25VSc_pFacility.TxWindowSize = (BYTE)
                                                X25Sc_FacilityWindowSize();
                X25VSc_pFacility.RxWindowSize = (BYTE)
                                                X25Sc_FacilityWindowSize();
                Index += X25CSc_FacilitySize;
                continue;
            default :
                /* Index fr FacilityTyp weiter */
                Index++;
                switch (FacilityTyp & X25B_FacilityClassMask)
                {
                    default:
                        /* Nur für Compiler, kann nicht auftreten */
                        assert(0);
                        /* Kein break, weiter mit X25B_FacilityClassA */
                    case X25B_FacilityClassA :
                        /* Index fr FacilityTyp "1 Byte more" weiter */
                        CountOctects = 1;
                        break;
                    case X25B_FacilityClassB :
                        /* Index fr FacilityTyp "2 Byte more" weiter */
                        CountOctects = 2;
                        break;
                    case X25B_FacilityClassC :
                        /* Index fr FacilityTyp "3 Byte more" weiter */
                        CountOctects = 3;
                        break;
                    case X25B_FacilityClassD :
                        CountOctects = X25Sc_NextOctet();
                        /* Index fr FacilityTyp "D 1 Byte L„nge" weiter */
                        Index++;
                        if (CountOctects == X25CSc_NextOctectMissing)
                        {
                            X25VSc_pScanError = X25CBu_FacilityCodeDiag;
                            return;
                        }
                        break;
                }
                /* Index fr die Nutzdaten zu den FacilityTypen weiter */
                Index += CountOctects;
                /* Index zeigt HINTER das letzte gelesene Zeichen */
                /* ===> am Ende hinter das letzte Zeichen */
                if (((USHORT) Index) > (X25VSc_pFacility.Length + 1))
                {
                    X25VSc_pScanError = X25CBu_FacilityToShortDiag;
                }
                X25VSc_pNextByte += CountOctects;
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadFacilityField(void)
{
    int                      Laenge;

    Laenge = X25Sc_NextOctet();
    if (Laenge == X25CSc_NextOctectMissing)
    {
        return;
    }
    X25VSc_pFacility.Length = Laenge;
    X25Sc_DecodeFacilities();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Sc_ReadUserDataField(void)
{
    USHORT                   Index;
    int                      Octet;

    for (Index = 0; Index < X25CSc_UserDataLen; Index++)
    {
        Octet = X25Sc_NextOctet();
        if (Octet == X25CSc_NextOctectMissing)
        {
           break;
        }
        X25VSc_pUserData[Index] = (BYTE) Octet;
    }
    X25VSc_pUserDataLength = Index;
}
/*---------------------------------------------------------------------------*\
 *
\*---------------------------------------------------------------------------*/
X25TSc_Result X25Sc_Paket
              ( X25TSc_Paket *Paket,
                BYTE         *QuellBuffer,
                USHORT       PaketLaenge
              )
{
    int                      CauseCode;

    X25_Paket = Paket;
    X25Sc_InitPaket(X25_Paket);
    X25VSc_pScanError = X25CSc_Okay;
    X25VSc_pPaketLength = PaketLaenge;
    X25VSc_pQuellBuffer = QuellBuffer;
    X25Sc_ReadModuloLBitDBitChannelNumbers();
    if (X25VSc_pScanError != X25CSc_Okay)
    {
        return X25VSc_pScanError;
    }
    X25Sc_ReadTypSeqNumbersMBit();
    if (X25VSc_pScanError != X25CSc_Okay)
    {
        return X25VSc_pScanError;
    }
    switch (X25VSc_pPaketTyp)
    {
        case X25C_RestartReqInd :
        case X25C_ResetReqInd :
        case X25C_ClearReqInd :
            CauseCode = X25Sc_NextOctet();
            if (CauseCode == X25CSc_NextOctectMissing)
            {
                X25VSc_pScanError = X25CBu_PaketTooShortDiag;
                return X25VSc_pScanError;
            }
            X25VSc_pDiagnostic.CauseCode = (BYTE) CauseCode;
            X25Sc_ReadDiagnosticCode();
            if (X25VSc_pScanError != X25CSc_Okay)
            {
                return X25VSc_pScanError;
            }
            if (X25VSc_pPaketTyp != X25C_ClearReqInd)
            {
                break;
            }
            if (X25VSc_pNextByte == X25VSc_pPaketLength)
            {
                break;
            }
            /* Wird behandelt wie <X25C_CallReq_IncomingCall> */
        case X25C_CallReq_IncomingCall :
            #if ! defined(PLEIN)
            /* Nur sollange, wie der Fehler 10 01 0b 00 02 noch in den */
            /* AVM-Treibern existiert. Dadurch kann dieser Treiber auch */
            /* mit dem fehlerhaften AVM-Treiber arbeiten */
            if ((PaketLaenge == 5) && (QuellBuffer[4] != 0x00))
               {
               X25VSc_pQuellBuffer[5] = X25VSc_pQuellBuffer[4];
               X25VSc_pQuellBuffer[4] = (BYTE) 0x00;
               X25VSc_pPaketLength++;
               }
            #endif /* ! defined(PLEIN) */
            /* Wird behandelt wie X25C_CallConnectedAccepted */
        case X25C_CallConnectedAccepted :
            X25Sc_ReadAddressField();
            if (X25VSc_pScanError != X25CSc_Okay)
            {
                return X25VSc_pScanError;
            }
            X25Sc_ReadFacilityField();
            if (X25VSc_pScanError != X25CSc_Okay)
            {
                return X25VSc_pScanError;
            }
            X25Sc_ReadUserDataField();
            break;
        case X25C_Diagnostic :
            X25Sc_ReadDiagnosticCode();
            if (X25VSc_pScanError != X25CSc_Okay)
            {
                return X25VSc_pScanError;
            }
            X25Sc_ReadDiagExplanation();
            break;
    }
    if (X25VSc_pNextByte < X25VSc_pPaketLength)
    {
        X25VSc_pScanError = X25CBu_PaketTooLongDiag;
    }
    return X25VSc_pScanError;
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25SCAN_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
