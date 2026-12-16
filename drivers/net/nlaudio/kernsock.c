
#define RPC_INCLUDE_IFACE_EXTERN
#include "kernsock.h"
#include "ulpcmlink.h"
#include <linux/un.h>

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

struct csock {
    struct list_head  list;
    wait_queue_t      waitq;
    unsigned          close;
    struct socket    *sock;
    void             *callbackdata;
    datastruct_t     *pRecvData;
};

static struct task_struct *rpc_unix_thread_pid = 0;
static int                 rpc_unix_server_thread (void *data);
static DECLARE_COMPLETION (rpc_unix_threadcomplete);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_general_init (void) {
    struct socket *pListen = 0;
    if ((rpc_unix_thread_pid == 0) && (sock_create_kern (PF_UNIX, SOCK_STREAM, 0, &pListen) >= 0)) {
        unsigned           adr_len;
        struct sockaddr_un adr_unix;
        memset (&adr_unix, 0, sizeof (adr_unix));
        adr_unix.sun_family = PF_UNIX;
        strcpy (adr_unix.sun_path, KERNEL_RPC_UNIX_PATH);
        adr_len = sizeof (adr_unix.sun_family) + strlen (adr_unix.sun_path);
        if (  (pListen->ops->bind (pListen, (struct sockaddr *)&adr_unix, adr_len) == 0)
           && (pListen->ops->listen (pListen, 5) == 0)) {
            kernel_thread (rpc_unix_server_thread, pListen, CLONE_KERNEL);
            return i_Okay;
        }
        sock_release (pListen);
    }
    return iErr_ResourceUnavail;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_general_deinit (void) {
    if (rpc_unix_thread_pid) {
        send_sig (SIGTERM, rpc_unix_thread_pid, 0 );
        wait_for_completion (&rpc_unix_threadcomplete);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

struct cbuf *cbuf_alloc (enum cbuf_type type, off_t pos, size_t default_size, size_t max_size) {
    struct cbuf *fret = kmalloc (sizeof (struct cbuf), GFP_KERNEL);
    if (fret) {
        struct sk_buff *pskb = alloc_skb (default_size, 0);
        if (pskb) {
            skb_queue_head_init (fret);
            skb_queue_tail (fret, pskb);
        } else {
            free (fret);
            fret = 0;
        }
    }
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int cbuf_bwrite (struct cbuf *cbp, unsigned char *buf, size_t size) {
    struct sk_buff *pskb = skb_peek_tail (cbp);
    int free = skb_tailroom (pskb);
    assert (cbp != 0);
    assert (buf != 0);
    assert (size > 0);
    assert (pskb != 0);
    if (free > size) free = size;
    memcpy (skb_put (pskb, free), buf, free);
    if (free < size) {
        buf += free;
        free = size - free;
        pskb = alloc_skb ((free > RPC_CBUF_SIZE) ? free : RPC_CBUF_SIZE, 0);
        if (!pskb) {
            return size - free;
        }
        memcpy (skb_put (pskb, free), buf, free);
        skb_queue_tail (cbp, pskb);
    }
    return size;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

size_t cbuf_get_nbytes (struct cbuf *cbp) {
    size_t          fret = 0;
    unsigned        qlen = skb_queue_len (cbp);
    struct sk_buff *pskb = skb_peek (cbp);
    //printk (KERN_INFO "cbuf_get_nbytes(%p)\n", pskb);
    assert (cbp != 0);
    for (; qlen > 0; qlen--, pskb = pskb->next) {
        assert (pskb != 0);
        fret += pskb->len;
    }
    //printk (KERN_INFO "cbuf_get_nbytesB(%x)\n", fret);
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void cbuf_free (struct cbuf *cbp) {
    skb_queue_purge (cbp);
    kfree (cbp);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void csock_close (struct csock *cp, int seconds) {
    assert (cp != 0);
    assert (cp->sock != 0);
    //printk (KERN_INFO "csock_close\n");
    cp->close = 1;
    //sock_release (cp->sock);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int csock_write (struct csock *cp, void *buf, size_t size) {
    ssize_t       fret;
    struct msghdr msg;
    struct iovec  iov;
    mm_segment_t  oldfs;

    //printk (KERN_INFO "csock_write(%x)\n", size);
    if (cp->close) {
        return 0;
    }
    #if 1
    iov.iov_base       = buf;
    iov.iov_len        = size;
    msg.msg_name       = 0;
    msg.msg_namelen    = 0;
    msg.msg_control    = 0;
    msg.msg_controllen = 0;
    msg.msg_iov        = &iov;
    msg.msg_iovlen     = 1;
    msg.msg_flags      = 0;
    oldfs              = get_fs();

    set_fs (KERNEL_DS);
    fret = sock_sendmsg (cp->sock, &msg, size);
    set_fs (oldfs);
    //printk (KERN_INFO "csock_write(%x)\n", fret);
    return fret;
    #else
    return 0;
    #endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int csock_set_writecbuf (struct csock *cp, void *buf, size_t size, struct cbuf *cbp, unsigned len) {
    unsigned        i    = 1;
    unsigned        qlen = skb_queue_len (cbp) + 1;
    struct sk_buff *pskb = skb_peek (cbp);
    struct iovec    iov[qlen];
    struct msghdr   msg;
    ssize_t         fret;
    mm_segment_t    oldfs;

    //printk (KERN_INFO "csock_set_writecbuf(%x,%x,%x)\n%*B\n", size, len, skb_queue_len(cbp), size, buf);
    if (cp->close) {
        cbuf_free (cbp);
        return 0;
    }
    iov[0].iov_base = buf;
    iov[0].iov_len  = size;
    for (; i < qlen; i++) {
        assert (pskb != 0);
        iov[i].iov_base = pskb->data;
        iov[i].iov_len  = pskb->len;
        pskb            = pskb->next;
    }
    msg.msg_name       = 0;
    msg.msg_namelen    = 0;
    msg.msg_control    = 0;
    msg.msg_controllen = 0;
    msg.msg_iov        = iov;
    msg.msg_iovlen     = qlen;
    msg.msg_flags      = 0;
    oldfs              = get_fs();

    set_fs (KERNEL_DS);
    fret = sock_sendmsg (cp->sock, &msg, len);
    set_fs (oldfs);
    //printk (KERN_INFO "csock_set_writecbuf(%x)\n", fret);
    cbuf_free (cbp);
    if (fret != len) {
        return -1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

static ssize_t csock_getdata (struct csock *cp) {
    ssize_t       fret;
    struct msghdr msg;
    struct iovec  iov;
    mm_segment_t  oldfs;
    assert (cp->pRecvData != 0);
    iov.iov_base       = dsLenPtr (cp->pRecvData);
    iov.iov_len        = dsFreeLen (cp->pRecvData);
    //printk (KERN_INFO "csock_getdata(%p,%p,%x)\n", cp->sock, iov.iov_base, iov.iov_len);
    msg.msg_name       = 0;
    msg.msg_namelen    = 0;
    msg.msg_control    = 0;
    msg.msg_controllen = 0;
    msg.msg_iov        = &iov;
    msg.msg_iovlen     = 1;
    oldfs              = get_fs();
    set_fs (KERNEL_DS);
    fret = sock_recvmsg (cp->sock, &msg, iov.iov_len, MSG_DONTWAIT);
    set_fs (oldfs);
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int rpc_unix_server_thread (void *data) {
    ssize_t        len;
    unsigned       action;
    struct csock  *pClient       = 0;
    struct csock  *pDummy        = 0;
    struct socket *pListen       = (struct socket *)data;
    LIST_HEAD (ClientList);
    DECLARE_WAIT_QUEUE_HEAD (waitqh);
    DECLARE_WAITQUEUE (waitlisten, current);


    assert (pListen != 0);
    assert (pClientList != 0);
    assert (sizeof (uint32_t) == sizeof (void *));
    rpc_unix_thread_pid = current;
    set_current_state (TASK_INTERRUPTIBLE);
    daemonize ("avmcsrpc");
    allow_signal (SIGTERM);
    add_wait_queue (pListen->sk->sk_sleep, &waitlisten);

    while (!signal_pending(current)) {
        action = 0;
        if (skb_queue_len (&pListen->sk->sk_receive_queue) > 0) {
            struct socket *newsock = 0;
            if ((sock_create_lite (PF_UNIX, SOCK_STREAM, 0, &newsock) >= 0) && (newsock != 0)) {
                newsock->type = pListen->type;
                newsock->ops  = pListen->ops;
                if (pListen->ops->accept (pListen, newsock, O_NONBLOCK) < 0) {
                    sock_release (newsock);
                } else {
                    pClient = calloc (1, sizeof (struct csock));
                    if (pClient && (kernel_csock_accepted (pClient, &pClient->callbackdata, &pClient->pRecvData) == 0)) {
                        assert (pClient->callbackdata != 0);
                        assert (pClient->pRecvData != 0);
                        pClient->sock = newsock;
                        init_waitqueue_entry (&pClient->waitq, current);
                        add_wait_queue (newsock->sk->sk_sleep, &pClient->waitq);
                        list_add (&pClient->list, &ClientList);
                    } else {
                        if (pClient) free (pClient);
                        sock_release (newsock);
                    }
                    action++;
                }
            }
        }
        list_for_each_entry_safe (pClient, pDummy, &ClientList, list) {
            if (!pClient->close) {
                len = csock_getdata (pClient);
                if (len > 0) {
                    action++;
                    pClient->pRecvData->Len += len;
                    if (pClient->pRecvData->Len < pClient->pRecvData->MaxLen) {
                        continue;
                    }
                    //printk (KERN_INFO "RECV(%x):\n%*B\n", pClient->pRecvData->Len, pClient->pRecvData->Len, pClient->pRecvData->Pointer);
                    kernel_csock_dataready (pClient, pClient->callbackdata);
                    if (!pClient->close) {
                        continue;
                    }
                } else if (len == -EAGAIN) {
                    continue;
                }
            }
            action++;
            list_del (&pClient->list);
            pClient->close = 1;
            kernel_csock_closed (pClient, pClient->callbackdata);
            remove_wait_queue (pClient->sock->sk->sk_sleep, &pClient->waitq);
            sock_release (pClient->sock);
            free (pClient);
        }
        if (!action) {
            DEFINE_WAIT(__wait);
            prepare_to_wait (&waitqh, &__wait, TASK_INTERRUPTIBLE);
            if (!signal_pending (current)) {
                //schedule_timeout (waittime);
                schedule();
            }
            finish_wait (&waitqh, &__wait);
        }
    }
    //printk (KERN_INFO "rpc_unix_server_thread-LoopEnd\n");
    // Vor'm Thread-Ende gebe alles frei
    list_for_each_entry_safe (pClient, pDummy, &ClientList, list) {
        list_del (&pClient->list);
        pClient->close = 1;
        kernel_csock_closed (pClient, pClient->callbackdata);
        remove_wait_queue (pClient->sock->sk->sk_sleep, &pClient->waitq);
        sock_release (pClient->sock);
        free (pClient);
    }
    remove_wait_queue (pListen->sk->sk_sleep, &waitlisten);
    sock_release (pListen);
    rpc_unix_thread_pid = 0;
    complete (&rpc_unix_threadcomplete);
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

