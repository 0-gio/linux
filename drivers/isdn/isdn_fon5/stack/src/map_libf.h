/*---------------------------------------------------------------------------*\

 * $Id: map_libf.h 1.7 1999/06/04 12:53:53Z HJOrtmann Exp $

 * $Log: map_libf.h $
 * Revision 1.7  1999/06/04 12:53:53Z  HJOrtmann
 * - HJO/Sven: weg damit
 * Revision 1.6  1998/11/11 16:14:13  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1996/08/02 17:45:25  DFRIEDEL
 * - Diego: Release-Msg fÅr CAPI20_ONLY auch bearbeiten
 * Revision 1.4  1996/07/23 11:35:58  HJORTMANN
 * - HJO: im include-File kein Dummy anlegen
 * Revision 1.3  1996/07/23 10:09:34  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.2  1996/03/14 14:48:28  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Benutzung der _fxxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:58  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _map_libf_h
#define _map_libf_h

#include "_zugriff.h"
#define HEADER_LENGTH           8

/*----- Sub - Commands -----*/
#define CIA_REQUEST         0
#define CIA_CONFIRMATION    1
#define CIA_INDICATION      2
#define CIA_RESPONSE        3

/*----- Message Header Zugiffs Funktionen -----*/
#define CIA_TOTAL_LENGTH(Msg) (EXTRACT_WORD(Msg + 0))
#define CIA_APPL_ID(Msg)      (EXTRACT_WORD(Msg + 2))
#define CIA_COMMAND(Msg)      (EXTRACT_BYTE(Msg + 4))
#define CIA_SUBCOMMAND(Msg)   (EXTRACT_BYTE(Msg + 5))
#define CIA_MESSAGE_NR(Msg)   (EXTRACT_WORD(Msg + 6))


void CA_MAP_API_LIB_FUNC(unsigned char __far *Msg,
                        unsigned ApplId,
                        unsigned char Command,
                        unsigned char SubCommand,
                        char * Format,
                        ...);

void CA_MAP_SetNextMessageNumber(unsigned int Number);

#endif /* _map_libf_h */
