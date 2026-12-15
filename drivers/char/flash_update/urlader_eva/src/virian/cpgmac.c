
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

#ifndef NDEBUG
/*--- #define DEBUG_CPMAC ---*/
#define DBG_MDIO(args...)       DebugPrintf(args)
#define DBG_CPMAC(args...)      DebugPrintf(args)
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#endif

#define NUM_DESC            32
#define MAX_PACKET_SIZE     1536

#define EXTPHY_NUMBER          0
#define PHY11G_STATUS       0x01
#define PHY11G_MIISTAT      0x18

typedef struct {
    volatile uint32_t    DataPtr;

    volatile uint32_t    is_empty       :  1;
    volatile uint32_t    res1           : 10;
    volatile uint32_t    ftpp_override  :  5;
    volatile uint32_t    res2           :  4;
    volatile uint32_t    DataLen        : 12;

    volatile uint32_t    next_desc      ;
} ag7240_desc_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;
extern eth_HwAddress sed_ethMacAddr;

static ag7240_desc_t  *prx_des_ring;
static ag7240_desc_t  *ptx_des_ring;
static int tx_num, free_tx_num, rx_num;

static Item *tx_Items[NUM_DESC];

static ag7240_desc_t *tx_fifo[NUM_DESC];
static ag7240_desc_t *rx_fifo[NUM_DESC];

static ag7240_desc_t __attribute__ ((aligned(32))) rx_des_ring[NUM_DESC];
static ag7240_desc_t __attribute__ ((aligned(32))) tx_des_ring[NUM_DESC];
/*--- der Einfachheit - eigene Datenbuffer ---*/
unsigned char __attribute__ ((aligned(32))) ar7240RxData[NUM_DESC][MAX_PACKET_SIZE];
unsigned char __attribute__ ((aligned(32))) ar7240TxData[NUM_DESC][MAX_PACKET_SIZE];

uint32_t    ar7242_Mac;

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
unsigned int shell_mdio_write(int argc, char *argv[]) {
    unsigned int phy, addr, value;
    if(argc != 4) {
        DBG_MDIO("mdio-write phy addr value\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);
    myatox( argv[3], &value);

    ag7240_miiphy_write(phy, addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_read(int argc, char *argv[]) {
    unsigned int phy, addr, value;
    if(argc != 3) {
        DBG_MDIO("mdio-read phy addr\n");
        return 0;
    }
    myatox( argv[1], &phy);
    myatox( argv[2], &addr);

    value = ag7240_miiphy_read(phy, addr);
    DebugPrintf("mdio(0x%x, 0x%x): 0x%x\n", phy, addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_hw_start(uint32_t mac) {

    u32 mgmt_cfg_val;

    if(mac == AR7242_MAC1_BASE) {
        ag7240_reg_wr(mac, AG7240_MAC_CFG1, (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN));
        ag7240_reg_rmw_set(mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_1000));
    } else {
        ag7240_reg_wr(mac, AG7240_MAC_CFG1, (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN));
        ag7240_reg_rmw_set(mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK));
        ar7240_reg_rmw_set(AG7240_ETH_CFG, AG7240_ETH_CFG_RGMII_GE0);
    }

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

    DBG_CPMAC(": cfg1 %#x cfg2 %#x\n", ag7240_reg_rd(mac, AG7240_MAC_CFG1), ag7240_reg_rd(mac, AG7240_MAC_CFG2));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy_register (void) {

#if defined(ATH_USE_INTERNAL_PHY)
    int i = 0x1000;

    athrs26_reg_write(0, athrs26_reg_read(0x0)|0x80000000);

    while(i--) {
    	/*--- delay(100000); ---*/
    	if(!(athrs26_reg_read(0x0)&0x80000000))
    		break;
        DebugPrintf("[%s] Reset\n", __FUNCTION__);
    }

    /*--- athrs26_reg_write(CPU_PORT_REGISTER,(1 << 8)); ---*/

    athrs26_reg_write(PORT_STATUS_REGISTER1, 0x200);  /* LAN - 2 */
    athrs26_reg_write(PORT_CONTROL_REGISTER1, 0x4004);
    athrs26_reg_write(PORT_CONTROL_REGISTER0, 0x4004);

    athrs26_reg_write(S26_ARL_TBL_CTRL_REG,(athrs26_reg_read(S26_ARL_TBL_CTRL_REG) | 0x100000));
#else
    /*--- speziell PHY11G von Lantiq ---*/
    ag7240_miiphy_write(EXTPHY_NUMBER, 0x1d, 0x100);      /*--- TPGDATA = 0x100 ---*/
    ag7240_miiphy_write(EXTPHY_NUMBER, 0x9,  0x700);      /*--- GCTRL.MSPT = 0x1 ---*/
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    return 2048 + get_random();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_test_count(int argc, char *argv[]) {

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int linkstatus = 1;
void cpmac_link_timer(void) {

    unsigned short status;
    /*--- int mode; ---*/

    status = ag7240_miiphy_read(EXTPHY_NUMBER, PHY11G_MIISTAT); /*--- read Media-Independet-Status Register ---*/
    /*--- DebugPrintf("[%s] port %d status 0x%x\n", __FUNCTION__, port, status & 3); ---*/
    if (linkstatus != status) {
        ag7240_reg_rmw_clear(ar7242_Mac, AG7240_MAC_CFG2, AG7240_MAC_CFG2_IF_1000|AG7240_MAC_CFG2_IF_10_100);
        switch (status & 0x3) {
            case 0:                 /*--- 10MBit ---*/
                ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100));
                ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_10M);
                ag7240_set_mac_speed(ar7242_Mac, 0);
                /*--- mode = 10; ---*/
                break;
            case 1:                 /*--- 100MBit ---*/
                ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100));
                ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_100M);
                ag7240_set_mac_speed(ar7242_Mac, 1);
                /*--- mode = 100; ---*/
                break;
            case 2:                 /*--- 1000MBit ---*/
                ag7240_reg_rmw_set(ar7242_Mac, AG7240_MAC_CFG2, (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_1000));
                ar7240_reg_wr(AR7242_ETH_XMII_CONFIG, AR7242_XMII_GIGE);
                /*--- mode = 1000; ---*/
                break;
        }
        /*--- DebugPrintf("{%s} set new mode %dMBit\n", __FUNCTION__, mode); ---*/
        linkstatus = status;
    }
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_setup_fifos(void) {

    int i;

	for(i=0;i < NUM_DESC; i++) {
        tx_fifo[i] = &ptx_des_ring[i];
        rx_fifo[i] = &prx_des_ring[i];
    }

	for(i=0;i < NUM_DESC; i++) {
        rx_fifo[i]->next_desc = (i == NUM_DESC - 1) ?  PHYS(rx_fifo[0]) : PHYS(rx_fifo[i + 1]);
        ((ag7240_desc_t *)rx_fifo[i])->DataPtr = PHYS(ar7240RxData[i]);
        ag7240_rx_give_to_dma(rx_fifo[i]);

        tx_fifo[i]->next_desc = (i == NUM_DESC - 1) ?  PHYS(tx_fifo[0]) : PHYS(tx_fifo[i + 1]);
        ((ag7240_desc_t *)tx_fifo[i])->DataPtr = PHYS(ar7240TxData[i]);
        ag7240_tx_own(tx_fifo[i]);
    }
    
}

/*------------------------------------------------------------------------------------------*\
 * AR7242_MAC0_BASE  1000mBit externer PHY (max)
 * AR7242_MAC1_BASE  100mBit  interner PHY (max)
\*------------------------------------------------------------------------------------------*/
unsigned int Cpmac_Init (void) {

    struct reset_register  *const Timer = (struct reset_register *)&(*(volatile unsigned int *)(AR7242_RESET_BASE));
    struct hw_gpio         *const GPIO  = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));
    unsigned int i = 0x4000;

    /*--- reset Hardware ---*/
    Timer->RESET |=  (GE0_MAC_RESET_MASK_BIT|GE1_MAC_RESET_MASK_BIT|MDIO_GE0_RESET_MASK_BIT|MDIO_GE1_RESET_MASK_BIT|ETH_MACPHY_RESET_MASK_BIT|(1<<12));
    delay(100*1000);
    Timer->RESET &= ~(GE0_MAC_RESET_MASK_BIT|GE1_MAC_RESET_MASK_BIT|MDIO_GE0_RESET_MASK_BIT|MDIO_GE1_RESET_MASK_BIT|ETH_MACPHY_RESET_MASK_BIT|(1<<12));
    delay(100*1000);

    FlushDCache();

    prx_des_ring = (ag7240_desc_t *)UNCACHED(rx_des_ring);
    ptx_des_ring = (ag7240_desc_t *)UNCACHED(tx_des_ring);

    ar7242_Mac = AR7242_MAC0_BASE;
    ag7240_hw_start(ar7242_Mac);

    ag7240_setup_fifos();

    /*--- set mac-address ---*/
    ag7240_reg_wr(ar7242_Mac, AG7240_GE_MAC_ADDR2, (sed_ethMacAddr[4] << 8) | (sed_ethMacAddr[5]));
    ag7240_reg_wr(ar7242_Mac, AG7240_GE_MAC_ADDR1, (sed_ethMacAddr[0] << 24) | (sed_ethMacAddr[1] << 16) | (sed_ethMacAddr[2] << 8) | (sed_ethMacAddr[3] << 0));

    ag7240_set_mac_if(ar7242_Mac, 0);
    ag7240_set_mac_speed(ar7242_Mac, 1);
    ag7240_reg_rmw_clear(ar7242_Mac, AG7240_MAC_FIFO_CFG_5, (1 << 19));

    /*--- enable rx ---*/
    ag7240_reg_wr(ar7242_Mac, AG7240_DMA_RX_DESC, PHYS(rx_fifo[0]));
    ag7240_reg_wr(ar7242_Mac, AG7240_DMA_RX_CTRL, AG7240_RXE);	/* rx start */

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);

    GPIO->SET =   (1<<11);       /*--- unreset external PHY ---*//*--- set GPIO11 high ---*/
    while ((ag7240_miiphy_read(EXTPHY_NUMBER, 0) == 0xffff) && i--); /*--- warten bis der PHY aus dem Reset kommt ---*/

    if (!i) {
        DebugPrintf("<ERROR: no PHY found>\n");
    }

    init_phy_register();

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void receive(void) {

    unsigned int len, count = 0;
    ag7240_desc_t *dma_descr;
    Item          *buffer;
    uint32_t        mac = ar7242_Mac;
    /*--- int found = 0; ---*/

    while (count++ < NUM_DESC) {
        if (ag7240_reg_rd(mac, AG7240_DMA_RX_STATUS) & 1) {

            dma_descr = (ag7240_desc_t *)UNCACHED(rx_fifo[rx_num]);
            if (!ag7240_rx_owned_by_dma(dma_descr)) {

                /*--- found++; ---*/
                ag7240_reg_wr(mac, AG7240_DMA_RX_STATUS, 1);
                DBG_CPMAC("get Descriptor %d\n", rx_num);
                len = dma_descr->DataLen;
                if (len) {
#if 0
                    DebugPrintf("Descriptor len %d\n", len);
                    {
                        int i;
                        unsigned char *p = (unsigned char *)dma_descr->DataPtr;
                        for (i=0;i<64;i++) {
                            DebugPrintf("0x%x ", *p++);
                        }
                        DebugPrintf("\n");
                    }
#endif
                    buffer = Dequeue_Buffer(&free_Queue);   /*--- wir bekommen immer eine Buffer aus der free_Queue ---*/
                    memcpy(buffer->Data, (unsigned char *)dma_descr->DataPtr, len);
                    buffer->Buffer.Dword = len;
                    Enqueue_Buffer(&ip_Queue, buffer);
                }

                /*--- den Descriptor neu aufsetzen ---*/
                ag7240_rx_give_to_dma(dma_descr);
            }

            /*--- if (!found) ---*/
                /*--- DebugPrintf("[%s] try next\n", __FUNCTION__); ---*/

            rx_num++;
            if (rx_num == NUM_DESC)
                rx_num = 0;

        } else {
            break;
        }
    }

    if (!(ag7240_reg_rd(mac, AG7240_DMA_RX_CTRL))) {
        /*--- DebugPrintf("[%s] set RX_DMA\n", __FUNCTION__); ---*/
        /*--- ag7240_reg_wr(mac, AG7240_DMA_RX_DESC, PHYS(dma_descr)); ---*/
        ag7240_reg_wr(mac, AG7240_DMA_RX_CTRL, 1);
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int send(Item *buffer) {

    uint32_t mac = ar7242_Mac;
    int length = buffer->Buffer.Dword;
	ag7240_desc_t * tx_desc= tx_fifo[free_tx_num];

	if (length <= 0) {
		DBG_CPMAC("switch_send error: bad packet size: %d\n", length);
        return -1;
	}

    if (tx_Items[free_tx_num]== 0) {
        DBG_CPMAC("[%s] send descr %d %d Bytes\n", __FUNCTION__, free_tx_num, buffer->Buffer.Dword);
        tx_Items[free_tx_num] = buffer;

        if(length < 60) {
            memset((unsigned char *)UNCACHED(tx_desc->DataPtr), 0, 60);
            tx_desc->DataLen = 60;
        } else {
            tx_desc->DataLen = length;
        }

        tx_desc->res1 = 0;
        memcpy((unsigned char *)UNCACHED(tx_desc->DataPtr), buffer->Data, buffer->Buffer.Dword);

        ag7240_tx_give_to_dma(tx_desc);
        DBG_CPMAC("[%s] 0x%x\n", __FUNCTION__,PHYS(tx_desc)); 
        ag7240_reg_wr(mac, AG7240_DMA_TX_DESC, PHYS(tx_desc));
        ag7240_reg_wr(mac, AG7240_DMA_TX_CTRL, AG7240_TXE);

        free_tx_num++;
        if(free_tx_num == NUM_DESC) 
            free_tx_num = 0;

        return 1;

    } else {
        DebugPrintf("Error: tx_Item not free %d\n", free_tx_num);
    }

	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int clear_tx_Queue(void) {

    ag7240_desc_t *dma_descr;
    Item *buffer;

    while (1) {
        if (tx_Items[tx_num]) {
            DBG_CPMAC("[%s] tx_num %d\n", __FUNCTION__, tx_num);

            dma_descr = (ag7240_desc_t *)UNCACHED(tx_fifo[tx_num]);
            if (!ag7240_tx_owned_by_dma(dma_descr)) {
                DBG_CPMAC("[%s] free descr %d\n", __FUNCTION__, tx_num);
                buffer = tx_Items[tx_num];
                tx_Items[tx_num] = 0;
                Enqueue_Buffer(buffer->dest_Queue, buffer);
                tx_num++;
                if (tx_num == NUM_DESC)
                    tx_num = 0;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_Poll(void) {

    Item   *buffer;

    receive();

    if (clear_tx_Queue()) {
        if (eth_Tx_Queue.size) {
            buffer = Dequeue_Buffer(&eth_Tx_Queue);
            if (buffer) {
                send(buffer);
            }
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Cpmac_Exit(void) {

    struct hw_gpio         *const GPIO  = (struct hw_gpio *)&(*(volatile unsigned int *)(AR7242_GPIO_BASE));

    ag7240_reg_wr(AR7242_MAC0_BASE, AG7240_DMA_RX_CTRL, 0);
    while (ag7240_reg_rd(AR7242_MAC0_BASE, AG7240_DMA_RX_CTRL));

    ag7240_reg_wr(AR7242_MAC1_BASE, AG7240_DMA_RX_CTRL, 0);
    while (ag7240_reg_rd(AR7242_MAC1_BASE, AG7240_DMA_RX_CTRL));

    /*--- reset external PHY ---*/
    GPIO->CLEAR = (1<<11);       /*--- set GPIO11 high ---*/

    /*--- noch einmal alles resetten ---*/
}


