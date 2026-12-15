/*------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_ind.h 1.1 2004/01/26 12:01:54Z mpommerenke Exp $

    $Id: m3_ind.h 1.1 2004/01/26 12:01:54Z mpommerenke Exp $

    $Log: m3_ind.h $
    Revision 1.1  2004/01/26 12:01:54Z  mpommerenke
    Initial revision
    Revision 1.1  2001/06/07 08:28:23Z  broesicke
    Initial revision
    Revision 1.17  2001/03/28 08:05:16Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.16  2001/03/12 10:08:34Z  broesicke
    weitere Integration von SDL-Meldungen
    Revision 1.15  2001/02/16 15:40:08Z  broesicke
    Integration Registrierung PLMN
    Revision 1.14  2001/02/09 09:40:46Z  broesicke
    SIM-Implementierung/Test
    Revision 1.13  2001/02/02 15:36:33Z  broesicke
    Integration Sim-Karte
    Revision 1.12  2001/01/29 12:03:38Z  broesicke
    Revision 1.11  2001/01/29 10:02:09Z  broesicke
    Neustrukturierung
    Revision 1.10  2001/01/26 15:31:44Z  broesicke
    Filestruktur geändert
    Revision 1.9  2001/01/25 13:42:11Z  RSCHIECK
    merged files
    Revision 1.8  2001/01/25 13:00:10Z  broesicke
    SIM-Karten-Verwaltung implementiert
    Revision 1.7  2001/01/22 15:40:27Z  broesicke
    Implementierung SETUP_IND
    Revision 1.6  2001/01/19 15:20:17Z  broesicke
    BRoe: MT Call implementiert
    Revision 1.5  2001/01/18 18:42:31Z  mbahr
    mbahr: M3-Struct -Test
    Revision 1.4  2001/01/15 16:11:10Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.3  2001/01/12 15:43:19Z  broesicke
    Implementierung Indications
    Revision 1.2  2001/01/10 15:29:41Z  broesicke
    BC gemappt ...
    Revision 1.1  2001/01/04 12:25:26Z  RSCHIECK
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_IND_H_
#define _M3_IND_H_

#ifndef NDEBUG
#define DEBUG_M3_IND
#endif /* NDEBUG */

#define M3_CONTROLLER 0

unsigned M3_GetMessTyp(void);
void M3_HandleDataInd(USHORT M3_Struct);
//BOOL M3_IsM3Struct(USHORT M3_Struct);
void Send_ResultOfSetup(BOOL Disconnect);
void HandleRegistration(void);

#define M3_CONTROLLER 0

#endif/*--- #ifdef __M3_IND_H__ ---*/

/*--- file m3_Ind.h ends here ---*/