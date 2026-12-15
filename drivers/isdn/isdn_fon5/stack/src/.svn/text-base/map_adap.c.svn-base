/*---------------------------------------------------------------------------*\

 * $Id: map_adap.c 1.55 2005/08/25 08:43:24Z strevisany Exp $

 * $Log: map_adap.c $
 * Revision 1.55  2005/08/25 08:43:24Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.54  2004/09/14 10:07:06Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung f¸r den CAPI-Filter-Treiber
 * Revision 1.53  2004/06/02 07:52:10Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.52  2004/03/16 16:52:52Z  strevisany
 * Revision 1.51  2003/12/11 13:26:18Z  NPansch
 * - NP: CA_MAP_GET_CMSG() kˆnnte bei Relase eine Message einqueuen
 *       -> "SomethingDone" im Scheduler nˆtig
 * Revision 1.50  2003/10/27 11:26:56Z  klinde
 * Include Anweisung Linux-kompatibel gemacht
 * Revision 1.49  2003/09/03 12:29:46Z  mpommerenke
 * Revision 1.48  2003/06/25 10:32:40Z  Mplein
 * -MP:Compilerwarnings B1
 * Revision 1.47  2001/05/31 11:41:11Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.46  2000/11/07 12:37:24Z  MPommerenke
 * - MaPom/Sven: FREE_NCCI bei Release bei Fritz!X
 * Revision 1.45  2000/07/21 10:04:29Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.44  2000/07/10 14:22:50Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.43  2000/03/27 10:34:07Z  OStoyke
 * DFriedel/Ostoyke: Linux-Anpassungen (Slash)
 * Revision 1.42  2000/02/22 14:59:31Z  HJOrtmann
 * Revision 1.41  1999/12/02 14:15:32Z  MPommerenke
 * Revision 1.40  1999/12/02 13:19:14Z  MPommerenke
 * - MaPom: funktionsname CAPI_RELEASE ---> __CAPI_RELEASE
 * Revision 1.39  1999/09/30 09:06:08Z  HJOrtmann
 * - HJO: Patchvalue richtig
 * Revision 1.38  1999/09/14 07:56:32Z  MPommerenke
 * - MaPom: Patch Values auf neue Methode
 * Revision 1.37  1999/09/07 14:09:06Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.36  1999/09/06 14:27:19Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.35  1999/06/11 09:21:12Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.34  1999/06/09 07:42:14  MPommerenke
 * - MaPom: korrektur wegen CAPI20_ONLY
 * Revision 1.33  1999/06/08 16:05:29  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.32  1999/06/07 16:34:09  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.31  1999/06/04 10:21:06  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.30  1999/03/03 11:10:38  HJOrtmann
 * - HJO: Anpassungen ARM_CC
 * Revision 1.29  1999/02/25 13:49:30  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.28  1999/02/25 13:25:18  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.27  1999/02/09 08:51:48  HJOrtmann
 * - MP: magic debugging...
 * Revision 1.26  1998/11/11 16:14:12  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.25  1998/09/01 11:52:58  HJOrtmann
 * - HJO: ManufacturerReq ab sofort immer unter CAPI 1.1
 * Revision 1.23.2.2  1998/01/20 17:36:35  HJOrtmann
 * - HJO/TJ: Mapper muﬂ bei Bedarf Scheduler aufwecken
 * Revision 1.23.2.1  1997/03/14 14:48:48  HJOrtmann
 * Duplicate revision
 * Revision 1.22  1997/02/24 15:36:46  HJORTMANN
 * - Karsten/HJO: CAPI 1.1 Messagenummern Fehler korrigiert
 * Revision 1.21  1997/01/30 14:59:58  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.20  1996/11/05 16:11:51  HJORTMANN
 * - HJO: bei RELEASE: ApplId 0 gÅltig, deswegen PLCIData auf InUse prÅfen!
 *        KonsistenzChecks bei !NDEBUG
 * Revision 1.19  1996/10/10 18:22:08  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.18  1996/09/09 15:09:24  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.17  1996/09/09 11:07:12  HJORTMANN
 * - HJO/JOSH: CA_NEW_NCCI erhÑlt zusÑtzlich die Blocksize
 * Revision 1.16  1996/09/09 10:48:41  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.15  1996/08/27 13:16:03  DFRIEDEL
 * - Diego: Korrektur fÅr CAPI20_ONLY CA_MAP_GET_MSG _cmsg setzen
 * Revision 1.14  1996/08/05 11:51:39  DFRIEDEL
 * - Diego: Fehler CAPI20_ONLY wg. CAPI_RELEASE beseitigt
 * Revision 1.13  1996/08/02 17:45:07  DFRIEDEL
 * - Diego: Release-Msg fÅr CAPI20_ONLY auch bearbeiten
 * Revision 1.12  1996/07/23 10:09:36  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.11  1996/05/28 19:38:46  HJORTMANN
 * - HJO: memset() auf CMSG fÅr CAPI1.1 notwendig ?!
 * Revision 1.10  1996/05/28 17:40:46  HJORTMANN
 * - HJO: 56kBit Problematik incomming/outgoing auf CIP 8 / V110sync abbilden
 * Revision 1.9  1996/05/28 11:05:28  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.10  1996/05/24 16:09:53  HJORTMANN
 * - HJO: erster Versuch: mappen von D3Trace Anforderung fÅr Stocki
 * Revision 1.9  1996/05/23 13:37:22  HJORTMANN
 * - HJO: DDI fÅr CAPI 1.1 Anwendungen
 * Revision 1.8  1996/05/14 11:47:01  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.7  1996/04/29 14:52:45  HJORTMANN
 * -HJO: bei DISCONNECT_B3_IND kommt noch ncci==-1 :-(((
 *       deswegen erst mal return eingebaut...
 * Revision 1.6  1996/04/18 14:54:49  DFRIEDEL
 * - Diego: BChannelSelectState in PLCIdata eingefÅhrt, um "verspÑtete"
 *          SelectB2 bzw. SelectB3 Request zu unterstÅtzen
 *          Korrektur Controller beim GetParamsReq und initialisieren
 *          von Controller_11 auf 0x83
 *          Korrektur beim Lîschen von alloziierter Struktur NCPI_20 beim
 *          ConnectB3Req
 * Revision 1.5  1996/04/17 14:17:27  DFRIEDEL
 * - Diego: Fehlerwert bei bereits eingetragener MSN
 * Revision 1.4  1996/04/16 12:56:16  DFRIEDEL
 * - Diego, HJO: BerÅcksichtigung von ConnectInd-Broadcasts mit identischem
 *               PLCI-Werten fÅr unterschiedliche ApplIds durch Erkennung
 *               von konkurrienden Listens und speziellem Mapper-Ignore
 *               Cause 0x1001 im ConnectResp
 *               Korrektur bei der Initialisierung der Protokolle
 * Revision 1.3  1996/03/26 14:45:42  HJORTMANN
 * - HJO: ALERT_REQ an CAPI 2.0, falls CAPI1.1 CONNECT_IND erhÑlt
 * Revision 1.2  1996/03/14 14:16:11  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Aufruf der entsprechenden _fxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:54  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/

#include "basetype.h"

#if !defined (CAPI20_ONLY)

#include "utils/lower.h"

#include "capi20.h"
#include "d3_data.h"
#include "b3_data.h"
#include "cap20.h"
#include "cap20d.h"
#include "mapper11/constcia.h"
#include "map_cnv1.h"
#include "map_cnv2.h"
#include "map_trns.h"
#include "map_libf.h"
#include "ca_map.h"
#include "map_adap.h"
#include "critical.h"
#include "patch.h"
#include "capierr.h"
#include "debug.h"
#if defined(RTOS)
#include <sema.h>
extern SEMA CA_SemaCAPIApp[1];
#endif
#if defined (C_PASSIV)
#include "schedule.h"
#endif
#include "mdebug.h"

typedef struct _ListenInfoStruct {
    struct _ListenInfoStruct   *Next;
    struct _ListenInfoStruct   *Prev;
    unsigned short              Internalnumber;
    unsigned short              Originalnumber;
    int                         Cause;      /*----- Was hat den Listen_req hervorgerufen -----*/
    int                         plci;   /*----- wird nur fÅr CONNECT_REQ gebraucht -----*/
} ListenInfoStruct;

static ListenInfoStruct    ListenInfoBase = {0};

static void FreeNCCI_by_pointer(NCCIstruct *p);

char        MSNTable[10][MSNLength];
static BOOL MSNTableStatus[10];
PLCIstruct  *PLCIdata=NULL;
NCCIstruct  *NCCIdata=NULL;

static      BOOL            LocalMessages = FALSE;
static      unsigned char  *MBuf[3];

#if (!defined(NDEBUG))
unsigned    MAP_OUTPUT = 0;

static char Hexbuffer[2048];
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static char *MakeHex(char *buffer, unsigned char *bla, unsigned int len) {
    static char HEX[16] = {'0','1','2','3','4','5','6','7',
                           '8','9','A','B','C','D','E','F'};
    unsigned int    x;
    char __far      *q;

    assert(buffer != NULL);
    q = buffer;
    for (x=0; x<len; x++) {
        *q = HEX[*bla >> 4];
        q++;
        *q = HEX[*bla & 0x0F];
        q++;
        *q = ' ';
        q++;
        bla++;
    }
    *q = '\n';
    *(q+1) = '\0';
    return buffer;
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CA_MAP_GetPLCI(unsigned long MAP_PLCI) {
    int index;
    for (index=0; index<CAP_MAX_PLCI; index++)
        if (PLCIdata[index].PLCI_20 == MAP_PLCI) return index;
    return -1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int AllocPLCI(unsigned long MAP_PLCI) {
    int index;
    assert (MAP_PLCI != 0);
    for (index=0; index<CAP_MAX_PLCI; index++) {
        if (PLCIdata[index].PLCI_20 == -1) {
            PLCIdata[index].PLCI_20 = MAP_PLCI;
            PLCIdata[index].B2protocol_11 = 1;
            PLCIdata[index].B3protocol_11 = 1;
            return index;
        }
    }
    return -1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void FreePLCI(int Index) {

    assert ((Index >= 0) && (Index < CAP_MAX_PLCI));
    if ( ! ((Index >= 0) && (Index < CAP_MAX_PLCI))) return;

    if (PLCIdata[Index].PLCI_20 == -1) return;

    if (PLCIdata[Index].pNCCIstruct) {
#       if (!defined(NDEBUG))
        CA_PRINTF ("Map11:FreePLCI(%d): NCCI in use !!!\n", Index);
#       endif
        FreeNCCI_by_pointer(PLCIdata[Index].pNCCIstruct);
    }

    assert (PLCIdata[Index].pNCCIstruct == NULL);

    if (PLCIdata[Index].NCPI_20 != NULL)  CA_FREE(PLCIdata[Index].NCPI_20);
    if (PLCIdata[Index].ConnectedAddress_11 != NULL)
                                          CA_FREE(PLCIdata[Index].ConnectedAddress_11);
    if (PLCIdata[Index].DLPD_11 != NULL)  CA_FREE(PLCIdata[Index].DLPD_11);
    if (PLCIdata[Index].NCPD_11 != NULL)  CA_FREE(PLCIdata[Index].NCPD_11);

    memset(&(PLCIdata[Index]), 0, sizeof(PLCIstruct));
    PLCIdata[Index].PLCI_20 = (unsigned long)-1;

}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CA_MAP_GetNCCI(unsigned long MAP_NCCI) {
    int index;
    for (index=0; index<CAP_MAX_NCCI; index++)
        if (NCCIdata[index].NCCI_20 == MAP_NCCI) return index;
    return -1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int AllocNCCI(unsigned long MAP_NCCI) {
    int index;
    assert (MAP_NCCI != 0);
    for (index=0; index<CAP_MAX_NCCI; index++) {
        if (NCCIdata[index].NCCI_20 == (unsigned long)-1) {
            NCCIdata[index].NCCI_20 = MAP_NCCI;
            return index;
        }
    }
    return -1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void FreeNCCI(int Index) {

    assert ((Index >= 0) && (Index < CAP_MAX_NCCI));
    if ( ! ((Index >= 0) && (Index < CAP_MAX_NCCI)) ) return;

    assert (NCCIdata[Index].NCCI_20 != (unsigned long)-1);
    assert (NCCIdata[Index].pPLCIstruct != NULL);
    assert (NCCIdata[Index].pPLCIstruct->pNCCIstruct == &(NCCIdata[Index]));

#   if !defined(NDEBUG)
    assert (NCCIdata[Index].PLCI_20 == NCCIdata[Index].pPLCIstruct->PLCI_20);
    assert (NCCIdata[Index].ApplID == NCCIdata[Index].pPLCIstruct->ApplID);
#   endif


    NCCIdata[Index].pPLCIstruct->pNCCIstruct = NULL;   /* Verkettung lîschen */
    if (NCCIdata[Index].NCPI_20 != NULL) CA_FREE(NCCIdata[Index].NCPI_20);

    memset(&(NCCIdata[Index]), 0, sizeof(NCCIstruct));
    NCCIdata[Index].NCCI_20 = (unsigned long)-1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void FreeNCCI_by_pointer(NCCIstruct *p) {

    assert (p != NULL);
    assert (p->NCCI_20 != (unsigned long)-1);
    assert (p->pPLCIstruct != NULL);
    assert (p->pPLCIstruct->pNCCIstruct == p);

    p->pPLCIstruct->pNCCIstruct = NULL;   /* Verkettung lîschen */
    if (p->NCPI_20 != NULL) CA_FREE(p->NCPI_20);

    memset(p, 0, sizeof(NCCIstruct));
    p->NCCI_20 = (unsigned long)-1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void Clear_c11(CAPI11data *c11) {
    assert (c11 != NULL);
    if (c11->CallerAddress       != NULL) CA_FREE(c11->CallerAddress     );
    if (c11->ConnectedAddressNear!= NULL) CA_FREE(c11->ConnectedAddressNear );
    if (c11->DestinationAddress  != NULL) CA_FREE(c11->DestinationAddress);
    if (c11->DLPD                != NULL) CA_FREE(c11->DLPD              );
    if (c11->InfoElement         != NULL) CA_FREE(c11->InfoElement       );
    if (c11->NCPD                != NULL) CA_FREE(c11->NCPD              );
    if (c11->NCPI                != NULL) CA_FREE(c11->NCPI              );
    if (c11->Params              != NULL) CA_FREE(c11->Params            );
    if (c11->UserData            != NULL) CA_FREE(c11->UserData          );
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void Clear_c20(_cmsg *c20) {
    assert (c20 != NULL);
    if (c20->B1configuration               != NULL) CA_FREE(c20->B1configuration              );
    if (c20->B2configuration               != NULL) CA_FREE(c20->B2configuration              );
    if (c20->B3configuration               != NULL) CA_FREE(c20->B3configuration              );
    if (c20->BC                            != NULL) CA_FREE(c20->BC                           );
    if (c20->BChannelinformation           != NULL) CA_FREE(c20->BChannelinformation          );
    if (c20->CalledPartyNumber             != NULL) CA_FREE(c20->CalledPartyNumber            );
    if (c20->CalledPartySubaddress         != NULL) CA_FREE(c20->CalledPartySubaddress        );
    if (c20->CallingPartyNumber            != NULL) CA_FREE(c20->CallingPartyNumber           );
    if (c20->CallingPartySubaddress        != NULL) CA_FREE(c20->CallingPartySubaddress       );
    if (c20->ConnectedNumber               != NULL) CA_FREE(c20->ConnectedNumber              );
    if (c20->ConnectedSubaddress           != NULL) CA_FREE(c20->ConnectedSubaddress          );
    if (c20->FacilityConfirmationParameter != NULL) CA_FREE(c20->FacilityConfirmationParameter);
    if (c20->Facilitydataarray             != NULL) CA_FREE(c20->Facilitydataarray            );
    if (c20->FacilityIndicationParameter   != NULL) CA_FREE(c20->FacilityIndicationParameter  );
    if (c20->FacilityRequestParameter      != NULL) CA_FREE(c20->FacilityRequestParameter     );
    if (c20->HLC                           != NULL) CA_FREE(c20->HLC                          );
    if (c20->InfoElement                   != NULL) CA_FREE(c20->InfoElement                  );
    if (c20->Keypadfacility                != NULL) CA_FREE(c20->Keypadfacility               );
    if (c20->LLC                           != NULL) CA_FREE(c20->LLC                          );
    if (c20->ManuData                      != NULL) CA_FREE(c20->ManuData                     );
    if (c20->NCPI                          != NULL) CA_FREE(c20->NCPI                         );
    if (c20->Useruserdata                  != NULL) CA_FREE(c20->Useruserdata                 );
    /*----- memset nicht nîtig -----*/
}

/*--------------------------------------------------------------------------*\
    StructCopy kopiert bedingungslos den ersten Struct in einen neuen
    Speicherbereich, auch wenn target != NULL ist !!
\*--------------------------------------------------------------------------*/
static int StructCopy(unsigned char __far *source,
               unsigned char * (__far *target)) {
    assert (source != NULL);
    *target = (unsigned char *)CA_MALLOC(source[0] + 1) ;
    if (*target == NULL) return 1;
    _fmemcpy (*target, source, source[0] + 1);
    return 0;
}

/*--------------------------------------------------------------------------*\
    StructAssign kopiert den Inhalt des ersten Structs in den zweiten, wenn
    der erste Struct nicht nach NULL zeigt. Ist der zweite Struct schon
    existent, wird die LÑnge der beiden verglichen und bei öbereinstimmung
    der Inhalt sofort kopiert. Bei NichtÅbereinstimmung wird der zweite Struct
    erst gelîscht, dann wird Speicher gemalloct, dann kopiert. Der Zeiger
    wird in Target geschrieben.
\*--------------------------------------------------------------------------*/
static int StructAssign(unsigned char __far *source,
                        unsigned char **target) {

    if (source == NULL) {
        if (*target) {
            CA_FREE(*target);
            *target = NULL;
        }
        return 0;
    }

    /*----- source != NULL -----*/
    if (*target != NULL) {
        if ((*target)[0] == source[0]) {
            _fmemcpy (*target, source, source[0] + 1);
            return 0;
        }
        CA_FREE (*target);
    }

    if (StructCopy(source, target)) {
        assert (FALSE);
        return 1;
    }
    return 0;
}

/*--------------------------------------------------------------------------*\
    LocalMsg_c20 erzeugt aus der c20 Struktur eine CAPI 2.0 Message und
    fÅgt diese in die Locale Message Liste ein.
    Returnwert = 0 wenn erfolgreich, != 0 wenn nicht
\*--------------------------------------------------------------------------*/
static void LocalMsg_c20(_cmsg *c20) {
    static unsigned char        Buffer[MAX_MESSAGE_LENGTH];
    CA_MAP_LocalMessageStruct   *m20_local;
    CA_MAP_LocalMessageStruct   *dummy;
    _cap20_appl                 *pAppl;

    assert (c20 != NULL);

    pAppl = (_cap20_appl *)CA_APPLDATA(c20->ApplId);
    assert (pAppl != NULL);
    if (!pAppl) return;

    CA_MAP_Convert_c20_to_m20(c20, Buffer);

    m20_local = (CA_MAP_LocalMessageStruct *)CA_MALLOC(sizeof(struct _CA_MAP_LocalMessageStruct *) + Buffer[0] + 4);
    assert (m20_local != NULL);
    if (m20_local == NULL) {
        return;
    }

    if (pAppl->Map11_20Data.LocalMessage == NULL) {
        pAppl->Map11_20Data.LocalMessage = m20_local;
    }
    else {
        dummy = pAppl->Map11_20Data.LocalMessage;
        while (dummy->next != NULL) {
            dummy = dummy->next;
        }
        dummy->next = m20_local;
    }
    memcpy(&(m20_local->msg), Buffer, Buffer[0]);
    m20_local->next = NULL;

#   if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
        CA_PRINTF ("Down(write local): %s%s\n", CAPIMSGTYPE(c20->Command), CAPIMSGREQTYPE(c20->Subcommand) );
    }
#   endif

#if defined(RTOS)
    sema_signal (CA_SemaCAPIApp);
#   endif
#   if defined(C_PASSIV)
    Scheduler_PollStart(FALSE);
#   endif

    LocalMessages = TRUE;
    return;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static ListenInfoStruct *AddListenInfo(void) {
    ListenInfoStruct    *li;

    li = (ListenInfoStruct *)CA_MALLOC(sizeof(ListenInfoStruct));
    assert(li != NULL);
    if (li == NULL) {
        return NULL;
    }

    memset(li, 0, sizeof(ListenInfoStruct));
    li->Next = ListenInfoBase.Next;
    ListenInfoBase.Next = li;
    li->Prev = &ListenInfoBase;
    if (li->Next != NULL) {
        li->Next->Prev = li;
    }
    return li;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DeleteListenInfo(ListenInfoStruct *li) {
    assert (li != NULL);
    li->Prev->Next = li->Next;
    if (li->Next != NULL) {
        li->Next->Prev = li->Prev;
    }
    CA_FREE(li);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static ListenInfoStruct *GetListenInfo(unsigned short Internalnumber) {
    ListenInfoStruct    *li;

    li = ListenInfoBase.Next;
    while ((li != NULL) && (li->Internalnumber != Internalnumber)) {
        li = li->Next;
    }
    return li;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short InternalNumber(void) {
    static unsigned short number = 500; /*----- irgendein Wert -----*/
    return number++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *GetActualMSN (int EAZ) {
    static BYTE Buffer[40];
    Buffer[0] = (BYTE) (2 + MSNTable[EAZ][0]);
    Buffer[1] = (BYTE) (EAZ+'0');
    Buffer[2] = ':';
    memcpy (&Buffer[3], &(MSNTable[EAZ][1]), MSNTable[EAZ][0]);
    return Buffer;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int HandleManufacturerRequest_11(CAPI11data *c11,
                                        _cmsg *c20,
                                        unsigned char *mbuf1) {
    int         EAZ;

    if (c11->Ident != 0x4142) return 0;

#   if defined(_transputer)
    /*----- Stocki braucht Trace fÅr MPR -----*/
    if (c11->ManuCommand == 0x01) {
        c20->Command = CAPI_MANUFACTURER;
        c20->Subcommand = C20_REQUEST;
        c20->ManuID = 0x214D5641;
        c20->Class = 0;
        c20->Function = 1;
#       if defined(C_PASSIV)
#       error wer gibt hier die Ressourcen frei ???
#       endif
        c20->ManuData = CA_MALLOC(5);
        _fmemcpy (c20->ManuData, c11->Params[1] ? "\x04\xff\xff\x00\x00" : "\x04\x00\x00\x00\x00", 5);
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);
        return 1;
    }
#   else
    NOT_USED(c20);
#   endif

    EAZ = c11->Params[1] - '0';
    if ((EAZ < 1) || (EAZ > 9)) {
        c11->Info = 0x8000;
    } else {
        switch (c11->ManuCommand) {
        case 0x0101: /*----- Lesen -----*/
            c11->Params = GetActualMSN (EAZ);
            c11->Info   = (short)MSNTableStatus[EAZ];
            break;
        case 0x0102: /*----- Schreiben und Sichern -----*/
            if (
                (c11->Params[0] < 3)          ||
                (c11->Params[0] >= MSNLength) ||
                (c11->Params[2] != ':')
               ) {
                c11->Info = 0x8000;
            } else if (MSNTableStatus[EAZ]) {
                c11->Info = 0x8001;
            } else {
                unsigned    i, fAlreadyAvailable;
                /*----- ist die MSN schon mal wo eingetragen -----*/
                for (i = 1, fAlreadyAvailable = 0; (i < 10) && !fAlreadyAvailable; i++) {
                    /*----- i != EAZ <--> wir dÅrfen dasselbe nochmal eintragen -----*/
                    if ((i != (unsigned)EAZ) && (MSNTable[i][0] == (c11->Params[0] - 2))) {
                        fAlreadyAvailable = (_fmemcmp (&MSNTable[i][1], &c11->Params[3], MSNTable[i][0]) == 0);
                    }
                }
                if (fAlreadyAvailable) {
                    c11->Info = 0x8000;
                } else {
                    MSNTable[EAZ][0] = (BYTE)(c11->Params[0] - 2);
                    _fmemcpy (&MSNTable[EAZ][1], &c11->Params[3], MSNTable[EAZ][0]);
                    MSNTableStatus[EAZ] = 1;
                    c11->Info = 0;
                }
            }
            break;
        case 0x0103: /*----- Eintrag auf Defaultwert setzen -----*/
            if (MSNTableStatus[EAZ]) {
                c11->Info = 0x8001;
            } else {
                MSNTable[EAZ][0] = 1;
                MSNTable[EAZ][1] = (BYTE)(EAZ + '0');
                c11->Info = 0;
            }
            break;
        case 0x0104: /*----- Eintrag freigeben -----*/
            c11->Info = (short)MSNTableStatus[EAZ];
            MSNTableStatus[EAZ] = 0;
            c11->Params = GetActualMSN (EAZ);
            break;
        default:
            c11->Info = 0x8000;
            break;
        }
    }
    c11->Subcommand = C11_CONFIRMATION;
    CA_MAP_Convert_c11_to_m11(c11, mbuf1);
    return 0;
}


/*##########################################################################*\
#####################                                   ######################
#####################       Nachrichtenbehandlung       ######################
#####################                                   ######################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
    RÅckgabewerte von CA_MAP_GET_CMSG:

    returnwert 1 wenn eine CAPI 2.0 Nachricht vorliegt
    returnwert 0 wenn KEINE CAPI 2.0 Nachricht vorliegt
\*--------------------------------------------------------------------------*/
static int HandleRequest_11(CAPI11data *c11, _cmsg *c20,
                            unsigned char *mbuf1, unsigned char *mbuf2) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c11->Command) {
    case C11_CONNECT: {
        ListenInfoStruct *li;
        int         plci;
        _cap20_appl *pAppl;

        plci = AllocPLCI(c20->adr.adrPLCI);    /* PLCI struktur belegen */
        assert (plci != -1);
        PLCIdata[plci].ApplID = c11->ApplID;

        pAppl = CA_APPLDATA(c11->ApplID);
        assert (pAppl != NULL);
      /*----- Merken der Infomask -----*/
        PLCIdata[plci].InfoMask_11      = c11->InfoMask;

      /*-- Daten werden fÅr get_params gespeichert --*/
        PLCIdata[plci].BChannel_11      = c11->BChannel;
        PLCIdata[plci].Service_11       = c11->OutgoingService;
        PLCIdata[plci].ServiceAdd_11    = c11->OutgoingServiceAdd;
        PLCIdata[plci].ServicedEAZ_11   = c11->SourceEAZ;
        StructAssign(c11->DestinationAddress, &(PLCIdata[plci].ConnectedAddress_11));

        /*----- 56kBit mappen -----*/
        if (c20->CalledPartyNumber[c20->CalledPartyNumber[0]] == 'r') {
            c20->CalledPartyNumber[0] --;
            PLCIdata[plci].Is56kBit = TRUE;
            if (c20->CIPValue == 2) c20->CIPValue = 8;
        }

        if (c20->InfoMask  != 0) { /*----- InfoMask bei CAPI20 nur bei Listen_Req -----*/
            c20->CIPmask    = pAppl->CIPmask[0];
            c20->Command    = C20_LISTEN;
            c20->Subcommand = C20_REQUEST;
            c20->Messagenumber = InternalNumber(); /*-- zur spÑteren Identifizierung --*/

            li = AddListenInfo();
            if (!li) {
                return 1;
            }
            li->Internalnumber = c20->Messagenumber;
            li->Originalnumber = c11->Messagenumber;
            li->Cause          = C11_CONNECT;
            li->plci           = plci;
            return 1;
        }
      /*-- die Interne Nummer dient dazu mehrere connect request's --*/
      /*-- mit gleicher Messagenumber auseinanderzuhalten --*/
        PLCIdata[plci].IdentifyMessagenumber = InternalNumber();
        c20->Messagenumber = PLCIdata[plci].IdentifyMessagenumber;
        PLCIdata[plci].RealMessagenumber = c11->Messagenumber;

        c20->Command    = C20_CONNECT;
        c20->Subcommand = C20_REQUEST;
        return 1;
    }
    case C11_CONNECT_INFO:
        c20->Command    = C20_INFO;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_DISCONNECT:
        c20->Command    = C20_DISCONNECT;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_LISTEN: {
        ListenInfoStruct    *li;
        _cap20_appl         *pAppl, *pActAppl;
        __ApplsFirstNext    Appls[1];
        USHORT              mask;

        pAppl = (_cap20_appl *)CA_APPLDATA (c20->ApplId);
        assert (pAppl != NULL);
        if (!pAppl) return 0;

        mask = (c11->ServicedEAZMask & 0x01) ? 0x3ff : c11->ServicedEAZMask;
        CA_APPLDATA_FIRST(Appls);
        do {
            pActAppl = (_cap20_appl *)Appls->Buffer;
            if (pActAppl->inuse) {
                if (pActAppl->ApplId == c20->ApplId) continue;
                if ((pActAppl->Map11_20Data.ServicedSImask_11 & c11->ServicedSIMask)
                    && (pActAppl->Map11_20Data.ServicedEAZmask_11 & mask)) {
                    c11->Subcommand = C11_CONFIRMATION;
                    c11->Info       = E_INV_LISTEN;
                    CA_MAP_Convert_c11_to_m11(c11, mbuf1);
                    return 0;
                }
            }
        } while (CA_APPLDATA_NEXT(Appls) != NULL);

        if (c11->ServicedEAZMask == 0) {
            c20->CIPmask = 0;  /*-- damit keine Rufe mehr vom CAPI geliefert werden --*/
        }
        /*----- ServicedEAZMask wird zwischengespeichert weil keine Entsprechung im -----*/
        /*----- CAPI 2.0. Bei incoming call mu· geprÅft werden, ob Ruf hochgereicht wird -----*/
        pAppl->Map11_20Data.ServicedEAZmask_11  = mask;
        pAppl->Map11_20Data.ServicedSImask_11   = c11->ServicedSIMask;
        pAppl->Map11_20Data.InfoMask_11         = c11->InfoMask;

        li = AddListenInfo();
        assert (li != NULL);
        if (!li) {
            return 0;
        }
        li->Internalnumber = InternalNumber();
        li->Originalnumber = c11->Messagenumber;
        li->Cause = C11_LISTEN;

        c20->Messagenumber = li->Internalnumber; /*-- zur spÑteren Identifizierung --*/
        c20->Command    = C20_LISTEN;
        c20->Subcommand = C20_REQUEST;
        return 1;
    }
    case C11_GET_PARAMS: {
        int         plci;

      /*----- an dieser Stelle mu· eine lokale Nachricht erzeugt -----*/
      /*----- werden, da diese Funktion in CAPI 2.0 nicht existiert -----*/

        c11->Subcommand    = C11_CONFIRMATION;

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1) {
            c11->Info = 0x2002;    /*----- falscher PLCI -----*/
        }
        else {
            c11->Controller        = CA_MAP_Controller_11(c20->adr.adrPLCI & 0x000000FF);
            c11->BChannel          = PLCIdata[plci].BChannel_11;

            /*----- nur ein NCCI pro PLCI !! -----*/

            if (PLCIdata[plci].pNCCIstruct != NULL)
                if (! PLCIdata[plci].pNCCIstruct->WaitingForListenB3)
                    c11->B3LinkCount   = 1;

            c11->Service           = PLCIdata[plci].Service_11;
            c11->ServiceAdd        = PLCIdata[plci].ServiceAdd_11;
            c11->ServicedEAZ       = PLCIdata[plci].ServicedEAZ_11;
            StructAssign(
                PLCIdata[plci].ConnectedAddress_11,
                &(c11->ConnectedAddressNear));
        }
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);

        return 0;
    }
    case C11_INFO: {
        ListenInfoStruct *li;
        _cap20_appl *pAppl;

      /*----- INFO_REQ auf LISTEN_REQ umbiegen, gespeicherte CIPmask verwenden -----*/

        li = AddListenInfo();
        assert (li != NULL);
        if (!li) {
            return 0;
        }

        li->Internalnumber = InternalNumber();
        li->Originalnumber = c11->Messagenumber;
        li->Cause = C11_INFO;

        c20->Messagenumber = li->Internalnumber; /*-- zur spÑteren Identifizierung --*/
        pAppl = CA_APPLDATA(c11->ApplID);
        assert (pAppl != NULL);

        pAppl->Map11_20Data.InfoMask_11 = c11->InfoMask;

        c20->CIPmask    = pAppl->CIPmask[0];
        c20->Command    = C20_LISTEN;
        c20->Subcommand = C20_REQUEST;
        return 1;
    }
    case C11_DATA:

        c20->Command    = C20_INFO;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_SELECT_B2_PROTOCOL: {
        int plci;

        c11->Subcommand    = C11_CONFIRMATION;

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1) {
            c11->Info = 0x2002;  /*----- falscher PLCI -----*/
        }
        else {
            StructAssign(c11->DLPD, &(PLCIdata[plci].DLPD_11));
            PLCIdata[plci].B2protocol_11 = c11->B2protocol;
            if (PLCIdata[plci].BChannelSelectState == 1) {
                PLCIdata[plci].BChannelSelectState = 2;
            }
        }
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);
        return 0;
    }
    case C11_SELECT_B3_PROTOCOL: {
        int plci;

        c11->Subcommand    = C11_CONFIRMATION;

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1) {
            c11->Info = 0x2002;  /*----- falscher PLCI -----*/
        }
        else {
            StructAssign(c11->NCPD, &(PLCIdata[plci].NCPD_11));
            PLCIdata[plci].B3protocol_11 = c11->B3protocol;
            if (PLCIdata[plci].BChannelSelectState == 1) {
                PLCIdata[plci].BChannelSelectState = 2;
            }
        }
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);
        return 0;
    }
    case C11_LISTEN_B3: {
        int plci;

        c11->Subcommand    = C11_CONFIRMATION;

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1) {
            c11->Info = 0x2002;  /*----- falscher PLCI -----*/
        }
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);

        if (plci == -1) {
            return 0;
        }
        PLCIdata[plci].ListenB3 = 1;
        if (PLCIdata[plci].pNCCIstruct != NULL) {
            if (PLCIdata[plci].pNCCIstruct->WaitingForListenB3) {
                /*----- B3_CONNECT_IND schon da -----*/
                c11->Command       = C11_CONNECT_B3;
                c11->Subcommand    = C11_INDICATION;
                c11->Messagenumber = PLCIdata[plci].pNCCIstruct->Messagenumber;
                c11->MAP_NCCI      = CA_MAP_NCCI_11(PLCIdata[plci].pNCCIstruct->NCCI_20);
                c11->NCPI          = CA_MAP_NCPI_11(PLCIdata[plci].pNCCIstruct->NCPI_20, plci);
                PLCIdata[plci].pNCCIstruct->WaitingForListenB3 = 0;

                CA_MAP_Convert_c11_to_m11(c11, mbuf2);
            }
        } else {
            /*----- noch kein ConnectB3Ind erhalten -----*/
            /*----- ist ein SelectProtocol notwendig ? -----*/
            if (PLCIdata[plci].BChannelSelectState == 2) {
                if ((PLCIdata[plci].B2protocol_11 != 1) ||
                    (PLCIdata[plci].B3protocol_11 != 4) ||
                    (PLCIdata[plci].DLPD_11 != NULL)    ||
                    (PLCIdata[plci].NCPD_11 != NULL)    ||
                    (PLCIdata[plci].Is56kBit)) {
                    /*----- dann ein SelectProtocol -----*/
                    PLCIdata[plci].BChannelSelectState = 3;
                    CA_MAP_AssembleBProtocol_20(c20);
                    c20->Command    = C20_SELECT_B_PROTOCOL;
                    c20->Subcommand = C20_REQUEST;
                    return 1;
                }
            }
        }
        return 0;   /*----- alles ok -----*/
    }
    case C11_CONNECT_B3: {
        int plci;

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);

        if (plci != -1) {
            /*----- wenn Protokoll nicht Standard dann erst SELECT_B_PROTOCOL_REQ -----*/
            if ((PLCIdata[plci].B2protocol_11 != 1) ||
                (PLCIdata[plci].B3protocol_11 != 4) ||
                (PLCIdata[plci].DLPD_11 != NULL)    ||
                (PLCIdata[plci].NCPD_11 != NULL)    ||
                (PLCIdata[plci].Is56kBit)) {

                /*----- NCPI selber alloziiert, also 'near' -----*/
                PLCIdata[plci].NCPI_20 = (void __near *) c20->NCPI;
                c20->NCPI = NULL;       /*----- soll nicht gelîscht werden -----*/
                CA_MAP_AssembleBProtocol_20(c20);
                c20->Command    = C20_SELECT_B_PROTOCOL;
                c20->Subcommand = C20_REQUEST;
                return 1;
            }
        }
        c20->Command    = C20_CONNECT_B3;
        c20->Subcommand = C20_REQUEST;
        return 1;
    }
    case C11_DISCONNECT_B3:
        c20->Command    = C20_DISCONNECT_B3;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_GET_B3_PARAMS: {
        int         ncci;

        c11->Subcommand    = C11_CONFIRMATION;

        ncci = CA_MAP_GetNCCI(c20->adr.adrNCCI);
        if (ncci == -1) {
            c11->Info = 0x2002;    /*----- falscher NCCI -----*/
        }
        else {
            c11->MAP_PLCI = (unsigned short)NCCIdata[ncci].pPLCIstruct->PLCI_20;
        }
        CA_MAP_Convert_c11_to_m11(c11, mbuf1);
        return 0;   /*----- keine CAPI 2.0 Nachricht -----*/
    }
    case C11_DATA_B3:
        c20->Command    = C20_DATA_B3;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_RESET_B3:
        c20->Command    = C20_RESET_B3;
        c20->Subcommand = C20_REQUEST;
        return 1;

    case C11_MANUFACTURER:
        return HandleManufacturerRequest_11(c11,
                                            c20,
                                            mbuf1);

    default:
        assert (FALSE);
    }
    return 0;
}

/*--------------------------------------------------------------------------*\
    RÅckgabewerte von CA_MAP_GET_CMSG:

    returnwert 1 wenn eine CAPI 2.0 Nachricht vorliegt
    returnwert 0 wenn KEINE CAPI 2.0 Nachricht vorliegt
\*--------------------------------------------------------------------------*/
static int HandleResponse_11(CAPI11data *c11, _cmsg *c20) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c11->Command) {
    case C11_CONNECT: {
        int plci;
        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci != -1) {
            PLCIdata[plci].BChannelSelectState = 1;
            CA_MAP_AssembleBProtocol_20(c20);
        }
        c20->Command    = C20_CONNECT;
        c20->Subcommand = C20_RESPONSE;
        return 1;
    }
    case C11_CONNECT_ACTIVE:
        c20->Command    = C20_CONNECT_ACTIVE;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_DISCONNECT:
    {   int plci;
        c20->Command    = C20_DISCONNECT;
        c20->Subcommand = C20_RESPONSE;
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI);
        if (plci >= 0)
        {
            FreePLCI(plci);
        }
        return 1;
    }

    case C11_INFO:
        c20->Command    = C20_INFO;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_DATA:
        c20->Command    = C20_INFO;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_CONNECT_B3:
        c20->Command    = C20_CONNECT_B3;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_CONNECT_B3_ACTIVE:
        c20->Command    = C20_CONNECT_B3_ACTIVE;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_DISCONNECT_B3:
        c20->Command    = C20_DISCONNECT_B3;
        c20->Subcommand = C20_RESPONSE;
        assert (CA_MAP_GetNCCI(c20->adr.adrNCCI) != -1);
        FreeNCCI(CA_MAP_GetNCCI(c20->adr.adrNCCI));
        return 1;

    case C11_DATA_B3:
        c20->Command    = C20_DATA_B3;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_RESET_B3:
        c20->Command    = C20_RESET_B3;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_HANDSET:
        c20->FacilitySelector = 0;  /*----- == Handset Support -----*/
        c20->Command    = C20_FACILITY;
        c20->Subcommand = C20_RESPONSE;
        return 1;

    case C11_MANUFACTURER:

    /*----- TODO: Manufacturer Response unterstÅtzen -----*/

        break;
    default:
        assert (FALSE);
    }
    return 0;
}

/*--------------------------------------------------------------------------*\
    RÅckgabewerte von CA_MAP_GET_CMSG:

    returnwert 1 wenn eine CAPI 2.0 Nachricht vorliegt
    returnwert 0 wenn KEINE CAPI 2.0 Nachricht vorliegt
\*--------------------------------------------------------------------------*/
static int HandleMessage_11(unsigned char *msg_11, _cmsg *c20,
                            unsigned char *mbuf1, unsigned char *mbuf2) {
    static CAPI11data   c11;
    int                 Flag;

    assert (msg_11 != NULL);
    assert (c20 != NULL);

    CA_MAP_Convert_m11_to_c11(msg_11, &c11);

    CA_MAP_Translate_c11_to_c20(&c11, c20);

    switch (c11.Subcommand) {
    case C11_REQUEST:
        Flag = HandleRequest_11(&c11, c20, mbuf1, mbuf2);
        break;
    case C11_RESPONSE:
        Flag = HandleResponse_11(&c11, c20);
        break;
    default:
        Flag = 0;
        assert (FALSE);
    }
    memset(&c11, 0, sizeof(CAPI11data));
    return Flag;
}

/*##########################################################################*\
#####################                                   ######################
#####################            CAPI 2.0               ######################
#####################                                   ######################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void HandleConfirmation_20(_cmsg *c20, CAPI11data *c11,
                                  unsigned char *m11) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c20->Command) {

    case C20_CONNECT: {
        int plci;

        c11->Command    = C11_CONNECT;
        c11->Subcommand = C11_CONFIRMATION;

        for (plci=0; plci<CAP_MAX_PLCI; plci++)
            if (c20->Messagenumber == PLCIdata[plci].IdentifyMessagenumber)
                break;

        assert (plci < CAP_MAX_PLCI);
        if (plci >= CAP_MAX_PLCI) return;

        c11->Messagenumber = PLCIdata[plci].RealMessagenumber;

        if (c20->Info > 0x00FF) { /*----- wenn Fehler, dann schon gespeicherte -----*/
            FreePLCI(plci);       /*----- Verbindungsdaten wieder lîschen -----*/
        }
        else {
            PLCIdata[plci].PLCI_20 = c20->adr.adrPLCI;
            PLCIdata[plci].IdentifyMessagenumber = 0;  /* wird nicht mehr gebraucht */
            PLCIdata[plci].RealMessagenumber = 0;      /* ebenso */
        }
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;
    }
    case C20_CONNECT_B3: {
        int ncci, plci;

        if (c20->Info < 0x00FF) {    /*----- kein Fehler aufgetreten -----*/
            ncci = AllocNCCI(c20->adr.adrNCCI);
            assert (ncci != -1);

            plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
            assert (plci != -1);

            NCCIdata[ncci].pPLCIstruct = &PLCIdata[plci];
            PLCIdata[plci].pNCCIstruct = &NCCIdata[ncci];

#           if !defined(NDEBUG)
            NCCIdata[ncci].PLCI_20 = PLCIdata[plci].PLCI_20;
            NCCIdata[ncci].ApplID  = PLCIdata[plci].ApplID;
#           endif

        }
        c11->Command    = C11_CONNECT_B3;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;
    }
    case C20_DATA_B3:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        assert (CA_MAP_GetNCCI(c20->adr.adrNCCI) != -1);
        c11->Command    = C11_DATA_B3;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_DISCONNECT_B3:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        assert (CA_MAP_GetNCCI(c20->adr.adrNCCI) != -1);
        c11->Command    = C11_DISCONNECT_B3;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_DISCONNECT:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        c11->Command    = C11_DISCONNECT;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_INFO:
        c11->Command    = C11_INFO;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_LISTEN: {
        ListenInfoStruct *li;

        li = GetListenInfo(c20->Messagenumber);
        assert (li != NULL);

        switch (li->Cause) {
        case C11_LISTEN:  /*----- cause -----*/
            c11->Messagenumber = li->Originalnumber;
            c11->Command    = C11_LISTEN;
            c11->Subcommand = C11_CONFIRMATION;
            DeleteListenInfo(li);
            CA_MAP_Convert_c11_to_m11(c11, m11);
            return;

        case C11_INFO:    /*----- cause -----*/
            c11->Messagenumber = li->Originalnumber;
            c11->Command    = C11_INFO;
            c11->Subcommand = C11_CONFIRMATION;
            DeleteListenInfo(li);
            CA_MAP_Convert_c11_to_m11(c11, m11);
            return;

        case C11_CONNECT: /*----- cause -----*/
            if (c20->Info > 0x00FF) {   /*----- Fehler aufgetreten !! -----*/
                c11->Messagenumber = li->Originalnumber;
                c11->Command    = C11_CONNECT;
                c11->Subcommand = C11_CONFIRMATION;
                FreePLCI(li->plci);
                DeleteListenInfo(li);
                CA_MAP_Convert_c11_to_m11(c11, m11);
                return;
            }

          /*-- die Interne Nummer dient dazu mehrere connect request's --*/
          /*-- mit gleicher Messagenumber auseinanderzuhalten --*/
            c20->Messagenumber = InternalNumber();
            PLCIdata[li->plci].IdentifyMessagenumber = c20->Messagenumber;
            PLCIdata[li->plci].RealMessagenumber = li->Originalnumber;

            DeleteListenInfo(li);
            c20->Command    = C20_CONNECT;
            c20->Subcommand = C20_REQUEST;
            LocalMsg_c20(c20);
            return;

        default:
            assert (FALSE);
        }
    }
    case C20_MANUFACTURER:
        c11->Command    = C11_MANUFACTURER;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_RESET_B3:
        c11->Command    = C11_RESET_B3;
        c11->Subcommand = C11_CONFIRMATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_SELECT_B_PROTOCOL: {
        int plci;

        /*----- SELECT_B_PROTOCOL_REQ wird nur nach CONNECT_B3_REQ -----*/
        /*----- oder LISTEN_B3_REQ aufgerufen -----*/
        /*----- wenn nicht die Standardprotokolle eingestellt waren -----*/

        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        assert (plci != -1);
        if (PLCIdata[plci].BChannelSelectState == 3) {
            PLCIdata[plci].BChannelSelectState = 1;
            c11->Command    = C11_LISTEN_B3;
            c11->Subcommand = C11_CONFIRMATION;
            c11->Info       = CA_MAP_Info_11(c20->Info, 1);
            CA_MAP_Convert_c11_to_m11(c11, m11);
        } else {
            c20->NCPI               = PLCIdata[plci].NCPI_20;
            PLCIdata[plci].NCPI_20  = NULL;

            if (c20->Info > 0xFF) {
                c11->Command    = C11_CONNECT_B3;
                c11->Subcommand = C11_CONFIRMATION;
                c11->Info       = CA_MAP_Info_11(c20->Info, 1);
                CA_MAP_Convert_c11_to_m11(c11, m11);
                return;
            }
            c20->Command    = C20_CONNECT_B3;
            c20->Subcommand = C20_REQUEST;
            LocalMsg_c20(c20);
        }
        return;
    }

    case C20_ALERT:
        return;

    default:
        assert (FALSE);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void HandleIndication_20(_cmsg *c20, CAPI11data *c11,
                                unsigned char *m11) {

    int                 plci, ncci;
    _cap20_appl         *pAppl;

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c20->Command) {
    case C20_CONNECT:
        pAppl = (_cap20_appl *)CA_APPLDATA(c20->ApplId);
        assert (pAppl != NULL);
        if (!pAppl) return;


        if ( (pAppl->Map11_20Data.ServicedEAZmask_11 & 0x01) ||
             (pAppl->Map11_20Data.ServicedEAZmask_11 & (1 << (c11->RequestedEAZ - '0')))
           ) {

            /*----- EAZ in EAZmask -----*/

#           ifndef NDEBUG
            plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
            assert (plci == -1);
#           endif
            plci = AllocPLCI(c20->adr.adrPLCI);
            assert (plci != -1);

            PLCIdata[plci].ApplID           = c20->ApplId;
            PLCIdata[plci].Service_11       = c11->RequestedService;
            PLCIdata[plci].BChannel_11      = 0x83;
            PLCIdata[plci].ServiceAdd_11    = c11->RequestedServiceAdd;
            PLCIdata[plci].ServicedEAZ_11   = c11->RequestedEAZ;
            PLCIdata[plci].InfoMask_11      = pAppl->Map11_20Data.InfoMask_11;

            /*----- DDI ? -----*/
            if (PLCIdata[plci].InfoMask_11 & 0x40) {
                /*----- DDI : no EAZ signalling to application -----*/
                c11->RequestedEAZ = '\0';
            }
            else {
                /*----- send alert as a local message -----*/
                c20->Command    = C20_ALERT;
                c20->Subcommand = C20_REQUEST;
                c20->AdditionalInfo = CAPI_DEFAULT;
                LocalMsg_c20(c20);
            }

            /*----- 56kBit mappen -----*/
            if (c20->CIPValue == 8) {
                PLCIdata[plci].Is56kBit = TRUE;
            }


            StructAssign(c11->CallerAddress, &(PLCIdata[plci].ConnectedAddress_11));
            c11->Command    = C11_CONNECT;
            c11->Subcommand = C11_INDICATION;
            CA_MAP_Convert_c11_to_m11(c11, m11);
        }
        else {
            /*----- EAZ nicht in EAZmask -----*/
            /*----- kein plci_11 alloziieren! -----*/
            /*----- ignore call -----*/
            /*----- send CONNECT_RESP as a local message -----*/
            c20->Reject = 0x1001;
            c20->Subcommand = C20_RESPONSE;
            LocalMsg_c20(c20);
        }
        return;

    case C20_CONNECT_ACTIVE:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        c11->Command    = C11_CONNECT_ACTIVE;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_CONNECT_B3_ACTIVE:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        assert (CA_MAP_GetNCCI(c20->adr.adrNCCI) != -1);
        c11->Command    = C11_CONNECT_B3_ACTIVE;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_CONNECT_B3:
        ncci = AllocNCCI(c20->adr.adrNCCI);
        assert (ncci != -1);

        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
        assert (plci != -1);

        NCCIdata[ncci].pPLCIstruct = &PLCIdata[plci];
        PLCIdata[plci].pNCCIstruct = &NCCIdata[ncci];

#       if !defined(NDEBUG)
        NCCIdata[ncci].PLCI_20 = PLCIdata[plci].PLCI_20;
        NCCIdata[ncci].ApplID  = PLCIdata[plci].ApplID;
#       endif


        if (! PLCIdata[plci].ListenB3) {
            NCCIdata[ncci].WaitingForListenB3 = 1;
            StructAssign(c20->NCPI, &(NCCIdata[ncci].NCPI_20));
            return;
        }
        c11->Command    = C11_CONNECT_B3;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_CONNECT_B3_T90_ACTIVE:
        /*----- c11->Command    = C11_CONNECT_B3_T90_ACTIVE; -----*/
        /*----- c11->Subcommand = C11_INDICATION; -----*/
        /*----- return CA_MAP_Convert_c11_to_m11(c11, m11); -----*/
        assert (FALSE);
        return;

    case C20_DATA_B3:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        assert (CA_MAP_GetNCCI(c20->adr.adrNCCI) != -1);
        c11->Command    = C11_DATA_B3;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_DISCONNECT_B3:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        ncci = CA_MAP_GetNCCI(c20->adr.adrNCCI);
        assert (ncci != -1);
        if (ncci == -1) return;
        if (! NCCIdata[ncci].WaitingForListenB3) { /*----- Call ist durchgekommen -----*/
            c11->Command    = C11_DISCONNECT_B3;
            c11->Subcommand = C11_INDICATION;
            CA_MAP_Convert_c11_to_m11(c11, m11);
            return;
        }
        /*----- Call wartet -----*/
        FreeNCCI(ncci);

        /*-- TODO: hier kînnte vorher noch CONNECT_RESP gesendet werden  ?!? --*/
        c20->Subcommand = C20_RESPONSE;
        LocalMsg_c20(c20);
        return;

    case C20_DISCONNECT:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1) {
            c20->Subcommand = C20_RESPONSE;
            LocalMsg_c20(c20);
            return;
        }

        c11->Command    = C11_DISCONNECT;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_FACILITY:
        /*----- ignorieren -----*/
        c20->Subcommand = C20_RESPONSE;
        LocalMsg_c20(c20);
        return;

    case C20_INFO:
        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
        if (plci == -1)  {
            c20->Subcommand = C20_RESPONSE;
            LocalMsg_c20(c20);
            return;
        }
        c11->Command    = C11_INFO;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_MANUFACTURER:
        c11->Command    = C11_MANUFACTURER;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    case C20_RESET_B3:
        assert (CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF) != -1);
        c11->Command    = C11_RESET_B3;
        c11->Subcommand = C11_INDICATION;
        CA_MAP_Convert_c11_to_m11(c11, m11);
        return;

    default:
        assert (1 == 0);    /*----- unbekanntes Subcommand -----*/
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void HandleMessage_c20(_cmsg *c20, unsigned char *m11) {
    static CAPI11data       c11;

    assert (c20 != NULL);

    memset (&c11, 0, sizeof(c11));

    CA_MAP_Translate_c20_to_c11(c20, &c11);

    switch (c20->Subcommand) {
    case C20_CONFIRMATION:
        HandleConfirmation_20(c20, &c11, m11);
        break;
    case C20_INDICATION:
        HandleIndication_20(c20, &c11, m11);
        break;
    default:
        assert (1 == 0);    /*----- falsches Subcommand darf nicht vorkommen -----*/
    }
    Clear_c11(&c11);
    return;
}


/*##########################################################################*\
#####################                                   ######################
#####################          CAPI Funktionen          ######################
#####################                                   ######################
\*##########################################################################*/


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_REGISTER (_cap20_appl *pAppl) {
#if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
        CA_PRINTF("MAP_REG:0x%04X\n",pAppl->ApplId);
    }
#endif
    assert (pAppl != NULL);
    pAppl->Map11_20Data.Is11 = -1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_RELEASE (void *pvoid) {
    CA_MAP_LocalMessageStruct   *dummy;
    _cap20_appl                 *pAppl = pvoid;
    int                         index;
    int                         Is11;

    EnterCritical();
    Is11 = pAppl->Map11_20Data.Is11;
    pAppl->Map11_20Data.Is11 = -1;
    LeaveCritical();

    if (Is11 != 1) return;

#   if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_CAPI11)
        CA_PRINTF("MAP_REL11:%d\n", pAppl->ApplId);
#   endif

    while (pAppl->Map11_20Data.LocalMessage != NULL) {
        dummy = pAppl->Map11_20Data.LocalMessage;
        pAppl->Map11_20Data.LocalMessage = dummy->next;
        CA_FREE(dummy);
    }

#   if !defined(NDEBUG)
    for (index=0; index<CAP_MAX_NCCI; index++) {
        if (NCCIdata[index].NCCI_20 == -1) continue;
        if (NCCIdata[index].ApplID == pAppl->ApplId) {
#           if (!defined(NDEBUG))
            CA_PRINTF ("\nCA_MAP: Release(%d): ncci %d=%x in use !? ", pAppl->ApplId, index, NCCIdata[index].NCCI_20);
#           endif
            assert (NCCIdata[index].PLCI_20 == NCCIdata[index].pPLCIstruct->PLCI_20);
            assert (NCCIdata[index].ApplID == NCCIdata[index].pPLCIstruct->ApplID);
        }
    }
#   endif

    for (index=0; index<CAP_MAX_PLCI; index++) {
        if (PLCIdata[index].PLCI_20 == -1) continue;
        if (PLCIdata[index].ApplID == pAppl->ApplId) {
            if (PLCIdata[index].pNCCIstruct != NULL) {
#               if (!defined(NDEBUG))
                CA_PRINTF ("\nCA_MAP: Release(%d): ncci in use, plci %d=%x:%x !? ", pAppl->ApplId, index, NCCIdata[index].NCCI_20, PLCIdata[index].PLCI_20);
#               endif
                FreeNCCI_by_pointer(PLCIdata[index].pNCCIstruct);
                assert (PLCIdata[index].pNCCIstruct == NULL);
            }
            FreePLCI(index);
        }
    }

#   if !defined(NDEBUG)
    /*----- ApplID darf nicht mehr in den NCCI's vorkommen -----*/
    for (index=0; index<CAP_MAX_NCCI; index++) {
        if (NCCIdata[index].NCCI_20 == -1) continue;
        assert (NCCIdata[index].ApplID != pAppl->ApplId);
    }

#   endif

}

/*--------------------------------------------------------------------------*\
    returnwert 0 wenn KEINE CAPI 2.0 Nachricht vorliegt
    returnwert 1 wenn eine CAPI 2.0 Nachricht vorliegt
    returnwert 2 wenn keine CAPI 2.0 Nachricht vorliegt, aber ein weiterer
                      Schedulerlauf erforderlich ist
\*--------------------------------------------------------------------------*/
int CA_MAP_GET_CMSG (_cmsg **c20)
    {
    static _cmsg                        CMSG;
    static int                          FreeCMSG  = 0;
    static CA_MAP_LocalMessageStruct    *LastLocalMessage = NULL;
    __ApplsFirstNext                    ActAppl[1];
    _cap20_appl                         *pAppl;
    int                                 ret, x;

    if (FreeCMSG) {
        Clear_c20(&CMSG);
        FreeCMSG = 0;
    }

    /*----- CAPI_MESSAGE_2_CMSG() initialisiert CMSG komplett neu -----*/
    /*----- deswegen memset() nur fÅr CAPI1.1 (s.u.) notwendig -----*/

    if (LastLocalMessage) {
        CA_FREE(LastLocalMessage);
        LastLocalMessage = NULL;
    }

    if (LocalMessages) {
        /*----- erst lokale Nachrichten abfragen -----*/
        CA_APPLDATA_FIRST(ActAppl);
        do {
            pAppl = (_cap20_appl *)ActAppl->Buffer;
            if (!pAppl->inuse) continue;
            if (pAppl->Map11_20Data.LocalMessage==NULL) continue;
            CAPI_MESSAGE_2_CMSG(&CMSG, &(pAppl->Map11_20Data.LocalMessage->msg));
#           if (!defined(NDEBUG))
            if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
                CA_PRINTF ("Down(read local): %s%s\n", CAPIMSGTYPE(CMSG.Command), CAPIMSGREQTYPE(CMSG.Subcommand) );
            }
            if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
                MakeHex(Hexbuffer, &(pAppl->Map11_20Data.LocalMessage->msg), pAppl->Map11_20Data.LocalMessage->msg);
                CA_PRINTF ("GETLocal20:%s", Hexbuffer);
            }
#           endif
            LastLocalMessage = pAppl->Map11_20Data.LocalMessage;
            pAppl->Map11_20Data.LocalMessage = LastLocalMessage->next;
            *c20 = &CMSG;
            return 1;
        } while (CA_APPLDATA_NEXT(ActAppl) != NULL);
        LocalMessages = FALSE;
    }

    /*----- Message da ? -----*/
#if defined(AMA_OS)
    if (CA_GET_MESSAGE_EX(MBuf[0], 4096) == 0)
#else
    if (CA_GET_MESSAGE(MBuf[0]) == 0)
#endif
    {
        return 0;
    }

    pAppl = (_cap20_appl *)CA_APPLDATA(CIA_APPL_ID(MBuf[0]));
    assert (pAppl != NULL);

    /*----- Spezialfall: RELEASE bearbeiten -----*/
    if (CIA_COMMAND(MBuf[0]) == 0xFE) {
        __CAPI_RELEASE (pAppl);
        /*----- jetzt Jochen Bescheid sagen ... -----*/
        CA_FREE_NCCI (CIA_APPL_ID(MBuf[0]), (unsigned long)NO_NCCI);
        return 2;
    }

    /*----- kennen wir schon den Typ der Applikation ? -----*/
    if (pAppl->Map11_20Data.Is11 == -1) {
        pAppl->Map11_20Data.Is11 = ((MBuf[0][5] & 0x80)) ? 0 : 1;
    }

    if ((MBuf[0][5] & 0x80) != 0) {
        /*----- CAPI 2.0 Message -----*/
        CAPI_MESSAGE_2_CMSG(&CMSG, MBuf[0]);

#       if (!defined(NDEBUG))
        if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
            CA_PRINTF ("Down: %s%s\n", CAPIMSGTYPE(CMSG.Command), CAPIMSGREQTYPE(CMSG.Subcommand) );
        }
        if (MAP_OUTPUT & MAP_OUTPUT_BUFFER)  {
            MakeHex(Hexbuffer, MBuf[0], *(MBuf[0]));
            CA_PRINTF ("GET20:%s", Hexbuffer);
        }
#       endif

        *c20 = &CMSG;
        return 1;
    }

    /*----- CAPI 1.1 Message -----*/
#   if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_CAPI11) {
        CA_PRINTF ("Down(11): %s%s\n", CAPI11MSGTYPE(MBuf[0][4]), CAPI11MSGREQTYPE(MBuf[0][5]) );
    }
    if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
        MakeHex(Hexbuffer, MBuf[0], *(MBuf[0]));
        CA_PRINTF ("GET11:%s", Hexbuffer);
    }
#   endif

    FreeCMSG = 1;

    memset(&CMSG, 0, sizeof(CMSG));
    *c20 = &CMSG;

    MBuf[1][4] = 0;
    MBuf[2][4] = 0;
    ret = HandleMessage_11(MBuf[0], &CMSG, MBuf[1], MBuf[2]);

    if (ret) {
#       if (!defined(NDEBUG))
        if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
            CA_PRINTF ("Down: %s%s\n", CAPIMSGTYPE(CMSG.Command), CAPIMSGREQTYPE(CMSG.Subcommand) );
        }
        if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
            CAPI_CMSG_2_MESSAGE(&CMSG, MBuf[0]);
            MakeHex(Hexbuffer, MBuf[0], *(MBuf[0]));
            CA_PRINTF ("-->20:%s", Hexbuffer);
        }
#       endif
        return ret;
    }

    /*----- sind CAPI 1.1 Nachrichten zum Senden da ? -----*/
    for (x=1; x<3; x++) {
        if (MBuf[x][4] != 0) {
#           if (!defined(NDEBUG))
            if (MAP_OUTPUT & MAP_OUTPUT_CAPI11) {
                CA_PRINTF ("Up(11): %s%s\n", CAPI11MSGTYPE(MBuf[x][4]), CAPI11MSGREQTYPE(MBuf[x][5]) );
            }
            if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
                MakeHex(Hexbuffer, MBuf[x], *(MBuf[x]));
                CA_PRINTF("PUT11:%s", Hexbuffer);
            }
#           endif
            CA_PUT_MESSAGE(MBuf[x]);
        }
    }
    return ret;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_PUT_CMSG (void *_c20) {
    _cmsg               *c20;
    _cap20_appl         *pAppl;

    c20 = (_cmsg *)_c20;

#   if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_CAPI20) {
        CA_PRINTF ("Up: %s%s\n", CAPIMSGTYPE(c20->Command), CAPIMSGREQTYPE(c20->Subcommand) );
    }
#   endif
#   if MDebug_HistoryAfterLoading || MDebug_CapiToApplication
    MMd_CapiToApplication();
#   endif /* MDebug_HistoryAfterLoading || MDebug_CapiToApplication */

    pAppl = (_cap20_appl *)CA_APPLDATA(c20->ApplId);
    if (pAppl == NULL) {
        /*----- Release vorher empfangen -----*/
        return;
    }
    switch (pAppl->Map11_20Data.Is11) {
    case 1:
#       if (!defined(NDEBUG))
        if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
            CAPI_CMSG_2_MESSAGE(c20, MBuf[2]);
            MakeHex(Hexbuffer, MBuf[2], *(MBuf[2]));
            CA_PRINTF ("20-->:%s", Hexbuffer);
        }
#       endif
        MBuf[2][4] = 0;
        HandleMessage_c20(c20, MBuf[2]);
        if (MBuf[2][4] == 0) {
            return;
        }
#       if (!defined(NDEBUG))
        if (MAP_OUTPUT & MAP_OUTPUT_CAPI11) {
            CA_PRINTF ("Up(11): %s%s\n", CAPI11MSGTYPE(MBuf[2][4]), CAPI11MSGREQTYPE(MBuf[2][5]) );
        }
#       endif
        break;

    case 0:
        CAPI_CMSG_2_MESSAGE(c20, MBuf[2]);
        break;

    default:
        assert (FALSE);
        return;
    }

#   if (!defined(NDEBUG))
    if (MAP_OUTPUT & MAP_OUTPUT_BUFFER) {
        MakeHex(Hexbuffer, MBuf[2], *(MBuf[2]));
        CA_PRINTF("PUT%s:%s", (pAppl->Map11_20Data.Is11 == 1)?
                                "11":"20", Hexbuffer);
    }
#   endif

    CA_PUT_MESSAGE(MBuf[2]);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CA_MAP_NEW_NCCI (_cword ApplId, _cdword ncci, USHORT WindowSize,
                     USHORT BlkSize, void *PreparedNCCI) {
    int r;
    _cap20_appl         *pAppl;

#if !defined(_transputer)
    NOT_USED(PreparedNCCI);
#endif
    r = 0;
    pAppl = (_cap20_appl *)CA_APPLDATA(ApplId);
    assert (pAppl != NULL);
    if (pAppl) {
        switch (pAppl->Map11_20Data.Is11) {
        case 1:
            ncci = (_cdword) CA_MAP_NCCI_11(ncci);
            /*----- kein break; -----*/
        case 0:
            r = CA_NEW_NCCI (ApplId, ncci, WindowSize, BlkSize
#if defined(_transputer)
                , PreparedNCCI
#endif
                );
            break;
        default:
            assert (FALSE);
            break;
        }
    }
    return r;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_FREE_NCCI (_cword ApplId, _cdword ncci) {
    _cap20_appl         *pAppl;

    pAppl = (_cap20_appl *)CA_APPLDATA(ApplId);
    assert (pAppl != NULL);
    if (pAppl) {
        switch (pAppl->Map11_20Data.Is11) {
        case 1:
            ncci = (_cdword) CA_MAP_NCCI_11(ncci);
            assert (ncci != -1);
            if (ncci == -1) {
                CA_PRINTF ("\nCA_MAP_FREE_NCCI: ncci unknown !?");
                break;
            }
            /*----- kein break; -----*/
        case 0:
            CA_FREE_NCCI (ApplId, ncci);
            break;
        default:
            assert (FALSE);
            break;
        }
    }
}

/*--------------------------------------------------------------------------*\
 * !!! IRQ !!!
\*--------------------------------------------------------------------------*/
unsigned char __far *CA_MAP_NEW_DATA_B3_IND (_cword ApplId, _cdword _ncci, USHORT Index) {
    _cap20_appl         *pAppl;

    pAppl = (_cap20_appl *)CA_APPLDATA(ApplId);
    if (pAppl) {
        switch (pAppl->Map11_20Data.Is11) {
        case 1:
            _ncci = CA_MAP_NCCI_11(_ncci);
            /*----- kein break; -----*/
        case 0:
            assert (ApplId == pAppl->ApplId);
            return CA_NEW_DATA_B3_IND (ApplId, _ncci, Index);
        default:
            assert(0);
        }
    }
#   ifndef NDEBUG
    CA_PRINTF ("\nRxIRQ: Daten fÅr ApplID %d ???", ApplId);
#   endif
    return NULL;
}

/*##########################################################################*\
#####################                                   ######################
#####################                                   ######################
#####################                                   ######################
\*##########################################################################*/
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void InitAdapter_ResetAllRessourcen(void)
{
    int                      Index;

    for (Index = 0; Index < CAP_MAX_NCCI; Index++)
    {
        if (NCCIdata[Index].NCCI_20 != (unsigned long)-1)
        {
            FreeNCCI(Index);
        }
    }
    for (Index = 0; Index < CAP_MAX_PLCI; Index++)
    {
        FreePLCI(Index);
    }
    for (Index = 0; Index < 3; Index++)
    {
        if (MBuf[Index] != NULL)
        {
            CA_FREE(MBuf[Index]);
            MBuf[Index] = NULL;
        }
    }
    if (NCCIdata != NULL)
    {
        CA_FREE(NCCIdata);
        NCCIdata = NULL;
    }
    if (PLCIdata != NULL)
    {
        CA_FREE(PLCIdata);
        PLCIdata = NULL;
    }
    memset(&ListenInfoBase, 0, sizeof(ListenInfoBase));
    LocalMessages = FALSE;
}
#endif /* defined(C_PASSIV) */
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void InitAdapter(void) {
    int x;

    PLCIdata = CA_MALLOC (CAP_MAX_PLCI * sizeof(PLCIstruct) );
    assert (PLCIdata != NULL);
    NCCIdata = CA_MALLOC (CAP_MAX_NCCI * sizeof(NCCIstruct) );
    assert (NCCIdata != NULL);

    memset(PLCIdata, 0, sizeof(PLCIdata));

    for (x=0; x<CAP_MAX_PLCI; x++) {
        PLCIdata[x].PLCI_20 = (unsigned long)-1;
    }
    memset(NCCIdata, 0, sizeof(NCCIdata));
    for (x=0; x<CAP_MAX_NCCI; x++) {
        NCCIdata[x].NCCI_20 = (unsigned long)-1;
    }
    memset(MSNTable, 0, sizeof(MSNTable));
    memset(MSNTableStatus, 0, sizeof(MSNTableStatus));
    for (x = 1; x < 10; x++) {
        MSNTable[x][0] = 1;
        MSNTable[x][1] = (char)(x+'0');
    }
    for (x=0; x<3; x++) {
        MBuf[x] = (unsigned char *)CA_MALLOC (2048);
        assert (MBuf[x] != NULL);
        memset(MBuf[x], 0, 2048);
    }

#   if (!defined(NDEBUG))
#   if ! defined(ATM)
#   if D_MAXCHANNEL > 1
#   error "CAPI 1.1 nicht bei D_MAXCHANNEL > 1"
#   endif
    MAP_OUTPUT = (unsigned)*GET_PATCH_VALUE(0, PATCH_MAP_OUTPUT_INDEX);
#   endif /* ! definded(ATM) */
#   endif
}


#else   /* !defined (CAPI20_ONLY) */
/*---------------------------------------------------------------------------*\
 * Stub FunktionalitÑt, kein CAPI 1.1 Mapping erwÅnscht
\*---------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "capi20.h"
#include "cap20d.h"
#include "utils/lower.h"
#include "map_libf.h"           /*----- Msg-Zugriff wg. RELEASE-Msg -----*/
#include "ca_map.h"

static unsigned char     MBuf[2048];
static unsigned char     MBuf2[2048];
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void InitAdapter_ResetAllRessourcen(void)
{
    memset(MBuf, 0, sizeof(MBuf));
    memset(MBuf2, 0, sizeof(MBuf2));
}
#endif /* defined(C_PASSIV) && (defined(FRITZX) || defined(__linux__)) */
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_REGISTER (_cap20_appl *pAppl) {
    NOT_USED(pAppl);
    memset(MBuf, 0, sizeof(MBuf));  
    memset(MBuf2, 0, sizeof(MBuf2));
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_RELEASE (void *pvoid) {
    NOT_USED(pvoid);
}

/*--------------------------------------------------------------------------*\
    returnwert 0 wenn KEINE CAPI 2.0 Nachricht vorliegt
    returnwert 1 wenn eine CAPI 2.0 Nachricht vorliegt
    returnwert 2 wenn keine CAPI 2.0 Nachricht vorliegt, aber ein weiterer
                      Schedulerlauf erforderlich ist
\*--------------------------------------------------------------------------*/
int CA_MAP_GET_CMSG (_cmsg **c20) {
    static _cmsg CMSG;

#if defined(AMA_OS)
    if (CA_GET_MESSAGE_EX(MBuf, 4096) == 0) return 0;
#else
    if (CA_GET_MESSAGE(MBuf) == 0) return 0;
#endif

    /*----- Spezialfall: RELEASE bearbeiten -----*/
    if (CIA_COMMAND(MBuf) == 0xFE) {
        _cap20_appl *pAppl;

        pAppl = (_cap20_appl *)CA_APPLDATA(CIA_APPL_ID(MBuf));
        assert (pAppl != NULL);

        __CAPI_RELEASE (pAppl);
        /*----- jetzt Jochen Bescheid sagen ... -----*/
        CA_FREE_NCCI (CIA_APPL_ID(MBuf), (unsigned long)-1);
        return 2;
    }
    *c20 = &CMSG;
    CAPI_MESSAGE_2_CMSG(*c20, MBuf);
    return 1;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_PUT_CMSG (void __far *c20) {
    CAPI_CMSG_2_MESSAGE((_cmsg __far *)c20, MBuf2);
    CA_PUT_MESSAGE(MBuf2);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
int CA_MAP_NEW_NCCI (_cword ApplId, _cdword ncci, USHORT WindowSize, USHORT BlkSize, void *PreparedNCCI) {
#if !defined(_transputer)
    NOT_USED(PreparedNCCI);
#endif
    return CA_NEW_NCCI (ApplId, ncci, WindowSize, BlkSize
        #if defined(_transputer)
        , PreparedNCCI
        #endif
        );
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_FREE_NCCI (_cword ApplId, _cdword ncci) {
    CA_FREE_NCCI (ApplId, ncci);
}

/*--------------------------------------------------------------------------*\
 * !!! IRQ !!!
\*--------------------------------------------------------------------------*/
unsigned char __far *CA_MAP_NEW_DATA_B3_IND (_cword ApplId, _cdword _ncci, USHORT Index) {
    return CA_NEW_DATA_B3_IND (ApplId, _ncci, Index);
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */

#endif


#ifdef __cplusplus
}
#endif
