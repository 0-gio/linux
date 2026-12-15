#ifndef _DECT_UICP_PROT_H_
#define _DECT_UICP_PROT_H_

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define DECT_UICP_PROT_EXT_HDR               0x8000

/* hdr byte before uicp hdr to separate different iwu streams */
#define IWU_IWU_USER_DEFINED 0x80

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define DECT_UICP_PROT_FRAMING_MSG_NR_MASK   0x1f
#define DECT_UICP_PROT_FRAMING_FLG_RESERVED  0x20
#define DECT_UICP_PROT_FRAMING_FLG_LONG_HDR  0x40
#define DECT_UICP_PROT_FRAMING_FLG_DECT_UICP 0x80

/* Fuer DECT API nutzbare Bytes pro slot */
/*--- #define DECT_UICP_PROT_MAX_PART_FRAME_LENGTH(id) (((id) & DECT_UICP_FPAPI_DATA_CONN) ? 32 : 55) ---*/
#define DECT_UICP_PROT_MAX_PART_FRAME_LENGTH(id) 55

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define DECT_UICP_PROT_FP_VERSION_REQ        0x00
#define DECT_UICP_PROT_PP_VERSION_ANSWER     0x80
#define DECT_UICP_PROT_FP_FEATURE_REQ        0x01
#define DECT_UICP_PROT_PP_FEATURE_ANSWER     0x81
#define DECT_UICP_PROT_FP_MEM_FREE_REQ       0x02
#define DECT_UICP_PROT_PP_MEM_FREE_ANSWER    0x82
#define DECT_UICP_PROT_FP_CHAR_SET_REQ       0x03
#define DECT_UICP_PROT_PP_CHAR_SET_ANSWER    0x83
#define DECT_UICP_PROT_FP_PICTURE_REQ        0x04
#define DECT_UICP_PROT_PP_PICTURE_ANSWER     0x84
#define DECT_UICP_PROT_FP_ICON_REQ           0x05
#define DECT_UICP_PROT_PP_ICON_ANSWER        0x85
#define DECT_UICP_PROT_FP_RING_TONE_REQ      0x06
#define DECT_UICP_PROT_PP_RING_TONE_ANSWER   0x86
#define DECT_UICP_PROT_FP_LANGUAGE_REQ       0x07
#define DECT_UICP_PROT_PP_LANGUAGE_CFM       0x87
#define DECT_UICP_PROT_PP_LANGUAGE_CHANGE_IND 0x08
#define DECT_UICP_PROT_FP_REMOTE_NAME_REQ    0x0a
#define DECT_UICP_PROT_FP_REMOTE_NAME_CFM    0x8a
#define DECT_UICP_PROT_FP_REMOTE_NAME_SET    0x0b
#define DECT_UICP_PROT_FP_REMOTE_MSN_SET     0x0c
#define DECT_UICP_PROT_FP_REMOTE_STRING_TABLE_REQ 0x0d
#define DECT_UICP_PROT_FP_REMOTE_STRING_TABLE_CFM 0x8d

#define DECT_UICP_PROT_PP_KEYPRESS_DOWN      0x11
#define DECT_UICP_PROT_PP_KEYPRESS_UP        0x12
#define DECT_UICP_PROT_FP_KEYPRESS_DOWN_REQ  0x13
#define DECT_UICP_PROT_FP_KEYPRESS_UP_REQ    0x14
#define DECT_UICP_PROT_FP_KEYPAD_MODE        0x15

#define DECT_UICP_PROT_FP_MENU_FOCUS_REQ     0x20
#define DECT_UICP_PROT_PP_MENU_FOCUS_ANSWER  0xa0
#define DECT_UICP_PROT_FP_SET_MENU_FOCUS     0x21
#define DECT_UICP_PROT_PP_LEAF_SELECT_REQ    0x22
#define DECT_UICP_PROT_FP_LEAF_SELECT_ANSWER 0xa2
#define DECT_UICP_PROT_PP_MENU_SELECT_REQ    0x23
#define DECT_UICP_PROT_FP_MENU_SELECT_ANSWER 0xa3
#define DECT_UICP_PROT_PP_LIST_SCROLL_REQ    0x24
#define DECT_UICP_PROT_FP_LIST_SCROLL_ANSWER 0xa4
#define DECT_UICP_PROT_FP_SCROLL_DISPLAY     0x25
#define DECT_UICP_PROT_FP_SEND_MENU_BUTTON   0x26
#define DECT_UICP_PROT_FP_SET_DISPLAY        0x27
#define DECT_UICP_PROT_PP_SET_DISPLAY_ANSWER 0xa7
#define DECT_UICP_PROT_FP_SET_DISPLAY_CONTRAST 0x28
#define DECT_UICP_PROT_FP_SET_COLOUR_TABLE   0x29
#define DECT_UICP_PROT_FP_SET_STRING_REQ     0x2A
#define DECT_UICP_PROT_FP_SET_STRING_CFM     0xAA
#define DECT_UICP_PROT_FP_REMOTE_CURSOR      0x2B
#define DECT_UICP_PROT_FP_SEND_PICTURE       0x2C
#define DECT_UICP_PROT_FP_SEND_ICON          0x2D
#define DECT_UICP_PROT_FP_SEND_STRING        0x2E
#define DECT_UICP_PROT_FP_SET_REMOTE_LED_MODE 0x2F

#define DECT_UICP_PROT_FP_MIC_MODE_REQ       0x30
#define DECT_UICP_PROT_PP_MIC_MODE_ANSWER    0xb0
#define DECT_UICP_PROT_FP_SPEAKER_MODE_REQ   0x31
#define DECT_UICP_PROT_PP_SPEAKER_MODE_ANSWER 0xb1
#define DECT_UICP_PROT_PP_AUDIO_VOLUME_CHANGED 0x32
#define DECT_UICP_PROT_FP_SET_AUDIO_VOLUME   0x33
#define DECT_UICP_PROT_FP_SEND_RING_TONE     0x34

#define DECT_UICP_PROT_FP_TO_HANDSET_API     0x50
#define DECT_UICP_PROT_PP_FROM_HANDSET_API   0x51
/* pseudo prot command (handled locally) */
#define DECT_UICP_PROT_TO_FIXPART_API        0x52
#define DECT_UICP_PROT_FROM_FIXPART_API      0x53

#define DECT_UICP_PROT_FP_WRITE_LOCAL_PHONEBOOK_ENTRY_REQ     0x70
#define DECT_UICP_PROT_PP_WRITE_LOCAL_PHONEBOOK_ENTRY_CFM     0xF0
#define DECT_UICP_PROT_FP_READ_LOCAL_PHONEBOOK_ENTRY_REQ      0x71
#define DECT_UICP_PROT_PP_READ_LOCAL_PHONEBOOK_ENTRY_CFM      0xF1
#define DECT_UICP_PROT_FP_DELETE_LOCAL_PHONEBOOK_ENTRY_REQ    0x72
#define DECT_UICP_PROT_PP_DELETE_LOCAL_PHONEBOOK_ENTRY_CFM    0xF2
#define DECT_UICP_PROT_FP_GET_LOCAL_PHONEBOOK_INFO_REQ        0x73
#define DECT_UICP_PROT_PP_GET_LOCAL_PHONEBOOK_INFO_CFM        0xF3

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct _dect_uicp_prot_long_hdr {
  unsigned char framing;    /* must be the first member */
  unsigned char command;
  unsigned short length;
} dect_uicp_prot_long_hdr_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct __attribute__ ((packed)) _dect_uicp_prot_short_hdr {
  unsigned char framing;    /* must be the first member */
} dect_uicp_prot_short_hdr_t;

#endif
