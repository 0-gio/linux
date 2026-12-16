/*
 * (C) Copyright 2004
 * Leo @ Analog Devices
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.	 See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

/*
 * Config header file for FUSIV Media Ranger board using an Vox200 CPU module
 */

#ifndef __CONFIG_H
#define __CONFIG_H

#ifndef CPU_CLOCK_RATE
#define CPU_CLOCK_RATE	500000000	/* 500 MHz clock for the MIPS24Ke core */
#endif

/* Enable appropriate macro based on the platform */ 
#define CONFIG_VOX180			/* vox180 family chip */
// #define CONFIG_VOX170			/* vox170 family chip */
#define CONFIG_DDR_200MHZ	0	/* Run DDR PLL at 200 MHz */

#define CONFIG_CONS_INDEX	1
#define CONFIG_BOOTDELAY	5	/* autoboot after 5 seconds	*/

#define CONFIG_BAUDRATE		9600

#define CFG_BAUDRATE_TABLE	{ 9600, 19200, 38400, 57600, 115200 }

#define TOOLCHAINVERSION 1   //1 for toolchain 3.4.3 -Isofttech

#define CONFIG_TIMESTAMP		/* Print image info with timestamp */

#define CONFIG_PREBOOT	"echo;" \
	"echo Type \"h\" for HELP.  Have fun!;" \
	"echo"

#undef	CONFIG_BOOTARGS

#define CONFIG_EXTRA_ENV_SETTINGS					\
	"netboot=dhcp;tftp;run netargs; bootm\0"			\
	"nfsargs=setenv bootargs root=/dev/nfs ip=dhcp\0"		\
	"localargs=setenv bootargs root=/dev/mtdblock2 ip=dhcp\0"			\
	"addmisc=setenv bootargs $(bootargs) "				\
		"console=ttyS0,$(baudrate) "				\
		"read-only=readonly\0"					\
	"netargs=run nfsargs addmisc\0"					\
	"flash_nfs=run nfsargs addmisc;"				\
		"bootm $(kernel_addr)\0"				\
	"flash_local=run localargs addmisc;"				\
		"bootm $(kernel_addr)\0"				\
	"netboot_initrd=dhcp;tftp;tftp 80600000 initrd;"		\
		"setenv bootargs root=/dev/ram ramdisk_size=8192 ip=dhcp;"\
		"run addmisc;"						\
		"bootm 80400000 80600000\0"				\
	"rootpath=/export/miniroot-mipsel\0"				\
	"autoload=no\0"							\
	"myfs_start=0xbfd40000\0"					\
	"kernel_addr=BFC60000\0"					\
	"ramdisk_addr=B0100000\0"					\
	"u-boot=u-boot.bin\0"						\
	"bootfile=kernel.img\0"						\
	"load=dhcp;tftp 80400000 $(u-boot)\0"				\
	"load_kernel=dhcp;tftp 80400000 $(bootfile)\0"			\
	"update_uboot=run load;"					\
		"protect off BFC00000 BFC3FFFF;"			\
		"erase BFC00000 BFC3FFFF;"				\
		"cp.b 80400000 BFC00000 $(filesize)\0"			\
	"update_kernel=run load_kernel;"				\
		"erase BFC60000 BFD5FFFF;"				\
		"cp.b 80400000 BFC60000 $(filesize)\0"			\
	"initenv=erase bfc40000 bfc5ffff\0"				\
	""
/*#define CONFIG_BOOTCOMMAND	"run flash_local" 
#define CONFIG_BOOTCOMMAND	"run netboot"	*/

#define CONFIG_COMMANDS		(CONFIG_CMD_DFL | \
				 CFG_CMD_ASKENV | \
				 CFG_CMD_DHCP	| \
				 CFG_CMD_PING	| \
				 CFG_CMD_PCI	| \
				 CFG_CMD_ELF	)
#include <cmd_confdefs.h>

/*
 * Miscellaneous configurable options
 */
#define CFG_LONGHELP				/* undef to save memory	     */
#define CFG_PROMPT		"> "		/* Monitor Command Prompt    */
#define CFG_CBSIZE		256		/* Console I/O Buffer Size   */
#define CFG_PBSIZE (CFG_CBSIZE+sizeof(CFG_PROMPT)+16)  /* Print Buffer Size */
#define CFG_MAXARGS		16		/* max number of command args*/

#define CFG_MALLOC_LEN		128*1024

#define CFG_BOOTPARAMS_LEN	128*1024

#define CFG_HZ				1526		

#define CFG_SDRAM_BASE		0x80000000
#define CFG_MAMR_8COL		0x07070707
#define CFG_MAMR_9COL		0x17171717

#define CFG_LOAD_ADDR		0x80400000	/* default load address */

#define CFG_MEMTEST_START	0x80000000
#define CFG_MEMTEST_END		0x80F00000	/*16M Memory test first */
#define CFG_INIT_SP_OFFSET	0xb91f7ffc

/*-----------------------------------------------------------------------
 * DDR Configuration
 */

/* -------- VERY IMPORTANT TO SET THESE MACROS RIGHT - DDR RAM CONFIGURATION
   PARAMETERS DEPEND ON THESE MACROS COMPLETELY ---------------------------- */

#define FUSIV_SYSDDR_32MB	0       /* Enable only one out of these */
#define FUSIV_SYSDDR_64MB	0       /* three macros for proper      */
#define FUSIV_SYSDDR_128MB	1       /* DDR memory configuration     */

/*-----------------------------------------------------------------------
 * FLASH and environment organization
 */

/* -------- VERY IMPORTANT TO SET THESE MACROS RIGHT - ENVIRONMENT AND FLASH
   ADDRESS DEPEND ON THESE MACROS COMPLETELY ------------------------------- */

#define FUSIV_FLASH_SIZE_8MB    0       /* Enable only one out of these */
#define FUSIV_FLASH_SIZE_16MB   0       /* three macros for valid       */
#define FUSIV_FLASH_SIZE_32MB   1       /* flash configuration		*/


/* -------- Following MACROS Set the PCI Clock speed ----------------- */

#if defined(CONFIG_PCI66)
#define FUSIV_PCI_CLK_66MHZ	1       /* Enable only one out of these */
#define FUSIV_PCI_CLK_33MHZ	0       /* Enable only one out of these */
#else
#define FUSIV_PCI_CLK_66MHZ	0       /* Enable only one out of these */
#define FUSIV_PCI_CLK_33MHZ	1       /* Enable only one out of these */
#endif

/* ------------------------------------------------------------------------- */

#define CFG_MAX_FLASH_BANKS	1	/* max number of memory banks */
#define CFG_MAX_FLASH_SECT	(256)	/* max number of sectors on one chip */

#if FUSIV_FLASH_SIZE_8MB
#define PHYS_FLASH_1            0xbf800000 	/* Flash Bank #1 */
#define CFG_MONITOR_BASE        0xbf800000
#define CFG_FLASH_BASE		PHYS_FLASH_1

#elif FUSIV_FLASH_SIZE_16MB
#define PHYS_FLASH_1            0xbf000000 	/* Flash Bank #1 */
#define CFG_MONITOR_BASE        0xbf000000
#define CFG_FLASH_BASE		PHYS_FLASH_1

#elif FUSIV_FLASH_SIZE_32MB
#define PHYS_FLASH_1            0xbf000000 	/* Flash Bank #1 */
#define CFG_MONITOR_BASE        0xbf000000
#define CFG_FLASH_BASE		0xbe000000
#endif

#define PHYS_FLASH_2		/* Flash Bank #2  if we used one */

/* The following #defines are needed to get flash environment right */
#define CFG_MONITOR_LEN		(250 << 10)

#define CFG_FLASH_CFI		1	/* Flash is CFI conformant  */
#define CFG_FLASH_CFI_DRIVER		/* Use common CFI driver        */
#define CFG_FLASH_CFI_AMD_RESET

#define CFG_ENV_IS_IN_FLASH	1

/* Address and size of Primary Environment Sector	*/

#ifdef TOOLCHAINVERSION     	/* Enabled for toolchain version 3.4.3 */

#if FUSIV_FLASH_SIZE_8MB
#define CFG_ENV_ADDR            0xbf806000
#define CFG_ENV_ADDR_REDUND     0xbf804000
#define CFG_ENV_SECT_SIZE       0x2000  /* Total Size of Environment Sector */

#elif FUSIV_FLASH_SIZE_16MB
#define CFG_ENV_ADDR            0xbf060000      //SPANSION
#define CFG_ENV_ADDR_REDUND     0xbf040000      //SPANSION
//#define CFG_ENV_ADDR          0xbf040000      //ST
//#define CFG_ENV_ADDR_REDUND   0xbf030000      //ST
#define CFG_ENV_SECT_SIZE       0x20000 /* Total Size of Environment Sector */

#elif FUSIV_FLASH_SIZE_32MB
#define CFG_ENV_ADDR            0xbf060000      //SPANSION
#define CFG_ENV_ADDR_REDUND     0xbf040000      //SPANSION
#define CFG_ENV_SECT_SIZE       0x20000 /* Total Size of Environment Sector */
#endif

#else				/* Enabled for toolchain version 2.95.3 */

#if FUSIV_FLASH_SIZE_8MB
#define CFG_ENV_ADDR            0xbf804000
#define CFG_ENV_ADDR_REDUND     0xbf806000
#define CFG_ENV_SECT_SIZE       0x2000  /* Total Size of Environment Sector */

#elif FUSIV_FLASH_SIZE_16MB
#define CFG_ENV_ADDR            0xbf040000      //SPANSION
#define CFG_ENV_ADDR_REDUND     0xbf060000      //SPANSION
//#define CFG_ENV_ADDR            0xbf030000    //ST
//#define CFG_ENV_ADDR_REDUND     0xbf040000    //ST
#define CFG_ENV_SECT_SIZE       0x20000  /* Total Size of Environment Sector */

#elif FUSIV_FLASH_SIZE_32MB
#define CFG_ENV_ADDR            0xbf040000      //SPANSION
#define CFG_ENV_ADDR_REDUND     0xbf060000      //SPANSION
#define CFG_ENV_SECT_SIZE       0x20000 /* Total Size of Environment Sector */
#endif

#endif

#define CFG_ENV_SIZE		CFG_ENV_SECT_SIZE
#define CFG_ENV_SIZE_REDUND	CFG_ENV_SIZE

#define CFG_DIRECT_FLASH_TFTP

#define CONFIG_NR_DRAM_BANKS	1

/*-----------------------------------------------------------------------
 * Cache Configuration
 */
#define CFG_DCACHE_SIZE		8*1024
#define CFG_ICACHE_SIZE		16384
#define CFG_CACHELINE_SIZE	32

/*-----------------------------------------------------------------------
 * Serial Configuration
 */
#define CFG_NS16550
#define CFG_NS16550_SERIAL
#define CFG_NS16550_REG_SIZE	 4

#if CONFIG_DDR_200MHZ
#define CFG_NS16550_CLK		 200000000
#else
#define CFG_NS16550_CLK		 166000000
#endif
#define CFG_NS16550_COM1	 0xB9020000

/*-----------------------------------------------------------------------
 * PCI stuff
 */
// #define CONFIG_PCI
#define CONFIG_PCI_PNP
#define CONFIG_NET_MULTI
//#define CONFIG_EEPRO100
//#define CFG_RX_ETH_BUFFER	8	/* use 8 rx buffer on eepro100 */
//#define CONFIG_RTL8139
#endif	/* __CONFIG_H */
