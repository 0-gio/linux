/*---------------------------------------------------------------------------*\

 * $Id: d3_data.c 1.18 2005/02/09 15:52:32Z MPlein Exp $

 * $Log: d3_data.c $
 * Revision 1.18  2005/02/09 15:52:32Z  MPlein
 * -MP: Syntaxerror
 * Revision 1.17  2005/02/09 13:05:02Z  MPlein
 * -KL/HJO/MP: d3_cr.* und d3n_cr.* parallel (NT_MODE)
 * Revision 1.16  2004/03/15 12:22:17Z  strevisany
 * - SIP-Routing hinzugefuegt
 * Revision 1.15  2002/02/28 10:10:08Z  klinde
 * neue Troja Implementation
 * Revision 1.14  2000/07/10 14:22:48Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.13  1999/11/08 16:36:04Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.12  1999/06/09 12:02:02Z  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.11  1999/05/04 13:20:02  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.10  1998/11/11 16:14:10  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.9  1998/10/06 13:53:57  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.8  1998/04/09 11:31:22  HJOrtmann
 * - HJO/MP: VCOMM ƒnderungen wg. Freigeben Schnittstelle
 * Revision 1.7  1997/04/10 08:27:42  HJORTMANN
 * - HJO/MP: CIPMask fÅr Siemens S3,S4 setzen
 * Revision 1.6  1996/10/10 18:22:06  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.5  1996/09/11 10:03:17  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.4  1996/09/11 09:59:53  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.3  1996/09/09 15:58:58  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.2  1996/07/18 15:22:05  HJORTMANN
 * - HJO: INFO_REQ/IND auf Controller mit Dummy CR
 * Revision 1.1  1996/03/08 16:21:46  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/
#include "basetype.h"

#include "bconsts.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_cr.h"
#include "d3_hndlr.h"
#include "queues.h"
#include "mem_sub.h"
#include "d3_plci.h"

#if defined(MOBILE)
#include "gsm.h"
#endif
#if defined(VCOMM)
void V1_SetCIPMask(unsigned long);
#endif


static D3CALL           D3Call[D3_MAXX_PLCI];

D3DATA                  D3Data;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_Init (void)  {
    int         i;

    memset ( D3Call, 0, sizeof(D3Call));
    memset (&D3Data, 0, sizeof(D3Data));
    memset (&Plci_Interface, 0, sizeof(Plci_Interface));

    for (i = 0; i < D3_MAX_BCHAN; i++) {
        D3Data.BChannelUsedByPLCI[i] = NO_PLCI;
    }

    for (i = 0; i < D3_MAXX_PLCI; i++) {
        D3_InitTransAction (i);
    }

    for (i = 0; i < D_MAXCHANNEL; i++) {
        D3Data.D2_Status[i] = D2_DISCONNECTED;
        D3Data.CIPmask[i] = 0;
    }

    D3_ProtocolInit();
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_SetTransAction (PLCI plci) {
    assert ((unsigned)plci < D3_MAXX_PLCI);
    D3Data.plci = plci;
    D3Data.pD3Call = &D3Call[plci];
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_InitTransAction (PLCI i) {
    assert ((unsigned)i < D3_MAXX_PLCI);
    D3Data.plci = i;
    D3Data.pD3Call = &D3Call[i];
    assert (!D3_PLCIInUse);
    memset (&D3Call[i], 0, sizeof (*D3Data.pD3Call));
    D3Call[i].BCh = -1;
#   if defined(SIP)
    D3Call[i].SIP_ConnectedPlci = NO_PLCI;
#   endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(T1)
/*----- bei T1 als RPC implementiert -----*/
void D3_SetCIPMask(unsigned long CIP_Mask, int Interface) {
    int Old_Interface;

    Old_Interface = D3_Interface;
    D3_Interface  = Interface;
    D3_CIPmask = (ULONG) CIP_Mask;

#   if defined(MOBILE)
    GSM_SetCIPMask(CIP_Mask);
#   endif /*--- #if defined(MOBILE) ---*/
#   if defined(VCOMM)
    V1_SetCIPMask(CIP_Mask);
#   endif /*--- #if defined(VCOMM) ---*/
    D3_Interface = Old_Interface;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3CALL *D3_GetTransAction (PLCI plci) {
    assert ((unsigned)plci < D3_MAXX_PLCI);
    return &D3Call[plci];
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_ForceLocalReleaseInd(PLCI plci, int Reason, int Cause, ChT_ChannelId ChanId) {
    D3_INFO *pD3Info;

    assert ((unsigned)plci < D3_MAXX_PLCI);
    /* simulate a disc ind */
    pD3Info = MEM_SubAlloc( NULL, sizeof(D3_INFO));
    if (pD3Info) {
        memset (pD3Info, 0, sizeof(D3_INFO));
        pD3Info->ReleaseReason = Reason;
        pD3Info->ReleaseCause = Cause;
    }
    CAPI_DEnqueue32 (NL_RELEASE_IND, plci, QUEUE_Ptr2Param(pD3Info), ChanId);
    /* called by CAPI, so set interface */
    D3_ChanId    = ChanId;
    D3_Interface = (int) ChM_GetChannelNr(ChanId);
    D3_SetTransAction(plci);
    D3_CRFree();
}



