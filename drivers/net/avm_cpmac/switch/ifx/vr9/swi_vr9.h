#if !defined(__AVM_NET_SWI_VR9_)
#define __AVM_NET_SWI_VR9_

#include <avmnet_module.h>
#include <linux/list.h>
#include <linux/workqueue.h>

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_intern.h>
#include <switch_api/ifx_ethsw_pce.h>
#endif

#if !defined(__BIG_ENDIAN)
#error Bitfelder sind auf Big-Endian ausgelegt
#endif

#define MAX_MAC_NR           16

#define SWI_DISABLE_LEARNING   ( 1 << 0 )
#define SWI_DISABLE_LANTIQ_PPA ( 1 << 1 )
#define SWI_DISABLE_PCE_PPA    ( 1 << 2 )

#define RMON_COUNT_SIZE         64
#define RMON_PORT_SIZE          7
#define RMON_ASSIGN_OFFSET      40

int ifx_ppa_eth_init(struct net_device *);
int ifx_ppa_eth_init_e5(struct net_device *);
int ifx_ppa_eth_open(struct net_device *);
int ifx_ppa_eth_stop(struct net_device *);
int ifx_ppa_eth_hard_start_xmit(struct sk_buff *, struct net_device *);
int ifx_ppa_eth_hard_start_xmit_e5(struct sk_buff *, struct net_device *);
int ifx_ppa_eth_qos_hard_start_xmit(struct sk_buff *, struct net_device *);
int ifx_ppa_eth_set_mac_address(struct net_device *, void *);
int ifx_ppa_eth_ioctl(struct net_device *, struct ifreq *, int);
void ifx_ppa_eth_tx_timeout(struct net_device *);
void ifx_ppa_eth_tx_timeout_e5(struct net_device *dev);
struct net_device_stats *ifx_ppa_eth_get_stats(struct net_device *);
void ifx_ppa_setup_eth(struct net_device* dev);
void ifx_ppa_setup_ptm_net_dev(struct net_device* dev);
int ifx_ppa_ptm_init(struct net_device *dev);
int ifx_ppa_ptm_open(struct net_device *dev);
int ifx_ppa_ptm_stop(struct net_device *dev);
int ifx_ppa_ptm_hard_start_xmit(struct sk_buff *, struct net_device *);
int ifx_ppa_ptm_ioctl(struct net_device *, struct ifreq *, int);
int ifx_ppa_ptm_ioctl_e5(struct net_device *, struct ifreq *, int);
void ifx_ppa_ptm_tx_timeout(struct net_device *);

int ppe_eth_init(void);
void ifx_ppa_setup_priv(avmnet_device_t *);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/


void avmnet_swi_vr9_force_macs_down( avmnet_module_t *this );
void avmnet_swi_vr9_reinit_macs(avmnet_module_t *this);

void avmnet_swi_vr9_disable_learning(avmnet_module_t *this);
void avmnet_swi_vr9_setup_wan_mask(int wan_mask);

int avmnet_swi_vr9_init(avmnet_module_t *this);
int avmnet_swi_vr9_setup(avmnet_module_t *this);
int avmnet_swi_vr9_exit(avmnet_module_t *this);

unsigned int avmnet_swi_vr9_reg_read(avmnet_module_t *this, unsigned int addr,
                                        unsigned int reg);
int avmnet_swi_vr9_reg_write(avmnet_module_t *this, unsigned int addr, unsigned int reg,
                                unsigned int val);
int avmnet_swi_vr9_lock(avmnet_module_t *this);
void avmnet_swi_vr9_unlock(avmnet_module_t *this);
void avmnet_swi_vr9_status_changed(avmnet_module_t *this, avmnet_module_t *child);
int avmnet_swi_vr9_poll(avmnet_module_t *this);
int avmnet_swi_vr9_setup_irq(avmnet_module_t *this, unsigned int on);
int avmnet_swi_vr9_set_status(avmnet_module_t *this, avmnet_device_t *device_id,
                                avmnet_linkstatus_t status);
int avmnet_swi_vr9_powerdown(avmnet_module_t *this);
int avmnet_swi_vr9_powerup(avmnet_module_t *this);

struct net_device_stats *avmnet_swi_vr9_get_net_device_stats(struct net_device *dev);

typedef struct _swi_vr9_heartbeat_work
{
    struct delayed_work work;
    avmnet_module_t *this;
} swi_vr9_heartbeat_work_t;

struct avmnet_swi_vr9_context
{
    struct semaphore mutex;
    struct workqueue_struct *heartbeat_wq;
    swi_vr9_heartbeat_work_t heartbeat;
    int num_avm_devices;
    avmnet_device_t **avm_devices;
};

struct vr9_pa_port{
    unsigned int mac_nr;
    struct ethhdr header;
    int counter_id;
    unsigned int counter_prev;
    unsigned int counter_post;
};

#ifdef CONFIG_AVM_PA
struct avmnet_vr9_pce_session
{
    struct list_head list;
    avm_session_handle handle;
    struct vr9_pa_port ingress;
    unsigned int negress;
    struct vr9_pa_port egress[AVM_PA_MAX_EGRESS];
    IFX_FLOW_PCE_rule_t pce_rules[AVM_PA_MAX_EGRESS];
    unsigned int removed;
};
#endif

/*
 *  Internal Structure of Devices (ETH/ATM/PTM)
 */
struct ifx_ppa_privdata
{
    struct _avmnet_device *avm_dev;
    signed char lantiq_device_index;
};

inline int avm_dev_to_mac_nr(avmnet_device_t *avm_dev);
avmnet_device_t *mac_nr_to_avm_dev(int mac_nr);
#endif
