/*-------------------------------------------------------------------------*\
 *
 * $Id: mdebug.c 1.47 2005/02/08 16:08:23Z MPlein Exp $
 *
 * $Log: mdebug.c $
 * Revision 1.47  2005/02/08 16:08:23Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.46  2004/10/15 08:45:32Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.45  2004/08/17 10:36:49Z  MPlein
 * -MP: Include
 * Revision 1.44  2004/08/17 10:18:46Z  MPlein
 * -MP: Debug
 * Revision 1.43  2004/08/04 12:59:43Z  MPlein
 * -MP: Debug CrFreeReq
 * Revision 1.42  2004/08/04 11:38:09Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.41  2004/08/02 09:37:59Z  MPlein
 * -MP: Debug X25 NoData
 * Revision 1.40  2004/07/29 13:38:25Z  MPlein
 * -MP: Konstantenumbenennung & debug
 * Revision 1.39  2004/07/28 14:45:08Z  NPansch
 * -NP/MP: Debug && SelectNonBMachine wegen Assert ge‰ndert
 * Revision 1.38  2004/06/17 07:56:23Z  strevisany
 * Defines bereinigt
 * Revision 1.37  2004/06/02 07:51:03Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.36  2004/05/26 11:48:13Z  MPlein
 * -MP: Kosmetik
 * Revision 1.35  2004/05/26 08:13:53Z  broesicke
 * Revision 1.34  2004/04/27 12:38:27Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.33  2003/11/04 09:23:28Z  Mplein
 * -MP: Debugausgaben
 * Revision 1.32  2003/03/19 10:55:47Z  Mplein
 * -MP: Debug mit Daten global an/abschaltbar
 * Revision 1.31  2002/11/21 10:42:24Z  Mplein
 * -MP: Bei Passiv muﬂ irgendwo der Debugbuffer angelegt werden
 * Revision 1.30  2002/11/18 13:15:22Z  Mplein
 * -MP: Zeilennummer nach Idle/Busy dekodieren
 * Revision 1.29  2002/05/14 12:04:14Z  MPlein
 * -MP: MDebug: ManuiInd-Debugs f¸r Releasevarianten
 * Revision 1.28  2002/01/31 13:51:16Z  mplein
 * -MP: Speichertest f¸r T1
 * Revision 1.27  2002/01/17 12:17:53Z  mplein
 * -MP: Mˆglichkeit ¸ber eine bestimmte Telefonnummer in das
 *      Treibergeschehen einzugreifen
 * Revision 1.26  2001/10/22 09:42:22Z  strevisany
 * -ST: Warning weg
 * Revision 1.25  2001/08/30 10:25:41Z  mplein
 * -MP: Postdebug (ohne Post) f¸r C_Passiv therotisch mˆglich
 * Revision 1.24  2001/07/18 09:40:55Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.23  2001/05/08 15:37:11Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.22  2001/01/31 14:47:53Z  mplein
 * -MP: Postdebugger nur, wenn selbes T4-File erneut geladen.
 * Revision 1.21  2001/01/23 10:18:10Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.20  2000/08/24 11:20:33Z  HJOrtmann
 * - MP: mdebugs
 * Revision 1.19  2000/07/10 14:22:53Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.18  2000/03/27 10:44:50Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (process.h)
 * Revision 1.17  2000/02/02 15:02:36Z  HJOrtmann
 * - MP: Flaggen et al
 * Revision 1.16  1999/11/22 16:37:22Z  HJOrtmann
 * - MP: MPs ƒnderungen
 * Revision 1.15  1999/09/06 13:10:50Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.14  1999/05/04 13:20:04  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.13  1999/03/30 12:22:26  HJOrtmann
 * - MP: magic...
 * Revision 1.12  1999/03/02 13:02:11  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.11  1999/02/09 08:51:49  HJOrtmann
 * - MP: magic debugging...
 * Revision 1.10  1999/01/22 12:40:47  HJOrtmann
 * - MP: er will's so...
 * Revision 1.9  1998/12/09 15:33:16  HJOrtmann
 * - HJO/MP: oW (ohne Worte)
 * Revision 1.8  1998/11/25 10:55:25  HJOrtmann
 * - MP: V.120
 * Revision 1.7  1998/11/20 12:06:38  HJOrtmann
 * - MP: Timer und X.25 special
 * Revision 1.6  1998/11/18 12:08:33  HJOrtmann
 * - HJO/MaPom: #ifdef X.31 vergessen
 * Revision 1.5  1998/11/11 16:14:18  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.4  1998/04/20 12:07:04  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.3  1998/03/31 12:42:33  HJOrtmann
 * - MP: KVP
 * Revision 1.2  1998/03/02 17:15:20  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.1  1998/01/16 14:10:40  HJOrtmann
 * Initial revision
 *
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include <stdarg.h>
#include "mdebug.h"
#include "b2_scan.h"
#include "x25_rmac.h"
#include "x25_dmac.h"
#include "channel.h"
#include "debug.h"
#if ! defined(__linux__)
#include <process.h>
#endif /* ! defined(__linux__) */
#include "critical.h"
#include "d2_base.h"
#if ! defined(C_PASSIV)
#include <thread.h>
#include <timer.h>
#endif /* ! defined(C_PASSIV) */
#include "messages.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern char                  *CMd_Version;
char                         *CMd_Version = "[MdCompileNr=00000]";
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryFritzKarte
BYTE                         Md_PassivBuffer[CMd_BufferSize];
#endif /* MDebug_HistoryFritzKarte */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
static TMd_ManuIndInfo       Md_DebugManuIndInfo = {0};
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Hexdump
void Md_Hexdump
     ( ChT_Channel           ChanId,
       int                   Transaktion,
       char                  *Message,
       BYTE                  *Buffer1,
       int                   Laenge1,
       BYTE                  *Buffer2,
       int                   Laenge2,
       BYTE                  *Buffer3,
       int                   Laenge3
     )
{
    #define B2C_MaxDumpSize  16
    char                     Buffer[(B2C_MaxDumpSize * 3 * 3) + 2000];
    int                      Index;
    char                     Zeichen;
    char                     *HexZiffern = "0123456789abcdef";
    int                      OldLaenge1;
    int                      OldLaenge2;
    /* --------------------------------------------------- */
    #define B2M_InitBuffer() \
    Index = 0; \
    B2M_DumpZahl(Transaktion); \
    Buffer[Index++] = ':'; \
    Buffer[Index++] = ':';
    /* --------------------------------------------------- */
    #define B2M_Dump(StringBuffer, Laenge) \
    if (Laenge > B2C_MaxDumpSize) \
    { \
        Laenge = B2C_MaxDumpSize; \
    } \
    while ((Laenge > 0) && (StringBuffer != NULL)) \
    { \
        if (Index == (9 * 3)) \
        { \
            Buffer[Index++] = ' '; \
        } \
        if (Index >= (17 * 3)) \
        { \
            Buffer[Index] = '\0'; \
            CA_PRINTF(Buffer); \
            B2M_InitBuffer(); \
        } \
        Zeichen = *(StringBuffer++); \
        Buffer[Index++] = HexZiffern[(Zeichen >> 4) & 0x0f]; \
        Buffer[Index++] = HexZiffern[Zeichen & 0x0f]; \
        if (Laenge > 1) \
        { \
            Buffer[Index++] = ' '; \
        }  \
        Laenge--; \
    }
    /* --------------------------------------------------- */
    #define B2M_DumpZahl(Zahl) \
    if (Zahl >= 1000) \
    { \
        Buffer[Index++] = HexZiffern[(Zahl / 1000) % 10]; \
    } \
    if (Zahl >= 100) \
    { \
        Buffer[Index++] = HexZiffern[(Zahl / 100) % 10]; \
    } \
    if (Zahl >= 10) \
    { \
        Buffer[Index++] = HexZiffern[(Zahl / 10) % 10]; \
    } \
    Buffer[Index++] = HexZiffern[Zahl % 10];
    /* --------------------------------------------------- */

    OldLaenge1 = Laenge1;
    OldLaenge2 = Laenge2;
    B2M_InitBuffer();
    /* ﬁﬂﬂﬂ [ChanId]MESSAGE ﬂﬂﬂ› */
    Buffer[Index++] = '[';
    if (ChanId > 15)
    {
        Buffer[Index++] = HexZiffern[ChanId >> 4];
    }
    Buffer[Index++] = HexZiffern[ChanId & 0x0f];
    Buffer[Index++] = ']';
    while (*Message != 0)
    {
        Buffer[Index++] = *Message;
        Message++;
    }
    /* ﬁﬂﬂﬂ LÑngen anhÑngen ﬂﬂﬂ› */
    Buffer[Index++] = '(';
    B2M_DumpZahl(Laenge1);
    Buffer[Index++] = '+';
    B2M_DumpZahl(Laenge2);
    Buffer[Index++] = '+';
    B2M_DumpZahl(Laenge3);
    Buffer[Index++] = ')';
    /* ﬁﬂﬂﬂ Header ausgeben ﬂﬂﬂ› */
    Buffer[Index] = '\0';
    CA_PRINTF(Buffer);
    B2M_InitBuffer();
    /* ﬁﬂﬂﬂ Jetzt den Hexdump ﬂﬂﬂ› */
    B2M_Dump(Buffer1, Laenge1);
    if ((OldLaenge1 != 0) && (Laenge2) != 0)
    {
        Buffer[Index++] = ' ';
        Buffer[Index++] = '±';
        Buffer[Index++] = ' ';
    }
    B2M_Dump(Buffer2, Laenge2);
    if (((OldLaenge1 + OldLaenge2) != 0) && (Laenge3) != 0)
    {
        Buffer[Index++] = ' ';
        Buffer[Index++] = '±';
        Buffer[Index++] = ' ';
    }
    B2M_Dump(Buffer3, Laenge3);
    Buffer[Index] = '\0';
    CA_PRINTF(Buffer);
    #undef B2M_Dump
    #undef B2M_DumpZahl
    #undef B2C_MaxDumpSize
}
#endif /* MDebug_Hexdump */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_B2FrameTyp
     ( USHORT                FrameTyp,
       USHORT                Message
     )
{
    if (Message == B2BSc_Undef)
    {
        return "Undef";
    }
    switch (FrameTyp)
    {
        case B2BSc_Iframe :
            return "I";
        case B2BSc_Sframe :
            switch (Message)
            {
                case B2BSc_Rr :
                    return "Rr";
                case B2BSc_Rnr :
                    return "Rnr";
                case B2BSc_Rej :
                    return "Rej";
                #if defined(B2V42LAPM)
                case B2BSc_SRej :
                    return "SRej";
                #endif /* defined(B2V42LAPM) */
                default :
                    return "Message=???";
            }
        case B2BSc_Uframe :
            switch (Message)
            {
                case B2BSc_Sabm :
                    return "Sabm";
                case B2BSc_Ua :
                    return "Ua";
                case B2BSc_Disc :
                    return "Disc";
                case B2BSc_Dm :
                    return "Dm";
                case B2BSc_Frmr :
                    return "Frmr";
                case B2BSc_Ui :
                    return "Ui";
                #if defined(COMPRESSION) || defined(B2V42LAPM)
                case B2BSc_Xid :
                    return "Xid";
                #endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
                #if defined(B2V42LAPM)
                case B2BSc_Test :
                    return "Test";
                #endif /* defined(B2V42LAPM) */
                default :
                    return "Message=???";
            }
        default :
            return "FrameTyp=???";
    }
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_E2X75TxIsCommand
     ( ChT_Channel           ChanId,
       BYTE                  *B2Frame,
       int                   OwnCommandAdresse
     )
{
    return
    (ChM_IsBChan(ChanId) && (B2Frame[0] == OwnCommandAdresse))
    || (! ChM_IsBChan(ChanId) && (B2MSc_Q921GetCrBit(B2Frame[0]) == 0))
    ? "C" : "R";
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_B2X75Frame
     ( ChT_Channel           ChanId,
       BYTE                  *B2Frame,
       int                   OwnCommandAdresse
     )
{
    static char              OutString[128];
    static char              IsPOrF[2] = " ";
    BYTE                     FrameByte;
    BYTE                     PfBit;
    char                     *CommandResponse;
    #define MMd_Format(Text) \
            "%s%s:"Text, CommandResponse, (PfBit != 0) ? IsPOrF : ""

    CommandResponse = Md_E2X75TxIsCommand(ChanId, B2Frame, OwnCommandAdresse);
    FrameByte = B2Frame[B2BSc_X75CommandByte];
    PfBit = (BYTE) ((FrameByte & B2BSc_X75PfBit) != 0);
    IsPOrF[0] = (char) ((CommandResponse[0] == 'C') ? 'P' : 'F');
    if ((FrameByte & B2BSc_X75IframeMaske) == 0)
    {
        sprintf( OutString, MMd_Format("I(Nr=%d Ns=%d)"),
                 B2MSc_X75GetNr(FrameByte), B2MSc_X75GetNs(FrameByte)
               );
        return OutString;
    }
    if ((FrameByte & B2BSc_X75SframeMaske) == B2BSc_X75SframeBits)
    {
        switch (FrameByte & B2BSc_X75SCommand)
        {
            case B2BSc_X75Rej :
                sprintf( OutString, MMd_Format("Rej(Nr=%d)"),
                         B2MSc_X75GetNr(FrameByte)
                       );
                return OutString;
            #if defined(B2V42LAPM)
            case B2BSc_X75SRej :
                sprintf( OutString, MMd_Format("SRej(Nr=%d)"),
                         B2MSc_X75GetNr(FrameByte)
                       );
                return OutString;
            #endif /* defined(B2V42LAPM) */
            case B2BSc_X75Rr :
                sprintf( OutString, MMd_Format("Rr(Nr=%d)"),
                         B2MSc_X75GetNr(FrameByte)
                       );
                return OutString;
            case B2BSc_X75Rnr :
                sprintf( OutString, MMd_Format("Rnr(Nr=%d)"),
                         B2MSc_X75GetNr(FrameByte)
                       );
                return OutString;
            default :
                sprintf(OutString, MMd_Format("S?%x?"), FrameByte);
                return OutString;
        }
    }
    switch (FrameByte & B2BSc_X75UframeMaske)
    {
        #if defined(B2V42LAPM)
        case B2BSc_X75Test :
            sprintf(OutString, MMd_Format("Test"));
            return OutString;
        #endif /* defined(B2V42LAPM) */
        case B2BSc_X75Disc :
            sprintf(OutString, MMd_Format("Disc"));
            return OutString;
        case B2BSc_X75Ua :
            sprintf(OutString, MMd_Format("Ua"));
            return OutString;
        case B2BSc_X75Frmr :
            sprintf(OutString, MMd_Format("Frmr"));
            return OutString;
        case B2BSc_X75Dm :
            sprintf(OutString, MMd_Format("Dm"));
            return OutString;
        case B2BSc_X75SabmLapB :
            sprintf(OutString, MMd_Format("Sabm"));
            return OutString;
        case B2BSc_X75Xid :
            sprintf(OutString, MMd_Format("Xid"));
            return OutString;
        default :
            sprintf(OutString, MMd_Format("U?%x?"), FrameByte);
            return OutString;
    }
    #undef MMd_Format
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_D2X75Frame
     ( ChT_Channel           ChanId,
       BYTE                  *B2Frame,
       int                   OwnCommandAdresse,
       B2T_Service           Service
     )
{
    static char              OutString[128];
    char                     IsPOrF[2] = " ";
    BYTE                     FrameByte;
    BYTE                     NrByte;
    BYTE                     PfBit;
    BYTE                     Sapi;
    USHORT                   Lli;
    BYTE                     Tei;
    char                     *CommandResponse = " ";
    char                     SapiBuffer[50];
    char                     TeiBuffer[50];
    BOOL                     IsV120;
    BOOL                     IsLapM;
    #define MMd_Format(Text) \
            "(%s %s)  %s%s:"Text, \
            SapiBuffer, TeiBuffer, CommandResponse, (PfBit != 0) ? IsPOrF : ""

    IsV120 = FALSE;
    IsLapM = FALSE;
    switch (Service)
    {
        #if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
            IsV120 = TRUE;
            break;
        #endif /* defined(V120) */
#       if defined(B2V42LAPM) && defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
            IsLapM = TRUE;
            break;
#       endif /* defined(B2V42LAPM) && defined(COMPRESSION) */
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
            IsLapM = TRUE;
            break;
#       endif /* defined(B2V42LAPM) */
        default :
            break;
    }
    if (IsV120)
    {
        CommandResponse = ( B2MSc_Q921GetCrBit(B2Frame[B2CSc_Q921SapiByte])
                            == 0
                          ) ? "C" : "R";
    }
    if (IsLapM)
    {
        if ((B2MSc_Q921GetCrBit(B2Frame[B2CSc_Q921SapiByte]) == 0))
        {
            CommandResponse = (OwnCommandAdresse == 1) ? "R" : "C";
        }
        else
        {
            CommandResponse = (OwnCommandAdresse == 1) ? "C" : "R";
        }
    }
    if ((! IsV120) && (! IsLapM))
    {
        CommandResponse = Md_E2X75TxIsCommand
                          (ChanId, B2Frame, OwnCommandAdresse);
    }
    FrameByte = B2Frame[B2CSc_Q921FirstCommandByte];
    NrByte = B2Frame[B2CSc_Q921FirstCommandByte + 1];
    IsPOrF[0] = (char) ((CommandResponse[0] == 'C') ? 'P' : 'F');
    PfBit = (BYTE) ((NrByte & B2BSc_X75PfBit128) != 0);
    Sapi = B2MSc_Q921GetSapi(B2Frame[B2CSc_Q921SapiByte]);
    Tei = B2MSc_Q921GetTei(B2Frame[B2CSc_Q921TeiByte]);
    if (IsV120)
    {
        /* Sapi und Tei sind schon extrahiert. Nur noch zusammensetzen. */
        Lli = (Sapi << 7) | Tei;
        sprintf(SapiBuffer, "Lli(%d)", Lli);
        TeiBuffer[0] = '\0';
    }
    if (IsLapM)
    {
        /* Sapi und Tei sind schon extrahiert. Nur noch zusammensetzen. */
        Lli = (Sapi << 7) | Tei;
        sprintf(SapiBuffer, "Dlci(%x)", Lli);
        TeiBuffer[0] = '\0';
    }
    if ((! IsV120) && (! IsLapM))
    {
        switch (Sapi)
        {
            case D2C_SapiForCallControl :
                sprintf(SapiBuffer, "Sapi(%d)", Sapi);
                break;
            case D2C_SapiForX31 :
                sprintf(SapiBuffer, "X31Sapi(%d)", Sapi);
                break;
            case D2C_SapiForDLManagement :
                sprintf(SapiBuffer, "UiSapi(%d)", Sapi);
                break;
            default :
                sprintf(SapiBuffer, "InvSapi(%d)", Sapi);
                break;
        }
        if (D2M_IsBroadcastTei(Tei))
        {
            sprintf(TeiBuffer, "BroadcastTei(%d)", Tei);
        }
        else
        {
            if (D2M_IsFixedTei(Tei))
            {
                sprintf(TeiBuffer, "FixTei(%d)", Tei);
            }
            else
            {
                if (D2M_IsAutomaticTei(Tei))
                {
                    sprintf(TeiBuffer, "AutoTei(%d)", Tei);
                }
                else
                {
                    sprintf(TeiBuffer, "InvTei(%d)", Tei);
                }
            }
        }
    }
    if ((FrameByte & B2BSc_X75IframeMaske) == 0)
    {
        sprintf( OutString, MMd_Format("I(Nr=%d Ns=%d)"),
                 B2MSc_X75GetNr128(NrByte), B2MSc_X75GetNs128(FrameByte)
               );
        return OutString;
    }
    if ((FrameByte & B2BSc_X75SframeMaske) == B2BSc_X75SframeBits)
    {
        switch (FrameByte & B2BSc_X75SCommand)
        {
            case B2BSc_X75Rej :
                sprintf( OutString, MMd_Format("Rej(Nr=%d)"),
                         B2MSc_X75GetNr128(NrByte)
                       );
                return OutString;
            #if defined(B2V42LAPM)
            case B2BSc_X75SRej :
                sprintf( OutString, MMd_Format("SRej(Nr=%d)"),
                         B2MSc_X75GetNr128(NrByte)
                       );
                return OutString;
            #endif /* defined(B2V42LAPM) */
            case B2BSc_X75Rr :
                sprintf( OutString, MMd_Format("Rr(Nr=%d)"),
                         B2MSc_X75GetNr128(NrByte)
                       );
                return OutString;
            case B2BSc_X75Rnr :
                sprintf( OutString, MMd_Format("Rnr(Nr=%d)"),
                         B2MSc_X75GetNr128(NrByte)
                       );
                return OutString;
        }
    }
    PfBit = (BYTE) ((FrameByte & B2BSc_X75PfBit) != 0);
    switch (FrameByte & B2BSc_X75UframeMaske)
    {
        case B2BSc_X75Disc :
            sprintf(OutString, MMd_Format("Disc"));
            return OutString;
        case B2BSc_X75Ua :
            sprintf(OutString, MMd_Format("Ua"));
            return OutString;
        case B2BSc_X75Frmr :
            sprintf(OutString, MMd_Format("Frmr"));
            return OutString;
        case B2BSc_X75Dm :
            sprintf(OutString, MMd_Format("Dm"));
            return OutString;
        case B2BSc_X75SabmeLapD :
            sprintf(OutString, MMd_Format("Sabm"));
            return OutString;
        case B2BSc_X75Xid :
            sprintf(OutString, MMd_Format("Xid"));
            return OutString;
        case B2BSc_Q921Ui :
            sprintf(OutString, MMd_Format("Ui"));
            return OutString;
        #if defined(B2V42LAPM)
        case B2BSc_X75Test :
            sprintf(OutString, MMd_Format("Test"));
            return OutString;
        #endif /* defined(B2V42LAPM) */
        default :
            sprintf(OutString, MMd_Format("??%x??"), FrameByte);
            return OutString;
    }
    #undef MMd_Format
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_E2X75Frame
     ( ChT_Channel           ChanId,
       int                   OwnCommandAdresse,
       BYTE                  *B2Frame,
       B2T_Service           Service
     )
{
    BOOL                     IsV120;
    BOOL                     IsLapM;

    IsV120 = FALSE;
    IsLapM = FALSE;
    switch (Service)
    {
        #if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
            IsV120 = TRUE;
            break;
        #endif /* defined(V120) */
#       if defined(B2V42LAPM) && defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
            IsLapM = TRUE;
            break;
#       endif /* defined(B2V42LAPM) && defined(COMPRESSION) */
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
            IsLapM = TRUE;
            break;
#       endif /* defined(B2V42LAPM) */
        default :
            break;
    }
    switch ChM_GetChannelTyp(ChanId)
    {
#       if defined(DTRANSP_OVER_B)
        case ChC_IsDOverBChan :
#       endif /* defined(DTRANSP_OVER_B) */
        case ChC_BChanId :
            if (IsV120 || IsLapM)
            {
                return Md_D2X75Frame
                       (ChanId, B2Frame, OwnCommandAdresse, Service);
            }
            else
            {
                return Md_B2X75Frame(ChanId, B2Frame, OwnCommandAdresse);
            }
        case ChC_DChanId :
            return Md_D2X75Frame
                   (ChanId, B2Frame, OwnCommandAdresse, B2C_ServiceX75);
#       if defined(X31)
        case ChC_MixChanId :
            return Md_D2X75Frame
                   (ChanId, B2Frame, OwnCommandAdresse, B2C_ServiceX75);
#       endif /* ! defined(X31) */
    }
    B2Frame = B2Frame;
    OwnCommandAdresse = OwnCommandAdresse;
    return "";
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_B2State
     (int                    Typ)
{
    switch (Typ)
    {
        case B2C_State102_X31DeactivatedD1Activated :
            return "102_X31DeactD1Act";
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
            return "101_PendAkt/X25ActD1Deact";
        case B2C_State109_InitialPendingAktDeakt :
            return "109_PendAktDeakt";
        case B2C_State113_B2PendingDeaktAktEstablish :
            return "113_PendDeaktAktEst";
        case B2C_State0_Initial :
            return "0_Initial";
        case B2C_State4_Disconnect :
            return "4_Disc";
        case B2C_State7_Data :
            return "7_Data";
        case B2C_State8_TimerRecovery :
            return "8_TimerRecovery";
        case B2C_State6_AwaitingReleaseUa :
            return "6_WaitDiscUa";
        case B2C_State5_AwaitingEstablishUa :
            return "5_WaitSabmUa";
        case B2C_State115_B2AwaitingB3Establish :
            return "115_WaitForB3Ua";
        case B2C_State108_B2WaitFrmrResp :
            return "108_WaitFrmrResp";
        case B2C_State3_D2EstablishAwaitingTei :
            return "3_EstWaitTei";
        case B2C_State1_D2TeiUnassigned :
            return "1_TeiUnassign";
        case B2C_State100_InitialPendingAktEstablish :
            return "100_PendAktEst";
        case B2C_State110_InitialPendingAktEstablishRelease :
            return "110_PendAktEstRel";
        case B2C_State105_AwaitingEstablishPendingRelease :
            return "105_WaitSabmUaSendDisc";
        case B2C_State2_D2AssignAwaitingTei :
            return "2_WaitTeiGotoTeiAssigned";
        case B2C_State111_B2PendingDeakt :
            return "111_B1PendDeakt";
        case B2C_State112_B2PendingDeaktAkt :
            return "112_B1PendDeaktPendAkt";
        default :
            return "State=???";
    }
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
char *Md_X25RmState
     (int                    State)
{
    switch (State)
    {
        case X25CRm_StateB2Dead :
             return "B2Dead";
        case X25CRm_StateRestarted :
             return "Restarted";
        case X25CRm_StateWaitRestartConf :
             return "WaitRestartConf";
        case X25CRm_StateWaitB2Activ :
             return "WaitB2Activ";
        default :
            return "Undef";
    }
}
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
char *Md_X25PmState
     (X25TPm_States          State)
{
    switch (State)
    {
        case X25BPm_StateUnknown :
             return "Unknown";
        case X25BPm_StateToDMachine :
             return "ToDMachine";
        case X25BPm_StateWaitCallAccept :
             return "WaitCallAccept";
        case X25BPm_StateWaitClearConf :
             return "WaitClearConf";
        case X25BPm_StateWaitCapiAccept :
             return "WaitCapiAccept";
        case X25BPm_StateWaitDlReleaseInd :
             return "WaitDlReleaseInd";
        default :
            return "Undef";
    }
}
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
char *Md_X25DmState
     (int                    State)
{
    switch (State)
    {
        case X25CDm_StateDestroy :
             return "Destroy";
        case X25CDm_StateDataTransfer :
             return "DataTransfer";
        case X25CDm_StateWaitResetConf :
             return "WaitResetConf";
        default :
            return "Undef";
    }
}
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
char *Md_X25FrameTyp
       (int32                PaketTyp)
{
    switch (PaketTyp)
    {
        case X25C_Data :
            return "Data";
        case X25C_CallReq_IncomingCall :
            return "CallReq_IncomingCall";
        case X25C_RestartReqInd :
            return "RestartReqInd";
        case X25C_RegistrationConf :
            return "RegistConf";
        case X25C_RegistrationReq :
            return "RegistReq";
        case X25C_ResetConf :
            return "ResetCnf";
        case X25C_ClearConf :
            return "ClearCnf";
        case X25C_RestartConf :
            return "RestartCnf";
        case X25C_ResetReqInd :
            return "ResetReqInd";
        case X25C_CallConnectedAccepted :
            return "CallConnectedAccepted";
        case X25C_ClearReqInd :
            return "ClearReqInd";
        case X25C_InterruptConf :
            return "InterruptCnf";
        case X25C_Interrupt :
            return "Interrupt";
        case X25C_Rej :
            return "Rej";
        case X25C_Rnr :
            return "Rnr";
        case X25C_Rr :
            return "Rr";
        case X25C_Diagnostic :
            return "Diag";
        default :
            return "Undef";
    }
}
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NDEBUG)
char *Md_B3Proto
     (int                    B3Protokoll)
{
    switch (B3Protokoll)
    {
        case CAP20_B3_Nul :
            return "T";
#       if defined (PPPoEther)
        case CAP20_B3_PPPOE :
            return "PPPoE";
#       endif
#       if defined(T90)
        case CAP20_B3_T90 :
            return "T90";
        case CAP20_B3_T70NL :
            return "T70";
#       endif /* defined(T90) */
#       if defined(X25)
        case CAP20_B3_X25 :
        case CAP20_B3_X25DCE :
            return "X25";
        case CAP20_B3_AVMFRITZSERVER :
            return "Fritz";
#       endif /* defined(X25) */
#       if defined(FAX)
        case CAP20_B3_T30 :
        case CAP20_B3_T30Ext :
            return "T30";
#       endif /* defined(FAX) */
#       if defined(MODEM) || defined(PCMROUTER_CLEARCHANNEL)
        case CAP20_B3_MODEM :
            return "Modem";
#       endif /* defined(MODEM) */
        default :
            return "???";
    }
}
#endif /* ! defined(NDEBUG) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_TimeStamps && MDebug_HistoryAfterLoading
void Md_TimeStampDelta
    ( long                   ProzessorTTime,
      long                   ProzessorTime
    )
{
    if ((VMd_ProzessorTTime[0] == 0) || (VMd_ProzessorTime[0] == 0))
    {
        VMd_ProzessorTTime[0] = ProzessorTTime;
        VMd_ProzessorTime[0] = ProzessorTime;
    }
    VMd_ProzessorTTime[1] = ProzessorTTime;
    VMd_ProzessorTime[1] = ProzessorTime;
}
#endif /* MDebug_TimeStamps && MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_TimeStamps && (! defined(T1))
long Md_GetTimerUnits(void)
{
    if (thread_priority() == THREAD_URGENT)
    {
        return MMd_HighTicsToBaseTics(ProcTime());
    }
    return MMd_LowTicsToBaseTics(ProcTime());
}
#endif /* MDebug_TimeStamps && (! defined(T1)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static BOOL Md_IsDestroyed(void)
{
    return (VMd_Kennung[0] != CMd_Kennung0)
           || (VMd_Kennung[1] != CMd_Kennung1)
           || (VMd_Kennung[2] != CMd_Kennung2);
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_PreambleFix
     ( long                  Tics,
       char                  *BoardKennung,
       char                  *FormatString
     )
{
    static char              NewFormatString[512];

    NewFormatString[0] = '\0';
    #if MDebug_TimeStamps
    sprintf(NewFormatString, "@%x::", (unsigned int) Tics);
    #else /* MDebug_TimeStamps */
    Tics = Tics;
    #endif /* MDebug_TimeStamps */
    #if defined(T1)
    sprintf( NewFormatString + strlen(NewFormatString), "(%s)::",
             BoardKennung
           );
    #else /* defined(T1) */
    BoardKennung = BoardKennung;
    #endif /* defined(T1) */
    strcat(NewFormatString, "-------------- ");
    strcat(NewFormatString, FormatString);
    strcat(NewFormatString, "-------------- ");
    return NewFormatString;
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2IncomingMessages || MDebug_Timer
static char *Md_GetTimerHandleName
       (int32                Handle)
{
    switch (Handle)
    {
        case B2CTx_NoHandle :
            return "NoHandle";
        case B2CTx_SpecialHandleSabmT200 :
            return "SABM";
        case B2CTx_SpecialHandleDiscT200 :
            return "DISC";
        case B2CTx_SpecialHandleFrmrT200 :
            return "FRMR";
        case B2CTx_SpecialHandleD1AktT3 :
            return "D1Akt";
        case B2CTx_SpecialHandleTeiAssignT202 :
            return "T202";
        case B2CTx_SpecialHandleLifeT203 :
            return "T203";
        case B2CTx_SpecialHandleAcknowledgeT200 :
            return "T200";
        case B2CTx_SpecialHandleIFrameT200 :
            return "IFrame";

    }
    return "???";
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2IncomingMessages */
       /* || MDebug_Timer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_TraceDirect
char *Md_Preamble
     ( long                  Tics,
       char                  *BoardKennung,
       int                   AktionsNummer,
       char                  *FormatString
     )
{
    static char              NewFormatString[1024];

    NewFormatString[0] = '\0';
    #if MDebug_TimeStamps
    sprintf(NewFormatString, "@%x::", (unsigned int) Tics);
    #else /* MDebug_TimeStamps */
    Tics = Tics;
    #endif /* MDebug_TimeStamps */
    #if defined(T1)
    #if MDebug_HistoryAfterLoading
    sprintf( NewFormatString + strlen(NewFormatString), "(%s@%x)::",
             BoardKennung, AktionsNummer
           );
    #endif /* MDebug_HistoryAfterLoading */
    #if MDebug_TraceDirect
    sprintf( NewFormatString + strlen(NewFormatString), "(%s)::",
             BoardKennung
           );
    AktionsNummer = AktionsNummer;
    #endif /* MDebug_TraceDirect */
    #else /* defined(T1) */
    #if MDebug_TraceDirect
    AktionsNummer = AktionsNummer;
    #endif /* MDebug_TraceDirect */
    #if MDebug_HistoryAfterLoading
    sprintf( NewFormatString + strlen(NewFormatString), "(%x)::",
             AktionsNummer
           );
    #endif /* MDebug_HistoryAfterLoading */
    BoardKennung = BoardKennung;
    #endif /* defined(T1) */
    strcat(NewFormatString, FormatString);
    return NewFormatString;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_TraceDirect */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Timer || MDebug_HistoryAfterLoading
void Md_DebugTimer
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   DoWhat,
       int                   Handle,
       int                   RetransCount,
       int                   Timeout
     )
{
    if ( FALSE
         #if MDebug_B2Timer || MDebug_HistoryAfterLoading
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2Timer || MDebug_HistoryAfterLoading */
         #if MDebug_D2Timer || MDebug_HistoryAfterLoading
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2Timer || MDebug_HistoryAfterLoading */
         #if MDebug_MixTimer || MDebug_HistoryAfterLoading
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_MixTimer || MDebug_HistoryAfterLoading */
         #if MDebug_DOverBTimer || MDebug_HistoryAfterLoading
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_DOverBTimer || MDebug_HistoryAfterLoading */
       )
    {
        switch (DoWhat)
        {
            case CMd_TimerStop :
                CA_PRINTF( MMd_Preamble("[%x]TimerStop(%s)"), ChanId,
                           Md_GetTimerHandleName(Handle)
                         );
                return;
            case CMd_TimerStart :
                CA_PRINTF( MMd_Preamble("[%x]TimerStart[%s:%d*%dSec]"),
                           ChanId, Md_GetTimerHandleName(Handle),
                           RetransCount, Timeout
                         );
                return;
            case CMd_TimerIndication :
                #define Repeat   RetransCount
                CA_PRINTF( MMd_Preamble("[%x]TimerIndication(%s:%d)"),
                           ChanId, Md_GetTimerHandleName(Handle), Repeat
                         );
                #undef Repeat
                return;
            default :
                CA_PRINTF
                ( MMd_Preamble("[%x]TimerAktion(%x)? (H=%x, R=%x, T=%x)"),
                  ChanId, DoWhat, Handle, RetransCount, Timeout
                );
                TicValue = TicValue;
                return;
        }
    }
}
#endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxFrame
static void Md_DebugE2X75ScanRxFrame
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 IsCommand,
         int                 IsPFBitSet,
         int                 FrameTyp,
         int                 FrameCommand,
         int                 NrNsNumber
       )
{
    int                      NrNumber;
    int                      NsNumber;

    NsNumber = NrNsNumber & 0xffff;
    NrNumber = NrNsNumber >> 16;
    if (IsCommand)
    {
        switch (FrameTyp)
        {
            case B2BSc_Sframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan C%s:%s(Nr=%d)"),
                           ChanId, (IsPFBitSet) ? "P" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand), NrNumber
                         );
                return;
            case B2BSc_Uframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan C%s:%s"),
                           ChanId, (IsPFBitSet) ? "P" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand)
                         );
                return;
            case B2BSc_Iframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan C%s:%s(Nr=%d Ns=%d)"),
                           ChanId, (IsPFBitSet) ? "P" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand), NrNumber,
                           NsNumber
                         );
                return;
            default :
                CA_PRINTF
                ( MMd_Preamble("[%x]X75Scan:C??? %x[%x-%x] Nr=%d Ns=%d"),
                  ChanId, IsPFBitSet, FrameTyp, FrameCommand, NrNumber,
                  NsNumber
                );
                AktionsNummer = AktionsNummer;
                TicValue = TicValue;
                return;
        }
    }
    else
    {
        switch (FrameTyp)
        {
            case B2BSc_Sframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan R%s:%s(Nr=%d)"),
                           ChanId, (IsPFBitSet) ? "F" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand), NrNumber
                         );
                return;
            case B2BSc_Uframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan R%s:%s"),
                           ChanId, (IsPFBitSet) ? "F" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand)
                         );
                return;
            case B2BSc_Iframe :
                CA_PRINTF( MMd_Preamble("[%x]X75Scan R%s:%s(Nr=%d Ns=%d)"),
                           ChanId, (IsPFBitSet) ? "F" : "",
                           Md_B2FrameTyp(FrameTyp, FrameCommand), NrNumber,
                           NsNumber
                         );
                return;
            default :
                CA_PRINTF
                ( MMd_Preamble("[%x]X75Scan:R??? %x[%x-%x] Nr=%d Ns=%d"),
                  ChanId, IsPFBitSet, FrameTyp, FrameCommand, NrNumber,
                  NsNumber
                );
                AktionsNummer = AktionsNummer;
                return;
        }
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxFrame */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanRxFrame
void Md_PrintE2X75ScanRxFrame
     ( int                   ChanId,
       int                   IsCommand,
       int                   IsPFBitSet,
       int                   FrameTyp,
       int                   FrameCommand,
       int                   NrNsNumber
     )
{
    if ( FALSE
         #if MDebug_B2ScanRxFrame
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2ScanRxFrame */
         #if MDebug_D2ScanRxFrame
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2ScanRxFrame */
         #if MDebug_Mix2ScanRxFrame
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_Mix2ScanRxFrame */
         #if MDebug_DOverBScanRxFrame || MDebug_HistoryAfterLoading
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_DOverBScanRxFrame || MDebug_HistoryAfterLoading */
       )
    {
        Md_DebugE2X75ScanRxFrame
        ( 0, MMd_GetTimerUnits(), ChanId, IsCommand, IsPFBitSet, FrameTyp,
          FrameCommand, NrNsNumber
        );
    }
}
#endif /* MDebug_E2X75ScanRxFrame */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxIrqFrame
static void Md_DebugE2X75ScanRxIrqFrame
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Count,
         BYTE                *IncomingBuffer
       )
{
    switch (Count)
    {
        case 2 :
            CA_PRINTF( MMd_Preamble("[%x]RxI(2):%02x %02x"),
                       ChanId, IncomingBuffer[0], IncomingBuffer[1]
                     );
            return;
        case 3 :
            CA_PRINTF( MMd_Preamble("[%x]RxI(3):%02x %02x %02x"),
                       ChanId, IncomingBuffer[0], IncomingBuffer[1],
                       IncomingBuffer[2]
                     );
            return;
        default :
            CA_PRINTF( MMd_Preamble("[%x]RxI(%x):%02x %02x %02x %02x %02x"),
                       ChanId, Count, IncomingBuffer[0], IncomingBuffer[1],
                       IncomingBuffer[2], IncomingBuffer[3],
                       IncomingBuffer[4]
                     );
            AktionsNummer = AktionsNummer;
            TicValue = TicValue;
            return;
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxIrqFrame */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_GetE2Service
       (B2T_Service          Service)
{
    switch (Service)
    {
        case B2C_ServiceX75 :
            return "X75";
        case B2C_ServiceTransparent :
            return "Transp";
        #if defined(AUTOFRAME)
        case B2C_ServiceAutoFrame :
            return "AutoFrame";
        #endif
        #if defined(PPPoEther)
        case B2C_ServicePPPoE :
            return "PPPoE";
        #endif /* defined(PPPoEther) */
        #if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
            return "V42Bis";
        #endif /* defined(COMPRESSION) */
        #if defined(B2V42LAPM) && defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
            return "V42BisLapM";
        #endif /* defined(B2V42LAPM) && defined(COMPRESSION) */
        #if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
            return "LapM";
        #endif /* defined(B2V42LAPM) */
        #if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
            return "V120Asyn";
        case B2C_ServiceX75WithV120Transparent :
            return "V120Transp";
        #endif /* definded(V120) */
        default :
            return "Service=???";
    }
}
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanRxIrqFrame
void Md_PrintE2X75ScanRxIrqFrame
     ( int                   ChanId,
       int                   Count,
       BYTE                  *IncomingBuffer
     )
{
    if ( FALSE
         #if MDebug_B2ScanRxIrqFrame
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2ScanRxIrqFrame */
         #if MDebug_D2ScanRxIrqFrame
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2ScanRxIrqFrame */
         #if MDebug_Mix2ScanRxIrqFrame
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_Mix2ScanRxIrqFrame */
         #if MDebug_DOverBScanRxIrqFrame || MDebug_HistoryAfterLoading
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_DOverBScanRxIrqFrame || MDebug_HistoryAfterLoading */
       )
    {
        Md_DebugE2X75ScanRxIrqFrame
        (0, MMd_GetTimerUnits(), ChanId, Count, IncomingBuffer);
    }
}
#endif /* MDebug_E2X75ScanRxIrqFrame */
/*-------------------------------------------------------------------------*\
 * Return TRUE, falls Ausgabe erfolgte
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanTxIrqFrame || MDebug_HistoryAfterLoading
static void Md_DebugE2X75ScanTxIrqFrame
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   CommandAdresse,
       BYTE                  *Buffer,
       B2T_Service           Service
     )
{
    if ( FALSE
         #if MDebug_B2ScanTxIrqFrame || MDebug_HistoryAfterLoading
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2ScanTxIrqFrame || MDebug_HistoryAfterLoading */
         #if MDebug_D2ScanTxIrqFrame || MDebug_HistoryAfterLoading
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2ScanTxIrqFrame || MDebug_HistoryAfterLoading */
         #if MDebug_Mix2ScanTxIrqFrame || MDebug_HistoryAfterLoading
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_Mix2ScanTxIrqFrame || MDebug_HistoryAfterLoading */
         #if MDebug_DOverBScanTxIrqFrame || MDebug_HistoryAfterLoading
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_DOverBScanTxIrqFrame || MDebug_HistoryAfterLoading */
       )
    {
        CA_PRINTF( MMd_Preamble("[%x]TxI:%s"), ChanId,
                   Md_E2X75Frame
                   (ChanId, CommandAdresse, Buffer, Service)
                 );
        return;
    }
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_E2X75ScanTxIrqFrame || MDebug_HistoryAfterLoading*/
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanTxIrqFrame
void Md_PrintE2X75ScanTxIrqFrame
     ( int                   ChanId,
       int                   CommandAdresse,
       BYTE                  *Buffer,
       B2DATA                Handle,
       B2T_Service           Service
     )
{
    if (Handle != UNDEF_B2DATA)
    {
        Md_DebugE2X75ScanTxIrqFrame
        (0, MMd_GetTimerUnits(), ChanId, CommandAdresse, Buffer, Service);
    }
}
#endif /* MDebug_E2X75ScanTxIrqFrame */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2SetProtokoll
void Md_DebugE2SetProtokoll
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   E2Proto,
       int                   Initiator,
       int                   B3IsX25
     )
{
    CA_PRINTF( MMd_Preamble("[%x]B2:Proto=%d, Initiator=%d B3IsX25=%d"),
               ChanId, E2Proto, Initiator, B3IsX25
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2SetProtokoll */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2QueueToE3
void Md_DebugE2QueueToE3
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    switch (ChM_GetChannelTyp(ChanId))
    {
#       if MDebug_B2QueueToB3 || MDebug_HistoryAfterLoading
#       if defined(DTRANSP_OVER_B)
        case ChC_IsDOverBChan :
#       endif /* defined(DTRANSP_OVER_B) */
        case ChC_BChanId :
            CA_PRINTF( MMd_Preamble("[%x]B2->B3:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
#       endif /* MDebug_B2QueueToB3 || MDebug_HistoryAfterLoading */
#       if defined(X31)
#       if MDebug_D2QueueToB3 || MDebug_HistoryAfterLoading
        case ChC_MixChanId :
            CA_PRINTF( MMd_Preamble("[%x]D2->B3:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
#       endif /* MDebug_D2QueueToB3 || MDebug_HistoryAfterLoading*/
#       endif /* defined(X31) */
#       if MDebug_D2QueueToD3 || MDebug_HistoryAfterLoading
        case ChC_DChanId :
            CA_PRINTF( MMd_Preamble("[%x]D2->D3:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
#       endif /* MDebug_D2QueueToD3 || MDebug_HistoryAfterLoading */
        default :
            AktionsNummer = AktionsNummer;
            TicValue = TicValue;
            return;
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2QueueToE3 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2QueueToE1
void Md_DebugE2QueueToE1
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    switch (ChM_GetChannelTyp(ChanId))
    {
#       if MDebug_B2QueueToB1 || MDebug_HistoryAfterLoading
        case ChC_BChanId :
            CA_PRINTF( MMd_Preamble("[%x]B2->B1:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
#       endif /* MDebug_B2QueueToB1 || MDebug_HistoryAfterLoading */
        case ChC_DChanId :
#       if defined(X31)
        case ChC_MixChanId :
#       endif /* defined(X31) */
#           if MDebug_D2QueueToD1 || MDebug_HistoryAfterLoading
            CA_PRINTF( MMd_Preamble("[%x]D2->D1:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
#           endif /* MDebug_D2QueueToD1 || MDebug_HistoryAfterLoading */
            return;
#       if MDebug_B2QueueToD1 || MDebug_HistoryAfterLoading
        case ChC_IsDOverBChan :
            CA_PRINTF( MMd_Preamble("[%x]B2->D1:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
#       endif /* MDebug_B2QueueToD1 || MDebug_HistoryAfterLoading */
        default :
            AktionsNummer = AktionsNummer;
            TicValue = TicValue;
            return;
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2QueueToE1 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree
static void Md_DebugE2ShowPendingCrFreeReq
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         BOOL                PendingCrFreeReq,
         int32               PendingCrFreeReqNcci
       )
{
    CA_PRINTF( MMd_Preamble("[%x]CheckPendingCrFreeReq=%x(%x)"),
               ChanId, PendingCrFreeReq, PendingCrFreeReqNcci
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree
void Md_PrintE2ShowPendingCrFreeReq
     ( int                   ChanId,
       BOOL                  PendingCrFreeReq,
       int32                 PendingCrFreeReqNcci
     )
{
    if ( FALSE
         #if MDebug_B2ShowPendingCrFree
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2ShowPendingCrFree */
         #if MDebug_D2ShowPendingCrFree
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2ShowPendingCrFree */
         #if defined(X31)
         #if MDebug_MixShowPendingCrFree
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_MixShowPendingCrFree */
         #endif /* defined(X31) */
         #if MDebug_D2OverBShowPendingCrFree
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_D2OverBShowPendingCrFree */
       )
    {
        Md_DebugE2ShowPendingCrFreeReq
        ( 0, MMd_GetTimerUnits(), ChanId, PendingCrFreeReq,
          PendingCrFreeReqNcci
        );
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2IncomingMessages
static void Md_DebugE2IncomingMessages
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2,
         int                 X75Service,
         int                 X75State
       )
{
    if (Message == DL_SET_TIMER_REQ)
    {
        CA_PRINTF( MMd_Preamble("[%x]B2%s(%s):%s(%s, %p)"),
                   ChanId, Md_GetE2Service(X75Service),
                   Md_B2State(X75State), MSGTYPE(Message),
                   Md_GetTimerHandleName(Param1), Param2
                 );
        return;
    }
    CA_PRINTF( MMd_Preamble("[%x]B2%s(%s):%s(%p-%p)"),
               ChanId, Md_GetE2Service(X75Service),
               Md_B2State(X75State), MSGTYPE(Message), Param1,
               Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_E2IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_NoDataTimerMessages
BOOL Md_CapiMessageDebuggen
     (unsigned char          Command)
{
    switch (Command)
    {
        #if defined(T1_T)
        case NL_T1_TRACE_IND :
        #endif /* defined(T1_T) */
        case CAPI_MANUFACTURER :
        case CAPI_DATA_B3 :
            return FALSE;
        default :
            return TRUE;
    }
}
#endif /* MDebug_NoDataTimerMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_NoDataTimerMessages
#if defined(X25)
BOOL Md_X25MessageDebuggen
     (X25T_PaketTyp          PaketTyp)
{
    switch (PaketTyp)
    {
        case X25C_Data :
        case X25C_Rr :
        case X25C_Rnr :
        case X25C_Rej :
            return FALSE;
        default :
            return TRUE;
    }
}
#endif /* defined(X25) */
#endif /* MDebug_NoDataTimerMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_NoDataTimerMessages
BOOL Md_StackMessageDebuggen
     (int                    Message)
{
    switch (Message)
    {
        case NL_READY_REQ :
        case NL_DATA_REQ :
        case NL_DATA_CONF :
        case NL_DATA_IND :
        case NL_INVAL_DATA_IND :
        case NL_INVAL_DATA_CONF :
        case DL_READY_REQ :
        case DL_DATA_CONF :
        case DL_DATA_REQ :
        case DL_DATA_IND :
        case DL_INVAL_DATA_CONF :
        case DL_INVAL_DATA_IND :
        case DL_UNIT_DATA_IND :
        case DL_SET_TIMER_REQ :
        case TIMER_IND :
        case PH_DATA_IND :
        case PH_DATA_CONF :
        case PH_DATA_REQ :
        case PH_INVAL_DATA_IND :
            return FALSE;
        default :
            return TRUE;
    }
}
#endif /* MDebug_NoDataTimerMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2IncomingMessages
void Md_PrintE2IncomingMessages
     ( int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2,
       int                   X75Service,
       int                   X75State
     )
{
    if ( FALSE
         #if MDebug_B2IncomingMessages
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_B2IncomingMessages */
         #if MDebug_D2IncomingMessages
         || ChM_IsDChan(ChanId)
         #endif /* MDebug_D2IncomingMessages */
         #if MDebug_Mix2IncomingMessages
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_Mix2IncomingMessages */
         #if MDebug_DOverB2IncomingMessages
         || ChM_IsDOverBChan(ChanId)
         #endif /* MDebug_DOverB2IncomingMessages */
       )
    {
        Md_DebugE2IncomingMessages
        ( 0, MMd_GetTimerUnits(), ChanId, Message, Param1, Param2, X75Service,
          X75State
        );
    }
}
#endif /* MDebug_E2IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi
void Md_DebugB3NoX25QueueToCapi
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    CA_PRINTF( MMd_Preamble("[%x]B3->Cap:%s(%p-%p)"), ChanId,
               MSGTYPE(Message), Param1, Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2
void Md_DebugB3NoX25QueueToB2
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    switch (ChM_GetChannelTyp(ChanId))
    {
        #if defined(DTRANSP_OVER_B)
        case ChC_DOverBId :
        #endif /* defined(DTRANSP_OVER_B) */
        case ChC_BChanId :
            CA_PRINTF( MMd_Preamble("[%x]B3->B2:%s(%p-%p)"), ChanId,
                       MSGTYPE(Message), Param1, Param2
                     );
            return;
        default :
            AktionsNummer = AktionsNummer;
            TicValue = TicValue;
            return;
    }
}
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages
void Md_DebugB3NoX25IncomingMessages
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2,
       int                   B3Protokoll
     )
{
    CA_PRINTF( MMd_Preamble("[%x]B3%s:%s(%p-%p)"), ChanId,
               Md_B3Proto(B3Protokoll), MSGTYPE(Message), Param1, Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_X25X31PmDataInd
static void Md_DebugX25X31PmDataInd
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int32               Param1,
         int32               Param2,
         int                 PaketTyp,
         int                 PmState,
         int                 DmState
       )
{
    CA_PRINTF( MMd_Preamble("[%x]X25PmDataInd(%s/%s):%s(%p-%p)"), ChanId,
               Md_X25PmState((X25TPm_States) PmState), Md_X25DmState(DmState),
               Md_X25FrameTyp(PaketTyp), Param1, Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_X25X31PmDataInd */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31PmDataInd
void Md_PrintX25X31PmDataInd
     ( int                   ChanId,
       int32                 Param1,
       int32                 Param2,
       int                   PaketTyp,
       int                   PmState,
       int                   DmState
     )
{
    if ( FALSE
         #if MDebug_X25PmDataInd
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_X25PmDataInd */
         #if MDebug_X31PmDataInd
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_X31PmDataInd */
       )
    {
        Md_DebugX25X31PmDataInd( 0, MMd_GetTimerUnits(), ChanId, Param1,
                                 Param2, PaketTyp, PmState, DmState
                               );
    }
}
#endif /* MDebug_X25X31PmDataInd */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_X25X31RmDataInd
static void Md_DebugX25X31RmDataInd
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int32               Param1,
         int32               Param2,
         int                 PaketTyp,
         int                 RmState
       )
{
    CA_PRINTF( MMd_Preamble("[%x]X25RmDataInd(%s):%s(%p-%p)"), ChanId,
               Md_X25RmState(RmState), Md_X25FrameTyp(PaketTyp), Param1,
               Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_X25X31RmDataInd */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31RmDataInd
void Md_PrintX25X31RmDataInd
     ( int                   ChanId,
       int32                   Param1,
       int32                   Param2,
       int                   PaketTyp,
       int                   RmState
     )
{
    if ( FALSE
         #if MDebug_X25RmDataInd
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_X25RmDataInd */
         #if MDebug_X31RmDataInd
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_X31RmDataInd */
       )
    {
        Md_DebugX25X31RmDataInd( 0, MMd_GetTimerUnits(), ChanId, Param1,
                                 Param2, PaketTyp, RmState
                               );
    }
}
#endif /* MDebug_X25X31RmDataInd */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_X25X31IncomingMessages
static void Md_DebugX25X31IncomingMessages
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2,
       int                   RmState,
       int                   RmProtokoll
     )
{
    char                     *ProtokollText;

    switch (RmProtokoll)
    {
        case X25CRm_T90 :
            ProtokollText = "@T90";
            break;
        case CAP20_B3_AVMFRITZSERVER :
            ProtokollText = "@TransX25";
            break;
        default :
            ProtokollText = "";
            break;
    }
    CA_PRINTF( MMd_Preamble("[%x]X25Rm(%s):%s[%p-%p]%s"), ChanId,
               Md_X25RmState(RmState), MSGTYPE(Message),
               Param1, Param2, ProtokollText
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_X25X31IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31IncomingMessages
void Md_PrintX25X31IncomingMessages
     ( int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2,
       int                   RmState,
       int                   RmProtokoll
     )
{
    if ( FALSE
         #if MDebug_X25IncomingMessages
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_X25IncomingMessages */
         #if MDebug_X31IncomingMessages
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_X31IncomingMessages */
       )
    {
        Md_DebugX25X31IncomingMessages
        ( 0, MMd_GetTimerUnits(), ChanId, Message, Param1, Param2, RmState,
          RmProtokoll
        );
    }
}
#endif /* MDebug_X25X31IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToCapi || MDebug_HistoryAfterLoading
static void Md_DebugX25X31QueueToCapi
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    CA_PRINTF( MMd_Preamble("[%x]X25->Cap:%s(%p-%p)"), ChanId,
               MSGTYPE(Message), Param1, Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_X25X31QueueToCapi || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToCapi
void Md_PrintX25X31QueueToCapi
     ( int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    if ( FALSE
         #if MDebug_X25QueueToCapi
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_X25QueueToCapi */
         #if MDebug_X31QueueToCapi
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_X31QueueToCapi */
       )
    {
        Md_DebugX25X31QueueToCapi( 0, MMd_GetTimerUnits(), ChanId, Message,
                                   Param1, Param2
                                 );
    }
}
#endif /* MDebug_X25X31QueueToCapi */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToE2 || MDebug_HistoryAfterLoading
static void Md_DebugX25X31QueueToE2
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    if (Message != DL_DATA_REQ)
    {
        CA_PRINTF( MMd_Preamble("[%x]X25->B2:%s(%p-%p)"), ChanId,
                   MSGTYPE(Message), Param1, Param2
                 );
    }
    else
    {
        CA_PRINTF( MMd_Preamble("[%x]X25->B2:DataReq(%s-%p)"), ChanId,
                   Md_X25FrameTyp(Param1), Param2
                 );
    }
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_X25X31QueueToE2 || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToE2
void Md_PrintX25X31QueueToE2
     ( int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    if ( FALSE
         #if MDebug_X25QueueToB2
         || ChM_IsBChan(ChanId)
         #endif /* MDebug_X25QueueToB2 */
         #if MDebug_X31QueueToB2
         || ChM_IsMixChan(ChanId)
         #endif /* MDebug_X31QueueToB2 */
       )
    {
        Md_DebugX25X31QueueToE2( 0, MMd_GetTimerUnits(), ChanId, Message,
                                 Param1, Param2
                               );
    }
}
#endif /* MDebug_X25X31QueueToE2 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi
void Md_DebugApplicationToCapi
       ( int                 AktionsNummer,
         long                TicValue,
         int                 MsgTyp,
         int                 MsgRegTyp,
         int                 ApplId,
         int                 Controller,
         int                 MsgNr
       )
{
    CA_PRINTF( MMd_Preamble
               ("[--]Appl->%s%s(ApplId=%d, Ctrl=%x MsgNr=%x)"),
               CAPIMSGTYPE(MsgTyp), CAPIMSGREQTYPE(MsgRegTyp),
               ApplId, Controller, MsgNr
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_CapiToApplication
void Md_DebugCapiToApplication
       ( int                 AktionsNummer,
         long                TicValue,
         int                 MsgTyp,
         int                 MsgRegTyp,
         int                 ApplId,
         int                 Controller,
         int                 MsgNr
       )
{
    CA_PRINTF( MMd_Preamble("[--]%s%s->Appl(ApplId=%d, Ctrl=%x MsgNr=%x)"),
               CAPIMSGTYPE(MsgTyp), CAPIMSGREQTYPE(MsgRegTyp),
               ApplId, Controller, MsgNr
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_CapiToApplication */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages
void Md_DebugCapiIncomingMessages
     ( int                   AktionsNummer,
       long                  TicValue,
       int                   ChanId,
       int                   Message,
       int32                 Param1,
       int32                 Param2
     )
{
    CA_PRINTF( MMd_Preamble("[%x]Cap:%s(%p-%p)"), ChanId, MSGTYPE(Message),
               Param1, Param2
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SourcePosition || MDebug_HistoryAfterLoading
extern void Md_SourcePosition
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         char                *FileName,
         int                 Zeile
       )
{
    CA_PRINTF( MMd_Preamble("[%x]SourcePosition:%s@%d"), ChanId,
               FileName, Zeile
             );
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static void Md_DebugStop
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 StopName,
         int                 StopLine
       )
{
    char                     Name[1000] = "???";

    if (((char *) StopName) != NULL)
    {
        strncpy(Name, (char *) StopName, 255);
    }
    Name[254] = '\0';
    CA_PRINTF(MMd_Preamble("[%x]Stop @ %s in %d"), ChanId, Name, StopLine);
    AktionsNummer = AktionsNummer;
    TicValue = TicValue;
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static void Md_DebugUnknown
       (TMd_Entry            *TableEntry)
{
    #define AktionsNummer    TableEntry->Aktionsnummer
    #define TicValue         TableEntry->TicValue
    #define MdChan           TableEntry->Value[0]
    #define MdKennung        TableEntry->Value[1]
    #define MdPar1           TableEntry->Value[2]
    #define MdPar2           TableEntry->Value[3]
    #define MdPar3           TableEntry->Value[4]
    #define MdPar4           TableEntry->Value[5]
    #define MdPar5           TableEntry->Value[6]
    CA_PRINTF
    ( MMd_Preamble("[%x]MDebug:Inval Message A=%x(%p, %p, %p, %p, %p)"),
      MdChan, MdKennung, MdPar1, MdPar2, MdPar3, MdPar4, MdPar5
    );
    #undef MdChan
    #undef MdKennung
    #undef MdPar1
    #undef MdPar2
    #undef MdPar3
    #undef MdPar4
    #undef MdPar5
    #undef AktionsNummer
    #undef TicValue
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 * Return TRUE, falls Ausgabe erfolgte. FALSE, falls keine Ausgabe und damit
 * kein Prozess-Scheduling nîtig.
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static BOOL Md_ShowOne
     (TMd_Entry              *TableEntry)
{
    #define MdChan           TableEntry->Value[0]
    #define MdKennung        TableEntry->Value[1]
    #define MdPar1           TableEntry->Value[2]
    #define MdPar2           TableEntry->Value[3]
    #define MdPar3           TableEntry->Value[4]
    #define MdPar4           TableEntry->Value[5]
    #define MdPar5           TableEntry->Value[6]
    #if MDebug_TimeStamps
    #define TicValue         TableEntry->TicValue
    #else /* MDebug_TimeStamps */
    #define TicValue         0
    #endif /* MDebug_TimeStamps */
    switch (MdKennung)
    {
        case CMd_E2X75ScanTxIrqFrame :
            /* MdPar2 und MdPar3 bilden zusammen den TxBuffer. */
            Md_DebugE2X75ScanTxIrqFrame
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1,
              (BYTE *) &MdPar2, MdPar4
            );
            return TRUE;
        case CMd_E2X75ScanRxFrame :
            Md_DebugE2X75ScanRxFrame
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4, MdPar5
            );
            return TRUE;
        case CMd_E2X75ScanRxIrqFrame :
            Md_DebugE2X75ScanRxIrqFrame
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1,
              (BYTE *) &MdPar2
            );
            return TRUE;
        case CMd_Stop :
            Md_DebugStop
            (TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2);
            return TRUE;
        case CMd_E2QueueToE3 :
            Md_DebugE2QueueToE3
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_SourcePosition :
            Md_SourcePosition
            ( TableEntry->Aktionsnummer, TicValue, MdChan, (char *) MdPar1,
              MdPar2
            );
            return TRUE;
        case CMd_E2SetProtokoll :
            Md_DebugE2SetProtokoll
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_E2QueueToE1 :
            Md_DebugE2QueueToE1
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_E2ShowPendingCrFreeReq :
            Md_DebugE2ShowPendingCrFreeReq
            (TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2);
            return TRUE;
        case CMd_E2IncomingMessages :
            Md_DebugE2IncomingMessages
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4, MdPar5
            );
            return TRUE;
        case CMd_X25X31RmDataInd :
            Md_DebugX25X31RmDataInd
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4
            );
            return TRUE;
        case CMd_X25X31PmDataInd :
            Md_DebugX25X31PmDataInd
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4, MdPar5
            );
            return TRUE;
        case CMd_X25X31QueueToE2 :
            Md_DebugX25X31QueueToE2
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_X25X31QueueToCapi :
            Md_DebugX25X31QueueToCapi
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_B3NoX25QueueToCapi :
            Md_DebugB3NoX25QueueToCapi
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_B3NoX25IncomingMessages :
            Md_DebugB3NoX25IncomingMessages
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4
            );
            return TRUE;
        case CMd_B3NoX25QueueToB2 :
            Md_DebugB3NoX25QueueToB2
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_X25X31IncomingMessages :
            Md_DebugX25X31IncomingMessages
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3, MdPar4, MdPar5
            );
            return TRUE;
        case CMd_ApplicationToCapi :
            Md_DebugApplicationToCapi
            ( TableEntry->Aktionsnummer, TicValue, MdPar1, MdPar2, MdPar3,
              MdPar4, MdPar5
            );
            return TRUE;
        case CMd_CapiToApplication :
            Md_DebugCapiToApplication
            ( TableEntry->Aktionsnummer, TicValue, MdPar1, MdPar2, MdPar3,
              MdPar4, MdPar5
            );
            return TRUE;
        case CMd_CapiIncomingMessages :
            Md_DebugCapiIncomingMessages
            ( TableEntry->Aktionsnummer, TicValue, MdChan, MdPar1, MdPar2,
              MdPar3
            );
            return TRUE;
        case CMd_TimerStart :
        case CMd_TimerStop :
        case CMd_TimerIndication :
            Md_DebugTimer
            ( TableEntry->Aktionsnummer, TicValue, MdChan,
              MdKennung, MdPar1, MdPar2, MdPar3
            );
            return TRUE;
        #define AktionsNummer    TableEntry->Aktionsnummer
        #define MMd_TemporaereAusgabe(Offset, String) \
                case CMd_Temporaer + Offset : \
                    CA_PRINTF \
                    ( MMd_Preamble(String), MdChan, MdPar1, MdPar2, MdPar3, \
                      MdPar4, MdPar5 \
                    ); \
                    return TRUE
        MMd_TemporaereAusgabe
        (0, "[%x]MDebug: CMd_Temporaer + 0 (%p, %p, %p, %p, %p)");
        #undef AktionsNummer
        #undef MMd_TemporaereAusgabe
        default :
            Md_DebugUnknown(TableEntry);
            return TRUE;
    }
    #undef TicValue
    #undef MdChan
    #undef MdKennung
    #undef MdPar1
    #undef MdPar2
    #undef MdPar3
    #undef MdPar4
    #undef MdPar5
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
void Md_Add
     ( int                   ChanId,
       ...
     )
{
    TMd_Entry                *Element;
    TMd_Channel              *Md_InfoChannel;
    static int               NoAddCount = 0;
    #if defined(T1_D)
    #define CMd_InfoTimeout  100
    #else /* defined(T1_D) */
    #define CMd_InfoTimeout  10000
    #endif /* defined(T1_D) */

    /* Struktur per ChanId adressieren */
    MMd_SelectChannel(ChanId);
    EnterCritical();
    if (VMd_Printed || Md_IsDestroyed() || VMd_Stopped)
    {
        LeaveCritical();
        if (NoAddCount++ > CMd_InfoTimeout)
        {
            CA_PRINTF("NoDebug");
            NoAddCount = 0;
        }
        return;
    }
    Element = &VMd_Entry[VMd_NextFree++];
    if (VMd_NextFree >= CMd_CountItems)
    {
        VMd_NextFree = 0;
        VMd_Overrun++;
    }
    Element->Aktionsnummer = VMd_Eindeutig++;
    LeaveCritical();
    #if MDebug_TimeStamps
    Element->TicValue = MMd_GetTimerUnits();
    #endif /* MDebug_TimeStamps */
    memcpy(&(Element->Value[0]), &ChanId, CMd_CountParams * sizeof(int));
    if ((Element->Value[1] == CMd_E2SetProtokoll) && ChM_IsBChan(ChanId))
    {
        memcpy( &VMd_BProtocolInfo[ChanId], &Element->Value[2],
                sizeof(TMd_BProtocolInfo)
              );
    }
    if (Md_PanicInFreeBuffer() || (VMd_NextFree > CMd_CountItems))
    {
        CA_PRINTF(MMd_PreambleFix("StackHistory Zerstîrung festgestellt"));
        Md_Show();
    }
    #undef CMd_InfoTimeout
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
void Md_Stop
     ( int                   ChanId,
       char                  *Name,
       int                   Line
     )
{
    if (! VMd_Stopped)
    {
        CA_PRINTF("Debugger wurde angehalten");
    }
    EnterCritical();
    Md_Add(ChanId, CMd_Stop, (int32) Name, Line);
    VMd_Stopped = TRUE;
    LeaveCritical();
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static char *Md_FlaggenTyp
       (int                  Index)
{
    switch (Index)
    {
        #if defined(T1)
        case CMd_FlaggeScheduler :
            return "Scheduler";
        case CMd_FlaggeTimer :
            return "Timer";
        case CMd_FlaggeRpcFunktion :
            return "RpcFkt";
        case CMd_FlaggeServer :
            return "Server";
        case CMd_FlaggeMessageServer :
            return "MessageServer";
        #endif /* defined(T1) */
        #if defined(T1_B)
        case CMd_FlaggeIrqHandler :
            return "IrqHandler";
        #endif /* defined(T1_B) */
        #if defined(T1_T)
        case CMd_FlaggeApplHandler :
            return "ApplHandler";
        #endif /* defined(T1_T) */
        default :
            return "???";
    }
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static void Md_ShowAllChannelsAndGlobalInfo
       ( int                  StartChannel,
         int                  EndChannel
       )
{
    int                      Index;
    int                      ChanIdStruktur;
    TMd_Channel              *Md_InfoChannel;

    CA_PRINTF(MMd_PreambleFix("StackHistory wird ausgegben"));
#   if MDebug_TimeStamps
    CA_PRINTF
    ( MMd_PreambleFix("Zeitabgleich: TimeTProzessor=%x TimeProzessor=%x"),
      VMd_ProzessorTTime[0], VMd_ProzessorTime[0]
    );
#   endif /* MDebug_TimeStamps */
    CA_PRINTF(MMd_PreambleFix(CMd_Version));
    EnterCritical();
    if (Md_IsDestroyed())
    {
        LeaveCritical();
        CA_PRINTF(MMd_PreambleFix("Da StackHistory zerstîrt...Fertig"));
        return;
    }
    LeaveCritical();
    CA_PRINTF(MMd_PreambleFix("START-OF-HISTORY in %d Listen"), CMd_ChanIds);
    for ( ChanIdStruktur = StartChannel; ChanIdStruktur <= EndChannel;
          ChanIdStruktur++
        )
    {
        /* Struktur per Index adressieren */
        MMd_SelectChannelStruct(ChanIdStruktur);
        #if ! MDebug_HistoryAfterLoadingSplitt
        VMd_ChanId = ChanIdStruktur;
        #endif /* ! MDebug_HistoryAfterLoadingSplitt */
        CA_PRINTF
        ( MMd_PreambleFix("[%x]HISTORY:...Overrun=%x....LastNumbered=%x"),
          VMd_ChanId, VMd_Overrun, VMd_Eindeutig - 1
        );
        if (VMd_Overrun != 0)
        {
            for (Index = VMd_NextFree; Index < CMd_CountItems; Index++)
            {
                if (Md_ShowOne(&VMd_Entry[Index]))
                {
                    #if (! MDebug_HistoryFritzKarte)
                    thread_deschedule();
                    ProcWait(300);
                    #endif /* (! MDebug_HistoryFritzKarte) */
                }
            }
        }
        for (Index = 0; Index < VMd_NextFree; Index++)
        {
            if (Md_ShowOne(&VMd_Entry[Index]))
            {
                #if (! MDebug_HistoryFritzKarte)
                thread_deschedule();
                ProcWait(300);
                #endif /* (! MDebug_HistoryFritzKarte) */
            }
        }
        CA_PRINTF(MMd_PreambleFix("END-OF-HISTORY...."));
    }
    #if defined(T1_B)
    CA_PRINTF(MMd_PreambleFix("Protokolle der BChannels bei SetProtocol()"));
    CA_PRINTF(MMd_PreambleFix("- UnberÅcksichtigt: Protokollswitches"));
    for ( ChanIdStruktur = 0; ChanIdStruktur < B_MAXCHANNEL;
          ChanIdStruktur++
        )
    {
        CA_PRINTF( MMd_PreambleFix("[%x]Proto=%d, Initiator=%d B3IsX25=%d"),
                   ChanIdStruktur, VMd_BProtocolInfo[ChanIdStruktur].B2Proto,
                   VMd_BProtocolInfo[ChanIdStruktur].Initiator,
                   VMd_BProtocolInfo[ChanIdStruktur].B3IsX25
                 );
    }
    #endif /* defined(T1_B) */
    for (Index = 0; Index < 10; Index++)
    {
        if (VMd_Flagge[Index] != 0)
        {
            if (VMd_Flagge[Index] >= 10000)
            {
                CA_PRINTF
                ( MMd_PreambleFix("[--]Flagge[%x/%s] idle @ %d"), Index,
                  Md_FlaggenTyp(Index), VMd_Flagge[Index] - 10000
                );
            }
            else
            {
                CA_PRINTF
                ( MMd_PreambleFix("[--]Flagge[%x/%s] busy @ %d"), Index,
                  Md_FlaggenTyp(Index), VMd_Flagge[Index]
                );
            }
        }
    }
    CA_PRINTF(MMd_PreambleFix("StackHistory fertig"));
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
void Md_ShowChan
     (int                    ChanId)
{
    EnterCritical();
    if (VMd_Printed)
    {
        LeaveCritical();
        return;
    }
    VMd_Printed = TRUE;
    VMd_Stopped = TRUE;
    LeaveCritical();
    Md_ShowAllChannelsAndGlobalInfo(ChanId, ChanId);
    /* Kennung zerstîren, damit nÑchster Treiberload nicht erneut ausgibt */
    VMd_Kennung[2] = CMd_Kennung2 + 1;
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
void Md_Show(void)
{
    EnterCritical();
    if (VMd_Printed)
    {
        LeaveCritical();
        return;
    }
    VMd_Printed = TRUE;
    VMd_Stopped = TRUE;
    LeaveCritical();
    Md_ShowAllChannelsAndGlobalInfo(0, CMd_ChanIds - 1);
    /* Kennung zerstîren, damit nÑchster Treiberload nicht erneut ausgibt */
    VMd_Kennung[2] = CMd_Kennung2 + 1;
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryFlaggen
void Md_OrtFlagge
     ( int                   Ort,
       int                   Flagge
     )
{
    EnterCritical();
    if (VMd_Printed || Md_IsDestroyed() || VMd_Stopped)
    {
        LeaveCritical();
        return;
    }
    LeaveCritical();
    if (Ort < CMd_AnzahlFlaggen)
    {
        VMd_Flagge[Ort] = Flagge;
    }
}
#endif /* MDebug_HistoryFlaggen */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
static void Md_ResetForNewRecording
       ( char                *Aktion,
         BOOL                PanicImBuffer
       )
{
    int                      ChanIdStruktur;
    TMd_Channel              *Md_InfoChannel;
    int                      Index;

    for ( ChanIdStruktur = 0; ChanIdStruktur < CMd_ChanIds;
          ChanIdStruktur++
        )
    {
        /* Struktur per Index adressieren */
        MMd_SelectChannelStruct(ChanIdStruktur);
        memset(&VMd_Channel[ChanIdStruktur], 0, sizeof(TMd_Channel));
        #if MDebug_HistoryAfterLoadingSplitt
        switch (ChanIdStruktur)
        {
            case CMd_DChanId :
                VMd_ChanId = CMd_DChanId;
                break;
            #if defined(X31)
            case ChC_IsDBChan0 :
                VMd_ChanId = ChC_IsDBChan0;
                break;
            #endif /* defined(X31) */
#           if defined(DTRANSP_OVER_B)
            case ChC_IsDOverBChan :
                VMd_ChanId = ChC_IsDOverBChan;
                break;
#           endif /* defined(DTRANSP_OVER_B) */
            default :
                VMd_ChanId = ChanIdStruktur;
                break;
        }
        #endif /* MDebug_HistoryAfterLoadingSplitt */
        VMd_Overrun = 0;
        VMd_Eindeutig = 0;
    }
    VMd_Kennung[0] = CMd_Kennung0;
    VMd_Kennung[1] = CMd_Kennung1;
    VMd_Kennung[2] = CMd_Kennung2;
    #if MDebug_TimeStamps
    if (PanicImBuffer)
    {
        VMd_ProzessorTTime[0] = 0;
        VMd_ProzessorTime[0] = 0;
        VMd_ProzessorTTime[1] = 0;
        VMd_ProzessorTime[1] = 0;
    }
    else
    {
        VMd_ProzessorTTime[0] = VMd_ProzessorTTime[1];
        VMd_ProzessorTime[0] = VMd_ProzessorTime[1];
    }
    #else
    PanicImBuffer = PanicImBuffer;
    #endif /* MDebug_TimeStamps */
    VMd_Printed = FALSE;
    VMd_Stopped = FALSE;
    memcpy(VMd_DebugWithVersion, &CMd_Version[13], 5);
    for (Index = 0; Index < B_MAXCHANNEL; Index++)
    {
        VMd_BProtocolInfo[Index].B2Proto = 0;
        VMd_BProtocolInfo[Index].Initiator = FALSE;
        VMd_BProtocolInfo[Index].B3IsX25 = FALSE;
    }
    for (Index = 0; Index < CMd_AnzahlFlaggen; Index++)
    {
        VMd_Flagge[Index] = 0;
    }
    CA_PRINTF(MMd_PreambleFix("Stackhistory %s"), Aktion);
    CA_PRINTF
    ( MMd_PreambleFix
      ("Auf %d Liste(n) werden je max. %d EintrÑge gespeichert"),
      CMd_ChanIds, CMd_CountItems
    );
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading && (! MDebug_HistoryFritzKarte)
static void Md_ProzessZurAusgabeDerDatenNachNSekunden
       (Process              *Prozess)
{
    Prozess = Prozess;
    VMd_Stopped = TRUE;
    CA_PRINTF( MMd_PreambleFix("StackHistory in ca. %d Sek"),
               CMd_WaitSecondsTilFirstMessage
             );
    ProcWait(CMd_TicsPerSecLow * CMd_WaitSecondsTilFirstMessage);
    Md_ShowAllChannelsAndGlobalInfo(0, CMd_ChanIds - 1);
    Md_ResetForNewRecording("*** Reset ***", FALSE);
}
#endif /* MDebug_HistoryAfterLoading && (! MDebug_HistoryFritzKarte) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
BOOL Md_PanicInFreeBuffer(void)
{
    return (VMd_FreeBuffer[0] != CMd_FirstFreeMuster)
           || (VMd_FreeBuffer[1] != CMd_FirstFreeMuster)
           || ( VMd_FreeBuffer[CMd_FirstFree >> 1]
                != CMd_FirstFreeMuster
              )
           || ( VMd_FreeBuffer[CMd_FirstFree - 10]
                != CMd_FirstFreeMuster
              )
           || (memcmp(&CMd_Version[13], VMd_DebugWithVersion, 5) != 0);
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
void Md_Init(void)
{
    BOOL                     PanicInFreeBuffer;

    /* Probleme beim öbersetzen auffangen. */
    assert( CMd_BufferHeader
            >= ( sizeof(TMd_InfoForAll)
                 + (sizeof(TMd_ChannelHead) * CMd_ChanIds)
               )
          );
    CA_PRINTF(MMd_PreambleFix("Md_Init BaseAdr=%p"), CMd_BufferAdr);
    #if MDebug_HistoryFritzKarte
    /* Nach neuladen ist der Buffer immer uninitialisiert ! */
    PanicInFreeBuffer = TRUE;
    #else /* MDebug_HistoryFritzKarte */
    PanicInFreeBuffer = Md_PanicInFreeBuffer();
    if (PanicInFreeBuffer)
    {
        CA_PRINTF
        ( MMd_PreambleFix("StackHistory Panic in Buffer(%x %x %x)"),
          VMd_Kennung[0], VMd_Kennung[1], VMd_Kennung[2]
        );
    }
    #endif /* MDebug_HistoryFritzKarte */
    memset(&VMd_FreeBuffer, CMd_FirstFreeMuster, CMd_FirstFree);
    if (PanicInFreeBuffer || Md_IsDestroyed())
    {
        Md_ResetForNewRecording("*** Initialisiert ***", TRUE);
        return;
    }
    #if ! MDebug_HistoryFritzKarte
    CA_PRINTF(MMd_PreambleFix(CMd_Version));
    ProcRun(ProcAlloc(Md_ProzessZurAusgabeDerDatenNachNSekunden, 2048, 0));
    #endif /* ! MDebug_HistoryFritzKarte */
}
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
static void Md_ManuIndToOs
       ( _cword              ApplId,
         _cdword             Controller
       )
{
    static USHORT            NewMsgNumber = 0;
    _cmsg                    cmsg;
    _cstruct                 ManuData;

    if (MMd_ManuIndFilled == 0)
    {
        return;
    }
    EnterCritical();
    ManuData = (_cstruct) MMd_ManuIndBuffer[MMd_ManuIndNextReadBuffer];
    MMd_ManuIndBuffer[MMd_ManuIndNextReadBuffer] = NULL;
    /* Ein Buffer wird jetzt wieder frei. */
    MMd_ManuIndFilled--;
    MMd_ManuIndNextBuffer(MMd_ManuIndNextReadBuffer);
    LeaveCritical();
    NewMsgNumber++;
    MANUFACTURER_IND
    ( &cmsg, ApplId, NewMsgNumber, Controller, NewMsgNumber, (_cdword) 0,
      (_cdword) 1, ManuData
    );
    CA_FREE(ManuData);
}
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
void Md_ManuIndStore
     ( char                  *Text,
       TMd_ManuIndParameter  *Parameter
     )
{
    BYTE                     *WritePos;
    USHORT                   CStructLength;
    BYTE                     AnzahlLaengenBytes;
    USHORT                   LengthText;
    TMd_ManuIndParameter     *CurrParameter;
    USHORT                   LengthParameter;
    BOOL                     FreeBufferFirst;

    EnterCritical();
    FreeBufferFirst = MMd_ManuIndFilled >= CMd_MaxManuInd;
    if (FreeBufferFirst)
    {
        /* Alle Buffer gefÅllt. Dem Read den Recycled-Buffer wegnehmen! */
        MMd_ManuIndFilled--;
        MMd_ManuIndNextBuffer(MMd_ManuIndNextReadBuffer);
    }
    LeaveCritical();
    if (FreeBufferFirst)
    {
        /* élteste Message lîschen. */
        assert(MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer] != NULL);
        CA_FREE(MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer]);
        MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer] = NULL;
    }
    LengthText = strlen(Text);
    LengthParameter = 0;
    CurrParameter = Parameter;
    while (CurrParameter->Length != 0)
    {
        LengthParameter += CurrParameter->Length;
        CurrParameter++;
    }
    /* Berechne LÑnge */
    CStructLength = (USHORT)
                    ( strlen(CMd_ManuIndKennung) + LengthText + sizeof(BYTE)
                      + LengthParameter
                    );
    AnzahlLaengenBytes = (CStructLength < 255)
                         ? sizeof(BYTE) : sizeof(BYTE) + sizeof(_cword);
    /* Allozierung des Buffers */
    MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer] = CA_MALLOC
                                                    ( AnzahlLaengenBytes
                                                      + CStructLength
                                                    );
    if (MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer] == NULL)
    {
        return;
    }
    WritePos = MMd_ManuIndBuffer[MMd_ManuIndNextWriteBuffer];
    if (CStructLength < 255)
    {
        /* _cstruct-Len von Manufactor-specific */
        *WritePos = (BYTE) CStructLength;
        WritePos++;
    }
    else
    {
        *(WritePos++) = (BYTE) 0xff;
        SET_WORD(WritePos, CStructLength);
        WritePos = WritePos + sizeof(_cword);
    }
    /* Inhalt von Manufactor-specific. Zuerst die Kennung. */
    memcpy(WritePos, CMd_ManuIndKennung, strlen(CMd_ManuIndKennung));
    WritePos += strlen(CMd_ManuIndKennung);
    /* Text anhÑngen. \0 gleichzeitig Trennung von den Parameter[n]. */
    memcpy(WritePos, Text, LengthText + sizeof(char));
    WritePos += (LengthText + sizeof(char));
    while (Parameter->Length != 0)
    {
        /* Parameter anhÑngen. */
        memcpy(WritePos, (char *) Parameter->Adresse, Parameter->Length);
        WritePos += Parameter->Length;
        Parameter++;
    }
    EnterCritical();
    /* Wieder ein Buffer belegt. */
    MMd_ManuIndFilled++;
    /* Das nÑchste Mal einen anderen Buffer */
    MMd_ManuIndNextBuffer(MMd_ManuIndNextWriteBuffer);
    LeaveCritical();
}
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 * TRUE: Message verarbeitet.
 * FALSE: Message weiterleiten.
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
BOOL Md_ManuRespIsLocal
     (_cmsg                  *cmsg)
{
    BYTE                     *Next;

    if ( (cmsg->Command != CAPI_MANUFACTURER)
         || (cmsg->Subcommand != CAPI_RESP)
       )
    {
        #if (! MDebug_ManuFacturerByNumber)
        /* Nachschauen, ob DebugInfos vorhanden sind. */
        Md_ManuIndToOs(cmsg->ApplId, cmsg->adr.adrController);
        #endif /* (! MDebug_ManuFacturerByNumber) */
        return FALSE;
    }
    Next = cmsg->ManuData;
    /* Zu kleine LÑnge (oder gar keine LÑnge) */
    if ((*Next) < strlen(CMd_ManuIndKennung))
    {
        #if (! MDebug_ManuFacturerByNumber)
        /* Nachschauen, ob DebugInfos vorhanden sind. */
        Md_ManuIndToOs(cmsg->ApplId, cmsg->adr.adrController);
        #endif /* (! MDebug_ManuFacturerByNumber) */
        return FALSE;
    }
    Next++;
    if (memcmp(Next, CMd_ManuIndKennung, strlen(CMd_ManuIndKennung)) == 0)
    {
        /* Unsere ManuInd bestÑtigt. */
        Md_ManuIndToOs(cmsg->ApplId, cmsg->adr.adrController);
        return TRUE;
    }
    return FALSE;

}
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
void Md_ManuExit(void)
{
    USHORT                   Index;

    for (Index = 0; Index < MMd_ManuIndFilled; Index++)
    {
        CA_FREE(MMd_ManuIndBuffer[MMd_ManuIndNextReadBuffer]);
        MMd_ManuIndNextBuffer(MMd_ManuIndNextReadBuffer);
    }
    memset(&Md_DebugManuIndInfo, 0, sizeof(Md_DebugManuIndInfo));
}
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
BOOL Md_KommandoCall
     ( TMd_KommandoCallValue Auftrag,
       BYTE                  Parameter[4],
       USHORT                ApplId,
       ULONG                 Controller
     )
{
    #if MDebug_HistoryAfterLoading && defined(T1)
    int                      ChanId;
    #endif /* MDebug_HistoryAfterLoading && defined(T1) */

    #if defined(T1_T)
    Md_KommandoCallToBProzessor(Auftrag, Parameter);
    Md_KommandoCallToDProzessor(Auftrag, Parameter);
    #endif /* defined(T1_T) */
    switch (Auftrag)
    {
        #if MDebug_HistoryAfterLoading && defined(T1)
        case 0x3031 :
            /* SpecialNumber01y mit y=BChan -> MMd_Stop(y). */
            CA_PRINTF( "%s:AvmTrigger-Auftrag(01): Md_Stop()",
                       MMd_PreambleFix(CMd_Version)
                     );
            ChanId = (int) (Parameter[0] & 0xff);
            if ((ChanId >= '0') && (ChanId <= '9'))
            {
                /* Channels 0-9 */
                ChanId = ChanId - '0';
            }
            else
            {
                if ((ChanId >= 'A') && (ChanId <= 'T'))
                {
                    /* Channels 10-29 durch Gro·buchstaben */
                    ChanId = ChanId - 'A' + 10;
                }
                else
                {
                    if ((ChanId >= 'a') && (ChanId <= 't'))
                    {
                       /* Channels 10-29 durch Kleinbuchstaben */
                        ChanId = ChanId - 'a' + 10;
                    }
                    else
                    {
                        /* Falsche ChanId angegeben */
                        ChanId = 0xff;
                    }
                }
            }
            MMd_Stop(ChanId);
            return TRUE;
        #endif /* MDebug_HistoryAfterLoading && defined(T1) */
        #if CMEM_ShowAllocedBlocks && (! defined(T1))
        case 0x3032 :
            CA_PRINTF
            ( "%s:AvmTrigger-Auftrag(02): MEM_SubPrintUsed()",
              MMd_PreambleFix(CMd_Version)
            );
            /* SpecialNumber02 -> Ausgabe der von MemSub belegten Blîcke. */
            MEM_SubPrintUsed(NULL, __FILE__, __LINE__);
            return TRUE;
        #endif /* CMEM_ShowAllocedBlocks && (! defined(T1)) */
#       if CMd_T1Speichertest && defined(T1_B)
        case 0x3033 :
            CA_PRINTF
            ( "%s:T1-%c InitBoosterMemoryTest", MMd_PreambleFix(CMd_Version),
              CMd_BoardKennung
            );
            Rpc_InitSpeichertest();
            return TRUE;
#       endif /* CMd_T1Speichertest && defined(T1_B) */
#       if CMd_T1Speichertest && defined(T1_B)
        case 0x3034 :
            CA_PRINTF
            ( "%s:T1-%c StopBoosterMemoryTest", MMd_PreambleFix(CMd_Version),
              CMd_BoardKennung
            );
            Rpc_StopSpeichertest();
            return TRUE;
#       endif /* CMd_T1Speichertest && defined(T1_B) */
#       if CMd_T1Speichertest && defined(T1_B)
        case 0x3035 :
            CA_PRINTF
            ( "%s:T1-%c Rpc_ShowRangesSpeichertest",
              MMd_PreambleFix(CMd_Version), CMd_BoardKennung
            );
            Rpc_ShowRangesSpeichertest();
            return TRUE;
#       endif /* CMd_T1Speichertest && defined(T1_B) */
        #if MDebug_ManuFacturerByNumber
        case 0x3036 :
            CA_PRINTF
            ("AvmTrigger-Auftrag(06): Gesammelte Debugs->ManuInd\n");
            Md_ManuIndToOs(ApplId, Controller);
            return TRUE;
        #endif /* MDebug_ManuFacturerByNumber */
        #if MDebug_ManuFacturerByNumber
        case 0x3037 :
            CA_PRINTF
            ( "AvmTrigger-Auftrag(07): #Gesammelter Debugs->ManuInd=%d\n",
              MMd_ManuIndFilled
            );
            return TRUE;
        #endif /* MDebug_ManuFacturerByNumber */
        default :
            /* Ist nicht fÅr uns */
            Parameter = Parameter;
            ApplId = ApplId;
            Controller = Controller;
            return FALSE;
    }
}
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 * 4-5stellige Rufnummer vom Typ: 89xx[y]. Wobei xx der Auftrag und y der
 * Parameter ist.
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
BOOL Md_IsKommando
     ( char                  *CalledPartyNumber,
       USHORT                ApplId,
       ULONG                 Controller
     )
{
    TMd_KommandoCallValue    Auftrag;
    BYTE                     Parameter[5];
    BYTE                     *Next;
    USHORT                   Laenge;
    char                     *SpecialNumber;
    unsigned int             SpecialNumberSize;
    unsigned int             MinimimSize;
    unsigned int             MaximumSize;

    SpecialNumber = CMd_SpecialTriggerCallNumber;
    SpecialNumberSize = CMd_BaseLengthSpecialTriggerCallNumber;
    MinimimSize = CMd_MinLengthSpecialTriggerCallNumber;
    MaximumSize = CMd_MaxLengthSpecialTriggerCallNumber;
#   if defined(T1)
    if (FV2[0] == 1)
    {
        SpecialNumber = CMd_SpecialT1Fv2TriggerCallNumber;
        SpecialNumberSize = CMd_BaseLengthSpecialT1Fv2TriggerCallNumber;
        MinimimSize = CMd_MinLengthSpecialT1Fv2TriggerCallNumber;
        MaximumSize = CMd_MaxLengthSpecialT1Fv2TriggerCallNumber;
    }
#   endif /* defined(T1) */
    if ( ( (CalledPartyNumber[0] < MinimimSize)
           || (CalledPartyNumber[0] > MaximumSize)
         )
         /* Unter Linux kommt hier 0x81, sonst 0x80. */
         || ( ((CalledPartyNumber[1] & 0xff) != 0x80)
              && ((CalledPartyNumber[1] & 0xff) != 0x81)
            )
         || ( memcmp( &CalledPartyNumber[2], SpecialNumber,
                      SpecialNumberSize - sizeof(char)
                    ) != 0
            )
       )
    {
        /* Ist nicht fÅr uns */
        return FALSE;
    }
    Next = (BYTE *) &CalledPartyNumber[SpecialNumberSize + sizeof(char)];
    Auftrag = (Next[0] << 8) | Next[1];
    Next += 2;
    Laenge = ((USHORT) CalledPartyNumber[0]) - SpecialNumberSize;
    memset(Parameter, 0, sizeof(Parameter));
    memcpy(Parameter, Next, Laenge);
    CA_PRINTF( "Os=%s:Sondernummer=%s(Auftrag=%x, Parameter=%s) selektiert",
               ((CalledPartyNumber[1] & 0xff) == 0x81) ? "Unix" : "Win",
               SpecialNumber, Auftrag, Parameter
             );
    if (Md_KommandoCall(Auftrag, Parameter, ApplId, Controller))
    {
        CA_PRINTF
        ("Sondernummer->ConnectConf(Infovalue=ERR_OSResource)");
        return TRUE;
    }
    return FALSE;
}
#endif /* MDebug_SpecialTriggerCallNumber */
