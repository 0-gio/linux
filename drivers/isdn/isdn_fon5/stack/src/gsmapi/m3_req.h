/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_req.h 1.1 2004/01/26 12:02:02Z mpommerenke Exp $

    $Id: m3_req.h 1.1 2004/01/26 12:02:02Z mpommerenke Exp $

    $Log: m3_req.h $
    Revision 1.1  2004/01/26 12:02:02Z  mpommerenke
    Initial revision
    Revision 1.3  2001/08/10 13:19:16Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.2  2001/07/26 12:35:24Z  broesicke
    Update Sim Data implementiert
    Revision 1.1  2001/06/07 08:28:34Z  broesicke
    Initial revision
    Revision 1.17  2001/04/04 08:16:55Z  broesicke
    Pin-Verification
    Revision 1.16  2001/02/16 15:40:12Z  broesicke
    Integration Registrierung PLMN
    Revision 1.14  2001/02/09 09:40:42Z  broesicke
    SIM-Implementierung/Test
    Revision 1.13  2001/02/02 15:36:29Z  broesicke
    Integration Sim-Karte
    Revision 1.12  2001/01/29 10:02:04Z  broesicke
    Neustrukturierung
    Revision 1.11  2001/01/26 15:31:43Z  broesicke
    Filestruktur geändert
    Revision 1.10  2001/01/25 13:00:11Z  broesicke
    SIM-Karten-Verwaltung implementiert
    Revision 1.9  2001/01/24 14:48:07Z  RSchieck
    Setup_Ind -> Connect_Active_Ind
    Revision 1.8  2001/01/22 15:40:28Z  broesicke
    Implementierung SETUP_IND
    Revision 1.7  2001/01/19 15:20:17Z  broesicke
    BRoe: MT Call implementiert
    Revision 1.6  2001/01/18 16:45:24Z  broesicke
    Revision 1.5  2001/01/17 17:38:25Z  mbahr
    mbahr: Funktionen für NL-Req
    Revision 1.4  2001/01/16 13:42:54Z  broesicke
    broe: Syntax
    Revision 1.3  2001/01/15 16:11:10Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.2  2001/01/12 15:43:20Z  broesicke
    Implementierung Indications
    Revision 1.1  2001/01/08 11:27:46Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef  _M3_REQ_H_
#define  _M3_REQ_H_

#ifndef NDEBUG
#define DEBUG_M3_REQ
#endif /* NDEBUG */

typedef enum {                      /* Unterscheidung Call, siehe MN_DISC_IND */
    M3_STATE_MO_CALL_PENDING,
    M3_STATE_MT_CALL_PENDING        
} T_M3_STATE;

/*-------------------------------------------------------------------------------------*\
 * hier werden alle Messdaten zur weiteren Auswertung/Verarbeitung (MO und MT) zwischen-
 * gespeichert
\*-------------------------------------------------------------------------------------*/
struct _M3_MessData {
    int TiPd;                               /* == 0 -> Struktur z.Z. nicht belegt */
    T_MI_APPL       ApplicationMode;
    unsigned char   CalledPartyNumber[23];
    T_MI_SUBADDR    CalledPartySubAddr;
    T_MI_TEL_NUMBER CallingPartyBCDNumber;
    T_MI_SUBADDR    CallingPartySubAddr;

//    CallingPartyBCDNumber

    _cbyte ConnectedNumber[T_MI_TEL_NUMBER_IDX];
    _cbyte ConnectedSubAddr[T_MI_SUBADDR_IDX];
    T_MI_MN_BC GsmBC;
    T_MI_MN_LLC GsmLLC;
    T_MI_MN_HLC GsmHLC;
    T_MI_GSM_SIGNAL GsmSignal;
    int GsmCause;
    int CONNECT_CNF_Info;
    int DISCONNECT_IND_Reason;
    T_MI_SS_SERV_CODE ServCode;
    T_MI_CALL_TYPE CallType;
    PLCI plci;                      /* auch Flag: Struktur belegt, sonst == NO_PLCI */
    T_M3_STATE      M3_State;
    D3_INFO  *pD3Info;               /* dient zur Übergabe der in SETUP_IND allozierten 
                                        Struktur an andere Funktionen während eines MT-Call
                                    */
};

#if defined(M3)
extern D3_INFO *AllocD3Info(void); 
#endif

extern struct _M3_MessData M3_MessData;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

extern int Map_Gsm_ToD3Info(D3_INFO *pD3Info, struct _M3_MessData *M3_MessData);
extern BOOL M3_IsM3Transaction(PLCI plci);
extern void M3_TransactionFree(void);
void M3_Handle_NL_Req(unsigned int NL_Req, void *pD3_Param, PLCI plci);
void M3_Init(void);
unsigned int M3_GetM3CR(unsigned int TiPd);
BOOL M3_SendToM3(unsigned short avmid_mess_name, void *mi_struct, unsigned StructLen);
//BOOL M3_SendToM3(unsigned short avmid_mess_name, unsigned char *mi_struct, unsigned StructLen);

#endif  /* _M3_REQ_H_ */
