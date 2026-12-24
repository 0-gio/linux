/*---------------------------------------------------------------------------*\

 * $Id: x25_buil.c 1.14 2006/02/16 18:00:43Z strevisany Exp $

 * $Log: x25_buil.c $
 * Revision 1.14  2006/02/16 18:00:43Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.13  2004/04/27 12:38:26Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.12  2001/01/23 10:18:11Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.11  2000/03/10 13:38:20Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.10  1999/03/11 10:02:50Z  HJOrtmann
 * - HJO: Compilerspezifische Optimierungen entfernt
 * Revision 1.9  1999/03/02 13:02:13  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.8  1999/02/04 15:09:43  DFriedel
 * - Diego: keine Optimierungen im Debug-Fall, sonst kann Soft-ICE nicht
 *                  debuggen
 * Revision 1.7  1998/01/16 15:25:40  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.6  1997/12/19 11:41:29  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.5  1997/06/03 14:25:00  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.4  1997/01/30 15:00:03  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.3  1996/12/16 14:44:39  HJORTMANN
 * - HJO/MP: Zugriff auf nicht existierende Variable entfernt
 * Revision 1.2  1996/09/09 10:48:47  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/03/08 16:22:10  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Globale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_buil.h"
#include "x25_rmac.h"
#include "x25_send.h"
#include "bdata.h"
#include "bitmacro.h"
/*-------------------------------------------------------------------------*\
 * Zeiger auf das zuletzt vom Builder gepackte Frame (das ggf. schon nicht
 * mehr existiert)
\*-------------------------------------------------------------------------*/
X25TBu_Buffer                *X25Bu_Buffer;
/*-------------------------------------------------------------------------*\
 * Mapping der gescannten Flaginformationen aus der X25 nach CAPI
\*-------------------------------------------------------------------------*/
USHORT X25Bu_ConvertScannedToCapiFlags(void)
{
    USHORT                   CapiFlags;

    ClearAllBits(CapiFlags);
    if (X25VSc_QBitSet)
    {
        SetBits(CapiFlags, X25BBu_CapiFlagForQBit);
    }
    if (X25VSc_DBitSet)
    {
        SetBits(CapiFlags, X25BBu_CapiFlagForDBit);
    }
    if (X25VSc_MBitSet)
    {
        SetBits(CapiFlags, X25BBu_CapiFlagForMBit);
    }
    return CapiFlags;
}
/*-------------------------------------------------------------------------*\
 * Mapping von CAPI -> interne X25-Darstellung
\*-------------------------------------------------------------------------*/
static void X25Bu_ConvertCapiToX25Flags
       ( BYTE                *Buffer,
         USHORT              CapiFlags
       )
{
    if (IsAnyBit1(CapiFlags, X25BBu_CapiFlagForQBit))
    {
        SetBits(Buffer[0], X25B_BitQ);
    }
    if (IsAnyBit1(CapiFlags, X25BBu_CapiFlagForDBit))
    {
        SetBits(Buffer[0], X25B_BitD);
    }
    if (IsAnyBit1(CapiFlags, X25BBu_CapiFlagForMBit))
    {
        SetBits(Buffer[2], X25B_BitM);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Bu_Header
     ( BYTE                  *Buffer,
       X25TBu_ChannelNumber  ChannelNumber
     )
{
    *Buffer++ = (BYTE)
                ( X25B_No_QDL_Bits | ((ChannelNumber >> 8) & 0x0f)
                  | X25B_BitMod8
                );
    *Buffer = (BYTE) (ChannelNumber & 0xff);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Bu_HeaderPaket
     ( BYTE                  *Buffer,
       BYTE                  PaketTyp,
       X25TBu_ChannelNumber  ChannelNumber
     )
{
    X25Bu_Header(Buffer, ChannelNumber);
    Buffer[2] = PaketTyp;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BYTE *X25Bu_CauseDiagnostic
       (BYTE                 *Buffer)
{
    *Buffer++ = '\0';
    *Buffer++ = X25VSd_Diag;
    return Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr DIAGNOSE
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_Diagnostic
              (BYTE          Diagnostic)
{
    register X25TBu_Buffer   *X25Bu_Buffer;

    X25Bu_Buffer = X25MBu_Malloc(X25CSc_MinPaketSize + X25CSc_DiagnosticSize);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket(X25VBu_Msg, X25C_Diagnostic, X25CRm_ChannelNumber);
    X25VBu_Msg[X25CSc_MinPaketSize] = Diagnostic;
    X25VBu_MsgLength = X25CSc_MinPaketSize + X25CSc_DiagnosticSize;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr X25C_CallReq_IncomingCall und X25C_CallAcceptedConnected
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_AllCall(void)
{
    register BYTE            *NextOctet;
    USHORT                   PaketLaenge;
    register X25TBu_Buffer   *X25Bu_Buffer;

    /* Erstmal davon ausgehen, da· Ncpi vorhanden. */
    PaketLaenge = X25CSc_MinPaketSize + X25VPm_CapiNcpiLen;
    if (X25VPm_CapiNcpiLen == 0)
    {
        /* Kein Ncpi, also mu· minimaler Ncpi mit 00 00 erzeugt werden. */
        PaketLaenge += X25CSc_AdressLengthByteSize
                       + X25CSc_FacilityLenByteSize;
    }
    X25Bu_Buffer = X25MBu_Malloc(PaketLaenge);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket(X25VBu_Msg, (BYTE) X25VSd_Cmd, X25VPm_ChannelNumber);
    NextOctet = &X25VBu_Msg[X25CSc_MinPaketSize];
    if (X25VPm_CapiNcpi != NULL)
    {
        /* AnhÑngen des Ncpi's. Achtung, die ersten X25CSc_MinPaketSize,  */
        /* bilden einen X25-Kopf und dÅrfen nicht kopiert werden. */
        memcpy( NextOctet, &X25VPm_CapiNcpi[X25CSc_MinPaketSize],
                X25VPm_CapiNcpiLen
              );
    }
    else
    {
        /* Keine Adresse */
        *NextOctet++ = (BYTE) 0;
        /* Keine Facilitys */
        *NextOctet = (BYTE) 0;
        PaketLaenge = X25CSc_MinPaketSize + X25CSc_AdressLengthByteSize
                      + X25CSc_FacilityLenByteSize;
    }
    X25VBu_MsgLength = PaketLaenge;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr RESET_REQ/RESET_IND
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_ResetRequest(void)
{
    register X25TBu_Buffer   *X25Bu_Buffer;
    USHORT                   PaketLaenge;

    PaketLaenge = X25CSc_MinPaketSize + X25CSc_CauseSize
                  + X25CSc_DiagnosticSize;
    if ( (X25VSd_Diag == X25CBu_InternMsg_UseNcpi)
         || (X25VPm_CapiNcpiLen == 0)
       )
    {
        X25VSd_Diag = X25CBu_NoMoreInfoDiag;
    }
    else
    {
        PaketLaenge = X25CSc_MinPaketSize + X25VPm_CapiNcpiLen;
    }
    X25Bu_Buffer = X25MBu_Malloc(PaketLaenge);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket(X25VBu_Msg, (BYTE) X25VSd_Cmd, X25VPm_ChannelNumber);
    if (X25VSd_Diag == X25CBu_InternMsg_UseNcpi)
    {
        memcpy( &X25VBu_Msg[X25CSc_MinPaketSize],
                &X25VPm_CapiNcpi[X25CSc_MinPaketSize], X25VPm_CapiNcpiLen
              );
    }
    else
    {
        (void) X25Bu_CauseDiagnostic(&X25VBu_Msg[X25CSc_MinPaketSize]);
    }
    X25VBu_MsgLength = PaketLaenge;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr RESTART_REQ/RESTART_IND
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_RestartRequest(void)
{
    register X25TBu_Buffer   *X25Bu_Buffer;

    X25Bu_Buffer = X25MBu_Malloc( X25CSc_MinPaketSize + X25CSc_CauseSize
                                  + X25CSc_DiagnosticSize
                                );
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket(X25VBu_Msg, (BYTE) X25VSd_Cmd, X25CRm_ChannelNumber);
    (void) X25Bu_CauseDiagnostic(&X25VBu_Msg[X25CSc_MinPaketSize]);
    X25VBu_MsgLength = X25CSc_MinPaketSize + X25CSc_CauseSize
                      + X25CSc_DiagnosticSize;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr CLEAR_REQ/CLEAR_IND
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_ClearRequest(void)
{
    USHORT                   PaketLaenge;
    register X25TBu_Buffer   *X25Bu_Buffer;

    PaketLaenge = X25CSc_MinPaketSize + X25CSc_CauseSize
                  + X25CSc_DiagnosticSize;
    X25Bu_Buffer = X25MBu_Malloc(PaketLaenge);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket(X25VBu_Msg, X25C_ClearReqInd, X25VPm_ChannelNumber);
    X25Bu_CauseDiagnostic(&X25VBu_Msg[X25CSc_MinPaketSize]);
    X25VBu_MsgLength = PaketLaenge;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr RESTART_CONF und CLEAR_CONF
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_Confirmation(void)
{
    register X25TBu_Buffer   *X25Bu_Buffer;

    X25Bu_Buffer = X25MBu_Malloc(X25CSc_MinPaketSize);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_HeaderPaket
    ( X25VBu_Msg, (BYTE) X25VSd_Cmd,
      (X25VSd_Cmd == X25C_ClearConf)
      ? X25VPm_ChannelNumber : X25CRm_ChannelNumber
    );
    X25VBu_MsgLength = X25CSc_MinPaketSize;
    return X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * ZustÑndig fÅr DATA
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Bu_DataPaket(void)
{
    register X25TBu_Buffer   *X25Bu_Buffer;

    X25Bu_Buffer = X25MBu_Malloc(X25CSc_MinPaketSize);
    if (X25Bu_Buffer == NULL)
    {
        return NULL;
    }
    X25Bu_Header(X25VBu_Msg, X25VPm_ChannelNumber);
    X25VBu_Msg[2] = (BYTE)
                   (((X25VDm_PrSeqNo << 5) | ((X25VDm_PsSeqNo << 1))) & 0xfe);
    X25Bu_ConvertCapiToX25Flags(X25VBu_Msg, BDATA_GetFlagsTx(X25VSd_BData));
    X25VBu_MsgLength = X25CSc_MinPaketSize;
    return X25Bu_Buffer;
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25BUILD_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
