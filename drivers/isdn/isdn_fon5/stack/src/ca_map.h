/*---------------------------------------------------------------------------*\

 * $Id: ca_map.h 1.7 2000/07/12 13:43:52Z HJOrtmann Exp $

 * $Log: ca_map.h $
 * Revision 1.7  2000/07/12 13:43:52Z  HJOrtmann
 * - HJO: neues cm.h
 * Revision 1.6  2000/02/22 14:59:31Z  HJOrtmann
 * Revision 1.5  1999/06/11 09:21:05Z  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.4  1999/06/09 14:35:32  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.3  1999/03/01 16:36:53  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.2  1996/09/09 11:07:13  HJORTMANN
 * - HJO/JOSH: CA_NEW_NCCI erh„lt zus„tzlich die Blocksize
 * Revision 1.1  1996/03/08 16:21:37  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef CA_MAP_INC
#define CA_MAP_INC

#include "cap20d.h"

extern void CA_MAP_REGISTER (_cap20_appl *pAppl);
extern void CA_MAP_RELEASE (void *pappl);
extern int CA_MAP_GET_CMSG (_cmsg **c20);
extern void CA_MAP_PUT_CMSG (void __far *_c20);
extern int CA_MAP_NEW_NCCI (_cword ApplId, _cdword ncci, USHORT WindowSize, USHORT BlkSize, void *PreparedNCCI);
extern void CA_MAP_FREE_NCCI (_cword ApplId, _cdword ncci);
extern unsigned char __far *CA_MAP_NEW_DATA_B3_IND (_cword ApplId, _cdword ncci, USHORT Index);

#endif /* CA_MAP_INC */

