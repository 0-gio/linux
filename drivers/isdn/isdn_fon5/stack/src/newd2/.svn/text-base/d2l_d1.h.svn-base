/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_d1.h 1.6 2006/06/07 11:14:27Z broesicke Exp $

    $Id: d2l_d1.h 1.6 2006/06/07 11:14:27Z broesicke Exp $

    $Log: d2l_d1.h $
    Revision 1.6  2006/06/07 11:14:27Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.5  2006/06/02 11:50:34Z  broesicke
    Revision 1.4  2006/06/02 08:12:16Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.3  2005/06/29 08:38:44Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:34Z  broesicke
    Initial revision
    Revision 1.3  2005/03/12 19:37:10Z  strevisany
    Revision 1.2  2005/02/10 10:11:51Z  MPlein
    Neu von Bernd/Nils
    Revision 1.1  2004/12/10 13:09:56Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D2L_D1_H
#define D2L_D1_H

#include "ext.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(C_PASSIV)
void d2l_error_handler( BCHAN chan, unsigned int error );
void CALLBACK d2l_ph_data_ind( BCHAN BChan, unsigned char * Buffer, unsigned int Len );
#else  /* C_PASSIV */
void CALLBACK d2l_ph_activate_ind( void );
void CALLBACK d2l_ph_deactivate_ind( void );
#if !defined(ALADIN4)
void d2l_error_handler( unsigned int chan, unsigned int error );
void CALLBACK d2l_ph_data_ind( struct _kanal_transfer  *p_transfer );
#else  /* !defined(ALADIN4) */
void d2l_ph_data_ind( unsigned char *p_buf );
#endif  /* !defined(ALADIN4) */
#endif  /* C_PASSIV */

#ifdef __cplusplus
extern "C" {
#endif
#endif

