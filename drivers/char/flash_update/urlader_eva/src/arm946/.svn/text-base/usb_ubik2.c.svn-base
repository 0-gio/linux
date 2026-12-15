/*--------------------------------------------------------------------------------------*\
    $Header: //Avm-Fs01/Entwicklung/basis/Generierung/Firmware/aladin4/usb/src/rcs/USB_IRQ.C 1.39 2004/11/11 15:53:48Z ugillieron Exp $

    $Id: USB_IRQ.C 1.39 2004/11/11 15:53:48Z ugillieron Exp $

    $Log: USB_IRQ.C $
\*-------------------------------------------------------------------------------------*/

#include <asm/io.h>
#include "_stdio.h"
#include "sysdefs.h"
#include "memory.h"
#include "urlader_config.h"
#include "queue.h"
#include "usb_ubik2ep0.h"
#include "usb_ubik2.h"
#include "arm946e.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
/*--- #define DEBUG_USBUBIK2 ---*/
#endif/*--- #if !defined(NDEBUG) ---*/

#if defined(DEBUG_USBUBIK2)
#define DBG_TRC(arg...)     DebugPrintf(arg)
#else/*--- #if #defined(DEBUG_USBUBIK2EP0) ---*/
#define DBG_TRC(arg...)
#endif /*--- #else ---*//*--- #if #defined(DEBUG_USBUBIK2) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
Queue           Usb_Rx_Queue_EP0;       /*--- davon können beliebige angelegt werden (siehe Usb_Init) ---*/
Queue           Usb_Rx_Queue_EP1;       /*--- davon können beliebige angelegt werden (siehe Usb_Init) ---*/
Queue           Usb_Tx_Queue_EP0;
Queue           Usb_Tx_Queue_EP1;       /*--- bulk endpoint ---*/
Queue           Usb_Tx_Queue_EP2;       /*--- interrupt endpoint ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void usb_ubik2_initqueue(Queue *Q, char *Name) {
    Q->head = Q->tail = NULL;
    Q->size = 0;
#ifdef DEBUG_USB
    Q->name = Name;
#endif
}

struct _usb_space usbspace;

#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *Name_usb_ubik2status(enum _usb_ubik2status Status) {
    return
    Status == usbep0_Reset   ? "usbep0_Reset" :
    Status == usbep0_Resume  ? "usbep0_Resume" :
    Status == usbep0_Suspend ? "usbep0_Suspend" :
    Status == usbep0_Stall   ? "usbep0_Stall" :
    Status == usbep0_UnStall ? "usbep0_UnStall" :
    Status == usbep0_Config  ? "usbep0_Config" :
    Status == usbep0_AlternateSetting ? "usbep0_AlternateSetting":
    "??";
}
#endif/*--- #if !defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
 * schickt an das UpperLayer das spezielle EP0 Packet (ein Byte Status davor)
\*-------------------------------------------------------------------------------------*/
void usb_ubik2_to_upperlayer_ep0(enum _usb_ubik2status Status, unsigned int arg) {
    union _usb_ep0_header ep0h;
    Item *Queue  = Dequeue_Buffer(&free_Queue);

    if(Queue == NULL) {
        DBG_ERR("usb: alloc failed\n");
        return;
    }
    ep0h.header.Status = Status;
    ep0h.header.arg    = arg;

    Queue->pData           = (unsigned char *)Queue->Data;
    memcpy(Queue->pData, &ep0h, sizeof(ep0h));
    Queue->Parameter.Dword = sizeof(ep0h);

    Enqueue_Buffer(&Usb_Rx_Queue_EP0, Queue);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void usb_ubik2_handle_from_upperlayer(struct _usb_space *usb_space){
    union _usb_ep0_header ep0;
    Item *ActQueueBuf;

    /*--- neues Packet ---*/
    ActQueueBuf        = Dequeue_Buffer(&Usb_Tx_Queue_EP0);
    if(ActQueueBuf == NULL) {
        return;
    }
    memcpy(&ep0,  ActQueueBuf->pData, sizeof(ep0));
    switch(ep0.header.Status) {
        case usbep0_Stall:
            EndpointSetStalled (usb_space, &usb_space->USB_Device.EP[ep0.header.arg], 1);
            break;
        case usbep0_UnStall:
            EndpointSetStalled (usb_space, &usb_space->USB_Device.EP[ep0.header.arg], 0);
            break;
        default:
            DBG_ERR("usb_ubik2_handle_from_upperlayer: false cmd\n");
            break;
    }
    DBG_ERR("usb_ubik2_handle_from_upperlayer: Enqueue\n");
    Enqueue_Buffer(ActQueueBuf->dest_Queue, ActQueueBuf);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void FlushQueue(Queue *TxQueue) {
    for(;;) {
        Item *ActQueueBuf = Dequeue_Buffer(TxQueue);
        if(ActQueueBuf == NULL) {
            break;
        }
        DBG_ERR("FlushQueue: Enqueue\n");
        Enqueue_Buffer(ActQueueBuf->dest_Queue, ActQueueBuf);
    }
}

/*-------------------------------------------------------------------------------------*\
 * Der Endpoint darf nur im konfigurierten Zudand aufgrufen werden !
 * nicht für EP0 !!
 *
 * Achtung! Wenn OUT_PKT_RDY gesetzt, wird der Irq vorher rückgesetzt, es ist aber möglich, das
 * sogar 2 Packete in den Fifos sind, für das zweite Paket gibt es dann keinen Trigger!!
 * Deshalb muss auch ohne Irq ein weiteres Mal getriggert werden!!!
\*-------------------------------------------------------------------------------------*/
void usb_ubik2_do_rx(struct _usb_space *usb_space, Endpoint *ERx) {
    unsigned int Csr1_Out;
    unsigned int Len = 0, HighLen, LowLen;
    unsigned int EPIrqStatus;
    unsigned int i;

    if(ERx->ActQueueBuf == NULL) {
        /*--- neues Packet ---*/
        ERx->ActQueueBuf        = Dequeue_Buffer(&free_Queue);
        if(ERx->ActQueueBuf == NULL) {
            DBG_ERR(("usb_ubik2_do_rx: no Buffer\n"));
            return;
        }
        ERx->ActQueueBuf->pData      = ERx->ActQueueBuf->Data;
    }
    USB_READ_REGISTER_NDBG(usb_space, "EPRx", EP_INT, &EPIrqStatus);
/*--- if(EPIrqStatus)DebugPrintf("EP %x %x %x", EPIrqStatus, UBIK2_USB_ENP_INT_EP(ERx->EPNum), ERx->EPNum); ---*/
    if((EPIrqStatus & UBIK2_USB_ENP_INT_EP(ERx->EPNum)) || ERx->Flag) {
        USB_WRITE_REGISTER_RX(usb_space, "EPRx", IDX, ERx->EPNum);
        USB_READ_REGISTER_RX(usb_space, "EPRx", CSR1_OUT, &Csr1_Out);

        if(Csr1_Out & UBIK2_USB_CSR1_OUT_SENT_STALL) {
            DBG_TRC(("EPRx -> Stall received!\n"));
            USB_WRITE_REGISTER_TX(usb_space, "usb_ubik2_do_rx", CSR1_OUT, UBIK2_USB_CSR1_OUT_SENT_STALL);
             usb_ubik2_to_upperlayer_ep0(usbep0_Stall, ERx->EPNum);
             return;
        }
        if(Csr1_Out & UBIK2_USB_CSR1_OUT_IN_PKT_RDY) {
            USB_WRITE_REGISTER_RX(usb_space, "EPRx", EP_INT, UBIK2_USB_ENP_INT_EP(ERx->EPNum));

            /*--- Packet received ---*/
            USB_READ_REGISTER_RX(usb_space, "EPRx", FIFO_OUTWCNT1,&LowLen);
            USB_READ_REGISTER_RX(usb_space, "EPRx", FIFO_OUTWCNT2,&HighLen);
            Len = (HighLen << 8) | LowLen;

            for(i = 0; i < Len; i++) {
                /*--- USB_READ_REGISTER_NDBG(usb_space, "EPRx", EP_FIFO1, ERx->ActQueueBuf->pData++); ---*/
                *ERx->ActQueueBuf->pData++ = *UBIK2_USB_EP_FIFO(ERx->EPNum);
            }
            USB_WRITE_REGISTER_RX(usb_space, "EPRx", CSR1_OUT, 0);
            ERx->ActQueueBuf->Parameter.Dword += Len;
            if(Len == 0 || Len  < MAX_EP_SIZE) {
                /*--- Ende des USB-Frames erreicht sende ans UpperLayer ---*/
                Enqueue_Buffer(ERx->IFQueue, ERx->ActQueueBuf);
                ERx->ActQueueBuf = NULL;
            }

                        /* Hier der Workaround, bei dem nochmal geguckt wird, ob noch ein */
                        /* Paket in der FiFO ist. Falls neues Paket anliegt (fuer das kein */
                        /* neuer Int mehr ausgeloest wird), muss Fkt nochmal aufgerufen werden */
                        USB_READ_REGISTER_RX(usb_space, "EPRx", CSR1_OUT, &Csr1_Out);
                        if(Csr1_Out & UBIK2_USB_CSR1_OUT_IN_PKT_RDY) {
                USB_READ_REGISTER_RX(usb_space, "EPRx", FIFO_OUTWCNT1, &LowLen);
                                ERx->Flag = 1;
                        } else {
                                ERx->Flag = 0;
                }
        } else {
            ERx->Flag = 0;
        }
    }
}

/*-------------------------------------------------------------------------------------*\
 * Der Endpoint darf nur im konfigurierten Zustand aufgerufen werden !
 * nicht für EP0 !!
\*-------------------------------------------------------------------------------------*/
void usb_ubik2_do_tx(struct _usb_space *usb_space, Endpoint *ETx) {
    unsigned int Len = 0;
    unsigned int i, IrqEnabled;
    unsigned int Csr1_In;
    unsigned int EPIrqStatus;

    USB_READ_REGISTER_NDBG(usb_space, "EPTx", EP_INT, &EPIrqStatus);

    /*--- initial muessen wir mit TxEnaIrq triggern ---*/
    if((EPIrqStatus & UBIK2_USB_ENP_INT_EP(ETx->EPNum)) || ETx->Flag) {
        ETx->Flag = 0;
        USB_WRITE_REGISTER_NDBG(usb_space, "EPTx", IDX, ETx->EPNum);
        USB_READ_REGISTER_NDBG(usb_space, "EPTx", CSR1_IN, &Csr1_In);
        if(Csr1_In & UBIK2_USB_CSR1_OUT_SENT_STALL ) {
             DBG_TRC(("usb_ubik2_do_tx -> Stall received!\n"));
             USB_WRITE_REGISTER_RX(usb_space, "EPTx", CSR1_IN, UBIK2_USB_CSR1_IN_SENT_STALL);
             usb_ubik2_to_upperlayer_ep0(usbep0_Stall, ETx->EPNum);
             return;
        }
        if((Csr1_In & UBIK2_USB_CSR1_IN_IN_PKT_RDY) != 0) {
            /* Sendevorgang laeuft noch */
            return;
        }
        /* END_INT_EN wird im Tx-Handler und nicht in der EndpointConfig */
        /* behandelt, weil sonst nach Sendeende staendig ein tx-int ausgeloest wuerde */
        USB_READ_REGISTER_NDBG(usb_space, "EPTx", ENP_INT_EN, &IrqEnabled);
        if(ETx->ActQueueBuf == NULL) {
            /*--- neues Packet ---*/
            ETx->ActQueueBuf  = Dequeue_Buffer(ETx->IFQueue);
        }
        if(ETx->ActQueueBuf == NULL) {
            /*--- Tx-Irq ausschalten trigger wenn neues Paket ---*/
            ETx->Flag = 1;
            USB_WRITE_REGISTER_NDBG(usb_space, "EPTx", ENP_INT_EN, IrqEnabled & ~UBIK2_USB_ENP_INT_EP(ETx->EPNum));
            /*--- INT2 IRQ Rücksetzen ---*/
            USB_WRITE_REGISTER_NDBG(usb_space, "EPTx", EP_INT, UBIK2_USB_ENP_INT_EP(ETx->EPNum));
            return;
        }
        /*--- INT2 IRQ Rücksetzen ---*/
        USB_WRITE_REGISTER_TX(usb_space, "EPTx", EP_INT, UBIK2_USB_ENP_INT_EP(ETx->EPNum));

        /*--- Tx-Irq anschalten - trigger für weiteren 64 Byte-Block ---*/
        USB_WRITE_REGISTER_TX(usb_space, "EPTx", ENP_INT_EN, IrqEnabled | UBIK2_USB_ENP_INT_EP(ETx->EPNum));

        Len =  min (ETx->ActQueueBuf->Parameter.Dword,
            (ETx->EPRegSize == UBIK2_USB_MAXP_64) ? 64 : 8);
        for(i = 0; i < Len; i++) {
            //USB_WRITE_REGISTER_NDBG(usb_space, "EPTx", EP_FIFO2, *ETx->ActQueueBuf->pData++);
            *UBIK2_USB_EP_FIFO(ETx->EPNum) = *ETx->ActQueueBuf->pData++;
        }
        DBG_USB_TX("EPTx: (Len=%u) %*B\n", Len, Len, ETx->ActQueueBuf->pData - Len);
        ETx->ActQueueBuf->Parameter.Dword -= Len;

        /* laut manual: "The mcu sets this bit after writing a packet of data into the FIFO." */
        USB_WRITE_REGISTER_TX(usb_space, "EPTx", CSR1_IN, UBIK2_USB_CSR1_IN_IN_PKT_RDY);

        if (Len < ((ETx->EPRegSize == UBIK2_USB_MAXP_64) ? 64 : 8)) {
            /* damit ist auch gegeben: !ETx->ActQueueBuf->Parameter.Dword */
            Enqueue_Buffer(ETx->ActQueueBuf->dest_Queue, ETx->ActQueueBuf);
            ETx->ActQueueBuf = NULL;
        } /* sonst: zusaetzliches ZeroPacket */
    }
    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void USB_Ubik2Init(void) {
    struct _usb_space *usb_space = &usbspace;
    unsigned int FuncAddr = 0;

    DBG_TRC("USB_Ubik2Init %p\n", usb_space);

#define USB_INIT_QUEUE(Q)   usb_ubik2_initqueue(&(Q), #Q)
    USB_INIT_QUEUE(Usb_Rx_Queue_EP0);
    USB_INIT_QUEUE(Usb_Rx_Queue_EP1);
    USB_INIT_QUEUE(Usb_Tx_Queue_EP0);
    USB_INIT_QUEUE(Usb_Tx_Queue_EP1);
    USB_INIT_QUEUE(Usb_Tx_Queue_EP2);

    usb_space->USB_Device.EP[EP_DATAOUT & 0x3F].IFQueue       = &Usb_Rx_Queue_EP1;
    usb_space->USB_Device.EP[EP_DATAOUT & 0x3F].EPRegSize     = UBIK2_USB_MAXP_64;
    usb_space->USB_Device.EP[EP_DATAIN & 0x3F].IFQueue        = &Usb_Tx_Queue_EP2;
    usb_space->USB_Device.EP[EP_DATAIN & 0x3F].EPRegSize      = UBIK2_USB_MAXP_64;
    usb_space->USB_Device.EP[EP_INTERRUPTIN & 0x3F].IFQueue   = &Usb_Tx_Queue_EP1;
    usb_space->USB_Device.EP[EP_INTERRUPTIN & 0x3F].EPRegSize = UBIK2_USB_MAXP_8;

    /*--- alle im EP0-Bereich benötigten Fkt. muessen per Funktionspointer verfügbar gemacht werden ---*/
    usb_space->ubik2_usb_ctrl = (struct _ubik2_ioarea_usb *)UBIK2_USBBASE;

    USB_READ_REGISTER(usb_space, "USB_Init", FUNC_ADDR, &FuncAddr);
    if(USB_Pullup_Enabled() == 0 || FuncAddr == 0) {
        usb_space->SuspendMode  = 0;
        /*--- *(UBIK2_RESETCONFIG) |= UBIK2_RESETCONFIG_USBRES; ---*/
        /*--- Sleep(1); ---*/
        /*--- *(UBIK2_RESETCONFIG) &= ~UBIK2_RESETCONFIG_USBRES; ---*/

        /*--- Irqs initial loeschen ---*/
        USB_WRITE_REGISTER(usb_space, "Init",  USB_INT, UBIK2_USB_INT_RESET  |
                                               UBIK2_USB_INT_RESUME |
                                               UBIK2_USB_INT_SUSPEND);
        USB_WRITE_REGISTER(usb_space, "Init",  EP_INT,
                                               UBIK2_USB_ENP_INT_EP5 |
                                               UBIK2_USB_ENP_INT_EP4 |
                                               UBIK2_USB_ENP_INT_EP3 |
                                               UBIK2_USB_ENP_INT_EP2 |
                                               UBIK2_USB_ENP_INT_EP1 |
                                               UBIK2_USB_ENP_INT_EP0);

        USB_WRITE_REGISTER(usb_space, "Init",  ENP_INT_EN, UBIK2_USB_ENP_INT_EP0);
        USB_WRITE_REGISTER(usb_space, "Init",  USB_INT_EN,
                                               UBIK2_USB_USB_INT_EN_RESET |
                                               UBIK2_USB_USB_INT_EN_SUSPEND);

        /*--- USB_WRITE_REGISTER(usb_space, "Init", FUNC_ADDR , UBIK2_USB_FUNC_ADDR_ADD_UP | 0); ---*/

        USB_WRITE_REGISTER(usb_space, "Init",PWR_MGT,
                                              UBIK2_USB_PWR_MGT_EN_SUSPEND |
                                               0
                                           );
        USB_WRITE_REGISTER(usb_space, "Init", IDX, 0);
        USB_WRITE_REGISTER(usb_space, "Init", MAXP, UBIK2_USB_MAXP_8);

        SetUSBEnable();
    } else {
        DBG_ERR("USB_Init: only usb reconfig USBADDR: %02x\n", FuncAddr);
                USB_HandleReset(usb_space, 1);
    }
    DBG_TRC("USB_Ubik2Init done\n");
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int USB_Ubik2Poll(void) {
    struct _usb_space *usb_space = &usbspace;
    unsigned int EPIrqStatus, USBIrqStatus, i;

    /*--- falls noch nicht konfiguriert: Tx-Daten sofort flushen ---*/
    if(usb_space->USB_Device.State == DevConfigured ) {
        /*--- FlushQueue(&Usb_Tx_Queue_EP1); ---*/
        /*--- FlushQueue(&Usb_Tx_Queue_EP2); ---*/
    }
    if(Usb_Tx_Queue_EP0.size) {
        usb_ubik2_handle_from_upperlayer(usb_space);
    }
    for(i = 1; i < MAX_EP; i++) {
        /*--- EPx behandeln ---*/
        if(usb_space->USB_Device.EP[i].EPNum) {
            /*--- EP ist aktiv ---*/
            if(usb_space->USB_Device.EP[i].Dir == EPin) {
                /*--- ToPc ---*/
                usb_ubik2_do_tx(usb_space, &usb_space->USB_Device.EP[i]);
            } else {
                /*--- FromPc ---*/
                usb_ubik2_do_rx(usb_space, &usb_space->USB_Device.EP[i]);
            }
        }
    }
    USB_READ_REGISTER_NDBG(usb_space, "EP0", EP_INT, &EPIrqStatus);

    if(EPIrqStatus & UBIK2_USB_ENP_INT_EP0) {
         unsigned int CSR1_Ep0;

         /*--- vorher löschen da sonst neuer verloren gehen kann !! ---*/
         USB_WRITE_REGISTER(usb_space, "EP0", EP_INT, UBIK2_USB_ENP_INT_EP0);

         USB_WRITE_REGISTER(usb_space, "EP0", IDX, 0);
         USB_READ_REGISTER(usb_space, "EP0", CSR1_IN, &CSR1_Ep0);
         if(CSR1_Ep0 & UBIK2_USB_CSR1_IN_EP0_SENT_STALL) {
             USB_WRITE_REGISTER(usb_space, "Stall", CSR1_IN, UBIK2_USB_CSR1_IN_EP0_SENT_STALL);
             usb_ubik2_to_upperlayer_ep0(usbep0_Stall, 0);
         }
         if(CSR1_Ep0 & UBIK2_USB_CSR1_IN_EP0_SETUP_END) {
             /*--- Transfer von USB beendet bevor DATA_END bekommen: aktuelle Paket verwerfen !! ---*/
             usb_space->USB_Endpoint.TxFrameValid = FALSE;
             USB_WRITE_REGISTER(usb_space, "SetupEnd", CSR1_IN, UBIK2_USB_CSR1_IN_EP0_SERVICED_SETUP_END);
         }

         if(CSR1_Ep0 & UBIK2_USB_CSR1_IN_EP0_OUT_PKT_RDY) {
                /*--- SETUP Packet empfangen ---*/
                unsigned char SetupByte[8], i;
                for(i = 0; i < 8; i++) {
                   USB_READ_REGISTER_NDBG(usb_space, "EP0", EP_FIFO0, &SetupByte[i]);
                }
                USB_DefEndpointRxData(usb_space, (void *)SetupByte, 8);
         }

         /*--- können wieder Daten gesendet werden ---*/
         USB_READ_REGISTER(usb_space, "EP0-before Send", CSR1_IN, &CSR1_Ep0);
         if((CSR1_Ep0 & UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY) == 0) {
            USB_EP0Send(usb_space);
         } else {
             DBG_TRC(("USB:EP0 done (no send)\n"));
         }
    }

    USB_READ_REGISTER_NDBG(usb_space, "EP0", USB_INT, &USBIrqStatus);
    /*-------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------*/
    if((USBIrqStatus & UBIK2_USB_INT_SUSPEND) && (usb_space->SuspendMode == 0)) {
        /*--- leider liefert er im SuspendModus immer eine SUSPEND_INT irgenwie nicht löschbbar ??? ---*/
        USB_HandleSuspend(usb_space);
        usb_ubik2_to_upperlayer_ep0(usbep0_Suspend, 0);
    }

    /*-------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------*/
    if(USBIrqStatus & UBIK2_USB_INT_RESUME) {
        USB_HandleResume(usb_space);
        /*--- Status zum Upper-Layer ---*/
        usb_ubik2_to_upperlayer_ep0(usbep0_Resume, 0);
    }

    /*-------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------*/
    if(USBIrqStatus & UBIK2_USB_INT_RESET) {
                /*--- DebugPrintf("USBRESET\n"); ---*/
        USB_WRITE_REGISTER(usb_space, "Reset", USB_INT, UBIK2_USB_INT_RESET);
        USB_HandleReset(usb_space, 0);
        /*--- Suspend wieder scharf schalten - da mit USB-Reset zurückgesetzt !!!! ---*/
        USB_WRITE_REGISTER(usb_space, "Reset", PWR_MGT, UBIK2_USB_PWR_MGT_EN_SUSPEND);
        USB_WRITE_REGISTER(usb_space, "Reset", ENP_INT_EN, UBIK2_USB_ENP_INT_EP0);
        USB_HandleResume(usb_space);
        usb_ubik2_to_upperlayer_ep0(usbep0_Reset, 0);
    }
    return 0;
}
