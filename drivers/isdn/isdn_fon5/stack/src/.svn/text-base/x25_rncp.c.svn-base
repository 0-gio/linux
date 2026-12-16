/*---------------------------------------------------------------------------*\

 * $Id: x25_rncp.c 1.11 2006/02/16 18:00:47Z strevisany Exp $

 * $Log: x25_rncp.c $
 * Revision 1.11  2006/02/16 18:00:47Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.10  2001/01/23 10:18:13Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.9  2000/03/10 13:38:22Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.8  1999/09/06 13:10:54Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.7  1999/03/02 13:02:13  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.6  1999/02/25 13:25:20  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.5  1998/01/16 15:26:12  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1997/06/03 14:25:10  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.3  1997/03/14 14:49:05  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.2  1996/03/14 14:16:16  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Aufruf der entsprechenden _fxxx Funktionen
 * Revision 1.1  1996/03/08 16:22:18  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include "x25.h"
#include "x25_rmac.h"
#include "err20.h"
/*-------------------------------------------------------------------------*\
 * PrÅft, ob die Parameter mîglich im Sinne der X25 sind. Hier wird
 * n i c h t geprÅft, ob die Daten ein Widerspruch irgendwelchen internen
 * EinschrÑnkungen haben (z.B. PMachine darf nur WindowSize = 2 fahren).
 * Diese PrÅfung mu· extern erfolgen.
 * Ncpi steht fÅr NetworkControlProtokolInformation und enthÑlt die
 * WindowSize und PaketSize.
 * Liefert INF_NoError oder INF_NCPINotSupported
\*-------------------------------------------------------------------------*/
static USHORT X25Rm_CheckNcpi
       ( BYTE                *Buffer,
         BYTE                Laenge
       )
{
    /* Scanner aufrufen. */
    if ( X25MSc_ScanPaket
         (&X25Pm_ScanPaket, Buffer, Laenge + X25CSc_MinPaketSize)
         != X25CSc_Okay
       )
    {
        /* Scanner hat Fehler gefunden */
        return INF_NCPINotSupported;
    }
    /* Die Facilitys auf verbotenes testen */
    return X25Pm_CheckFacilityToMaxValues
           (&X25VSc_Facility, X25C_TestWithMaxNcpi);
}
/*-------------------------------------------------------------------------*\
 * Sucht die Pending-Ncpi-Struktur die den Ncci enthÑlt
 * Ncpi steht fÅr NetworkControlProtokolInformation und enthÑlt die
 * WindowSize und PaketSize.
\*-------------------------------------------------------------------------*/
static X25TRm_NcpiListe *X25Rm_FindPendingNcpi
       (NCCI             Ncci)
{
    X25TRm_NcpiListe         *X25Rm_Ncpi;

    /* Erste Ncpi aus Ncpi-Liste selektieren */
    X25Rm_Ncpi = Liste_SelectFirst(X25VRm_PendingNcpis);
    /* Wenn noch ein Ncpi vorhanden */
    while (X25Rm_Ncpi != NULL)
    {
        if (X25Rm_Ncpi->Ncci == Ncci)
        {
            return X25Rm_Ncpi;
        }
        /* nÑchstes Ncpi selektieren */
        X25Rm_Ncpi = (X25TRm_NcpiListe *) X25MBu_ListeSelectNext(X25Rm_Ncpi);
    }
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Sucht die Pending-Ncpi-Struktur die den Ncci enthÑlt. Die Struktur wird
 * dann aus der Pending-Liste entfernt.
 * Ncpi steht fÅr NetworkControlProtokolInformation und enthÑlt die
 * WindowSize und PaketSize.
\*-------------------------------------------------------------------------*/
BYTE *X25Rm_GetNcpiAndForget
     ( NCCI                  Ncci,
       BYTE                  *NcpiLen
     )
{
    BYTE                     *NcpiInfo;
    X25TRm_NcpiListe         *X25Rm_Ncpi;

    /* Suche Ncpi aus Pending Ncpi-Liste */
    X25Rm_Ncpi = X25Rm_FindPendingNcpi(Ncci);
    if (X25Rm_Ncpi != NULL)
    {
        /* Entferne PendingNcpi aus PendingNcpi-Liste */
        Liste_Remove(&X25VRm_PendingNcpis, X25Rm_Ncpi);
        /* LÑnge ablegen */
        *NcpiLen = X25Rm_Ncpi->Pm.Laenge;
        NcpiInfo = X25Rm_Ncpi->Pm.Ncpi;
        /* Lîsche die Verwaltungsstruktur, PMachine hat eigene */
        MEM_SubFree(NULL, (BYTE *) X25Rm_Ncpi);
        return NcpiInfo;
    }
    *NcpiLen = 0;
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Pending Ncpis freigeben
\*-------------------------------------------------------------------------*/
void X25Rm_ClearAllPendingNcpi(void)
{
    X25TRm_NcpiListe         *X25Rm_Ncpi;

    for (;;)  /* EndlosLoop */
    {
        /* Ermittle den erste Pending NCPI und aus der Liste entfernen */
        X25Rm_Ncpi = Liste_RemoveFirst(&X25VRm_PendingNcpis);
        if (X25Rm_Ncpi == NULL)
        {
            /* Kein Pending NCPI mehr da */
            return;
        }
        /* Lîsche zuerst den NCPI-Inhalt */
        MEM_SubFree(NULL, X25Rm_Ncpi->Pm.Ncpi);
        /* Lîsche die Verwaltungsstruktur */
        MEM_SubFree(NULL, (BYTE *) X25Rm_Ncpi);
    }
}
/*-------------------------------------------------------------------------*\
 * Leer Verwaltungsstruktur fÅr PendingNcpi holen. Alten Pending-Ncpi
 * wegwerfen. In Liste einhÑngen
 * !! X25Rm_Current mu· gesetzt sein.
\*-------------------------------------------------------------------------*/
static USHORT X25Rm_GetOrReuseManagementMemory
       ( NCCI                Ncci,
         X25TRm_NcpiListe    *(*X25Rm_Ncpi)
       )
{
    /* Suche Ncpi aus Pending Ncpi-Liste */
    *X25Rm_Ncpi = X25Rm_FindPendingNcpi(Ncci);
    if (*X25Rm_Ncpi != NULL)
    {
        /* Alten Ncpi ggf. lîschen (NULL wird von MEM_SubFree geprÅft */
        MEM_SubFree(NULL, (*X25Rm_Ncpi)->Pm.Ncpi);
        /* Pointer auf NULL (Ncpi ist als Pm-Typ gespeichert) */
        (*X25Rm_Ncpi)->Pm.Ncpi = NULL;
    }
    else
    {
        /* Speicher fÅr neues Merkfeld zum Ncpi anlegen */
        *X25Rm_Ncpi = MEM_SubAlloc(NULL, sizeof(X25TRm_NcpiListe));
        if (*X25Rm_Ncpi == NULL)
        {
            /* Kein Memory gefunden */
            return ERR_OSResource;
        }
        /* in die Pending-Ncpi-Liste aufnehmen */
        Liste_Append(&X25VRm_PendingNcpis, *X25Rm_Ncpi);
        /* Merke Ncci */
        (*X25Rm_Ncpi)->Ncci = Ncci;
    }
    return INF_NoError;
}
/*-------------------------------------------------------------------------*\
 * Den X25-Ncpi-Teil in die Management-Stuktur abspeichern.
\*-------------------------------------------------------------------------*/
static USHORT X25Rm_StoreTransferPartOfNcpi
       ( X25TRm_NcpiListe    *X25Rm_Ncpi,
         PBYTE               Ncpi,
         USHORT              Reason
       )
{
    USHORT                   ReturnValue;

    /* Annahme, da· Fehler auftritt */
    ReturnValue = ERR_B3ProtocolParameterNotSupported;
    /* Brauche Speicher zum Speichern des Ncpi (fÅr den Ncpi-Check */
    /* wird gleich noch Speicher fÅr dem X25-Kopf mit angelegt */
    X25Rm_Ncpi->Pm.Ncpi = MEM_SubAlloc( NULL, X25Rm_Ncpi->Pm.Laenge
                                              + X25CSc_MinPaketSize
                                      );
    if (X25Rm_Ncpi->Pm.Ncpi != NULL)
    {
        /* Simulation eines CALL-REQ, MOD8, mit LCN=1. */
        /* Scanner kann Paket dann scannen, wenn der Rest okay ist */
        X25Rm_Ncpi->Pm.Ncpi[0] = X25B_BitMod8;
        X25Rm_Ncpi->Pm.Ncpi[1] = 0x01;
        switch (Reason)
        {
            case NL_RELEASE_REQ :
                X25Rm_Ncpi->Pm.Ncpi[2] = X25C_ClearReqInd;
                break;
            case NL_RESET_REQ :
                X25Rm_Ncpi->Pm.Ncpi[2] = X25C_ResetReqInd;
                break;
            case NL_ESTABLISH_REQ :
            case NL_ESTABLISH_RESP :
                X25Rm_Ncpi->Pm.Ncpi[2] = X25C_CallReq_IncomingCall;
                break;
            default :
                return INF_NCPINotSupported;
        }
        _fmemcpy ( &X25Rm_Ncpi->Pm.Ncpi[X25CSc_MinPaketSize],
                   &Ncpi[X25CSc_NcpiOffsetTransfer], X25Rm_Ncpi->Pm.Laenge
                 );
        /* Liefert INF_NoError oder INF_NCPINotSupported */
        ReturnValue = X25Rm_CheckNcpi
                      (X25Rm_Ncpi->Pm.Ncpi, X25Rm_Ncpi->Pm.Laenge);
    }
    if (ReturnValue != INF_NoError)
    {
        /* Bei NL_ESTABLISH_... mu· Ncpi stimmen. NL_RELEASE_REQ ignoriert */
        /* falschen Ncpi und antwortet mit einer Info. */
        switch (Reason)
        {
            case NL_ESTABLISH_REQ :
            case NL_ESTABLISH_RESP :
                return ERR_NCPINotSupported;
        }
    }
    /* Caller will wissen, ob Facilitys falsch sind */
    return ReturnValue;
}
/*-------------------------------------------------------------------------*\
 * Ncpi steht fÅr NetworkControlProtokolInformation und darf in dieser
 * Implementierung die WindowSize und PaketSize enthalten.
 * Der "alte" Ncpi wird zerstîrt. Ist Ncpi korrekt, wird er an die
 * PendingListe angehangen. SpÑter erzeugte (erste) PMachine kann Ncpi
 * auslesen.
 ***************************************************************************
 * Return INF_NoError          --- Ncpi ist okay (EingefÅgt bei Real-BChan)
 *         ************** Ncpi wird verworfen weil : *************
 *        ERR_OSResource       --- keine Resource vorhanden um Ncpi zu
 *                                 speichern
 *        INF_NCPINotSupported --- Ncpi fehlerhaft. Kann ohne Ncpi arbeiten
 *        ERR_NCPINotSupported --- Ncpi fehlerhaft.
\*-------------------------------------------------------------------------*/
USHORT X25Rm_SetNcpi
       ( BCHAN               BChan,
         NCCI                Ncci,
         PBYTE               Ncpi,
         USHORT              Reason
       )
{
    BYTE                     NcpiLaenge;
    X25TRm_NcpiListe         *X25Rm_Ncpi;
    USHORT                   ReturnValue;

    /* Der Ncpi enthÑlt als erstes Byte die Anzahl folgender Bytes. */
    NcpiLaenge = Ncpi[X25CSc_NcpiOffsetTotalLength];
    /* Selektiere die RMachine */
    X25Rm_Current = X25Rm_SelectRMachine(BChan);
    /* Leer Verwaltungsstruktur fÅr PendingNcpi holen. Alten Pending-Ncpi */
    /* wegwerfen. In Liste einhÑngen */
    if (X25Rm_GetOrReuseManagementMemory(Ncci, &X25Rm_Ncpi) == ERR_OSResource)
    {
        return ERR_OSResource;
    }
    /* Gibt es ein internen Ncpi (Lgcn-Pvc, Lcn-Pvc, DBit-Info) */
    /* und ggf. einen externen Ncpi (Facilitys) */
    if (NcpiLaenge >= X25CSc_NcpiOffsetLgcn)
    {
        /* Merke internen Ncpi */
        X25VRm_DBitUsage = Ncpi[X25CSc_NcpiOffsetDBitUsage];
        X25VRm_ChannelNumber = X25MSc_KonvertToChannelNumber
                               ( Ncpi[X25CSc_NcpiOffsetLcnNr],
                                 Ncpi[X25CSc_NcpiOffsetLgcn]
                               );
        X25VRm_ChannelIsPvc = X25VRm_ChannelNumber != 0;
        if (! X25VRm_ChannelIsPvc)
        {
            X25VRm_ChannelNumber = 0;
        }
        /* LÑnge des externen Ncpi */
        NcpiLaenge -= X25CSc_NcpiOffsetLcnNr;
    }
    else
    {
        /* Merke default - internen Ncpi */
        X25VRm_DBitUsage = 0;
        X25VRm_ChannelNumber = 0;
        X25VRm_ChannelIsPvc = FALSE;
        /* LÑnge des externen Ncpi */
        NcpiLaenge = 0;
    }
    /* Merke LÑnge */
    X25Rm_Ncpi->Pm.Laenge = NcpiLaenge;
    if (NcpiLaenge == 0)
    {
        /* LÑnge gleich Null -> keine gÅltige Adresse */
        X25Rm_Ncpi->Pm.Ncpi = NULL;
        /* Kein Fehler gefunden*/
        return INF_NoError;
    }
    /* Den X25-Ncpi-Teil in die Management-Stuktur abspeichern. */
    ReturnValue = X25Rm_StoreTransferPartOfNcpi(X25Rm_Ncpi, Ncpi, Reason);
    if (ReturnValue != INF_NoError)
    {
        X25Rm_Ncpi->Pm.Laenge = 0;
        /* Neuen oder alten Ncpi lîschen (Abfrage auf NULL wird */
        /* implizit von MEM_SubFree geprÅft */
        MEM_SubFree(NULL, X25Rm_Ncpi->Pm.Ncpi);
        /* Entferne PendingNcpi aus PendingNcpi-Liste */
        Liste_Remove(&X25VRm_PendingNcpis, X25Rm_Ncpi);
        /* Gib den Speicher fÅr den rottigen neuen Ncpi frei */
        MEM_SubFree(NULL, (BYTE *) X25Rm_Ncpi);
        /* Pointer auf NULL */
        X25Rm_Ncpi = NULL;
    }
    return ReturnValue;
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25RNCP_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
