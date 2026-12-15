/*
 * Carsten Langgaard, carstenl@mips.com
 * Copyright (C) 2002 MIPS Technologies, Inc.  All rights reserved.
 *
 *  This program is free software; you can distribute it and/or modify it
 *  under the terms of the GNU General Public License (Version 2) as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  59 Temple Place - Suite 330, Boston MA 02111-1307, USA.
 *
 * UR8 specific setup.
 */
#include <linux/config.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/ioport.h>
#include <linux/tty.h>
#include <linux/serial.h>
#include <linux/serial_core.h>
#include <linux/vmalloc.h>
#include <linux/proc_fs.h>
#include <linux/kallsyms.h>

#include <asm/cpu.h>
#include <asm/bootinfo.h>
#include <asm/irq.h>
#include <asm/mips-boards/generic.h>
#include <asm/mips-boards/prom.h>
#include <asm/mips-boards/ur8.h>
#include <asm/mips-boards/ur8int.h>
#include <asm/mach_avm.h>
#include <asm/mach-ur8/hw_boot.h>
#include <asm/mach-ur8/hw_emif.h>
#include <asm/time.h>


/*--- #define PRINTK      prom_printf ---*/
#define PRINTK      printk

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static spinlock_t ur8_clock_spinlock;
static unsigned int ur8_current_system_clock;
#define default_ur8_lan_xtal  24000000
const unsigned int ur8_lan_xtal = default_ur8_lan_xtal;

#if defined(CONFIG_UR8_CLOCK_SWITCH)
static spinlock_t ur8_clock_switch_spinlock;
static struct _ur8_clk_notify_system_clock_change *ur8_system_clock_notify_first;
static struct proc_dir_entry *ur8_change_clock_entry;
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/



/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int __init ur8_clk_switch_init(void);
static unsigned int ur8_call_clock_notifier(enum _avm_clock_id clock_id, unsigned int clk);
static unsigned int ur8_set_mips_clock(unsigned int clk);
static unsigned int ur8_set_system_clock(unsigned int clk);
static unsigned int ur8_set_usb_clock_notify(enum _avm_clock_id clock_id, unsigned int clk);
static unsigned int ur8_set_usb_clock(unsigned int clk);
static unsigned int ur8_set_peripheral_clock(unsigned int clk);
static unsigned int ur8_set_dsp_clock(unsigned int clk);

static unsigned int ur8_get_mips_clock(void);
static unsigned int ur8_get_usb_clock(void);
static unsigned int ur8_get_ephy_clock(void);
static unsigned int ur8_get_pci_clock(void);
static unsigned int ur8_get_tdm_clock(void);
static unsigned int ur8_get_dsp_c55_system_clock(enum _avm_clock_id clock_id);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _valid_clk {
    unsigned int pre_div;
    unsigned int mult;
    unsigned int freq;
    unsigned int startup;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _valid_dep_clk {
    unsigned int pll1_freq;
    unsigned int pll2_freq;
    unsigned int pll3_freq;
    unsigned int freq;          /*--- Zielfrequenz ---*/
    unsigned int mipsasync;     /*--- fest durch Hw vorgegeben ---*/
    unsigned int bootcfg;       /*--- fest durch Hw vorgegeben ---*/    
    unsigned int startup;
};
struct _valid_dep_clk valid_system_clk[] = {
    { startup: 1, pll1_freq: 360000000, freq:120000000, mipsasync: 0, bootcfg: 2},
    {             pll1_freq: 360000000, freq: 90000000, mipsasync: 0, bootcfg: 3},
    {             pll1_freq: 180000000, freq: 60000000, mipsasync: 0, bootcfg: 2},
    {             pll1_freq: 120000000, freq: 40000000, mipsasync: 0, bootcfg: 2},
    { 0, 0, 0, 0 }
};

struct _valid_dep_clk valid_dsp_clk[] = {
    { startup: 1, pll1_freq: 360000000, freq:360000000, mipsasync: 0, bootcfg: 2},
    {             pll1_freq: 180000000, freq:180000000, mipsasync: 0, bootcfg: 2},
    {             pll1_freq: 120000000, freq:120000000, mipsasync: 0, bootcfg: 2},
    { 0, 0, 0, 0 }
};

struct _valid_clk valid_mips_clk[] = {
    { freq: default_ur8_lan_xtal * 15, pre_div: 1, mult:15},     /* 360 MHz */
    { freq: default_ur8_lan_xtal / 2 * 15, pre_div: 2, mult:15}, /* 180 MHz */
    { freq: default_ur8_lan_xtal * 5, pre_div: 3, mult:15},      /* 120 MHz */
    { 0, 0, 0, 0 }
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union EMIF_SDRAMTimingReg ur8_SDRAM_config[3] = {
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef USE_CL2_RAMS
    { 
        /*--- 125 MHz CS2 ---*/
#define EMIF_SDRAM_TIMING_125MHZ    0
        Bits: {
            t_rfc: 10 - 1,
            t_rrd: 2  - 1,
            t_rc:  9  - 1,
            t_ras: 6  - 1,
            t_wr:  2  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    },
#define EMIF_SDRAM_TIMING_137MHZ    1
    {
        /*--- 137,5 MHz CS2 ---*/
        Bits: {
            t_rfc: 11 - 1,
            t_rrd: 2  - 1,
            t_rc:  9  - 1,
            t_ras: 6  - 1,
            t_wr:  2  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    },
#define EMIF_SDRAM_TIMING_150MHZ    2
    {
        /*--- 150 MHz CS2 ---*/
        Bits: {
            t_rfc: 12 - 1,
            t_rrd: 3  - 1,
            t_rc:  10 - 1,
            t_ras: 7  - 1,
            t_wr:  3  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    }
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#else
    { 
        /*--- 125 MHz CS2 ---*/
#define EMIF_SDRAM_TIMING_125MHZ    0
        Bits: {
            t_rfc: 10 - 1,
            t_rrd: 2  - 1,
            t_rc:  9  - 1,
            t_ras: 6  - 1,
            t_wr:  2  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    },
#define EMIF_SDRAM_TIMING_137MHZ    1
    {
        /*--- 137,5 MHz CS2 ---*/
        Bits: {
            t_rfc: 11 - 1,
            t_rrd: 2  - 1,
            t_rc:  9  - 1,
            t_ras: 6  - 1,
            t_wr:  2  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    },
#define EMIF_SDRAM_TIMING_150MHZ    2
    {
        /*--- 150 MHz CS2 ---*/
        Bits: {
            t_rfc: 12 - 1,
            t_rrd: 3  - 1,
            t_rc:  10 - 1,
            t_ras: 7  - 1,
            t_wr:  3  - 1,
            t_rcd: 3  - 1,
            t_rp:  3  - 1
        }
    }
#endif
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ur8_clk_get_pll_factor(struct _ur8_clock_pll *pll, unsigned int count) {

    PRINTK("ur8_clk_get_pll_factor:  pll->Bits.pll_disable=%d bypass=%d hfenable=%d prediv=%d mul=%d\n", 
                                                                                    pll->PLL_ctrl.Bits.pll_disable, 
                                                                                    pll->PLL_ctrl.Bits.ext_bypass, 
                                                                                    pll->PLL_ctrl.Bits.half_enable,
                                                                                    pll->PLL_ctrl.Bits.prediv, 
                                                                                    pll->PLL_ctrl.Bits.mult);
    if(!pll->PLL_ctrl.Bits.pll_disable) {
        /*--- PLL disabled. The output may high or low baut now switching ---*/
        return 0;
    }
    if(!pll->PLL_ctrl.Bits.ext_bypass) {
        count = (count / pll->PLL_ctrl.Bits.prediv) * pll->PLL_ctrl.Bits.mult;
    }
    if(pll->PLL_ctrl.Bits.half_enable) {
        /*--- auch bei Bypass ?? ---*/
        count /= 2;
    }
    return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ur8_clk_set_pll(struct _ur8_clock_pll *PLL, 
                             unsigned int enable, 
                             unsigned int mult, 
                             unsigned int pre_div) {
    PRINTK("set-pll: todo\n");
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_UR8_CLOCK_SWITCH)
struct _ur8_clk_notify_system_clock_change {
    struct _ur8_clk_notify_system_clock_change *next;
    enum _avm_clock_id clock_id;
    unsigned int (*notify)(enum _avm_clock_id, unsigned int);
};


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ur8_change_clock_read(char* buf, char **start, off_t offset, int count, int *eof, void *data) {
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ur8_change_clock_write(struct file *file, const char __user *buff, unsigned long count, void *data) {
    return 0;
}
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int __init ur8_clk_init(void) {
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_UR8_CLOCK_SWITCH)
static int __init ur8_clk_switch_init(void) {
    ur8_change_clock_entry = create_proc_entry("clocks", 06666, NULL);
    if(ur8_change_clock_entry) {
        ur8_change_clock_entry->read_proc = ur8_change_clock_read;
        ur8_change_clock_entry->write_proc = ur8_change_clock_write;
        ur8_change_clock_entry->data = NULL;
    }
    return 0;
};

late_initcall(ur8_clk_switch_init);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ur8_set_clock_notify(enum _avm_clock_id clock_id, unsigned int (*notify)(enum _avm_clock_id, unsigned int new_clk), int set_function) {
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_call_clock_notifier(enum _avm_clock_id clock_id, unsigned int clk) {
    return 0;
}
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_set_mips_clock(unsigned int clk) {
    struct _valid_clk *pval = valid_mips_clk;
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));

    while(pval->freq) {
        if((pval->freq == clk)){
            break;
        } 
        pval++;
    }
    if(pval->freq == 0) {
        PRINTK(KERN_ERR"ur8_set_mips_clock %d failed\n", clk);
        return 1;
    }
    ur8_clk_set_pll(&CLOCK->PLL1, 1, pval->mult, pval->pre_div);
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    return ur8_call_clock_notifier(avm_clock_id_cpu, clk);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    return 0;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_set_system_clock(unsigned int clk) {
    struct _valid_dep_clk *pval = valid_system_clk;
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    int mips_async = BOOT->hw_boot_config.Bits.mips_async;
    int bootcfg    = BOOT->hw_boot_config.Bits.clk_ratio;    

    while(pval->freq) {
        if((pval->freq == clk) && (pval->bootcfg == bootcfg) && (pval->mipsasync == mips_async)){
            break;
        } 
        pval++;
    }
    if(pval->freq == 0) {
        PRINTK(KERN_ERR"ur8_set_system_clock %d failed\n", clk);
        return 1;
    }
    if(pval->mipsasync) {
        PRINTK(KERN_ERR"ur8_set_system_clock: async mips %d todo\n", clk);
        return 1;
    }
    /*--- wird von PLL1 abgeleitet: MIPS-Clock aendern ---*/
    ur8_set_mips_clock(clk * (bootcfg + 1));
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    return ur8_call_clock_notifier(avm_clock_id_system, clk);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    return 0;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_UR8_CLOCK_SWITCH)
static unsigned int current_usb_clock = default_ur8_lan_xtal;
static unsigned int ur8_set_usb_clock_notify(enum _avm_clock_id clock_id, unsigned int clk) {
    return ur8_set_usb_clock(current_usb_clock);
}
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_set_usb_clock(unsigned int clk) {
    if(clk != default_ur8_lan_xtal) {
        return 1;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_set_dsp_clock(unsigned int clk) {
    struct _valid_dep_clk *pval = valid_dsp_clk;
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    int mips_async = BOOT->hw_boot_config.Bits.mips_async;
    
    while(pval->freq) {
        if((pval->freq == clk) && (pval->mipsasync == mips_async)){
            break;
        } 
        pval++;
    }
    if(pval->freq == 0) {
        PRINTK(KERN_ERR"ur8_set_dsp_clock %d failed\n", clk);
        return 1;
    }
    if(pval->mipsasync) {
        PRINTK(KERN_ERR"ur8_set_dsp_clock: async mips %d todo\n", clk);
        return 1;
    }
    /*--- wird von PLL1 abgeleitet: MIPS-Clock aendern ---*/
    if(ur8_set_mips_clock(clk)) {
        return 1;
    }
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    return ur8_call_clock_notifier(avm_clock_id_dsp, clk);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    return 0;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ur8_set_c55x_clock(unsigned int clk) {
    if(ur8_set_dsp_clock(clk * 2)) {
        return 1;
    }
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    return ur8_call_clock_notifier(avm_clock_id_c55x, clk);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    return 0;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ur8_set_peripheral_clock(unsigned int clk) {
    if(ur8_set_system_clock(clk / 2)) {
        return 1;
    }
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    return ur8_call_clock_notifier(avm_clock_id_peripheral, clk);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    return 0;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_mips_clock(void) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    unsigned clk;
    /*--- MIPS-Clock comes only from PLL1 ---*/
    clk = ur8_clk_get_pll_factor(&CLOCK->PLL1, default_ur8_lan_xtal);
    PRINTK("ur8_get_mips_clock: %d %s\n", clk, BOOT->hw_boot_config.Bits.mips_async ? "async" : "sync");
    return clk;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_dsp_c55_system_clock(enum _avm_clock_id clock_id) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    struct _ur8_clock_pll *pll;
    unsigned int clk;
    if(BOOT->hw_boot_config.Bits.mips_async) {
        /*--- MIPS asynchron: PLL2 oder PLL3  ---*/
        pll = CLOCK->CLOCK_CFG.Bits.sys_asyc_clk_sel ? &CLOCK->PLL3 : &CLOCK->PLL2;
    } else {
        /*--- MIPS synchron: nur PLL1 moeglich ---*/
        pll = &CLOCK->PLL1;
    }
    clk = ur8_clk_get_pll_factor(pll, default_ur8_lan_xtal);
    switch(clock_id) {
        case avm_clock_id_peripheral: 
            clk /= BOOT->hw_boot_config.Bits.clk_ratio + 1;    
            clk /= 2;
            break;
        case avm_clock_id_system: 
            clk /=  BOOT->hw_boot_config.Bits.clk_ratio + 1;    
            break;
        case avm_clock_id_dsp: 
            /*--- no change ---*/
            break;
        case avm_clock_id_c55x:
            clk /=  CLOCK->CLOCK_CFG.Bits.c55ss_div_sel + 1;
            break;
        default: 
            PRINTK("ur8_get_dsp_c55_system_clock: unknown id\n");
            break;
    }
    PRINTK("ur8_get_%s_clock: %d %s\n", 
            clock_id == avm_clock_id_system ?        "system" :
            clock_id == avm_clock_id_dsp ?           "dsp" :
            clock_id == avm_clock_id_peripheral ?    "peripheral" :
            clock_id == avm_clock_id_c55x ?          "c55x" : "??",
            clk, BOOT->hw_boot_config.Bits.mips_async ? "async" : "sync");
    return clk;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_usb_clock(void) {
    /*--- only xtal MHz possible ---*/
    return default_ur8_lan_xtal;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_ephy_clock(void) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    unsigned int clk;
    /*--- derived from PLL2 ---*/
    clk  = ur8_clk_get_pll_factor(&CLOCK->PLL2, default_ur8_lan_xtal);
    clk /= CLOCK->CLOCK_CFG.Bits.ephy_div_sel + 1; 
    PRINTK("ur8_get_ephy_clock: %d\n", clk);
    return clk;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_pci_clock(void) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    struct _ur8_clock_pll *pll;
    unsigned int clk;
    
    if(CLOCK->CLOCK_CFG.Bits.pci_clk_dir) {
        /*--- is input to tnetd7531 ---*/
        PRINTK("ur8_get_pci_clock: is input\n");
        return 0;
    }
    pll  = CLOCK->CLOCK_CFG.Bits.pci_mux_sel ? &CLOCK->PLL2 : &CLOCK->PLL1;
    clk  = ur8_clk_get_pll_factor(pll, default_ur8_lan_xtal);
    clk /= CLOCK->CLOCK_CFG.Bits.pci_div_sel + 1;
    PRINTK("ur8_get_pci_clock: %d\n", clk);
    return clk;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int ur8_get_tdm_clock(void) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    /*--- derived from PLL3 divided by 125 ---*/
    unsigned int clk = ur8_clk_get_pll_factor(&CLOCK->PLL3, default_ur8_lan_xtal) / 125;
    PRINTK("ur8_get_tdm_clock: %d\n", clk);
    return clk;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ur8_get_vlynq_clock(void) {
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    struct _ur8_clock_pll *pll;
    unsigned int clk;

    if(BOOT->hw_boot_config.Bits.mips_async) {
        pll = &CLOCK->PLL2;     /*--- MIPS asynchron: PLL2  ---*/
    } else {
        pll = &CLOCK->PLL1;     /*--- MIPS synchron: PLL1 ---*/
    }
    clk  = ur8_clk_get_pll_factor(pll, default_ur8_lan_xtal);
    clk /= CLOCK->CLOCK_CFG.Bits.vlynq_div_sel + 1;
    PRINTK("ur8_get_vlynq_clock: %d\n", clk);
    return clk;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ur8_get_clock(enum _avm_clock_id clock_id) {
    switch(clock_id) {
        case avm_clock_id_cpu:
            return ur8_get_mips_clock();
        case avm_clock_id_c55x:
        case avm_clock_id_system:
        case avm_clock_id_dsp:
        case avm_clock_id_peripheral:
            return ur8_get_dsp_c55_system_clock(clock_id);
        case avm_clock_id_vbus:
            return ur8_get_vlynq_clock();
        case avm_clock_id_usb:
            return ur8_get_usb_clock();
        case avm_clock_id_ephy:
            return ur8_get_ephy_clock();
        case avm_clock_id_pci:
            return ur8_get_pci_clock();
        case avm_clock_id_tdm:
            return ur8_get_tdm_clock();
        default: 
            PRINTK("ur8_get_clock: unknown id\n");
            break;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ur8_set_clock(enum _avm_clock_id clock_id, unsigned int clk) {
    switch(clock_id) {
        case avm_clock_id_cpu:
            return ur8_set_mips_clock(clk);
        case avm_clock_id_dsp:
            return ur8_set_dsp_clock(clk);
        case avm_clock_id_system:
            return ur8_set_system_clock(clk);
        case avm_clock_id_c55x:
            return ur8_set_c55x_clock(clk);
        case avm_clock_id_usb:
            return ur8_set_usb_clock(clk);
        case avm_clock_id_peripheral:
            return ur8_set_peripheral_clock(clk);
        case avm_clock_id_vbus:
        case avm_clock_id_ephy:
        case avm_clock_id_pci:
        case avm_clock_id_tdm:
            PRINTK("ur8_set_clock: id=%d clk-change todo\n", clock_id);
            return 1;
        default: 
            PRINTK("ur8_get_clock: unknown id\n");
            break;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_UR8_CLOCK_SWITCH)
unsigned int ur8_get_clock_notify(enum _avm_clock_id clock_id, 
                                   unsigned int (*handler)(enum _avm_clock_id, unsigned int new_clk)) {
    return ur8_get_clock(clock_id);
}
EXPORT_SYMBOL(ur8_get_clock_notify);
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

EXPORT_SYMBOL(ur8_get_clock);
EXPORT_SYMBOL(ur8_set_clock);

