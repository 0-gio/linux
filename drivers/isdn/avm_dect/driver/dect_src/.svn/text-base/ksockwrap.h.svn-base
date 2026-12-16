#ifndef _KSOCKWRAP_H_
#define _KSOCKWARP_H_

#define KSOCKWRAP_PROTO_TCP  1
#define KSOCKWRAP_PROTO_UDP  2

#define KSOCKWRAP_OPT_IP_TOS     1
#define KSOCKWRAP_OPT_IP_PKTINFO 2

#ifdef __cplusplus
extern "C"
{
    #endif

    int   ksock_create_socket( HANDLE *socket, int proto, unsigned long addr, unsigned short port );
    void  ksock_release_socket( HANDLE socket );
    int   ksock_listen( HANDLE socket, int num );
    int   ksock_accept( HANDLE socket, HANDLE *child, unsigned long *addr, unsigned short *port );
    int   ksock_connect( HANDLE socket, unsigned long addr, unsigned short port );
    int   ksock_getname( HANDLE socket, unsigned long *addr, unsigned short *port );
    int   ksock_setopt( HANDLE socket, int opt, unsigned char *val, int len );
    int   ksock_send( HANDLE socket, unsigned char *buf, int len );
    int   ksock_receive( HANDLE socket, unsigned char *buf, int len );
    int   ksock_send_dgram( HANDLE socket, unsigned char *buf, int len, unsigned long addr, unsigned short port );
    int   ksock_receive_dgram( HANDLE socket, unsigned char *buf, int len, unsigned long *lcladdr, unsigned long *rmtaddr, unsigned short *rmtport );

    #ifdef __cplusplus
}
#endif

#endif /* _KSOCKWRAP_H_ */
