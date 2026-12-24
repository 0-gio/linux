/*---------------------------------------------------------------------------*\

 * $Id: gsm.h 1.12 2001/03/16 15:06:38Z mbahr Exp $

 * $Log: gsm.h $
 * Revision 1.12  2001/03/16 15:06:38Z  mbahr
 * mbahr: neue Faci-Req's f¸r Netzliste 
 * Revision 1.11  2000/02/02 13:07:22Z  MPommerenke
 * - MaPom: ‰nderungen wegen GSM:HSCSD
 * Revision 1.10  1999/09/10 14:12:01Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.9  1999/01/06 10:35:38  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.8  1997/10/24 12:33:52  hjortmann
 * - HJO/MaPom: KVP Pr¸fen auf Ebene1 Bereitschaft
 * Revision 1.7  1997/08/27 09:15:55  HJOrtmann
 * - HJO/MP: S10 f¸r M1/2 vorbereitet
 * Revision 1.6  1997/08/25 08:06:18  HJOrtmann
 * - HJO: Warnung raus
 * Revision 1.5  1997/08/22 13:37:17  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.4  1997/04/10 08:27:20  HJORTMANN
 * - HJO/MP: CIPMask fÅr Siemens S3,S4 setzen
 * Revision 1.3  1996/12/11 13:38:27  HJORTMANN
 * - HJO/MaPom: BC fÅr FaxG3 nicht Ñndern
 * Revision 1.2  1996/10/28 16:20:00  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.1  1996/10/25 10:09:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _GSM_H_
#define _GSM_H_

#include "capi20.h"

#define ISO3309_MODE_DEFAULT                   '0'
#define ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST    '1'
#define ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST   '2'
#define ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST   '3'
#define ISO3309_MODE_PPP_CRC_HSCSD             '4'   /*--- new crc, low byte first ---*/
#define ISO3309_MODE_OFF                       0
#define ISO3309_MODE_TEST_BIT                  0x80

unsigned int GSM_IsIncommingCallMobile(unsigned char BC[], unsigned char LLC[]);
unsigned int GSM_IsOutgoingCallMobile(unsigned int Controller, unsigned char *CalledPartyNumber);
unsigned int GSM_SwitchToPatchMobileMode(unsigned int Controller, unsigned int MobileMode);
unsigned char *GSM_GetMobileBC(int B1Proto, _cstruct BC, unsigned int Typ);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define CALL_TYPE__NORMAL       0   /*--- returnwerte der Analyse funktion ---*/
#define CALL_TYPE__GSM9600      1
#define CALL_TYPE__GSM38400     2
unsigned int GSM_AnalyseBC_LLC(unsigned char *ID);

/*----------- gsm_faci.c ----------*/
BOOL GSMFacilityInd (_cmsg *cmsg, unsigned int Function, unsigned int Param);

#if defined(MOBILE)
void GSM_SetCIPMask(_cdword CIPMask);
#endif


struct _facility_header {
    _cword ApplID;
};


struct _charging_info_increment {
    unsigned char PUCT[8];    /*----- wg. allign _transputer -----*/
    unsigned int acm1;
    unsigned int acm2;
    unsigned int ACMmax;
    unsigned int ccm1;
    unsigned int ccm2;
    unsigned short check;
};

struct _charging_info_change {
    unsigned char PUCT[8];    /*----- wg. allign _transputer -----*/
    union {
        unsigned short e[7];
        struct {
            unsigned short UnitsPerInterval;
            unsigned short SecondsPerInterval;
            unsigned short ScalingFactor;
            unsigned short UnitIncrement;
            unsigned short UnitsPerDataInterval;
            unsigned short SegmentsDataPerInterval;
            unsigned short InitialSecondsInterval;
        } GSM224;
    } u;
    unsigned int ACM;
    unsigned int ACMmax;
    unsigned short check;
};

struct _GSMGebuehrenInfo {
    struct _facility_header header;
    unsigned int Info;
    struct _charging_info_change charging_info_change;
    struct _charging_info_increment charging_info_increment;
};

struct _GSMPhoneBookEntry {
    struct _facility_header header;
    unsigned int  Handle;
    unsigned int  Info;
    unsigned char Len;
    unsigned int  Index;
    unsigned char *Number; /*--- string mit null byte ---*/
    unsigned int  Typ;
    unsigned char *Text; /*--- string mit null byte ---*/
};

struct _GSMPhoneBookCtrl {
    struct _facility_header header;
    unsigned int  Handle;
    unsigned int  Info;
    unsigned int  Anzahl;
    unsigned int  MaxTelefonLength;
    unsigned int  MaxNameLength;
    unsigned char *List;
};

struct _GSMNetListCtrl {
    struct _facility_header header;
    unsigned int Handle;
    unsigned short Anzahl;
};

struct _GSMNetListChange {
    struct _facility_header header;
    unsigned int Handle;
    unsigned char Status;
};

struct _GSMNetListEntry {
    struct _facility_header header;
    unsigned int Handle;
    unsigned char Status;
    unsigned char *longalpha;  /*--- cstruct ---*/
    unsigned char *shortalpha; /*--- cstruct ---*/
    unsigned long numeric;
};


struct _GSMRxLevelQuality {
    struct _facility_header header;
    unsigned short RxLevel;
    unsigned short RxQuality;
};

struct _GSMReceiveSMS {
    struct _facility_header header;
    unsigned int Status;
    unsigned int Handle;
    unsigned char *SMSData; /*--- cstruct ---*/
};

struct _GSMSendSMSConfirm {
    struct _facility_header header;
    unsigned int Handle;
    unsigned int Source;
    unsigned int Reason;
};

struct _GSMBatterieLevel {
    struct _facility_header header;
    unsigned int Status;
    unsigned int Prozent;
};

struct _GSMHandySerial {
    struct _facility_header header;
    unsigned int Info;
    unsigned char *Serial; /*--- cstruct ---*/
};

struct _GSMHandyVersion {
    struct _facility_header header;
    unsigned int Info;
    unsigned char *Version;
};

struct _GSMHandyModel {
    struct _facility_header header;
    unsigned int Info;
    unsigned char *Model;
};

struct _GSMHandyManufacturer {
    struct _facility_header header;
    unsigned int Info;
    unsigned char *Manufacturer;
};

struct _GSMNetzStatus {
    struct _facility_header header;
    unsigned int Status;
    unsigned char Location[3];
    unsigned char CellID[3];
};

struct _GSMATCommand {
    struct _facility_header header;
    unsigned char *AT;
};

struct _GSMSendPIN {
    struct _facility_header header;
    unsigned int Info;
};

struct _GSMError {
    unsigned int Function;
    unsigned int Cause;
    unsigned char *explain; /*--- text ---*/
};

#if defined(SAPI_1_INFO)
struct _GSMSAPI0x01 {
    unsigned char *DebugData; /*--- _cstruct ---*/
};
#endif /*--- #if defined(SAPI_1_INFO) ---*/

/*-------- in Ebene 1 definierte Funktionen ---------*/
unsigned int TestRegisterMask(unsigned long RegisterMask);
unsigned int GetGSMRxLevel(_cword ApplID);
unsigned int GetGSMManufacturer(_cword ApplID);
unsigned int GetGSMModel(_cword ApplID);
unsigned int GetGSMVersion(_cword ApplID);
unsigned int GetGSMSerial(_cword ApplID);
unsigned int GetGSMNetzStatus(_cword ApplID);
unsigned int GetGSMBatterieStatus(_cword ApplID);
unsigned int GetGSMGebuehrenInfo(_cword ApplID);

unsigned int ListPhoneBook(unsigned int ApplId);
unsigned int OpenPhoneBook(unsigned int ApplId, 
                           unsigned char *PhoneBook, 
                           unsigned int *Handle);
unsigned int ClosePhoneBook(unsigned int ApplId, 
                            unsigned int *Handle, 
                            unsigned int *Info);
unsigned int ClearPhoneBook(unsigned int ApplId, 
                           unsigned int *Handle, 
                           unsigned int *Info, 
                           unsigned int Index);
unsigned int ReadPhoneBook(unsigned int ApplId,
                           unsigned int *Handle, 
                           unsigned int *Info, 
                           unsigned int Index);
unsigned int WritePhoneBook(unsigned int ApplId, 
                            unsigned int *Handle, 
                            unsigned int *Info, 
                            unsigned int Index, 
                            unsigned char *Number, 
                            unsigned int Typ, 
                            unsigned char *Text);
unsigned int DailPhoneBook(unsigned int ApplId, unsigned char *Param);

unsigned int GSMNetListOpen(unsigned int ApplId, unsigned int *Handle);
unsigned int GSMNetListRead(unsigned int ApplId, unsigned int *Handle, unsigned int *Info, struct _GSMNetListEntry **GSMNetListEntry, unsigned int Index);
unsigned int GSMNetListChangeNet(unsigned int ApplId,  unsigned int *Handle, unsigned int *Info, unsigned int Index);
unsigned int GSMNetListClose(unsigned int ApplId, unsigned int *Handle, unsigned int *Info);

unsigned int GSMSendAT(_cword ApplId, _cstruct at);
#if defined(SAPI_1_INFO)
unsigned int GSMSendDebugInfo(_cword, _cstruct Param);
#endif /*--- #if defined(SAPI_1_INFO) ---*/

void GSM_InitSMSReceive(_cword ApplId, unsigned int DoRegister);
unsigned int SendSMS(_cword ApplId, _cstruct Param, unsigned int *Info);
unsigned int ConfirmReceivedSMS(_cword ApplId, unsigned int *Handle, unsigned int cause);

unsigned int GSM_SendPIN(_cword ApplId, unsigned int Typ, _cstruct Param);

unsigned int IsHandyConnected(void);


/*--- Siemens Service Schnittstelle ---*/
unsigned int SiemensServiceOpen(_cword ApplId, unsigned int Baud, unsigned int *Info);
unsigned int SiemensServiceWrite(_cword ApplId, _cstruct Data, unsigned int *Info);
unsigned int SiemensServiceClose(_cword ApplId, unsigned int *Info);

#define GSM_FACILITY_SELECT           257

/*--- general ---*/
#define GSM_FACI_REGISTER_GSM_SUPPORT 1 /*--- Register GSM Support ---*/

/*--- SMS ---*/
#define GSM_FACI_SEND_SMS             2 /*--- Send SMS ---*/
#define GSM_FACI_RECEIVE_SMS          3 /*--- Receive SMS ---*/

/*--- phone book managment (eignene) ---*/
#define GSM_FACI_LIST_PHONE_BOOK      63
#define GSM_FACI_OPEN_PHONE_BOOK      64
#define GSM_FACI_CLOSE_PHONE_BOOK     65
#define GSM_FACI_READ_PHONE_BOOK      66
#define GSM_FACI_WRITE_PHONE_BOOK     67
#define GSM_FACI_CLEAR_PHONE_BOOK     68
#define GSM_FACI_DAIL_PHONE_BOOK      69

/*--- supplementary Service ---*/
#define GSM_FACI_RX_LEVEL             70
#define GSM_FACI_BATTERIE_LEVEL       71
#define GSM_FACI_HANDY_SERIAL_NUMBER  73
#define GSM_FACI_HANDY_VERSION        74
#define GSM_FACI_HANDY_MODEL          75
#define GSM_FACI_HANDY_MANUFACTURER   76
#define GSM_FACI_HANDY_NETZ_STATUS    77

/*--- besondere services ---*/
#define GSM_FACI_AT_COMMAND           80

/*--- pin eingabe (kann jeder) ---*/
#define GSM_FACI_PIN                  81

/*--- Netzliste ---*/
#define GSM_FACI_NETLIST_OPEN         84
#define GSM_FACI_NETLIST_READ         85
#define GSM_FACI_NETLIST_CHANGENET    86
#define GSM_FACI_NETLIST_CLOSE        87

#define PIN_TYP_PIN_1                 11
#define PIN_TYP_PUK_1                 12
#define PIN_TYP_PIN_2                 17
#define PIN_TYP_PUK_2                 18
#define PIN_TYP_PH_SIM_PIN            5
#define PIN_TYP_PH_SIM_PUK            550
#define PIN_TYP_NTF_SIM_PIN           551
#define PIN_TYP_NTF_SIM_PUK           552
#define PIN_TYP_PH_NET_PIN            553
#define PIN_TYP_PH_NET_PUK            554
#define PIN_TYP_PH_SP_PIN             555
#define PIN_TYP_PH_SP_PUK             556
#define PIN_TYP_PH_CP_PIN             557
#define PIN_TYP_PH_CP_PUK             558
#define PIN_TYP_FEATURE_PIN           559
#define PIN_TYP_FEATURE_PUK           560

#if defined(SAPI_1_INFO)
#define GSM_FACI_SAPI_0x01            82
#endif /*--- #if defined(SAPI_1_INFO) ---*/

#define GSM_FACI_ERROR                83

/*--- Siemens Service Schnittstelle ---*/
#define GSM_FACI_SIEMENS_OPEN         100
#define GSM_FACI_SIEMENS_CLOSE        101
#define GSM_FACI_SIEMENS_READ         102
#define GSM_FACI_SIEMENS_WRITE        103

/*--- charging ---*/
#define GSM_FACI_CHARGING_INFO        1030
#define GSM_FACI_CHARGING_CHARGE      1031
#define GSM_FACI_CHANGE_CHARGE        72


/*--- bits for REGISTER GSM ---*/
#define GSM_SERVICE_GSM_CALLS       (1 <<  0)
#define GSM_SERVICE_SMS_READ        (1 <<  1)
#define GSM_SERVICE_SMS_SEND        (1 <<  2)
#define GSM_SERVICE_CALL_BROADCAST  (1 <<  3)
#define GSM_SERVICE_SUPLEMENTARY    (1 <<  4)
#define GSM_SERVICE_SIM_ACCESS      (1 <<  5)
#define GSM_SERVICE_STATE_IND       (1 <<  6)
#define GSM_SERVICE_SIM_IND         (1 <<  7)
#define GSM_SERVICE_PHONE_BOOK      (1 <<  8)
#define GSM_SERVICE_AT_COMMAND      (1 <<  9)
#define GSM_SERVICE_SAPI_0x01       (1 << 10)
#define GSM_SERVICE_ERROR           (1 << 11)
#define GSM_SERVICE_RESERVED_12     (1 << 12)
#define GSM_SERVICE_RESERVED_13     (1 << 13)
#define GSM_SERVICE_RESERVED_14     (1 << 14)
#define GSM_SERVICE_SIEMENS_SERVICE (1 << 15)

/*--- current implemented ---*/

#if defined(SAPI_1_INFO)
#define GSM_SERVICE_POSSIBLE (GSM_SERVICE_GSM_CALLS     |  \
                              GSM_SERVICE_SMS_READ      |  \
                              GSM_SERVICE_SMS_SEND      |  \
                              GSM_SERVICE_PHONE_BOOK    |  \
                              GSM_SERVICE_SUPLEMENTARY  |  \
                              GSM_SERVICE_STATE_IND       |  \
                              GSM_SERVICE_AT_COMMAND    |  \
                              GSM_SERVICE_ERROR           |  \
                              GSM_SERVICE_SIEMENS_SERVICE |  \
                              GSM_FACI_SAPI_0x01              \
                             ) 
#else /*--- #if defined(SAPI_1_INFO) ---*/
#define GSM_SERVICE_POSSIBLE (GSM_SERVICE_GSM_CALLS     |  \
                              GSM_SERVICE_SMS_READ      |  \
                              GSM_SERVICE_SMS_SEND      |  \
                              GSM_SERVICE_PHONE_BOOK    |  \
                              GSM_SERVICE_SUPLEMENTARY  |  \
                              GSM_SERVICE_STATE_IND       |  \
                              GSM_SERVICE_AT_COMMAND    |  \
                              GSM_SERVICE_SIEMENS_SERVICE |  \
                              GSM_SERVICE_ERROR              \
                             )
#endif /*--- #else ---*//*--- #if defined(SAPI_1_INFO) ---*/


#define GSM_ERROR_NO_ERROR                   0
#define GSM_ERROR_NO_CONNECTION_TO_PHONE     1
#define GSM_ERROR_PH_TA_LINK_RESERVED        2
#define GSM_ERROR_OPERATION_NOT_ALLOWED      3
#define GSM_ERROR_OPERATION_NOT_SUPPORT      4
#define GSM_ERROR_PH_SIM_PIN_REQUIRED        5
#define GSM_ERROR_SIM_NOT_INSERTED           10
#define GSM_ERROR_SIM_PIN_REQUIRED           11
#define GSM_ERROR_SIM_PUK_REQUIRED           12
#define GSM_ERROR_SIM_FAILURE                13
#define GSM_ERROR_SIM_BUSY                   14
#define GSM_ERROR_SIM_WRONG                  15
#define GSM_ERROR_INCORRECT_PASSWORD         16
#define GSM_ERROR_SIM_PIN_2_REQUIRED         17
#define GSM_ERROR_SIM_PUK_2_REQUIRED         18
#define GSM_ERROR_MEMORY_FULL                20
#define GSM_ERROR_INVALID_INDEX              21
#define GSM_ERROR_NOT_FOUND                  22
#define GSM_ERROR_MEMORY_FAILURE             23
#define GSM_ERROR_TEXT_TOO_LONG              24
#define GSM_ERROR_INV_CHAR_IN_TEXT           25
#define GSM_ERROR_DIAL_STRING_TOO_LONG       26
#define GSM_ERROR_INV_CHAR_IN_DIAL           27
#define GSM_ERROR_NO_NETWORK_SERVICE         30
#define GSM_ERROR_NETWORK_TIMEOUT            31

#define GSM_ERROR_UNKNOWN                    100
#define GSM_ERROR_ENTRY_EMPTY                101
#define GSM_ERROR_NO_MEMORY                  102 /*--- nicht mit CA_FREE freigeben ---*/

#define GSM_ERROR_PHONE_FAILURE              256

#define GSM_ERROR_CALL_BARRED_BY_BLACKLIST   512
#define GSM_ERROR_PHONE_LINK_RESERVED        513
#define GSM_ERROR_INVALID_DIAL_STRING        514
#define GSM_ERROR_PHONE_BUSY                 515

#define GSM_ERROR_PH_SIM_PUK_REQUIRED        550
#define GSM_ERROR_NTF_SIM_PIN_REQUIRED       551
#define GSM_ERROR_NTF_SIM_PUK_REQUIRED       552
#define GSM_ERROR_PH_NET_PIN_REQUIRED        553
#define GSM_ERROR_PH_NET_PUK_REQUIRED        554
#define GSM_ERROR_PH_SP_PIN_REQUIRED         555
#define GSM_ERROR_PH_SP_PUK_REQUIRED         556
#define GSM_ERROR_PH_CP_PIN_REQUIRED         557
#define GSM_ERROR_PH_CP_PUK_REQUIRED         558
#define GSM_ERROR_FEATURE_PIN_REQUIRED       559
#define GSM_ERROR_FEATURE_PUK_REQUIRED       560

/*--- F¸r_SMS_sind_folgende_CMS_Fehler_definiert: ---*/        
#define GSM_ERROR_ME_FAILURE                 300
#define GSM_ERROR_SMS_SERVICE_OF_ME_RESERVED 301
#define GSM_ERROR_SMS_OPERATION_NOT_ALLOWED  302
#define GSM_ERROR_OPERATION_NOT_SUPPORTED    303
#define GSM_ERROR_INVALID_PDU_PARAMETER      304
#define GSM_ERROR_INVALID_TEXT_MODE          305
#define GSM_ERROR_SMS_SIM_NOT_INSERTED       310
#define GSM_ERROR_SIM_PIN_NECESSARY          311
#define GSM_ERROR_PH_SIM_PIN_NECESSARY       312
#define GSM_ERROR_SMS_SIM_FAILURE            313
#define GSM_ERROR_SMS_SIM_BUSY               314
#define GSM_ERROR_SMS_SIM_WRONG              315


#endif
