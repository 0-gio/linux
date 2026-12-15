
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
#include "ar9344_soc.h"
#include "ag7240.h"
#include "ath_phy.h"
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

typedef union {
    struct {
        volatile uint32_t    is_empty        :  1;
        volatile uint32_t    nat_status      :  1;
        volatile uint32_t    res1            :  2;
        volatile uint32_t    sw_status       :  2;
        volatile uint32_t    nat_unsupported :  1;
        volatile uint32_t    per_pkt_int_en  :  1;
        volatile uint32_t    fragment        :  1;
        volatile uint32_t    res2            :  9;
        volatile uint32_t    DataLen         : 14;
    } rx_flags;
    struct {
        volatile uint32_t    is_empty        :  1;
        volatile uint32_t    packet_nat_en   :  1;
        volatile uint32_t    packet_acl_en   :  1;
        volatile uint32_t    nat_status      :  1;
        volatile uint32_t    acl_status      :  1;
        volatile uint32_t    fragment        :  1;
        volatile uint32_t    nat_unsupported :  1;
        volatile uint32_t    per_pkt_int_en  :  1;
        volatile uint32_t    res1            : 10;
        volatile uint32_t    DataLen         : 14;
    } tx_flags;
    volatile uint32_t        Bits;
} packet_flags;

typedef struct {
    volatile uint32_t   DataPtr;
    packet_flags        Flags;
    volatile uint32_t   next_desc      ;
} ag9342_desc_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ag9342_desc_t __attribute__ ((aligned(32))) rx_des_ring[NUM_DESC];
static ag9342_desc_t __attribute__ ((aligned(32))) tx_des_ring[NUM_DESC];

static ag9342_desc_t  *prx_des_ring;
static ag9342_desc_t  *ptx_des_ring;
static int rx_num;

static ag9342_desc_t *tx_fifo[1];
static ag9342_desc_t *rx_fifo[NUM_DESC];

/*--- der Einfachheit - eigene Datenbuffer ---*/
unsigned char __attribute__ ((aligned(32))) ag9342RxData[NUM_DESC][MAX_PACKET_SIZE];
unsigned char __attribute__ ((aligned(32))) ag9342TxData[1][MAX_PACKET_SIZE];

#define GMAC_BASE   AR9344_GE0_BASE

eth_HwAddress sed_ethMacAddr = {0x00,0x04,0x0E,0xFF,0xFF,0x01};
extern unsigned int DATA_END;
struct _urlader_config_ *urlader_config = (struct _urlader_config_ *)&DATA_END;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_hw_start(uint32_t mac) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(mac));

    Gmac->mac_config1 = (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN);
    Gmac->mac_config2 |= (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100);

    Gmac->eth_config0 = 0x1f00;
    Gmac->mii_config  = (1 << 31) | 2;      /*--- reset mdio ---*/
    delay(100);
    Gmac->mii_config  = 2;

    Gmac->eth_config1  = 0x10ffff;
    Gmac->eth_config2  = 0xAAA0555;
    Gmac->eth_config3  = 0x1f00140;

    /*--- Setting Drop CRC Errors, Pause Frames,Length Error frames and Multi/Broad cast frames. ---*/ 
    Gmac->eth_config4 |= 0x3ffff;
    Gmac->eth_config5  = 0x3ffff;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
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
#endif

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
        ((ag9342_desc_t *)rx_fifo[i])->DataPtr = PHYS(ag9342RxData[i]);
        ag934x_rx_give_to_dma(rx_fifo[i]);
    }

    tx_fifo[0]->next_desc = PHYS(tx_fifo[0]);
    ((ag9342_desc_t *)tx_fifo[0])->DataPtr = PHYS(ag9342TxData[0]);
    ag934x_tx_own(tx_fifo[0]);
}

/*------------------------------------------------------------------------------------------*\
 * AR7242_MAC0_BASE  1000mBit externer PHY (max)
 * AR7242_MAC1_BASE  100mBit  interner PHY (max)
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    struct reset_register  *const Timer = (struct reset_register *)&(*(volatile unsigned int *)(AR9344_RESET_BASE));
    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));

    /*--- reset Hardware ---*/
    Timer->RESET |=  (  RESET_GE0_MAC_RESET_MASK_BIT | 
                        RESET_GE1_MAC_RESET_MASK_BIT |
                        RESET_ETH_SWITCH_RESET_MASK_BIT |
                        RESET_ETH_SWITCH_ARESET_MASK_BIT |
                        RESET_GE0_MDIO_RESET_MASK_BIT |
                        RESET_GE1_MDIO_RESET_MASK_BIT
                     );
    delay(100*1000);
    Timer->RESET &= ~(  RESET_GE0_MAC_RESET_MASK_BIT | 
                        RESET_GE1_MAC_RESET_MASK_BIT |
                        RESET_ETH_SWITCH_RESET_MASK_BIT |
                        RESET_ETH_SWITCH_ARESET_MASK_BIT |
                        RESET_GE0_MDIO_RESET_MASK_BIT |
                        RESET_GE1_MDIO_RESET_MASK_BIT
                     );
    delay(100*1000);

    FlushDCache();

    prx_des_ring = (ag9342_desc_t *)UNCACHED(rx_des_ring);
    ptx_des_ring = (ag9342_desc_t *)UNCACHED(tx_des_ring);

    ag7240_hw_start(GMAC_BASE);

    ag7240_setup_fifos();

    /*--- set mac-address ---*/
    Gmac->sta_address1 = (sed_ethMacAddr[0] << 24) | (sed_ethMacAddr[1] << 16) | (sed_ethMacAddr[2] << 8) | (sed_ethMacAddr[3] << 0);
    Gmac->sta_address2 = (sed_ethMacAddr[4] <<  8) | (sed_ethMacAddr[5]);

    ag7240_set_mac_if(GMAC_BASE, 0);
    ag7240_set_mac_speed(GMAC_BASE, 1);
    Gmac->eth_config5 |= (1 << 19);

    /*--- enable Register-Access, swap PHY4 & PHY0 ---*/
    ar7240_reg_wr(AG7240_ETH_CFG, AG9344_ETH_CFG_SW_APB_ACCESS | (1<<12) | AG7240_ETH_CFG_MII_GE0_MASTER | (1<<7));            
    ar7240_reg_wr(AR9344_ETHSW_BASE + OPERATIONAL_MODE_REG0, (1<<10));      /* connect MAC0 to PHY */
    ar7240_reg_wr(AR9344_ETHSW_BASE + OPERATIONAL_MODE_REG1, (1<<28));      /* connect PHY4 to CPU */

    /*--- enable rx ---*/
    Gmac->dma_rx_desc = PHYS(rx_fifo[0]);
    Gmac->dma_rx_ctrl = AG7240_RXE;

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int eth_receive(Item *buffer) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));
    unsigned int len = 0;
    ag9342_desc_t *dma_descr;

    while (Gmac->dma_rx_status & 1) {

        dma_descr = (ag9342_desc_t *)UNCACHED(rx_fifo[rx_num]);
        if (!ag934x_rx_owned_by_dma(dma_descr)) {
            Gmac->dma_rx_status = 1;
            DBG_CPMAC("get Descriptor %d\n", rx_num);
            len = dma_descr->Flags.rx_flags.DataLen;
            if (len) {
                memcpy(buffer->Data, (unsigned char *)UNCACHED(dma_descr->DataPtr), len);
                buffer->Buffer.Dword = len;

            } 
            /*--- den Descriptor neu aufsetzen ---*/
            ag934x_rx_give_to_dma(dma_descr);
        } 
        rx_num++;
        if (rx_num == NUM_DESC)
            rx_num = 0;

        if (!Gmac->dma_rx_ctrl) {
            Gmac->dma_rx_desc = PHYS(dma_descr);
            Gmac->dma_rx_ctrl = 1;
        }
    }

    return len;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void eth_send(Item *buffer) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));
    int length = buffer->Buffer.Dword;
	ag9342_desc_t * tx_desc= tx_fifo[0];

	if (length <= 0) {
		DBG_CPMAC("switch_send error: bad packet size: %d\n", length);
        return;
	}

    tx_desc->Flags.tx_flags.DataLen = length;
    tx_desc->Flags.tx_flags.res1 = 0;
    memcpy((unsigned char *)UNCACHED(tx_desc->DataPtr), buffer->Data, buffer->Buffer.Dword);

    ag934x_tx_give_to_dma(tx_desc);

    DBG_CPMAC("[%s] 0x%x\n", __FUNCTION__,PHYS(tx_desc)); 
    Gmac->dma_tx_desc_q0 = PHYS(tx_desc);
    Gmac->dma_tx_ctrl_q0 = AG7240_TXE;

    while (ag934x_tx_owned_by_dma(tx_desc));  /*--- warten bis Buffer gesendet wurde ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_action(Item *buffer, unsigned int control) {

    int i;
    unsigned char *src, *dest = sed_ethMacAddr;

    if (control == CONTROL_RX) {
        buffer->Buffer.Dword = 0;
        while (0 == buffer->Buffer.Dword) {
            buffer->Buffer.Dword = eth_receive(buffer);
        }
        buffer->pData = buffer->Data;

        src = buffer->pData;
        for (i=0;i<sizeof(eth_HwAddress);i++) {
            if (*src++ != *dest++)
                return 1;
        }
        return SUCCESS;
    } else {
        eth_send(buffer);
        return SUCCESS;
    }
}

