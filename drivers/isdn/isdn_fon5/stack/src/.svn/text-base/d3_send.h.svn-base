/*---------------------------------------------------------------------------*\

 * $Id: d3_send.h 1.16 2006/07/18 10:36:00Z strevisany Exp $

 * $Log: d3_send.h $
 * Revision 1.16  2006/07/18 10:36:00Z  strevisany
 * - Zusatzfunktionen f¸r SIP-DTrace
 * Revision 1.15  1999/08/18 15:00:58Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.14  1999/06/09 14:35:34Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.13  1999/05/31 12:40:33  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.12  1998/08/14 14:53:55  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.11  1998/03/03 17:46:29  HJOrtmann
 * - HJO: CallSent f¸r DSS1
 * Revision 1.10  1998/02/10 14:48:03  HJOrtmann
 * - HJO: RelCause doch drin lassen
 * Revision 1.9  1998/02/10 13:49:13  HJOrtmann
 * - HJO: REL nur mit einem CAUSE Parameter (wg. Zulassung Italien)
 * Revision 1.8  1998/01/13 09:01:17  HJOrtmann
 * - HJO/KL: FAC senden auch f¸r PLCI orientierte Verbindungen
 * Revision 1.7  1997/10/01 16:37:50  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.6  1997/05/05 14:42:51  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.5  1996/10/30 18:45:12  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.4  1996/09/24 15:12:52  HJORTMANN
 * - HJO: D3_Send_ConnAck() als Prototyp eingefÅgt
 * Revision 1.3  1996/06/11 09:09:49  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.2  1996/05/29 16:12:57  HJORTMANN
 * - HJO: 5ESS: Acknowledge USID-TID richtig codieren
 * Revision 1.1  1996/03/08 16:21:48  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef D3_SEND_H_
#define D3_SEND_H_


#ifdef __cplusplus
extern "C" {
#endif

#ifndef TR6
extern int  D3_Send_Alert (void);
extern int  D3_Send_CallSent(void);
extern int  D3_Send_Conn (void);
extern int  D3_Send_ConnAck (void);
extern int  D3_Send_Disc (unsigned Cause);
#if defined(SIP)
extern int D3_Send_Progress(unsigned Cause, unsigned Location, unsigned Description);
#endif
extern int  D3_Send_Fac (void);

extern int  D3_Send_SuppServ(BYTE *FacilityDataArray);

extern int  D3_Send_GlobalStatus (unsigned CallReference, unsigned State, unsigned Cause);
extern int  D3_Send_Info (void);
extern int  D3_Send_UserInformation (void);
extern int  D3_Send_Rel (unsigned cause1, unsigned cause2);
extern int  D3_Send_RelAck (unsigned cause);
extern int  D3_Send_RestartAck(unsigned c, unsigned BCh);
extern int  D3_Send_Setup (void);
extern int  D3_Send_SetupAck(void);
extern int  D3_Send_Status (unsigned Cause);
extern int  D3_Send_SPID (void);
extern int  D3_Send_AckUSID(const BYTE *Msg);
#if defined(SIP)
extern int D3_Send_Notify(BYTE *FacilityDataArray);
extern int D3_Send_Hold_Ack (void);
extern int D3_Send_Retrieve_Ack (void);
#endif
extern int  D3_Send_Hold (void);
extern int  D3_Send_Retrieve (void);
extern int  D3_Send_Suspend (void);
extern int  D3_Send_Resume (void);
#else
extern void D3_Send_Conn (void);
extern void D3_Send_RelAck (unsigned cause);
extern void D3_Send_Disc (unsigned Cause);
extern void D3_Send_Rel (unsigned Cause);
extern void D3_Send_Alert (void);
extern void D3_Send_ConnAck (void);
extern void D3_Send_Setup (void);
extern void D3_Send_Info (void);
extern void D3_Send_SetupAck(void);
# if defined(T1)
  extern void D3_Send_FacRej(int FacCode, int Service);
# endif
#endif
#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef D3_SEND_H_ ---*/
