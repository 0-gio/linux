/*---------------------------------------------------------------------------*\

 * $Id: map_adap.h 1.21 2004/09/14 13:09:23Z strevisany Exp $

 * $Log: map_adap.h $
 * Revision 1.21  2004/09/14 13:09:23Z  strevisany
 * Revision 1.20  2004/09/13 15:16:37Z  strevisany
 * Revision 1.19  2004/08/06 10:57:40Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.18  1999/06/11 09:21:13Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.17  1999/02/25 13:25:19  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.16  1998/11/11 16:14:13  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.15  1998/09/03 10:25:55  HJOrtmann
 * - HJO: und noch mal...
 * Revision 1.14  1998/09/03 10:19:54  HJOrtmann
 * - HJO: f¸r DEBUG ge‰ndert
 * Revision 1.13  1998/02/26 09:38:55  HJOrtmann
 * - HJO: Warnungen f¸r !NDEBUG entfernt
 * Revision 1.12  1998/02/23 12:52:52  HJOrtmann
 * - HJO/KL: Syntax f¸r DEBUG
 * Revision 1.11  1997/01/30 17:42:31  HJORTMANN
 * - HJO: second try...
 * Revision 1.10  1997/01/30 14:59:59  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.9  1997/01/28 17:39:15  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefÅgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.8  1996/11/05 16:12:58  HJORTMANN
 * - HJO: KonsistanzChecks bei !NDEBUG
 * Revision 1.7  1996/09/09 10:48:42  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.6  1996/07/23 10:09:36  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.5  1996/05/28 17:41:42  HJORTMANN
 * - HJO: 56kBit Problematik incomming/outgoing auf CIP 8 / V110sync abbilden
 * Revision 1.4  1996/04/18 14:53:55  DFRIEDEL
 * - Diego: BChannelSelectState in PLCIdata eingefÅhrt, um "verspÑtete"
 *          SelectB2 bzw. SelectB3 Request zu unterstÅtzen
 * Revision 1.3  1996/03/22 09:40:53  HJORTMANN
 * - HJO: MY_FARFREE abhÑngig von 16- und 32-bit target
 * Revision 1.2  1996/03/14 14:16:18  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Aufruf der entsprechenden _fxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:55  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _adapter_h_
#define _adapter_h_

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

#if !defined (CAPI20_ONLY)

#if !defined (DYN_MEM)
/*--- #error capi mapper needs dynamic memory allocation ---*/
#endif
#if !defined (TARGET_32BIT) && !defined (C_PLATFORM_64)
#error capi mapper needs 32bit data model
#endif


#if !defined(NDEBUG)
extern      unsigned MAP_OUTPUT;
#define     MAP_OUTPUT_CAPI20       0x00000001
#define     MAP_OUTPUT_CAPI11       0x00000002
#define     MAP_OUTPUT_BUFFER       0x00000004
#endif

/*----- CAPI 1.1 commands -----*/
#define C11_CONNECT              0x02
#define C11_CONNECT_ACTIVE       0x03
#define C11_CONNECT_B3           0x82
#define C11_CONNECT_B3_ACTIVE    0x83
#define C11_CONNECT_INFO         0x09
#define C11_DATA                 0x08
#define C11_DATA_B3              0x86
#define C11_DISCONNECT           0x04
#define C11_DISCONNECT_B3        0x84
#define C11_GET_B3_PARAMS        0x85
#define C11_GET_PARAMS           0x06
#define C11_HANDSET              0x87
#define C11_INFO                 0x07
#define C11_LISTEN               0x05
#define C11_LISTEN_B3            0x81
#define C11_MANUFACTURER         0xff
#define C11_RESET_B3             0x01
#define C11_SELECT_B2_PROTOCOL   0x40
#define C11_SELECT_B3_PROTOCOL   0x80

/*----- CAPI 1.1 subcommands -----*/
#define C11_REQUEST              0x00
#define C11_CONFIRMATION         0x01
#define C11_INDICATION           0x02
#define C11_RESPONSE             0x03


/*----- CAPI 2.0 commands -----*/
#define C20_ALERT                0x01
#define C20_CONNECT              0x02
#define C20_CONNECT_ACTIVE       0x03
#define C20_CONNECT_B3_ACTIVE    0x83
#define C20_CONNECT_B3           0x82
#define C20_CONNECT_B3_T90_ACTIVE  0x88
#define C20_DATA_B3              0x86
#define C20_DISCONNECT           0x04
#define C20_DISCONNECT_B3        0x84
#define C20_FACILITY             0x80
#define C20_INFO                 0x08
#define C20_LISTEN               0x05
#define C20_MANUFACTURER         0xff
#define C20_RESET_B3             0x87
#define C20_SELECT_B_PROTOCOL    0x41

/*----- CAPI 2.0 subcommands -----*/
#define C20_REQUEST              0x80
#define C20_CONFIRMATION         0x81
#define C20_INDICATION           0x82
#define C20_RESPONSE             0x83



#define supported_applications      20
#define MSNLength                   30

#define Presentation_allowed        1   /*----- Nummer soll angezeigt werden -----*/
#define Presentation_indicator      ((Presentation_allowed == 0) ? 0x20 : 0x00)

/*--------------------------------------------------------------------------*\
    Strukturen
\*--------------------------------------------------------------------------*/
typedef struct _CA_MAP_LocalMessageStruct {
    struct _CA_MAP_LocalMessageStruct  *next;
    unsigned char                       msg;
} CA_MAP_LocalMessageStruct;


typedef struct _PLCIstruct {
    unsigned long       PLCI_20;
    unsigned short      ApplID;
    struct _NCCIstruct *pNCCIstruct;
    int                 ListenB3;               /*----- 1 wenn Listen, sonst 0 -----*/
    int                 BChannelSelectState;    /*----- 0 ignore, 1 ConnectResp send, 2 SelectB2/3Req pending, 3 ListenB3Conf pending -----*/
    unsigned long       InfoMask_11;            /*----- um nur gewÅnschte INFO_IND's zuzustellen -----*/
    unsigned short      IdentifyMessagenumber;  /*----- um CONNECT_CONF zuordnen zu kînnen -----*/
    unsigned short      RealMessagenumber;      /*----- wirklich gesendete Nummer -----*/
    unsigned char      *NCPI_20;                /*----- fÅr CONNECT_B3_REQ wenn erst SELECT_B_PROTOCOL_REQ geschickt wird -----*/

/*----- Parameter fÅr GET_PARAMS -----*/
    unsigned char       BChannel_11;
    unsigned char       Service_11;
    unsigned char       ServiceAdd_11;
    unsigned char       ServicedEAZ_11;
    unsigned char      *ConnectedAddress_11;

/*----- Parameter fÅr B-Protokollzwischenspeicherung -----*/
    unsigned char       B2protocol_11;          /*----- wird fÅr Umwandlung des NCPI benîtigt (bei FAX andere Struktur) -----*/
    unsigned char       B3protocol_11;
    unsigned char      *DLPD_11;
    unsigned char      *NCPD_11;
    unsigned            Is56kBit;
} PLCIstruct;


typedef struct _NCCIstruct {
    unsigned long       NCCI_20;
    PLCIstruct         *pPLCIstruct;

/*----- DEBUG Informationen zum Konsistenzcheck -----*/
#   if !defined(NDEBUG)
    unsigned long       PLCI_20;
    unsigned short      ApplID;
#   endif

/*----- Daten die zwischengespeichert werden mÅssen wenn noch kein LISTEN_B3 -----*/
    int                 WaitingForListenB3;
    unsigned short      Messagenumber;
    unsigned char      *NCPI_20;
} NCCIstruct;


extern PLCIstruct      *PLCIdata;
extern NCCIstruct      *NCCIdata;
extern char             MSNTable[10][MSNLength];
/*----- MSN's werden wie struct's gespeichert, Byte 0 = LÑnge -----*/


typedef struct _CAPI11data {
    /* Header */
    unsigned short  ApplID;
    unsigned char   Command;
    unsigned char   Subcommand;
    unsigned short  Messagenumber;

    /* Parameter */
    unsigned char           B2protocol;
    unsigned char           B3protocol;
    unsigned char           B3LinkCount;
    unsigned char           BChannel;
    unsigned char           Cause;
    unsigned char __far *   CallerAddress;
    unsigned char       *   ConnectedAddressNear;   /* !!! __near !!! */
    unsigned char           Controller;
    void		  __far *   Data;
    unsigned short          DataLength;
    unsigned char __far *   DestinationAddress;
    unsigned char __far *   DLPD;
    unsigned short          Flags;
    unsigned short          Ident;
    unsigned short          Info;
    unsigned char __far *   InfoElement;
    unsigned long           InfoMask;
    unsigned short          InfoNumber;
    unsigned short          ManuCommand;
    unsigned short          MAP_NCCI;
    unsigned char __far *   NCPD;
    unsigned char __far *   NCPI;
    unsigned short          Number;
    unsigned char           OutgoingService;
    unsigned char           OutgoingServiceAdd;
    unsigned char __far *   Params;
    unsigned short          MAP_PLCI;
    unsigned char           Reject;
    unsigned char           RequestedEAZ;
    unsigned char           RequestedService;
    unsigned char           RequestedServiceAdd;
    unsigned char           Service;
    unsigned char           ServiceAdd;
    unsigned char           ServicedEAZ;
    unsigned short          ServicedEAZMask; /* zum Controller speichern */
    unsigned short          ServicedSIMask;
    unsigned char           SourceEAZ;
    unsigned char           Status;
    unsigned char __far *   UserData;
} CAPI11data;

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
extern int CA_MAP_GetPLCI(unsigned long PLCI);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
extern int CA_MAP_GetNCCI(unsigned long MAP_NCCI);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
extern void InitAdapter(void);

#endif  /* !defined (CAPI20_ONLY) */

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern void InitAdapter_ResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
}
#endif
#endif  /* _adapter_h_ */
