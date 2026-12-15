#ifndef LINUX_AVM_DECT_API_H
#define LINUX_AVM_DECT_API_H

#if !defined(AVM_STUB) 
#if ! defined(___linux_packed___)
  #define ___linux_packed___   __attribute__((packed))
#endif
#else
  #define ___linux_packed___
  #pragma pack(push)
  #pragma pack(1)
#endif

/* Parameter fuer api_fp */

#define DECT_DATA_MODE_UOTA_STOP         0
#define DECT_DATA_MODE_UOTA_START        1
#define DECT_DATA_MODE_UOTA_ABORT        2
#define DECT_DATA_MODE_FAST_DLC_STOP     4
#define DECT_DATA_MODE_FAST_DLC_START    5
#define DECT_DATA_MODE_FAST_UOTA_STOP    6
#define DECT_DATA_MODE_FAST_UOTA_START   7

#define MUTE_MODE_UNMUTE                                    0
#define MUTE_MODE_MUTE                                      0x80

/* primitives to from api_fp (nur noch fuer dect_io Treiber) */

#define DECT_API_REJECT_IND               0x2F82
#define DECT_API_CONNECT_IND              0x2F83
#define DECT_API_CONNECT_REQ              0x2F84
#define DECT_API_RELEASE_REQ              0x2F85
#define DECT_API_RELEASE_IND              0x2F86
#define DECT_API_RELEASE_CFM              0x2F87
#define DECT_API_REJECT_REQ               0x2F8E
#define DECT_API_DATA_IND                 0x2F95
#define DECT_API_CONNECT_CFM              0x2F9B
#define DECT_API_SETUP_ADVANCED_REQ 	  0x2FA9
#define DECT_API_SETUP_ADVANCED_IND 	  0x2FDE

/*** temperature ***/

#define INVALID_TEMP 0xff

/*** general ***/ 

#define DECT_STATUS_UNDEFINED   0
#define DECT_STATUS_ON          1
#define DECT_STATUS_OFF         2


/* DECT-UI Kommandos */
#define DECT_UI_ESC_TO_PROP_CMD_PP_PROP             0x01
#define DECT_UI_ESC_TO_PROP_CMD_CHARSET_PROP        0x02
#define DECT_UI_ESC_TO_PROP_CMD_VERSION             0x03
#define DECT_UI_ESC_TO_PROP_CMD_TESTMODE_REQ        0x76
#define DECT_UI_ESC_TO_PROP_CMD_TESTMODE_CFM        0x77
#define DECT_UI_ESC_TO_PROP_CMD_CONN_STATUS_REQ     0x78
#define DECT_UI_ESC_TO_PROP_CMD_CONN_STATUS_CFM     0x79
#define DECT_UI_ESC_TO_PROP_CMD_SELECT_FIRMWARE     0x7a
#define DECT_UI_ESC_TO_PROP_CMD_RESTART             0x7b
#define DECT_UI_ESC_TO_PROP_CMD_UPDATE_INFO_REQ     0x7c
#define DECT_UI_ESC_TO_PROP_CMD_UPDATE_INFO_CFM     0x7d
#define DECT_UI_ESC_TO_PROP_CMD_CRC_REQ             0x7e
#define DECT_UI_ESC_TO_PROP_CMD_CRC_CFM             0x7f
#define DECT_UI_ESC_TO_PROP_CMD_PROPRIETARY_CALL_CLASS      0x80
#define DECT_UI_ESC_TO_PROP_CMD_DRAW_SEMIPERMANENT          0x82
#define DECT_UI_ESC_TO_PROP_CMD_FACILITY_TRANSACTION_CFM    0x83
#define DECT_UI_ESC_TO_PROP_CMD_STATUS_ICONS        0x85


/* DECT-UI Kommando DECT_AVM_ESC_TO_PROP_CMD_PP_PROP */
#define DECT_UI_PP_PROP_PICTURE 0x01

/* additional terminal capabilities */
#define DECT_PP_CAPABILITIES_NONE                        0x00
#define DECT_PP_CAPABILITIES_NO_EMISSION                 0x01
#define DECT_PP_CAPABILITIES_CATIQ_20                    0x02
#define DECT_PP_CAPABILITIES_PICTURE                     0x04
#define DECT_PP_CAPABILITIES_REPEATED_PP                 0x08
#define DECT_PP_CAPABILITIES_SIEMENS_NO_GRAPHIC_HEADLINE 0x40
#define DECT_PP_CAPABILITIES_SIEMENS_12_HRS              0x80

#define DECT_PP_FLAGS_NONE                      0x0000
#define DECT_PP_FLAGS_MASK_EXTERN               0x00ff
#define DECT_PP_FLAGS_ALREADY_LOCATED           0x0001
#define DECT_PP_FLAGS_INTERN_LOCATE_SCANNED     0x0100

typedef enum {
    DECT_PCM_SERVICE_AUDIO = 0,
    DECT_PCM_SERVICE_CNTRL_DATA = 1,    /* obsolet? */
    DECT_PCM_SERVICE_PICTURED = 2,
    DECT_PCM_SERVICE_FAST_UOTA = 3,
    /* to be continued */
} dect_pcm_service_t;

/*-------------------------------------------------------------------------------------*\
 * DECT monitor API
\*-------------------------------------------------------------------------------------*/

typedef struct       /* rf data, handset dependent */ 
{
    unsigned char pp_id;
    unsigned char slot;
    unsigned char carrier;
    unsigned char rssi_avg_rx;
    unsigned short crc_errors_avg; 
    unsigned char  encryption; 
} ___linux_packed___ monitor_data_pp_radio_t;

typedef enum
{                         /* length */ 
    MON_ID_TEMP     = 1 | ( 2 << 8 ),
    MON_ID_RFPI     = 2 | ( 5 << 8 ),    
    MON_ID_PP_RADIO = 3 | ( 4 << 8 ),    
    N_MON_IDS,    
    MON_ID_INVALID  = 0xff | ( 2 << 8 ),    
} _monitor_type_id_t;

typedef enum
{
    MONITOR_SLOT_TYPE_UNUSED = 0,
    MONITOR_SLOT_TYPE_FULL,
    MONITOR_SLOT_TYPE_LONG,
}  monitor_slot_type_t;

typedef unsigned short monitor_type_id_t;

typedef struct 
{
  unsigned char dummy_bearer_carrier;         /* 0..9 */ 
  unsigned char dummy_bearer_slot;            /* 0..11 */ 
  unsigned char interference[10];             /* Störpegel, Kanal [0..9] slots nur gueltig, wenn kanal < 10  */
  unsigned char temp;                         /* Grad Celsius */ 
  unsigned char eco_level;                    /* aktuelle Sendereduktion: 0: max tx level; 3: min tx level */
} ___linux_packed___ monitor_dect_status_cfm_t;

typedef struct 
{
    unsigned char pp_id;
} ___linux_packed___ monitor_pp_status_req_t;

typedef monitor_data_pp_radio_t monitor_pp_status_cfm_t;

typedef struct 
{
    unsigned char pp_id;
    unsigned char mode;                     /* 0: local request; 1: remote request */
} ___linux_packed___ monitor_conn_status_req_t;

typedef struct 
{
    unsigned char pp_id;
    unsigned char mode;                     /* 0: local request; 1: remote request */
    unsigned char slot;
    unsigned char carrier;
    unsigned char encryption; 
    unsigned char slot_type;                /* monitor_slot_type_t */
    unsigned char rssi[10];
    unsigned short a_crc_err;
    unsigned short x_crc_err;
    unsigned short z_crc_err;
    unsigned short q1_err;
    unsigned short q2_err;
    unsigned short rx_bframe;
    unsigned short handover;
    unsigned short slide_err;
    unsigned short sync_err;
    unsigned short rel_duration;
    unsigned long abs_duration;
    unsigned long BER;                  /* to check */
} ___linux_packed___ monitor_conn_status_cfm_t;

typedef struct 
{
    unsigned char pp_id;
    unsigned char mode;         /* bit0: tx; bit1: rx */
    unsigned char pcm_slot;     /* 1 - 3 */
    unsigned short pattern;     /* for tx and rx */
} ___linux_packed___ monitor_testmode_req_t;

typedef struct 
{
    unsigned char pp_id;
    unsigned char mode;         /* bit0: tx; bit1: rx */
} ___linux_packed___ monitor_testmode_cfm_t;

typedef struct 
{
    unsigned short primitive;
    unsigned char data[0];
} monitor_api_msg_t;


#define GET_INFO_LEN( id ) (( id >> 8 ) & 0xff )

#if defined(AVM_STUB) 
  #pragma pack(pop)
#endif

#endif
