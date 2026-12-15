/******************************************************************************
**
** FILE NAME    : ifxmips_pmu.c
** PROJECT      : IFX UEIP
** MODULES      : PMU
**
** DATE         : 28 May 2009
** AUTHOR       : Lei Chuanhua
** DESCRIPTION  : IFX Power Management Unit driver
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 28 May 2009  Lei Chuanhua    The first UEIP release
*******************************************************************************/
/*!
  \defgroup IFX_PMU_FUNCTIONS External APIs
  \ingroup IFX_PMU
  \brief IFX PMU driver external functions
*/

/*!
  \defgroup IFX_PMU_OS OS APIs
  \ingroup IFX_PMU
  \brief IFX PMU driver OS interface functions
*/

/*!
  \defgroup IFX_PMU_INTERNAL Internal functions
  \ingroup IFX_PMU
  \brief IFX PMU driver internal functions
*/

/*!
  \file ifxmips_pmu.c
  \ingroup IFX_PMU
  \brief PMU driver source file
*/
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include "ifxmips_pmu.h"

//#define IFX_PMU_DBG

#if defined(IFX_PMU_DBG)
#define IFX_PMU_PRINT(format, arg...)   \
    printk("%s: " format, __func__, ##arg)
#define INLINE 
#else
#define IFX_PMU_PRINT(format, arg...)   \
    do {} while(0)
#define INLINE inline
#endif

#define IFX_PMU_VER_MAJOR          1
#define IFX_PMU_VER_MID            0
#define IFX_PMU_VER_MINOR          5
#define IFX_PMU_NAME          "ifx_pmu"

#define IFX_PMU_MAX_COUNTER   1000000

static ifx_pmu_dev_t g_pmu_dev;
static struct proc_dir_entry *ifx_pmu_proc;
static DEFINE_SPINLOCK(ifx_pmu_lock);

/**
 * \fn     int ifx_pmu_set(int module, int enable)
 *
 * \brief  This function is used to enable/dislabe every individual module
 *
 * \param  module  module id defined in ifx_pmu.h
 * \param  enable  enable<1>/disable <0> the specified module.
 *
 * \return -EINVAL  invalid module or the module not used. This is for cross
 *                  platform sanity check
 * \return -1       Failed to enable or disable the specified module during 
 *                  IFX_PMU_MAX_COUNTER
 * \return 0       Successfull enable/disable the module
 * \ingroup IFX_PMU_FUNCTIONS
 */
int 
ifx_pmu_set(int module, int enable)
{
    unsigned long flags;
    int regidx; /* Register index in array */
    int regbit; /* Bit index in respective register */
    u32 cr = 0;
    int counter = IFX_PMU_MAX_COUNTER;

    if (!g_ifx_pmu.module[module].used) {
        return -EINVAL;
    }

    if (module < IFX_PMU_MODULE_ID_IDX_MIN || module > IFX_PMU_MODULE_ID_IDX_MAX) {
        return -EINVAL;
    }
        
    regidx  = module >> 5;  /* Equal to module/32 */
    regbit = module & 0x1F; /* Equal to module%32 */
        
    cr = IFX_REG_R32(g_ifx_pmu.pmu_pwdcr[regidx]);
 
    if(enable) {
        cr &= ~(1 << regbit);
    }
    else {   
        cr |= (1 << regbit);
    }
 
    IFX_REG_W32(cr, g_ifx_pmu.pmu_pwdcr[regidx]);
    
    IFX_PMU_PRINT("PMU_PWDCR%d = 0x%08x module %d regid %d regbit %d\n",
        regidx, cr, module, regidx, regbit);

    /* Make sure it is enabled/disabled */
    if (enable) {
        if (g_ifx_pmu.module[module].refcnt == 0) {
            IFX_PMU_PRINT("Actual enabling..........\n");
            while ( --counter ){
                /* Zero means enable */
                if (!((IFX_REG_R32(g_ifx_pmu.pmu_sr[regidx])) & (1 << regbit))){
                    break;
                }
            }
        }
        spin_lock_irqsave(&ifx_pmu_lock, flags);
        g_ifx_pmu.module[module].refcnt++;
        spin_unlock_irqrestore(&ifx_pmu_lock, flags);
        
        IFX_PMU_PRINT("Module %s has been activated %d times before\n", 
            g_ifx_pmu.module[module].name, g_ifx_pmu.module[module].refcnt);
              
    }
    else {
        if (g_ifx_pmu.module[module].refcnt > 0) {
            spin_lock_irqsave(&ifx_pmu_lock, flags);        
            g_ifx_pmu.module[module].refcnt--;
            spin_unlock_irqrestore(&ifx_pmu_lock, flags);

            IFX_PMU_PRINT("Module %s still is being used %d times\n", 
                g_ifx_pmu.module[module].name, g_ifx_pmu.module[module].refcnt);
        }
        
        /* Nobody is using. So we can disable it */
        if (g_ifx_pmu.module[module].refcnt == 0) {
            IFX_PMU_PRINT("Actual disabling..........\n");
            while ( --counter ){
                /* One means disable */
                if (((IFX_REG_R32(g_ifx_pmu.pmu_sr[regidx])) & (1 << regbit))){
                    break;
                }
            }
        }
    }
    if (counter == 0) {
        printk(KERN_ERR "%s: failed to %s module %s!\n", 
            __func__, enable ? "activate" : "disactivate", g_ifx_pmu.module[module].name);
        return -1;
    }
    
    if (g_ifx_pmu.module[module].refcnt == 0) {    
        IFX_PMU_PRINT("Module %s %s!!!\n", 
            g_ifx_pmu.module[module].name, enable ? "activated" : "disactivated"); 
    }
    return 0;
}
EXPORT_SYMBOL(ifx_pmu_set);

/** 
 * \fn int  ifx_pmu_open(struct inode *inode, struct file *filp)
 * 
 * \param   inode Inode of device or 0/1 for calls from kernel mode 
 * \param   filp  File pointer of device 
 * \return  0     OK 
 * \ingroup IFX_PMU_OS 
 */
static INLINE int 
ifx_pmu_open(struct inode *inode, struct file *filp)
{
    return 0;
}

/** 
 * \fn int  ifx_pmu_release(struct inode *inode, struct file *filp)
 * \param   inode Inode of device or 0 or 1 for calls from kernel mode
 * \param   filp  File pointer of device 
 * \return  0     OK 
 * \ingroup IFX_PMU_OS
 */
static INLINE  int 
ifx_pmu_release(struct inode *inode, struct file *filp)
{
    return 0;
}

/** 
 * \fn static int ifx_pmu_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg)
 *
 * \brief PMU IOCTL
 * \param   inode        Inode of device  
 * \param   filp         File structure of device 
 * \param   cmd          IOCTL command  
 * \param   arg          Argument for some IOCTL commands 
 * \return  -EINVAL      Invalid IOCTL command
 * \return  -EACCES      Wrong access rights
 * \return  -ENOIOCTLCMD  No Ioctl command
 * \return  -EFAULT      Failed to get user data
 * \ingroup IFX_PMU_OS
 */
static int  
ifx_pmu_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg)
{
    int en = 0;
    int module = IFX_PMU_MODULE_ID_IDX_MIN;

    IFX_PMU_PRINT("cmd=0x%x\n", cmd);

    /* Magic number */
    if ( _IOC_TYPE(cmd) != IFX_PMU_IOC_MAGIC ) {
        return -EINVAL;;
    }

    /* Access rights */
    if ( ((_IOC_DIR(cmd) & _IOC_WRITE) && !access_ok(VERIFY_READ, arg, _IOC_SIZE(cmd)))
        || ((_IOC_DIR (cmd) & _IOC_READ) && !access_ok(VERIFY_WRITE, arg, _IOC_SIZE(cmd)))){
        return -EACCES;
    }

    module = _IOC_NR(cmd);
    if (module < IFX_PMU_MODULE_ID_IDX_MIN || module > IFX_PMU_MODULE_ID_IDX_MAX) {
        printk(KERN_ERR "%s Module id %d out of range <%d ~ %d>\n", 
            __func__, module, IFX_PMU_MODULE_ID_IDX_MIN, IFX_PMU_MODULE_ID_IDX_MAX);
        return -ENOIOCTLCMD;
    }
    else {
        if (__get_user(en, (int*)arg)) {
            return -EFAULT;
        }
        ifx_pmu_set(module, en);
        return 0;        
    }
}

static struct file_operations ifx_pmu_fops = {
    .owner     = THIS_MODULE,
    .open      = ifx_pmu_open,
    .release   = ifx_pmu_release,
    .ioctl     = ifx_pmu_ioctl,
};

/**
 * \fn static inline int ifx_pmu_drv_ver(char *buf)
 * \brief Display PMU driver version after initilazation succeeds
 * 
 * \param buf  version string buffer 
 * \return number of bytes will be printed
 * \ingroup IFX_PMU_INTERNAL 
 */
static inline int 
ifx_pmu_drv_ver(char *buf)
{
    return ifx_drv_ver(buf, "PMU", IFX_PMU_VER_MAJOR, IFX_PMU_VER_MID, IFX_PMU_VER_MINOR);
}

/**
 * \fn static inline int ifx_pmu_proc_version(char *buf, char **start, off_t offset, int count, int *eof, void *data)
 *
 * \brief  This function is used read the proc entries used by PMU.
 *         Here, the proc entry is used to read version number
 *
 * \param  buf    Proc buffer
 * \param  start  start of the proc entry
 * \param  offset if set to zero, do not proceed to print proc data
 * \param  count  Maximum proc print size
 * \param  eof    end of the proc entry
 * \param  data   unused
 *
 * \return len    Lenght of data in buffer            
 *
 * \ingroup IFX_PMU_INTERNAL
 */
static inline int 
ifx_pmu_proc_version(char *buf, char **start, off_t offset, int count, int *eof, void *data)
{
    int len = 0;

    /* No sanity check cos length is smaller than one page */
    len += ifx_pmu_drv_ver(buf + len);
    *eof = 1;
    return len;    
} 

/**
 * \fn static int ifx_pmu_proc_read(char *buf, char **start, off_t offset, int count, int *eof, void *data)
 *
 * \brief  This function is used read the proc entries used by PMU.
 *         Here, the proc entry is used to register status and module
 *         reference number.
 *
 * \param  buf    Proc buffer
 * \param  start  start of the proc entry
 * \param  offset if set to zero, do not proceed to print proc data
 * \param  count  Maximum proc print size
 * \param  eof    end of the proc entry
 * \param  data   unused
 *
 * \return Lenght of data in buffer            
 *
 * \ingroup IFX_PMU_INTERNAL
 */
static int 
ifx_pmu_proc_read(char *buf, char **start, off_t offset, int count, int *eof, void *data)
{
    int i;
    int len = 0;
    int reg_num = 0;

    reg_num = (IFX_PMU_MAX_MODULE >> 5) + (IFX_PMU_MAX_MODULE & 0x1F) > 0 ? 1 : 0;
    len += sprintf(buf + len, "PMU Register Dump\n");
    for (i = 0; i < reg_num; i++) {     
        len += sprintf(buf + len, "PMU_PWDCR%d(%p) : 0x%08x\n", 
                   i, g_ifx_pmu.pmu_pwdcr[i], IFX_REG_R32(g_ifx_pmu.pmu_pwdcr[i]));
        len += sprintf(buf + len, "PMU_SR%d(%p)    : 0x%08x\n", 
                   i, g_ifx_pmu.pmu_sr[i], IFX_REG_R32(g_ifx_pmu.pmu_sr[i]));
    }
    len += sprintf(buf + len,"Max module number %d\n", IFX_PMU_MAX_MODULE);
    for (i = 0; i < IFX_PMU_MAX_MODULE; i++) {
        len += sprintf(buf + len, "Module %-2d %-12s refcnt %-4d\n",
            i, g_ifx_pmu.module[i].name, g_ifx_pmu.module[i].refcnt);
    }
    
    *eof = 1;
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int ifx_pmu_proc_write(struct file *file, const char __user *buffer, unsigned long count, void *data) {
    int i;
    char *modul, *p;
    p = strchr(buffer, ' ');
    if(p == NULL) {
        printk(KERN_ERR "[%s] use: Modulname Value (0-9)\n", __FUNCTION__);
        return count;
    }
    modul = buffer;
    while(*p == ' ') *p++ = '\0';
    
    for (i = 0; i < IFX_PMU_MAX_MODULE; i++) {
        if(!strcmp(buffer, modul)) {
            int value;
            if((*p < '0') || (*p > '9')) {
                printk(KERN_ERR "[%s] use: Modulname Value (0-9)  [illegal value %p]\n", __FUNCTION__, p);
            }
            value = *p - '0';
            if(value)
                *(volatile unsigned int *)g_ifx_pmu.pmu_pwdcr[0] |= (1 << i);
            else
                *(volatile unsigned int *)g_ifx_pmu.pmu_pwdcr[0] &= ~(1 << i);
            return count;
        }
    }
    printk(KERN_ERR "[%s] use: Modulname Value (0-9)  [illegal module %s]\n", __FUNCTION__, modul);
    return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void 
ifx_pmu_proc_create(void)
{
    struct proc_dir_entry *pmu_proc_entry;
    ifx_pmu_proc = proc_mkdir("driver/ifx_pmu", NULL);

    create_proc_read_entry("version",
                            0,
                            ifx_pmu_proc,
                            ifx_pmu_proc_version,
                            NULL);

    pmu_proc_entry = create_proc_read_entry("pmu",
                            0,
                            ifx_pmu_proc,
                            ifx_pmu_proc_read,
                            NULL);

    pmu_proc_entry->write_proc = ifx_pmu_proc_write;
}

static void 
ifx_pmu_proc_delete(void)
{
    remove_proc_entry("version", ifx_pmu_proc);

    remove_proc_entry("pmu", ifx_pmu_proc);

    remove_proc_entry("driver/ifx_pmu", NULL);
}

/**
 * \fn  static int __init ifx_pmu_init(void)
 *
 * \brief  This is module initialisation function for PMU
 *
 * \return =0  OK
 * \return <0  error number
 *
 * \ingroup IFX_PMU_OS
 */
static int __init 
ifx_pmu_init(void)
{
    int result;
    char ver_str[128] = {0};

    memset(&g_pmu_dev, 0, sizeof(ifx_pmu_dev_t));

    strcpy(g_pmu_dev.name, IFX_PMU_NAME);
    g_pmu_dev.minor = 0;

    result = register_chrdev(0, g_pmu_dev.name, &ifx_pmu_fops);
    if (result > 0) {
        g_pmu_dev.major = result;
    }
    else {
        printk("%s failed to register\n", __func__);
        return result;
    }
    printk(KERN_INFO "%s: Major %d\n",  __func__, result);
    
    ifx_pmu_drv_ver(ver_str);
    printk(KERN_INFO "%s", ver_str);
    ifx_pmu_proc_create();
    return 0;
}

/**
 * \fn static void __exit ifx_pmu_exit(void)
 *
 * \brief  This is module exit function for PMU
 *
 * \return None           
 *
 * \ingroup IFX_PMU_OS
 */
static void __exit 
ifx_pmu_exit(void)
{
    unregister_chrdev(g_pmu_dev.major, g_pmu_dev.name);
    ifx_pmu_proc_delete();
}

module_init(ifx_pmu_init);
module_exit(ifx_pmu_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LeiChuanhua <Chuanhua.lei@infineon.com>");
MODULE_DESCRIPTION("IFX Power Management Unit Clock Gating Driver");
MODULE_SUPPORTED_DEVICE ("Amazon_SE Danube AR9 VR9 PMU clock gating");

