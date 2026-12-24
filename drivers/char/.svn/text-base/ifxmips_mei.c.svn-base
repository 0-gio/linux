/******************************************************************************

			       Copyright (c) 2011
			    Lantiq Deutschland GmbH
		     Am Campeon 3; 85579 Neubiberg, Germany

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/

/*!
  \defgroup ADSL_MEI Danube, Amazon-SE and ARX100 MEI Driver Module
  \brief Danube family MEI driver module
*/

/*!
  \defgroup Internal Compile Parametere
  \ingroup ADSL_MEI
  \brief exported functions for other driver use
*/

/*!
  \file amazon_s_mei_bsp.c
  \ingroup ADSL_MEI
  \brief Danube, Amazon-SE and ARX100 MEI driver file
*/

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/utsrelease.h>
#include <linux/types.h>
#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/proc_fs.h>
#include <linux/init.h>
#include <linux/ioport.h>
#include <linux/delay.h>
#include <linux/ip.h>
#include <linux/in.h>
#include <linux/kthread.h>
#include <linux/wait.h>
#include <asm/uaccess.h>
#include <asm/hardirq.h>
#include <ifx_regs.h>
#include <irq.h>
#include <ifx_gpio.h>
#include <ifx_pmu.h>
#include <ifx_atm.h>
#define IFX_MEI_BSP
#include "ifxmips_mei_interface.h"

#define MIPS_RCU_RST			IFX_RCU_RST_REQ
#define MIPS_RCU_RST_REQ_ARC_JTAG	IFX_RCU_RST_REQ_ARC_JTAG
#define MIPS_RCU_RST_REQ_DFE		IFX_RCU_RST_REQ_DFE
#define MIPS_RCU_RST_REQ_AFE		IFX_RCU_RST_REQ_AFE
#define MIPS_FUSE_BASE_ADDR		IFX_FUSE_BASE_ADDR
#define MIPS_ICU_IM0_IER		IFX_ICU_IM0_IER
#define MIPS_ICU_IM2_IER		IFX_ICU_IM2_IER
#define MIPS_MEI_INT			IFX_MEI_INT
#define MIPS_MEI_DYING_GASP_INT		IFX_MEI_DYING_GASP_INT
#define MIPS_MEI_BASE_ADDR		IFX_MEI_SPACE_ACCESS
#define MIPS_PMU_PWDCR			IFX_PMU_PWDCR
#define MIPS_MPS_CHIPID			IFX_MPS_CHIPID

#define MIPS_PORT_RESERVE_PIN		ifx_gpio_pin_reserve
#define MIPS_PORT_SET_DIR_PIN		ifx_gpio_dir_in_set
#define MIPS_PORT_CLEAR_ALTSEL0		ifx_gpio_altsel0_set
#define MIPS_PORT_CLEAR_ALTSEL1		ifx_gpio_altsel1_clear
#define MIPS_PORT_SET_OPEN_DRAIN	ifx_gpio_open_drain_clear
#define MIPS_PORT_FREE_PIN		ifx_gpio_pin_free
#define MIPS_MASK_AND_ACK_IRQ		bsp_mask_and_ack_irq

#define MIPS_MPS_CHIPID_VERSION_GET	IFX_MCD_CHIPID_VERSION_GET

#ifdef CONFIG_IFXMIPS_MEI_FW_LOOPBACK
/*#define DFE_MEM_TEST*/
/*#define DFE_PING_TEST*/
#define DFE_ATM_LOOPBACK

#ifdef DFE_PING_TEST
#  include "dsp_xmem_arb_rand_em.h"
#endif

#ifdef DFE_MEM_TEST
#  include "aai_mem_test.h"
#endif

#ifdef DFE_ATM_LOOPBACK
#  include <asm/ifxmips/ifxmips_mei_fw_loopback.h>
#endif

void DFE_LoopbackIrqHandler (struct mei_dev *dev);

#endif /*CONFIG_AMAZON_S_MEI_FW_LOOPBACK*/

struct mei_version bsp_mei_version = {
	major:    MEI_VER_MAJOR,
	minor:    MEI_VER_MINOR,
	revision: MEI_VER_REV
};

struct mei_chip_info bsp_chip_info;

#define AUX_XMEM_LTEST		0x128
#define AUX_XDMA_GAP		0x114
#define AUX_IC_CTRL		0x11

#ifndef MEI_DEBUG_DISABLE
/* Initial debug level by module*/
struct mei_dbg_info mei_dbg_lvl[MEI_DBG_MOD_LAST] = {
	{"MEI_DBG_MOD_COM", MEI_DBG_ERR}, /* MEI_DBG_MOD_COM*/
	{"MEI_DBG_MOD_CMV", MEI_DBG_ERR}, /* MEI_DBG_MOD_CMV*/
	{"MEI_DBG_MOD_TST", MEI_DBG_ERR}  /* MEI_DBG_MOD_TST*/
};
#endif /* #ifndef MEI_DEBUG_DISABLE*/

#define IFX_MEI_DEVNAME "ifx_mei"
#define BSP_MAX_DEVICES 1

static enum mei_error mei_modem_run(struct mei_dev *dev);

static enum mei_error mei_cpu_mode_set(	struct mei_dev *dev,
					enum mei_cpu_mode mode);

static enum mei_error mei_boot_code_download(struct mei_dev *dev);

static enum mei_error mei_arc_jtag_enable(struct mei_dev *dev,
					  int enable);

static enum mei_error mei_mbx_irq_enable(struct mei_dev *dev,
					 int enable);

static int mei_page_get(struct mei_dev *dev, uint32_t nPage,
			uint32_t nData, uint32_t nMaxSize,
			uint32_t *pBuffer, uint32_t *pDest);

static int mei_bar_update(struct mei_dev *dev, int total_bar);

static ssize_t mei_write(struct file *pFilp, const char *pBuf,
			 size_t size, loff_t *pLoff);

static int mei_user_ioctl(struct inode *ino, struct file *fil,
			  uint32_t command, uint32_t lon);

static int mei_open(struct inode *ino, struct file *fil);

static int mei_release(	struct inode *pIno, struct file *pFil);

void AMAZON_SE_MEI_ARC_MUX_Test(void);

#ifdef CONFIG_PROC_FS
static int mei_proc_rd(	struct file *file, char *buf, size_t nbytes,
			loff_t *ppos);

static ssize_t mei_proc_wr(struct file *file, char *buffer, size_t count,
			   loff_t *ppos);

void mei_cmv_make(uint8_t opcode, uint8_t group, uint16_t address,
		  uint16_t index, int size, uint16_t *data, uint16_t *cmv);

static enum mei_error mei_mbx_wr(struct mei_dev *dev, uint16_t *msgsrcbuffer,
				 uint16_t msgsize);

static enum mei_error mei_arc_reset(struct mei_dev *dev);

#ifdef CONFIG_BSP_RTT
#  define MAX_PROC_ITEMS 16
#else
#  define MAX_PROC_ITEMS 12
#endif /*#ifdef CONFIG_BSP_RTT*/

#define MEI_DIRNAME "ifxmips_mei"

static struct proc_dir_entry *meidir;

static struct file_operations mei_proc_op = {
	read  : mei_proc_rd,
	write : mei_proc_wr,
};

/* total items to be monitored by /proc/mei*/
static struct reg_entry regs[BSP_MAX_DEVICES][MAX_PROC_ITEMS];

#define NUM_OF_REG_ENTRY (sizeof(regs[0])/sizeof(struct reg_entry))

#endif /*CONFIG_PROC_FS*/

#ifdef CONFIG_IFXMIPS_MEI_FW_LOOPBACK

#define mte_reg_base   (0x4800 * 4 + 0x20000)

/* Iridia Registers Address Constants */
#define MTE_Reg(r)	(int)(mte_reg_base + (r * 4))

#define IT_AMODE	MTE_Reg(0x0004)

#define TIMER_DELAY	(1024)
#define BC0_BYTES	(32)
#define BC1_BYTES	(30)
#define NUM_MB		(12)
#define TIMEOUT_VALUE	2000

#endif /*#ifdef CONFIG_IFXMIPS_MEI_FW_LOOPBACK*/

static int adsl_dummy_ledcallback(void);

int (*ifx_mei_atm_showtime_enter)(struct port_cell_info *, void *) = NULL;

EXPORT_SYMBOL(ifx_mei_atm_showtime_enter);

int (*ifx_mei_atm_showtime_exit)(void) = NULL;
EXPORT_SYMBOL(ifx_mei_atm_showtime_exit);

static int (*g_adsl_ledcallback)(void) = adsl_dummy_ledcallback;

static uint32_t g_tx_link_rate[2] = {0};

static void *g_xdata_addr = NULL;

/* holding swap pages*/
static uint32_t *mei_arc_swap_buff = NULL;

extern void MIPS_MASK_AND_ACK_IRQ(uint32_t irq_nr);

#define MEI_MASK_AND_ACK_IRQ MIPS_MASK_AND_ACK_IRQ

static int dev_major = 105;

static struct file_operations bsp_mei_operations = {
	owner   : THIS_MODULE,
	open    : mei_open,
	release : mei_release,
	write   : mei_write,
	ioctl   : mei_user_ioctl,
};

static struct mei_dev dsl_devices[BSP_MAX_DEVICES];

static struct mei_dev_priv sDanube_Mei_Private[BSP_MAX_DEVICES];

/* To prevent xDATA_REGISTER allocation during very firmware download */
static int xdata_alloc = 0;

static struct mei_event_cb dsl_bsp_event_callback[DSL_BSP_CB_LAST + 1];

#ifdef CONFIG_BSP_RTT
/*
	RTT client
*/
#define RTT_QUEUE_SIZE_POWER 	 3
#define RTT_QUEUE_SIZE		(1 << RTT_QUEUE_SIZE_POWER)
#define RTT_QUEUE_SIZE_MASK	(RTT_QUEUE_SIZE-1)

#define RTT_BUFFER_SIZE		8192 /*in bytes*/
#define MAXIMUM_PACKET_SIZE	544  /*in bytes*/

#define MAGIC_OCCUPIED		((uint32_t)0xDEADBEEF)
#define MAGIC_FREE		((uint32_t)0xA5A5A5A5)
#define MAGIC_UNUSED		((uint32_t)0x00000000)

#define STR_BUF_LEN		32 /*characters*/

static struct msghdr rtt_msg;
static struct iovec  rtt_iovec;

static struct socket*     rtt_sock;
static struct sockaddr_in rtt_addr;

static volatile int rtt_sock_opened = 0;

static struct task_struct* rtt_thread = NULL;

static int rtt_pkt_per_irq = 0;
static int rtt_buf_size = 0;
static int rtt_pkt_per_irq_set = -1;
static int rtt_buf_size_set = -1;
static int rtt_pkt_size = MAXIMUM_PACKET_SIZE;

static uint32_t rtt_pkt_cnt = 0;
static uint32_t rtt_pkt_dropped = 0;
static uint32_t rtt_expected_seq = 0;
static uint32_t rtt_pkt_sent = 0;

static int dbg_rtt_skip_irq = 0;
static int dbg_rtt_irq_skipped = 0;

static enum mei_error mei_rtt_sock_init(struct mei_rtt_init *address);
static enum mei_error mei_rtt_sock_reinit(void);

static int dbg_interrupts_count = 0;

static struct mei_rtt_config rtt_config = {0, 512, 0};

/**
   Structure describe second level RTT data buffer and synchronization
   variables.
*/
struct rtt_queue {
	/** Sended packets counter.
	    Each time packet removed from queue this counter increments.*/
	atomic_t free_field_index;
	/** Received packets counter.
	    Each time packet copied into queue this counter increments.*/
	atomic_t to_send_index;
	/** Packets array.*/
	union rtt_packet buffer[RTT_QUEUE_SIZE];
};

static struct rtt_queue rtt_queue;

static int mei_cmv_rd(struct mei_dev* dev, uint8_t group, uint16_t addr,
		      uint16_t idx)
{
	enum mei_error err;
	union {
		uint16_t data[MSG_LENGTH];
		uint32_t alignment;
	} message;

	mei_cmv_make(H2D_CMV_READ, group, addr, idx, 1, NULL, message.data);

	err = mei_cmv_send(dev, message.data, YES_REPLY, message.data);

	if (err != DSL_DEV_MEI_ERR_SUCCESS ) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Send CMV failed. Error %d."
					 MEI_CRLF, err));
		return -1;
	}

	return message.data[4];
}

static enum mei_error mei_cmv_wr(struct mei_dev* dev, uint8_t grp,
				 uint16_t addr, uint16_t idx, uint16_t val)
{
	enum mei_error err;
	union {
		uint16_t data[MSG_LENGTH];
		uint32_t alignment;
	} msg;

	mei_cmv_make(H2D_CMV_WRITE, grp, addr, idx, 1, &val, msg.data);

	err = mei_cmv_send(dev, msg.data, YES_REPLY, msg.data);

	if (err != DSL_DEV_MEI_ERR_SUCCESS) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Write CMV failed with code %d."
			  MEI_CRLF, err));
		return -1;
	}

	return 0;
}

static enum mei_error mei_cmv_nosync_send(struct mei_dev *dev,
					  uint16_t *request, int reply,
					  uint16_t *response)
{
	enum mei_error err;

	MEI_PRIV(dev)->cmv_reply = reply;

	memset(MEI_PRIV(dev)->CMV_RxMsg, 0, sizeof (MEI_PRIV(dev)->CMV_RxMsg));

	MEI_PRIV(dev)->arcmsgav = 0;

	err = mei_mbx_wr(dev, request, MSG_LENGTH);

	if (err != DSL_DEV_MEI_ERR_SUCCESS) {
		MEI_PRIV(dev)->cmv_waiting = 0;
		MEI_PRIV(dev)->arcmsgav = 0;

		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Mailbox write failed, "
			  "resetting ARC..." MEI_CRLF));

		mei_arc_reset(dev);

		return err;
	} else {
		MEI_PRIV(dev)->cmv_count++;
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

static enum mei_error mei_cmv_nosync_wr(struct mei_dev* dev,
					uint8_t grp, uint16_t addr,
					uint16_t idx, uint16_t val)
{
	union {
		uint16_t data[MSG_LENGTH];
		uint32_t alignment;
	} msg;

	mei_cmv_make(H2D_CMV_WRITE, grp, addr, idx, 1, &val, msg.data);

	if (mei_cmv_nosync_send(dev, msg.data,
				NO_REPLY, msg.data) != DSL_DEV_MEI_ERR_SUCCESS)
		return DSL_DEV_MEI_ERR_FAILURE;

	return DSL_DEV_MEI_ERR_SUCCESS;
}

static void mei_rtt_queue_reset(struct mei_dev *dev, struct rtt_queue *queue)
{
	atomic_set(&rtt_queue.free_field_index, 0);
	atomic_set(&rtt_queue.to_send_index, 0);

	if (rtt_pkt_per_irq_set != -1) {
		mei_cmv_wr(dev, DSL_CMV_GROUP_DSL, 8, 17, rtt_pkt_per_irq_set);
		rtt_pkt_per_irq_set = -1;
	}

	if (rtt_buf_size_set != -1) {
		mei_cmv_wr(dev, DSL_CMV_GROUP_DSL, 8, 12, rtt_buf_size_set);
		rtt_buf_size_set = -1;
	}

	rtt_pkt_per_irq = mei_cmv_rd(dev, DSL_CMV_GROUP_DSL, 8, 17);
	rtt_buf_size = mei_cmv_rd(dev, DSL_CMV_GROUP_DSL, 8, 12);

	dbg_rtt_irq_skipped = 0;

	/* Mark whole buffer as free for the firmware */
	if (MEI_PRIV(dev)->adsl_mem_info[16].address) {
		memset(	(void*)(KSEG1ADDR((char*)(
				MEI_PRIV(dev)->adsl_mem_info[
					     RTT_FW_BUFFER_REGISTER].address))),
			0, RTT_BUFFER_SIZE);
	}

	rtt_pkt_dropped = 0;
	rtt_expected_seq = 0;
	rtt_pkt_sent = 0;

	rtt_pkt_cnt = 0;

	rtt_pkt_size = sizeof(struct rtt_header) + rtt_config.size;

	mei_rtt_sock_reinit();
}

static int mei_rtt_queue_occupied_space_get(const struct rtt_queue *queue)
{
	return atomic_read( &queue->free_field_index ) -
					   atomic_read( &queue->to_send_index );
}

static int mei_rtt_queue_free_space_get(const struct rtt_queue *queue)
{
	return RTT_QUEUE_SIZE - mei_rtt_queue_occupied_space_get(queue);
}

static union rtt_packet *mei_rtt_queue_occupied_pkt_get(struct rtt_queue *queue)
{
	int top = atomic_read( &queue->free_field_index );
	int bottom = atomic_read( &queue->to_send_index );

	return (top-bottom != 0) ?
				&(queue->buffer[bottom & RTT_QUEUE_SIZE_MASK]) :
				NULL;
}

static union rtt_packet *mei_rtt_queue_free_pkt_get(struct rtt_queue *queue)
{
	int top = atomic_read( &queue->free_field_index );
	int bottom = atomic_read( &queue->to_send_index );

	return (top-bottom < RTT_QUEUE_SIZE) ?
				&(queue->buffer[top & RTT_QUEUE_SIZE_MASK]) :
				NULL; }

static enum mei_error mei_rtt_sock_str_init(const char* buf, int size)
{
	struct mei_rtt_init addr;
	char strbuf[STR_BUF_LEN];
	int i1, i2, i3, i4, p;

	if ( size > STR_BUF_LEN-1 )
		size = STR_BUF_LEN-1;

	copy_from_user( strbuf, buf, size);

	strbuf[size] = 0;

	sscanf(strbuf, "%d.%d.%d.%d:%d", &i1, &i2, &i3, &i4, &p);

	addr.ip_addr[0] = i1;
	addr.ip_addr[1] = i2;
	addr.ip_addr[2] = i3;
	addr.ip_addr[3] = i4;
	addr.port = htons(p);

	if (mei_rtt_sock_init(&addr))
		return DSL_DEV_MEI_ERR_FAILURE;

	return DSL_DEV_MEI_ERR_SUCCESS;
}

static enum mei_error mei_rtt_sock_init(struct mei_rtt_init* address)
{
	int checksumOff = 1;

	if (address) {
		memcpy(	&rtt_addr.sin_addr.s_addr,
			address->ip_addr,
			DSL_DEV_IP_ADDRESS_OCTETS);

		rtt_addr.sin_port   = address->port;
		rtt_addr.sin_family = AF_INET;

		/*Check given address*/
		if (rtt_addr.sin_addr.s_addr == 0 || address->port == 0) {
			MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Wrong address and/or "
						 "port '%d.%d.%d.%d:%d'."
						 MEI_CRLF,
				   address->ip_addr[0],
				   address->ip_addr[1],
				   address->ip_addr[2],
				   address->ip_addr[3],
				   ntohs(address->port)));

			return DSL_DEV_MEI_ERR_FAILURE;
		}
	}

	if (rtt_sock_opened != 0) {
		sock_release(rtt_sock);
		rtt_sock_opened = 0;
	}

	if (sock_create_kern(AF_INET, SOCK_DGRAM, IPPROTO_UDP,
			     &rtt_sock) < 0) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Unable to create UDP socket."
			  MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	}

	/*Turn off UDP CRC calculation*/
	if (rtt_sock->ops->setsockopt(rtt_sock, SOL_SOCKET, SO_NO_CHECK,
					(void*)(&checksumOff),
					sizeof(checksumOff) != 0)) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_WRN,
			  (MEI_DBG_PREFIX"WRN - Can't turn off UDP checksum "
					 "calculation." MEI_CRLF));
	}

	if (rtt_sock->ops->connect(rtt_sock,
				     (struct sockaddr*)(&rtt_addr),
				     sizeof(rtt_addr), 0) != 0) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Socket initialization error."
					  MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	}

	rtt_iovec.iov_base = NULL;
	rtt_iovec.iov_len  = rtt_pkt_size;

	rtt_msg.msg_name	= NULL;
	rtt_msg.msg_namelen	= 0;
	rtt_msg.msg_iov		= &rtt_iovec;
	rtt_msg.msg_iovlen	= 1;
	rtt_msg.msg_control	= NULL;
	rtt_msg.msg_controllen	= 0;
	rtt_msg.msg_flags	= 0;

	rtt_sock_opened = 1;

	return DSL_DEV_MEI_ERR_SUCCESS;
}

static enum mei_error mei_rtt_sock_reinit(void)
{
	return rtt_sock_opened == 0 ? DSL_DEV_MEI_ERR_FAILURE :
					mei_rtt_sock_init(NULL);
}

static void mei_rtt_pkt_cnt_update(union rtt_packet *pkt)
{
	rtt_pkt_dropped += pkt->header.trace_seq_id - rtt_expected_seq;
	rtt_expected_seq = pkt->header.trace_seq_id + 1;

	rtt_pkt_sent++;
}

static int mei_rtt_client_thread(void *data)
{
	int error = 0;
	int should_stop = 0;
	union rtt_packet *pkt = NULL;

	for (;;) {
		set_current_state(TASK_INTERRUPTIBLE);

		for (;(should_stop = kthread_should_stop()) == 0;) {
			if (mei_rtt_queue_occupied_space_get(&rtt_queue) != 0)
				break;

			schedule();
			set_current_state(TASK_INTERRUPTIBLE);
		}

		set_current_state(TASK_RUNNING);

		if (should_stop)
			break;

		if (rtt_sock_opened) {
			pkt = mei_rtt_queue_occupied_pkt_get(&rtt_queue);

			rtt_msg.msg_iov->iov_base = (void*)pkt;

			error = sock_sendmsg(rtt_sock, &rtt_msg, rtt_pkt_size);

			mei_rtt_pkt_cnt_update(pkt);
		} else {
			MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_MSG,
				  (MEI_DBG_PREFIX"ERR - There is no socket "
						 "opened."MEI_CRLF));
			continue;
		}

		atomic_inc(&rtt_queue.to_send_index);

		if (error == -1)
			MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Error during data "
						 "transmission."MEI_CRLF));
	}

	return 0;
}

static enum mei_error mei_rtt_pkt_send(union rtt_packet *packet)
{
	if (rtt_thread == NULL) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Can't send packet, there is "
					 "no sender thread running."MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	}

	if (mei_rtt_queue_free_space_get( &rtt_queue ) == 0) {
		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_WRN,
			  (MEI_DBG_PREFIX"WRN - Can't send packet, RTT buffer "
					 "full." MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	}

	memcpy( (void*)mei_rtt_queue_free_pkt_get(&rtt_queue),
		(void*)packet, rtt_pkt_size);

	packet->header.id = MAGIC_FREE;

	atomic_inc(&rtt_queue.free_field_index);

	wake_up_process(rtt_thread);

	return 0;
}
#endif /*#ifdef CONFIG_BSP_RTT*/

/**
  Write a value to register
  This function writes a value to danube register

  \param     ul_address   The address to write
  \param     ul_data      The value to write
  \ingroup   Internal
*/
static void mei_lword_wr(uint32_t ul_address, uint32_t ul_data)
{
	MEI_WRITE_REGISTER_L(ul_data, ul_address);
	wmb();
	return;
}

/**
 * Write a value to register
 * This function writes a value to danube register
 *
 * \param     dev      the device pointer
 * \param     ul_address   The address to write
 * \param     ul_data      The value to write
 * \ingroup   Internal
 */
static void mei_lword_offset_wr(struct mei_dev *dev, uint32_t ul_address,
				uint32_t ul_data)
{
	MEI_WRITE_REGISTER_L(ul_data, dev->base_address + ul_address);
	wmb();
	return;
}

/**
  Read the danube register
  This function read the value from danube register

  \param     ul_address   The address to write
  \param     pul_data   Pointer to the data
  \ingroup   Internal
*/
static void mei_lword_rd(uint32_t ul_addr, uint32_t *data)
{
	*data = MEI_READ_REGISTER_L(ul_addr);
	rmb();
	return;
}

/**
  Read the danube register
  This function read the value from danube register

  \param    dev      the device pointer
  \param    ul_address   The address to write
  \param    pul_data   Pointer to the data
  \ingroup  Internal
*/
static void lword_offset_rd(struct mei_dev *dev, uint32_t ul_addr,
			    uint32_t *data)
{
	*data = MEI_READ_REGISTER_L(dev->base_address + ul_addr);
	rmb();
	return;
}

/**
  Write several DWORD datas to ARC memory via ARC DMA interface
  This function writes several DWORD datas to ARC memory via DMA interface.

  \param    dev      the device pointer
  \param    destaddr   The address to write
  \param    databuff   Pointer to the data buffer
  \param    databuffsize   Number of DWORDs to write
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_dma_wr(struct mei_dev *dev, uint32_t destaddr,
				 uint32_t *databuff, uint32_t databuffsize)
{
	uint32_t *p = databuff;
	uint32_t temp;

	if (destaddr & 3)
		return DSL_DEV_MEI_ERR_FAILURE;

	/* Set the write transfer address*/
	mei_lword_offset_wr(dev, ME_DX_AD, destaddr);

	/* Write the data pushed across DMA*/
	while (databuffsize--) {
		temp = *p;

		if (destaddr == MEI_TO_ARC_MAILBOX)
			MEI_HALF_WORD_SWAP(temp);

		mei_lword_offset_wr(dev, (uint32_t)ME_DX_DATA, temp);

		p++;
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Read several DWORD datas from ARC memory via ARC DMA interface
  This function reads several DWORD datas from ARC memory via DMA interface.

  \param    dev      the device pointer
  \param    srcaddr      The address to read
  \param    databuff   Pointer to the data buffer
  \param    databuffsize   Number of DWORDs to read
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_dma_rd(struct mei_dev *dev, uint32_t srcaddr,
				 uint32_t *buf, uint32_t sz)
{
	uint32_t *p = buf;
	uint32_t temp;

	if (srcaddr & 3)
		return DSL_DEV_MEI_ERR_FAILURE;

	/* Set the read transfer address*/
	mei_lword_offset_wr(dev, (uint32_t)ME_DX_AD, srcaddr);

	/* Read the data popped across DMA*/
	while (sz--) {
		lword_offset_rd(dev, (uint32_t)ME_DX_DATA, &temp);

		if (buf == (uint32_t *)MEI_PRIV(dev)->CMV_RxMsg)
			/* swap half word*/
			MEI_HALF_WORD_SWAP(temp);

		*p = temp;
		p++;
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Switch the ARC control mode
  This function switchs the ARC control mode to JTAG mode or MEI mode

  \param    dev      the device pointer
  \param    mode     The mode want to switch: JTAG_MASTER_MODE or
		       MEI_MASTER_MODE.
  \ingroup   Internal
*/
static void mei_control_mode_set(struct mei_dev *dev, int mode)
{
	uint32_t temp = 0x0;

	lword_offset_rd(dev, (uint32_t)ME_DBG_MASTER, &temp);

	switch (mode) {
	case JTAG_MASTER_MODE:
		temp &= ~(HOST_MSTR);
		break;

	case MEI_MASTER_MODE:
		temp |= (HOST_MSTR);
		break;

	default:
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - mei_control_mode_set: "
					 "unkonwn mode [%d]" MEI_CRLF, mode));
		return;
	}

	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_MASTER, temp);
}

/**
  Disable ARC to MEI interrupt

  \param    dev      the device pointer
  \ingroup  Internal
*/
static void mei_irq_disable(struct mei_dev *dev)
{
	mei_lword_offset_wr(dev, (uint32_t)ME_ARC2ME_MASK,  0x0);
}

/**
  Eable ARC to MEI interrupt

  \param    dev      the device pointer
  \ingroup   Internal
*/
static void mei_irq_enable(struct mei_dev *dev)
{
	mei_lword_offset_wr(dev, (uint32_t)ME_ARC2ME_MASK, MSGAV_EN);
}

/**
  Poll for transaction complete signal
  This function polls and waits for transaction complete signal.

  \param    dev      the device pointer
  \ingroup   Internal
*/
static void mei_dbg_done_poll(struct mei_dev *dev)
{
	uint32_t query = 0;
	int i = 0;

	while (i < WHILE_DELAY) {
		lword_offset_rd(dev, (uint32_t)ME_ARC2ME_STAT, &query);

		query &= (ARC_TO_MEI_DBG_DONE);

		if (query)
			break;

		i++;
		if (i == WHILE_DELAY)
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - poll for DBG_DONE "
						 "failed"MEI_CRLF));
	}

	/* to clear this interrupt*/
	mei_lword_offset_wr(dev, (uint32_t)ME_ARC2ME_STAT, ARC_TO_MEI_DBG_DONE);
}

/**
  ARC Debug Memory Access for a single DWORD reading.
  This function used for direct, address-based access to ARC memory.

  \param    dev    the device pointer
  \param    mode   ARC memory space to used
  \param    addr   Address to read
  \param    data   Pointer to data
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_dbg_lword_rd(	struct mei_dev *dev, uint32_t mode,
					uint32_t addr, uint32_t *data)
{
	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_DECODE, mode);
	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_RD_AD, addr);
	mei_dbg_done_poll(dev);
	lword_offset_rd(dev, (uint32_t)ME_DBG_DATA, data);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  ARC Debug Memory Access for a single DWORD writing.
  This function used for direct, address-based access to ARC memory.

  \param    dev    the device pointer
  \param    mode   ARC memory space to used
  \param    addr   The address to write
  \param    data   The data to write
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_dbg_lword_wr(	struct mei_dev *dev, uint32_t mode,
					uint32_t addr, uint32_t data)
{
	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_DECODE, mode);
	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_WR_AD, addr);
	mei_lword_offset_wr(dev, (uint32_t)ME_DBG_DATA, data);
	mei_dbg_done_poll(dev);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  ARC Debug Memory Access for writing.
  This function used for direct, address-based access to ARC memory.

  \param   dev      the device pointer
  \param   destaddr   The address to read
  \param   databuffer     Pointer to data
  \param   databuffsize   The number of DWORDs to read
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
static enum mei_error mei_dbg_wr(struct mei_dev *dev, uint32_t destaddr,
				 uint32_t *databuff, uint32_t databuffsize)
{
	uint32_t i;
	uint32_t temp = 0x0;
	uint32_t addr = 0x0;
	uint32_t *buffer = 0x0;

	/* Open the debug port before DMP memory write*/
	mei_control_mode_set(dev, MEI_MASTER_MODE);

	/* For the requested length, write the address and write the data*/
	addr = destaddr;
	buffer = databuff;

	for (i = 0; i < databuffsize; i++) {
		temp = *buffer;

		mei_dbg_lword_wr(dev, ME_DBG_DECODE_DMP1_MASK, addr, temp);

		addr += 4;
		buffer++;
	}

	/* Close the debug port after DMP memory write*/
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  ARC Debug Memory Access for reading.
  This function used for direct, address-based access to ARC memory.

  \param   dev           the device pointer
  \param   srcaddr       The address to read
  \param   databuff      Pointer to data
  \param   databuffsize  The number of DWORDs to read
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
static enum mei_error mei_dbg_rd(struct mei_dev *dev, uint32_t srcaddr,
				 uint32_t *databuff, uint32_t databuffsize)
{
	uint32_t i;
	uint32_t temp = 0x0;
	uint32_t addr = 0x0;
	uint32_t *buffer = 0x0;

	/* Open the debug port before DMP memory read*/
	mei_control_mode_set(dev, MEI_MASTER_MODE);

	/* For the requested length, write the address and read the data*/
	addr = srcaddr;
	buffer  = databuff;

	for (i = 0; i < databuffsize; i++) {
		mei_dbg_lword_rd(dev, ME_DBG_DECODE_DMP1_MASK, addr, &temp);
		*buffer = temp;
		addr += 4;
		buffer++;
	}

	/* Close the debug port after DMP memory read*/
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Send a message to ARC MailBox.
  This function sends a message to ARC Mailbox via ARC DMA interface.

  \param   dev      the device pointer
  \param   msgsrcbuffer     Pointer to message.
  \param   msgsize      The number of words to write.
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
static enum mei_error mei_mbx_wr(struct mei_dev *dev, uint16_t *msgsrcbuffer,
				 uint16_t msgsize)
{
	int i;
	uint32_t arc_mbx_sts = 0x0;
	uint32_t temp = 0;
	enum mei_error mei_mbx_err = DSL_DEV_MEI_ERR_SUCCESS;

	/* Write to mailbox*/
	mei_mbx_err = mei_dma_wr(dev, MEI_TO_ARC_MAILBOX,
				       (uint32_t *)msgsrcbuffer, msgsize/2);

	mei_mbx_err = mei_dma_wr(dev, MEI_TO_ARC_MAILBOXR,
				 (uint32_t *)(&temp), 1);

	/* Notify arc that mailbox write completed*/
	MEI_PRIV(dev)->cmv_waiting = 1;

	mei_lword_offset_wr(dev, (uint32_t)ME_ME2ARC_INT, MEI_TO_ARC_MSGAV);

	i = 0;
	/* wait for ARC to clear the bit*/
	while (i < WHILE_DELAY) {
		lword_offset_rd(dev, (uint32_t)ME_ME2ARC_INT, &arc_mbx_sts);

		if ((arc_mbx_sts & MEI_TO_ARC_MSGAV) != MEI_TO_ARC_MSGAV)
			break;

		i++;
		if (i == WHILE_DELAY) {
			MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Timeout waiting for "
						 "ARC to clear MEI2ARC_MSGAV "
						 "MEI2ARC message size = %d "
						 "DWORDs"MEI_CRLF, msgsize/2));

			mei_mbx_err = DSL_DEV_MEI_ERR_FAILURE;
		}
	}

	return mei_mbx_err;
}

/**
  Read a message from ARC MailBox.
  This function reads a message from ARC Mailbox via ARC DMA interface.

  \param   dev      the device pointer
  \param   msgsrcbuffer     Pointer to message.
  \param   msgsize      The number of words to read
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
static enum mei_error mei_mbx_rd(struct mei_dev *dev, uint16_t *msgdestbuffer,
				 uint16_t msgsize)
{
	enum mei_error err = DSL_DEV_MEI_ERR_SUCCESS;

	/* Read from mailbox*/
	err = mei_dma_rd(dev, ARC_TO_MEI_MAILBOX,
				     (uint32_t *)msgdestbuffer,
				     msgsize/2);

	/* Notify arc that mailbox read completed*/
	mei_lword_offset_wr(dev, (uint32_t)ME_ARC2ME_STAT, ARC_TO_MEI_MSGAV);

	return err;
}

/**
  Download boot pages to ARC.
  This function downloads boot pages to ARC.

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_boot_pages_download(struct mei_dev *dev)
{
	int i;
	int page_size;
	uint32_t dest_addr;

	/* DMA the boot code page(s) */
	for (i = 1; i < (MEI_PRIV(dev)->img_hdr->count); i++) {
		if ((MEI_PRIV(dev)-> img_hdr->page[i].p_size) & BOOT_FLAG) {
			page_size = mei_page_get(dev, i, GET_PROG, MAXSWAPSIZE,
						mei_arc_swap_buff, &dest_addr);

			if (page_size > 0)
				mei_dma_wr(dev, dest_addr, mei_arc_swap_buff,
					   page_size);
		}

		if ((MEI_PRIV(dev)-> img_hdr->page[i].d_size) & BOOT_FLAG) {
			page_size = mei_page_get(dev, i, GET_DATA, MAXSWAPSIZE,
						mei_arc_swap_buff, &dest_addr);

			if (page_size > 0)
				mei_dma_wr(dev, dest_addr, mei_arc_swap_buff,
					   page_size);
		}
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Initial efuse rar.
*/
static void mei_fuse_init(struct mei_dev *dev)
{
	uint32_t data = 0;
	mei_dma_wr(dev, IRAM0_BASE,		&data, 1);
	mei_dma_wr(dev, IRAM0_BASE + 4,	&data, 1);
	mei_dma_wr(dev, IRAM1_BASE, 	 	&data, 1);
	mei_dma_wr(dev, IRAM1_BASE + 4, 	&data, 1);
	mei_dma_wr(dev, BRAM_BASE, 	  	&data, 1);
	mei_dma_wr(dev, BRAM_BASE + 4,	&data, 1);
	mei_dma_wr(dev, ADSL_DILV_BASE, 	&data, 1);
	mei_dma_wr(dev, ADSL_DILV_BASE + 4, 	&data, 1);
}

/**
  efuse rar program
*/
static void mei_fuse_prog(struct mei_dev *dev)
{
	uint32_t reg_data, fuse_value;
	int i = 0;

	mei_lword_rd((uint32_t)MIPS_RCU_RST, &reg_data);

	while ((reg_data & 0x10000000) == 0) {
		mei_lword_rd((uint32_t) MIPS_RCU_RST, &reg_data);
		i++;

		/* 0x4000 translate to  about 16 ms@111M, so should be enough */
		if (i == 0x4000)
			return;
	}

	/* STEP a: Prepare memory for external accesses*/
	/* Write fuse_en bit24*/
	mei_lword_rd((uint32_t)MIPS_RCU_RST, &reg_data);
	mei_lword_wr((uint32_t)MIPS_RCU_RST, reg_data | (1 << 24));

	mei_fuse_init (dev);

	for (i = 0; i < 4; i++) {
		mei_lword_rd((uint32_t)(MIPS_FUSE_BASE_ADDR) + i*4,
				 &fuse_value);

		switch (fuse_value & 0xF0000) {
		case 0x80000:
			reg_data = ((fuse_value & RX_DILV_ADDR_BIT_MASK) |
				    (RX_DILV_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, ADSL_DILV_BASE, &reg_data, 1);
			break;

		case 0x90000:
			reg_data = ((fuse_value & RX_DILV_ADDR_BIT_MASK) |
				    (RX_DILV_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, ADSL_DILV_BASE + 4, &reg_data, 1);
			break;

		case 0xA0000:
			reg_data = ((fuse_value & IRAM0_ADDR_BIT_MASK) |
				    (IRAM0_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, IRAM0_BASE, &reg_data, 1);
			break;

		case 0xB0000:
			reg_data = ((fuse_value & IRAM0_ADDR_BIT_MASK) |
				    (IRAM0_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, IRAM0_BASE + 4, &reg_data, 1);
			break;

		case 0xC0000:
			reg_data = ((fuse_value & IRAM1_ADDR_BIT_MASK) |
				    (IRAM1_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, IRAM1_BASE, &reg_data, 1);
			break;

		case 0xD0000:
			reg_data = ((fuse_value & IRAM1_ADDR_BIT_MASK) |
				    (IRAM1_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, IRAM1_BASE + 4, &reg_data, 1);
			break;

		case 0xE0000:
			reg_data = ((fuse_value & BRAM_ADDR_BIT_MASK) |
				    (BRAM_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, BRAM_BASE, &reg_data, 1);
			break;

		case 0xF0000:
			reg_data = ((fuse_value & BRAM_ADDR_BIT_MASK) |
				    (BRAM_ADDR_BIT_MASK + 0x1));
			mei_dma_wr(dev, BRAM_BASE + 4, &reg_data, 1);
			break;

			/* PPE efuse*/
		default:
			break;
		}
	}

	mei_lword_rd((uint32_t)MIPS_RCU_RST, &reg_data);
	mei_lword_wr((uint32_t)MIPS_RCU_RST, reg_data & ~(1 << 24));
	mei_lword_rd((uint32_t)MIPS_RCU_RST, &reg_data);
}

/**
  Enable DFE Clock
  This function enables DFE Clock

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_clk_enable(struct mei_dev *dev)
{
	uint32_t arc_debug_data = 0;

	mei_control_mode_set(dev, MEI_MASTER_MODE);

	/*enable ac_clk signal*/
	mei_dbg_lword_rd(dev, ME_DBG_DECODE_DMP1_MASK,
			      CRI_CCR0, &arc_debug_data);

	arc_debug_data |= ACL_CLK_MODE_ENABLE;

	mei_dbg_lword_wr(dev, ME_DBG_DECODE_DMP1_MASK,
			      CRI_CCR0, arc_debug_data);

	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Halt the ARC.
  This function halts the ARC.

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_arc_halt(struct mei_dev *dev)
{
	uint32_t arc_debug_data = 0x0;

	/* Switch arc control from JTAG mode to MEI mode*/
	mei_control_mode_set(dev, MEI_MASTER_MODE);

	mei_dbg_lword_rd(dev, MEI_DEBUG_DEC_AUX_MASK,
			      ARC_DEBUG, &arc_debug_data);

	arc_debug_data |= ARC_DEBUG_HALT;

	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK,
			      ARC_DEBUG, arc_debug_data);

	/* Switch arc control from MEI mode to JTAG mode*/
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	MEI_WAIT (10);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Run the ARC.
  This function runs the ARC.

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup   Internal
*/
static enum mei_error mei_arc_run(struct mei_dev *dev)
{
	uint32_t arc_debug_data = 0x0;

	/* Switch arc control from JTAG mode to MEI mode- write '1' to bit0*/
	mei_control_mode_set(dev, MEI_MASTER_MODE);

	mei_dbg_lword_rd(dev, MEI_DEBUG_DEC_AUX_MASK,
			      AUX_STATUS, &arc_debug_data);

	/* Write debug data reg with content AND with 0xFDFFFFFF
	  (halt bit cleared)*/
	arc_debug_data &= ~ARC_AUX_HALT;

	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK,
			      AUX_STATUS, arc_debug_data);

	/* Switch arc control from MEI mode to JTAG mode- write '0' to bit0*/
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	/* Enable mask for arc codeswap interrupts*/
	mei_irq_enable(dev);

	return DSL_DEV_MEI_ERR_SUCCESS;

}

/**
  Reset the ARC.
  This function resets the ARC.

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_arc_reset(struct mei_dev *dev)
{
	uint32_t arc_debug_data = 0;

	mei_arc_halt(dev);

	/* From conceptual point of view minimum delay of 20 ms is necessary
	   after halt of ARC. However during investigations within context of
	   HDT00225573 issue (a-se compact board issue with ahb access) it
	   turned out that 30 ms needs to be used. */
	MEI_WAIT(30);

	/* reset RCU */
	mei_lword_rd((uint32_t)MIPS_RCU_RST, &arc_debug_data);
	mei_lword_wr((uint32_t)MIPS_RCU_RST, arc_debug_data |
						MIPS_RCU_RST_REQ_DFE |
						MIPS_RCU_RST_REQ_AFE);

	/* From conceptual point of view minimum delay of 10 ms is necessary
	   after halt of ARC. However during investigations within context of
	   HDT00225573 issue (a-se compact board issue with ahb access) it
	   turned out that 30 ms needs to be used. */
	MEI_WAIT(30);

	mei_irq_disable(dev);
	mei_clk_enable(dev);

	MEI_PRIV(dev)->modem_ready = 0;

	return DSL_DEV_MEI_ERR_SUCCESS;
}

enum mei_error mei_showtime_entry(struct mei_dev *dev, uint32_t rate_fast,
				  uint32_t rate_intl)
{
	struct port_cell_info port_cell = {0};

	MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
		  (MEI_DBG_PREFIX"MSG - SHOWTIME entry with Datarate US"
				 " intl = %d, fast = %d" MEI_CRLF,
				 (int)rate_intl, (int)rate_fast));

	if (rate_fast)
		g_tx_link_rate[0] = rate_fast / (53 * 8);

	if ( rate_intl )
		g_tx_link_rate[1] = rate_intl / (53 * 8);

	if (g_tx_link_rate[0] == 0 && g_tx_link_rate[1] == 0)
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - SHOWTIME Datarate update failed"
					 MEI_CRLF));

	if (ifx_mei_atm_showtime_enter) {
		port_cell.port_num = 2;
		port_cell.tx_link_rate[0] = g_tx_link_rate[0];
		port_cell.tx_link_rate[1] = g_tx_link_rate[1];
		ifx_mei_atm_showtime_enter(&port_cell, g_xdata_addr);
	} else {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - no hookup from xTM driver to "
					 "set cell rate" MEI_CRLF));
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

enum mei_error mei_showtime_exit(struct mei_dev *dev)
{
	MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
		  (MEI_DBG_PREFIX"MSG - SHOWTIME exit."MEI_CRLF));

	if (ifx_mei_atm_showtime_exit)
		ifx_mei_atm_showtime_exit();
	else
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX "ERR - no hookup from xTM driver to "
					  "signal showtime exit" MEI_CRLF));

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Reset/halt/run the DFE.
  This function provide operations to reset/halt/run the DFE.

  \param   dev      the device pointer
  \param   mode      which operation want to do
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
static enum mei_error mei_cpu_mode_set(struct mei_dev *dev,
				       enum mei_cpu_mode mode)
{
	enum mei_error err_ret = DSL_DEV_MEI_ERR_FAILURE;

	switch (mode) {
	case DSL_CPU_HALT:
		err_ret = mei_arc_halt(dev);
		break;

	case DSL_CPU_RUN:
		err_ret = mei_arc_run(dev);
		break;

	case DSL_CPU_RESET:
		err_ret = mei_arc_reset(dev);
		break;

	default:
		break;
	}

	return err_ret;
}

/**
  Accress DFE memory.
  This function provide a way to access DFE memory;

  \param   dev      the device pointer
  \param   type      read or write
  \param   destaddr   destination address
  \param   databuff   pointer to hold data
  \param   databuffsize   size want to read/write
  \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup Internal
*/
enum mei_error mei_dbg_mem_access(struct mei_dev *dev,
				  enum mei_mem_access_type type,
				  uint32_t dst_addr, uint32_t *buf, uint32_t sz)
{
	enum mei_error meierr = DSL_DEV_MEI_ERR_SUCCESS;

	switch (type) {
	case DSL_BSP_MEMORY_READ:
		meierr = mei_dbg_rd(dev, (uint32_t)dst_addr, (uint32_t*)buf,
				    (uint32_t)sz);
		break;

	case DSL_BSP_MEMORY_WRITE:
		meierr = mei_dbg_wr(dev, (uint32_t)dst_addr, (uint32_t*)buf,
				    (uint32_t)sz);
		break;
	}

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Download boot code to ARC.
  This function downloads boot code to ARC.

  \param    dev      the device pointer
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_boot_code_download(struct mei_dev *dev)
{
	mei_irq_disable(dev);
	mei_clk_enable(dev);
	/* program fuse rar*/
	mei_fuse_prog(dev);
	mei_boot_pages_download(dev);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Enable Jtag debugger interface
  This function setups mips gpio to enable jtag debugger

  \param    dev      the device pointer
  \param    enable      enable or disable
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_arc_jtag_enable(struct mei_dev *dev, int enable)
{
	int meierr=0;
	uint32_t reg_data;

	switch (enable) {
	case 1:
		/* reserve gpio 9, 10, 11, 14, 19 for ARC JTAG*/
		MIPS_PORT_RESERVE_PIN (0, 9);
		MIPS_PORT_RESERVE_PIN (0, 10);
		MIPS_PORT_RESERVE_PIN (0, 11);
		MIPS_PORT_RESERVE_PIN (0, 14);
		MIPS_PORT_RESERVE_PIN (1, 3);

		MIPS_PORT_SET_DIR_PIN(0, 11);
		MIPS_PORT_CLEAR_ALTSEL0(0, 11);
		MIPS_PORT_CLEAR_ALTSEL1(0, 11);
		MIPS_PORT_SET_OPEN_DRAIN(0, 11);

		/* enable ARC JTAG*/
		mei_lword_rd((uint32_t)MIPS_RCU_RST, &reg_data);
		mei_lword_wr( (uint32_t)MIPS_RCU_RST, reg_data |
				   MIPS_RCU_RST_REQ_ARC_JTAG);
		break;

	case 0:
	default:
		/* reserve gpio 9, 10, 11, 14, 19 for ARC JTAG*/
		meierr = MIPS_PORT_FREE_PIN(0, 9);
		if (meierr < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Reserve GPIO 9 Fail"
						 MEI_CRLF));
			goto jtag_end;
		}

		meierr = MIPS_PORT_FREE_PIN(0, 10);
		if (meierr < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Reserve GPIO 10 Fail"
						 MEI_CRLF));
			goto jtag_end;
		}

		meierr = MIPS_PORT_FREE_PIN(0, 11);
		if (meierr < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Reserve GPIO 11 Fail"
						 MEI_CRLF));
			goto jtag_end;
		}

		meierr = MIPS_PORT_FREE_PIN(0, 14);
		if (meierr < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Reserve GPIO 14 Fail"
						 MEI_CRLF));
			goto jtag_end;
		}

		meierr = MIPS_PORT_FREE_PIN(1, 3);
		if (meierr < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Reserve GPIO 19 Fail"
						 MEI_CRLF));
			goto jtag_end;
		}
		break;
	}

jtag_end:
	if (meierr)
		return DSL_DEV_MEI_ERR_FAILURE;

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
  Enable DFE to MIPS interrupt
  This function enable DFE to MIPS interrupt

  \param    dev      the device pointer
  \param    enable      enable or disable
  \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
  \ingroup  Internal
*/
static enum mei_error mei_mbx_irq_enable(struct mei_dev *dev, int enable)
{
	enum mei_error meierr;

	switch (enable) {
	case 0:
		meierr = DSL_DEV_MEI_ERR_SUCCESS;
		mei_irq_disable(dev);
		break;

	case 1:
		mei_irq_enable(dev);
		meierr = DSL_DEV_MEI_ERR_SUCCESS;
		break;

	default:
		meierr = DSL_DEV_MEI_ERR_FAILURE;
		break;
	}

	return meierr;
}

/**
   Get the modem status
   This function return the modem status

   \param dev the device pointer

   \return   1: modem ready 0: not ready
   \ingroup  Internal
*/
static int mei_is_modem_ready(struct mei_dev *dev)
{
	return MEI_PRIV(dev)->modem_ready;
}

enum mei_error mei_adsl_led_init(struct mei_dev *dev,
				 enum mei_led_id nLedNumber,
				 enum mei_led_type nType,
				 enum mei_led_handler handler)
{
	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
   Compose a message.
   This function compose a message from opcode, group, address,
   index, size, and data

   \param opcode	The message opcode
   \param group		The message group number
   \param address	The message address.
   \param index		The message index.
   \param size		The number of words to read/write.
   \param data		The pointer to data.
   \param cmv 		The pointer to message buffer.

   \ingroup     Internal
*/
void mei_cmv_make(uint8_t opcode, uint8_t group, uint16_t address,
		  uint16_t index, int size, uint16_t * data, uint16_t *cmv)
{
	memset(cmv, 0, MSG_LENGTH * 2);

	cmv[0] = (opcode << 4) + (size & 0xf);
	cmv[1] = (((index == 0) ? 0 : 1) << 7) + (group & 0x7f);
	cmv[2] = address;
	cmv[3] = index;

	if (opcode == H2D_CMV_WRITE)
		memcpy (cmv + 4, data, size * 2);

	return;
}

/**
   Send a message to ARC and read the response
   This function sends a message to arc, waits the response, and reads
   the responses.

   \param dev		the device pointer
   \param request	Pointer to the request
   \param reply      	Wait reply or not.
   \param response	Pointer to the response

   \return  DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
   \ingroup Internal
*/
enum mei_error mei_cmv_send(struct mei_dev *dev, uint16_t *request, int reply,
			    uint16_t *response)
{
	enum mei_error meierror;
#if defined(BSP_PORT_RTEMS)
	int delay_cnt = 0;
#else
	int mbx_timeout_cnt = 0;
#endif

	if (MEI_MUTEX_LOCK (MEI_PRIV(dev)->mei_cmv_sema))
		return -ERESTARTSYS;

	MEI_PRIV(dev)->cmv_reply = reply;

	memset(MEI_PRIV(dev)->CMV_RxMsg, 0, sizeof (MEI_PRIV(dev)->CMV_RxMsg));

	MEI_PRIV(dev)->arcmsgav = 0;

	meierror = mei_mbx_wr(dev, request, MSG_LENGTH);

	if (meierror != DSL_DEV_MEI_ERR_SUCCESS) {
		MEI_PRIV(dev)->cmv_waiting = 0;
		MEI_PRIV(dev)->arcmsgav = 0;

		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Mailbox write failed, "
					 "resetting ARC..." MEI_CRLF));

		mei_arc_reset(dev);

		MEI_MUTEX_UNLOCK(MEI_PRIV(dev)->mei_cmv_sema);

		return meierror;
	} else {
		MEI_PRIV(dev)->cmv_count++;
	}

	if (MEI_PRIV(dev)->cmv_reply == NO_REPLY) {
		MEI_MUTEX_UNLOCK (MEI_PRIV(dev)->mei_cmv_sema);
		return DSL_DEV_MEI_ERR_SUCCESS;
	}

#if !defined(BSP_PORT_RTEMS)
	/* Some kind of a workaround to get "clean" system reboot*/
	mbx_timeout_cnt = CMV_TIMEOUT / MBOX_POLL_PERIOD_MS;
	while ((MEI_PRIV(dev)->arcmsgav == 0) && (mbx_timeout_cnt > 0)) {
		MEI_WAIT_EVENT_TIMEOUT(MEI_PRIV(dev)->wait_queue_arcmsgav,
				       MBOX_POLL_PERIOD_MS);
		mbx_timeout_cnt--;

		if (signal_pending(current))
			/* Wait till getting CMV response*/
			mbx_timeout_cnt = CMV_TIMEOUT / MBOX_POLL_PERIOD_MS;
	}
#else
	while (MEI_PRIV(dev)->arcmsgav == 0 && delay_cnt < CMV_TIMEOUT / 5) {
		MEI_WAIT (5);
		delay_cnt++;
	}
#endif

	MEI_PRIV(dev)->cmv_waiting = 0;

	if (MEI_PRIV(dev)->arcmsgav == 0) {
		/*CMV_timeout*/
		MEI_PRIV(dev)->arcmsgav = 0;

		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - CMV send failed, mailbox "
					 "timeout"MEI_CRLF));

		MEI_MUTEX_UNLOCK(MEI_PRIV(dev)->mei_cmv_sema);

		return DSL_DEV_MEI_ERR_MAILBOX_TIMEOUT;
	} else {
		MEI_PRIV(dev)->arcmsgav = 0;
		MEI_PRIV(dev)->reply_count++;

		memcpy(response, MEI_PRIV(dev)->CMV_RxMsg, MSG_LENGTH * 2);

		MEI_MUTEX_UNLOCK(MEI_PRIV(dev)->mei_cmv_sema);

		return DSL_DEV_MEI_ERR_SUCCESS;
	}

	MEI_MUTEX_UNLOCK(MEI_PRIV(dev)->mei_cmv_sema);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/**
   Reset the ARC, download boot codes, and run the ARC.
   This function resets the ARC, downloads boot codes to ARC, and runs the ARC.

   \param dev	the device pointer

   \return   DSL_DEV_MEI_ERR_SUCCESS or DSL_DEV_MEI_ERR_FAILURE
   \ingroup  Internal
*/
static enum mei_error mei_modem_run(struct mei_dev *dev)
{
	int size = 0, idx = 0;
	uint32_t im0_register, im2_register;

	if (mei_arc_swap_buff == NULL) {
		mei_arc_swap_buff = (uint32_t *)kmalloc(MAXSWAPSIZE * 4,
							    GFP_KERNEL);

		if (mei_arc_swap_buff == NULL) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - no memory for the "
						 "codeswap buffer" MEI_CRLF));
			return DSL_DEV_MEI_ERR_FAILURE;
		}

		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Codeswap buffer created, "
					 "size=%dK, location=%p"MEI_CRLF,
						ksize(mei_arc_swap_buff)/1024,
						mei_arc_swap_buff));
	}

	MEI_PRIV(dev)->img_hdr =
	(struct arc_img_hdr *)MEI_PRIV(dev)->adsl_mem_info[0].address;

	if ((MEI_PRIV(dev)->img_hdr->count) * sizeof (struct arc_swp_page_hdr) >
							   SDRAM_SEGMENT_SIZE) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - firmware header size is "
					 "bigger than 64K " "segment size"
					 MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	}

	/* check image size*/
	for (idx = 0; idx < MAX_BAR_REGISTERS; idx++)
		size += MEI_PRIV(dev)->adsl_mem_info[idx].nCopy;

	if (size != MEI_PRIV(dev)->image_size) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - firmware download is not "
					 "completed, please download firmware "
					 "again"MEI_CRLF));

		return DSL_DEV_MEI_ERR_FAILURE;
	}
	/* TODO: check crc*/

	mei_arc_reset(dev);
	mei_arc_halt(dev);
	mei_bar_update(dev, MEI_PRIV(dev)->bar);
	mei_boot_code_download(dev);

	im0_register = (*MIPS_ICU_IM0_IER) & (1 << 20);
	im2_register = (*MIPS_ICU_IM2_IER) & (1 << 20);
	/* Turn off irq */
#ifdef CONFIG_IFXMIPS_AMAZON_SE
	disable_irq(IFXMIPS_USB_OC_INT0);
	disable_irq(IFXMIPS_USB_OC_INT2);
#elif defined(CONFIG_IFXMIPS_AR9)
	disable_irq(IFXMIPS_USB_OC_INT0);
	disable_irq(IFXMIPS_USB_OC_INT2);
#elif defined(CONFIG_IFXMIPS_DANUBE)
	disable_irq(IFXMIPS_USB_OC_INT);
#endif
	disable_irq(dev->nIrq[IFX_DYING_GASP]);

	mei_arc_run(dev);

	MEI_WAIT_EVENT_TIMEOUT(MEI_PRIV(dev)->wait_queue_modemready, 1000);

#ifdef CONFIG_IFXMIPS_AMAZON_SE
	MEI_MASK_AND_ACK_IRQ(IFXMIPS_USB_OC_INT0);
	MEI_MASK_AND_ACK_IRQ(IFXMIPS_USB_OC_INT2);
#elif defined(CONFIG_IFXMIPS_AMAZON_S)
	MEI_MASK_AND_ACK_IRQ(IFXMIPS_USB_OC_INT0);
	MEI_MASK_AND_ACK_IRQ(IFXMIPS_USB_OC_INT2);
#elif defined(CONFIG_IFXMIPS_DANUBE)
	MEI_MASK_AND_ACK_IRQ(IFXMIPS_USB_OC_INT);
#endif
	MEI_MASK_AND_ACK_IRQ(dev->nIrq[IFX_DYING_GASP]);

#ifdef CONFIG_BSP_RTT
	mei_rtt_queue_reset( dev, &rtt_queue );
#endif /*#ifdef CONFIG_BSP_RTT*/

	/* Re-enable irq */
	enable_irq(dev->nIrq[IFX_DYING_GASP]);
	*MIPS_ICU_IM0_IER |= im0_register;
	*MIPS_ICU_IM2_IER |= im2_register;

	if (MEI_PRIV(dev)->modem_ready != 1) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Modem failed to be ready"
					 MEI_CRLF));
		return DSL_DEV_MEI_ERR_FAILURE;
	} else {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - MODEM IS READY"MEI_CRLF));
		return DSL_DEV_MEI_ERR_SUCCESS;
	}
}

/**
   Get the page's data pointer
   This function caculats the data address from the firmware header.

   \param dev      device pointer
   \param page     The page number.
   \param data     Data page or program page.
   \param max_sz   The maximum size to read.
   \param buf      Pointer to data.
   \param dest     Pointer to the destination address.

   \return  The number of bytes to read.
   \ingroup Internal
*/
static int mei_page_get(struct mei_dev *dev, uint32_t page, uint32_t data,
			uint32_t max_sz, uint32_t *buf, uint32_t *dest)
{
	uint32_t size;
	uint32_t i;
	uint32_t *p;
	uint32_t idx, offset, bar = 0;

	if (page > MEI_PRIV(dev)->img_hdr->count)
		return -2;

	/* Get program or data size, depending on "data" flag */
	size = (data == GET_DATA) ?
	       (MEI_PRIV(dev)->img_hdr->page[page].d_size) :
	       (MEI_PRIV(dev)->img_hdr->page[page].p_size);

	/*  Clear boot bit!*/
	size &= BOOT_FLAG_MASK;
	if (size > max_sz)
		return -1;

	if (size == 0)
		return 0;

	/* Get program or data offset, depending on "data" flag */
	i = data ? (MEI_PRIV(dev)->img_hdr->page[page].d_offset) :
		   (MEI_PRIV(dev)->img_hdr->page[page].p_offset);

	/* Copy data/program to buffer */
	idx    = i / SDRAM_SEGMENT_SIZE;
	offset = i % SDRAM_SEGMENT_SIZE;

	p = (uint32_t *)((uint8_t *)
				MEI_PRIV(dev)->adsl_mem_info[idx].address +
									offset);

	for (i = 0; i < size; i++) {
		if (offset + i * 4 - (bar * SDRAM_SEGMENT_SIZE) >=
							   SDRAM_SEGMENT_SIZE) {
			idx++;
			bar++;
			p = (uint32_t *)((uint8_t *)KSEG1ADDR((uint32_t)MEI_PRIV(dev)->adsl_mem_info[idx].address));
		}
		buf[i] = *p++;
	}

	/* Pass back data/program destination address */
	*dest = data ? 	(MEI_PRIV(dev)-> img_hdr->page[page].d_dest) :
			(MEI_PRIV(dev)->img_hdr->page[page].p_dest);

	return size;
}

/**
  Free the memory for ARC firmware

  \param   dev      the device pointer
  \param   type   Free all memory or free the unused memory after showtime
  \ingroup Internal
*/
const char *free_str[5] = {
	"Invalid",
	"Free_Reload",
	"Free_Showtime",
	"Free_All",
	"Free_Xdata"
};

static int mei_dfe_mem_chunk_alloc(struct mei_dev *dev, uint32_t idx,
				   uint32_t sz)
{
	struct mei_smmu_mem_info *adsl_mem_info = MEI_PRIV(dev)->adsl_mem_info;
	uint32_t mem_ptr;
	char *org_mem_ptr = NULL;

	/* Allocate memory chunk only if needed*/
	if (adsl_mem_info[idx].org_address == NULL) {
		org_mem_ptr = kmalloc(sz, GFP_KERNEL);
		if (org_mem_ptr == NULL) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - chunk allocation "
						 "failed: chunk=%d, size=%d"
						 MEI_CRLF, idx, sz));
			return(-ENOMEM);
		}

		/* Check if the allocated chunk is not aligned*/
		if (((uint32_t)org_mem_ptr) & (1023)) {
			/* Free current allocated chunk which is not aligned*/
			kfree(org_mem_ptr);

			/* Allocate bigger area for further alignment*/
			org_mem_ptr = kmalloc(sz + 1024, GFP_KERNEL);
			if (org_mem_ptr == NULL) {
				MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
					  (MEI_DBG_PREFIX"ERR - chunk "
							 "allocation failed: "
							 "chunk=%d, size=%d"
							 MEI_CRLF,
							 idx,
							 sz + 1024));
				return(-ENOMEM);
			}

			/* Align allocated memory*/
			mem_ptr = (uint32_t)(org_mem_ptr + 1023) & ~(1024 -1);
		} else {
			mem_ptr = (uint32_t)org_mem_ptr;
		}

		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Allocated memory chunk#%d, "
					 "address=0x%08X"
					 MEI_CRLF, idx,
						  (int)org_mem_ptr));

		adsl_mem_info[idx].address	= (char *) mem_ptr;
		adsl_mem_info[idx].org_address	= org_mem_ptr;
		adsl_mem_info[idx].size		= sz;
	}

	return 0;
}

static int mei_dfe_mem_free(struct mei_dev *dev, int type)
{
	int idx = 0;
	struct mei_smmu_mem_info *adsl_mem_info = MEI_PRIV(dev)->adsl_mem_info;

	for (idx = 0; idx < MAX_BAR_REGISTERS; idx++) {
		if (type == FREE_ALL ||adsl_mem_info[idx].type == type) {
			if (adsl_mem_info[idx].size > 0) {
				MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
					  (MEI_DBG_PREFIX"MSG - Freeing memory chunk#%d, address=0x%08X, " "type=%s"MEI_CRLF, idx,
									(int)adsl_mem_info[idx].org_address,
									free_str[adsl_mem_info[idx].type]));

				if (idx == XDATA_REGISTER) {
					xdata_alloc = 0;
					g_xdata_addr = NULL;
				}

				kfree(adsl_mem_info[idx].org_address);
				adsl_mem_info[idx].org_address = 0;
				adsl_mem_info[idx].address = 0;
				adsl_mem_info[idx].size = 0;
				adsl_mem_info[idx].type = 0;
				adsl_mem_info[idx].nCopy = 0;
			}
		}
	}

	if (mei_arc_swap_buff != NULL) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Freeing codeswap buffer: "
					 "size=%dK, location=0x%08X" MEI_CRLF,
						ksize(mei_arc_swap_buff)/1024,
						(int)mei_arc_swap_buff));

		kfree(mei_arc_swap_buff);
		mei_arc_swap_buff = NULL;
	}

	return 0;
}

static int mei_dfe_mem_alloc(struct mei_dev *dev, int32_t size)
{
	int idx = 0;
	int32_t total_size = 0;
	int err = 0;
	struct mei_smmu_mem_info *adsl_mem_info =
			    ((struct mei_dev_priv *) dev->pPriv)->adsl_mem_info;
	int allocate_size = SDRAM_SEGMENT_SIZE;

	MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - Allocating"
						" memory for image size=%d"
						MEI_CRLF, size));

	/* Alloc Swap Pages*/
	for (idx = 0; size > 0 && idx < MAX_BAR_REGISTERS; idx++) {
		/* skip bar15 for XDATA usage.*/
#ifndef CONFIG_IFXMIPS_MEI_FW_LOOPBACK
		if (idx == XDATA_REGISTER)
			continue;
#endif

		allocate_size = (idx == (MAX_BAR_REGISTERS - 1)) ?
						      size : SDRAM_SEGMENT_SIZE;

		/* Allocate memory chunk*/
		if (mei_dfe_mem_chunk_alloc(dev, (uint32_t)idx,
					    (uint32_t)allocate_size) != 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Chunk#%d, size=%d "
						 "allocate failed"
						 MEI_CRLF, idx, allocate_size));
			err = -ENOMEM;
			goto allocate_error;
		}

		size       -= allocate_size;
		total_size += allocate_size;
	}

	if (size > 0) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - image size is too large"
					 MEI_CRLF));
		err = -EFBIG;
		goto allocate_error;
	}

	/* Return number of allocated chunks*/
	err = idx;

	/* Free unused chunks*/
	for (idx = err; idx < MAX_BAR_REGISTERS; idx++) {
		/* Skip XDATA chunk*/
		if (idx == XDATA_REGISTER)
			continue;

		if (adsl_mem_info[idx].org_address && adsl_mem_info[idx].size) {
			kfree (adsl_mem_info[idx].org_address);
			adsl_mem_info[idx].org_address = 0;
			adsl_mem_info[idx].address = 0;
			adsl_mem_info[idx].size = 0;
			adsl_mem_info[idx].type = 0;
			adsl_mem_info[idx].nCopy = 0;
		}
	}

	return err;

	allocate_error:
	mei_dfe_mem_free(dev, FREE_ALL);

	return err;
}

/**
  Program the BAR registers

  \param   dev      the device pointer
  \param   total_bar   The number of bar to program.
  \ingroup Internal
*/
static int mei_bar_update(struct mei_dev *dev, int total_bar)
{
	int idx = 0;
	struct mei_smmu_mem_info *adsl_mem_info = MEI_PRIV(dev)->adsl_mem_info;

	for (idx = 0; idx < total_bar; idx++) {
		/* skip XDATA register*/
		if (idx == XDATA_REGISTER)
			continue;

		mei_lword_offset_wr(dev,
					(uint32_t)ME_XMEM_BAR_BASE + idx*4,
					(((uint32_t) adsl_mem_info[idx].address)
								 & 0x0FFFFFFF));
	}

	for (idx = total_bar; idx < MAX_BAR_REGISTERS; idx++) {
		if (idx == XDATA_REGISTER
#ifdef CONFIG_BSP_RTT
		    || idx == RTT_FW_BUFFER_REGISTER
#endif /*#ifdef CONFIG_BSP_RTT*/
		   ) {
			continue;
		}

		mei_lword_offset_wr(dev,
					(uint32_t)ME_XMEM_BAR_BASE + idx*4,
					(((uint32_t)
					   adsl_mem_info[total_bar - 1].address)
								 & 0x0FFFFFFF));

		/* These are for /proc/danube_mei/meminfo purpose */
		adsl_mem_info[idx].address =
					   adsl_mem_info[total_bar - 1].address;
		/* Prevent it from being freed */
		adsl_mem_info[idx].size    = 0;
	}

	g_xdata_addr = adsl_mem_info[XDATA_REGISTER].address;

	mei_lword_offset_wr(dev,
				(uint32_t)ME_XMEM_BAR_BASE  + XDATA_REGISTER * 4,
				(((uint32_t) adsl_mem_info [XDATA_REGISTER].address) & 0x0FFFFFFF));

#ifdef CONFIG_BSP_RTT
	mei_lword_offset_wr(dev,
				(uint32_t)ME_XMEM_BAR_BASE  + RTT_FW_BUFFER_REGISTER * 4,
				(((uint32_t) adsl_mem_info [RTT_FW_BUFFER_REGISTER].address)&0x0FFFFFFF));
#endif /*#ifdef CONFIG_BSP_RTT*/

	/* update MEI_XDATA_BASE_SH*/
	mei_lword_offset_wr(dev, (uint32_t) ME_XDATA_BASE_SH,
				((uint32_t)adsl_mem_info[XDATA_REGISTER].address) & 0x0FFFFFFF);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

/* This copies the firmware from secondary storage to 64k memory segment
   in SDRAM */
enum mei_error mei_fw_download(	struct mei_dev *dev, const char *buf,
				uint32_t size, int32_t *loff,
				int32_t *current_offset)
{
	struct arc_img_hdr img_hdr_tmp;
	struct mei_smmu_mem_info *adsl_mem_info = MEI_PRIV(dev)->adsl_mem_info;
	size_t nRead = 0, nCopy = 0;
	char *mem_ptr;
	ssize_t retval = -ENOMEM;
	int idx = 0;

	if (*loff == 0) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Starting firmware download..."
					 MEI_CRLF));

		if (size < sizeof (img_hdr_tmp)) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Firmware size (%d) is "
						 "too small"MEI_CRLF, size));

			return retval;
		}

		copy_from_user((char *)&img_hdr_tmp, buf, sizeof (img_hdr_tmp));

		/* header of image_size and crc are not included.*/
		MEI_PRIV(dev)->image_size = le32_to_cpu(img_hdr_tmp.size) + 8;

		if (MEI_PRIV(dev)->image_size > 1024 * 1024) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Firmware size (%d) is "
						 "too large"MEI_CRLF,
						    MEI_PRIV(dev)->image_size));

			return retval;
		}
		/* check if arc is halt*/
		mei_arc_reset(dev);
		mei_arc_halt(dev);

		/* Allocate FW chunks*/
		retval = mei_dfe_mem_alloc(dev, MEI_PRIV(dev)->image_size);
		if (retval < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - firmware binary chunks "
						 "allocation failed"MEI_CRLF));

			goto error;
		}

		for (idx = 0; idx < retval; idx++) {
			/*skip XDATA register*/
			if (idx == XDATA_REGISTER)
				continue;

			/* Mark allocated chunks according to the FW image size*/
			if (idx * SDRAM_SEGMENT_SIZE <
			    le32_to_cpu (img_hdr_tmp.page[0].p_offset))
				adsl_mem_info[idx].type = FREE_RELOAD;
			else
				adsl_mem_info[idx].type = FREE_SHOWTIME;

			/* Reset Chunk Copy size info*/
			adsl_mem_info[idx].nCopy = 0;
		}

		MEI_PRIV(dev)->bar = retval;

		MEI_PRIV(dev)->img_hdr =
				  (struct arc_img_hdr*)adsl_mem_info[0].address;

		/* Removed extra 1k allocation to avoid slab allocating it
		   in 128k Allocate only if XDATA_REGISTER is not allocated
		   previously */
		if (xdata_alloc==0) {
			/* Allocate XDATA chunk*/
			if (mei_dfe_mem_chunk_alloc(dev, XDATA_REGISTER,
						    SDRAM_SEGMENT_SIZE) != 0) {
				MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
					  (MEI_DBG_PREFIX"ERR - XDATA chunk "
							 "allocation failed"
							 MEI_CRLF));
				goto error;
			}

			xdata_alloc = 1;
			adsl_mem_info[XDATA_REGISTER].type = FREE_XDATA;
		}

#ifdef CONFIG_BSP_RTT
		if (mei_dfe_mem_chunk_alloc( dev, RTT_FW_BUFFER_REGISTER,
					     RTT_BUFFER_SIZE) != 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - RTT memory buffer "
						 "allocation failed."MEI_CRLF));
		}
#endif /*#ifdef CONFIG_BSP_RTT*/

		mei_bar_update(dev, (MEI_PRIV(dev)->bar));
	} else if (MEI_PRIV(dev)-> image_size == 0) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - firmware size=0"MEI_CRLF));
		goto error;
	}

	nRead = 0;
	while (nRead < size) {
		int32_t offset = ((int32_t) (*loff) + nRead) % SDRAM_SEGMENT_SIZE;

		idx     = (((int32_t)(*loff)) + nRead) / SDRAM_SEGMENT_SIZE;
		mem_ptr = (char *)KSEG1ADDR((uint32_t) (adsl_mem_info[idx].address) + offset);

		if ((size - nRead + offset) > SDRAM_SEGMENT_SIZE)
			nCopy = SDRAM_SEGMENT_SIZE - offset;
		else
			nCopy = size - nRead;

		copy_from_user(mem_ptr, buf + nRead, nCopy);

		for (offset = 0; offset < (nCopy / 4); offset++)
			((uint32_t *) mem_ptr)[offset] =
				le32_to_cpu(((uint32_t *) mem_ptr)[offset]);

		nRead			 += nCopy;
		adsl_mem_info[idx].nCopy += nCopy;
	}

	*loff		+= size;
	*current_offset  = size;

	return DSL_DEV_MEI_ERR_SUCCESS;

error:
	mei_dfe_mem_free(dev, FREE_ALL);
	return DSL_DEV_MEI_ERR_FAILURE;
}
/*
 * Register a callback event.
 * Return:
 * -1 if the event already has a callback function registered.
 *  0 success
 */
int32_t mei_event_cb_register(struct mei_event_cb *cb)
{
	if (!cb) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - invalid parameter for CB "
					 "registration" MEI_CRLF));

		return -EINVAL;
	}

	if (cb->event > DSL_BSP_CB_LAST || cb->event < DSL_BSP_CB_FIRST) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - invalid CB event %d"
					 MEI_CRLF, cb->event));

		return -EINVAL;
	}

	if (dsl_bsp_event_callback[cb->event].function) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - CB event %d already has a "
					 "callback function " "registered"
					 MEI_CRLF, cb->event));

		return -1;
	} else {
		dsl_bsp_event_callback[cb->event].function = cb->function;
		dsl_bsp_event_callback[cb->event].event    = cb->event;
		dsl_bsp_event_callback[cb->event].data     = cb->data;
	}

	return 0;
}

int32_t mei_event_cb_unregister(struct mei_event_cb *cb)
{
	if (!cb) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - invalid parameter for CB "
					 "unregister"MEI_CRLF));

		return -EINVAL;
	}

	if (cb->event > DSL_BSP_CB_LAST || cb->event < DSL_BSP_CB_FIRST) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - invalid CB event %d"
					 MEI_CRLF, cb->event));

		return -EINVAL;
	}

	if (dsl_bsp_event_callback[cb->event].function) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Unregistering event %d"
					 MEI_CRLF, cb->event));

		dsl_bsp_event_callback[cb->event].function = NULL;
		dsl_bsp_event_callback[cb->event].data     = NULL;
	} else {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - event %d is not registered"
					 MEI_CRLF, cb->event));

		return -1;
	}

	return 0;
}

/**
  MEI Dying Gasp interrupt handler

  \param int1
  \param void0
  \param regs   Pointer to the structure of danube mips registers

  \ingroup   Internal
*/
static irqreturn_t mei_dgasp_irq_handle(int int1, void *void0)
{
	struct mei_dev *dev = (struct mei_dev *) void0;
	enum mei_cb_type event;

	if (dev == NULL) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - unable to handle interrupt, "
					 "dev is NULL" MEI_CRLF));
		return IRQ_HANDLED;
	}

#ifndef CONFIG_SMP
	disable_irq(dev->nIrq[IFX_DYING_GASP]);
#else
	disable_irq_nosync(dev->nIrq[IFX_DYING_GASP]);
#endif

	event = DSL_BSP_CB_DYING_GASP;

	if (dsl_bsp_event_callback[event].function) {
		(*dsl_bsp_event_callback[event].function)(
			dev, event, dsl_bsp_event_callback[event].data);
	}

#ifdef CONFIG_USE_EMULATOR
	MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
		  (MEI_DBG_PREFIX"MSG - Dying Gasp! Shutting Down... "
				 "(Work around for Amazon-S Venus emulator)"
				 MEI_CRLF));
#else
	MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
		  (MEI_DBG_PREFIX"MSG - Dying Gasp! Shutting Down..."
				 MEI_CRLF)); /* Ask init to reboot us */
	/*kill_proc (1, SIGINT, 1);*/
#endif

	return IRQ_HANDLED;
}

extern void ifx_usb_enable_afe_oc(void);

/**
  MEI interrupt handler

  \param int1
  \param void0
  \param regs   Pointer to the structure of danube mips registers

  \ingroup   Internal
*/
static irqreturn_t mei_irq_handle(int int1, void *void0)
{
	uint32_t scratch;
	struct mei_dev *dev = (struct mei_dev *) void0;
	enum mei_cb_type event;
#if defined(CONFIG_IFXMIPS_MEI_FW_LOOPBACK) && defined(DFE_PING_TEST)
	DFE_LoopbackIrqHandler(dev);

	return IRQ_HANDLED;
#endif /*CONFIG_AMAZON_S_MEI_FW_LOOPBACK*/

	if (dev == NULL) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - unable to handle interrupt, "
					 "dev is NULL" MEI_CRLF));

		return IRQ_HANDLED;
	}

	mei_dbg_rd(dev, ARC_MEI_MAILBOXR, &scratch, 1);

	if (scratch & OMB_CODESWAP_MESSAGE_MSG_TYPE_MASK) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - Code Swap "
							"Request interrupt received"MEI_CRLF));

		return IRQ_HANDLED;
	} else if (scratch & OMB_CLEAREOC_INTERRUPT_CODE) {
		/* clear eoc message interrupt*/
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - CEOC "
							"interrupt received"MEI_CRLF));

		event = DSL_BSP_CB_CEOC_IRQ;

		mei_lword_offset_wr(dev, (uint32_t) ME_ARC2ME_STAT,
					ARC_TO_MEI_MSGAV);

		if (dsl_bsp_event_callback[event].function) {
			(*dsl_bsp_event_callback[event].function)(dev, event,
								  dsl_bsp_event_callback[event].data);
		}
	} else if (scratch & OMB_REBOOT_INTERRUPT_CODE) {
		/* Reboot*/
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - REBOOT interrupt received"MEI_CRLF));

		event = DSL_BSP_CB_FIRMWARE_REBOOT;

		mei_lword_offset_wr(dev, (uint32_t) ME_ARC2ME_STAT,
					ARC_TO_MEI_MSGAV);

		if (dsl_bsp_event_callback[event].function) {
			(*dsl_bsp_event_callback[event].function)(dev, event,
								  dsl_bsp_event_callback[event].data);
		}
	} else if (scratch & OMB_RTT_DATA_READY) {
		mei_lword_offset_wr(dev, (uint32_t) ME_ARC2ME_STAT,
					ARC_TO_MEI_MSGAV);

#ifdef CONFIG_BSP_RTT
		if (dbg_rtt_irq_skipped >= dbg_rtt_skip_irq) {
			int i;

			for ( i = 0; i < rtt_pkt_per_irq; ++i ) {
				int index_in_queue = rtt_pkt_cnt % rtt_buf_size;

				void* addr = MEI_PRIV(dev)->
						   adsl_mem_info[
							RTT_FW_BUFFER_REGISTER].
							  address +
								rtt_pkt_size *
								 index_in_queue;

				mei_rtt_pkt_send(
				   (union rtt_packet*)KSEG1ADDR((char*)(addr)));

				rtt_pkt_cnt++;
			}

			dbg_rtt_irq_skipped = 0;
		} else {
			dbg_rtt_irq_skipped++;
		}
#endif /*#ifdef CONFIG_BSP_RTT*/
	} else { /* normal message*/
		mei_mbx_rd(dev, MEI_PRIV(dev)->CMV_RxMsg, MSG_LENGTH);

		if (MEI_PRIV(dev)-> cmv_waiting == 1) {
			MEI_PRIV(dev)-> arcmsgav = 1;
			MEI_PRIV(dev)-> cmv_waiting = 0;
#if !defined(BSP_PORT_RTEMS)
			MEI_WAKEUP_EVENT (MEI_PRIV(dev)->wait_queue_arcmsgav);
#endif
		} else {
			MEI_PRIV(dev)-> modem_ready_cnt++;

			memcpy((char *) MEI_PRIV(dev)->Recent_indicator,
			       (char *) MEI_PRIV(dev)->CMV_RxMsg, MSG_LENGTH * 2);

			if (((MEI_PRIV(dev)->CMV_RxMsg[0] & 0xff0) >> 4) ==
			    D2H_AUTONOMOUS_MODEM_READY_MSG) {
				/*check ARC ready message*/
				MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - "
									"MODEM_READY message received"MEI_CRLF));

				MEI_PRIV(dev)->modem_ready = 1;
				MEI_WAKEUP_EVENT (MEI_PRIV(dev)->wait_queue_modemready);
			}
		}
	}

	return IRQ_HANDLED;
}

int32_t mei_atm_led_cb_register(int (*ifx_adsl_ledcallback) (void))
{
	g_adsl_ledcallback = ifx_adsl_ledcallback;
	return 0;
}

int mei_atm_led_cb_unregister(int (*ifx_adsl_ledcallback) (void))
{
	g_adsl_ledcallback = adsl_dummy_ledcallback;
	return 0;
}

#ifdef CONFIG_IFXMIPS_MEI_FW_LOOPBACK

static void mei_bfm_wait(uint32_t cycle)
{
	uint32_t i;

	for (i = 0; i < cycle; i++);
}

static void mei_reg_long_wr(uint32_t addr, uint32_t data)
{
	MEI_WRITE_REGISTER_L(data, addr);
}

static uint32_t mei_reg_long_rd(uint32_t addr)
{
	return MEI_READ_REGISTER_L (addr);
}

/** \todo not used at all, subject for removal!
*/
/* This routine writes the mailbox with the data in an input array */
static void mei_dbg_mbx_wr(uint32_t *mboxarray, uint32_t size)
{
	mei_dbg_wr(&dsl_devices[0], IMBOX_BASE, mboxarray, size);

	MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - write to "
						"0x%08X"MEI_CRLF, IMBOX_BASE));

	mei_lword_offset_wr(&dsl_devices[0],
				(uint32_t)ME_ME2ARC_INT, MEI_TO_ARC_MSGAV);
}

/** \todo not used at all, subject for removal!
*/
/* This routine reads the output mailbox and places the results into an array */
static void mei_dbg_mbx_rd(uint32_t *mboxarray, uint32_t size)
{
	mei_dbg_rd(&dsl_devices[0], OMBOX_BASE, mboxarray, size);

	MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_MSG,(MEI_DBG_PREFIX"MSG - read from "
						"0x%08X"MEI_CRLF, OMBOX_BASE));
}

static void mei_arc_wr(uint32_t address, uint32_t value)
{
	uint32_t i, check = 0;

	/* Write address register */
	MEI_WRITE_REGISTER_L(address, ME_DBG_WR_AD + MIPS_MEI_BASE_ADDR);

	/* Write data register */
	MEI_WRITE_REGISTER_L(value, ME_DBG_DATA + MIPS_MEI_BASE_ADDR);

	/* wait until complete - timeout at 40 */
	for (i = 0; i < 40; i++) {
		check = MEI_READ_REGISTER_L(ME_ARC2ME_STAT + MIPS_MEI_BASE_ADDR);

		if ((check & ARC_TO_MEI_DBG_DONE)) {
			break;
		}
	}

	/* clear the flag */
	MEI_WRITE_REGISTER_L(ARC_TO_MEI_DBG_DONE,
			     ME_ARC2ME_STAT + MIPS_MEI_BASE_ADDR);
}

void mei_arc_code_page_download(uint32_t nArcCodeLength, uint32_t *pStartAddr)
{
	int count;

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_MSG,
		  (MEI_DBG_PREFIX"MSG - Try to download pages,size=%d"
				 MEI_CRLF, arc_code_length));

	mei_control_mode_set(&dsl_devices[0], MEI_MASTER_MODE);

	mei_arc_halt(&dsl_devices[0]);

	mei_lword_offset_wr(&dsl_devices[0], (uint32_t)ME_DX_AD, 0);

	for (count = 0; count < arc_code_length; count++)
		mei_lword_offset_wr(&dsl_devices[0], (uint32_t)ME_DX_DATA,
				    *(start_address + count));

	mei_control_mode_set(&dsl_devices[0], JTAG_MASTER_MODE);
}

static int mei_jump_table_load(uint32_t addr)
{
	int i;
	uint32_t addr_le, addr_be;
	uint32_t jump_table[32];

	for (i = 0; i < 16; i++) {
		addr_le = i * 8 + addr;
		addr_be = ((addr_le >> 16) & 0xffff);
		addr_be |= ((addr_le & 0xffff) << 16);
		jump_table[i * 2 + 0] = 0x0f802020;
		jump_table[i * 2 + 1] = addr_be;
	}

	mei_arc_code_page_download(32, &jump_table[0]);

	return 0;
}

int got_int = 0;

void DFE_LoopbackIrqHandler(struct mei_dev *dev)
{
	uint32_t rd_mbox[10];

	memset(&rd_mbox[0], 0, 10 * 4);

	MboxRead(&rd_mbox[0], 6);

	if (rd_mbox[0] == 0x0) {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Get
							"ARC_ACK"MEI_CRLF));
		got_int = 1;
	} else if (rd_mbox[0] == 0x5) {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Get "
							"ARC_BUSY"MEI_CRLF));
		got_int = 2;
	} else if (rd_mbox[0] == 0x3) {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Get "
							"ARC_EDONE"MEI_CRLF));

		if (rd_mbox[1] == 0x0) {
			got_int = 3;
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Get "
								"E_MEMTEST"MEI_CRLF));

			if (rd_mbox[2] != 0x1) {
				got_int = 4;
				MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Get "
									"Result 0x%X"MEI_CRLF, rd_mbox[2]));
			}
		}
	}

	mei_lword_offset_wr(&dsl_devices[0], (uint32_t)ME_ARC2ME_STAT,
				ARC_TO_MEI_DBG_DONE);

	MEI_MASK_AND_ACK_IRQ(dev->nIrq[IFX_DFEIR]);

	disable_irq(dev->nIrq[IFX_DFEIR]);
}

static void MEI_MemTestResultWait(void)
{
	uint32_t mbox[5];
	mbox[0] = 0;

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Waiting "
						"Start"MEI_CRLF));

	while (mbox[0] == 0) {
		MboxRead(&mbox[0], 5);
	}

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - Try to get mem "
						"test result"MEI_CRLF));

	MboxRead(&mbox[0], 5);

	if (mbox[0] == 0xA) {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN, (MEI_DBG_PREFIX"MSG - Success"
							 MEI_CRLF));
	} else if (mbox[0] == 0xA) {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"ERR - Fail, "
							"address %X, except data %X, receive data %X"MEI_CRLF, mbox[1], mbox[2],
							mbox[3]));
	} else {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"ERR - Fail."
							MEI_CRLF));
	}
}

	#ifdef DFE_PING_TEST
static int MEI_ArcPingTest(struct mei_dev *dev)
{
#define MEI_PING 0x00000001
	uint32_t wr_mbox[10], rd_mbox[10];
	int i;

	for (i = 0; i < 10; i++) {
		wr_mbox[i] = 0;
		rd_mbox[i] = 0;
	}

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - send ping msg."MEI_CRLF));

	wr_mbox[0] = MEI_PING;
	MboxWrite(&wr_mbox[0], 10);

	while (got_int == 0)
		MEI_WAIT(100);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - send start event"MEI_CRLF));

	got_int = 0;

	wr_mbox[0] = 0x4;
	wr_mbox[1] = 0;
	wr_mbox[2] = 0;
	wr_mbox[3] = (uint32_t)0xf5acc307e;
	wr_mbox[4] = 5;
	wr_mbox[5] = 2;
	wr_mbox[6] = 0x1c000;
	wr_mbox[7] = 64;
	wr_mbox[8] = 0;
	wr_mbox[9] = 0;

	MboxWrite(&wr_mbox[0], 10);

	DSL_ENABLE_IRQ(dev->nIrq[IFX_DFEIR]);

	mei_lword_offset_wr(&dsl_devices[0],
				(uint32_t) ME_ME2ARC_INT,
				MEI_TO_ARC_MSGAV);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - "
						"sleeping"MEI_CRLF));

	while (1) {
		if (got_int > 0) {
			if (got_int > 3) {
				MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - got "
									"int >>>> 3"MEI_CRLF));
			} else {
				MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - got "
									"int = %d"MEI_CRLF, got_int));
			}

			got_int = 0;
			DSL_ENABLE_IRQ(dev->nIrq[IFX_DFEIR]);
		}

		MEI_WAIT(100);
	}

	return 0;
}
	#endif /*#ifdef DFE_PING_TEST*/

static enum mei_error mei_dfe_lb_test(void)
{
	int i = 0;
	uint32_t arc_debug_data = 0, temp;
	struct mei_dev *dev = &dsl_devices[0];
	uint32_t wr_mbox[10];

	mei_arc_reset(dev);

	/* start the clock*/
	arc_debug_data = ACL_CLK_MODE_ENABLE;
	mei_dbg_wr(dev, CRI_CCR0, &arc_debug_data, 1);

#if defined( DFE_PING_TEST )|| defined( DFE_ATM_LOOPBACK)
	mei_control_mode_set(dev, MEI_MASTER_MODE);

	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK, AUX_XMEM_LTEST, 0);
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	mei_control_mode_set(dev, MEI_MASTER_MODE);

	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK, AUX_XDMA_GAP, 0);
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	mei_control_mode_set(dev, MEI_MASTER_MODE);
	temp = 0;
	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK,
			      (uint32_t) ME_XDATA_BASE_SH + MIPS_MEI_BASE_ADDR, temp);
	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	i = mei_dfe_mem_alloc(dev, SDRAM_SEGMENT_SIZE * 16);
	if (i >= 0) {
		int idx;

		for (idx = 0; idx < i; idx++) {
			MEI_PRIV(dev)->adsl_mem_info[idx].type = FREE_RELOAD;

			MEI_WRITE_REGISTER_L((((uint32_t)
					       MEI_PRIV(dev)->adsl_mem_info[idx].address) & 0x0fffffff),
					     MIPS_MEI_BASE_ADDR + ME_XMEM_BAR_BASE  + idx * 4);

			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: "
								"bar%d(%X)=%X\n"MEI_CRLF, idx, MIPS_MEI_BASE_ADDR + ME_XMEM_BAR_BASE +
								idx * 4, (((uint32_t)((struct mei_dev_priv *)
										      dev->pPriv)->adsl_mem_info[idx].address) & 0x0fffffff)));

			memset((uint8_t*)MEI_PRIV(dev)->adsl_mem_info[idx].address,
			       0, SDRAM_SEGMENT_SIZE);
		}

		mei_lword_offset_wr(dev, (uint32_t) ME_XDATA_BASE_SH,
					((uint32_t)MEI_PRIV(dev)->adsl_mem_info[XDATA_REGISTER].address)
					& 0x0FFFFFFF);
	} else {
		MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_ERR,(MEI_DBG_PREFIX"ERR - LBT: cannot "
							"load image: no memory"MEI_CRLF));

		return DSL_DEV_MEI_ERR_FAILURE;
	}

	/*WriteARCreg(AUX_IC_CTRL,2);*/
	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: Setting "
						"MEI_MASTER_MODE..."MEI_CRLF));

	mei_control_mode_set(dev, MEI_MASTER_MODE);

	mei_dbg_lword_wr(dev, MEI_DEBUG_DEC_AUX_MASK, AUX_IC_CTRL, 2);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: Setting "
						"JTAG_MASTER_MODE..."MEI_CRLF));

	mei_control_mode_set(dev, JTAG_MASTER_MODE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: Halting "
						"ARC..."MEI_CRLF));

	mei_arc_halt(&dsl_devices[0]);

#ifdef DFE_PING_TEST

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: ping test "
						"image size=%d"MEI_CRLF, sizeof(arc_ahb_access_code)));

	memcpy((uint8_t *)(MEI_PRIV(dev)->adsl_mem_info[0].address +
			       0x1004), &arc_ahb_access_code[0], sizeof (arc_ahb_access_code));
	jump_table_load(0x80000 + 0x1004);

#endif /*DFE_PING_TEST*/

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: ARC ping "
						"test code download complete" MEI_CRLF));
#endif /*defined( DFE_PING_TEST )|| defined( DFE_ATM_LOOPBACK)*/
#ifdef DFE_MEM_TEST
	mei_lword_offset_wr(&dsl_devices[0],(uint32_t) ME_ARC2ME_MASK,
				MSGAV_EN);

	ArcCodePageDownload(1537, &code_array[0]);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: ARC mem "
						"test code download complete" MEI_CRLF));

#endif /*DFE_MEM_TEST*/
#ifdef DFE_ATM_LOOPBACK
	arc_debug_data = 0xf;
	ArcCodePageDownload(sizeof(code_array) / sizeof(*code_array),
			    &code_array[0]);
	wr_mbox[0] = 0;	     /* TIMER_DELAY   - org: 1024*/
	wr_mbox[1] = 0;	     /* TXFB_START0*/
	wr_mbox[2] = 0x7f;   /* TXFB_END0     - org: 49*/
	wr_mbox[3] = 0x80;   /* TXFB_START1   - org: 80*/
	wr_mbox[4] = 0xff;   /* TXFB_END1     - org: 109*/
	wr_mbox[5] = 0x100;  /* RXFB_START0   - org: 0*/
	wr_mbox[6] = 0x17f;  /* RXFB_END0     - org: 49*/
	wr_mbox[7] = 0x180;  /* RXFB_START1   - org: 256*/
	wr_mbox[8] = 0x1ff;  /* RXFB_END1     - org: 315*/
	MboxWrite(&wr_mbox[0], 9);

	/* Start Iridia IT_AMODE (in dmp access) why is it required?*/
	mei_dbg_wr(&dsl_devices[0], 0x32010, &arc_debug_data, 1);
#endif /* DFE_ATM_LOOPBACK*/

	mei_irq_enable(dev);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,(MEI_DBG_PREFIX"MSG - LBT: Run ARC..."
						MEI_CRLF));

	mei_arc_run(&dsl_devices[0]);

#ifdef DFE_PING_TEST
	ArcPingTesting(dev);
#endif /* DFE_PING_TEST*/

#ifdef DFE_MEM_TEST
	mem_test_result_wait();
#endif /* DFE_MEM_TEST*/

	MEI_DFEMemoryFree(dev, FREE_ALL);

	return DSL_DEV_MEI_ERR_SUCCESS;
}

#endif /* CONFIG_AMAZON_S_MEI_FW_LOOPBACK*/

static int mei_dev_node_init(int num)
{
	if (num == 0) {
		if ((dev_major = register_chrdev(dev_major, IFX_MEI_DEVNAME,
						 &bsp_mei_operations)) < 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,(MEI_DBG_PREFIX"ERR - "
								"register_chrdev(%d %s) failed"MEI_CRLF, dev_major, IFX_MEI_DEVNAME));

			return -ENODEV;
		}
	}

	return 0;
}

static int mei_dev_node_cleanup(int num)
{
	if (num == 0)
		unregister_chrdev(dev_major, MEI_DIRNAME);

	return 0;
}

static int mei_dev_init(int num)
{
	struct mei_dev *dev;
	dev = &dsl_devices[num];

	if (dev == NULL)
		return -ENOMEM;

	dev->pPriv = &sDanube_Mei_Private[num];

	memset(dev->pPriv, 0, sizeof (struct mei_dev_priv));

	memset(&MEI_PRIV(dev)->adsl_mem_info[0], 0,
	       sizeof (struct mei_smmu_mem_info) * MAX_BAR_REGISTERS);

	if (num == 0) {
		dev->nIrq[IFX_DFEIR]      = MIPS_MEI_INT;
		dev->nIrq[IFX_DYING_GASP] = MIPS_MEI_DYING_GASP_INT;
		dev->base_address = MIPS_MEI_BASE_ADDR;

		/* Power up MEI */
		DSL_DFE_PMU_SETUP(IFX_PMU_ENABLE);
		AHBM_PMU_SETUP(IFX_PMU_ENABLE);
	}

	dev->nInUse = 0;
	MEI_PRIV(dev)->modem_ready = 0;
	MEI_PRIV(dev)->arcmsgav = 0;

	/* for ARCMSGAV*/
	MEI_INIT_WAKELIST("arcq", MEI_PRIV(dev)->wait_queue_arcmsgav);
	/* for arc modem ready*/
	MEI_INIT_WAKELIST("arcr", MEI_PRIV(dev)->wait_queue_modemready);

	/* semaphore initialization, mutex*/
	MEI_MUTEX_INIT(MEI_PRIV(dev)->mei_cmv_sema, 1);

	if (request_irq(dev->nIrq[IFX_DFEIR], mei_irq_handle, 0, "DFEIR",
			dev) != 0) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - request_irq %d failed"
					 MEI_CRLF, dev->nIrq[IFX_DFEIR]));
		return -1;
	}

	if (request_irq(dev->nIrq[IFX_DYING_GASP], mei_dgasp_irq_handle,
			0, "DYING_GASP", dev) != 0) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - request_irq %d failed"
					 MEI_CRLF, dev->nIrq[IFX_DYING_GASP]));
		return -1;
	}

	return 0;
}

static int mei_dev_exit(int num)
{
	struct mei_dev *dev;
	dev = &dsl_devices[num];

	if (dev == NULL)
		return -EIO;

	disable_irq(dev->nIrq[IFX_DFEIR]);
	disable_irq(dev->nIrq[IFX_DYING_GASP]);

	free_irq(dev->nIrq[IFX_DFEIR], dev);
	free_irq(dev->nIrq[IFX_DYING_GASP], dev);

	return 0;
}

static struct mei_dev *mei_handle_get(int maj, int num)
{
	if (num > BSP_MAX_DEVICES)
		return NULL;

	return &dsl_devices[num];
}

struct mei_dev *mei_drv_handle_get(int32_t maj, int32_t num)
{
	struct mei_dev *dev;

	if (num > BSP_MAX_DEVICES)
		return NULL;

	dev = &dsl_devices[num];

	if (!try_module_get(dev->owner))
		return NULL;

	dev->nInUse++;

	return dev;
}


int mei_drv_handle_delete(struct mei_dev *nHandle)
{
	struct mei_dev *dev = (struct mei_dev *) nHandle;

	if (dev->nInUse)
		dev->nInUse--;

	module_put(dev->owner);

	return 0;
}

static int mei_open(struct inode *ino,
			  struct file *fil)
{
	int maj = MAJOR(ino->i_rdev);
	int num = MINOR(ino->i_rdev);
	struct mei_dev *dev = NULL;

	if ((dev = mei_drv_handle_get (maj, num)) == NULL) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - open(%d:%d) fail"MEI_CRLF,
								 maj, num));
		return -EIO;
	}

	fil->private_data = dev;

	return 0;
}

static int mei_release(struct inode *ino,
			     struct file *pFil)
{
	int num = MINOR(ino->i_rdev);
	struct mei_dev *dev;

	dev = &dsl_devices[num];

	if (dev == NULL)
		return -EIO;

	DSL_BSP_DriverHandleDelete(dev);

	return 0;
}

/**
 * Callback function for linux userspace program writing
 */
static ssize_t mei_write(struct file *filp, const char *buf, size_t size,
			 loff_t *loff)
{
	enum mei_error mei_error = DSL_DEV_MEI_ERR_FAILURE;
	int32_t offset = 0;
	struct mei_dev *dev = (struct mei_dev *) filp->private_data;

	if (dev == NULL)
		return -EIO;

	mei_error = mei_fw_download(dev, buf, size, (int32_t *)loff, &offset);

	if (mei_error == DSL_DEV_MEI_ERR_FAILURE)
		return -EIO;

	return(ssize_t)offset;
}

/**
 * Callback function for linux userspace program ioctling
 */
static int mei_ioctl_copy_from(	int from_kernel, char *dest, char *from,
				int size)
{
	int ret = 0;

	if (!from_kernel)
		ret = copy_from_user((char *) dest, (char *) from, size);
	else
		ret = (int)memcpy((char *) dest, (char *) from, size);

	return ret;
}

static int mei_ioctl_copy_to(int from_kernel,
				 char *dest,
				 char *from,
				 int size)
{
	int ret = 0;

	if (!from_kernel)
		ret = copy_to_user((char *)dest, (char *)from, size);
	else
		ret = (int)memcpy((char *)dest, (char *)from, size);

	return ret;
}

static int mei_ioctl(struct mei_dev *dev, int from_kernel, uint32_t command,
		     uint32_t lon)
{
	int i = 0;
	int meierr = DSL_DEV_MEI_ERR_SUCCESS;
	uint32_t base_address = MIPS_MEI_BASE_ADDR;
	struct mei_winhost_msg winhost_msg, m;
	struct mei_debug debugrdwr;
	struct mei_reg regrdwr;

	switch (command) {
	case DSL_FIO_BSP_CMV_WINHOST:
		mei_ioctl_copy_from(from_kernel,
				    (char *)winhost_msg.msg.TxMessage,
				    (char *) lon, MSG_LENGTH * 2);

		meierr = mei_cmv_send(dev, winhost_msg.msg.TxMessage,
				      YES_REPLY, winhost_msg.msg.RxMessage);
		if (meierr != DSL_DEV_MEI_ERR_SUCCESS) {
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - WINHOST CMV fail "
						 ":TxMessage:%X %X %X %X, "
						 "RxMessage:%X %X %X %X %X"
						 MEI_CRLF,
						   winhost_msg.msg.TxMessage[0],
						   winhost_msg.msg.TxMessage[1],
						   winhost_msg.msg.TxMessage[2],
						   winhost_msg.msg.TxMessage[3],
						   winhost_msg.msg.RxMessage[0],
						   winhost_msg.msg.RxMessage[1],
						   winhost_msg.msg.RxMessage[2],
						   winhost_msg.msg.RxMessage[3],
						   winhost_msg.msg.RxMessage[4]
						   ));
			meierr = DSL_DEV_MEI_ERR_FAILURE;
		} else {
			mei_ioctl_copy_to(from_kernel, (char *)lon,
					  (char *)winhost_msg.msg.RxMessage,
					  MSG_LENGTH * 2);
		}
		break;

	case DSL_FIO_BSP_CMV_READ:
		mei_ioctl_copy_from(from_kernel, (char *)(&regrdwr),
				  (char *)lon, sizeof (struct mei_reg));

		mei_lword_rd((uint32_t) regrdwr.iAddress,
				 (uint32_t *) & (regrdwr.iData));

		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&regrdwr), sizeof (struct mei_reg));

		break;

	case DSL_FIO_BSP_CMV_WRITE:
		mei_ioctl_copy_from(from_kernel, (char *)(&regrdwr),
				    (char *)lon, sizeof (struct mei_reg));
		mei_lword_wr((uint32_t)regrdwr.iAddress, regrdwr.iData);
		break;

	case DSL_FIO_BSP_GET_BASE_ADDRESS:
		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&base_address),
				  sizeof (base_address));
		break;

	case DSL_FIO_BSP_IS_MODEM_READY:
		i = mei_is_modem_ready(dev);
		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&i), sizeof (int));
		meierr = DSL_DEV_MEI_ERR_SUCCESS;
		break;

	case DSL_FIO_BSP_RESET:
	case DSL_FIO_BSP_REBOOT:
		/* This delay has been added during investigations within
		   context of HDT00225573 (a-se compact board issue with ahb
		   access) issue. */
		MEI_WAIT(100);

		meierr = mei_cpu_mode_set(dev, DSL_CPU_RESET);
		meierr = mei_cpu_mode_set(dev, DSL_CPU_HALT);
		break;

	case DSL_FIO_BSP_HALT:
		meierr = mei_cpu_mode_set(dev, DSL_CPU_HALT);
		break;

	case DSL_FIO_BSP_RUN:
		meierr = mei_cpu_mode_set(dev, DSL_CPU_RUN);
		break;

	case DSL_FIO_BSP_BOOTDOWNLOAD:
		meierr = mei_boot_code_download(dev);
		break;

	case DSL_FIO_BSP_JTAG_ENABLE:
		meierr = mei_arc_jtag_enable(dev, 1);
		break;

	case DSL_FIO_BSP_REMOTE:
		mei_ioctl_copy_from(from_kernel, (char *)(&i),
				    (char *)lon, sizeof (int));
		meierr = mei_mbx_irq_enable(dev, i);
		break;

	case DSL_FIO_BSP_DSL_START:
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - DSL_FIO_BSP_DSL_START"
					 MEI_CRLF));

		if ((meierr = mei_modem_run(dev)) != DSL_DEV_MEI_ERR_SUCCESS) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - modem run failed"
						 MEI_CRLF));

			meierr = DSL_DEV_MEI_ERR_FAILURE;
		}
		break;

	case DSL_FIO_BSP_DEBUG_READ:
	case DSL_FIO_BSP_DEBUG_WRITE:
		mei_ioctl_copy_from(from_kernel,(char *)(&debugrdwr),
				  (char *)lon, sizeof(debugrdwr));

		meierr = mei_dbg_mem_access(dev,
					    command == DSL_FIO_BSP_DEBUG_READ ?
						DSL_BSP_MEMORY_READ :
						DSL_BSP_MEMORY_WRITE,
					    debugrdwr.iAddress,
					    debugrdwr.buffer,
					    debugrdwr.iCount);

		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&debugrdwr), sizeof(debugrdwr));
		break;

	case DSL_FIO_BSP_GET_VERSION:
		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&bsp_mei_version),
				  sizeof(struct mei_version));
		break;

	case DSL_FIO_BSP_GET_CHIP_INFO:
		bsp_chip_info.major = 1;
		bsp_chip_info.minor =
				  MIPS_MPS_CHIPID_VERSION_GET(*MIPS_MPS_CHIPID);

		mei_ioctl_copy_to(from_kernel, (char *)lon,
				  (char *)(&bsp_chip_info),
				  sizeof (struct mei_chip_info));
		meierr = DSL_DEV_MEI_ERR_SUCCESS;
		break;

	case DSL_FIO_BSP_FREE_RESOURCE:
		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_STAT, 4, 0, 1, NULL,
			     m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage,
				 YES_REPLY,
				 m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS) {
			meierr = DSL_DEV_MEI_ERR_FAILURE;
			return -EIO;
		}

		MEI_DEBUG(MEI_DBG_MOD_CMV, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - RxMessage[4] = %#x\n"
					 MEI_CRLF, m.msg.RxMessage[4]));

		if (!(m.msg.RxMessage[4] & DSL_DEV_STAT_CODESWAP_COMPLETE)) {
			meierr = DSL_DEV_MEI_ERR_FAILURE;
			return -EAGAIN;
		}

		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_MSG,
			  (MEI_DBG_PREFIX"MSG - Freeing all memories marked "
					 "FREE_SHOWTIME" MEI_CRLF));

		mei_dfe_mem_free(dev, FREE_SHOWTIME);
		meierr = DSL_DEV_MEI_ERR_SUCCESS;
		break;

#ifdef CONFIG_BSP_RTT
	case DSL_FIO_BSP_RTT_INIT:
		{
			struct mei_rtt_init init;

			mei_ioctl_copy_from(from_kernel,
					    (char*)&init,(char*)lon,
					    sizeof(init));

			if (mei_rtt_sock_init(&init)
						 != DSL_DEV_MEI_ERR_SUCCESS ) {
				meierr = -EIO;
			}
		}
		break;

	case DSL_FIO_BSP_RTT_CONFIG:

		mei_ioctl_copy_from(from_kernel,(char*)&rtt_config,
				  (char*)lon,sizeof(rtt_config));

		break;

	case DSL_FIO_BSP_RTT_STATISTICS_GET:
		{
			struct mei_rtt_statistics stat;

			stat.sw_pkt_dropped = rtt_pkt_dropped;
			stat.sw_pkt_send    = rtt_pkt_sent;

			mei_ioctl_copy_to(from_kernel, (char*)lon,
					  (char*)&stat, sizeof(stat));
		}
		break;
#endif /*#ifdef CONFIG_BSP_RTT*/

#ifdef CONFIG_IFXMIPS_AMAZON_SE
	case DSL_FIO_ARC_MUX_TEST:
		AMAZON_SE_MEI_ARC_MUX_Test();
		break;
#endif

	default:
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Invalid IOCTL command: %d"
					 MEI_CRLF, command));
		break;
	}

	return meierr;
}

#ifdef CONFIG_IFXMIPS_AMAZON_SE
void MEI_ASE_ArcMuxTest(void)
{
	uint32_t *p, i;
	*MIPS_RCU_RST |= IFXMIPS_RCU_RST_REQ_MUX_ARC;

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + IRAM0_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to IRAM0(%p)..."MEI_CRLF, p));

	for (i = 0; i < IRAM0_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"MSG - %p: %#x"
						 MEI_CRLF, p, *p));
	}

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + IRAM1_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to IRAM1(%p)..."MEI_CRLF, p));

	for (i = 0; i < IRAM1_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"%p: %#x\n"MEI_CRLF, p, *p));
	}

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + BRAM_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to BRAM(%p)..."MEI_CRLF, p));

	for (i = 0; i < BRAM_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"%p: %#x\n"MEI_CRLF, p, *p));
	}

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + XRAM_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to XRAM(%p)..."MEI_CRLF, p));

	for (i = 0; i < XRAM_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"%p: %#x\n"MEI_CRLF, p, *p));
	}

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + YRAM_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to YRAM(%p)..."MEI_CRLF, p));

	for (i = 0; i < YRAM_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"%p: %#x\n"MEI_CRLF, p, *p));
	}

	p = (uint32_t*)(DFE_LDST_BASE_ADDR + EXT_MEM_BASE);

	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Writing to EXT_MEM(%p)..."MEI_CRLF, p));

	for (i = 0; i < EXT_MEM_SIZE/sizeof(uint32_t); i++, p++) {
		*p = 0xdeadbeef;
		if (*p != 0xdeadbeef)
			MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
				  (MEI_DBG_PREFIX"%p: %#x\n"MEI_CRLF, p, *p));
	}
	*MIPS_RCU_RST &= ~IFXMIPS_RCU_RST_REQ_MUX_ARC;
}
#endif

int32_t mei_kernel_ioctl(struct mei_dev *dev, uint32_t command, uint32_t lon)
{
	int error = 0;

	error = mei_ioctl(dev, 1, command, lon);

	return error;
}


static int mei_user_ioctl(struct inode *ino, struct file *fil,
			  uint32_t command, uint32_t lon)
{
	int error = 0;
	int maj = MAJOR(ino->i_rdev);
	int num = MINOR(ino->i_rdev);
	struct mei_dev *dev;

	dev = mei_handle_get(maj, num);
	if (dev == NULL)
		return -EIO;

	error = mei_ioctl(dev, 0, command, lon);

	return error;
}

#ifdef CONFIG_PROC_FS
/**
   Register a callback function for linux proc filesystem
*/
static int mei_procfs_init(int num)
{
	struct proc_dir_entry *entry;
	int i ;
	struct mei_dev *dev;
	struct reg_entry regs_temp[] = {
		/* flag, name,      description } */
		{NULL, "arcmsgav", 	   "arc to mei message ",	    0},
		{NULL, "cmv_reply", 	   "cmv needs reply", 		    0},
		{NULL, "cmv_waiting", 	   "waiting for cmv reply from arc",0},
		{NULL, "modem_ready_cnt",  "ARC to MEI indicator count",    0},
		{NULL, "cmv_count", 	   "MEI to ARC CMVs",		    0},
		{NULL, "reply_count", 	   "ARC to MEI Reply",		    0},
		{NULL, "Recent_indicator", "most recent indicator", 	    0},
		{NULL, "fw_version", 	   "Firmware Version", 		    0},
		{NULL, "fw_date", 	   "Firmware Date", 		    0},
		{NULL, "meminfo", 	   "Memory Allocation Information", 0},
		{NULL, "version", 	   "MEI version information", 	    0}
#ifdef CONFIG_BSP_RTT
		,
		{NULL, "udp_server",	   "RTT server address",	    0},
		{NULL, "rtt_duration", 	   "RTT Packets per interrupt",	    0},
		{NULL, "rtt_wrap", 	   "RTT circ buffer size", 	    0},
		{NULL, "rtt_skip", 	   "RTT IRQs to skip (dbg feature)",0}
#endif /*#ifdef CONFIG_BSP_RTT*/
#ifndef MEI_DEBUG_DISABLE
		,
		{NULL, "DBG_ENABLE", "Debug level by module", 0}
#endif /* #ifndef MEI_DEBUG_DISABLE*/
	};

	dev = &dsl_devices[num];

	if (dev == NULL)
		return -ENOMEM;

	regs_temp[0].flag = &(MEI_PRIV(dev)->arcmsgav);
	regs_temp[1].flag = &(MEI_PRIV(dev)->cmv_reply);
	regs_temp[2].flag = &(MEI_PRIV(dev)->cmv_waiting);
	regs_temp[3].flag = &(MEI_PRIV(dev)->modem_ready_cnt);
	regs_temp[4].flag = &(MEI_PRIV(dev)->cmv_count);
	regs_temp[5].flag = &(MEI_PRIV(dev)->reply_count);
	regs_temp[6].flag = (int32_t*)&(MEI_PRIV(dev)->Recent_indicator);
#ifndef MEI_DEBUG_DISABLE
	regs_temp[12].flag = &(MEI_PRIV(dev)->dbg_level_change);
#endif /* #ifndef MEI_DEBUG_DISABLE*/

	memcpy((char *)regs[num], (char *)regs_temp, sizeof (regs_temp));

	/* procfs*/
	meidir = proc_mkdir(MEI_DIRNAME, NULL);

	if (meidir == NULL) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Failed to create /proc/%s"
					 MEI_CRLF, MEI_DIRNAME));

		return(-ENOMEM);
	}

	for (i = 0; i < (sizeof(regs_temp)/sizeof(struct reg_entry)); i++) {
		entry = create_proc_entry(regs[num][i].name, S_IWUSR | S_IRUSR | S_IRGRP |
					  S_IROTH, meidir);

		if (entry) {
			regs[num][i].low_ino = entry->low_ino;
			entry->proc_fops = &mei_proc_op;
		} else {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - Failed to create "
						 "/proc/%s/%s"MEI_CRLF,
							MEI_DIRNAME,
							regs[num][i].name));
			return(-ENOMEM);
		}
	}

	return 0;
}

#ifndef MEI_DEBUG_DISABLE
static int mei_proc_dbg_lvl_set(int dbg_level_change)
{
	enum mei_dbg_lvl dbg_level = (enum mei_dbg_lvl)dbg_level_change & 0xFF;

	if (dbg_level < MEI_DBG_NONE || dbg_level >= MEI_DBG_LAST) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Debug Level Set failed, "
					 "unknown level %d"
					 MEI_CRLF, dbg_level));
		return -1;
	}

	if (dbg_level_change & MEI_PROCFS_MASK_DBG_MOD_COM)
		mei_dbg_lvl[0].dbg_lvl = dbg_level;

	if (dbg_level_change & MEI_PROCFS_MASK_DBG_MOD_CMV)
		mei_dbg_lvl[1].dbg_lvl = dbg_level;

	if (dbg_level_change & MEI_PROCFS_MASK_DBG_MOD_TST)
		mei_dbg_lvl[2].dbg_lvl = dbg_level;

	return 0;
}
#endif /* #ifndef MEI_DEBUG_DISABLE*/

/*
 * Reading function for linux proc filesystem
 */
static int mei_proc_rd(struct file *file, char *buf, size_t nbytes,
			loff_t *ppos)
{
	int i_ino = (file->f_dentry->d_inode)->i_ino;
	char *p = buf;
	int i;
	int num;
	struct reg_entry *entry = NULL;
	struct mei_dev *dev = NULL;
	struct mei_winhost_msg m;

	for (num = 0; num < BSP_MAX_DEVICES; num++) {
		for (i = 0; i < NUM_OF_REG_ENTRY; i++) {
			if (regs[num][i].low_ino == (uint16_t)i_ino) {
				entry = &regs[num][i];
				dev = &dsl_devices[num];
				break;
			}
		}
	}

	if (entry == NULL) {
		return -EINVAL;
	} else if (strcmp(entry->name, "meminfo") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		p += sprintf(p, "No           Address     Size\n");

		for (i = 0; i < MAX_BAR_REGISTERS; i++)
			p += sprintf (p, "BAR[%02d] Addr:0x%08X Size:%lu\n",i,
				      (uint32_t) MEI_PRIV(dev)->adsl_mem_info[i].address,
				      MEI_PRIV(dev)->adsl_mem_info[i].size);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "DBG_ENABLE") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		for (i = 0; i < MEI_DBG_MOD_LAST; i++)
			p += sprintf(p, "%s=%d\n",
				     mei_dbg_lvl[i].dbg_mod_name,
				     mei_dbg_lvl[i].dbg_lvl);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "fw_version") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		if (MEI_PRIV(dev)->modem_ready_cnt < 1)
			return -EAGAIN;

		/*major:bits 0-7*/
		/*minor:bits 8-15*/
		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_INFO, 54, 0, 1,
			    NULL, m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage,
				 YES_REPLY,
				 m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS)
			return -EIO;

		p += sprintf(p, "FW Version: %d.%d.", m.msg.RxMessage[4] & 0xFF,
			     (m.msg.RxMessage[4] >> 8) & 0xFF);
		/*sub_version:bits 4-7*/
		/*int_version:bits 0-3*/
		/*spl_appl:bits 8-13*/
		/*rel_state:bits 14-15*/
		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_INFO, 54, 1, 1,
			    NULL, m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage, YES_REPLY, m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS)
			return -EIO;

		p += sprintf(p, "%d.%d.%d.%d\n",
			     (m.msg.RxMessage[4] >> 4) & 0xF, m.msg.RxMessage[4] & 0xF,
			     (m.msg.RxMessage[4] >> 14) & 3, (m.msg.RxMessage[4] >> 8) & 0x3F);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "fw_date") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		if (MEI_PRIV(dev)->modem_ready_cnt < 1)
			return -EAGAIN;

		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_INFO, 55, 0, 1,
			     NULL, m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage,
				 YES_REPLY,
				 m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS)
			return -EIO;

		/* Day/Month */
		p += sprintf(p, "FW Date: %d.%d.", m.msg.RxMessage[4] & 0xFF,
			     (m.msg.RxMessage[4] >> 8) & 0xFF);

		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_INFO, 55, 2, 1,
			    NULL, m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage, YES_REPLY, m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS)
			return -EIO;

		/* Year */
		p += sprintf(p, "%d ", m.msg.RxMessage[4]);

		mei_cmv_make(H2D_CMV_READ, DSL_CMV_GROUP_INFO, 55, 1, 1,
			     NULL, m.msg.TxMessage);

		if (mei_cmv_send(dev, m.msg.TxMessage,
				 YES_REPLY,
				 m.msg.RxMessage) != DSL_DEV_MEI_ERR_SUCCESS)
			return -EIO;

		/* Hour:Minute */
		p += sprintf(p, "%d:%d\n", (m.msg.RxMessage[4] >> 8) & 0xFF,
			     m.msg.RxMessage[4] & 0xFF);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "version") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		p += sprintf(p, "IFX MEI V%ld.%ld.%ld\n", bsp_mei_version.major,
			     bsp_mei_version.minor, bsp_mei_version.revision);

		*ppos += (p - buf);
	}
#ifdef CONFIG_BSP_RTT
	else if (strcmp(entry->name, "udp_server") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		if ( rtt_sock_opened ) {
			uint32_t addr = rtt_addr.sin_addr.s_addr;

			p += sprintf(p, "%d.%d.%d.%d:%d\n",
				     (int)((addr >> 24) & 0xff),
				     (int)((addr >> 16) & 0xff),
				     (int)((addr >>  8) & 0xff),
				     (int)((addr >>  0) & 0xff),
				     ntohs(rtt_addr.sin_port));
		} else {
			p += sprintf(p, "not connected\n");
		}

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "rtt_duration") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		p += sprintf(p, "%d (interrupts: %d)\n",
			     rtt_pkt_per_irq,dbg_interrupts_count);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "rtt_wrap") == 0) {
		if (*ppos > 0)
			/* Assume reading completed in previous read */
			return 0;

		p += sprintf(p, "%d (internal buffer size = %d bytes)\n",
			     rtt_buf_size, RTT_BUFFER_SIZE);

		*ppos += (p - buf);
	} else if (strcmp(entry->name, "rtt_skip") == 0) {
		if (*ppos > 0)    /* Assume reading completed in previous read */
			return 0;
		p += sprintf(p, "%d\n", dbg_rtt_skip_irq);

		*ppos += (p - buf);
	}
#endif /*#ifdef CONFIG_BSP_RTT*/
	else if (entry->flag != (int *)MEI_PRIV(dev)->Recent_indicator) {
		if (*ppos > 0)   /* Assume reading completed in previous read */
			return 0;   /* indicates end of file*/

		p += sprintf(p, "0x%08X\n\n", *(entry->flag));

		*ppos += (p - buf);

		if ((p - buf) > nbytes)	  /* Assume output can be read at one time */
			return -EINVAL;
	} else {
		if ((int) (*ppos) / ((int) 7) == 16)
			return 0;   /* indicate end of the message*/

		p += sprintf(p, "0x%04X\n\n",
			     *(((uint16_t *)(entry->flag)) +
			       (int) (*ppos) / ((int) 7)));
		*ppos += (p - buf);
	}

	return p -  buf;
}

/*
  Writing function for linux proc filesystem
*/
static ssize_t mei_proc_wr(struct file *file, char *buffer, size_t count,
			   loff_t *ppos)
{
	int i_ino = (file->f_dentry->d_inode)->i_ino;
	struct reg_entry *current_reg = NULL;
	int i = 0;
	int num = 0;
	uint32_t new_reg_val = 0;
	char *endp = NULL;
	char procfs_buffer[16]={0};
	struct mei_dev *dev = NULL;

	for (num = 0; num < BSP_MAX_DEVICES; num++) {
		for (i = 0; i < NUM_OF_REG_ENTRY; i++) {
			if (regs[num][i].low_ino == (uint16_t)i_ino) {
				current_reg = &regs[num][i];
				dev = &dsl_devices[num];
				break;
			}
		}
	}

	if ((current_reg == NULL) ||
	    (current_reg->flag ==(int *)MEI_PRIV(dev)->Recent_indicator))
		return -EINVAL;

	if (count >= sizeof(procfs_buffer))
		return -EINVAL;

	/* write data to the kernel buffer */
	if (copy_from_user(procfs_buffer, buffer, count))
		return -EFAULT;

	new_reg_val = simple_strtoul (procfs_buffer, &endp, 0);

	*(current_reg->flag) = (int) new_reg_val;

#ifndef MEI_DEBUG_DISABLE
	if (strcmp(current_reg->name, "DBG_ENABLE") == 0)
		mei_proc_dbg_lvl_set(*(current_reg->flag));
#endif /* #ifndef MEI_DEBUG_DISABLE*/

#ifdef CONFIG_BSP_RTT
	if (strcmp(current_reg->name, "udp_server") == 0) {
		mei_rtt_sock_str_init(buffer,count);

		return count;
	} else if (strcmp(current_reg->name, "rtt_duration") == 0) {
		char strbuf[STR_BUF_LEN];
		int size = count;

		if ( size > STR_BUF_LEN-1 )
			size = STR_BUF_LEN-1;

		copy_from_user( strbuf, buffer, size);

		strbuf[size] = 0;

		sscanf( strbuf, "%d", &rtt_pkt_per_irq_set);

		return count;
	} else if (strcmp(current_reg->name, "rtt_wrap") == 0) {
		char strbuf[STR_BUF_LEN];
		int size = count;

		if ( size > STR_BUF_LEN-1 )
			size = STR_BUF_LEN-1;

		copy_from_user( strbuf, buffer, size);

		strbuf[size] = 0;

		sscanf( strbuf, "%d", &rtt_buf_size_set);

		return count;
	} else if (strcmp(current_reg->name, "rtt_skip") == 0) {
		char strbuf[STR_BUF_LEN];
		int size = count;

		if ( size > STR_BUF_LEN-1 )
			size = STR_BUF_LEN-1;

		copy_from_user( strbuf, buffer, size);

		strbuf[size] = 0;

		sscanf( strbuf, "%d", &dbg_rtt_skip_irq);

		if (dbg_rtt_skip_irq < 0)
			dbg_rtt_skip_irq = 0;

		return count;
	}
#endif /*#ifdef CONFIG_BSP_RTT*/

	return(count + endp - procfs_buffer);
}
#endif /*CONFIG_PROC_FS*/

static int adsl_dummy_ledcallback(void)
{
	return 0;
}

int ifx_mei_atm_led_blink(void)
{
	return g_adsl_ledcallback();
}

EXPORT_SYMBOL(ifx_mei_atm_led_blink);

int ifx_mei_atm_showtime_check(	int *is_showtime,
				struct port_cell_info *port_cell,
				void **xdata_addr)
{
	int i;

	if ( is_showtime )
		*is_showtime =
		       g_tx_link_rate[0] == 0 && g_tx_link_rate[1] == 0 ? 0 : 1;

	if (port_cell)
		for ( i = 0; i < port_cell->port_num && i < 2; i++ )
			port_cell->tx_link_rate[i] = g_tx_link_rate[i];

	if (xdata_addr) {
		if ( g_tx_link_rate[0] == 0 && g_tx_link_rate[1] == 0 )
			*xdata_addr = NULL;
		else
			*xdata_addr = g_xdata_addr;
	}

	return 0;
}

EXPORT_SYMBOL(ifx_mei_atm_showtime_check);

/*
 * Writing function for linux proc filesystem
 */
int __init mei_module_init(void)
{
	int i = 0;

	MEI_DBG_PRINTF("Lantiq MEI driver version: %ld.%02ld.%02ld"MEI_CRLF,
				bsp_mei_version.major, bsp_mei_version.minor,
				bsp_mei_version.revision);

	for (i = 0; i < BSP_MAX_DEVICES; i++) {
		if (mei_dev_init(i) != 0) {
			MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
				  (MEI_DBG_PREFIX"ERR - device init failed"
						 MEI_CRLF));
			return -EIO;
		}
		mei_dev_node_init(i);
#ifdef CONFIG_PROC_FS
		mei_procfs_init(i);
#endif
	}

	for (i = 0; i <= DSL_BSP_CB_LAST ; i++) {
		dsl_bsp_event_callback[i].function = NULL;
	}

#ifdef CONFIG_IFXMIPS_MEI_FW_LOOPBACK
	MEI_DEBUG(MEI_DBG_MOD_TST, MEI_DBG_PRN,
		  (MEI_DBG_PREFIX"MSG - Start loopback test..."MEI_CRLF));
	mei_dfe_lb_test();
#endif

#ifdef CONFIG_BSP_RTT
	rtt_thread = kthread_run( mei_rtt_client_thread, NULL, "RTT_Client");

	if ( rtt_thread == NULL ) {
		MEI_DEBUG(MEI_DBG_MOD_COM, MEI_DBG_ERR,
			  (MEI_DBG_PREFIX"ERR - Failed to start RTT thread."
					 MEI_CRLF));
		return -1;
	}
#endif /*#ifdef CONFIG_BSP_RTT*/

	return 0;
}

void __exit mei_module_exit(void)
{
	int i = 0;
	int num;

	for (num = 0; num < BSP_MAX_DEVICES; num++) {
		mei_dev_node_cleanup(num);
#ifdef CONFIG_PROC_FS
		for (i = 0; i < NUM_OF_REG_ENTRY; i++)
			remove_proc_entry(regs[num][i].name, meidir);
#endif
	}

	remove_proc_entry(MEI_DIRNAME, NULL);

	for (i = 0; i < BSP_MAX_DEVICES; i++)
		for (i = 0; i < BSP_MAX_DEVICES; i++)
			mei_dev_exit(i);

#ifdef CONFIG_BSP_RTT
	if ( rtt_thread ) {
		kthread_stop( rtt_thread );
		rtt_thread = NULL;
	}
#endif /*#ifdef CONFIG_BSP_RTT*/
}

/* export function for DSL Driver */

/*
   The functions of mei_drv_handle_get and mei_drv_handle_delete are
   something like open/close in kernel space, where the open could be used
   to register a callback for autonomous messages and returns a mei driver
   context pointer (comparable to the file descriptor in user space).
   The context will be required for the multi line chips in the future!
*/

EXPORT_SYMBOL(mei_drv_handle_get);
EXPORT_SYMBOL(mei_drv_handle_delete);

EXPORT_SYMBOL(mei_atm_led_cb_register);
EXPORT_SYMBOL(mei_atm_led_cb_unregister);
EXPORT_SYMBOL(mei_kernel_ioctl);
EXPORT_SYMBOL(mei_adsl_led_init);
EXPORT_SYMBOL(mei_fw_download);
EXPORT_SYMBOL(mei_showtime_entry);
EXPORT_SYMBOL(mei_showtime_exit);

EXPORT_SYMBOL(mei_dbg_mem_access);
EXPORT_SYMBOL(mei_cmv_send);

/* provide a register/unregister function for DSL driver to register an event
   callback function*/
EXPORT_SYMBOL(mei_event_cb_register);
EXPORT_SYMBOL(mei_event_cb_unregister);

module_init(mei_module_init);
module_exit(mei_module_exit);

