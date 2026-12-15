#ifndef _KSOCKTCP_H_   /* avoid multiple inclusion */
#define _KSOCKAPPL_H_

#define TCPEVENT				0x00000000

#define TCPEVENT_OFFER			(TCPEVENT | 0x00000001)
#define TCPEVENT_CONNECTED		(TCPEVENT | 0x00000002)
#define TCPEVENT_DISCONNECTED	(TCPEVENT | 0x00000003)
#define TCPEVENT_SENDCOMP		(TCPEVENT | 0x00000010)
#define TCPEVENT_RECVCOMP		(TCPEVENT | 0x00000020)

#define TCPCONNSTATE_IDLE		0x00000000
#define TCPCONNSTATE_LISTEN		0x00000001
#define TCPCONNSTATE_OFFER		0x00000002
#define TCPCONNSTATE_ACCEPTING	0x00000003
#define TCPCONNSTATE_OPENING	0x00000004
#define TCPCONNSTATE_OPENED		0x00000005
#define TCPCONNSTATE_CLOSING	0x00000006
#define TCPCONNSTATE_CLOSED		0x00000007

typedef struct _TCPAPPL TCPAPPL, *PTCPAPPL;
typedef struct _TCPCONN TCPCONN, *PTCPCONN;
typedef struct _TCPPKT  TCPPKT, *PTCPPKT;

typedef struct _TCPEVENTDATA_OFFER
{
    ULONG   LclAddr;
    USHORT  LclPort;
    ULONG   RmtAddr;
    USHORT  RmtPort;
} TCPEVENTDATA_OFFER, *PTCPEVENTDATA_OFFER;

typedef struct _TCPEVENTDATA_CONNECTED
{
	ULONG   LclAddr;
	USHORT  LclPort;
	ULONG   RmtAddr;
	USHORT  RmtPort;
} TCPEVENTDATA_CONNECTED, *PTCPEVENTDATA_CONNECTED;

typedef struct _TCPEVENTDATA_DISCONNECTED
{
    DWORD Cause;
} TCPEVENTDATA_DISCONNECTED, *PTCPEVENTDATA_DISCONNECTED;

typedef struct _TCPEVENTDATA_PKTCOMP
{
    PTCPPKT Pkt;
    DWORD   Status;
} TCPEVENTDATA_SENDCOMP, *PTCPEVENTDATA_SENDCOMP, TCPEVENTDATA_RECVCOMP, *PTCPEVENTDATA_RECVCOMP;

typedef struct _TCPEVENTINFO
{
    PVOID   Appl;
    DWORD   Code;
    HANDLE  Conn;
    PVOID   Ctx;

    union
    {
        TCPEVENTDATA_OFFER        Offer;
        TCPEVENTDATA_CONNECTED    Connected;
        TCPEVENTDATA_DISCONNECTED Disconnected;
        TCPEVENTDATA_SENDCOMP     SendComp;
        TCPEVENTDATA_RECVCOMP     RecvComp;
    } Data;
} TCPEVENTINFO, *PTCPEVENTINFO;

typedef DWORD ( *TCPAPPL_EVENTHANDLER ) ( PTCPEVENTINFO Event );

typedef struct _TCPAPPLFUNCTABLE
{
    TCPAPPL_EVENTHANDLER  EventHandler;
} TCPAPPLFUNCTABLE, *PTCPAPPLFUNCTABLE;

struct _TCPAPPL
{
    TCPAPPLFUNCTABLE  Func;

    BOOLEAN           doomsday;
    HANDLE            lock;
    HANDLE            worker_thread;
    HANDLE            worker_sem;
    HANDLE            server_thread;
    HANDLE            server_wq;

    HANDLE            sock;
    ULONG             Addr;
    USHORT            Port;
    ULONG             NumConn;
    PTCPCONN          ConnArr;

    SLIST_HEAD        SndQueue;
};

struct _TCPCONN
{
    PTCPAPPL    Appl;
    PVOID       UserCtx;
    HANDLE      sock;

    HANDLE      receiver_thread;
    HANDLE      receiver_sem;

    HANDLE      lock;
    SLIST_HEAD  RcvQueue;

    BOOLEAN     InUse;
    ULONG       State;

    BOOLEAN     DoListen;
    BOOLEAN     DoListenCancel;
    BOOLEAN     ListenActive;

    ULONG       LclAddr;
    USHORT      LclPort;
    ULONG       RmtAddr;
    USHORT      RmtPort;
    BOOLEAN     DoConn;

    ULONG       AcceptAddr;
    USHORT      AcceptPort;
    BOOLEAN     DoAccept;

    BOOLEAN     DoDisc;
    BOOLEAN		DoRcvErr;
};

struct _TCPPKT
{
    SLIST_ITEM  Next;       /* for internal use */
    PTCPCONN    Conn;       /* for internal use */

    PVOID       Buf;        /* filled by appl */
    ULONG       Len;        /* filled by appl, transport returns bytes recv written  */
    PVOID       Ctx;        /* filled by appl */
};

#ifdef __cplusplus
extern "C"
{
    #endif

    DWORD   KsockTcpInit( PTCPAPPL Appl, ULONG NumConn, ULONG Addr, USHORT Port, PTCPAPPLFUNCTABLE FuncTable);
    void    KsockTcpDeinit( PTCPAPPL Appl);
    DWORD   KsockTcpAccept( PTCPAPPL Appl, HANDLE hConn, ULONG RmtAddr, USHORT RmtPort, PVOID Ctx);
    HANDLE  KsockTcpConnect( PTCPAPPL Appl, ULONG RmtAddr, USHORT RmtPort, PVOID Ctx);
	DWORD 	KsockTcpQueryAddress( PTCPAPPL Appl, HANDLE hConn, ULONG *Addr, USHORT *Port);
    DWORD   KsockTcpDisconnect( PTCPAPPL Appl, HANDLE hConn);
    void    KsockTcpSndPkt( PTCPAPPL Appl, HANDLE hConn, PTCPPKT Pkt);
    void    KsockTcpRcvPkt( PTCPAPPL Appl, HANDLE hConn, PTCPPKT Pkt);

    #ifdef __cplusplus
}
#endif

#endif /* _KSOCKTCP_H_ */
