/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/tools/bin2frm/rcs/USB_PROT.H 1.1 2002/05/24 09:16:53Z strevisany Exp $

    $Id: USB_PROT.H 1.1 2002/05/24 09:16:53Z strevisany Exp $

    $Log: USB_PROT.H $
    Revision 1.1  2002/05/24 09:16:53Z  strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _USB_PROT_H_
#define _USB_PROT_H_

/*-------------------------------------------------------------------------------------*\
    Protokoll Header
\*-------------------------------------------------------------------------------------*/
#define KENNBYTE_DKANAL                 (0x00 << 6)
#define KENNBYTE_B1KANAL                (0x01 << 6)
#define KENNBYTE_B2KANAL                (0x02 << 6)
#define KENNBYTE_TRANSPARENT            (0x03 << 6)
#define KENNBYTE_MESSAGE                (0x01 << 5)
#define KENNBYTE_ERROR                  (0x01 << 4)
#define KENNBYTE_END                    (0x01 << 3)
#define KENNBYTE_START                  (0x01 << 2)
#define KENNBYTE_PROTO                  (0x01 << 0)
#define KENNBYTE_PROTO_MASK             (0x03 << 0)
#define KENNBYTE_ZERO_LENGTH            (0x01 << 14)
#define KENNBYTE_GSM                    (0x01 << 15)

#define GET_KENNBYTE_PARAM1(Kb)         (((unsigned int)(Kb) >> 8)  & 0x0F )
#define GET_KENNBYTE_PARAM2(Kb)         (((unsigned int)(Kb) >> 12) & 0x03 )
#define SET_KENNBYTE_PARAM1(Kb, param)  ((Kb) = ((Kb) & ~(0x0F <<  8)) | (((param) & 0x0F) <<  8));
#define SET_KENNBYTE_PARAM2(Kb, param)  ((Kb) = ((Kb) & ~(0x03 << 12)) | (((param) & 0x03) << 12));

#define KENNBYTE_TYPE_MASK      (KENNBYTE_B1KANAL | KENNBYTE_B2KANAL | KENNBYTE_DKANAL | KENNBYTE_TRANSPARENT | KENNBYTE_MESSAGE)
#define KENNBYTE_KANAL_MASK     (KENNBYTE_B1KANAL | KENNBYTE_B2KANAL | KENNBYTE_DKANAL | KENNBYTE_TRANSPARENT)
#define KENNBYTE_PARAM1_MASK    (0x0f << 8)
#define KENNBYTE_PARAM2_MASK    (0x03 << 12)

#define KENNBYTE_MAX_BLOCK_LEN  256

/*-------------------------------------------------------------------------------------*\
    Kommandos
\*-------------------------------------------------------------------------------------*/
#define CMD_UNUSED_1            0
#define CMD_OPEN                1
#define CMD_CLOSE               2
#define CMD_UNUSED_2            3
#define CMD_VERSION             4
#define CMD_UNUSED_3            5
#define CMD_ACN                 6
#define CMD_FLUSH               7
#define CMD_DEBUG               8
#define CMD_UPDATE              9
#define CMD_SOUND               10

#define PARAM_CMD_UNUSED_1      (0 << 8)
#define PARAM_CMD_OPEN          (1 << 8)
#define PARAM_CMD_CLOSE         (2 << 8)
#define PARAM_CMD_UNUSED_2      (3 << 8)
#define PARAM_CMD_VERSION       (4 << 8)
#define PARAM_CMD_UNUSED_3      (5 << 8)
#define PARAM_CMD_ACN           (6 << 8)
#define PARAM_CMD_FLUSH         (7 << 8)
#define PARAM_CMD_DEBUG         (8 << 8)
#define PARAM_CMD_UPDATE        (9 << 8)
#define PARAM_CMD_SOUND         (10 << 8)
/*-------------------------------------------------------------------------------------*\
    Gründe vom USB-Device zum PC (beim Antworten auf Messages)
\*-------------------------------------------------------------------------------------*/
#define REASON_SUCCESS          0
#define REASON_FAIL             1
#define REASON_ALREADY_OPEN     2
#define REASON_ALREADY_CLOSED   3
#define REASON_PENDING          4
#define REASON_INVAL_PROTO      5
#define REASON_TEMP_PROTO       6
#define REASON_TEST_PROTO_OK    7

/*-------------------------------------------------------------------------------------*\
    Param2 für D-Kanal (Device -> PC)
\*-------------------------------------------------------------------------------------*/
#define DKANAL_DATA_IS_D2       (0x01 << 1)
#define PARAM_DKANAL_DATA_IS_D2 (0x01 << (1 + 12))

/*-------------------------------------------------------------------------------------*\
    Param2 für OPEN-Msg ( PC-> Device)
\*-------------------------------------------------------------------------------------*/
#define PROTOCOL_TEST           (0x01 << 0)
#define PARAM_PROTOCOL_TEST     (0x01 << 12)

/*-------------------------------------------------------------------------------------*\
    Param2 für Flush-Msg (PC -> Device)
\*-------------------------------------------------------------------------------------*/
#define FLUSH_RX                1
#define FLUSH_TX                2
#define PARAM_FLUSH_RX          (1 << 12)
#define PARAM_FLUSH_TX          (2 << 12)

/*-------------------------------------------------------------------------------------*\
    Param2 für Update-Msg
\*-------------------------------------------------------------------------------------*/
#define UPDATE_RESETDEVICE            1 
#define PARAM_UPDATE_RESETDEVICE      (1 << 12)

/*-------------------------------------------------------------------------------------*\
    Param2 für Sound-Msg
\*-------------------------------------------------------------------------------------*/
#define SOUND_ON                     1 
#define SOUND_PLAY                   2 
#define PARAM_SOUND_ON               (1 << 12)
#define PARAM_SOUND_PLAY             (2 << 12)

#define TO_PC                   1   
#define FROM_PC                 0

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define FIRMWARE_KENNUNG                0x12AF5670UL
#define XILINX_KENNUNG                  0x12AF5671UL

struct __attribute__((packed))  _update_firmware_header {
    unsigned int        Kennung;
    unsigned int        Pruefsumme;
    unsigned int        LadeAdresse;
    unsigned int        AnzahlBytes;
    unsigned int        Einsprungpunkt;
    unsigned char       VersionMajor;
    unsigned char       VersionMinor;
    unsigned short      Revision;
};
#endif /*--- #ifndef _USB_PROT_H_ ---*/
