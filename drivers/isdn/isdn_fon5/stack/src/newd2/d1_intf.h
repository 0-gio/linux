/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d1_intf.h 1.4 2006/06/02 08:12:15Z strevisany Exp $

    $Id: d1_intf.h 1.4 2006/06/02 08:12:15Z strevisany Exp $

    $Log: d1_intf.h $
    Revision 1.4  2006/06/02 08:12:15Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.3  2005/06/29 08:38:42Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:31Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:31Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:11:50Z  MPlein
    Neu von Bernd/Nils
    Revision 1.6  2004/12/10 11:45:33Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.5  2004/09/01 08:27:12Z  broesicke
    Revision 1.4  2004/06/03 10:49:44Z  broesicke
    angepasst an struct _kanal_transfer *
    Revision 1.3  2004/06/01 11:49:31Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.2  2004/05/27 12:52:38Z  broesicke
    Revision 1.1  2004/05/24 08:35:23Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D1_INTF_H
#define D1_INTF_H

#ifdef __cplusplus
extern "C" {
#endif

void lapd_hdlr( struct _kanal_transfer  *p_transfer );
BOOL send_frm_data( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data );

#ifdef __cplusplus
}
#endif
#endif /* D1_INTF_H */
