#if !defined(IFXMIPS_PPA_DATAPATH_VR9_COMMON)
#define IFXMIPS_PPA_DATAPATH_VR9_COMMON

/*
 *  Config AVM Driver
 */

#define AVM_SETUP_MAC							1

#define ENABLE_DEBUG                            1

#define DEBUG_DUMP_SKB                          1

#define DEBUG_DUMP_FLAG_HEADER                  1

#define DEBUG_DUMP_PMAC_HEADER                  1

#define INIT_HW		                            1

#define ENABLE_ASSERT                           1
/*
 *  Debug Framework
 */
#if defined(ENABLE_DEBUG) && ENABLE_DEBUG
  #define ENABLE_DEBUG_PRINT                    1
  #define DISABLE_INLINE                        1
#else
  #define ENABLE_DEBUG_PRINT                    0
  #define DISABLE_INLINE                        0
#endif

#if (defined(DEBUG_DUMP_SKB) && DEBUG_DUMP_SKB)                     \
    || (defined(DEBUG_DUMP_FLAG_HEADER) && DEBUG_DUMP_FLAG_HEADER)  \
    || (defined(DEBUG_DUMP_PMAC_HEADER) && DEBUG_DUMP_PMAC_HEADER)  \
    || (defined(DEBUG_DUMP_INIT) && DEBUG_DUMP_INIT)                \
    || (defined(ENABLE_DEBUG_PRINT) && ENABLE_DEBUG_PRINT)          \
    || (defined(ENABLE_ASSERT) && ENABLE_ASSERT)
  #define ENABLE_DBG_PROC                       1

#else
  #define ENABLE_DBG_PROC                       0
#endif

#if defined(ENABLE_DBG_PROC) && ENABLE_DBG_PROC
#define err(format, arg...)                     do { if ( (g_dbg_datapath & DBG_ENABLE_MASK_ERR) ) printk(KERN_ERR __FILE__ ":%d:%s: " format "\n", __LINE__, __FUNCTION__, ##arg); } while ( 0 )
#else
#define err(format, arg...)                     printk(KERN_ERR __FILE__ ":%d:%s: " format "\n", __LINE__, __FUNCTION__, ##arg);
#endif

#if defined(ENABLE_DEBUG_PRINT) && ENABLE_DEBUG_PRINT
#undef  dbg_dma
#define dbg_dma(format, arg...)                 do { if ( (g_dbg_datapath & DBG_ENABLE_MASK_DEBUG_DMA) ) printk(KERN_ERR __FILE__ ":%d:%s: " format "\n", __LINE__, __FUNCTION__, ##arg); } while ( 0 )
#else
  #if !defined(dbg_dma)
    #define dbg_dma(format, arg...)
  #endif
#endif

#if defined(ENABLE_DEBUG_PRINT) && ENABLE_DEBUG_PRINT
  #undef  dbg
  #define dbg(format, arg...)                   do { if ( (g_dbg_datapath & DBG_ENABLE_MASK_DEBUG_PRINT) ) printk(KERN_WARNING __FILE__ ":%d:%s: " format "\n", __LINE__, __FUNCTION__, ##arg); } while ( 0 )
#else
  #if !defined(dbg)
    #define dbg(format, arg...)
  #endif
#endif

#if defined(ENABLE_ASSERT) && ENABLE_ASSERT
  #define ASSERT(cond, format, arg...)          do { if ( (g_dbg_datapath & DBG_ENABLE_MASK_ASSERT) && !(cond) ) printk(KERN_ERR __FILE__ ":%d:%s: " format "\n", __LINE__, __FUNCTION__, ##arg); } while ( 0 )
#else
  #define ASSERT(cond, format, arg...)
#endif

#if defined(DEBUG_DUMP_SKB) && DEBUG_DUMP_SKB
  #define DUMP_SKB_LEN                          ~0
#endif

/*
 *  Debug Print Mask
 */
#define DBG_ENABLE_MASK_ERR                     (1 << 0)
#define DBG_ENABLE_MASK_DEBUG_PRINT             (1 << 1)
#define DBG_ENABLE_MASK_ASSERT                  (1 << 2)
#define DBG_ENABLE_MASK_DUMP_ATM_TX             (1 << 3)
#define DBG_ENABLE_MASK_DUMP_ATM_RX             (1 << 4)
#define DBG_ENABLE_MASK_DUMP_SKB_RX             (1 << 8)
#define DBG_ENABLE_MASK_DUMP_SKB_TX             (1 << 9)
#define DBG_ENABLE_MASK_DUMP_FLAG_HEADER        (1 << 10)
#define DBG_ENABLE_MASK_DUMP_INIT               (1 << 11)
#define DBG_ENABLE_MASK_MAC_SWAP                (1 << 12)
#define DBG_ENABLE_MASK_DUMP_PMAC_HEADER        (1 << 13)
#define DBG_ENABLE_MASK_DUMP_QOS                (1 << 14)
#define DBG_ENABLE_MASK_DEBUG_DMA               (1 << 15)
#define DBG_ENABLE_MASK_ALL                     (DBG_ENABLE_MASK_ERR | DBG_ENABLE_MASK_DEBUG_PRINT | DBG_ENABLE_MASK_ASSERT \
                                                | DBG_ENABLE_MASK_DUMP_SKB_RX | DBG_ENABLE_MASK_DUMP_SKB_TX                 \
                                                | DBG_ENABLE_MASK_DUMP_PMAC_HEADER | DBG_ENABLE_MASK_DUMP_FLAG_HEADER \
                                                | DBG_ENABLE_MASK_DUMP_INIT | DBG_ENABLE_MASK_MAC_SWAP | DBG_ENABLE_MASK_DUMP_QOS \
                                                | DBG_ENABLE_MASK_DEBUG_DMA | DBG_ENABLE_MASK_DUMP_ATM_TX | DBG_ENABLE_MASK_DUMP_ATM_RX)
/*
 *  DMA Kram aus 7 Port Treiber
 */

#define DMA_ALIGNMENT                   32
#define IFX_TX_TIMEOUT                  (10 * HZ)
#define DMA_TX_BURST_LEN                DMA_BURSTL_4DW
#define DMA_RX_BURST_LEN                DMA_BURSTL_4DW
#define ETH_PKT_BUF_SIZE                1568
#define ETH_MIN_TX_PACKET_LENGTH        ETH_ZLEN



#define MAX_ETH_INF 8

extern volatile int g_stop_datapath;
extern int num_registered_eth_dev;
extern int g_dbg_datapath;
extern struct net_device *g_eth_net_dev[MAX_ETH_INF];
extern struct dma_device_info  *g_dma_device_ppe;
extern int dma_shutdown_gracefully(void);
extern void show_fdma_sdma(void);
extern void dump_dplus(const char *print_header);

void enable_fdma_sdma(void);
void disable_fdma_sdma(int min_port, int max_port);
void force_mac_links_down(void);
void dump_dma_device( struct dma_device_info *dma_device, char *additional_notes);


/*------------------------------------------------------------------------------------------*\
 * header wird benutzt auf dem Weg zum Switch ( wird eingefuegt von CPU bzw. PPE )
\*------------------------------------------------------------------------------------------*/
struct sw_eg_pkt_header {
    //  byte 0
    unsigned int    res1                :5;
    unsigned int    spid                :3;
    //  byte 1
    unsigned int    crc_gen_dis         :1; //  0: enable CRC generation, 1: disable CRC generation
    unsigned int    res2                :4;
    unsigned int    dpid                :3;
    //  byte 2
    unsigned int    port_map_en         :1; //  0: ignore Dest Eth Port Map, 1: use Dest Eth Port Map (field port_map)
    unsigned int    port_map_sel        :1; //  0: field port_map is Dest Port Mask, 1: field port_map is Dest Port Map
    unsigned int    lrn_dis             :1; //  0/1: enable/disable source MAC address learning
    unsigned int    class_en            :1; //  0/1: disable/enable Target Traffic Class (field class)
    unsigned int    class               :4; //  Target Traffic Class
    //  byte 3
    unsigned int    res3                :1;
    unsigned int    port_map            :6;
    unsigned int    dpid_en             :1; //  0/1: disable/enable field dpid
};

/*------------------------------------------------------------------------------------------*\
 * header wird benutzt auf dem Weg zum PPE ( wird eingefuegt vom Switch )
 \*------------------------------------------------------------------------------------------*/
struct pmac_header {
	// Byte 0
	u32 b0_resv_7_6 :2; /*!< Reserved bits*/
	u32 IPOFF :6; /*!< IP Offset */
	// Byte 1
	u32 PORTMAP :8; /*!< Destination Group and Port Map */
	//in PP32 hier gehts los (0)
	// Byte 2
	u32 SLPID :3; /*!< Source Logical Port ID */
	u32 b2_reserved_4_3 :2; /*!< Reserved bits*/
	u32 IS_TAG :1; /*!< Is Tagged */
	u32 b2_reserved_1_0 :2; /*!< Reserved bits (evtl mpc / tap)*/
	// Byte 3
	u32 b3_reserved_7_4 :4; /*!< (2 bit-qid) + (2bit ?) Reserved bits*/
	u32 PPPoES :1; /*!< PPPoE Session Packet */
	u32 IPv6 :1; /*!< IPv6 Packet */
	u32 IPv4 :1; /*!< IPv4 Packet */
	u32 MRR :1; /*!< Mirrored */
	// Byte 4
	u32 b4_resv_7_6 :2; /*!< Reserved bits*/
	u32 PKT_LEN_HI :6; /* Packet Length High Bits */
	// Byte 5
	u32 PKT_LEN_LO :8; /* Packet Length Low Bits */
	// in PP32 hier gehts los (1)
	// Byte 6
	u32 b6_resv_7_0 :8; /*!< Reserved bits*/
	// Byte 7
	u32 b7_resv_7 :1; /*!< Reserved bits*/
	u32 SPPID :3; /*!< Source Physical Port ID */
	u32 Eg_Tr_CLASS :4; /*!< Traffic Class */
};

/*------------------------------------------------------------------------------------------*\
 * header wird benutzt auf dem Weg zur CPU ( wird eingefuegt vom PPE ),
 * danach folgt PMAC-Header, dann das Paket
\*------------------------------------------------------------------------------------------*/
struct flag_header {
    //  0 - 3h
    unsigned int    ipv4_rout_vld       :1;
    unsigned int    ipv4_mc_vld         :1;
    unsigned int    proc_type           :1; // 0: routing, 1: bridging
    unsigned int    res1                :1;
    unsigned int    tcpudp_err          :1; //  reserved in A4
    unsigned int    tcpudp_chk          :1; //  reserved in A4
    unsigned int    is_udp              :1;
    unsigned int    is_tcp              :1;
    unsigned int    res2                :1;
    unsigned int    ip_inner_offset     :7; //offset from the start of the Ethernet frame to the IP field(if there's more than one IP/IPv6 header, it's inner one)
    unsigned int    is_pppoes           :1; //  2h
    unsigned int    is_inner_ipv6       :1;
    unsigned int    is_inner_ipv4       :1;
    unsigned int    is_vlan             :2; //  0: nil, 1: single tag, 2: double tag, 3: reserved
    unsigned int    rout_index          :11;

    //  4 - 7h
    unsigned int    dest_list           :8;
    unsigned int    src_itf             :3; //  7h
    unsigned int    tcp_rstfin          :1; //  7h
    unsigned int    qid                 :4; //  for fast path, indicate destination priority queue, for CPU path, QID determined by Switch
    unsigned int    temp_dest_list      :8; //  only for firmware use
    unsigned int    src_dir             :1; //  0: LAN, 1: WAN
    unsigned int    acc_done            :1;
    unsigned int    res3                :2;
    unsigned int    is_outer_ipv6       :1; //if normal ipv6 packet, only is_inner_ipv6 is set
    unsigned int    is_outer_ipv4       :1;
    unsigned int    is_tunnel           :2; //0-1 reserved, 2: 6RD, 3: Ds-lite

    // 8 - 11h
    unsigned int    pkt_len             :16; //packet length
#define STD_BYTE_OFF 8
    unsigned int    pl_byteoff          :8; //bytes between flag header and fram payload (Stimmt das? - nach dem Code eher: byteoff = mac_frame_start - flag_header_start + 8)
    unsigned int    mpoa_type           :2;
    unsigned int    ip_outer_offset     :6; //offset from the start of the Ethernet frame to the IP field
  };

  struct wlan_flag_header {
    unsigned int    res1                :1;
    unsigned int    aal5_raw            :1; //  0: ETH frame with FCS, 1: AAL5 CPCS-SDU
    unsigned int    mpoa_type           :2; //  0: EoA without FCS, 1: EoA with FCS, 2: PPPoA, 3:IPoA
    unsigned int    res2                :1;
    unsigned int    dsl_qid             :3; //  not valid for WLAN
    unsigned int    res3                :5;
    unsigned int    src_itf             :3;
    unsigned int    payload_overlap     :16;//  This flag header is 16 bits only. This field overlapps with payload, and is for 32-bit align purpose.
  };


typedef struct fw_dbg {
	char *cmd;
	void (*pfunc)(char **tokens, int token_num);
} fw_dbg_t;


#define COMMON_BUFF_LEN 4096
extern char common_proc_read_buff[COMMON_BUFF_LEN];

extern struct proc_dir_entry *g_eth_proc_dir;

/*------------------------------------------------------------------------------------------*\
 * some static functions for all datapath drivers...
\*------------------------------------------------------------------------------------------*/
inline int get_eth_port(struct net_device *dev) {
    struct ifx_ppa_privdata *priv = NULL;
    priv = netdev_priv( dev );
	return priv->lantiq_device_index;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
inline int if_id_to_mac_nr( int if_id ) {
    struct ifx_ppa_privdata *priv = NULL;
    int mac_nr;
    avmnet_device_t *avm_dev = NULL;

    if ( if_id >= (int) NUM_ENTITY( g_eth_net_dev ) ) {
        err("if_id_to_mac_nr invalid if_id=%d\n", if_id);
        return 0;
    }

    priv = netdev_priv( g_eth_net_dev[if_id] );
    avm_dev = priv->avm_dev;
    mac_nr = avm_dev_to_mac_nr( avm_dev );
    // dbg("if_id_to_mac_nr(%d) mac_nr =%d\n", if_id, mac_nr);
    return mac_nr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

#define DUMP_SKB_LEN ~0
#if defined(DEBUG_DUMP_SKB) && DEBUG_DUMP_SKB
	void dump_skb(struct sk_buff *skb, u32 len, char *title, int port, int ch, int is_tx, int enforce);
#else
 #define dump_skb(a, b, c, d, e, f, g)
#endif

#if defined(DEBUG_DUMP_PMAC_HEADER) && DEBUG_DUMP_PMAC_HEADER
	void dump_pmac_header(struct pmac_header *header, const char *title);
#else
	#define dump_pmac_header(a, b)
#endif

#if defined(DEBUG_DUMP_FLAG_HEADER) && DEBUG_DUMP_FLAG_HEADER
void dump_flag_header(int, struct flag_header *, const char *, int, int);
#else
#define dump_flag_header(a, b, c, d, e)
#endif

#define FWCODE_ROUTING_ACC_D2                   0x02
#define FWCODE_BRIDGING_ACC_D3                  0x03
#define FWCODE_ROUTING_BRIDGING_ACC_D4          0x04
#define FWCODE_ROUTING_BRIDGING_ACC_A4          0x14
#define FWCODE_ROUTING_ACC_D5                   0x05
#define FWCODE_ROUTING_ACC_A5                   0x15

void reinit_vr9_common_eth(void);

#endif /* --- IFXMIPS_PPA_DATAPATH_VR9_COMMON --- */
