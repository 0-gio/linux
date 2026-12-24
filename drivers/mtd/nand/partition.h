#include <linux/mtd/mtd.h>
#include <linux/mtd/nand.h>
#include <linux/mtd/partitions.h>

#define RECONFIG_PARTITION_SIZE 1

#ifdef CONFIG_LINKSYS_FLASH_MAP //sc add
#define MTD_BOOT_PART_SIZE	0x80000
#define MTD_CONFIG_PART_SIZE	0x40000
#define MTD_FACTORY_PART_SIZE	0x40000
#else
#define MTD_BOOT_PART_SIZE  0x80000
#define MTD_CONFIG_PART_SIZE    0x20000
#define MTD_FACTORY_PART_SIZE   0x20000

extern unsigned int  CFG_BLOCKSIZE;
#define LARGE_MTD_BOOT_PART_SIZE       (CFG_BLOCKSIZE<<2)
#define LARGE_MTD_CONFIG_PART_SIZE     (CFG_BLOCKSIZE<<2)
#define LARGE_MTD_FACTORY_PART_SIZE    (CFG_BLOCKSIZE<<1)
#endif

#ifdef CONFIG_RT2880_ROOTFS_IN_FLASH
#define MTD_ROOTFS_RESERVED_BLOCK	0x80000  // (CFG_BLOCKSIZE<<2)
#endif

#include "../maps/ralink-flash.h"

/*=======================================================================*/
/* NAND PARTITION Mapping                                                  */
/*=======================================================================*/
#ifdef CONFIG_LINKSYS_FLASH_MAP //sc add
#define MTD_S_ENV_PART_SIZE	0x40000
#define MTD_DEV_INFO_PART_SIZE	0x40000
#define MTD_KERN_PART_OFFSET	0x180000
#define MTD_KERN2_PART_OFFSET	0x2980000
#define MTD_SYSDIAG_PART_SIZE	0x100000
#define MTD_SYSCFG_PART_SIZE	0x2d80000
#undef MTD_KERN_PART_SIZE
#undef MTD_ROOTFS_PART_SIZE
#define MTD_KERN_PART_SIZE	0x400000
#define MTD_ROOTFS_PART_SIZE 	0x2400000
#define MTD_ROOTFS_PARTITION_NO	7
static struct mtd_partition g_pasStatic_Partition[] = {
	{
                name:           "ALL",
                size:           MTDPART_SIZ_FULL,
                offset:         0,
        },
	/* Put your own partition definitions here */
        {
                name:           "boot",
                size:           MTD_BOOT_PART_SIZE,
                offset:         0,
        }, {
                name:           "u_env",
                size:           MTD_CONFIG_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
                name:           "Factory",
                size:           MTD_FACTORY_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
                name:           "s_env",
                size:           MTD_S_ENV_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
                name:           "devinfo",
                size:           MTD_DEV_INFO_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
#ifdef	CONFIG_RT2880_ROOTFS_IN_FLASH
                name:           "kernel",
#else //CONFIG_RT2880_ROOTFS_IN_RAM
                name:           "Kernel",
#endif
                size:           MTD_KERN_PART_SIZE + MTD_ROOTFS_PART_SIZE,
                offset:         MTDPART_OFS_APPEND,
        }, {
                name:           "rootfs",
                size:		MTD_ROOTFS_PART_SIZE,
                offset:         MTD_KERN_PART_OFFSET + MTD_KERN_PART_SIZE,
        }, {
                name:           "alt_kernel",
                size:           MTD_KERN_PART_SIZE + MTD_ROOTFS_PART_SIZE,
                offset:         MTDPART_OFS_APPEND,
        }, {
                name:           "alt_rootfs",
                size:		MTD_ROOTFS_PART_SIZE,
                offset:         MTD_KERN2_PART_OFFSET + MTD_KERN_PART_SIZE,
        }, {
                name:           "sysdiag",
                size:           MTD_SYSDIAG_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
                name:           "syscfg",
                //size:           MTD_SYSCFG_PART_SIZE,
                size:           MTDPART_SIZ_FULL,
                offset:         MTDPART_OFS_APPEND
        }
};
#else
#if defined(CONFIG_SUPPORT_OPENWRT)
static struct mtd_partition g_pasStatic_Partition[] = {
	{
	        name:           "ALL",
	        size:           MTDPART_SIZ_FULL,
	        offset:         0,
	},
	/* Put your own partition definitions here */
	{
	        name:           "Bootloader",
	        size:           MTD_BOOT_PART_SIZE,
	        offset:         0,
	}, {
	        name:           "Config",
	        size:           MTD_CONFIG_PART_SIZE,
	        offset:         MTDPART_OFS_APPEND
	}, {
	        name:           "Factory",
	        size:           MTD_FACTORY_PART_SIZE,
	        offset:         MTDPART_OFS_APPEND
	}, {
	        name:           "firmware",
	        size:           MTDPART_SIZ_FULL,
	        offset:         0x140000,
	},
};
#else /* CONFIG_SUPPORT_OPENWRT */
//#ifdef CONFIG_MTD_PARTITIONS
static struct mtd_partition g_pasStatic_Partition[] = {
	{
                name:           "ALL",
                size:           MTDPART_SIZ_FULL,
                offset:         0,
        },
        /* Put your own partition definitions here */
        {
                name:           "Bootloader",
                size:           MTD_BOOT_PART_SIZE,
                offset:         0,
        }, {
                name:           "Config",
                size:           MTD_CONFIG_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
        }, {
                name:           "Factory",
                size:           MTD_FACTORY_PART_SIZE,
                offset:         MTDPART_OFS_APPEND
#ifdef CONFIG_RT2880_ROOTFS_IN_FLASH
        }, {
                name:           "Kernel",
                size:           MTD_KERN_PART_SIZE,
                offset:         MTDPART_OFS_APPEND,
        }, {
                name:           "RootFS",
                size:           MTD_ROOTFS_PART_SIZE,
                offset:         MTDPART_OFS_APPEND,
        }, {
                name:           "RootFS_reserved",
                size:           MTD_ROOTFS_RESERVED_BLOCK,
                offset:         MTDPART_OFS_APPEND,
#ifdef CONFIG_ROOTFS_IN_FLASH_NO_PADDING
        }, {
                name:           "Kernel_RootFS",
                size:           MTD_KERN_PART_SIZE + MTD_ROOTFS_PART_SIZE,
                offset:         MTD_BOOT_PART_SIZE + MTD_CONFIG_PART_SIZE + MTD_FACTORY_PART_SIZE,
#endif
#else //CONFIG_RT2880_ROOTFS_IN_RAM
        }, {
                name:           "Kernel",
                size:           MTD_KERN_PART_SIZE,
                offset:         MTDPART_OFS_APPEND,
#endif
#ifdef CONFIG_DUAL_IMAGE
        }, {
                name:           "Kernel2",
                size:           MTD_KERN2_PART_SIZE,
                offset:         MTD_KERN2_PART_OFFSET,
#ifdef CONFIG_RT2880_ROOTFS_IN_FLASH
        }, {
                name:           "RootFS2",
                size:           MTD_ROOTFS2_PART_SIZE,
                offset:         MTD_ROOTFS2_PART_OFFSET,
#endif
#endif
        }

};

#endif /* CONFIG_SUPPORT_OPENWRT */
#endif /* CONFIG_LINKSYS_FLASH_MAP */
#define NUM_PARTITIONS ARRAY_SIZE(g_pasStatic_Partition)
extern int part_num;	// = NUM_PARTITIONS;
//#endif
#undef RECONFIG_PARTITION_SIZE

