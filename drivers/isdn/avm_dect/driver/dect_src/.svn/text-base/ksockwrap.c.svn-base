#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/net.h>
#include <linux/in.h>
#include <net/sock.h>
#include <asm/uaccess.h>

#include "driver/dect_src/ksocktypes.h"
#include "driver/dect_src/ksockwrap.h"

int ksock_create_socket( HANDLE *socket, int proto, unsigned long addr, unsigned short port )
{
    struct sockaddr_in  server;
    struct socket       *s;
    int                 err;

    s = NULL;
    *socket = NULL;

    switch( proto )
    {
      case KSOCKWRAP_PROTO_TCP:
        err = sock_create( PF_INET, SOCK_STREAM, IPPROTO_TCP, &s );
        break;

      case KSOCKWRAP_PROTO_UDP:
        err = sock_create( PF_INET, SOCK_DGRAM, IPPROTO_UDP, &s );
        break;

      default:
        return -EIO;
    }

    if( err < 0 )
        return -EIO;

    if( port )
    {
        server.sin_family = AF_INET;
        server.sin_addr.s_addr = addr;
        server.sin_port = port;

        err = s->ops->bind( s, ( struct sockaddr * ) &server, sizeof( server ) );
        if( err )
        {
            sock_release( s );
            return -EIO;
        }
    }

    *socket = ( HANDLE ) s;
    return 0;
}

void ksock_release_socket( HANDLE socket )
{
    struct socket *s  = ( struct socket * ) socket;

    if( s )
        sock_release( s );
}

int ksock_listen( HANDLE socket, int num )
{
    struct socket *s  = ( struct socket * ) socket;

    if( s )
        return  s->ops->listen( s, num );

    return -1;
}

int ksock_accept( HANDLE socket, HANDLE *child, unsigned long *addr, unsigned short *port )
{
    struct socket       *c;
    struct socket       *s  = ( struct socket * ) socket;
    struct sockaddr_in  address;
    int                 err, len;

    *child = NULL;

    if( s == NULL )
        return -1;

    #if ( LINUX_VERSION_CODE < KERNEL_VERSION( 2, 6, 6) )

        c = sock_alloc();
        if( c == NULL )
            return -1;

        c->type = s->type;
        c->ops = s->ops;

    #else

        err = sock_create_kern( PF_INET, SOCK_STREAM, IPPROTO_TCP, &c);
        if( err < 0 )
            return -1;

    #endif

    err = s->ops->accept( s, c, 0 );
    if( err < 0 )
    {
        sock_release( c );
        return -1;
    }

    err = c->ops->getname( c, ( struct sockaddr * ) &address, &len, 2 );
    if( err < 0 )
    {
        sock_release( c );
        return -1;
    }

    *port = address.sin_port;
    *addr = address.sin_addr.s_addr;

    *child = ( HANDLE ) c;

    return 0;
}

int ksock_connect( HANDLE socket, unsigned long addr, unsigned short port )
{
    struct socket       *s  = ( struct socket * ) socket;
    struct sockaddr_in  a;
    int                 err;

    if( s == NULL )
        return -EIO;

    a.sin_family = AF_INET;
    a.sin_addr.s_addr = addr;
    a.sin_port = port;

    err = s->ops->connect( s, ( struct sockaddr * ) &a, sizeof( a ), 0 );
    if( err < 0 )
        return -EIO;

    return 0;
}

int ksock_getname( HANDLE socket, unsigned long *addr, unsigned short *port )
{
    struct socket       *s  = ( struct socket * ) socket;
    struct sockaddr_in  sin;
    int                 len;
    int                 err;

    if( s == NULL )
        return -EIO;

    if( s->sk == NULL )
        return -EIO;

    len = sizeof( sin );
    err = s->ops->getname( s, (struct sockaddr *)&sin, &len, 0 );

    if( err )
    {
        *addr = 0;
        *port = 0;
    }
    else
    {
        *addr = sin.sin_addr.s_addr;
        *port = sin.sin_port;
    }

    return err;
}

int ksock_setopt( HANDLE socket, int opt, unsigned char *val, int len )
{
    struct socket *s  = ( struct socket * ) socket;
    mm_segment_t  oldfs;
    int           ret = 0;

    if( s == NULL )
        return -EIO;

    switch( opt )
    {
        case KSOCKWRAP_OPT_IP_TOS:
            oldfs = get_fs();
            set_fs( KERNEL_DS );
            ret = s->ops->setsockopt( s, SOL_IP, IP_TOS, val, len );
            set_fs( oldfs );
            break;

        case KSOCKWRAP_OPT_IP_PKTINFO:
            oldfs = get_fs();
            set_fs( KERNEL_DS );
            ret = s->ops->setsockopt( s, SOL_IP, IP_PKTINFO, val, len );
            set_fs( oldfs );
            break;

        default:
            ret = -EINVAL;
            break;
    }

    return ret;
}

int ksock_send( HANDLE socket, unsigned char *buf, int len )
{
    struct socket *s  = ( struct socket * ) socket;
    struct msghdr msg;
    struct iovec  iov;
    mm_segment_t  oldfs;

    if( s == NULL )
        return 0;

    if( s->sk == NULL )
        return 0;

    iov.iov_base = buf;
    iov.iov_len = len;
    msg.msg_name = NULL;
    msg.msg_namelen = 0;
    msg.msg_control = NULL;
    msg.msg_controllen = 0;
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_flags = 0;

    oldfs = get_fs();
    set_fs( KERNEL_DS );
    len = sock_sendmsg( s, &msg, len );
    set_fs( oldfs );

    return len;
}

int ksock_receive( HANDLE socket, unsigned char *buf, int len )
{
    struct socket *s  = ( struct socket * ) socket;
    struct msghdr msg;
    struct iovec  iov;
    mm_segment_t  oldfs;

    if( s == NULL )
        return 0;

    if( s->sk == NULL )
        return 0;

    iov.iov_base = buf;
    iov.iov_len = len;
    msg.msg_name = NULL;
    msg.msg_namelen = 0;
    msg.msg_control = NULL;
    msg.msg_controllen = 0;
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_flags = 0;

    oldfs = get_fs();
    set_fs( KERNEL_DS );
    len = sock_recvmsg( s, &msg, len, 0 );
    set_fs( oldfs );

    return len;
}

int ksock_send_dgram( HANDLE socket, unsigned char *buf, int len, unsigned long addr, unsigned short port )
{
    struct socket       *s  = ( struct socket * ) socket;
    struct sockaddr_in  sin;
    struct msghdr       msg;
    struct iovec        iov;
    mm_segment_t        oldfs;

    if( s == NULL )
        return 0;

    if( s->sk == NULL )
        return 0;

    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = addr;
    sin.sin_port = port;

    iov.iov_base = buf;
    iov.iov_len = len;
    msg.msg_name = &sin;
    msg.msg_namelen = sizeof( sin );
    msg.msg_control = NULL;
    msg.msg_controllen = 0;
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_flags = 0;

    oldfs = get_fs();
    set_fs( KERNEL_DS );
    len = sock_sendmsg( s, &msg, len );
    set_fs( oldfs );

    return len;
}

int ksock_receive_dgram( HANDLE socket, unsigned char *buf, int len, unsigned long *lcladdr, unsigned long *rmtaddr, unsigned short *rmtport )
{
    struct socket       *s = (struct socket *)socket;
    struct sockaddr_in  sin;
    struct iovec        iov;
    char                controlbuf[100];
    struct cmsghdr      *cmsg;
    struct in_pktinfo   *ippktinfo;
    struct msghdr       msg;
    mm_segment_t        oldfs;

    if( s == NULL )
        return 0;

    if( s->sk == NULL )
        return 0;

    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = 0;
    sin.sin_port = 0;

    iov.iov_base = buf;
    iov.iov_len = len;

    memset( controlbuf, 0, sizeof( controlbuf ) );

    msg.msg_name = &sin;
    msg.msg_namelen = sizeof( sin );
    msg.msg_control = controlbuf;
    msg.msg_controllen = sizeof( controlbuf );
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_flags = 0;

    oldfs = get_fs();
    set_fs( KERNEL_DS );
    len = sock_recvmsg( s, &msg, len, 0 );
    set_fs( oldfs );

    *rmtaddr = sin.sin_addr.s_addr;
    *rmtport = sin.sin_port;

    *lcladdr = 0;
    if( len >= 0 )
    {
        msg.msg_control = controlbuf;
        msg.msg_controllen = sizeof( controlbuf ) - msg.msg_controllen;

        cmsg = CMSG_FIRSTHDR( &msg );
        while( cmsg && (cmsg->cmsg_len >= sizeof( struct cmsghdr )) )
        {
            if( (cmsg->cmsg_level == SOL_IP) && (cmsg->cmsg_type == IP_PKTINFO) )
            {
                ippktinfo = (struct in_pktinfo *)CMSG_DATA( cmsg );
                *lcladdr = ippktinfo->ipi_addr.s_addr;
                break;
            }

            cmsg = CMSG_NXTHDR( &msg, cmsg );
        }
    }

    return len;
}
