/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_msg_m3_om.h 1.1 2004/01/26 12:01:57Z mpommerenke Exp $

    $Id: m3_msg_m3_om.h 1.1 2004/01/26 12:01:57Z mpommerenke Exp $

    $Log: m3_msg_m3_om.h $
    Revision 1.1  2004/01/26 12:01:57Z  mpommerenke
    Initial revision
    Revision 1.1  2001/06/07 08:28:27Z  broesicke
    Initial revision
    Revision 1.5  2001/02/16 15:40:09Z  broesicke
    Integration Registrierung PLMN
    Revision 1.4  2001/02/09 09:40:45Z  broesicke
    SIM-Implementierung/Test
    Revision 1.3  2001/02/02 15:36:32Z  broesicke
    Integration Sim-Karte
    Revision 1.2  2001/01/29 10:02:07Z  broesicke
    Neustrukturierung
    Revision 1.1  2001/01/26 15:32:48Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_MSG_M3_OM_H_
#define _M3_MSG_M3_OM_H_

#ifndef NDEBUG
#define DEBUG_M3_MSG_M3_OM
#endif /* NDEBUG */

extern BOOL M3_MIOM_POWER_IND(void);
extern BOOL M3_MIOM_BATT_CHECK_ON_REQ(void);
extern BOOL M3_MIOM_BATT_CHECK_OFF_REQ(void);
extern BOOL M3_MIOM_IMEI_REQ(void);
extern BOOL M3_MIOM_BAND_CHANGE(void);

#endif /* _M3_MSG_M3_OM_H_ */