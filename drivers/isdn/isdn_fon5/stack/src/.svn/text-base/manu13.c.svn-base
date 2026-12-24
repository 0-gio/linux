/*---------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manu13.c 1.16 2003/10/09 10:15:29Z Mplein Exp $

    $Id: manu13.c 1.16 2003/10/09 10:15:29Z Mplein Exp $

    $Log: manu13.c $
    Revision 1.16  2003/10/09 10:15:29Z  Mplein
    -MP: B1-Compiler verträgt teilweise C++-Kommentare nicht
    Revision 1.15  2003/08/28 12:31:23Z  mpommerenke
    Revision 1.10  2003/08/27 09:36:47  udo
    - Neu: Packet-Capture über CAPI-Manu-13-Msgs
    - BUGIFX: Keine Schleife mehr, die mehrere Manu-Ind verschickt.
      Der CAPI-Client muss nun jede Ind über einen neuen Req anfordern (More-Param)

    Revision 1.9  2003/08/22 08:51:41  udo
    - Updates von SvenT/MaPom
      U.a. Dun-Einwahl mit IPAQ

    Revision 1.14  2003/08/13 12:39:07Z  NPansch
    - NP: Bugfix: Abfangen der CONFs
    Revision 1.13  2003/08/12 13:34:55Z  mpommerenke
    Revision 1.7  2003/08/08 08:03:42  udo
    - Update von Mapom

    Revision 1.12  2003/08/07 09:53:57Z  mpommerenke

    Revision 1.11  2003/08/07 09:12:15Z  NPansch
    - NP: Controller berücksichtigen
    Revision 1.10  2003/08/06 08:18:15Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.9  2003/07/30 09:43:02Z  mpommerenke
    Revision 1.8  2003/07/28 08:09:52Z  NPansch
    - NP: Bugfix: Längen und Info-Paramter in der Indication
    Revision 1.7  2003/07/16 09:20:41Z  mpommerenke
    Revision 1.6  2003/07/14 14:46:10Z  mpommerenke
    Revision 1.5  2003/07/11 10:32:27Z  mpommerenke
    Revision 1.4  2003/07/09 10:35:53Z  NPansch
    - NP: Release der Anwendung wird berücksichtigt
    Revision 1.3  2003/07/08 10:21:41Z  NPansch
    - NP: Debug
    Revision 1.2  2003/07/07 07:23:14Z  mpommerenke
    Revision 1.1  2003/07/01 10:38:06Z  NPansch
    Initial revision

\*---------------------------------------------------------------------------*/
#ifndef MANU13_C
#define MANU13_C


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))
#include "manu.h"
#include "internet_config.h"
#include "zugriff.h"
#include "manu13.h"

#if !defined(VCOMM)
#include "internet_config_debug.h"
#include "manu13_debug.h"
#include "flash_fs.h"
#endif /*--- #if !defined(VCOMM) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(DEB)
#undef DEB
#endif /*--- #if defined(DEB) ---*/
#define ERR DEBUG_LEVEL_ERROR
#define WARN DEBUG_LEVEL_WARNING
#define INFO DEBUG_LEVEL_INFO
#define TRC DEBUG_LEVEL_TRACE
#define DEB(a,b)                      D_PRINTF_MANU(DEBUG_SUBID_MANU_13, a, b)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define MAX_DSLCONFIG_APPL 20


struct _DSLConfigAppl {
    unsigned int InUse;
    _cword       ApplId;
    _cdword      Controller;
#   if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
    unsigned int IgnoreNextRegConf;
#   endif
} DSLConfigAppl[MAX_DSLCONFIG_APPL];

#define MAX_DATA_SPACE (2048 - 38)             /* CAPI-Message - max. Header */
unsigned char DSLCFG_ManuDataBuffer[2048];    /* CAPI-Message */
unsigned char DSLCFG_Data[2048];              /* Data-Teil der Indication */

#if defined(DSL_2AB) && defined(BT_ACCESS)
/*---------------------------------------------------------------------------*\
 * Data-Struct für die Indication komplett zusammensetzen
\*---------------------------------------------------------------------------*/
void DSLCFG_BuildManuData(enum _manu_13_function Service,
                          enum _Internet_Config_More More,
                          unsigned char* Data,
                          unsigned int   Len)
{
    unsigned int   TotalSize;
    unsigned char* MBuffer;

    TotalSize = sizeof(unsigned short) +  /*--- Service ---*/
                sizeof(unsigned short) +  /*--- More ---*/
                sizeof(unsigned int) +    /*--- Info ---*/
                cstruct_length(Len);

    DEB(TRC, ("DSLCFG_BuildManuData(%s, %s, Data=%x, len=%u)\n",
        Name__manu_13_function(Service),
        Name__Internet_Config_More(More),
        Data, Len));

    MBuffer = add_length(DSLCFG_ManuDataBuffer, TotalSize);
    MBuffer = add_word(MBuffer, (unsigned short)Service);
    MBuffer = add_word(MBuffer, More);
    MBuffer = add_dword(MBuffer, 0); /* Info-Parameter */
    MBuffer = add_length(MBuffer, Len);
    memcpy(MBuffer, Data, Len);

#if !defined(NDEBUG)
    MBuffer = extract_length(DSLCFG_ManuDataBuffer, &TotalSize);
    DEB(TRC, ("(manu13)DSLCFG_BuildManuData(): TotalSize=%u TotalManuData=[%*B]\n",
        TotalSize, min(32, TotalSize), MBuffer));
#endif /*--- #if !defined(NDEBUG) ---*/
}

/*---------------------------------------------------------------------------*\
 * Indication abschicken
\*---------------------------------------------------------------------------*/
void ManuDSLCFGIndication(struct _DSLConfigAppl* ApplData, unsigned char* ManuData)
{
    _cmsg        cmsg;

    DEB(TRC, ("(manu13)ManuDSLCFGIndication(%u, ManuData=%x)\n", ApplData->ApplId, ManuData));
    MANUFACTURER_IND_HEADER(&cmsg, ApplData->ApplId, 0, (_cword)(CAPI_INDEX + ApplData->Controller));
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 13;
    MANUFACTURER_IND_MANUDATA(&cmsg) = ManuData;
    CAPI_PUT_CMSG(&cmsg);
}

/*---------------------------------------------------------------------------*\
 * Request weiterleiten
\*---------------------------------------------------------------------------*/
unsigned int DSLCFG_ReadService(struct _DSLConfigAppl* ApplData, enum _manu_13_function Service, enum _Internet_Config_More More)
{
    enum _internet_config_status Status = internet_config_success;
    unsigned int                 Len = 0;

	// wir duerfen nur eine Indication schicken, wg. Flusskontrolle

    DEB(TRC, ("(manu13)DSLCFG_ReadService(%u, %s) more=%d\n", ApplData->ApplId, Name__manu_13_function(Service), More));
    switch (Service) {
            case manu_13_read_config_data:
                Status = InternetConfig_Read_Config(More, DSLCFG_Data, &Len, MAX_DATA_SPACE);
                break;
            case manu_13_read_statistic_data:
                Status = InternetConfig_Read_Statistic(More, DSLCFG_Data, &Len, MAX_DATA_SPACE);
                break;
            case manu_13_read_journal:
                Status = InternetConfig_Read_Journal(More, DSLCFG_Data, &Len, MAX_DATA_SPACE);
                break;
            case manu_13_read_mac:
                Len = Flash_Read_EhternetAddress(DSLCFG_Data);
                Status = internet_config_success;
                break;
            case manu_13_read_status:
                Status = InternetConfig_Read_Status(DSLCFG_Data, &Len);
                break;
            case manu_13_read_capture_status:
                Status = InternetConfig_Read_Capture_Status(DSLCFG_Data, &Len, MAX_DATA_SPACE);
                break;
            case manu_13_read_capture:
				/* don't read the large capture buffers within this loop!! */
				/* there is no flow control for CAPI-Manu-Ind */
				assert(0);
                break;
	}
    if (Status == internet_config_fail) {
        DEB(WARN, ("(manu13)DSLCFG_ReadService(%u, %s) read failed\n", ApplData->ApplId, Name__manu_13_function(Service)));
        return TRUE;
    } else if (Status == internet_config_success) {   /* letzter Block */
        DEB(TRC, ("(manu13)DSLCFG_ReadService(%u, %s) read success\n", ApplData->ApplId, Name__manu_13_function(Service)));
        More = (More == Internet_Config_More_First_And_More_To_Come || More == Internet_Config_More_First_And_Last)
                   ? Internet_Config_More_First_And_Last : Internet_Config_More_Last;
     } else {
        DEB(INFO, ("(manu13)DSLCFG_ReadService(%u, %s) more to come\n", ApplData->ApplId, Name__manu_13_function(Service)));
		More = (More == Internet_Config_More_First_And_More_To_Come || More == Internet_Config_More_First_And_Last)
                   ? Internet_Config_More_First_And_More_To_Come : Internet_Config_More_Middle;
	 }
   DSLCFG_BuildManuData(Service, More, DSLCFG_Data, Len);
   ManuDSLCFGIndication(ApplData, DSLCFG_ManuDataBuffer);
   return FALSE;
}
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/

/*---------------------------------------------------------------------------*\
 * Manufacturer-Funktion #13 initialisieren
\*---------------------------------------------------------------------------*/
void CAP_MInit_DSLCFG(void)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
       DSLConfigAppl[Cnt].InUse = FALSE;
    }
}

/*---------------------------------------------------------------------------*\
 * bei Release der Anwendung die ApplId freigeben
\*---------------------------------------------------------------------------*/
void CAP_MRelease_DSLCFG(_cword ApplId)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLATM_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == TRUE &&
            DSLConfigAppl[Cnt].ApplId == ApplId)
        {
            DEB(TRC, ("(manu13)CAP_MRelease_DSLCFG(%u): release done\n", ApplId));
            DSLConfigAppl[Cnt].InUse = FALSE;
            return;
        }
    }
    DEB(WARN, ("(manu13)CAP_MRelease_DSLCFG(%u): release failed\n", ApplId));
}

/*---------------------------------------------------------------------------*\
 * bei PowerUp alle registrierten ApplIds erneut am AP registrieren
\*---------------------------------------------------------------------------*/
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
void CAP_MPowerUp_DSLCFG(void)
{
    unsigned int   Cnt;
    unsigned char  RequestData[10];
    unsigned char* Ptr;
    _cmsg          cmsg;

CA_PRINTF("MANU13: PowerUp!\n");
    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == TRUE)
        {
CA_PRINTF("MANU13: PowerUp - sending Register for ApplId=%d!\n", DSLConfigAppl[Cnt].ApplId);
            /* Für AP(-X) gibt's nur den ersten Controller! */
            MANUFACTURER_IND_HEADER(&cmsg, DSLConfigAppl[Cnt].ApplId, 0, (_cword)(CAPI_INDEX + 1));
            cmsg.Subcommand = CAPI_REQ;
            MANUFACTURER_REQ_MANUID(&cmsg) = AVM_ID;
            MANUFACTURER_REQ_CLASS(&cmsg) = 0;
            MANUFACTURER_REQ_FUNCTION(&cmsg) = 13;
            /* Register abschicken */
            Ptr = add_length(&RequestData[0], 2 * sizeof(_cword) + 1);
            Ptr = add_word(Ptr, 0);                                      /* Service: Register */
            Ptr = add_word(Ptr, Internet_Config_More_First_And_Last);    /* More */
            Ptr = add_length(Ptr, 0);                                    /* struct-len Data   */
            MANUFACTURER_REQ_MANUDATA(&cmsg) = RequestData;
            CAPI_CMSG_2_MESSAGE(&cmsg, DSLCFG_ManuDataBuffer);
            DSLConfigAppl[Cnt].IgnoreNextRegConf = TRUE;    /* CONF abfangen */
            E1_CAPI_Message_Send(DSLCFG_ManuDataBuffer);
        }
    }
}

/*---------------------------------------------------------------------------*\
 * Prüfen, ob die empfangene CONF abgefangen werden soll
\*---------------------------------------------------------------------------*/
unsigned int DSLCFG_ConfCheck(_cmsg *cmsg)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == TRUE &&
            DSLConfigAppl[Cnt].ApplId == cmsg->ApplId &&
            DSLConfigAppl[Cnt].IgnoreNextRegConf == TRUE)
        {
CA_PRINTF("MANU13: PowerUp - Register CONF catched for ApplId=%d!\n", DSLConfigAppl[Cnt].ApplId);
            DSLConfigAppl[Cnt].IgnoreNextRegConf = FALSE;
            return 0;
        }
    }
    return 1;
}
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) ---*/

/*---------------------------------------------------------------------------*\
 * Anwendung registrieren
\*---------------------------------------------------------------------------*/
struct _DSLConfigAppl* DSLCFG_AllocAppl(_cword ApplId)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == FALSE)
        {
            DSLConfigAppl[Cnt].InUse = TRUE;
            DSLConfigAppl[Cnt].ApplId = ApplId;
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
            DSLConfigAppl[Cnt].IgnoreNextRegConf = FALSE;
#endif
            DEB(TRC, ("(manu13)DSLCFG_AllocAppl:  Register alloc = %x (ptr %#x) \n", ApplId, &DSLConfigAppl[Cnt]));
            return &DSLConfigAppl[Cnt];
        }
    }
    DEB(WARN, ("(manu13)DSLCFG_AllocAppl:  Register alloc = NULL  \n"));
    return NULL;
}

/*---------------------------------------------------------------------------*\
 * Anwendung freigeben
\*---------------------------------------------------------------------------*/
void DSLCFG_FreeAppl(_cword ApplId)
{
    unsigned int Cnt;

    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == TRUE &&
            DSLConfigAppl[Cnt].ApplId == ApplId)
        {
            DSLConfigAppl[Cnt].InUse = FALSE;
            DEB(TRC, ("(manu13)DSLCFG_FreeAppl(%u): free done\n", ApplId));
            return;
        }
    }
    DEB(ERR, ("(manu13)DSLCFG_FreeAppl(%u): free failed\n", ApplId));
}

/*---------------------------------------------------------------------------*\
 * Anwendung suchen
\*---------------------------------------------------------------------------*/
struct _DSLConfigAppl* DSLCFG_FindAppl(_cword ApplId)
{
    unsigned int Cnt;
    for (Cnt = 0; Cnt < MAX_DSLCONFIG_APPL; Cnt++)
    {
        if (DSLConfigAppl[Cnt].InUse == TRUE &&
            DSLConfigAppl[Cnt].ApplId == ApplId)
        {
            DEB(TRC, ("(manu13)DSLCFG_FindAppl:  appl find = %x (ptr %#x) \n", ApplId, &DSLConfigAppl[Cnt]));
            return &DSLConfigAppl[Cnt];
        }
    }
    DEB(INFO, ("(manu13)DSLCFG_FindAppl:  appl find = NULL  \n"));
    return NULL;
}

/*---------------------------------------------------------------------------*\
 * Handler
 * ACHTUNG: Dieser Handler wird im PC-Treiber benutzt, um den Request zu
 *          scannen und Register/Release mitzulesen. Die cmsg wird danach
 *          an den AP weitergeleitet und darf deshalb hier NICHT VERÄNDERT
 *          werden (außer Parameter class, wird anschließend gelöscht)
\*---------------------------------------------------------------------------*/
void ManuREQHandler_DSLConfig(_cmsg *cmsg)
{
    unsigned int MDataLen = 0;
    enum _manu_13_function function;
    unsigned char *ManuData;
    unsigned short s;
	unsigned char *EndData;

    ManuData = MANUFACTURER_REQ_MANUDATA(cmsg);
    ManuData = extract_length(ManuData, &MDataLen);

    if (MDataLen < 2) {
        MANUFACTURER_REQ_CLASS(cmsg) = 2;
        return;
    }

	EndData = ManuData + MDataLen;


    s = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
    function = (enum _manu_13_function)s;
#if defined(DSL_2AB) && defined(BT_ACCESS)
    DEB(TRC, ("(manu13)ManuREQHandler_DSLConfig: %s\n", Name__manu_13_function(function)));
#endif


	switch (function)
    {
        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_register:
        {
            /* Register */
            struct _DSLConfigAppl* ApplData;
#if defined(DSL_2AB) && defined(BT_ACCESS)
            unsigned int Version;
#endif
            DEB(TRC, ("(Manu13)ManuREQHandler_DSLConfig: Register n"));
            if (DSLCFG_FindAppl(cmsg->ApplId) != NULL)
            {
                /* doppeltes Register: CONF mit error #6 zurückgeben */
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig: Register gescheitert: schon registriert n"));
                MANUFACTURER_REQ_CLASS(cmsg) = 6;
                return;
            }
            ApplData = DSLCFG_AllocAppl(cmsg->ApplId);
            if (ApplData == NULL)
            {
                /* Register gescheitert: CONF mit error #6 zurückgeben */
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig: Register gescheitert: zuviele ApplIds n"));
                MANUFACTURER_REQ_CLASS(cmsg) = 11;
                return;
            }
#           if defined(DSL_2AB) && defined(BT_ACCESS)
            /* Version senden (nur auf dem AP, nicht im PC-Treiber) */
            if (InternetConfig_Read_Version(&Version) == internet_config_success)
            {
                DSLCFG_Data[0] = (unsigned char)(Version & 0xFF);
                DSLCFG_Data[1] = (unsigned char)((Version >> 8) & 0xFF);
                DSLCFG_Data[2] = (unsigned char)((Version >> 16) & 0xFF);
                DSLCFG_Data[3] = (unsigned char)((Version >> 24) & 0xFF);
                DSLCFG_BuildManuData(manu_13_register,
                                     Internet_Config_More_First_And_Last,
                                     DSLCFG_Data,
                                     4);
                ManuDSLCFGIndication(ApplData, DSLCFG_ManuDataBuffer);
            }
            else
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
            }
#           endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/
            ApplData->Controller = MANUFACTURER_REQ_CONTROLLER(cmsg);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig: Register erfolgreich: CONF schicken \n"));
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_release:
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  Release erfolgreich: CONF schicken \n"));
            /* Release */
            DSLCFG_FreeAppl(cmsg->ApplId);
            break;

/* Im PC-Treiber nur Register auswerten (= mitprotokollieren). */
/* Alles andere wird nur auf dem AP ausgewertet.               */
#if defined(DSL_2AB) && defined(BT_ACCESS)
        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_write_config_data:
        {
            /* Write Config Data */
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            enum _Internet_Config_More MoreParam;
            unsigned int ConfigLen;
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  write config data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  write config data, nicht registriert, CONF schicken \n"));
                return;
            }
			if (ManuData + 2 > EndData)  {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            /* More-Paramter */
            {
                unsigned short _MoreParam;
                _MoreParam = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
                MoreParam = (enum _Internet_Config_More)_MoreParam;
            }
            ManuData = extract_length(ManuData, &ConfigLen);
			if (ManuData + ConfigLen > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            if (InternetConfig_Write_Config(MoreParam, ManuData, ConfigLen) != internet_config_success)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(WARN, ("(Manu13)ManuREQHandler_DSLConfig:  write config data, nicht erfolgreich, CONF schicken \n"));
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_read_config_data:
        {
            /* Read Config Data */
            enum _Internet_Config_More MoreParam;

            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read config data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read config data, nicht registriert, CONF schicken \n"));
                return;
            }

			if (ManuData + 2 > EndData)  {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            {
                unsigned short _MoreParam;
                _MoreParam = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
                MoreParam = (enum _Internet_Config_More)_MoreParam;
            }
            if (DSLCFG_ReadService(ApplData, manu_13_read_config_data, MoreParam) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(WARN, ("(Manu13)ManuREQHandler_DSLConfig:  read config data, nicht erfolgreich , CONF schicken \n"));
                return;
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_read_statistic_data:
        {
            /* Read Statistic Data */
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read statistic data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read statistic data, nicht registriert, CONF schicken \n"));
                return;
            }

            if (DSLCFG_ReadService(ApplData, manu_13_read_statistic_data, Internet_Config_More_First_And_More_To_Come) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(WARN, ("(Manu13)ManuREQHandler_DSLConfig:  read statistic data, nicht erfolgreich, CONF schicken \n"));
                return;
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_read_journal:
        {
            /* Read Journal */
            enum _Internet_Config_More MoreParam;

            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read journal data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read journal data, nicht registriert, CONF schicken \n"));
                return;
            }

			if (ManuData + 2 > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            {
                unsigned short _MoreParam;
                _MoreParam = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
                MoreParam = (enum _Internet_Config_More)_MoreParam;
            }

            if (DSLCFG_ReadService(ApplData, manu_13_read_journal, MoreParam) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig: read journal data, failed, CONF schicken \n"));
                return;
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_clear_statistic_data:
        {
            /* Clear Statistic */
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  clear statictic data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  clear statistic data, nicht registriert, CONF schicken \n"));
                return;
            }
            if (InternetConfig_Clear_Statistic() != internet_config_success)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  clear statistic data, failed, CONF schicken \n"));
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_clear_journal:
        {
            /* Clear Journal */
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  clear journal data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  clear journal data, nicht registriert, CONF schicken \n"));
                return;
            }
            if (InternetConfig_Clear_Journal() != internet_config_success)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  clear journal data, failed, CONF schicken \n"));
            }
            break;
        }
        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_read_mac:
        {
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read mac\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read mac, nicht registriert, CONF schicken \n"));
                return;
            }
            if (DSLCFG_ReadService(ApplData, manu_13_read_mac, Internet_Config_More_First_And_More_To_Come) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read mac, failed, CONF schicken \n"));
            }
            break;
        }
        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_read_status:
        {
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read status\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read status, nicht registriert, CONF schicken \n"));
                return;
            }
            if (DSLCFG_ReadService(ApplData, manu_13_read_status, Internet_Config_More_First_And_More_To_Come) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read status, failed, CONF schicken \n"));
            }
            break;
        }

        /*-----------------------------------------------------------------------------*\
        \*-----------------------------------------------------------------------------*/
        case manu_13_start_capture:
        {
            unsigned short _MoreParam;
            unsigned short CaptureInterface = 0;
			unsigned long BufferSize = 0;
			unsigned short LevelMask = 0;
			unsigned short Truncate = 0;
			unsigned short WrapIfFull = 0;
            unsigned int StructLen;

            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read status\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  capture start, nicht registriert, CONF schicken \n"));
                return;
            }

			if (ManuData + 3 > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            _MoreParam = extract_le_unaligned_word(ManuData); ManuData += sizeof(short); /*--- just skip ---*/
            ManuData = extract_length(ManuData, &StructLen);

			if (ManuData + StructLen > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

			if (StructLen >= 2+4+2+2+2) {
                CaptureInterface = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);

				BufferSize = extract_le_unaligned_dword(ManuData);ManuData += sizeof(int);
                LevelMask  = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
                Truncate   = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
                WrapIfFull = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
			}
			if (InternetConfig_Capture_Start(CaptureInterface, BufferSize, LevelMask, Truncate, WrapIfFull) != internet_config_success)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(WARN, ("(Manu13)ManuREQHandler_DSLConfig:  capture start, nicht erfolgreich, CONF schicken \n"));
            }
            break;
        }

		case manu_13_read_capture_status:
        {
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  read capture status\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read capture status, nicht registriert, CONF schicken \n"));
                return;
            }
            if (DSLCFG_ReadService(ApplData, manu_13_read_capture_status, Internet_Config_More_First_And_More_To_Come) == TRUE)
            {
                /* service failed: CONF mit error #8 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 8;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  read capture status, failed, CONF schicken \n"));
            }
            break;
        }


        case manu_13_read_capture:
        {
            unsigned short CaptureInterface = 0xffff;
            unsigned short _MoreParam;
            unsigned int StructLen;
		    enum _Internet_Config_More   More;
		    enum _internet_config_status Status;
			unsigned int                 Len = 0;


            /* Read captured packets */
            struct _DSLConfigAppl* ApplData = DSLCFG_FindAppl(cmsg->ApplId);
            DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  capture read data\n"));
            if (ApplData == NULL)
            {
                /* nicht registriert: CONF mit error #7 zurückgeben */
                MANUFACTURER_REQ_CLASS(cmsg) = 7;
                DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  capture read data, nicht registriert, CONF schicken \n"));
                return;
            }

			if (ManuData + 2 > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

            _MoreParam = extract_le_unaligned_word(ManuData); ManuData += sizeof(short); /*--- just skip ---*/
			More = (enum _Internet_Config_More)_MoreParam;
            ManuData = extract_length(ManuData, &StructLen);

			if (ManuData + StructLen > EndData) {
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
				return;
			}

			if (StructLen >= 2) {
                CaptureInterface = extract_le_unaligned_word(ManuData); ManuData += sizeof(short);
			}

			// wir duerfen nur eine Indication schicken, wg. Flusskontrolle
		    Status = InternetConfig_Read_Capture(More, CaptureInterface, DSLCFG_Data, &Len, MAX_DATA_SPACE);
			if (Status == internet_config_fail) {
				MANUFACTURER_REQ_CLASS(cmsg) = 8;
				DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig: capture read data, failed, CONF schicken \n"));
				return;
			} else if (Status == internet_config_success) {   /* letzter Block */
				DEB(TRC, ("(Manu13)ManuREQHandler_DSLConfig: capture read data - read success\n"));
				More = (More == Internet_Config_More_First_And_More_To_Come || More == Internet_Config_More_First_And_Last)
                   ? Internet_Config_More_First_And_Last : Internet_Config_More_Last;
			} else {
				DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig: capture read data - more to come\n"));
				More = (More == Internet_Config_More_First_And_More_To_Come || More == Internet_Config_More_First_And_Last)
                   ? Internet_Config_More_First_And_More_To_Come : Internet_Config_More_Middle;
			}
			DSLCFG_BuildManuData(manu_13_read_capture, More, DSLCFG_Data, Len);
			ManuDSLCFGIndication(ApplData, DSLCFG_ManuDataBuffer);
           break;
        }

        default:
            /* unknown service: CONF mit error #5 zurückgeben */
            MANUFACTURER_REQ_CLASS(cmsg) = 5;
            DEB(ERR, ("(Manu13)ManuREQHandler_DSLConfig:  unknown function %x, CONF schicken \n", function));
            return;
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/
    }
#if defined(DSL_2AB) && defined(BT_ACCESS)
    DEB(INFO, ("(Manu13)ManuREQHandler_DSLConfig:  function %s completed, CONF (info %u) schicken \n", Name__manu_13_function(function), MANUFACTURER_REQ_CLASS(cmsg)));
#endif /*--- #if defined(DSL_2AB) && defined(BT_ACCESS) ---*/
}

#undef DEB
#endif /* #if defined(DSL_2AB) && defined(BT_ACCESS) */
#endif /* #ifndef MANU13_C */

