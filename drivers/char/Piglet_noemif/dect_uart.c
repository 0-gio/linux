#include <linux/module.h>
#if defined(CONFIG_AVM_PIGLET_DECT)
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/avm_event.h>
#include <linux/avm_debug.h>
#include <linux/delay.h>
#include <linux/netdevice.h>

#include <asm/mach_avm.h>

#include <linux/net.h>
#include <net/sock.h>
#include <linux/tcp.h>
#include <linux/in.h>
#include <asm/uaccess.h>
#include <linux/file.h>
#include <linux/socket.h>
#include <linux/smp_lock.h>
#include <linux/slab.h>
#include <linux/env.h>
#ifdef CONFIG_CPU_FREQ
#include <linux/cpufreq.h>
#endif/*--- #ifdef CONFIG_CPU_FREQ ---*/

#include "profile.h"
#include "dect_if.h"
/*--- #define DBG_TRC(arg...) printk(arg) ---*/
#define DBG_TRC(arg...)
#define DBG_ERR(arg...) printk(arg)

#define USE_HARDIRQ

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _dectuartpipe {
    volatile unsigned char read_idx;
    volatile unsigned char write_idx;
    unsigned char buf[256];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _dectuart {
    unsigned int uartInit;
    struct _dectuartpipe pipe;
    struct socket *s_listen;
    struct socket *s_client;
    enum {sinitial, slisten, sconnected, serial_out } s_state;

    struct completion on_exit;
    wait_queue_head_t wait_queue;
    struct task_struct *thread_pid;
    unsigned int trigger;
    unsigned int baud;
    unsigned short port;
    unsigned long ip;
    struct net_device *netdev;
} gDectUart;

#if defined(CONFIG_CPU_FREQ)
/*--------------------------------------------------------------------------------*\
 * bei UR8 noch herkoemmlich mit avm_set_clock_notifier() -> wegen 19.2-Kernel-Support
\*--------------------------------------------------------------------------------*/
static int uart_cpufreq_notify(struct notifier_block *nb __attribute__((unused)), unsigned long val, void *data __attribute__((unused))) {
	if (val == CPUFREQ_POSTCHANGE) {
        dectuart_baudreinit();
    }
	return 0;
}
static struct notifier_block cpu_freq_notifier_block = {
	.notifier_call	= uart_cpufreq_notify
};
#endif/*--- #if defined(CONFIG_CPU_FREQ) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ldectuart_tasklet_func(unsigned long thread_argument);
static irqreturn_t ldectuart_irqfunc(int irq, void *devid);

#if !defined(USE_HARDIRQ)
static DECLARE_TASKLET (ldect_tasklet, ldectuart_tasklet_func, 0);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/

/*--------------------------------------------------------------------------------*\
 * re-route to socket
\*--------------------------------------------------------------------------------*/
static void socket_listeninit(struct _dectuart *pdu);
static void socket_listenexit(struct _dectuart *pdu);
static int socket_senddata(struct _dectuart *pdu);
static int send_buf(struct socket *sock, unsigned char *buffer, unsigned length, unsigned wait);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuartpipe_init(struct _dectuartpipe *pipe) {
    pipe->read_idx  = 0;
    pipe->write_idx = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuartpipe_enqueue(struct _dectuartpipe *pipe, unsigned char el) {
    register unsigned char write_idx, postwrite_idx;

    write_idx = pipe->write_idx;
    postwrite_idx = write_idx + 1;
    if(postwrite_idx != pipe->read_idx) {
        pipe->buf[write_idx] = el;
        write_idx             = postwrite_idx;
    }
    pipe->write_idx = write_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned char dectuartpipe_dequeue(struct _dectuartpipe *pipe, unsigned char *buf, unsigned char max_len) {
    register unsigned char i = 0;
    register unsigned char read_idx;
    read_idx  = pipe->read_idx;

    while(read_idx != pipe->write_idx) {
        if(max_len == i) {
            break;
        }
        *buf++ = pipe->buf[read_idx++], i++;
    }
    pipe->read_idx = read_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
 * Fuellstand der Pipe
\*--------------------------------------------------------------------------------*/
static inline unsigned char dectuartpipe_fill(struct _dectuartpipe *pipe){
    register unsigned char read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return write_idx - read_idx;
    }
    return  sizeof(pipe->buf) - read_idx + write_idx;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int netdev_notifier_event(struct notifier_block *notifier __attribute__((unused)),
                                       unsigned long event, void *ptr) {
   struct net_device *dev = (struct net_device *) ptr;
   DBG_TRC("netdev_notifier_event: %d %p - %p\n", event, dev, gDectUart.netdev);
   switch (event) {
      case NETDEV_UP:
         if (dev == gDectUart.netdev) {
            socket_listeninit(&gDectUart);
         }
         break;
      default: 
         break;
   }
   return NOTIFY_DONE;
}

static struct notifier_block netdev_notifier = {
   .notifier_call = netdev_notifier_event
};
/*--------------------------------------------------------------------------------*\
 * serial: Ausgaben nur ueber Seriell raus (kein Socket)
\*--------------------------------------------------------------------------------*/
int dectuart_sniffer_init(unsigned int baud, int serial){
    char *oem;
    int ret;
    if(DECT_UART_INT == (unsigned int)-1) {
        return -1;
    }
    if(gDectUart.uartInit == 0) {
        /*--- unsigned long flags; ---*/
        dectuart_exit();
        if(serial) {
            /*--- Uartausgaben immer an ---*/
            printk("[piglet]permanent dect-uart output\n");
            dectuart_init(baud, 1);
            dectuartpipe_init(&gDectUart.pipe);
            gDectUart.s_state  = serial_out;
            gDectUart.uartInit = 1;
        }
#if defined(CONFIG_CPU_FREQ)
	    cpufreq_register_notifier(&cpu_freq_notifier_block, CPUFREQ_TRANSITION_NOTIFIER);
#endif/*--- #if defined(CONFIG_CPU_FREQ) ---*/
        /*--- flags = piglet_lock(); ---*/
        ret = request_irq( DECT_UART_INT, ldectuart_irqfunc, IRQF_DISABLED, "UARTDECT_IRQ" , &gDectUart);
        if(ret < 0) {
            /*--- piglet_unlock(flags); ---*/
            printk(KERN_ERR"can't start irq: %d \n", ret);
            return ret;
        }
        if(serial) {
            /*--- piglet_unlock(flags); ---*/
            return 0;
        }
        disable_irq(DECT_UART_INT);
        /*--- piglet_unlock(flags); ---*/
        init_waitqueue_head(&gDectUart.wait_queue);
#if !defined(USE_HARDIRQ)
        tasklet_init(&ldect_tasklet, ldectuart_tasklet_func, (unsigned long)&gDectUart);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/
        if ((oem = prom_getenv("firmware_version")) && /* nicht (mehr) bei TCom */
                  (
                  strstr(oem, "tcom") ||
                  strstr(oem, "congstar")
                  )) {
            gDectUart.ip = INADDR_LOOPBACK;
        } else {
            gDectUart.ip = INADDR_ANY;
        }
        gDectUart.netdev = dev_get_by_name(
#if LINUX_VERSION_CODE > KERNEL_VERSION(2, 6, 24)
                           &init_net,
#endif
                           "lo");
        gDectUart.baud     = baud; 
        gDectUart.port     = 51112;

        register_netdevice_notifier(&netdev_notifier);
        gDectUart.uartInit = 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dectuart_sniffer_exit(void){
    if(gDectUart.uartInit) {
#if defined(CONFIG_CPU_FREQ)
        cpufreq_unregister_notifier(&cpu_freq_notifier_block, CPUFREQ_TRANSITION_NOTIFIER);
#endif/*--- #if defined(CONFIG_CPU_FREQ) ---*/
        gDectUart.uartInit = 0;
        if(gDectUart.s_state != serial_out) {
            unregister_netdevice_notifier(&netdev_notifier);
            socket_listenexit(&gDectUart);
        }
        dectuart_exit();
        free_irq(DECT_UART_INT, &gDectUart);
#if !defined(USE_HARDIRQ)
        tasklet_kill(&ldect_tasklet);
#endif/*--- #if !defined(USE_HARDIRQ) ---*/
    }
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t ldectuart_irqfunc(int irq, void *devid) {
    /*--- DBG_ERR("<I>"); ---*/
    if(dectuart_rxirqstatus()) {
#if !defined(USE_HARDIRQ)
        tasklet_schedule(&ldect_tasklet);
#else/*--- #if !defined(USE_HARDIRQ) ---*/
        ldectuart_tasklet_func((unsigned long)devid);
#endif/*--- #else ---*//*--- #if !defined(USE_HARDIRQ) ---*/
        return IRQ_HANDLED;
    }
    irq = irq;
    devid = devid;
    return IRQ_NONE;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void ldectuart_tasklet_func(unsigned long thread_argument) {
    struct _dectuart *pdu = (struct _dectuart *)thread_argument;
    unsigned char data;

    while(dectuart_rxavail(&data)) {
        /*--- DBG_TRC("<%d/%d '%c'>", pdu->pipe.read_idx, pdu->pipe.write_idx, data); ---*/
        unsigned int fill = dectuartpipe_fill(&pdu->pipe);
        if((data == '\n') || (fill > sizeof(pdu->pipe.buf) / 2)) {
            if(data == '\n') {
                dectuartpipe_enqueue(&pdu->pipe, '\r');
                dectuartpipe_enqueue(&pdu->pipe, '\n');
            }
            if(pdu->s_state == serial_out) {
                static char serialbuf[64];
                int len;
                while((len = dectuartpipe_dequeue(&pdu->pipe, serialbuf, sizeof(serialbuf) - 1))) {
                    serialbuf[len] = 0;
                    printk("%s", serialbuf);
                }
            } else if(pdu->s_listen) {
                pdu->trigger++;
                wake_up_interruptible(&pdu->wait_queue);
            }
        } else if(data != '\r'){
            dectuartpipe_enqueue(&pdu->pipe, data);
        }
    }
    dectuart_rxirqenable();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int dectuart_route_thread(void *data) {
    struct _dectuart *pdu = (struct _dectuart *)data;
    int timeout;
    DBG_TRC("[dectuart_route] init\n");
    daemonize("dectuart_route");
    pdu->thread_pid = current;
    set_user_nice(current, 19);
    allow_signal(SIGTERM); 

    for(;;) {
        /*--- printk("[dectuart_route] thread: %d\n", jiffies); ---*/
        timeout = wait_event_interruptible_timeout(pdu->wait_queue, pdu->trigger, HZ * 2);
        if(timeout == -ERESTARTSYS) {
            /* interrupted by signal -> exit */ 
            break;
        }
        pdu->trigger = 0;
        socket_senddata(pdu);
    }
    pdu->thread_pid = NULL;
    DBG_TRC("[dectuart_route] exit\n");
    complete_and_exit(&pdu->on_exit, 0 );
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void socket_listeninit(struct _dectuart *pdu) {
    int err;
    struct sockaddr_in addr;

    memset(&addr, 0x0, sizeof(addr));
    DBG_TRC("%s: ip %x port %d\n", __func__, pdu->ip, pdu->port);

    if((err = sock_create(PF_INET, SOCK_STREAM, IPPROTO_TCP, &pdu->s_listen)) < 0) {
        printk(KERN_ERR"socket_listeninit(): Error during creation of socket %d\n", err);
        pdu->s_listen = NULL;
        return;
    }
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(pdu->port);
    addr.sin_addr.s_addr = htonl(pdu->ip);
    if((err = pdu->s_listen->ops->bind(pdu->s_listen, (struct sockaddr*)&addr, sizeof(addr))) < 0) {
        printk(KERN_ERR"socket_listeninit(): bind failed %d\n", err);
        sock_release(pdu->s_listen);
        pdu->s_listen = NULL;
        return;
    }
    if((err = pdu->s_listen->ops->listen(pdu->s_listen, 1)) < 0) {
        printk(KERN_ERR"socket_listeninit(): listen failed %d\n", err);
        sock_release(pdu->s_listen);
        pdu->s_listen = NULL;
        return;
    }
    init_completion(&pdu->on_exit );
	kernel_thread(dectuart_route_thread, (void *) pdu, CLONE_SIGHAND);
    pdu->s_state        = slisten;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void socket_listenexit(struct _dectuart *pdu) {
    pdu->s_state = sinitial;

    DBG_TRC("%s\n", __func__);
    if(pdu->thread_pid) {
		send_sig(SIGTERM, pdu->thread_pid, 1);
        pdu->thread_pid = NULL;
        wait_for_completion( &pdu->on_exit );
    }
    if(pdu->s_client) { 
        sock_release(pdu->s_client);
        pdu->s_client = NULL;
    }
    if(pdu->s_listen) { 
        sock_release(pdu->s_listen);
        pdu->s_listen = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int socket_senddata(struct _dectuart *pdu){
    unsigned char buffer[256];
    int len;
    int written = -1;
    /*--- DBG_TRC("dectuart_uart:[%d] widx/ridx=%d/%d\n", pdu->s_state, pdu->pipe.write_idx, pdu->pipe.read_idx); ---*/
    switch(pdu->s_state) {
        case sinitial: 
            break;
        case slisten:
            if(pdu->s_client == NULL) {
                if((sock_create_lite(PF_UNIX, SOCK_STREAM, 0, &pdu->s_client) < 0)) {
                    printk(KERN_ERR"dect_uart: socket listen failed\n");
                }
                if(pdu->s_client == NULL) {
                    break;
                }
                pdu->s_client->type = pdu->s_listen->type;
                pdu->s_client->ops  = pdu->s_listen->ops;
            }
            if(pdu->s_listen->ops->accept(pdu->s_listen, pdu->s_client, 0) < 0) {
                break;
            }
            pdu->s_state = sconnected;
            dectuart_init(pdu->baud, 1);
            dectuartpipe_init(&pdu->pipe);
            printk("dect_uart: socket connected\n");
            enable_irq(DECT_UART_INT);
            /*--- kein break; ---*/
        case sconnected:
            len = dectuartpipe_dequeue(&pdu->pipe, buffer, sizeof(buffer) - 1);
            if(len == 0) {
                break;
            }
            written = send_buf(pdu->s_client, buffer, len, 1);
            if(written < 0) {
                disable_irq(DECT_UART_INT);
                dectuart_exit();
                printk("dect_uart: socket disconnected\n");
                sock_release(pdu->s_client);
                pdu->s_client = NULL;
                pdu->s_state = slisten;
                break;
            }
            break;
        case serial_out:
            break;
    }
    return written;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int send_buf(struct socket *sock, unsigned char *buffer, unsigned length, unsigned wait) {
	struct msghdr		msg;
	struct iovec		iov;
	
	mm_segment_t oldfs;

	if (sock->sk == NULL) {
		return 0;
	}
	if (sock->sk->sk_state != TCP_ESTABLISHED) {
        return -1;
    }
    iov.iov_base = (void *)buffer;
    iov.iov_len = length;

    msg.msg_name        = NULL;
    msg.msg_namelen     = 0;
    msg.msg_iov         = &iov;
    msg.msg_iovlen      = 1;
    msg.msg_control     = NULL;
    msg.msg_controllen  = 0;
	msg.msg_flags       = wait ? 0 : MSG_DONTWAIT;

    oldfs = get_fs(); set_fs(KERNEL_DS);
    length = sock_sendmsg(sock, &msg, length);
    set_fs(oldfs);
    return length;
}
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
