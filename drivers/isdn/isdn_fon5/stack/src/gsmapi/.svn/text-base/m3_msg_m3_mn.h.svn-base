/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_msg_m3_mn.h 1.1 2004/01/26 12:01:56Z mpommerenke Exp $

    $Id: m3_msg_m3_mn.h 1.1 2004/01/26 12:01:56Z mpommerenke Exp $

    $Log: m3_msg_m3_mn.h $
    Revision 1.1  2004/01/26 12:01:56Z  mpommerenke
    Initial revision
    Revision 1.3  2001/08/14 12:57:36Z  broesicke
    Zwischenstand
    Revision 1.2  2001/08/10 13:19:13Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.1  2001/06/07 08:28:26Z  broesicke
    Initial revision
    Revision 1.7  2001/04/12 13:14:40Z  broesicke
    Plmn-Liste implementiert
    Revision 1.6  2001/03/28 08:05:13Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.5  2001/02/16 15:40:09Z  broesicke
    Integration Registrierung PLMN
    Revision 1.4  2001/02/09 09:40:45Z  broesicke
    SIM-Implementierung/Test
    Revision 1.3  2001/02/02 15:36:32Z  broesicke
    Integration Sim-Karte
    Revision 1.2  2001/01/29 10:02:08Z  broesicke
    Neustrukturierung
    Revision 1.1  2001/01/26 15:32:47Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_MSG_M3_MN_H_
#define _M3_MSG_M3_MN_H_

#ifndef NDEBUG
#define DEBUG_M3_MSG_M3_MN
#endif /* NDEBUG */

/*-------------------------------------------------------------------------------------*\
 * signals from MNC (void)
\*-------------------------------------------------------------------------------------*/
extern BOOL M3_MN_SETUP_REQ(D3_SETUP_INFO *pM3_CAPIParam, PLCI plci);
extern BOOL M3_MN_DISC_REQ(void);
extern BOOL M3_MN_CALL_ACC(void);
extern BOOL M3_MN_REG_REQ(T_MI_MN_REG_REQ *mi_mn_reg_req);
    
extern BOOL M3_MN_ACTIVITY_REQ(void);
extern BOOL M3_MN_ALERT_REQ(void);
extern BOOL M3_MN_SERVICE_ACC(void);
extern BOOL M3_MN_SERVICE_REJ(void);
extern BOOL M3_MN_MODIFY_REQ(void);
extern BOOL M3_MN_MODIFY_ACC(void);
extern BOOL M3_MN_MODIFY_REJ_REQ(void);
extern BOOL M3_MN_CHARGE_REQ(void);
extern BOOL M3_MN_CHARGE_UNITS_REQ(void);
extern BOOL M3_MN_SET_CHARGE_UNITS(void);
extern BOOL M3_MN_SET_AUTO_CHARGE(void);
extern BOOL M3_MN_REDIAL_REJ(void);
extern BOOL M3_MN_START_DTMF_REQ(void);
extern BOOL M3_MN_STOP_DTMF_REQ(void);
extern BOOL M3_MN_CRSS_REQ(void);
extern BOOL M3_MN_CLEAR_BLACKLIST_REQ(void);
extern BOOL M3_MN_REJECT_CALLS_IND(void);
extern BOOL M3_MN_ECT_CNF(void);
extern BOOL M3_MN_MPTY_CNF(void);
extern BOOL M3_MN_CRSS_REJ(void);
extern BOOL M3_MN_CRSS_CNF(void);
extern BOOL M3_MN_HOLD_CNF(void);
extern BOOL M3_MN_HOLD_REJ(void);
extern BOOL M3_MN_CHARGE_UNITS_IND(void);
extern BOOL M3_MN_CHARGE_IND(void);
extern BOOL M3_MN_AOC_IND(void);
extern BOOL M3_MN_AUTO_CALL_RESTRICT_IND(void);
extern BOOL M3_MN_CLEAR_BLACKLIST_CNF(void);

/*-------------------------------------------------------------------------------------*\
 * signals from MNG (void)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_SENDER_DEREGISTRATION_IND(void);
extern BOOL M3_MN_SENDER_REGISTRATION_IND(void);
extern BOOL M3_MN_SIM_INFO_IND(T_MI_MN_SIM_INFO_IND *mi_mn_sim_info_ind);
extern BOOL M3_MN_REG_STATUS_REQ(void);
extern BOOL M3_MN_NREG_REQ(void);
extern BOOL M3_MN_PLMN_LIST_REQ(T_MI_PLMN_LIST_MODE PlmnListMode);
extern BOOL M3_MN_PREF_PLMN_CHANGE(void);
extern BOOL M3_MN_PLMN_LIST_ABORT(void);
extern BOOL M3_MN_SMS_CB_DATA_REJ( T_MI_MN_SMS_CB_DATA_REJ *mi_sms_cb_data_rej );
extern BOOL M3_MN_SMS_CB_START_REQ( T_MI_MN_SMS_CB_START_REQ *mi_mn_sms_cb_start_req );
extern BOOL M3_MN_SMS_CB_STOP_REQ(void);
extern BOOL M3_MN_POWER_DOWN_REQ(void);

/*-------------------------------------------------------------------------------------*\
 * signals from MNM (void)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_SMS_SEND_PDU_REQ( T_MI_MN_SMS_SEND_PDU_REQ *mi_mn_sms_send_pdu_req );

/*-------------------------------------------------------------------------------------*\
 * signals from MNS (void)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_SS_END_REQ(void);
extern BOOL M3_MN_SS_FACILITY_REQ(void);
extern BOOL M3_MN_SS_USSD_REQ(void);
extern BOOL M3_MN_SS_ERR_REQ(void);
extern BOOL M3_MN_SS_REJ_REQ(void);
extern BOOL M3_MN_SS_GET_PASSWORD_RSP(void);
 

#endif /* _M3_MSG_M3_MN_H_ */#endif /* _M3_MSG_M3_MN_H_ */