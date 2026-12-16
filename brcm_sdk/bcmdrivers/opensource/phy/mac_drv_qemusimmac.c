/*
   Copyright (c) 2025 Broadcom Corporation
   All Rights Reserved

    <:label-BRCM:2025:DUAL/GPL:standard

    Unless you and Broadcom execute a separate written software license
    agreement governing use of this software, this software is licensed
    to you under the terms of the GNU General Public License version 2
    (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
    with the following added to such license:

       As a special exception, the copyright holders of this software give
       you permission to link this software with independent modules, and
       to copy and distribute the resulting executable under terms of your
       choice, provided that you also meet, for each linked independent
       module, the terms and conditions of the license of that module.
       An independent module is a module which is not derived from this
       software.  The special exception does not apply to any modifications
       of the software.

    Not withstanding the above, under no circumstances may you combine
    this software in any way with any other Broadcom software provided
    under a license other than the GPL, without Broadcom's express prior
    written consent.

:>
*/

#include "mac_drv.h"
#define MAX_NUM_OF_EMACS                    8
#include "dt_access.h"

typedef struct 
{
    uint64_t rx_packets;
    uint64_t rx_bytes;

    uint64_t tx_packets;
    uint64_t tx_bytes;
} qemusim_counters_t;

void __iomem * qemusimmac_base = NULL;

static unsigned char eeenabled[MAX_NUM_OF_EMACS];

static int port_qemusimmac_init(mac_dev_t *mac_dev)
{
    return 0;
}

static int port_qemusimmac_read_status(mac_dev_t *mac_dev, mac_status_t *mac_status)
{
    mac_status->link = 0;
    mac_status->speed = MAC_SPEED_10;
    mac_status->duplex = MAC_DUPLEX_FULL;
    mac_status->pause_rx = 0;
    mac_status->pause_tx = 0;

    return 0;
}

static int port_qemusimmac_enable(mac_dev_t *mac_dev)
{
    return 0;
}

static int port_qemusimmac_disable(mac_dev_t *mac_dev)
{
    return 0;
}

static int port_qemusimmac_cfg_get(mac_dev_t *mac_dev, mac_cfg_t *mac_cfg)
{
    memset(mac_cfg, 0, sizeof(mac_cfg_t));

    mac_cfg->speed = (mac_speed_t)MAC_SPEED_10;

    return 0;
}

static int port_qemusimmac_cfg_set(mac_dev_t *mac_dev, mac_cfg_t *mac_cfg)
{
    return 0;
}

static int port_qemusimmac_pause_get(mac_dev_t *mac_dev, int *rx_enable, int *tx_enable)
{
    *rx_enable = 0;
    *tx_enable = 0;

    return 0;
}

static int port_qemusimmac_pause_set(mac_dev_t *mac_dev, int rx_enable, int tx_enable, char *src_addr)
{
    return 0;
}

static int port_qemusimmac_stats_get(mac_dev_t *mac_dev, mac_stats_t *mac_stats)
{
    qemusim_counters_t *cnt = (qemusim_counters_t*)qemusimmac_base; 
    int emac = mac_dev->mac_id;
    if (qemusimmac_base == NULL)
    {
       return 0;
    }

    spin_lock_bh(&mac_dev->stats_lock);

    mac_stats->rx_byte   = cnt[emac].rx_bytes;
    mac_stats->rx_packet = cnt[emac].rx_packets;
    mac_stats->tx_byte   = cnt[emac].tx_bytes;
    mac_stats->tx_packet = cnt[emac].tx_packets;

    spin_unlock_bh(&mac_dev->stats_lock);

    return 0;
}

static int port_qemusimmac_stats_clear(mac_dev_t *mac_dev)
{
    int emac = mac_dev->mac_id;
    qemusim_counters_t *cnt = (qemusim_counters_t*)qemusimmac_base; 

    spin_lock_bh(&mac_dev->stats_lock);    

    memset(&cnt[emac], 0, sizeof(qemusim_counters_t));

    spin_unlock_bh(&mac_dev->stats_lock);

    return 0;
}


static int port_qemusimmac_mtu_set(mac_dev_t *mac_dev, int mtu)
{
    return 0;
}

static int port_qemusimmac_eee_set(mac_dev_t *mac_dev, int enable)
{
    int emac = mac_dev->mac_id;
    eeenabled[emac] = enable;

    return 0;
}

static int port_qemusimmac_eee_get(mac_dev_t *mac_dev, int *enable, int *sleep_timer, int *wakeup_timer)
{
    int emac = mac_dev->mac_id;

    *enable = eeenabled[emac];

    return 0;
}

static int port_qemusimmac_loopback_set(mac_dev_t *mac_dev, mac_loopback_t loopback_set)
{
    return 0;
}

static int port_qemusimmac_loopback_get(mac_dev_t *mac_dev, mac_loopback_t *op)
{
    *op = MAC_LOOPBACK_NONE;

    return 0;
}

static int port_qemusimmac_dt_priv(const dt_handle_t handle, int mac_id, void **priv)
{
    *priv = 0;

    return 0;
}

mac_drv_t mac_drv_qemusimmac =
{
    .mac_type = MAC_TYPE_QEMUSIMMAC,
    .name = "QEMUSIMMAC",
    .init = port_qemusimmac_init,
    .read_status = port_qemusimmac_read_status,
    .enable = port_qemusimmac_enable,
    .disable = port_qemusimmac_disable,
    .cfg_get = port_qemusimmac_cfg_get,
    .cfg_set = port_qemusimmac_cfg_set,
    .pause_get = port_qemusimmac_pause_get,
    .pause_set = port_qemusimmac_pause_set,
    .stats_get = port_qemusimmac_stats_get,
    .stats_clear = port_qemusimmac_stats_clear,
    .mtu_set = port_qemusimmac_mtu_set,
    .eee_set = port_qemusimmac_eee_set,
    .eee_get = port_qemusimmac_eee_get,
    .loopback_set = port_qemusimmac_loopback_set,
    .loopback_get = port_qemusimmac_loopback_get,
    .dt_priv = port_qemusimmac_dt_priv,
};

static int qemusimmac_probe(dt_device_t *pdev)
{
    int ret;

    qemusimmac_base = dt_dev_remap_resource(pdev, 0);
    if (IS_ERR(qemusimmac_base))
    {
        ret = PTR_ERR(qemusimmac_base);
        qemusimmac_base = NULL;
        dev_err(&pdev->dev, "Missing qemusimmac_base entry\n");
        goto Exit;
    }

    dev_dbg(&pdev->dev, "qemusimmac_base=0x%px\n", qemusimmac_base);
    dev_info(&pdev->dev, "registered\n");

    return 0;

Exit:
    return ret;
}
static const struct of_device_id of_platform_table[] = {
    { .compatible = "brcm,qemusimmac" },
    { /* end of list */ },
};

static struct platform_driver of_platform_driver = {
    .driver = {
        .name = "brcm-qemusimmac",
        .of_match_table = of_platform_table,
    },
    .probe = qemusimmac_probe,
};
module_platform_driver(of_platform_driver);
