/*
 * This file contains glue for Atheros ath spi flash interface
 * Primitives are ath_spi_*
 * mtd flash implements are ath_flash_*
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/semaphore.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/partitions.h>
#include <asm/delay.h>
#include <asm/io.h>
#include <asm/div64.h>

#include <atheros.h>
#include "ath_flash.h"
/* 
 * By wuzhiqin, 2013-1-31
 */
#if 1
#include <linux/fs.h>  
#include <linux/reboot.h>
#include <asm/delay.h>

#define MAX_MTD_SIZE 0x800000

int	flash_major =  200;

#define FLASH_SECTOR_SIZE 0x10000
#define FLASH_MAX_RW_SIZE FLASH_SECTOR_SIZE

#define FLASH_IOCTL_READ		(0x01)
#define FLASH_IOCTL_WRITE		(0x02)
#define FLASH_IOCTL_GET_UID		(0x03)
#define FLASH_IOCTL_GET_UID_LEN	(0x04)
#define FLASH_IOCTL_GET_ID		(0x05)

#define FLASH_DEVNAME			"flash0"

enum op_status {
    OUT_OF_SCOPE=10,
	GET_UID_ERROR,
};

struct flash_opt {
    unsigned int    *src;
    unsigned int    *dest;
    unsigned int    bytes;
    unsigned int    start_addr;
    unsigned int    end_addr;
    enum op_status  result;
};

#endif

/* this is passed in as a boot parameter by bootloader */
extern int __ath_flash_size;

/*
 * statics
 */
static void ath_spi_write_enable(void);
static void ath_spi_poll(void);
#if !defined(ATH_SST_FLASH)
static void ath_spi_write_page(uint32_t addr, uint8_t * data, int len);
#endif
static void ath_spi_sector_erase(uint32_t addr);

static const char *part_probes[] __initdata = { "cmdlinepart", "RedBoot", NULL };

static DECLARE_MUTEX(ath_flash_sem);

/* GLOBAL FUNCTIONS */
void
ath_flash_spi_down(void)
{
	down(&ath_flash_sem);
}

void
ath_flash_spi_up(void)
{
	up(&ath_flash_sem);
}

EXPORT_SYMBOL(ath_flash_spi_down);
EXPORT_SYMBOL(ath_flash_spi_up);

#define ATH_FLASH_SIZE_2MB          (2*1024*1024)
#define ATH_FLASH_SIZE_4MB          (4*1024*1024)
#define ATH_FLASH_SIZE_8MB          (8*1024*1024)
#define ATH_FLASH_SECTOR_SIZE_64KB  (64*1024)
#define ATH_FLASH_PG_SIZE_256B       256
#define ATH_FLASH_NAME               "ath-nor0"
/*
 * bank geometry
 */
typedef struct ath_flash_geom {
	uint32_t size;
	uint32_t sector_size;
	uint32_t nsectors;
	uint32_t pgsize;
} ath_flash_geom_t;

ath_flash_geom_t flash_geom_tbl[ATH_FLASH_MAX_BANKS] = {
	{
		.size		= ATH_FLASH_SIZE_8MB,
		.sector_size	= ATH_FLASH_SECTOR_SIZE_64KB,
		.pgsize		= ATH_FLASH_PG_SIZE_256B
	}
};

static int
ath_flash_probe(void)
{
	return 0;
}

#if defined(ATH_SST_FLASH)
void
ath_spi_flash_unblock(void)
{
	ath_spi_write_enable();
	ath_spi_bit_banger(ATH_SPI_CMD_WRITE_SR);
	ath_spi_bit_banger(0x0);
	ath_spi_go();
	ath_spi_poll();
}
#endif

static int
ath_flash_erase(struct mtd_info *mtd, struct erase_info *instr)
{
	int nsect, s_curr, s_last;
	uint64_t  res;

	if (instr->addr + instr->len > mtd->size)
		return (-EINVAL);

	ath_flash_spi_down();

	res = instr->len;
	do_div(res, mtd->erasesize);
	nsect = res;

	if (((uint32_t)instr->len) % mtd->erasesize)
		nsect ++;

	res = instr->addr;
	do_div(res,mtd->erasesize);
	s_curr = res;

	s_last  = s_curr + nsect;

	do {
		ath_spi_sector_erase(s_curr * ATH_SPI_SECTOR_SIZE);
	} while (++s_curr < s_last);

	ath_spi_done();

	ath_flash_spi_up();

	if (instr->callback) {
		instr->state |= MTD_ERASE_DONE;
		instr->callback(instr);
	}

	return 0;
}

static int
ath_flash_read(struct mtd_info *mtd, loff_t from, size_t len,
		  size_t *retlen, u_char *buf)
{
/* Modified by wuzhiqin, 2013-1-31 */
#if 0
	uint32_t addr = from | 0x9f000000;
#else
	uint32_t addr = from | 0xbf000000;
#endif

	if (!len)
		return (0);
	if (from + len > mtd->size)
		return (-EINVAL);

	ath_flash_spi_down();

	memcpy(buf, (uint8_t *)(addr), len);
	*retlen = len;

	ath_flash_spi_up();

	return 0;
}

#if defined(ATH_SST_FLASH)
static int
ath_flash_write(struct mtd_info *mtd, loff_t dst, size_t len,
		   size_t * retlen, const u_char * src)
{
	uint32_t val;

	//printk("write len: %lu dst: 0x%x src: %p\n", len, dst, src);

	*retlen = len;

	for (; len; len--, dst++, src++) {
		ath_spi_write_enable();	// dont move this above 'for'
		ath_spi_bit_banger(ATH_SPI_CMD_PAGE_PROG);
		ath_spi_send_addr(dst);

		val = *src & 0xff;
		ath_spi_bit_banger(val);

		ath_spi_go();
		ath_spi_poll();
	}
	/*
	 * Disable the Function Select
	 * Without this we can't re-read the written data
	 */
	ath_reg_wr(ATH_SPI_FS, 0);

	if (len) {
		*retlen -= len;
		return -EIO;
	}
	return 0;
}
#else
static int
ath_flash_write(struct mtd_info *mtd, loff_t to, size_t len,
		   size_t *retlen, const u_char *buf)
{
	int total = 0, len_this_lp, bytes_this_page;
	uint32_t addr = 0;
	u_char *mem;

	ath_flash_spi_down();

	while (total < len) {
		mem = (u_char *) (buf + total);
		addr = to + total;
		bytes_this_page =
		    ATH_SPI_PAGE_SIZE - (addr % ATH_SPI_PAGE_SIZE);
		len_this_lp = min(((int)len - total), bytes_this_page);

		ath_spi_write_page(addr, mem, len_this_lp);
		total += len_this_lp;
	}

	ath_spi_done();

	ath_flash_spi_up();

	*retlen = len;
	return 0;
}
#endif

/*
 * By wuzhiqin, 2013-1-31
 */
#if 1

#define BCM6318_FW_RESET_IO 19

extern void ath_gpio_config_output(int gpio);
extern void ath_gpio_out_val(int gpio, int val);
extern void setResetBtnCallback(void *callback);

/* 
 * brief Flash struct	
 */
typedef struct
{
	unsigned long bootOffset;	
	unsigned long kernelOffset;
	unsigned long signOffset;
	unsigned long macAddrOffset;
	unsigned long pinOffset;
	unsigned long configOffset;
	unsigned long radioOffset;
}CMM_FLASH_STRUCT;

static u_char buf[FLASH_MAX_RW_SIZE] = {0};

/* 
 * brief For 8M flash	
 */
static CMM_FLASH_STRUCT flashStruct =
{
	0x000000,	/* boot loader 	*/
	0x020000,	/* kernel		*/
	0xFDE000,	/* signature 	*/
	0xFDF100,	/* mac address	*/
	0xFDF200,	/* WPS Pin		*/
	0xFC0000,	/* config		*/
	0xFF0000	/* radio		*/
};


int spiflash_ioctl_read(u_char *buf, u32 from, u32 len)
{
	uint32_t addr = from | 0xbf000000;

	if (!len)
		return (0);
	if (from + len > flash_geom_tbl[0].size)
		return (-EINVAL);

	ath_flash_spi_down();

	memcpy(buf, (uint8_t *)(addr), len);

	ath_flash_spi_up();

	return 0;
}

int spiflash_ioctl_write(u_char *buf, u32 to, u32 len)
{
	int total = 0, len_this_lp, bytes_this_page;
	uint32_t addr = 0;
	u_char *mem;

	printk("Write flash to %x, len is %x\n", to, len);

	if (to + len > flash_geom_tbl[0].size)
		return (-EINVAL);

	ath_flash_spi_down();

	while (total < len) {
		mem = (u_char *) (buf + total);
		addr = to + total;
		bytes_this_page =
		    ATH_SPI_PAGE_SIZE - (addr % ATH_SPI_PAGE_SIZE);
		len_this_lp = min(((int)len - total), bytes_this_page);

		ath_spi_write_page(addr, mem, len_this_lp);
		total += len_this_lp;
	}

	ath_spi_done();

	ath_flash_spi_up();

	return 0;

}

int spiflash_ioctl_erase(u32 to, u32 len)
{
	unsigned int addr_start, addr_end;

	addr_start	= to & 0xFFFF0000;			/* first sector addr to erase */
	addr_end	= (to + len) & 0xFFFF0000;	/* last sector addr to erase */

	printk("Erase from %x with %x bytes ", to, len);

	if (to + len > flash_geom_tbl[0].size)
		return (-EINVAL);

	ath_flash_spi_down();

	do {
		ath_spi_sector_erase(addr_start);
		addr_start += ATH_SPI_SECTOR_SIZE;
		printk(".");
	} while (addr_start < addr_end);
	printk("\n");

	ath_spi_done();

	ath_flash_spi_up();

	return 0;

}

int spi_flash_erase_config(void)
{
	unsigned char buf[0x100];

	spiflash_ioctl_erase(flashStruct.configOffset, 0x100);
	spiflash_ioctl_write(buf, flashStruct.configOffset, 0x100);
	ath_gpio_config_output(BCM6318_FW_RESET_IO);
	ath_gpio_out_val(BCM6318_FW_RESET_IO, 0);
	udelay(1000000);
	machine_restart(NULL);
	
	return 0;
}

int flash_ioctl (struct inode *inode, struct file *filp,
                     unsigned int cmd, unsigned long arg)
{
    struct flash_opt *opt=(struct flash_opt *)arg;
	int need_reboot = 0;

	if ((0x0 == (u32)opt->dest) || (0x20000 == (u32)opt->dest))
	{
		need_reboot = 1;
	}

    switch(cmd) 
    {
    case FLASH_IOCTL_READ:
		if(spiflash_ioctl_read(buf, (u32)opt->src, opt->bytes) < 0) {
	    	opt->result=OUT_OF_SCOPE;
		}
		copy_to_user((u_char *)opt->dest, buf, opt->bytes);
		break;
		
    case FLASH_IOCTL_WRITE:
	{
		int count, sector_num; 	
		unsigned int addr, len;
		unsigned char *usr_buf;	

		spiflash_ioctl_erase((u32)opt->dest, opt->bytes);

		sector_num = opt->bytes >> 16;
		len = opt->bytes;

		addr = (u32)opt->dest & 0xFFFF0000;					/* first sector addr to erase */
		usr_buf = (unsigned char *)opt->src;

		for (count = 0; count < sector_num; count++)
		{
			copy_from_user(buf, usr_buf, FLASH_MAX_RW_SIZE);
			spiflash_ioctl_write(buf, addr, FLASH_MAX_RW_SIZE);

			addr += FLASH_MAX_RW_SIZE;
			usr_buf += FLASH_MAX_RW_SIZE;
			len -= FLASH_MAX_RW_SIZE;
			udelay(20);
		}

		if (len)
		{
			copy_from_user(buf, usr_buf, len);
			spiflash_ioctl_write(buf, addr, len);
		}

		/* reboot system after update firmware in kernel
		 * added by yangxv, 2009.05.14 
		 */
		if (need_reboot)
			machine_restart(NULL);
		/* end added */
		break;
    }	
	
	case FLASH_IOCTL_GET_UID:
		printk("NULL FLASH_IOCTL_GET_UID opt\n");
		break;
	
	case FLASH_IOCTL_GET_UID_LEN:
		printk("NULL FLASH_IOCTL_GET_UID_LEN opt\n");
		break;
	
	case FLASH_IOCTL_GET_ID:
		printk("NULL FLASH_IOCTL_GET_ID opt\n");
		break;
	
    default:
		printk("flash0:Not support opt\n");
		break;
    }

    return 0;

}

struct file_operations flash_fops = {
    ioctl:      flash_ioctl,
};
#endif

/*
 * sets up flash_info and returns size of FLASH (bytes)
 */
static int __init ath_flash_init(void)
{
	int i, np;
	ath_flash_geom_t *geom;
	struct mtd_info *mtd;
	struct mtd_partition *mtd_parts;
	uint8_t index;
	int result = 0;

	init_MUTEX(&ath_flash_sem);

#if !(defined(CONFIG_MACH_AR934x) || defined(CONFIG_MACH_QCA955x))
#if defined(ATH_SST_FLASH)
	ath_reg_wr_nf(ATH_SPI_CLOCK, 0x3);
	ath_spi_flash_unblock();
	ath_reg_wr(ATH_SPI_FS, 0);
#else
	ath_reg_wr_nf(ATH_SPI_CLOCK, 0x43);
#endif
#endif
	for (i = 0; i < ATH_FLASH_MAX_BANKS; i++) {

		index = ath_flash_probe();
		geom = &flash_geom_tbl[index];

		/* set flash size to value from bootloader if it passed valid value */
		/* otherwise use the default 4MB.                                   */
		if (__ath_flash_size >= 4 && __ath_flash_size <= 16)
			geom->size = __ath_flash_size * 1024 * 1024;

		mtd = kmalloc(sizeof(struct mtd_info), GFP_KERNEL);
		if (!mtd) {
			printk("Cant allocate mtd stuff\n");
			return -1;
		}
		memset(mtd, 0, sizeof(struct mtd_info));

		mtd->name		= ATH_FLASH_NAME;
		mtd->type		= MTD_NORFLASH;
		mtd->flags		= MTD_CAP_NORFLASH | MTD_WRITEABLE;
		mtd->size		= geom->size;
		mtd->erasesize		= geom->sector_size;
		mtd->numeraseregions	= 0;
		mtd->eraseregions	= NULL;
		mtd->owner		= THIS_MODULE;
		mtd->erase		= ath_flash_erase;
		mtd->read		= ath_flash_read;
		mtd->write		= ath_flash_write;
		mtd->writesize		= 1;

		np = parse_mtd_partitions(mtd, part_probes, &mtd_parts, 0);
		if (np > 0) {
			add_mtd_partitions(mtd, mtd_parts, np);
		} else {
			printk("No partitions found on flash bank %d\n", i);
		}
	}

/* 
 * By wuzhiqin, 2013-1-31
 */
#if 1
	if (register_chrdev(flash_major, FLASH_DEVNAME, &flash_fops) < 0)
	{
		printk("flash: can't get major %d\n",flash_major);
	}

	if (flash_major == 0) {
		flash_major = result; /* dynamic */
	}
#endif

/* 
 * By wuzhiqin, 2013-1-31
 */
#if 1
	setResetBtnCallback(spi_flash_erase_config);
#endif

	return 0;
}

static void __exit ath_flash_exit(void)
{
	/*
	 * nothing to do
	 */
/* 
 * By wuzhiqin, 2013-1-31
 */
#if 1
	unregister_chrdev(flash_major, FLASH_DEVNAME);
#endif
}

/*
 * Primitives to implement flash operations
 */
static void
ath_spi_write_enable()
{
	ath_reg_wr_nf(ATH_SPI_FS, 1);
	ath_reg_wr_nf(ATH_SPI_WRITE, ATH_SPI_CS_DIS);
	ath_spi_bit_banger(ATH_SPI_CMD_WREN);
	ath_spi_go();
}

static void
ath_spi_poll()
{
	int rd;

	do {
		ath_reg_wr_nf(ATH_SPI_WRITE, ATH_SPI_CS_DIS);
		ath_spi_bit_banger(ATH_SPI_CMD_RD_STATUS);
		ath_spi_delay_8();
		rd = (ath_reg_rd(ATH_SPI_RD_STATUS) & 1);
	} while (rd);
}

static void
ath_spi_write_page(uint32_t addr, uint8_t *data, int len)
{
	int i;
	uint8_t ch;

	ath_spi_write_enable();
	ath_spi_bit_banger(ATH_SPI_CMD_PAGE_PROG);
	ath_spi_send_addr(addr);

	for (i = 0; i < len; i++) {
		ch = *(data + i);
		ath_spi_bit_banger(ch);
	}

	ath_spi_go();
	ath_spi_poll();
}

static void
ath_spi_sector_erase(uint32_t addr)
{
	ath_spi_write_enable();
	ath_spi_bit_banger(ATH_SPI_CMD_SECTOR_ERASE);
	ath_spi_send_addr(addr);
	ath_spi_go();
#if 0
	/*
	 * Do not touch the GPIO's unnecessarily. Might conflict
	 * with customer's settings.
	 */
	display(0x7d);
#endif
	ath_spi_poll();
}

module_init(ath_flash_init);
module_exit(ath_flash_exit);
