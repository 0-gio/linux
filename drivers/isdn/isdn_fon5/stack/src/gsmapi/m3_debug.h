/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_debug.h 1.1 2004/01/26 12:01:52Z mpommerenke Exp $

    $Id: m3_debug.h 1.1 2004/01/26 12:01:52Z mpommerenke Exp $

    $Log: m3_debug.h $
    Revision 1.1  2004/01/26 12:01:52Z  mpommerenke
    Initial revision
    Revision 1.3  2001/08/10 13:19:11Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.2  2001/07/26 12:35:20Z  broesicke
    Update Sim Data implementiert
    Revision 1.1  2001/06/07 08:28:19Z  broesicke
    Initial revision
    Revision 1.17  2001/03/28 08:05:11Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.16  2001/02/16 15:40:07Z  broesicke
    Integration Registrierung PLMN
    Revision 1.15  2001/02/09 09:40:48Z  broesicke
    SIM-Implementierung/Test
    Revision 1.14  2001/02/02 15:36:35Z  broesicke
    Integration Sim-Karte
    Revision 1.13  2001/01/29 10:02:11Z  broesicke
    Neustrukturierung
    Revision 1.12  2001/01/26 15:31:46Z  broesicke
    Filestruktur geändert
    Revision 1.11  2001/01/25 13:00:08Z  broesicke
    SIM-Karten-Verwaltung implementiert
    Revision 1.10  2001/01/19 15:19:55Z  broesicke
    BRoe: MT Call implementiert
    Revision 1.9  2001/01/16 13:41:00Z  broesicke
    Revision 1.8  2001/01/15 16:11:09Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.7  2001/01/12 15:43:19Z  broesicke
    Implementierung Indications
    Revision 1.6  2001/01/10 15:28:56Z  broesicke
    BC gemappt ...
    Revision 1.5  2001/01/08 18:50:16Z  mbahr
    mbahr: Print_GSM_BC
    Revision 1.4  2001/01/05 15:04:57Z  broesicke
    MBa/BRö Anfang Setup_Req Integration
    Revision 1.3  2001/01/05 12:41:21Z  mbahr
    mbahr: D§_SETUP_INFO anzeigen
    Revision 1.2  2001/01/04 12:43:58Z  broesicke

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_DEBUG_H_
#define _M3_DEBUG_H_

#ifndef NDEBUG
#define CA_PRINTF_MEM(A, B, C, D) ca_printf_mem(A, B, C, D)

#define CA_PRINTF_CSTRUCT(A, B, D) \
	{							   \
		unsigned c; c = B[0];		\
		if ( c == 0xff ) { 			\
		    c = *(( unsigned short *) B); \
		}							\
		ca_printf_mem(A, B, c, D)	\
	}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ca_printf_mem(char *Comment, BYTE *Mem, unsigned Len, unsigned MaxLen);

#else

#define CA_PRINTF_MEM(A, B, C, D)

#endif /* NDEBUG */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Print_D3_SETUP_INFO(D3_SETUP_INFO *p);
void Print_GSM_BC(unsigned char *GSM_BC);
void BCD_To_Str(unsigned char *BCD_Buffer, unsigned char DestBuffer[], unsigned BCD_BufferLen);

char *GetMessName(_cword MessId);

#endif /* _M3_DEBUG_H_ */
