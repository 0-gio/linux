/*---------------------------------------------------------------------------*\

 * $Id: d3_scan.h 1.1 2004/01/26 12:01:42Z mpommerenke Exp $

 * $Log: d3_scan.h $
 * Revision 1.1  2004/01/26 12:01:42Z  mpommerenke
 * Initial revision
 * Revision 1.1  2001/06/07 08:28:05Z  broesicke
 * Initial revision
 * Revision 1.8  2001/02/16 15:40:14Z  broesicke
 * Integration Registrierung PLMN
 * Revision 1.7  2001/02/09 09:40:52Z  broesicke
 * SIM-Implementierung/Test
 * Revision 1.6  2001/02/02 15:36:39Z  broesicke
 * Integration Sim-Karte
 * Revision 1.5  2001/01/29 10:02:16Z  broesicke
 * Neustrukturierung
 * Revision 1.4  2001/01/26 15:31:50Z  broesicke
 * Filestruktur ge‰ndert
 * Revision 1.3  2001/01/15 16:11:07Z  broesicke
 * Implementierung von CONNECT_ACTIVE_IND
 * Revision 1.2  2001/01/12 15:43:16Z  broesicke
 * Implementierung Indications
 * Revision 1.1  2001/01/04 12:25:23Z  RSCHIECK
 * Initial revision
 * Revision 1.13  1999/09/08 12:02:01Z  HJOrtmann
 * - HJO: T310 nur starten, wenn kein Progress IE 1 oder 2 vorher kam
 * Revision 1.12  1999/08/18 15:01:01Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.11  1998/10/06 13:54:02Z  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.10  1998/09/24 11:46:37  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.9  1998/07/20 10:40:28  HJOrtmann
 * - HJO: Redirection IE Unterst¸tzung
 * Revision 1.8  1998/02/13 10:29:14  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.7  1997/10/01 16:38:04  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.6  1997/05/07 13:44:41  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.5  1997/05/05 14:42:53  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.4  1996/09/24 11:36:38  HJORTMANN
 * - HJO/JOSH: T1 énderungen
 * Revision 1.3  1996/07/19 14:24:09  HJORTMANN
 * - HJO: User Signalling Bearer Service: UserUser mit CHI D-Kanal, dann
 *        CHI als Antwort nicht mandatory
 * Revision 1.2  1996/06/11 09:09:53  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.1  1996/03/08 16:22:33  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _D3_SCAN_H
#define _D3_SCAN_H


#include "d3data.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_ADDRESS_LEN 	(23+5)	/* +5 wg. Italy NNP */
#define MAX_SUBADDRESS_LEN	23

/*---------------------------------------------------------------------------*\
 *
 * zu verarbeitende Messages vom Netz, interne Codierung
 *
 *	wird von der Funktion D3_Scan() in das Strukturelement 'MessageTyp'
 *	eingetragen
 *
 * INTERNE Kodierung, énderungen auch in d3_scan.c !!!
 *
\*---------------------------------------------------------------------------*/
#define D3_MSG_UNKNOWN          0x00
#define D3_MSG_ALERT            0x01
#define D3_MSG_CALL_SENT        0x02
#define D3_MSG_CONN             0x03
#define D3_MSG_CONN_ACK         0x04
#define D3_MSG_DISC             0x05
#define D3_MSG_REL              0x06
#define D3_MSG_REL_ACK          0x07
#define D3_MSG_SETUP            0x08
#define D3_MSG_SETUP_ACK        0x09
#define D3_MSG_INFO             0x0a
#define D3_MSG_STATUS_ENQ       0x0b
#define D3_MSG_STATUS           0x0c
#define D3_MSG_PROGRESS         0x0d
#define D3_MSG_NOTIFY           0x0e
#define D3_MSG_FAC              0x0f
#define D3_MSG_USER_USER        0x10
#define D3_MSG_RESTART          0x11
#define D3_MSG_RESTART_ACK      0x12
#define D3_MSG_HOLD             0x13
#define D3_MSG_HOLD_ACK         0x14
#define D3_MSG_HOLD_REJECT      0x15
#define D3_MSG_RETRIEVE         0x16
#define D3_MSG_RETRIEVE_ACK     0x17
#define D3_MSG_RETRIEVE_REJECT  0X18
#define D3_MSG_SUSPEND          0x19
#define D3_MSG_SUSPEND_ACK      0x1a
#define D3_MSG_SUSPEND_REJECT   0x1b
#define D3_MSG_RESUME           0x1c
#define D3_MSG_RESUME_ACK       0x1d
#define D3_MSG_RESUME_REJECT    0x1e
#define D3_MSG_ANZAHL           0x1f

/*---------------------------------------------------------------------------*\
 *
 * In diesen Messages vorkommende W-Elemente (Parameter)
 *
 * INTERNE Kodierung, énderungen auch in d3_scan.c !!!
 *
\*---------------------------------------------------------------------------*/
#define W_CAU		0			/* Cause					*/
#define W_CHI		1		    /* Channel identification	*/
#define W_STATUS	2		    /* Call State			    */
#define W_DAD		3		    /* Destination address	    */
#define W_OAD		4		    /* Origination address	    */
#define W_DADSub	5		    /* Destination address	    */
#define W_OADSub	6		    /* Origination address	    */
#define W_PRO		7		    /* Call Progress			    */
#define W_BC		8		    /* Bearer Capability	    */
#define W_LLC		9		    /* Low Layer Compatibility	    */
#define W_HLC		10		    /* High Layer Compatibility     */
#define W_COMPLETE	11		    /* sending complete */
#define W_NOTIFY	12		    /* sending complete */
#define W_DATE		13
#define W_FAC		14
#define W_CNI		15
#define W_CNISub	16
#define W_DPLAY 	17
#define W_UU		18
#define W_KEYPAD        19
#define W_CALLID        20                  /* Call identity */
#define W_REDIRECTING	21
#define W_REDIRECTION	22
#define W_RESTART_IND	23
#define W_ANZAHL        24                  /* Anzahl der W-Elemente        */

#define W_SPECIAL	    0x80
#define W_SHIFT 	    (W_SPECIAL | 0)	    /* Umschalten des Codeset			     */
#define W_SINGLESHIFT	    (W_SPECIAL | 1)	    /* Umschalten des Codeset			     */
#define W_IGNORE	    (W_SPECIAL | 2)	    /* W-Elementes kann ign. werden		     */
#define W_IGNORE_COMPLETE   (W_SPECIAL | 3)	    /* W-Elementes mu· total ign. werden (Codesatz)	  */

/*---------------------------------------------------------------------------*\
 *
 *  Aufbau der W-Elemente (Parameter) einer D3-Message
 *
 *	wg. unterschiedlichen Prozessoren u. Compilern werden KEINE
 *	Strukturen benutzt, sondern auf 'trivialen' BYTE-Array's entsprechende
 *	Zugriffsoperationen definiert
 *
 *	Ein W-Element besteht immer aus einem Header, gefolgt von den eigent-
 *	lichen Werten. Im Header sind vermerkt die Art des W-Elementes (Kennung)
 *	und die LÑnge der nachfolgenden Informationen.
 *
\*---------------------------------------------------------------------------*/

/* fÅr Zulassung VN3, aber auch sonst gÅltig: bei extended coding (bit 8) */
/* Platz fÅr extensions lassen. GeprÅft in CAU,CHI,DAD,OAD,BC,HLC */
#define __W_MAX_EXTENSION_LENGTH    20

#define W_HEADERLEN	    2

#define W_CAU_LEN	( W_HEADERLEN + 3 + __W_MAX_EXTENSION_LENGTH)
#if defined(T1)
#define W_CHI_LEN	( W_HEADERLEN + 3 + __W_MAX_EXTENSION_LENGTH)
#else
#define W_CHI_LEN	( W_HEADERLEN + 1 + __W_MAX_EXTENSION_LENGTH)
#endif
#define W_DAD_LEN	( W_HEADERLEN + 1 + MAX_ADDRESS_LEN + __W_MAX_EXTENSION_LENGTH)
#define W_OAD_LEN	( W_HEADERLEN + 2 + MAX_ADDRESS_LEN + __W_MAX_EXTENSION_LENGTH)
#define W_BC_LEN	( W_HEADERLEN + 11 + __W_MAX_EXTENSION_LENGTH)
#define W_HLC_LEN	( W_HEADERLEN + 3 + __W_MAX_EXTENSION_LENGTH)
#define W_DADSub_LEN	( W_HEADERLEN + 1 + MAX_SUBADDRESS_LEN)
#define W_OADSub_LEN	( W_HEADERLEN + 1 + MAX_SUBADDRESS_LEN )
#define W_STATUS_LEN	( W_HEADERLEN + 1 )
#define W_PRO_LEN	( W_HEADERLEN + 2 )
#define W_LLC_LEN	( W_HEADERLEN + 14 )
#define W_COMPLETE_LEN	( 1 )
#define W_NOTIFY_LEN	( W_HEADERLEN + 1 )
#define W_DATE_LEN	( W_HEADERLEN + 5 )
#define W_FAC_LEN       ( W_HEADERLEN + 255 )
#define W_CNI_LEN	( W_HEADERLEN + 2 + MAX_ADDRESS_LEN )
#define W_CNISub_LEN	( W_HEADERLEN + 1 + MAX_SUBADDRESS_LEN )
#define W_DPLAY_LEN	( W_HEADERLEN + 34 )
#define W_UU_LEN	( W_HEADERLEN + 255 )
#define W_KEYPAD_LEN	( W_HEADERLEN + 34 )
#define W_CALLID_LEN	( W_HEADERLEN + 8 )
#define W_REDIRECTING_LEN	( W_HEADERLEN + MAX_ADDRESS_LEN + 1 )
#define W_REDIRECTION_LEN	( W_HEADERLEN + MAX_ADDRESS_LEN )
#define W_RESTART_IND_LEN	( W_HEADERLEN + 1 )


#define W_KENNUNG(x)	( (x) [0] )
#define W_LEN(x)	( (x) [1] )

#define W_CAU_Coding(x)     ( (x) [W_HEADERLEN + 0] )
#define W_CAU_Recomm(x)     ( (x) [W_HEADERLEN + 1] )
#define W_CAU_Cause(x)	    ( (x) [W_HEADERLEN + 2] )
#define W_CHI_Ident(x)	    ( (x) [W_HEADERLEN + 0] )
#if defined(T1)
#define W_CHI_Channel(x)    ( (x) [W_HEADERLEN + 2] & 0x7F)
#else
#define W_CHI_Channel(x)    ( (x) [W_HEADERLEN + 0] & 0x03)
#endif
#define W_CHI_Forced(x)     ( (x) [W_HEADERLEN + 0] & 0x08)
#define W_DAD_Kind(x)	    ( (x) [W_HEADERLEN + 0] )
#define W_OAD_Kind(x)	    ( (x) [W_HEADERLEN + 0] )
#define W_OAD_Pres(x)	    ( (x) [W_HEADERLEN + 1] )
#define W_DAD_Info(x)	    ( & (x) [W_HEADERLEN + 1] )
#define W_OAD_Info(x)	    ( & (x) [W_HEADERLEN + 2] )
#define W_DADSub_Kind(x)    ( (x) [W_HEADERLEN + 0] )
#define W_OADSub_Kind(x)    ( (x) [W_HEADERLEN + 0] )
#define W_DADSub_Info(x)    ( & (x) [W_HEADERLEN + 1] )
#define W_OADSub_Info(x)    ( & (x) [W_HEADERLEN + 1] )
#define W_CNI_Pres(x)	    ( (x) [W_HEADERLEN + 1] )
#define W_CNI_Info(x)	    ( & (x) [W_HEADERLEN + 2] )
#define W_CNISub_Info(x)    ( & (x) [W_HEADERLEN + 1] )

#define W_PRO_Info(x)           ((x) [W_HEADERLEN + 0] )
#define W_PRO_Desc(x)           ((x) [W_HEADERLEN + 1] )
#define W_BC_Info(x)            (((x) [W_HEADERLEN + 0] ) & 0x1F)
#define W_HLC_Info(x)           (((x) [W_HEADERLEN + 1] ) & 0x7F)
#define W_STATUS_Info(x)        (((x) [W_HEADERLEN + 0] ) & 0x3F)
#define W_RESTART_IND_Class(x)  (((x) [W_HEADERLEN + 0] ) & 0x07)
#define W_FAC_Info(x)           ( & (x) [W_HEADERLEN + 0] )
#define W_DPLAY_Info(x)         ( & (x) [W_HEADERLEN + 0] )
#define W_UU_Info(x)            ( & (x) [W_HEADERLEN + 0] )
#define W_KEYPAD_Info(x)        ( & (x) [W_HEADERLEN + 0] )
#define W_NOTIFY_Desc(x)        ( & (x) [W_HEADERLEN + 0] )

#if W_DADSub_LEN != W_OADSub_LEN
#error Zu viel optimiert !!!
#else
#define W_ADSub_LEN	    W_DADSub_LEN
#define W_ADSub_Kind(x)     W_DADSub_Kind(x)
#define W_ADSub_Info(x)     W_DADSub_Info(x)
#endif


/*---------------------------------------------------------------------------*\
 * globale Datenstruktur, gefÅllt von D3_ScanMsg()
\*---------------------------------------------------------------------------*/
typedef struct {
	int		    ProtocollDiscriminator;
	int		    CallReference;
	int		    MessageTyp;
	BYTE		CAU 	    [W_CAU_LEN];
	BYTE		CHI     [W_CHI_LEN];
	BYTE		STATUS  [W_STATUS_LEN];
	BYTE		DAD 	    [W_DAD_LEN];
	BYTE		    OAD 	    [W_OAD_LEN];
	BYTE		    DADSub  [W_DADSub_LEN];
	BYTE		    OADSub  [W_OADSub_LEN];
	BYTE		    PRO 	    [W_PRO_LEN];
	BYTE		    BC		    [W_BC_LEN];
	BYTE		    LLC 	    [W_LLC_LEN];
	BYTE		    HLC 	    [W_HLC_LEN];
	BYTE		    COMPLETE	    [W_COMPLETE_LEN];
	BYTE		    NOTIFY	    [W_NOTIFY_LEN];
	BYTE		    DATE	    [W_DATE_LEN];
	BYTE		    FAC 	    [W_FAC_LEN];
	BYTE		    CNI 	    [W_CNI_LEN];
	BYTE		    CNISub	    [W_CNISub_LEN];
	BYTE		    DPLAY	    [W_DPLAY_LEN];
	BYTE		    UU		    [W_UU_LEN];
	BYTE		    KEYPAD	    [W_KEYPAD_LEN];
    BYTE            CALLID          [W_CALLID_LEN];
    BYTE            REDIRECTING	    [W_REDIRECTING_LEN];
    BYTE            REDIRECTION     [W_REDIRECTION_LEN];
    BYTE            RESTART_IND     [W_RESTART_IND_LEN];
}
D3_MSGDATA;

extern D3_MSGDATA D3_MsgData;
extern D3_INFO	  D3_MsgDataCAPIINFO;
extern BYTE D3_CAU_DEFAULT[W_CAU_LEN];


/*---------------------------------------------------------------------------*\
 * D3_ScanMsg
\*---------------------------------------------------------------------------*/
extern void D3_ScanInit (void);
extern int D3_MsgScan (const BYTE *Msg, USHORT MsgLen, PLCI *plci);

#define D3_MSG_MSGTYP		(-2)
#define D3_MSG_IGNORE		(-1)
#define D3_MSG_OK		0
#define D3_MSG_MANDATMISSING	1
#define D3_MSG_MANDATCODING	2
#define D3_MSG_ELEMUNKNOWN	3
#define D3_MSG_ELEMCODING	4

#ifdef __cplusplus
}
#endif

#endif		/* _D3_SCAN_H */
