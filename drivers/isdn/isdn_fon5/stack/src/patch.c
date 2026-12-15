/*-------------------------------------------------------------------------------------*\
 *
 * $Id: patch.c 1.59 2006/02/16 18:00:41Z strevisany Exp $
 *
 * $Log: patch.c $
 * Revision 1.59  2006/02/16 18:00:41Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.58  2004/02/10 12:28:39Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.57  2003/08/01 07:46:34Z  mpommerenke
 * Revision 1.56  2003/08/01 07:27:28Z  mpommerenke
 * BlackFin Compiler Fehler work around
 * Revision 1.55  2001/11/13 13:38:14Z  NPansch
 * - NP: ATMVPI-default von 130 auf 1 ge‰ndert (Standard nach U-R2)
 * Revision 1.54  2001/06/18 14:38:03Z  NPansch
 * - NP: ATM default ge‰ndert: VPI/VCI auf 130/32
 * Revision 1.53  2001/06/08 13:46:51Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr mˆglich
 * Revision 1.52  2001/06/07 07:41:10Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.51  2001/06/01 13:52:13Z  NPansch
 * - NP: Korrektur f¸r echte 16-Bit ATM-Patchvalues
 * Revision 1.50  2001/05/31 11:41:12Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.49  2001/05/22 11:02:33Z  mplein
 * -MP: Patchen von 16-Bitwerten ermˆglichn (Format: \xabcd)
 * Revision 1.48  2001/05/16 15:58:43Z  mplein
 * -MP: Kommentarfehler
 * Revision 1.47  2001/05/16 15:46:49Z  mplein
 * -MP: ATM-Default-Parameter als Patchvalue
 * Revision 1.46  2001/05/16 13:37:37Z  mplein
 * -MP: MacAdr f¸r PPPoE wird jetzt per Patchvalue ermittelt
 * Revision 1.45  2001/03/14 10:21:21Z  MPommerenke
 * Revision 1.44  2001/02/01 10:23:56Z  HJOrtmann
 * - HOJ/ST: CallProc nur erstes Mal nach RemoteWakeup
 * Revision 1.43  2000/08/24 08:13:21Z  HJOrtmann
 * - HJO: DebugTreiber im Default doch ohne Queueausgaben
 * Revision 1.42  2000/08/02 07:57:01Z  HJOrtmann
 * - HJO: CallProceeding senden (patchbar, default=ja)
 * Revision 1.41  2000/07/10 14:22:54Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.40  2000/05/26 13:59:56Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterst¸tzung
 * Revision 1.39  2000/04/13 12:17:53Z  HJOrtmann
 * Revision 1.38  2000/02/08 14:13:37Z  HJOrtmann
 * - HJO/ST: D2_ON Timer konfigurierbar - default: 3min
 * Revision 1.37  2000/02/02 14:47:42Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.36  1999/12/22 10:52:35Z  HJOrtmann
 * - HJO: DebugTreiber per Default mit QUEUE_Output
 * Revision 1.35  1999/10/08 09:54:57Z  HJOrtmann
 * - HJO/NP: kein strcmp auf NULL
 * Revision 1.34  1999/09/30 14:15:59Z  MPommerenke
 * - MaPom/Sven: strcmp->_fstrcmp
 * Revision 1.33  1999/09/30 09:06:22Z  HJOrtmann
 * - HJO: MAP_OUTPUT korrigiert
 * Revision 1.32  1999/09/30 06:58:21Z  MPommerenke
 * - MaPom: Ctrl->Ctlr
 * Revision 1.31  1999/09/10 14:12:02Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.30  1999/07/02 13:29:22Z  HJOrtmann
 * - HJO: Ressourcenfreigabe
 * Revision 1.29  1999/07/01 08:32:10  HJOrtmann
 * - HJO: Kosmetik
 * Revision 1.28  1999/06/15 12:35:14  MPommerenke
 * - MaPom/Mario: PatchGSM auch bei AT_C
 * Revision 1.27  1999/06/11 12:09:55  MPommerenke
 * - Sven/MaPom: System/Fritz
 * Revision 1.26  1999/06/11 09:41:12  MPommerenke
 * - MaPom/Diego: SetupStrdup() korrigiert
 * Revision 1.25  1999/06/11 09:21:14  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.24  1999/06/08 12:43:59  HJOrtmann
 * - HJO/MaPom: AT_C macht GSM
 * Revision 1.23  1999/06/07 16:34:05  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.22  1999/06/04 10:21:07  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.21  1999/06/01 13:53:14  HJOrtmann
 * - HJO: Syntax
 * Revision 1.20  1999/06/01 12:43:09  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.19  1999/03/09 09:01:21  HJOrtmann
 * - HJO: DEBUGs im Default ohne Mapperausgabe
 * Revision 1.18  1999/03/02 13:02:12  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.17  1998/08/19 15:04:31  DFriedel
 * - Diego: Syntax
 * Revision 1.16  1998/08/19 15:05:01  HJOrtmann
 * - MaPom/MBahr: Sounds konfigurieren (nur VCOMM)
 * Revision 1.15  1998/07/23 10:06:36  HJOrtmann
 * - HJO: RemoveTEI jetzt draussen ...
 * Revision 1.14  1998/07/22 11:53:22  HJOrtmann
 * - HJO: PatchValue RemoveTEI ¸berfl¸ssig geworden
 * Revision 1.13  1998/04/02 11:32:56  HJOrtmann
 * - HJO: ab sofort KEINE automatische Erkennung ausgehender Rufe GSM
 *        (nur noch durch Anh‰ngen von 'm' oder umkonfigurieren)
 * Revision 1.12  1998/02/23 12:41:52  HJOrtmann
 * - HJO: Syntax f¸r DEBUG
 * Revision 1.11  1997/12/19 11:41:29  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.10  1997/12/16 12:12:11  HJOrtmann
 * - HJO: DN1-->DN (USA only)
 * Revision 1.9  1997/11/25 09:07:39  HJOrtmann
 * - HJO: AutoCompress default auf aus !
 * Revision 1.8  1997/10/01 16:39:39  hjortmann
 * - HJO/AK: FaxPoll2 eingef¸hrt
 * Revision 1.7  1997/04/24 10:08:27  HJORTMANN
 * - HJO: Zeichen vor dem ':' weglesen
 * Revision 1.6  1997/03/27 09:29:59  HJORTMANN
 * - HJO: Patchwerte jetzt in patch.c
 * Revision 1.5  1997/03/14 14:48:55  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.4  1997/02/20 17:03:24  DFRIEDEL
 * - Diego: CA_PRINTF raus bei NDEBUG
 * Revision 1.3  1997/02/19 13:32:36  DFRIEDEL
 * - Diego: defined (GSM) eingefÅhrt
 * Revision 1.2  1997/02/14 11:54:59  HJORTMANN
 * - HJO: CallWaiting Feature f¸r Stocki patchbar (solange nicht ok)
 * Revision 1.1  1997/02/14 11:01:12  HJORTMANN
 * Initial revision
 *
\*-------------------------------------------------------------------------------------*/
#include "basetype.h"
#include "lower.h"
#include "dconsts.h"
#include "patch.h"
#include "debug.h"

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
/*--- #define DEBUG_PATCH ---*/
/*--- #define DEBUG_GET ---*/
/*--- #define DEBUG_INIT ---*/
#endif /*--- #if !defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _patch_values  PatchValues[D_MAXCHANNEL][MAX_PATCH_VALUES];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned int Init_PatchValue(unsigned int Controller, unsigned int Index, char *Name, unsigned int Length) {
    unsigned int Count;
#if defined(DEBUG_INIT)
    CA_PRINTF("\nInit_PatchValue(Ctlr:%d, Idx:%d, '%s' len=%d)\n", Controller, Index, Name, Length);
#endif /*--- #if defined(DEBUG_INIT) ---*/
    if(Name[0] != '[') {
#if defined(DEBUG_INIT)
        CA_PRINTF("\ninvallid Name string");
#endif /*--- #if defined(DEBUG_INIT) ---*/
        return 1;
    }
    Name++; Length -= 1;

    assert(Length <= MAX_PATCH_VALUE_NAME);
    PatchValues[Controller][Index].Length = Length;

    memcpy(PatchValues[Controller][Index].Name, Name, PatchValues[Controller][Index].Length);
    for(Count = 0 ; Count < PatchValues[Controller][Index].Length ; Count++) {
        if(Name[Count] == '=')
            break;
    }
    assert(Count < PatchValues[Controller][Index].Length);

    PatchValues[Controller][Index].PatchPos = Count + 1;
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void InitialisePatchValues (void) {
    unsigned int Count;
#define INIT(index, str) Init_PatchValue(Count, (index), (str), sizeof((str)))

    memset (PatchValues, 0, sizeof(PatchValues));

    Count = 0; /*--- CtlrNr nur in Controller 0 ---*/
    INIT(PATCH_CONTROLLER_INDEX, "[CtlrNr=\x00]");

    /*---------------------------------------------------------------------------------*\
        controller abh‰ngige patchstrings
    \*---------------------------------------------------------------------------------*/
    for(Count = 0 ; Count < D_MAXCHANNEL ; Count++) {

#      if defined (USA)
        INIT(PATCH_DN_INDEX, "[DN=\x00""0000000000000000000000000000000]");
        INIT(PATCH_SPID_INDEX, "[SPID=\x00""0000000000000000000000000000000]");
        INIT(PATCH_DN2_INDEX, "[DN2=\x00""0000000000000000000000000000000]");
        INIT(PATCH_SPID2_INDEX, "[SPID2=\x00""0000000000000000000000000000000]");
#      endif

#      if defined(T1)
        INIT(PATCH_P2P_INDEX, "[P2P=\x01]");
        INIT(PATCH_TEI_INDEX, "[TEI=\x00]");
#      else
        INIT(PATCH_P2P_INDEX, "[P2P=\x00]");
        INIT(PATCH_TEI_INDEX, "[TEI=\x7F]");
#      endif
        INIT(PATCH_FV2_INDEX, "[FV2=\x00]");
#      if defined (ATM)
        INIT(PATCH_ATMVCC_INDEX, "[ATMVCC=\x00\x01]");
        INIT(PATCH_ATMVPI_INDEX, "[ATMVPI=\x00\x01]");
        INIT(PATCH_ATMVCI_INDEX, "[ATMVCI=\x00\x20]");
        INIT(PATCH_DSLCONTROLLER_INDEX, "[DSLCTRL=\x01]");
#      endif /* defined (ATM) */
#      if !defined(NO_BCHANNEL)
        INIT(PATCH_X75_T1_INDEX, "[X75_T1=\x01]");
        INIT(PATCH_X75_N2_INDEX, "[X75_N2=\x0A]");
#      endif
        INIT(PATCH_PROTOCOL_INDEX, "[PROTOCOL=\x00]");
        INIT(PATCH_CWENABLE_INDEX, "[CWEnable=\x01]");
        INIT(PATCH_DEV_INDEX, "[DeV=3.00]");
#      if defined (GSM)
#      if defined(MOBILE) || defined(AT_C)
        INIT(PATCH_GSM_INDEX, "[GSM=1]");
#      else
        INIT(PATCH_GSM_INDEX, "[GSM=0]");
#      endif
        INIT(PATCH_IRDA_INDEX, "[Irda=\x00]");
        INIT(PATCH_GSMTABLE_INDEX, "[GSMTable=0]");
        INIT(PATCH_GSM_T1_INDEX, "[GSM_T1=\x06]");
        INIT(PATCH_GSM_N2_INDEX, "[GSM_N2=\x04]");
#      endif
#      if (!defined(NDEBUG))
        INIT(PATCH_MAP_OUTPUT_INDEX, "[MAP_OUTPUT=\x00]");
        INIT(PATCH_QUEUE_OUTPUT_INDEX, "[QUEUE_OUTPUT=\x00]");
#      endif
#      if defined (AUTOFRAME)
        INIT(PATCH_AUTOFRAME_INDEX, "[AutoFrame=\x00]");
#      endif
#      if defined(COMPRESSION)
        INIT(PATCH_AUTOCOMPRESS_INDEX, "[AutoCompress=\x00]");
#      endif
#      if defined(FAX)
        INIT(PATCH_FAXPOLL2_INDEX, "[FAXPOLL2=\x00]");
#      endif
#      if defined(VCOMM)
        INIT(PATCH_SOUNDCONFIG_INDEX, "[SoundConfig=\x0C]");
#      endif
        INIT(PATCH_D2_ON_TIMER, "[D2OnTimer=\xB4]");
    }
#undef INIT
    /*---------------------------------------------------------------------------------*\
        Controller unabh‰ngige Patchstrings
    \*---------------------------------------------------------------------------------*/
#define INIT(Controller, index, str) Init_PatchValue((Controller), (index), (str), sizeof((str)))

        INIT(0, PATCH_ULAW_INDEX, "[u_Law=\x00]");
#if defined(C1BT)
        INIT(0, PATCH_BT_ADDR, "[BTAddr=12345678ABCD]");
#endif /*--- #if defined(C1BT) ---*/



#undef INIT
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static char __far *GetPair (char __far *p, char __far **key, char __far **value, unsigned int *len) {

    *key   = 0;
    *value = 0;
    *len   = 0;

    if (p != NULL) {
        while (*p != '\0') {
            /*----- öberlesen bis zum ersten ':' -----*/
            if (*p == ':') {
                *key = p;
                while (*p != '\0') p++;
                *value = ++p;
                while (*p != '\0') {
                    p++;
                    (*len)++;
                }
                (*len)++;
                return ++p;
            }
            p++;
        }
        return NULL;
    }
    return NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned c2v (char c) {
    if (c >= '0' && c <= '9') return (unsigned)(c - '0');
    if (c >= 'a' && c <= 'f') return (unsigned)(c - 'a') + 10;
    if (c >= 'A' && c <= 'F') return (unsigned)(c - 'A') + 10;
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetupPatchValues (char __far *p) {

    char __far *tok, __far *value;
    unsigned int  valueLen;
    unsigned int  Controller;
    unsigned char *patchLoc;
    unsigned int  Count;

#if defined(DEBUG_PATCH)
    char          *Name;
    CA_PRINTF("SetupPatchValues: ");
#endif /*--- #if defined(DEBUG_PATCH) ---*/
    InitialisePatchValues();

    /*---------------------------------------------------------------------------------*\
    \*---------------------------------------------------------------------------------*/
    do {
        Controller = (unsigned int)*(PatchValues[0][0].Name + PatchValues[0][0].PatchPos);

        if(Controller >= D_MAXCHANNEL) {
#if defined(DEBUG_PATCH)
            CA_PRINTF ("Invallid Contrller %d, set to 0\n", Controller);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
            Controller = 0;
        }

        p = GetPair (p, &tok, &value, &valueLen);
#if defined(DEBUG_PATCH)
        CA_PRINTF("Controller=%d, GetPair: tok=%s values=%s valuesLen=%d\n", Controller, tok, value, valueLen);
#endif /*--- #if defined(DEBUG_PATCH) ---*/

        if(tok) {
            char __far *_tok = tok + 1;

            /*--- CtlrNr fest auf 'Controller 0' bearbeiten ---*/
            if(!_fstrcmp(_tok, "CtlrNr")) {
#if defined(DEBUG_PATCH)
                CA_PRINTF ("Set Contrller to 0\n");
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                Controller = 0;
            }

            for(Count = 0 ; Count < MAX_PATCH_VALUES ; Count++) {
                if(PatchValues[Controller][Count].PatchPos == 0)
                    continue;
                if(_fmemcmp(PatchValues[Controller][Count].Name, _tok, PatchValues[Controller][Count].PatchPos - 1) == 0)
                    break;
            }
            if(Count == MAX_PATCH_VALUES) {
#if defined(DEBUG_PATCH)
                CA_PRINTF ("Token %s not found\n", tok);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                continue;
            }

            /*-------------------------------------------------------------------------*\
                Eintrag ist gefunden
            \*-------------------------------------------------------------------------*/
#if defined(DEBUG_PATCH)
            Name = PatchValues[Controller][Count].Name;
            CA_PRINTF ("Found %s ", Name);
#endif /*--- #if defined(DEBUG_PATCH) ---*/

            /*--- in Count steht jetzt der Index des zu patchenden eintrags ---*/
            patchLoc = (unsigned char *)PatchValues[Controller][Count].Name + PatchValues[Controller][Count].PatchPos;

            if (*value == '\\') {
                switch (*(value + 1)) {
                    case 'x':
                    case 'X':   /*----- hexvalue -----*/
                        *patchLoc = (char) (c2v(*(value + 2)) * 16 + c2v(*(value + 3)));
                        if (value[4] != '\0') {
                            *(patchLoc + 1) = (char) (c2v(*(value + 4)) * 16 + c2v(*(value + 5)));
#if defined(DEBUG_PATCH)
                            CA_PRINTF ("Set %s=0x%02x%02x ", Name, (unsigned)*patchLoc, (unsigned)*(patchLoc + 1));
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                        }
#if defined(DEBUG_PATCH)
                        else
                        CA_PRINTF ("Set %s=0x%02x ", Name, (unsigned)*patchLoc);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                        break;
                    case '0':   /*----- octalvalue -----*/
                    case '1':
                        *patchLoc = (char) (c2v(*(value + 1)) * 64 + c2v(*(value + 2)) * 8 + c2v(*(value + 3)));
#if defined(DEBUG_PATCH)
                        CA_PRINTF ("Set %s=0x%02x ", Name, (unsigned)*patchLoc);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                        break;
                    default:    /*----- string, der mit \ anfÑngt -----*/
#if defined(DEBUG_PATCH)
                        CA_PRINTF ("Set %s=\"", Name);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                        while (*patchLoc != ']' && valueLen-- > 0) {
#if defined(DEBUG_PATCH)
                            CA_PRINTF ("%c", *value);
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                            *patchLoc++ = *value++;
                        }
#if defined(DEBUG_PATCH)
                        CA_PRINTF ("%c", '"');
#endif /*--- #if defined(DEBUG_PATCH) ---*/
                }
            } else {
                while (*patchLoc != ']' && valueLen-- > 0) {
                    *patchLoc++ = *value++;
                }
            }
        }
    } while(p);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG) || defined(BLKFN)   /*--- wegen Compiler Fehler ---*/
char *GET_PATCH_VALUE(unsigned int Controller, unsigned int index) {
    char *Pos;
    Pos = PatchValues[Controller][index].Name + PatchValues[Controller][index].PatchPos;
#if defined(DEBUG_GET)
    CA_PRINTF("GET_PATCH_VALUE: patch='%s' Pos=%u Value='%x'\n",
        PatchValues[Controller][index].Name,
        PatchValues[Controller][index].PatchPos,
        (unsigned int)*Pos
    );
#endif /*--- #if defined(DEBUG_GET) ---*/
    return Pos;
}
#endif /*--- #if !defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void Patch_ResetAllRessourcen (void) {
}
#endif
