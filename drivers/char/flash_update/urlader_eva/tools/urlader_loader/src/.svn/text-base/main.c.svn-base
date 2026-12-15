/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#include "target.h"

#include "urlader_loader.h"
#include "urlader_config.h"
#include "crc32-8.h"
#include "queue.h"
#include "ip.h"
#include "flash16.h"
#include "errors.h"

#ifndef NDEBUG
#define DEBUG
#define DBG(args...)        DebugPrintf(args)
#else
#define DBG(args...)    
#endif

#if defined(ARM1176)
int cpmac_action(Item **buffer, unsigned int control);
#else
int cpmac_action(Item *buffer, unsigned int control);
#endif
int Exec(unsigned int *address, unsigned int *config, unsigned char *pDataEnd);

extern unsigned int  DATA_END;          /*--- an dieser Adresse steht die Defaultconfiguration ---*/
extern unsigned int  START_FLASH_FKT;   /*--- hierhin wird der 2. Urlader geladen, der dann auch flasht ---*/
extern eth_HwAddress sed_ethMacAddr;    /*--- unsere MAC-Adresse ---*/

static Item __attribute__ ((aligned(128)))buffer;

/*------------------------------------------------------------------------------------------*\
 * in Databuffer wird der Rest nachgeladen, er besteht aus den flash-funktionen und dem
 * eigentlichen Urlader (siehe Linkfile)
\*------------------------------------------------------------------------------------------*/
static unsigned char *Databuffer = (unsigned char *)&START_FLASH_FKT;   
static unsigned char *pDatabuffer; 
static unsigned char index;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *memcpy(void *Dest, const void *Source, size_t Count) {
    unsigned char *_Dest   = (unsigned char *)Dest;
    unsigned char *_Source = (unsigned char *)Source;
    while(Count--)
        *_Dest++ = *_Source++;
    return Dest;
}

#if defined(BIG_ENDIAN)
#define sfix(a)    ((((a)>>8)&0x0ff)|(((a)<<8)&0x0ff00))
#define be_lfix(a)    ((((a)>>24)&0x0ff)|(((a)>>8)&0x0ff00)|(((a)<<8)&0x0ff0000)|(((a)<<24)&0xff000000))
#else
#define sfix(a)
#define be_lfix(a)
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int parse_buffer (Item *buffer) {

    eth_Header      *eth;
    urlader_Header  *data_head;
    unsigned char   *data;
    unsigned int    crc;

    eth             = (eth_Header *)buffer->pData;
    buffer->pData  += ETH_HEADER_LENGTH;
    data_head       = (urlader_Header *)(buffer->pData);
    data            = (unsigned char *)(buffer->pData + sizeof(urlader_Header));

    if ((eth->eth.type == wfix(ETH_TYPE)) || (eth->eth.type == ETH_TYPE_II)) {
        /*--- eth-Header umkopieren ---*/
        memcpy(eth->eth.destination, eth->eth.source, sizeof(eth_HwAddress));
        memcpy(eth->eth.source, sed_ethMacAddr, sizeof(eth_HwAddress));

        switch (data_head->cmd) {
            case CMD_DATA:
                DBG("[CMD_DATA]\n");
                /*--- crc32 checken ---*/
                DBG("datalen %d\n", sfix(data_head->len_stat.len));
                crc = crc32_check(data, data + sfix(data_head->len_stat.len));
                DBG("crc32 0x%x 0x%x index %d %d\n", crc, be_lfix(data_head->crc32), index, data_head->index);
                if ((crc == be_lfix(data_head->crc32)) && (index == data_head->index)) {
                    /*--- Daten herauskopieren ---*/
                    memcpy(pDatabuffer, data, sfix(data_head->len_stat.len));
                    pDatabuffer += sfix(data_head->len_stat.len);
                    index++;
                    DBG("len %d pDatabuffer 0x%x\n", sfix(data_head->len_stat.len), pDatabuffer);
                    data_head->len_stat.status = sfix(SUCCESS);   /*--- Fehlerstatus setzen ---*/
                } else {
                    DBG("<CHECK_SUM_ERROR>\n");
                    data_head->len_stat.status = sfix(CHECKSUM_ERROR);    /*--- Fehlerstatus setzen ---*/
                }
                break;
            case CMD_FLASH:
                DBG("[CMD_FLASH]\n");
                /*--- den 2. Urlader ausführen ---*/
                /*--- DATA_END zeigt auf die Defaultconfiguration ---*/
                /*--- pDatabuffer ist das Ende des Urladers, daraus kann die tatsächliche Länge berechnet werden ---*/
                FlushDCache();
                if (Exec(&START_FLASH_FKT, &DATA_END, pDatabuffer)) {
                    data_head->len_stat.status = sfix(FLASH_ERROR);   /*--- Fehlerstatus setzen ---*/
                    DBG("<FLASH_ERROR>\n");
                    return sfix(data_head->len_stat.status);  
                }
                /*--- nach dem erfolgreichen Flashen rebooten ---*/
                return REBOOT;
            default:
                DBG("[CMD_DEFAULT] 0x%x\n", data_head->cmd);
                data_head->len_stat.status = sfix(CMD_ERROR);     /*--- Fehlerstatus setzen ---*/
        }
    } else
        return IGNORE;
    return sfix(data_head->len_stat.status);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led(void);
void set_led1(void);

extern unsigned int RAM_START;
int main(void) {

    int error;
    Item *pbuffer = &buffer;

    init_power();
    init_crc32();

    Cpmac_Init();

    set_led();
    DBG("urlader_test\n");

    pDatabuffer = Databuffer;

    while (1) {
#if defined(ARM1176)
        if (!cpmac_action(&pbuffer, CONTROL_RX)) {   /*--- einen Buffer empfangen ---*/
#else
        if (!cpmac_action(pbuffer, CONTROL_RX)) {   /*--- einen Buffer empfangen ---*/
#endif
            DBG(".");
            set_led1();
            error = parse_buffer(pbuffer);
            if (error == IGNORE)
                continue;
            pbuffer->Buffer.Dword = 64; /*--- nicht die Daten mitschicken ---*/
#if defined(ARM1176)
            cpmac_action(&pbuffer, CONTROL_TX);              /*--- den Buffer zur Bestätigung senden ---*/
#else
            cpmac_action(pbuffer, CONTROL_TX);              /*--- den Buffer zur Bestätigung senden ---*/
#endif
            if (error) {
                delay(500000);
                if (error == REBOOT)
                    reboot();
                pDatabuffer = Databuffer;
                index = 0;
            }
        }
    }
    return 0;
}
