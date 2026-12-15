/*
 * Copyright 2006, Realtek Semiconductor Corp.
 *
 * arch/rlx/rlxocp/prom.c
 *   Early initialization code for the RLX OCP Platform
 *
 * Tony Wu (tonywu@realtek.com.tw)
 * Nov. 7, 2006
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <asm/setup.h>
#include <asm/bootinfo.h>
#include <asm/addrspace.h>
#include <asm/page.h>
#include <asm/cpu.h>
#include "bspcpu.h"
#include "bspchip.h"
#include "prom.h"

extern char arcs_cmdline[];

#ifdef CONFIG_EARLY_PRINTK
static int promcons_output __initdata = 0;
                                                                                                    
void unregister_prom_console(void)
{
    if (promcons_output) {
        promcons_output = 0;
    }
}
                                                                                                    
void disable_early_printk(void)
    __attribute__ ((alias("unregister_prom_console")));
#endif
                                                                                                    

const char *get_system_type(void)
{
    return "RTL8672";
}

#define CONFIG_BSP_AUTOMEM
#ifdef CONFIG_BSP_AUTOMEM
u_long __init bsp_getmemsize(void)
{
	unsigned int dcr, value, row, col, bank, busw;
	
	printk("Get memory size on MCR\n");
	dcr = REG32(BSP_MC_DCR);
	
	// bus width
	value = (dcr>>28 & 0x03);
	busw = 1 << (3+value); // 8, 16, 32
	
	// row counts
	value = (dcr>>25 & 0x03);
	row = 1 << (11+value); // 2K, 4K, 8K, 16K
	
	// column counts
	value = (dcr>>22 & 0x07);
	col = 1 << (8+value); // 256, 512, .., 4K
	
	// band counts
	value = (dcr>>19 & 0x01);
	bank = 1 << (1+value); // 2,4
	
	//printk("busw=0x%x row=0x%x col=0x%x bank=0x%x\n", busw, row, col, bank);
	return (busw*row*col*bank)/8;
}
#endif

void __init bsp_prom_meminit(void)
{
    char *ptr;
    u_long mem_size;

    #ifdef CONFIG_BSP_AUTOMEM
    char cl_tail[CL_SIZE];
    unsigned int real_mem;
    #endif
   /* Check the command line first for a memsize directive */
   ptr = strstr(arcs_cmdline, "mem=");

   #ifdef CONFIG_BSP_AUTOMEM
   //printk("arcs_cmdline=%s ptr=%s\n", arcs_cmdline, ptr);
   if (ptr) {
      if (!strnicmp(ptr + 4, "auto", 4)) {
         // auto-detect memory size
         real_mem = bsp_getmemsize();
         //printk("real_mem=%x\n", real_mem);
         strlcpy(cl_tail, ptr+8, sizeof(cl_tail));
         if (real_mem >= 0x100000 && real_mem <= 0x40000000) {
            real_mem >>= 20;
            //printk("real_mem=%dM\n", real_mem);
            sprintf(ptr, "mem=%dM%s", real_mem, cl_tail);
         }
         else {
            printk("Error! memory size 0x%x not support, default to 32M.\n", real_mem);
            sprintf(ptr, "mem=32M%s", cl_tail);
         }
      }
      //printk("arcs_cmdline=%s ptr=%s\n", arcs_cmdline, ptr);
      mem_size = memparse(ptr + 4, &ptr);
   }
   else
      mem_size = cpu_mem_size;  /* Default to 32MB */
   #else
   if (ptr)
      mem_size = memparse(ptr + 4, &ptr);
   else
      mem_size = cpu_mem_size;  /* Default to 32MB */
   #endif

   /*
    * call <add_memory_region> to register boot_mem_map
    * add_memory_region(base, size, type);
    * type: BOOT_MEM_RAM, BOOT_MEM_ROM_DATA or BOOT_MEM_RESERVED
    */
    add_memory_region(0, mem_size, BOOT_MEM_RAM);
}

void __init bsp_free_prom_memory(void)
{
  return;
}


//set system clock and spi control registers according chip type
unsigned int BSP_MHZ, BSP_SYSCLK;
/*ccwei*/
#ifdef CONFIG_RTL8672_SPI_FLASH
extern unsigned int SFCR, SFCSR, SFDR;
#elif defined(CONFIG_MTD_NAND)
unsigned int SFCR, SFCSR, SFDR;
#endif
/*end-ccwei*/


#define IC0412		0x0412
#define IC6239		0x6239
#define IC0562		0x0562
#define IC6333		0x6333
static void chip_detect(void){
	unsigned short chip_id, chip_ver;
	
	chip_id = (*(volatile unsigned int*)CHIP_ID_REG>>CHIP_ID_offset);
	chip_ver = (*(volatile unsigned int*)CHIP_ID_REG&0xffff);
	
	switch(chip_id){
		case IC0412:
		case IC6239:
			BSP_MHZ=((((REG32(BSP_SCCR) & 0x01F00)>>8)+2)*10); //lx clock =  20 * (N+2) * 1 / 2
#ifdef CONFIG_RTL8672_SPI_FLASH
			SFCR = 0xB8001200;
			SFCSR = 0xB8001208;
			SFDR = 0xB800120C;
#endif
			BSP_SYSCLK = BSP_MHZ*1000*1000;
			break;
		case IC0562:
		case IC6333:
			// B8000200  ((07050E12 & 0x01f00) >> 8)+2 = 0x10
			BSP_MHZ=(((REG32(BSP_SCCR) & 0x01F00)>>8)+2); //lx clock =  20 * (N+2) * 1 / 2
#ifdef CONFIG_RTL8672_SPI_FLASH
			SFCR = 0xB8001200;
			SFCSR = 0xB8001208;
			SFDR = 0xB800120C;
#endif
			BSP_SYSCLK = BSP_MHZ*12500000;
			BSP_MHZ = BSP_SYSCLK / 1000000;
			break;
		default:
			printk("unknown chip!!!");
			break;
	}
	
}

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
 
#ifdef CONFIG_CPU_HAS_WB
u32 wbtarget;
static void rtk_wbflush(void) {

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

}
void (*__wbflush)(void) = rtk_wbflush;
#endif 

/* Do basic initialization */
void __init bsp_init(void)
{
    chip_detect();
    prom_console_init();
    bsp_prom_meminit();
}

