/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include <linux/module.h>
#if !defined(CONFIG_MIPS_UR8)
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/delay.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/addrspace.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/avm_event.h>
#include "Piglet_file.h"
#include <linux/avm_power.h>
#include <linux/ioport.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#include <asm/mach_avm.h>
#define LOCAL_MAJOR     AVM_POWER_MAJOR
#else
#include <linux/devfs_fs_kernel.h>
#include <asm/smplock.h>
#endif

#ifndef TRUE
#define TRUE 1
#endif /*--- #ifndef TRUE ---*/
#ifndef FALSE
#define FALSE 0
#endif /*--- #ifndef FALSE ---*/

#if !defined(CONFIG_NO_PRINTK)
/*--- #define DBG(...) printk(__VA_ARGS__) ---*/
#define DBG(...)
#else /*--- #if !defined(CONFIG_NO_PRINTK) ---*/
#define DBG(...)
#endif /*--- #else ---*/ /*--- #if !defined(CONFIG_NO_PRINTK) ---*/

#if 0
#warning "Default Parameters for RadioFritz selected"
#if LINUX_VERSION_CODE != KERNEL_VERSION(2,6,13)
# error "Default parameters only for Kernel 2.6.13.x"
#endif
#define	DEFAULT_PIGLET_CS			        		5
#define DEFAULT_PIGLET_WIDTH_PROGRAMMING			0
#define DEFAULT_PIGLET_WIDTH_RUNNING				1
#define DEFAULT_PIGLET_EXTENDED_WAIT_MODE_ENABLED	1
#define	DEFAULT_PIGLET_RESET_BIT		    		-2
#define DEFAULT_PIGLET_WRITE_ENABLE_BIT				-1
#define	DEFAULT_PIGLET_BITFILE_OFFSET				0x4e
#define DEFAULT_PIGLET_BITFILE_REVBYTES				1
#define DEFAULT_PIGLET_BITFILE_WRITE				-1
#define DEFAULT_PIGLET_DISABLE_TEST		    		1
#define DEFAULT_PIGLET_USB_POWER_BIT				15
#define DEFAULT_PIGLET_IRQ							OHIOINT_EXT_0
#define DEFAULT_PIGLET_IRQ_GPIO						GPIO_BIT_EINT0
#else
/*--- Default-Einstellungen fuer Speedport/5010/5012/7170/7140 ---*/
#warning "Default Parameters for Speedsport & co. selected"
#define	DEFAULT_PIGLET_CS			        		0
#define DEFAULT_PIGLET_WIDTH_PROGRAMMING			0
#define DEFAULT_PIGLET_WIDTH_RUNNING				0
#define DEFAULT_PIGLET_EXTENDED_WAIT_MODE_ENABLED	1
#define	DEFAULT_PIGLET_RESET_BIT		    		2
#define DEFAULT_PIGLET_WRITE_ENABLE_BIT				-1
#define	DEFAULT_PIGLET_BITFILE_OFFSET				0x4e
#define DEFAULT_PIGLET_BITFILE_REVBYTES	  			0
#define DEFAULT_PIGLET_BITFILE_WRITE				-1
#define DEFAULT_PIGLET_DISABLE_TEST		    		0
#define DEFAULT_PIGLET_USB_POWER_BIT				15
#define DEFAULT_PIGLET_IRQ							-1
#define DEFAULT_PIGLET_IRQ_GPIO						-1
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("Piglet support by AVM");
MODULE_LICENSE("\n(C) Copyright 2005 by AVM\n");
MODULE_AUTHOR("AVM GmbH");

unsigned int piglet_cs = DEFAULT_PIGLET_CS;
MODULE_PARM(piglet_cs, "i");
MODULE_PARM_DESC(piglet_cs, "Piglet chip select");

unsigned char *piglet_bitfile = NULL;
MODULE_PARM(piglet_bitfile, "s");
MODULE_PARM_DESC(piglet_bitfile, "Piglet bitfile name");

int piglet_width_programming = DEFAULT_PIGLET_WIDTH_PROGRAMMING;
MODULE_PARM(piglet_width_programming, "i");
MODULE_PARM_DESC(piglet_width_programming, "Piglet write width while programming (in bits: 0:8, 1:16, 2:32)");

int piglet_width_running = DEFAULT_PIGLET_WIDTH_RUNNING;
MODULE_PARM(piglet_width_running, "i");
MODULE_PARM_DESC(piglet_width_running, "Piglet write width while running (in bits: 0:8, 1:16, 2:32)");

int piglet_extended_wait_mode_enabled = DEFAULT_PIGLET_EXTENDED_WAIT_MODE_ENABLED;
MODULE_PARM(piglet_extended_wait_mode_enabled, "i");
MODULE_PARM_DESC(piglet_extended_wait_mode_enabled, "Piglet extended wait mode enabled( default:1)");

int piglet_reset_bit = DEFAULT_PIGLET_RESET_BIT;
MODULE_PARM(piglet_reset_bit, "i");
MODULE_PARM_DESC(piglet_reset_bit, "Piglet reset bit");

int piglet_write_enable_bit = DEFAULT_PIGLET_WRITE_ENABLE_BIT;
MODULE_PARM(piglet_write_enable_bit, "i");
MODULE_PARM_DESC(piglet_write_enable_bit, "Piglet write_enable bit (default: -1 (disabled))");

int piglet_w900v_flag = 0;
MODULE_PARM(piglet_w900v_flag, "i");
MODULE_PARM_DESC(piglet_w900v_flag, "Piglet piglet_w900v_flag (default: 0 (disabled))");

int piglet_bitfile_offset = DEFAULT_PIGLET_BITFILE_OFFSET;
MODULE_PARM(piglet_bitfile_offset , "i");
MODULE_PARM_DESC(piglet_bitfile_offset, "Piglet bitfile offset");

int piglet_bitfile_write = DEFAULT_PIGLET_BITFILE_WRITE;
MODULE_PARM(piglet_bitfile_write, "i");
MODULE_PARM_DESC(piglet_bitfile_write, "Piglet bitfile size to be written (default = -1 : whole file)");

int piglet_bitfile_revbytes = DEFAULT_PIGLET_BITFILE_REVBYTES;
MODULE_PARM(piglet_bitfile_revbytes, "i");
MODULE_PARM_DESC(piglet_bitfile_revbytes, "Swap bits in Piglet bitfile bytes: no (=0) or yes (!=0)");

int piglet_usb_power_bit = DEFAULT_PIGLET_USB_POWER_BIT;
MODULE_PARM(piglet_usb_power_bit, "i");
MODULE_PARM_DESC(piglet_usb_power_bit, "Piglet bit for usb power on");

int piglet_disable_test = DEFAULT_PIGLET_DISABLE_TEST;
MODULE_PARM(piglet_disable_test, "i");
MODULE_PARM_DESC(piglet_disable_test, "Piglet disable RAM test after boot");

int piglet_irq = DEFAULT_PIGLET_IRQ;
MODULE_PARM(piglet_irq , "i");
MODULE_PARM_DESC(piglet_irq , "Piglet irq");

int piglet_irq_gpio = DEFAULT_PIGLET_IRQ_GPIO;
MODULE_PARM(piglet_irq_gpio , "i");
MODULE_PARM_DESC(piglet_irq_gpio , "Piglet irq gpio");

int piglet_enable_switch = 0;
MODULE_PARM(piglet_enable_switch , "i");
MODULE_PARM_DESC(piglet_enable_switch , "Piglet enable switch");

int piglet_enable_button2 = 0;
MODULE_PARM(piglet_enable_button2, "i");
MODULE_PARM_DESC(piglet_enable_button2, "Piglet enable push button 2");

int piglet_clk_route = 0;
MODULE_PARM(piglet_clk_route, "i");
MODULE_PARM_DESC(piglet_clk_route, "Piglet route clk to GPIO 6 (0) disable, (1) System, (2) MIPS , (3) USB");

int piglet_usb_client_clk = 0;
MODULE_PARM(piglet_usb_client_clk , "i");
MODULE_PARM_DESC(piglet_usb_client_clk, "Piglet USB client Clock (in MHz): possible: 0 (diables), 25, 48 ");


/*-------------------------------------------------------------------------------------*\
    ====================================================================================
	Bit	Mode		Bedeutung			Default				Bemerkung
    ====================================================================================
	0	rd only	ATA switch			0 (ATA Mode aus)			vorhanden
	1	rd/wr		150 MHz			0 (aus)				im SpeedportW701V vorhanden
	2	rd/wr		125 MHz			1 (an)				neu
	3	rd/wr		50 MHz			0 (aus)				neu
	4	rd/wr		??? MHz			0 (aus)				neu
	...
	8	rd only	frei schaltbar		    0/1 produktsabhängig		neu
	9	rd only	150 MHz schaltbar		0/1 produktsabhängig		neu
	10	rd only	125 MHz schaltbar		0/1 produktsabhängig		neu
	11 	rd only	50 MHz schaltbar		0/1 produktsabhängig		neu
	...
\*-------------------------------------------------------------------------------------*/
#define FPGA_BASE                     0xBE000000
#define GLOBAL_MISC                         0x2C
#define GLOBAL_CODEC_COMMON                 0x64
#define GLOBAL_MISC_ADDR              (volatile unsigned int *)(FPGA_BASE + GLOBAL_MISC)
#define GLOBAL_CODE_COMMON_ADDR       (volatile unsigned int *)(FPGA_BASE + GLOBAL_CODEC_COMMON)
#define GLOBAL_MISC_ATA_BUTTON                 0x0          /*--- Bitposition ---*/
#define GLOBAL_MISC_FAST_CPU                  (0x1 << 1)
#define GLOBAL_MISC_NORMAL_CPU                (0x1 << 2)
#define GLOBAL_MISC_SLOW_CPU                  (0x1 << 3)
#define GLOBAL_MISC_MASK_CPU                  (GLOBAL_MISC_FAST_CPU | GLOBAL_MISC_NORMAL_CPU | GLOBAL_MISC_SLOW_CPU) 
#define GLOBAL_MISC_SUPPORT_ALL_FREQ          (0x1 << 8)
#define GLOBAL_MISC_SUPPORT_FAST_CPU          (0x1 << 9)
#define GLOBAL_MISC_SUPPORT_NORMAL_CPU        (0x1 << 10)
#define GLOBAL_MISC_SUPPORT_SLOW_CPU          (0x1 << 11)
#define GLOBAL_MISC_STOP_BIT		      (0x1 << 16)

#define FPGA_REGISTER(a)              ((volatile unsigned int *)(FPGA_BASE + (a)))
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct EMIF_register_memory_map *Piglet_EMIF = (struct EMIF_register_memory_map *) AVALANCHE_EMIF_CONTROL_BASE;
struct _hw_boot *Piglet_BOOT = (struct _hw_boot *)AVALANCHE_DEVICE_CONFIG_LATCH_BASE;
static void *PowerHandle;

union EMIF_AsyncBankCR EMIF_Configs[2] = {
    {
        {   /*--- program mode ---*/
            0,      /*--- asize (0=8-Bit, 1=16-Bit, 2=32 Bit ---*/
            0x3,    /*--- ta ---*/
            0x7,    /*--- r_hold ---*/
            0x3f,   /*--- r_strobe ---*/
            0xf,    /*--- r_setup ---*/
            0x7,    /*--- w_hold ---*/
            0x3f,   /*--- w_strobe ---*/
            0xf,    /*--- w_setup ---*/
            0x0,    /*--- ew (1=extendend wait mode enabled) ---*/
            0x0     /*--- ss (1=select strobe mode) ---*/
        }
    },
    {
        {  /*--- run mode ---*/
            0,      /*--- asize (0=8-Bit, 1=16-Bit, 2=32 Bit ---*/
            0x3,    /*--- ta ---*/
            0x0,    /*--- r_hold ---*/
            0x06,   /*--- r_strobe ---*/
            0x0,    /*--- r_setup ---*/
            0x0,    /*--- w_hold ---*/
            0x06,   /*--- w_strobe ---*/
            0x0,    /*--- w_setup ---*/
            0x1,    /*--- ew (1=extendend wait mode enabled) ---*/
            0x0     /*--- ss (1=select strobe mode) ---*/
        }
    }
};

unsigned int *piglet_cs_bases[4] = { 
    (unsigned int *) 0xb8000000,
    (unsigned int *) 0xbc000000,
    (unsigned int *) 0xbd000000,
    (unsigned int *) 0xbe000000
};

unsigned char Piglet_RevBytes[256] = {
    0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0, 0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
    0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8, 0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8, 
    0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4, 0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
    0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec, 0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
    0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2, 0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
    0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea, 0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
    0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6, 0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
    0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee, 0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
    0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1, 0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
    0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9, 0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
    0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5, 0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
    0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed, 0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
    0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3, 0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
    0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb, 0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
    0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7, 0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
    0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef, 0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
static spinlock_t piglet_lock = SPIN_LOCK_UNLOCKED;
#endif/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/

static void piglet_requestrelease(void);

static int piglet_ValidRequest;
/*--------------------------------------------------------------------------------*\
 * wird eigentlich auch vom isdn-Treiber + usb-Treiber verwendet - hier piglet als Uebergruppe
\*--------------------------------------------------------------------------------*/
#define PIGLET_EMIF_REQ_OK   0x1
static struct resource piglet_emifreg_ressource = {
    .name  = "piglet_emifreg",
    .flags = IORESOURCE_IO,		 
    .start = (unsigned int)FPGA_BASE,
    .end   = (unsigned int)FPGA_BASE + GLOBAL_CODEC_COMMON + sizeof(unsigned int)
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define PIGLET_CLKROUTE_REQ_OK   0x2
static struct resource piglet_clkroute_resource = {
    .name  = "piglet_clkroute",
    .flags = IORESOURCE_IO,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define PIGLET_WRITEENABLE_REQ_OK   0x4
static struct resource piglet_writeenable_resource = {
    .name  = "piglet_writeenable",
    .flags = IORESOURCE_IO,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define PIGLET_USBPOWER_REQ_OK   0x8
static struct resource piglet_usb_power_bit_resource = {
    .name  = "piglet_usbpowerbit",
    .flags = IORESOURCE_IO,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define PIGLET_RESET_REQ_OK   0x10
static struct resource piglet_reset_resource = {
    .name  = "piglet_reset",
    .flags = IORESOURCE_IO,
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define PIGLET_IRQGPIO_REQ_OK   0x20
static struct resource piglet_irq_gpio_resource = {
    .name  = "piglet_irq_gpio",
    .flags = IORESOURCE_IO,
};
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline int LOCK(void) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
    unsigned long flags;
    spin_lock_irqsave(&piglet_lock, flags);
#else/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
    int flags;

	save_flags(flags);
	cli();
#endif/*--- #else ---*//*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
    return flags;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void UNLOCK(int flags) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
	spin_unlock_irqrestore(&piglet_lock, flags);
#else/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
    restore_flags(flags);
#endif/*--- #else ---*//*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
}
/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom McSP-Interface
 * ret 0: ok
 * ret 1: McSP-rFramsync fehlt (veroderbar)
 * ret 2: McSP-rClock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
static unsigned int Check_McSPInterface(void) {
    unsigned int flags, ret = 0;
#if defined(CONFIG_MIPS_OHIO)
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)OHIO_GPIO_BASE;
    register unsigned int old_fs, old_clk, sum_fs = 0, sum_clk = 0, start_cycle, cpu_takt;
    unsigned int saved_gpio_reg_dir, saved_gpio_reg_enable;

    flags = LOCK();
    saved_gpio_reg_dir    = G->Direction.Register;
    saved_gpio_reg_enable = G->Enable.Register;

    G->Direction.Bits.mbsp0_rclk = GPIO_INPUT_PIN;
    G->Enable.Bits.mbsp0_rclk    = GPIO_PIN;
    G->Direction.Bits.mbsp0_rfs  = GPIO_INPUT_PIN;
    G->Enable.Bits.mbsp0_rfs     = GPIO_PIN;
    old_fs  = G->InputData.Bits.mbsp0_rfs;
    old_fs  = G->InputData.Register & GPIO_MASK_MBSP0_RFS;
    old_clk = G->InputData.Register & GPIO_MASK_MBSP0_RCLK;

    cpu_takt = avm_get_clock(avm_clock_id_cpu) / 20;
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int Val = G->InputData.Register;
        if((Val & GPIO_MASK_MBSP0_RFS) != old_fs) {
            old_fs  = Val & GPIO_MASK_MBSP0_RFS;
            sum_fs++;
        }
        if((Val & GPIO_MASK_MBSP0_RCLK) != old_clk) {
            old_clk  = (Val & GPIO_MASK_MBSP0_RCLK);
            sum_clk++;
        }
        if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
            break;
        }
    }
    G->Direction.Register = saved_gpio_reg_dir;
    G->Enable.Register    = saved_gpio_reg_enable;
    UNLOCK(flags);
    printk("[piglet]McSP: rFS: %d Hz rCLK:%d Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2 );
    if(sum_fs  / 750 == 0)    ret  = 1;
    if(sum_clk / 180000 == 0) ret |= 2; 
#endif/*--- #if defined(CONFIG_MIPS_OHIO) ---*/
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void readall_fpgaregister(void) {
    unsigned int reg_offs;
    for(reg_offs = 0; reg_offs <= GLOBAL_CODEC_COMMON; reg_offs += sizeof(unsigned int))  {
        DBG(KERN_ERR"[piglet]FPGA:%p -> 0x%X\n", FPGA_REGISTER(reg_offs), *FPGA_REGISTER(reg_offs));
    }
}
/*---------------------------------------------------------------------------*\
 * dem Treiber wird gesagt, die Xilinx-Clock zu ändern 
 * State: 0:  normal
 * State: 1: high clocks
 * State: 2: low clocks
 * State: 0x10: Abfrage ob Piglet unabhängig von Systemfrequenz liefere 1 sonst 0
 * verodert mit 0x80: Möglichkeit abfragen und bei Erfolg Codecs stoppen
 * wird bereits gelockt aufgerufen, da Clock aendern und FPGA-Zugriff atomar sein
 * muessen
\*---------------------------------------------------------------------------*/
static int piglet_CallBackPowerManagmentControl(int state) {
    unsigned int Value;
    unsigned int GlobalMisc = *GLOBAL_MISC_ADDR;
    
    /*--- printk("[piglet]CallBackPowerManagmentControl state=%x GlobalMisc=%x\n", state, GlobalMisc); ---*/
    if(GlobalMisc & GLOBAL_MISC_SUPPORT_ALL_FREQ) {
        /*--- System-Clock ist unabhängig von Xilinx-Clock ---*/
        /*--- printk("[piglet]separate clocks state=%x GlobalMisc=%x", state, GlobalMisc); ---*/
        return (state == 0x10) ? 1 : 0;
    } else if(state == 0x10) {
        return 0;
    }
    switch(state & ~0x80) {
        case 0:
            Value = GLOBAL_MISC_SUPPORT_NORMAL_CPU | GLOBAL_MISC_NORMAL_CPU;
            break;
        case 1:
            Value = GLOBAL_MISC_SUPPORT_FAST_CPU | GLOBAL_MISC_FAST_CPU;
            break;
        case 2:
            Value = GLOBAL_MISC_SUPPORT_SLOW_CPU | GLOBAL_MISC_SLOW_CPU;
            break;
        default: 
            Value = 0;
    }
    if(((Value & ~GLOBAL_MISC_MASK_CPU) & GlobalMisc) == 0){
        /*--- aktuell gewuenschte Konfiguration wird nicht unterstuezt ---*/
        /*--- printk("[piglet]error: not supported switch format: state=%x GlobalMisc=%x\n", state, GlobalMisc); ---*/
        return 1;
    }
    Value &= GLOBAL_MISC_MASK_CPU; 
    if(GlobalMisc & Value) {
        /*--- Hardware-Vorgabe: wenn bereits genau in diesem Modus, dann nicht neu schreiben !! ---*/
        /*--- printk("[piglet]same value=%x ->ignore\n", Value); ---*/
        return 0;
    }
    if(state & 0x80) {
        /*--- Codecs in den Reset ---*/
        *GLOBAL_CODE_COMMON_ADDR = 1;
        /*--- Möglichkeit abgefragt und Codec stoppen ---*/
        *GLOBAL_MISC_ADDR |= GLOBAL_MISC_STOP_BIT;
        return 0;
    }
    /*--- printk("[piglet]Value=%x\n", Value); ---*/
    if(Value != (GlobalMisc & GLOBAL_MISC_MASK_CPU)) {
        *GLOBAL_MISC_ADDR = Value | (GlobalMisc & ~GLOBAL_MISC_MASK_CPU);
        while(*GLOBAL_MISC_ADDR & GLOBAL_MISC_STOP_BIT) {
            /* printk("[piglet]##GlobalMisc=%x \n", *GLOBAL_MISC_ADDR); */
        };
        /*--- Codecs aus dem Reset ---*/
        *GLOBAL_CODE_COMMON_ADDR = 0;
    }
    /*--- printk("[piglet]GlobalMisc=%x \n", *GLOBAL_MISC_ADDR); ---*/
    return 0;
}

/*-------------------------------------------------------------------------------------*\
 * Reset des Piglet starten oder beenden                                               *
 *                                                                                     *
 * Argument: Start - Boolescher Wert fuer Reset starten (!=0) oder beenden (=0)        *
\*-------------------------------------------------------------------------------------*/
void piglet_reset(unsigned int Start) {
    int bit;
    
    if(piglet_reset_bit < 0) {
        bit = -piglet_reset_bit;
        Start = !Start;
    } else {
        bit = piglet_reset_bit;
    }
        
    DBG(KERN_ERR "Piglet reset routine: bit = %d, Start = %d\n", bit, Start);
    avm_gpio_ctrl(bit, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(bit, Start);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void piglet_write_enable(unsigned int write_enable) {
    if(piglet_write_enable_bit == -1)
        return;

    avm_gpio_ctrl(piglet_write_enable_bit, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(piglet_write_enable_bit, !write_enable);
}



/*-------------------------------------------------------------------------------------*\
 * Bitfile einlesen und auswerten                                                      *
 *                                                                                     *
 * Return: 0, bei keinem Fehler; !=0 sonst                                             *
\*-------------------------------------------------------------------------------------*/
int piglet_bitfile_process(void) {
    unsigned char *buffer;
    
    unsigned int lastdword = 0, bytesRead, totalBytesRead = 0, i, startpos = piglet_bitfile_offset;
    static struct file *fp;
    mm_segment_t  oldfs;  

    buffer = vmalloc(4096);
    if(buffer == NULL) {
        DBG("Piglet: Could not allocate temporary buffer space. Aborting.\n");
        return -1;
    }

    fp = filp_open(piglet_bitfile, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        DBG(KERN_ERR "[Piglet] Failed: Could not open bitfile\n");
        vfree(buffer);
        return -1;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (fp->f_op->read == NULL) {
        DBG(KERN_ERR "[Piglet] Failed: Could not read bitfile\n");
        vfree(buffer);
        return -1;
    }

    piglet_write_enable(1);

    /* Von Anfang an lesen */
    fp->f_pos = 0;
    for( ;; ) {
        oldfs = get_fs();
        set_fs(KERNEL_DS);
        bytesRead = fp->f_op->read(fp, buffer, 4096, &fp->f_pos);
        set_fs(oldfs);
        totalBytesRead += bytesRead;

        DBG(KERN_ERR "[Piglet] Read %u bytes from file\n", bytesRead);
        if(bytesRead == 0)
            break;

        /* Daten schreiben */
        for(i = startpos; piglet_bitfile_write && (i < bytesRead); i++, piglet_bitfile_write--) {
            if(piglet_bitfile_revbytes) {
                lastdword = (lastdword << 4) | Piglet_RevBytes[buffer[i]];
                *((unsigned char *) piglet_cs_bases[piglet_cs]) = Piglet_RevBytes[buffer[i]];
            } else {
                lastdword = (lastdword << 4) | buffer[i];
                *((unsigned char *) piglet_cs_bases[piglet_cs]) = buffer[i];
            }
        }
        if(!piglet_bitfile_write) {
            DBG(KERN_ERR "[Piglet] Last written dword: %x\n", lastdword);
        }

        startpos = 0;

        if(bytesRead != 4096)
            break;
    }
    /* Okay, Datei schliessen */
    fput(fp);

    piglet_write_enable(0);

    DBG(KERN_ERR "[Piglet] Read %u bytes total from file\n", totalBytesRead);
    vfree(buffer);
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int piglet_registertest(void *Startaddress, unsigned int test_nr) {
    volatile unsigned int *test_ptr;

    switch(test_nr) {
        case 0:
            test_ptr = (volatile unsigned int *)Startaddress;
            DBG("piglet_registertest:  read 0x%p = 0x%x\n", 
                    test_ptr, *test_ptr);
            return 0;
        case 1:
            test_ptr = (volatile unsigned int *)Startaddress;
            DBG("piglet_registertest:  read 0x%p = *(volatile unsigned char *)0x%x\n", 
                    test_ptr, *((volatile unsigned char *)test_ptr));
            return 0;
        case 2:
            test_ptr = (volatile unsigned int *)Startaddress;
            DBG("piglet_registertest:  read 0x%p = *(volatile unsigned short *)0x%x\n", 
                    test_ptr, *((volatile unsigned short *)test_ptr));
            return 0;
        default:
            return 1;
    }

    return 1;
}

/*-------------------------------------------------------------------------------------*\
 * Testen des angegebenen RAM-Bereichs                                                 *
 *                                                                                     *
 * Argumente: Startaddress - Adresse, an der begonnen werden soll                      *
 *            Size         - Groesse des zu testenden Bereichs in unsigned ints        *
 *                                                                                     *
 * Return: 0 bei Erfolg, !=0 sonst                                                     *
\*-------------------------------------------------------------------------------------*/
unsigned int piglet_ramtest(void *Startaddress, unsigned int Size)
{
    unsigned int Testvalue;
    volatile unsigned int *Testptr, *Endaddress;
    
    /* Init Variablen */
    Testptr = (volatile unsigned int *) Startaddress;
    Endaddress = (volatile unsigned int *) ((unsigned int)Startaddress + Size);
    Testvalue = 0;

    /* Testwerte vergleichen */
    while(Testptr < Endaddress)
    {
        *Testptr = Testvalue;
        if(*Testptr != Testvalue)
        {
            DBG(KERN_ERR "Piglet failed RAM test at address %p: Got 0x%x, expected 0x%x\n", 
                            Testptr, *Testptr, Testvalue);
            return 1;
        }
        Testptr++;
        Testvalue++;
    }
        
    return 0;
}


/*-------------------------------------------------------------------------------------*\
 * Modul initialisieren                                                                *
\*-------------------------------------------------------------------------------------*/
int __init piglet_init(void)
{
#if 1
    DBG (KERN_INFO MODULE_NAME ": Module parameters/settings:\n");
    DBG (KERN_INFO MODULE_NAME ": piglet_cs=%d\n", piglet_cs);
    DBG (KERN_INFO MODULE_NAME ": piglet_bitfile='%s'\n", piglet_bitfile);
    DBG (KERN_INFO MODULE_NAME ": piglet_width_programming=%d\n", piglet_width_programming);
    DBG (KERN_INFO MODULE_NAME ": piglet_width_running=%d\n", piglet_width_running);
    DBG (KERN_INFO MODULE_NAME ": piglet_extended_wait_mode_enabled=%d\n", piglet_extended_wait_mode_enabled);
    DBG (KERN_INFO MODULE_NAME ": piglet_reset_bit=%d\n", piglet_reset_bit);
    DBG (KERN_INFO MODULE_NAME ": piglet_write_enable_bit=%d\n", piglet_write_enable_bit);
    DBG (KERN_INFO MODULE_NAME ": piglet_bitfile_offset=%x\n", piglet_bitfile_offset);
    DBG (KERN_INFO MODULE_NAME ": piglet_bitfile_write=%d\n", piglet_bitfile_write);
    DBG (KERN_INFO MODULE_NAME ": piglet_bitfile_revbytes=%d\n", piglet_bitfile_revbytes);
    DBG (KERN_INFO MODULE_NAME ": piglet_usb_power_bit=%d\n", piglet_usb_power_bit);
    DBG (KERN_INFO MODULE_NAME ": piglet_disable_test=%d\n", piglet_disable_test);
	DBG (KERN_INFO MODULE_NAME ": piglet_irq=%d\n", piglet_irq);
	DBG (KERN_INFO MODULE_NAME ": piglet_irq_gpio=%d\n", piglet_irq_gpio);
#endif

    if(request_resource(&iomem_resource, &piglet_emifreg_ressource)) {
        printk(KERN_ERR"[piglet_init]ERROR: resource %lx not available\n", piglet_emifreg_ressource.start);  
        /*--- piglet_requestrelease(); ---*/
        /*--- return -ERESTARTSYS; ---*/
    } else {
        piglet_ValidRequest |= PIGLET_EMIF_REQ_OK;
    }
    piglet_reset_resource.start = piglet_reset_resource.end = piglet_reset_bit < 0 ? -piglet_reset_bit : piglet_reset_bit;
    if(request_resource(&gpio_resource, &piglet_reset_resource)) {
        printk(KERN_ERR"[piglet_init]ERROR(%d): resource %d not available\n", __LINE__, piglet_reset_bit);  
        /*--- piglet_requestrelease(); ---*/
        /*--- return -ERESTARTSYS; ---*/
    } else {
        piglet_ValidRequest |= PIGLET_RESET_REQ_OK;
    }
    if(piglet_write_enable_bit >= 0) {
        piglet_writeenable_resource.start = piglet_writeenable_resource.end = piglet_write_enable_bit;
        if(request_resource(&gpio_resource, &piglet_writeenable_resource)) {
            printk(KERN_ERR"[piglet_init]ERROR(%d): resource %d not available\n", __LINE__, piglet_write_enable_bit);  
            /*--- piglet_requestrelease(); ---*/
            /*--- return -ERESTARTSYS; ---*/
        } else {
            piglet_ValidRequest |= PIGLET_WRITEENABLE_REQ_OK;
        }
    }
    if(piglet_usb_power_bit >= 0) {
        piglet_usb_power_bit_resource.start = piglet_usb_power_bit_resource.end = piglet_usb_power_bit;
        if(request_resource(&gpio_resource, &piglet_usb_power_bit_resource)) {
            printk(KERN_ERR"[piglet_init]ERROR(%d): resource %d not available\n", __LINE__, piglet_usb_power_bit);  
            /*--- piglet_requestrelease(); ---*/
            /*--- return -ERESTARTSYS; ---*/
        } else {
            piglet_ValidRequest |= PIGLET_USBPOWER_REQ_OK;
        }
    }
    if(piglet_irq_gpio >= 0) {
        piglet_irq_gpio_resource.start = piglet_irq_gpio_resource.end = piglet_irq_gpio;
        if(request_resource(&gpio_resource, &piglet_irq_gpio_resource)) {
            printk(KERN_ERR"[piglet_init]ERROR(%d): resource %d not available\n", __LINE__, piglet_irq_gpio);  
            /*--- piglet_requestrelease(); ---*/
            /*--- return -ERESTARTSYS; ---*/
        } else {
            piglet_ValidRequest |= PIGLET_IRQGPIO_REQ_OK;
        }
    }
    if(piglet_clk_route != 0) {
        piglet_clkroute_resource.start = piglet_clkroute_resource.end = 6;
        if(request_resource(&gpio_resource, &piglet_clkroute_resource)) {
            printk(KERN_ERR"[piglet_init]ERROR(%d): resource gpio 6 not available\n", __LINE__);  
            /*--- piglet_requestrelease(); ---*/
            /*--- return -ERESTARTSYS; ---*/
        } else {
            piglet_ValidRequest |= PIGLET_CLKROUTE_REQ_OK;
        }
    }
    /* Argumente ueberpruefen */
    if(    (piglet_bitfile == NULL) 
        || (piglet_cs < 2) || (piglet_cs > 5)
        || (piglet_reset_bit > 27) || (piglet_reset_bit < -27))
    {
         DBG(KERN_ERR "Wrong arguments! Use piglet_bitfile for the bitfile, piglet_cs as a value (2-5), piglet_reset_bit (-27 - 27)\n");
        piglet_requestrelease();
        return -ERESTARTSYS;
    }
    piglet_cs -= 2;

    /* Access sizes fuer den Piglet setzen */
    EMIF_Configs[0].Bits.asize = piglet_width_programming;
    EMIF_Configs[1].Bits.asize = piglet_width_running;


    EMIF_Configs[1].Bits.ew    = piglet_extended_wait_mode_enabled ? 1 : 0;
    if(EMIF_Configs[1].Bits.ew == 0) {
        DBG(KERN_INFO "\n extended wait mode disabled!\n");
    }
    Piglet_BOOT->hw_boot_test_mux_3.Bits.pll_pin_out_id  = 2; /*--- usb ---*/
    Piglet_BOOT->hw_boot_test_mux_3.Bits.pll_pin_out_div_enable = 0; /*--- kein divisor ---*/
    Piglet_BOOT->hw_boot_test_mux_3.Bits.pll_pin_output_enable = 1; /*--- enable ---*/

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
    if(piglet_usb_client_clk != 0) {
        DBG(KERN_INFO "piglet_usb_client_clk = %u Hz\n", piglet_usb_client_clk);
        avm_set_clock(avm_clock_id_usb, piglet_usb_client_clk);
    }
#endif

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    if(piglet_clk_route != 0) {
		avm_gpio_ctrl(6, FUNCTIONAL_PIN, GPIO_OUTPUT_PIN);
        switch(piglet_clk_route) {
            case 1: /* System */
                DBG(KERN_INFO "piglet_clk_route: System Clock to GPIO6\n");
                /*--- printk(KERN_ERR "piglet_clk_route: System Clock to GPIO6\n"); ---*/
                *((unsigned int *)0xa8611A0c) = (1 << 0) | (0 << 1) | (0 << 3);
                break;
            case 2: /* MIPS */
                DBG(KERN_INFO "piglet_clk_route: MIPS Clock to GPIO6\n");
                /*--- printk(KERN_ERR "piglet_clk_route: MIPS Clock to GPIO6\n"); ---*/
                *((unsigned int *)0xa8611A0c) = (1 << 0) | (1 << 1) | (0 << 3);
                break;
            case 3: /* USB */
                DBG(KERN_INFO "piglet_clk_route: USB Clock to GPIO6\n");
                /*--- printk(KERN_ERR "piglet_clk_route: USB Clock to GPIO6\n"); ---*/
                *((unsigned int *)0xa8611A0c) = (1 << 0) | (2 << 1) | (0 << 3);
                break;
        }
        printk(KERN_ERR "piglet_clk_route: *0xa8611A0c = 0x%x\n", *((unsigned int *)0xa8611A0c));
    }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#ifdef CONFIG_AVM_PUSH_BUTTON
    if(piglet_enable_button2 == 1)
        avm_event_push_button_ctrl("Werkseinstellungs-Taster", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
#endif /*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    /* sleep 100ms */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ / 10);

    /* Piglet Reset starten */
    piglet_reset(TRUE);

    /* Emif konfigurieren */
    Piglet_EMIF->AsyncBankCR[piglet_cs].i = EMIF_Configs[0].i;

    /* sleep 100ms */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ / 10);

    /* Piglet-Reset beenden */
    piglet_reset(FALSE);

    /* Datei verarbeiten */
    if(piglet_bitfile_process())
        goto piglet_reset;

    /* sleep 100ms */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ / 10);

    /* W900V hack */
    if(piglet_w900v_flag == 1) {
        unsigned int *reset_register = (unsigned int *)0xBE000028;
        /*--- const unsigned int FSC_enable = 0x01; ---*/
        const unsigned int DECT_RESET = 0x02; /* (low active: 0 = DECT-Modul ist im Reset) */
        const unsigned int DCM_RESET  = 0x04; /* (low active) */
        /*--- const unsigned int DCM_locked = 0x08; ---*/ /* (read only) */

        printk("special w900v handle\n");
        /* dect reset off */
        *reset_register = DECT_RESET;

        /* wait min 50ms */
        schedule_timeout(HZ / 20);

        /* dcm reset off */
        *reset_register = DECT_RESET | DCM_RESET;
    }

    /* Emif konfigurieren */
    Piglet_EMIF->AsyncBankCR[piglet_cs].i = EMIF_Configs[1].i;
    printk("EMIF: asize=%u ta=%u r_hold=%u w_strobe=%u r_strobe=%u ew=%u\n",
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.asize,
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.ta,
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.r_hold,
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.w_strobe,
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.r_strobe,
                Piglet_EMIF->AsyncBankCR[piglet_cs].Bits.ew
            );
    Piglet_EMIF->AsyncWaitCycleCR = 0x80;
    readall_fpgaregister();

    /* RAM testen */
    if(piglet_disable_test == 0) {
        if(piglet_ramtest(piglet_cs_bases[piglet_cs], 0x4000))
            goto piglet_reset;
    }
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if 0
    /* sleep 60s */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ * 60);

    if(piglet_registertest((unsigned int)piglet_cs_bases[piglet_cs] + 0x4000, 1 /* byte zugriff */))
        goto piglet_reset;
#endif

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if 0
    /* sleep 60s */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ * 60);

    if(piglet_registertest((unsigned int)piglet_cs_bases[piglet_cs] + 0x4000, 2 /* short zugriff */))
        goto piglet_reset;
#endif


    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if 0
    /* sleep 60s */
    set_current_state(TASK_INTERRUPTIBLE);
    schedule_timeout(HZ * 60);

    if(piglet_registertest((unsigned int)piglet_cs_bases[piglet_cs] + 0x4000, 0 /* word zugriff */))
        goto piglet_reset;
#endif
    if(piglet_usb_power_bit != -1) {
        DBG(KERN_ERR "Piglet USB power on (gpio %u)\n", piglet_usb_power_bit);
        avm_gpio_ctrl(piglet_usb_power_bit, GPIO_PIN, GPIO_OUTPUT_PIN);
        avm_gpio_out_bit(piglet_usb_power_bit, 1);
    }

	if (piglet_irq_gpio != -1) {
		DBG(KERN_INFO MODULE_NAME ": Set GPIO %u to FUNCTIONAL_PIN.\n", piglet_irq_gpio);
		avm_gpio_ctrl(piglet_irq_gpio, FUNCTIONAL_PIN, GPIO_INPUT_PIN);
		DBG(KERN_INFO MODULE_NAME ": Set interrupt %u to level and active low.\n", piglet_irq);
#if defined(CONFIG_MIPS_OHIO)
		ohioint_set_type(piglet_irq, ohio_interrupt_type_level, ohio_interrupt_type_active_low);
#elif defined(CONFIG_MIPS_AR7)/*--- #if defined(CONFIG_MIPS_OHIO) ---*/
		ar7int_set_type(piglet_irq, ar7_interrupt_type_level, ar7_interrupt_type_active_low);
#else /*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#error Configuration not supported
#endif/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
#endif
	}

    /*--------------------------------------------------------------------------------------*\
     * Systemclock <-> Xilinx-Clock resynchronisieren per Callback
     * Achtung!  VOR ATA_Schalter Event!!! wenn piglet nicht existiert darf Speed geschaltet werden!
    \*--------------------------------------------------------------------------------------*/
    PowerHandle = PowerManagmentRegister("piglet", piglet_CallBackPowerManagmentControl);

    /*--------------------------------------------------------------------------------------*\
     * Der ATA-Schalter wird über FPGA-Register GLOBAL-MISC angesprochen
     * Erst hier darf er also verwendet werden
    \*--------------------------------------------------------------------------------------*/
#ifdef CONFIG_AVM_PUSH_BUTTON
    if(piglet_enable_switch == 1)
        avm_event_push_button_ctrl("ATA-Schalter", 1, GLOBAL_MISC_ATA_BUTTON, GLOBAL_MISC_ADDR, 1);
#endif /*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/
	
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
    spin_lock_init(&piglet_lock);
#endif/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
    /* Alles okay, keine Fehler */
    Check_McSPInterface();
    DBG(KERN_INFO "\nPiglet module started\n");  /* FIXME */

    return 0;

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
piglet_reset:
    piglet_requestrelease();
    return -1;
}
module_init(piglet_init);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void piglet_requestrelease(void) {
    if(piglet_ValidRequest & PIGLET_EMIF_REQ_OK)        release_resource(&piglet_emifreg_ressource);
    if(piglet_ValidRequest & PIGLET_WRITEENABLE_REQ_OK) release_resource(&piglet_writeenable_resource);
    if(piglet_ValidRequest & PIGLET_RESET_REQ_OK)       release_resource(&piglet_reset_resource);
    if(piglet_ValidRequest & PIGLET_USBPOWER_REQ_OK)    release_resource(&piglet_usb_power_bit_resource);
    if(piglet_ValidRequest & PIGLET_IRQGPIO_REQ_OK)     release_resource(&piglet_irq_gpio_resource);
    if(piglet_ValidRequest & PIGLET_CLKROUTE_REQ_OK)    release_resource(&piglet_clkroute_resource);
    piglet_ValidRequest = 0;
}

/*-------------------------------------------------------------------------------------*\
 * Modul beenden                                                                       *
\*-------------------------------------------------------------------------------------*/
void __exit piglet_cleanup(void)
{
    if(PowerHandle) {
        PowerManagmentRelease(PowerHandle);
        PowerHandle = NULL;
    }
    piglet_requestrelease();
    return;
}
module_exit(piglet_cleanup);

#endif/*--- #if !defined(CONFIG_MIPS_UR8) ---*/
