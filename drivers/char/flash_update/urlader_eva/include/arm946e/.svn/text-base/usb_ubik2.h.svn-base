/*--------------------------------------------------------------------------------*\

    $Id: usb_ubik2.h 1.9 2004/09/07 09:53:20Z strevisany Exp $

    $Log: usb_ubik2.h $
\*--------------------------------------------------------------------------------*/

#ifndef __usb_ubik2_h__
#define __usb_ubik2_h__

#if !defined(NDEBUG)
/*--- #define DEBUG_USB ---*/
#endif /*--- #if !defined(NDEBUG) ---*/

extern Queue   free_Queue;

extern Queue   Usb_Rx_Queue_EP0;       /*--- davon können beliebige angelegt werden (siehe Usb_Init) ---*/
extern Queue   Usb_Rx_Queue_EP1;       /*--- davon können beliebige angelegt werden (siehe Usb_Init) ---*/
extern Queue   Usb_Tx_Queue_EP0;
extern Queue   Usb_Tx_Queue_EP1;       /*--- bulk endpoint ---*/
extern Queue   Usb_Tx_Queue_EP2;       /*--- interrupt endpoint ---*/

/*-------------------------------------------------------------------------------------*\
 * vom UpperLayer aufzurufen
\*-------------------------------------------------------------------------------------*/
void USB_Ubik2Init(void);
int USB_Ubik2Poll(void);

/*-------------------------------------------------------------------------------------*\
 * vom UpperLayer bereitszustellen
\*-------------------------------------------------------------------------------------*/
extern USBDeviceDescriptor DeviceDescriptor;
extern const struct _ConfigDescriptor USBConfDesc[NUM_CONFIG_DESCS];

/*-------------------------------------------------------------------------------------*\
 * auch die Kommunikation der Statuswerte erfolgt komplett über Queues
\*-------------------------------------------------------------------------------------*/
enum _usb_ubik2status {
    usbep0_Reset,                     /*--- vom USB-Host ---*/
    usbep0_Resume,                    /*--- vom USB-Host ---*/
    usbep0_Suspend,                   /*--- vom USB-Host ---*/
    usbep0_Stall,                     /*--- nachfolgendes Byte enthält den EndPoint ---*/
    usbep0_UnStall,                   /*--- nachfolgendes Byte enthält den EndPoint ---*/
    usbep0_Config,                    /*--- zum USB-UpperLayer:  nachfolgendes Byte enthält Config-Value ---*/
    usbep0_AlternateSetting,          /*--- zum USB-UpperLayer:  nachfolgendes Byte enthält AlternatSet ---*/
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
char *Name_usb_ubik2status(enum _usb_ubik2status Status);
#else
#define Name_usb_ubik2status(a) ""
#endif/*--- #if !defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct __usb_ep0_header {
    enum _usb_ubik2status Status    :  8;
    unsigned int arg                :  8;   /*--- bei Stall, UnStall: Endpoint, Config: ConfigValue  ---*/
    unsigned int Reserved           : 16;
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
union _usb_ep0_header {
    struct __usb_ep0_header header;
    unsigned int Value;
};

/*-------------------------------------------------------------------------------------*\
 * interne Daten
\*-------------------------------------------------------------------------------------*/
struct _usb_space {
    struct _ubik2_ioarea_usb *ubik2_usb_ctrl;
    struct _DefEndpoint       USB_Endpoint;
    struct _USBDevice         USB_Device;
    USBInterfaceDescriptor    InterfaceToSend;
    USBDeviceDescriptor       DeviceDescriptorToSend;
    struct {
        USBConfigDescriptor Config;
        unsigned char Descriptors[(sizeof(USBInterfaceDescriptor) * MAX_INTERFACES * MAX_ALT_INTERFACES) +
                                  (sizeof(USBNonStdDescriptor)    * MAX_INTERFACES * MAX_ALT_INTERFACES) +
                                  (sizeof(USBEndpointDescriptor)  * MAX_INTERFACES * MAX_ALT_INTERFACES * MAX_IF_ENDPOINTS)
                                  ];
    } ConfDescToSend;
    unsigned int SuspendMode;
    char USB_SerialNmb[18];
};

/*-------------------------------------------------------------------------------------*\
 * usb_ubik2.c nur für usb_ubik2ep0.c:
\*-------------------------------------------------------------------------------------*/
void usb_ubik2_to_upperlayer_ep0(enum _usb_ubik2status Status, unsigned int arg);

/*-------------------------------------------------------------------------------------*\
 * usb_ubik2ep0.c nur für usb_ubik2.c
\*-------------------------------------------------------------------------------------*/
extern void USB_HandleResume(struct _usb_space *usb_space);
extern void USB_HandleSuspend(struct _usb_space *usb_space);
extern void USB_HandleReset(struct _usb_space *usb_space, unsigned ReInit);
extern void USB_EP0Send(struct _usb_space *usb_space);
extern unsigned int USB_DefEndpointRxData (struct _usb_space *usb_space,void *pData, unsigned char bLen);
extern void EndpointSetStalled (struct _usb_space *usb_space, Endpoint *EP, unsigned int bSetReset);

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a)  : (b))
#endif

#if !defined(NDEBUG)
#define DBG_ERR(args...)     DebugPrintf(args)
#else/*--- #if defined(NDEBUG) ---*/
#define DBG_ERR(args...)
#endif/*--- #else ---*//*--- #if defined(NDEBUG) ---*/

#if defined(DEBUG_USB)
#define DBG_REG(args...)        DebugPrintf(args);
#define DBG_USB_EP0(args...)    DebugPrintf(args)
#define DBG_USB_TX(args...)     DebugPrintf(args)
#define DBG_USB_RX(args...)     DebugPrintf(args)
#define DBG_REG_EPX(args...)    DebugPrintf(args);
#else /*--- #if !defined(DEBUG_USB) ---*/
#define DBG_REG(args...)
#define DBG_USB_EP0(args...)
#define DBG_USB_TX(args...)
#define DBG_USB_RX(args...)
#define DBG_REG_EPX(args...)
#endif /*--- #else ---*/ /*--- #if defined(DEBUG_USB) ---*/

#define USB_WRITE_REGISTER(usbsp, text, a, b)        DBG_REG("%s:Set %s=%x\n", #text, #a, b) (usbsp)->ubik2_usb_ctrl->a = (b)
#define USB_READ_REGISTER(usbsp, text, a, b)         *(b) = (usbsp)->ubik2_usb_ctrl->a; DBG_REG("%s, Read %s=%x\n", #text, #a, *(b))

#define USB_WRITE_REGISTER_RX(usbsp, text , a, b)    DBG_USB_RX("%s:Set %s=%x\n", #text, #a, b) (usbsp)->ubik2_usb_ctrl->a = (b)
#define USB_READ_REGISTER_RX(usbsp, text, a, b)      *(b) = (usbsp)->ubik2_usb_ctrl->a; DBG_USB_RX("%s, Read %s=%x\n", #text, #a, *(b))

#define USB_WRITE_REGISTER_TX(usbsp, text , a, b)    DBG_USB_TX("%s:Set %s=%x\n", #text, #a, b) (usbsp)->ubik2_usb_ctrl->a = (b)
#define USB_READ_REGISTER_TX(usbsp, text, a, b)      *(b) = (usbsp)->ubik2_usb_ctrl->a; DBG_USB_TX("%s, Read %s=%x\n", #text, #a, *(b))

#define USB_WRITE_REGISTER_NDBG(usbsp, text , a, b)  (usbsp)->ubik2_usb_ctrl->a = (b)
#define USB_READ_REGISTER_NDBG(usbsp, text, a, b)    *b = (usbsp)->ubik2_usb_ctrl->a

#define USB_WRITE_REGISTER_EPX(usbsp, text, a, b)        DBG_REG_EPX("%s:Set %s=%x\n", #text, #a, b) (usbsp)->ubik2_usb_ctrl->a = (b)
#define USB_READ_REGISTER_EPX(usbsp, text, a, b)         *(b) = (usbsp)->ubik2_usb_ctrl->a; DBG_REG_EPX("%s, Read %s=%x\n", #text, #a, *(b))
#endif/*--- #ifndef __usb_ubik2_h__ ---*/
