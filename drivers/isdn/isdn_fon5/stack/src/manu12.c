/*---------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu12.c 1.12 2003/11/17 09:34:26Z NPansch Exp $

    $Id: manu12.c 1.12 2003/11/17 09:34:26Z NPansch Exp $

    $Log: manu12.c $
    Revision 1.12  2003/11/17 09:34:26Z  NPansch
    - NP: "sema.h" nicht im PC-Stack vorhanden
    Revision 1.11  2003/09/10 12:53:21Z  mpommerenke
    Revision 1.10  2003/08/07 09:12:14Z  NPansch
    - NP: Controller berücksichtigen
    Revision 1.9  2003/08/06 08:18:14Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.8  2003/07/29 11:28:43Z  mpommerenke
    Revision 1.7  2003/07/28 09:34:51Z  mpommerenke
    Revision 1.6  2003/07/23 13:15:36Z  NPansch
    - NP/RR: Bugfix: leere Structs
    Revision 1.5  2003/07/14 14:46:09Z  mpommerenke
    Revision 1.4  2003/07/10 14:49:27Z  NPansch
    - NP: Bugfix Längenberechnungen
    Revision 1.3  2003/07/09 10:35:52Z  NPansch
    - NP: Release der Anwendung wird berücksichtigt
    Revision 1.2  2003/07/07 07:23:14Z  mpommerenke
    Revision 1.1  2003/07/01 10:38:05Z  NPansch
    Initial revision

\*---------------------------------------------------------------------------*/
#ifndef MANU12_C
#define MANU12_C

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "debug.h"
#include "linemanagement.h"
#include "adsllinemanagement.h"
#include "dsl_atm_statistic.h"
#include "zugriff.h"
#include "manu12.h"
#if defined(DSL_2AB) && defined(BT_ACCESS)
#include "sema.h"
#endif
#include "cm.h"

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(DEB)
#undef DEB
#endif /*--- #if defined(DEB) ---*/
#define ERR DEBUG_LEVEL_ERROR 
#define WARN DEBUG_LEVEL_WARNING 
#define INFO DEBUG_LEVEL_INFO 
#define TRC DEBUG_LEVEL_TRACE 
#define DEB(a,b)                      D_PRINTF_MANU(DEBUG_SUBID_MANU_12, a, b);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define MAX_DSLATM_APPL 20
struct _DSLATMAppl {
    unsigned int InUse;
    _cword       ApplId;
    _cdword      Controller;
    _cword       ListenMask;
    unsigned int RequestMask;
#   if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
    unsigned int IgnoreNextRegConf;
    unsigned int IgnoreNextLisConf;
#   endif
} DSLATMAppl[MAX_DSLATM_APPL];

unsigned char DSLATM_ManuDataBuffer[2048];    /* CAPI-Message-Größe */

#if defined(DSL_2AB) && defined(BT_ACCESS)
/*---------------------------------------------------------------------------*\
 * Data-Struct für die Indication komplett zusammensetzen
\*---------------------------------------------------------------------------*/
void DSLATM_BuildManuData(unsigned char* ManuData,
                          struct _LmState* LmState,
                          /*--- struct _LmIdent *LmIdent, ---*/
                          unsigned char *LmIdentBuffer,
                          unsigned int LmIdentBufferLength,
                          struct _LmParameters *LmParameters,
                          struct _LmCarriers* LmCarriers,
                          /*--- struct _LmStatistic* LmStatistic, ---*/
                          unsigned char *LmStatisticBuffer,
                          unsigned int LmStatisticBufferLength,
                          struct _LmDebug* LmDebug,
                          struct ATM_Statistic* ATMStatistic,
                          struct VCC_Statistic* VCCStatistic)
{
    unsigned int TotalSize = 0;

    if(LmState)
        TotalSize += cstruct_length(sizeof(struct _LmState));
    else 
        TotalSize += cstruct_length(0);
    if(LmIdentBuffer)
        TotalSize += LmIdentBufferLength;
    else 
        TotalSize += cstruct_length(0);
    if(LmParameters)
        TotalSize += cstruct_length(sizeof(struct _LmParameters));
    else 
        TotalSize += cstruct_length(0);
    if(LmCarriers)
        TotalSize += cstruct_length(sizeof(struct _LmCarriers));
    else 
        TotalSize += cstruct_length(0);
    if(LmStatisticBuffer)
        TotalSize += LmStatisticBufferLength;
    else 
        TotalSize += cstruct_length(0);
    if(LmDebug)
        TotalSize += cstruct_length(sizeof(struct _LmDebug));
    else 
        TotalSize += cstruct_length(0);
    if(ATMStatistic)
        TotalSize += cstruct_length(sizeof(struct ATM_Statistic));
    else 
        TotalSize += cstruct_length(0);
    if(VCCStatistic)
        TotalSize += cstruct_length(sizeof(struct VCC_Statistic));
    else 
        TotalSize += cstruct_length(0);

    DEB(TRC, ("(Manu12):DSLATM_BuildManuData: TotalSize = %d\n", TotalSize));

    ManuData = add_length(ManuData, TotalSize);

    if(LmState)
        ManuData = add_cstruct(ManuData, (unsigned char*)LmState, sizeof(struct _LmState));
    else 
        ManuData = add_length(ManuData, 0);
    if(LmIdentBuffer)
        ManuData = add_cstruct(ManuData, LmIdentBuffer, LmIdentBufferLength);
    else 
        ManuData = add_length(ManuData, 0);
    if(LmParameters)
        ManuData = add_cstruct(ManuData, (unsigned char*)LmParameters, sizeof(struct _LmParameters));
    else 
        ManuData = add_length(ManuData, 0);
    if(LmCarriers)
        ManuData = add_cstruct(ManuData, (unsigned char*)LmCarriers, sizeof(struct _LmCarriers));
    else 
        ManuData = add_length(ManuData, 0);
    if(LmStatisticBuffer)
        ManuData = add_cstruct(ManuData, LmStatisticBuffer, LmStatisticBufferLength);
    else 
        ManuData = add_length(ManuData, 0);
    if(LmDebug)
        ManuData = add_cstruct(ManuData, (unsigned char*)LmDebug, sizeof(struct _LmDebug));
    else 
        ManuData = add_length(ManuData, 0);
    if(ATMStatistic)
        ManuData = add_cstruct(ManuData, (unsigned char*)ATMStatistic, sizeof(struct ATM_Statistic));
    else 
        ManuData = add_length(ManuData, 0);
    if(VCCStatistic)
        ManuData = add_cstruct(ManuData, (unsigned char*)VCCStatistic, sizeof(struct VCC_Statistic));
    else 
        ManuData = add_length(ManuData, 0);
}

/*---------------------------------------------------------------------------*\
 * Indication abschicken
\*---------------------------------------------------------------------------*/
void ManuDSLATMIndication(unsigned char* ManuData, unsigned int Service)
{
    _cmsg        cmsg;
    unsigned int Cnt;

    DEB(TRC, ("(Manu12):ManuDSLATMIndication: ManuData %x, Service %x\n", ManuData, Service));

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == TRUE &&
            (DSLATMAppl[Cnt].RequestMask == Service ||
             (Service == DSLATM_SERVICE_MODEMSTATUS && (DSLATMAppl[Cnt].ListenMask & DSLATM_SERVICE_MODEMSTATUS) != 0) ||
             (Service == DSLATM_SERVICE_DEBUG && (DSLATMAppl[Cnt].ListenMask & DSLATM_SERVICE_DEBUG) != 0)))
        {
            MANUFACTURER_IND_HEADER(&cmsg, DSLATMAppl[Cnt].ApplId, 0, (_cword)(CAPI_INDEX + DSLATMAppl[Cnt].Controller));
            MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
            MANUFACTURER_IND_CLASS(&cmsg) = 0;
            MANUFACTURER_IND_FUNCTION(&cmsg) = 12;
            MANUFACTURER_IND_MANUDATA(&cmsg) = ManuData;
            CAPI_PUT_CMSG(&cmsg);
            if (DSLATMAppl[Cnt].RequestMask == Service)
            {
                DSLATMAppl[Cnt].RequestMask = 0;
            }
        }
    }
}

/*---------------------------------------------------------------------------*\
 * Request weiterleiten
\*---------------------------------------------------------------------------*/
void DSLATM_Request(unsigned int RequestMask)
{
    struct _LmState*          LmState = NULL;
    /*--- struct _LmIdent*          LmIdent = NULL; ---*/
    unsigned char *LmIdentBuffer = NULL;
    unsigned int LmIdentBufferLength = 0;
    struct _LmParameters*     LmParameter = NULL;
    struct _LmCarriers*       LmCarriers = NULL;
    /*--- struct _LmStatistic*      LmStatistic = NULL; ---*/
    unsigned char *LmStatisticBuffer = NULL;
    unsigned int LmStatisticBufferLength = 0;
    struct _LmDebug*          LmDebug = NULL;
    struct ATM_Statistic*     ATMStatistic = NULL;
    struct VCC_Statistic*     VCCStatistic = NULL;

    DEB(TRC, ("(manu12):DSLATM_Request(RequestMask %b (bin)): \n", RequestMask));

    if (RequestMask & DSLATM_SERVICE_MODEMSTATUS)
    {
        DSL_ATM_Read_Modem_Status(&LmState);
    }
    if (RequestMask & DSLATM_SERVICE_IDVERSION)
    {
        LmIdentBufferLength = DSL_ATM_Read_Identification(&LmIdentBuffer);
    }
    if (RequestMask & DSLATM_SERVICE_IDPARAMS)
    {
        DSL_ATM_Read_Line_Parameters(&LmParameter );
    }
    if (RequestMask & DSLATM_SERVICE_CARRIERS)
    {
        DSL_ATM_Read_Carriers(&LmCarriers);
    }
    if (RequestMask & DSLATM_SERVICE_STATISTIC)
    {
        LmStatisticBufferLength = DSL_ATM_Read_DSL_Statistic(&LmStatisticBuffer);
    }
    if (RequestMask & DSLATM_SERVICE_DEBUG)
    {
        DSL_ATM_Read_Debug(&LmDebug);
    }
    if (RequestMask & DSLATM_SERVICE_ATMSTATISTIC)
    {
        DSL_ATM_Read_ATM_Statistic(&ATMStatistic);
    }
    if (RequestMask & DSLATM_SERVICE_VCCSTATISTIC)
    {
        DSL_ATM_Read_VCC_Statistic(&VCCStatistic);
    }
    DSLATM_BuildManuData(DSLATM_ManuDataBuffer,
                         LmState,
                         LmIdentBuffer,
                         LmIdentBufferLength,
                         LmParameter,
                         LmCarriers,
                         LmStatisticBuffer,
                         LmStatisticBufferLength,
                         LmDebug,
                         ATMStatistic,
                         VCCStatistic);
    ManuDSLATMIndication(DSLATM_ManuDataBuffer, RequestMask);
}

/*---------------------------------------------------------------------------*\
 * Notify für Modemstatus
\*---------------------------------------------------------------------------*/
void DSLATM_NotifyModemStatus(void)
{
    struct _LmState* ModemStatus;

    DEB(TRC, ("(Manu12):DSLATM_NotifyModemStatus:\n"));
    DSL_ATM_Read_Modem_Status(&ModemStatus);
    DSLATM_BuildManuData(DSLATM_ManuDataBuffer,
                         ModemStatus, NULL, 0, NULL, NULL, NULL, 0, NULL, NULL, NULL);

    
    sema_wait(SemaSched);
    ManuDSLATMIndication(&DSLATM_ManuDataBuffer[0], DSLATM_SERVICE_MODEMSTATUS);
    sema_signal(SemaSched);
}

/*---------------------------------------------------------------------------*\
 * Notify für Debug
\*---------------------------------------------------------------------------*/
void DSLATM_NotifyDebug(void)
{
    struct _LmDebug* Debug;

    DEB(TRC, ("(Manu12):DSLATM_NotifyDebug:\n"));
    DSL_ATM_Read_Debug(&Debug);
    DSLATM_BuildManuData(DSLATM_ManuDataBuffer,
                         NULL, NULL, 0, NULL, NULL, NULL, 0, Debug, NULL, NULL);

    sema_wait(SemaSched);
    ManuDSLATMIndication(&DSLATM_ManuDataBuffer[0], DSLATM_SERVICE_DEBUG);
    sema_signal(SemaSched);
}
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/

/*---------------------------------------------------------------------------*\
 * Manufacturer-Funktion #12 initialisieren
\*---------------------------------------------------------------------------*/
void CAP_MInit_DSLATM(void)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
       DSLATMAppl[Cnt].InUse = FALSE;
    }
    /* Notify-Funktionen bekanntgeben */
#if defined(DSL_2AB) && defined(BT_ACCESS)
    DSL_ATM_Register_Notify(DSLATM_NotifyModemStatus, DSLATM_NotifyDebug);
#endif
}

/*---------------------------------------------------------------------------*\
 * bei Release der Anwendung die ApplId freigeben
\*---------------------------------------------------------------------------*/
void CAP_MRelease_DSLATM(_cword ApplId)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == TRUE && DSLATMAppl[Cnt].ApplId == ApplId) {
            DSLATMAppl[Cnt].InUse = FALSE;
            DEB(TRC, ("(manu12):CAP_MRelease_DSLATM(ApplId %u): sucess\n", ApplId));
            return;
        }
    }
    DEB(WARN, ("(manu12):CAP_MRelease_DSLATM(ApplId %u): failed\n", ApplId));
}

#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
/*---------------------------------------------------------------------------*\
 * bei PowerUp alle registrierten ApplIds erneut am AP registrieren
\*---------------------------------------------------------------------------*/
void CAP_MPowerUp_DSLATM(void)
{
    unsigned int   Cnt;
    unsigned char  RequestData[10];
    unsigned char* Ptr;
    _cmsg          cmsg;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == TRUE)
        {
            /* Für AP(-X) gibt's nur den ersten Controller! */
            MANUFACTURER_IND_HEADER(&cmsg, DSLATMAppl[Cnt].ApplId, 0, (_cword)(CAPI_INDEX + DSLATMAppl[Cnt].Controller));
            cmsg.Subcommand = CAPI_REQ;
            MANUFACTURER_REQ_MANUID(&cmsg) = AVM_ID;
            MANUFACTURER_REQ_CLASS(&cmsg) = 0;
            MANUFACTURER_REQ_FUNCTION(&cmsg) = 12;
            /* Register abschicken */
            Ptr = add_length(&RequestData[0], 2 * sizeof(_cword)); 
            Ptr = add_word(Ptr, 0);    /* Service: Register */
            Ptr = add_word(Ptr, 0);    /* Mask: Dummy */
            MANUFACTURER_REQ_MANUDATA(&cmsg) = RequestData;   
            CAPI_CMSG_2_MESSAGE(&cmsg, DSLATM_ManuDataBuffer);
            DSLATMAppl[Cnt].IgnoreNextRegConf = TRUE;    /* CONF abfangen */
            E1_CAPI_Message_Send(DSLATM_ManuDataBuffer);
            /* Listen-Request abschicken */
            Ptr = add_length(&RequestData[0], 2 * sizeof(_cword)); 
            Ptr = add_word(Ptr, 2);                           /* Service: Listen */
            Ptr = add_word(Ptr, DSLATMAppl[Cnt].ListenMask);  /* ListenMask      */
            MANUFACTURER_REQ_MANUDATA(&cmsg) = RequestData;   
            CAPI_CMSG_2_MESSAGE(&cmsg, DSLATM_ManuDataBuffer);
            DSLATMAppl[Cnt].IgnoreNextLisConf = TRUE;    /* CONF abfangen */
            E1_CAPI_Message_Send(DSLATM_ManuDataBuffer);
        }
    }
}

/*---------------------------------------------------------------------------*\
 * Prüfen, ob die empfangene CONF abgefangen werden soll
\*---------------------------------------------------------------------------*/
unsigned int DSLATM_ConfCheck(_cmsg *cmsg, _cword Service)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == TRUE &&
            DSLATMAppl[Cnt].ApplId == cmsg->ApplId)
        {
            if (DSLATMAppl[Cnt].IgnoreNextRegConf == TRUE && Service == 0)
            {
                DSLATMAppl[Cnt].IgnoreNextRegConf = FALSE;
                return 0;
            }
            if (DSLATMAppl[Cnt].IgnoreNextLisConf == TRUE && Service == 2)
            {
                DSLATMAppl[Cnt].IgnoreNextLisConf = FALSE;
                return 0;
            }
        }
    }
    return 1;
}
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) ---*/

/*---------------------------------------------------------------------------*\
 * Anwendung registrieren
\*---------------------------------------------------------------------------*/
struct _DSLATMAppl* DSLATM_AllocAppl(_cword ApplId)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == FALSE)
        {
            DSLATMAppl[Cnt].InUse = TRUE;
            DSLATMAppl[Cnt].ApplId = ApplId;
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
            DSLATMAppl[Cnt].IgnoreNextRegConf = FALSE;
            DSLATMAppl[Cnt].IgnoreNextLisConf = FALSE;
#endif
            DEB(TRC, ("(manu12):DSLATM_AllocAppl(ApplId %u): sucess, return %#x\n", ApplId, &DSLATMAppl[Cnt]));
            return &DSLATMAppl[Cnt];
        }
    }
    DEB(WARN, ("(manu12):DSLATM_AllocAppl(ApplId %u): failed\n", ApplId));
    return NULL;
}

/*---------------------------------------------------------------------------*\
 * Anwendung freigeben
\*---------------------------------------------------------------------------*/
void DSLATM_FreeAppl(_cword ApplId) {
    DEB(TRC, ("(manu12):DSLATM_FreeAppl(ApplId %u): \n", ApplId));
    CAP_MRelease_DSLATM(ApplId);
}

/*---------------------------------------------------------------------------*\
 * Anwendung suchen
\*---------------------------------------------------------------------------*/
struct _DSLATMAppl* DSLATM_FindAppl(_cword ApplId)
{
    unsigned int Cnt;
    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLATMAppl[Cnt].InUse == TRUE && DSLATMAppl[Cnt].ApplId == ApplId) {
            DEB(TRC, ("(manu12):DSLATM_FindAppl(ApplId %u): sucess, return %#x\n", ApplId, &DSLATMAppl[Cnt]));
            return &DSLATMAppl[Cnt];
        }
    }
    DEB(WARN, ("(manu12):DSLATM_FindAppl(ApplId %u): failed\n", ApplId));
    return NULL;
}

/*---------------------------------------------------------------------------*\
 * Handler
 * ACHTUNG: Dieser Handler wird im PC-Treiber benutzt, um den Request zu
 *          scannen und Register/Release/Listen mitzulesen. Die cmsg wird
 *          danach an den AP weitergeleitet und darf deshalb hier NICHT
 *          VERÄNDERT werden (außer Parameter class, wird wieder gelöscht)
\*---------------------------------------------------------------------------*/
void ManuREQHandler_DSLATM(_cmsg *cmsg)
{
    unsigned int Length;
    unsigned short Request;
    unsigned char *p = MANUFACTURER_REQ_MANUDATA(cmsg);

    p = extract_length(p, &Length);

    DEB(TRC, ("(manu12):ManuREQHandler_DSLATM(cmsg): \n"));
    /* struct-Länge, Service und Mask müssen vorhanden sein */
    if(Length < 2)
    {
        DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): too short\n"));
        MANUFACTURER_REQ_CLASS(cmsg) = 2;
        return;
    }
#if !defined(NDEBUG)
    if (Length > 6) {
        DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): too long (%u bytes)\n", Length));
    }
#endif /*--- #if !defined(NDEBUG) ---*/

    Request = extract_le_unaligned_word(p); p += sizeof(short);
    switch (Request)
    {
        case 0:
        {
            /* Register */
            struct _DSLATMAppl* ApplData;
            DEB(TRC, ("(manu12):ManuREQHandler_DSLATM(cmsg): register %u\n", cmsg->ApplId));
            if (DSLATM_FindAppl(cmsg->ApplId) != NULL)
            {
                /* doppeltes Register: CONF mit error #6 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 6;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): register, %u already registered\n", cmsg->ApplId));
                return;
            }
            ApplData = DSLATM_AllocAppl(cmsg->ApplId);
            if (ApplData == NULL)
            {
                /* Register gescheitert: CONF mit error #6 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 6;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): register %u failed\n", cmsg->ApplId));
                return;
            }
            ApplData->Controller = MANUFACTURER_REQ_CONTROLLER(cmsg);
            ApplData->ListenMask = 0;
            ApplData->RequestMask = 0;
            break;
        }

        case 1:
            /* Release */
            DEB(TRC, ("(manu12):ManuREQHandler_DSLATM(cmsg): release %u\n", cmsg->ApplId));
            DSLATM_FreeAppl(cmsg->ApplId);
            break;

        case 2:
        {
            /* Listen */
            struct _DSLATMAppl* ApplData = DSLATM_FindAppl(cmsg->ApplId);
            unsigned short Mask;
            DEB(TRC, ("(manu12):ManuREQHandler_DSLATM(cmsg): listen %u\n", cmsg->ApplId));
            if (Length < 4)
            {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): listen, too short\n", cmsg->ApplId));
                return;
            }
            Mask = extract_le_unaligned_word(p); p += sizeof(short);
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): listen, %u not registerd\n", cmsg->ApplId));
                return;
            }
            if ((Mask & ~(DSLATM_SERVICE_MODEMSTATUS | DSLATM_SERVICE_DEBUG)) != 0)
            {
                /* Listen Mask ungültig: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): listen, invallid mask %x\n", Mask));
                return;
            }
            ApplData->ListenMask = Mask;
            break;
        }

/* Im PC-Treiber nur Register, Release und Listen auswerten (= mitprotokollieren) */
/* Alles andere wird nur auf dem AP ausgewertet.                                  */ 
#if defined(DSL_2AB) && defined(BT_ACCESS)
        case 3:
        {
            /* Request */
            struct _DSLATMAppl* ApplData = DSLATM_FindAppl(cmsg->ApplId);
            unsigned short Mask;
            DEB(TRC, ("(manu12):ManuREQHandler_DSLATM(cmsg->ApplId %u): request data:\n", cmsg->ApplId));
            if (Length < 4)
            {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): request data, too short\n"));
                return;
            }
            Mask = extract_le_unaligned_word(p); p += sizeof(short);
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): request data, noch nicht registriert\n"));
                return;
            }
            if (ApplData->RequestMask != 0)
            {
                /* Request is busy: CONF mit error #4 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 4;
                MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
                DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): request data, busy\n"));
                return;
            }
            ApplData->RequestMask = Mask;
            DSLATM_Request(Mask);
            break;
        }

        default:
            /* unknown service: CONF mit error #5 zurückgeben */
            MANUFACTURER_REQ_CLASS(cmsg) = 5;
            MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
            DEB(ERR, ("(manu12):ManuREQHandler_DSLATM(cmsg): unknown service %x\n", EXTRACT_WORD(MANUFACTURER_REQ_MANUDATA(cmsg) + 1)));
            return;
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/
    }
#if defined(DSL_2AB) && defined(BT_ACCESS)
    MANUFACTURER_REQ_CLASS(cmsg) = 0;
    MANUFACTURER_REQ_MANUDATA(cmsg)[0] = 2;
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/
}

#undef DEB
#endif /* #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) */
#endif /* #ifndef MANU12_C */

