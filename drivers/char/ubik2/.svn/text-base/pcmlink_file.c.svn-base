/*------------------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * fuer Debugzwecke: Datenstrom abgreifen
\*------------------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/autoconf.h>
#include <linux/slab.h>
#include <linux/mm.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <linux/version.h>

#include <linux/cdev.h>
#include <asm/mach_avm.h>

#include "pcmroute.h"
#include "pcmroute_intern.h"
#else /*--- #if defined(__KERNEL__) ---*/
#include <stdio.h>
#include <stdlib.h>
#endif/*--- #if defined(__KERNEL__) ---*/

#if defined(PCMLINK_DUMP)
#if defined(__KERNEL__)
static int pcmlinkfile_open(struct inode *inode, struct file *filp);
static int pcmlinkfile_close(struct inode *inode, struct file *filp);
static ssize_t pcmlinkfile_read(struct file *filp, char *read_buffer, size_t max_read_length, loff_t *read_pos);

#define DEB_INFO(a...) avm_DebugPrintf(a)
#define DEB_ERR(a...) avm_DebugPrintf(a)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct file_operations pcmlinkfile_fops = {
    owner:   THIS_MODULE,
    open:    pcmlinkfile_open,
    release: pcmlinkfile_close,
    write:   NULL,
    read:    pcmlinkfile_read,
    poll:    NULL,
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _pcmlinkfile {
    unsigned int init;
    spinlock_t lock;
    unsigned int major;
    dev_t        device;
    struct cdev *cdev;
	wait_queue_head_t recvwait;
             unsigned char *buffer;
    volatile unsigned int read;
    volatile unsigned int write;
             unsigned int size;
             unsigned int lost;
} pcmlinkfile;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int pcmlinkfile_init(void) {
    int reason;

    memset((void *)&pcmlinkfile, 0, sizeof(pcmlinkfile));
    DEB_INFO("[pcmlinkfile] register_chrdev_region()\n");
    pcmlinkfile.device = MKDEV(UBIK_MAJOR, 0);
    reason = register_chrdev_region(pcmlinkfile.device, 1, "c55xavm");
    if(reason) {
        DEB_ERR("[pcmlinkfile] register_chrdev_region failed: reason %d!\n", reason);
        return -ERESTARTSYS;
    }
	pcmlinkfile.cdev = cdev_alloc();
	if (!pcmlinkfile.cdev) {
        unregister_chrdev_region(pcmlinkfile.device, 1);
        DEB_ERR("[pcmlinkfile] cdev_alloc failed!\n");
        return -ERESTARTSYS;
    }
    spin_lock_init(&pcmlinkfile.lock);
    init_waitqueue_head(&pcmlinkfile.recvwait);

	pcmlinkfile.cdev->owner = pcmlinkfile_fops.owner;
	pcmlinkfile.cdev->ops = &pcmlinkfile_fops;
	kobject_set_name(&(pcmlinkfile.cdev->kobj), "c55xavm");
		
    pcmlinkfile.size = 5 * 64 * 1024;
    pcmlinkfile.buffer = vmalloc(pcmlinkfile.size);
    if(pcmlinkfile.buffer == NULL) {
        DEB_ERR("[pcmlinkfile] Could not allocate debug buffer space!\n");
        return -ENOMEM;
    }
    DEB_INFO("[pcmlinkfile] major %d (success)\n", MAJOR(pcmlinkfile.device));

	if(cdev_add(pcmlinkfile.cdev, pcmlinkfile.device, 1)) {
        kobject_put(&pcmlinkfile.cdev->kobj);
        unregister_chrdev_region(pcmlinkfile.device, 1);
        DEB_ERR("[pcmlinkfile] cdev_add failed!\n");
        return -ERESTARTSYS;
    }
    pcmlinkfile.init = 1;
    return 0;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
void pcmlinkfile_exit(void) {
    if(pcmlinkfile.init == 0) {
        return;
    }
    pcmlinkfile.init = 0;
    DEB_INFO("[pcmlinkfile] unregister_chrdev(%u)\n", MAJOR(pcmlinkfile.device));
    cdev_del(pcmlinkfile.cdev);
    unregister_chrdev_region(pcmlinkfile.device, 1);
    if(pcmlinkfile.buffer != NULL)
        vfree(pcmlinkfile.buffer);
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int pcmlinkfile_open(struct inode *inode __attribute__((unused)), struct file *filp __attribute__((unused))) {
    DEB_INFO("[pcmlinkfile]: pcmlinkfile_open:\n");
    return 0;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int pcmlinkfile_close(struct inode *inode __attribute__((unused)), struct file *filp __attribute__((unused))) {
    DEB_INFO("[pcmlinkfile]: pcmlinkfile_close:\n");
    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t pcmlinkfile_read(struct file *filp, char *read_buffer, size_t max_read_length, loff_t *read_pos) {
    unsigned int copy_length = 0;
    unsigned int local_read, local_write;

    for( ;; ) {
        if(pcmlinkfile.read == pcmlinkfile.write) {
            if (filp->f_flags & O_NONBLOCK) {
               return -EAGAIN;
            }
            interruptible_sleep_on(&pcmlinkfile.recvwait);
            if (signal_pending(current)) {
               return -ERESTARTNOHAND;
            }
            continue;
        }
        local_read  = pcmlinkfile.read;
        local_write = pcmlinkfile.write;
        if(local_read < local_write) {
            copy_length = local_write - local_read;
        } else {
            copy_length = pcmlinkfile.size - local_read;
        }
        if(copy_length > max_read_length) {
            copy_length = max_read_length;
        }
        if(copy_to_user(read_buffer, pcmlinkfile.buffer + local_read, copy_length)) {
            DEB_ERR("[pcmlinkfile]: copy_to_user failed (read_pos %llu / copy length %u)\n", *read_pos, copy_length);
            return -EFAULT;
        }
        if(local_read + copy_length >= pcmlinkfile.size)
            pcmlinkfile.read = 0;
        else
            pcmlinkfile.read = local_read + copy_length;
        break;
    }
    *read_pos += copy_length;
    return copy_length;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcmlinkfile_getdata(unsigned char *buffer, unsigned int length, unsigned int align) {
    unsigned int local_read, local_write, split;
    unsigned long flags;

    if(align == 0) {
        align = 1;
    }
    if((buffer == NULL) || (length < align)) {
        return;
    }
    spin_lock_irqsave(&pcmlinkfile.lock, flags);
    local_write = pcmlinkfile.write & ~(align-1);
    local_read  = pcmlinkfile.read;

    if(local_write >= local_read) {
        /*--- oberhalb vom read_idx Bereich kopieren ---*/
        split = min(pcmlinkfile.size - align - local_write, length);
        memcpy(pcmlinkfile.buffer + local_write, buffer, split);
        local_write += split;
        length      -= split;
        if(length) {
            if(local_read == 0) {
                if(pcmlinkfile.lost == 0) {
                    pcmlinkfile.lost = 1;
                    printk("<LOST0>");
                }
                pcmlinkfile.write = local_write;
                spin_unlock_irqrestore(&pcmlinkfile.lock, flags);
                return;
            }
            local_write = 0;
            buffer     += split;
        }
        pcmlinkfile.lost = 0;
    }
    if(length) {
        /*--- unterhalb vom read_idx Bereich kopieren ---*/
        split = min(local_read - align - local_write, length);
        memcpy(pcmlinkfile.buffer + local_write, buffer, split);
        local_write += split;
        if(length > split) {
            if(pcmlinkfile.lost == 0) {
                pcmlinkfile.lost = 1;
                printk("<LOST1>");
            }
        } else {
            pcmlinkfile.lost = 0;
        }
    }
    pcmlinkfile.write = local_write;
    wake_up_interruptible(&pcmlinkfile.recvwait);
    spin_unlock_irqrestore(&pcmlinkfile.lock, flags);
}
#endif/*--- #if defined(__KERNEL__) ---*/

#define SEPERATE_STR " \t\r\n,;"

#if defined(__KERNEL__)
#define FPOS(fp) fp->f_pos
#define FREAD(buf, size, fp) fp->f_op->read(fp, buf, size, &fp->f_pos)
#else/*--- #if defined(__KERNEL__) ---*/
#define FPOS(fp) (unsigned long long)ftell(fp)
#define FREAD(buf, size, fp) fread(buf, 1, size, fp)
#endif/*--- #else ---*//*--- #if defined(__KERNEL__) ---*/

/*--------------------------------------------------------------------------------*\
 * ref: Handle fuer sample_parsed
 * fp_startpos: Pointer auf fp_startpos
 * smp_blksize: max. Blocksize fuer die Callback
 * type: 0 bin 1 txt 
 * sample_parsed: Callback
 * ret: gelesene Anzahl der Samples
\*--------------------------------------------------------------------------------*/
int pcmlink_sampleload(void *ref, char *file, unsigned int smp_blksize, unsigned int *fp_startpos, unsigned int type, int (*sample_parsed)(void *ref, short *buf, unsigned smp_cnt))
{
    unsigned char c, smp_idx = 0;
    char smp_str[7];
    unsigned char *pbuf;
    int cnt = 0, buf_idx = 0;
    enum {smp_collect_sign, smp_search_seperator, smp_final } txt_state = smp_collect_sign;
#if defined(__KERNEL__)
    struct file *fp;
    mm_segment_t oldfs;

    fp = filp_open(file, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        DEB_ERR(KERN_ERR "[sample_load] failed: could not open file '%s'\n", file);
        return 0;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (fp->f_op->read == NULL) {
        DEB_ERR(KERN_ERR "[sample_load] failed: could not read file '%s'\n", file);
        filp_close(fp, NULL);
        return 0;
    }
    pbuf = kmalloc(smp_blksize * sizeof(short), GFP_KERNEL);
    if(pbuf == NULL) {
        DEB_ERR(KERN_ERR "[sample_load] failed: allocation of %d\n", smp_blksize * sizeof(short));
        return 0;
    }
    /* Disable parameter checking */
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    fp->f_pos = fp_startpos ? *fp_startpos : 0;
#else/*--- #if defined(__KERNEL__) ---*/
#define DEB_ERR  printf
#define KERN_ERR 
    FILE *fp;

    pbuf = malloc(smp_blksize * sizeof(short));
    if(pbuf == NULL) {
        printf("[sample_load]: malloc failed %d\n", smp_blksize);
        return 0;
    }
    /*--- printf("[sample_load]: open file '%s' type=%d\n", file, type); ---*/
    fp = fopen(file, "rb");
    if(fp == NULL) {
        free(pbuf);
        printf("[sample_load] failed: could not open file '%s'\n", file);
        return 0;
    }
    if(fp_startpos) fseek(fp, *fp_startpos, SEEK_SET);
#endif/*--- #if defined(__KERNEL__) ---*/

    for(;;) {
        unsigned int len;
        if(type == 0) {
            len = FREAD(pbuf, smp_blksize * sizeof(short), fp);
            if(len == 0) {
                break;
            }
            if(sample_parsed) {
                if(sample_parsed(ref, (short *)pbuf, len / sizeof(short))){
                    if(fp_startpos == NULL) {
                            DEB_ERR(KERN_ERR"Can't write sample filepos = %llu\n", FPOS(fp));
                    }
                    break;
                }
            }
            cnt += len / sizeof(short);
        } else {
            int val;
            if(FREAD(&c, sizeof(c), fp) == 0){
                /*--- DEB_ERR(KERN_ERR"eof= %d\n", txt_state); ---*/
                txt_state = smp_final;
            }
            /*--- DEB_ERR(KERN_ERR"state= %d '%c' %d\n", txt_state, c, smp_idx); ---*/
            switch(txt_state) {
                case smp_collect_sign:
                    if(((c >= '0') && (c <= '9')) || ((smp_idx == 0) && ((c == '+') || (c == '-'))) ){
                        if(smp_idx > sizeof(smp_str) - 1) {
                            smp_str[6] = 0;
                            DEB_ERR(KERN_ERR"error on parse txt (value greater 16 bit): %s%c\n", smp_str, c);
                            smp_idx   = 0;
                            txt_state = smp_search_seperator;
                            break;
                        }
                        smp_str[smp_idx++] = c;
                        break;
                    }
                    /*--- kein break; ---*/
                 case smp_final:    
                    if(smp_idx) {
                        smp_str[smp_idx] = 0;
                        if(!((smp_idx == 1) && ((c == '+') || (c == '-')))) {
                            smp_idx = 0;
                            sscanf(smp_str, "%d", &val);
                            /*--- DEB_ERR(KERN_ERR"parsed: %d idx=%d %d\n", val, buf_idx, smp_blksize); ---*/
                            if(buf_idx >= smp_blksize * sizeof(short)) {
                                if(sample_parsed) {
                                    if(sample_parsed(ref, (short *)pbuf, buf_idx / sizeof(short))){
                                        if(fp_startpos == NULL) DEB_ERR(KERN_ERR"Can't write sample filepos = %llu\n", FPOS(fp));
                                        txt_state =  smp_final;
                                        break;
                                    }
                                }
                                cnt += buf_idx / sizeof(short);
                                buf_idx = 0;
                            }
                            pbuf[buf_idx++] = val & 0xFF;
                            pbuf[buf_idx++] = val >> 8;
                        }
                        smp_idx   = 0;
                    }
                    if(txt_state == smp_final) {
                        break;
                    }
                    txt_state = smp_search_seperator;
                    /*--- kein break; ---*/
                case smp_search_seperator: {
                    char *p = SEPERATE_STR;
                    int found = 0;
                    while(*p) {
                        if(c == *p++) { found = 1; break;}
                    }
                    if(found) {
                        txt_state = smp_collect_sign;
                    }
                    break;
                }
            }
            if(txt_state == smp_final) {
                break;
            }
        }
    }
    if(buf_idx) {
        if(sample_parsed) {
            if(sample_parsed(ref, (short *)pbuf, buf_idx / sizeof(short))){
                if(fp_startpos == NULL) DEB_ERR(KERN_ERR"Can't write sample filepos = %llu\n", FPOS(fp));
            } else {
                cnt += buf_idx / sizeof(short);
            }
        }
    }
    if(fp_startpos) {
        *fp_startpos = FPOS(fp);
    }
#if defined(__KERNEL__)
    set_fs(oldfs);
    filp_close(fp, NULL);
    kfree(pbuf);
#else/*--- #if defined(__KERNEL__) ---*/
    fclose(fp);
    free(pbuf);
#endif/*--- #else ---*//*--- #if defined(__KERNEL__) ---*/
    return cnt;
}
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
