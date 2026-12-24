/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(PCMLINK_SOCKET)
#include <linux/module.h>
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

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include "pcmlink_main.h"
#include "config.h"

#define S_START_PORT        51113
/*--- #define DBG_TRC(arg...) printk(arg) ---*/
#define DBG_TRC(arg...)

#define ARRAY_EL(a) (sizeof(a) / sizeof((a)[0]))

#define LIFE_SIGN( logN, string )\
		{\
			static int 	cnt	= 0;\
			cnt++;\
			if( !( cnt & ( ( 1 << logN ) - 1 ) ) )\
			{\
				printk( string );\
			}\
		}\
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlinksocketpipe {
    volatile unsigned short read_idx;
    volatile unsigned short write_idx;
    short buf[MAX_ROUTING_BUFFERSIZE * 16 + 1];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlinksocket {
    struct socket *s_listen;
    struct socket *s_client;
    enum {pinitial, plisten, pconnected} p_state;
    unsigned short port;
    struct _pcmlinksocketpipe pipe; 
    short tmpbuf[MAX_ROUTING_BUFFERSIZE * 4];
    short cpy_idx;
    struct completion on_exit;
    wait_queue_head_t wait_queue;
    struct task_struct *thread_pid;
    volatile unsigned int trigger;
}gPcmlinkSocketPriv[MAX_PORT_INSTANCE];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void ps_pipe_init(struct _pcmlinksocketpipe *pipe) {
    pipe->read_idx  = 0;
    pipe->write_idx = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_inc_idx(unsigned short idx, unsigned short max_idx) {
    if(++idx >= max_idx) {
        return 0;
    }
    return idx;
}
/*--------------------------------------------------------------------------------*\
 * Fuellstand der Pipe
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_fill(struct _pcmlinksocketpipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return write_idx - read_idx;
    }
    return  ARRAY_EL(pipe->buf) - read_idx + write_idx;
}
/*--------------------------------------------------------------------------------*\
 * len: in shorts!
 * Achtung ! Overflowschutz muss vorher gemacht werden
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_enqueue(struct _pcmlinksocketpipe *pipe, const unsigned short *buf, unsigned short len) {
    register unsigned short write_idx, postwrite_idx, i;

    write_idx = pipe->write_idx;
    for(i = 0; i < len; i++) {
        postwrite_idx = ps_pipe_inc_idx(write_idx, ARRAY_EL(pipe->buf));
        pipe->buf[write_idx] = *buf++;
        write_idx            = postwrite_idx;
    }
    pipe->write_idx = write_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_free(struct _pcmlinksocketpipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return ARRAY_EL(pipe->buf)  - write_idx + read_idx - 1;
    }
    return read_idx - write_idx - 1;
}
/*--------------------------------------------------------------------------------*\
 * demand: in shorts !
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_dequeue(struct _pcmlinksocketpipe *pipe, unsigned short *buf, unsigned short demand_len) {
    register unsigned short actlen, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actlen = ps_pipe_fill(pipe);
    if(actlen < demand_len) {
        demand_len = actlen;
    }
    for(i = 0; i < demand_len; i++) {
        *buf++ = pipe->buf[read_idx];
        read_idx = ps_pipe_inc_idx(read_idx, ARRAY_EL(pipe->buf));
    }
    pipe->read_idx = read_idx;
    return demand_len;
}
/*--------------------------------------------------------------------------------*\
 * return: 0 ok sonst kein Platz
\*--------------------------------------------------------------------------------*/
static inline unsigned short ps_pipe_enqueue_double_el(struct _pcmlinksocketpipe *pipe, unsigned short val1, unsigned short val2) {
    register unsigned short write_idx, postwrite_idx1, postwrite_idx;

    write_idx = pipe->write_idx;
    postwrite_idx1 = ps_pipe_inc_idx(write_idx, ARRAY_EL(pipe->buf));
    if(postwrite_idx1 == pipe->read_idx) {
        return 1;
    }
    postwrite_idx = ps_pipe_inc_idx(postwrite_idx1, ARRAY_EL(pipe->buf));
    if(postwrite_idx == pipe->read_idx) {
        return 1;
    }
    pipe->buf[write_idx]      = val1;
    pipe->buf[postwrite_idx1] = val2;
    pipe->write_idx = postwrite_idx;
    return 0;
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
        /*--- sonst keine Chance festzustellen, ob Verbindung bereits gekappt ---*/
        return -1;
    }
    if(length == 0) {
		return 0;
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
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int socket_senddata(struct _pcmlinksocket *pdu){
    unsigned short buffer[MAX_ROUTING_BUFFERSIZE * 4];
    int len;
    int written = -1;
    /*--- if(pdu->p_state == pconnected) DBG_TRC("%s:[%d] widx/ridx=%d/%d\n", __func__, pdu->p_state, pdu->pipe.write_idx, pdu->pipe.read_idx); ---*/
    switch(pdu->p_state) {
        case pinitial: 
            break;
        case plisten:
            if(pdu->s_client == NULL) {
                if((sock_create_lite(PF_UNIX, SOCK_STREAM, 0, &pdu->s_client) < 0)) {
                    printk(KERN_ERR"pcmlink_socket: socket listen failed\n");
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
            pdu->p_state = pconnected;
            ps_pipe_init(&pdu->pipe);
            printk(KERN_ERR"pcmlink_socket: socket connected port: %d\n", pdu->port);
            /*--- kein break; ---*/
        case pconnected:
            for(;;) {
                len = ps_pipe_dequeue(&pdu->pipe, buffer, ARRAY_EL(buffer));
                /*--- printk(KERN_ERR"< %d/%d>\n", pdu->port, len); ---*/
                written = send_buf(pdu->s_client, (unsigned char *)buffer, len * sizeof(short), 1);
                if(written < 0) {
                    printk(KERN_ERR"pcmlink_socket: socket disconnected port: %d\n", pdu->port);
                    sock_release(pdu->s_client);
                    pdu->s_client = NULL;
                    pdu->p_state = plisten;
                    break;
                }
            }
            break;
    }
    return written;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int l_pcmlinksocket_thread(void *data) {
    char name[64];
    struct _pcmlinksocket *pdu = (struct _pcmlinksocket* )data;
    int timeout;
    DBG_TRC("[%s] init port %d\n", __func__, pdu->port);
    sprintf(name, "pcmlink_%d", pdu->port);
    daemonize(name);
    pdu->thread_pid = current;
    /*--- set_user_nice(current, 19); ---*/
    allow_signal(SIGTERM); 

    for(;;) {
        timeout = wait_event_interruptible_timeout(pdu->wait_queue, pdu->trigger, HZ * 2);
        if(timeout == -ERESTARTSYS) {
            /* interrupted by signal -> exit */ 
            break;
        }
        pdu->trigger = 0;
        socket_senddata(pdu);
    }
    pdu->thread_pid = NULL;
    DBG_TRC("[pcmlink_socket] exit\n");
    complete_and_exit(&pdu->on_exit, 0 );
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void socket_listeninit(struct _pcmlinksocket *pdu, unsigned int port) {
    int err;
    struct sockaddr_in addr;

    memset(&addr, 0x0, sizeof(addr));
    pdu->port  = port;
    DBG_TRC("%s: port %d\n", __func__, pdu->port);

    init_waitqueue_head(&pdu->wait_queue);
    init_completion(&pdu->on_exit);

    if((err = sock_create(PF_INET, SOCK_STREAM, IPPROTO_TCP, &pdu->s_listen)) < 0) {
        printk(KERN_ERR"%s: Error during creation of socket %d\n", __func__, err);
        pdu->s_listen = NULL;
        return;
    }
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(pdu->port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if((err = pdu->s_listen->ops->bind(pdu->s_listen, (struct sockaddr*)&addr, sizeof(addr))) < 0) {
        printk(KERN_ERR"%s: bind failed %d\n", __func__, err);
        sock_release(pdu->s_listen);
        pdu->s_listen = NULL;
        return;
    }
    if((err = pdu->s_listen->ops->listen(pdu->s_listen, 1)) < 0) {
        printk(KERN_ERR"%s: listen failed %d\n", __func__, err);
        sock_release(pdu->s_listen);
        pdu->s_listen = NULL;
        return;
    }
    pdu->p_state = plisten;
	kernel_thread(l_pcmlinksocket_thread, (void *) pdu, CLONE_SIGHAND);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void socket_listenexit(struct _pcmlinksocket *pdu) {
    pdu->p_state = pinitial;

    DBG_TRC("%s port: %d\n", __func__, pdu->port);
    if(pdu->thread_pid) {
		send_sig(SIGTERM, pdu->thread_pid, 1);
        pdu->thread_pid = NULL;
        wait_for_completion(&pdu->on_exit);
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
void pcmlink_socketinit(void) {
    unsigned int i;

    for(i = 0; i < MAX_PORT_INSTANCE; i++) {
        socket_listeninit(&gPcmlinkSocketPriv[i], S_START_PORT + i);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_socketexit(void) {
    unsigned int i;

    for(i = 0; i < MAX_PORT_INSTANCE; i++) {
        socket_listenexit(&gPcmlinkSocketPriv[i]);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void l_pcmlink_trigger(struct _pcmlinksocket *pdu){
    pdu->trigger++;
    /*--- DBG_TRC("<trigger: %d>", pdu->trigger); ---*/
    wake_up_interruptible(&pdu->wait_queue);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_writebuffer(unsigned int handle, const short *buf, unsigned int smp_cnt) {
    struct _pcmlinksocket *pdu = &gPcmlinkSocketPriv[handle];
    unsigned int free;
    
    if((handle >= MAX_PORT_INSTANCE) || (pdu->p_state != pconnected)) {
#if SOCKET_SNIFFER
		int logN	= 4;
		LIFE_SIGN( logN,  "sniff read not connected\n" )
#endif		
		//printk( "state %d, handle %d\n", pdu->p_state, handle );
        return;
    }
    free = ps_pipe_free(&pdu->pipe);
    if(free < smp_cnt) {
        smp_cnt = free;
        printk(KERN_WARNING"<PIPE_OVR: %d>", pdu->port);
    }
#if SOCKET_SNIFFER
		{
			int logN	= 8;
			switch( handle )
			{
				case 0:
					LIFE_SIGN( logN,  "sniff read handle 0\n" )
					break;
				case 1:
					LIFE_SIGN( logN,  "sniff read handle 1\n" )
					break;
				case 2:
					LIFE_SIGN( logN,  "sniff read handle 2\n" )
					break;
				case 3:
					LIFE_SIGN( logN,  "sniff read handle 3\n" )
					break;
				case 4:
					LIFE_SIGN( logN,  "sniff read handle 4\n" )
					break;
				case 5:
					LIFE_SIGN( logN,  "sniff read handle 5\n" )
					break;
				case 6:
					LIFE_SIGN( logN,  "sniff read handle 6\n" )
					break;
			}
		}
#else
#endif    
    ps_pipe_enqueue(&pdu->pipe, buf, smp_cnt);
    l_pcmlink_trigger(pdu);
}
/*--------------------------------------------------------------------------------*\
 * finalize: 0: erster Buffer 
 *           1: 2. Buffer anschliessend interleaved in die pipe
 * (sozusagen Stereosignal erzeugen)
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_writedoublebuffer(unsigned int handle, const short *buf, unsigned int smp_cnt, unsigned int finalize) {
    struct _pcmlinksocket *pdu = &gPcmlinkSocketPriv[handle];
    unsigned int i;
    if((handle >= MAX_PORT_INSTANCE) || (pdu->p_state != pconnected)) {
        return;
    }
    if(smp_cnt > ARRAY_EL(pdu->tmpbuf)) {
        smp_cnt = ARRAY_EL(pdu->tmpbuf);
        printk(KERN_WARNING"<DROP-DATA: %d>", pdu->port);
    }
    if(finalize == 0) {
        memcpy(pdu->tmpbuf, buf, smp_cnt * sizeof(short));
        pdu->cpy_idx = smp_cnt;
        return;
    }
    if(pdu->cpy_idx != smp_cnt) {
        printk(KERN_WARNING"<UNBALANCED DATA: %d -> ignore>", pdu->port);
        return;
    }
    for(i = 0; i < smp_cnt; i++) {
        if(ps_pipe_enqueue_double_el(&pdu->pipe, pdu->tmpbuf[i], buf[i])){
            printk(KERN_WARNING"<PIPE_OVR: %d>", pdu->port);
            break;
        }
    }
    l_pcmlink_trigger(pdu);
}
/*--------------------------------------------------------------------------------*\
 * 2 Elemente  interleaved schreiben
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_write_2el(unsigned int handle, short in1, short in2) {
    struct _pcmlinksocket *pdu = &gPcmlinkSocketPriv[handle];
    if((handle >= MAX_PORT_INSTANCE) || (pdu->p_state != pconnected)) {
        return;
    }
    if(ps_pipe_enqueue_double_el(&pdu->pipe, in1, in2)){
        printk(KERN_WARNING"<PIPE_OVR: %d>", pdu->port);
    }
    if(ps_pipe_free(&pdu->pipe) < sizeof(pdu->pipe.buf) / sizeof(short) / 5) {
        l_pcmlink_trigger(pdu);
    }
}
#endif/*--- #if defined(PCMLINK_SOCKET) ---*/
