#include <linux/version.h>
#include <linux/smp.h>
#include <linux/interrupt.h>
#include <asm/smp-boot.h>
#include <asm/r4kcache.h>
#include <asm/mipsmtregs.h>

#include <asm/gic.h>
#include <asm/uasm.h>
#include "bspcpu.h"
#include "cps.h"
#include "cpc.h"
#include "gcmpregs.h"
#include "bspchip.h"


/* 
 * CPC register definitions
 *
 * mips_start_of_header
 *
 * $Id: cpc.h,v 1.1 2009/09/24 04:14:21 chris Exp $
 *
 * mips_end_of_header
 *
 */

// #include <sysdefs.h>
// #include <mips.h>

//#define CPCBASE_DEFAULT		0x1bde0000
//#define CPCBASE_DEFAULT		0x1fbf0000 /* Alan for Soc */
//#define CPCBASE			KSEG1(CPCBASE_DEFAULT)
#define CPCBASE			CKSEG1ADDR(CPCBASE_DEFAULT)
/* Offsets to major blocks within CPC from CPC base */
#define CPC_GCB_OFS		0x0000 /* Global Control Block */
#define CPC_CLCB_OFS		0x2000 /* Core Local Control Block */
#define CPC_COCB_OFS		0x4000 /* Core Other Control Block */

/* Offsets to individual CPC registers from CPC base */
#define CPCOFS(block,tag,reg) \
	(CPC_##block##_OFS + CPC_##tag##_##reg##_OFS)

#define CPCGCBOFS(reg)		CPCOFS(GCB,GCB,reg)
#define CPCCLCBOFS(reg)		CPCOFS(CLCB,CCB,reg)
#define CPCCOCBOFS(reg)		CPCOFS(COCB,CCB,reg)

/* CPC register access */
#define CPCGCB(reg)		REGP(CPCBASE,CPCGCBOFS(reg))
#define CPCCLCB(reg)		REGP(CPCBASE,CPCCLCBOFS(reg))
#define CPCCOCB(reg)		REGP(CPCBASE,CPCCOCBOFS(reg))

/* GCB registers */
#define CPC_GCB_ACCESS_OFS	0x0000	/* CPC Global Access Privilege */
#define CPC_GCB_SEQDEL_OFS	0x0008	/* CPC Global Sequence Delay Counter */
#define CPC_GCB_RAIL_OFS	0x0010	/* CPC Global Rail Delay Counter */
#define CPC_GCB_RESETLEN_OFS	0x0018	/* CPC Global Reset Width Counter */

/* CPC Core local/Core other control block registers */
#define CPC_CCB_CMD_OFS		0x0000	/* CPC CCB Command */
#define CPC_CCB_STAT_OFS	0x0008	/* CPC CCB Status */
#define CPC_CCB_OTHER_OFS	0x0010	/* CPC CCB Other */


#define _mips_sync() __asm__ __volatile__ ("sync  0x3" : : : "memory")

#define sdbbp() __asm__ __volatile__ ("sdbbp" : : :"memory" )

#define MIPS32_MAX_CORES 4

#define DEBUG_CORE_SLEEP(fmt, args...) printk( "DEBUG_CORE_SLEEP: " fmt, ## args)

unsigned long _gcmp_base;

__initdata char jump_buff[8192];
char core1_msg[16];
char *core_msg_p;
char *jump_buff_p;
/************************************************************************
 *                          gic
 ************************************************************************/

/* Local section of GIC
 * This is for local timer to wakeup VPE from wait
 * for MIPS_CMP purpose
 */
static void vpe_local_setup(int numvpes) 
{
    int i;
    u32 timer_interrupt = 5;
    u32 data;

  
    /*
     * If we wanted to be fancy, the interrupt values
     * could be overridden from the environment
     */

    /*
     * Setup the default performance and counter timer
     * interrupts for all VPE's
     */
    for (i = 0; i < numvpes; i++) {
	GICWRITE(GIC_REG(VPE_LOCAL, GIC_VPE_OTHER_ADDR), i);

	/* Are Interrupts locally routable? */
	GICREAD(GIC_REG(VPE_OTHER, GIC_VPE_CTL), data);
	if (data & GIC_VPE_CTL_TIMER_RTBL_MSK) {
	    GICWRITE(GIC_REG(VPE_OTHER, GIC_VPE_TIMER_MAP), 
		     GIC_MAP_TO_PIN_MSK | timer_interrupt);
	    GICWRITE(GIC_REG(VPE_OTHER, GIC_VPE_SMASK), GIC_VPE_SMASK_TIMER_MSK);
	    
        }
    }

    return;
}

int boot_gic_init(void){
     unsigned int gicconfig, numvpes;
     GCMPGCB(GICBA) = GIC_BASE_ADDR | GCMP_GCB_GICBA_EN_MSK;
	
     GICREAD(GIC_REG(SHARED, GIC_SH_CONFIG), gicconfig);
     numvpes = (gicconfig & GIC_SH_CONFIG_NUMVPES_MSK) >> GIC_SH_CONFIG_NUMVPES_SHF;
     numvpes = numvpes + 1;

     /* Using cpu count/compare to wakeup VPE from wait */
     vpe_local_setup(numvpes);
  
    return 0;
}



/************************************************************************
 *                          gcmp
 ************************************************************************/

static void gcmp_requester(int i)
{
  unsigned int type;
  
  GCMPCLCB(OTHER) = i << GCMP_CCB_OTHER_CORENUM_SHF;
  type = (GCMPCOCB(CFG) & GCMP_CCB_CFG_IOCUTYPE_MSK) >> GCMP_CCB_CFG_IOCUTYPE_SHF;

  switch (type) {
  case GCMP_CCB_CFG_IOCUTYPE_CPU:

    /* Other cores start up from uboot */
    /*TODO*/
    GCMPCOCB(RESETBASE) = (unsigned long)jump_buff_p | 0xa0000000;
    DEBUG_CORE_SLEEP("%p, 0x%08x\n", jump_buff_p, (unsigned long)jump_buff_p | 0xa0000000);
    DEBUG_CORE_SLEEP("GCMPCOCB(RESETBASE)=0x%08x\n", GCMPCOCB(RESETBASE));
    _mips_sync(); /* To avoid instruction hazard */
    if (GCMPCOCB(COHCTL) != 0) {
      /* Should not happen */
      GCMPCOCB(COHCTL) = 0;
    }
    /* allow CPUi access to the GCR registers */
    GCMPGCB(GCSRAP) |= 1 << (i + GCMP_GCB_GCSRAP_CMACCESS_SHF);

    /* start CPUi */
    if (GCMPGCB(CPCSR) & GCMP_GCB_CPCSR_EX_MSK) {
	    CPCCLCB(OTHER) = i << 16;
        CPCCOCB(CMD) = 4; /* reset */
        DEBUG_CORE_SLEEP("Core%d: 0x%08x\n", i, CPCCOCB(CMD));
    }
    else {
	GCMPCOCB(RESETR) = 0;
    }
    break;

  case GCMP_CCB_CFG_IOCUTYPE_NCIOCU:
    break;

  case GCMP_CCB_CFG_IOCUTYPE_CIOCU:
    GCMPCOCB(COHCTL) = 0xff;
    break;

  default:
    break;
  }
}

static void
gcmp_start_cores(int corenum)
{
    unsigned int ncores, niocus;
    unsigned int nrequesters;

    unsigned int gcr = GCMPGCB(GC);
    int i;

    /*Boot-VPE join Coherence Domain */    
  // GCMPCLCB(COHCTL) = 0x0f;
          
    ncores = ((gcr & GCMP_GCB_GC_NUMCORES_MSK) >> GCMP_GCB_GC_NUMCORES_SHF) + 1;
    nrequesters = niocus + ncores;


    /* requester 0 is already in the coherency domain */
    for (i = 1; i < ncores && i < corenum; i++) {
      gcmp_requester(i);
    }

}




typedef struct smp_boot cpulaunch_t;
#define  CPULAUNCH_ADDR     SMPBOOT
inline static void
shell_cpu_init( int corenum )
{


    /* If the CPC is present, enable it */
    if (GCMPGCB(CPCSR) & GCMP_GCB_CPCSR_EX_MSK) {
	GCMPGCB(CPCBA) = CPCBASE_DEFAULT | GCMP_GCB_CPCBA_EN_MSK;
    }


    /*Power up other physical core*/
    gcmp_start_cores(corenum);

    return;
}


static inline void flush_l1cache(void){
  	        unsigned long config1;
	        unsigned int lsize;
		unsigned long icache_size;
		unsigned long dcache_size ;
		unsigned long linesz,sets,ways;
		int i;
		config1 = read_c0_config1();
                /* I-Cache */
		lsize = (config1 >> 19) & 7;//4->32B Line Size
		linesz = lsize ? 2 << lsize : 0;//lineSize = 32B
		sets = 32 << (((config1 >> 22) + 1) & 7);
		ways = 1 + ((config1 >> 16) & 7);
		icache_size = sets * ways * linesz;
                for(i=CKSEG0; i < (CKSEG0 + icache_size);  i +=  linesz) {
		  cache_op(Index_Invalidate_I,i);
		}
			      
                /* D-Cache */
		lsize = (config1 >> 10) & 7;
		linesz = lsize ? 2 << lsize : 0;
		sets = 32 << (((config1 >> 13) + 1) & 7);
		ways = 1 + ((config1 >> 7) & 7);
		dcache_size = sets *  ways * linesz;
                for(i=CKSEG0;  i < (CKSEG0 + dcache_size); i +=  linesz){
		  cache_op(Index_Writeback_Inv_D,i);
		}
		_mips_sync();

}

static inline void flush_l2cache(void){
  	        unsigned long config1;
	        unsigned int lsize;
		unsigned long icache_size;
		unsigned long dcache_size ;
		unsigned long linesz,sets,ways;
		int i;
		config1 = read_c0_config1();
                /* I-Cache */
		lsize = (config1 >> 19) & 7;//4->32B Line Size
		linesz = lsize ? 2 << lsize : 0;//lineSize = 32B
		sets = 32 << (((config1 >> 22) + 1) & 7);
		ways = 1 + ((config1 >> 16) & 7);
		icache_size = sets * ways * linesz;
                for(i=CKSEG0; i < (CKSEG0 + icache_size);  i +=  linesz) {
		  cache_op(Index_Invalidate_I,i);
		}
			      
                /* D-Cache */
		lsize = (config1 >> 10) & 7;
		linesz = lsize ? 2 << lsize : 0;
		sets = 32 << (((config1 >> 13) + 1) & 7);
		ways = 1 + ((config1 >> 7) & 7);
		dcache_size = sets *  ways * linesz;
                for(i=CKSEG0;  i < (CKSEG0 + dcache_size); i +=  linesz){
		  cache_op(Index_Writeback_Inv_D,i);
		}
		_mips_sync();

}
#if 0
static inline void arch_local_irq_disable(void)
{
        __asm__ __volatile__(
        "       .set    push                                            \n"
        "       .set    noat                                            \n"
        "       di                                                      \n"
        "       " __stringify(__irq_disable_hazard) "                   \n"
        "       .set    pop                                             \n"
        : /* no outputs */
        : /* no inputs */
        : "memory");
}
#endif


static void  cups_others_wait(void){

*(core_msg_p) = 'W';

         __asm__ __volatile__(
        "       .set    push                                            \n"
        "       .set    noat                                            \n"
        "       di                                                      \n"
        "       " __stringify(__irq_disable_hazard) "                   \n"
        "       .set    pop                                             \n"
        : /* no outputs */
        : /* no inputs */
        : "memory");
*(core_msg_p+4) = 'A';
    _mips_sync();
*(core_msg_p+8) = 'I';
    _mips_sync();
        __asm__(
                "       .set    push            \n"
                "       .set    arch=r4000      \n"
                "       wait                    \n"
                "       .set    pop             \n");
        /* Never Return */  
*(core_msg_p+12) = 'T';
}

/* only run on CPU0 */
void __init setup_processor_wait(void)
{
	unsigned long jump_mask = ~((1 << 28) - 1);
	unsigned int *buf = NULL;
	unsigned long handler = (unsigned long) (&cups_others_wait);
	memset(core1_msg, 0, sizeof(core1_msg));
	core_msg_p = (char *)((unsigned long)core1_msg | 0xa0000000);
        /* First 4k is used by bootup	 */
	memset(jump_buff, 0, sizeof(jump_buff));
	jump_buff_p = ((unsigned int)jump_buff + 0x1000) & 0xFFFFF000;
	buf = jump_buff_p;

	uasm_i_j(&buf, handler & ~jump_mask);
	uasm_i_nop(&buf);
	_gcmp_base = CKSEG1ADDR(GCMP_BASE_ADDR);
	_gic_base = CKSEG1ADDR(GIC_BASE_ADDR);
	/* Flush all cache to memory */
	DEBUG_CORE_SLEEP("jump_buff=%p, jump_buff_p=%p, buf=0x%08x\n",jump_buff, jump_buff_p, buf);
	DEBUG_CORE_SLEEP("cups_others_wait=%p\n" , &cups_others_wait);
	DEBUG_CORE_SLEEP("core1_msg=%p, %p\n", core1_msg, core_msg_p);
	flush_l1cache();
	_mips_sync();
	shell_cpu_init(MIPS32_MAX_CORES);
	_mips_sync();
}

