/*
  <:copyright-BRCM:2024:DUAL/GPL:standard 

  Copyright (c) 2024 Broadcom 
  All Rights Reserved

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
/**
 * @file pwr_mon_common.c
 * @brief Generic RDPA Traffic Monitoring Device
 * Interspace Type Definitions & K-Space API
 * @date 2024-12-18
 */
#include <linux/time64.h>
#include <bcm_ext_timer.h>
#include <bdmf_dev.h>
#include <linux/cdev.h>

#include "avs_svc.h"

#include "rdpa_api.h"
#include "pwr_mon.h"
#include "pwr_ctrl_interface.h"

/**************** T Y P E S  &  D E F I N I T I O N S *************/
#define GENROLLOVERDIFF(a, b, max_val) \
    (((a) >= (b)) ? ((a) - (b)) : ((max_val) - (b) + (a) + 1))
#define ROLL_OVER_DIFF(a, b, type_cast) GENROLLOVERDIFF(a, b, (type_cast)(~0))
#define ROLL_OVER_DIFF_UINT32(a, b) ROLL_OVER_DIFF(a, b, uint32_t)
#define ROLL_OVER_DIFF_UINT64(a, b) ROLL_OVER_DIFF(a, b, uint64_t)

#define SAFE_DIVIDER(y) ((y) ? (y) : 1)

#define FRACTION_2_PERCENT(x,y) div_round((x) * 100, y)

#define SAFE_SUB(a, b) (((a) > (b)) ? ((a) - (b)) : 0)
#define SAFE_DEC(num) ((num) = SAFE_SUB(num, 1))
#define INC_MOD(idx, max_val) ((idx + 1) % (max_val))
#define RDPA_MON_SAMPLE_MAX_SIZE 64

/**
 * @brief P-State next-step-decision-callback
 */
typedef bdmf_boolean(*pwr_state_callback_t)(const bdmf_boolean);
/**
 * @brief Rdpa monitoring statistics bock
 */
typedef struct 
{
    /* Timer counter - Times to Sample - TTS (applicable in AVS FULL P-State only) */
    uint64_t tts;
    /* Current Rdpa bufferavailable number */
    uint32_t buffavail_last;
    /* Rate delta between two consecutive samples */
    uint32_t bfout_delta_last;
    /* Current ingress packets drop counter */
    uint32_t ingress_drops_last;
    /* Current ingress packets counter */
    uint32_t bfout_last;
    /* Ingress packets average */
    uint64_t bfout_avg;
    /* Ingress packets sample size */
    uint8_t bfout_idx;
    /* P-State switches counter */
    uint64_t switch_cnt;
    /* Debug */
    uint64_t pps_last;
} pwr_mon_stats_t;
/**
 * @brief Monitor timer
 */
typedef struct 
{
    EXT_TIMER_NUMBER id;
    struct tasklet_struct tasklet;
} ext_tmr_t;
/**
 * @brief Power operations control block
 */
typedef struct 
{
    /* In P-State switching flag */
    atomic_t switching; /* shared */
    /* Monitoring session enable flag */
    atomic_t session_enable; 
    /* Poll-send-event flag */
    atomic_t send_event; /* shared */
    /* P-state switch wq and poll-send-event sync point */
    wait_queue_head_t notify_eq; /* shared */
    /* Monitor cycle start time stamp (used to calculate real sampling interval) */
    uint64_t mcs_ts_usec;
} ctrl_t;
/**
 * @brief Sysfs interface block
 */
typedef struct 
{
    /* Main pwr_mon sysfs directory kobj */
    struct kobject *dir_kobj;
    /* List of Monitor sysfs attributes */
    struct device_attribute *attributes;
} sysfs_params_t;
/**
 * @brief Character device block
 */
typedef struct
{
    dev_t dev;
    struct cdev cdev;
    struct class *class;
    /* U-Space interface */
    const struct file_operations fops;
} cdev_cl_t;
/**
 * @brief Rdpa monitor controls & DB container block
 */
typedef struct 
{
    /* Rdpa system object used for stats */
    bdmf_object_handle rdpa_sys_obj;
    /* Sysfs attributes */
    sysfs_params_t sysfs;
    /* Character device block*/
    cdev_cl_t dev_cl;
    /* Monitoring Timer */
    ext_tmr_t ext_tmr;
    /* Monitoring statistics */
    pwr_mon_stats_t stats;
    /* Monitoring configuration */
    pwr_mon_cfg_t cfg;
    /* Power & monitor control block */
    ctrl_t ctrl;
} pwr_mon_gd_t;

/************* F O R W A R D  D E C L A R A T I O N S *************/
/** D E V  L I F E C Y C L E **/
static int __init pwr_mon_init(void);
static void __exit pwr_mon_exit(void);
static int dir_kobj_create(sysfs_params_t *sysfs);
static void dir_kobj_destroy(sysfs_params_t *sysfs);
static int pwr_mon_register_notifier(void);
static int pwr_mon_unregister_notifier(void);
/***** C A L L B A C K S ******/
static unsigned int pwr_mon_poll(struct file *filp, poll_table *wait);
static void mon_timer_callback(unsigned long priv);
static bdmf_boolean is_switch_2_active(const bdmf_boolean is_hl_detected);
static bdmf_boolean is_switch_2_idle(const bdmf_boolean is_hl_detected);

static ssize_t mon_enable_get(struct device *d, struct device_attribute *attr, char *buf);
static ssize_t mon_enable_set(struct device *d, struct device_attribute *attr, const char *buf, size_t count);
static ssize_t mon_dft_params_get(struct device *d, struct device_attribute *attr, char *buf);
static ssize_t mon_params_get(struct device *d, struct device_attribute *attr, char *buf);
static ssize_t mon_params_set(struct device *d, struct device_attribute *attr, const char *buf, size_t count);
static ssize_t mon_switch_count_get(struct device *d, struct device_attribute *attr, char *buf);
static ssize_t mon_dbg_stat_get(struct device *d, struct device_attribute *attr, char *buf);

static void default_switch_state_handler(bdmf_boolean is_success);
/***** H E L P E R S **********/
static void init_tts(uint16_t num, uint16_t denom);
static bdmf_boolean is_congetstion_expected(const uint64_t rsi_usec);
static pwr_state_callback_t get_pwr_state_decision_method(void);
static bdmf_boolean is_switch_pstate(const uint64_t rsi_usec);
static short gen_pwr_state_poll_mask(void);

static void tasklet_hi_sched_wrapper(unsigned long parameter);
static int init_ext_timer(ext_tmr_t *ext_tmr, void (*timer_cb)(unsigned long));
static int launch_ext_timer(const ext_tmr_t *ext_tmr, uint32_t period_usec);

static void pwr_mon_en(bdmf_boolean enable);

/********************** S T A T I C  D A T A **********************/
/**
 * @brief Rdpa monitor + power controls & DB container
 */
static pwr_mon_gd_t pwr_mon_g = 
{
    .rdpa_sys_obj = NULL,
    .dev_cl = 
    {
        .class = NULL,
        .fops = 
        {
            .poll = pwr_mon_poll,
        },
    },
    .sysfs = 
    {
        .dir_kobj = NULL,
        .attributes = (struct device_attribute [])
        {
            /* Monitor session en/disable attribute */
            [0] = __ATTR(enable, 0644, mon_enable_get, mon_enable_set),
            /* Monitor session default parameters attribute */
            [1] = __ATTR(dft_params, 0444, mon_dft_params_get, NULL),
            /* Monitor session parameters attribute */
            [2] = __ATTR(params, 0644, mon_params_get, mon_params_set),
            /* P-State switches counter attribute */
            [3] = __ATTR(switches, 0444, mon_switch_count_get, NULL),
            /* debug params*/
            [4] = __ATTR(dbg_stat, 0444, mon_dbg_stat_get, NULL),
            /* End Sentinel */
            [5] = {},
        },
    },
    .stats =
    {
        .bfout_last = 0,
        .bfout_avg = 0,
        .bfout_idx = 0,
        .switch_cnt = 0,
    },
    .ctrl = 
    {
        .switching = ATOMIC_INIT(CS_OFF),
        .send_event = ATOMIC_INIT(CS_OFF),
    },
};

/**************** I N L I N E  F U N C T I O N S ******************/
/**
 * @brief 
 * @param x 
 * @param y 
 * @return uint64_t 
 */
static inline uint64_t divide(uint64_t x, uint64_t y)
{
    return y ? div_u64(x, y) : x;
}
/**
 * @brief 
 * @param x 
 * @param y 
 * @return uint64_t 
 */
static inline uint64_t div_ceil(uint64_t x, uint64_t y)
{
    return divide(x + y - 1, y);
}
/**
 * @brief 
 * @param x 
 * @param y 
 * @return uint64_t 
 */
static inline uint64_t div_round(uint64_t x, uint64_t y)
{
    return divide(x + (y >> 1), y);
}
/**
 * @brief  Calculates units per second based on sampling rate
 * @param units 
 * @param samp_int_usec
 * @return uint64_t 
 */
static inline uint64_t get_units_per_sec(uint64_t units, uint32_t samp_int_usec)
{
    return div_round(units * USEC_PER_SEC, samp_int_usec);
}
/**
 * @brief Calculates anticipated units per second based on units acceleration x(t) = v0t + 0.5at^2
 * @param vot v0*t
 * @param curr current sample
 * @param prev previous sample
 * @param smp_int_usec sampling interval
 * @return int64_t 
 */
static inline int64_t predict_units_per_sec(uint64_t vot, uint32_t curr, uint32_t prev, uint32_t smp_int_usec)
{
    /* Positive derivative */
    if (curr > prev)
    {
        vot += get_units_per_sec((uint64_t)(curr - prev), smp_int_usec) >> 1;
    }
    else /* Zero or negative derivative */
    {
        vot -= get_units_per_sec((uint64_t)(prev - curr), smp_int_usec) >> 1;
    }
    if (0 > (int64_t)vot)
    {
        vot = 0;
    }
    return vot;
}
/**
 * @brief Get the current threshold pps in respect to P-State being currently monitored
 * @return uint64_t 
 */
static inline uint64_t get_current_threshold_pps(void) 
{
    return (_PS_ACTIVE == pwr_ctrl_state_get()) ?
           pwr_mon_g.cfg.low_threshold_pps : pwr_mon_g.cfg.high_threshold_pps;
}
/**/
static inline void spin_cs_exit(const atomic_t *flag, uint32_t usecs)
{
    while (CS_ON == atomic_read(flag))
    {
        udelay(usecs);
    }
}
/**
 * @brief Get current usec timestamp
 * @return uint64_t 
 */
static inline uint64_t get_ts_usec(void)
{
    return ktime_to_us(ktime_get());
}
/**
 * @brief 
 * @param origt_usec 
 * @param realt_usec 
 * @param is_neutral_cycle 
 * @return uint64_t 
 */
static inline uint64_t calc_comp_tm_usec(const uint64_t origt_usec, 
                                         const uint64_t realt_usec, 
                                         bdmf_boolean is_neutral_cycle)
{
    uint64_t fint_usec = origt_usec;

    if (realt_usec > origt_usec)
    {
        uint64_t diff_usec = realt_usec - origt_usec;

        if (diff_usec < origt_usec)
        {
            fint_usec -= diff_usec;
        }
        else /* reduce down to 10% of original value */
        {
            fint_usec = div_ceil(fint_usec, 10);
        }
    }
    else if (BDMF_TRUE == is_neutral_cycle) /* neutral cycle (during pwr switch) */
    {
        fint_usec = div_ceil(fint_usec, 10);
    }
    return fint_usec;
}

/********************* D E V  L I F E C Y C L E *******************/
/**
 * @brief Character device initializer
 * @return int 
 */
static int __init pwr_mon_init(void)
{
    int rc = 0;

    if(BDMF_ERR_OK != rdpa_system_get(&pwr_mon_g.rdpa_sys_obj) || 
      (NULL == pwr_mon_g.rdpa_sys_obj))
    {
        /**
         * Might happen if this module is inserted right after rdpa.ko beacuse the system_obj is not ready yet 
         * Current workaround is loading this module wth '# other modules' in bcm-base-drivers.list
         */
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to get Rdpa system object");
        rc = -EBUSY;
        goto err_exit_init;
    }

    if (0 > alloc_chrdev_region(&pwr_mon_g.dev_cl.dev, 0, 1, PWR_MONITOR_DEVNAME)) 
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to alloc_chrdev_region()");
        rc = -ENOSPC;
        goto err_bdmf_put;
    }

    pwr_mon_g.dev_cl.class = class_create(THIS_MODULE, PWR_MONITOR_DEVNAME);
    if (!pwr_mon_g.dev_cl.class) 
    {
       BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Unable to class_create()");
       rc = -ENODEV;
       goto err_cdev_cleanup;
    }

    if (!device_create(pwr_mon_g.dev_cl.class, NULL, pwr_mon_g.dev_cl.dev, NULL, PWR_MONITOR_DEVNAME))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Unable to device_create()");
        rc = -ENODEV;
        goto err_class_cleanup;
    }

    cdev_init(&pwr_mon_g.dev_cl.cdev, &pwr_mon_g.dev_cl.fops);
    pwr_mon_g.dev_cl.cdev.owner = THIS_MODULE;
    if (0 != (rc = cdev_add(&pwr_mon_g.dev_cl.cdev, pwr_mon_g.dev_cl.dev, 1))) 
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to add cdev");
        goto err_device_cleanup;
    } 

    if (0 != (rc = dir_kobj_create(&pwr_mon_g.sysfs)))
    {
        goto err_device_cleanup;
    }

    if (0 != (rc = pwr_ctrl_init(&(pwr_ctrl_shared_prms_t) {
                                    .rdpa_sys_obj = pwr_mon_g.rdpa_sys_obj,
                                    .switch_state_handler = default_switch_state_handler
                                })))
    {
        goto err_kobj_cleanup;
    }

    if (0 != (rc = pwr_mon_register_notifier()))
    {
        goto err_pwr_ctrl_cleanup;
    }

    /* Load default monitor parameters */
    pwr_ctrl_dft_cfg_get(&pwr_mon_g.cfg);

    return 0;

err_pwr_ctrl_cleanup:
    pwr_ctrl_remove();
err_kobj_cleanup:
    dir_kobj_destroy(&pwr_mon_g.sysfs);
err_device_cleanup:
    device_destroy(pwr_mon_g.dev_cl.class, pwr_mon_g.dev_cl.dev);
err_class_cleanup:
    class_destroy(pwr_mon_g.dev_cl.class);
err_cdev_cleanup:
    cdev_del(&pwr_mon_g.dev_cl.cdev);
err_bdmf_put:
    bdmf_put(pwr_mon_g.rdpa_sys_obj);
err_exit_init:
    return rc;
}
/**
 * @brief Character device destructor
 */
static void __exit pwr_mon_exit(void)
{
    pwr_ctrl_remove();
    pwr_mon_unregister_notifier();
    dir_kobj_destroy(&pwr_mon_g.sysfs);
    bdmf_put(pwr_mon_g.rdpa_sys_obj);

    device_destroy(pwr_mon_g.dev_cl.class, pwr_mon_g.dev_cl.dev);
    class_destroy(pwr_mon_g.dev_cl.class);
    cdev_del(&pwr_mon_g.dev_cl.cdev);
    unregister_chrdev_region(pwr_mon_g.dev_cl.dev, 1);
    BDMF_TRACE_DBG(PWR_MONITOR_DEVNAME ": Unregistered device");
}
/**
 * @brief 
 * @param sysfs 
 * @return int 
 */
static int dir_kobj_create(sysfs_params_t *sysfs)
{
    int rc = 0;
    struct device_attribute *dev_attribute;

    if (NULL == sysfs->dir_kobj)
    {
        if (NULL == (sysfs->dir_kobj = kobject_create_and_add(PWR_MONITOR_DEVNAME, NULL)))
        {
            BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to create pwr_mon sysfs directory");
            rc = -ENOENT;
        }

        for (dev_attribute = sysfs->attributes; (!rc) && (NULL != dev_attribute->attr.name); dev_attribute++)
        {
            if (0 != (rc = sysfs_create_file(sysfs->dir_kobj, &dev_attribute->attr)))
            {
                BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to create Rdpa Monitor session attr %s, error=%d\n",
                                        dev_attribute->attr.name, rc);
            }
        }
    }

    return rc;
}
/**
 * @brief 
 * @param sysfs 
 */
static void dir_kobj_destroy(sysfs_params_t *sysfs)
{
    if (sysfs->dir_kobj)
    {
        struct device_attribute *dev_attribute;
        for (dev_attribute = sysfs->attributes; (NULL != dev_attribute->attr.name); dev_attribute++)
        {
            sysfs_remove_file(sysfs->dir_kobj, &dev_attribute->attr);
        }
        kobject_put(sysfs->dir_kobj);
        sysfs->dir_kobj = NULL;
    }
}
/**
 * @brief 
 * @return int 
 */
static int pwr_mon_register_notifier(void)
{
    init_waitqueue_head(&pwr_mon_g.ctrl.notify_eq);
    return init_ext_timer(&pwr_mon_g.ext_tmr, mon_timer_callback);
}
/**
 * @brief 
 * @return int 
 */
static int pwr_mon_unregister_notifier(void)
{
    ext_timer_stop (pwr_mon_g.ext_tmr.id);
    ext_timer_free (pwr_mon_g.ext_tmr.id);
    return 0;
}

/************************* C A L L B A C K S **********************/
/**
 * @brief 
 * @param filp 
 * @param wait 
 * @return unsigned int 
 */
static unsigned int pwr_mon_poll(struct file *filp, poll_table *wait)
{
    unsigned int mask = 0;

    poll_wait(filp, &pwr_mon_g.ctrl.notify_eq, wait);
    if (CS_ON == atomic_read(&pwr_mon_g.ctrl.send_event))
    {
        mask |= gen_pwr_state_poll_mask();
        /* Reset event_send flag  after handling */ 
        atomic_set(&pwr_mon_g.ctrl.send_event, CS_OFF);
    }

    return mask;
}
/**
 * @brief 
 * @param priv 
 */
static void mon_timer_callback(unsigned long priv)
{
    ext_timer_stop (*((EXT_TIMER_NUMBER *)priv));
    /* Things change while you're asleep */
    if (atomic_read(&pwr_mon_g.ctrl.session_enable))
    {
        uint64_t rsi_usec = 0;

        /* Engage the monitoring only in case the previous P-State switch task is complete */
        if (CS_OFF == atomic_read(&pwr_mon_g.ctrl.switching))
        { 
            bdmf_boolean do_switch;

            /* Enter CS */
            atomic_set(&pwr_mon_g.ctrl.switching, CS_ON);
            /* Calculate real interval between two samplings */
            rsi_usec = ROLL_OVER_DIFF_UINT64(get_ts_usec(), pwr_mon_g.ctrl.mcs_ts_usec);
            /* Get stats and run analysis given interval between two cycles */
            do_switch = is_switch_pstate(rsi_usec);
            /* Set monitor cycle start time stamp */
            pwr_mon_g.ctrl.mcs_ts_usec = get_ts_usec();

            if (BDMF_TRUE == do_switch)
            {
                pwr_ctrl_switch_state();
            }
            else
            {
                /* No switch, no CS */
                atomic_set(&pwr_mon_g.ctrl.switching, CS_OFF);
            }
        }

        /* Things might change since last 'enable' check */
        if (atomic_read(&pwr_mon_g.ctrl.session_enable))
        {
            launch_ext_timer(&pwr_mon_g.ext_tmr,
                            (uint32_t)calc_comp_tm_usec(pwr_mon_g.cfg.samp_int_usec, rsi_usec, 0 == rsi_usec));
        }
    }
}
/**
 * @brief Callback performed each time AVS_BASELINE P-State monitor timer is expired
 * @return bdmf_boolean 
 */
static bdmf_boolean is_switch_2_active(const bdmf_boolean is_hl_detected)
{
    /* Once heavy load is detected, switch back to AVS_FULL immediately */
    return is_hl_detected;
}
/**
 * @brief Callback performed each time AVS_FULL P-State monitor timer is expired
 * @return bdmf_boolean 
 */
static bdmf_boolean is_switch_2_idle(const bdmf_boolean is_hl_detected)
{
    bdmf_boolean rc = BDMF_FALSE;
    if (BDMF_TRUE == is_hl_detected)
    {
        /* Restart TTM */
        init_tts(1, 1);
        BDMF_TRACE_DBG("%s|%d|Reset timer counter to 100%s of original time: %llu\n", __func__, __LINE__, "%", pwr_mon_g.stats.tts);
    }
    else if (0 == SAFE_DEC(pwr_mon_g.stats.tts)) /* Otherwise check if Time to Monitor is expired */
    {
        rc = BDMF_TRUE;
    }
    return rc;
}
/**
 * @brief 
 * @param __attribute__
 * @param __attribute__
 * @param buf 
 * @return ssize_t 
 */
static ssize_t mon_enable_get(struct device *d __attribute__((unused)), 
                       struct device_attribute *attr __attribute__((unused)), 
                       char *buf)
{
   return sprintf(buf, "%d\n", atomic_read(&pwr_mon_g.ctrl.session_enable)) + 1;
}
/**
 * @brief en/disables Rdpa monitoring
 * @param __attribute__ 
 * @param __attribute__ 
 * @param buf 
 * @param count 
 * @return ssize_t 
 */
static ssize_t mon_enable_set(struct device *d __attribute__((unused)), 
                       struct device_attribute *attr __attribute__((unused)), 
                       const char *buf, size_t count)
{
    long enable;
    ssize_t rc = 0;

    if (0 == count || kstrtol(buf, 10, &enable))
    {
        return -EINVAL;
    }

    enable = !!enable;

    /* Preventing an attempt to switch to the same (current) mode */
    if (0 == (atomic_read(&pwr_mon_g.ctrl.session_enable) ^ enable))
    {
        return count;
    }
    
    atomic_set(&pwr_mon_g.ctrl.session_enable, enable);
    ext_timer_stop (pwr_mon_g.ext_tmr.id);
    /* Switching syncpoint */
    spin_cs_exit(&pwr_mon_g.ctrl.switching, 500);

    /* Update to current power state */
    if (0 != pwr_ctrl_state_sync(&(uint32_t){}))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to read current Pwr-State");
    }

    /* Set monitor cycle start time stamp */
    pwr_mon_g.ctrl.mcs_ts_usec = get_ts_usec();
    /* Start / stop monitoring */
    pwr_mon_en((bdmf_boolean)enable);

    return (rc) ? rc : count;
}
/**
 * @brief 
 * @param d 
 * @param attr 
 * @param buf 
 * @return ssize_t 
 */
static ssize_t mon_dft_params_get(struct device *d, struct device_attribute *attr, char *buf)
{
    pwr_mon_cfg_t dft_cfg;

    pwr_ctrl_dft_cfg_get(&dft_cfg);
    return sprintf(buf, SET_PWR_MON_PARAMS_FORMAT "\n", dft_cfg.samp_int_usec, 
                                                dft_cfg.high_threshold_pps,
                                                dft_cfg.low_threshold_pps,
                                                dft_cfg.buffavail_min_threshold,
                                                dft_cfg.ttm_usec) + 1;
}
/**
 * @brief reads Rdpa monitoring parameters
 * @param __attribute__ 
 * @param __attribute__ 
 * @param buf 
 * @return ssize_t 
 */
static ssize_t mon_params_get(struct device *d  __attribute__((unused)), 
                        struct device_attribute *attr  __attribute__((unused)), 
                        char *buf)
{
    return sprintf(buf, SET_PWR_MON_PARAMS_FORMAT "\n", pwr_mon_g.cfg.samp_int_usec, 
                                                pwr_mon_g.cfg.high_threshold_pps,
                                                pwr_mon_g.cfg.low_threshold_pps,
                                                pwr_mon_g.cfg.buffavail_min_threshold,
                                                pwr_mon_g.cfg.ttm_usec) + 1;
}
/**
 * @brief validates & assigns Rdpa monitoring parameters
 * @param __attribute__ 
 * @param __attribute__ 
 * @param buf 
 * @param count 
 * @return ssize_t 
 */
static ssize_t mon_params_set(struct device *d  __attribute__((unused)), 
                            struct device_attribute *attr  __attribute__((unused)),
                            const char *buf, size_t count)
{
    uint32_t samp_int_usec;
    uint64_t high_threshold_pps, low_threshold_pps, buffavail_min_threshold, ttm_usec;

    if ((0 == count) ||
        (PWR_MON_PARAMS_NUM != sscanf(buf, SET_PWR_MON_PARAMS_FORMAT, 
                                          &samp_int_usec,
                                          &high_threshold_pps,
                                          &low_threshold_pps,
                                          &buffavail_min_threshold,
                                          &ttm_usec)))
    {
        return -EINVAL;
    }
    /* Switching syncpoint */
    spin_cs_exit(&pwr_mon_g.ctrl.switching, 500);

    /* Validation and / or correction */
    if ((MIN_PWR_MON_INTERVAL_USEC <= samp_int_usec) && 
        (MAX_PWR_MON_INTERVAL_USEC >= samp_int_usec))
    {
        pwr_mon_g.cfg.samp_int_usec = samp_int_usec;
    }
    if ((MIN_PWR_MON_HIGH_THRESHOLD_PPS <= high_threshold_pps) && 
        (MAX_PWR_MON_HIGH_THRESHOLD_PPS >= high_threshold_pps))
    {
        pwr_mon_g.cfg.high_threshold_pps = high_threshold_pps;
    }
    if ((MIN_PWR_MON_LOW_THRESHOLD_PPS <= low_threshold_pps) && 
        (MAX_PWR_MON_LOW_THRESHOLD_PPS >= low_threshold_pps))
    {
        pwr_mon_g.cfg.low_threshold_pps = low_threshold_pps;
    }
    if ((MIN_PWR_BUFF_AVAIL_MIN_THRESHOLD <= buffavail_min_threshold) && 
        (MAX_PWR_BUFF_AVAIL_MIN_THRESHOLD >= buffavail_min_threshold))
    {
        pwr_mon_g.cfg.buffavail_min_threshold = buffavail_min_threshold;
    }
    if ((MIN_PWR_MON_TTM_USEC <= ttm_usec) && 
        (MAX_PWR_MON_TTM_USEC >= ttm_usec))
    {
        pwr_mon_g.cfg.ttm_usec = ttm_usec;
    }

    return count;
}
/**
 * @brief 
 * @param __attribute__ 
 * @param __attribute__ 
 * @param buf 
 * @return ssize_t 
 */
static ssize_t mon_switch_count_get(struct device *d  __attribute__((unused)), 
                        struct device_attribute *attr  __attribute__((unused)), 
                        char *buf)
{
    return sprintf(buf, "%llu\n", pwr_mon_g.stats.switch_cnt) + 1;
}
/**
 * @brief 
 * @param __attribute__ 
 * @param __attribute__ 
 * @param buf 
 * @return ssize_t 
 */
static ssize_t mon_dbg_stat_get(struct device *d  __attribute__((unused)), 
                        struct device_attribute *attr  __attribute__((unused)), 
                        char *buf)
{
    return sprintf(buf, "%llu %u %llu\n", pwr_mon_g.stats.pps_last, pwr_mon_g.stats.buffavail_last, 
                                          pwr_mon_g.stats.switch_cnt) + 1;
}
/**
 * @brief 
 * @todo make it 2 functions:
 * 1. notify
 * 2. release CS
 */
static void default_switch_state_handler(bdmf_boolean is_success)
{
    if (BDMF_TRUE == is_success)
    {
        if (atomic_read(&pwr_mon_g.ctrl.session_enable))
        {
            /* Set the monitoring event for forwarding */
            atomic_set(&pwr_mon_g.ctrl.send_event, CS_ON);
            wake_up_interruptible(&pwr_mon_g.ctrl.notify_eq);
        }
        pwr_mon_g.stats.switch_cnt++;
        init_tts(1, 1);
    }
    else
    {
        /* Reduce TTM down to 10% of the original value */
        init_tts(1, 10);
    }

    /* Exit CS - enable monitoring again*/
    atomic_set(&pwr_mon_g.ctrl.switching, CS_OFF);
}
/**************************** H E L P E R S ***********************/
/**
 * @brief Initializes TTS to 1 - 100% of TTM
 * @note TTS = TTM / sampling_interval
 * @param num along with denom is used to tweak Time-to-Monitor parameter
 * @param denom along with num is used to tweak Time-to-Monitor parameter
 * @note if one of params (num or denom) is 0 the TTM is set to 100%
 */
static void init_tts(uint16_t num, uint16_t denom)
{
    if ((0 == num) || (0 == denom))
    {
        /* Set TTM to 100% */
        num = denom  = 1;
    }
    pwr_mon_g.stats.tts = div_ceil(divide(num * pwr_mon_g.cfg.ttm_usec, denom), 
                                   pwr_mon_g.cfg.samp_int_usec);
}
/**
 * @brief Analyzes Runner's load
 * @return bdmf_boolean 
 */
static bdmf_boolean is_congetstion_expected(const uint64_t rsi_usec)
{
    bdmf_boolean is_congestion = BDMF_TRUE;
    rdpa_fll_stat_t entry = {0};

    if(BDMF_ERR_OK == rdpa_system_fll_stat_get(pwr_mon_g.rdpa_sys_obj, &entry))
    {
        uint64_t sample_rate0, sample_rate, buffavail;
        uint32_t sample_delta, drop_delta;

        /* Collect & calculate stats */
        sample_delta = ROLL_OVER_DIFF_UINT32(entry.bfout, pwr_mon_g.stats.bfout_last);
        pwr_mon_g.stats.bfout_idx = INC_MOD(pwr_mon_g.stats.bfout_idx, RDPA_MON_SAMPLE_MAX_SIZE);

        /* Smoothing */
        if(likely(pwr_mon_g.stats.bfout_idx))
        {
            /* A(n + 1) = (A(n) * n + e) / (n + 1) */
            pwr_mon_g.stats.bfout_avg = div_round(pwr_mon_g.stats.bfout_avg * (pwr_mon_g.stats.bfout_idx) + (uint64_t)sample_delta, 
                                                     pwr_mon_g.stats.bfout_idx + 1);
        }
        else
        {
            /* A(0) = (A(n) + e) / 2 */
            pwr_mon_g.stats.bfout_avg = divide(pwr_mon_g.stats.bfout_avg + sample_delta, 
                                                 (pwr_mon_g.stats.bfout_avg) ? 2 : 1);
        }
        drop_delta = ROLL_OVER_DIFF_UINT32(entry.ingress_drops, pwr_mon_g.stats.ingress_drops_last);
        /**
         * In transition form FULL to BASE I check average traffic level, 
         * in BASE to FULL I aspire to detect any burst exceeding thresholder.
         * If the rate is higher than the previous one, I predict what rate might be 
         * in the next samp_int_usec by calculating traffic acceleration and 
         * checking it against high/low_threshold_pps
        */
        sample_rate0 = get_units_per_sec((_PS_ACTIVE == pwr_ctrl_state_get()) ? pwr_mon_g.stats.bfout_avg : (uint64_t)sample_delta,
                                         rsi_usec);
        sample_rate = (uint64_t)predict_units_per_sec(sample_rate0,
                                         sample_delta,
                                         pwr_mon_g.stats.bfout_delta_last,
                                         rsi_usec);

        /* Available Rdpa buffers prediction calculation (no acceleration) */
        buffavail = (uint64_t)((int32_t)entry.buffavail + (int32_t)(entry.buffavail - pwr_mon_g.stats.buffavail_last));
        if (0 > (int64_t)buffavail)
        {
            buffavail = 0;
        }

        /* Final analysis */
        is_congestion = ( get_current_threshold_pps() <= sample_rate ||
                         (0 != drop_delta) ||
                         (pwr_mon_g.cfg.buffavail_min_threshold >= buffavail)); 

        /* Update the stats for the next round */
        pwr_mon_g.stats.buffavail_last = entry.buffavail;
        pwr_mon_g.stats.ingress_drops_last = entry.ingress_drops;
        pwr_mon_g.stats.bfout_delta_last = sample_delta;
        pwr_mon_g.stats.bfout_last = entry.bfout;
        pwr_mon_g.stats.pps_last = sample_rate;
    }
    else
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to read DSPTCHR_FLLDES registers");
    }

    return is_congestion;
}
/**
 * @brief Selects next-step-decision-callback according to the current system P-State 
 * @return pwr_state_callback_t 
 */
static pwr_state_callback_t get_pwr_state_decision_method(void) 
{
    return (_PS_ACTIVE == pwr_ctrl_state_get()) ? is_switch_2_idle : is_switch_2_active;
}
/**
 * @brief Runs switch-p-state decision method related to a current p-stat in concurrency safe manner
 * @return bdmf_boolean 
 */
static bdmf_boolean is_switch_pstate(const uint64_t rsi_usec)
{
    return get_pwr_state_decision_method()(is_congetstion_expected(rsi_usec));
}
/**
 * @brief 
 * @return short 
 */
static short gen_pwr_state_poll_mask(void)
{
    return (POLLRDNORM | POLLIN | 
            ((_PS_ACTIVE == pwr_ctrl_state_get()) ? PWR_MON_POLL_ACTIVE_STATE : 0));
}
/**
 * @brief
 * @param parameter 
 */
static void tasklet_hi_sched_wrapper(unsigned long parameter)
{
    tasklet_hi_schedule((struct tasklet_struct *)parameter);
}
/**
 * @brief 
 * @param ext_tmr 
 * @param timer_cb 
 * @return int 
 */
static int init_ext_timer(ext_tmr_t *ext_tmr, void (*timer_cb)(unsigned long))
{
    int rc = 0;
    tasklet_init(&ext_tmr->tasklet, timer_cb, (unsigned long)(&ext_tmr->id));
    if (0 > (ext_tmr->id = ext_timer_alloc_only(-1, &tasklet_hi_sched_wrapper, (unsigned long)(&ext_tmr->tasklet))))
    {
         BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Could not ext_timer_alloc_only");
        rc = -1;
    } 
    else if (ext_timer_set_mode(ext_tmr->id, EXT_TIMER_MODE_ONESHOT))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Could not ext_timer_set_mode: EXT_TIMER_MODE_PERIODIC");
        rc = -1;
    }
    return rc;
}
/**
 * @brief 
 * @param ext_tmr 
 * @param period_usec 
 * @return int 
 */
static int launch_ext_timer(const ext_tmr_t *ext_tmr, uint32_t period_usec)
{
    int rc = -1;

    if ((0 != period_usec) && 
        (0 != ext_timer_set_period(ext_tmr->id, period_usec)))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Could not ext_timer_set_period: %u usec", period_usec);
    }
    else 
    {
        rc = ext_timer_start(ext_tmr->id);
    }

    return rc;
}
/**/
static void pwr_mon_en(bdmf_boolean enable)
{
    if (enable)
    {
        rdpa_fll_stat_t entry;

        /* Reading 'ground-zero' val */
        if(BDMF_ERR_OK == rdpa_system_fll_stat_get(pwr_mon_g.rdpa_sys_obj, &entry))
        {
            pwr_mon_g.stats.bfout_last = entry.bfout;
        }
        else
        {
            BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to read DSPTCHR_FLLDES registers");
        }

        init_tts(1, 1);
        BDMF_TRACE_DBG("%s|%d|Tcnt %llu\n", __func__, __LINE__, pwr_mon_g.stats.tts);
        /* Start monitoring */
        launch_ext_timer(&pwr_mon_g.ext_tmr, pwr_mon_g.cfg.samp_int_usec);
    }
    else 
    {
        atomic_set(&pwr_mon_g.ctrl.switching, CS_ON);
        if (0 != pwr_ctrl_default_state_set())
        {
            /* No switch 2 default, no CS */
            atomic_set(&pwr_mon_g.ctrl.switching, CS_OFF);
        }
    }
}
/******************************/
MODULE_AUTHOR("Broadcom");
MODULE_VERSION("1.1");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Power Monitoring Device");

module_init(pwr_mon_init);
module_exit(pwr_mon_exit);
