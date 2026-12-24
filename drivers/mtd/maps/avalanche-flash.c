/*
 * $Id: avalanche-flash.c,v 1.1.1.1.6.1 2003/09/03 18:13:29 jaa Exp $
 *
 * Normal mappings of chips in physical memory
 */

#include <linux/module.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <asm/io.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/map.h>
#include <linux/config.h>
#include <linux/mtd/partitions.h>
#include <asm/avalanche/avalanche_map.h>

#define WINDOW_ADDR CONFIG_MTD_AVALANCHE_START
#define WINDOW_SIZE CONFIG_MTD_AVALANCHE_LEN
#define BUSWIDTH CONFIG_MTD_AVALANCHE_BUSWIDTH

#define AVALANCHE_FLASH2_START           0x1d000000


#if defined CONFIG_MIPS_TNETV1050SDB
#define NUM_OF_MTD_DEVICES  2
#else
#define NUM_OF_MTD_DEVICES  1
#endif

/* avalanche__partition_info gives details on the logical partitions that splits
 * the flash device into. If the size if zero we use up to the end of
 * the device. */
#define MAX_NUM_PARTITIONS  CONFIG_MTD_AVALANCHE_PARTITIONS


#include <asm/mips-boards/prom.h>

struct avalanche_chip_info
{
    char *name;
    int addr;
    int size;
    int buswidth;
};

struct avalanche_mtd
{
    struct avalanche_chip_info *avalanche_chip_info;
    struct mtd_partition avalanche_partition_info[MAX_NUM_PARTITIONS + 1];
    struct mtd_info *avalanche_mtd_info; 
    struct map_info avalanche_map;
    int num_of_partitions;
};


extern char *prom_getenv(char *name);

static int create_mtd_partitions(void);
static void __exit avalanche_mtd_cleanup(void);
	



struct avalanche_chip_info avalanche_chip_info[NUM_OF_MTD_DEVICES] = {   
                                                                       { "Physically mapped flash:0",WINDOW_ADDR, WINDOW_SIZE, BUSWIDTH },
#if defined CONFIG_MIPS_TNETV1050SDB
                                                                       { "Physically mapped flash:1",AVALANCHE_FLASH2_START, WINDOW_SIZE, BUSWIDTH },
#endif
                                                                     };                                                                  



struct avalanche_mtd avalanche_mtd[NUM_OF_MTD_DEVICES];


int avalanche_mtd_ready=0;

__u8 avalanche_read8(struct map_info *map, unsigned long ofs)
{
	return __raw_readb(map->map_priv_1 + ofs);
}

__u16 avalanche_read16(struct map_info *map, unsigned long ofs)
{
	return __raw_readw(map->map_priv_1 + ofs);
}

__u32 avalanche_read32(struct map_info *map, unsigned long ofs)
{
	return __raw_readl(map->map_priv_1 + ofs);
}

void avalanche_copy_from(struct map_info *map, void *to, unsigned long from, ssize_t len)
{
	memcpy_fromio(to, map->map_priv_1 + from, len);
}

void avalanche_write8(struct map_info *map, __u8 d, unsigned long adr)
{
	__raw_writeb(d, map->map_priv_1 + adr);
	mb();
}

void avalanche_write16(struct map_info *map, __u16 d, unsigned long adr)
{
	__raw_writew(d, map->map_priv_1 + adr);
	mb();
}

void avalanche_write32(struct map_info *map, __u32 d, unsigned long adr)
{
	__raw_writel(d, map->map_priv_1 + adr);
	mb();
}

void avalanche_copy_to(struct map_info *map, unsigned long to, const void *from, ssize_t len)
{
	memcpy_toio(map->map_priv_1 + to, from, len);
}


int avalanche_flash_init(struct avalanche_mtd *dev)
{
	struct avalanche_chip_info *chip_info = dev->avalanche_chip_info;
	struct map_info * avalanche_map = &dev->avalanche_map;
	struct mtd_info * avalanche_mtd_info;

    char *flash_size_str = prom_getenv("flashsize");
    if(flash_size_str) {
        int flashsize = simple_strtol(flash_size_str, NULL, 0);
        switch(flashsize) {
            case 2 * (1 << 20):
            case 4 * (1 << 20):
            case 8 * (1 << 20):
                chip_info->size = flashsize;
                printk(KERN_NOTICE "resize flash to 0x%x Bytes\n",(unsigned int) chip_info->size);
                break;
            default:
                break;
        }
    }
        
    avalanche_map->name = chip_info->name;
    avalanche_map->size = chip_info->size;
    avalanche_map->buswidth = chip_info->buswidth;
    avalanche_map->read8 = avalanche_read8;
    avalanche_map->read16 = avalanche_read16;
    avalanche_map->read32 = avalanche_read32;
    avalanche_map->copy_from = avalanche_copy_from;
    avalanche_map->write8 = avalanche_write8;
    avalanche_map->write16 = avalanche_write16;
    avalanche_map->write32 = avalanche_write32;
    avalanche_map->copy_to = avalanche_copy_to;

    printk(KERN_NOTICE "avalanche flash device: 0x%x at 0x%x.\n", (unsigned int)chip_info->size, (unsigned int)chip_info->addr);
	avalanche_map->map_priv_1 = (unsigned long)ioremap_nocache(chip_info->addr, chip_info->size);

	if (!avalanche_map->map_priv_1) {
		printk("Failed to ioremap\n");
		return -EIO;
	}

	avalanche_mtd_info = do_map_probe("cfi_probe", avalanche_map);
	if (!avalanche_mtd_info)
	{
		printk("registering mtd failed\n");
		return -ENXIO;
	}

	dev->avalanche_mtd_info = avalanche_mtd_info;	
	avalanche_mtd_info->module = THIS_MODULE;
	

#if 0
	if (!(num_of_partitions = create_mtd_partitions(dev)));
		add_mtd_device(avalanche_mtd_info);
	else		
		add_mtd_partitions(avalanche_mtd_info, dev->avalanche_partition_info, num_of_partitions);

#endif	
	return 0;	
}


int __init avalanche_mtd_init(void)
{      
	int i;
	
	for(i=0;i <NUM_OF_MTD_DEVICES; i++)
	{
		int ret;

		avalanche_mtd[i].avalanche_chip_info = &avalanche_chip_info[i];
		ret = avalanche_flash_init(avalanche_mtd + i);	
		
		if(ret !=0)
			printk("failed initializing  flash dev %d\n",i);

	}

	create_mtd_partitions(); 
	/* Avalanche flash is initialized */
	avalanche_mtd_ready=1;

	return 0;
}


static char *strdup(char *str)
{
	int n = strlen(str)+1;
	char *s = kmalloc(n, GFP_KERNEL);
	if (!s) return NULL;
	return strcpy(s, str);
}

static int avalanche_check_mtd(struct avalanche_mtd *dev, unsigned int flash_base, unsigned int flash_end)
{
	int window_start = dev->avalanche_chip_info->addr;
    int window_size = dev->avalanche_chip_info->size;

	flash_base = (unsigned int)virt_to_bus((char *)flash_base);	
	flash_end = (unsigned int)virt_to_bus((char *)flash_end);

#if 0	
	printk("flash base = %x, flash_end = %x, window_start = %x, window_end = %x\n",flash_base,flash_end,window_start,window_size);
#endif

	if( (flash_base >= window_start && flash_base <= (window_start + window_size) )  &&
		 (flash_end >= window_start && flash_end <= (window_start + window_size)) )
        		return 1;

	return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void avalanche_add_partition(char * env_name, char * flash_base, char * flash_end)
{
	
	int i = 0;
	int found =0;
	int mtd_partition;
	int offset;
	int size;
		
	struct avalanche_mtd *dev =NULL;	
    struct mtd_partition *avalanche_partition_info;
    struct avalanche_chip_info *avalanche_chip_info;
 	struct mtd_info *avalanche_mtd_info;

	for(i = 0; i< NUM_OF_MTD_DEVICES; i++)
	{
		dev = &avalanche_mtd[i];
		if( !avalanche_check_mtd(dev,(unsigned int)flash_base, (unsigned int)flash_end))
		{
			continue;
		}
		found = 1;
		break;
	}
                        
 	if(!found)
		return;

    avalanche_partition_info = dev->avalanche_partition_info;
    avalanche_chip_info      = dev->avalanche_chip_info;
	avalanche_mtd_info       = dev->avalanche_mtd_info;

	offset = virt_to_bus(flash_base) - avalanche_chip_info->addr;
	size = flash_end - flash_base;
	
	printk("Found a %s image (0x%x), with size (0x%x).\n",env_name, offset, size);

	/* Setup the partition info. We duplicate the env_name for the partiton name */
	mtd_partition = dev->num_of_partitions;
	avalanche_partition_info[mtd_partition].name = strdup(env_name);
	avalanche_partition_info[mtd_partition].offset = offset;
	avalanche_partition_info[mtd_partition].size = size;
	avalanche_partition_info[mtd_partition].mask_flags = 0;
	add_mtd_partitions(avalanche_mtd_info, &avalanche_partition_info[mtd_partition], 1);
	dev->num_of_partitions++;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int create_mtd_partitions(void) {
	unsigned char *flash_base;
	unsigned char *flash_end;
    unsigned char *filesystem_end = NULL;
	char *env_ptr;
	char *base_ptr;
	char *end_ptr;
    int num_of_partitions = 0;
    int hidden_root = 0;
    static unsigned char *hidden_squashfs_base = NULL, *hidden_squashfs_end = NULL;
    static unsigned char *hidden_root_base = NULL, *hidden_root_end = NULL;
    char	env_name[20];
	unsigned int _MAX_NUM_PARTITIONS = MAX_NUM_PARTITIONS;
    extern unsigned int mtd_root_minor;

    /*--------------------------------------------------------------------------------------*\
     * one more mtd if 16 MByte flash used
    \*--------------------------------------------------------------------------------------*/
    end_ptr = prom_getenv("flashsize");
    if(end_ptr) {
        if(simple_strtol(end_ptr, NULL, 0) >= 0x01000000) {
	        _MAX_NUM_PARTITIONS++;
        }
    }
	
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
	do {
        /*----------------------------------------------------------------------------------*\
        \*----------------------------------------------------------------------------------*/
        sprintf(env_name, "mtd%1u", num_of_partitions);
        printk("Looking for mtd device :%s:\n", env_name);
        env_ptr = prom_getenv(env_name);
        if(env_ptr == NULL) {
            /* No more partitions to find */
            break;
        }

        /* Extract the start and stop addresses of the partition */
        base_ptr = strtok(env_ptr, ",");
        end_ptr = strtok(NULL, ",");
        if ((base_ptr == NULL) || (end_ptr == NULL)) {	
            printk("ERROR: Invalid %s='%s' start(%s),end(%s).\n", 
                env_name,
                env_ptr,
                (base_ptr == NULL)  ? "(null)" : base_ptr,
                (end_ptr == NULL) ? "(null)" : end_ptr);
            break;
        }

        flash_base = (unsigned char*) simple_strtol(base_ptr, NULL, 0);
        flash_end = (unsigned char*) simple_strtol(end_ptr, NULL, 0);
        if((!flash_base) || (!flash_end)) {
            printk("ERROR: Invalid %s='%s' start(0x%x),end(0x%x).\n", env_name, env_ptr, flash_base, flash_end);
            break;
        }

        /*----------------------------------------------------------------------------------*\
         * sonderbehandlung für filesystem lose version
        \*----------------------------------------------------------------------------------*/
        if(num_of_partitions == 0) {
            if(flash_base == flash_end) {
                hidden_root = 1;
                num_of_partitions++;
                printk("NOTICE: empty mtd0 segment found, assume hidden root\n");
                continue;
            }
            filesystem_end=flash_end;
            if(*(unsigned int *)flash_base == SQUASHFS_MAGIC) {
                mtd_root_minor = 0;  /*--- this is root ---*/
            }
        }
        /*----------------------------------------------------------------------------------*\
         * sonderbehandlung für kernel
        \*----------------------------------------------------------------------------------*/
        if(num_of_partitions == 1) {
            unsigned char *search;

            /*--- im Kernel Image nach Squashfs Image suchen ---*/
            printk("locking for hidden SquashFs image (0x%x - 0x%x)\n",
                    flash_base, flash_end);
            for(search = flash_base; (unsigned int)search < (unsigned int)flash_end ; search += 256) {
                unsigned int *i = (unsigned int *)((((unsigned int)search) & 0x1FFFFFFF) | 0xA0000000);
                if(*i == SQUASHFS_MAGIC) {
                    printk("hidden SquashFs image found at 0x%x\n", i);
                    break;
                }
            }
            if((unsigned int)search < (unsigned int)flash_end) {
                hidden_squashfs_end  = flash_end;
                /*--- flash_end            = search; ---*/
                hidden_squashfs_base = search;
                printk("add to memory config: hidden squashfs 0x%x-0x%x\n", hidden_squashfs_base, hidden_squashfs_end);
            } else {
                printk("[NOTICE]: no hidden SquashFs image found\n");
            }
        }
                
        if(hidden_root) {
            /*--- (hidden) root partition, let hidden be /dev/mtdblock/0 ---*/
            printk("NOTICE: create root segment mtd0, for hidden root\n");
            avalanche_add_partition("mtd0", hidden_squashfs_base, hidden_squashfs_end);
            /*--- __printk("avalanche_add_partition: %s: 0x%x - 0x%x\n", env_name, hidden_squashfs_base, hidden_squashfs_end); ---*/
            hidden_squashfs_base = hidden_squashfs_end = 0;
            mtd_root_minor = 0;  /*--- this is root ---*/
        }
        avalanche_add_partition(env_name, flash_base, flash_end);
        /*--- __printk("avalanche_add_partition: %s: 0x%x - 0x%x\n", env_name, flash_base, flash_end); ---*/
        num_of_partitions++;
	} while (num_of_partitions < _MAX_NUM_PARTITIONS - 1);

    if(hidden_squashfs_base && hidden_squashfs_end) {
        if(!hidden_root) {
            sprintf(env_name, "mtd%1u", num_of_partitions);
            avalanche_add_partition(env_name, hidden_squashfs_base, hidden_squashfs_end);
            /*--- __printk("avalanche_add_partition: %s: 0x%x - 0x%x\n", env_name, hidden_squashfs_base, hidden_squashfs_end); ---*/
        }
        num_of_partitions++;
        if(!hidden_root) {
            sprintf(env_name, "mtd%1u", num_of_partitions);
            avalanche_add_partition(env_name, hidden_squashfs_base, filesystem_end);
            /*--- __printk("avalanche_add_partition: %s: 0x%x - 0x%x\n", env_name, hidden_squashfs_base, filesystem_end); ---*/
            num_of_partitions++;
            if(mtd_root_minor == (unsigned int)-1)
                mtd_root_minor = 6;  /*--- this is root ---*/
        }
    }

	return num_of_partitions;
}

static void __exit avalanche_mtd_cleanup(void)
{
	int i;

	avalanche_mtd_ready=0;
	for(i=0;i <NUM_OF_MTD_DEVICES; i++)
	{
		struct mtd_info *avalanche_mtd_info = avalanche_mtd[i].avalanche_mtd_info;		
		struct map_info *avalanche_map = &avalanche_mtd[i].avalanche_map;		

		if (avalanche_mtd_info) {
			del_mtd_partitions(avalanche_mtd_info);
			del_mtd_device(avalanche_mtd_info);
			map_destroy(avalanche_mtd_info);
		}

		if (avalanche_map->map_priv_1) {
			iounmap((void *)avalanche_map->map_priv_1);
			avalanche_map->map_priv_1 = 0;
		}
	}
}

module_init(avalanche_mtd_init);
module_exit(avalanche_mtd_cleanup);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Avalanche CFI map driver");
