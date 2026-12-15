/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/gapi_faci.h 1.1 2004/01/26 12:01:46Z mpommerenke Exp $

    $Id: gapi_faci.h 1.1 2004/01/26 12:01:46Z mpommerenke Exp $

    $Log: gapi_faci.h $
    Revision 1.1  2004/01/26 12:01:46Z  mpommerenke
    Initial revision
    Revision 1.5  2001/08/14 12:57:32Z  broesicke
    Zwischenstand
    Revision 1.4  2001/08/10 13:19:09Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.3  2001/07/26 12:35:18Z  broesicke
    Update Sim Data implementiert
    Revision 1.2  2001/06/19 07:02:36Z  broesicke
    Zwischenstand für Abgleich mit R. Schieck
    Revision 1.1  2001/06/07 08:28:11Z  broesicke
    Initial revision
    Revision 1.1  2001/05/15 09:01:38Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _GAPI_FACI_H_
#define _GAPI_FACI_H_

#if !defined(NDEBUG)
#define DEBUG_GAPI_FACI
#endif

#define GAPI_SERVICES_PERMITTED ( GAPI_SERVICE_GSM_CALLS			| \
								GAPI_SERVICE_SIM_ACCESS				| \
								GAPI_SERVICE_SERVICE_STATE_IND		| \
								GAPI_SERVICE_SIM_PRESENCE_INDICATION ) | \
								GAPI_SERVICE_CELL_BROADCAST

/*--- not yet implemented
								GAPI_SERVICE_SMS_RECEIVED_INDICATION
								GAPI_SERVICE_SMS_TO_APPLICATION
								GAPI_SERVICE_CELL_BROADCAST
								GAPI_SERVICE_SUPLEMENTARY_SERVICE
								GAPI_SERVICE_SMS_RECEIVED_ACKNOWLEDGE
 ---*/

extern void GApi_Faci_Deinit(void);
extern void GApi_Faci_Init(void);
extern void M3InitOnRegister(void);
extern void M3PurgeOnRelease(void);

extern BOOL GSM_Facility_Request (_cmsg *cmsg);
extern BOOL GSMFacilityInd (_cmsg *cmsg, unsigned int Function, unsigned int Param);
extern _cap20_appl *GetApplWithRegisterMap(unsigned int Map);

#endif /* _GAPI_FACI_H_ */