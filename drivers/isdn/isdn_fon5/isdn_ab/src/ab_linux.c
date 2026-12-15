/*--------------------------------------------------------------------------------------*\

    $Id: ab_linux.c 1.21 2006/05/31 10:04:33Z strevisany Exp $

    $Log: ab_linux.c $
    Revision 1.21  2006/05/31 10:04:33Z  strevisany
    Revision 1.20  2005/12/13 15:17:25Z  strevisany
    Revision 1.19  2005/08/23 15:18:35Z  strevisany
    Revision 1.18  2005/07/27 15:45:49Z  strevisany
    - EC selectiv fuer RUL/Durchwahl
    Revision 1.17  2005/06/01 09:39:25Z  strevisany
    Revision 1.16  2005/03/07 12:21:24Z  strevisany
    Revision 1.15  2005/02/14 12:15:49Z  MPlein
    Revision 1.14  2005/01/28 12:06:44Z  strevisany
    Revision 1.13  2004/12/14 12:53:28Z  strevisany
    Revision 1.12  2004/05/17 19:34:51Z  strevisany
    Revision 1.11  2004/05/07 11:30:16Z  strevisany
    Revision 1.10  2004/04/01 10:53:47Z  strevisany
    Revision 1.9  2004/03/03 15:58:06Z  strevisany
    Revision 1.8  2004/02/26 10:59:22Z  strevisany
    Revision 1.7  2004/02/12 15:17:07Z  strevisany
    Revision 1.6  2004/02/12 15:00:55Z  strevisany
    Revision 1.5  2004/02/12 11:39:47Z  strevisany
    Revision 1.4  2004/02/09 16:29:30Z  mpommerenke
    Revision 1.3  2004/02/02 10:07:30Z  strevisany
    Revision 1.2  2004/01/27 15:40:26Z  mpommerenke
    Revision 1.9  2003/03/06 18:17:40Z  strevisany
    Revision 1.8  2003/03/06 12:46:57Z  strevisany
    Revision 1.7  2002/11/26 15:58:49Z  strevisany
    - V23 jetzt auch bei DuSlic von 'Hand'
    Revision 1.6  2002/11/20 12:10:23Z  strevisany
    - Workaround für BT-SP: Keine XSC's schalten!
    Revision 1.5  2002/02/13 09:59:50Z  mpommerenke
    - MaPom: malloc -> BT_Alloc, free -> BT_Free
    Revision 1.4  2001/11/19 14:45:35Z  MPommerenke
    - Mapom/Sven: Task Controll
    Revision 1.3  2001/10/01 16:49:47Z  strevisany
    Revision 1.2  2001/10/01 16:47:37Z  strevisany
    Revision 1.1  2001/08/15 11:17:06Z  Strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/autoconf.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
/*--- #include <linux/devfs_fs_kernel.h> ---*/
#include <linux/fs.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/poll.h>

#if KERNEL_VERSION(2,4,17) == LINUX_VERSION_CODE 
#include <asm/smplock.h>
#endif

#include <linux/timer.h>

#include "ab_cpu.h"
#include "capidef.h"
#include "analogab.h"
extern void Scheduler_PollStart(unsigned CalledbyIRQ);

static struct timer_list Analog_Timer;
static int InitDone;

static unsigned int AnalogTimerCnt;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_Timer_Start(void) {
    int extra = 0;
    Analog_Timer.data = 0;
    AnalogTimerCnt  += HZ % 100;
    /*--- unterstuetze unterschiedliche jiffies zur Not eben mit jitter ---*/
    if(AnalogTimerCnt >= 100) {
        AnalogTimerCnt -= 100;
        extra = 1;
    }
    Analog_Timer.expires = jiffies + (HZ / 100) + extra; /*--- 10 ms ---*/

    add_timer(&Analog_Timer);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_Timer_Handler(unsigned long nr __attribute__((unused))) {
    del_timer(&Analog_Timer);
    Analog_Timer_Start();
    
    HandleAnalog();
    /*--- Scheduler_PollStart(FALSE); ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_Timer_Init(void) {
	init_timer(&Analog_Timer);
    Analog_Timer.expires = 0;
	Analog_Timer.data    = 0;
	Analog_Timer.function = Analog_Timer_Handler;

}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_Timer_Stop(void) {
    del_timer(&Analog_Timer);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Deinit(void) {
    Analog_Timer_Stop();
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Init(void) {

    if (InitDone != 0x0815aa55) {
        InitDone = 0x0815aa55;

        Analog_Timer_Init();
    } else {
        Analog_Timer_Stop();
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Activate(void) {
	Analog_Timer_Stop();
    Analog_Timer_Start();
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(_USE_FPGA_) && !defined(_USE_DELIC_) 
#define MAX_USEABLE_XSC 4
unsigned int BChan_ECEnabled[MAX_USEABLE_XSC];
extern int Block_SwitchEC(unsigned int BChan, int onoff);

static unsigned char BChan_Controller_TSDP[2];
unsigned int Analog_CPU_InitXSC(unsigned int Codec_Slots) {
	int i;
	BChan_Controller_TSDP[0] = 0xFF;
	BChan_Controller_TSDP[1] = 0xFF;
	for (i=0;i<MAX_USEABLE_XSC;i++) {
		BChan_ECEnabled[i] = (unsigned int)(-1);
	}
    return MAX_USEABLE_XSC;
}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Off(char XSC_Slot) {
	unsigned char reg;
    if (XSC_Slot >= 2) {
        reg = Block_ReadISACSX(ISACSX_CDA2_CR);
    	if ((XSC_Slot & 0x01) == 0) {
        	reg = (unsigned char)(reg & ~(ISACSX_CDA2_CR_EN_I0 | ISACSX_CDA2_CR_EN_O0 | ISACSX_CDA2_CR_SWAP));
		} else {
        	reg = (unsigned char)(reg & ~(ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_O1 | ISACSX_CDA2_CR_SWAP));
		}
        Block_WriteISACSX(ISACSX_CDA2_CR, reg);
    } else {
		if (BChan_ECEnabled[(unsigned int)XSC_Slot] != (unsigned int)(-1)) {
			Block_SwitchEC(BChan_ECEnabled[(unsigned int)XSC_Slot], 0);
			BChan_ECEnabled[(unsigned int)XSC_Slot] = (unsigned int)(-1);
		}
		if (BChan_Controller_TSDP[0] != 0xFF) {
			Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(0), BChan_Controller_TSDP[0]);
/*--- printk("\n\rAnalog_CPU_XSC_Off Slot: %d BChan0 restored to %#02x\n\r",XSC_Slot, BChan_Controller_TSDP[0]); ---*/
			BChan_Controller_TSDP[0] = 0xFF;
		}
		if (BChan_Controller_TSDP[1] != 0xFF) {
			Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(1), BChan_Controller_TSDP[1]);
/*--- printk("\n\rAnalog_CPU_XSC_Off Slot: %d BChan1 restored to %#02x\n\r",XSC_Slot, BChan_Controller_TSDP[1]); ---*/
			BChan_Controller_TSDP[1] = 0xFF;
		}
        reg = Block_ReadISACSX(ISACSX_CDA1_CR);
		if (reg & ISACSX_CDA1_CR_SWAP) {
			reg = 0;
		} else {
    		if ((XSC_Slot & 0x01) == 0) {
        		reg = (unsigned char)(reg & ~(ISACSX_CDA1_CR_EN_I0 | ISACSX_CDA1_CR_EN_O0 | ISACSX_CDA1_CR_SWAP));
			} else {
        		reg = (unsigned char)(reg & ~(ISACSX_CDA1_CR_EN_I1 | ISACSX_CDA1_CR_EN_O1 | ISACSX_CDA1_CR_SWAP));
			}
		}
        Block_WriteISACSX(ISACSX_CDA1_CR, reg);
    }
/*--- printk("\n\rAnalog_CPU_XSC_Off Slot: %d reg: %#02x\n\r",XSC_Slot,reg); ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Write(unsigned char Rx, unsigned char Tx, char XSC_Slot) {
	unsigned char reg;

	if (Rx & 0x40) {
		Rx = (unsigned char)((Rx & 0x3F));
	} else {
		Rx = (unsigned char)((Rx | 0x80));
	}
	if (Tx & 0x40) {
		Tx = (unsigned char)((Tx & 0x3F));
	} else {
		Tx = (unsigned char)((Tx | 0x80));
	}
    if (XSC_Slot >= 2) {
		reg = Block_ReadISACSX(ISACSX_CDA2_CR);
        Block_WriteISACSX(ISACSX_CDA2_CR, 0);
    	if ((XSC_Slot & 0x01) == 0) {
        	Block_WriteISACSX(ISACSX_CDA_TSDP20, Rx);
        	reg = (unsigned char)(reg | (ISACSX_CDA2_CR_EN_I0 | ISACSX_CDA2_CR_EN_O0));
		} else {
	        Block_WriteISACSX(ISACSX_CDA_TSDP21, Rx);
        	reg = (unsigned char)(reg | (ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_O1));
		}
        Block_WriteISACSX(ISACSX_CDA2_CR, reg);
    } else {
		reg = Block_ReadISACSX(ISACSX_CDA1_CR);
        Block_WriteISACSX(ISACSX_CDA1_CR, 0);
    	if (Rx == Tx) {
    		if ((XSC_Slot & 0x01) == 0) {
        		Block_WriteISACSX(ISACSX_CDA_TSDP10, Rx);
        		reg = (unsigned char)(reg | (ISACSX_CDA1_CR_EN_I0 | ISACSX_CDA1_CR_EN_O0));
			} else {
	        	Block_WriteISACSX(ISACSX_CDA_TSDP11, Rx);
        		reg = (unsigned char)(reg | (ISACSX_CDA1_CR_EN_I1 | ISACSX_CDA1_CR_EN_O1));
			}
		} else {
			if (BChan_ECEnabled[(unsigned int)XSC_Slot] != (unsigned int)(-1)) {
				Block_SwitchEC(BChan_ECEnabled[(unsigned int)XSC_Slot], 0);
				BChan_ECEnabled[(unsigned int)XSC_Slot] = (unsigned int)(-1);
			}
			if (BChan_Controller_TSDP[0] != 0xFF) {
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(0), BChan_Controller_TSDP[0]);
/*--- printk("\n\rAnalog_CPU_XSC_Write Slot: %d BChan0 restored to %#02x\n\r",XSC_Slot, BChan_Controller_TSDP[0]); ---*/
				BChan_Controller_TSDP[0] = 0xFF;
			}
			if (BChan_Controller_TSDP[1] != 0xFF) {
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(1), BChan_Controller_TSDP[1]);
/*--- printk("\n\rAnalog_CPU_XSC_Write Slot: %d BChan1 restored to %#02x\n\r",XSC_Slot, BChan_Controller_TSDP[1]); ---*/
				BChan_Controller_TSDP[1] = 0xFF;
			}
			if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0)) == Rx) || (Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1)) == Rx)) {
				/* IPACSX-Eigenart: CDA_TSDPx0 muss == BCHx_TSDP_BC1 sein, wenn Bkanal-Kontroller auch darauf sendet */
				Block_WriteISACSX(ISACSX_CDA_TSDP10, Rx);
				Block_WriteISACSX(ISACSX_CDA_TSDP11, Tx);
				reg = (unsigned char)(reg | (ISACSX_CDA1_CR_EN_I0 | ISACSX_CDA1_CR_EN_O0 | ISACSX_CDA1_CR_EN_I1 | ISACSX_CDA1_CR_EN_O1 | ISACSX_CDA1_CR_SWAP));
/*--- printk("\n\rAnalog_CPU_XSC_Write1a Slot: %d 10: %#02x; 11: %#02x; reg: %#02x\n\r",XSC_Slot, Rx,Tx,reg); ---*/
			} else if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0)) == Tx) || (Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1)) == Tx)) {
				/* IPACSX-Eigenart: CDA_TSDPx0 muss == BCHx_TSDP_BC1 sein, wenn Bkanal-Kontroller auch darauf sendet */
				Block_WriteISACSX(ISACSX_CDA_TSDP10, Tx);
				Block_WriteISACSX(ISACSX_CDA_TSDP11, Rx);
				reg = (unsigned char)(reg | (ISACSX_CDA1_CR_EN_I0 | ISACSX_CDA1_CR_EN_O0 | ISACSX_CDA1_CR_EN_I1 | ISACSX_CDA1_CR_EN_O1 | ISACSX_CDA1_CR_SWAP));
/*--- printk("\n\rAnalog_CPU_XSC_Write1b Slot: %d 10: %#02x; 11: %#02x; reg: %#02x\n\r",XSC_Slot, Tx,Rx,reg); ---*/
			} else if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0)) & 0x7f) == (Rx & 0x7f)) {
				BChan_Controller_TSDP[0] = Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0));
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(0), Tx);
/*--- printk("\n\rAnalog_CPU_XSC_Write1c Slot: %d BChan0 %#02x; -> %#02x;\n\r",XSC_Slot,BChan_Controller_TSDP[0],Tx); ---*/
			} else if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0)) & 0x7f) == (Tx & 0x7f)) {
				BChan_Controller_TSDP[0] = Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(0));
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(0), Rx);
/*--- printk("\n\rAnalog_CPU_XSC_Write1d Slot: %d BChan0 %#02x; -> %#02x;\n\r",XSC_Slot,BChan_Controller_TSDP[0],Rx); ---*/
			} else if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1)) & 0x7f) == (Rx & 0x7f)) {
				BChan_Controller_TSDP[1] = Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1));
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(1), Tx);
/*--- printk("\n\rAnalog_CPU_XSC_Write1e Slot: %d BChan1 %#02x; -> %#02x;\n\r",XSC_Slot,BChan_Controller_TSDP[1],Tx); ---*/
			} else if ((Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1)) & 0x7f) == (Tx & 0x7f)) {
				BChan_Controller_TSDP[1] = Block_ReadISACSX(ISACSX_BCHx_TSDP_BC1(1));
				Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(1), Rx);
/*--- printk("\n\rAnalog_CPU_XSC_Write1f Slot: %d BChan1 %#02x; -> %#02x;\n\r",XSC_Slot,BChan_Controller_TSDP[1],Rx); ---*/
			} else {
				Block_WriteISACSX(ISACSX_CDA_TSDP10, Tx);
				Block_WriteISACSX(ISACSX_CDA_TSDP11, Rx);
				reg = (unsigned char)(reg | (ISACSX_CDA1_CR_EN_I0 | ISACSX_CDA1_CR_EN_O0 | ISACSX_CDA1_CR_EN_I1 | ISACSX_CDA1_CR_EN_O1 | ISACSX_CDA1_CR_SWAP));
/*--- printk("\n\rAnalog_CPU_XSC_Write1g Slot: %d 10: %#02x; 11: %#02x; reg: %#02x\n\r",XSC_Slot, Tx,Rx,reg); ---*/
			}
			if (Block_SwitchEC((Tx & 0x3F), 1)) {
				BChan_ECEnabled[(unsigned int)XSC_Slot] = (unsigned int)(Tx & 0x3F);
			}
		}
        Block_WriteISACSX(ISACSX_CDA1_CR, reg);
    }
/*--- printk("\n\rAnalog_CPU_XSC_WriteEnd Slot: %d rx: %#02x; tx: %#02x; reg: %#02x\n\r",XSC_Slot, Rx,Tx,reg); ---*/
}

#endif /*--- #if !defined(_USE_FPGA_) ---*/

