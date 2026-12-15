
#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_scan.h"
#include "d3_etsi_debug.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_SCAN, a, b)

/*---------------------------------------------------------------------------*\
 * alle Info-Elemente durchnumeriert für interne Repräsentation
\*---------------------------------------------------------------------------*/
enum InfoElementIndex_t_ {
    D3N_IE_BEARER_CAPABILITY,
    D3N_IE_CALL_IDENTITY,
    D3N_IE_CALL_STATE,
    D3N_IE_CALLED_PARTY_NUMBER,
    D3N_IE_CALLED_PARTY_SUBADDRESS,
    D3N_IE_CALLING_PARTY_NUMBER,
    D3N_IE_CALLING_PARTY_SUBADDRESS,
    D3N_IE_CAUSE,
    D3N_IE_CHANNEL_IDENTIFICATION,
    D3N_IE_CONNECTED_NUMBER,        /* ETS 300 097-1 */
    D3N_IE_CONNECTED_SUBADDRESS,    /* ETS 300 097-1 */
    D3N_IE_DATE_TIME,
    D3N_IE_DISPLAY,
    D3N_IE_FACILITY,
    D3N_IE_HIGH_LAYER_COMPATIBILITY,
    D3N_IE_KEYPAD_FACILITY,
    D3N_IE_LOW_LAYER_COMPATIBILITY,
    D3N_IE_NOTIFICATION_INDICATOR,
    D3N_IE_PROGRESS_INDICATOR,
    D3N_IE_REDIRECTING_NUMBER,  /* ETS 300 207-1 */
    D3N_IE_REDIRECTION_NUMBER,  /* ETS 300 207-1 */
    D3N_IE_RESTART_INDICATOR,
    D3N_IE_SENDING_COMPLETE,
    D3N_IE_USER_USER,
    /* Anzahl Elemente */
    D3N_IE_ANZAHL_CODESET_0,

    /* unbenutzte aber bekannte Info Elemente */
    D3N_IE_END_TO_END_TRANSIT_DELAY,
    D3N_IE_ESCAPE_FOR_EXTENSION,
    D3N_IE_INFORMATION_RATE,
    D3N_IE_NETWORK_SPECIFIC_FACILITIES,
    D3N_IE_PACKET_LAYER_BINARY_PARAMETERS,
    D3N_IE_PACKET_LAYER_WINDOW_SIZE,
    D3N_IE_PACKET_SIZE,
    D3N_IE_SEGMENTED_MESSAGE,
    D3N_IE_SIGNAL,
    D3N_IE_TRANSIT_DELAY_SELECTION_AND_INDICATION,
    D3N_IE_TRANSIT_NETWORK_SELECTION
};
typedef enum InfoElementIndex_t_ InfoElementIndex_t;

InfoElementType_t UnusedInfoElements[] = {
    /* Single octet info elements */
    IET_MORE_DATA,
    IET_CONGESTION_LEVEL, /* Bit 1-4 = Level */

    /* variable length info elements */
    IET_NETWORK_SPECIFIC_FACILITIES,
    IET_SIGNAL,
    IET_INFORMATION_RATE,
    IET_END_TO_END_TRANSIT_DELAY,
    IET_TRANSIT_DELAY_SELECTION_AND_INDICATION,
    IET_PACKET_LAYER_BINARY_PARAMETERS,
    IET_PACKET_LAYER_WINDOW_SIZE,
    IET_PACKET_SIZE,

    IET_TRANSIT_NETWORK_SELECTION,
    IET_ESCAPE_FOR_EXTENSION,
    /* Segmented Message entspricht dem Wert Null, hier wird Null als Ende der Tabelle benutzt */
    /* IET_SEGMENTED_MESSAGE, */
    0
};

#define IeBitmask(IE)   ( ((unsigned long)1) << IE )
/*---------------------------------------------------------------------------*\
 * Info Elemente für Bitmaske
\*---------------------------------------------------------------------------*/
#define IEB_BC                  IeBitmask(  D3N_IE_BEARER_CAPABILITY )
#define IEB_CALL_ID             IeBitmask(  D3N_IE_CALL_IDENTITY )
#define IEB_CALL_STATE          IeBitmask(  D3N_IE_CALL_STATE )
#define IEB_CALLED              IeBitmask(  D3N_IE_CALLED_PARTY_NUMBER )
#define IEB_CALLED_SUB          IeBitmask(  D3N_IE_CALLED_PARTY_SUBADDRESS )
#define IEB_CALLING             IeBitmask(  D3N_IE_CALLING_PARTY_NUMBER )
#define IEB_CALLING_SUB         IeBitmask(  D3N_IE_CALLING_PARTY_SUBADDRESS )
#define IEB_CAUSE               IeBitmask(  D3N_IE_CAUSE )
#define IEB_CHI                 IeBitmask(  D3N_IE_CHANNEL_IDENTIFICATION )
#define IEB_CONN                IeBitmask(  D3N_IE_CONNECTED_NUMBER )
#define IEB_CONN_SUB            IeBitmask(  D3N_IE_CONNECTED_SUBADDRESS )
#define IEB_DATE                IeBitmask(  D3N_IE_DATE_TIME )
#define IEB_DISP                IeBitmask(  D3N_IE_DISPLAY )
#define IEB_FAC                 IeBitmask(  D3N_IE_FACILITY )
#define IEB_HLC                 IeBitmask(  D3N_IE_HIGH_LAYER_COMPATIBILITY )
#define IEB_KEYPAD              IeBitmask(  D3N_IE_KEYPAD_FACILITY )
#define IEB_LLC                 IeBitmask(  D3N_IE_LOW_LAYER_COMPATIBILITY )
#define IEB_NOT                 IeBitmask(  D3N_IE_NOTIFICATION_INDICATOR )
#define IEB_PRO                 IeBitmask(  D3N_IE_PROGRESS_INDICATOR )
#define IEB_REDIRECTING         IeBitmask(  D3N_IE_REDIRECTING_NUMBER )
#define IEB_REDIRECTION         IeBitmask(  D3N_IE_REDIRECTION_NUMBER )
#define IEB_REST                IeBitmask(  D3N_IE_RESTART_INDICATOR )
#define IEB_SEND_COMP           IeBitmask(  D3N_IE_SENDING_COMPLETE )
#define IEB_UU                  IeBitmask(  D3N_IE_USER_USER )

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct D3NMSGINFO {
    MessageType_t   MessageType;            /* ETSI MessageType Kodierung */
    //MessageIndex_t  MessageIndex;           /* interne Repräsentation */
    unsigned long   MandatoryElements;      /* Bitmaske der Pflicht Elemente */
    unsigned long   OptionalElements;       /* Bitmaske der optionalen Elemente */
};
/*---------------------------------------------------------------------------*\
 * Beschreibung der relevanten MsgTypes mit mandant/opt. Info-Elementen
 * Reihenfolge muß exakt MessageIndex_t entsprechen !!
\*---------------------------------------------------------------------------*/
static struct D3NMSGINFO D3NMsgInfo[D3N_MSG_ANZAHL] =	 {
    { MT_ALERTING           , 0, IEB_CHI | IEB_FAC | IEB_PRO | IEB_UU | IEB_REDIRECTION },
    { MT_CALL_PROCEEDING    , 0, IEB_CHI | IEB_PRO /*| IEB_FAC?*/ },
    { MT_CONNECT            , 0, IEB_CHI | IEB_FAC | IEB_PRO | IEB_LLC | IEB_UU | IEB_CONN | IEB_CONN_SUB | IEB_REDIRECTION },
    { MT_CONNECT_ACKNOWLEDGE, 0, IEB_PRO/*?*/ /*| IEB_FAC?*/ },
    { MT_DISCONNECT         , IEB_CAUSE, IEB_FAC | IEB_PRO | IEB_UU },
    { MT_FACILITY           , IEB_FAC, IEB_CALLED | IEB_CALLED_SUB | IEB_DISP },
    { MT_HOLD               , 0, IEB_DISP } ,
    { MT_HOLD_ACKNOWLEDGE   , 0, IEB_DISP } ,           /* nur Network-to-user Richtung */
    { MT_HOLD_REJECT        , IEB_CAUSE, IEB_DISP } ,   /* nur Network-to-user Richtung */
    { MT_INFORMATION        , 0, IEB_SEND_COMP | IEB_KEYPAD | IEB_CALLED /*| IEB_FAC?*/ | IEB_REDIRECTION },
    { MT_NOTIFY             , IEB_NOT, 0},
    { MT_PROGRESS           , IEB_PRO, IEB_CAUSE /*| IEB_FAC?*/ },
    { MT_RELEASE            , 0, IEB_CAUSE | IEB_FAC | IEB_UU },
    { MT_RELEASE_COMPLETE   , 0, IEB_CAUSE | IEB_FAC | IEB_UU },
    { MT_RESTART            , IEB_REST, IEB_REST | IEB_CHI} ,
    { MT_RESTART_ACKNOWLEDGE, 0, 0 } ,
    { MT_RESUME             , 0, IEB_CALL_ID } ,
    { MT_RESUME_ACKNOWLEDGE , IEB_CHI, IEB_DISP } ,     /* nur Network-to-user Richtung */
    { MT_RESUME_REJECT      , IEB_CAUSE, IEB_DISP } ,   /* nur Network-to-user Richtung */
    { MT_RETRIEVE           , 0, IEB_CHI | IEB_DISP } ,
    { MT_RETRIEVE_ACKNOWLEDGE,0, IEB_CHI | IEB_DISP } , /* nur Network-to-user Richtung */
    { MT_RETRIEVE_REJECT    , IEB_CAUSE, IEB_DISP } ,   /* nur Network-to-user Richtung */
    { MT_SETUP              , IEB_BC, IEB_SEND_COMP | IEB_CHI | IEB_FAC | IEB_PRO | IEB_KEYPAD | IEB_CALLING | IEB_CALLING_SUB | IEB_CALLED | IEB_CALLED_SUB | IEB_LLC | IEB_HLC | IEB_UU | IEB_REDIRECTING },
    { MT_SETUP_ACKNOWLEDGE  , 0, IEB_CHI | IEB_PRO /*| IEB_FAC?*/ },
    { MT_STATUS             , IEB_CAUSE | IEB_CALL_STATE, 0 },
    { MT_STATUS_ENQUIRY     , 0, 0 },
    { MT_SUSPEND            , 0, IEB_CALL_ID } ,
    { MT_SUSPEND_ACKNOWLEDGE, 0, IEB_DISP } ,           /* nur Network-to-user Richtung */
    { MT_SUSPEND_REJECT     , IEB_CAUSE, IEB_DISP } ,   /* nur Network-to-user Richtung */
    { MT_USER_INFORMATION   , IEB_UU, 0}
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct D3NIEINFO {
    InfoElementType_t   InfoElementType;    /* ETSI InfoElementType Kodierung */
    InfoElementIndex_t  InfoElementIndex;   /* interne Repräsentation */
    unsigned            Offset;             /* Offset in D3N_MSGDATA Struktur */
    unsigned            MaxLength;          /* maximale Länge des InfoElements */
    unsigned            (*Check)(unsigned char *); /* Checkfunktion */
};

static struct D3NIEINFO D3NIeInfo[D3N_IE_ANZAHL_CODESET_0] = {
    { IET_BEARER_CAPABILITY,        D3N_IE_BEARER_CAPABILITY,        (unsigned)((D3N_MSGDATA *)0)->BC,            IE_BC_LEN,          CheckBC          },
    { IET_CALL_IDENTITY,            D3N_IE_CALL_IDENTITY,            (unsigned)((D3N_MSGDATA *)0)->CALL_ID,       IE_CALL_ID_LEN,     CheckCALL_ID     },
    { IET_CALL_STATE,               D3N_IE_CALL_STATE,               (unsigned)((D3N_MSGDATA *)0)->CALL_STATE,    IE_CALL_STATE_LEN,  CheckCALL_STATE  },
    { IET_CALLED_PARTY_NUMBER,      D3N_IE_CALLED_PARTY_NUMBER,      (unsigned)((D3N_MSGDATA *)0)->CALLED,        IE_CALLED_LEN,      CheckCALLED      },
    { IET_CALLED_PARTY_SUBADDRESS,  D3N_IE_CALLED_PARTY_SUBADDRESS,  (unsigned)((D3N_MSGDATA *)0)->CALLED_SUB,    IE_CALLED_SUB_LEN,  CheckSUBADDRESS  },
    { IET_CALLING_PARTY_NUMBER,     D3N_IE_CALLING_PARTY_NUMBER,     (unsigned)((D3N_MSGDATA *)0)->CALLING2,      IE_CALLING_LEN,     CheckCALLING     },
    { IET_CALLING_PARTY_SUBADDRESS, D3N_IE_CALLING_PARTY_SUBADDRESS, (unsigned)((D3N_MSGDATA *)0)->CALLING_SUB,   IE_CALLING_SUB_LEN, CheckSUBADDRESS  },
    { IET_CAUSE,                    D3N_IE_CAUSE,                    (unsigned)((D3N_MSGDATA *)0)->CAUSE2,        IE_CAUSE_LEN,       CheckCAUSE       },
    { IET_CHANNEL_IDENTIFICATION,   D3N_IE_CHANNEL_IDENTIFICATION,   (unsigned)((D3N_MSGDATA *)0)->CHI,           IE_CHI_LEN,         CheckCHI         },
    { IET_CONNECTED_NUMBER,         D3N_IE_CONNECTED_NUMBER,         (unsigned)((D3N_MSGDATA *)0)->CONN,          IE_CONN_LEN,        CheckCONN        },
    { IET_CONNECTED_SUBADDRESS,     D3N_IE_CONNECTED_SUBADDRESS,     (unsigned)((D3N_MSGDATA *)0)->CONN_SUB,      IE_CONN_SUB_LEN,    CheckSUBADDRESS  },
    { IET_DATE_TIME,                D3N_IE_DATE_TIME,                (unsigned)((D3N_MSGDATA *)0)->DATE,          IE_DATE_LEN,        CheckDATE        },
    { IET_DISPLAY,                  D3N_IE_DISPLAY,                  (unsigned)((D3N_MSGDATA *)0)->DISP,          IE_DISP_LEN,        CheckDISP        },
    { IET_FACILITY,                 D3N_IE_FACILITY,                 (unsigned)((D3N_MSGDATA *)0)->FAC,           IE_FAC_LEN,         CheckFAC         },
    { IET_HIGH_LAYER_COMPATIBILITY, D3N_IE_HIGH_LAYER_COMPATIBILITY, (unsigned)((D3N_MSGDATA *)0)->HLC,           IE_HLC_LEN,         CheckHLC         },
    { IET_KEYPAD_FACILITY,          D3N_IE_KEYPAD_FACILITY,          (unsigned)((D3N_MSGDATA *)0)->KEYPAD,        IE_KEYPAD_LEN,      CheckKEYPAD      },
    { IET_LOW_LAYER_COMPATIBILITY,  D3N_IE_LOW_LAYER_COMPATIBILITY,  (unsigned)((D3N_MSGDATA *)0)->LLC,           IE_LLC_LEN,         CheckLLC         },
    { IET_NOTIFICATION_INDICATOR,   D3N_IE_NOTIFICATION_INDICATOR,   (unsigned)((D3N_MSGDATA *)0)->NOT,           IE_NOT_LEN,         CheckNOT         },
    { IET_PROGRESS_INDICATOR,       D3N_IE_PROGRESS_INDICATOR,       (unsigned)((D3N_MSGDATA *)0)->PRO,           IE_PRO_LEN,         CheckPRO         },
    { IET_REDIRECTING_NUMBER,       D3N_IE_REDIRECTING_NUMBER,       (unsigned)((D3N_MSGDATA *)0)->REDIRECTING,   IE_REDIRECTING_LEN, CheckREDIRECTING },
    { IET_REDIRECTION_NUMBER,       D3N_IE_REDIRECTION_NUMBER,       (unsigned)((D3N_MSGDATA *)0)->REDIRECTION,   IE_REDIRECTION_LEN, CheckREDIRECTION },
    { IET_RESTART_INDICATOR,        D3N_IE_RESTART_INDICATOR,        (unsigned)((D3N_MSGDATA *)0)->REST,          IE_REST_LEN,        CheckREST        },
    { IET_SENDING_COMPLETE,         D3N_IE_SENDING_COMPLETE,         (unsigned)((D3N_MSGDATA *)0)->SEND_COMP,     IE_SEND_COMP_LEN,   CheckSEND_COMP   },
    { IET_USER_USER,                D3N_IE_USER_USER,                (unsigned)((D3N_MSGDATA *)0)->UU,            IE_UU_LEN,          CheckUU          }
};

typedef struct D3N_CodesetData_t_ {
    struct D3NIEINFO    *IETable;
    unsigned            IETableSize;
} D3N_CodesetData_t;

/* bei Bedarf können Tabellen für weitere Codesets eingetragen werden */
D3N_CodesetData_t D3NCODESET[8] = {
    {D3NIeInfo, D3N_IE_ANZAHL_CODESET_0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ExtractCauseValue(unsigned char *CAUSE)
{
    if ((CAUSE == 0) || (CAUSE[1] < 2)) return 0;
    if (CAUSE[2] & 0x80) /* extension bit */
        return CAUSE[3] & 0x7F; /* keine recommendation */
    return CAUSE[4] & 0x7F; /* mit recommendation */
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ExtractChannelValue(unsigned char *CHI)
{
    if ((CHI == 0) || (CHI[1] < 1)) return 0;
    return CHI[2] & 0x03;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_ChannelUsage_t ExtractChannelUsage(BYTE *CHI)
{
    if ((CHI == 0) || (CHI[1] < 1)) return 0;
    if (IE_CHI_Ident(CHI) & 0x04)
	    return D3N_UseDChannel;
    
    if (IE_CHI_Channel(CHI) == 0)
	    return D3N_UseNoChannel;
    
    if (IE_CHI_Channel(CHI) == 3)
	    return D3N_UseAnyChannel;
    
	return D3N_UseBChannel;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ExtractCallStateValue(unsigned char *CALL_STATE)
{
    /* TODO: Call State Value extrahieren */
    if ((CALL_STATE == 0) || (CALL_STATE[1] < 1)) return 0;
    return CALL_STATE[2];
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ExtractRestartIndicatorClass(unsigned char *REST)
{
    if ((REST == 0) || (REST[1] < 1)) return 0x08;
    return REST[2] & 0x07;
}
                                                                                                                
/*---------------------------------------------------------------------------*\
 * D3MsgType liefert den Typ der Message bzw. 0 für unbekannte Message
 * der Returnwert kann über das Macro D3GetMessage(x) in einen Pointer auf
 * die Datenbasis verwendet werden
\*---------------------------------------------------------------------------*/
static MessageIndex_t GetMessageIndex(MessageType_t MsgType)
{
    unsigned u;

    for (u = 0; u < D3N_MSG_ANZAHL; u++) {
    	if (D3NMsgInfo[u].MessageType == MsgType)
            return (MessageIndex_t)u;
    }
    return D3N_MSG_UNKNOWN;
}

/*---------------------------------------------------------------------------*/
#define MIN_MESSAGE_LEN	    4
#define CR_LEN 		        1
static unsigned ScanInfoElements (BYTE *Msg, unsigned MsgLen, D3N_MSGDATA *d3md);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_ScanMsg(unsigned MsgLen, BYTE *Msg, D3N_MSGDATA *d3md)
{
    assert(d3md != 0);
    assert(Msg != 0);

    TRC(DL_TRC, ("D3N_ScanMsg: MsgLen(%u) Msg(0x%08lx) d3md(0x%08lx)\n", MsgLen, Msg, d3md) );
    memset(d3md, 0, sizeof(D3N_MSGDATA));
    if (MsgLen < MIN_MESSAGE_LEN) {
	    TRC(DL_ERR, ("MsgLen < MIN_MESSAGE_LEN\n") );
	    return D3N_SCAN_IGNORE_MSG;  /* nach § 5.8.2 */
    }
    if (Msg[0] != D3N_PROTOCOL_N1) {
	    TRC(DL_WARN, ("kein DSS1 Protocol Discriminator(0x%02x)\n", Msg[0]) );
	    return D3N_SCAN_IGNORE_MSG; /* nach § 5.8.1 */
    }
    switch (Msg[1]) {
    case CR_LEN:
	    TRC(DL_TRC, ("D3N_ScanMsg: CR(0x%02x)\n", Msg[2]) );
        break;

    case 0: /*----- dummy call reference -----*/
 	    TRC(DL_TRC, ("D3N_ScanMsg: Dummy CR\n") );
        d3md->MessageType = Msg[2];
	    d3md->MessageIndex = GetMessageIndex((MessageType_t)Msg[2]);
	    switch (d3md->MessageIndex) {
	    /*----- ETS 300 196 11.1.3 -----*/
	    case D3N_MSG_FACILITY:
	    case D3N_MSG_NOTIFY:
	        d3md->ProtocolDiscriminator = Msg[0];
	        d3md->CallReference = D3N_DUMMY_CALL_REFERENCE;
	        return ScanInfoElements (&Msg[3], MsgLen - 3, d3md);

	    default:
	        return D3N_SCAN_IGNORE_MSG;
	    }

    default:
	    TRC(DL_ERR, ("D3N_ScanMsg: invalid CR Length(%u)\n", Msg[1]) );
	    return D3N_SCAN_IGNORE_MSG; /* § 5.8.3.1 */
    }

    d3md->ProtocolDiscriminator = Msg[0];
    d3md->CallReference = Msg[2];
    d3md->MessageType = Msg[3];
    d3md->MessageIndex = GetMessageIndex((MessageType_t)Msg[3]);

    /*----- prüfen des Message Types -----*/
    if (d3md->MessageIndex == D3N_MSG_UNKNOWN) {
	    TRC(DL_ERR, ("D3N_ScanMsg: unknown Message(0x%02x)\n", Msg[3]) );
	    return D3N_SCAN_UNKNOWN_MSG; /* § 5.8.4  STATUS senden */
    }
    return ScanInfoElements (&Msg[MIN_MESSAGE_LEN], MsgLen - MIN_MESSAGE_LEN, d3md);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned InfoElementSize(BYTE *IE)
{
    if (*IE & 0x80)
        /* single octet info element */
        return 1;

    return IE[1] + IE_HEADERLEN;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *SkipToNextInfoElement(BYTE *IE) {
    return IE + InfoElementSize(IE);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct D3NIEINFO *IdentifyInfoElement(BYTE IE, unsigned Codeset)
{
    unsigned u;

    if (D3NCODESET[Codeset].IETable == 0) 
        return 0; /* keine Tabelle für dieses Codeset vorhanden */
    
    for (u = 0; u < D3NCODESET[Codeset].IETableSize; u++) {
        if (IE == D3NCODESET[Codeset].IETable[u].InfoElementType) {
            /* Info Element gefunden */
            return &D3NCODESET[Codeset].IETable[u];
        }
    }
    return 0;
}
#if !defined(NDEBUG)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *DumpInfoElement(BYTE *Source)
{
    unsigned len, u;
    static char buf[256];
    char *p;

    if (*Source & 0x80)
        /* single octet info element */
        len = 1;
    else
        len = Source[1] + IE_HEADERLEN;

    p = buf;
    for (u = 0; u < len; u++) {
        sprintf(p, "%02x ", Source[u]);
        p += 3;
    }
    *(p-1) = 0;
    return buf;
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CopyInfoElement(BYTE *Target, BYTE *Source, unsigned MaxLen)
{
    unsigned len;

    if (*Source & 0x80) {
        /* single octet info element */
        *Target = *Source;
        return;
    }
    len = min((unsigned)(Source[1] + IE_HEADERLEN), MaxLen);
    memcpy(Target, Source, len);
    /* Länge schreiben, da möglicherweise verkürzt */
    *(Target + 1) = (BYTE)(len - IE_HEADERLEN);
}
/*---------------------------------------------------------------------------*\
 erstes Byte enthält die Länge der enthaltenen Facility IEs
\*---------------------------------------------------------------------------*/
static BYTE *AppendFacility(BYTE *FAC, BYTE *IE)
{
    BYTE *Target;

    assert(IE != 0);
    assert(FAC != 0);

    TRC(DL_TRC, ("AppendFacility: bisherige Länge(%u) InfoElementSize(%u)\n", FAC[0], InfoElementSize(IE)) );
    Target = FAC + FAC[0] + 1;

    /* TODO: Länge kann größer als 254 werden */
    if ( (unsigned)(IE_FAC_LEN - (FAC[0] + 1)) < InfoElementSize(IE)) {
        TRC(DL_ERR, ("AppendFacility: InfoElement paßt nicht mehr hinten dran !\n") );
        return 0; /* passt nicht mehr hinten dran */
    }
    memcpy(Target, IE, InfoElementSize(IE));
    FAC[0] += InfoElementSize(IE);
    return Target;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned IsUnusedInfoElement(BYTE IE)
{
    unsigned u = 0;

    while (UnusedInfoElements[u] != 0) {
        if (UnusedInfoElements[u] == IE) return 1;
        u++;
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
 *
\*---------------------------------------------------------------------------*/
static unsigned ScanInfoElements (BYTE *Msg, unsigned MsgLen, D3N_MSGDATA *d3md) {
    unsigned long MandatoryElements, OptionalElements;
    unsigned Codeset, CodesetBackup;
    struct D3NIEINFO *IeInfo;
    unsigned Result, CheckResult;
    unsigned IsMandatory;
    BYTE *IE;
    BYTE *Target;

    TRC(DL_TRC, ("ScanInfoElements: D3Msg(%s) MsgLen(%u) pMsg(0x%08lx) d3md(0x%08lx)\n", 
                    Name_MessageType_t_(d3md->MessageType), MsgLen, Msg, d3md) );
    Result = 0;
    MandatoryElements = D3NMsgInfo[d3md->MessageIndex].MandatoryElements;
    OptionalElements  = D3NMsgInfo[d3md->MessageIndex].OptionalElements;
    Codeset = 0;
    CodesetBackup = 0; /* zum Codeset merken während Non-locking Shift */

    IE = Msg;
    while (IE < Msg + MsgLen) {
        IsMandatory = 0;

        /* zuerst SHIFT behandeln, in allen Codesets identisch */
        if ((*IE & 0xf0) == IET_SHIFT) {
            CodesetBackup = Codeset;
            if (*IE & 0x08) {
                /* non-locking shift */
                CodesetBackup = Codeset; /* vorheriges Codeset wird gemerkt */
                Codeset = *IE & 0x07;
            }
            else {
                /* locking shift */
                Codeset = *IE & 0x07;
                CodesetBackup = Codeset; /* Backup auf den gleichen Wert setzen damit permanent */
            }
            IE++;
            continue;
        }
        /* Codeset steht fest */
        IeInfo = IdentifyInfoElement(*IE, Codeset);
        TRC(DL_TRC, ("ScanInfoElements: Codeset(%u) InfoElement(0x%02x, %s, '%s') \n", 
                    Codeset, *IE, Codeset == 0 ? Name_InfoElementType_t_(*IE) : "unknown Codeset", DumpInfoElement(IE)) );

        if (IeInfo == 0) {
            if (!IsUnusedInfoElement(*IE)) {
                /* Info Element ist unbekannt */
                TRC(DL_TRC, ("ScanInfoElements: unbekanntes IE\n") );
                if ( (*IE & 0xf0) == 0 )
                    /* Info Element fällt unter Kategorie 'comprehension required' */
                    Result |= D3N_SCAN_MISSING_MANDATORY_ELEMENT;
                else
                    Result |= D3N_SCAN_UNKNOWN_ELEMENT;
            }
            else {
                TRC(DL_TRC, ("ScanInfoElements: bekanntes aber nicht verarbeitetes IE\n") );
            }
            IE = SkipToNextInfoElement(IE);
            continue;
        }
        /* Info Element ist bekannt und wird auch verarbeitet */
        if (MandatoryElements & IeBitmask(IeInfo->InfoElementIndex)) {
            /* mand. Element 'abhaken', sind zum Schluß noch Bits an, fehlen Elemente */
            IsMandatory = 1;
            MandatoryElements &= ~IeBitmask(IeInfo->InfoElementIndex); /* das Bit wird genullt */
            TRC(DL_TRC, ("ScanInfoElements: mandatory IE\n") );
        }
        else if (OptionalElements & IeBitmask(IeInfo->InfoElementIndex)) {
            /* optionales Element, abhaken verhindert mehrfaches verarbeiten der gleichen Elemente */
            OptionalElements &= ~IeBitmask(IeInfo->InfoElementIndex); /* das Bit wird genullt */
            TRC(DL_TRC, ("ScanInfoElements: optional IE\n") );
        }
        else if ((D3NMsgInfo[d3md->MessageIndex].MandatoryElements & IeBitmask(IeInfo->InfoElementIndex)) &&
                 (*IE == IET_FACILITY))
        {
            /* Wiederholung vom mandatory FACILITY Info Element in der FACILITY Message */
            TRC(DL_TRC, ("ScanInfoElements: mehrfach vorkommendes FACILITY Element (mandatory)\n") );
            IsMandatory = 1;
        }
        else {
            /* Info Element erkannt, ist aber in dieser Message weder mandatory noch optional */
            /* oder das Element wurde schon verarbeitet und kommt mehrfach vor */
            TRC(DL_TRC, ("ScanInfoElements: IE sollte nicht in dieser Msg enthalten sein -> wird ignoriert\n") );
            IE = SkipToNextInfoElement(IE);
            continue;
        }
        Target = (BYTE *)d3md + IeInfo->Offset;
        if (*IE == IET_FACILITY) {
            /* Sonderbehandlung, Facilities hintereinander kopieren */
            Target = AppendFacility(Target, IE);
            if (!IsMandatory) {
                /* das Bit wieder anschalten für Mehrfachverarbeitung */
                OptionalElements |= IeBitmask(IeInfo->InfoElementIndex);
            }
            /* Bei Target == 0 -> fehlerhaft kodiert, Buffer entspricht maximaler Messagegröße, muss immer passen */
        }
        else {
            CopyInfoElement(Target, IE, IeInfo->MaxLength);
        }
        /* zum Schluss die Check-Funktion aufrufen */
        CheckResult = IeInfo->Check(Target);

        if ( (CheckResult != 0) || (Target == 0) ) {
            /* Fehler */
            if (IsMandatory)
                Result |= D3N_SCAN_INVALID_MANDATORY_ELEMENT;
            else
                Result |= D3N_SCAN_INVALID_ELEMENT;
            TRC(DL_TRC, ("ScanInfoElements: Check Funktion liefert Fehler(%u)\n", CheckResult) );
        }
        else {
            /* kein Fehler */
            /* Sonderbehandlungen wie umkopieren mehrfach vorkommender Elemente */
            if (*IE == IET_CALLING_PARTY_NUMBER) {
                /* davon können wir zwei verarbeiten */
                /* ist CallingPartyNumber2 vorhanden und CallingPartyNumber1 nicht ? (erstes Auftreten des Elements) */
                if ((d3md->CALLING2[0] != 0) && (d3md->CALLING[0] == 0)) {
                    /* dann von 2 nach 1 umkopieren und die zweite löschen */
                    memcpy(d3md->CALLING, d3md->CALLING2, d3md->CALLING2[1] + IE_HEADERLEN);
                    d3md->CALLING2[0] = 0;
                }
            }
            if (*IE == IET_CAUSE) {
                /* davon können wir zwei verarbeiten */
                /* ist CAUSE2 vorhanden und CAUSE1 nicht ? (erstes Auftreten des Elements) */
                if ((d3md->CAUSE2[0] != 0) && (d3md->CAUSE[0] == 0)) {
                    /* dann von 2 nach 1 umkopieren und den zweiten löschen */
                    memcpy(d3md->CAUSE, d3md->CAUSE2, d3md->CAUSE2[1] + IE_HEADERLEN);
                    d3md->CAUSE2[0] = 0;
                }
            }
        }
        IE = SkipToNextInfoElement(IE);
    }        

    if (MandatoryElements != 0)
        Result |= D3N_SCAN_MISSING_MANDATORY_ELEMENT;

    return Result;
}        
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void moveleft (BYTE *src, BYTE *dest, int len) {
    while (len--) *dest++ = *src++;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int SkiptoNextParameter (BYTE *b, int len) {
    int i;
    ++b;
    for (i = 1; i <= len; i++) {
	    if (b[i-1] & 0x80) {
	        moveleft (b+i, b, len - i);
	        return len - i;
	    }
    }
    return -1;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckBC(BYTE *InfoElement)
{
    int Len;

    if (IE_LEN(InfoElement) < 2) return 1;

    /*----- check for following extendet octets -----*/
    if ( ! (InfoElement[2] & 0x80)) {
	    InfoElement[2] |= 0x80;
	    Len = SkiptoNextParameter (&InfoElement[2], IE_LEN(InfoElement));
	    if (Len == -1) return 2;
	    IE_LEN(InfoElement) = (BYTE) Len;
    }
    /*----- check for following extendet octets -----*/
    if ( ! (InfoElement[3] & 0x80)) {
	    InfoElement[3] |= 0x80;
	    Len = SkiptoNextParameter (&InfoElement[3], IE_LEN(InfoElement) - 1);
	    if (Len == -1) return 3;
	    IE_LEN(InfoElement) = (BYTE) (Len + 1);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCALL_ID(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) > IE_CALL_ID_LEN) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCALL_STATE(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) != IE_CALL_STATE_LEN) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCALLED(BYTE *InfoElement)
{
    int i;
    int Len;

    if (IE_LEN(InfoElement) < 1) return 1;

    /*----- check for following extendet octets -----*/
    if ( ! (IE_CALLED_Type(InfoElement) & 0x80)) {
	    IE_CALLED_Type(InfoElement) |= 0x80;
	    Len = SkiptoNextParameter (&IE_CALLED_Type(InfoElement), IE_LEN(InfoElement) - 1);
	    if (Len == -1) return 2;
	    IE_LEN(InfoElement) = (BYTE) (Len + 1);
    }

    for (i = 0; i < IE_LEN(InfoElement) - 2; i++) {
        if ( IE_CALLED_Number(InfoElement)[i] & 0x80) return 3;
        /* was soll die folgende Abfrage ??? */
        if ((IE_CALLED_Number(InfoElement)[i] & 0x60) == 0) return 4; 
    }

    InfoElement[2 + IE_LEN(InfoElement)] = '\0';
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckSUBADDRESS(BYTE *InfoElement)
{
    int Len;

    /*----- check for following extendet octets -----*/
    if ( ! (IE_SUBADDRESS_Type(InfoElement) & 0x80)) {
	    IE_SUBADDRESS_Type(InfoElement) |= 0x80;
	    Len = SkiptoNextParameter (&IE_SUBADDRESS_Type(InfoElement), IE_LEN(InfoElement) - 1);
	    if (Len == -1) return 1;
	    IE_LEN(InfoElement) = (BYTE) (Len + 1);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCALLING(BYTE *InfoElement)
{
    int i;
    int Len;

    if (IE_LEN(InfoElement) < 1) return 1;

    if ( IE_CALLING_Type(InfoElement) & 0x80) {
	    /*----- insert octet 3a -----*/
	    IE_CALLING_Type(InfoElement) &= ~0x80;
	    for (i = IE_LEN(InfoElement) - 1; i > 0; i--)
            InfoElement[3 + i] = InfoElement[2 + i];

	    IE_CALLING_Pres(InfoElement) = 0x80;
	    /*----- adjust frame len -----*/
	    ++IE_LEN(InfoElement);
    }

    /*----- check for following extendet octets -----*/
    if ( ! (IE_CALLING_Pres(InfoElement) & 0x80)) {
	IE_CALLING_Pres(InfoElement) |= 0x80;
	Len = SkiptoNextParameter (&IE_CALLING_Pres(InfoElement), IE_LEN(InfoElement) - 2);
	if (Len == -1) return 2;
	IE_LEN(InfoElement) = (BYTE) (Len + 2);
    }

    if (IE_LEN(InfoElement) < 2) return 3;

    for (i = 0; i < IE_LEN(InfoElement)-2; i++) {
        if ( IE_CALLING_Number(InfoElement)[i] & 0x80) return 4;
        /* was soll die folgende Abfrage ??? */
        //if ((IE_CALLING_Number(InfoElement)[i] & 0x60) == 0) return 5;
    }

    InfoElement[2 + IE_LEN(InfoElement)] = '\0';

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCAUSE(BYTE *InfoElement)
{
    int Len;

    if (IE_LEN(InfoElement) < 2) return 1;

    if (IE_CAU_Coding(InfoElement) & 0x80) {
	    /*----- insert octet 3a -----*/
	    IE_CAU_Coding(InfoElement) &= ~0x80;
	    IE_CAU_Cause(InfoElement) = IE_CAU_Recomm(InfoElement);
	    IE_CAU_Recomm(InfoElement) = 0x80;
	    IE_LEN(InfoElement)++;
    }
    /*----- check for following extendet octets -----*/
    if ( ! (IE_CAU_Recomm(InfoElement) & 0x80)) {
	    IE_CAU_Recomm(InfoElement) |= 0x80;
	    Len = SkiptoNextParameter (&IE_CAU_Recomm(InfoElement), IE_LEN(InfoElement) - 2);
	    if (Len == -1) return 2;
	    IE_LEN(InfoElement) = (BYTE) (Len + 2);
    }
    /*----- check for following extendet octets -----*/
    if ( ! (IE_CAU_Cause(InfoElement) & 0x80)) {
	    IE_CAU_Cause(InfoElement) |= 0x80;
	    Len = SkiptoNextParameter (&IE_CAU_Cause(InfoElement), IE_LEN(InfoElement) - 3);
	    if (Len == -1) return 3;
	    IE_LEN(InfoElement) = (BYTE) (Len + 3);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCHI(BYTE *InfoElement)
{
    int Len;

    if (IE_LEN(InfoElement) == 0) return 1;

    /*----- check for following extendet octets -----*/
    if ( ! (IE_CHI_Ident(InfoElement) & 0x80)) {
	    IE_CHI_Ident(InfoElement) |= 0x80;
	    Len = SkiptoNextParameter (&IE_CHI_Ident(InfoElement), IE_LEN(InfoElement));
	    if (Len == -1) return 1;
	    IE_LEN(InfoElement) = (BYTE) Len;
    }

    if ((IE_CHI_Ident(InfoElement) & 0xf0) != 0x80) return 2;

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckCONN(BYTE *InfoElement)
{
    return CheckCALLING(InfoElement);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckDATE(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) != IE_DATE_LEN) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckDISP(BYTE *InfoElement) 
{
    if (InfoElementSize(InfoElement) > IE_DISP_LEN) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckFAC(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) < 5) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckHLC(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckKEYPAD(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) > 34) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckLLC(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckNOT(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) < 1) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckPRO(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) < 2) return 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckREDIRECTING(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckREDIRECTION(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckREST(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckSEND_COMP(BYTE *InfoElement __attribute__((unused))) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckUU(BYTE *InfoElement)
{
    if (InfoElementSize(InfoElement) > 255) return 1;
    return 0;
}

#endif /* #if !defined(KILL_NT_MODE) */
