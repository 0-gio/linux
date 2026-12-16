#if !defined(__AVMNET_SWI_AR9_)
#define __AVMNET_SWI_AR9_

#include <linux/netdevice.h>

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_intern.h>
#endif

#include <avmnet_module.h>

int avmnet_swi_ar9_init(avmnet_module_t *this);
int avmnet_swi_ar9_setup(avmnet_module_t *this);
int avmnet_swi_ar9_exit(avmnet_module_t *this);

unsigned int avmnet_swi_ar9_reg_read(avmnet_module_t *this, unsigned int addr, unsigned int reg);
int avmnet_swi_ar9_reg_write(avmnet_module_t *this, unsigned int addr, unsigned int reg, unsigned int val);
int avmnet_swi_ar9_lock(avmnet_module_t *this);
void avmnet_swi_ar9_unlock(avmnet_module_t *this);
void avmnet_swi_ar9_status_changed(avmnet_module_t *this, avmnet_module_t *child);
int avmnet_swi_ar9_poll(avmnet_module_t *this);
int avmnet_swi_ar9_setup_irq(avmnet_module_t *this, unsigned int on);
int avmnet_swi_ar9_set_status(avmnet_module_t *this, avmnet_device_t *device_id, avmnet_linkstatus_t status);
int avmnet_swi_ar9_powerdown(avmnet_module_t *this);
int avmnet_swi_ar9_powerup(avmnet_module_t *this);
struct net_device_stats *avmnet_swi_ar9_get_net_device_stats(struct net_device *dev);
int avmnet_swi_ar9_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd);
void avmnet_swi_ar9_tx_timeout(struct net_device *dev);
int avmnet_swi_ar9_start_xmit(struct sk_buff *skb, struct net_device *dev);
int avmnet_swi_ar9_set_mac_address(struct net_device *dev, void *p);
int avmnet_swi_ar9_eth_init(struct net_device *dev);
void avmnet_swi_ar9_setup_eth(struct net_device *dev);
void avmnet_swi_ar9_setup_eth_priv(avmnet_device_t *avm_dev);

typedef struct _swi_ar9_heartbeat_work
{
    struct delayed_work work;
    avmnet_module_t *this;
} swi_ar9_heartbeat_work_t;

struct avmnet_swi_ar9_context
{
    struct workqueue_struct *heartbeat_wq;
    swi_ar9_heartbeat_work_t heartbeat;
};

struct avmnet_swi_ar9_eth_priv
{
    avmnet_device_t *avm_dev;
    unsigned int mac_nr;
};

struct ar9_pa_port{
    unsigned int mac_nr;
    struct ethhdr header;
    int mac_tbl_idx;
};

struct avmnet_ar9_pa_session
{
    struct list_head list;
    avm_session_handle session_id;
    struct avm_pa_session *pa_session;
    int removed;

    struct ar9_pa_port ingress;
    unsigned int negress;
    struct ar9_pa_port egress[AVM_PA_MAX_EGRESS];
};

struct mac_entry
{
    unsigned char addr[ETH_ALEN];
    unsigned int fid;
    unsigned int portmap;
    unsigned int timeout;
    unsigned long endtime;
    unsigned int refCount;
};


#endif
