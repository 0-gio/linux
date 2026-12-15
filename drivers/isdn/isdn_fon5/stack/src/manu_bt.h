/*-------------------------------------------------------------------------------------*\

    $Id: manu_bt.h 1.8 2003/07/31 10:20:38Z mpommerenke Exp $

    $Log: manu_bt.h $
    Revision 1.8  2003/07/31 10:20:38Z  mpommerenke

\*-------------------------------------------------------------------------------------*/
#ifndef _manu_bt_h_
#define _manu_bt_h_

#include "btconst.h"
#include "bttypes.h"
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define BT_MAX_CONNECTION_STATISTICS   7

struct BT_ConnectionStatistic {
    unsigned char   BDAddr[6];
    int             Sendeleistung;
    int             Empfangsfeldstaerke;
    int             SignalRauschAbstand;
    unsigned        QualitaetDerVerbindung;
    unsigned        AnzahlRxFehler;
    unsigned        AnzahlTxFehler;
    unsigned        AnzahlRxPakete;
    unsigned        AnzahlTxPakete;
    unsigned        AnzahlRxBytes;
    unsigned        AnzahlTxBytes;
    unsigned        Verbindungszeit;
    char            *Geraetename;
};

struct DeviceInformation {
    unsigned char BDAddr[6];
    /* Remote_Name_Request */
    char     Devicename[250];
    /* Read_Remote_Supported_Features */
    unsigned char LmpFeatures[8];
    /* Read_Remote_Version_Information */
    unsigned HciVersion;
    unsigned HciRevision;
    unsigned LmpVersion;
    unsigned LmpSubversion;
    unsigned Manufacturer;
    /* SDP */
    unsigned CmtpNotSupported;
    unsigned CmtpPsm;
    unsigned CmtpVersion;
    char     CmtpServicename[256];
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define BT_MAX_ADDRESS_ENTRIES  40

struct BT_AddressEntry {
    unsigned char   BDAddr[6];
    char            *Geraetename;
};

typedef enum ManuBtErrors_t_ {
    MBT_OKAY,
    MBT_REMOTE_DEVICE_NOT_FOUND,
    MBT_INVALID_PIN,
    MBT_UNABLE_TO_CREATE_CONNECTION,
    MBT_CONNECTION_REJECTED,
    MBT_REMOTE_DEVICE_INCOMPATIBLE,
    MBT_ALREADY_CONNECTED,
    MBT_NOT_CONNECTED,
    MBT_NOT_ALLOWED_IN_CURRENT_STATE,
    MBT_CONNECTION_BROKEN,
    MBT_UNKNOWN_ERROR               = 0x8000,
    MBT_RESOURCE_ERROR,
    MBT_INVALID_PARAMS
} MBT_ERR_t;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BT_err_t BT_ManagerInit(void);

/* Accesspoint & Client */
unsigned BT_OpenTestHCI(void);
void     BT_CloseTestHCI(void);
unsigned BT_WriteTestHCI(unsigned char *Cmd, unsigned CmdLength);
unsigned BT_WriteLocalDeviceName(char *Name);
unsigned BT_ReadConnectionStatistics(struct BT_ConnectionStatistic *Table, 
                                     unsigned MaxConnectionStatisticsEntryCount,
                                     void (*StatisticsComplete)(unsigned int, struct BT_ConnectionStatistic *));

/* Accesspoint */
unsigned BT_WriteConnectionSettings(unsigned InquiryScanEnable, 
                                    unsigned UnknownBtDeviceEnable, 
                                    unsigned IsdnEnable);
void     BT_ReadConnectionSettings(unsigned *InquiryScanEnable, 
                                   unsigned *UnknownBtDeviceEnable, 
                                   unsigned *IsdnEnable);
unsigned BT_TestPIN(unsigned char *PIN, unsigned PINLength);
unsigned BT_WritePIN(unsigned char *PIN, unsigned PINLength);
unsigned BT_ReadConnectionTable(struct BT_AddressEntry *Table, 
                                unsigned MaxConnectionTableEntryCount);
unsigned BT_WriteConnectionTable(struct BT_AddressEntry *Table, 
                                 unsigned MaxConnectionTableEntryCount);
unsigned BT_AccessLocalDeviceInfo(void);
void     BT_Write_Temp_BD_ADDR(unsigned char *BD_ADDR);

/* Client */
unsigned BT_StartInquirySearch(unsigned long Zeitlimit, 
                               unsigned SearchParam);
unsigned BT_StopInquirySearch(void);
unsigned BT_StartConnection(unsigned char *BDAddr, 
                            unsigned char *PIN, 
                            unsigned PINLength);
unsigned BT_StopConnection(void);
unsigned BT_RemoteDeviceInfo(unsigned char *BDAddr);
unsigned BT_LocalDeviceInfo(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtHciCommandInd(unsigned char *Cmd, unsigned CmdLength);
void MANU_BtStatisticsInd(unsigned NumStatistics, struct BT_ConnectionStatistic *BT_ConnectionStatisticsBuffer);
void MANU_BtAccessDeviceInfoInd(unsigned Result,
                                unsigned BTError,
                                struct DeviceInformation *DevInfo);

#endif /* ifndef _manu_bt_h_ */
