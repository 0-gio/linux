#include <asm/io.h>
#include "_stdio.h"
#include "sysdefs.h"
#include "memory.h"
#include "urlader_config.h"
#include "queue.h"
#include "usb_ubik2ep0.h"
#include "usb_ubik2.h"
#include "support.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
/*--- #define DEBUG_USBUBIK2EP0 ---*/
#endif/*--- #if !defined(NDEBUG) ---*/

#if defined(DEBUG_USBUBIK2EP0)
#define DBG_TRC(arg...)     DebugPrintf(arg)
#else/*--- #if #defined(DEBUG_USBUBIK2EP0) ---*/
#define DBG_TRC(arg...)
#endif /*--- #else ---*//*--- #if #defined(DEBUG_USBUBIK2EP0) ---*/

#define DBG_INF(arg...)     DebugPrintf(arg)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define LOBYTE(word)        ((unsigned char) ((word) & 0xFF))
#define HIBYTE(word)        ((unsigned char) ((word) >> 8))
#define SWAPBYTES(word)     ((((unsigned short) LOBYTE (word)) << 8) | HIBYTE (word))

/*-------------------------------------------------------------------------------------*\
 * lokale Fkt.
\*-------------------------------------------------------------------------------------*/
void DefEndpointTx (struct _usb_space *usb_space, void *pData, unsigned char bLen, unsigned short MaxSendLen);
void DefEndpointStall (struct _usb_space *usb_space);
void EndpointInit(struct _usb_space *usb_space, Endpoint *EP, unsigned int EPNumDir, unsigned int Reinit);
void EndpointDeInit(struct _usb_space *usb_space, Endpoint *EP);
unsigned int EndpointIsStalled (struct _usb_space *usb_space, Endpoint *EP);
unsigned int USBStdRequest (struct _usb_space *usb_space, USBDeviceRequest *S);
void USBStdReset(struct _usb_space *usb_space);
unsigned char DefEndpointReset(struct _usb_space *usb_space);
USBDeviceDescriptor   *USBStdGetDeviceDesc (struct _usb_space *usb_space, unsigned char *Len);
USBConfigDescriptor *USBStdGetConfigDesc (struct _usb_space *usb_space, unsigned char bConfig, unsigned char *Len);
USBInterfaceDescriptor *USBGetInterfaceDesc (struct _usb_space *usb_space, unsigned char bConfig, unsigned char iIndex, unsigned char bAlternateSetting);
unsigned int USBStdSetRemoteWakeup (struct _usb_space *usb_space, unsigned int fEnable);
unsigned int USBStdGetStatusDevice (struct _usb_space *usb_space, unsigned char *bSelfPowered, unsigned char *bRemoteWakeEnabled);
unsigned int USBStdEndPointStall (struct _usb_space *usb_space, unsigned char EndPointNum, unsigned int fStall);
unsigned int USBStdGetActivatedConfig (struct _usb_space *usb_space, unsigned char *bActiveConfig);
unsigned int USBStdActivateConfig (struct _usb_space *usb_space, unsigned char bConfigValue, unsigned char Reinit);
unsigned int USBStdGetStatusEndPoint (struct _usb_space *usb_space, unsigned char EndPointNum, unsigned char *fStalled);
unsigned int USBStdGetAlternateSetting (struct _usb_space *usb_space, unsigned char Interface, unsigned char *Setting);
USBStringDescriptor *USBStdGetStringDesc (struct _usb_space *usb_space, unsigned int LangId, unsigned char Index, unsigned char *Len);
unsigned int USBStdSetAlternateSetting (struct _usb_space *usb_space, unsigned char Interface, unsigned char Setting);

#if defined(DEBUG_USBUBIK2EP0)
static char *DevReq2Str (unsigned char bDevReq) {

    switch (bDevReq) {
    case DSR_GET_STATUS:        return "GET_STATUS";
    case DSR_CLEAR_FEATURE:     return "CLEAR_FEATURE";
    case DSR_SET_FEATURE:       return "SET_FEATURE";
    case DSR_SET_ADDRESS:       return "SET_ADDRESS";
    case DSR_GET_DESCRIPTOR:    return "GET_DESCRIPTOR";
    case DSR_SET_DESCRIPTOR:    return "SET_DESCRIPTOR";
    case DSR_GET_CONFIGURATION: return "GET_CONFIGURATION";
    case DSR_SET_CONFIGURATION: return "SET_CONFIGURATION";
    case DSR_GET_INTERFACE:     return "GET_INTERFACE";
    case DSR_SET_INTERFACE:     return "SET_INTERFACE";
    case DSR_SYNC_FRAME:        return "SYNC_FRAME";
    }
    return "???";
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *DescriptorTypeName(unsigned int Type) {
    switch(Type) {
        case DST_DEVICE:
            return "DEVICE";
        case DST_CONFIGURATION:
            return "CONFIGURATION";
        case DST_STRING:
            return "STRING";
        case DST_INTERFACE:
            return "INTERFACE";
        case DST_ENDPOINT:
            return "ENDPOINT";
    }
    return "???";
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *StringName(unsigned int Type) {
    switch(Type) {
        case LANGUAGES_ID:
            return "LANGUAGES_ID";
        /*--- case MANUFACTURER_ID: ---*/
            /*--- return "MANUFACTURER_ID"; ---*/
        case DEVICE_ID:
            return "DEVICE_ID";
        case SERIAL_ID:
            return "SERIAL_ID";
        /*--- case CONFIG1_ID: ---*/
            /*--- return "CONFIG1_ID"; ---*/
        /*--- case INTERFACE1_ID: ---*/
            /*--- return "INTERFACE1_ID"; ---*/
#ifdef CONFIG2_ID
        case CONFIG2_ID:
            return "CONFIG2_ID";
#endif
#ifdef INTERFACE2_ID
        case INTERFACE2_ID:
            return "INTERFACE2_ID";
#endif
    }
    return "???";
}

#endif /*--- #if defined(DEBUG_USBUBIK2EP0) ---*/

/*---------------------------------------------------------------------------*\
    pData muss statischer Buffer sein !!
    signalisiert USB_EP0Send, das Daten gesendet werden sollen
\*---------------------------------------------------------------------------*/
void DefEndpointTx (struct _usb_space *usb_space, void *pData, unsigned char bLen, unsigned short MaxSendLen) {
    unsigned int CSR1_Ep0;

    if(bLen < MaxSendLen) {
        usb_space->USB_Endpoint.SendZeroPacket = TRUE;
    } else {
        usb_space->USB_Endpoint.SendZeroPacket = FALSE;
    }
    usb_space->USB_Endpoint.TxBufferLen     = min(bLen, MaxSendLen);
    usb_space->USB_Endpoint.TxBuffer        = pData;
    usb_space->USB_Endpoint.TxFrameValid    = TRUE;
    USB_WRITE_REGISTER(usb_space, "DefEpTx", IDX, 0);
    USB_READ_REGISTER(usb_space, "DefEpTx", CSR1_IN, &CSR1_Ep0);
    if((CSR1_Ep0 & UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY) == 0) {
        USB_EP0Send(usb_space);
    } else {
        DBG_TRC(("no send 1\n"));
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void DefEndpointStall (struct _usb_space *usb_space) {
    USB_WRITE_REGISTER(usb_space, "DefEndpointStall", IDX, 0);
    USB_WRITE_REGISTER(usb_space, "DefEndpointStall", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SEND_STALL | UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void EndpointInit(struct _usb_space *usb_space, Endpoint *EP, unsigned int EPNumDir, unsigned int Reinit){
    unsigned int IrqEn, Csr2Mode;

    EP->EPNum      = EPNumDir & 0x7F;
    EP->Dir        = (EPDirection)((EPNumDir & 0x80) ? EPin : EPout);

    if(EP->EPNum == 0) {
        return;
    }
    DBG_INF("EndpointInit(EPNum=%x Reinit=%u)\n", EPNumDir, Reinit);

    if (Reinit != 0) {
        return;
    }

    USB_READ_REGISTER_EPX(usb_space, "EPInit", ENP_INT_EN, &IrqEn);
    if(EP->Dir == EPout) {
        /*--- from Pc ---*/
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", IDX, EP->EPNum);
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", MAXP, EP->EPRegSize);
        Csr2Mode = UBIK2_USB_CSR2_IN_BULK |
                   UBIK2_USB_CSR2_IN_MODE_OUT |
                   UBIK2_USB_CSR2_IN_AUTO_SET |
                   0;
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", CSR2_IN,  Csr2Mode);
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", CSR1_OUT, UBIK2_USB_CSR1_OUT_CLR_DATA_TOGGLE);
        Csr2Mode = 0;
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", CSR2_OUT,  Csr2Mode);
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", ENP_INT_EN, IrqEn | UBIK2_USB_ENP_INT_EN_EP(EP->EPNum));
    } else {
        /*--- to Pc ---*/
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", IDX, EP->EPNum);
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", MAXP, EP->EPRegSize);
        Csr2Mode = UBIK2_USB_CSR2_IN_BULK |
                   UBIK2_USB_CSR2_IN_MODE_IN |
                   UBIK2_USB_CSR2_IN_AUTO_SET |
                   0;
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", CSR2_IN,  Csr2Mode);
        /*--- Tx-Interrupt wird nur angeschaltet wenn wirklich was zu senden ist !!! ---*/
        /*--- USB_WRITE_REGISTER(usb_space, "EPInit", ENP_INT_EN, IrqEn | UBIK2_USB_ENP_INT_EN_EP(EP->EPNum)); ---*/
        /*--- Fifo flushen ---*/
        USB_WRITE_REGISTER_EPX(usb_space, "EPInit", CSR1_IN, UBIK2_USB_CSR1_IN_FIFO_FLUSH | UBIK2_USB_CSR1_IN_CLR_DATA_TOGGLE);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void EndpointDeInit(struct _usb_space *usb_space, Endpoint *EP) {
    unsigned int IrqEn;

    if(EP->EPNum == 0) {
        return;
    }
    DBG_INF("EndpointDeinit(%x)\n", EP->EPNum);

    USB_READ_REGISTER_EPX(usb_space, "EPDeInit", ENP_INT_EN, &IrqEn);
    if(EP->Dir == EPout) {
        /*--- from Pc ---*/
        USB_WRITE_REGISTER_EPX(usb_space, "EPDeInit", ENP_INT_EN, IrqEn & ~UBIK2_USB_ENP_INT_EN_EP(EP->EPNum));
        USB_WRITE_REGISTER_EPX(usb_space, "EPDeInit", IDX, EP->EPNum);
        /*--- Fifo flushen ---*/
        USB_WRITE_REGISTER_EPX(usb_space, "EPDeInit", CSR1_OUT, UBIK2_USB_CSR1_OUT_FIFO_FLUSH |UBIK2_USB_CSR1_OUT_CLR_DATA_TOGGLE);
    } else {
        USB_WRITE_REGISTER_EPX(usb_space, "EPDeInit", ENP_INT_EN, IrqEn & ~UBIK2_USB_ENP_INT_EN_EP(EP->EPNum));
    }
    if(EP->ActQueueBuf != NULL) {
        /*--- Queue flushen ---*/
        Enqueue_Buffer(EP->ActQueueBuf->dest_Queue, EP->ActQueueBuf);
        EP->ActQueueBuf = NULL;
    }
    EP->EPNum = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void EndpointSetStalled (struct _usb_space *usb_space, Endpoint *EP, unsigned int bSetReset) {
    unsigned int Csr1_Reg;
    DBG_TRC("EndpointSetStalled(%d) ",bSetReset);

    USB_WRITE_REGISTER(usb_space, "EPSetStall", IDX, EP->EPNum);
    if(EP->Dir == EPout) {
        USB_READ_REGISTER(usb_space, "EPSetStall", CSR1_OUT, &Csr1_Reg);
        if(bSetReset) {
            USB_WRITE_REGISTER(usb_space, "EPSetStall", CSR1_OUT, Csr1_Reg | UBIK2_USB_CSR1_OUT_SEND_STALL);
        } else {
            USB_WRITE_REGISTER(usb_space, "EPSetStall", CSR1_OUT, Csr1_Reg & ~UBIK2_USB_CSR1_OUT_SEND_STALL);
        }
    } else {
        USB_READ_REGISTER(usb_space, "EPSetStall", CSR1_IN, &Csr1_Reg);
        if(bSetReset) {
            USB_WRITE_REGISTER(usb_space, "EPSetStall", CSR1_IN, Csr1_Reg | UBIK2_USB_CSR1_IN_SEND_STALL);
        } else {
            USB_WRITE_REGISTER(usb_space, "EPSetStall", CSR1_IN, Csr1_Reg & ~UBIK2_USB_CSR1_IN_SEND_STALL);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int EndpointIsStalled (struct _usb_space *usb_space, Endpoint *EP) {
    unsigned int RetVal = FALSE, Csr1_Reg;

    USB_WRITE_REGISTER(usb_space, "EPSetStall", IDX, EP->EPNum);
    if(EP->Dir == EPout) {
       USB_READ_REGISTER(usb_space, "EPisStall", CSR1_OUT, &Csr1_Reg);
       RetVal = (Csr1_Reg & UBIK2_USB_CSR1_OUT_SEND_STALL) ? TRUE : FALSE;
    } else {
       USB_READ_REGISTER(usb_space, "EPisStall", CSR1_IN, &Csr1_Reg);
       RetVal = (Csr1_Reg & UBIK2_USB_CSR1_IN_SEND_STALL) ? TRUE : FALSE;
    }
    DBG_TRC("EndpointIsStalled()= %u\n", RetVal);
    return RetVal;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdRequest (struct _usb_space *usb_space, USBDeviceRequest *S) {
    unsigned int Handled = FALSE;

    DBG_TRC("USBStdRequest %s(%u): Typ=%x\n", DevReq2Str(S->bRequest), S->bRequest, S->bmRequestType);
    switch (S->bRequest) {
        case DSR_GET_STATUS:
            switch (S->bmRequestType) {
                case 0x80:
                case 0x81:
                case 0x82:
                    if ((S->wValue == 0) && (S->wLength == 2)) {
                        GetStatus Status;

                        switch (DRRecipient (S)) {
                        case DRR_DEVICE:
                            if (S->wIndex == 0) {
                                unsigned char bSelfPowered, RemoteWakeEnabled;

                                if (USBStdGetStatusDevice (usb_space, &bSelfPowered, &RemoteWakeEnabled)) {
                                    Status.wValue = SWAPBYTES(0);
                                    Status.Device.SelfPowered = bSelfPowered;
                                    Status.Device.RemoteWakeup = RemoteWakeEnabled;
                                    DefEndpointTx (usb_space, (void *)&Status, 2, 2);
                                    Handled = TRUE;
                                }
                            }
                            break;

                        case DRR_INTERFACE:
                            if (S->wIndex == 0) {
                                Status.Interface.reserved = 0;
                                DefEndpointTx (usb_space, (void *)&Status, 2, 2);
                                Handled = TRUE;
                            }
                            break;

                        case DRR_ENDPOINT: {
                                unsigned char       bStalled;
                                GetStatusRequest    Req;

                                Req.bIndex = LOBYTE (S->wIndex);
                                if (USBStdGetStatusEndPoint (usb_space, Req.bIndex, &bStalled)) {
                                    Status.wValue = SWAPBYTES(0);
                                    Status.Endpoint.Stalled = bStalled;
                                    DefEndpointTx (usb_space, (void *)&Status, 2, 2);
                                    Handled = TRUE;
                                }
                            }
                            break;
                        }
                    }
                    if(Handled == TRUE) {
                        USB_WRITE_REGISTER(usb_space, "GetStat", IDX, 0);
                        USB_WRITE_REGISTER(usb_space, "GetStat", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                    }
                    break;
            }
            break;
        case DSR_CLEAR_FEATURE:
            switch (S->bmRequestType) {
                case 0x00:
                case 0x01:
                case 0x02:
                    if (S->wLength == 0) {
                        switch (S->wValue) {
                            case FS_DEVICE_REMOTE_WAKEUP:
                                if ((DRRecipient (S) == DRR_DEVICE) && (S->wIndex == 0)) {
                                    if (USBStdSetRemoteWakeup (usb_space, 0)) {
                                        Handled = TRUE;
                                    }
                                }
                                break;
                            case FS_ENDPOINT_STALL:
                                if (DRRecipient (S) == DRR_ENDPOINT) {
                                    if (USBStdEndPointStall(usb_space, (unsigned char)S->wIndex, 0)) {
                                        Handled = TRUE;
                                    }
                                }
                                break;
                        }
                    }
                    break;
            }
            if(Handled == TRUE) {
                USB_WRITE_REGISTER(usb_space, "ClearFeat", IDX, 0);
                USB_WRITE_REGISTER(usb_space, "ClearFeat", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
            }
            break;
        case DSR_SET_FEATURE:
            switch (S->bmRequestType) {
            case 0x00:
            case 0x01:
            case 0x02:
                if (S->wLength == 0) {
                    switch (S->wValue) {
                    case FS_DEVICE_REMOTE_WAKEUP:
                        if ((DRRecipient (S) == DRR_DEVICE) && (S->wIndex == 0)) {
                            if (USBStdSetRemoteWakeup (usb_space, 1)) {
                                Handled = TRUE;
                            }
                        }
                        break;
                    case FS_ENDPOINT_STALL:
                        if (DRRecipient (S) == DRR_ENDPOINT) {
                            if (USBStdEndPointStall(usb_space, (unsigned char)S->wIndex, 1)) {
                                Handled = TRUE;
                            }
                        }
                        break;
                    }
                }
                break;
            }
            if(Handled == TRUE) {
                USB_WRITE_REGISTER(usb_space, "SetFeat", IDX, 0);
                USB_WRITE_REGISTER(usb_space, "SetFeat", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
            }
            break;
        case DSR_SET_ADDRESS:
            if (S->bmRequestType == 0x00) {
                if ((S->wIndex == 0) && (S->wLength == 0)) {
                    USB_WRITE_REGISTER(usb_space, "SetAddr", FUNC_ADDR , UBIK2_USB_FUNC_ADDR_ADD_UP | LOBYTE (S->wValue));
                    USB_WRITE_REGISTER(usb_space, "SetAddr", IDX, 0);
                    USB_WRITE_REGISTER(usb_space, "SetAddr", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);

                    usb_space->USB_Device.State          = DevUniqueAddr;
                    usb_space->USB_Endpoint.TxFrameValid = FALSE;
                    Handled = TRUE;
                }
            }
            break;
        case DSR_GET_DESCRIPTOR:
            if (S->bmRequestType == 0x80) {
                DBG_TRC(" %s ", DescriptorTypeName(HIBYTE(S->wValue)));

                switch (HIBYTE (S->wValue)) {
                    case DST_DEVICE:
                        if ((LOBYTE (S->wValue) == 0) && (S->wIndex == 0)) {
                            USBDeviceDescriptor *C;
                            unsigned char Len = min (S->wLength, 255);

                            C = USBStdGetDeviceDesc (usb_space, &Len);
                            if (C != 0) {
                                USB_WRITE_REGISTER(usb_space, "GetDevDesc", IDX, 0);
                                USB_WRITE_REGISTER(usb_space, "GetDevDesc", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                                DefEndpointTx(usb_space, (void *)C, Len, S->wLength);
                                Handled = TRUE;
                            }
                        }
                        break;

                    case DST_CONFIGURATION:
                        if (S->wIndex == 0) {
                            USBConfigDescriptor *C;
                            unsigned char Len;

                            C = USBStdGetConfigDesc(usb_space, (unsigned char)(LOBYTE (S->wValue) + 1), &Len);
                            if (C != 0) {
                                USB_WRITE_REGISTER(usb_space, "GetDescrip", IDX, 0);
                                USB_WRITE_REGISTER(usb_space, "GetDescrip", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                                DefEndpointTx (usb_space, (void *)C, Len, S->wLength);
                                Handled = TRUE;
                            }
                        }
                        break;
                    case DST_STRING:
                        {
                            USBStringDescriptor   *C;
                            unsigned char Len;

                            C = USBStdGetStringDesc (usb_space, S->wIndex, LOBYTE (S->wValue), &Len);
                            if (C != 0) {
                                DBG_TRC(" %s len=%u)\n", StringName(LOBYTE (S->wValue)), Len);
                                USB_WRITE_REGISTER(usb_space, "GetStringDescrip", IDX, 0);
                                USB_WRITE_REGISTER(usb_space, "GetStringDescrip", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                                DefEndpointTx (usb_space, (void *)C, Len, S->wLength);
                                Handled = TRUE;
                            }
                        }
                        break;

                    case DST_INTERFACE:
                        break;

                    case DST_ENDPOINT:
                        break;
                }
            }
            break;
        case DSR_SET_DESCRIPTOR:
            USB_WRITE_REGISTER(usb_space, "SetDesc", IDX, 0);
            USB_WRITE_REGISTER(usb_space, "SetDesc", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
            break;
        case DSR_GET_CONFIGURATION:
            if (S->bmRequestType == 0x80) {
                if ((S->wValue == 0) && (S->wIndex == 0) && (S->wLength == 1)) {
                    unsigned char bActiveConfig;

                    if (USBStdGetActivatedConfig (usb_space, &bActiveConfig)) {
                        USB_WRITE_REGISTER(usb_space, "GetConf", IDX, 0);
                        USB_WRITE_REGISTER(usb_space, "GetConf", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                        DefEndpointTx (usb_space, &bActiveConfig, 1, 1);
                        Handled = TRUE;
                    }
                }
            }
            break;
        case DSR_SET_CONFIGURATION:
            if (S->bmRequestType == 0x00) {
                if ((S->wIndex == 0) && (S->wLength == 0)) {
                    if (USBStdActivateConfig (usb_space, LOBYTE (S->wValue), 0)) {
                        USB_WRITE_REGISTER(usb_space, "SetConf", IDX, 0);
                        USB_WRITE_REGISTER(usb_space, "SetConf", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
                        Handled = TRUE;
                    }
                }
            }
            break;
        case DSR_GET_INTERFACE:
            if (S->bmRequestType == 0x81) {
                if ((S->wValue == 0) && (S->wLength == 1)) {
                    unsigned char AltSetting;

                    if (USBStdGetAlternateSetting(usb_space, (unsigned char)S->wIndex, &AltSetting)) {
                        USB_WRITE_REGISTER(usb_space, "GetIntef", IDX, 0);
                        USB_WRITE_REGISTER(usb_space, "GetIntef", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY);
                        DefEndpointTx (usb_space, &AltSetting, 1, 1);
                        Handled = TRUE;
                    }
                }
            }
            break;
        case DSR_SET_INTERFACE:
            if (S->bmRequestType == 0x01) {
                if (S->wLength == 0) {
                    if (USBStdSetAlternateSetting(usb_space, (unsigned char)S->wIndex, (unsigned char)S->wValue)) {
                        USB_WRITE_REGISTER(usb_space, "SetIntef", IDX, 0);
                        USB_WRITE_REGISTER(usb_space, "SetIntef", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
                        Handled = TRUE;
                    }
                }
            }
            break;
        case DSR_SYNC_FRAME:
            if (S->bmRequestType == 0x02) {
                USB_WRITE_REGISTER(usb_space, "DSR", IDX, 0);
                USB_WRITE_REGISTER(usb_space, "DSR", CSR1_IN , UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
            }
            break;
    }
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USB_DefEndpointRxData (struct _usb_space *usb_space,void *pData, unsigned char bLen) {
    unsigned int Handled        = FALSE;

    /*--- DebugPrintf("USB_DefEndpointRxData : %8B\n", pData); ---*/
    if (bLen == sizeof (USBDeviceRequest)) {
        USBDeviceRequest *S = MapDeviceRequestUSB2CPU ((USBDeviceRequest *)pData);

        switch (DRType (S)) {
            case DRType_STANDARD:
                Handled = USBStdRequest (usb_space, S);
                break;
            case DRType_CLASS:
            case DRType_VENDOR:
                break;
        }
    } else {
        DBG_ERR("ERROR USBSTD_Wrong_Len: %d\n",bLen);
    }
    if (!Handled)  {
        DBG_ERR("EP0_STALL\n");
        DefEndpointStall (usb_space); /* USBStdDefaultBehaviour */
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void USBStdReset(struct _usb_space *usb_space) {

    usb_space->USB_Device.State = DevReset;
    DefEndpointReset(usb_space);
    usb_space->USB_Device.State = DevDefaultAddr;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void USB_EP0Send(struct _usb_space *usb_space){
    unsigned int  Index = 0;

    /*--- DBG_TRC("Start <EP0 %x Addr=%x>\n",  usbspace.ubik2_usb_ctrl->CSR1_IN & 0xFF,  usbspace.ubik2_usb_ctrl->FUNC_ADDR & 0xFF); ---*/

    if(usb_space->USB_Endpoint.TxFrameValid  == TRUE) {

        DBG_TRC("USB_EP0Send(Len=%u) %*B\n", usb_space->USB_Endpoint.TxBufferLen, min(8,usb_space->USB_Endpoint.TxBufferLen), usb_space->USB_Endpoint.TxBuffer);
        USB_WRITE_REGISTER(usb_space, "EP0_Send", IDX, 0);

        while(usb_space->USB_Endpoint.TxBufferLen && Index < MAX_AVM_EP0_SIZE) {
            USB_WRITE_REGISTER_NDBG(usb_space, "EP0_Send", EP_FIFO0, *usb_space->USB_Endpoint.TxBuffer++);
            usb_space->USB_Endpoint.TxBufferLen--;
            Index++;
        }

        if(Index < MAX_AVM_EP0_SIZE) {
            /*--- Zero-Packet or short packet to send ---*/
            USB_WRITE_REGISTER(usb_space, "EP0Send short or zero", CSR1_IN, UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY | UBIK2_USB_CSR1_IN_EP0_DATA_END);
            usb_space->USB_Endpoint.TxFrameValid    = FALSE;
        } else if(usb_space->USB_Endpoint.TxBufferLen == 0){
            /*--- DBG_TRC("USB_EP0Send: Csr_1=%x zero(%u)\n", usbspace.ubik2_usb_ctrl->CSR1_IN, usb_space->USB_Endpoint.SendZeroPacket); ---*/
            if(usb_space->USB_Endpoint.SendZeroPacket == FALSE) {
                /*--- kein Zero-packet senden !! ---*/
                usb_space->USB_Endpoint.TxFrameValid = FALSE;
            }
            USB_WRITE_REGISTER(usb_space, "Tx=0", CSR1_IN, UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY);
        } else {
            USB_WRITE_REGISTER(usb_space, "EP0Send: not complete", CSR1_IN, UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char DefEndpointReset(struct _usb_space *usb_space) {
    memset ((unsigned char *)&usb_space->USB_Endpoint, 0, sizeof(usb_space->USB_Endpoint));
    return 0;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USBDeviceDescriptor   *USBStdGetDeviceDesc (struct _usb_space *usb_space, unsigned char *Len){
    memcpy((unsigned char *)&usb_space->DeviceDescriptorToSend,(unsigned char *)&DeviceDescriptor, sizeof(DeviceDescriptor));
    /*--- usb_space->DeviceDescriptorToSend.idVendor  = AVM_ID; ---*/
    /*--- usb_space->DeviceDescriptorToSend.idProduct = GetDeviceClass(); ---*/
    /*--- usb_space->DeviceDescriptorToSend.bcdDevice = GetDeviceVersion(); ---*/
    *Len = usb_space->DeviceDescriptorToSend.bLength;

    return MapDeviceDescCPU2USB (&usb_space->DeviceDescriptorToSend);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USBConfigDescriptor *USBStdGetConfigDesc (struct _usb_space *usb_space, unsigned char bConfig, unsigned char *Len) {
    /*--- unsigned char Attrib; ---*/
    unsigned int i, ai, ei;
    DBG_TRC("USBStdGetConfigDesc=%d\n", bConfig);

    bConfig -= 1;
    if (bConfig < DeviceDescriptor.bNumConfigurations) {
        if (bConfig >= NUM_AVM_CONFIG_DESCS) {
            memcpy((unsigned char *)&usb_space->ConfDescToSend.Config, (unsigned char *)&USBConfDesc[0].Config, sizeof(USBConfDesc[0]));
            usb_space->ConfDescToSend.Config.bConfigurationValue = (unsigned char)(bConfig + 1);
            bConfig = 0;
        } else {
            memcpy((unsigned char *)&usb_space->ConfDescToSend.Config ,(unsigned char *)&USBConfDesc[bConfig].Config, sizeof(USBConfDesc[bConfig]));
        }
        usb_space->ConfDescToSend.Config.wTotalLength = 0;
        /*--- DBG_TRC("If=%u\n", usb_space->ConfDescToSend.Config.bNumInterfaces); ---*/

        for (i = 0; i < usb_space->ConfDescToSend.Config.bNumInterfaces; i++) {
            for(ai = 0; ai < MAX_ALT_INTERFACES; ai++) {
                /*--- DBG_TRC("If[%u][%u] Len=%u\n", i, ai, USBConfDesc[bConfig].Interface[i][ai].Interface. bLength); ---*/
                if(USBConfDesc[bConfig].Interface[i][ai].Interface. bLength) {
                    memcpy((unsigned char *)&(usb_space->ConfDescToSend.Descriptors[usb_space->ConfDescToSend.Config.wTotalLength]),
                           (unsigned char *)&(USBConfDesc[bConfig].Interface[i][ai].Interface), sizeof (USBInterfaceDescriptor));
                    usb_space->ConfDescToSend.Config.wTotalLength += sizeof (USBInterfaceDescriptor);
                    if(*((unsigned char *)&USBConfDesc[bConfig].Interface[i][ai].NonStdDescriptor) != 0) {
                        /*--- 1. Byte != 0: da gibt es noch NonStdDescriptoren ---*/
                        memcpy((unsigned char *)&(usb_space->ConfDescToSend.Descriptors[usb_space->ConfDescToSend.Config.wTotalLength]),
                               (unsigned char *)&USBConfDesc[bConfig].Interface[i][ai].NonStdDescriptor, sizeof(USBNonStdDescriptor));
                        usb_space->ConfDescToSend.Config.wTotalLength += sizeof (USBNonStdDescriptor);
                        /*--- DBG_TRC("NonStd Len=%u\n", sizeof(USBNonStdDescriptor)); ---*/
                    }
                    for (ei = 0; ei < USBConfDesc[bConfig].Interface[i][ai].Interface.bNumEndpoints; ei++) {
                        /*--- DBG_TRC("-- If[%u][%u] ei=%u Len=%u\n", i, ai, ei, sizeof(USBEndpointDescriptor)); ---*/
                        memcpy((unsigned char *)&(usb_space->ConfDescToSend.Descriptors[usb_space->ConfDescToSend.Config.wTotalLength]),
                               (unsigned char *)&(USBConfDesc[bConfig].Interface[i][ai].Endpoint[ei]), sizeof (USBEndpointDescriptor));
                        usb_space->ConfDescToSend.Config.wTotalLength += sizeof (USBEndpointDescriptor);
                    }
                }
            }
        }
        usb_space->ConfDescToSend.Config.wTotalLength += sizeof (USBConfigDescriptor);
        *Len = (unsigned char)usb_space->ConfDescToSend.Config.wTotalLength;
        return MapConfigDescCPU2USB ((USBConfigDescriptor *)&usb_space->ConfDescToSend);
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
    Lokale Funktion, kein mapping
\*---------------------------------------------------------------------------*/
USBInterfaceDescriptor *USBGetInterfaceDesc (struct _usb_space *usb_space, unsigned char bConfig, unsigned char iIndex, unsigned char bAlternateSetting) {

    bConfig -= 1;
    if (bConfig < DeviceDescriptor.bNumConfigurations) {
        if (bConfig >= NUM_AVM_CONFIG_DESCS) {
            bConfig = 0;
        }
        memcpy((unsigned char *)&usb_space->InterfaceToSend, (unsigned char *)&USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Interface, sizeof(usb_space->InterfaceToSend));
        if ((usb_space->InterfaceToSend.bLength != 0) &&
            (usb_space->InterfaceToSend.bInterfaceNumber == iIndex) && (usb_space->InterfaceToSend.bAlternateSetting == bAlternateSetting)) {
             return &usb_space->InterfaceToSend;
        }
    }
    return 0;
}

#if 0
/*---------------------------------------------------------------------------*\
    Lokale Funktion, kein mapping
\*---------------------------------------------------------------------------*/
USBEndpointDescriptor *USBGetEndpointDesc (struct _usb_space *usb_space, unsigned char bConfig, unsigned char iIndex,
                                           unsigned char bAlternateSetting, unsigned char EndPointAddress) {

    unsigned int k;

    bConfig -= 1;
    if (bConfig < DeviceDescriptor.bNumConfigurations) {
        if (bConfig >= NUM_AVM_CONFIG_DESCS) {
            bConfig = 0;
        }
        if ((USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Interface.bInterfaceNumber == iIndex) &&
            (USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Interface.bAlternateSetting == bAlternateSetting)) {
            for (k=0; k<USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Interface.bNumEndpoints; k++) {
                if ((USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Endpoint[k].bLength != 0) &&
                    (USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Endpoint[k].bEndpointAddress == EndPointAddress)) {
                    return &USBConfDesc[bConfig].Interface[iIndex][bAlternateSetting].Endpoint[k];
                }
            }
        }
    }
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdSetRemoteWakeup (struct _usb_space *usb_space, unsigned int fEnable) {
    unsigned int    Handled = FALSE;

    DBG_TRC("StdSetRemoteWakeup %d\n", fEnable);

    /*----- device überhaupt konfiguriert? -----*/
    if (usb_space->USB_Device.State == DevConfigured) {
        if (fEnable) {
            if (usb_space->USB_Device.ActiveConfig.bmAttributes & 0x20) {
                usb_space->USB_Device.bRemoteWakeupEnabled = TRUE;
                Handled = TRUE;
            }
        } else {
            usb_space->USB_Device.bRemoteWakeupEnabled = FALSE;
            Handled = TRUE;
        }
    }
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdGetStatusDevice (struct _usb_space *usb_space, unsigned char *bSelfPowered, unsigned char *bRemoteWakeEnabled) {

    *bSelfPowered       = usb_space->USB_Device.bSelfPowered;
    *bRemoteWakeEnabled = usb_space->USB_Device.bRemoteWakeupEnabled;

    DBG_TRC("StdGetStatusDevice %d,%d\n", *bSelfPowered, *bRemoteWakeEnabled);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdEndPointStall (struct _usb_space *usb_space, unsigned char EndPointNum, unsigned int fStall) {
    unsigned int Handled = FALSE;

    DBG_TRC("StdEndPointStall %x->%d\n", EndPointNum, fStall);
    EndPointNum &= 0x7F;
    /*----- device überhaupt konfiguriert? -----*/
    if ((usb_space->USB_Device.State == DevConfigured) && EndPointNum && EndPointNum < MAX_EP) {

        if (usb_space->USB_Device.EP[EndPointNum].EPNum == EndPointNum) {
            EndpointSetStalled (usb_space, &usb_space->USB_Device.EP[EndPointNum], fStall);
            Handled = TRUE;
        }
    }
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdGetActivatedConfig (struct _usb_space *usb_space, unsigned char *bActiveConfig) {

    if (usb_space->USB_Device.State == DevConfigured) {
        *bActiveConfig = usb_space->USB_Device.ActiveConfig.bConfigurationValue;
    } else {
        *bActiveConfig = 0;
    }
    DBG_TRC("StdGetActivatedConfig %d\n", *bActiveConfig);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdActivateConfig (struct _usb_space *usb_space, unsigned char bConfigValue, unsigned char Reinit) {
    unsigned int        Handled = TRUE, i, ai, ei;
    unsigned char       Len;
    USBConfigDescriptor *ConfigDesc;

    if (Reinit != 0) bConfigValue = 1;

    ConfigDesc = USBStdGetConfigDesc (usb_space, bConfigValue, &Len);

    if (bConfigValue == 0 || ConfigDesc != 0) {
        if ((bConfigValue == 0) || (usb_space->USB_Device.State == DevConfigured)) {
            /*----- in den unkonfigurierten Zustand -----*/
            usb_ubik2_to_upperlayer_ep0(usbep0_Config, 0);
            for (i = 0; i < usb_space->USB_Device.ActiveConfig.bNumInterfaces; i++){
                for (ai = 0; ai < MAX_ALT_INTERFACES; ai++){
                    for( ei = 0; ei < MAX_IF_ENDPOINTS; ei++) {
                        /*--- alle vom Interface 0 Altsetting 0 deinitialsieren ---*/
                        unsigned int EPNum = USBConfDesc[0].Interface[i][ai].Endpoint[ei].bEndpointAddress;
                        if(EPNum) {
                            EndpointDeInit (usb_space, &usb_space->USB_Device.EP[EPNum & 0x3F]);
                        }
                    }
                }
            }
            usb_space->USB_Device.State                = DevUniqueAddr;
            usb_space->USB_Device.ActiveConfig.bLength = 0;
        }
        if (ConfigDesc != 0) {

            memcpy((unsigned char *)&usb_space->USB_Device.ActiveConfig, (unsigned char *)ConfigDesc, sizeof(usb_space->USB_Device.ActiveConfig));
            for (i = 0; i < usb_space->USB_Device.ActiveConfig.bNumInterfaces; i++) {
                usb_space->USB_Device.AltSetInterface[i] = 0;
            }
            /*--- alle vom Interface 0 Altsetting 0 aktivieren ---*/
            for (i = 0; i < usb_space->USB_Device.ActiveConfig.bNumInterfaces; i++)    {
                for( ei = 0; ei < MAX_IF_ENDPOINTS; ei++) {
                    unsigned int EPNum = USBConfDesc[0].Interface[i][0].Endpoint[ei].bEndpointAddress;
                    EndpointInit (usb_space, &usb_space->USB_Device.EP[EPNum & 0x3F], EPNum, Reinit);
                }
            }
            usb_space->USB_Device.State              = DevConfigured;
            usb_space->USB_Device.Configured_DoReset = TRUE;
        }
        usb_space->USB_Device.bRemoteWakeupEnabled = FALSE;
        usb_space->USB_Device.fConfigured = bConfigValue;

        /*--- DevConfigured setzen ---*/
        if(usb_space->USB_Device.State == DevConfigured) {
            usb_ubik2_to_upperlayer_ep0(usbep0_Config, Reinit ? 1 : bConfigValue);
        }
                /*--- Led(LED_2, (bConfigValue != 0)); ---*/
    } else {
        bConfigValue = 0;
        Handled = FALSE;
    }
    DBG_TRC("StdActConfig(%d, %d)\n", bConfigValue, Handled);
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdGetStatusEndPoint (struct _usb_space *usb_space, unsigned char EndPointNum, unsigned char *fStalled) {
    unsigned int Handled = FALSE;

    EndPointNum &= 0x7F;
    /*----- device überhaupt konfiguriert? -----*/
    if ((usb_space->USB_Device.State == DevConfigured) && EndPointNum && EndPointNum < MAX_EP) {
        if (usb_space->USB_Device.EP[EndPointNum].EPNum == EndPointNum) {
            *fStalled = (unsigned char)EndpointIsStalled (usb_space, &usb_space->USB_Device.EP[EndPointNum]);
            Handled = TRUE;
        }
    }

    DBG_TRC("StdGetStatusEndPoint %x->%d\n", EndPointNum, *fStalled);
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdGetAlternateSetting (struct _usb_space *usb_space, unsigned char Interface, unsigned char *Setting) {
    unsigned int    Handled = FALSE;

    /*----- device überhaupt konfiguriert? -----*/
    if (usb_space->USB_Device.State == DevConfigured) {
        *Setting = (unsigned char)usb_space->USB_Device.AltSetInterface[Interface];
        if (USBGetInterfaceDesc (usb_space, usb_space->USB_Device.ActiveConfig.bConfigurationValue, Interface, *Setting)) {
            Handled = TRUE;
        }
    }

    DBG_TRC("StdGetAlternateSetting %d->%d\n", Interface, *Setting);
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define DST_STRING                  0x03

const unsigned char LANGUAGES_ID_STRING[] = { "\x04\x03\x09\x04" };
static USBStringDescriptor USBStringDescArray[MAX_USB_STRING_ID];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void InitUSBStdGetStringDesc (void) {
    memset (USBStringDescArray, 0, sizeof (USBStringDescArray));
    memcpy (&USBStringDescArray[0], LANGUAGES_ID_STRING, sizeof (LANGUAGES_ID_STRING));
}

unsigned SetOneUSBStdGetStringDesc (unsigned Index, const char *pString, unsigned UseLast8) {
    unsigned i;
    unsigned len = (pString && *pString) ? (strlen (pString) + 1) : 0;
    if (UseLast8 && (len > 9)) {   // 8 Chars + Null-Terminator
        pString += len - 9;
        len = 9;
    }
    USBStringDescArray[Index].bLength         = len * 2;
    USBStringDescArray[Index].bDescriptorType = 0x03;
    for (i = 0 ; i < len ; i++) {
        *(unsigned short *)(USBStringDescArray[Index].StringArray + (i * 2)) = pString[i];
    }
    return (len) ? 0 : 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USBStringDescriptor *USBStdGetStringDesc (struct _usb_space *usb_space, unsigned int LangId,
                                          unsigned char Index, unsigned char *Len) {
    USBStringDescriptor *pStringDesc;
    LangId = LangId;
    if ((Index < MAX_USB_STRING_ID) && (USBStringDescArray[Index].bLength > 0)) {
        pStringDesc = &USBStringDescArray[Index];
        *Len        = pStringDesc->bLength;
    } else {
        pStringDesc = 0;
        *Len        = 0;
    }
    return pStringDesc;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int USBStdSetAlternateSetting (struct _usb_space *usb_space, unsigned char Interface, unsigned char Setting) {
    unsigned int Handled = FALSE;
    unsigned int OldSetting, i, EPNum;

    DBG_TRC("StdSetAlternateSetting %d->%d\n", Interface, Setting);
    /*----- device überhaupt konfiguriert? -----*/
    if (usb_space->USB_Device.State == DevConfigured) {
        USBInterfaceDescriptor *InterfDesc;

        InterfDesc = USBGetInterfaceDesc (usb_space, usb_space->USB_Device.ActiveConfig.bConfigurationValue, Interface, Setting);
        if (InterfDesc != 0) {
             OldSetting = usb_space->USB_Device.AltSetInterface[Interface];
             /*--- Alternate-Setting - alten Endpoints deinitialisieren ---*/
             for( i = 0; i < MAX_IF_ENDPOINTS; i++) {
                 EPNum = USBConfDesc[0].Interface[Interface][OldSetting].Endpoint[i].bEndpointAddress;
                 if(EPNum) {
                     EndpointDeInit(usb_space, &usb_space->USB_Device.EP[EPNum & 0x3F]);
                 }
             }
             /*--- Alternate-Setting - neuen Endpoints aufsetzen ---*/
             for( i = 0; i < MAX_IF_ENDPOINTS; i++) {
                 EPNum = USBConfDesc[0].Interface[Interface][Setting].Endpoint[i].bEndpointAddress;
                 EndpointInit (usb_space, &usb_space->USB_Device.EP[EPNum & 0x3F], EPNum, 0);
            }
            usb_space->USB_Device.AltSetInterface[Interface] = Setting;
            /*--- DBG_INF("Altsetting(%u)\n", Setting); ---*/
            usb_ubik2_to_upperlayer_ep0(usbep0_AlternateSetting, Setting);
            Handled = TRUE;
        }
    }
    return Handled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void USB_HandleReset (struct _usb_space *usb_space, unsigned int Reinit) {
    unsigned char Len;

    usb_space->USB_Endpoint.TxFrameValid  = FALSE;
    if (usb_space->USB_Device.State == DevDefaultAddr) {
        return; /* war schon mal da */
    }
    if (usb_space->USB_Device.State > DevUniqueAddr) {
        USBStdActivateConfig(usb_space, 0, 0);
    }

    USBStdReset(usb_space);
    usb_space->USB_Device.bSelfPowered = (unsigned char)(((USBStdGetConfigDesc (usb_space, 1, &Len))->bmAttributes & 0x40) ? 1 : 0);
    if (Reinit != 0) {
        USBStdActivateConfig(usb_space, 0, Reinit);
    }
}
#if 0
/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/
int USB_IsSuspended(void) {
    struct _usb_space *usb_space =  &usbspace;
    unsigned int PwMg;
    ep0_assert(usb_space->ubik2_usb_ctrl == (struct _ubik2_usb_ctrl *)UBIK2_USBBASE);

    USB_READ_REGISTER_NDBG(usb_space, "USB_IsSuspended", PWR_MGT, &PwMg);
    return (PwMg & UBIK2_USB_PWR_MGT_SUSPEND_MD) ?
                        ((usb_space->USB_Device.bRemoteWakeupEnabled != FALSE) ? 2 : 1) : 0;
}

/*-----------------------------------------------------------------------------*\
    Generierung des Wakeup impulses
\*-----------------------------------------------------------------------------*/
void USB_WakeupPC(void) {
    unsigned int PwMg;
    struct _usb_space *usb_space =  &usbspace;

    if(usb_space->USB_Device.bRemoteWakeupEnabled != FALSE){
        PrintInfo(("WAKEUP_PC\n"));
        USB_READ_REGISTER(usb_space, "USB_WakeupPC", PWR_MGT, &PwMg);
        USB_WRITE_REGISTER(usb_space, "USB_WakeupPC", PWR_MGT, PwMg | UBIK2_USB_PWR_MGT_UC_RESUME);
        Sleep(10);
        USB_WRITE_REGISTER(usb_space, "USB_WakeupPC", PWR_MGT, PwMg & ~UBIK2_USB_PWR_MGT_UC_RESUME);
        Sleep(5);
                if (USB_IsSuspended()) usb_space->USB_Device.bRemoteWakeupEnabled = FALSE; /*--- PC ist irgenwie abhanden gekommen ---*/
                else USB_HandleResume();
    }
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void USB_HandleSuspend(struct _usb_space *usb_space) {

    if(usb_space->USB_Device.bRemoteWakeupEnabled == FALSE) {
        /*--- falls nicht Remote-Wakeup-faehig dann hier neu konfigurierbar ---*/
        USB_WRITE_REGISTER(usb_space, "SetAddr", FUNC_ADDR , 0); /*--- Addresse auf '0' ---*/
        USB_HandleReset(usb_space, 0);
        DebugPrintf("\nSUSPEND\n");
    } else {
        if(usb_space->USB_Device.State == DevConfigured) {
            usb_ubik2_to_upperlayer_ep0(usbep0_Config, 0);
        }
        /*--- Led(LED_2, FALSE); ---*/
        DebugPrintf("SUSPEND(Wakeup)\n");
    }
    USB_WRITE_REGISTER(usb_space, "Suspend", USB_INT_EN, UBIK2_USB_USB_INT_EN_RESET);
    USB_WRITE_REGISTER(usb_space, "Suspend", USB_INT, UBIK2_USB_INT_SUSPEND);
    usb_space->SuspendMode = 1;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void USB_HandleResume(struct _usb_space *usb_space){

    if(usb_space->USB_Device.State == DevConfigured) {
        usb_ubik2_to_upperlayer_ep0(usbep0_Config, usb_space->USB_Device.fConfigured);
        /*--- Led(LED_2, TRUE); ---*/
        DebugPrintf("RESUME\n");
    }

    USB_WRITE_REGISTER(usb_space, "Resume", USB_INT_EN,
                                            UBIK2_USB_USB_INT_EN_RESET |
                                            UBIK2_USB_USB_INT_EN_SUSPEND);
    USB_WRITE_REGISTER(usb_space, "Resume", USB_INT, (UBIK2_USB_INT_RESUME | UBIK2_USB_INT_SUSPEND));
    usb_space->SuspendMode = 0;
}
