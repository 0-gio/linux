/*	
 *	re8686_rtl9602c.h
*/
#ifndef _RE8686_RTL9602C_H_
#define _RE8686_RTL9602C_H_
#include <linux/netdevice.h>

#define GMAC_SPIN_LOCK_TYPE	1
#if GMAC_SPIN_LOCK_TYPE==1 /* for VoIP test */
#define GMAC_SPIN_LOCK(lock)	spin_lock_bh(lock)
#define GMAC_SPIN_UNLOCK(lock)	spin_unlock_bh(lock)
#else
#define GMAC_SPIN_LOCK(lock)	unsigned long flags;spin_lock_irqsave(lock, flags)
#define GMAC_SPIN_UNLOCK(lock)	spin_unlock_irqrestore(lock, flags)
#endif

#define RX_MRING_INT_SPLIT
//#undef RX_MRING_INT_SPLIT

#define RX_NAPI_MODE // otherwise interrupt mode
//#undef RX_NAPI_MODE

#ifdef RX_NAPI_MODE
#define RX_NAPI_MODE_DEBUG
#undef RX_NAPI_MODE_DEBUG
#endif

#define ADDR_OFFSET 0x0010

enum {
	GMAC_OFF = 0,
	GMAC_ON = 1
};
enum {
	GMAC_FALSE = 0,
	GMAC_TRUE = 1
};

#define CONFIG_RG_JUMBO_FRAME 1
//#define RTL0371
//#define GMAC_FPGA

#ifdef CONFIG_RG_JUMBO_FRAME
#define RE8686_ETH_DATA_LEN 10000
#endif

#define CPU_PORT 				3		// IA
#define LAN_PORT1				0
#define LAN_PORT2				1
#define WAN_PORT 				2

#define VPORT_CPU_TAG	0
#define VPORT_VLAN_TAG	1
#define ETH_WAN_PORT 3//in virtual view
#define SW_PORT_NUM 7
#define VDSL_PORT 7

#define LAN_PORT1 0 
#define LAN_PORT2 1 
#define APOLLO_PON_PORT 2 
#define CPU_PORT 3

#define IS_LAN_PORT(port)	(port==LAN_PORT1||port==LAN_PORT2)
#define IS_PON_PORT(port)	(port==APOLLO_PON_PORT)

#define ETHBASE	0xB8012000	//internal phy

#define RTL_W32(reg, value)			(*(volatile u32*)(ETHBASE+reg)) = (u32)value
#define RTL_W16(reg, value)			(*(volatile u16*)(ETHBASE+reg)) = (u16)value
#define RTL_W8(reg, value)			(*(volatile u8*)(ETHBASE+reg)) = (u8)value
#define RTL_R32(reg)				(*(volatile u32*)(ETHBASE+reg))
#define RTL_R16(reg)				(*(volatile u16*)(ETHBASE+reg))
#define RTL_R8(reg)					(*(volatile u8*)(ETHBASE+reg))

//for alignment issue
#define READWD(addr) ((unsigned char *)addr)[0]<<24 | ((unsigned char *)addr)[1]<<16 | ((unsigned char *)addr)[2]<<8 | ((unsigned char *)addr)[3]
#define READHWD(addr) ((unsigned char *)addr)[0]<<8 | ((unsigned char *)addr)[1]

//#define RE8670_TX_RING_SIZE 64

#if defined(CONFIG_RTL_8812_SUPPORT)
#define TX_EACH_RING_SIZE       1024
#define RX_EACH_RING_SIZE       1024
#else
#ifdef CONFIG_RTL865X_ETH_PRIV_SKB_ADV
#define TX_EACH_RING_SIZE       1024
#define RX_EACH_RING_SIZE       1024
#else
#define TX_EACH_RING_SIZE       1024
#define RX_EACH_RING_SIZE       1024
#endif
#endif


//plz use the order of 2, set size 0 to no use ring

#define RE8670_RX_RING1_SIZE RX_EACH_RING_SIZE
#define RE8670_RX_RING2_SIZE 256
#define RE8670_RX_RING3_SIZE 256
#ifdef CONFIG_DUALBAND_CONCURRENT
#define RE8670_RX_RING4_SIZE 0
#define RE8670_RX_RING5_SIZE 0
#define RE8670_RX_RING6_SIZE 0
#else
#define RE8670_RX_RING4_SIZE 64
#define RE8670_RX_RING5_SIZE 64
#define RE8670_RX_RING6_SIZE 64
#endif

//plz use the order of 2, set size 0 to no use ring
#define RE8670_TX_RING1_SIZE TX_EACH_RING_SIZE
#ifdef CONFIG_DUALBAND_CONCURRENT
#define RE8670_TX_RING2_SIZE 0
#define RE8670_TX_RING3_SIZE 64
#define RE8670_TX_RING4_SIZE 0
#define RE8670_TX_RING5_SIZE 64
#else
#define RE8670_TX_RING2_SIZE 64
#define RE8670_TX_RING3_SIZE 64
#define RE8670_TX_RING4_SIZE 64
#define RE8670_TX_RING5_SIZE 64
#endif

//total ring size
#define RE8670_RX_RING_SIZE \
RE8670_RX_RING1_SIZE+	\
RE8670_RX_RING2_SIZE+	\
RE8670_RX_RING3_SIZE+	\
RE8670_RX_RING4_SIZE+	\
RE8670_RX_RING5_SIZE+	\
RE8670_RX_RING6_SIZE

#define MAX_RXRING_NUM 6
#define MAX_TXRING_NUM 5

#ifdef RX_NAPI_MODE
#define GMAC_RX_NAPI_BUDGET	64
#endif

#define RDU6 (1 << 15)
#define RDU5 (1 << 14)
#define RDU4 (1 << 13)
#define RDU3 (1 << 12)
#define RDU2 (1 << 11)
#define RDU	(1 << 5)

#define RX_MULTIRING_BITMAP ((RE8670_RX_RING1_SIZE? 1: 0) \
							| (RE8670_RX_RING2_SIZE? 1<<1 : 0) \
							| (RE8670_RX_RING3_SIZE? 1<<2 : 0) \
							| (RE8670_RX_RING4_SIZE? 1<<3 : 0) \
							| (RE8670_RX_RING5_SIZE? 1<<4 : 0) \
							| (RE8670_RX_RING6_SIZE? 1<<5 : 0))

#define RX_RDU_CHECK(x) (((x&(RDU2|RDU3|RDU4|RDU5|RDU6))>>11<<1)|(((x&RDU)>>5)&1))

#define TX_MULTIRING_BITMAP ((RE8670_TX_RING1_SIZE? 1 : 0) | (RE8670_TX_RING2_SIZE? 1<<1 : 0) | (RE8670_TX_RING3_SIZE? 1<<2 : 0) | (RE8670_TX_RING4_SIZE? 1<<3 : 0) | (RE8670_TX_RING5_SIZE? 1<<4 : 0))
#define RX_ONLY_RING1 ((RX_MULTIRING_BITMAP == 1)? 1 : 0)
#define RX_NOT_ONLY_RING1 ((RX_MULTIRING_BITMAP == 1)? 0 : 1)

#ifdef CONFIG_REALTEK_HW_LSO
#define MODE_PURE_SW 1
#define MODE_SG_GSO 3
#define MODE_HW_LSO 4
#define MODE_HW_LSO_SG 5

#define RE8670_HW_LSO_FS_TX_STUCK_LEN		102
#define RE8670_HW_LSO_FS_TX_STUCK_LEN_1		66

//#define GMAC_MODE MODE_PURE_SW //Choise Mode Here!!
//#define GMAC_MODE MODE_SG_GSO
#define GMAC_MODE MODE_HW_LSO_SG //Choise Mode Here!!

#define NIC_DESC_ACCELERATE_FOR_SG //tysu: many pages which have the continuious address are using the same descriptor, for accelerating.
//#undef NIC_DESC_ACCELERATE_FOR_SG

#if	GMAC_MODE==MODE_PURE_SW
#undef HW_CHECKSUM_OFFLOAD //tysu: for hardware checksum offload.
#undef LINUX_LSO_ENABLE //tysu: enable new version kernel lso(sw & hw LSO are required)
#undef LINUX_SG_ENABLE //tysu: enable kernel SG.
#undef HW_LSO_ENABLE //tysu: enable hw lso (new or old kernel are required)
#elif GMAC_MODE==MODE_SG_GSO
#undef HW_LSO_ENABLE
#define HW_CHECKSUM_OFFLOAD
#define LINUX_LSO_ENABLE
#define LINUX_SG_ENABLE
#elif GMAC_MODE==MODE_HW_LSO
#define HW_LSO_ENABLE
#define HW_CHECKSUM_OFFLOAD
#define LINUX_LSO_ENABLE
#undef LINUX_SG_ENABLE
#elif GMAC_MODE==MODE_HW_LSO_SG
#define HW_LSO_ENABLE
#define HW_CHECKSUM_OFFLOAD
#define LINUX_LSO_ENABLE
#define LINUX_SG_ENABLE
#endif

/* hardware minimum and maximum for a single frame's data payload */
#define CP_MIN_MTU		60	/* TODO: allow lower, but pad */

#ifdef HW_LSO_ENABLE
#define CP_LS_MTU		1500  //for LSO
#endif
#endif

#define RE8670_HW_LSO_FS_TX_STUCK_LEN		102
#define RE8670_HW_LSO_FS_TX_STUCK_LEN_1		66

#define RE8670_MAX_ETH_FRAME_SIZE			1700
#define RE8670_MAX_ETH_JUMBO_FRAME_SIZE		8000

#define SKB_BUF_SIZE  1600

#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
#define RTL8686_Switch_Mode_Normal		0x00
#define RTL8686_Switch_Mode_Trap2Cpu	0x01
#endif
#endif

//#define PKT_BUF_SZ		1536	/* Size of each temporary Rx buffer.*/
#ifndef CONFIG_RTL865X_ETH_PRIV_SKB_ADV
#define RX_OFFSET		2	//move to re_privskb_adv.h
#endif

/* The following settings are log_2(bytes)-4:  0 == 16 bytes .. 6==1024, 7==end of packet. */
/* Time in jiffies before concluding the transmitter is hung. */
#define TX_TIMEOUT		(3*HZ)
/* hardware minimum and maximum for a single frame's data payload */
#define CP_MIN_MTU		60	/* TODO: allow lower, but pad */
#define CP_MAX_MTU		4096

#define CMD_CONFIG 0xc059f130//0x4049E130// pkt timer = 15 => 4pkt trigger int
#define CMD1_CONFIG 0x30000000   //desc format ==> apollo type, not support multiple ring

/* Macros for Tx/Rx info set/get */
#define GMAC_RXINFO_OWN(x)                  (((struct rx_info *)x)->opts1.bit.own)
#define GMAC_RXINFO_EOR(x)                  (((struct rx_info *)x)->opts1.bit.eor)
#define GMAC_RXINFO_FS(x)                   (((struct rx_info *)x)->opts1.bit.fs)
#define GMAC_RXINFO_LS(x)                   (((struct rx_info *)x)->opts1.bit.ls)
#define GMAC_RXINFO_CRCERR(x)               (((struct rx_info *)x)->opts1.bit.crcerr)
#define GMAC_RXINFO_IPV4CSF(x)              (((struct rx_info *)x)->opts1.bit.ipv4csf)
#define GMAC_RXINFO_PPPOETAG(x)             (((struct rx_info *)x)->opts1.bit.pppoetag)
#define GMAC_RXINFO_RWT(x)                  (((struct rx_info *)x)->opts1.bit.rwt)
#define GMAC_RXINFO_PKTTYPE(x)              (((struct rx_info *)x)->opts1.bit.pkttype)
#define GMAC_RXINFO_L3ROUTING(x)            (((struct rx_info *)x)->opts1.bit.l3routing)
#define GMAC_RXINFO_ORIGFORMAT(x)           (((struct rx_info *)x)->opts1.bit.origformat)
#define GMAC_RXINFO_PCTRL(x)                (((struct rx_info *)x)->opts1.bit.pctrl)
#define GMAC_RXINFO_DATA_LENGTH(x)          (((struct rx_info *)x)->opts1.bit.data_length)

#define GMAC_RXINFO_CPUTAG(x)               (((struct rx_info *)x)->opts2.bit.cputag)
#define GMAC_RXINFO_PTP_EXIST(x)            (((struct rx_info *)x)->opts2.bit.ptp_in_cpu_tag_exist)
#define GMAC_RXINFO_SVLAN_EXIST(x)          (((struct rx_info *)x)->opts2.bit.svlan_tag_exist)
#define GMAC_RXINFO_PON_STREAM_ID(x)        (((struct rx_info *)x)->opts2.bit.pon_stream_id)
#define GMAC_RXINFO_CTAGVA(x)               (((struct rx_info *)x)->opts2.bit.ctagva)
#define GMAC_RXINFO_CVLAN_TAG(x)            (((struct rx_info *)x)->opts2.bit.cvlan_tag)

#define GMAC_RXINFO_SRC_PORT_NUM(x)         (((struct rx_info *)x)->opts3.bit.src_port_num)
#define GMAC_RXINFO_DST_PORT_MASK(x)        (((struct rx_info *)x)->opts3.bit.dst_port_mask)
#define GMAC_RXINFO_REASON(x)               (((struct rx_info *)x)->opts3.bit.reason)
#define GMAC_RXINFO_INTERNAL_PRIORITY(x)    (((struct rx_info *)x)->opts3.bit.internal_priority)
#define GMAC_RXINFO_EXT_PORT_TTL_1(x)       (((struct rx_info *)x)->opts3.bit.ext_port_ttl_1)

#define GMAC_TXINFO_OWN(x)                  (((struct tx_info *)x)->opts1.bit.own)
#define GMAC_TXINFO_EOR(x)                  (((struct tx_info *)x)->opts1.bit.eor)
#define GMAC_TXINFO_FS(x)                   (((struct tx_info *)x)->opts1.bit.fs)
#define GMAC_TXINFO_LS(x)                   (((struct tx_info *)x)->opts1.bit.ls)
#define GMAC_TXINFO_IPCS(x)                 (((struct tx_info *)x)->opts1.bit.ipcs)
#define GMAC_TXINFO_L4CS(x)                 (((struct tx_info *)x)->opts1.bit.l4cs)
#define GMAC_TXINFO_KEEP(x)                 (((struct tx_info *)x)->opts1.bit.keep)
#define GMAC_TXINFO_BLU(x)                  (((struct tx_info *)x)->opts1.bit.blu)
#define GMAC_TXINFO_CRC(x)                  (((struct tx_info *)x)->opts1.bit.crc)
#define GMAC_TXINFO_VSEL(x)                 (((struct tx_info *)x)->opts1.bit.vsel)
#define GMAC_TXINFO_DISLRN(x)               (((struct tx_info *)x)->opts1.bit.dislrn)
#define GMAC_TXINFO_CPUTAG_IPCS(x)          (((struct tx_info *)x)->opts1.bit.cputag_ipcs)
#define GMAC_TXINFO_CPUTAG_L4CS(x)          (((struct tx_info *)x)->opts1.bit.cputag_l4cs)
#define GMAC_TXINFO_CPUTAG_PSEL(x)          (((struct tx_info *)x)->opts1.bit.cputag_psel)
#define GMAC_TXINFO_DATA_LENGTH(x)          (((struct tx_info *)x)->opts1.bit.data_length)

#define GMAC_TXINFO_CPUTAG(x)               (((struct tx_info *)x)->opts2.bit.cputag)
#define GMAC_TXINFO_ASPRI(x)                (((struct tx_info *)x)->opts2.bit.aspri)
#define GMAC_TXINFO_CPUTAG_PRI(x)           (((struct tx_info *)x)->opts2.bit.cputag_pri)
#define GMAC_TXINFO_TX_VLAN_ACTION(x)       (((struct tx_info *)x)->opts2.bit.tx_vlan_action)
#define GMAC_TXINFO_TX_PPPOE_ACTION(x)      (((struct tx_info *)x)->opts2.bit.tx_pppoe_action)
#define GMAC_TXINFO_TX_PPPOE_IDX(x)         (((struct tx_info *)x)->opts2.bit.tx_pppoe_idx)
#define GMAC_TXINFO_EFID(x)                 (((struct tx_info *)x)->opts2.bit.efid)
#define GMAC_TXINFO_ENHANCE_FID(x)          (((struct tx_info *)x)->opts2.bit.enhance_fid)
#define GMAC_TXINFO_VIDL(x)                 (((struct tx_info *)x)->opts2.bit.vidl)
#define GMAC_TXINFO_PRIO(x)                 (((struct tx_info *)x)->opts2.bit.prio)
#define GMAC_TXINFO_CFI(x)                  (((struct tx_info *)x)->opts2.bit.cfi)
#define GMAC_TXINFO_VIDH(x)                 (((struct tx_info *)x)->opts2.bit.vidh)

#define GMAC_TXINFO_EXTSPA(x)               (((struct tx_info *)x)->opts3.bit.extspa)
#define GMAC_TXINFO_TX_PMASK(x)             (((struct tx_info *)x)->opts3.bit.tx_portmask)
#define GMAC_TXINFO_TX_DST_STREAM_ID(x)     (((struct tx_info *)x)->opts3.bit.tx_dst_stream_id)
#define GMAC_TXINFO_SB(x)                   (((struct tx_info *)x)->opts3.bit.sb)
#define GMAC_TXINFO_L34_KEEP(x)             (((struct tx_info *)x)->opts3.bit.l34_keep)
#define GMAC_TXINFO_PTP(x)                  (((struct tx_info *)x)->opts3.bit.ptp)

//#define RE8670_MAX_ALLOC_RXSKB_NUM 3072
#define RE8670_MAX_ALLOC_RXSKB_NUM 5120


#define RE8670_MAX_ALLOC_MC_NUM (RE8670_MAX_ALLOC_RXSKB_NUM-200)
#define RE8670_MAX_ALLOC_BC_NUM (RE8670_MAX_ALLOC_RXSKB_NUM-100)

#if defined(CONFIG_DUALBAND_CONCURRENT)
#define SKB_BUF_SIZE  1800
#else
#define SKB_BUF_SIZE  1600
#endif

#ifdef CONFIG_RG_JUMBO_FRAME
#define JUMBO_SKB_BUF_SIZE	(13312+2)		//IXIA max packet size.
#endif

enum PHY_REGS{
	FORCE_TX = 1<<7,
	RXFCE= 1<<6,
	TXFCE= 1<<5,
	SP1000= 1<<4,
	SP10= 1<<3,
	LINK=1<<2,
	TXPF=1<<1,
	RXPF=1<<0,
};

enum RE8670_STATUS_REGS
{
	/*TX/RX share */
	DescOwn		= (1 << 31), /* Descriptor is owned by NIC */
	RingEnd		= (1 << 30), /* End of descriptor ring */
	FirstFrag		= (1 << 29), /* First segment of a packet */
	LastFrag		= (1 << 28), /* Final segment of a packet */

	/*Tx descriptor opt1*/
	IPCS		= (1 << 27),
	L4CS		= (1 << 26),
	KEEP		= (1 << 25),
	BLU			= (1 << 24),
	TxCRC		= (1 << 23),
	VSEL		= (1 << 22),
	DisLrn		= (1 << 21),
	CPUTag_ipcs 	= (1 << 20),
	CPUTag_l4cs	= (1 << 19),

	/*Tx descriptor opt2*/
	CPUTag		= (1 << 31),
	aspri		= (1 << 30),
	CPRI		= (1 << 27),
	TxVLAN_int	= (0 << 25),  //intact
	TxVLAN_ins	= (1 << 25),  //insert
	TxVLAN_rm	= (2 << 25),  //remove
	TxVLAN_re	= (3 << 25),  //remark
	//TxPPPoEAct	= (1 << 23),
	TxPPPoEAct	= 23,
	//TxPPPoEIdx	= (1 << 20),
	TxPPPoEIdx	= 20,
	Efid			= (1 << 19),
	//Enhan_Fid	= (1 << 16),
	Enhan_Fid 	= 16,
	/*Tx descriptor opt3*/
	SrcExtPort	= 29,
	TxDesPortM	= 23,
	TxDesStrID 	= 16,
	TxDesVCM	= 0,
	/*Tx descriptor opt4*/
	/*Rx descriptor  opt1*/
	CRCErr	= (1 << 27),
	IPV4CSF		= (1 << 26),
	L4CSF		= (1 << 25),
	RCDF		= (1 << 24),
	IP_FRAG		= (1 << 23),
	PPPoE_tag	= (1 << 22),
	RWT			= (1 << 21),
	PktType		= (1 << 17),
	RxProtoIP	= 1,
	RxProtoPPTP	= 2,
	RxProtoICMP	= 3,
	RxProtoIGMP	= 4,
	RxProtoTCP	= 5,   
	RxProtoUDP	= 6,
	RxProtoIPv6	= 7,
	RxProtoICMPv6	= 8,
	RxProtoTCPv6	= 9,
	RxProtoUDPv6	= 10,
	L3route		= (1 << 16),
	OrigFormat	= (1 << 15),
	PCTRL		= (1 << 14),
	/*Rx descriptor opt2*/
	PTPinCPU	= (1 << 30),
	SVlanTag		= (1 << 29),
	/*Rx descriptor opt3*/
	SrcPort		= (1 << 27),
	DesPortM	= (1 << 21),
	Reason		= (1 << 13),
	IntPriority	= (1 << 10),
	ExtPortTTL	= (1 << 5),
};

enum RE8670_THRESHOLD_REGS{
	//shlee	THVAL		= 2,
	TH_ON_VAL = 0x10,	//shlee flow control assert threshold: available desc <= 16
	TH_OFF_VAL= 0x30,	//shlee flow control de-assert threshold : available desc>=48
	//	RINGSIZE	= 0x0f,	//shlee 	2,
	LOOPBACK	= (0x3 << 8),
	AcceptErr	= 0x20,	     /* Accept packets with CRC errors */
	AcceptRunt	= 0x10,	     /* Accept runt (<64 bytes) packets */
	AcceptBroadcast	= 0x08,	     /* Accept broadcast packets */
	AcceptMulticast	= 0x04,	     /* Accept multicast packets */
	AcceptMyPhys	= 0x02,	     /* Accept pkts with our MAC as dest */
	AcceptAllPhys	= 0x01,	     /* Accept all pkts w/ physical dest */
	AcceptAll = AcceptBroadcast | AcceptMulticast | AcceptMyPhys |  AcceptAllPhys | AcceptErr | AcceptRunt,
	AcceptNoBroad = AcceptMulticast |AcceptMyPhys |  AcceptAllPhys | AcceptErr | AcceptRunt,
	AcceptNoMulti =  AcceptMyPhys |  AcceptAllPhys | AcceptErr | AcceptRunt,
	NoErrAccept = AcceptBroadcast | AcceptMulticast | AcceptMyPhys,
	NoErrPromiscAccept = AcceptBroadcast | AcceptMulticast | AcceptMyPhys |  AcceptAllPhys,
};

enum RE8670_ISR_REGS{
	SW_INT 		= (1 <<10),
	TDU	= (1 << 9),
	LINK_CHG	= (1 <<	8),
	TER		= (1 << 7),
	TOK		= (1 << 6),
	RER_OVF	=(1 << 4),
	RER_RUNT	=(1 << 2),
	RX_OK		= (1 << 0),
	RDU_ALL = (RDU | RDU2 | RDU3 | RDU4 | RDU5 | RDU6),
	RX_ALL = (
		RX_OK | RER_RUNT | RER_OVF |
		((RX_MULTIRING_BITMAP & 1) ? RDU : 0) |
		(RX_MULTIRING_BITMAP >> 1) << 11
	),
};

enum RTL8672GMAC_CPUtag_Control
{
	CTEN_RX     = (1<<31),
	CT_TSIZE	= 27,
	CT_DSLRN	= (1 << 24),
	CT_NORMK	= (1 << 23),
	CT_ASPRI	= (1 << 22),
	CT_APPLO	= (6 << 18),
    CT_APPLO_FE	= (7 << 18),
	CT_8681	= (5 << 18),
	CT_8370S    = (4 <<18),
	CT_8307S	= (3 << 18),
	CT_8306S    = (2<<18),
	CT_8368S    = (1<<18),

	CT_RSIZE_H = 25,
	CT_RSIZE_L = 16,
	CTPM_8306   = (0xf0 << 8),
	CTPM_8368   = (0xe0 << 8),
	CTPM_8370   = (0xff << 8),
	CTPM_8307   = (0xff << 8),
	CTPV_8306   = 0x90,
	CTPV_8368   = 0xa0,
	CTPV_8370   = 0x04,
	CTPV_8307	  = 0x04,
};

enum RTL8672GMAC_CPUtag1_Control
{
	CT1_SID     = (64<<8)

};

enum RTL8672GMAC_PG_REG
{
	EN_PGLBK     = (1<<15),
	DATA_SEL     = (1<<14),
	LEN_SEL      = (1<<11),
	NUM_SEL      = (1<<10),
};


typedef enum
{
	FLAG_WRITE		= (1<<31),
	FLAG_READ		= (0<<31),

	MII_PHY_ADDR_SHIFT	= 26, 
	MII_REG_ADDR_SHIFT	= 16,
	MII_DATA_SHIFT		= 0,
}MIIAR_MASK;

enum {
	/* NIC register offsets */
	IDR0 = 0,			/* Ethernet ID */
	IDR1 = 0x1,			/* Ethernet ID */
	IDR2 = 0x2,			/* Ethernet ID */
	IDR3 = 0x3,			/* Ethernet ID */
	IDR4 = 0x4,			/* Ethernet ID */
	IDR5 = 0x5,			/* Ethernet ID */
	MAR0 = 0x8,			/* Multicast register */
	MAR1 = 0x9,
	MAR2 = 0xa,
	MAR3 = 0xb,
	MAR4 = 0xc,
	MAR5 = 0xd,
	MAR6 = 0xe,
	MAR7 = 0xf,
	TXOKCNT=0x10,
	RXOKCNT=0x12,
	TXERR = 0x14,
	RXERRR = 0x16,
	MISSPKT = 0x18,
	FAE=0x1A,
	TX1COL = 0x1c,
	TXMCOL=0x1e,
	RXOKPHY=0x20,
	RXOKBRD=0x22,
	RXOKMUL=0x24,
	TXABT=0x26,
	TXUNDRN=0x28,
	RDUMISSPKT=0x2a,
	TRSR=0x34,
	COM_REG=0x38,
	CMD=0x3B,
	IMR=0x3C,
	ISR=0x3E,
	TCR=0x40,
	RCR=0x44,
	CPUtagCR=0x48,
	CONFIG_REG=0x4C,	
	CPUtag1CR=0x50,
	MSR=0x58,
	MIIAR=0x5C,
	SWINT_REG=0x60,
	VLAN_REG=0x64,
	LEDCR=0x70,
	IMR0=0xd0,
	IMR1=0xd4,
	ISR1=0xd8,
	INTR_REG=0xdc,
	TxFDP1=0x1300,
	TxCDO1=0x1304,
    TxFDP2=0x1310, 
	TxCDO2=0x1314, 
	TxFDP3=0x1320, 
	TxCDO3=0x1324, 
	TxFDP4=0x1330, 
	TxCDO4=0x1334,
	RRING_ROUTING1=0x1370,
	RRING_ROUTING2=0x1374,
	RRING_ROUTING3=0x1378,
	RRING_ROUTING4=0x137c,
	RRING_ROUTING5=0x1380,
	RRING_ROUTING6=0x1384,
	RxFDP=0x13F0,
	RxCDO=0x13F4,	
	RxRingSize=0x13F6,
	SMSA=0x13FC,
	EthrntRxCPU_Des_Num=0x1430,
	EthrntRxCPU_Des_Wrap =	0x1431,
	Rx_Pse_Des_Thres = 	0x1432,	
	RxRingSize_h=0x13F7, 
	EthrntRxCPU_Des_Num_h=0x1433,
	EthrntRxCPU_Des_Wrap_h =0x1433,
	Rx_Pse_Des_Thres_h =0x142c,


	RST = (1<<0),
	RxChkSum = (1<<1),
	RxVLAN_Detag = (1<<2),
	RxJumboSupport = (1<<3),
	IO_CMD = 0x1434,
	IO_CMD1 = 0x1438,  // RLE0371 and other_platform set different value.
	RX_IntNum_Shift = 0x8,             /// ????
	TX_OWN = (1<<5),
	RX_OWN = (1<<4),
	MII_RE = (1<<3),
	MII_TE = (1<<2),
	TX_FNL = (1<<1),
	TX_FNH = (1),
	/*TX_START= MII_RE | MII_TE | TX_FNL | TX_FNH,
	TX_START = 0x8113c,*/
	RXMII = MII_RE,
	TXMII= MII_TE,
	LSO_F	=(1<<28),
	EN_1GB	=(1<<24),

	Rff_size_sel_2k = (0x2 << 28),
	Int_route_r4r5r6t2t4 = (0x00440540),
	Int_route_enable = (1<<25),
	En_int_split = (0x01 << 24),
		
	RxFDP2=0x1390,
	RxCDO2=0x1394,
	RxRingSize2=0x1396,
	RxRingSize_h2=0x1397,
	EthrntRxCPU_Des_Num2=0x1398,
	EthrntRxCPU_Des_Wrap2 =	0x139c,
	DIAG1_REG=0x1404,
};

enum RE8670_IOCMD_REG
{

	RX_MIT 		= 7,
	RX_TIMER 	= 1,
	RX_FIFO 	= 2,
	TX_FIFO		= 1,
	TX_MIT		= 7,
	TX_POLL4	= 1 << 3,
	TX_POLL3	= 1 << 2,
	TX_POLL2	= 1 << 1,
	TX_POLL		= 1 << 0,
};

enum RE8670_IOCMD1_REG
{
	TX_RR_scheduler	= 1 << 14,
	TX_POLL5	= 1 << 8,
	txq5_h		= 1 << 4,
	txq4_h		= 1 << 3,
	txq3_h		= 1 << 2,
	txq2_h		= 1 << 1,
	txq1_h		= 1 << 0,
};

enum{
	TXD_VLAN_INTACT,
	TXD_VLAN_INSERT,
	TXD_VLAN_REMOVE,
	TXD_VLAN_REMARKING,
};

enum RTL8686GMAC_DEBUG_LEVEL{
	RTL8686_PRINT_NOTHING = 0,
	RTL8686_SKB_RX = (1<<0),
	RTL8686_SKB_TX = (1<<1),
	RTL8686_RXINFO = (1<<2),
	RTL8686_TXINFO = (1<<3),
	RTL8686_RX_TRACE = (1<<4),
	RTL8686_TX_TRACE = (1<<5),	
	RTL8686_RX_WARN = (1<<6),	
	RTL8686_TX_WARN = (1<<7),
	RTL8686_OTHERS = (1<<8),
	RTL8686_RX_ALL = (RTL8686_SKB_RX|RTL8686_RXINFO|RTL8686_RX_TRACE),
	RTL8686_TX_ALL = (RTL8686_SKB_TX|RTL8686_TXINFO|RTL8686_TX_TRACE),
};

enum RTL8686_IFFLAG{
	RTL8686_ELAN = 0,
	RTL8686_WAN = 1,
	RTL8686_WLAN = 2,
	RTL8686_SVAP = 3,		// Luke: slave VAP interface, should not be sent by bridge
};

enum RTL8686_MEM_DUMP_FORMAT{
	RTL8686_MEM_DUMP_FORMAT_ADDR = (1<<0),
	RTL8686_MEM_DUMP_FORMAT_HEX = (1<<1),
	RTL8686_MEM_DUMP_FORMAT_TEXT = (1<<2),
	RTL8686_MEM_DUMP_FORMAT_ALL = (RTL8686_MEM_DUMP_FORMAT_ADDR | RTL8686_MEM_DUMP_FORMAT_HEX | RTL8686_MEM_DUMP_FORMAT_TEXT),
};

enum {
	RE8670_RX_STOP=0,
	RE8670_RX_CONTINUE,
	RE8670_RX_STOP_SKBNOFREE,
	RE8670_RX_END
};

/*
*   | callback                      	| priority		| return
*   | re8670_rx_skb                 	| 0			| STOP
*   | fwdEngine_rx_skb      		| 1			| STOP
*   | rtk_gpon_omci_rx_wrapper	| 2			| STOP
*   | re8686_dump_rx			| 6			| IS CONTINUE
*   | re8686_rx_patch			| 7			| IS CONTINUE
*/

typedef enum {
	RE8686_RXPRI_DEFAULT=0,
	RE8686_RXPRI_RG,
	RE8686_RXPRI_L34LITE,
	RE8686_RXPRI_VOIP,
	RE8686_RXPRI_OMCI,
	RE8686_RXPRI_OAM,
	RE8686_RXPRI_MPCP,
	RE8686_RXPRI_MUTICAST,
	RE8686_RXPRI_DUMP,
	RE8686_RXPRI_PATCH,
}RE8686_RX_PRI_T;

struct rx_info{
	union{
		struct{
			u32 own:1;//31
			u32 eor:1;//30
			u32 fs:1;//29
			u32 ls:1;//28
			u32 crcerr:1;//27
			u32 ipv4csf:1;//26
			u32 l4csf:1;//25
			u32 rcdf:1;//24
			u32 ipfrag:1;//23
			u32 pppoetag:1;//22
			u32 rwt:1;//21
			u32 pkttype:4;//17~20
			u32 l3routing:1;//16
			u32 origformat:1;//15
			u32 pctrl:1;//14
#ifdef CONFIG_RG_JUMBO_FRAME
			u32 data_length:14;//0~13
#else
			u32 rsvd:2;//12~13
			u32 data_length:12;//0~11
#endif
		}bit;
		u32 dw;//double word
	}opts1;
	u32 addr;
	union{
		struct{
			u32 cputag:1;//31
			u32 ptp_in_cpu_tag_exist:1;//30
			u32 svlan_tag_exist:1;//29
			u32 rsvd_2:2;//27~28
			u32 pon_stream_id:7;//20~26
			u32 rsvd_1:3;//17~19
			u32 ctagva:1;//16
			u32 cvlan_tag:16;//0~15
		}bit;
		u32 dw;//double word
	}opts2;
	union{
		struct{
			u32 src_port_num:4;//27~31
			u32 dst_port_mask:7;//21~26
			u32 reason:8;//13~20
			u32 internal_priority:3;//10~12
			u32 ext_port_ttl_1:5;//5~9
			u32 rsvd:5;//0~4
		}bit;
		u32 dw;//double word
	}opts3;
};

struct tx_info{
	union{
		struct{
			u32 own:1;//31
			u32 eor:1;//30
			u32 fs:1;//29
			u32 ls:1;//28
			u32 ipcs:1;//27
			u32 l4cs:1;//26
			u32 keep:1;//25
			u32 blu:1;//24
			u32 crc:1;//23
			u32 vsel:1;//22
			u32 dislrn:1;//21
			u32 cputag_ipcs:1;//20
			u32 cputag_l4cs:1;//19
			u32 cputag_psel:1;//18
			u32 rsvd:1;//17
			u32 data_length:17;//0~16
		}bit;
		u32 dw;//double word
	}opts1;
	u32 addr;
	union{
		struct{
			u32 cputag:1;//31
			u32 aspri:1;//30
			u32 cputag_pri:3;//27~29
			u32 tx_vlan_action:2;//25~26
			u32 tx_pppoe_action:2;//23~24
			u32 tx_pppoe_idx:3;//20~22
			u32 efid:1;//19
			u32 enhance_fid:3;//16~18
			u32 vidl:8;//8~15
			u32 prio:3;//5~7
			u32 cfi:1;// 4
			u32 vidh:4;//0~3
		}bit;
		u32 dw;//double word
	}opts2;
	union{
		struct{
			u32 extspa:3;//29~31
			u32 tx_portmask:6;//23~28
			u32 tx_dst_stream_id:7;//16~22
			#if 0//def RTL0371
			u32 tx_dst_vc_mask:16;//0~15
			#else
			u32 rsvd:12;// 4~15
			u32 sb:1;// 3
			u32 rsv0:1;// 2
			u32 l34_keep:1;// 1
			u32 ptp:1;//0
			#endif
		}bit;
		u32 dw;//double word
	}opts3;
	union{
		u32 dw;
	}opts4;
};

typedef struct dma_tx_desc {
	u32		opts1;
	u32		addr;
	u32		opts2;
	u32		opts3; //cputag
	u32		opts4; //lso
}DMA_TX_DESC;

typedef struct dma_rx_desc {
	u32		opts1;
	u32		addr;
	u32		opts2;
	u32		opts3;
}DMA_RX_DESC;

struct cp_extra_stats {
	u32 rx_frags;
	u32 tx_timeouts;
	//krammer add for rx info
	u32 rx_hw_num;
	u32 rx_sw_num;
	u32 rer_runt;
	u32 rer_ovf;
	u32 rdu;
	u32 frag;
#ifdef CONFIG_RG_JUMBO_FRAME
	u32 toobig;
#endif
	u32 crcerr;
	u32 rcdf;
	u32 rx_no_mem;
	//krammer add for tx info
	u32 tx_sw_num;
	u32 tx_hw_num;
	u32 tx_no_desc;
#ifdef RX_NAPI_MODE
	u32 rx_napi_poll;
	u32 rx_napi_interrupt;
#ifdef RX_NAPI_MODE_DEBUG
	u32 rx_napi_gro_normal;
	u32 rx_napi_gro_drop;
	u32 rx_napi_gro_merged_free;
	u32 rx_napi_gro_held;
	u32 rx_napi_gro_merged;
#endif
#endif
};

struct re_private {
	void			*regs;
	struct net_device	*dev;
	spinlock_t		tx_lock;
	spinlock_t		rx_lock;
	spinlock_t 		stats_lock;

    DMA_RX_DESC     *rx_Mring[MAX_RXRING_NUM];
    unsigned		rx_Mtail[MAX_RXRING_NUM];
    char*			rxdesc_Mbuf[MAX_RXRING_NUM];

    DMA_TX_DESC		*tx_Mhqring[MAX_TXRING_NUM];
	char*			txdesc_Mbuf[MAX_TXRING_NUM];
	unsigned		tx_Mhqhead[MAX_TXRING_NUM];
	unsigned		tx_Mhqtail[MAX_TXRING_NUM];

	struct ring_info	*tx_skb[MAX_TXRING_NUM];
	struct ring_info	*rx_skb[MAX_RXRING_NUM];

#ifdef CONFIG_DUALBAND_CONCURRENT
	DMA_RX_DESC     	*default_rx_desc;
	char				*default_rxdesc_Mbuf;
	struct ring_info	*default_rx_skb;
	unsigned 		old_tx_Mhqhead[MAX_TXRING_NUM];
	unsigned 		old_tx_Mhqtail[MAX_TXRING_NUM];
	unsigned		old_rx_Mtail[MAX_RXRING_NUM];
#endif

	u32				dev_num;
	unsigned		rx_buf_sz;
	dma_addr_t		ring_dma;
	u32			msg_enable;

	struct cp_extra_stats	cp_stats;
	u32 isr_status;
	u32 isr1_status;

	struct pci_dev		*pdev;
	u32			rx_config;

	struct sk_buff		*frag_skb;
	unsigned		dropping_frag : 1;

	//struct tq_struct	rx_task;
	//struct tq_struct	tx_task;
	struct tasklet_struct rx_tasklets;
	//struct tasklet_struct tx_tasklets;

#if 1	
	struct tasklet_struct tx_tasklets; 
#endif	
	struct net_device* port2dev[SW_PORT_NUM];
	int (*port2rxfunc[SW_PORT_NUM])(struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo);
	
#ifdef CONFIG_RG_JUMBO_FRAME
	struct sk_buff *jumboFrame;
	u16 jumboLength;
#endif

#ifdef CONFIG_RG_SIMPLE_PROTOCOL_STACK
	struct net_device* multiWanDev[8];		//at most 7 WAN interface(reserved one interface for WAN)
	int wanInterfaceIdx;				//used for multi-WAN in SPS
#endif

	u32 stag_pid;
	u32 stag_pid1;

	void __iomem	*base;
	int 			irq; 
	u32 gmac_cpu_port;
	u32 re8670_rx_ring_size[MAX_RXRING_NUM];
	u32 re8670_tx_ring_size[MAX_TXRING_NUM];
	u8 re8670_rx_flow_control_status[MAX_RXRING_NUM];
	u32 rx_multiring_bitmap;
	u32 tx_multiring_bitmap;
	u32 rx_only_ring1;
	u32 rx_not_only_ring1;
	u32 iocmd_reg;
	u32 iocmd1_reg;
	u32 tx_ring_show_bitmap;
	u32 rx_ring_show_bitmap;
	u32 tx_jumbo_frame_enabled;
	u32 rx_save_int_prio_to_skb;
	u32 debug_enable;
	u32 debug_times;
	u32 padding_enable;
	u32 tx_ring_backup_debug;
#ifdef RX_NAPI_MODE
	u32 napi_budget;
	struct napi_struct napi;
#endif
	u32 tx_int_mitigation;
	u32 tx_int_mitigation_timer;
	u32 test_packet_start;
	u32 local_service_acc_enable;
#ifdef TX_CREATE_TEST_PACKET_DEBUG
	u8 test_packet[JUMBO_SKB_BUF_SIZE];
#endif
	u8 pauseBySwRingBitmap;
	u8 eth_close;
#ifdef TX_RECYCLE_SKB_USING_POLLING
	struct timer_list	tok_polling_timer;
#endif
#ifdef TX_BURST_PACKET_SEND
	burst_tx_info_t burst_tx_info;
#endif
#ifdef CONFIG_RTL8192CD
	u8 wifi_tx_qos_enable;
	u8 wifi_tx_qos_mapping[GMAC_MAX_QUEUE_NUM];
#endif
	u32 rx_buff_size;

	u32 skb_allocate_mem_threshold; // not allocate if lower than XX KB
	u8 skb_dynamic_allocate_disable;		//0:alloc dynamic if need 1:don't alloc anymore
};

struct re_dev_private {
	struct re_private* pCp;
	struct net_device_stats net_stats;
	unsigned char txPortMask;
};

struct rtl8686_dev_table_entry {
	unsigned char 			ifname[IFNAMSIZ];
	unsigned char			ifflag; //0:ELAN, 1:WAN, 2:WLAN
	unsigned short			vid;
	unsigned int			phyPort;
	struct net_device *dev_instant;
};

struct ring_info {
	struct sk_buff		*skb;
	dma_addr_t		mapping;
	unsigned		frag;
};

//must be same with port2rxfunc define in cp
typedef int (*p2rfunc_t)(struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo);

//API list
int re8686_register_rxfunc_all_port(p2rfunc_t pfunc);
int re8686_send_with_txInfo(struct sk_buff *skb, struct tx_info* ptxInfo, int ring_num);
int re8686_send_with_txInfo_and_mask(struct sk_buff * skb,struct tx_info * ptxInfo,int ring_num,struct tx_info * ptxInfoMask);
void re8686_reset_rxfunc_to_default(void);
int re8686_set_vlan_register(struct tx_info* ptxInfo, unsigned char reg_num, unsigned int value);
int re8686_get_vlan_register(struct tx_info* ptxInfo, unsigned char reg_num, unsigned int *value_p);
int re8670_rx_skb (struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo);
struct sk_buff *re8670_getAlloc(unsigned int size);
#ifdef CONFIG_RTK_HOST_SPEEDUP
int re8670_host_speedup (struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo);
#endif

#endif /*_RE8686_RTL9602C_H_*/

