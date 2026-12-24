#include <asm/io.h>
#include "_stdio.h"
#include "sysdefs.h"
#include "memory.h"
#include "urlader_config.h"
#include "queue.h"
#include "usb_ubik2ep0.h"
#include "usb_ubik2.h"

#define HW_USB_CDC_CLASS                    0x0002
#define HW_USB_CDC_SUBCLASS                 0x0006

#define USB_CDC_VER                         0x0110
#define USB_CDC_HEADER_FUNCTIONAL_SUBTYPE   0x00
#define USB_CDC_CALL_MGMT_SUBTYPE           0x01
#define USB_CDC_ABSTRACT_CTRL_MGMT_SUBTYPE  0x02
#define USB_CDC_UNION_FUNCT_SUBTYPE         0x06
#define USB_CDC_ETHERNET_SUBTYPE            0x0F

#define USB_CDC_DATA_INTERFACE              0xA
#define USB_CDC_DATA_SUBCLASS_CODE          0x00

#define INTERFACE_DATA_ALT0                 0
#define INTERFACE_DATA_ALT1                 1

/*--- #define USB_MAX_POWER                   (100 / 2) ---*//*--- 100 mA ---*/
#define USB_MAX_POWER                    0 /*--- 0 mA ---*/

#define USB_CONFIG_RESERVED_BIT7         0x40
#define USB_CONFIG_ATTRIB_SELF_PWR       0x80

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USBDeviceDescriptor DeviceDescriptor = {
    sizeof (USBDeviceDescriptor),   /* bLength            */
    DST_DEVICE,                     /* bDescriptorType    */
    0x0110,                         /* bcdUSB             */
    HW_USB_CDC_CLASS,               /* bDeviceClass       */
    HW_USB_CDC_SUBCLASS,            /* bDeviceSubClass    */
    0,                              /* bDeviceProtocol    */
    MAX_AVM_EP0_SIZE,               /* bMaxPacketSize0    */
    AVM_ID,                         /* idVendor           */
    0,                              /* idProduct          */
    0,                              /* bcdDevice          */
    0,                              /* iManufacturer      */
    0,                              /* iProduct           */
    0,                              /* iSerialNumber      */
    NUM_AVM_CONFIGS                 /* bNumConfigurations */
};

#define USB_BMATTRIBUTES(RemoteWakUp, SelfPowered)   (0x80 | ((RemoteWakUp) ? 0x20 : 0) | ((SelfPowered) ? 0x40 : 0))
/*---------------------------------------------------------------------------*\
 * see USB spec 1.0 pgs 184-5
 * interface descriptor is always
 * returned as part of a configuration descriptor (see USB spec 1.0 pgs 186-7)
\*---------------------------------------------------------------------------*/
const struct _ConfigDescriptor USBConfDesc[NUM_CONFIG_DESCS] = {
    {
        {
            sizeof (USBConfigDescriptor),                           /*--- bLength ---*/
            DST_CONFIGURATION,                                      /*--- bDescriptorType ---*/
            sizeof (struct _ConfigDescriptor),                      /*--- wTotalLength ---*/
            MAX_INTERFACES,                                         /*--- bNumInterfaces ---*/
            CONFIG_ID,                                              /*--- bConfigurationValue ---*/
            0,                                                      /*--- iConfiguration ---*/
            USB_CONFIG_RESERVED_BIT7 | USB_CONFIG_ATTRIB_SELF_PWR,  /*--- bmAttributes ---*/
            USB_MAX_POWER                                           /*--- MaxPower ---*/
        },
        {
            { /*--- Interface[0] ---*/
                {/*--- Interface [0][0] ---*/
                    {/*--- Interface ---*/
                    sizeof (USBInterfaceDescriptor),  /*--- CommInterface; ---*/
                    DST_INTERFACE,
                    INTERFACE_COMM_ID,
                    0,                      /*--- bAlternateSettings ---*/
                    1,                      /*--- bNumEndpoints ---*/
                    HW_USB_CDC_CLASS,
                    HW_USB_CDC_SUBCLASS,
                    0,
                    0
                    },
                    { /*--- USBNonStdDescriptor ---*/
                        {
                            sizeof (USBCDCHeaderFunctDesc),  /*--- CommFuncHeader ---*/
                            DST_CDC_CS_INTERFACE,
                            USB_CDC_HEADER_FUNCTIONAL_SUBTYPE,
                            USB_CDC_VER
                        },
                        {
                            sizeof (USBCDCFunctEthernet),   /*--- CommFuncEthernet ---*/
                            DST_CDC_CS_INTERFACE,
                            USB_CDC_ETHERNET_SUBTYPE,
                            MAC_ADDRESS_ID,
                            0,
                            MAX_SEG_SIZE,
                            0,
                            0
                        },
                        {
                            sizeof (USBCDCUnionFunctDesc),  /*--- CommFuncUnion ---*/
                            DST_CDC_CS_INTERFACE,
                            USB_CDC_UNION_FUNCT_SUBTYPE,
                            INTERFACE_COMM_ID,
                            INTERFACE_DATA_ID
                        }
                    },
                    {/*--- Endpoint(s) ---*/
                        {
                        sizeof (USBEndpointDescriptor),  /*--- CommEndpointInterrupt ---*/
                        DST_ENDPOINT,
                        EP_INTERRUPTIN,                  /*--- bEndpointAddress ---*/
                        0x03,                            /*--- bmAttributes 3 == Interrupt ---*/
                        MAX_EP_INTR_SIZE,
                        250
                        },
                        {0,0,0,0,0,0}
                    }
                },
                {/*--- Interface [0][1] ---*/
                    {0, 0, 0, 0,  0, 0, 0, 0, 0 }, /*--- Interface ---*/
                    { /*--- USBNonStdDescriptor ---*/
                        { 0, 0, 0, 0 },/*--- CommFuncHeader ---*/
                        { 0,  0, 0, 0, 0, 0, 0, 0 },/*--- CommFuncEthernet ---*/
                        { 0, 0, 0, 0, 0 } /*--- CommFuncUnion ---*/
                    },
                    { /*--- Endpoints ---*/
                        {0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0}
                    }
                }
            },
            {/*--- Interface[1] ---*/
                {/*--- Interface [1][0] ---*/
                    { /*--- Interface ---*/
                        sizeof (USBInterfaceDescriptor),  /*--- DataInterface[0] ---*/
                        DST_INTERFACE,
                        INTERFACE_DATA_ID,
                        INTERFACE_DATA_ALT0,          /*--- bAlternateSettings ---*/
                        0,                            /*--- bNumEndpoints ---*/
                        USB_CDC_DATA_INTERFACE,
                        USB_CDC_DATA_SUBCLASS_CODE,
                        0,
                        0
                    },
                    { /*--- USBNonStdDescriptor ---*/
                        { 0, 0, 0, 0 },/*--- CommFuncHeader ---*/
                        { 0,  0, 0, 0, 0, 0, 0, 0 },/*--- CommFuncEthernet ---*/
                        { 0, 0, 0, 0, 0 } /*--- CommFuncUnion ---*/
                    },
                    {/*--- Endpoint(s) ---*/
                        {0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0}
                    }
                },
                {/*--- Interface [1][1] ---*/
                    {
                        sizeof (USBInterfaceDescriptor),  /*--- DataInterface[1] ---*/
                        DST_INTERFACE,
                        INTERFACE_DATA_ID,
                        INTERFACE_DATA_ALT1,            /*--- bAlternateSettings ---*/
                        2,                              /*--- bNumEndpoints ---*/
                        USB_CDC_DATA_INTERFACE,
                        USB_CDC_DATA_SUBCLASS_CODE,
                        0,
                        0
                    },
                    { /*--- USBNonStdDescriptor ---*/
                        { 0, 0, 0, 0 },/*--- CommFuncHeader ---*/
                        { 0,  0, 0, 0, 0, 0, 0, 0 },/*--- CommFuncEthernet ---*/
                        { 0, 0, 0, 0, 0 } /*--- CommFuncUnion ---*/
                    },
                    { /*--- Endpoints ---*/
                        {
                            sizeof (USBEndpointDescriptor),  /*--- DataEndpoint[0] ---*/
                            DST_ENDPOINT,
                            EP_DATAOUT,                       /*--- bEndpointAddress ---*/
                            0x02,                       /*--- bNumEndpoints ---*/
                            MAX_EP_SIZE,
                            0
                        },
                        {
                            sizeof (USBEndpointDescriptor),  /*--- DataEndpoint[1] ---*/
                            DST_ENDPOINT,
                            EP_DATAIN,                        /*--- bEndpointAddress ---*/
                            0x02,                        /*--- bNumEndpoints ---*/
                            MAX_EP_SIZE,
                            0
                        }
                    }
                }
            }
        },
    }
};
