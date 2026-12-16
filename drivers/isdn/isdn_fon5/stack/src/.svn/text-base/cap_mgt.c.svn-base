/*---------------------------------------------------------------------------*\


 * $Log: cap_mgt.c $
 * Revision 1.81  2006/10/16 17:09:30Z  strevisany
 * Revision 1.80  2005/03/03 10:56:39Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.79  2005/02/18 12:05:52Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.78  2005/02/16 14:39:52Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.77  2005/02/14 10:00:40Z  strevisany
 * Revision 1.76  2005/02/14 09:43:40Z  MPlein
 * -MP: Linkkomfliklte mit NT-MODE beseitigt
 * Revision 1.75  2005/02/10 13:40:19Z  MPlein
 * -MP:Warnings
 * Revision 1.74  2005/02/10 13:09:33Z  MPlein
 * Warnings
 * Revision 1.73  2005/02/08 16:28:52Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.72  2005/02/08 16:03:22Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.71  2005/01/11 13:31:20Z  NPansch
 * - NP: Bugfix: kein V1_Activate() f¸r das ATM-Interface
 * Revision 1.70  2004/12/10 11:46:02Z  broesicke
 * ƒnderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.69  2004/11/18 08:17:39Z  broesicke
 * Revision 1.68  2004/09/14 10:10:08Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung f¸r den CAPI-Filter-Treiber
 * Revision 1.67  2004/06/17 07:56:18Z  strevisany
 * Defines bereinigt
 * Revision 1.66  2004/06/02 07:55:30Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.65  2004/05/26 08:13:50Z  broesicke
 * Revision 1.63  2004/02/10 12:28:37Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.62  2003/12/11 13:21:17Z  NPansch
 * - NP: V1_Activate auch f¸r ATM-Karten (-> F!C DSL USB v2.0)
 * Revision 1.61  2003/09/03 12:29:45Z  mpommerenke
 * Revision 1.60  2003/01/16 15:44:15Z  NPansch
 * - NP: VComm-Transparent-Kanal auch f¸r alle ATM-Karten
 * Revision 1.59  2002/04/25 13:24:06Z  strevisany
 * - Fehlerbehebung Transparentkanal auf APX
 * Revision 1.58  2001/11/20 15:54:19Z  strevisany
 * - ST: defines berichtigt
 * Revision 1.57  2001/11/14 16:18:00Z  strevisany
 * - Mapom/ST Transparentkanal aufraeumen bei Release
 * Revision 1.56  2001/11/14 15:56:36Z  MPommerenke
 * Revision 1.55  2001/11/12 11:05:40Z  ddorau
 * CAP_MgtFinitPLCI: Nur im Zustand CAP_NCCI_STATE_5 aufraeumen
 * Revision 1.54  2001/11/09 14:37:39Z  ddorau
 * Revision 1.53  2001/11/09 14:15:15Z  mplein
 * -MP: (im Auftrag HJO) CAP_MgtFinitPLCI(p)
 * Revision 1.52  2001/06/07 07:41:11Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.51  2000/12/13 10:22:21Z  Strevisany
 * - ST: keine WakeupControl bei FRITZX
 * Revision 1.50  2000/10/25 14:15:11Z  HJOrtmann
 * - HJO: Powermanagement
 * Revision 1.49  2000/10/25 09:42:33Z  HJOrtmann
 * - HJO: erster Ansatz: Powermanagement C4
 * Revision 1.48  2000/08/10 15:18:53Z  HJOrtmann
 * - Sven: FritzX ohne remoteWakeup
 * Revision 1.47  2000/07/28 12:29:31Z  HJOrtmann
 * Revision 1.46  2000/07/28 12:00:56Z  HJOrtmann
 * - HJO: CA_WakeupControl nut bei LISTE_ƒnderung aufrufen )ScheduleKontext)
 * Revision 1.45  2000/07/26 14:27:29Z  HJOrtmann
 * - HJO: Namens‰nderungen pfCA
 * Revision 1.44  2000/07/25 12:36:59Z  HJOrtmann
 * - HJO: Remote Wakeup Support
 * Revision 1.43  2000/07/13 14:31:30Z  MPommerenke
 * - MaPom: syntax
 * Revision 1.42  2000/07/13 13:23:43Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.41  2000/07/10 14:22:43Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.40  2000/05/08 13:12:27Z  HJOrtmann
 * - HJO/ST: wg. NO_BCHANNEL
 * Revision 1.39  2000/03/13 09:25:23Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.38  2000/03/10 13:47:37Z  HJOrtmann
 * - HJO/MaPom: b1nie neu (release)
 * Revision 1.37  2000/03/07 15:49:25Z  HJOrtmann
 * - HJO: Init und ResetRessources f¸r manu und trace
 * Revision 1.36  2000/02/21 15:43:22Z  HJOrtmann
 * - HJO/KL: Trace ausschalten bei CAPI_RELEASE
 * Revision 1.35  1999/12/02 14:15:01Z  MPommerenke
 *
 * Revision 1.34  1999/12/02 13:19:14Z  MPommerenke
 * - MaPom: funktionsname CAPI_RELEASE ---> __CAPI_RELEASE
 * Revision 1.33  1999/07/29 10:33:19Z  MPommerenke
 * - MaPom: debugsausgaben
 * Revision 1.32  1999/06/11 09:21:09  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.31  1999/06/09 12:02:01  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.30  1999/06/08 16:05:28  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.29  1999/06/07 16:34:08  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.28  1999/05/04 14:09:16  HJOrtmann
 * - HJO/MP: DChan0 --> Interface
 * Revision 1.27  1999/05/04 13:19:59  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.26  1999/04/20 08:56:06  HJOrtmann
 * - HJO/MP: D2_State umfassend (wg. VCOMM)
 * Revision 1.25  1999/03/05 15:50:25  HJOrtmann
 * - HJO: _ICC entfernt (nmalloc und glmalloc nicht mehr benˆtigt)
 * Revision 1.24  1998/11/11 16:14:07  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.23  1998/05/19 09:50:17  HJOrtmann
 * - HJO: #define POSTBANK_MGT nachgef¸hrt
 * Revision 1.22  1998/04/28 09:50:52  HJOrtmann
 * - HJO/MaPom: VCOMM Anpassungen
 * Revision 1.21  1998/04/09 11:31:17  HJOrtmann
 * - HJO/MP: VCOMM ƒnderungen wg. Freigeben Schnittstelle
 * Revision 1.20  1998/02/23 09:09:25  HJOrtmann
 * - HJO: bei RELEASE keine zus‰tzlichen RELEASE_REQs
 * Revision 1.19  1997/11/25 14:48:26  HJOrtmann
 * - HJO: VCOMM: wg. EUMEX322 immer COMM reservieren...
 * Revision 1.18  1997/11/24 15:35:43  HJOrtmann
 * - HJO/MaPom: VCOMM Unterst¸tzung
 * Revision 1.17  1997/10/24 08:43:53  hjortmann
 * - HJO: VCOMM Unterst¸tzung f¸r ListenReq
 * Revision 1.16  1997/03/14 14:48:35  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.15  1997/01/30 14:59:53  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.14  1997/01/28 17:39:44  HJORTMANN
 * - HJO: DYNMEM, _MSDOS, PLCI Freigabe bei pending CONNECT_IND
 * Revision 1.13  1996/10/10 18:22:05  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.12  1996/10/04 10:57:02  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.11  1996/10/01 15:54:57  HJORTMANN
 * - HJO/Diego: auch der Spezialfall vom Spezialfall...
 * Revision 1.10  1996/10/01 09:59:57  HJORTMANN
 * - HJO/JOSH: letzte LÅcke beim Release schlie·en (?)
 * Revision 1.9  1996/09/27 10:44:23  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.8  1996/09/09 15:59:00  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.7  1996/09/09 15:09:09  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.6  1996/09/09 10:48:37  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.5  1996/07/23 16:28:10  HJORTMANN
 * - HJO: :-(
 * Revision 1.4  1996/07/23 16:21:43  HJORTMANN
 * -HJO: Integration DOS Treiber (Arrays statt Speicher)
 * Revision 1.3  1996/06/10 10:35:11  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine B3_Enqueue Funktionsreferenz mehr
 * Revision 1.2  1996/04/16 13:11:13  DFRIEDEL
 * - Diego, HJO: EinfÅhrung Broadcasting von ConnectIndications durch neue
 *               _cap20_plci Struktur, die eine Abbildung eines D3-plcis
 *               auf mehrere ApplIds zulÑ·t
 * Revision 1.1  1996/03/08 16:21:39  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/
#include "basetype.h"

#include "capi20.h"
#include "cap20.h"
#include "cap20b.h"
#include "cap20d.h"

#include "queues.h"
#include "d3_data.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "b3_data.h"
#include "b3_mgt.h"
#endif
#include "e1.h"
#include "critical.h"
#include "d3_cr.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "bdata.h"
#endif

#include "utils/lower.h"
#include "utils/cm.h"
#include "ca_map.h"
#include "channel.h"
#include "manu.h"
#if !defined(D2L) || defined(D2L_NT)
#include "b2.h"
#endif 
#if defined (NT_D_CHANNEL)
#include "d3n_capiinterface.h"
#endif
#if defined(__KERNEL__)
#include <linux/kernel.h>
#include <linux/module.h>
#endif/*--- #if defined(__KERNEL__) ---*/
/*--- #define POSTBANK_MGT ---*/

#if defined(POSTBANK_MGT)
static Channel ChanX31Req;
#endif

#if defined(VCOMM) || defined(ATM)
extern int V1_Activate(unsigned int activate, unsigned int Defered, unsigned int CallFromSpc);
#endif


unsigned     CAPI_INDEX = 0;
_cword       CAP_MessageNumber = 0;
int          CAP_MAX_PLCI = 0;
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
int          CAP_MAX_NCCI = 0;
#endif

_cap20_plci  *CAP20_P = NULL;
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
_cap20_ncci  *CAP20_N = NULL;
#endif

#if defined(D2L) && !defined(D2L_NT)
#include "d3_d2l.h"
#endif
#if defined(__KERNEL__)
extern struct module *this_isdn_module;
#endif/*--- #if defined(__KERNEL__) ---*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Register (void *pvoid, _cword ApplId) {
    _cap20_appl *pAppl = pvoid;

#if !defined(C_PASSIV)
    extern SEMA CA_SemaCAPIApp[1];
    sema_wait(SemaSched);
#endif /*--- #if !defined(C_PASSIV) ---*/
#if defined(__KERNEL__)
    /*--- CA_PRINTF("Register: %p\n", this_isdn_module); ---*/
    try_module_get(this_isdn_module);
#endif/*--- #if defined(__KERNEL__) ---*/
    memset (pAppl, 0, sizeof (*pAppl));
    pAppl->inuse = TRUE;
    pAppl->ApplId = ApplId;

    /*----- bei Init-Phase noch nicht gÅltig, deswegen hier -----*/
    CAPI_INDEX = CA_KARTE();
    CA_MAP_REGISTER(pAppl);

#if defined(VCOMM) && 0
    /*----- bei VCOMM immer COM reservieren ... -----*/
    V1_Activate(TRUE, FALSE);
#endif
#if !defined(C_PASSIV)
    sema_signal(SemaSched);
#endif /*--- #if !defined(C_PASSIV) ---*/
}

/*---------------------------------------------------------------------------*\
    Achtung: Diese Funktion bei aktiven Implementationen nicht mehr verwenden
             stattdessen __CAPI_RELEASE!
\*---------------------------------------------------------------------------*/
#if !defined(AMA_OS)
static void Release (void *pvoid) {
#if defined (C_PASSIV) && ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    NCCI         ncci;
    _cap20_appl *pAppl = (_cap20_appl *)pvoid;

    assert (pAppl != NULL);
    if (pAppl == NULL) {
        /*--- CA_PRINTF("Release: appl=0\n"); ---*/
        return;
    }
#if defined(__KERNEL__)
    /*--- CA_PRINTF("Release: %p\n", this_isdn_module); ---*/
    /*--------------------------------------------------------------------------------*\
    ??? Mario:  pAppl->ApplId ist bereits auf 0 gesetzt: vom Stack ????
    deshalb hier schon module_put():
    \*--------------------------------------------------------------------------------*/
    module_put(this_isdn_module);
#endif/*--- #if defined(__KERNEL_) ---*/
    if (pAppl->ApplId == 0) {
        /*--- CA_PRINTF("Release: applid=0\n"); ---*/
        return;
    }
    assert (pAppl->inuse);
	if (pAppl->inuse == 0) {
        /*--- CA_PRINTF("Release: inuse=0\n"); ---*/
        return;
    }


#if (CONFIG_FBOX_UBIK2 == 5)
	printk("Error Martin Pommerenke fragen: Warum Old RELEASE %d????\n", pAppl->ApplId);
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 5) ---*/
    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++) {
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_0) continue;
        if (CAP_NCCIApplId(ncci) != pAppl->ApplId) continue;

        assert (CAP_NCCIPLCI(ncci) != NO_PLCI);
        assert (CAP_PLCIActAppl (CAP_NCCIPLCI(ncci)) == pAppl);
        assert (CAP_PLCIState (CAP_NCCIPLCI(ncci)) != CAP_PLCI_STATE_0);

        if (ChM_IsBChan(CAP_NCCIBCH(ncci))) E1B_Deactivate(CAP_NCCIBCH(ncci));
    }
#else /* defined(C_PASSIV) && ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))*/
    NOT_USED(pvoid);
#endif /* defined (C_PASSIV) && ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */
}
#endif /* !defined(AMA_OS) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void CAP_MgtFinitPLCI(PLCI p) {
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    NCCI        ncci;
    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++) {
        if (CAP_NCCIState(ncci) != CAP_NCCI_STATE_5) continue;
        if (CAP_NCCIPLCI(ncci) != p) continue;
        CAP_BDoDisconnectB3Resp(ncci);
    }
#else
    NOT_USED(p);
#endif

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __CAPI_RELEASE (_cap20_appl *pAppl) {
    PLCI        plci;
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    NCCI        ncci;
#endif

    assert (pAppl != NULL);
    if (pAppl == NULL) return;

    CAP_MRelease(pAppl->ApplId);
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++) {
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_0) continue;
        if (CAP_NCCIApplId(ncci) != pAppl->ApplId) continue;
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_IN_RELEASE) continue;
        assert (CAP_NCCIPLCI(ncci) != NO_PLCI);
        assert (CAP_PLCIActAppl (CAP_NCCIPLCI(ncci)) == pAppl);
        assert (CAP_PLCIState(CAP_NCCIPLCI(ncci)) != CAP_PLCI_STATE_0);
        switch (CAP_NCCIState(ncci)) {
        /*----- den Rest aufrÑumen -----*/
        case CAP_NCCI_STATE_ACT:
        case CAP_NCCI_STATE_1:
        case CAP_NCCI_STATE_2:
        case CAP_NCCI_STATE_3:
            if (ChM_IsBChan(CAP_NCCIBCH(ncci))) E1B_Deactivate(CAP_NCCIBCH(ncci));
            B3_Enqueue32(NL_RELEASE_REQ, ncci, 0, CAP_NCCIBCH(ncci));
            break;
        case CAP_NCCI_STATE_4:
        case CAP_NCCI_STATE_IN_DEAKT:
            /*--- RELEASE_REQ ist schon passiert ---*/
            if (ChM_IsBChan(CAP_NCCIBCH(ncci))) E1B_Deactivate(CAP_NCCIBCH(ncci));
            break;
        case CAP_NCCI_STATE_5:
        case CAP_NCCI_STATE_0:
        case CAP_NCCI_STATE_IN_RELEASE:
            break;
       }
        /*----- Resourcen freigeben -----*/
        CAP_BDoDisconnectB3Resp(ncci);
    }
#endif
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        unsigned i;

        /*----- CAP_PLCINumAppls (plci) == 0 <==> plci not allocated -----*/
        for (i = 0; i < CAP_PLCINumAppls (plci); i++) {
            if (CAP_PLCIpApplbyI (plci, i) != pAppl) continue;
            if (CAP_PLCIStatebyI (plci, i) ==  CAP_PLCI_STATE_0) continue;
            if (CAP_PLCIIsOwningAppl (plci, i)) {
                /*----- nur wenn dieser Appl der plci exklusiv gehîrt... -----*/
                if (CAP_PLCIStatebyI (plci, i) != CAP_PLCI_STATE_6) {
                    D3_Enqueue32(NL_DEACTIVATE_REQ, plci, 0, CAP_PLCIDChan(plci));
                }
                CAP_DDoDisconnectResponse(plci);
                break;
            }
            else {
                /*----- ... oder ein CONNECT_IND noch nicht beantwortet ist -----*/
                if (CAP_PLCIStatebyI (plci, i) == CAP_PLCI_STATE_2) {
                    /*----- UND diese Anwendung die einzige ist ! Deswegen: -----*/
                    /*----- gibt es noch andere Applikationen, die noch -----*/
                    /*----- nicht geantwortet haben -----*/
                    unsigned j;
                    for (j = 0; j < CAP_PLCINumAppls(plci); j++) {
                        if (j == i) continue;
                        if (CAP_PLCIStatebyI (plci, j) == CAP_PLCI_STATE_2) {
                            break;
                        }
                    }
                    if (j == CAP_PLCINumAppls(plci)) {
                        /*----- einzige Anwendung mit offenem CONNECT_IND -----*/
                        D3_Enqueue32(NL_DEACTIVATE_REQ, plci, 0, CAP_PLCIDChan(plci));
                        CAP_DDoDisconnectResponse(plci);
                        break;
                    }
                }
            }
            CAP_PLCIStatebyI (plci, i) = CAP_PLCI_STATE_0;
        }
    }
    CA_MAP_RELEASE((void *)pAppl);
#if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
    VCommCtrlApplCleanup(pAppl->ApplId);
#endif /*--- #if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__)) ---*/

    memset (pAppl, 0, sizeof (*pAppl));

    CAPI_RebuildD3Mask(-1, TRUE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(POSTBANK_MGT)
static int CheckX31Busy(void)
{
NCCI    ncci;
PLCI    plci;

    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++)
    {
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_0)
            continue;       /* inaktiv => interessiert nicht */

        plci = CAP_NCCIPLCI(ncci);
        if (CAP_PLCIProtocol(plci)->B2Proto == CAP20_B2_LAPD)
            return TRUE;    /* hier ist eine Verbindung LAPD */
    }
    return FALSE;       /* keine Verbindung: "aktiv UND LAPD" gefunden */
}


static void CheckX31BusyProcess(Process *p)
{
    p = p;
    while (1)
    {
        ChanInInt(&ChanX31Req);
        ChanOutInt(&ChanX31Req, CheckX31Busy());
    }
}
#endif
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void CAPI_InitResetAllRessourcen(void)
{
    CAP_MInitResetAllRessourcen();
#   if defined(DYN_MEM)
    if (CAP20_P != NULL)
    {
        CA_FREE(CAP20_P);
        CAP20_P = NULL;
    }
    if (CAP20_N != NULL)
    {
        CA_FREE(CAP20_N);
        CAP20_N = NULL;
    }
#   endif
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))*/
/*---------------------------------------------------------------------------*\
 * void CAPI_Init(void)
\*---------------------------------------------------------------------------*/
int CAPI_Init(void) {

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    NCCI ncci;
#endif
    PLCI plci;
    CAP_MInit();

#if !defined(AMA_OS)
    CA_INIT ( sizeof (_cap20_appl), (void (*) (void *, unsigned)) Register,
                                    (void (*) (void *)) Release,
#if defined(D2L) && !defined(D2L_NT)
                                    (void (*) (void)) NULL );
#else
                                    (void (*) (void)) E1_Exit);
#endif
#endif /* !defined(AMA_OS) */

    CAP_MAX_PLCI = D3_MAXX_PLCI;
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    CAP_MAX_NCCI = B3_MAX_NCCI;
#endif
#   if !defined(DYN_MEM)
    {
    static char ps[D3_MAXX_PLCI * sizeof(_cap20_plci)];
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    static char ns[B3_MAX_NCCI * sizeof(_cap20_ncci)];
#endif
    memset(ps, 0, sizeof(ps));
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    memset(ns, 0, sizeof(ns));
#endif
    CAP20_P = (_cap20_plci*)ps;
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    CAP20_N = (_cap20_ncci*)ns;
#endif
    }
#   else
    CAP20_P = CA_MALLOC (CAP_MAX_PLCI * sizeof(_cap20_plci) );
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    CAP20_N = CA_MALLOC (CAP_MAX_NCCI * sizeof(_cap20_ncci) );
#   endif
    if (!CAP20_P
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
                         || !CAP20_N
#endif
       ) return 1;
#endif

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    for (ncci = 0; ncci < CAP_MAX_NCCI; ncci++) CAPI_BFinitNCCI(ncci);
#endif
    for (plci = 0; plci < CAP_MAX_PLCI; plci++) CAP_DFinitPLCI(plci);

#   if defined(POSTBANK_MGT)
    /*ChanX31Req = ChanAlloc();*/
    ChanInit(&ChanX31Req);
    *(Channel**)1024 = &ChanX31Req;
    ProcRun (ProcAlloc (CheckX31BusyProcess, 512, 0));
#   endif

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CAPI_RebuildD3Mask(int Interface, int CalledByListen) {
    _cdword             CIPmask;
    _cap20_appl         *pAppl;
    __ApplsFirstNext    afn[1];

    if (Interface == -1) {
        unsigned int ret = FALSE;
        for (Interface = 0 ; Interface < D_MAXCHANNEL; Interface++) {
            if (CAPI_RebuildD3Mask(Interface, FALSE)) {
                ret = TRUE;
            }
        }
        if (CalledByListen && pfCA_WakeupControl) {
            (*pfCA_WakeupControl)(ret);
        }
        return ret;
    }

    CIPmask = 0;
    CA_APPLDATA_FIRST(afn);
    do {
        pAppl = (void *)afn->Buffer;
        assert (pAppl != NULL);
        if (pAppl->inuse) CIPmask |= pAppl->CIPmask[Interface];
    } while (CA_APPLDATA_NEXT(afn) != NULL);

#	if defined (NT_D_CHANNEL)
    if (IsNtChannel(Interface))
    {
        D3N_SetCIPMask (CIPmask, Interface);
    }
    else
#	endif    
    {
        D3_SetCIPMask (CIPmask, Interface);
    }
    if (CalledByListen && pfCA_WakeupControl) {
        (*pfCA_WakeupControl)(CIPmask != 0);
    }

#   if defined(VCOMM) || defined(ATM)
#   if defined(ATM)
    if (Interface != 1)    /* kein V1_Activate() f¸r das ATM-Interface! */
    {
#   endif
    if (CIPmask || D2_GetState(0))
        V1_Activate(TRUE, TRUE, FALSE);
    else
        V1_Activate(FALSE, TRUE, FALSE);
#   if defined(ATM)
    }
#   endif
#   endif

    return CIPmask ? TRUE : FALSE;
}
