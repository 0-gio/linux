/*---------------------------------------------------------------------------*\

 * $Id: d3_scan.h 1.4 1998/10/06 13:53:59Z HJOrtmann Exp $

 * $Log: d3_scan.h $
 * Revision 1.4  1998/10/06 13:53:59Z  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.3  1996/10/30 18:45:17  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.2  1996/07/09 18:09:09  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.1  1996/03/08 16:22:26  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _D3_SCAN_H
#define _D3_SCAN_H

#include "d3data.h"

#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MAX_ADDRESS_LEN                20
#define MAX_DISPLAY_LEN                40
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
#define D3_MSG_UNKNOWN                  0
#define D3_MSG_ALERT                    1
#define D3_MSG_CALL_SENT                2
#define D3_MSG_SETUP                    3
#define D3_MSG_CONN                     4
#define D3_MSG_SETUP_ACK                5
#define D3_MSG_CONN_ACK                 6
#define D3_MSG_DISC                     7
#define D3_MSG_REL                      8
#define D3_MSG_REL_ACK                  9
#define D3_MSG_INFO                    10
#define D3_MSG_FAC		       11
#define D3_MSG_ANZAHL		       12

/*---------------------------------------------------------------------------*\
 *
 * In diesen Messages vorkommende W-Elemente (Parameter)
 *
 * INTERNE Kodierung, énderungen auch in d3_scan.c !!!
 *
\*---------------------------------------------------------------------------*/
#define W_CAU                           0       /*----- cause -----*/
#define W_CAD                           1       /*----- connected address -----*/
#define W_CHI                           2       /*----- channel identification -----*/
#define W_NSF                           3       /*----- network specific facilities -----*/
#define W_DSP                           4       /*----- display -----*/
#define W_OAD                           5       /*----- origination address -----*/
#define W_DAD                           6       /*----- destination address -----*/
#define W_CIF                           7       /*----- charging information -----*/
#define W_DTE                           8       /*----- date -----*/
#define W_SIN                           9       /*----- service indicator -----*/
#define W_CLS                          10       /*----- status gerufener Teilnehmer -----*/
#define W_ANZAHL                       11

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define W_SPECIAL                       0x80
#define W_SHIFT                         (W_SPECIAL | 0) /* Umschalten des Codeset                    */
#define W_IGNORE                        (W_SPECIAL | 1) /* W-Elementes kann ign. werden              */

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
#define W_HEADERLEN	    2
#define W_CAU_LEN	    (W_HEADERLEN + 2)
#if defined(T1)
#define W_CHI_LEN	    (W_HEADERLEN + 3)
#else
#define W_CHI_LEN	    (W_HEADERLEN + 1)
#endif
#define W_CAD_LEN           (W_HEADERLEN + 1 + MAX_ADDRESS_LEN)
#define W_DAD_LEN           (W_HEADERLEN + 1 + MAX_ADDRESS_LEN)
#define W_OAD_LEN           (W_HEADERLEN + 1 + MAX_ADDRESS_LEN)
#define W_CIF_LEN           (W_HEADERLEN + 1 + 6)
#define W_DTE_LEN           (W_HEADERLEN + 17)
#define W_SIN_LEN           (W_HEADERLEN + 1 + 1)
#define W_CLS_LEN           (W_HEADERLEN + 1)
#define W_FSE_LEN           (W_HEADERLEN + 1 + 1)
#define W_NSF_LEN           (W_HEADERLEN + 3)
#define W_DSP_LEN           (W_HEADERLEN + MAX_DISPLAY_LEN)

#define W_KENNUNG(x)        ((x)[0])
#define W_LEN(x)            ((x)[1])

/*----- Codesatz 0 -----*/
#define W_CAU_Cause(x)      ((x) [W_HEADERLEN + 0])
#define W_CHI_Ident(x)      ((x) [W_HEADERLEN + 0])
#if defined(T1)
#define W_CHI_Channel(x)    ((x) [W_HEADERLEN + 2] & 0x7F)
#else
#define W_CHI_Channel(x)    ((x) [W_HEADERLEN + 0] & 0x03)
#endif
#define W_CHI_Forced(x)     ((x) [W_HEADERLEN + 0] & 0x08)
#define W_CAD_Kind(x)       ((x) [W_HEADERLEN + 0])
#define W_CAD_Info(x)       (&(x) [W_HEADERLEN + 1])
#define W_DAD_Kind(x)       ((x) [W_HEADERLEN + 0])
#define W_DAD_Info(x)       (&(x) [W_HEADERLEN + 1])
#define W_OAD_Kind(x)       ((x) [W_HEADERLEN + 0])
#define W_OAD_Info(x)       (& (x) [W_HEADERLEN + 1])
#define W_NSF_FacCode(x)    ((x) [W_HEADERLEN + 1])
#define W_NSF_Service(x)    ((x) [W_HEADERLEN + 2])

/*----- Codesatz 6 -----*/
#define W_CIF_Kind(x)       ((x) [W_HEADERLEN + 0])
#define W_CIF_Info(x)       (& (x) [W_HEADERLEN + 1])
#define W_DTE_Date(x)       (& (x) [W_HEADERLEN + 0])
#define W_SIN_Service(x)    ((x) [W_HEADERLEN + 0])
#define W_SIN_ServiceAdd(x) ((x) [W_HEADERLEN + 1])
#define W_CLS_Status(x)     ((x) [W_HEADERLEN + 0])
#define W_FSE_Code(x)       ((x) [W_HEADERLEN + 0])
#define W_FSE_Service(x)    ((x) [W_HEADERLEN + 1])

#if W_DAD_LEN != W_OAD_LEN
#error Zu viel optimiert !!!
#else
#define W_AD_LEN            W_DAD_LEN
#define W_AD_Kind(x)        W_DAD_Kind(x)
#define W_AD_Info(x)        W_DAD_Info(x)
#endif

/*---------------------------------------------------------------------------*\
 * globale Datenstruktur, gefÅllt von D3_ScanMsg()
\*---------------------------------------------------------------------------*/
typedef struct {
        int             ProtocollDiscriminator;
        int             CallReference;
        int             MessageTyp;
        BYTE            CAU [W_CAU_LEN];
        BYTE            CHI [W_CHI_LEN];
        BYTE            CAD [W_CAD_LEN];
        BYTE            DAD [W_DAD_LEN];
        BYTE            OAD [W_OAD_LEN];
        BYTE            CIF [W_CIF_LEN];
        BYTE            DTE [W_DTE_LEN];
        BYTE            SIN [W_SIN_LEN];
        BYTE            CLS [W_CLS_LEN];
        BYTE            FSE [W_FSE_LEN];
        BYTE            NSF [W_NSF_LEN];
        BYTE            DSP [W_DSP_LEN];
} D3_MSGDATA;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern D3_MSGDATA   D3_MsgData;
extern D3_INFO      D3_MsgDataCAPIINFO;
extern BYTE         D3_CAU_DEFAULT[W_CAU_LEN];

/*---------------------------------------------------------------------------*\
 * D3_ScanMsg
\*---------------------------------------------------------------------------*/
extern void D3_ScanInit (void);
extern int  D3_MsgScan (const BYTE *Msg, USHORT MsgLen);

#define D3_MSG_MSGTYP		(-2)
#define D3_MSG_IGNORE		(-1)
#define D3_MSG_OK		0
#define D3_MSG_MANDATMISSING	1
#define D3_MSG_MANDATCODING	2
#define D3_MSG_ELEMUNKNOWN	3
#define D3_MSG_ELEMCODING	4
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif		/* _D3_SCAN_H */
