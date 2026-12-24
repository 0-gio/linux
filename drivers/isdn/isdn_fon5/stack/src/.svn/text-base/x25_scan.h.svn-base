/*---------------------------------------------------------------------------*\

 * $Id: x25_scan.h 1.6 2000/03/10 13:38:23Z HJOrtmann Exp $

 * $Log: x25_scan.h $
 * Revision 1.6  2000/03/10 13:38:23Z  HJOrtmann
 * - MP: X.25 mit Unterstützung Kanalnummern 0..4095 incl. PVC
 * Revision 1.5  1999/05/04 13:20:08Z  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.4  1999/03/01 16:36:57  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1997/06/03 14:25:14  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.2  1996/09/18 15:05:10  HJORTMANN
 * - HJO/MP: Namensgebung besser: Nibble statt Byte fr 4 bit...
 * Revision 1.1  1996/03/08 16:22:20  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* Sc steht fr Scanner */

#ifndef _X25SC_H_
#define _X25SC_H_

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "x25_base.h"
#include "x25_buil.h"
/*-------------------------------------------------------------------------*\
 * Maskenfunktionen fr das low/high-Nibble eines Bytes
\*-------------------------------------------------------------------------*/
#define X25MSc_LowNibble(Wert)      (Wert & 0x0f)
#define X25MSc_HighNibble(Wert)     (Wert >> 4)
/*-------------------------------------------------------------------------*\
 * Konvertierungsmakros Bcd <-> Char
\*-------------------------------------------------------------------------*/
#define X25MSc_BcdToChar(BcdZahl)   ((char) (((BcdZahl) & 0x0f) + '0'))
/*-------------------------------------------------------------------------*\
 * Buffergrenzen in Bytes
\*-------------------------------------------------------------------------*/
#define X25CSc_UserDataLen          128
#define X25CSc_AdressLength         (15 + 1)
#define X25CSc_AdressLengthByteSize 1
#define X25CSc_CauseSize            1
#define X25CSc_DiagnosticSize       1
#define X25CSc_DiagnosticExplLength 3
#define X25CSc_MinPaketSize         3
#define X25CSc_FacilityLenByteSize  1
#define X25CSc_FacilitySize         3
/*-------------------------------------------------------------------------*\
 * Der empfangene Ncpi wird im Format eines Default-Pascalstrings
 * gespeichert. Daher ergibt sich folgende maximale NettoL„nge.
\*-------------------------------------------------------------------------*/
#define X25CSc_PascalStringLength    255
#define X25CSc_NcpiOffsetTotalLength 0
#define X25CSc_NcpiOffsetDBitUsage   1
#define X25CSc_NcpiOffsetLgcn        2
#define X25CSc_NcpiOffsetLcnNr       3
#define X25CSc_NcpiOffsetTransfer    4
/*-------------------------------------------------------------------------*\
 * Returnwerte des X25Scanners und X25Builders
\*-------------------------------------------------------------------------*/
#define X25CSc_NextOctectMissing -1
#define X25CSc_Okay              0
typedef BYTE                 X25TSc_Result;
/*-------------------------------------------------------------------------*\
 * Interne Darstellung der Adressinfo
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Startadresse der CallingStringAdresse */
    char                     Called[X25CSc_AdressLength];
    /* Startadresse der CalledStringAdresse */
    char                     Calling[X25CSc_AdressLength];
} X25TSc_Address;
/*-------------------------------------------------------------------------*\
 * Alles was mit Diagnosen und Fehlerwerten zutun hat.
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Cause Code i.d.R. Begrndungen fr Aktionen*/
    BYTE                     CauseCode;
    /* Diagnose */
    BYTE                     Diag;
    /* Empfangene L„nge der Explanation im Diagnostic-Telex */
    BYTE                     LengthExplanation;
    /* Explanation im Diagnostic-Telex */
    BYTE                     Explanation[X25CSc_DiagnosticExplLength];
} X25TSc_Diagnose;
/*-------------------------------------------------------------------------*\
 * Sequenznummern
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* ReceiveSequenzNumber im Paket */
    BYTE                     Receive;
    /* SendSequenzNumber im Paket */
    BYTE                     Send;
} X25TSc_SeqNrNs;
/*-------------------------------------------------------------------------*\
 * Interne Information, welche nur w„hrend des Scanvorganges gltig sind.
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Intern: Welches Byte ist das n„chste Byte beim scannen */
    USHORT                   NextByte;
    /* Intern: Zeiger auf dem empfangenen Buffer, der zu scannen */
    BYTE                     *QuellBuffer;
} X25TSc_Intern;
/*-------------------------------------------------------------------------*\
 * Ergebnis eines Scanvorganges.
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Ergebnis des Scanvorganges */
    X25TSc_Result            ScanError;
    /* Welches X25-Paket wurde empfangen */
    X25T_PaketTyp            PaketTyp;
    /* L„nge des gesamten Paketes */
    USHORT                   PaketLength;
    /* TRUE -> L-Bit im Header-Feld gesetzt */
    BOOL                     LBitSet;
    /* TRUE -> D-Bit im Header-Feld gesetzt */
    BOOL                     DBitSet;
    /* TRUE -> M-Bit im Pakettyp-Feld gesetzt */
    BOOL                     MBitSet;
    /* Identifikation der logischen Kan„le */
    X25TBu_ChannelNumber     ChannelNumber;
    /* Paketformat (Mod 8 oder Mod128) */
    BOOL                     FormatMod8;
    /* Receive und Send Sequenznummern */
    X25TSc_SeqNrNs           SeqNo;
    /* Informationen ber die Adressen */
    X25TSc_Address           Address;
    /* Das Facility-Feld */
    X25T_Facility            Facility;
    /* Diagnosen und Fehlerwerte */
    X25TSc_Diagnose          Diagnostic;
    /* Tats„chliche L„nge des UserDataField */
    USHORT                   UserDataLength;
    /* UserDataField mit L„nge = Paket Size. Nicht mit den Iframes */
    /* verwechseln */
    BYTE                     UserData[X25CSc_UserDataLen];
    /* Interne Informationen */
    X25TSc_Intern            Intern;
} X25TSc_Paket;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25VSc_ScanError         X25Pm_ScanPaket.ScanError
#define X25VSc_PaketTyp          X25Pm_ScanPaket.PaketTyp
#define X25VSc_PaketLength       X25Pm_ScanPaket.PaketLength
#define X25VSc_LBitSet           X25Pm_ScanPaket.LBitSet
#define X25VSc_QBitSet           X25Pm_ScanPaket.LBitSet
#define X25VSc_DBitSet           X25Pm_ScanPaket.DBitSet
#define X25VSc_MBitSet           X25Pm_ScanPaket.MBitSet
#define X25VSc_ChannelNumber     X25Pm_ScanPaket.ChannelNumber
#define X25VSc_FormatMod8        X25Pm_ScanPaket.FormatMod8
#define X25VSc_PrSeqNo           X25Pm_ScanPaket.SeqNo.Receive
#define X25VSc_PsSeqNo           X25Pm_ScanPaket.SeqNo.Send
#define X25VSc_CalledAddr        X25Pm_ScanPaket.Address.Called
#define X25VSc_CallingAddr       X25Pm_ScanPaket.Address.Calling
#define X25VSc_Facility          X25Pm_ScanPaket.Facility
#define X25VSc_Diagnostic        X25Pm_ScanPaket.Diagnostic
#define X25VSc_DiagField         X25Pm_ScanPaket.Diagnostic.Diag
#define X25VSc_UserDataLength    X25Pm_ScanPaket.UserDataLength
#define X25VSc_UserData          X25Pm_ScanPaket.UserData
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define X25VSc_pScanError        X25_Paket->ScanError
#define X25VSc_pPaketTyp         X25_Paket->PaketTyp
#define X25VSc_pPaketLength      X25_Paket->PaketLength
#define X25VSc_pLBitSet          X25_Paket->LBitSet
#define X25VSc_pDBitSet          X25_Paket->DBitSet
#define X25VSc_pMBitSet          X25_Paket->MBitSet
#define X25VSc_pChannelNumber    X25_Paket->ChannelNumber
#define X25VSc_pFormatMod8       X25_Paket->FormatMod8
#define X25VSc_pReceSeqNo        X25_Paket->SeqNo.Receive
#define X25VSc_pSendSeqNo        X25_Paket->SeqNo.Send
#define X25VSc_pCalledAddr       X25_Paket->Address.Called
#define X25VSc_pCallingAddr      X25_Paket->Address.Calling
#define X25VSc_pFacility         X25_Paket->Facility
#define X25VSc_pDiagnostic       X25_Paket->Diagnostic
#define X25VSc_pUserDataLength   X25_Paket->UserDataLength
#define X25VSc_pUserData         X25_Paket->UserData
#define X25VSc_pNextByte         X25_Paket->Intern.NextByte
#define X25VSc_pQuellBuffer      X25_Paket->Intern.QuellBuffer
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern X25TSc_Result X25Sc_Paket
       ( X25TSc_Paket       *Result,
         BYTE                *QuellBuffer,
         USHORT              PaketLaenge
       );
/*-------------------------------------------------------------------------*/
extern USHORT X25Sc_GetHeaderLen
       ( BYTE __far          *X25Msg,
         USHORT              SchonGelesen
       );
/*-------------------------------------------------------------------------*/
#define X25MSc_ScanPaket(Result, Quelle, Laenge) \
        X25Sc_Paket(Result, (BYTE *) Quelle, Laenge)
/*-------------------------------------------------------------------------*/
#define X25MSc_NoDataFrame(Header) ((BYTE) (Header[2] & X25B_DataId))
/*-------------------------------------------------------------------------*/
#define X25MSc_GetPsSeqNo(Header)  ((BYTE) ((Header[2] >> 1) & 0x07))
/*-------------------------------------------------------------------------*/
#define X25MSc_LcnFromBuffer(Data) \
        ((X25TBu_ChannelNumber) (Data[1]))
/*------------------------------------------------------------------------*/
#define X25MSc_LgcnFromBuffer(Data) \
        ((X25TBu_Lgcn) ((Data[0]) & 0x0f))
/*------------------------------------------------------------------------*/
#define X25MSc_KonvertToChannelNumber(Lcn, Lgcn) \
        (X25TBu_ChannelNumber) (Lcn | (((X25TBu_ChannelNumber) Lgcn) << 8))

#endif /* X25 */

#endif /* _X25SC_H_ */
