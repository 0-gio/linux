/*---------------------------------------------------------------------------*\

 * $Id: patch.h 1.48 2006/02/16 18:00:41Z strevisany Exp $

 * $Log: patch.h $
 * Revision 1.48  2006/02/16 18:00:41Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.47  2003/08/01 07:46:35Z  mpommerenke
 * Revision 1.46  2003/08/01 07:27:29Z  mpommerenke
 * BlackFin Compiler Fehler work around
 * Revision 1.45  2001/06/08 13:46:51Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr mˆglich
 * Revision 1.44  2001/06/07 07:41:10Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.43  2001/05/31 11:41:13Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.42  2001/05/16 15:46:50Z  mplein
 * -MP: ATM-Default-Parameter als Patchvalue
 * Revision 1.41  2001/05/16 13:37:38Z  mplein
 * -MP: MacAdr f¸r PPPoE wird jetzt per Patchvalue ermittelt
 * Revision 1.40  2001/03/14 10:21:21Z  MPommerenke
 * Revision 1.39  2001/02/01 10:23:56Z  HJOrtmann
 * - HOJ/ST: CallProc nur erstes Mal nach RemoteWakeup
 * Revision 1.38  2000/08/02 07:57:01Z  HJOrtmann
 * - HJO: CallProceeding senden (patchbar, default=ja)
 * Revision 1.37  2000/05/26 13:59:57Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterst¸tzung
 * Revision 1.36  2000/02/08 14:13:38Z  HJOrtmann
 * - HJO/ST: D2_ON Timer konfigurierbar - default: 3min
 * Revision 1.35  1999/09/10 14:12:02Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.34  1999/07/02 13:29:22Z  HJOrtmann
 * - HJO: Ressourcenfreigabe
 * Revision 1.33  1999/06/15 12:35:14  MPommerenke
 * - MaPom/Mario: PatchGSM auch bei AT_C
 * Revision 1.32  1999/06/09 14:35:35  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.31  1999/06/01 12:43:09  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.30  1999/03/01 16:36:54  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.29  1998/08/20 14:41:18  DFriedel
 *  - Diego/HJO/MaPom: Sound_Patch immer drin
 * Revision 1.28  1998/08/19 15:05:01  HJOrtmann
 * - MaPom/MBahr: Sounds konfigurieren (nur VCOMM)
 * Revision 1.27  1998/07/22 11:53:23  HJOrtmann
 * - HJO: PatchValue RemoveTEI ¸berfl¸ssig geworden
 * Revision 1.26  1998/04/02 11:32:56  HJOrtmann
 * - HJO: ab sofort KEINE automatische Erkennung ausgehender Rufe GSM
 *        (nur noch durch Anh‰ngen von 'm' oder umkonfigurieren)
 * Revision 1.25  1997/10/01 16:39:41  hjortmann
 * - HJO/AK: FaxPoll2 eingef¸hrt
 * Revision 1.24  1997/03/27 09:30:13  HJORTMANN
 * - HJO: Patchwerte jetzt in patch.c
 * Revision 1.23  1997/03/14 14:48:56  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.22  1997/03/11 12:36:03  HJORTMANN
 * Revision 1.21  1997/03/11 11:27:40  HJORTMANN
 * - HJO: wieder mal patch ‰ndern
 * Revision 1.20  1997/03/05 14:45:41  HJORTMANN
 * - HJO: Padding nîtig
 * Revision 1.19  1997/02/14 11:55:02  HJORTMANN
 * - HJO: CallWaiting Feature f¸r Stocki patchbar (solange nicht ok)
 * Revision 1.18  1997/02/12 16:30:49  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.17  1996/11/22 13:22:25  HJORTMANN
 * - HJO: X.75 Parameter abhÑngig von der Ebene1 patchbar setzen (wg. GSM)
 * Revision 1.16  1996/11/14 14:01:13  HJORTMANN
 * - HJO: Compression z.Z. Åber externes #define (/D...)
 * Revision 1.15  1996/11/01 13:02:36  HJORTMANN
 * - HJO: Lieferung Datev 3.04-06 (ohne AutoCompress)
 * Revision 1.14  1996/10/30 18:44:02  HJORTMANN
 * - HJO: AutoCompress default aktiviert, T1 Anpassungen
 * Revision 1.13  1996/09/18 13:20:30  HJORTMANN
 * - HJO: Datev nicht doppelt anlegen
 * Revision 1.12  1996/09/17 10:25:49  HJORTMANN
 * - HJO/MaPom : Integration GSM (M1 Festnetz) erster Schritt
 * Revision 1.11  1996/08/01 12:36:14  DFRIEDEL
 * - Diego: Anpassung patches wg. Verschiebung USA
 * Revision 1.10  1996/07/30 15:23:45  HJORTMANN
 * - HJO/MP: Bei Deaktivieren der Ebene 1 wird die TEI nur konfigurierbar
 *           entfernt (empfohlen von Zulassung DÑnemark)
 * Revision 1.9  1996/07/26 22:44:20  DFRIEDEL
 * - Diego: Anpassung USA Ausrichtung
 * Revision 1.8  1996/07/26 13:02:13  DFRIEDEL
 * - Diego: Padding wg. SPID-Patches eingefÅhrt
 *          ÅberprÅft fÅr DSS1/B1CBASE/RELEASE USA/B1CBASE/DEBUG/RELEASE
 * Revision 1.7  1996/07/25 22:17:44  DFRIEDEL
 * - Diego: Integration USA, Patch-Values DN, SPID, DN2 und SPID2
 * Revision 1.6  1996/07/05 16:42:54  HJORTMANN
 * - HJO: Compression per Default patchbar
 * Revision 1.5  1996/05/29 08:41:57  HJORTMANN
 * - HJO: Patchstrings dÅrfen kein '-' beinhalten
 * Revision 1.4  1996/05/28 14:29:54  HJORTMANN
 * - HJO/MP: T1/N2 fÅr X.75 (B-Kanal) patchbar machen
 * Revision 1.3  1996/04/30 10:22:09  HJORTMANN
 * -HJO: je nach padding des transputer configurators... :-(
 * Revision 1.2  1996/04/29 14:49:05  HJORTMANN
 * Queue Output patchbar in !NDEBUG Version
 * Revision 1.1  1996/03/08 16:22:05  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef PATCH_INC
#define PATCH_INC

#ifdef __cplusplus
extern "C" {
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define PATCH_CONTROLLER_INDEX          0
#define PATCH_DN_INDEX                  1
#define PATCH_SPID_INDEX                2
#define PATCH_DN2_INDEX                 3
#define PATCH_SPID2_INDEX               4
#define PATCH_P2P_INDEX                 5
#define PATCH_TEI_INDEX                 6
#define PATCH_FV2_INDEX                 7
#define PATCH_X75_T1_INDEX              8
#define PATCH_X75_N2_INDEX              9
#define PATCH_PROTOCOL_INDEX            10
#define PATCH_CWENABLE_INDEX            11
#define PATCH_DEV_INDEX                 12
#define PATCH_GSM_INDEX                 13
#define PATCH_IRDA_INDEX                14
#define PATCH_GSMTABLE_INDEX            15
#define PATCH_GSM_T1_INDEX              16
#define PATCH_GSM_N2_INDEX              17
#define PATCH_MAP_OUTPUT_INDEX          18
#define PATCH_QUEUE_OUTPUT_INDEX        19
#define PATCH_AUTOFRAME_INDEX           20
#define PATCH_AUTOCOMPRESS_INDEX        21
#define PATCH_FAXPOLL2_INDEX            22
#define PATCH_SOUNDCONFIG_INDEX         23
#define PATCH_ULAW_INDEX                24
#define PATCH_D2_ON_TIMER               25

#define PATCH_BT_ADDR                   26
#define PATCH_ATMVCC_INDEX              27
#define PATCH_ATMVPI_INDEX              28
#define PATCH_ATMVCI_INDEX              29
#define PATCH_DSLCONTROLLER_INDEX       30

#define MAX_PATCH_VALUES                31

#define MAX_PATCH_VALUE_NAME            50

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _patch_values {
    unsigned int Index;
    unsigned int PatchPos;
    unsigned int Length;
    char Name[MAX_PATCH_VALUE_NAME];
};

extern struct _patch_values  PatchValues[D_MAXCHANNEL][MAX_PATCH_VALUES];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG) || defined(BLKFN)   /*--- wegen Compiler Fehler ---*/
char *GET_PATCH_VALUE(unsigned int Controller, unsigned int index);
#else /*--- #if !defined(NDEBUG) ---*/
#define GET_PATCH_VALUE(Controller, index)      (PatchValues[Controller][index].Name + PatchValues[Controller][index].PatchPos)
#endif /*--- #else ---*/ /*--- #if !defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetupPatchValues (char __far *p);

#if defined(C_PASSIV) && !defined(FRITZX) || defined(__linux__)
void Patch_ResetAllRessourcen (void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PATCH_INC */

