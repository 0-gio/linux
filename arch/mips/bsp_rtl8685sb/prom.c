/*
 * Realtek Semiconductor Corp.
 *
 * bsp/prom.c
 *     bsp early initialization code
 *
 * Copyright (C) 2006-2012 Tony Wu (tonywu@realtek.com)
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <asm/bootinfo.h>
#include <asm/addrspace.h>
#include <asm/page.h>
#include <asm/cpu.h>
#include <asm/prom.h>
#include <asm/mips-cm.h>
#include <asm/mips-cpc.h>
#include <asm/barrier.h>
#include "bspcpu.h"
#include "bspchip.h" 
#include "bspmem.h"

static unsigned int dram_size(void) {
	unsigned int reg = REG32(BSP_MC_DCR);
	unsigned int bank, buswidth, rowcnt, colcnt;
	
	
	switch ((reg>>28)&0x3) {
	case 0: bank = 2; break;
	case 1: bank = 4; break;
	case 2: bank = 8; break;
	default:
		printk("Invalid bank size: reg=%x\n", reg);
		return 0;
	}
	
	switch ((reg>>24)&0x3) {
	case 0: buswidth = 1; break;
	case 1: buswidth = 2; break;
	case 2: buswidth = 4; break;
	default:
		printk("Invalid bus width: reg=%x\n", reg);
		return 0;
	}
	
	rowcnt = ((reg>>20)&0xf);
	if (rowcnt>5) {
		printk("Invalid row count: reg=%x\n", reg);
		return 0;
	}
	rowcnt = (1<<rowcnt) * 2048;
	
	colcnt = ((reg>>16)&0xf);
	if (colcnt>4) {
		printk("Invalid col count: reg=%x\n", reg);
		return 0;
	}
	colcnt =  (1<<colcnt) * 256;
	
	return (bank * buswidth * rowcnt * colcnt);
}

#define LOW_MEM_SIZE 0x10000000
static void __init prom_meminit(void)
{
	unsigned int memsize, s;
	
	memsize = dram_size();
	
	printk("Total DRAM Size=%dM\n", memsize >> 20);
	if (memsize==0)
		return;
	
	#ifdef CONFIG_RTL8686_CPU_MEM_SIZE
	memsize = min(CONFIG_RTL8686_CPU_MEM_SIZE, memsize);
	#endif	
	printk(" OCP0 DRAM Size=%dM\n", memsize >> 20);
	
	s = min(LOW_MEM_SIZE, memsize);
	memsize -= s;
	
	add_memory_region(0, s, BOOT_MEM_RAM);
	#ifdef CONFIG_HIGHMEM
	if (memsize) {
		int i;
		/* program zone 2 to remap (CPU 0x20000000 -> DRAM 0x10000000) */
		REG32(0xb8004220) = 0x70000000;
		REG32(0xb8004224) = 0x70000000 + memsize - 1;
		add_memory_region(ZONE2_BASE, memsize, BOOT_MEM_RAM);
	
		/* DRAM unmap may overlapped with highmem, any access to this region will timeout. Disable all for now. */
		printk("Disable SRAM/DRAM mappings\n");
		for (i=0; i<0x40; i+=0x10) {			
			REG32(BSP_O0UMSAR0+i) &=~0x1;
			REG32(BSP_CSRAMSAR0+i)&=~0x1;			
		}		
	}	
	#endif
	

}



const char *get_system_type(void)
{
	return "RTL8685SB";
}

void __init prom_free_prom_memory(void)
{
	return;
}

/* Do basic initialization */
phys_addr_t mips_cpc_default_phys_base(void)
{
	return CPC_BASE_ADDR;
}

unsigned int SOC_ID , SOC_ID_EXT , SOC_BOND_ID;
unsigned int GPIO_CTRL_0, GPIO_CTRL_1, GPIO_CTRL_2, GPIO_CTRL_4;
#define _mips_sync_mem() __asm__ __volatile__ ("sync  0x3" : : : "memory")
#define _mips_sync_intervention() __asm__ __volatile__ ("sync  0x3" : : : "memory")
/**************************************************
 * For L2 Cache initialization 
**************************************************/
#define CONFIG2_L2B  			(0x1 << 12)
#define L2_BYPASS_MODE 			(0x1 << 12)

#define RTL8685SB_L2CONFIG 		0xb8000250
#define RTL8685SB_L2_DATASTALL_MASK 	0x3
#define RTL8685SB_L2_DATASTALL_SHT 	4
//#define RTL8685SB_L2_DATASTALL_VALUE	3

static inline void l2_cache_bypass(void){
	struct cpuinfo_mips *c = &current_cpu_data;

	write_c0_config2(  read_c0_config2() | L2_BYPASS_MODE );
	/* For setup_scache@c-r4k.c */
	c->scache.flags = MIPS_CACHE_NOT_PRESENT;
}


static inline void bsp_scache_config(void){
	/*
	 * L2 config register address: b800_0250
	 * L2_way_disable[13:6]=0, 
	 * L2_datastall[5:4]=0, 
	 * L2_tagstall[3:2]=0, L2_wsstall[1:0]=0  
	 */ 

	unsigned long l2config;

	l2config = REG32(RTL8685SB_L2CONFIG); 
	PRINTK_L2("L2_CONFIG= 0x%lx\n", l2config);

	/*Dump L2 config register only. Changing L2 stall setting requires an extra reset, 
	  so we've moved the configuration to bootloader */
#if 0
	l2config = REG32(RTL8685SB_L2CONFIG) & ~(RTL8685SB_L2_DATASTALL_MASK<<RTL8685SB_L2_DATASTALL_SHT);
	REG32(RTL8685SB_L2CONFIG) = l2config | (RTL8685SB_L2_DATASTALL_VALUE << RTL8685SB_L2_DATASTALL_SHT);

	fast_mb();
#endif

	PRINTK_L2(" - L2_DataStall= 0x%x\n",  (REG32(RTL8685SB_L2CONFIG) >>RTL8685SB_L2_DATASTALL_SHT) & RTL8685SB_L2_DATASTALL_MASK);
	PRINTK_L2(" - L2_TagStall = 0x%x\n",   (REG32(RTL8685SB_L2CONFIG) >>2 ) & RTL8685SB_L2_DATASTALL_MASK);
	PRINTK_L2(" - L2_WsStall  = 0x%x\n",    (REG32(RTL8685SB_L2CONFIG) >>0 ) & RTL8685SB_L2_DATASTALL_MASK);
	PRINTK_L2(" - L2_Bypass: %s\n",  read_c0_config2() & (1<<12) ? "Enable" : "Disable");

}

void __init check_cca_l2cache(void){
	u32 base_reg;
	u32 config2;

	config2 = read_c0_config2();

	if(config2 & CONFIG2_L2B){
		base_reg = read_gcr_base();    
		base_reg |=  0x50;

		_mips_sync_mem() ;

		config2 &= ~CONFIG2_L2B;
		write_c0_config2(config2);

		ehb();
	}
}

extern void init_l2_cache(void);
void __init bsp_setup_scache(void)
{
   	unsigned long config2;
	unsigned int tmp;
	
	//check_cca_l2cache();

	config2 = read_c0_config2();
	tmp = (config2 >> 4) & 0x0f;
	
	/*if enable l2_bypass mode, L2cache linesize will be 0  */
	/* So We consider that user does not use L2cache and not init it */
	/*if arch not implement L2cache, linesize will always be 0     */
	
	/* By default, RTK preloader will set the l2cache into Uncache mode.
	 */
	if (0 < tmp && tmp <= 7){ //Scache linesize >0 and <=256 (B)
#if defined(CONFIG_MIPS_CPU_SCACHE)
 	    bsp_scache_config();
	    PRINTK_L2("SCache LineSize= %d (B)\n", (1<<(tmp+1)) );
 	    init_l2_cache();
#else
	 /* Kernel not to use L2cache, so force the l2cache into bypass mode.*/   
	 /* L2B : bit 12 of config2 */
	 
            l2_cache_bypass();
#endif
	}
}

/***********************************
 * Purpose 1: workaround 1004K errata E25.
 * Purpose 2: Force smp_mb( sync ) to be "sync 0x3".
 * set CCMC syncctl bit to 1 for memory sync
 ********************************/
void __init bsp_setup_syncctl(void){
	/* 
	 * SyncCtl = 1 means Sync0 generates a memory sync.
	 * Force the sync instruction to run type 0x3, 
	 */
	PRINTK_L2("mips_cm_base= %p\n", mips_cm_base);
	PRINTK_L2("read_gcr_control() = 0x%x  => ", read_gcr_control());
	write_gcr_control(read_gcr_control()| CM_SYNCCTL);
	__sync_mem();
	PRINTK_L2("0x%x\n", read_gcr_control());
}


/**************************************************
 * For chip specific SYSCLK detection 
**************************************************/
unsigned int BSP_MHZ, BSP_SYSCLK;
#ifdef CONFIG_RTL8685SB
void __init rtl8685sb_chip_detect(void){
	unsigned int cmu_ctlr_val =0;
	unsigned int cmu_div = 1, cmu_mode, cmu_busy;
	unsigned int lx_clk_div_offset=0, lx_clk_div=0, lx_freq_mhz=0;

	cmu_ctlr_val = REG32(BSP_CMU_CTRL);
	cmu_mode = ((cmu_ctlr_val & SYSREG_CMUCTLR_CMU_MD_MASK)>>\
						SYSREG_CMUCTLR_CMU_MD_FD_S);	
	cmu_busy = (REG32(BSP_CMU_LXBR_REG) >> SYSREG_CMULXBR_LXP_BUSY_S) & 0x1;
	
	if(cmu_mode != SYSREG_CMUCTLR_CMU_MD_DISABLED_SEL){
		if(cmu_busy && (cmu_mode== SYSREG_CMUCTLR_CMU_MD_DYNAMIC_SEL)){
			/* 
-				Two conditions let CMU busy bit work :
-				1. In CMU dynamic mode 
-				2. busy bit was set as 1
-			*/
			cmu_div =1;			
		}else{
			cmu_div = 1 << ((cmu_ctlr_val & SYSREG_CMUCTLR_CMU_LXP_FREQ_DIV_MASK) >> \
				SYSREG_CMUCTLR_CMU_LXP_FREQ_DIV_FD_S);
			
			if(IS_RLE0705){
				if(cmu_div==1) cmu_div=2;
			}
		}	
	}

	/* Only 25MHz Xtal */
	lx_clk_div_offset = 2;
	
	/* Calculate LX clock */
	lx_clk_div = ((REG32(BSP_LX_PLL_SEL_REG) & SYSREG_LXPLLSEL_LXPLL_DIV_MASK) >>\
			SYSREG_LXPLLSEL_LXPLL_DIV_S)+ lx_clk_div_offset;
	lx_freq_mhz =(1000/lx_clk_div);

	BSP_MHZ = lx_freq_mhz/cmu_div;
	BSP_SYSCLK = BSP_MHZ*1000*1000;

	/* Choose the old SPIF controller */
	//REG32(BSP_PIN_STATUS) |= 0x200;
	SOC_ID=(REG32(CHIP_ID_REG)& 0xffff);
        SOC_BOND_ID=(REG32(BOND_CHIP_MODE)& 0xff);
        SOC_ID_EXT=((REG32(BOND_CHIP_MODE)& 0x0000ff00)>>8);

#if defined(CONFIG_RTL8672_SPI_FLASH)
	/* Set Flash controller base address */
	SFCR = 0xB8001200;
	SFCSR = 0xB8001208;
	SFDR = 0xB800120C;
#endif


	#if defined(CONFIG_CSRC_R4K) || defined(CONFIG_CEVT_R4K)
	do {
		extern unsigned int mips_hpt_frequency;
		u32 regval = REG32(BSP_SYSPLLCTR);
		
		//check reg_en_DIV2_cpu0 for different ocp0 freq. calculation
        if (REG32(BSP_REGPLLL1) & (1<<18)) {
			mips_hpt_frequency = ((((regval>>16)&0x3f)+2)*25000000/2);
		} else {
			mips_hpt_frequency = ((((regval>>16)&0x3f)+2)*50000000/2);
		}
	} while (0);
	#endif


	return;
}
#endif /* CONFIG_RTL8685SB */


u32 bsp_spif_mmio_copy(void* to, loff_t from, u32 len) {
    u32 to_copy = len;

    if (from >= BSP_SPI_MMIO_SIZE)
        return 0;
    if ((from + len) > BSP_SPI_MMIO_SIZE) {
        to_copy = BSP_SPI_MMIO_SIZE - from;
    }

    memcpy((void*)to, (void *)(BSP_SPI_MMIO_BASE+(u32)from), to_copy);

    return to_copy;
}

void bsp_spif_mmio_inv(u32 from, u32 len) {
    dma_cache_inv(BSP_SPI_MMIO_BASE+from, len);
}


#ifdef CONFIG_EARLY_PRINTK
extern void  prom_console_init(void);
#endif

#ifdef CONFIG_MIPS_IA_CORE_SLEEP
extern void setup_processor_wait(void);
#endif

void __init prom_init(void)
{	
	int i;
        extern void plat_smp_init(void);
	extern void rtk_uboot_bootarg(void);

	rtk_uboot_bootarg();
	
#ifdef CONFIG_RTL8685SB
	rtl8685sb_chip_detect();
#endif

#ifdef CONFIG_EARLY_PRINTK
	prom_console_init();
#endif
	prom_meminit();
	mips_set_machine_name(get_system_type());
	
	/* Early detection of CMP support */
	mips_cm_probe();

	mips_cpc_probe();

#ifdef CONFIG_MIPS_IA_CORE_SLEEP
#if CONFIG_NR_CPUS < 3
	/**********************
	* For other core 1~3,
	* Pwr up them and force them to run wait instruction
	***************************************/	
	setup_processor_wait();
#endif
#endif
        bsp_setup_syncctl();
	bsp_setup_scache();
	

#ifdef CONFIG_SMP
        plat_smp_init();
#endif
	REG32(0xb8005100) &= ~(1<<31); /* disable OC0 timeout monitor */
	for (i=0; i<=0x80; i+=0x10) /* disable LX timeout monitor */
		REG32(0xb8005200+i) &= ~(1<<31);
}


#ifdef CONFIG_CPU_HAS_WB

#ifdef CONFIG_SMP
u32 wbtarget;
#else
#define MSRR 0xB8001038
#endif

static void rtk_wbflush(void) {
#ifdef CONFIG_SMP
	asm volatile(".set push\n\t"
			".set noreorder\n\t"
			"la     $8, wbtarget\n\t"
			"lui    $9, 0x2000\n\t"
			"or     $8, $8, $9\n\t"
			"sw     $0, 0($8)\n\t"
			"nop    \n\t"
			"lw     $9, 0($8)\n\t"
			".set pop\n\t"
			:
			:
			: "$8", "$9"
			);	
#else
	unsigned int cnt = 100;

	REG32(MSRR) |= (1<<31);
	while ((REG32(MSRR)&(1<<31)) && cnt--)
		;

	if (unlikely(cnt==0)) {
		printk("%s %d: write buffer flush timeout!\n", __func__, __LINE__);
	}
#endif
}
void (*__wbflush)(void) = rtk_wbflush;
EXPORT_SYMBOL(__wbflush);

#endif /* CONFIG_CPU_HAS_WB */
