
#include "_stdio.h"
#include "urlader_config.h"
#include "queue.h"
#include "timer.h"
#include "memory.h"
#include "support.h"
#include "main.h"
#include "wasp.h"

#include "hw.h"
#include "ar9344_soc.h"
#include "hw_reset.h"
#include "hw_gpio.h"
#include "ag7240.h"
#include "ath_phy.h"
#include "ip.h"

#ifndef NDEBUG
/*--- #define DEBUG_CPMAC ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#else
#define DBG_CPMAC(args...)      /*--- DebugPrintf(args) ---*/
#define DBG_MDIO(args...)       /*--- DebugPrintf(args) ---*/
#endif

#define NUM_DESC            8
#define MAX_PACKET_SIZE     1536

#define EXTPHY_NUMBER          0
#define PHY_STATUS          0x01
#define PHY_MIISTAT         0x11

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
extern Queue    free_Queue;
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;
extern eth_HwAddress sed_ethMacAddr;

static ag9342_desc_t __attribute__ ((aligned(32))) rx_des_ring[NUM_DESC];
static ag9342_desc_t __attribute__ ((aligned(32))) tx_des_ring[NUM_DESC];

static ag9342_desc_t  *prx_des_ring;
static ag9342_desc_t  *ptx_des_ring;
static int tx_num, free_tx_num, rx_num;

static Item *tx_Items[NUM_DESC];

static ag9342_desc_t *tx_fifo[NUM_DESC];
static ag9342_desc_t *rx_fifo[NUM_DESC];

/*--- der Einfachheit - eigene Datenbuffer ---*/
unsigned char __attribute__ ((aligned(32))) ag9342RxData[NUM_DESC][MAX_PACKET_SIZE];
unsigned char __attribute__ ((aligned(32))) ag9342TxData[NUM_DESC][MAX_PACKET_SIZE];

#define GMAC_BASE   AR9344_GE0_BASE

#if defined(ATH_USE_32BIT_MDIO)
/*------------------------------------------------------------------------------------------*\
 * 16bit Data
\*------------------------------------------------------------------------------------------*/
uint16_t ag7240_miiphy_read(uint32_t phy_addr, uint8_t reg) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(AR9344_GE1_BASE));
    uint16_t      addr  = (phy_addr << AG7240_ADDR_SHIFT) | reg, val;
    volatile int  rddata;
    uint16_t      ii = 0x1000;

    Gmac->mii_cmd = 0;
    Gmac->mii_addr = addr;
    Gmac->mii_cmd = AG7240_MGMT_CMD_READ;

    delay(10);
    do {
        rddata = Gmac->mii_ind & 0x1;
    } while (rddata && --ii);

    if (!ii)
        DebugPrintf("[%s] ERROR: read failed\n", __FUNCTION__);

    val = Gmac->mii_status;
    Gmac->mii_cmd = 0;

    return val;
}

/*------------------------------------------------------------------------------------------*\
 * 16bit Data
\*------------------------------------------------------------------------------------------*/
void ag7240_miiphy_write(uint32_t phy_addr, uint8_t reg, uint16_t data) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(AR9344_GE1_BASE));
    uint16_t      addr  = (phy_addr << AG7240_ADDR_SHIFT) | reg;
    volatile int  rddata;
    uint16_t      ii = 0x1000;

    Gmac->mii_addr = addr;
    Gmac->mii_ctrl = data;

    delay(10);
    do {
        rddata = Gmac->mii_ind & 0x1;
    } while (rddata && --ii);

    if (!ii)
        DebugPrintf("[%s] ERROR: read failed\n", __FUNCTION__);

}

/*------------------------------------------------------------------------------------------*\
 * 32bit Data
\*------------------------------------------------------------------------------------------*/
uint32_t ath_mii32_read(unsigned int s26_addr) {

    unsigned int addr_temp;
    unsigned int s26_rd_csr_low, s26_rd_csr_high, s26_rd_csr;
    unsigned int data;
    unsigned int phy_address, reg_address;

    addr_temp = s26_addr >> 2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    ag7240_miiphy_write(phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = ((addr_temp << 1) & 0x1e);
    s26_rd_csr_low = (uint32_t) ag7240_miiphy_read(phy_address, reg_address);

    reg_address = reg_address | 0x1;
    s26_rd_csr_high = (uint32_t) ag7240_miiphy_read(phy_address, reg_address);
    s26_rd_csr = (s26_rd_csr_high << 16) | s26_rd_csr_low ;

    return(s26_rd_csr);
}

/*------------------------------------------------------------------------------------------*\
 * 32bit Data
\*------------------------------------------------------------------------------------------*/
void ath_mii32_write(unsigned int s26_addr, unsigned int s26_write_data) {

    unsigned int addr_temp;
    unsigned int data;
    unsigned int phy_address, reg_address;


    addr_temp = s26_addr >> 2;
    data = addr_temp >> 7;

    phy_address = 0x1f;
    reg_address = 0x10;

    ag7240_miiphy_write(phy_address, reg_address, data);

    phy_address = (0x17 & ((addr_temp >> 4) | 0x10));
    reg_address = (((addr_temp << 1) & 0x1e) | 0x1);
    data = (s26_write_data >> 16)  & 0xffff;
    ag7240_miiphy_write(phy_address, reg_address, data);

    reg_address = ((addr_temp << 1) & 0x1e);
    data = s26_write_data & 0xffff;
    ag7240_miiphy_write(phy_address, reg_address, data);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_mii32_rmw(unsigned int s27_addr, unsigned int s27_write_data) {
    int val = ath_mii32_read(s27_addr);
    ath_mii32_write(s27_addr,(val | s27_write_data));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_write32(int argc, char *argv[]) {
    unsigned int addr, value;
    if(argc != 3) {
        DBG_MDIO("mdio-write32 address value\n");
        return 0;
    }
    myatox( argv[1], &addr);
    myatox( argv[2], &value);

    ath_mii32_write(addr, value);     /*--- Switch ---*/
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int shell_mdio_read32(int argc, char *argv[]) {
    unsigned int addr, value;
    if(argc != 2) {
        DBG_MDIO("mdio-read32 address\n");
        return 0;
    }
    myatox( argv[1], &addr);
    
    value = ath_mii32_read(addr);     /*--- Switch ---*/
    DebugPrintf("mdio32(0x%x): 0x%x\n", addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * der Zugriff auf die internen PHYs wird über MDIO durch den Ethernetswitch getunnelt
\*------------------------------------------------------------------------------------------*/
uint16_t miiphy_read(uint32_t phy_addr, uint8_t reg_addr) {

    unsigned int rddata, i = 100;
    ath_mii32_write(0x98, (reg_addr<<16) | (phy_addr<<21) | (1<<27) | (1<<30) | (1<<31));
    do {
        rddata = ath_mii32_read(0x98);
    } while ((rddata & (1<<31)) && --i);

    if(i <= 0)
        DebugPrintf("ERROR:%s failed:phy:%d reg:%X rddata:%X\n", __func__,phy_addr,reg_addr,rddata);

    return ath_mii32_read(0x98) & 0xFFFF;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void miiphy_write(uint32_t phy_addr, uint8_t reg_addr, uint16_t write_data) {

    unsigned int rddata,i = 100;

    ath_mii32_write(0x98, (write_data & 0xFFFF) | (reg_addr<<16) | (phy_addr<<21) | (1<<30) | (1<<31));
    do {
        rddata = ath_mii32_read(0x98);
    } while ((rddata & (1<<31)) && --i);

    if(i <= 0)
        DebugPrintf("ERROR:%s failed:phy:%d reg%X\n",__func__,phy_addr,reg_addr);

}
#else /*--- #if defined(ATH_USE_32BIT_MDIO) ---*/
/*------------------------------------------------------------------------------------------*\
 * 16bit Data internal
\*------------------------------------------------------------------------------------------*/
uint16_t miiphy_read(uint32_t phy_addr, uint8_t reg) {

    ar7240_reg_wr(AR9344_ETHSW_BASE + MDIO_CONTROL, (1<<31)|(1 << 30)|(1<<27)|(phy_addr << 21)|(reg << 16));
    while (ar7240_reg_rd(AR9344_ETHSW_BASE + MDIO_CONTROL) & (1<<31));

    return ar7240_reg_rd(AR9344_ETHSW_BASE + MDIO_CONTROL) & 0xFFFF;

}

/*------------------------------------------------------------------------------------------*\
 * 16bit Data internal
\*------------------------------------------------------------------------------------------*/
void miiphy_write(uint32_t phy_addr, uint8_t reg, uint16_t data) {

    ar7240_reg_wr(AR9344_ETHSW_BASE + MDIO_CONTROL, (1<<31)|(1 << 30)|(phy_addr << 21)|(reg << 16));
    while (ar7240_reg_rd(AR9344_ETHSW_BASE + MDIO_CONTROL) & (1<<31));

}
#endif /*--- #else ---*/ /*--- #if defined(ATH_USE_32BIT_MDIO) ---*/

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

    miiphy_write(phy, addr, value);       /*--- interne PHYs ---*/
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

    value = miiphy_read(phy, addr);      /*--- interne PHYs ---*/
    DebugPrintf("mdio(0x%x, 0x%x): 0x%x\n", phy, addr, value);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(SHELL_TEST_COUNT)
unsigned int shell_test_count(int argc, char *argv[]) {

    int i, j;

#if defined(ATH_USE_32BIT_MDIO)
    DebugPrintf("ETH-Switch Register\n");
    for (i=0; i < 0xA0; i+=4) {
        switch (i) {
            case 0x0 ... 0x8:
            case 0x10:
            case 0x14:
            case 0x20 ... 0x44:
            case 0x50 ... 0x78:
            case 0x80:
            case 0x98:
            case 0xB0 ... 0xB8:
                DebugPrintf("0x%x 0x%x\n", i, ath_mii32_read(i));
                break;
            default:
                break;
        }
    }

    DebugPrintf("ETH-Switch Port Register\n");
    for (i=0; i < 6; i++) {
        DebugPrintf("0x%x ", 0x100+(0x100*i));
        for (j=0; j < 0x24; j+=4) {
            DebugPrintf("0x%08x ", ath_mii32_read(0x100+(0x100*i)+j));
        }
        DebugPrintf("\n");
    }
#endif

    DebugPrintf("PHY-Register\n");
    DebugPrintf("    0x0000 0x0001 0x0002 0x0003 0x0004 0x0005 0x0006 0x0010 0x0011 0x0012 0x0013 0x0015\n");
    for (i=0; i < 5; i++) {
        DebugPrintf("0x%x ", i);
        for (j=0; j < 22; j++) {
            switch (j) {
                case 0 ... 6:
                case 16 ... 19:
                case 21:
                    DebugPrintf("0x%04x ", miiphy_read( i, j));
                    break;
                default:
                    break;
            }
        }
        DebugPrintf("\n");
    }

    return 0;
}
#endif /*--- #if defined(SHELL_TEST_COUNT) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ag7240_hw_start(uint32_t mac) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(mac));

    if(mac == AR9344_GE1_BASE) {
        Gmac->mac_config1 = (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN);
        Gmac->mac_config2 |= (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_1000);
    } else {
        Gmac->mac_config1 = (AG7240_MAC_CFG1_RX_EN | AG7240_MAC_CFG1_TX_EN);
        Gmac->mac_config2 |= (AG7240_MAC_CFG2_PAD_CRC_EN | AG7240_MAC_CFG2_LEN_CHECK | AG7240_MAC_CFG2_IF_10_100);
    }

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

    DBG_CPMAC(": cfg1 %#x cfg2 %#x\n", Gmac->mac_config1, Gmac->mac_config2);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short Cpmac_Rnd(void) { 

    return 2048 + get_random();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int linkstatus = 1;
void cpmac_link_timer(void) {

    /*--- struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE)); ---*/
    unsigned short status;
    /*--- int mode; ---*/

    status = miiphy_read(EXTPHY_NUMBER, PHY_MIISTAT); /*--- read Media-Independet-Status Register ---*/
    /*--- DebugPrintf("[%s] status 0x%x 0x%x\n", __FUNCTION__, status, status >> 14); ---*/
    if (linkstatus != status) {
        switch ((status >> 14) & 0x3) {
            case 0:                 /*--- 10MBit ---*/
                ar7240_reg_wr(AR9344_ETH_XMII_CONFIG, AR7242_XMII_10M);
                ag7240_set_mac_speed(GMAC_BASE, 0);
                /*--- mode = 10; ---*/
                break;
            case 1:                 /*--- 100MBit ---*/
                ar7240_reg_wr(AR9344_ETH_XMII_CONFIG, AR7242_XMII_100M);
                ag7240_set_mac_speed(GMAC_BASE, 1);
                /*--- mode = 100; ---*/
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
        ((ag9342_desc_t *)rx_fifo[i])->DataPtr = PHYS(ag9342RxData[i]);
        ag934x_rx_give_to_dma(rx_fifo[i]);

        tx_fifo[i]->next_desc = (i == NUM_DESC - 1) ?  PHYS(tx_fifo[0]) : PHYS(tx_fifo[i + 1]);
        ((ag9342_desc_t *)tx_fifo[i])->DataPtr = PHYS(ag9342TxData[i]);
        ag934x_tx_own(tx_fifo[i]);
    }
    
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

    Enqueue_Timer(0 , TIMER_NO_LINK, timer_getvalue() + AUTO_MDIX_WAIT);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void receive(void) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));
    unsigned int len;
    ag9342_desc_t *dma_descr;
    Item          *buffer;

    while (count++ < NUM_DESC) {
        if (Gmac->dma_rx_status & 1) {

            dma_descr = (ag9342_desc_t *)UNCACHED(rx_fifo[rx_num]);
            if (!ag934x_rx_owned_by_dma(dma_descr)) {

                Gmac->dma_rx_status = 1;

                DBG_CPMAC("get Descriptor %d\n", rx_num);
                len = dma_descr->Flags.rx_flags.DataLen;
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
                ag934x_rx_give_to_dma(dma_descr);
            }

            rx_num++;
            if (rx_num == NUM_DESC)
                rx_num = 0;

            if (!Gmac->dma_rx_ctrl) {
                Gmac->dma_rx_desc = PHYS(dma_descr);
                Gmac->dma_rx_ctrl = 1;
            }
        } else {
            break;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int amazon_send(Item *buffer) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));
    int length = buffer->Buffer.Dword;
	ag9342_desc_t * tx_desc= tx_fifo[free_tx_num];

	if (length <= 0) {
		DBG_CPMAC("switch_send error: bad packet size: %d\n", length);
        return -1;
	}

    if (tx_Items[free_tx_num]== 0) {
        DBG_CPMAC("[%s] send descr %d %d Bytes\n", __FUNCTION__, free_tx_num, buffer->Buffer.Dword);
        tx_Items[free_tx_num] = buffer;

        if(length < 60) {
            memset((unsigned char *)UNCACHED(tx_desc->DataPtr), 0, 60);
            tx_desc->Flags.tx_flags.DataLen = 60;
        } else {
            tx_desc->Flags.tx_flags.DataLen = length;
        }

        tx_desc->Flags.tx_flags.res1 = 0;
        memcpy((unsigned char *)UNCACHED(tx_desc->DataPtr), buffer->Data, buffer->Buffer.Dword);

        ag934x_tx_give_to_dma(tx_desc);
        DBG_CPMAC("[%s] 0x%x\n", __FUNCTION__,PHYS(tx_desc)); 

        Gmac->dma_tx_desc_q0 = PHYS(tx_desc);
        Gmac->dma_tx_ctrl_q0 = AG7240_TXE;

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

    ag9342_desc_t *dma_descr;
    Item *buffer;

    while (1) {
        if (tx_Items[tx_num]) {
            DBG_CPMAC("[%s] tx_num %d\n", __FUNCTION__, tx_num);

            dma_descr = (ag9342_desc_t *)UNCACHED(tx_fifo[tx_num]);
            if (!ag934x_tx_owned_by_dma(dma_descr)) {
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
                amazon_send(buffer);
            }
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Cpmac_Exit(void) {

    struct gmac_register   *const Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(GMAC_BASE));

    Gmac->dma_rx_ctrl = 0;
    while (Gmac->dma_rx_ctrl);

    /*--- noch einmal alles resetten ---*/
    miiphy_write(0, 0, (1<<11)|(1<<10));      /*--- set PHY to isolate & power_down State ---*/

}


