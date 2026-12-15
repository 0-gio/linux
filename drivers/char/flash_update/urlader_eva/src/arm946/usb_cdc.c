#include "_stdio.h"
#include "urlader_config.h"     /*--- hier kann das meiste zentral eingestellt werden ---*/
#include "errors.h"
#include "env.h"
#include "memory.h"
#include "support.h"
#include "queue.h"
#include "ip.h"
#include "usb_ubik2ep0.h"
#include "usb_ubik2.h"

#ifndef NDEBUG
/*--- #define DEBUG_USB ---*/
/*--- #define DBG_USB(args...)      DebugPrintf(args) ---*/
#define DBG_USB(args...)
#else
#define DBG_USB(args...)
#endif
extern Queue    ip_Queue;           /*--- hier werden die buffer nach oben gereicht ---*/
extern Queue    eth_Tx_Queue;       /*--- hier kommen die Buffer zum senden an ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define USB_NOTIFY_REQUEST_TYPE             0xA1
#define USB_NOTIFY_NETWORK_CONNECTION       0x00
#define USB_NOTIFY_SPEED_CHANGE             0x2A
#define USB_NETWORK_SPEED                   10000000

typedef struct {
    UINT8   bmRequestType;      /* data transfer direction, req type & recipient  */
    UINT8   bRequest;           /* specific request code                          */
    UINT16  wValue;             /* value to be passed to the USB device           */
    UINT16  wIndex;             /* index or offset of an endpoint or an interface */
    UINT16  wLength;            /* number of bytes to transfer                    */
}__attribute__ ((packed)) USB_SETUP;

typedef struct {
    USB_SETUP setup;
    UINT32    USBitRate;
    UINT32    DSBitRate;
}__attribute__ ((packed)) USB_STRUCT_NOTIFY_SPEED_CHANGE;

static USB_SETUP notify_connect = {
    USB_NOTIFY_REQUEST_TYPE,
    USB_NOTIFY_NETWORK_CONNECTION,
    1,
    INTERFACE_COMM_ID,
    0
};

static USB_STRUCT_NOTIFY_SPEED_CHANGE notify_speed = {
    {   USB_NOTIFY_REQUEST_TYPE,
        USB_NOTIFY_SPEED_CHANGE,
        0,
        INTERFACE_COMM_ID,
        2 * sizeof (UINT32)
    },
    USB_NETWORK_SPEED,
    USB_NETWORK_SPEED
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static UINT8 removeIllChars (char *out, const char *in) {
    UINT8 count = 0;
    if (in) {
        for (; (*in != '\0') && (count < 12); in++) {
            switch (*in) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
            case 'A':
            case 'B':
            case 'C':
            case 'D':
            case 'E':
            case 'F':
                *out = *in;
                out++;
                count++;
                break;
            case 'a':
            case 'b':
            case 'c':
            case 'd':
            case 'e':
            case 'f':
                *out = *in + 'A' - 'a';
                out++;
                count++;
                break;
            default:
                break;
            }
        }
    }
    *out = '\0';
    return ((count == 12) && (in != 0) && (*in == '\0'));
}

static unsigned char str2hexnum(unsigned char c) {
        if(c >= '0' && c <= '9')
                return c - '0';
        if(c >= 'a' && c <= 'f')
                return c - 'a' + 10;
        if(c >= 'A' && c <= 'F')
                return c - 'A' + 10;
        return 0;
}

static UINT32 str2version (const char *version) {
    UINT32 i;
    UINT32 num = 0;
    if ((version[0] != 0) && (version[1] != 0)) {
        version += 2;
        for (i = 4; i > 0; i--, version++) {
            if (*version == 0) {
                num = 0;
                break;
            }
            num <<= 4;
            num += str2hexnum (*version);
        }
    }
    return num;
}

static int ValidSerNum (const char *sernum) {
    if (sernum) {
        for (; *sernum != '\0'; sernum++) {
            if (*sernum != '0') {
                return 1;
            }
        }
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * init usb functions
 * Usb_Init muss in main.c aufgerufen werden
\*------------------------------------------------------------------------------------------*/
unsigned int Usb_Init (void) {
    char        macaddr[13];
    const char *s_devid  = sys_getenv ("usb_device_id");
    const char *s_revid  = sys_getenv ("usb_revision_id");
    const char *s_mac    = sys_getenv ("usb_rndis_mac");
    const char *s_sernum = sys_getenv ("SerialNumber");
#ifndef NDEBUG
    unsigned short devid = 0x3c00; 
    unsigned short revid = 0x0200;
#else
    unsigned short devid = str2version (s_devid);
    unsigned short revid = str2version (s_revid);
#endif
    DBG_USB ("Usb_Init\n");
    InitUSBStdGetStringDesc();

    if (devid == 0) {
        DBG_USB ("Usb_Init - Illegal devid\n");
        return 1;
    }
    DeviceDescriptor.idProduct = devid;
    DeviceDescriptor.bcdDevice = revid;
    if (removeIllChars (macaddr, s_mac) == 0) {
        memcpy (macaddr, "00040EEDEDEF", 13);
    }
    DBG_USB ("Usb_Init - MAC Address=%s\n", macaddr);
    if (SetOneUSBStdGetStringDesc (MAC_ADDRESS_ID, macaddr, 0) != 0) {
        DBG_USB ("Usb_Init - Illegal MAC Address\n");
        return 1;
    }
    if (SetOneUSBStdGetStringDesc (DEVICE_ID, sys_getenv ("usb_device_name"), 0) == 0) {
        DeviceDescriptor.iProduct = DEVICE_ID;
    }
    if (SetOneUSBStdGetStringDesc (MANUFACTURER_ID, sys_getenv ("usb_manufacturer_name"), 0) == 0) {
        DeviceDescriptor.iManufacturer = MANUFACTURER_ID;
    }
    if (ValidSerNum (s_sernum) && (SetOneUSBStdGetStringDesc (SERIAL_ID, s_sernum, 1) == 0)) {
        DeviceDescriptor.iSerialNumber = SERIAL_ID;
    }

    DBG_USB ("Usb_Init - USB_Ubik2Init\n");
    USB_Ubik2Init();
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Usb_SendData (Queue *pQueue, void *pData, unsigned short len) {
    Item *buffer = Dequeue_Buffer (&free_Queue);
    if (!buffer) {
        return -1;
    }
    buffer->dest_Queue                   = &free_Queue;
    buffer->pData                        = pData;
    buffer->Parameter.Bits.buffer_length = len;
    buffer->Parameter.Bits.buffer_offset = 0;
    Enqueue_Buffer (pQueue, buffer);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * Usb_Poll muss in main gepollt werden
\*------------------------------------------------------------------------------------------*/
int Usb_Poll(void) {
    Item *buffer;

    /*-------------------------------------------------------------------------------------*\
     * USB-UBIK Ebene behandeln
    \*-------------------------------------------------------------------------------------*/
    USB_Ubik2Poll();

    /*--------------------------------------------------------------------------------------*\
     * Endpoint 0 Behandlung
    \*--------------------------------------------------------------------------------------*/
    if (Usb_Rx_Queue_EP0.size) {
        buffer = Dequeue_Buffer (&Usb_Rx_Queue_EP0);
        union _usb_ep0_header *pEP0 = (union _usb_ep0_header *)buffer->pData;
        DBG_USB("EP0 rcvd: %s arg=%x\n", Name_usb_ubik2status(pEP0->header.Status), pEP0->header.arg);
        /*--- Behandlung hier ---*/
        switch (pEP0->header.Status) {
        case usbep0_Reset:
        case usbep0_Resume:
        case usbep0_Suspend:
        case usbep0_Stall:
        case usbep0_UnStall:
        case usbep0_Config:
            break;
        case usbep0_AlternateSetting:
            DBG_USB("EP0 rcvd: usbep0_AlternateSetting=%x!\n", pEP0->header.arg);
            if (pEP0->header.arg == 1) {
                if (Usb_SendData (&Usb_Tx_Queue_EP1, &notify_connect, sizeof (notify_connect)) != -1) {
                    DBG_USB("EP0 rcvd: Send-Connect Successful\n", pEP0->header.arg);
                    Usb_SendData (&Usb_Tx_Queue_EP1, &notify_speed, sizeof (notify_speed));
                }
            }
            break;
        default:
            DBG_USB("EP0 rcvd: unknown Status=%x!\n", pEP0->header.Status);
            break;
        }
        Enqueue_Buffer (buffer->dest_Queue, buffer);         /*--- queued den buffer in die free_Queue ---*/
    }

    /*--------------------------------------------------------------------------------------*\
     * Endpoint 1 Behandlung
    \*--------------------------------------------------------------------------------------*/
    if(Usb_Rx_Queue_EP1.size) {
        buffer = Dequeue_Buffer (&Usb_Rx_Queue_EP1);
        DBG_USB("EP1 rcvd: len=%x,data=%x,%x\n", buffer->Parameter.Bits.buffer_length, buffer->pData, buffer->Data);
        buffer->pData = buffer->Data;
        Enqueue_Buffer (&ip_Queue, buffer);
    }
    /*--------------------------------------------------------------------------------------*\
     * Sendrequest von höheren Ebenen
     * buffer aus der eth_Tx_Queue müssen in die buffer->dest_Queue geschoben werden!!!
     * je nach buffer kann es in der free_Queue oder in der Timerqueue landen,
     * abhängig davon ob die Daten für einen Retransmitt vorgesehen sind
    \*--------------------------------------------------------------------------------------*/
    if(eth_Tx_Queue.size) {
        buffer = Dequeue_Buffer (&eth_Tx_Queue);
        DBG_USB("EP2 send: len=%x\n", buffer->Parameter.Bits.buffer_length);
        buffer->pData = buffer->Data;
        Enqueue_Buffer (&Usb_Tx_Queue_EP2, buffer);
        //Enqueue_Buffer(buffer->dest_Queue, buffer);         /*--- queued den buffer in die free_Queue ---*/
    }
    return 0;
}
