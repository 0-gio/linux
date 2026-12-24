/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _CPMAC_H
#define _CPMAC_H


#define TXINTSTATRAW_OFF        0x170
#define TXINTSTATMASK_OFF       0x174
#define TXINTMASKSET_OFF        0x178
#define TXINTMASKCLEAR_OFF      0x17C
#define MACINVECTOR_OFF         0x180
#define MAC_EOI_VECTOR_OFF      0x184

#define RXINTSTATRAW_OFF        0x190
#define RXINTSTATMASK_OFF       0x194
#define RXINTMASKSET_OFF        0x198
#define RXINTMASKCLEAR_OFF      0x19C
#define MACINTSTATRAW_OFF       0x1A0
#define MACINTSTATMASK_OFF      0x1A4
#define MACINTMASKSET_OFF       0x1A8
#define MACINTMASKCLEAR_OFF     0x1AC

#define MACADDR_LOW_OFF         0x1B0
#define MACADDR0_LOW_OFF        0x1B0
#define MACADDR1_LOW_OFF        0x1B4
#define MACADDR2_LOW_OFF        0x1B8
#define MACADDR3_LOW_OFF        0x1BC
#define MACADDR4_LOW_OFF        0x1C0
#define MACADDR5_LOW_OFF        0x1C4
#define MACADDR6_LOW_OFF        0x1C8
#define MACADDR7_LOW_OFF        0x1CC
#define MACADDR_MID_OFF         0x1D0
#define MACADDR_HIGH_OFF        0x1D4

/*--- defines für Ohio- Chip, hier gibt es nur einen CPGMAC- Controller ---*/
#define MAC_ADDR_LOW_OFF        0x500
#define MAC_ADDR_MID_OFF        0x504
#define MAC_ADDR_HIGH_OFF       0x508

#define CPGMAC_MAC_LOW          (*(volatile unsigned *)(EMACA_BASE + MAC_ADDR_LOW_OFF))
#define CPGMAC_MAC_MID          (*(volatile unsigned *)(EMACA_BASE + MAC_ADDR_MID_OFF))
#define CPGMAC_MAC_HIGH         (*(volatile unsigned *)(EMACA_BASE + MAC_ADDR_HIGH_OFF))

/*--- defines für Sangam- Chip ---*/
#define CPMAC_R_MAC_LOW         (*(volatile unsigned *)(CPMAC_BASE + MACADDR_LOW_OFF))
#define CPMAC_R_MAC_MID         (*(volatile unsigned *)(CPMAC_BASE + MACADDR_MID_OFF))
#define CPMAC_R_MAC_HIGH        (*(volatile unsigned *)(CPMAC_BASE + MACADDR_HIGH_OFF))


/* Ethernet MAC Register Overlay Structure */
struct cpmac_regs {
    volatile unsigned int       TX_ID_VER;
    union _cpmac_RTx_Ctrl       TX_CONTROL;
    volatile unsigned int       TX_TEARDOWN;
    volatile unsigned int       reserved[1];
    volatile unsigned int       RX_ID_VER;
    union _cpmac_RTx_Ctrl       RX_CONTROL;
    volatile unsigned int       RX_TEARDOWN;
    volatile unsigned int       reserved1[57];
    union _cpmac_Rx_MBP_Enable  RX_MBP_ENABLE;
    union _cpmac_Rx_UNI         RX_UNICAST_SET;
    union _cpmac_Rx_UNI         RX_UNICAST_CLEAR;
    union _cpmac_Rx_MaxLen      RX_MAX_LEN;
    union _cpmac_Rx_Boffset     RX_BUFFER_OFFSET;
    volatile unsigned int       RX_FILTER_LOWTHRESH;
    volatile unsigned int       reserved2[2];
    volatile unsigned int       RX_FLOW_THRESH[CHANNEL_MAX];
    volatile unsigned int       RX_FREE_BUFFER[CHANNEL_MAX];
    union _cpmac_MAC_Stat       MAC_CONTROL;
    volatile unsigned int       MAC_STATUS;
    volatile unsigned int       EMC_ONTROL;
    volatile unsigned int       reserved3;
    volatile unsigned int       TX_INT_STATRAW;
    volatile unsigned int       TX_INT_STATMASKED;
    volatile unsigned int       TX_INT_MASKSET;
    volatile unsigned int       TX_INT_MASKCLEAR;
    volatile unsigned int       MAC_IN_VECTOR;
    volatile unsigned int       MAC_EOI_VECTOR;
    volatile unsigned int       reserved4[2];
    volatile unsigned int       RX_INT_STATRAW;
    volatile unsigned int       RX_INT_STATMASKED;
    volatile unsigned int       RX_INT_MASKSET;
    volatile unsigned int       RX_INT_MASKCLEAR;
    volatile unsigned int       MAC_INT_STATRAW;
    volatile unsigned int       MAC_INT_STATMASKED;
    volatile unsigned int       MAC_INT_MASKSET;
    volatile unsigned int       MAC_INT_MASKCLEAR;
    volatile unsigned int       MAC_ADDR_LOW[CHANNEL_MAX];
    volatile unsigned int       MAC_ADDR_MID;
    volatile unsigned int       MAC_ADDR_HIGH;
    volatile unsigned int       MAC_HASH1;
    volatile unsigned int       MAC_HASH2;
    union _cpmac_Bofftest       BOFF_TEST;
    volatile unsigned int       PAC_TEST;
    volatile unsigned int       RX_PAUSE;
    volatile unsigned int       TX_PAUSE;
    volatile unsigned int       reserved5[4];
    struct _cpmac_statistic_    STATISTIC;
    volatile unsigned int       reserved6[28];
    volatile unsigned int       RX_FIFO_PROC_TEST[64];
    volatile unsigned int       TX_FIFO_PROC_TEST[64];
    volatile unsigned int       MAC_ADDR_LOW_OHIO;
    volatile unsigned int       MAC_ADDR_MID_OHIO;
    volatile unsigned int       MAC_ADDR_HIGH_OHIO;
    volatile unsigned int       reserved7[61];
    volatile unsigned int       TX_DMA_HDP[CHANNEL_MAX];
    volatile unsigned int       RX_DMA_HDP[CHANNEL_MAX];
    volatile unsigned int       TX_INT_ACK[CHANNEL_MAX];
    volatile unsigned int       RX_INT_ACK[CHANNEL_MAX];
};

#endif /* _CPMAC_H */
