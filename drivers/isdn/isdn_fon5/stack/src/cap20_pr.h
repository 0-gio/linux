/*---------------------------------------------------------------------------*\

 * $Id: cap20_pr.h 1.31 2006/04/19 06:33:21Z strevisany Exp $

 * $Log: cap20_pr.h $
 * Revision 1.31  2006/04/19 06:33:21Z  strevisany
 * Revision 1.30  2005/08/05 15:08:50Z  strevisany
 * Revision 1.29  2005/06/20 08:50:17Z  strevisany
 * - 16Bit-Linear-B-Protokoll dazu
 * Revision 1.28  2004/08/27 12:00:50Z  strevisany
 * Revision 1.27  2004/06/02 07:55:28Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.26  2002/11/14 16:11:26Z  mpommerenke
 * - MaPom: Apassungen f¸r DSL_2AB (BlackFin)
 * Revision 1.25  2001/07/18 09:40:54Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.24  2001/06/07 11:13:54Z  broesicke
 * _cap20_B1Protocol f¸r M3 angepaﬂt
 * Revision 1.23  2001/05/08 15:37:04Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.22  2000/10/23 14:26:24Z  HJOrtmann
 * Revision 1.21  2000/03/17 15:07:14Z  HJOrtmann
 * - HJO/NP: Protocolparameter muﬂ Interface enthalten
 * Revision 1.20  1999/09/10 09:03:17Z  HJOrtmann
 * - HJO: analog.h unterst¸tzt a/u law Coding
 * Revision 1.19  1999/08/03 09:53:19Z  HJOrtmann
 * - HJO: E1 Schnittstelle
 * Revision 1.18  1999/08/02 12:02:12Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.17  1999/07/22 12:44:25  MPommerenke
 * - MaPom/HJO: BYTE/BOOL --> unsigned [char]
 * Revision 1.16  1999/01/06 10:35:37  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.15  1998/11/20 13:03:48  HJOrtmann
 * - MP: neues B3 Protokoll FritzServer (X.25/X.75)
 * Revision 1.14  1998/03/02 17:15:18  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.13  1997/10/28 17:18:23  hjortmann
 * - HJO: Support of B3 Protocol MODEM
 * Revision 1.12  1997/08/22 13:37:15  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.11  1997/04/21 15:38:45  HJORTMANN
 * - HJO: BChannelAlloc integriert; erweiterte E1 Schnittstelle
 * Revision 1.10  1997/04/11 14:33:16  HJORTMANN
 * - HJO: E1 ChannelAllocation Parameter aufgenommen
 * Revision 1.9  1997/03/07 09:32:38  HJORTMANN
 * - HJO/MP: MODEM UnterstÅtzung
 * Revision 1.8  1996/10/28 10:57:10  HJORTMANN
 * - HJO/MP: int --> unsigned
 * Revision 1.7  1996/10/24 12:24:24  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.6  1996/07/23 16:03:12  HJORTMANN
 * - HJO: Protokoll T30Ext hinzu
 * Revision 1.5  1996/07/18 16:39:57  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.4  1996/06/17 17:39:13  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.3  1996/06/10 10:30:46  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Aufnahme Strukturen fÅr T30configurations und T30_NCPI
 * Revision 1.2  1996/04/23 16:50:21  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:38  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _CAP20_PR_H
#define _CAP20_PR_H

#ifdef __cplusplus
extern "C" {
#endif

#define CAP_XIDLEN     15

typedef enum  {
     CAP20_B1_HDLC64                 =  0
    ,CAP20_B1_Bit64                  =  1
    ,CAP20_B1_V110                   =  2
    ,CAP20_B1_V110sync               =  3
#   if defined(FAX) || defined(PCMROUTER_FAX)
    ,CAP20_B1_T30                    =  4
#   endif
    ,CAP20_B1_HDLC64Inv              =  5
    ,CAP20_B1_Bit56                  =  6
#   if defined(B2V42LAPM)
    ,CAP20_B1_V42LAPM                =  7
#   endif /* defined(B2V42LAPM) */
#   if defined (MODEM)
    ,CAP20_B1_MODEM                  =  8
#   endif
#if defined(LINEAR_SUPPORT)
    /*--- 5010 & 5012 ---*/
    ,CAP20_B1_Bit64Linear            = 10
#endif /*--- #if defined(LINEAR_SUPPORT) ---*/
#if defined(PCMROUTER_WIDEBAND)
    /*--- 7170 und UR8 ---*/
    ,CAP20_B1_Bit64Linear16KHZ       = 11
#endif /*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_CODEC)
    ,CAP20_B1_CAPICODEC              = 12
#if defined(PCMROUTER_WIDEBAND)
    ,CAP20_B1_CAPICODEC16KHZ         = 13
#endif/*--- #endif  ---*//*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
#   if defined (ATM)
    ,CAP20_B1_ATM                    = 28
#   endif
#   if defined (MOBILE)
    ,CAP20_B1_RLP_SYNC               = 29   /*----- ffs -----*/
#   endif
#   if defined (GSM) || defined(M3)
    ,CAP20_B1_ISO3309                = 30
#   endif
    ,CAP20_B1_EXTERNAL               = 31   /* als Protocolltyp immer drin */
} _cap20_B1Protocol;

typedef enum  {
     CAP20_B2_X75                    =  0
    ,CAP20_B2_Nul                    =  1
    ,CAP20_B2_SDLC                   =  2
#   if defined(X31)
    ,CAP20_B2_LAPD                   =  3
#   endif
#   if defined(FAX) || defined(PCMROUTER_FAX)
    ,CAP20_B2_T30                    =  4
#   endif
    ,CAP20_B2_PPP                    =  5
    ,CAP20_B2_NulIgnoreErrors        =  6
#   if defined(B2V42LAPM)
    , CAP20_B2_V42LAPM               =  7
#   endif /* defined(B2V42LAPM) */
#   if defined(COMPRESSION)
    ,CAP20_B2_V42                    =  8
#   endif
#   if defined(V120)
    , CAP20_B2_V120_ASYNC            =  9
    , CAP20_B2_V120_ASYNC_V42        =  10
    , CAP20_B2_V120_TRANSP           =  11
#   endif
#   if defined(DTRANSP_OVER_B)
    ,CAP20_B2_DTranspOverB           = 12
#   endif /* defined(DTRANSP_OVER_B) */
#   if defined(PPPoEther)
    , CAP20_B2_PPPOE                 = 30
#   endif /* defined(PPPoEther) */
#   if defined(AUTOFRAME)
    ,CAP20_B2_AVM_AutoFrameMode      = 99
#   endif
} _cap20_B2Protocol;

typedef enum  {
     CAP20_B3_Nul                    =  0
#   if defined(T90)
    ,CAP20_B3_T90                    =  1
#   endif
#   if defined(X25)
    ,CAP20_B3_X25                    =  2
    ,CAP20_B3_X25DCE                 =  3
#   endif
#   if defined(FAX) || defined(PCMROUTER_FAX)
    ,CAP20_B3_T30                    =  4
    ,CAP20_B3_T30Ext                 =  5
#   endif
#   if defined(MODEM) || defined (PCMROUTER_CLEARCHANNEL)
    ,CAP20_B3_MODEM                  =  7
#   endif
#   if defined(PPPoEther)
    , CAP20_B3_PPPOE                 = 30
#   endif /* defined(PPPoEther) */
#   if defined(X25)
    ,CAP20_B3_AVMFRITZSERVER         = 31       /*--- X.25/X.75 special ---*/
#   endif
#   if defined(T90)
    ,CAP20_B3_T70NL                  = 99
#   endif
} _cap20_B3Protocol;

typedef struct __cap20_B1ParamsATM {
    unsigned            ATM_VCC;
    unsigned            ATM_VPI;
    unsigned            ATM_VCI;
} _cap20_B1ParamsATM;

typedef struct __cap20_B1ParamsModem {
    unsigned            Modem_rate;
    unsigned            Modem_bits;
    unsigned            Modem_parity;
    unsigned            Modem_stopbits;
    unsigned            Modem_options;
    unsigned            Modem_speed_neg;
} _cap20_B1ParamsModem;

typedef struct __cap20_B1ParamsV110 {
    unsigned            V110_rate;
    unsigned            V110_bits;
    unsigned            V110_parity;
    unsigned            V110_stopbits;
} _cap20_B1ParamsV110;

typedef struct __cap20_B1ParamsISO3309 {
    unsigned            ISO3309_rate;
    unsigned            ISO3309_bits;
    unsigned            ISO3309_parity;
    unsigned            ISO3309_stopbits;
    unsigned            ISO3309_options;
} _cap20_B1ParamsISO3309;

typedef struct __cap20_B1ParamsT30 {
    unsigned            T30_Rate;
    unsigned            T30_Level;
} _cap20_B1ParamsT30;

typedef struct __cap20_X75Base {
    unsigned            X75_addressA;
    unsigned            X75_addressB;
    unsigned            X75_ModuloMode;
    unsigned            X75_WindowSize;
} _cap20_X75Base;

typedef struct __cap20_B2ParamsX75 {
    _cap20_X75Base      X75_Base;
    unsigned char       X75_XID[CAP_XIDLEN+1];
} _cap20_B2ParamsX75;

typedef struct __cap20_B2ParamsV42 {
    _cap20_X75Base      X75_Base;
    unsigned            V42_Direction;
    unsigned            V42_ParameterP1;
    unsigned            V42_ParameterP2;
} _cap20_B2ParamsV42;

typedef struct __cap20_B2ParamsV42LapM {
    unsigned            LapM_Options;
} _cap20_B2ParamsV42LapM;

typedef struct __cap20_B3ParamsX25 {
    unsigned            X25_LIC;
    unsigned            X25_HIC;
    unsigned            X25_LTC;
    unsigned            X25_HTC;
    unsigned            X25_LOC;
    unsigned            X25_HOC;
    unsigned            X25_ModuloMode;
    unsigned            X25_WindowSize;
} _cap20_B3ParamsX25;

typedef struct __cap20_B3ParamsT30 {
    unsigned            T30_Resolution;
    unsigned            T30_Format;
    unsigned char       T30_StationID[65];  /*----- s[0] == len -----*/
    unsigned char       T30_HeadLine[65];   /*----- s[0] == len -----*/
} _cap20_B3ParamsT30;

typedef struct __cap20_B3_NCPI_T30 {
    unsigned            T30_Rate;
    unsigned            T30_Resolution;
    unsigned            T30_Format;
    unsigned            T30_Pages;
    unsigned char       T30_ReceiveID[65];  /*----- s[0] == len -----*/
} _cap20_B3_NCPI_T30;

typedef struct __cap20_B3ParamsT30Ext {
    unsigned            T30Ext_Option;
    unsigned            T30Ext_Format;
    unsigned char       T30Ext_StationID[65];  /*----- s[0] == len -----*/
    unsigned char       T30Ext_HeadLine[65];   /*----- s[0] == len -----*/
} _cap20_B3ParamsT30Ext;

typedef struct __cap20_B3_NCPI_T30Ext {
    unsigned            T30Ext_Rate;
    unsigned            T30Ext_Options;
    unsigned            T30Ext_Format;
    unsigned            T30Ext_Pages;
    unsigned char       T30Ext_ReceiveID[65];  /*----- s[0] == len -----*/
} _cap20_B3_NCPI_T30Ext;

typedef struct __cap20_B3_NCPI_Modem {
    unsigned            Modem_Rate;
    unsigned            Modem_Protocol;
} _cap20_B3_NCPI_Modem;

typedef union __cap20_protoB1Params {
    _cap20_B1ParamsV110         p_V110;
    _cap20_B1ParamsISO3309      p_ISO3309;
    _cap20_B1ParamsT30          p_T30;
    _cap20_B1ParamsModem        p_Modem;
    _cap20_B1ParamsATM          p_ATM;
} _cap20_protoB1Params;

typedef union __cap20_protoB2Params {
    _cap20_B2ParamsX75      p_X75;
    _cap20_B2ParamsV42      p_V42;
    _cap20_B2ParamsV42LapM  p_V42LapM;
} _cap20_protoB2Params;

typedef union __cap20_protoB3Params {
    _cap20_B3ParamsX25      p_X25;
    _cap20_B3ParamsT30      p_T30;
    _cap20_B3ParamsT30Ext   p_T30Ext;
} _cap20_protoB3Params;

typedef struct __cap20_BChannelInformation {
    unsigned            BCH_Operation;       /* (unsigned)-1: not used */
    unsigned char       BCH_MaskArray[32];   /* last elem not used */
} _cap20_BChannelInformation;

/*---------------------------------------------------------------------------*\
 * komplette Beschreibung der CAPI 2.0 Protokolle
 * !!! globale u. B1 Info mÅssen unabhÑngig von allen #defines sein !!!
\*---------------------------------------------------------------------------*/
typedef struct __cap20_proto {
    int                         MaxDataBlkSize;
    unsigned                    Initiator;
    _cap20_B1Protocol           B1Proto;
    _cap20_protoB1Params        B1Params;
    _cap20_BChannelInformation  BChannelInformation;
    _cap20_B2Protocol           B2Proto;
    _cap20_protoB2Params        B2Params;
    _cap20_B3Protocol           B3Proto;
    _cap20_protoB3Params        B3Params;
    unsigned int                aLaw;
    int                         Interface;
} _cap20_proto;

extern void CAPI_Add_GlobalOption(unsigned long Protokoll);


#ifdef __cplusplus
}
#endif

#endif /* _CAP20_PR_H */
