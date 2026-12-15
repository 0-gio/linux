/*---------------------------------------------------------------------------*\

 * $Id: d3_send.c 1.12 2000/07/10 14:23:00Z HJOrtmann Exp $

 * $Log: d3_send.c $
 * Revision 1.12  2000/07/10 14:23:00Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.11  2000/02/02 14:47:41Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.10  1999/08/18 14:59:49Z  HJOrtmann
 * - HJO: D3_LastFrame entfernt
 * Revision 1.9  1999/06/07 16:34:06  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.8  1999/03/02 13:02:15  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.7  1998/10/06 13:53:59  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.6  1997/12/04 11:36:58  HJOrtmann
 * - HJO: CallingEAZ bei ung¸ltiger CallingPartyNumber auf '0' setzen
 * Revision 1.5  1997/01/31 10:19:15  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.4  1996/12/16 14:44:14  HJORTMANN
 * - HJO: CONNECT ohne EAZ
 * Revision 1.3  1996/10/30 18:45:18  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.2  1996/10/04 12:22:21  HJORTMANN
 * - HJO: 32 bit Queues
 * Revision 1.1  1996/08/19 17:41:27  HJORTMANN
 * Initial revision
 * Revision 1.5  1996/07/09 18:09:10  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 *
 * Revision 1.4  1996/04/30 09:17:51  HJORTMANN
 * - HJO: :-(((
 * Revision 1.3  1996/04/29 18:48:55  HJORTMANN
 * - HJO: SI(optional) bei CONNECT nicht mehr senden, da nicht vorhanden
 *        BuildOrgAddr/BuildDestAddr eingefÅhrt, um Speicherkonsistenz zu
 *        erhîhen :-)
 * Revision 1.2  1996/04/19 12:15:35  HJORTMANN
 * -HJO: Trace fÅr D3
 * Revision 1.1  1996/03/08 16:22:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include <stddef.h>
#include "queues.h"
#include "ddata.h"
#include "d3_hndlr.h"
#include "d3_scan.h"
#include "d3_data.h"
#include "d3_cause.h"
#include "_d3_scan.h"
#include "d3_send.h"
#include "map.h"

#if !defined (NDEBUG)
#include "utils/lower.h"
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE MESSAGE[256] = { _D3_PROTOCOLL_N1, 0x01 };

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *InitMessage (int CallReference, BYTE MessageTyp)  {
    MESSAGE[2] = (BYTE) (CallReference ^ D3_DIRECTION);
    MESSAGE[3] = MessageTyp;
    return &MESSAGE[4];
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void SendMessage (BYTE *MsgEnde) {
    DDATA hSlot = DDATA_TxAlloc (MESSAGE, (ptrdiff_t) (MsgEnde - MESSAGE));
    if (hSlot) {
        D2_Enqueue32(DL_DATA_REQ, hSlot, 0, ChC_IsDChan0);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendCAU (BYTE *s, BYTE Cause) {

    Cause = (BYTE)CA_MAP_CauseTo1TR6 (Cause);
    *s++ = _W_CAU;
    if (Cause) { *s++ = 1; *s++ = (BYTE) (0x80 | Cause);}
    else { *s++ = 0; }
    return s;
}

#if defined(T1)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendFSE(BYTE *s, int Fac, int Si) {
    *s++    = (BYTE) (_WSHIFT | _WSHIFT_SINGLE | 6);
    *s++    = _W_FSE;
    *s++    = 2;
    *s++    = (BYTE) Fac;
    *s++    = (BYTE) Si;
    return s;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendCHI (BYTE *s, int BCh, D3USAGE usage, BOOL Force) {

#if defined(T1)
    assert (usage == cu_UseBChannel);
    *s++ = _W_CHI;
    *s++ = 3;
    *s++ = (BYTE) (Force ? 0xA9 : 0xA1);
    *s++ = 0xC3;
    *s++ = (BYTE) (BCh+1);
#else
    *s++        = _W_CHI;
    *s++        = 1;
    switch (usage) {
    case cu_UseNoChannel:
            *s++ = 0;
            break;
    case cu_UseDChannel:
            *s++ = 0x84;
    default:
            *s++ = (BYTE) (Force ? (0x88 | (BCh+1)) : 0x83);
            break;
    }
#endif
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendAddr (BYTE *s, BYTE AddrType, BYTE kind, BYTE *digits) {
    BYTE len = (BYTE) strlen ((char *)digits);

    if (len == 0) return s;

    *s++        = AddrType;
    *s++        = (BYTE) (len + 1);
    *s++        = kind;
    memcpy (s, digits, (size_t)len);
    return s + len;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendSIN (BYTE *s, BYTE *BC, BYTE *LLC, BYTE *HLC) {

    BYTE    SI, SIAdd;

    Map2SI (BC, LLC, HLC, &SI, &SIAdd);

    *s++        = (BYTE) (_WSHIFT | _WSHIFT_SINGLE | 6);
    *s++        = _W_SIN;
    *s++        = 2;
    *s++        = SI;
    *s++        = SIAdd;
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void BuildOrgAddr(BYTE *dest, BYTE *CallingPartyNumber) {
    if (CallingPartyNumber[0]  <= 2) {
        dest[0] = '0';
    } else {
        dest[0] = CallingPartyNumber[CallingPartyNumber[0]];
    }
    dest[1] = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void BuildDestAddr(BYTE *dest, int destlen, BYTE *CalledPartyNumber) {
    memset (dest, 0, destlen);
    if (CalledPartyNumber[0])
        memcpy (dest, &CalledPartyNumber[2], CalledPartyNumber[0]-1);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_Send_Conn (void) {
    BYTE    *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_CONN);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_RelAck (unsigned cause)  {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_REL_ACK);
    SendMessage (Msg);
    NOT_USED(cause);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_Disc (unsigned Cause) {
    BYTE *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_DISC);
    Msg = AppendCAU (Msg, (BYTE)Cause);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_Rel (unsigned Cause) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_REL);
    Msg = AppendCAU (Msg, (BYTE)Cause);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_Alert () {
    BYTE *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_ALERT);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_ConnAck () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage (D3_CallReference, _D3_MSG_CONN_ACK);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_Setup () {
    BYTE    *Msg;
    BYTE    OAddr[2];
    BYTE    DAddr[MAX_ADDRESS_LEN];

    if (D3Data.plci == NO_PLCI) return;
    BuildOrgAddr(OAddr, D3_CAPIParam.CallingPartyNumber);
    BuildDestAddr(DAddr, sizeof (DAddr), D3_CAPIParam.CalledPartyNumber);

    Msg = InitMessage (D3_CallReference, _D3_MSG_SETUP);
#   if defined(T1)
    Msg = AppendCHI(Msg, D3_BReserveChannel(), D3_CAPIParam.ChannelUsage, FALSE);
#   else
    Msg = AppendCHI (Msg, UNDEF_BCHAN, D3_CAPIParam.ChannelUsage, FALSE);
#endif
    Msg = AppendSIN (Msg, D3_CAPIParam.BC, D3_CAPIParam.LLC, D3_CAPIParam.HLC);
    Msg = AppendAddr (Msg, _W_OAD, 0x80, OAddr);
    Msg = AppendAddr (Msg, _W_DAD, 0x81, DAddr);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_Info () {
    BYTE    *Msg;
    BYTE    DAddr[MAX_ADDRESS_LEN];

    if (D3Data.plci == NO_PLCI) return;
    BuildDestAddr(DAddr, sizeof (DAddr), D3_CAPIParam.CalledPartyNumber);

    Msg = InitMessage (D3_CallReference, _D3_MSG_INFO);
    Msg = AppendAddr (Msg, _W_DAD, 0x81, DAddr);
    SendMessage (Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_SetupAck () {
    BYTE                *Msg;
    if (D3Data.plci == NO_PLCI) return;
    Msg = InitMessage(D3_CallReference, _D3_MSG_SETUP_ACK);
    Msg = AppendCHI (Msg, D3_BCh, cu_UseBChannel, TRUE);
    SendMessage(Msg);
}


#if defined(T1)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void D3_Send_FacRej(int FacCode, int Service) {
    BYTE            *Msg;

    if (D3Data.plci == NO_PLCI) return;

    Msg = InitMessage (D3_CallReference, _D3_MSG_FAC_REJ);
    Msg = AppendFSE (Msg, FacCode, Service);
    SendMessage (Msg);
}
#endif
