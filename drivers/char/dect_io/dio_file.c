/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
/*--- #include <linux/config.h> ---*/
#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
/*--- #include <linux/devfs_fs_kernel.h> ---*/
#include <linux/fs.h>
#include <linux/semaphore.h>
#include <asm/errno.h>
#include <asm/mach_avm.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/cdev.h>
#include <linux/list.h>
#include <linux/dio_fpapi.h>
#include "dio_debug.h"
#include "dio_const.h"
#include "dio_types.h"
#include "dio_prot.h"
#include "dectuicp.h"

#ifdef min
#undef min
#define min(a,b) (((a) > (b)) ? (b) : (a))
#endif


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- MODULE_DESCRIPTION("AVM Central Event distribution"); ---*/
/*--- MODULE_LICENSE("\n(C) Copyright 2004, AVM\n"); ---*/

static struct _dect_uicp_file dect_uicp_file;

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int dect_uicp_file_open(struct inode *, struct file *);
static int dect_uicp_file_close(struct inode *, struct file *);
static int dect_uicp_file_fasync(int, struct file *, int);
static ssize_t dect_uicp_file_write(struct file *, const char *, size_t , loff_t *);
static ssize_t dect_uicp_file_read(struct file *, char *, size_t , loff_t *);
void dect_uicp_file_cleanup(void);
int dect_uicp_file_ioctl(struct inode *inode, struct file *file, unsigned int cmd, unsigned long args);
static unsigned int dect_uicp_file_poll(struct file *filp, poll_table *wait);
static void dect_uicp_from_dect (unsigned char *buf, unsigned int length);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct semaphore dect_uicp_file_sema;
unsigned int is_open;
LIST_HEAD(dect_uicp_to_api_list);
LIST_HEAD(dect_uicp_conn_list);
unsigned int dect_uicp_conn_cnt;
DECLARE_WAIT_QUEUE_HEAD (dect_uicp_read_wait_queue_head);
char dect_uicp_from_user_buffer[DECT_UICP_FPAPI_MAX_MSG_LENGTH];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct file_operations dect_uicp_file_fops = {
    owner:   THIS_MODULE,
    open:    dect_uicp_file_open,
    release: dect_uicp_file_close,
    read:    dect_uicp_file_read,
    write:   dect_uicp_file_write,
    ioctl:   dect_uicp_file_ioctl,
    fasync:  dect_uicp_file_fasync,
    poll:    dect_uicp_file_poll,
};

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int __init dect_uicp_file_init(void) {

    int reason;
    
    DEB_INFO("[dect_uicp_file_init] init()\n");
    dect_uicp_file.device = MKDEV (AVM_DECT_IO_MAJOR, 0);
    reason = register_chrdev_region(dect_uicp_file.device, 1, DECT_UICP_DEV_NAME);
    if(reason) {
        DEB_ERR("[dect_uicp_file_init] register_chrdev_region failed: reason %d!\n", reason);
        return -ERESTARTSYS;
    }

	dect_uicp_file.cdev = cdev_alloc();
	if (!dect_uicp_file.cdev) {
        unregister_chrdev_region(dect_uicp_file.device, 1);
        DEB_ERR("[dect_uicp_file_init] cdev_alloc failed!\n");
        return -ERESTARTSYS;
    }

	dect_uicp_file.cdev->owner = dect_uicp_file_fops.owner;
	dect_uicp_file.cdev->ops = &dect_uicp_file_fops;
	kobject_set_name(&(dect_uicp_file.cdev->kobj), DECT_UICP_DEV_NAME);
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/

    sema_init(&dect_uicp_file_sema, 1);
    is_open = 0;

	if(cdev_add(dect_uicp_file.cdev, dect_uicp_file.device, 1)) {
        kobject_put(&dect_uicp_file.cdev->kobj);
        unregister_chrdev_region(dect_uicp_file.device, 1);
        DEB_ERR("[dect_uicp_file_init] cdev_add failed!\n");
        return -ERESTARTSYS;
    }
    if (avm_dect_if_init (dect_uicp_from_dect)) {
        DEB_ERR("[dect_uicp_file_init] failed to register at isdn drv!\n");
        return -ERESTARTSYS;
    }
    return 0;
}
module_init(dect_uicp_file_init);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
void __exit dect_uicp_file_cleanup(void) 
{
    DEB_INFO("[%s]: unregister_chrdev(%u)\n", DECT_UICP_DEV_NAME, dect_uicp_file.device);
    avm_dect_if_deinit ();
    cdev_del(dect_uicp_file.cdev); /* Delete char device */
    unregister_chrdev_region(dect_uicp_file.device, 1);
    /* to check: free any threads */
}
module_exit(dect_uicp_file_cleanup);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
void dect_uicp_dump (char *text, unsigned int length, unsigned char *buf)
{
#ifdef undef
  unsigned int j, end;

  printk (KERN_WARNING "%s", text);
  while (length) {
    end = min (16, length);
    for (j=0; j<end; j++) {
      printk (KERN_WARNING "%02X ", *buf++);
    }
    length -= j;
    printk (KERN_WARNING "\n");
  }
#else
  printk (KERN_WARNING "%s%*B\n",
    text, length, buf);
#endif
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int dect_uicp_file_fasync(int fd, struct file *filp, int mode) {
    struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data;
    DEB_INFO("[dect_uicp_file_fasync] dect_uicp_file_fasync:\n");
    return fasync_helper(fd, filp, mode, &(open_data->fasync));
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static unsigned int dect_uicp_file_poll(struct file *filp, poll_table *wait)
{
    /*--- struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data; ---*/
    unsigned int status = 0;

    /*--- DEB_INFO("[poll] wait:\n"); ---*/
	poll_wait (filp, &dect_uicp_read_wait_queue_head, wait);

    status |= POLLOUT | POLLWRNORM;
    if (!list_empty (&dect_uicp_to_api_list)) {
      status |= POLLIN | POLLRDNORM;
    }
    return status;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int dect_uicp_file_open(struct inode *inode, struct file *filp) {
    struct _dect_uicp_file_open_data *open_data;

    /*--- DEB_INFO("dect_uicp_file_open\n"); ---*/

    /*-------------------------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------------------------*/
    if(filp->f_flags & O_APPEND) {
        DEB_ERR("[%s]: dect_uicp_file_open: open O_APPEND not supported\n", "dect_uicp_file");
        return -EFAULT;
    }

    /*-------------------------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------------------------*/
    if(down_interruptible(&dect_uicp_file_sema)) {
        DEB_ERR("down_interruptible() failed\n");
        return -ERESTARTSYS;
    }

    /*-------------------------------------------------------------------------------------------*\
    \*-------------------------------------------------------------------------------------------*/
    open_data = (struct _dect_uicp_file_open_data *)kmalloc(sizeof(struct _dect_uicp_file_open_data), GFP_KERNEL);
    if(!open_data) {
        DEB_ERR("%s: dect_uicp_file_open: open malloc failed\n", "dect_uicp_file");
        up(&dect_uicp_file_sema);
        return -EFAULT;
    }
    memset(open_data, 0, sizeof(*open_data));

    open_data->pf_owner = &(filp->f_owner);
    filp->private_data = (void *)open_data;

    is_open = 1;
    up(&dect_uicp_file_sema);
    /*--- DEB_INFO("[%s]: dect_uicp_file_open: open success flags=0x%x\n", "dect_uicp_file", filp->f_flags); ---*/
    return 0;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static int dect_uicp_file_close(struct inode *inode, struct file *filp) {

    DEB_INFO("[%s]: dect_uicp_file_close:\n", "dect_uicp_file");

    if(down_interruptible(&dect_uicp_file_sema)) {
        DEB_ERR("%s down_interruptible() failed\n", "dect_uicp_file");
        return -ERESTARTSYS;
    }
    /*--- achtung auf ind wartende "befreien" und warten bis alle fertig ---*/

    if (filp->private_data) {
        /*--- struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data; ---*/

        /* to check: do something with the handset? */

        dect_uicp_file_fasync(-1, filp, 0);  /*--- remove this file from asynchonously notified filp ---*/
        kfree(filp->private_data);
        filp->private_data = NULL;
    }
    is_open = 0;
    up(&dect_uicp_file_sema);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void *dect_uicp_manage_kcalloc (size_t size, int flags)
{
  void *buf;

  if ((buf = kmalloc (size, flags))) {
    memset (buf, 0, size);
  }
  return buf;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
dect_uicp_conn_t *dect_uicp_manage_find_connection (dect_uicp_conn_id_t conn_id) 
{
  dect_uicp_conn_t *conn;

  list_for_each_entry (conn, &dect_uicp_conn_list, list) {
    if (conn->conn_id == conn_id) {
      return conn;
    }
  }
  return NULL;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
dect_uicp_conn_t *dect_uicp_manage_add_conn (dect_uicp_conn_id_t conn_id, unsigned char call_class)
{
  dect_uicp_conn_t *conn;

  if ((conn = (dect_uicp_conn_t *)dect_uicp_manage_kcalloc (sizeof (dect_uicp_conn_t), GFP_KERNEL))) {
    conn->conn_id = conn_id;
    conn->call_class = call_class;
    INIT_LIST_HEAD (&conn->list);
    list_add_tail (&conn->list, &dect_uicp_conn_list);
    dect_uicp_conn_cnt++;
  }
  return conn;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dect_uicp_manage_del_conn (dect_uicp_conn_id_t conn_id)
{
  dect_uicp_conn_t *conn;

  if ((conn = dect_uicp_manage_find_connection (conn_id))) {
    /* to check: lock with sema */
    dect_uicp_conn_cnt--;
    list_del (&conn->list);
    kfree (conn);
  }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dect_uicp_prot_handle_connect (unsigned int primitive, unsigned char *params) 
{
  dect_uicp_conn_t *conn;

  if ((primitive == DECT_API_SETUP_ADVANCED_IND) || 
      (primitive == DECT_API_SETUP_ADVANCED_REQ)) {
    unsigned char bConnectionEI = *params++;
    unsigned char bCallClass = *params++;

    if ((conn = dect_uicp_manage_find_connection (bConnectionEI))) {
      DEB_INFO ("[%u]dect_uicp_prot_handle_connect, primitive 0x%x, conn already established\n",
          bConnectionEI, primitive);
    } else if (!dect_uicp_manage_add_conn (bConnectionEI, bCallClass)) {
      DEB_ERR ("[%u]dect_uicp_prot_handle_connect, cant alloc conn\n",
          bConnectionEI);
    } else {
      /* wait for the user mode app to connect */
      DEB_INFO ("[%u]dect_uicp_prot_handle_connect, new conn\n",
          bConnectionEI);
    }
  } else if ((primitive == DECT_API_CONNECT_CFM) || (primitive == DECT_API_CONNECT_IND)) {
    unsigned char bConnectionEI = *params++;

    if ((conn = dect_uicp_manage_find_connection (bConnectionEI))) {
      if (conn->ready) {
        DEB_ERR ("[%u]dect_uicp_prot_handle_connect, conn already ready\n",
            bConnectionEI);
      } else {
        conn->ready = 1;    /* ready for outgoing data traffic */
      }
    } else {
      DEB_ERR ("[%u]dect_uicp_prot_is_connect, no conn\n",
          bConnectionEI);
    }
  }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dect_uicp_prot_handle_disconnect (unsigned int primitive, unsigned char *params) 
{
  dect_uicp_conn_t *conn;

  if ((primitive == DECT_API_RELEASE_REQ) ||
      (primitive == DECT_API_RELEASE_IND) ||
      (primitive == DECT_API_RELEASE_CFM) ||
      (primitive == DECT_API_REJECT_IND) ||
      (primitive == DECT_API_REJECT_REQ)) {
    unsigned char bConnectionEI = *params++;

    if ((conn = dect_uicp_manage_find_connection (bConnectionEI))) {
      if (primitive == DECT_API_RELEASE_REQ) {
        conn->ready = 0; /* no more outgoing data traffic */
      } else {
        dect_uicp_manage_del_conn (bConnectionEI);
      }
    }
  }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int dect_uicp_fpapi_handle_from_user (const char *write_buffer, size_t write_length)
{
  int ret = 0;
  dect_uicp_fpapi_hdr_t *api_hdr = (dect_uicp_fpapi_hdr_t *)dect_uicp_from_user_buffer;
  unsigned char *api_body = (unsigned char *)(api_hdr+1);

  ret  = copy_from_user (dect_uicp_from_user_buffer, write_buffer, write_length);

  if (ret) {
    DEB_ERR ("dect_uicp_fpapi_handle_from_user, copy_from_user (len %u) failed with %d\n",
        write_length, ret);
    ret = -EIO;
  } else if (write_length < sizeof (*api_hdr) + 1 + 2) {   /* 1:task id + 2:primitive */
    DEB_ERR ("dect_uicp_fpapi_handle_from_user, length %u too short\n",
        write_length);
    ret = -EIO;
  } else if ((api_hdr->length + sizeof (*api_hdr)) != write_length) {
    DEB_ERR ("dect_uicp_fpapi_handle_from_user, ill length %u <-> %u\n",
        api_hdr->length, write_length);
    ret = -EIO;
  } else {
    unsigned int tmp_ret;
    unsigned short primitive;

    memcpy (&primitive, &api_body[1], 2);

    /* special handling of some primitives */
    if (primitive == DECT_API_SETUP_ADVANCED_REQ) {
      dect_uicp_prot_handle_connect (primitive, &api_body[3]);
    } else if ((primitive == DECT_API_REJECT_REQ) || (primitive == DECT_API_RELEASE_REQ)) {
      dect_uicp_prot_handle_disconnect (primitive, &api_body[3]);
    }
    if ((tmp_ret = avm_dect_if_tx (api_body, api_hdr->length))) {
      DEB_WARN ("[dect_uicp_fpapi_handle_from_user], avm_dect_if_tx, err %d\n",
          tmp_ret);
    }
  }
  return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t dect_uicp_file_write (struct file *filp, const char *write_buffer, 
    size_t write_length, loff_t *write_pos)
{
  unsigned int status;
  /*--- struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data; ---*/
  dect_uicp_fpapi_hdr_t *msg_hdr = (dect_uicp_fpapi_hdr_t *)write_buffer;

  /*--- DEB_INFO("[dect_uicp_file_write], length %u\n", write_length); ---*/

  if(write_length < sizeof(dect_uicp_fpapi_hdr_t)) {
      DEB_ERR("%s: dect_uicp_file_write: write_lengh < %u\n", "dect_uicp_file_write", 
          sizeof(dect_uicp_fpapi_hdr_t));
      return -EIO;
  }
  if(write_length > DECT_UICP_FPAPI_MAX_MSG_LENGTH) {
      DEB_ERR("%s: dect_uicp_file_write: write_lengh > %u\n", "dect_uicp_file_write", 
          DECT_UICP_FPAPI_MAX_MSG_LENGTH);
      return -EIO;
  }
  if (sizeof(*msg_hdr) != 4)
      DEB_ERR("[header] dect_uicp_fp_api header should be %d is %d\n", 4, sizeof(*msg_hdr));

  if(down_interruptible(&dect_uicp_file_sema)) {
      DEB_ERR("%s down_interruptible() failed\n", "dect_uicp_file_write");
      return -ERESTARTSYS;
  }

  status = dect_uicp_fpapi_handle_from_user (write_buffer, write_length);

  up(&dect_uicp_file_sema);

  if(status) {
      DEB_ERR("[dect_uicp_file_write], failed error 0x%x\n", status);
      return -EIO;
  }
  return write_length;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dect_uicp_fpapi_handle_to_user (unsigned char *buf, unsigned int length)
{
  unsigned short primitive;

  memcpy (&primitive, buf, sizeof (primitive));
  buf += sizeof (primitive);
  length -= sizeof (primitive);

  if ((primitive == DECT_API_DATA_IND) && (length < 2)) {  /* for 2 params */
    DEB_WARN ("dect_uicp_fpapi_handle_to_user, data frame too short (%u)\n",
        length);
  } else if ((primitive == DECT_API_DATA_IND) && !dect_uicp_manage_find_connection (*buf)) {
    DEB_WARN("[%u]dect_uicp_fpapi_handle_to_user, no connection\n",
        *buf);
  } else {
    dect_uicp_rx_buf_t *rx_buf;

    /*--- DEB_INFO ("dect_uicp_fpapi_handle_to_user, handle primitive 0x%x\n", ---*/
        /*--- busmail_frame.mail.primitive); ---*/

    /* -1: no process_id */
    if (!(rx_buf = dect_uicp_manage_kcalloc (sizeof (dect_uicp_rx_buf_t) + 
        sizeof (dect_uicp_fpapi_hdr_t) + sizeof (dect_uicp_busmail_mail_t) - 1 +
        length, GFP_KERNEL))) {
      DEB_WARN("dect_uicp_fpapi_handle_to_user, nomem, discard\n");
    } else {
      unsigned int offset = 0;
      dect_uicp_fpapi_hdr_t fpapi_hdr;

      if ((primitive == DECT_API_SETUP_ADVANCED_IND) ||
          (primitive == DECT_API_CONNECT_IND) ||
          (primitive == DECT_API_CONNECT_CFM)) {
        dect_uicp_prot_handle_connect (primitive, buf);
      } else if ((primitive == DECT_API_RELEASE_IND) ||
          (primitive == DECT_API_RELEASE_CFM) ||
          (primitive == DECT_API_REJECT_IND)) {
        dect_uicp_prot_handle_disconnect (primitive, buf);
      }

      INIT_LIST_HEAD (&rx_buf->list);

      fpapi_hdr.length = length + sizeof (dect_uicp_busmail_mail_t) - 1;
      fpapi_hdr.command = DECT_UICP_FPAPI_FROM_FIXPART_API;
      fpapi_hdr.conn_id = DECT_UICP_FPAPI_FP_CONN_ID;
      memcpy (&rx_buf->data[offset], &fpapi_hdr, sizeof (dect_uicp_fpapi_hdr_t));
      offset += sizeof (dect_uicp_fpapi_hdr_t);

      rx_buf->data[offset++] = 0; /* task Id: obsolet -> but needs dect_manager interface change */
      memcpy (&rx_buf->data[offset], &primitive, sizeof (primitive));
      offset += sizeof (primitive);

      memcpy (&rx_buf->data[offset], buf, length);
      offset += length;

      rx_buf->data_length = offset;
      list_add_tail (&rx_buf->list, &dect_uicp_to_api_list);
    }
  }
}

/*------------------------------------------------------------------------------------------*\
  will be called from the avm_dect driver for all rx data
\*------------------------------------------------------------------------------------------*/
static void dect_uicp_from_dect (unsigned char *buf, unsigned int length)
{
  if (!is_open) {
    DEB_WARN ("dect_uicp_from_dect, ignore %u bytes, dect_manager not up: %*B\n",
        length, min (length, 2), buf);
    return;
  } else if (length < 2) {      /* mindestens 2 Bytes fuer primitive */
    DEB_WARN ("dect_uicp_from_dect, length %u too small\n",
        length);
    return;
  }
  /* buffer analysieren: ggf. buffer an api in dect_uicp_to_api_list ablegen */
#ifdef undef
  /* to do: wirksames reschedule locking mit from_user task */
  if (down_interruptible (&dect_uicp_file_sema)) {
      DEB_ERR("[dect_uicp_from_dect] down_interruptible() failed\n");
  }
#endif
  dect_uicp_fpapi_handle_to_user (buf, length);

  if (!list_empty (&dect_uicp_to_api_list)) {
    /*--- DEB_INFO ("dect_uicp_from_dect, wake up"); ---*/
    wake_up_interruptible (&dect_uicp_read_wait_queue_head);
  }
#ifdef undef
  up (&dect_uicp_file_sema);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static ssize_t dect_uicp_file_read(struct file *filp, char *read_buffer, 
    size_t max_read_length, loff_t *read_pos) 
{
  unsigned int copy_length = 0;
  dect_uicp_rx_buf_t *rx_buf = NULL;
  /*--- struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data; ---*/

  /*--- DEB_INFO ("dect_uicp_file_read, init\n"); ---*/
  do {
    if (down_interruptible (&dect_uicp_file_sema)) {
        DEB_ERR("[read] down_interruptible() failed\n");
        return -ERESTARTSYS;
    }
    if (!list_empty (&dect_uicp_to_api_list)) {
        rx_buf = list_entry (dect_uicp_to_api_list.next, dect_uicp_rx_buf_t, list);
        copy_length = rx_buf->data_length - rx_buf->data_offset;
        if (copy_length > max_read_length) {
            /*--- DEB_WARN("read_buffer too small (%u(%u:%u) <-> %u)\n", ---*/
                /*--- copy_length, rx_buf->data_length, rx_buf->data_offset, max_read_length); ---*/
            copy_length = max_read_length;
        }
    } else if (filp->f_flags & O_NONBLOCK) {
        up (&dect_uicp_file_sema);
        return -EAGAIN;
    } else {
        /* blocking */
        up (&dect_uicp_file_sema);
        DEB_INFO("[read] sleep on\n");
        if (wait_event_interruptible (dect_uicp_read_wait_queue_head, 
            !list_empty (&dect_uicp_to_api_list))) {
            DEB_INFO("[%s] handle released\n", "dect_uicp_file_read");
            return -ERESTARTSYS;
        }
        DEB_INFO("[read] wake up\n");
    }
  } while (!rx_buf);

  if (copy_to_user (read_buffer, &rx_buf->data[rx_buf->data_offset], copy_length)) {
      up(&dect_uicp_file_sema);
      DEB_ERR("%s: tffs_read: copy_to_user failed\n", "dect_uicp_file_read");
      return -EFAULT;
  }
  /*--- dect_uicp_dump ("dect_uicp, buf is: ", copy_length, read_buffer); ---*/
  rx_buf->data_offset += copy_length;
  if (rx_buf->data_offset == rx_buf->data_length) {
      list_del (&rx_buf->list);
      kfree (rx_buf);
  }
  *read_pos = (loff_t)0; /* to check: partitial read */
  up(&dect_uicp_file_sema);
  return copy_length;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int dect_uicp_file_ioctl (struct inode *inode, struct file *filp, unsigned int cmd, unsigned long args)
{
#ifdef undef
  struct _dect_uicp_file_open_data *open_data = (struct _dect_uicp_file_open_data *)filp->private_data;
#endif
  if (cmd == DECT_UICP_CMD_GET_JIFFIES) {
    dect_uicp_cmd_get_jiffies_t param;

    param.jiffies = jiffies;
    param.hz = HZ;
    copy_to_user((void *)args, &param, sizeof (param));
    return 0;
  }
  return -EFAULT;
}
