/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_msg_m3_si.h 1.1 2004/01/26 12:01:58Z mpommerenke Exp $

    $Id: m3_msg_m3_si.h 1.1 2004/01/26 12:01:58Z mpommerenke Exp $

    $Log: m3_msg_m3_si.h $
    Revision 1.1  2004/01/26 12:01:58Z  mpommerenke
    Initial revision
    Revision 1.4  2001/08/10 13:19:14Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.3  2001/07/26 12:35:22Z  broesicke
    Update Sim Data implementiert
    Revision 1.2  2001/06/19 07:02:46Z  broesicke
    Zwischenstand für Abgleich mit R. Schieck
    Revision 1.1  2001/06/07 08:28:28Z  broesicke
    Initial revision
    Revision 1.8  2001/05/15 09:00:26Z  broesicke
    GSM-API: Get Sim File Status
    
    Revision 1.7  2001/03/28 08:05:14Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.6  2001/03/12 10:08:37Z  broesicke
    weitere Integration von SDL-Meldungen
    Revision 1.5  2001/02/16 15:40:10Z  broesicke
    Integration Registrierung PLMN
    Revision 1.4  2001/02/09 09:40:44Z  broesicke
    SIM-Implementierung/Test
    Revision 1.3  2001/02/02 15:36:31Z  broesicke
    Integration Sim-Karte
    Revision 1.2  2001/01/29 10:02:07Z  broesicke
    Neustrukturierung
    Revision 1.1  2001/01/26 15:32:49Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_MSG_M3_SI_H_
#define _M3_MSG_M3_SI_H_

#ifndef NDEBUG
#define DEBUG_M3_MSG_M3_SI
#endif /* NDEBUG */

extern BOOL M3_SI_SST_REQ(void);
extern BOOL M3_SI_IMSI_REQ(void);
extern BOOL M3_SI_CHV_VERIFY_REQ(T_MI_SI_CHV_VERIFY_REQ *mi_si_chv_verify_req);
extern BOOL M3_SI_CHV_CHANGE_REQ( T_MI_SI_CHV_CHANGE_REQ *mi_si_chv_change_req );
extern BOOL M3_SI_CHV1_DISABLE_REQ( T_MI_SIMI_CHV1_DISABLE_REQ *mi_simi_chv1_disable_req );
extern BOOL M3_SI_CHV1_ENABLE_REQ( T_MI_SIMI_CHV1_ENABLE_REQ *mi_si_chv1_enable_req );
extern BOOL M3_SI_CHV_UNBLOCK_REQ(T_MI_SI_CHV_UNBLOCK_REQ *mi_si_chv_unblock_req);
extern BOOL M3_SI_GENERIC_CMD_REQ( T_MI_SI_GENERIC_CMD_REQ *mi_si_generic_cmd_req, unsigned Originator ) ;

extern BOOL M3_SI_LANGUAGE_UPD_REQ(void);
extern BOOL M3_SI_LANGUAGE_REQ(void);
extern BOOL M3_SI_DIAL_NO_INFO_REQ(void);
extern BOOL M3_SI_PHONE_NUMBER_READ_REQ(void);
extern BOOL M3_SI_PHONE_NUMBER_UPDATE_REQ(void);
extern BOOL M3_SIMI_ENABLE_FDN_REQ(void);
extern BOOL M3_SIMI_DISABLE_FDN_REQ(void);
extern BOOL M3_SI_FILE_INFO_REQ(void);
extern BOOL M3_SI_CCP_READ_REQ(void);
extern BOOL M3_SI_CCP_UPDATE_REQ(void);
extern BOOL M3_SI_ACM_READ_REQ(void);
extern BOOL M3_SI_ACM_UPDATE_REQ(void);
extern BOOL M3_SI_ACMMAX_READ_REQ(void);
extern BOOL M3_SI_ACMMAX_UPDATE_REQ(void);
extern BOOL M3_SI_PUCT_READ_REQ(void);
extern BOOL M3_SI_PUCT_UPDATE_REQ(void);
extern BOOL M3_SI_PLMNSEL_READ_REQ(void);
extern BOOL M3_SI_PLMNSEL_UPDATE_REQ(void);
extern BOOL M3_SI_CBMI_READ_REQ(void);
extern BOOL M3_SI_CBMI_UPDATE_REQ(void);
extern BOOL M3_SI_SM_SELECT_REC_REQ(void);
extern BOOL M3_SI_SM_READ_REQ(void);
extern BOOL M3_SI_SM_UPDATE_REQ(void);
extern BOOL M3_SI_SM_UPDATE_STATUS_REQ(void);
extern BOOL M3_SI_SM_STATUS_REQ(void);
extern BOOL M3_SI_SM_REF_NUMBER_REQ(void);
extern BOOL M3_SI_SM_PARAM_READ_REQ(void);
extern BOOL M3_SI_SM_PARAM_UPD_REQ(void);
extern BOOL M3_SI_FORB_PLMN_READ_REQ(void);
extern BOOL M3_SIMI_REFRESH_REQ(void);
extern BOOL M3_SI_PH_COUNT_REQ(void);
extern BOOL M3_SI_SM_COUNT_REQ(void);



#endif /* _M3_MSG_M3_SI_H_ */