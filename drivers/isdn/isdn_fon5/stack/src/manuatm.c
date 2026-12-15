/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuatm.c 1.7 2005/06/29 14:23:57Z NPansch Exp $

    $Id: manuatm.c 1.7 2005/06/29 14:23:57Z NPansch Exp $

    $Log: manuatm.c $
    Revision 1.7  2005/06/29 14:23:57Z  NPansch
    - NP/JG: Anpassung 64-Bit
    Revision 1.6  2003/05/16 14:27:52Z  NPansch
    - NP: Bugfix: richtige Behandlung des ADSL-LM-Listen-Requests
    Revision 1.5  2003/02/19 13:13:15Z  NPansch
    - NP: Definition PCI-Error-Zähler in den Stack verlegt (wg. Linker)
    Revision 1.4  2003/02/18 16:11:02Z  NPansch
    - NP: Raptor: PCI-Error-Zähler in ADSL-LM-Request #6 eingebaut
    Revision 1.3  2003/02/18 15:21:40Z  NPansch
    - NP/BL: Request-ID bei Indication IMMER freigeben
    Revision 1.2  2003/02/14 15:52:14Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:01Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUATM_C
#define MANUATM_C

#include "manuatm.h"

#if defined (ATM)
#if defined (PPPoEther)
/* globale Variablen für Raptor-PCI-Statistik                           */
/* READ-ONLY für Stack! (werden initialisiert und gesetzt durch OS-Lib) */
unsigned g_nPCRxHeaderErrors;
unsigned g_nPCRxBlockErrors;
#endif

#define ATM_MAX_APPLIDS 10
struct adsl_info_struct {
    _cword       Request;
    _cword       Listen[ATM_MAX_APPLIDS];
    unsigned int ApplIdNoListen;
};

static struct adsl_info_struct adsl_applids;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_ATM(_cword ApplId)
{
    unsigned int i;

    if (adsl_applids.Request == ApplId)
    {
        adsl_applids.Request = NO_APPLID;
        /*--- ADSLLM_ReqCount = 0; ---*/
    }

    for(i = 0; i < adsl_applids.ApplIdNoListen; i++)
        if(adsl_applids.Listen[i] == ApplId)
        {
            adsl_applids.Listen[i] = adsl_applids.Listen[adsl_applids.ApplIdNoListen - 1];
            adsl_applids.ApplIdNoListen--;
        }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_ATM(void)
{
    adsl_applids.Request = NO_APPLID;
    adsl_applids.ApplIdNoListen = 0;

    /*--- ADSLLM_ReqCount = 0; ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuREQHandler_ATM(_cmsg *cmsg, unsigned Controller)
{
    if (MANUFACTURER_REQ_MANUDATA(cmsg)[0] < 2)
    {
        MANUFACTURER_REQ_CLASS(cmsg) = 2;
        return;
    }

    switch (EXTRACT_WORD(MANUFACTURER_REQ_MANUDATA(cmsg) + 1)) {
        case 0:
            /* ADSL LineManagement Release-Request */
            {
                unsigned int i;
           
                for(i = 0; i < adsl_applids.ApplIdNoListen; i++)
                    if(adsl_applids.Listen[i] == cmsg->ApplId)
                    {
                        adsl_applids.Listen[i] = adsl_applids.Listen[adsl_applids.ApplIdNoListen - 1];
                        adsl_applids.ApplIdNoListen--;
                    }
            }
            MANUFACTURER_REQ_MANUDATA(cmsg) = E1_ADSLManuRequest(MANUFACTURER_REQ_MANUDATA(cmsg));
            break;
        case 1:
            /* ADSL LineManagement Listen-Request */
            {
                unsigned int i;
                unsigned int Registered = FALSE;

                for(i = 0; i < adsl_applids.ApplIdNoListen; i++)
                {
                    if(adsl_applids.Listen[i] == cmsg->ApplId)
                    {
                        Registered = TRUE;
                        break;
                    }
                }
                if(Registered == FALSE)
                {
                    if(adsl_applids.ApplIdNoListen == ATM_MAX_APPLIDS)
                    {
                        MANUFACTURER_REQ_CLASS(cmsg) = 4;
                        break;
                    }
                    adsl_applids.Listen[adsl_applids.ApplIdNoListen] = cmsg->ApplId;
                    adsl_applids.ApplIdNoListen++;
                }
            }
            MANUFACTURER_REQ_MANUDATA(cmsg) = E1_ADSLManuRequest(MANUFACTURER_REQ_MANUDATA(cmsg));
            break;
        default:
            /* Abfrage Request */
            if (adsl_applids.Request != NO_APPLID)
            {
                MANUFACTURER_REQ_CLASS(cmsg) = 4;
                break;
            }
            /*--- EnterCritical(); ---*/
            adsl_applids.Request = cmsg->ApplId;
            /*--- ADSLLM_ReqCount++; ---*/
            /*--- LeaveCritical(); ---*/
            MANUFACTURER_REQ_MANUDATA(cmsg) = E1_ADSLManuRequest(MANUFACTURER_REQ_MANUDATA(cmsg));
            break;
  
#       if defined(PPPoEther)
        case 6:
            /* ADSL LineManagement Listen-Request */
            /* Interface==1 */
            assert(Controller == 1);
            B2_PPPoEGetMacAddrCallback((void *)(int32)ChM_FirstInterfaceBChanId(Controller),
                                       MANUFACTURER_REQ_MANUDATA(cmsg) + 3);
            *(unsigned int*)(MANUFACTURER_REQ_MANUDATA(cmsg) + 9) = g_nPCRxHeaderErrors;
            *(unsigned int*)(MANUFACTURER_REQ_MANUDATA(cmsg) + 9 + sizeof(unsigned int)) = g_nPCRxBlockErrors;
            break;
#       endif /*--- #if defined(PPPoEther) ---*/
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void MANU_ADSL_LM_IND(unsigned char *ManuData)
{
    _cmsg cmsg;
    unsigned int i;

    /* Alle Applikationen, die zuhoeren, bekommen die Indikation */
    for(i = 0; i < adsl_applids.ApplIdNoListen; i++)
    {
        MANUFACTURER_IND_HEADER(&cmsg, adsl_applids.Listen[i], 0, (_cword)(CAPI_INDEX + 2));
        MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
        MANUFACTURER_IND_CLASS(&cmsg) = 0;
        MANUFACTURER_IND_FUNCTION(&cmsg) = 7;
        MANUFACTURER_IND_MANUDATA(&cmsg) = ManuData;
        CAPI_PUT_CMSG (&cmsg);
    }
    if(adsl_applids.Request != NO_APPLID)
    {
        for(i = 0; i < adsl_applids.ApplIdNoListen; i++)
            if(adsl_applids.Request == adsl_applids.Listen[i])
            {
                adsl_applids.Request = NO_APPLID;
                return;
            }
        MANUFACTURER_IND_HEADER(&cmsg, adsl_applids.Request, 0, (_cword)(CAPI_INDEX + 2));
        MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
        MANUFACTURER_IND_CLASS(&cmsg) = 0;
        MANUFACTURER_IND_FUNCTION(&cmsg) = 7;
        MANUFACTURER_IND_MANUDATA(&cmsg) = ManuData;
        CAPI_PUT_CMSG (&cmsg);
    }
    adsl_applids.Request = NO_APPLID;
    /*--- if (adsl_applids.Request != NO_APPLID) ---*/
    /*--- { ---*/
        /*--- EnterCritical(); ---*/
        /*--- if (--ADSLLM_ReqCount == 0) ---*/
        /*--- { ---*/
            /*--- adsl_applids.Request = NO_APPLID; ---*/
        /*--- } ---*/
        /*--- LeaveCritical(); ---*/
    /*--- } ---*/
}
#endif /* defined(ATM) */
#endif /*--- #ifndef MANUATM_C ---*/

