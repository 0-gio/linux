/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manufx.h 1.9 2006/07/18 10:38:11Z strevisany Exp $

    $Id: manufx.h 1.9 2006/07/18 10:38:11Z strevisany Exp $

    $Log: manufx.h $
    Revision 1.9  2006/07/18 10:38:11Z  strevisany
    - CalledPartyNumber national/international bei VOIP/POTS richtig auswerten
    Revision 1.8  2006/04/19 06:33:23Z  strevisany
    Revision 1.7  2006/02/16 18:00:29Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.6  2005/08/22 10:15:34Z  strevisany
    Revision 1.5  2005/08/17 09:11:53Z  strevisany
    Revision 1.4  2005/07/11 12:01:02Z  strevisany
    Revision 1.3  2005/03/16 15:26:06Z  strevisany
    Revision 1.2  2005/02/24 13:50:26Z  strevisany
    - neue Codec-Schnittstelle für POTS und Ubik2
    Revision 1.1  2003/01/29 08:25:03Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef MANUFX_H
#define MANUFX_H

#if defined(FRITZX)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int ManuREQHandler_FRITZX(_cmsg *cmsg);

#if (CONFIG_FBOX_UBIK2 == 1) || (CONFIG_FBOX_UBIK2 == 2) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5)
enum NTTones {
    NTTone_Off,
    NTTone_Dial,
    NTTone_Alert,
    NTTone_Busy
};
void Set_NTTone(int Chan, enum NTTones Tone);
#endif

#if defined(TROJA) || defined(SIP)
extern unsigned char Troja_Country; 
#endif /*--- #if defined(TROJA) || defined(SIP) ---*/
#endif /*--- #if defined(FRITZX) ---*/
#endif /*--- #ifndef MANUFX_H ---*/
