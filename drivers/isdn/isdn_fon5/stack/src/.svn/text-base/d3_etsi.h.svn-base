
#ifndef _d3_etsi_h_
#define _d3_etsi_h_

/*---------------------------------------------------------------------------*\
 * D-Kanal Messages nach ETS 300 102-1
\*---------------------------------------------------------------------------*/
enum MessageType_t_ {
    MT_UNKNOWN              = 0x00,
    /* Call establishment messages 000..... */
    MT_ALERTING             = 0x01,
    MT_CALL_PROCEEDING      = 0x02,
    MT_PROGRESS             = 0x03,
    MT_SETUP                = 0x05,
    MT_CONNECT              = 0x07,
    MT_SETUP_ACKNOWLEDGE    = 0x0D,
    MT_CONNECT_ACKNOWLEDGE  = 0x0F,
    /* Call information phase messages 001..... */
    MT_USER_INFORMATION     = 0x20,
    MT_SUSPEND_REJECT       = 0x21,
    MT_RESUME_REJECT        = 0x22,
    MT_HOLD                 = 0x24,
    MT_SUSPEND              = 0x25,
    MT_RESUME               = 0x26,
    MT_HOLD_ACKNOWLEDGE     = 0x28,
    MT_SUSPEND_ACKNOWLEDGE  = 0x2D,
    MT_RESUME_ACKNOWLEDGE   = 0x2E,
    MT_HOLD_REJECT          = 0x30,
    MT_RETRIEVE             = 0x31,
    MT_RETRIEVE_ACKNOWLEDGE = 0x33,
    MT_RETRIEVE_REJECT      = 0x37,
    /* Call clearing messages 010.... */
    MT_DISCONNECT           = 0x45,
    MT_RESTART              = 0x46,
    MT_RELEASE              = 0x4D,
    MT_RESTART_ACKNOWLEDGE  = 0x4E,
    MT_RELEASE_COMPLETE     = 0x5A,
    /* Miscellaneous messages 011.... */
    MT_SEGMENT              = 0x60,
    MT_FACILITY             = 0x62,
    MT_REGISTER             = 0x64,
    MT_NOTIFY               = 0x6E,
    MT_STATUS_ENQUIRY       = 0x75,
    MT_CONGESTION_CONTROL   = 0x79,
    MT_INFORMATION          = 0x7B,
    MT_STATUS               = 0x7D
};
typedef enum MessageType_t_ MessageType_t;

/*---------------------------------------------------------------------------*/
#define     D3N_PROTOCOL_N1    8

/*---------------------------------------------------------------------------*\
 * Info-Elemente nach ETS 300 102-1
\*---------------------------------------------------------------------------*/
#define CODESET_MASK    0x07

enum InfoElementType_t_ {
    /* Single octet info elements */
    IET_SHIFT                       = 0x90, /* Bit 1-3 = Codeset; Bit 4 = locking/nonlocking */
    IET_MORE_DATA                   = 0xA0,
    IET_SENDING_COMPLETE            = 0xA1,
    IET_CONGESTION_LEVEL            = 0xB0, /* Bit 1-4 = Level */

    /* variable length info elements */
    IET_SEGMENTED_MESSAGE           = 0x00,
    IET_BEARER_CAPABILITY           = 0x04,
    IET_CAUSE                       = 0x08,
    IET_CALL_IDENTITY               = 0x10,
    IET_CALL_STATE                  = 0x14,
    IET_CHANNEL_IDENTIFICATION      = 0x18,
    IET_FACILITY                    = 0x1C,
    IET_PROGRESS_INDICATOR          = 0x1E,

    IET_NETWORK_SPECIFIC_FACILITIES = 0x20,
    IET_NOTIFICATION_INDICATOR      = 0x27,
    IET_DISPLAY                     = 0x28,
    IET_DATE_TIME                   = 0x29,
    IET_KEYPAD_FACILITY             = 0x2C,
    IET_SIGNAL                      = 0x34,

    IET_INFORMATION_RATE            = 0x40,
    IET_END_TO_END_TRANSIT_DELAY    = 0x42,
    IET_TRANSIT_DELAY_SELECTION_AND_INDICATION = 0x43,
    IET_PACKET_LAYER_BINARY_PARAMETERS = 0x44,
    IET_PACKET_LAYER_WINDOW_SIZE    = 0x45,
    IET_PACKET_SIZE                 = 0x46,

    IET_CONNECTED_NUMBER            = 0x4C, /* ETS 300 097-1 */
    IET_CONNECTED_SUBADDRESS        = 0x4D, /* ETS 300 097-1 */
    IET_CALLING_PARTY_NUMBER        = 0x6C,
    IET_CALLING_PARTY_SUBADDRESS    = 0x6D,
    IET_CALLED_PARTY_NUMBER         = 0x70,
    IET_CALLED_PARTY_SUBADDRESS     = 0x71,
    IET_REDIRECTING_NUMBER          = 0x74, /* ETS 300 207-1 */
    IET_REDIRECTION_NUMBER          = 0x76, /* ETS 300 207-1 */

    IET_TRANSIT_NETWORK_SELECTION   = 0x78,
    IET_RESTART_INDICATOR           = 0x79,
    IET_LOW_LAYER_COMPATIBILITY     = 0x7C,
    IET_HIGH_LAYER_COMPATIBILITY    = 0x7D,
    IET_USER_USER                   = 0x7E,
    IET_ESCAPE_FOR_EXTENSION        = 0x7F
};
typedef enum InfoElementType_t_ InfoElementType_t;


/*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
#include "d3_etsi_debug.h"
#endif

#endif /* #ifndef _d3_etsi_h_ */
