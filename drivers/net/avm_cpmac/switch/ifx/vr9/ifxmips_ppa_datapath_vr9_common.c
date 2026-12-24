/*
 *   Common Head File
 */
#include <linux/autoconf.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/miscdevice.h>
#include <linux/atmdev.h>
#include <linux/init.h>
#include <linux/etherdevice.h>  /*  eth_type_trans  */
#include <linux/ethtool.h>      /*  ethtool_cmd     */
#include <linux/if_ether.h>
#include <linux/if_arp.h>
#include <asm/uaccess.h>
#include <asm/addrspace.h>
#include <asm/unistd.h>
#include <asm/irq.h>
#include <asm/delay.h>
#include <asm/io.h>
#include <asm/prom.h>
#include <asm/string.h>
#include <linux/delay.h>
#include <linux/errno.h>

/*
 *  Chip Specific Head File
 */
#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include <ifx_pmu.h>
#include <ifx_rcu.h>
#include <ifx_gpio.h>
#include <ifx_led.h>
#include <ifx_dma_core.h>
#include <ifx_clk.h>
#include <switch_api/ifx_ethsw_kernel_api.h>
#include <switch_api/ifx_ethsw_api.h>
#include <switch_api/ifx_ethsw_flow_core.h>

#include <net/ifx_ppa_api.h>
#include <net/ifx_ppa_stack_al.h>
#include <net/ifx_ppa_api_directpath.h>
#include <net/ifx_ppa_ppe_hal.h>

#include <avmnet_config.h>

#include "swi_vr9.h"
#include "swi_vr9_reg.h"
#include "../../../../ifxmips_ppa/platform/ifx_ppa_datapath.h"
#include "ifxmips_ppa_datapath_vr9_common.h"


#define DEBUG_PP32_PROC 	1

/*
 *
 *  Module Parameter
 */

#define INIT_HW_PPECONF 		(1 << 0)
#define INIT_HW_PMU 			(1 << 1)
#define INIT_HW_INTERNAL_TANTOS (1 << 2)
#define INIT_HW_DPLUS 			(1 << 3)
#define INIT_HW_DSL_HW 			(1 << 4)
#define INIT_HW_PDMA	 		(1 << 5)
#define INIT_HW_MAILBOX			(1 << 6)
#define INIT_HW_SHARE_BUFFER	(1 << 7)

int ppe_hw_init = INIT_HW_PPECONF | INIT_HW_PMU | INIT_HW_INTERNAL_TANTOS |
              INIT_HW_DPLUS | INIT_HW_DSL_HW | INIT_HW_PDMA |
              INIT_HW_MAILBOX | INIT_HW_SHARE_BUFFER;

module_param(ppe_hw_init, int, S_IRUSR | S_IWUSR); // kann dem Kernel in der Commandline uebergebenwerden:
                                               // z.B. ifxmips_ppa_datapath_vr9_common.ppe_hw_init=1

/*------------------------------------------------------------------------------------------*\
 * Globale Variablen
\*------------------------------------------------------------------------------------------*/
struct proc_dir_entry *g_eth_proc_dir = NULL;
EXPORT_SYMBOL(g_eth_proc_dir);
static int g_pmac_ewan = 0;

struct net_device *g_eth_net_dev[MAX_ETH_INF] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
EXPORT_SYMBOL(g_eth_net_dev);

int num_registered_eth_dev = 0;
EXPORT_SYMBOL(num_registered_eth_dev);

char common_proc_read_buff[COMMON_BUFF_LEN];
EXPORT_SYMBOL(common_proc_read_buff);

struct dma_device_info *g_dma_device_ppe = NULL;
EXPORT_SYMBOL(g_dma_device_ppe);

int g_dbg_datapath = 0;
EXPORT_SYMBOL(g_dbg_datapath);

volatile int g_stop_datapath = 0;
EXPORT_SYMBOL( g_stop_datapath );


//static int g_eth_prio_queue_map[4][8];

/*------------------------------------------------------------------------------------------*\
 * local function declarations
\*------------------------------------------------------------------------------------------*/

static void switch_hw_receive(struct dma_device_info* dma_dev) ;
static int eth_poll(struct napi_struct *napi __attribute__ ((unused)), int work_to_do);
unsigned char* sw_dma_buffer_alloc(int len, int* byte_offset,void** opt);
int sw_dma_buffer_free(unsigned char* dataptr,void* opt);
int dma_intr_handler(struct dma_device_info* dma_dev,int status);
static void dma_activate_poll(struct dma_device_info *dma_dev __attribute__ ((unused))) ;
static void dma_inactivate_poll(struct dma_device_info *dma_dev __attribute__ ((unused))) ;
static void enable_dma_channel(void) ;
static void disable_dma_channel(void) ;
static inline int eth_xmit(struct sk_buff *skb, unsigned int eth_ifid, int ch, int spid __attribute__ ((unused)), int prio __attribute__ ((unused)));
static inline int ethtool_ioctl(struct net_device *dev __attribute__ ((unused)), struct ifreq *ifr);
static inline struct sk_buff *alloc_skb_tx(int len);
static void proc_file_create(void);

#if defined(DEBUG_PP32_PROC) && DEBUG_PP32_PROC
static int proc_read_pp32(char *, char **, off_t, int, int *, void *);
static int proc_write_pp32(struct file *, const char *, unsigned long, void *);
#endif
/*
 *  Hardware init functions
 */
//static inline void reset_ppe(void);
static inline void init_pmu(void);
static inline void setup_ppe_conf(void);
static inline void init_internal_tantos(void);
static inline void init_dplus_noppa(void);
static inline void init_pdma(void);
static inline void init_mailbox(void);
static inline void clear_share_buffer(void);
static inline void init_dsl_hw(void);
static inline void init_hw(void);



/*------------------------------------------------------------------------------------------*\
 * Set the MAC address
\*------------------------------------------------------------------------------------------*/

int ifx_ppa_eth_set_mac_address(struct net_device *dev, void *p __attribute__ ((unused))) {
    struct sockaddr addr;
    unsigned int a[6];
    char *urlader_name = NULL;
    int number;
    char *env;
#ifdef ROUT_MAC_CFG_TBL
    u32 addr1, addr2;
    int i;
#endif

    if (netif_running(dev)) {
		dbg("[%s] net device '%s' busy\n", __FUNCTION__, dev->name);
		return -EBUSY;
	}dbg( "[%s] %d\n", __FUNCTION__, __LINE__);

	number = get_eth_port(dev);
	switch (number) {
	case 0:
		urlader_name = "maca";
		env = prom_getenv(urlader_name);
		if (env == NULL) {
			return -EINVAL;
		}
		break;
	case 1:
		urlader_name = "macb";
		env = prom_getenv(urlader_name);
		if (env == NULL) {
			return -EINVAL;
		}
		break;
	case 2:
		urlader_name = "usb_board_mac";
		env = prom_getenv(urlader_name);
		if (env == NULL) {
			return -EINVAL;
		}
		break;
	case 3:
		urlader_name = "usb_rndis_mac";
		env = prom_getenv(urlader_name);
		if (env == NULL) {
			return -EINVAL;
		}
		break;
	case 4:
		// WASP <-> VR9 internal MII
		env = "00:de:ad:be:ef:ca";
		break;
	default:
		return -EINVAL;
	}

    sscanf(env, "%x:%x:%x:%x:%x:%x", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);
    addr.sa_data[0] = a[0];
    addr.sa_data[1] = a[1];
    addr.sa_data[2] = a[2];
    addr.sa_data[3] = a[3];
    addr.sa_data[4] = a[4];
    addr.sa_data[5] = a[5];

    if (!is_valid_ether_addr(addr.sa_data)) {
        dbg("[%s] invalid addr %2x:%2x:%2x:%2x:%2x:%2x (%s) for device '%s'\n", __FUNCTION__, 
                (unsigned int)addr.sa_data[0],
                (unsigned int)addr.sa_data[1],
                (unsigned int)addr.sa_data[2],
                (unsigned int)addr.sa_data[3],
                (unsigned int)addr.sa_data[4],
                (unsigned int)addr.sa_data[5],
                urlader_name, dev->name);
        return -EINVAL;
    }

#ifdef ROUT_MAC_CFG_TBL
    addr1 = (((u32)dev->dev_addr[0] & 0xFF) << 24) | (((u32)dev->dev_addr[1] & 0xFF) << 16) | (((u32)dev->dev_addr[2] & 0xFF) << 8) | ((u32)dev->dev_addr[3] & 0xFF);
    addr2 = (((u32)dev->dev_addr[4] & 0xFF) << 24) | (((u32)dev->dev_addr[5] & 0xFF) << 16);
    for ( i = 0; i < 16; i++ ) {
        if ( ROUT_MAC_CFG_TBL(i)[0] == addr1 && ROUT_MAC_CFG_TBL(i)[1] == addr2 ) {
            ROUT_MAC_CFG_TBL(i)[0] = (((u32)addr.sa_data[0] & 0xFF) << 24) | (((u32)addr.sa_data[1] & 0xFF) << 16) | (((u32)addr.sa_data[2] & 0xFF) << 8) | ((u32)addr.sa_data[3] & 0xFF);
            ROUT_MAC_CFG_TBL(i)[1] = (((u32)addr.sa_data[4] & 0xFF) << 24) | (((u32)addr.sa_data[5] & 0xFF) << 16);
            break;
        }
    }
#endif
    memcpy(dev->dev_addr, addr.sa_data, dev->addr_len);

    dbg( "[%s] set addr %2x:%2x:%2x:%2x:%2x:%2x (%s) to device '%s'\n", __FUNCTION__, 
            (unsigned int)addr.sa_data[0],
            (unsigned int)addr.sa_data[1],
            (unsigned int)addr.sa_data[2],
            (unsigned int)addr.sa_data[3],
            (unsigned int)addr.sa_data[4],
            (unsigned int)addr.sa_data[5],
            urlader_name, dev->name);
    return 0;
}
EXPORT_SYMBOL(ifx_ppa_eth_set_mac_address);

int ifx_ppa_eth_init(struct net_device *dev) {
	dbg( "[%s] %d\n", __FUNCTION__, __LINE__);

	ether_setup(dev); /*  assign some members */

	printk(KERN_ERR "[%s] hard_header_len before: %d\n", __func__, dev->hard_header_len);
	dev->hard_header_len += 2;
	printk(KERN_ERR "[%s] hard_header_len changed: %d\n", __func__, dev->hard_header_len);

	ifx_ppa_eth_set_mac_address(dev, NULL);
	dbg("[%s] %d hard_header_len = %d\n", __FUNCTION__, __LINE__, dev->hard_header_len);

	dbg("Activating DMA rx channels\n");

	enable_dma_channel();
//	turn_on_dma_rx(1); das pendant im e5 treiber

	dbg("[%s] %d done\n", __FUNCTION__, __LINE__);
	return 0;
}


/*--------------------------------------------------*\
* wird von alloc_netdev ausgefuert, dev->name ist zu
 * diesem Zeitpunkt leider noch nicht gesetzt
 \*--------------------------------------------------*/
void ifx_ppa_setup_eth(struct net_device* dev) {

	dbg("[%s] dev=%p (%s) setup_dev_nr=%d\n", __FUNCTION__, dev,
			dev->name, num_registered_eth_dev);

	if (num_registered_eth_dev < MAX_ETH_INF) { //TODO evtl besser ueber eth namen und dafuer in ifx_ppa_setup_priv?!
		g_eth_net_dev[num_registered_eth_dev++] = dev;

	} else {
		err("[%s] ERROR setup_dev_nr=%d  number supported devices by driver =%d\n",
				__FUNCTION__,num_registered_eth_dev, MAX_ETH_INF);
	}
	return;
}

/*--------------------------------------------------*\
* wird von alloc_netdev ausgefuert, dev->name ist zu
 * diesem Zeitpunkt leider noch nicht gesetzt
 \*--------------------------------------------------*/
void ifx_ppa_setup_priv(avmnet_device_t *avm_dev) {

	struct ifx_ppa_privdata *priv = NULL;
	struct net_device *dev = avm_dev->device;

	priv = netdev_priv(dev);
	dbg( "[%s] '%s' priv = %p  avm_dev =%p \n", __FUNCTION__,
			dev->name, priv, avm_dev);

	if (priv){
		signed char i;
		priv->lantiq_device_index = -1;
		priv->avm_dev = avm_dev;
		for (i = 0; i < num_registered_eth_dev; i++)
			if (g_eth_net_dev[i] == dev)
				priv->lantiq_device_index = i;
	}
	else {
		dbg( "[%s] ERROR: priv = %p  avm_dev =%p\n", __FUNCTION__,
				priv, avm_dev);
	}

	dbg( "[%s] priv=%p setup napi \n", __FUNCTION__, priv);
	netif_napi_add(dev, &priv->avm_dev->napi, eth_poll, 64);

	return;
}


void dump_dma_device( struct dma_device_info *dma_device, char *additional_notes) {

	printk(KERN_ERR "[%pF] dump_dma_device %s '%s' \n", __builtin_return_address(0), additional_notes, dma_device->device_name);
	printk(KERN_ERR "    port_reserved              = %d\n", dma_device->port_reserved             );
	printk(KERN_ERR "    port_num                   = %d\n", dma_device->port_num                  );
	printk(KERN_ERR "    tx_burst_len               = %d\n", dma_device->tx_burst_len              );
	printk(KERN_ERR "    rx_burst_len               = %d\n", dma_device->rx_burst_len              );
	printk(KERN_ERR "    port_tx_weight             = %d\n", dma_device->port_tx_weight            );
	printk(KERN_ERR "    port_packet_drop_enable    = %d\n", dma_device->port_packet_drop_enable   );
	printk(KERN_ERR "    port_packet_drop_counter   = %d\n", dma_device->port_packet_drop_counter  );
	printk(KERN_ERR "    mem_port_control           = %d\n", dma_device->mem_port_control          );
	printk(KERN_ERR "    tx_endianness_mode         = %d\n", dma_device->tx_endianness_mode        );
	printk(KERN_ERR "    rx_endianness_mode         = %d\n", dma_device->rx_endianness_mode        );
	printk(KERN_ERR "    current_tx_chan            = %d\n", dma_device->current_tx_chan           );
	printk(KERN_ERR "    current_rx_chan            = %d\n", dma_device->current_rx_chan           );
	printk(KERN_ERR "    num_tx_chan                = %d\n", dma_device->num_tx_chan               );
	printk(KERN_ERR "    num_rx_chan                = %d\n", dma_device->num_rx_chan               );
	printk(KERN_ERR "    max_rx_chan_num            = %d\n", dma_device->max_rx_chan_num           );
	printk(KERN_ERR "    max_tx_chan_num            = %d\n", dma_device->max_tx_chan_num           );
	printk(KERN_ERR "    buffer_alloc               = %pF\n", dma_device->buffer_alloc              );
	printk(KERN_ERR "    buffer_free                = %pF\n", dma_device->buffer_free               );
	printk(KERN_ERR "    intr_handler               = %pF\n", dma_device->intr_handler              );
	printk(KERN_ERR "    activate_poll              = %pF\n", dma_device->activate_poll             );
	printk(KERN_ERR "    inactivate_poll            = %pF\n", dma_device->inactivate_poll           );
}
EXPORT_SYMBOL(dump_dma_device);

/*--------------------------------------------------*\
 * aus 7 Port Treiber
\*--------------------------------------------------*/
static int dma_setup_init(void) {
    int i, ret;
    g_dma_device_ppe=dma_device_reserve("PPE");
    if(!g_dma_device_ppe) {
        dbg_dma( "%s[%d]: Reserved with DMA core driver failed!!!\n", __func__,__LINE__);
        return -ENODEV;
    }

    dump_dma_device(g_dma_device_ppe, "just reserved");

    g_dma_device_ppe->buffer_alloc              = &sw_dma_buffer_alloc;
    g_dma_device_ppe->buffer_free               = &sw_dma_buffer_free;
    g_dma_device_ppe->intr_handler              = &dma_intr_handler;
    g_dma_device_ppe->num_rx_chan               = 4;
    g_dma_device_ppe->num_tx_chan               = 2;
    g_dma_device_ppe->tx_burst_len              = DMA_TX_BURST_LEN;
    g_dma_device_ppe->rx_burst_len              = DMA_RX_BURST_LEN;
    g_dma_device_ppe->tx_endianness_mode        = IFX_DMA_ENDIAN_TYPE3;
    g_dma_device_ppe->rx_endianness_mode        = IFX_DMA_ENDIAN_TYPE3;
    g_dma_device_ppe->port_packet_drop_enable   = IFX_DISABLE;

    for (i = 0; i < g_dma_device_ppe->num_rx_chan; i++) {

        // Support Re-Init
        g_dma_device_ppe->rx_chan[i]->no_cpu_data       = 0;
        g_dma_device_ppe->rx_chan[i]->peri_to_peri      = 0;
        g_dma_device_ppe->rx_chan[i]->req_irq_to_free   = -1;
        g_dma_device_ppe->rx_chan[i]->loopback_enable   = 0;
        g_dma_device_ppe->rx_chan[i]->loopback_channel_number   = 0;

        //
        g_dma_device_ppe->rx_chan[i]->packet_size       =  ETH_PKT_BUF_SIZE;
        g_dma_device_ppe->rx_chan[i]->control           = IFX_DMA_CH_ON;
    }
    for (i = 0; i < g_dma_device_ppe->num_tx_chan; i++) {
        // Support Re-Init
        g_dma_device_ppe->tx_chan[i]->no_cpu_data       = 0;
        g_dma_device_ppe->tx_chan[i]->peri_to_peri      = 0;
        g_dma_device_ppe->tx_chan[i]->req_irq_to_free   = -1;
        g_dma_device_ppe->tx_chan[i]->loopback_enable   = 0;
        g_dma_device_ppe->tx_chan[i]->loopback_channel_number   = 0;

        //
        if ( (i == 0) || (i == 1)) /* eth0 --> DMA Tx0 channel, eth1--> DMA Tx1 channel*/
            g_dma_device_ppe->tx_chan[i]->control       = IFX_DMA_CH_ON;
        else
            g_dma_device_ppe->tx_chan[i]->control       = IFX_DMA_CH_OFF;
    }

    g_dma_device_ppe->activate_poll     = dma_activate_poll;
    g_dma_device_ppe->inactivate_poll   = dma_inactivate_poll;

    ret = dma_device_register (g_dma_device_ppe);
    if ( ret != IFX_SUCCESS)
        dbg_dma("%s[%d]: Register with DMA core driver Failed!!!\n", __func__,__LINE__);
    else
    	dbg_dma("DMA setup successful\n");

    dump_dma_device(g_dma_device_ppe, "registered");

    return ret;
}


/*--------------------------------------------------*\
 * Shutdown DMA gracefully, before A5 E5 can be initialized
\*--------------------------------------------------*/
int dma_shutdown_gracefully(void) {

    unsigned long org_jiffies;

    if(!g_dma_device_ppe) {
    	dbg( "[%s] g_dma_device_ppe not setup -> nothing to do\n", __FUNCTION__);
    	return IFX_FAILURE;
    }

	dbg( "[%s] starting shutdown\n", __FUNCTION__);
    org_jiffies = jiffies;

	// (0) disable xmit
	g_stop_datapath = 1;

	// (1) block all incoming switch ports
	avmnet_swi_vr9_force_macs_down( avmnet_hw_config_entry->config );

    // (2) disable switch external MAC ports - keep CPU Port running
	disable_fdma_sdma(0, NUM_OF_PORTS_INCLUDE_CPU_PORT - 1);

	// (3) receive packets, until DMA is idle
    while ( ((IFX_REG_R32(DM_RXPGCNT) & 0x0FFF) != 0 || (IFX_REG_R32(DM_RXPKTCNT) & 0x0FFF) != 0 || (IFX_REG_R32(DS_RXPGCNT) & 0x0FFF) != 0) && jiffies - org_jiffies < HZ / 10 + 1 )
        schedule();
    if ( jiffies - org_jiffies > HZ / 10 )
        err("Can not clear DM_RXPGCNT/DM_RXPKTCNT/DS_RXPGCNT");

	// (4) disable DMA in Switch (MAC + CPU Ports)
	dbg( "[%s] shutting down FDMA & SDMA\n", __FUNCTION__);
	disable_fdma_sdma(0, NUM_OF_PORTS_INCLUDE_CPU_PORT);

	// (5) disable dma_channels
	dbg(  "[%s] disable dma channels\n", __FUNCTION__);
	disable_dma_channel();

	// (6) recover PMAC / FDMA defaults
    *PMAC_HD_CTL_REG = 0x0000074C;
    *FDMA_PCTRL_REG(6) &= ~0x02;

	// (7) unregister g_dma_device_ppe
	dbg(  "[%s] unregister g_dma_device_ppe\n", __FUNCTION__);
	dma_device_unregister(g_dma_device_ppe);

	// (8) dma_device_release g_dma_device_ppe
	dbg(  "[%s] unregister g_dma_device_ppe\n", __FUNCTION__);
	dma_device_release(g_dma_device_ppe);
	dbg(  "[%s] shutdown finished\n", __FUNCTION__);
  	return IFX_SUCCESS;
}
EXPORT_SYMBOL(dma_shutdown_gracefully);


void disable_fdma_sdma(int min_port, int max_port) {
	int j;
  	dbg("[%s] \n", __FUNCTION__);
	for (j = min_port; j < max_port ; j++) {
		ifx_ethsw_ll_DirectAccessWrite(NULL, (VR9_FDMA_PCTRL_EN_OFFSET + (j * 0x6)), VR9_FDMA_PCTRL_EN_SHIFT, VR9_FDMA_PCTRL_EN_SIZE, 0);
		ifx_ethsw_ll_DirectAccessWrite(NULL, (VR9_SDMA_PCTRL_PEN_OFFSET + (j * 0x6)), VR9_SDMA_PCTRL_PEN_SHIFT, VR9_SDMA_PCTRL_PEN_SIZE, 0);
	}
}

void enable_fdma_sdma(void) {
	int j;
  	dbg( "[%s] \n", __FUNCTION__);
	for (j =0; j < NUM_OF_PORTS_INCLUDE_CPU_PORT ; j++) {
		ifx_ethsw_ll_DirectAccessWrite(NULL, (VR9_FDMA_PCTRL_EN_OFFSET + (j * 0x6)), VR9_FDMA_PCTRL_EN_SHIFT, VR9_FDMA_PCTRL_EN_SIZE, 1);
		ifx_ethsw_ll_DirectAccessWrite(NULL, (VR9_SDMA_PCTRL_PEN_OFFSET + (j * 0x6)), VR9_SDMA_PCTRL_PEN_SHIFT, VR9_SDMA_PCTRL_PEN_SIZE, 1);
	}
}
EXPORT_SYMBOL(enable_fdma_sdma);

void show_fdma_sdma(void) {
	int j;
	int val = 0;
	for (j =0; j < NUM_OF_PORTS_INCLUDE_CPU_PORT ; j++) {
		val = 0;
		ifx_ethsw_ll_DirectAccessRead(NULL, (VR9_FDMA_PCTRL_EN_OFFSET + (j * 0x6)), VR9_FDMA_PCTRL_EN_SHIFT, VR9_FDMA_PCTRL_EN_SIZE, &val);
		dbg(  "[%s] port %d: fdma-state=%d\n", __FUNCTION__, j, val);
		val = 0;
		ifx_ethsw_ll_DirectAccessRead(NULL, (VR9_SDMA_PCTRL_PEN_OFFSET + (j * 0x6)), VR9_SDMA_PCTRL_PEN_SHIFT, VR9_SDMA_PCTRL_PEN_SIZE, &val);
		dbg( "[%s] port %d: sdma-state=%d\n", __FUNCTION__, j, val);
	}
}
EXPORT_SYMBOL(show_fdma_sdma);

/*--------------------------------------------------*\
 * Enable / Disable DMA Channels
\*--------------------------------------------------*/
static void enable_dma_channel(void) {
    struct dma_device_info* dma_dev=g_dma_device_ppe;
    int i;

    for(i=0; i<dma_dev->max_rx_chan_num; i++) {
        if ( (dma_dev->rx_chan[i])->control==IFX_DMA_CH_ON )
            dma_dev->rx_chan[i]->open(dma_dev->rx_chan[i]);
    }
}

/** Turn Off RX DMA channels */
static void disable_dma_channel() {
    struct dma_device_info* dma_dev=g_dma_device_ppe;
    int i;

    // if channels are running in loopback mode:
    // rx has to be switched of before tx

	dbg("[%s] turn off all rx channels\n", __func__);
    for (i=0; i<dma_dev->max_rx_chan_num; i++)
        dma_dev->rx_chan[i]->close(dma_dev->rx_chan[i]);

	dbg("[%s] turn off all tx channels\n", __func__);
	for (i = 0; i < dma_dev->max_tx_chan_num; i++)
		dma_dev->tx_chan[i]->close(dma_dev->tx_chan[i]);
}



/*--------------------------------------------------*\
 * DMA Polling
\*--------------------------------------------------*/
static void dma_activate_poll(struct dma_device_info *dma_dev __attribute__ ((unused))) {
    struct ifx_ppa_privdata *priv;
    int i;
    for (i = 0; i < num_registered_eth_dev ; i++){
        if(netif_running(g_eth_net_dev[i]) ) {
            priv = netdev_priv(g_eth_net_dev[i]);
            if ( napi_schedule_prep(&priv->avm_dev->napi) ) {
                __napi_schedule(&priv->avm_dev->napi);
            }
        }
    }
}

static void dma_inactivate_poll(struct dma_device_info *dma_dev __attribute__ ((unused)))
{
    struct ifx_ppa_privdata *priv;
    int i;
    for (i = 0; i < num_registered_eth_dev; i++){
        priv = netdev_priv(g_eth_net_dev[i]);
        if(netif_running(g_eth_net_dev[i]) ) {
            napi_complete( &priv->avm_dev->napi );
        }
    }
}


/**
* DMA Pseudo Interrupt handler.
* This function handle the DMA pseudo interrupts to handle the data packets Rx/Tx over DMA channels
* It will handle the following interrupts
*   RCV_INT: DMA receive the packet interrupt,So get from the PPE peripheral
*   TX_BUF_FULL_INT: TX channel descriptors are not availabe, so, stop the transmission
        and enable the Tx channel interrupt.
*   TRANSMIT_CPT_INT: Tx channel descriptors are availabe and resume the transmission and
        disable the Tx channel interrupt.
*/
int dma_intr_handler(struct dma_device_info* dma_dev,int status)
{
    struct net_device* dev;
    int i;

    switch(status) {
        case RCV_INT:
            switch_hw_receive(dma_dev);
            break;
        case TX_BUF_FULL_INT:
            for(i=0; i < num_registered_eth_dev ; i++){
                dev = g_eth_net_dev[i];

                netif_stop_queue(dev);
            }
            for(i=0;i<dma_dev->max_tx_chan_num;i++) {
                if((dma_dev->tx_chan[i])->control==IFX_DMA_CH_ON)
                    dma_dev->tx_chan[i]->enable_irq(dma_dev->tx_chan[i]);
                }
            break;
        case TRANSMIT_CPT_INT:
            for(i=0;i<dma_dev->max_tx_chan_num;i++) {
                dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
            }
            for(i=0; i < num_registered_eth_dev ; i++){
                dev = g_eth_net_dev[i];
                netif_wake_queue(dev);
            }
            break;
    }
    return IFX_SUCCESS;
}

/**
* Allocates the buffer for ethernet packet.
* This function is invoke when DMA callback function to be called
* to allocate a new buffer for Rx packets.
*/
unsigned char* sw_dma_buffer_alloc(int len __attribute__ ((unused)),
                                   int* byte_offset,void** opt)
{
    unsigned char *buffer=NULL;
    struct sk_buff *skb=NULL;
    int offset = 0;
    int dma_burst_len = g_dma_device_ppe->rx_burst_len <<2;
    /* for reserving 2 bytes in skb buffer, so, set offset 2 bytes infront of data pointer */
    *byte_offset=2;

    // dbg("do alloc size=%d ", ETH_PKT_BUF_SIZE + dma_burst_len);
    skb = dev_alloc_skb(ETH_PKT_BUF_SIZE + dma_burst_len);
    if (skb == NULL) {
        dbg_dma( "%s[%d]: Buffer allocation failed!!!\n", __func__,__LINE__);
        return NULL;
    }
    if(likely(skb)) {
        if(((u32)skb->data & (dma_burst_len -1)) != 0) {
            offset = ~((u32)skb->data+(dma_burst_len -1)) & (dma_burst_len -1);
        }
        if(offset != 0 ) {
            buffer = (unsigned char *)(skb->data+offset);
            skb_reserve(skb, offset);
        } else {
            buffer = (unsigned char*)(skb->data);
        }
        skb_reserve(skb, 2);
        *(int*)opt=(int)skb;
    }
    return buffer;
}

/*
 * Free skb buffer
 * This function frees a buffer previously allocated by the DMA buffer
 * alloc callback function.
 */
int sw_dma_buffer_free(unsigned char* dataptr,void* opt) {
    struct sk_buff *skb=NULL;

    if(opt==NULL){
        if(dataptr){
        	dbg_dma("free dataptr");
            kfree(dataptr);
        }
    }else {
        skb=(struct sk_buff*)opt;
        if(skb){
            dbg_dma("free dataptr");
            dev_kfree_skb_any(skb);
        }
    }


    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void switch_hw_receive(struct dma_device_info* dma_dev) {
	unsigned char* buf=NULL;
	int len=0 ;
	struct sk_buff *skb=NULL;
	avmnet_device_t *avm_dev = NULL;
	struct pmac_header *pheader;
	int sourcePortId;

	len = dma_device_read(dma_dev,&buf,(void**)&skb);

	dbg_dma( "[%s] dma_device_read len:%d, skb->len:%d\n",__func__,len, skb->len);

	if ((len >= 0x600) || (len < 64) ) {
		err( "%s[%d]: Packet is too large/small (%d)!!!\n", __func__,__LINE__,len);
		goto rx_err_exit;
	}
	if  (skb == NULL ) {
		err( "%s[%d]: Can't restore the Packet !!!\n", __func__,__LINE__);
		goto rx_err_exit;
	}
	/* do not remove CRC */
	// len -= 4;
	if (len > (skb->end - skb->tail)) {
		err( "%s[%d]: len:%d end:%p tail:%p Err!!!\n", __func__,__LINE__,(len+4), skb->end, skb->tail);
		goto rx_err_exit;
	}

	skb_put( skb, len );

	if (buf) {
		// dbg("rx len:%d\n",len);
		dump_skb(skb, DUMP_SKB_LEN, "switch_hw_receive raw", 0, 0, 0, 0);
	}

	pheader =  (struct pmac_header*)(buf + 2) ;
	dump_pmac_header(pheader, __FUNCTION__);
	sourcePortId = (pheader->SPPID) & 0x7 ;

	avm_dev = mac_nr_to_avm_dev( sourcePortId );
	// dbg( "[%s] sourcePort=%d dev=%p %s\n", __func__, sourcePortId, avm_dev, (avm_dev && avm_dev->device) ? avm_dev->device->name : "no name dev"  );

	if ( avm_dev && avm_dev->device && netif_running( avm_dev->device ) ) {
		int keep_len = 0;

		skb->dev = avm_dev->device;
		skb_pull( skb , 8);

		if (skb->len > 0)
        	keep_len = skb->len;

        skb->protocol = eth_type_trans( skb, avm_dev->device );
		dump_skb(skb, DUMP_SKB_LEN, "switch_hw_receive to netif_receive_skb", 0, 0, 0, 0);

		avm_dev->device_stats.rx_packets++;
        avm_dev->device_stats.rx_bytes += keep_len;
		netif_receive_skb( skb ) ; //Rueckgabewert wird von hw treibern stets ignoriert vgl. e1000
		return;
	}
rx_err_exit:
	err("rx_err_exit\n");
	if (skb){
		dbg_dma("drop ");
		if (avm_dev)
			avm_dev->device_stats.rx_dropped++;
		dev_kfree_skb_any(skb);
	}
	return ;
}



static int eth_poll(struct napi_struct *napi __attribute__ ((unused)), int work_to_do) {

	int work_done = 0;

#if defined(TRACE_RX_PATH)
    static int once = 5;
    if (once){
    	dump_stack();
    	once--;
    }
#endif

    dma_device_poll(g_dma_device_ppe, work_to_do, &work_done);
    return work_done;
}


/* Trasmit timeout */
void ifx_ppa_eth_tx_timeout(struct net_device *dev) {
    struct dma_device_info* dma_dev = g_dma_device_ppe;
    int i;

    dbg( "%s: transmit timed out, disable the dma channel irq\n", dev->name);

    for (i=0; i<dma_dev->max_tx_chan_num; i++) {
        dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
    }
    netif_wake_queue(dev);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int ifx_ppa_eth_hard_start_xmit(struct sk_buff *skb, struct net_device *dev) {
    int if_id;
    int qid = 0;

    // dbg("[%s] s\n", __FUNCTION__);
    if_id = get_eth_port(dev);
    if ( if_id < 0 )
        return -ENODEV;
#if 0
    if ( skb->priority >= NUM_ENTITY(g_eth_prio_queue_map[if_id]) )
        qid = g_eth_prio_queue_map[if_id][NUM_ENTITY(g_eth_prio_queue_map[if_id]) - 1];
    else
        qid = g_eth_prio_queue_map[if_id][skb->priority];
#endif

    eth_xmit(skb, if_id, 0, 2, qid); //  spid - CPU, qid - taken from prio_queue_map

    // dbg("[%s] e\n", __FUNCTION__);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static inline int eth_xmit(struct sk_buff *skb,
                           unsigned int eth_ifid,
                           int ch,
                           int spid __attribute__ ((unused)),
                           int prio __attribute__ ((unused))) {
    struct sw_eg_pkt_header pkth = {0};
    int len;
    unsigned int headroom;
    struct ifx_ppa_privdata *priv = NULL;
    avmnet_device_t *avm_dev = NULL;

    len = skb->len <= ETH_MIN_TX_PACKET_LENGTH ? ETH_MIN_TX_PACKET_LENGTH : skb->len;

#if defined(DEBUG_MIRROR_PROC) && DEBUG_MIRROR_PROC
    if ( g_mirror_netdev != NULL && (g_wan_itf & (1 << eth_ifid)) )
    {
        struct sk_buff *new_skb = skb_clone(skb, GFP_ATOMIC);

        if ( new_skb != NULL )
        {
            new_skb->dev = g_mirror_netdev;
            dev_queue_xmit(new_skb);
        }
    }
#endif

    g_dma_device_ppe->current_tx_chan = ch;

    dump_skb(skb, DUMP_SKB_LEN, "eth_xmit - raw data avm", eth_ifid, ch, 1, 0);

    if ( eth_ifid < num_registered_eth_dev ) {
        g_eth_net_dev[eth_ifid]->trans_start = jiffies;
        priv = netdev_priv(g_eth_net_dev[eth_ifid]);
        avm_dev = priv->avm_dev;
        avm_dev->device_stats.tx_packets++;
        avm_dev->device_stats.tx_bytes += len;
    }

	if( g_stop_datapath )
        goto ETH_XMIT_DROP;

    headroom = sizeof(struct sw_eg_pkt_header);

    if ( skb_headroom(skb) < headroom )
    {
        struct sk_buff *new_skb;

        new_skb = alloc_skb_tx(skb->len);
        if ( !new_skb )
            goto ETH_XMIT_DROP;
        else {
        	dbg_dma("headroom-bedarf:%d, headroom: %d, headroom_new_skb: %d, length of new skb: %d", headroom,  skb_headroom(skb), skb_headroom(new_skb),  skb->len);
            skb_put(new_skb, skb->len + sizeof(struct sw_eg_pkt_header));
            memcpy(new_skb->data + sizeof(struct sw_eg_pkt_header), skb->data, skb->len);
            dev_kfree_skb_any(skb);
            skb = new_skb;
        }
    }
    else
        skb_push(skb, sizeof(struct sw_eg_pkt_header));
    len += sizeof(struct sw_eg_pkt_header);

    pkth.dpid_en        = 1;
    pkth.dpid           = 1;    // TODO wird von PPA benutzt um eth0/eth1 zu unterscheiden
    pkth.spid           = 2;    //  CPU
    pkth.port_map_en    = 1;
    pkth.port_map_sel   = 1;
    pkth.port_map       = ( 1 << if_id_to_mac_nr( eth_ifid ) );
    pkth.lrn_dis        = 0;
    pkth.class_en       = 0;
    pkth.class          = 0;

    //dbg("port_map: %#x", (unsigned int)pkth.port_map);

#if 0
#if defined(AVM_DESTINATION_TEST) && AVM_DESTINATION_TEST
    pkth.dpid_en        = 1;
    pkth.dpid           = 1;
    pkth.spid           = spid;    //  CPU
    pkth.port_map_en    = 1;
    pkth.port_map_sel   = 1;
    pkth.port_map       = 1;
    pkth.lrn_dis        = 0;
    pkth.class_en       = 0;
    pkth.class          = 0;

#else
    pkth.spid           = spid;
    pkth.dpid           = eth_ifid;
    pkth.lrn_dis        = 0;
    pkth.class_en       = 1;
    pkth.class          = prio;
    if ( pkth.dpid < 2 )
        pkth.dpid_en    = g_egress_direct_forward_enable;
#endif
#endif

    memcpy(skb->data, &pkth, sizeof(struct sw_eg_pkt_header));

    if ( dma_device_write(g_dma_device_ppe,
                          skb->data,
                          len,
                          skb)
        != len )
        goto ETH_XMIT_DROP;

    return 0;

ETH_XMIT_DROP:
	dbg("drop");
    dev_kfree_skb_any(skb);
    if (avm_dev)
        avm_dev->device_stats.tx_dropped++;
    return -1;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

int ifx_ppa_eth_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd)
{
    int port;

    port = get_eth_port(dev);
    if ( port < 0 )
        return -ENODEV;

    switch ( cmd )
    {
    case SIOCETHTOOL:
        return ethtool_ioctl(dev, ifr);
#if 0 //TODO temporaer auskommentiert
    case SET_VLAN_COS:
        {
            struct vlan_cos_req vlan_cos_req;

            if ( copy_from_user(&vlan_cos_req, ifr->ifr_data, sizeof(struct vlan_cos_req)) )
                return -EFAULT;
        }
        break;
    case SET_DSCP_COS:
        {
            struct dscp_cos_req dscp_cos_req;

            if ( copy_from_user(&dscp_cos_req, ifr->ifr_data, sizeof(struct dscp_cos_req)) )
                return -EFAULT;
        }
        break;
    case ETH_MAP_PKT_PRIO_TO_Q:
        {
            struct ppe_prio_q_map cmd;

            if ( copy_from_user(&cmd, ifr->ifr_data, sizeof(cmd)) )
                return -EFAULT;

            if ( cmd.pkt_prio < 0 || cmd.pkt_prio >= (int) NUM_ENTITY(g_eth_prio_queue_map[port]) )
                return -EINVAL;

            if ( cmd.qid < 0 )
                return -EINVAL;
            if ( cmd.qid >= ((g_wan_itf & (1 << port)) && g_wanqos_en && (g_eth_wan_mode == 3) ? g_wanqos_en : 4) )
                return -EINVAL;

            g_eth_prio_queue_map[port][cmd.pkt_prio] = cmd.qid;
        }
        break;
#endif
    default:
        return -EOPNOTSUPP;
    }

    return 0;
}

/*  Description:
 *    Handle ioctl command SIOCETHTOOL.
 *  Input:
 *    dev --- struct net_device *, device responsing to the command.
 *    ifr --- struct ifreq *, interface request structure to pass parameters
 *            or result.
 *  Output:
 *    int --- 0:    Success
 *            else: Error Code (-EFAULT, -EOPNOTSUPP)
 */
static inline int ethtool_ioctl(struct net_device *dev __attribute__ ((unused)), struct ifreq *ifr)
{
    struct ethtool_cmd cmd;

    if ( copy_from_user(&cmd, ifr->ifr_data, sizeof(cmd)) )
        return -EFAULT;

    switch ( cmd.cmd )
    {
    case ETHTOOL_GSET:      /*  get hardware information        */
        {
            memset(&cmd, 0, sizeof(cmd));



            if ( copy_to_user(ifr->ifr_data, &cmd, sizeof(cmd)) )
                return -EFAULT;
        }
        break;
    case ETHTOOL_SSET:      /*  force the speed and duplex mode */
        {
            if ( !capable(CAP_NET_ADMIN) )
                return -EPERM;

            if ( cmd.autoneg == AUTONEG_ENABLE )
            {
                /*  set property and start autonegotiation                                  */
                /*  have to set mdio advertisement register and restart autonegotiation     */
                /*  which is a very rare case, put it to future development if necessary.   */
            }
            else
            {
            }
        }
        break;
    case ETHTOOL_GDRVINFO:  /*  get driver information          */
        {
            struct ethtool_drvinfo info;
            char str[32];

            memset(&info, 0, sizeof(info));
            strncpy(info.driver, "AVM Treiber", sizeof(info.driver) - 1);
            strncpy(info.fw_version, str, sizeof(info.fw_version) - 1);
            strncpy(info.bus_info, "N/A", sizeof(info.bus_info) - 1);
            info.regdump_len = 0;
            info.eedump_len = 0;
            info.testinfo_len = 0;
            if ( copy_to_user(ifr->ifr_data, &info, sizeof(info)) )
                return -EFAULT;
        }
        break;
    case ETHTOOL_NWAY_RST:  /*  restart auto negotiation        */
        break;
    default:
        return -EOPNOTSUPP;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * little helper functions
\*------------------------------------------------------------------------------------------*/

static inline struct sk_buff *alloc_skb_tx(int len)
{
    struct sk_buff *skb;

    dbg_dma("headroom?!");
    skb = dev_alloc_skb(len + DMA_ALIGNMENT * 2);
    if ( skb )
    {
        skb_reserve(skb, (
        		            ~( (u32)skb->data + (DMA_ALIGNMENT - 1) )
        		            & (DMA_ALIGNMENT - 1)
        		          ) + DMA_ALIGNMENT
        		    );
        *((u32 *)skb->data - 1) = (u32)skb;
#ifndef CONFIG_MIPS_UNCACHED
        dma_cache_wback((u32)skb->data - sizeof(u32), sizeof(u32));
#endif
    }

    return skb;
}

#if defined(DEBUG_DUMP_FLAG_HEADER) && DEBUG_DUMP_FLAG_HEADER
void dump_flag_header(int fwcode, struct flag_header *header,
		const char *title, int ch, int is_wlan __attribute__ ((unused))) {
//    static char * mpoa_type_str[] = {
//        "EoA w/o FCS",
//        "EoA w FCS",
//        "PPPoA",
//        "IPoA"
//    };
	static char * is_vlan_str[] = { "nil", "single tag", "double tag",
			"reserved" };

	if (!(g_dbg_datapath & DBG_ENABLE_MASK_DUMP_FLAG_HEADER) && ch >= 0)
		return;

	if (ch >= 0)
		printk("%s (ch %d)\n", title, ch);
	else
		printk("%s\n", title);

	switch (fwcode) {
	case FWCODE_ROUTING_BRIDGING_ACC_A4:
	case FWCODE_ROUTING_ACC_A5:
    case FWCODE_ROUTING_ACC_D5:
        {
            printk("  ipv4_rout_vld  = %Xh (%s)\n", (u32) header->ipv4_rout_vld,
                    header->ipv4_rout_vld ? "routing" : "bridging");
            printk("  ipv4_mc_vld    = %Xh (%s)\n", (u32) header->ipv4_mc_vld,
                    header->ipv4_mc_vld ? "multicast" : "uni-cast");
            printk("  proc_type      = %Xh (%s)\n", (u32) header->proc_type,
                    header->proc_type ? "bridging" : "routing");
            printk("  tcpudp_err     = %Xh\n", (u32) header->tcpudp_err);
            printk("  tcpudp_chk     = %Xh\n", (u32) header->tcpudp_chk);
            printk("  is_udp         = %Xh\n", (u32) header->is_udp);
            printk("  is_tcp         = %Xh\n", (u32) header->is_tcp);
            printk("  ip_inner_offset   = %Xh\n", (u32)header->ip_inner_offset);
            printk("  is_pppoes         = %Xh\n", (u32)header->is_pppoes);
            printk("  is_inner_ipv6     = %Xh\n", (u32)header->is_inner_ipv6);
            printk("  is_inner_ipv4     = %Xh\n", (u32)header->is_inner_ipv4);
            printk("  is_vlan           = %Xh (%s)\n", (u32)header->is_vlan, is_vlan_str[header->is_vlan]);
            printk("  rout_index        = %Xh\n", (u32)header->rout_index);

            printk("  dest_list      = %Xh\n", (u32)header->dest_list);
            printk("  src_itf        = %Xh\n", (u32)header->src_itf);
            printk("  tcp_rstfin     = %Xh\n", (u32)header->tcp_rstfin);
            printk("  dsl_wanqid            = %Xh\n", (u32)header->qid);
            printk("  temp_dest_list = %Xh\n", (u32)header->temp_dest_list);
            printk("  src_dir        = %Xh (from %s side)\n", (u32)header->src_dir, header->src_dir ? "WAN" : "LAN");
            printk("  acc_done       = %Xh\n", (u32)header->acc_done);
            printk("  is_outer_ipv6     = %Xh\n", (u32)header->is_outer_ipv6);
            printk("  is_outer_ipv4     = %Xh\n", (u32)header->is_outer_ipv4);
            printk("  is_tunnelled      = %Xh\n", (u32)header->is_tunnel);
            printk("  packet length     = %Xh\n", (u32)header->pkt_len);
            printk("  pl_byteoff        = %Xh\n", (u32)header->pl_byteoff);
            printk("  mpoa type         = %Xh\n", (u32)header->mpoa_type);
            printk("  ip_outer_offset     = %Xh\n", (u32)header->ip_outer_offset);
        }
		break;
	}
}
EXPORT_SYMBOL(dump_flag_header);
#endif

#if defined(DEBUG_DUMP_PMAC_HEADER) && DEBUG_DUMP_PMAC_HEADER

void dump_pmac_header(struct pmac_header *header,
		const char *title) {
	if (!(g_dbg_datapath & DBG_ENABLE_MASK_DUMP_PMAC_HEADER))
		return;

	printk("%s\n", title);
	printk(" ip offset = %#x\n", (u32) header->IPOFF);
	printk(" portmap   = %#x\n", (u32) header->PORTMAP);
	printk(" slpid     = %#x\n", (u32) header->SLPID);
	printk(" is tagged = %#x\n", (u32) header->IS_TAG);
	printk(" PPPoES    = %#x\n", (u32) header->PPPoES);
	printk(" ipv4      = %#x\n", (u32) header->IPv4);
	printk(" ipv6      = %#x\n", (u32) header->IPv6);
	printk(" mirrored  = %#x\n", (u32) header->MRR);
	printk(" PKTLEN HI = %#x\n", (u32) header->PKT_LEN_HI);
	printk(" PKTLEN LO = %#x\n", (u32) header->PKT_LEN_LO);
	printk(" SPPID     = %#x\n", (u32) header->SPPID);
	printk(" Eg Tr Cl  = %#x\n", (u32) header->Eg_Tr_CLASS);

}
EXPORT_SYMBOL(dump_pmac_header);
#endif


#if defined(DEBUG_DUMP_SKB) && DEBUG_DUMP_SKB
void dump_skb(struct sk_buff *skb, u32 len, char *title, int port, int ch, int is_tx, int enforce) {
    unsigned int i;

    if ( !enforce && !(g_dbg_datapath & (is_tx ? DBG_ENABLE_MASK_DUMP_SKB_TX : DBG_ENABLE_MASK_DUMP_SKB_RX)) )
        return;

    if ( skb->len < len )
        len = skb->len;

    if ( len > ETH_PKT_BUF_SIZE )
    {
        printk("too big data length: skb = %08x, skb->data = %08x, skb->len = %d\n", (u32)skb, (u32)skb->data, skb->len);
        return;
    }

    if ( ch >= 0 )
        printk("%s (port %d, ch %d)\n", title, port, ch);
    else
        printk("%s\n", title);
    printk("  skb->data = %08X, skb->tail = %08X, skb->len = %d\n", (u32)skb->data, (u32)skb->tail, (int)skb->len);
    for ( i = 1; i <= len; i++ )
    {
        if ( i % 16 == 1 )
            printk("  %4d:", i - 1);
        printk(" %02X", (int)(*((char*)skb->data + i - 1) & 0xFF));
        if ( i % 16 == 0 )
            printk("\n");
    }
    if ( (i - 1) % 16 != 0 )
        printk("\n");
}
EXPORT_SYMBOL(dump_skb);
#endif

int mac_entry_setting(unsigned char *mac __attribute__ ((unused)),
                      uint32_t fid __attribute__ ((unused)),
                      uint32_t portid __attribute__ ((unused)),
                      uint32_t agetime __attribute__ ((unused)),
                      uint32_t st_entry __attribute__ ((unused)),
                      uint32_t action __attribute__ ((unused)))
{
    return IFX_SUCCESS;
}

EXPORT_SYMBOL(mac_entry_setting);

static inline void ignore_space(char **p, int *len) {
	while (*len && (**p <= ' ' || **p == ':' || **p == '.' || **p == ',')) {
		(*p)++;
		(*len)--;
	}
}

static inline int stricmp(const char *p1, const char *p2) {
	int c1, c2;

	while (*p1 && *p2) {
		c1 = *p1 >= 'A' && *p1 <= 'Z' ? *p1 + 'a' - 'A' : *p1;
		c2 = *p2 >= 'A' && *p2 <= 'Z' ? *p2 + 'a' - 'A' : *p2;
		if ((c1 -= c2))
			return c1;
		p1++;
		p2++;
	}

	return *p1 - *p2;
}

static inline int strincmp(const char *p1, const char *p2, int n) {
	int c1 = 0, c2;

	while (n && *p1 && *p2) {
		c1 = *p1 >= 'A' && *p1 <= 'Z' ? *p1 + 'a' - 'A' : *p1;
		c2 = *p2 >= 'A' && *p2 <= 'Z' ? *p2 + 'a' - 'A' : *p2;
		if ((c1 -= c2))
			return c1;
		p1++;
		p2++;
		n--;
	}

	return n ? *p1 - *p2 : c1;
}

static inline int get_token(char **p1, char **p2, int *len, int *colon) {
	int tlen = 0;

	while (*len
			&& !((**p1 >= 'A' && **p1 <= 'Z') || (**p1 >= 'a' && **p1 <= 'z')
					|| (**p1 >= '0' && **p1 <= '9'))) {
		(*p1)++;
		(*len)--;
	}
	if (!*len)
		return 0;

	if (*colon) {
		*colon = 0;
		*p2 = *p1;
		while (*len && **p2 > ' ' && **p2 != ',') {
			if (**p2 == ':') {
				*colon = 1;
				break;
			}
			(*p2)++;
			(*len)--;
			tlen++;
		}
		**p2 = 0;
	} else {
		*p2 = *p1;
		while (*len && **p2 > ' ' && **p2 != ',') {
			(*p2)++;
			(*len)--;
			tlen++;
		}
		**p2 = 0;
	}

	return tlen;
}

static inline int get_number(char **p, int *len, int is_hex) {
	int ret = 0;
	int n = 0;

	if ((*p)[0] == '0' && (*p)[1] == 'x') {
		is_hex = 1;
		(*p) += 2;
		(*len) -= 2;
	}

	if (is_hex) {
		while (*len
				&& ((**p >= '0' && **p <= '9') || (**p >= 'a' && **p <= 'f')
						|| (**p >= 'A' && **p <= 'F'))) {
			if (**p >= '0' && **p <= '9')
				n = **p - '0';
			else if (**p >= 'a' && **p <= 'f')
				n = **p - 'a' + 10;
			else if (**p >= 'A' && **p <= 'F')
				n = **p - 'A' + 10;
			ret = (ret << 4) | n;
			(*p)++;
			(*len)--;
		}
	} else {
		while (*len && **p >= '0' && **p <= '9') {
			n = **p - '0';
			ret = ret * 10 + n;
			(*p)++;
			(*len)--;
		}
	}

	return ret;
}

#if defined(ENABLE_DBG_PROC) && ENABLE_DBG_PROC

#if defined(DEBUG_PP32_PROC) && DEBUG_PP32_PROC
static int proc_read_pp32(char *page, char **start __attribute__ ((unused)),
		off_t off __attribute__((unused)), int count __attribute__ ((unused)), int *eof,
		void *data __attribute__ ((unused))) {
	static const char *stron = " on";
	static const char *stroff = "off";

	int len = 0;
	int cur_context;
	int f_stopped;
	char str[256];
	char strlength;
	unsigned int i, j;

	int pp32;

	for (pp32 = 0; pp32 < 2; pp32++) {
		f_stopped = 0;

		len += sprintf(page + len, "===== pp32 core %d =====\n", pp32);

		if ((*PP32_FREEZE & (1 << (pp32 << 4))) != 0) {
			sprintf(str, "freezed");
			f_stopped = 1;
		} else if (PP32_CPU_USER_STOPPED(pp32)
				|| PP32_CPU_USER_BREAKIN_RCV(pp32)
				|| PP32_CPU_USER_BREAKPOINT_MET(pp32)) {
			strlength = 0;
			if (PP32_CPU_USER_STOPPED(pp32))
				strlength += sprintf(str + strlength, "stopped");
			if (PP32_CPU_USER_BREAKPOINT_MET(pp32))
				strlength += sprintf(str + strlength,
						strlength ? " | breakpoint" : "breakpoint");
			if (PP32_CPU_USER_BREAKIN_RCV(pp32))
				strlength += sprintf(str + strlength,
						strlength ? " | breakin" : "breakin");
			f_stopped = 1;
		} else if (PP32_CPU_CUR_PC(pp32) == PP32_CPU_CUR_PC(pp32)) {
			unsigned int pc_value[64] = { 0 };

			f_stopped = 1;
			for (i = 0; f_stopped && i < NUM_ENTITY(pc_value); i++) {
				pc_value[i] = PP32_CPU_CUR_PC(pp32);
				for (j = 0; j < i; j++)
					if (pc_value[j] != pc_value[i]) {
						f_stopped = 0;
						break;
					}
			}
			if (f_stopped)
				sprintf(str, "hang");
		}
		if (!f_stopped)
			sprintf(str, "running");
		cur_context = PP32_BRK_CUR_CONTEXT(pp32);
		len += sprintf(page + len, "Context: %d, PC: 0x%04x, %s\n", cur_context,
				PP32_CPU_CUR_PC(pp32), str);

		if (PP32_CPU_USER_BREAKPOINT_MET(pp32)) {
			strlength = 0;
			if (PP32_BRK_PC_MET(pp32, 0))
				strlength += sprintf(str + strlength, "pc0");
			if (PP32_BRK_PC_MET(pp32, 1))
				strlength += sprintf(str + strlength,
						strlength ? " | pc1" : "pc1");
			if (PP32_BRK_DATA_ADDR_MET(pp32, 0))
				strlength += sprintf(str + strlength,
						strlength ? " | daddr0" : "daddr0");
			if (PP32_BRK_DATA_ADDR_MET(pp32, 1))
				strlength += sprintf(str + strlength,
						strlength ? " | daddr1" : "daddr1");
			if (PP32_BRK_DATA_VALUE_RD_MET(pp32, 0)) {
				strlength += sprintf(str + strlength,
						strlength ? " | rdval0" : "rdval0");
				if (PP32_BRK_DATA_VALUE_RD_LO_EQ(pp32, 0)) {
					if (PP32_BRK_DATA_VALUE_RD_GT_EQ(pp32, 0))
						strlength += sprintf(str + strlength, " ==");
					else
						strlength += sprintf(str + strlength, " <=");
				} else if (PP32_BRK_DATA_VALUE_RD_GT_EQ(pp32, 0))
					strlength += sprintf(str + strlength, " >=");
			}
			if (PP32_BRK_DATA_VALUE_RD_MET(pp32, 1)) {
				strlength += sprintf(str + strlength,
						strlength ? " | rdval1" : "rdval1");
				if (PP32_BRK_DATA_VALUE_RD_LO_EQ(pp32, 1)) {
					if (PP32_BRK_DATA_VALUE_RD_GT_EQ(pp32, 1))
						strlength += sprintf(str + strlength, " ==");
					else
						strlength += sprintf(str + strlength, " <=");
				} else if (PP32_BRK_DATA_VALUE_RD_GT_EQ(pp32, 1))
					strlength += sprintf(str + strlength, " >=");
			}
			if (PP32_BRK_DATA_VALUE_WR_MET(pp32, 0)) {
				strlength += sprintf(str + strlength,
						strlength ? " | wtval0" : "wtval0");
				if (PP32_BRK_DATA_VALUE_WR_LO_EQ(pp32, 0)) {
					if (PP32_BRK_DATA_VALUE_WR_GT_EQ(pp32, 0))
						strlength += sprintf(str + strlength, " ==");
					else
						strlength += sprintf(str + strlength, " <=");
				} else if (PP32_BRK_DATA_VALUE_WR_GT_EQ(pp32, 0))
					strlength += sprintf(str + strlength, " >=");
			}
			if (PP32_BRK_DATA_VALUE_WR_MET(pp32, 1)) {
				strlength += sprintf(str + strlength,
						strlength ? " | wtval1" : "wtval1");
				if (PP32_BRK_DATA_VALUE_WR_LO_EQ(pp32, 1)) {
					if (PP32_BRK_DATA_VALUE_WR_GT_EQ(pp32, 1))
						strlength += sprintf(str + strlength, " ==");
					else
						strlength += sprintf(str + strlength, " <=");
				} else if (PP32_BRK_DATA_VALUE_WR_GT_EQ(pp32, 1))
					strlength += sprintf(str + strlength, " >=");
			}
			len += sprintf(page + len, "break reason: %s\n", str);
		}

		if (f_stopped) {
			len += sprintf(page + len,
					"General Purpose Register (Context %d):\n", cur_context);
			for (i = 0; i < 4; i++) {
				for (j = 0; j < 4; j++)
					len +=
							sprintf(
									page + len,
									"   %2d: %08x",
									i + j * 4,
									*PP32_GP_CONTEXTi_REGn(pp32, cur_context, i + j * 4));
				len += sprintf(page + len, "\n");
			}
		}

		len += sprintf(page + len, "break out on: break in - %s, stop - %s\n",
				PP32_CTRL_OPT_BREAKOUT_ON_BREAKIN(pp32) ? stron : stroff,
				PP32_CTRL_OPT_BREAKOUT_ON_STOP(pp32) ? stron : stroff);
		len += sprintf(page + len,
				"     stop on: break in - %s, break point - %s\n",
				PP32_CTRL_OPT_STOP_ON_BREAKIN(pp32) ? stron : stroff,
				PP32_CTRL_OPT_STOP_ON_BREAKPOINT(pp32) ? stron : stroff);
		len += sprintf(page + len, "breakpoint:\n");
		len += sprintf(page + len, "     pc0: 0x%08x, %s\n",
				*PP32_BRK_PC(pp32, 0),
				PP32_BRK_GRPi_PCn(pp32, 0, 0) ? "group 0" : "off");
		len += sprintf(page + len, "     pc1: 0x%08x, %s\n",
				*PP32_BRK_PC(pp32, 1),
				PP32_BRK_GRPi_PCn(pp32, 1, 1) ? "group 1" : "off");
		len += sprintf(page + len, "  daddr0: 0x%08x, %s\n",
				*PP32_BRK_DATA_ADDR(pp32, 0),
				PP32_BRK_GRPi_DATA_ADDRn(pp32, 0, 0) ? "group 0" : "off");
		len += sprintf(page + len, "  daddr1: 0x%08x, %s\n",
				*PP32_BRK_DATA_ADDR(pp32, 1),
				PP32_BRK_GRPi_DATA_ADDRn(pp32, 1, 1) ? "group 1" : "off");
		len += sprintf(page + len, "  rdval0: 0x%08x\n",
				*PP32_BRK_DATA_VALUE_RD(pp32, 0));
		len += sprintf(page + len, "  rdval1: 0x%08x\n",
				*PP32_BRK_DATA_VALUE_RD(pp32, 1));
		len += sprintf(page + len, "  wrval0: 0x%08x\n",
				*PP32_BRK_DATA_VALUE_WR(pp32, 0));
		len += sprintf(page + len, "  wrval1: 0x%08x\n",
				*PP32_BRK_DATA_VALUE_WR(pp32, 1));
	}

	*eof = 1;
	ASSERT(len <= 4096, "proc read buffer overflow");

	return len;
}

static int proc_write_pp32(struct file *file __attribute__ ((unused)),
		const char *buf, unsigned long count,
		void *data __attribute__ ((unused))) {
	char *p;
	u32 addr;

	int len, rlen;

	int pp32 = 0;

	len = count < sizeof(common_proc_read_buff) ?
			count : sizeof(common_proc_read_buff) - 1;
	rlen = len - copy_from_user(common_proc_read_buff, buf, len);
	while (rlen && common_proc_read_buff[rlen - 1] <= ' ')
		rlen--;
	common_proc_read_buff[rlen] = 0;
	for (p = common_proc_read_buff; *p && *p <= ' '; p++, rlen--)
		;
	if (!*p)
		return 0;

	if (strincmp(p, "pp32 ", 5) == 0) {
		p += 5;
		rlen -= 5;

		while (rlen > 0 && *p >= '0' && *p <= '9') {
			pp32 += *p - '0';
			p++;
			rlen--;
		}
		while (rlen > 0 && *p && *p <= ' ') {
			p++;
			rlen--;
		}
	}

	if (stricmp(p, "restart") == 0)
		*PP32_FREEZE &= ~(1 << (pp32 << 4));
	else if (stricmp(p, "freeze") == 0)
		*PP32_FREEZE |= 1 << (pp32 << 4);
	else if (stricmp(p, "start") == 0)
		*PP32_CTRL_CMD(pp32) = PP32_CTRL_CMD_RESTART;
	else if (stricmp(p, "stop") == 0)
		*PP32_CTRL_CMD(pp32) = PP32_CTRL_CMD_STOP;
	else if (stricmp(p, "step") == 0)
		*PP32_CTRL_CMD(pp32) = PP32_CTRL_CMD_STEP;
	else if (strincmp(p, "pc0 ", 4) == 0) {
		p += 4;
		rlen -= 4;
		if (stricmp(p, "off") == 0) {
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_PCn_OFF(0, 0);
			*PP32_BRK_PC_MASK(pp32, 0) = PP32_BRK_CONTEXT_MASK_EN;
			*PP32_BRK_PC(pp32, 0) = 0;
		} else {
			addr = get_number(&p, &rlen, 1);
			*PP32_BRK_PC(pp32, 0) = addr;
			*PP32_BRK_PC_MASK(pp32, 0) = PP32_BRK_CONTEXT_MASK_EN
					| PP32_BRK_CONTEXT_MASK(0) | PP32_BRK_CONTEXT_MASK(1)
					| PP32_BRK_CONTEXT_MASK(2) | PP32_BRK_CONTEXT_MASK(3);
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_PCn_ON(0, 0);
		}
	} else if (strincmp(p, "pc1 ", 4) == 0) {
		p += 4;
		rlen -= 4;
		if (stricmp(p, "off") == 0) {
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_PCn_OFF(1, 1);
			*PP32_BRK_PC_MASK(pp32, 1) = PP32_BRK_CONTEXT_MASK_EN;
			*PP32_BRK_PC(pp32, 1) = 0;
		} else {
			addr = get_number(&p, &rlen, 1);
			*PP32_BRK_PC(pp32, 1) = addr;
			*PP32_BRK_PC_MASK(pp32, 1) = PP32_BRK_CONTEXT_MASK_EN
					| PP32_BRK_CONTEXT_MASK(0) | PP32_BRK_CONTEXT_MASK(1)
					| PP32_BRK_CONTEXT_MASK(2) | PP32_BRK_CONTEXT_MASK(3);
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_PCn_ON(1, 1);
		}
	} else if (strincmp(p, "daddr0 ", 7) == 0) {
		p += 7;
		rlen -= 7;
		if (stricmp(p, "off") == 0) {
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_DATA_ADDRn_OFF(0, 0);
			*PP32_BRK_DATA_ADDR_MASK(pp32, 0) = PP32_BRK_CONTEXT_MASK_EN;
			*PP32_BRK_DATA_ADDR(pp32, 0) = 0;
		} else {
			addr = get_number(&p, &rlen, 1);
			*PP32_BRK_DATA_ADDR(pp32, 0) = addr;
			*PP32_BRK_DATA_ADDR_MASK(pp32, 0) = PP32_BRK_CONTEXT_MASK_EN
					| PP32_BRK_CONTEXT_MASK(0) | PP32_BRK_CONTEXT_MASK(1)
					| PP32_BRK_CONTEXT_MASK(2) | PP32_BRK_CONTEXT_MASK(3);
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_DATA_ADDRn_ON(0, 0);
		}
	} else if (strincmp(p, "daddr1 ", 7) == 0) {
		p += 7;
		rlen -= 7;
		if (stricmp(p, "off") == 0) {
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_DATA_ADDRn_OFF(1, 1);
			*PP32_BRK_DATA_ADDR_MASK(pp32, 1) = PP32_BRK_CONTEXT_MASK_EN;
			*PP32_BRK_DATA_ADDR(pp32, 1) = 0;
		} else {
			addr = get_number(&p, &rlen, 1);
			*PP32_BRK_DATA_ADDR(pp32, 1) = addr;
			*PP32_BRK_DATA_ADDR_MASK(pp32, 1) = PP32_BRK_CONTEXT_MASK_EN
					| PP32_BRK_CONTEXT_MASK(0) | PP32_BRK_CONTEXT_MASK(1)
					| PP32_BRK_CONTEXT_MASK(2) | PP32_BRK_CONTEXT_MASK(3);
			*PP32_BRK_TRIG(pp32) = PP32_BRK_GRPi_DATA_ADDRn_ON(1, 1);
		}
	} else {

		printk("echo \"<command>\" > /proc/eth/pp32\n");
		printk("  command:\n");
		printk("    start  - run pp32\n");
		printk("    stop   - stop pp32\n");
		printk("    step   - run pp32 with one step only\n");
		printk("    pc0    - pc0 <addr>/off, set break point PC0\n");
		printk("    pc1    - pc1 <addr>/off, set break point PC1\n");
		printk(
				"    daddr0 - daddr0 <addr>/off, set break point data address 0\n");
		printk(
				"    daddr0 - daddr1 <addr>/off, set break point data address 1\n");
		printk("    help   - print this screen\n");
	}

	if (*PP32_BRK_TRIG(pp32))
		*PP32_CTRL_OPT(pp32) = PP32_CTRL_OPT_STOP_ON_BREAKPOINT_ON;
	else
		*PP32_CTRL_OPT(pp32) = PP32_CTRL_OPT_STOP_ON_BREAKPOINT_OFF;

	return count;
}
#endif


static int proc_read_dbg(char *page,
                         char **start __attribute__ ((unused)),
                         off_t off,
                         int count __attribute__ ((unused)),
                         int *eof,
                         void *data __attribute__ ((unused))){
	int len = 0;

    len += sprintf(page + off + len, "error print      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_ERR)              ? "enabled" : "disabled");
    len += sprintf(page + off + len, "debug print      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DEBUG_PRINT)      ? "enabled" : "disabled");
    len += sprintf(page + off + len, "assert           - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_ASSERT)           ? "enabled" : "disabled");
    len += sprintf(page + off + len, "dump rx skb      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_SKB_RX)      ? "enabled" : "disabled");
    len += sprintf(page + off + len, "dump tx skb      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_SKB_TX)      ? "enabled" : "disabled");
    len += sprintf(page + off + len, "dump flag header - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_FLAG_HEADER) ? "enabled" : "disabled");
    len += sprintf(page + off + len, "dump init        - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_INIT)        ? "enabled" : "disabled");
    len += sprintf(page + off + len, "mac swap         - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_MAC_SWAP)         ? "enabled" : "disabled");
    len += sprintf(page + off + len, "dump pmac header - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_PMAC_HEADER) ? "enabled" : "disabled");
	len += sprintf(page + off + len, "dump qos         - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_QOS)         ? "enabled" : "disabled");
	len += sprintf(page + off + len, "debug dma        - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DEBUG_DMA) ?        "enabled" : "disabled");
	len += sprintf(page + off + len, "dump atm tx      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_ATM_TX) ?      "enabled" : "disabled");
	len += sprintf(page + off + len, "dump atm rx      - %s\n", (g_dbg_datapath & DBG_ENABLE_MASK_DUMP_ATM_RX) ?      "enabled" : "disabled");
#if defined(ENABLE_FW_MODULE_TEST) && ENABLE_FW_MODULE_TEST
	len += sprintf(page + off + len, "A5: FW Mode          - DSL WAN\n");
	len += sprintf(page + off + len, "A5: WAN Hash Algo    - %s\n", (ppe_wan_hash_algo) ? "Algo 1" : "Algo 0");
	len += sprintf(page + off + len, "A5: ACC Protocol     - %s\n", (acc_proto) ? "TCP" : "UDP");
	len += sprintf(page + off + len, "A5: MPoA Type        - EoA1\n");
#endif

#if defined(ENABLE_FW_MODULE_TEST) && ENABLE_FW_MODULE_TEST
    len += sprintf(page + off + len, "E5: ipv6             - %s\n", (ipv6_en)             ? "enabled"  : "disabled");
    len += sprintf(page + off + len, "E5: fw_mode          - %s\n", (ppe_fw_mode)        ? "mix_mode" : "normal_mode");
    len += sprintf(page + off + len, "E5: wan_hash_algo    - %s\n", (ppe_wan_hash_algo)   ? "Algo 1"   : "Algo 0");
    len += sprintf(page + off + len, "E5: acc_protocol     - %s\n", (acc_proto)        ? "TCP" : "UDP");
#endif

	*eof = 1;

	return len;
}

static int proc_write_dbg(struct file *file __attribute__ ((unused)),
                          const char *buf,
                          unsigned long count,
                          void *data __attribute__ ((unused)))
{
    static const char *dbg_enable_mask_str[] = {
        " error print",
        " err",
        " debug print",
        " dbg",
        " assert",
        " assert",
        " dump rx skb",
        " rx",
        " dump tx skb",
        " tx",
        " dump flag header",
        " flag",
        " dump init",
        " init",
        " mac swap",
        " swap",
        " dump pmac header",
        " pmac",
		" dump qos",
		" qos",
		" debug dma",
		" dma",
		" dump atm tx",
		" atmtx",
		" dump atm rx",
		" atmrx",
        " all"
    };
    static const int dbg_enable_mask_str_len[] = {
        12, 4,
        12, 4,
        7,  7,
        12, 3,
        12, 3,
        17, 5,
        10, 5,
        9,  5,
        17, 5,
         9,	4,
        10,	4,
        12,	6,
        12,	6,
        4
    };
    u32 dbg_enable_mask[] = {
        DBG_ENABLE_MASK_ERR,
        DBG_ENABLE_MASK_DEBUG_PRINT,
        DBG_ENABLE_MASK_ASSERT,
        DBG_ENABLE_MASK_DUMP_SKB_RX,
        DBG_ENABLE_MASK_DUMP_SKB_TX,
        DBG_ENABLE_MASK_DUMP_FLAG_HEADER,
        DBG_ENABLE_MASK_DUMP_INIT,
        DBG_ENABLE_MASK_MAC_SWAP,
        DBG_ENABLE_MASK_DUMP_PMAC_HEADER,
        DBG_ENABLE_MASK_DUMP_QOS,
        DBG_ENABLE_MASK_DEBUG_DMA,
        DBG_ENABLE_MASK_DUMP_ATM_TX,
        DBG_ENABLE_MASK_DUMP_ATM_RX,
        DBG_ENABLE_MASK_ALL & ~DBG_ENABLE_MASK_MAC_SWAP
    };

    char *p;

    int len, rlen;

    int f_enable = 0;
    unsigned int i;

    len = count < sizeof(common_proc_read_buff) ? count : sizeof(common_proc_read_buff) - 1;
    rlen = len - copy_from_user(common_proc_read_buff, buf, len);
    while ( rlen && common_proc_read_buff[rlen - 1] <= ' ' )
        rlen--;
    common_proc_read_buff[rlen] = 0;
    for ( p = common_proc_read_buff; *p && *p <= ' '; p++, rlen-- );
    if ( !*p )
    {
        return 0;
    }

  #if defined(ENABLE_FW_MODULE_TEST) && ENABLE_FW_MODULE_TEST
    if ( strincmp(p, "enable_ipv6", 11) == 0 ) {
        ipv6_en = 1;
        ppe_fw_mode = 0;
        acc_proto = 0;
        ppe_wan_hash_algo = 0;
        printk("Mode          : Normal Node\n");
        printk("Protocol      : UDP\n");
        printk("WAN HASH Algo : Algorithm 0\n");
        init_acc_tables();
    } else if ( strincmp(p, "disable_ipv6", 12) == 0 ) {
        ipv6_en = 0;
        ppe_fw_mode = 0;
        acc_proto = 0;
        ppe_wan_hash_algo = 0;
        printk("Mode          : Normal Node\n");
        printk("Protocol      : UDP\n");
        printk("WAN HASH Algo : Algorithm 0\n");
        init_acc_tables();
    } else if ( strincmp(p, "set_acc_udp", 11) == 0 ) {
        if (acc_proto != 0) {
            acc_proto = 0;
            init_acc_tables();
        }
    } else if ( strincmp(p, "set_acc_tcp", 11) == 0 ) {
        if (acc_proto != 1) {
            acc_proto = 1;
            init_acc_tables();
        }
    } else if ( strincmp(p, "set_mix_mode", 12) == 0 ) {
        if (ppe_fw_mode != 1) {
            ppe_fw_mode = 1;
            init_acc_tables();
        }
    } else if ( strincmp(p, "set_normal_mode", 15) == 0 ) {
        if (ppe_fw_mode != 0) {
            ppe_fw_mode = 0;
            init_acc_tables();
        }
    }
    else if ( strincmp(p, "set_algo_0", 10) == 0 ) {
        if (ppe_wan_hash_algo != 0) {
            ppe_wan_hash_algo = 0;
            init_acc_tables();
        }
    } else if ( strincmp(p, "set_algo_1", 10) == 0 ) {
        if (ppe_wan_hash_algo != 1) {
            ppe_wan_hash_algo = 1;
            init_acc_tables();
        }
    } else
  #endif
    if ( strincmp(p, "enable", 6) == 0 )
    {
        p += 6;
        f_enable = 1;
    }
    else if ( strincmp(p, "disable", 7) == 0 )
    {
        p += 7;
        f_enable = -1;
    }
    else if ( strincmp(p, "help", 4) == 0 || *p == '?' )
    {
        printk("echo <enable/disable> [err/dbg/assert/rx/tx/header/init/all] > /proc/eth/dbg\n");
  #if defined(ENABLE_FW_MODULE_TEST) && ENABLE_FW_MODULE_TEST
        printk("echo enable_ipv6/disable_ipv6\n");
        printk("echo set_mix_mode/set_normal_mode/set_algo_0/set_algo_1\n");
        printk("echo set_acc_udp/set_acc_tcp\n");
  #endif
    }

    if ( f_enable )
    {
        if ( *p == 0 )
        {
            if ( f_enable > 0 )
                g_dbg_datapath |= DBG_ENABLE_MASK_ALL & ~DBG_ENABLE_MASK_MAC_SWAP;
            else
                g_dbg_datapath &= ~DBG_ENABLE_MASK_ALL | DBG_ENABLE_MASK_MAC_SWAP;
        }
        else
        {
            do
            {
                for ( i = 0; i < NUM_ENTITY(dbg_enable_mask_str); i++ )
                    if ( strincmp(p, dbg_enable_mask_str[i], dbg_enable_mask_str_len[i]) == 0 )
                    {
                        if ( f_enable > 0 ){
                            g_dbg_datapath |= dbg_enable_mask[i >> 1];
                            printk(KERN_ERR "enable %d \n", i);
                        }
                        else
                            g_dbg_datapath &= ~dbg_enable_mask[i >> 1];
                        p += dbg_enable_mask_str_len[i];
                        break;
                    }
            } while ( i < NUM_ENTITY(dbg_enable_mask_str) );
        }
    }

    return count;
}

#endif //#if defined(ENABLE_DBG_PROC) && ENABLE_DBG_PROC


/*------------------------------------------------------------------------------------------*\
 * init
\*------------------------------------------------------------------------------------------*/
int ppe_eth_init(void) {
    printk("Loading AVM Net Common Datapath Driver for VR9 ...... ");

#if defined(INIT_HW)
    init_hw();
#endif

	proc_file_create();
    dma_setup_init();

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * this function is called, when Datapath (A5/E5) modules are unloaded
\*------------------------------------------------------------------------------------------*/
void reinit_vr9_common_eth(void) {
	int i;

    printk("Re-init AVM Net Common Datapath Driver for VR9 ...... ");
#if defined(INIT_HW)
    init_hw();
#endif

	/* common xmit-Funktionen registrieren */
    printk(KERN_ERR "[%s] setup common xmit/timeout/ioctl functions \n", __FUNCTION__);
	for (i = 0; i < num_registered_eth_dev; i++) {
		struct net_device *dev;
		struct net_device_ops * ops;
		dev = g_eth_net_dev[i];
		ops = dev->netdev_ops;
		ops->ndo_start_xmit = &ifx_ppa_eth_hard_start_xmit;
		ops->ndo_tx_timeout = &ifx_ppa_eth_tx_timeout;
		ops->ndo_do_ioctl = &ifx_ppa_eth_ioctl;
	}

    dma_setup_init();

	/* (re-)aktivieren der DMA-Ports */
	show_fdma_sdma();
	enable_fdma_sdma();
	show_fdma_sdma();

	/* (re-)aktivieren der MACs */
	avmnet_swi_vr9_reinit_macs(avmnet_hw_config_entry->config);

	/* disable learning, flush mac table*/
	avmnet_swi_vr9_disable_learning(avmnet_hw_config_entry->config);

	/* remove wan itf mask*/
	avmnet_swi_vr9_setup_wan_mask(0);

	/* disable drop xmit packets*/
	g_stop_datapath = 0;

	enable_dma_channel();

	printk(KERN_ERR "[%s] Succeeded!\n", __func__ );
}
EXPORT_SYMBOL(reinit_vr9_common_eth);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

#if defined(INIT_HW)


static inline void init_hw(void) {

	if (ppe_hw_init & INIT_HW_PPECONF)
		setup_ppe_conf();

	if ( ppe_hw_init & INIT_HW_PMU )
		init_pmu();

	if ( ppe_hw_init & INIT_HW_INTERNAL_TANTOS )
    	init_internal_tantos();

	// dump_dplus("initial config");

	if ( ppe_hw_init & INIT_HW_DPLUS ){
		init_dplus_noppa();
		// dump_dplus("init done");
	}

	if ( ppe_hw_init & INIT_HW_DSL_HW )
		init_dsl_hw();

	if ( ppe_hw_init & INIT_HW_PDMA )
		init_pdma();

	if ( ppe_hw_init & INIT_HW_MAILBOX )
		init_mailbox();

	if ( ppe_hw_init & INIT_HW_SHARE_BUFFER )
		clear_share_buffer();

	printk( KERN_ERR "[%s] ppe_hw_init=%#x successful\n", __func__, ppe_hw_init);
}


static inline void setup_ppe_conf(void) {
	// disable PPE and MIPS access to DFE memory
	u32 conf = SW_READ_REG32(RCU_PPE_CONF)& ~0x78000000;
	SW_WRITE_REG32(conf, RCU_PPE_CONF);
}

static inline void sw_clr_rmon_counter(int port) {
	int i;

	if (port >= 0 && port < 7) {
		SW_WRITE_REG32(0, ETHSW_BM_PCFG_REG(port));
		SW_WRITE_REG32(3, ETHSW_BM_RMON_CTRL_REG(port));
		for (i = 1000; (SW_READ_REG32(ETHSW_BM_RMON_CTRL_REG(port)) & 3) != 0 && i > 0; i--)
			;
		if (i == 0)
			SW_WRITE_REG32(0, ETHSW_BM_RMON_CTRL_REG(port));
		SW_WRITE_REG32(1, ETHSW_BM_PCFG_REG(port));
	}
}

static inline void init_pmu(void) {
	//   5 - DMA, should be enabled in DMA driver
	//   9 - DSL DFE/AFE
	//  15 - AHB
	//  19 - SLL
	//  21 - PPE TC
	//  22 - PPE EMA
	//  23 - PPE DPLUS Master
	//  24 - PPE DPLUS Slave

	//  28 - SWITCH
	//  29 - PPE_TOP

	DSL_DFE_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_TPE_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_SLL01_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_TC_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_EMA_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_DPLUS_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_DPLUSS_PMU_SETUP(IFX_PMU_ENABLE);
	SWITCH_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_TOP_PMU_SETUP(IFX_PMU_ENABLE);
	PPE_QSB_PMU_SETUP(IFX_PMU_ENABLE);
}

static inline void init_internal_tantos(void) {
	int i;

	SW_WRITE_REG32((1 << 15), GLOB_CTRL_REG); //enable Switch

	for (i = 0; i < 7; i++)
		sw_clr_rmon_counter(i);

	//*FDMA_PCTRL_REG(6) &= ~0x01;//  disable port (FDMA)
	*FDMA_PCTRL_REG(6) |= 0x02; //  insert special tag

	SW_WRITE_REG32( 0x01DC, PMAC_HD_CTL_REG); //  PMAC Head

	for (i = 6; i < 12; i++)
		*PCE_PCTRL_REG(i, 0) |= 1 << 11; //  ingress special tag

	SW_WRITE_REG32( (1518 + 8 + 4 * 2), MAC_FLEN_REG); //  MAC frame + 8-byte special tag + 4-byte VLAN tag * 2

	*MAC_CTRL_REG(6, 2) |= 1 << 3; //  enable jumbo frame

//    for ( i = 0; i < 7; i++ )
//        *PCE_PCTRL_REG(i, 2) |= 3;  //  highest class, mapped to RX channel 0

	*PCE_PMAP_REG(1) = 0x7F; //  monitoring
	//*PCE_PMAP_REG(2) = 0x7F & ~g_pmac_ewan; //  broadcast and unknown multicast
	*PCE_PMAP_REG(2) = 0x7F; //  broadcast and unknown multicast
	//*PCE_PMAP_REG(3) = 0x7F & ~g_pmac_ewan; //  unknown uni-cast
	*PCE_PMAP_REG(3) = 0x7F; //  unknown uni-cast

	SW_WRITE_REG32(g_pmac_ewan, PMAC_EWAN_REG);

	SW_WRITE_REG32(0x8F, PMAC_RX_IPG_REG);
}

void dump_dplus(const char *print_header) {
	printk(KERN_ERR "[%s] %s\n", __func__, print_header);
	printk(KERN_ERR "DM_RXDB      : %#x\n", *DM_RXDB      );
	printk(KERN_ERR "DM_RXCB      : %#x\n", *DM_RXCB      );
	printk(KERN_ERR "DM_RXCFG     : %#x\n", *DM_RXCFG     );
	printk(KERN_ERR "DM_RXPGCNT   : %#x\n", *DM_RXPGCNT   );
	printk(KERN_ERR "DM_RXPKTCNT  : %#x\n", *DM_RXPKTCNT  );
	printk(KERN_ERR "DS_RXDB      : %#x\n", *DS_RXDB      );
	printk(KERN_ERR "DS_RXCB      : %#x\n", *DS_RXCB      );
	printk(KERN_ERR "DS_RXCFG     : %#x\n", *DS_RXCFG     );
	printk(KERN_ERR "DS_RXPGCNT   : %#x\n", *DS_RXPGCNT   );

}
EXPORT_SYMBOL(dump_dplus);

static inline void init_dplus_noppa(void) {
	*DM_RXCFG &= ~0x80000000; //  disable DMRX
	*DS_RXCFG &= ~0x00008000; //  disable DSRX

	//  reset D+
#define RST_DPLUS_BITS  (1 << 4)                //  Slave only
//#define RST_DPLUS_BITS  ((1 << 10) | (1 << 4))  //  Master & Slave
	*PP32_SRST &= ~RST_DPLUS_BITS;
	udelay(10);
	*PP32_SRST |= RST_DPLUS_BITS;

	*DM_RXCFG &= ~0x80000000; //  disable DMRX
	*DS_RXCFG &= ~0x00008000; //  disable DSRX

	*DM_RXPGCNT = 0x00002000; //  clear page pointer & counter, disable bypass
	*DS_RXPGCNT = 0x00004000; //  clear page pointer & counter, vpage update by ival

	*DM_RXDB = 0x2550;
	*DS_RXDB = 0x2550;

	*DM_RXCB = 0x27D0;
	*DS_RXCB = 0x27D0;

	*DM_RXPGCNT = 0x00100000; // set page pointer, enable bypass
	*DS_RXPGCNT = 0x00100000; // set page pointer, vpage update by DMRX_EOF_IN_INT: DMRX_CURR_PAGE_VAL

	*DM_RXPKTCNT = 0;

	*DM_RXCFG = 0x80007014;
	*DS_RXCFG = 0x0000f014;
}

static inline void init_pdma(void) {
	*PDMA_CFG = 0x08;
	*SAR_PDMA_RX_CMDBUF_CFG = 0x00203580;
	*SAR_PDMA_RX_FW_CMDBUF_CFG = 0x004035A0;
}

static inline void init_mailbox(void) {
	*MBOX_IGU1_ISRC = 0xFFFFFFFF;
	*MBOX_IGU1_IER = 0x00000000; //  Don't need to enable RX interrupt, EMA driver handle RX path.
	dbg("MBOX_IGU1_IER = 0x%08X", *MBOX_IGU1_IER);
}


static inline void clear_share_buffer(void) { //TODO ist das hier moeglich?!
#if 0
	volatile u32 *p;
	unsigned int i;

	p = SB_RAM0_ADDR(0);
	for (i = 0;
			i < SB_RAM0_DWLEN + SB_RAM1_DWLEN + SB_RAM2_DWLEN + SB_RAM3_DWLEN;
			i++)
		SW_WRITE_REG32(0, p++);

	p = SB_RAM6_ADDR(0);
	for (i = 0; i < SB_RAM6_DWLEN; i++)
		SW_WRITE_REG32(0, p++);
#endif
}

static inline void init_dsl_hw(void) {
	/*  clear sync state    */
	*SFSM_STATE0 = 0;
	*SFSM_STATE1 = 0;
}

static void proc_file_create(void) {
	struct proc_dir_entry *res = NULL;
	g_eth_proc_dir = proc_mkdir("eth", NULL);

#if defined(ENABLE_DBG_PROC) && ENABLE_DBG_PROC
	res = create_proc_read_entry("dbg", 0, g_eth_proc_dir, proc_read_dbg, NULL);
	if (res)
		res->write_proc = proc_write_dbg;
#endif

#if defined(DEBUG_PP32_PROC) && DEBUG_PP32_PROC
	res = create_proc_entry("pp32", 0, g_eth_proc_dir);
	if (res) {
		res->read_proc = proc_read_pp32;
		res->write_proc = proc_write_pp32;
	}
#endif

}
#ifdef MODULE

static void proc_file_remove(void) {
#if defined(DEBUG_PP32_PROC) && DEBUG_PP32_PROC
	remove_proc_entry("pp32", g_eth_proc_dir);
#endif /* #if defined(DEBUG_PP32_PROC) */
}
#endif /* ifdef MODULE */

#endif /* #if defined(INIT_HW) */
