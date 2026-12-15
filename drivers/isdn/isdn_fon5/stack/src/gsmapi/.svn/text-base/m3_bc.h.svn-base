/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_bc.h 1.1 2004/01/26 12:01:50Z mpommerenke Exp $

    $Id: m3_bc.h 1.1 2004/01/26 12:01:50Z mpommerenke Exp $

    $Log: m3_bc.h $
    Revision 1.1  2004/01/26 12:01:50Z  mpommerenke
    Initial revision
    Revision 1.1  2001/06/07 08:28:17Z  broesicke
    Initial revision
    Revision 1.9  2001/02/16 15:40:16Z  broesicke
    Integration Registrierung PLMN
    Revision 1.8  2001/02/09 09:40:49Z  broesicke
    SIM-Implementierung/Test
    Revision 1.7  2001/02/02 15:36:36Z  broesicke
    Integration Sim-Karte
    Revision 1.6  2001/01/29 10:02:12Z  broesicke
    Neustrukturierung
    Revision 1.5  2001/01/26 15:31:48Z  broesicke
    Filestruktur geändert
    Revision 1.4  2001/01/15 16:11:08Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.3  2001/01/12 15:43:17Z  broesicke
    Implementierung Indications
    Revision 1.2  2001/01/10 15:28:55Z  broesicke
    BC gemappt ...
    Revision 1.1  2001/01/10 10:06:49Z  mbahr
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_BC_H
#define _M3_BC_H

/*--- nur gültig wenn 3.1 KHz audio ---*/
#define BC_IGNORE_MODE  0x0
#define BC_MODEM_MODE   0x1
#define BC_FAXG3_MODE   0x2

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char *Map_ISDN_BC_to_GSM_BC(unsigned char *ISDN_BC, unsigned int Mode);
unsigned char *Map_GSM_BC_to_ISDN_BC(unsigned char *GSM_BC);
T_MI_MN_APPL GetApplicationMode(unsigned char *GsmBC);
int Map_ISDN_CalledPartyNumber(unsigned char *Gsm_BCD_CalledPartyNumber, unsigned char *ISDN_CalledPartyNumber);
int Map_Gsm_ToD3Info(D3_INFO *pD3Info, struct _M3_MessData *M3_MessData);

#endif/*--- #ifndef _M3_BC_H ---*/
