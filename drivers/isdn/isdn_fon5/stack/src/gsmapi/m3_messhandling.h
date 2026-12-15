
/*--------------------------------------------------------------------------------------*\/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_messhandling.h 1.1 2004/01/26 12:01:55Z mpommerenke Exp $

    $Id: m3_messhandling.h 1.1 2004/01/26 12:01:55Z mpommerenke Exp $

    $Log: m3_messhandling.h $
    Revision 1.1  2004/01/26 12:01:55Z  mpommerenke
    Initial revision
    Revision 1.1  2001/06/07 08:28:25Z  broesicke
    Initial revision
    Revision 1.8  2001/05/15 09:00:25Z  broesicke
    GSM-API: Get Sim File Status
    
    Revision 1.7  2001/03/28 08:05:13Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.6  2001/02/16 15:40:08Z  broesicke
    Integration Registrierung PLMN
    Revision 1.5  2001/02/09 09:40:46Z  broesicke
    SIM-Implementierung/Test
    Revision 1.4  2001/02/02 15:36:33Z  broesicke
    Integration Sim-Karte
    Revision 1.3  2001/01/29 10:02:08Z  broesicke
    Neustrukturierung
    Revision 1.2  2001/01/26 15:31:43Z  broesicke
    Filestruktur geändert
    Revision 1.1  2001/01/23 11:14:39Z  broesicke
    Initial revision
    Revision 1.4  2001/01/16 13:36:41Z  broesicke
    Revision 1.3  2001/01/15 16:10:36Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.2  2001/01/12 15:43:13Z  broesicke
    Implementierung Indications
    Revision 1.1  2001/01/10 15:37:30Z  broesicke
    Initial revision
    Revision 1.1  2001/01/04 12:25:20Z  RSCHIECK
    Initial revision

\*-------------------------------------------------------------------------------------*/


#ifndef _AVM_MESS_HANDLING_
#define _AVM_MESS_HANDLING_

typedef struct {
    _cword MessID;
    char MessName[50];
    BOOL (*TransferFunction)();
} tMessNode;

_cword GetMessId(const char *MessName);
char *GetMessName(_cword MessId);
BOOL DummyFunction(void);
void *GetMsgFunction(_cword MessId);

#endif _AVM_MESS_HANDLING_
