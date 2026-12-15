/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2007 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
\*------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
/*--- #include <linux/devfs_fs_kernel.h> ---*/
#include <linux/semaphore.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/tffs.h>
#include <linux/zlib.h>
#include <linux/vmalloc.h>
#include <linux/rtc.h>
#if defined(CONFIG_PROC_FS)
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#endif /*--- #if defined(CONFIG_PROC_FS) ---*/
#include "tffs_local.h"

#if defined(CONFIG_MACH_AR934x)
extern int ath_restore_log_from_ram(char *txtbuf, unsigned int txtlen);
extern void ath_inval_log_from_ram(void);
#endif/*--- #if defined(CONFIG_MACH_AR934x) ---*/

unsigned int tffs_spi_mode = 0;

static struct file tffs_panic_file;
static struct inode tffs_panic_inode;
static unsigned int tffs_panic_open_flag;

void tffs_panic_log_open(void) {
    int ret;
    if(tffs_panic_open_flag == 1)
        return;
    memset(&tffs_panic_file, 0, sizeof(tffs_panic_file));
    memset(&tffs_panic_inode, 0, sizeof(tffs_panic_inode));

    tffs_panic_file.f_flags = O_WRONLY;
    tffs_panic_inode.i_rdev = MKDEV(0,CONFIG_TFFS_PANIC_LOG_ID);   /*--- major muss 0 sein fuer Kernel Mode ---*/

    ret = tffs_open(&tffs_panic_inode, &tffs_panic_file);
    if(ret)
        return;
    tffs_panic_open_flag = 1;
}

void tffs_panic_log_write(char *buffer, unsigned int len) {
    static loff_t off;
    if(tffs_panic_open_flag == 0)
        return;

    tffs_write(&tffs_panic_file, buffer, len, &off);
}


void tffs_panic_log_close(void) {
    if(tffs_panic_open_flag == 0)
        return;
    tffs_release(&tffs_panic_inode, &tffs_panic_file);
}

void tffs_panic_log_register_spi(void) {
    tffs_spi_mode = 1;
}

#if defined(CONFIG_PROC_FS)
static int read_once_cr = 0; 

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int tffs_panic_log_read(unsigned char *buf, int buf_len) {
    struct _tffs_open *open_data;
    loff_t offp;
    int ret;
    struct file tffs_file;
    struct inode tffs_inode;
    memset(&tffs_file, 0, sizeof(tffs_file));
    memset(&tffs_inode, 0, sizeof(tffs_inode));

    tffs_file.f_flags = O_RDONLY;
    tffs_inode.i_rdev = MKDEV(MAJOR(tffs.device),CONFIG_TFFS_PANIC_LOG_ID);

    ret = tffs_open(&tffs_inode, &tffs_file);
    if(ret) {
        printk(KERN_ERR"%s tffs_open failed ret=%d\n", __func__, ret);
        return ret;
    }
    open_data = (struct _tffs_open *)tffs_file.private_data;
    open_data->kernel_context = 1;  /*--- readaccess in kernel-context ---*/
    ret = tffs_read(&tffs_file, buf, buf_len, &offp);
    /*--- printk(KERN_INFO"%s tffs_read ret=%d\n", __func__, ret); ---*/
    tffs_release(&tffs_inode, &tffs_file);
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int calc_sum_and_correct(unsigned char *buf, int buf_len) {
    unsigned int i, sum = 0;
    for(i = 0; i < buf_len; i++) {
        if(buf[i] == 0) buf[i] = ' ';   /*--- correct buffer (support null-teminated string) ---*/
        sum += buf[i];
    }
    return sum ^ (buf_len << 16);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *time_to_ascii(char *buf, int len, char *prefix) {
    static char *month[] = { "Jan",  "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    static char *day[]   = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    struct rtc_time tm;
    struct timeval now;
    unsigned int local_time;
    do_gettimeofday(&now);
    /*--- local_time = (u32)(now.tv_sec - (sys_tz.tz_minuteswest * 60)); ---*//*---  tz_minuteswest == 0 ?  ---*/
    local_time = (u32)(now.tv_sec);
    rtc_time_to_tm(local_time, &tm);
    snprintf(buf, len, "%s %s %d %d:%d:%d %d GMT %s", day[tm.tm_wday],  month[tm.tm_mon], tm.tm_mday, 
                                                  tm.tm_hour, tm.tm_min, tm.tm_sec, tm.tm_year + 1900,
                                                  prefix
                                                  );
    return buf;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int paniclog_show(struct seq_file *seq, void *data __attribute__((unused))) {

    /*--- printk(KERN_INFO"%s %p %p\n", __func__, seq->private, data); ---*/
	if(seq->private) {
        seq_printf(seq, "%s", (char *)seq->private);
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int __panicclog_proc_open(struct inode *inode __attribute__((unused)), struct file *file, int *readonce) {
    char crashenv[128];
    char timebuf[128];
    char *timestart;
    int buf_len = (0x1 << 17) - 64; /*--- ReserveTimestamp ---*/
    unsigned int sram_len __attribute__((unused));
    int len = buf_len;
    unsigned int lastpanic_sum = 0, lastpanic_sram_sum = 0, new_sram_sum = 0, new_sum = 0;
    char *buf;
    if(readonce && *readonce) {
        return -ENODATA;
    }
	buf = kmalloc(len, GFP_KERNEL);
    if(buf == NULL) {
		return -ENOMEM;
    }
    len = sizeof(crashenv);
    crashenv[0] = 0;
    if(TFFS_Read(NULL, FLASH_FS_CRASH, crashenv, &len) == 0) {
        sscanf(crashenv, "0x%x,0x%x,0x%x;", &lastpanic_sum, &lastpanic_sram_sum, &read_once_cr);
    }
    timestart = crashenv;
    /*--- Timestamp extrahieren: ---*/
    while(*timestart && *timestart != ';') timestart++;
    if(*timestart == ';') timestart++;

    /*--- printk(KERN_INFO"%s: lastpanic_sum=%x read_once_cr=%x", __func__, lastpanic_sum, read_once_cr); ---*/
    buf[0] = 0;
    if((len = tffs_panic_log_read(buf, buf_len)) > 0) {
        new_sum = calc_sum_and_correct(buf, len);
        /*--- printk(KERN_INFO"%s: new_sum=%x len=%d\n", __func__, new_sum, len); ---*/
        if(new_sum != lastpanic_sum) {
            /*--- new panic-log: clear counter ---*/
            read_once_cr = 0;
            timestart = time_to_ascii(timebuf, sizeof(timebuf), readonce ? "by crash report" : "by support data");
        }
    } else {
        len = 0;
    }
#if defined(CONFIG_MACH_AR934x)
    sram_len = ath_restore_log_from_ram(buf, buf_len);
    if(sram_len) {
        /*--- prefer sram-log---*/
        len = sram_len;
        new_sram_sum = calc_sum_and_correct(buf, len);
        /*--- printk(KERN_INFO"%s: prefer sram-trace len=%d", __func__, sram_len); ---*/
        if(new_sram_sum != lastpanic_sram_sum) {
            struct timeval now;
            /*--- new sram-panic-log: clear counter ---*/
            read_once_cr = 0;
            timestart = time_to_ascii(timebuf, sizeof(timebuf), readonce ? "by crash report" : "by support data");
        }
    }
#endif/*--- #if defined(CONFIG_MACH_AR934x) ---*/
    if(readonce && *readonce) {
        /*--- check if sent ---*/
        kfree(buf);
        return -ENODATA;
    }
    if(readonce) *readonce = 1;
    sprintf(&buf[len], "-----\n(first) sent on: %s\n", timestart);
    snprintf(crashenv, sizeof(crashenv), "0x%x,0x%x,0x%x;%s", new_sum, new_sram_sum, read_once_cr, timestart);
    TFFS_Write(NULL, FLASH_FS_CRASH, crashenv, strlen(crashenv) + 1, 0);

    return single_open(file, paniclog_show, buf);
}
/*--------------------------------------------------------------------------------*\
 * read once crashreport
\*--------------------------------------------------------------------------------*/
static int panicclog_open_cr(struct inode *inode, struct file *file) {
    return __panicclog_proc_open(inode, file, &read_once_cr);
}
/*--------------------------------------------------------------------------------*\
 * supportdata 
 * read every time possible
\*--------------------------------------------------------------------------------*/
static int panicclog_open_sd(struct inode *inode, struct file *file) {
    return __panicclog_proc_open(inode, file, NULL);
}
/*--------------------------------------------------------------------------------*\
 * for crashreport
\*--------------------------------------------------------------------------------*/
static const struct file_operations paniclog_fops_cr = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = panicclog_open_cr,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release_private,  /*--- gibt txtbuf frei ---*/
};
/*--------------------------------------------------------------------------------*\
 * for supportdata 
\*--------------------------------------------------------------------------------*/
static const struct file_operations paniclog_fops_sd = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
   .owner   = THIS_MODULE,
#endif
   .open    = panicclog_open_sd,
   .read    = seq_read,
   .llseek  = seq_lseek,
   .release = seq_release_private,      /*--- gibt txtbuf frei ---*/
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int __init panic_prepare_log_proc(void) {
    proc_create("avm_panic_cr", 0, NULL, &paniclog_fops_cr);
    proc_create("avm_panic_sd", 0, NULL, &paniclog_fops_sd);
    return 0;
}
late_initcall(panic_prepare_log_proc);
#endif/*--- #if defined(CONFIG_PROC_FS) ---*/
