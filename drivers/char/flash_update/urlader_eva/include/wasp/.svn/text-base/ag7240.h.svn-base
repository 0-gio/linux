#ifndef _AG9342_H
#define _AG9342_H

struct gmac_register {
    volatile unsigned int   mac_config1;
    volatile unsigned int   mac_config2;
    volatile unsigned int   ipg_ifg;
    volatile unsigned int   half_duplex;
    volatile unsigned int   max_frame_len;
    volatile unsigned int   res1[(0x20-0x14)/sizeof(unsigned int)];
    volatile unsigned int   mii_config;
    volatile unsigned int   mii_cmd;
    volatile unsigned int   mii_addr; 
    volatile unsigned int   mii_ctrl;
    volatile unsigned int   mii_status;
    volatile unsigned int   mii_ind;
    volatile unsigned int   if_ctrl;
    volatile unsigned int   if_status;
    volatile unsigned int   sta_address1;
    volatile unsigned int   sta_address2;
    volatile unsigned int   eth_config0;
    volatile unsigned int   eth_config1;
    volatile unsigned int   eth_config2;
    volatile unsigned int   eth_config3;
    volatile unsigned int   eth_config4;
    volatile unsigned int   eth_config5;
    volatile unsigned int   res2[(0x80-0x60)/sizeof(unsigned int)];
    volatile unsigned int   tr64;
    volatile unsigned int   tr127;
    volatile unsigned int   tr255;
    volatile unsigned int   tr511;
    volatile unsigned int   tr1k;
    volatile unsigned int   trmax;
    volatile unsigned int   trmgv;
    volatile unsigned int   rbyte;
    volatile unsigned int   rpkt;
    volatile unsigned int   rfcs;
    volatile unsigned int   rmca;
    volatile unsigned int   rbca;
    volatile unsigned int   rxcf;
    volatile unsigned int   rxpf;
    volatile unsigned int   rxuo;
    volatile unsigned int   raln;
    volatile unsigned int   rflr;
    volatile unsigned int   rcde;
    volatile unsigned int   rcse;
    volatile unsigned int   rund;
    volatile unsigned int   rovr;
    volatile unsigned int   rfrg;
    volatile unsigned int   rjbr;
    volatile unsigned int   rdrp;
    volatile unsigned int   tbyte;
    volatile unsigned int   tpkt;
    volatile unsigned int   tmca;
    volatile unsigned int   tbca;
    volatile unsigned int   txpf;
    volatile unsigned int   tdfr;
    volatile unsigned int   tedf;
    volatile unsigned int   tscl;
    volatile unsigned int   tmcl;
    volatile unsigned int   tlcl;
    volatile unsigned int   txcl;
    volatile unsigned int   tncl;
    volatile unsigned int   tpfh;
    volatile unsigned int   tdrp;
    volatile unsigned int   tjbr;
    volatile unsigned int   tfcs;
    volatile unsigned int   txcf;
    volatile unsigned int   tovr;
    volatile unsigned int   tund;
    volatile unsigned int   tfrg;
    volatile unsigned int   car1;
    volatile unsigned int   car2;
    volatile unsigned int   cam1;
    volatile unsigned int   cam2;
    volatile unsigned int   res3[(0x180-0x140)/sizeof(unsigned int)];
    volatile unsigned int   dma_tx_ctrl_q0;
    volatile unsigned int   dma_tx_desc_q0;
    volatile unsigned int   dma_tx_status;
    volatile unsigned int   dma_rx_ctrl;
    volatile unsigned int   dma_rx_desc;
    volatile unsigned int   dma_rx_status;
    volatile unsigned int   dma_int_mask;
    volatile unsigned int   dma_int;
    volatile unsigned int   tx_burst;
    volatile unsigned int   tx_fifo_th;
    volatile unsigned int   xfifo_depth;
    volatile unsigned int   rx_fifo_th;
    volatile unsigned int   res4[(0x1b8-0x1b0)/sizeof(unsigned int)];
    volatile unsigned int   free_timer;
    volatile unsigned int   res5;
    volatile unsigned int   dma_tx_ctrl_q1;
    volatile unsigned int   dma_tx_desc_q1;
    volatile unsigned int   dma_tx_ctrl_q2;
    volatile unsigned int   dma_tx_desc_q2;
    volatile unsigned int   dma_tx_ctrl_q3;
    volatile unsigned int   dma_tx_desc_q3;
    volatile unsigned int   dma_arb_cfg;
    volatile unsigned int   res6[(0x1e4-0x1dc)/sizeof(unsigned int)];
    volatile unsigned int   dma_tx_stat13;
};

#define NO_OF_TX_FIFOS  8
#define NO_OF_RX_FIFOS  8

#ifdef COMPRESSED_UBOOT
#define _1000BASET 1000
#define _100BASET 100
#define _10BASET 10
#endif /* #ifdef COMPRESSED_UBOOT */

#define MAX_WAIT        1000

/*
 * Config/Mac Register definitions
 */
#define AG7240_MAC_CFG1             0x00
#define AG7240_MAC_CFG2             0x04
#define AG7240_MAC_IFCTL            0x38

/*
 * fifo control registers
 */
#define AG7240_MAC_FIFO_CFG_0      0x48
#define AG7240_MAC_FIFO_CFG_1      0x4c
#define AG7240_MAC_FIFO_CFG_2      0x50
#define AG7240_MAC_FIFO_CFG_3      0x54
#define AG7240_MAC_FIFO_CFG_4      0x58

#define AG7240_MAC_FIFO_CFG_5      0x5c
#define AG7240_BYTE_PER_CLK_EN     (1 << 19)

#define AG7240_MAC_FIFO_RAM_0      0x60
#define AG7240_MAC_FIFO_RAM_1      0x64
#define AG7240_MAC_FIFO_RAM_2      0x68
#define AG7240_MAC_FIFO_RAM_3      0x6c
#define AG7240_MAC_FIFO_RAM_4      0x70
#define AG7240_MAC_FIFO_RAM_5      0x74
#define AG7240_MAC_FIFO_RAM_6      0x78
#define AG7240_MAC_FIFO_RAM_7      0x7c

/*
 * fields
 */
#define AG7240_MAC_CFG1_SOFT_RST       (1 << 31)
#define AG7240_MAC_CFG1_LOOPBACK       (1 << 8)
#define AG7240_MAC_CFG1_RX_EN          (1 << 2)
#define AG7240_MAC_CFG1_TX_EN          (1 << 0)

#define AG7240_MAC_CFG2_FDX            (1 << 0)
#define AG7240_MAC_CFG2_PAD_CRC_EN     (1 << 2)
#define AG7240_MAC_CFG2_LEN_CHECK      (1 << 4)
#define AG7240_MAC_CFG2_HUGE_FRAME_EN  (1 << 5)
#define AG7240_MAC_CFG2_IF_1000        (1 << 9)
#define AG7240_MAC_CFG2_IF_10_100      (1 << 8)

#define AG7240_MAC_IFCTL_SPEED         (1 << 16)

/*
 * DMA (tx/rx) register defines
 */
#define AG7240_DMA_TX_CTRL              0x180
#define AG7240_DMA_TX_DESC              0x184
#define AG7240_DMA_TX_STATUS            0x188
#define AG7240_DMA_RX_CTRL              0x18c
#define AG7240_DMA_RX_DESC              0x190
#define AG7240_DMA_RX_STATUS            0x194
#define AG7240_DMA_INTR_MASK            0x198
#define AG7240_DMA_INTR                 0x19c

/*
 * tx/rx ctrl and status bits
 */
#define AG7240_TXE                      (1 << 0)
#define AG7240_TX_STATUS_PKTCNT_SHIFT   16
#define AG7240_TX_STATUS_PKT_SENT       0x1
#define AG7240_TX_STATUS_URN            0x2
#define AG7240_TX_STATUS_BUS_ERROR      0x8

#define AG7240_RXE                      (1 << 0)
#define AG7240_RX_STATUS_PKTCNT_MASK    0xff0000
#define AG7240_RX_STATUS_PKT_RCVD       (1 << 0)
#define AG7240_RX_STATUS_OVF            (1 << 2)
#define AG7240_RX_STATUS_BUS_ERROR      (1 << 3)

/*
 * Int and int mask
 */
#define AG7240_INTR_TX                  (1 << 0)
#define AG7240_INTR_TX_URN              (1 << 1)
#define AG7240_INTR_TX_BUS_ERROR        (1 << 3)
#define AG7240_INTR_RX                  (1 << 4)
#define AG7240_INTR_RX_OVF              (1 << 6)
#define AG7240_INTR_RX_BUS_ERROR        (1 << 7)

/*
 * MII registers
 */
#define AG7240_MAC_MII_MGMT_CFG         0x20
#define AG7240_MGMT_CFG_CLK_DIV_20      0x07

#define AG7240_MII_MGMT_CMD             0x24
#define AG7240_MGMT_CMD_READ            0x1

#define AG7240_MII_MGMT_ADDRESS         0x28
#define AG7240_ADDR_SHIFT               8

#define AG7240_MII_MGMT_CTRL            0x2c
#define AG7240_MII_MGMT_STATUS          0x30

#define AG7240_MII_MGMT_IND             0x34
#define AG7240_MGMT_IND_BUSY            (1 << 0)
#define AG7240_MGMT_IND_INVALID         (1 << 2)

#define AG7240_GE_MAC_ADDR1             0x40
#define AG7240_GE_MAC_ADDR2             0x44

/*
 * Ethernet config registers
 */
#define AG7240_ETH_CFG                  0x18070000
#define AG7240_ETH_CFG_RGMII_GE0        (1<<0)
#define AG7240_ETH_CFG_MII_GE0          (1<<1)
#define AG7240_ETH_CFG_GMII_GE0         (1<<2)
#define AG7240_ETH_CFG_MII_GE0_MASTER   (1<<3)
#define AG7240_ETH_CFG_MII_GE0_SLAVE    (1<<4)
#define AG7240_ETH_CFG_GE0_ERR_EN       (1<<5)
#define AG9344_ETH_CFG_SW_ONLY_MODE     (1<<6)
#define AG7240_ETH_CFG_SW_PHY_SWAP      (1<<7)
#define AG7240_ETH_CFG_SW_PHY_ADDR_SWAP (1<<8)
#define AG9344_ETH_CFG_SW_APB_ACCESS    (1<<9)

#define AR7242_XMII_10M              0x1313     /*--- 0x1616 funktioniert nicht ---*/
#define AR7242_XMII_100M             0x0101
#define AR7242_XMII_GIGE            (1<<25)     

/*
 *  * ownership of descriptors between DMA and cpu
 *   */
#define ag934x_rx_owned_by_dma(_ds)     ((_ds)->Flags.rx_flags.is_empty == 1)
#define ag934x_rx_give_to_dma(_ds)      ((_ds)->Flags.rx_flags.is_empty = 1)
#define ag934x_tx_owned_by_dma(_ds)     ((_ds)->Flags.tx_flags.is_empty == 0)
#define ag934x_tx_give_to_dma(_ds)      ((_ds)->Flags.tx_flags.is_empty = 0)
#define ag934x_tx_own(_ds)              ((_ds)->Flags.tx_flags.is_empty = 1)

/*
 * link settings
 */
#define ag7240_set_mac_duplex(_mac, _fdx)       do {                         \
    struct gmac_register   *const _Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(_mac)); \
    if ((_fdx))                                                              \
        _Gmac->mac_config2 |= AG7240_MAC_CFG2_FDX; \
    else                                                                     \
        _Gmac->mac_config2 &= ~AG7240_MAC_CFG2_FDX; \
}while(0)

#define ag7240_set_mac_if(_mac, _isXGMII)    do {                              \
    struct gmac_register   *const _Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(_mac)); \
    _Gmac->mac_config2 &= ~(AG7240_MAC_CFG2_IF_1000|AG7240_MAC_CFG2_IF_10_100); \
    if ((_isXGMII)) {                                            \
        _Gmac->mac_config2 |= AG7240_MAC_CFG2_IF_1000; \
        _Gmac->eth_config5 |= AG7240_BYTE_PER_CLK_EN; \
    } else {                                                              \
        _Gmac->mac_config2 |= AG7240_MAC_CFG2_IF_10_100; \
        _Gmac->eth_config5 &= ~AG7240_BYTE_PER_CLK_EN; \
    }                                                                       \
}while(0)

#define ag7240_set_mac_speed(_mac, _is100)   do {                             \
    struct gmac_register   *const _Gmac =  (struct gmac_register *)&(*(volatile unsigned int *)(_mac)); \
    if ((_is100))                                                             \
        _Gmac->if_ctrl |= AG7240_MAC_IFCTL_SPEED; \
    else                                                                      \
        _Gmac->if_ctrl &= ~AG7240_MAC_IFCTL_SPEED; \
}while(0)

#endif
