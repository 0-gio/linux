/*---------------------------------------------------------------------------*\
 *
 * $Id: add_serv.c 1.10 2001/08/30 16:17:08Z Strevisany Exp $
 *
 * $Log: add_serv.c $
 * Revision 1.10  2001/08/30 16:17:08Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.9  2001/06/07 11:45:23Z  broesicke
 * Anpassung f¸r M3
 * Revision 1.8  1999/06/01 11:17:30Z  HJOrtmann
 * - HJO: AT_C integriert
 * Revision 1.7  1997/11/25 09:39:03  HJOrtmann
 * - HJO: PICO mit V.110 und GSM, V.42bis Schreibweise
 * Revision 1.6  1997/11/12 10:36:23  HJOrtmann
 * - HJO: MOBILE Unterst¸tzung eingebaut
 * Revision 1.5  1997/09/05 12:04:45  DFriedel
 * - Diego: V.42bis/Fax/DTMF auch fÅr passiv
 * Revision 1.4  1997/05/07 10:27:18  DFRIEDEL
 * - Diego: ADD_SERVICES jetzt auch fÅr VxDs
 * Revision 1.3  1997/05/07 10:15:24  DFRIEDEL
 * - Diego: jetzt auf fÅr DOS
 * Revision 1.2  1997/05/07 10:02:17  DFRIEDEL
 * - Diego: nur ein ADD_SERVICE
 * Revision 1.1  1997/05/07 09:35:05  DFRIEDEL
 * Initial revision
 *
 * Add Services String
\*---------------------------------------------------------------------------*/
#include "basetype.h"

#if defined (PICO)
#   if defined (COMPRESSION)
        char *ADD_SERVICES="X.75, V.110, GSM, V.42bis";
#   else
        char *ADD_SERVICES="X.75, V.110, GSM";
#   endif

#else   /*----- defined (PICO) -----*/

#   if defined (GSM)
#       if defined (FAX) && (defined (DTMF) || defined(PCMROUTER_DTMF)) && defined (V120)
#           if defined (COMPRESSION)
                char *ADD_SERVICES="Add. Service: V.42bis, Fax G3 Polling, DTMF, GSM, CAPI 1.1";
#define         _ADD_SERVICE_
#           else
                char *ADD_SERVICES="Add. Service: Telefax G3, Fax Polling, DTMF, V.110, V.120, GSM, CAPI 1.1";
#define         _ADD_SERVICE_
#           endif
#       endif
#   else    /*----- GSM -----*/
#       if defined (FAX) && (defined (DTMF) || defined(PCMROUTER_DTMF)) && defined (V120)
#           if defined (COMPRESSION)
                char *ADD_SERVICES="Add. Service: V.42bis, Fax G3 Polling, DTMF, CAPI 1.1";
#define         _ADD_SERVICE_
#           else
                char *ADD_SERVICES="Add. Service: Telefax G3, Fax Polling, DTMF, V.110, V.120, CAPI 1.1";
#define         _ADD_SERVICE_
#           endif
#       else /*----- defined (FAX) ... -----*/
#           if defined (X25) && defined (X31)
#               if defined (V120)
#                   if !defined (CAPI20_ONLY)
                        char *ADD_SERVICES="Add. Service: V.110, V.120, X.25, X.31, CAPI 1.1";
#define         _ADD_SERVICE_
#                   else
                        char *ADD_SERVICES="Add. Service: V.110, V.120, X.25, X.31";
#define         _ADD_SERVICE_
#                   endif
#               else /*----- defined (V120) -----*/
#                   if defined (X25) && defined (X31)
#                       if !defined (CAPI20_ONLY)
                            char *ADD_SERVICES="Add. Service: V.110, X.25, X.31, CAPI 1.1";
#define         _ADD_SERVICE_
#                       else
                            char *ADD_SERVICES="Add. Service: V.110, X.25, X.31";
#define         _ADD_SERVICE_
#                       endif
#                   endif
#               endif
#           endif /*----- if defined (X25) && defined (X31) -----*/
#       endif /*----- defined (FAX) -----*/
#   endif
#endif  /*----- defined (PICO) -----*/

#if defined(MOBILE) || defined(AT_C) || defined(M3)
#   if defined (COMPRESSION)
        char *ADD_SERVICES="Add. Service: Fax G3 , V.32, V.42bis, DTMF, GSM, CAPI 1.1";
#define         _ADD_SERVICE_
#   else
        char *ADD_SERVICES="Add. Service: Fax G3 , V.32, DTMF, GSM, CAPI 1.1";
#define         _ADD_SERVICE_
#   endif
#endif /*----- #if defined(MOBILE) -----*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(_ADD_SERVICE_)
char *ADD_SERVICES="Add. ";
#define         _ADD_SERVICE_
#endif /*--- #if !defined(_ADD_SERVICE_) ---*/
