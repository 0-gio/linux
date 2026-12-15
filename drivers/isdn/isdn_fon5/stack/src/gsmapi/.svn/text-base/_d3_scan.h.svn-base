/*---------------------------------------------------------------------------*\

 * $Id: _d3_scan.h 1.1 2004/01/26 12:02:08Z mpommerenke Exp $

 * $Log: _d3_scan.h $
 * Revision 1.1  2004/01/26 12:02:08Z  mpommerenke
 * Initial revision
 * Revision 1.1  2001/06/07 08:28:38Z  broesicke
 * Initial revision
 * Revision 1.8  2001/02/16 15:40:19Z  broesicke
 * Integration Registrierung PLMN
 * Revision 1.7  2001/02/09 09:40:54Z  broesicke
 * SIM-Implementierung/Test
 * Revision 1.6  2001/02/02 15:36:41Z  broesicke
 * Integration Sim-Karte
 * Revision 1.5  2001/01/29 10:02:19Z  broesicke
 * Neustrukturierung
 * Revision 1.4  2001/01/26 15:31:53Z  broesicke
 * Filestruktur geändert
 * Revision 1.3  2001/01/15 16:11:11Z  broesicke
 * Implementierung von CONNECT_ACTIVE_IND
 * Revision 1.2  2001/01/12 15:43:20Z  broesicke
 * Implementierung Indications
 * Revision 1.1  2001/01/04 12:25:20Z  RSCHIECK
 * Initial revision
 * Revision 1.9  1999/08/18 15:01:01Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface berücksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.8  1999/06/09 14:35:36Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.7  1998/07/20 10:39:53  HJOrtmann
 * - HJO: Redirection IE Unterstützung
 * Revision 1.6  1997/10/01 16:37:56  hjortmann
 * - HJO/KL: Suspend ok, SupplServ für alle Karten
 * Revision 1.5  1997/05/06 16:13:43  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.4  1997/05/05 14:42:52  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.3  1997/03/14 14:47:32  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.2  1996/07/25 22:18:04  DFRIEDEL
 * - Diego: Integration USA, Aufnahme W-Element Kodierung _W_EID
 * Revision 1.1  1996/03/08 16:22:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _INC__D3SCAN
#define _INC__D3SCAN

#ifdef __cplusplus
extern "C" {
#endif


/*---------------------------------------------------------------------------*\
 * zu verarbeitende Messages vom Netz, Kodierung lt. ETS 300102-1
\*---------------------------------------------------------------------------*/
#define _D3_PROTOCOLL_N1	0x08	/* protocol discriminator */

#define _D3_MSG_ALERT		0x01
#define _D3_MSG_CALL_SENT	0x02
#define _D3_MSG_CONN		0x07
#define _D3_MSG_CONN_ACK	0x0F
#define _D3_MSG_DISC		0x45
#define _D3_MSG_REL		0x4D
#define _D3_MSG_REL_ACK 	0x5A
#define _D3_MSG_SETUP		0x05
#define _D3_MSG_SETUP_ACK	0x0D
#define _D3_MSG_INFO		0x7B
#define _D3_MSG_STATUS_ENQ	0x75
#define _D3_MSG_STATUS		0x7D
#define _D3_MSG_PROGRESS	0x03
#define _D3_MSG_NOTIFY		0x6E
#define _D3_MSG_FAC		0x62
#define _D3_MSG_USER_USER	0x20
#define _D3_MSG_RESTART 	0x46
#define _D3_MSG_RESTART_ACK	0x4E
#define _D3_MSG_HOLD		0x24
#define _D3_MSG_HOLD_ACK	0x28
#define _D3_MSG_HOLD_REJECT	0x30
#define _D3_MSG_RETRIEVE	0x31
#define _D3_MSG_RETRIEVE_ACK	0x33
#define _D3_MSG_RETRIEVE_REJECT 0x37
#define _D3_MSG_SUSPEND         0x25
#define _D3_MSG_SUSPEND_ACK     0x2D
#define _D3_MSG_SUSPEND_REJECT  0x21
#define _D3_MSG_RESUME          0x26
#define _D3_MSG_RESUME_ACK      0x2E
#define _D3_MSG_RESUME_REJECT   0x22


/*---------------------------------------------------------------------------*\
 * In diesen Messages vorkommende W-Elemente, Kodierung lt. ETS 300102-1
\*---------------------------------------------------------------------------*/
#define _WSHIFT 		    0x90
#define _WSHIFT_SINGLE		0x08
#define _WSHIFT_CODESET 	0x07
#define _WSENDING_COMPLETE	0xA1

#define _W_BC			0x04
#define _W_CAU			0x08	/* Cause			    */
#define _W_STATUS		0x14	/* Call state				*/
#define _W_CHI			0x18	/* Channel identification	    */
#define _W_PRO			0x1E	/* Call progress			*/
#define _W_NOTIFY		0x27
#define _W_OAD			0x6C	/* Calling party number 	    */
#define _W_OADSub		0x6D	/* Calling party subadress	    */
#define _W_DAD			0x70	/* Called party number		    */
#define _W_DADSub		0x71	/* Called party subadress	    */
#define _W_LLC			0x7c
#define _W_HLC			0x7d
#define _W_DATE 		0x29
#define _W_FAC			0x1C
#define _W_KEYPAD		0x2C
#define _W_DPLAY		0x28
#define _W_UU			0x7E
#define _W_RESTART_IND	        0x79

/*-----  DEFINED BY SUPPL. SERVICES  -----*/
#define _W_CNI			0x4C
#define _W_CNISub		0x4D
#define _W_REDIRECTING		0x74
#define _W_REDIRECTION		0x76

/*-----  DEFINED BY Q.932 and NI1/5ESS -----*/
#define _W_INFO                 0x32
#define _W_SPID                 0x3A
#define _W_EID                  0x3B

/*-----  NOT YET USED, BUT DEFINED BY ETSI -----*/
#define _W_CALLID	    0x10
#define _W_NET_FAC	    0x20
#define _W_SIGNAL	    0x34
#define _W_INFRATE	    0x40
#define _W_EndToEndDelay    0x42
#define _W_TRANSIT_DELAY    0x43
#define _W_PACKETBINPARAMS  0x44
#define _W_PACKETWS	    0x45
#define _W_PACKETSIZE	    0x46
#define _W_RAD		    0x74
#define _W_TNS		    0x78

#ifdef __cplusplus
}
#endif

#endif
