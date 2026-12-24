#define TRUE 1
#define FALSE 0

#define SHIFT_ONE_BYTE                  ((u8)0x08)
#define ZERO_LENGTH                     ((u8)0x00)
#define LENGTH_OF_LENGTH                ((u8)0x01)
#define LENGTH_OF_DECT_IE_AND_LENGTH    ((u8)2)
#define ONE_OCTET_LENGTH                ((u8)1)
#define ACIP_IE_HEADER_LENGTH           ((u8)3)
#define CODESET_OTHER                   ((u8)001)
#define VARIABLE_LENGTH                 ((u8)0x01)
#define FA_VARIABLE_LENGTH              ((u8)0x02)
#define FIXED_LENGTH                    ((u8)0x03)
#define FA_FIXED_LENGTH                 ((u8)0x04)

/******************************************************************************
/
/   The following the sizes of the DLC frame header (address, control and 
/   address fields), frame tail (checksum), and maximum size of the frame
/   information.
/
*****************************************************************************/
#define FTDL_SIZE_OF_FRAME_HEADER       (u8) 0x03
#define FTDL_SIZE_OF_FRAME_TAIL         (u8) 0x02
#define FTDL_SIZE_OF_FRAME_INFO         (u8) 0x3F

/* Number of fill bytes required to complete an I-frame if the full length of DLC_FRAME_INFO_SIZE is
   used for layer 3 information elements */
#define NUMOF_FILL_BYTES                2

/* Peer to peer header length */
#define OS_PTP_HEADER_LEN               2

#define DLC_FRAME_INFO_SIZE             FTDL_SIZE_OF_FRAME_INFO
/* Maximum amount of Layer 3 information (without header) in a Frame, supported by the DLC. */
#define SIZEOF_DLC_MAX_INFO_LENGTH      (DLC_FRAME_INFO_SIZE - OS_PTP_HEADER_LEN)

#define MSG_CLMS_MAX_DATA_LENGTH        ((u8)0x14)
#define MAX_ACIP_IE_LENGTH              ((SIZEOF_DLC_MAX_INFO_LENGTH - sizeof(iwu_ie_t)) - 1)     /* -1 for ACIP protocol revision byte */
#define MAX_ACIP_INFO_LENGTH            (MAX_ACIP_IE_LENGTH - 4)     /* -4 for ACIP header */
#define MAX_DECT_IE_LENGTH              SIZEOF_DLC_MAX_INFO_LENGTH
#define SIZEOF_ACIP_VERSION             ((u8)2)
#define SIZEOF_CALLED_PARTY_ADDRESS     ((u8)34)       /* implementation specific ! */
#define SIZEOF_SPARE_FIELD              (FTDL_SIZE_OF_FRAME_TAIL + NUMOF_FILL_BYTES)

#define SIZEOF_DECT_MESSAGE             (sizeof(service_header_t) + SIZEOF_DLC_MAX_INFO_LENGTH + SIZEOF_SPARE_FIELD)
#define MAX_DECT_MESSAGE_SIZE           SIZEOF_DECT_MESSAGE

/*      function return values */
#define IE_NOT_FOUND                    ((u8)0x00)
#define ACIP_EMC                        ((u8)0x01)
#define ALIEN_EMC                       ((u8)0x00)

/* Return Values */
#define ACIP_IE_FOUND                           ((u8)0x00)
#define ACIP_IE_NOT_FOUND                       ((u8)0x01)
#define ACIP_INV_PROT_REVISION                  ((u8)0x02)
#define ACIP_INV_PROT_VERSION                   ((u8)0x03)
#define ACIP_NOT_SUCCESS                        ((u8)0x04)
#define ACIP_SUCCESS                            ((u8)0x05)
#define ACIP_OUT_OF_DATA                        ((u8)0x06)
#define ACIP_OUT_OF_SPACE                       ((u8)0x07)
#define ACIP_RANGE_OVERFLOW                     ((u8)0x08)
#define ACIP_ASSERTED                           ((u8)0xFF)


/* DECT specific stuff ---------------------------------------------------- */
/*      bit masks for information extraction */
#define FIXED_LENGTH_BIT                        ((u8)0x80)
#define LENGTH_INDICATOR_BITS                   ((u8)0xf0)
#define DOUBLE_OCTET_INDICATOR                  ((u8)0xe0)
#define EXTENSION_BIT                           ((u8)0x80)

#define MSG_INFO_EL_IWU_TO_IWU                  ((u8)0x77)
#define MSG_INFO_EL_ESCAPE_TO_PROP              ((u8)0x7B)

#define MSG_IWU_PD_USER_SPECIFIC                ((u8)0x80)
#define MSG_IWU_PD_CATIQ                        ((u8)0x83)
#define MSG_IWU_DISCR_TYPE_EMC                  ((u8)0x81)
#define MSG_ESC_TO_PROP_DISCR_TYPE_EMC          ((u8)0x81)

/* message type declarations -----------------------------------------------*/

/*      prETS 300175-5  7.5.2.  */
#define CODESET_MASK                            ((u8)0x07)
#define LOCKING_BIT_MASK                        ((u8)0x08)
#define SHIFT_ELEMENT_MASK                      ((u8)0xf0)
#define SHIFT_ELEMENT                           ((u8)0x90)
#define LOCKING                                 ((u8)0x00)
#define NON_LOCKING                             ((u8)0x08)
#define CODESET_0                               ((u8)0x00)

#define MSG_INFO_EL_FILL_BYTE                   ((u8)0x98)

#define DISCRIMINATOR_TYPE_USER                 ((u8)0x80)

/* --- ACIP CLMS defines ------------------------------------- */
#define ACIP_MAX_CLMS_DATA_PART_LENGTH  ((u8)20)     /* see [3]: message from byte n to n + 19 */

#define ACIP_CLMS_CALLING_PTY           ((u8)0x00)   /* CLMS Calling Party Number */
#define ACIP_CLMS_PSNSS_STATUS          ((u8)0x01)   /* CLMS PSN Supplementary Services Status */
#define ACIP_CLMS_SYSTEM_INFO           ((u8)0x02)   /* CLMS System Information */
#define ACIP_CLMS_TAM_DISPLAY_INFO      ((u8)0x03)   /* CLMS TAM Display Information */
#define ACIP_CLMS_TAM_STATUS_INFO       ((u8)0x04)   /* CLMS TAM Status Information */
#define ACIP_CLMS_CALLING_PTY_NAME      ((u8)0x05)   /* CLMS Calling Party Name */
#define ACIP_CLMS_SMS_INFO              ((u8)0x06)   /* CLMS SMS Information */
#define ACIP_CLMS_TAM_RECORDING_STATUS  ((u8)0x07)   /* CLMS TAM Recording Status */
#define ACIP_CLMS_SYNC                  ((u8)0x08)   /* CLMS Synchronisation */
#define ACIP_CLMS_LLID_ALLOCATION       ((u8)0x09)   /* CLMS Synchronisation */
#define ACIP_CLMS_CALL_LIST_INFO        ((u8)0x0A)   /* CLMS Call List Info */
#define ACIP_CLMS_MWI_INFO              ((u8)0x0B)   /* CLMS MWI Information */


/* --- more ACIP specific ------------------------------------- */
#define ACIP_PROTOCOL_VERSION           ((u16)0x00D5)
#define ACIP_PROTOCOL_REVISION          ((u8)0x00)
#define ACIP_PROTOCOL_VERSION_MSK_0     ((u16)0xFF00)
#define ACIP_PROTOCOL_VERSION_MSK_1     ((u16)0x00FF)

#define ACIP_F_BIT                      ((u8)0x80)
#define ACIP_V_BIT                      ((u8)0x00)

#define ACIP_FIXED_LENGTH_BIT_IN_FA_MSK ((u8)0x80)
#define ACIP_FIXED_LENGTH_BIT_IS_SET    ((u8)0x80)

/* --- Feature Type ------------------------------------------- */
#define ACIP_MAIN_FT                       ((u8)0x00)
#define ACIP_PSNSS_FT                      ((u8)0x01)
#define ACIP_CALL_ORIENTED_FT              ((u8)0x02)
#define ACIP_MOBILITY_FT                   ((u8)0x03)
#define ACIP_SYSTEM_DATA_FT                ((u8)0x04)
#define ACIP_USER_DATA_FT                  ((u8)0x05)
#define ACIP_TAM_FT                        ((u8)0x06)

/* --- Feature Element ---------------------------------------- */
#define ACIP_MAIN_FE                       ((u8)0x00)
#define ACIP_MS_SUBSCRIBER_NUMBER_FE       ((u8)0x01)

/* Feature Elements */
#define ACIP_COS_LOUDSPEAKER_FE                      ((u8)0x01)
#define ACIP_COS_CALL_PARTY_IDENTIFIER_FE            ((u8)0x20)
#define ACIP_COS_UPLANE_RESTRICTION_FE               ((u8)0x21)
#define ACIP_COS_CALL_ACTION_FE                      ((u8)0x22)
#define ACIP_COS_CAUSE_FE                            ((u8)0x23)
#define ACIP_COS_COLLECTIVE_RINGING_FE               ((u8)0x24)
#define ACIP_COS_CONNECTED_PARTY_NUMBER_FE           ((u8)0x25)
#define ACIP_COS_EMERGENCY_CALL_FE                   ((u8)0x26)
#define ACIP_COS_EXCHANGE_LINE_IDENTIFIER_FE         ((u8)0x27)
#define ACIP_COS_UPLANE_RESOURCE_FE                  ((u8)0x28)
#define ACIP_COS_CONFERENCE_ADD_PARTY_FE             ((u8)0x29)
#define ACIP_COS_CONFERENCE_REMOVE_PARTY_FE          ((u8)0x2A)
#define ACIP_COS_SNOOP_PARTY_FE                      ((u8)0x2B)
#define ACIP_COS_GRAB_PARTY_FE                       ((u8)0x2C)
#define ACIP_COS_GRAB_PEER_OF_PARTY_FE               ((u8)0x2D)
#define ACIP_COS_CONNECTION_INFO_FE                  ((u8)0x2E)
#define ACIP_COS_AVAILABLE_TERMINAL_INFORMATION_FE   ((u8)0x2F)
#define ACIP_COS_CALLING_PARTY_NAME_FE               ((u8)0x30)
#define ACIP_COS_CALL_CANCEL_FE                      ((u8)0x31)
#define ACIP_COS_CALL_RESTRICTION_FE                 ((u8)0x32)
#define ACIP_COS_DIVERSION_INFO_FE                   ((u8)0x33)
#define ACIP_COS_CONNECTION_MODIFICATION_FE          ((u8)0x34)

/* --- Feature Action ----------------------------------------- */
#define ACIP_CAPABILITY_REQ_FA             ((u8)0x00)
#define ACIP_FACILITY_REQ_FA               ((u8)0x01)
#define ACIP_GET_REQ_FA                    ((u8)0x02)
#define ACIP_SET_REQ_FA                    ((u8)0x03)
#define ACIP_RESET_REQ_FA                  ((u8)0x04)
#define ACIP_CAPABILITY_CFM_FA             ((u8)0x05)
#define ACIP_CAPABILITY_REJ_FA             ((u8)0x06)
#define ACIP_FACILITY_CFM_FA               ((u8)0x07)
#define ACIP_FACILITY_REJ_FA               ((u8)0x08)
#define ACIP_GET_CFM_FA                    ((u8)0x09)
#define ACIP_GET_REJ_FA                    ((u8)0x0A)
#define ACIP_SET_CFM_FA                    ((u8)0x0B)
#define ACIP_SET_REJ_FA                    ((u8)0x0C)
#define ACIP_RESET_CFM_FA                  ((u8)0x0D)
#define ACIP_RESET_REJ_FA                  ((u8)0x0E)
#define ACIP_GENERAL_REJ_FA                ((u8)0x0F)
#define ACIP_NOTIFY_FA                     ((u8)0x10)
#define ACIP_ACCEPT_CALL_FA                ((u8)0x11)
#define ACIP_ESCAPE_FA                     ((u8)0x9F)

/* --- Main FT Notification Identifier  ----------------------------------- */
#define ACIP_CNT_CST_CONFIG_NFY            ((u8)0x00)

/* --- Calling Party Number ------------------------------------------ */
#define MSG_CPN_TON_UNKNOWN                     ((u8)0x00)
#define MSG_CPN_NMPLAN_UNKNOWN                  ((u8)0x00)

/* --- ACIP typen ------------------------------------- */
typedef unsigned char   u8;
typedef unsigned short  u16;
typedef unsigned int    u32;
typedef u8      bf8_t;
typedef u8      seos_proc_h_t;
typedef u16     msg_index_t;

typedef enum
{
  ACIP_SWISSVOICE_CST = 0x00,
  ACIP_ASCOM_CST    = 0x00,
  ACIP_SWATCH_CST,
  ACIP_DTAG_CST,
  ACIP_SWISSCOM_CST,
  ACIP_BELGACOM_CST,
  ACIP_TELENET_CST,
  ACIP_TELECOM_IT_CST,
  ACIP_ANY_CST,
  ACIP_BT_CST,
  ACIP_MATAV_CST,
  ACIP_FT_CST,
  ACIP_AUERSWALD_CST,
  ACIP_AT_CST,
  ACIP_VT_CST,
  ACIP_NUMOF_CST,
  ACIP_INITIAL_BACKUP_CST=0xFF
} acip_customer_t;

typedef enum
{
  ACIP_SWITZERLAND_CNT  = 0x00,
  ACIP_GERMANY_CNT,
  ACIP_ITALY_CNT,
  ACIP_FRANCE_CNT,
  ACIP_UNITED_KINGDOM_CNT,
  ACIP_AUSTRIA_CNT,
  ACIP_BELGIUM_CNT,
  ACIP_NETHERLANDS_CNT,
  ACIP_LUXEMBOURG_CNT,
  ACIP_FINLAND_CNT,
  ACIP_SWEDEN_CNT,
  ACIP_NORWAY_CNT,
  ACIP_SPAIN_CNT,
  ACIP_PORTUGAL_CNT,
  ACIP_DENMARK_CNT,
  ACIP_IRELAND_CNT,
  ACIP_POLAND_CNT,
  ACIP_CZECH_REPUBLIC_CNT,
  ACIP_HUNGARY_CNT,
  ACIP_GREECE_CNT,
  ACIP_TURKEY_CNT,
  ACIP_SLOVENIA_CNT,
  ACIP_SLOVACIAN_REPUBLIC_CNT,
  ACIP_CROATIA_CNT,
  ACIP_ANY_CNT,
  ACIP_SOUTH_AFRICA_CNT,
  ACIP_NUMOF_CNT,
  ACIP_INITIAL_BACKUP_CNT=0xFF
} acip_country_t;

typedef union
{
    struct
    {
        bf8_t  sei     : 8; /* ??? */
        bf8_t  sti     : 3; /* service type identifier */
        bf8_t  psi     : 4; /* protocol type identifier */
        bf8_t  of      : 1; /* originator flag */
    } as_bits;

    struct
    {
        bf8_t  sei     : 8;
        bf8_t  of_sapi : 8;
    } as_bytes;
    u16  as_word;

} service_endpoint_t;

typedef service_endpoint_t * service_endpoint_p_t;

typedef union
{
    struct
    {
        u8  link;
        u8  adpcm;
    } as_bytes;
    u16  as_word;

} upl_info_t;

typedef upl_info_t * upl_info_p_t;

typedef struct
{
    u16                 length;
    upl_info_t          upl_info;
    service_endpoint_t  service_endpoint;
    u16                 dummy;
    seos_proc_h_t       h_source;
    u8                  message_type;

} service_header_t;

typedef service_header_t * service_header_p_t;


typedef struct
{
  service_header_t msg_header;
  u8               info_element[MAX_DECT_IE_LENGTH];
} msg_t;

typedef msg_t * msg_p_t;

typedef struct
{
  service_header_t msg_header;
  u16              short_address;
  u8               bit_length;
  u8               acip_clms_ie[MSG_CLMS_MAX_DATA_LENGTH];
} clms_fixed_message_t;

typedef clms_fixed_message_t * clms_fixed_message_p_t;

typedef u8  acip_ft_t;
typedef u8  acip_fe_t;
typedef u8  acip_fa_t;
typedef acip_fa_t * acip_fa_p_t;
typedef u8  acip_error_t;

typedef struct
{
  u8          length;
  u8          id_and_type;
  u8          cp_address[SIZEOF_CALLED_PARTY_ADDRESS];
} __attribute__((packed)) phone_number_t;

typedef       phone_number_t * phone_number_p_t;
typedef const phone_number_t * const_phone_number_p_t;

typedef struct
{
  u8          name;
  u8          length;
} empty_ie_t;


typedef struct
{
  u8 identifier;
  u8 length;
  u8 protocol_discriminator;
  u8 discriminator_type;
  u8 emc[SIZEOF_ACIP_VERSION];
} __attribute__((packed)) iwu_ie_t;

typedef iwu_ie_t * iwu_ie_p_t;

typedef struct
{
  u8 name;
  u8 length;
  u8 prot_discr;
  u8 discr_type;
  u8 emc[SIZEOF_ACIP_VERSION];
} __attribute__((packed)) iwu_t;

typedef iwu_t * iwu_p_t;

typedef struct
{
  u8 identifier;
  u8 length;
  u8 discriminator_type;
  u8 emc[SIZEOF_ACIP_VERSION];
} __attribute__((packed)) esc_ie_t;

typedef esc_ie_t * esc_ie_p_t;

typedef struct
{
  iwu_ie_t  iwu_header;
  u8        acip_protocol_revision;
  u8        info_elements[MAX_ACIP_IE_LENGTH];
} __attribute__((packed)) acip_iwu_buffer_t;

typedef acip_iwu_buffer_t * acip_iwu_buffer_p_t;

typedef struct
{
  esc_ie_t  esc_header;
  u8        acip_protocol_revision;
  u8        info_elements[MAX_ACIP_IE_LENGTH];
} __attribute__((packed)) acip_esc_buffer_t;

typedef acip_esc_buffer_t * acip_esc_buffer_p_t;

typedef u8 acip_buffer_t[MAX_DECT_IE_LENGTH];

typedef u8 * acip_buffer_p_t;

typedef struct
{
  u8        emc[2];
  u8        revision_number;
  acip_ft_t acip_feature_type;
  acip_fe_t acip_feature_element;
  acip_fa_t acip_feature_action;
} __attribute__((packed)) acip_header_t;

typedef acip_header_t * acip_header_p_t;

typedef struct
{
  acip_ft_t acip_feature_type;
  acip_fe_t acip_feature_element;
  acip_fa_t acip_feature_action;
  union
  {
    struct              /* data of variable length ACIP info element */
    {
      u8 length;
      u8 variable_info[MAX_ACIP_INFO_LENGTH];
    } variable_length_data;
    u8 fixed_length_data;   /* data of fixed length ACIP info element */
  } acip_info;
} __attribute__((packed)) acip_ie_t;

typedef acip_ie_t * acip_ie_p_t;

typedef struct
{
  acip_fa_t acip_feature_action;
  u8        length;
  u8        variable_info[MAX_ACIP_INFO_LENGTH];
} __attribute__((packed)) acip_fa_escape_t;

typedef acip_fa_escape_t * acip_fa_escape_p_t;

typedef struct
{
  u8 ie;
  u32 time;
  bf8_t time_valid:1;
  bf8_t netlock:1;
  bf8_t lowrad_mode:1;
  bf8_t unused:5;
} __attribute__((packed)) acip_clms_system_info_t;
