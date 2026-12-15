/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_msg_mn_m3.h 1.1 2004/01/26 12:01:59Z mpommerenke Exp $

    $Id: m3_msg_mn_m3.h 1.1 2004/01/26 12:01:59Z mpommerenke Exp $

    $Log: m3_msg_mn_m3.h $
    Revision 1.1  2004/01/26 12:01:59Z  mpommerenke
    Initial revision
    Revision 1.1  2001/06/07 08:28:30Z  broesicke
    Initial revision
    Revision 1.8  2001/03/28 08:05:14Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.7  2001/03/12 10:08:37Z  broesicke
    weitere Integration von SDL-Meldungen
    Revision 1.6  2001/02/16 15:40:11Z  broesicke
    Integration Registrierung PLMN
    Revision 1.4  2001/02/09 09:40:43Z  broesicke
    SIM-Implementierung/Test
    Revision 1.3  2001/02/02 15:36:30Z  broesicke
    Integration Sim-Karte
    Revision 1.2  2001/01/29 10:02:06Z  broesicke
    Neustrukturierung
    Revision 1.1  2001/01/26 15:32:51Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_MSG_MN_M3_H_
#define _M3_MSG_MN_M3_H_

#ifndef NDEBUG
#define DEBUG_M3_MSG_MN_M3
#endif /* NDEBUG */

extern BOOL M3_MN_SETUP_ACC(T_MI_MN_SETUP_ACC *ParamBlock);
extern BOOL M3_MN_BEARER_IND(T_MI_MN_BEARER_IND *ParamBlock);
extern BOOL M3_MN_SETUP_CNF(T_MI_MN_SETUP_CNF *ParamBlock);
extern BOOL M3_MN_SETUP_REJ(T_MI_MN_SETUP_REJ *ParamBlock);
extern BOOL M3_MN_CONNECTION_IND(T_MI_MN_CONNECTION_IND *ParamBlock);
extern BOOL M3_MN_SETUP_IND(T_MI_MN_SETUP_IND *ParamBlock);
extern BOOL M3_MN_SETUP_COMPL(T_MI_MN_SETUP_COMPL *ParamBlock);
extern BOOL M3_MN_DISC_IND(T_MI_MN_DISC_IND *ParamBlock);
extern BOOL M3_MN_MT_CALL_CONF_IND(T_MI_MN_MT_CALL_CONF_IND *ParamBlock);
extern BOOL M3_MN_DISC_CNF(T_MI_MN_DISC_CNF* ParamBlock);

extern BOOL M3_MN_CALL_ACC_REJ(T_MI_MN_CALL_ACC_REJ *ParamBlock);
extern BOOL M3_MN_ACTIVITY_IND(T_MI_MN_ACTIVITY_IND *ParamBlock);
extern BOOL M3_MN_ALERT_IND(T_MI_MN_ALERT_IND *ParamBlock);
extern BOOL M3_MN_PROGRESS_IND(T_MI_MN_PROGRESS_IND *ParamBlock);
extern BOOL M3_MN_REDIAL_SETUP_IND(T_MI_MN_REDIAL_SETUP_IND *ParamBlock);
extern BOOL M3_MN_NOTIFY_IND(T_MI_MN_NOTIFY_IND *ParamBlock);
extern BOOL M3_MN_REDIAL_IND(void);
extern BOOL M3_MN_REDIAL_STOP_IND(void);
extern BOOL M3_MN_SYNC_IND(T_MI_MN_SYNC_IND *ParamBlock);
extern BOOL M3_MN_MODIFY_CNF(T_MI_MN_MODIFY_CNF *ParamBlock);
extern BOOL M3_MN_MODIFY_IND(T_MI_MN_MODIFY_IND *ParamBlock);
extern BOOL M3_MN_MODIFY_REJ(T_MI_MN_MODIFY_REJ *ParamBlock);
extern BOOL M3_MN_START_DTMF_CNF(T_MI_MN_START_DTMF_CNF *ParamBlock);
extern BOOL M3_MN_START_DTMF_REJ(T_MI_MN_START_DTMF_REJ *ParamBlock);
extern BOOL M3_MN_STOP_DTMF_CNF(T_MI_MN_STOP_DTMF_CNF *ParamBlock);
extern BOOL M3_MN_DTMF_BUFFER_CLEARED_IND(void);
extern BOOL M3_MN_CALL_IND(T_MI_MN_CALL_IND *ParamBlock);

/*-------------------------------------------------------------------------------------*\
 * signals from MNG (Mobile Network General)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_POWER_DOWN_CNF(void);
extern BOOL M3_MN_REG_CNF(T_MI_MN_REG_CNF *ParamBlock);
extern BOOL M3_MN_REG_IND(T_MI_MN_REG_IND *ParamBlock);
extern BOOL M3_MN_REG_STATUS_IND(T_MI_MN_REG_STATUS_IND *ParamBlock);
extern BOOL M3_MN_PLMN_LIST_CNF(T_MI_MN_PLMN_LIST_CNF *ParamBlock);
extern BOOL M3_MN_PLMN_LIST_REJ(void);
extern BOOL M3_MN_SINGLE_PLMN_LIST_CNF(T_MI_MN_SINGLE_PLMN_LIST_CNF *ParamBlock);
extern BOOL M3_MN_CELL_INFO_IND(T_MI_MN_CELL_INFO_IND *ParamBlock);
extern BOOL M3_MN_SMS_CB_START_REJ(void);
extern BOOL M3_MN_SMS_CB_START_CNF(void);
extern BOOL M3_MN_SMS_CB_STOP_REJ(void);
extern BOOL M3_MN_SMS_CB_STOP_CNF(T_MI_MN_SMS_CB_STOP_CNF *ParamBlock);
extern BOOL M3_MN_SMS_CB_DATA_IND(T_MI_MN_SMS_CB_DATA_IND *ParamBlock);

/*-------------------------------------------------------------------------------------*\
 * signals from MNM (Mobile Network Messages)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_SMS_SEND_PDU_CNF(T_MI_MN_SMS_SEND_PDU_CNF *ParamBlock);
extern BOOL M3_MN_SMS_SEND_PDU_REJ(T_MI_MN_SMS_SEND_PDU_REJ *ParamBlock);
extern BOOL M3_MN_SMS_NEW_MSG_IND(T_MI_MN_SMS_NEW_MSG_IND *ParamBlock);
extern BOOL M3_MN_SMS_NEW_STATUS_IND(T_MI_MN_SMS_NEW_STATUS_IND *ParamBlock);

/*-------------------------------------------------------------------------------------*\
 * signals from MNS (Mobile Network Supplementary Services)
\*-------------------------------------------------------------------------------------*/

extern BOOL M3_MN_SS_BEGIN_ACC(T_MI_MN_SS_BEGIN_ACC *ParamBlock);
extern BOOL M3_MN_SS_FACILITY_REJ(T_MI_MN_SS_FACILITY_REJ *ParamBlock);
extern BOOL M3_MN_SS_END_IND(T_MI_MN_SS_END_IND *ParamBlock);
extern BOOL M3_MN_SS_USSD_RESENT_IND(T_MI_MN_SS_USSD_RESENT_IND *ParamBlock);
extern BOOL M3_MN_SS_FORWARDING_IND(T_MI_MN_SS_FORWARDING_IND *ParamBlock);
extern BOOL M3_MN_SS_BARRING_IND(T_MI_MN_SS_BARRING_IND *ParamBlock);
extern BOOL M3_MN_SS_DATA_IND(T_MI_MN_SS_DATA_IND *ParamBlock);
extern BOOL M3_MN_SS_NOTIFYSS_IND(T_MI_MN_SS_NOTIFYSS_IND *ParamBlock);
extern BOOL M3_MN_SS_INTERROGATE_IND(T_MI_MN_SS_INTERROGATE_IND *ParamBlock);
extern BOOL M3_MN_SS_PASSWORD_IND(T_MI_MN_SS_PASSWORD_IND *ParamBlock);
extern BOOL M3_MN_SS_USSD_IND(T_MI_MN_SS_USSD_IND *ParamBlock);
extern BOOL M3_MN_SS_UNSTRUCT_IND(T_MI_MN_SS_UNSTRUCT_IND *ParamBlock);
extern BOOL M3_MN_SS_FORWCHECK_IND(T_MI_MN_SS_FORWCHECK_IND *ParamBlock);
extern BOOL M3_MN_SS_ERR_IND(T_MI_MN_SS_ERR_IND *ParamBlock);
extern BOOL M3_MN_SS_REJ(T_MI_MN_SS_REJ *ParamBlock);
extern BOOL M3_MN_SS_RET_RES_IND(T_MI_MN_SS_RET_RES_IND *ParamBlock);
extern BOOL M3_MN_SS_GET_PASSWORD_IND(T_MI_MN_SS_GET_PASSWORD_IND *ParamBlock);
extern BOOL M3_MN_SS_GET_PASSWORD_REJ(T_MI_MN_SS_GET_PASSWORD_REJ *ParamBlock);


#endif /* _M3_MSG_MN_M3_H_ */
