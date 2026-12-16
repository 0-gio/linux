#ifndef __usbubik2ep0_h__
#define __usbubik2ep0_h__

#define MAX_EP      6           /*--- inklusive EP0 ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define AVM_ID                      0x057C
#define NUM_AVM_CONFIGS             1
#define NUM_AVM_CONFIG_DESCS        1
#define NUM_CONFIG_DESCS            NUM_AVM_CONFIG_DESCS
#define MAX_INTERFACES              2
#define MAX_ALT_INTERFACES          2
#define MAX_IF_ENDPOINTS            2

#define MAX_AVM_EP0_SIZE            8
#define MAX_EP_INTR_SIZE            8
#define MAX_EP_SIZE                 64

/*-------------------------------------------------------------------------------------*\
 * Zuordnung der Endpoints (wegen Queues als define)
\*-------------------------------------------------------------------------------------*/
#define EP_DATAIN                       0x83
#define EP_DATAOUT                      0x2
#define EP_INTERRUPTIN                  0x81


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define INTERFACE_COMM_ID           0
#define INTERFACE_DATA_ID           1
#define CONFIG_ID                   1

#define LANGUAGES_ID                0
#define MANUFACTURER_ID             1
#define DEVICE_ID                   2
#define SERIAL_ID                   3
#define MAC_ADDRESS_ID              4
#define MAX_USB_STRING_ID           5

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBDeviceRequest {
    unsigned char    bmRequestType __attribute__ ((packed));
    unsigned char    bRequest      __attribute__ ((packed));
    unsigned short    wValue       __attribute__ ((packed));
    unsigned short    wIndex       __attribute__ ((packed));
    unsigned short    wLength      __attribute__ ((packed));
} __attribute__ ((packed)) USBDeviceRequest;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USBDeviceRequest* MapDeviceRequestUSB2CPU (USBDeviceRequest*);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define DRDirection(r)                      (r->bmRequestType & 0x80)
#define DRType(r)                           ((r->bmRequestType & 0x60) >> 5)
#define DRRecipient(r)                      (r->bmRequestType & 0x0F)

/*---------------------------------------------------------------------------*\
    DeviceRequestType
\*---------------------------------------------------------------------------*/
#define DRType_STANDARD                     0x00
#define DRType_CLASS                        0x01
#define DRType_VENDOR                       0x02

/*---------------------------------------------------------------------------*\
    DeviceRequestRecipient
\*---------------------------------------------------------------------------*/
#define DRR_DEVICE                          0x00
#define DRR_INTERFACE                       0x01
#define DRR_ENDPOINT                        0x02
#define DRR_OTHER                           0x03

/*---------------------------------------------------------------------------*\
    DeviceStandardRequests DSR
\*---------------------------------------------------------------------------*/
#define DSR_GET_STATUS                      0x00
#define DSR_CLEAR_FEATURE                   0x01
#define DSR_SET_FEATURE                     0x03
#define DSR_SET_ADDRESS                     0x05
#define DSR_GET_DESCRIPTOR                  0x06
#define DSR_SET_DESCRIPTOR                  0x07
#define DSR_GET_CONFIGURATION               0x08
#define DSR_SET_CONFIGURATION               0x09
#define DSR_GET_INTERFACE                   0x0A
#define DSR_SET_INTERFACE                   0x0B
#define DSR_SYNC_FRAME                      0x0C

/*---------------------------------------------------------------------------*\
    Descriptor Types
\*---------------------------------------------------------------------------*/
#define DST_DEVICE                          0x01
#define DST_CONFIGURATION                   0x02
#define DST_STRING                          0x03
#define DST_INTERFACE                       0x04
#define DST_ENDPOINT                        0x05
#define DST_CDC_CS_INTERFACE                0x24
#define DST_CDC_CS_ENDPOINT                 0x25

/*---------------------------------------------------------------------------*\
    Feauture Selector
\*---------------------------------------------------------------------------*/
#define FS_DEVICE_REMOTE_WAKEUP             0x01
#define FS_ENDPOINT_STALL                   0x00

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef union _GetStatusRequest {
    unsigned char    bIndex __attribute__ ((packed)) ;
    struct __EndPoint {
        unsigned    EndPointNum : 4;
        unsigned    reserved    : 3;
        unsigned    Direction   : 1;
    } Endpoint __attribute__ ((packed));
} __attribute__ ((packed)) GetStatusRequest;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef union _GetStatus {
    unsigned short    wValue;

    struct _Device {
        unsigned    SelfPowered     : 1;
        unsigned    RemoteWakeup    : 1;
        unsigned    reserved        : 14;
    } Device    __attribute__ ((packed));

    struct _Interface {
        unsigned    reserved        : 16;
    } Interface __attribute__ ((packed));

    struct __Endpoint {
        unsigned    Stalled         : 1;
        unsigned    reserved        : 15;
    } Endpoint  __attribute__ ((packed));
} __attribute__ ((packed)) GetStatus;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBDeviceDescriptor {
    unsigned char  bLength            __attribute__ ((packed));
    unsigned char  bDescriptorType    __attribute__ ((packed));
    unsigned short bcdUSB             __attribute__ ((packed));
    unsigned char  bDeviceClass       __attribute__ ((packed));
    unsigned char  bDeviceSubClass    __attribute__ ((packed));
    unsigned char  bDeviceProtocol    __attribute__ ((packed));
    unsigned char  bMaxPacketSize0    __attribute__ ((packed));
    unsigned short idVendor           __attribute__ ((packed));
    unsigned short idProduct          __attribute__ ((packed));
    unsigned short bcdDevice          __attribute__ ((packed));
    unsigned char  iManufacturer      __attribute__ ((packed));
    unsigned char  iProduct           __attribute__ ((packed));
    unsigned char  iSerialNumber      __attribute__ ((packed));
    unsigned char  bNumConfigurations __attribute__ ((packed));
} __attribute__ ((packed)) USBDeviceDescriptor;

USBDeviceDescriptor* MapDeviceDescCPU2USB (USBDeviceDescriptor*);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBConfigDescriptor {
    unsigned char    bLength                __attribute__ ((packed));
    unsigned char    bDescriptorType        __attribute__ ((packed));
    unsigned short   wTotalLength           __attribute__ ((packed));
    unsigned char    bNumInterfaces         __attribute__ ((packed));
    unsigned char    bConfigurationValue    __attribute__ ((packed));
    unsigned char    iConfiguration         __attribute__ ((packed));
    unsigned char    bmAttributes           __attribute__ ((packed));
    unsigned char    MaxPower               __attribute__ ((packed));
} __attribute__ ((packed)) USBConfigDescriptor;

USBConfigDescriptor* MapConfigDescCPU2USB (USBConfigDescriptor*);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBInterfaceDescriptor {
    unsigned char    bLength            __attribute__ ((packed));
    unsigned char    bDescriptorType    __attribute__ ((packed));
    unsigned char    bInterfaceNumber   __attribute__ ((packed));
    unsigned char    bAlternateSetting  __attribute__ ((packed));
    unsigned char    bNumEndpoints      __attribute__ ((packed));
    unsigned char    bInterfaceClass    __attribute__ ((packed));
    unsigned char    bInterfaceSubClass __attribute__ ((packed));
    unsigned char    bInterfaceProtocol __attribute__ ((packed));
    unsigned char    iInterface         __attribute__ ((packed));
} __attribute__ ((packed)) USBInterfaceDescriptor;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct {
    unsigned char   bLength             __attribute__ ((packed));/* size of this descriptor in bytes */
    unsigned char   bDescriptorType     __attribute__ ((packed));/* descriptor type CS_INTERFACE*/
    unsigned char   bDescriptorSubtype  __attribute__ ((packed));/* Identifier of Functional Descriptor*/
    unsigned short  bbcdCDC             __attribute__ ((packed));/* CDC version */
} __attribute__ ((packed)) USBCDCHeaderFunctDesc;

typedef struct {
    unsigned char   bLength             __attribute__ ((packed));/* size of this descriptor in bytes */
    unsigned char   bDescriptorType     __attribute__ ((packed));/* descriptor type CS_INTERFACE*/
    unsigned char   bDescriptorSubtype  __attribute__ ((packed));/* Identifier of Functional Descriptor*/
    unsigned char   bMasterInterface    __attribute__ ((packed));/* bInterfaceNumber of the Communication Class Interface */
    unsigned char   bSlaveInterface     __attribute__ ((packed));/* bInterfaceNumber of the Data Class Interface */
} __attribute__ ((packed)) USBCDCUnionFunctDesc;

typedef struct {
    unsigned char   bLength                 __attribute__ ((packed));/* size of this descriptor in bytes */
    unsigned char   bDescriptorType         __attribute__ ((packed));/* descriptor type CS_INTERFACE*/
    unsigned char   bDescriptorSubtype      __attribute__ ((packed));/* Identifier of Functional Descriptor*/
    unsigned char   iMACAddress             __attribute__ ((packed));
    unsigned        bmEthernetStatistics    __attribute__ ((packed));
    unsigned short  wMaxSegmentSize         __attribute__ ((packed));
    unsigned short  wNumberMCFilters        __attribute__ ((packed));
    unsigned char   bNumberPowerFilters     __attribute__ ((packed));
} __attribute__ ((packed)) USBCDCFunctEthernet;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBEndpointDescriptor {
    unsigned char    bLength            __attribute__ ((packed));
    unsigned char    bDescriptorType    __attribute__ ((packed));
    unsigned char    bEndpointAddress   __attribute__ ((packed));
    unsigned char    bmAttributes       __attribute__ ((packed));
    unsigned short   wMaxPacketSize     __attribute__ ((packed));
    unsigned char    bInterval          __attribute__ ((packed));
} __attribute__ ((packed)) USBEndpointDescriptor;

void MapEndpointDescCPU2USB (USBEndpointDescriptor*);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBStringDescriptor {
    unsigned char    bLength;
    unsigned char    bDescriptorType;
    unsigned char    StringArray[2 * 64];   // 64 = Max-Size einer 8Bit-Enviromentvariable
} __attribute__ ((packed)) USBStringDescriptor;

USBStringDescriptor* MapStringDescCPU2USB (USBStringDescriptor*);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(USE_BIGENDIAN)
    #define MapDeviceRequestUSB2CPU(r) r
    #define MapDeviceDescCPU2USB(r) r
    #define MapConfigDescCPU2USB(r) r
    #define MapEndpointDescCPU2USB(r)
    #define MapStringDescCPU2USB(r) r
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _EP_type {
    EPControl,
    EPBulk,
    EPIsochronous,
    EPInterrupt
} EPType;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _EP_direction {
    EPin, EPout
} EPDirection;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Endpoint {
    unsigned char   EPNum;
    EPDirection     Dir;
    Item            *ActQueueBuf;
    Queue           *IFQueue;
    unsigned int    Flag;
    unsigned int    EPRegSize;       /*--- Size entsprechend Registerwert! ---*/
} Endpoint;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _DefEndpoint {

    /*----- Tx -----*/
    unsigned char  *TxBuffer;
    unsigned char   TxBufferLen;
    unsigned char   TxFrameValid;
    unsigned char   SendZeroPacket;
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _DeviceState {
    DevCPUInit,
    DevReset,
    DevDefaultAddr,
    DevUniqueAddr,
    DevConfigured
} DeviceState;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct _USBDevice {
    DeviceState                 State;

    USBConfigDescriptor         ActiveConfig;
    unsigned int                AltSetInterface[MAX_INTERFACES];

    /*----- Function-Endpoints EP1/2/3 -----*/
    Endpoint                    EP[MAX_EP];

    unsigned char               bRemoteWakeupEnabled;
    unsigned char               bSelfPowered;
    unsigned char               Configured_DoReset;
    unsigned char               fConfigured;
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _USBNonStdDescriptor {
    USBCDCHeaderFunctDesc   CommFuncHeader      __attribute__ ((packed));
    USBCDCFunctEthernet     CommFuncEthernet    __attribute__ ((packed));
    USBCDCUnionFunctDesc    CommFuncUnion       __attribute__ ((packed));
} __attribute__ ((packed)) USBNonStdDescriptor;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct _ConfigDescriptor {
    USBConfigDescriptor     Config;
    struct _InterfaceDescriptor {
        USBInterfaceDescriptor  Interface;
        USBNonStdDescriptor     NonStdDescriptor;
        USBEndpointDescriptor   Endpoint[MAX_IF_ENDPOINTS];
    } Interface[MAX_INTERFACES][MAX_ALT_INTERFACES];
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void InitUSBStdGetStringDesc (void);
unsigned SetOneUSBStdGetStringDesc (unsigned Index, const char *pString, unsigned UseLast8);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif/*--- #ifndef __usbubik2ep0_h__ ---*/
