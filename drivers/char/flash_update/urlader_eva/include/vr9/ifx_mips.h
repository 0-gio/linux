/*
 * (C) Copyright 2003
 * Wolfgang Denk, DENX Software Engineering, wd@denx.de.
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

/*
 * This file contains the configuration parameters for the danube board.
 */

#ifndef __CONFIG_H
#define __CONFIG_H

/*--- #include <configs/ifx_cfg.h> ---*/

#define  USE_REFERENCE_BOARD
//#define   USE_EVALUATION_BOARD

#define   AMAZON_S_BOOT_FROM_EBU
#define   AMAZON_S_USE_DDR_RAM

//#define ON_VENUS

#define CONFIG_PAGE_SIZE_4KB        /*--- for mipsregs.h ---*/

//#define CLK_OUT2_25MHZ
#define CONFIG_MIPS32		1	/* MIPS 4Kc CPU core	*/

#ifdef ON_VENUS
#define CPU_CLOCK_RATE            2500000
//#define CPU_CLOCK_RATE          4000000
#endif

#ifdef CONFIG_EBU_ADDR_SWAP
	#define INFINEON_EBU_BOOTCFG	0x6A8C6A8C
#else
	#define INFINEON_EBU_BOOTCFG	0x688C688C
#endif

#define CONFIG_BOOTDELAY	3	/* autoboot after 3 seconds	*/
#ifdef ON_VENUS
#define CONFIG_BAUDRATE         9600
#else
#define CONFIG_BAUDRATE		115200
#endif
#define DEBUG_PARSER		2

/* valid baudrates */
#define CFG_BAUDRATE_TABLE	{ 300, 9600, 19200, 38400, 57600, 115200 }

#ifndef CFG_BOOTSTRAP_CODE
#define	CONFIG_TIMESTAMP		/* Print image info with timestamp */
#endif

#define CONFIG_PREBOOT	"echo;"	\
	"echo Type \"run flash_nfs\" to mount root filesystem over NFS;" \
	"echo"

#undef	CONFIG_BOOTARGS
/* by MarsLin 2005/05/10, to support different hardware configuations */
#define CONFIG_EXTRA_ENV_SETTINGS	<configs/ifx_extra_env.h>

#define CONFIG_BOOTCOMMAND	"run flash_flash"

#define CONFIG_COMMANDS_YES	(CONFIG_CMD_DFL 	| \
				 CFG_CMD_ASKENV		| \
				 CFG_CMD_NET		| \
				 CFG_CMD_ENV		)

#if defined(CONFIG_NOR)
#define	IFX_EXTRA_COMMAND_NOR	CFG_CMD_FLASH
#else
#define	IFX_EXTRA_COMMAND_NOR	0
#endif
#if defined(CONFIG_SPI)
#define	IFX_EXTRA_COMMAND_SPI	CFG_CMD_EEPROM
#else
#define	IFX_EXTRA_COMMAND_SPI	0
#endif
#if defined(CONFIG_NAND)
#define	IFX_EXTRA_COMMAND_NAND	CFG_CMD_NAND
#define CONFIG_MTD_NAND_ECC
#else
#define	IFX_EXTRA_COMMAND_NAND	0
#endif

#define CONFIG_COMMANDS_YES_IFX	(CONFIG_COMMANDS_YES | IFX_EXTRA_COMMAND_NOR | IFX_EXTRA_COMMAND_SPI | IFX_EXTRA_COMMAND_NAND)

#define CONFIG_COMMANDS_NO	(CFG_CMD_NFS		| \
				 CFG_CMD_FPGA		| \
				 CFG_CMD_ITEST		| \
				 CFG_CMD_XING		| \
				 CFG_CMD_IMI		| \
				 CFG_CMD_BMP		| \
				 CFG_CMD_BOOTD		| \
				 CFG_CMD_CONSOLE	| \
				 CFG_CMD_LOADS		| \
				 CFG_CMD_LOADB		)

#define CONFIG_COMMANDS		(CONFIG_COMMANDS_YES_IFX & ~CONFIG_COMMANDS_NO)

/*--- #include <cmd_confdefs.h> ---*/

/*
 * Miscellaneous configurable options
 */
#define	CFG_LONGHELP				/* undef to save memory      */
#define	CFG_PROMPT		"AMAZON_S # "	/* Monitor Command Prompt    */
#define	CFG_CBSIZE		512		/* Console I/O Buffer Size   */
#define	CFG_PBSIZE (CFG_CBSIZE+sizeof(CFG_PROMPT)+16)  /* Print Buffer Size */
#define	CFG_MAXARGS		32		/* max number of command args*/
#define CFG_BARGSIZE		CFG_CBSIZE	/* Boot Argument Buffer Size	*/

#define CFG_MALLOC_LEN		1024*1024
#define CFG_BOOTPARAMS_LEN	128*1024

#define CFG_HZ       (CPU_CLOCK_RATE / 2)
#define CFG_LOAD_ADDR		0x80100000	/* default load address	*/
#define CFG_MEMTEST_START	0x80100000
#define CFG_MEMTEST_END		0x80400000

/*-----------------------------------------------------------------------
 * FLASH and environment organization
 */
#define CFG_MAX_FLASH_BANKS	1	/* max number of memory banks */
#define CFG_MAX_FLASH_SECT	(135)	/* max number of sectors on one chip */
//#define CFG_MAX_FLASH_SECT_SIZE	65536

#define PHYS_FLASH_1		0xB0000000 /* Flash Bank #1 */
#define PHYS_FLASH_2		0xB4000000 /* Flash Bank #2 */

/* The following #defines are needed to get flash environment right */
#define BOOTSTRAP_CFG_MONITOR_BASE	BOOTSTRAP_TEXT_BASE
/*--- XXX #define	CFG_MONITOR_BASE	UBOOT_RAM_TEXT_BASE ---*/ 	/* board/danube/config.mk. = 0xA0800000 */
#define	CFG_MONITOR_LEN		(256 << 10)

#define CFG_INIT_SP_OFFSET	0x400000

#define CFG_FLASH_BASE		PHYS_FLASH_1

/* timeout values are in ticks */
#define CFG_FLASH_ERASE_TOUT	(CFG_HZ) /* Timeout for Flash Erase */
#define CFG_FLASH_WRITE_TOUT	(CFG_HZ) /* Timeout for Flash Write */

#if defined(CFG_BOOT_FROM_NAND)
#define CFG_ENV_IS_IN_NAND	1
#elif defined(CFG_BOOT_FROM_SPI)
#define CFG_ENV_IS_IN_EEPROM	1
#elif defined(CFG_BOOT_FROM_NOR)
#define	CFG_ENV_IS_IN_FLASH	1
#endif

#define CFG_ENV_OFFSET		IFX_CFG_FLASH_UBOOT_CFG_START_ADDR
#define CFG_ENV_ADDR		IFX_CFG_FLASH_UBOOT_CFG_START_ADDR
#define CFG_ENV_SIZE		IFX_CFG_FLASH_UBOOT_CFG_SIZE

#define CONFIG_FLASH_16BIT

#define CONFIG_NR_DRAM_BANKS	1

#define CONFIG_AMAZON_S_SWITCH
#define CONFIG_NET_MULTI
#define CONFIG_ENV_OVERWRITE

#define EXCEPTION_BASE	0x200

/**
 *\brief definition for nand
 *
 */
#define CFG_MAX_NAND_DEVICE     1       /* Max number of NAND devices*/
#define NAND_MAX_CHIPS          1
//#define CONFIG_JFFS2_CMDLINE
//#define CONFIG_JFFS2_NAND 
#define NAND_ChipID_UNKNOWN     0x00
#define SECTORSIZE 512
#define NAND_MAX_FLOORS 1
#define NAND_MAX_CHIPS 1


#define ADDR_COLUMN 1
#define ADDR_PAGE 2
#define ADDR_COLUMN_PAGE 3


#define NAND_BASE_ADDRESS  0xB4000000
#define CFG_NAND_BASE NAND_BASE_ADDRESS
#define NAND_WRITE(addr, val)     *((volatile u8*)(NAND_BASE_ADDRESS | (addr))) = val;while((*EBU_NAND_WAIT & 0x08) == 0);
//#define NAND_WRITE(addr, val)     *((volatile u8*)(NAND_BASE_ADDRESS | (addr)))=val;
#define NAND_READ(addr, val)      val = *((volatile u8*)(NAND_BASE_ADDRESS | (addr)))
#define NAND_CE_SET  *EBU_NAND_CON = *EBU_NAND_CON | (1<<20);
#define NAND_CE_CLEAR *EBU_NAND_CON = *EBU_NAND_CON & ~(1<<20);
//#define NAND_READY       ( ((*EBU_NAND_WAIT)&0x07) == 7)
#define NAND_READY       ( ((*EBU_NAND_WAIT)&0x01) == 1)
#define NAND_READY_CLEAR  *EBU_NAND_WAIT = 0;
#define WRITE_CMD    0x18
#define WRITE_ADDR   0x14
#define WRITE_LADDR  0x10
#define WRITE_DATA  0x10
#define READ_DATA    0x10
#define READ_LDATA   0x00
#define ACCESS_WAIT
#define IFX_ATC_NAND 0xc176
#define IFX_BTC_NAND 0xc166
#define ST_512WB2_NAND 0x2076
#define NAND_LATCH_ENABLE

#define NAND_DISABLE_CE(nand) *EBU_NAND_CON = *EBU_NAND_CON & ~(1<<20);
#define NAND_ENABLE_CE(nand)  *EBU_NAND_CON = *EBU_NAND_CON |(1<<20);
#define NAND_WAIT_READY(nand) while(!NAND_READY){}
#define WRITE_NAND_COMMAND(d, adr) NAND_WRITE(WRITE_CMD,d);
#define WRITE_NAND_ADDRESS(d, adr) NAND_WRITE(WRITE_ADDR,d);
#define WRITE_NAND(d, adr) NAND_WRITE(WRITE_DATA,d);
#define READ_NAND(adr) *((volatile u8*)(NAND_BASE_ADDRESS | (READ_DATA)))
#if 0
/* the following are NOP's in our implementation */
#define NAND_CTL_CLRALE(nandptr)
#define NAND_CTL_SETALE(nandptr)
#define NAND_CTL_CLRCLE(nandptr)
#define NAND_CTL_SETCLE(nandptr)

/* the following are NOP's in our implementation */
#define NAND_CTL_CLRALE(nandptr)
#define NAND_CTL_SETALE(nandptr)
#define NAND_CTL_CLRCLE(nandptr)
#define NAND_CTL_SETCLE(nandptr)
#endif



#define NAND_OK              0x00000000    /* Bootstrap succesful, start address in BOOT_RVEC */
#define NAND_ERR             0x80000000
#define NAND_ACC_TIMEOUT     (NAND_ERR | 0x00000001)
#define NAND_ACC_ERR         (NAND_ERR | 0x00000002)


/*****************************************************************************
 * AMAZON_S
 *****************************************************************************/
/* lock cache for C program stack */
/* points to ROM */
/* stack size is 16K */
#define LOCK_DCACHE_ADDR       	0x9FC00000
#define LOCK_DCACHE_SIZE       	0x1000

/*
 * Memory layout
 */
#define CFG_SDRAM_BASE		0x80000000
#define CFG_SDRAM_BASE_UNCACHE	0xA0000000
#define CFG_CACHE_LOCK_SIZE  LOCK_DCACHE_SIZE

/*
 * Cache settings
 */
#define CFG_CACHE_SIZE   16384
#define CFG_CACHE_LINES  32
#define CFG_CACHE_WAYS   4
#define CFG_CACHE_SETS   128

#define CFG_ICACHE_SIZE   CFG_CACHE_SIZE
#define CFG_DCACHE_SIZE   CFG_CACHE_SIZE
#define CFG_CACHELINE_SIZE  CFG_CACHE_LINES

#endif	/* __CONFIG_H */
