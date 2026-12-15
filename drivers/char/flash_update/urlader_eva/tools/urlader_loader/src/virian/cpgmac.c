
#include "_stdio.h"
#include "urlader_config.h"
#include "queue.h"
#include "timer.h"
#include "memory.h"
#include "support.h"
#include "main.h"
#include "virian.h"

#include "hw.h"
#include "hw_reset.h"
#include "hw_gpio.h"
#include "ag7240.h"
#include "ath_phy.h"
#include "ar7240_s26_phy.h"
#include "ip.h"

#include "urlader_loader.h"
#include "xmac.h"
#include "errors.h"

#ifndef NDEBUG
/*--- #define DEBUG_CPMAC ---*/
#define DBG_MDIO(args...)       DebugPrintf(args)
#define DBG_CPMAC(args...)      DebugPrintf(args)
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#endif

#define NUM_DESC            8
#define MAX_PACKET_SIZE     1536

#define EXTPHY_NUMBER          0
#define PHY11G_MIISTAT      0x18

typedef struct {
    volatile uint32_t    DataPtr;

    volatile uint32_t    is_empty       :  1;
    volatile uint32_t    res1           : 10;
    volatile uint32_t    ftpp_override  :  5;
    volatile uint32_t    res2           :  4;
    volatile uint32_t    DataLen        : 12;

    volatile uint32_t    next_desc;
} ag7240_desc_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
ag7240_desc_t __attribute__ ((aligned(32))) rx_des_ring[NUM_DESC];
ag7240_desc_t __attribute__ ((aligned(32))) tx_des_ring[1];

ag7240_desc_t  *prx_des_ring;
ag7240_desc_t  *ptx_des_ring;
static int rx_num;

ag7240_desc_t *tx_fifo[1];
ag7240_desc_t *rx_fifo[NUM_DESC];

/*--- der Einfachheit - eigene Datenbuffer ---*/
unsigned char __attribute__ ((aligned(32))) ar7240RxData[NUM_DESC][MAX_PACKET_SIZE];
unsigned char __attribute__ ((aligned(32))) ar7240TxData[1][MAX_PACKET_SIZE];

uint32_t    ar7242_Mac;

eth_HwAddress sed_ethMacAddr = {0x00,0x04,0x0E,0xFF,0xFF,0x01};
extern unsigned int DATA_END;
struct _urlader_config_ *urlader_config = (struct _urlader_config_ *)&DATA_END;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
uint16_t ag7240_miiphy_read(uint32_t phy_addr, uint8_t reg) {

    uint32_t      mac = ar7242_Mac;
    uint16_t      addr  = (phy_addr << AG7240_ADDR_SHIFT) | reg, val;
    volatile int  rddata;
    uint16_t      ii = 0x1000;

    ag7240_reg_wr(mac, AG7240_MII_MGMT_CMD, 0x0);
    ag7240_reg_wr(mac, AG7240_MII_MGMT_ADDRESS, addr);
    ag7240_reg_wr(mac, AG7240_MII_MGMT_CMD, AG7240_MGMT_CMD_READ);

    do {
        delay(5);
        rddata = ag7240_reg_rd(mac, AG7240_MII_MGMT_IND) & 0x1;
    } while (rddata && --ii);

    val = ag7240_reg_rd(mac, AG7240_MII_MGMT_STATUS);
    ag7240_reg_wr(mac, AG7240_MII_MGMT_CMD, 0x0);

    return val;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ag7240_miiphy_write(uint32_t phy_addr, uint8_t reg, uint16_t data) {

    uint32_t      mac = ar7242_Mac;
    uint16_t      addr  = (phy_addr << AG7240_ADDR_SHIFT) | reg;
    volatile int  rddata;
    uint16_t      ii = 0x1000;

    ag7240_reg_wr(mac, AG7240_MII_MGMT_ADDRESS, addr);
    ag7240_reg_wr(mac, AG7240_MII_MGMT_CTRL, data);

    do {
        rddata = ag7240_reg_rd(mac, AG7240_MII_MGMT_IND) & 0x1;
    } while (rddata && --ii);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_hw_start(uint32_t mac) {

    u32 mgmt_cfg_val;

    ar7240_reg_rmw_set(AG7240_ETH_CFG, AG7240_ETH_CFG_RGMII_GE0);

    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_1, 0xfff0000);
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_2, 0x1fff);

    mgmt_cfg_val = 0x4; 
    ag7240_reg_wr(mac, AG7240_MAC_MII_MGMT_CFG, mgmt_cfg_val | (1 << 31));
    ag7240_reg_wr(mac, AG7240_MAC_MII_MGMT_CFG, mgmt_cfg_val);
    DBG_CPMAC("Virian MDC CFG Value ==> %x\n",mgmt_cfg_val);

    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_0, 0x1f00);
    ag7240_reg_rmw_set(mac, AG7240_MAC_FIFO_CFG_4, 0x3ffff);
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_1, 0x10ffff);
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_2, 0xAAA0555);

    /*--- Setting Drop CRC Errors, Pause Frames,Length Error frames and Multi/Broad cast frames. ---*/ 
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_5, 0x7eccf);
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_5, 0x3FFFF);
    ag7240_reg_wr(mac, AG7240_MAC_FIFO_CFG_3, 0x1f00140);

    ag7240_reg_wr(mac, AG7240_MAC_CFG1, (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN));
    DBG_CPMAC(": cfg1 %#x cfg2 %#x\n", ag7240_reg_rd(mac, AG7240_MAC_CFG1), ag7240_reg_rd(mac, AG7240_MAC_CFG2));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy_register (void) {

    /*--- speziell PHY11G von Lantiq ---*/
    ag7240_miiphy_write(EXTPHY_NUMBER, 0x1d, 0x100);      /*--- TPGDATA = 0x100 ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_link_timer(void) {

    unsigned short status; 

    while (!(ag7240_miiphy_read(EXTPHY_NUMBER, 1) & (1<<5)));   /*--- warten bis Autonegotiation fertig ---*/

    status = ag7240_miiphy_read(EXTPHY_NUMBER, PHY11G_MIISTAT); /*--- read Media-Independet-Status Register ---*/
    /*--- DebugPrintf("[%s] port %d status 0x%x\n", __FUNCTION__, port, status & 3); ---*/
    ag7240_reg_rmw_clear(ar7242_Mac, AG7240_MAC_CFG2, AG7240_MAC_CFG2_IF_1000|AG7240_MAC_CFG2_IF_10_100);
    switch (status & 0x3) {
        case 0:                 /*--- 10MBit ---*/
            ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100));
            ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_10M);
            ag7240_set_mac_speed(ar7242_Mac, 0);
            break;
        case 1:                 /*--- 100MBit ---*/
            ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100));
            ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_100M);
            ag7240_set_mac_speed(ar7242_Mac, 1);
            break;
        case 2:                 /*--- 1000MBit ---*/
            ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_1000));
            ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_GIGE);
            break;
    }
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_setup_fifos(void) {

    int i;

	for(i=0;i < NUM_DESC; i++) {
        rx_fifo[i] = &prx_des_ring[i];
    }
    tx_fifo[0] = &ptx_des_ring[0];

	for(i=0;i < NUM_DESC; i++) {
        rx_fifo[i]->next_desc = (i == NUM_DESC - 1) ?  PHYS(rx_fifo[0]) : PHYS(rx_fifo[i + 1]);
        ((ag7240_desc_t *)rx_fifo[i])->DataPtr = PHYS(ar7240RxData[i]);
        ag7240_rx_give_to_dma(rx_fifo[i]);
    }

    tx_fifo[0]->next_desc = PHYS(tx_fifo[0]);
    ((ag7240_desc_t *)tx_fifo[0])->DataPtr = PHYS(ar7240TxData[0]);
    ag7240_tx_own(tx_fifo[0]);
}

/*------------------------------------------------------------------------------------------*\
 * AR7242_MAC0_BASE  1000mBit externer PHY (max)
 * AR7242_MAC1_BASE  100mBit  interner PHY (max)
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    struct reset_register  *const Timer = (struct reset_register *)&(*(volatile unsigned int *)(AR7242_RESET_BASE));
    struct hw_gpio         *const GPIO  = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));

    /*--- reset Hardware ---*/
    Timer->RESET |=  (GE0_MAC_RESET_MASK_BIT|GE1_MAC_RESET_MASK_BIT|MDIO_GE0_RESET_MASK_BIT|MDIO_GE1_RESET_MASK_BIT|ETH_MACPHY_RESET_MASK_BIT|(1<<12));
    delay(1000);
    Timer->RESET &= ~(GE0_MAC_RESET_MASK_BIT|GE1_MAC_RESET_MASK_BIT|MDIO_GE0_RESET_MASK_BIT|MDIO_GE1_RESET_MASK_BIT|ETH_MACPHY_RESET_MASK_BIT|(1<<12));
    delay(1000);

    FlushDCache();

    prx_des_ring = (ag7240_desc_t *)UNCACHED(rx_des_ring);
    ptx_des_ring = (ag7240_desc_t *)UNCACHED(tx_des_ring);

    ar7242_Mac = AR7242_MAC0_BASE;
    ag7240_hw_start(ar7242_Mac);
    ag7240_setup_fifos();

    /*--- set mac-address ---*/
    ag7240_reg_wr(ar7242_Mac, AG7240_GE_MAC_ADDR2, (sed_ethMacAddr[4] << 8) | (sed_ethMacAddr[5]));
    ag7240_reg_wr(ar7242_Mac, AG7240_GE_MAC_ADDR1, (sed_ethMacAddr[0] << 24) | (sed_ethMacAddr[1] << 16) | (sed_ethMacAddr[2] << 8) | (sed_ethMacAddr[3] << 0));

    /*--- enable rx ---*/
    ag7240_reg_wr(ar7242_Mac, AG7240_DMA_RX_DESC, PHYS(rx_fifo[0]));
    ag7240_reg_wr(ar7242_Mac, AG7240_DMA_RX_CTRL, AG7240_RXE);	/* rx start */

    /*--- unreset external PHY ---*/
    GPIO->SET =   (1<<11);       /*--- set GPIO11 high ---*/

    while (ag7240_miiphy_read(EXTPHY_NUMBER, 0) == 0xffff);

    init_phy_register();
    cpmac_link_timer();

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int amazon_receive(Item *buffer) {

    unsigned int len = 0;
    ag7240_desc_t *dma_descr;
    uint32_t        mac = ar7242_Mac;

    while (ag7240_reg_rd(mac, AG7240_DMA_RX_STATUS) & 1) {

        dma_descr = (ag7240_desc_t *)UNCACHED(rx_fifo[rx_num]);
        if (!ag7240_rx_owned_by_dma(dma_descr)) {
            ag7240_reg_wr(mac, AG7240_DMA_RX_STATUS, 1);
            DBG_CPMAC("get Descriptor %d\n", rx_num);
            len = dma_descr->DataLen;
            if (len) {
                memcpy(buffer->Data, (unsigned char *)UNCACHED(dma_descr->DataPtr), len);
                buffer->Buffer.Dword = len;

                /*--- den Descriptor neu aufsetzen ---*/
                ag7240_rx_give_to_dma(dma_descr);

            } 
        } 
        rx_num++;
        if (rx_num == NUM_DESC)
            rx_num = 0;
    }

    if (!(ag7240_reg_rd(mac, AG7240_DMA_RX_CTRL))) {
        /*--- ag7240_reg_wr(mac, AG7240_DMA_RX_DESC, PHYS(dma_descr)); ---*/
        ag7240_reg_wr(mac, AG7240_DMA_RX_CTRL, 1);
    }
    return len;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void amazon_send(Item *buffer) {

    uint32_t mac = ar7242_Mac;
    int length = buffer->Buffer.Dword;
	ag7240_desc_t * tx_desc= tx_fifo[0];

	if (length <= 0) {
		DBG_CPMAC("switch_send error: bad packet size: %d\n", length);
        return;
	}

    tx_desc->DataLen = length;
    tx_desc->res1 = 0;
    memcpy((unsigned char *)UNCACHED(tx_desc->DataPtr), buffer->Data, buffer->Buffer.Dword);

    ag7240_tx_give_to_dma(tx_desc);

    DBG_CPMAC("[%s] 0x%x\n", __FUNCTION__,PHYS(tx_desc)); 
    ag7240_reg_wr(mac, AG7240_DMA_TX_DESC, PHYS(tx_desc));
    ag7240_reg_wr(mac, AG7240_DMA_TX_CTRL, AG7240_TXE);

    while (ag7240_tx_owned_by_dma(tx_desc));  /*--- warten bis Buffer gesendet wurde ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_action(Item *buffer, unsigned int control) {

    int i;
    unsigned char *src, *dest = sed_ethMacAddr;

    if (control == CONTROL_RX) {
        buffer->Buffer.Dword = 0;
        while (0 == buffer->Buffer.Dword) {
            buffer->Buffer.Dword = amazon_receive(buffer);
        }
        buffer->pData = buffer->Data;

        src = buffer->pData;
        for (i=0;i<sizeof(eth_HwAddress);i++) {
            if (*src++ != *dest++)
                return 1;
        }
        return SUCCESS;
    } else {
        amazon_send(buffer);
        return SUCCESS;
    }
}

