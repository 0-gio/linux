/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manutro.h 1.1 2003/01/29 08:25:09Z blabitzke Exp $

    $Id: manutro.h 1.1 2003/01/29 08:25:09Z blabitzke Exp $

    $Log: manutro.h $
    Revision 1.1  2003/01/29 08:25:09Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef MANUTRO_H
#define MANUTRO_H

#if defined(TROJA)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void TrojaResetAll(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int TrojaReqDispatcher(_cstruct ManuData, _cmsg *cmsg);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void TrojaRespDispatcher(_cstruct ManuData, _cmsg *cmsg);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_TROJA(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_TROJA(_cword ApplId);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuRESPHandler_TROJA(_cmsg *cmsg);

/*-------------------------------------------------------------------------------------*\
 * Sichern der beim Suspend verloren gehenden Daten                                    *
 * Parameter: Dest - Zeiger auf den Zielpuffer zur Datensicherung                      *
 *            MaxLen - Groesse des zur Verfuegung stehenden Puffers                    *
 * Return: Anzahl der gespeicherten Zeichen                                            *
\*-------------------------------------------------------------------------------------*/
unsigned Manu_SaveData_TROJA(unsigned char *Dest, unsigned MaxLen);

/*-------------------------------------------------------------------------------------*\
 * Wiederherstellen der beim Suspend verloren gegangenen Daten                         *
 * Parameter: Source - Zeiger auf den Sicherungspuffer                                 *
 *            DataLen - Laenge der gesicherten Daten                                   *
 * Return: Anzahl der wiederhergestellten Zeichen                                      *
\*-------------------------------------------------------------------------------------*/
unsigned Manu_RestoreData_TROJA(unsigned char *Source, unsigned DataLen);

#else /*--- #if defined(TROJA) ---*/
#define TrojaResetAll()
#define CAP_MInit_TROJA()
#define CAP_MRelease_TROJA(ApplId)
#define ManuRESPHandler_TROJA(cmsg) 
#define Manu_SaveData_TROJA(Dest, MaxLen) 0
#define Manu_RestoreData_TROJA(Source, MaxLen) 0
#endif /*--- #else ---*/ /*--- #if defined(TROJA) ---*/
#endif /*--- #ifndef MANUTRO_H ---*/
