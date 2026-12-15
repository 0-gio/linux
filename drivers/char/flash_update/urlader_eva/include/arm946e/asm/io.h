/*
 * linux/include/asm-armnommu/arch-avm/io.h
 *
 * Copyright (C) 2005 AVM Berlin
 *		mbahr@avm.de
 */
#ifndef __ASM_ARM_ARCH_IO_H
#define __ASM_ARM_ARCH_IO_H

#define UBIK2_SFRBASE                        0x48000000

#define IO_SPACE_LIMIT 0xffffffff
	/* Used in kernel/resource.c */


#define PCI_IO_VADDR      (0x0)
#define PCI_MEMORY_VADDR  (0x0)

#define __io(a) (CONFIG_IO16_BASE + (a))
#define __iob(a) (CONFIG_IO8_BASE + (a))	// byte io address
#define __mem_pci(a)	((unsigned long)(a))	 

/*
 * Defining these two gives us ioremap for free. See asm/io.h.
 * --gmcnutt
 */
#define iomem_valid_addr(iomem,sz) (1)
#define iomem_to_phys(iomem) (iomem)

#ifdef CONFIG_CPU_BIG_ENDIAN
# error not_yet_supported
#define __io_noswap 1
#endif

/*-------------------------------------------------------------------------------------*\
 * SPORT
\*-------------------------------------------------------------------------------------*/
#define UBIK2_SPORT_BASE        ((volatile unsigned int *) (UBIK2_SFRBASE | 0x2000))

/*--- fuer Rx & Tx ---*/
#define UBIK2_SPORT_CFG_ENABLE               (1 << 0)
#define UBIK2_SPORT_CFG_LSBFIRST             (1 << 1)
#define UBIK2_SPORT_CFG_PACKMODE_SHIFT          (2)       /*--- Tx 1 Bit , Rx 2 Bit ---*/

#define UBIK2_SPORT_CFG_WORDSIZE_2BIT        (0 << 4)
#define UBIK2_SPORT_CFG_WORDSIZE_8BIT        (1 << 4)
#define UBIK2_SPORT_CFG_WORDSIZE_16BIT       (2 << 4)
#define UBIK2_SPORT_CFG_WORDSIZE_32BIT       (3 << 4)

#define UBIK2_SPORT_CFG_OD_PP                 (1 << 6)      /*--- nur Tx ---*/
#define UBIK2_SPORT_CFG_SWRESET               (1 << 7)
#define UBIK2_SPORT_CFG_FSSOURCE              (1 << 8)
#define UBIK2_SPORT_CFG_EDGE_LEVEL_SENSITIV   (1 << 9)
#define UBIK2_SPORT_CFG_EDGE_FS               (1 << 10)
#define UBIK2_SPORT_CFG_DELAY_FS_SHIFT           11
#define UBIK2_SPORT_CFG_DEPEND_FS_INDEPEND    (1 << 13)     /*--- nur Tx ---*/

#define UBIK2_SPORT_CFG_CLK_SRC_INTERN       (0 << 16)
#define UBIK2_SPORT_CFG_CLK_SRC_EXTERN       (1 << 16)
#define UBIK2_SPORT_CFG_CLK_SRC_INTDIV       (2 << 16)
#define UBIK2_SPORT_CFG_CLK_SRC_MASK         (3 << 16)

#define UBIK2_SPORT_CFG_EDGE_CLK_FALL        (1 << 18)
#define UBIK2_SPORT_CFG_TRIG_LEVEL_SHIFT        22
#define UBIK2_SPORT_CFG_MC_MODE              (1 << 24)
#define UBIK2_SPORT_CFG_DCI_MODE             (1 << 25)
#define UBIK2_SPORT_CFG_IOM_MODE             (1 << 26)

#define UBIK2_SPORT_CLK_DIV_FS_PERIOD_SHIFT       0
#define UBIK2_SPORT_CLK_DIV_FS_WIDTH_SHIFT       16

#define UBIK2_SPORT_24MHZ_CLK_PERIOD(a)     (unsigned int)((24576000 / (2 *(a))) - 1)
#define UBIK2_SPORT_xxMHZ_CLK_PERIOD(xx, a)     (unsigned int)(((xx) / (2 *(a))) - 1)

/*--- W1C, RO	Statusregister	---*/
#define UBIK2_SPORT_STAT_RX_OVERFLOW           (1 << 0)
#define UBIK2_SPORT_STAT_TX_UNDERFLOW          (1 << 1)
#define UBIK2_SPORT_STAT_RX_AVAILABLE          (1 << 2)
#define UBIK2_SPORT_STAT_TX_FREEPLACE          (1 << 3)
#define UBIK2_SPORT_STAT_ENABLE_RX_RDY         (1 << 8)
#define UBIK2_SPORT_STAT_ENABLE_TX_RDY         (1 << 9)
#define UBIK2_SPORT_STAT_RX_CLOCK_CHG          (1 << 10)
#define UBIK2_SPORT_STAT_TX_CLOCK_CHG          (1 << 11)
#define UBIK2_SPORT_STAT_RX_OVERFLOW_MSK       (1 << 16)
#define UBIK2_SPORT_STAT_TX_UNDERFLOW_MSK      (1 << 17)
#define UBIK2_SPORT_STAT_RX_AVAILABLE_MSK      (1 << 18)
#define UBIK2_SPORT_STAT_TX_FREEPLACE_MSK      (1 << 19)
#define UBIK2_SPORT_STAT_TX_FIFOCNT_SHIFT           29

/*--- RW	Interrupt Maskregister	---*/
#define UBIK2_SPORT_INT_MASK_RX_ENABLE_OF      (1 << 0)
#define UBIK2_SPORT_INT_MASK_TX_ENABLE_UF      (1 << 1)
#define UBIK2_SPORT_INT_MASK_RX_ENABLE_AVAIL   (1 << 2)
#define UBIK2_SPORT_INT_MASK_TX_ENABLE_PLACE   (1 << 3)
#define UBIK2_SPORT_INT_MASK_TX_ENABLE_DMAREQ  (1 << 4)
#define UBIK2_SPORT_INT_MASK_RX_ENABLE_DMAREQ  (1 << 5)

union _SPORT_CFG {
    volatile unsigned int Register;
    struct __SPORT_CFG{
        volatile unsigned int CFG_ENABLE:1;
        volatile unsigned int CFG_LSBFIRST:1;
        volatile unsigned int CFG_PACKMODE:2; /*--- Tx 1 Bit - Rx 2 Bit ---*/
        volatile unsigned int CFG_WORDSIZE:2;
        volatile unsigned int CFG_OD_PP:1;    /*--- nur Tx ---*/      
        volatile unsigned int CFG_SWRESET:1;
        volatile unsigned int CFG_FSSOURCE:1;
        volatile unsigned int CFG_EDGE_LEVEL:1;
        volatile unsigned int CFG_EDGE_FS:1;            
        volatile unsigned int CFG_DELAY_FS:2;
        volatile unsigned int CFG_DEPEND_FS:1;  /*--- nur Tx ---*/
        volatile unsigned int Reserved0:2;
        volatile unsigned int CFG_CLK_SRC:2;
        volatile unsigned int CFG_EDGE_CLK:1;
        volatile unsigned int Reserved1:3;
        volatile unsigned int CFG_TRIG_LEVEL:2;
        volatile unsigned int CFG_MC_MODE:1;
        volatile unsigned int CFG_DCI_MODE:1;
        volatile unsigned int CFG_IOM_MODE:1;
        volatile unsigned int Reserved2:5;
    } Bits;
};

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_sport {
    union _SPORT_CFG CFG_TX; 
    volatile unsigned int CLK_DIV_TX;
    volatile unsigned int FS_DIV_TX;
    volatile unsigned int DATA_TX;
    union _SPORT_CFG CFG_RX; 
    volatile unsigned int CLK_DIV_RX;
    volatile unsigned int FS_DIV_RX;
    volatile unsigned int DATA_RX;
    volatile unsigned int MC_ENA_TX0;
    volatile unsigned int MC_ENA_TX1;
    volatile unsigned int MC_ENA_RX0;
    volatile unsigned int MC_ENA_RX1;
    union _STAT_TX_RX {
        volatile unsigned int Register;
        struct __STAT_TX_RX  {
            volatile unsigned int RX_OVERFLOW:1;
            volatile unsigned int TX_UNDERFLOW:1;
            volatile unsigned int RX_AVAIL:1;
            volatile unsigned int TX_FREEPLACE:1;
            volatile unsigned int Reserved1:4;
            volatile unsigned int ENABLE_RX_RDY:1;
            volatile unsigned int ENABLE_TX_RDY:1;
            volatile unsigned int RX_CLOCK_CHG:1;
            volatile unsigned int TX_CLOCK_CHG:1;
            volatile unsigned int Reserved2:2;
            volatile unsigned int RX_OVERFLOW_MSK:1;
            volatile unsigned int TX_UNDERFLOW_MSK:1;
            volatile unsigned int RX_AVAIL_MSK:1;
            volatile unsigned int TX_FREEPLACE_MSK:1;
            volatile unsigned int Reserved3:9;
            volatile unsigned int RXFIFO_CNT:3;
        }Bits;
    }STAT_TX_RX;
    volatile unsigned int INT_MASK_TX_RX;
};

/*-------------------------------------------------------------------------------------*\
    ISDN
\*-------------------------------------------------------------------------------------*/
#define UBIK2_ISDN_FIFO_BASE            (UBIK2_SFRBASE | 0x5000)
#define UBIK2_ISDN_BCHANFIFO(chan)      ((volatile unsigned int *)(UBIK2_ISDN_FIFO_BASE + ((chan) << 2)))

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_bchan {
    unsigned int ISDN_BCHANFIFO[3];
};

#define UBIK2_ISDN_REG_BASE             (UBIK2_SFRBASE | 0x6000)
#define UBIK2_ISDN_DCHANFIFO            ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0xc))
#define UBIK2_ISDN_BCHANSTAT(chan)      ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x10 + ((chan) << 2)))
#define UBIK2_ISDN_DCHANSTAT            ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x1c))
#define UBIK2_ISDN_S0REV                ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x20))
#define UBIK2_ISDN_FSCTRL               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x24))
#define UBIK2_ISDN_TXCTRL               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x28))
#define UBIK2_ISDN_CMDSTAT              ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x2c))
#define UBIK2_ISDN_FSC_CFG(chan)        ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x40 + ((chan) << 2)))
#define UBIK2_ISDN_SLOTMAPS0            ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x50))
#define UBIK2_ISDN_SLOTMAPCODEC         ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x54))
#define UBIK2_ISDN_SLOTMAPEXT           ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x58))
#define UBIK2_ISDN_SLOTMAPMAN           ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x5c))
#define UBIK2_ISDN_SLOTMAP3PTY(chan)    ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x60 + ((chan) << 2)))
#define UBIK2_ISDN_SLOTMAPDTMF          ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x70))
#define UBIK2_ISDN_FIXVAL(index)        ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x74 + ((index) << 2)))
#define UBIK2_ISDN_PCMSTAT              ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x7C))

/* codec regs defined as 32 bit although only lower 8 bit used */
#define UBIK2_ISDN_CODSTAT(chan)        ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x80 + ((chan) << 5)))
#define UBIK2_ISDN_CODPWRMGMT(chan)     ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x84 + ((chan) << 5)))
#define UBIK2_ISDN_CODPTSEL(chan)       ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x88 + ((chan) << 5)))
#define UBIK2_ISDN_CODMICVOLCTR(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x8c + ((chan) << 5)))
#define UBIK2_ISDN_CODSPKVOLCTR(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x90 + ((chan) << 5)))
#define UBIK2_ISDN_CODSTVOLCTRL(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x94 + ((chan) << 5)))
#define UBIK2_ISDN_CODMISCCTRL(chan)    ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x98 + ((chan) << 5)))
#define UBIK2_ISDN_CODTMCTRL(chan)      ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x9c + ((chan) << 5)))

#define UBIK2_ISDN_DTMFCFG              ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x100))
#define UBIK2_ISDN_DTMFID               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x104))
#define UBIK2_ISDN_DTMFTH10             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x108))
#define UBIK2_ISDN_DTMFTH32             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x10c))
#define UBIK2_ISDN_DTMFSTAT             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x110))
#define UBIK2_ISDN_DTMFKOEFF(coeff)     ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x120 + ((coeff) << 2)))
#define UBIK2_ISDN_DTMFRES(index)       ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x140 + ((index) << 2)))
#define UBIK2_ISDN_LAWCFG               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x180))

/*-------------------------------------------------------------------------------------*\
  Uebernahme vom alten UBIK Manhatten ubik.h: to do: check this!!!
\*-------------------------------------------------------------------------------------*/
#define UBIK2_ISDN_FS(a)         (((a) & 0x3) << 20)  /*--- FIFO size ---*/
#define UBIK2_ISDN_CCR(a)        (((a) & 0x3) << 18)  /*--- channel capacity ratio ---*/
#define UBIK2_ISDN_MDS           (0x1 << 17)          /*--- mode select ---*/
#define UBIK2_ISDN_ITF           (0x1 << 16)          /*--- interframe time fill ---*/
#define UBIK2_ISDN_XML(a)        (((a) & 0x7F) << 8)  /*--- transmit message length ---*/
#define UBIK2_ISDN_RML(a)        (((a) & 0x7F) >> 8)  /*--- receive message length ---*/
#define UBIK2_ISDN_XRS           (0x1 << 7)           /*--- transmitter reset ---*/
#define UBIK2_ISDN_RRS           (0x1 << 5)           /*--- receiver reset ---*/
#define UBIK2_ISDN_XME           (0x1 << 0)           /*--- transmit message end ---*/
#define UBIK2_ISDN_RME              (0x01 << 0)
#define UBIK2_ISDN_CRC              (0x01 << 1)
#define UBIK2_ISDN_VFR              (0x01 << 2)
#define UBIK2_ISDN_RAB              (0x01 << 3)
#define UBIK2_ISDN_RDO              (0x01 << 4)
#define UBIK2_ISDN_RPR              (0x01 << 5)
#define UBIK2_ISDN_XDU              (0x01 << 6)
#define UBIK2_ISDN_XPR              (0x01 << 7)

/*-------------------------------------------------------------------------------------*\
  L1 spezifische defines
\*-------------------------------------------------------------------------------------*/
/* Status der L1 Maschine */
#define UBIK2_ISDN_L1STATE_F0             0x00
#define UBIK2_ISDN_L1STATE_F2             0x02
#define UBIK2_ISDN_L1STATE_F3             0x03
#define UBIK2_ISDN_L1STATE_F4             0x04
#define UBIK2_ISDN_L1STATE_F5             0x05
#define UBIK2_ISDN_L1STATE_F6             0x06
#define UBIK2_ISDN_L1STATE_F7             0x07
#define UBIK2_ISDN_L1STATE_F8             0x08


/* R1-Register: r/w */
#define UBIK2_ISDN_S0_SAMPL_INFO_MASK     0x0000000F  /* Abtastwert fuer Info2/4 */
#define UBIK2_ISDN_S0_SAMPL_ANYSIG_MASK   0x000000F0  /* Abtastwert fuer AnySignal */
#define UBIK2_ISDN_S0_GOOD_FRAME_MASK     0x00000F00  /* Framesanzahl zum Sync. */
#define UBIK2_ISDN_S0_BAD_FRAME_MASK      0x0000F000  /* Framesanzahl zum Verlieren der Sync. */
#define UBIK2_ISDN_S0_LOST_FRAME_MASK     0x003F0000  /* Framesanzahl zum Resynchr. */
#define UBIK2_ISDN_S0_SAMPL_INFO_POS      0           /* Bit position */
#define UBIK2_ISDN_S0_SAMPL_ANYSIG_POS    4
#define UBIK2_ISDN_S0_GOOD_FRAME_POS      8
#define UBIK2_ISDN_S0_BAD_FRAME_POS       12
#define UBIK2_ISDN_S0_LOST_FRAME_POS      16

/* R2-Register: r/w */
#define UBIK2_ISDN_S0_LOOP_BACK_BIT       0x00000001  /* 1: Loopback-Modus fuer B- und D-Kanal */
#define UBIK2_ISDN_S0_PRIO_CLASS_BIT      0x00000002  /* 0/1: high/low Priotitaet */
#define UBIK2_ISDN_S0_LOOP_BACK_POS       0           /* Bit position */
#define UBIK2_ISDN_S0_PRIO_CLASS_POS      1

/* R2-Register: r/w bzw. read only */
#define UBIK2_ISDN_S0_L1_ACT_REQ_BIT      0x00000001  /* 1: Anforderung zum D-Kanalaufbau */
#define UBIK2_ISDN_S0_L1_DEACT_REQ_BIT    0x00000002  /* 1: Anforderung zum D-Kanalabbau */
#define UBIK2_ISDN_S0_L1_INT_BIT          0x08000000  /* 1: L1-Interrupt gesetzt, autom. zueckgesetzt */
#define UBIK2_ISDN_S0_L1_STATE_MASK       0xF0000000  /* L1 Status */
#define UBIK2_ISDN_S0_L1_ACT_REQ_POS      0
#define UBIK2_ISDN_S0_L1_DEACT_REQ_POS    1
#define UBIK2_ISDN_S0_L1_INT_POS          27
#define UBIK2_ISDN_S0_L1_STATE_POS        28

/* codec regs defined as 32 bit although only lower 8 bit used */
#define UBIK2_ISDN_CODSTAT(chan)        ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x80 + ((chan) << 5)))
#define UBIK2_ISDN_CODPWRMGMT(chan)     ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x84 + ((chan) << 5)))
#define UBIK2_ISDN_CODPTSEL(chan)       ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x88 + ((chan) << 5)))
#define UBIK2_ISDN_CODMICVOLCTR(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x8c + ((chan) << 5)))
#define UBIK2_ISDN_CODSPKVOLCTR(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x90 + ((chan) << 5)))
#define UBIK2_ISDN_CODSTVOLCTRL(chan)   ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x94 + ((chan) << 5)))
#define UBIK2_ISDN_CODMISCCTRL(chan)    ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x98 + ((chan) << 5)))
#define UBIK2_ISDN_CODTMCTRL(chan)      ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x9c + ((chan) << 5)))

#define UBIK2_ISDN_DTMFCFG              ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x100))
#define UBIK2_ISDN_DTMFID               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x104))
#define UBIK2_ISDN_DTMFTH10             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x108))
#define UBIK2_ISDN_DTMFTH32             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x10c))
#define UBIK2_ISDN_DTMFSTAT             ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x110))
#define UBIK2_ISDN_DTMFKOEFF(coeff)     ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x120 + ((coeff) << 2)))
#define UBIK2_ISDN_DTMFRES(index)       ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x140 + ((index) << 2)))
#define UBIK2_ISDN_LAWCFG               ((volatile unsigned int *)(UBIK2_ISDN_REG_BASE | 0x180))

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _ubik2_codec_ctrl {
    volatile unsigned int CODSTAT;       /*--- 0x4800 6080 + ((chan) << 5))) ---*/
    volatile unsigned int CODPWRMGMT;    /*--- 0x4800 6084 + ((chan) << 5) ---*/
    volatile unsigned int CODPTSEL;      /*--- 0x4800 6088 + ((chan) << 5) ---*/
    volatile unsigned int CODMICVOLCTR;  /*--- 0x4800 608c + ((chan) << 5) ---*/
    volatile unsigned int CODSPKVOLCTR;  /*--- 0x4800 6090 + ((chan) << 5) ---*/
    volatile unsigned int CODSTVOLCTRL;  /*--- 0x4800 6094 + ((chan) << 5) ---*/
    volatile unsigned int CODMISCCTRL;   /*--- 0x4800 6098 + ((chan) << 5) ---*/
    volatile unsigned int CODTMCTRL;     /*--- 0x4800 609c + ((chan) << 5) ---*/
};

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_isdn {
    unsigned int Reserved1[3];                     /*--- 0x4800 6000 - 6010 ---*/
    volatile unsigned int ISDN_DCHANFIFO;          /*--- 0x4800 600C ---*/
    volatile unsigned int ISDN_BCHANSTAT[3];       /*--- 0x4800 6010 - 6018 ---*/
    volatile unsigned int ISDN_DCHANSTAT;          /*--- 0x4800 601c ---*/
    volatile unsigned int ISDN_S0REV;              /*--- 0x4800 6020 ---*/
    volatile unsigned int ISDN_FSCTRL;             /*--- 0x4800 6024 ---*/
    volatile unsigned int ISDN_TXCTRL;             /*--- 0x4800 6028 ---*/
    volatile unsigned int ISDN_CMDSTAT;            /*--- 0x4800 602C ---*/
    unsigned int Reserved2[4];                     /*--- 0x4800 6030 - 603C ---*/
    volatile unsigned int ISDN_FSC_CFG[4];         /*--- 0x4800 6040 - 604C ---*/
    volatile unsigned int ISDN_SLOTMAPS0;          /*--- 0x4800 6050 ---*/
    volatile unsigned int ISDN_SLOTMAPCODEC;       /*--- 0x4800 6054 ---*/
    volatile unsigned int ISDN_SLOTMAPEXT;         /*--- 0x4800 6058 ---*/
    volatile unsigned int ISDN_SLOTMAPMAN;         /*--- 0x4800 605c ---*/
    volatile unsigned int ISDN_SLOTMAP3PTY[4];     /*--- 0x4800 6060 - 606c ---*/
    volatile unsigned int ISDN_SLOTMAPDTMF;        /*--- 0x4800 6070 ---*/
    volatile unsigned int ISDN_FIXVAL[2];          /*--- 0x4800 6074 - 6078 ---*/
    volatile unsigned int ISDN_PCMSTAT;            /*--- 0x4800 607C ---*/
    struct _ubik2_codec_ctrl ISDN_CODEC[4];        /*--- 0x4800 6080 - 60FC ---*/ 
    volatile unsigned int ISDN_DTMFCFG;            /*--- 0x4800 6100 ---*/
    volatile unsigned int ISDN_DTMFID;             /*--- 0x4800 6104 ---*/
    volatile unsigned int ISDN_DTMFTH10;           /*--- 0x4800 6108 ---*/
    volatile unsigned int ISDN_DTMFTH32;           /*--- 0x4800 610c ---*/
    volatile unsigned int ISDN_DTMFSTAT;           /*--- 0x4800 6110 ---*/
    unsigned int Reserved3[3];                     /*--- 0x4800 6114 - 611C ---*/
    volatile unsigned int ISDN_DTMFKOEFF[8];       /*--- 0x4800 120 - 613C ---*/
    volatile unsigned int ISDN_DTMFRES[16];        /*--- 0x4800 140 -617C ---*/
    volatile unsigned int ISDN_LAWCFG;             /*--- 0x4800 180 ---*/
};

/*-------------------------------------------------------------------------------------*\
 * End of ISDN
\*-------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------*\
 * USB-Part
\*-------------------------------------------------------------------------------------*/
#define UBIK2_USBBASE               0x48003000

/*--- R/W	USB Geräte Adresse	0x4800 3000 ---*/
#define UBIK2_USB_FUNC_ADDR_ADD_UP                       (1 << 7)
#define UBIK2_USB_FUNC_ADDR            ((volatile unsigned char *)(UBIK2_USBBASE | 0x0))

/*--- R/W, RO	USB Power Management Register	0x4800 3004 ---*/
#define UBIK2_USB_PWR_MGT_ISO_UP                         (1 << 7) 
#define UBIK2_USB_PWR_MGT_USB_RESET                      (1 << 3) 
#define UBIK2_USB_PWR_MGT_UC_RESUME                      (1 << 2) 
#define UBIK2_USB_PWR_MGT_SUSPEND_MD                     (1 << 1) 
#define UBIK2_USB_PWR_MGT_EN_SUSPEND                     (1 << 0) 

#define UBIK2_USB_PWR_MGT              ((volatile unsigned char *)(UBIK2_USBBASE | 0x4))
/*--- RO, W1C	Endpoint Interrupt Status Register	0x4800 3008 ---*/
#define UBIK2_USB_ENP_INT_EP5                            (1 << 5)
#define UBIK2_USB_ENP_INT_EP4                            (1 << 4)
#define UBIK2_USB_ENP_INT_EP3                            (1 << 3)
#define UBIK2_USB_ENP_INT_EP2                            (1 << 2)
#define UBIK2_USB_ENP_INT_EP1                            (1 << 1)
#define UBIK2_USB_ENP_INT_EP0                            (1 << 0)
#define UBIK2_USB_ENP_INT_EP(a)                          (1 << (a))

#define UBIK2_USB_EP_INT	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x8))

/*--- RO, W1C	USB Interrupt Status	0x4800 3018 ---*/

#define UBIK2_USB_INT_RESET                             (1 << 2)    
#define UBIK2_USB_INT_RESUME                            (1 << 1)    
#define UBIK2_USB_INT_SUSPEND                           (1 << 0)    

#define UBIK2_USB_USB_INT	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x18))

/*--- R/W	Endpoint Interrupt Enable	0x4800 301C ---*/
#define UBIK2_USB_ENP_INT_EN_EP5                            (1 << 5)
#define UBIK2_USB_ENP_INT_EN_EP4                            (1 << 4)
#define UBIK2_USB_ENP_INT_EN_EP3                            (1 << 3)
#define UBIK2_USB_ENP_INT_EN_EP2                            (1 << 2)
#define UBIK2_USB_ENP_INT_EN_EP1                            (1 << 1)
#define UBIK2_USB_ENP_INT_EN_EP0                            (1 << 0)
#define UBIK2_USB_ENP_INT_EN_EP(a)                          (1 << (a))

#define UBIK2_USB_ENP_INT_EN	       ((volatile unsigned char *)(UBIK2_USBBASE | 0x1C))

/*--- R/W	USB Interrupt Enable	0x4800 302C ---*/

#define UBIK2_USB_USB_INT_EN_RESET                          (1 << 1)    
#define UBIK2_USB_USB_INT_EN_SUSPEND                        (1 << 0)    

#define UBIK2_USB_USB_INT_EN	       ((volatile unsigned char *)(UBIK2_USBBASE | 0x2C))
/*--- RO	USB Rahmennummer low byte	0x4800 3030 ---*/
#define UBIK2_USB_FRAME_NUM_LOW	       ((volatile unsigned char *)(UBIK2_USBBASE | 0x30))
/*--- RO	USB Rahmennummer high byte	0x4800 3034 ---*/
#define UBIK2_USB_FRAME_NUM_HIGH	   ((volatile unsigned char *)(UBIK2_USBBASE | 0x34))
/*--- R/W	Endpoint Index Register	0x4800 3038 ---*/
#define UBIK2_USB_IDX	               ((volatile unsigned char *)(UBIK2_USBBASE | 0x38))
/*--- R/W	Packetgröße	0x4800 3040 ---*/
/*--- nur Vielfache von 8 möglich ---*/
#define UBIK2_USB_MAXP_8                                    (0 << 0)
#define UBIK2_USB_MAXP_16                                   (1 << 1)
#define UBIK2_USB_MAXP_32                                   (1 << 2)
#define UBIK2_USB_MAXP_64                                   (1 << 3)
#define UBIK2_USB_MAXP_128                                  (1 << 4)

#define UBIK2_USB_MAXP	               ((volatile unsigned char *)(UBIK2_USBBASE | 0x40))

/*--- CSR1_IN Endpoint Statusregister	0x4800 3044 ---*/
/*--- nur EP0 : ---*/ 
#define UBIK2_USB_CSR1_IN_EP0_SERVICED_SETUP_END            (1 << 7) 
#define UBIK2_USB_CSR1_IN_EP0_SERVICED_OUT_PKT_RDY          (1 << 6)
#define UBIK2_USB_CSR1_IN_EP0_SEND_STALL                    (1 << 5)
#define UBIK2_USB_CSR1_IN_EP0_SETUP_END                     (1 << 4)   /*--- ro ---*/
#define UBIK2_USB_CSR1_IN_EP0_DATA_END                      (1 << 3)
#define UBIK2_USB_CSR1_IN_EP0_SENT_STALL                    (1 << 2)
#define UBIK2_USB_CSR1_IN_EP0_IN_PKT_RDY                    (1 << 1)
#define UBIK2_USB_CSR1_IN_EP0_OUT_PKT_RDY                   (1 << 0)   /*--- ro ---*/

/*---  andere EPx :  ---*/ 
#define UBIK2_USB_CSR1_IN_CLR_DATA_TOGGLE                   (1 << 6)
#define UBIK2_USB_CSR1_IN_SENT_STALL                        (1 << 5)
#define UBIK2_USB_CSR1_IN_SEND_STALL                        (1 << 4)
#define UBIK2_USB_CSR1_IN_FIFO_FLUSH                        (1 << 3)
#define UBIK2_USB_CSR1_IN_UNDER_RUN                         (1 << 2)
#define UBIK2_USB_CSR1_IN_FIFO_NOT_EMPTY                    (1 << 1)
#define UBIK2_USB_CSR1_IN_IN_PKT_RDY                        (1 << 0)

#define UBIK2_USB_CSR1_IN	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x44))

/*--- R/W CSR2_IN Endpoint Konfigurationsregister	0x4800 3048 ---*/
#define UBIK2_USB_CSR2_IN_AUTO_SET                            (1 << 7)
#define UBIK2_USB_CSR2_IN_ISO                                 (1 << 6)
#define UBIK2_USB_CSR2_IN_BULK                                (0 << 6)
#define UBIK2_USB_CSR2_IN_MODE_IN                             (1 << 5)
#define UBIK2_USB_CSR2_IN_MODE_OUT                            (0 << 5)
#define UBIK2_USB_CSR2_IN_DMA_MODE                            (1 << 4)

#define UBIK2_USB_CSR2_IN	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x48))

/*--- CSR1_OUT	Endpoint Statusregister	0x4800 3050 ---*/
#define UBIK2_USB_CSR1_OUT_CLR_DATA_TOGGLE                   (1 << 7)
#define UBIK2_USB_CSR1_OUT_SENT_STALL                        (1 << 6)
#define UBIK2_USB_CSR1_OUT_SEND_STALL                        (1 << 5)
#define UBIK2_USB_CSR1_OUT_FIFO_FLUSH                        (1 << 4)
#define UBIK2_USB_CSR1_OUT_DATA_ERROR                        (1 << 3)
#define UBIK2_USB_CSR1_OUT_OVER_RUN                          (1 << 2)
#define UBIK2_USB_CSR1_OUT_FIFO_FULL                         (1 << 1)
#define UBIK2_USB_CSR1_OUT_IN_PKT_RDY                        (1 << 0)

#define UBIK2_USB_CSR1_OUT	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x50))

/*--- R/WCSR2_OUT Endpoint Konfigurationsregister	0x4800 3054 ---*/
#define UBIK2_USB_CSR2_OUT_AUTO_CLR                   (1 << 7)
#define UBIK2_USB_CSR2_OUT_ISO                        (1 << 6)

#define UBIK2_USB_CSR2_OUT	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x54))

/*--- RO		0x4800 3058 ---*/
#define UBIK2_USB_FIFO_OUTWCNT1	       ((volatile unsigned char *)(UBIK2_USBBASE | 0x58))
/*--- RO		0x4800 305C ---*/
#define UBIK2_USB_FIFO_OUTWCNT2	       ((volatile unsigned char *)(UBIK2_USBBASE | 0x5C))
/*--- R/W	Endpoint 0 FIFO	0x4800 3080 ---*/
#define UBIK2_USB_EP_FIFO0	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x80))
/*--- R/W	Endpoint 1 FIFO	0x4800 3084 ---*/
#define UBIK2_USB_EP_FIFO1	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x84))
/*--- R/W	Endpoint 2 FIFO	0x4800 3088 ---*/
#define UBIK2_USB_EP_FIFO2	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x88))
/*--- R/W	Endpoint 3 FIFO	0x4800 308C ---*/
#define UBIK2_USB_EP_FIFO3	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x8C))
/*--- R/W	Endpoint 4 FIFO	0x4800 3090 ---*/
#define UBIK2_USB_EP_FIFO4	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x90))
/*--- R/W	Endpoint 5 FIFO	0x4800 3094 ---*/
#define UBIK2_USB_EP_FIFO5	           ((volatile unsigned char *)(UBIK2_USBBASE | 0x94))
#define UBIK2_USB_EP_FIFO(Endpoint)    ((volatile unsigned char *)(UBIK2_USBBASE | 0x80 | ((Endpoint) << 2)))

#define UBIK2_USB_DMA_EP_FIFO1         ((UBIK2_USBBASE | 0x3884))
#define UBIK2_USB_DMA_EP_FIFO2         ((UBIK2_USBBASE | 0x3888))
#define UBIK2_USB_DMA_EP_FIFO3         ((UBIK2_USBBASE | 0x388C))
#define UBIK2_USB_DMA_EP_FIFO4         ((UBIK2_USBBASE | 0x3890))
#define UBIK2_USB_DMA_EP_FIFO5         ((UBIK2_USBBASE | 0x3894))

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
   Achtung! - oberen 3 Bytes ausmaskieren !!!
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_usb{
    volatile unsigned int FUNC_ADDR;
    volatile unsigned int PWR_MGT;
    volatile unsigned int EP_INT;
    volatile unsigned int Reserved1[3];
    volatile unsigned int USB_INT;
    volatile unsigned int ENP_INT_EN;
    volatile unsigned int Reserved2[3];
    volatile unsigned int USB_INT_EN;
    volatile unsigned int FRAME_NUM_LOW;
    volatile unsigned int FRAME_NUM_HIGH;
    volatile unsigned int IDX;
    volatile unsigned int Reserved3;
    volatile unsigned int MAXP;
    volatile unsigned int CSR1_IN;
    volatile unsigned int CSR2_IN;
    volatile unsigned int Reserved4;
    volatile unsigned int CSR1_OUT;
    volatile unsigned int CSR2_OUT;
    volatile unsigned int FIFO_OUTWCNT1;
    volatile unsigned int FIFO_OUTWCNT2;
    volatile unsigned int Reserverd5[8];
    volatile unsigned int EP_FIFO0;
    volatile unsigned int EP_FIFO1;
    volatile unsigned int EP_FIFO2;
    volatile unsigned int EP_FIFO3;
    volatile unsigned int EP_FIFO4;
    volatile unsigned int EP_FIFO5;
};

/*-------------------------------------------------------------------------------------*\
 * Bluetooth-Part
\*-------------------------------------------------------------------------------------*/
#define UBIK2_BT_BASE        (UBIK2_SFRBASE | 0x4000)
#define RB_REGISTER_BASE     UBIK2_BT_BASE
#define RB_DPRAM_BASE        (RB_REGISTER_BASE + 0x400)
#define RB_CONFIG_BASE       (RB_REGISTER_BASE + 0x800)
/* see also realb.h */

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_bluetooth {
    volatile unsigned int INTSTAT;          /*--- RO  0x4800 4000 ---*/
    volatile unsigned int INTRAWSTAT;       /*--- RO  0x4800 4004 ---*/
    volatile unsigned int INTEN;            /*--- R/W 0x4800 4008 ---*/
    volatile unsigned int INTRST;           /*--- WO  0x4800 400C ---*/
    volatile unsigned int BSTIM;            /*--- R/W 0x4800 4010 ---*/
    volatile unsigned int BSTIMWD;          /*--- WO  0x4800 4014 ---*/
    volatile unsigned int BSTIMEN;          /*--- WO  0x4800 4018 ---*/
    unsigned int Reserverd1;                /*---     0x4800 401C ---*/
    volatile unsigned int BSTIMMOD;         /*--- R/W 0x4800 4020 ---*/
    volatile unsigned int BSTIMDIV;         /*--- R/W 0x4800 4024 ---*/
    unsigned int Reserverd2[54];            /*---     0x4800 4028 - 0x4800 40FC ---*/
    volatile unsigned int RXCFG;            /*--- R/W 0x4800 4100 ---*/
    volatile unsigned int RXINIT;           /*--- WO  0x4800 4104 ---*/
    volatile unsigned int RXTRIGSTART;      /*--- WO  0x4800 4108 ---*/
    volatile unsigned int RXTRIGEND;        /*--- WO  0x4800 410C ---*/
    volatile unsigned int RXTRIGTIM;        /*--- RO  0x4800 4110 ---*/
    unsigned int Reserverd3[3];             /*---     0x4800 411C ---*/
    volatile unsigned int RXCWORDL;         /*--- WO  0x4800 4120 ---*/
    volatile unsigned int RXCWORDH;         /*--- WO  0x4800 4124 ---*/
    volatile unsigned int RXCORTHR;         /*--- WO  0x4800 4128 ---*/
    volatile unsigned int RXBIT;            /*--- RO  0x4800 412C ---*/
    volatile unsigned int RXBITERR;         /*--- RO  0x4800 4130 ---*/
    unsigned int Reserverd4[51];            /*---     0x4800 4034 - 0x4800 41FC ---*/
    volatile unsigned int TXCFG;            /*--- R/W 0x4800 4200 ---*/
    volatile unsigned int TXINIT;           /*--- WO  0x4800 4204 ---*/
    volatile unsigned int TXTRIGTIM;        /*--- WO  0x4800 4208 ---*/
    volatile unsigned int TXRMPTIM;         /*--- WO  0x4800 420C ---*/
    unsigned int Reserverd5[60];            /*---     0x4800 4210 - 0x4800 42FC ---*/
    volatile unsigned int HPCFGTRIGTIM[6];  /*--- WO  0x4800 4300 - 4314 ---*/
    unsigned int Reserverd6[2];             /*--- WO  0x4800 4318 - 0x4800 431C ---*/
    volatile unsigned int HPCFGCNT[6];      /*--- R/W, WO 0x4800 4320 - 4334 ---*/
    unsigned int Reserverd7[2];             /*---     0x4800 4338 - 0x4800 433C ---*/
    volatile unsigned int HPTNGCAL;         /*--- WO  0x4800 4340 ---*/
    volatile unsigned int HPSTRBRST;        /*--- WO  0x4800 4344 ---*/
    unsigned int Reserverd8[6];             /*---     0x4800 4348 - 0x4800 435C ---*/
    volatile unsigned int SWR;              /*--- WO  0x4800 4360 ---*/
    volatile unsigned int SRD;              /*--- WO, RO 0x4800 4364 ---*/
    unsigned int Reserverd9[37];            /*---     0x4800 4364 - 0x4800 43F8 ---*/
    volatile unsigned int VIN;              /*--- RO  0x4800 43FC ---*/
    volatile unsigned int RXPAYDATA;        /*--- RO  0x4800 4400 ---*/
    unsigned int ReserverdA[87];            /*---     0x4800 4404 - 0x4800 455C ---*/
    volatile unsigned int RXPAYHDDATA;      /*--- RO  0x4800 4560 ---*/
    unsigned int ReserverdB;                /*---     0x4800 4564 ---*/
    volatile unsigned int RXHDDATA;         /*--- RO  0x4800 4568 ---*/
    unsigned int ReserverdC;                /*---     0x4800 456C ---*/
    volatile unsigned int RXVCDATA;         /*--- RO  0x4800 4570 ---*/
    unsigned int ReserverdD[3];             /*---     0x4800 4574 - 0x4800 457C ---*/
    volatile unsigned int RXCLK;            /*--- WO  0x4800 4580 ---*/
    unsigned int ReserverdE[7];             /*---     0x4800 4584 - 0x4800 450C ---*/
    volatile unsigned int HPCFGDATA[6][4];  /*--- R/W 0x4800 45A0 - 45F0 ---*/
    volatile unsigned int TXPAYDATA;        /*--- WO  0x4800 4600 ---*/
    unsigned int ReserverdF[87];            /*---     0x4800 4604 - 0x4800 475C ---*/
    volatile unsigned int TXPAYHDDATA;      /*--- WO  0x4800 4760 ---*/
    unsigned int ReserverdG;                /*---     0x4800 4764 ---*/
    volatile unsigned int TXHDDATA;         /*--- WO  0x4800 4768 ---*/
    unsigned int ReserverdH;                /*---     0x4800 476C ---*/
    volatile unsigned int TXVCDATA;         /*--- WO  0x4800 4770 ---*/
    unsigned int ReserverdI[3];             /*---     0x4800 4774 - 0x4800 477C ---*/
    volatile unsigned int TXCLK;            /*--- WO  0x4800 4780 ---*/
    unsigned int ReserverdJ[3];             /*---     0x4800 4784 - 0x4800 478C ---*/
    volatile unsigned int TXSYNCWD;         /*--- WO  0x4800 4790 ---*/
    unsigned int ReserverdK[3];             /*---     0x4800 4794 - 0x4800 470C ---*/
    volatile unsigned int CPTKEY;           /*--- WO  0x4800 47A0 ---*/
    unsigned int ReserverdL[3];             /*---     0x4800 47A4 - 0x4800 47AC ---*/
    volatile unsigned int CPTDEVADDR;       /*--- WO  0x4800 47B0 ---*/
    unsigned int ReserverdM[19];            /*---     0x4800 47B4 - 0x4800 47FC ---*/
    volatile unsigned int BBCFG;            /*--- R/W 0x4800 4800 ---*/
};

#if defined(UBIK2_DECLARE_CONST)
/*--- 0x48002000 ---*/
struct _ubik2_ioarea_sport *const ubik2_ioarea_sport                       = (struct _ubik2_ioarea_sport *const)UBIK2_SPORT_BASE;
/*--- 0x48003000 ---*/
struct _ubik2_ioarea_usb *const ubik2_ioarea_usb                           = (struct _ubik2_ioarea_usb *const)  UBIK2_USBBASE;
/*--- 0x48004000 ---*/
struct _ubik2_ioarea_bluetooth *const ubik2_ioarea_bluetooth               = (struct _ubik2_ioarea_bluetooth *const)UBIK2_BT_BASE;
/*--- 0x48005000 ---*/
struct _ubik2_ioarea_bchan *const ubik2_ioarea_bchan                       = (struct _ubik2_ioarea_bchan *const)UBIK2_ISDN_FIFO_BASE;
/*--- 0x48006000 ---*/
struct _ubik2_ioarea_isdn *const ubik2_ioarea_isdn                         = (struct _ubik2_ioarea_isdn *const) UBIK2_ISDN_REG_BASE;
#else/*--- #if defined(UBIK2_DECLARE_CONST) ---*/
extern struct _ubik2_ioarea_sport *const ubik2_ioarea_sport;
extern struct _ubik2_ioarea_usb *const ubik2_ioarea_usb;
extern struct _ubik2_ioarea_bluetooth *const ubik2_ioarea_bluetooth;
extern struct _ubik2_ioarea_bchan *const ubik2_ioarea_bchan;
extern struct _ubik2_ioarea_isdn *const ubik2_ioarea_isdn;
#endif/*--- #else ---*//*--- #if defined(UBIK2_DECLARE_CONST) ---*/

#endif
