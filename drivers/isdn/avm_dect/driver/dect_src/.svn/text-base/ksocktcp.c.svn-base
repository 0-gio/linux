/****************************************************************************
*  Sourcefile: ksocktcp.c
*
*  Copyright (C): AVM GmbH, Germany
*
*  Programmer: JBA  
*
*****************************************************************************
*  Description: TCP handling for linux kernel sockets
*
*****************************************************************************
*  History:
*  2008.06.02: Started
*
****************************************************************************/

// standard includes
#include <linux/spinlock.h>
#include <linux/wait.h>
#include <net/sock.h>
#include <linux/semaphore.h>
#include <linux/slab.h>


// specific includes
#include "driver/os_src/osdef.h"
#include "primitiv.h"
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/dect_debug.h"
#include "driver/dect_src/ksocktypes.h"
#include "driver/dect_src/ksockwrap.h"
#include "driver/dect_src/ksocklist.h"
#include "driver/dect_src/ksocktcp.h"
#include "driver/os_src/kernel.h"


//#include "driver/os_src/dect_debug.h"

static void _KsockTcpCleanupRcvQueue( PTCPCONN Conn);
static int  _KsockTcpWorkerThread( void *arg);
static void _KsockTcpSignalWork( PTCPAPPL Appl);
static int  _KsockTcpServerThread( void *arg);
static int  _KsockTcpReceiverThread( void *arg);
static void _KsockTcpConnStateHandler( PTCPCONN Conn, ULONG State, DWORD Info);
static void _KsockTcpDoAccept( PTCPAPPL Appl, PTCPCONN Conn);
static void _KsockTcpDoConnect( PTCPAPPL Appl, PTCPCONN Conn);
static void _KsockTcpDoDisconnect( PTCPAPPL Appl, PTCPCONN Conn);
static void _KsockTcpDoSnd( PTCPAPPL Appl);

struct LockSet
{
    spinlock_t    lock;
};

struct ThreadSet
{
    struct task_struct *thread_pid;
    char              *name;
    struct completion complete;
    int               ( *fn)( void *);
    void              *arg;
};

void _KsockTcpCleanupRcvQueue( PTCPCONN Conn )
{
    PTCPPKT Pkt;
    unsigned long flags;

    spin_lock_irqsave( &((( struct LockSet *)Conn->lock)->lock), flags);
    Pkt = ( PTCPPKT ) ListPop( &Conn->RcvQueue );
    spin_unlock_irqrestore( &((( struct LockSet *)Conn->lock)->lock), flags);

    while( Pkt )
    {
        Pkt->Len = 0;

        if( Conn->Appl->Func.EventHandler )
        {
            TCPEVENTINFO  Event;

            Event.Appl = Conn->Appl;
            Event.Code = TCPEVENT_RECVCOMP;
            Event.Conn = ( HANDLE )Pkt->Conn;
            Event.Ctx  = Pkt->Conn->UserCtx;
            Event.Data.RecvComp.Pkt = Pkt;
            Event.Data.RecvComp.Status = -1;

            Conn->Appl->Func.EventHandler( &Event );
        }

        spin_lock( &((( struct LockSet *)Conn->lock)->lock));
        Pkt = ( PTCPPKT)ListPop( &Conn->RcvQueue);
        spin_unlock( &((( struct LockSet *)Conn->lock)->lock));
    }
}

int _KsockTcpWorkerThread( void *arg )
{
    PTCPAPPL  Appl  = ( PTCPAPPL ) arg;
    ULONG     i;
    PTCPCONN  Conn;
    int ret;

//	MYDBGVAL( "TCP: Worker START", Appl->Port, 0 );

    while( !signal_pending( current))
    {
//		MYDBGVAL( "TCP: Worker WAIT", Appl->Port, 0 );

        ret = down_interruptible( Appl->worker_sem );

        if( signal_pending( current))
            break;

//		MYDBGVAL( "TCP: Worker GO", Appl->Port, 0 );

        _KsockTcpDoSnd( Appl );

        for( i = 0; i < Appl->NumConn; i++ )
        {
			Conn = &Appl->ConnArr[i];

            if( Conn->DoRcvErr )
            {
				Conn->DoRcvErr = FALSE;
				_KsockTcpCleanupRcvQueue( Conn );
			}

            if( Conn->DoDisc )
                _KsockTcpDoDisconnect( Appl, Conn );

            if( Conn->DoAccept )
                _KsockTcpDoAccept( Appl, Conn );

            if( Conn->DoConn )
                _KsockTcpDoConnect( Appl, Conn );
        }
    }

//	MYDBGVAL( "TCP: Worker STOP", Appl->Port, 0 );

    return 0;
}

void _KsockTcpSignalWork( PTCPAPPL Appl )
{
	up( Appl->worker_sem );
}

int _KsockTcpServerThread( void *arg )
{
    PTCPAPPL  Appl = ( PTCPAPPL)arg;
    unsigned int i;
    PTCPCONN  Conn;
    HANDLE    sockTemp;
    ULONG     rmtAddrTemp;
    USHORT    rmtPortTemp;

    DEB_KSOCK_TCP( "TCP: server thread start\n");

    while ( !signal_pending( current))
    {
        DEB_KSOCK_TCP( "TCP: server thread accept request\n");

        if( ksock_accept( Appl->sock, &sockTemp, &rmtAddrTemp, &rmtPortTemp))
        {
            DEB_KSOCK_TCP( "TCP: server thread accept error\n");
        }
        else
        {
            Conn = 0;
            for ( i = 0; i < Appl->NumConn; i++)
            {
                if ( !Appl->ConnArr[i].InUse)
                {
                    Conn = &Appl->ConnArr[i];
                    if ( !Conn->InUse)
                        break;
                }
            }

            if ( !Conn)
            {
                DEB_KSOCK_TCP( "TCP: server thread accept drop; no Conn resource\n");
                ksock_release_socket( sockTemp);
            }
            else
            {
                DEB_KSOCK_TCP( "TCP: server thread accept offer %d\n", i);
                
                Conn->sock    = sockTemp;
                Conn->RmtAddr = rmtAddrTemp;
                Conn->RmtPort = rmtPortTemp;
                Conn->InUse   = TRUE;
                Conn->LclAddr = 0;
                Conn->LclPort = Conn->Appl->Port;

                _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_OFFER, 0 );
            }
        }
    }

    DEB_KSOCK_TCP( "TCP: server thread stop\n");

    return 0;
}

int _KsockTcpReceiverThread( void *arg)
{
    PTCPCONN  Conn  = ( PTCPCONN)arg;
    PTCPPKT   Pkt;
    int       len, ret;
    unsigned long flags;

//	MYDBGVAL( "TCP: Receiver START", 0, 0 );

    while ( !signal_pending( current))
    {
//		MYDBGVAL( "TCP: Receiver WAIT", 0, 0 );

        ret = down_interruptible( Conn->receiver_sem);

        if ( !signal_pending( current))
        {
//			MYDBGVAL( "TCP: Receiver GO", 0, 0 );

            spin_lock_irqsave( &((( struct LockSet *)Conn->lock)->lock), flags);
            Pkt = ( PTCPPKT)ListPop( &Conn->RcvQueue);
            spin_unlock_irqrestore( &((( struct LockSet *)Conn->lock)->lock), flags);

            if ( Pkt)
            {
//				MYDBGVAL( "TCP: Receiver RECV", Pkt->Len, 0 );

                len = ksock_receive( Conn->sock, Pkt->Buf, Pkt->Len);

//				MYDBGVAL( "TCP: Receiver COMP", len, 0 );

                if ( len == 0)
                    len = -1;

                if ( Conn->State != TCPCONNSTATE_OPENED)
                    len = -2;

                if ( len < 0)
                    Pkt->Len = 0;
                else
                    Pkt->Len = len;

                /* data received */
                if ( Conn->Appl->Func.EventHandler)
                {
                    TCPEVENTINFO  Event;

                    Event.Appl = Conn->Appl;
                    Event.Code = TCPEVENT_RECVCOMP;
                    Event.Conn = ( HANDLE)Pkt->Conn;
                    Event.Ctx = Pkt->Conn->UserCtx;
                    Event.Data.RecvComp.Pkt = Pkt;
                    Event.Data.RecvComp.Status = ( len < 0) ? len : 0;

                    Conn->Appl->Func.EventHandler( &Event);
                }

                if ( ( len < 0) && ( Conn->State == TCPCONNSTATE_OPENED))
                {
                    DEB_KSOCK_TCP( "TCP: receive close\n");
//			        MYDBGVAL( "TCP: Rcv CLOSING_1", 0, 0 );
                    _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSING, 0);
                    break;
                }
            }
        }
    }

    if ( Conn->State == TCPCONNSTATE_OPENED)
    {
//        MYDBGVAL( "TCP: Rcv CLOSING_2", 0, 0 );
        _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSING, 0 );
    }

//	MYDBGVAL( "TCP: Receiver STOP", 0, 0 );

    return 0;
}

int _thread_callfn( void *arg)
{
    struct ThreadSet *threadSet = ( struct ThreadSet *)arg;

    threadSet->thread_pid = current;
    daemonize( threadSet->name);
    allow_signal( SIGTERM);

    threadSet->fn( threadSet->arg);

    threadSet->thread_pid = NULL;
    complete_and_exit( &threadSet->complete, 0);
    return 0;
}

DWORD KsockTcpInit( PTCPAPPL Appl, ULONG NumConn, ULONG Addr, USHORT Port, PTCPAPPLFUNCTABLE FuncTable)
{
    PTCPCONN          Conn;
    DWORD             Status  = 0;
    unsigned int      i;
    struct LockSet    *lockSet;
    struct semaphore  *semaSet;
    struct ThreadSet  *threadSet;
    wait_queue_head_t *wqHead;

    DEB_KSOCK_TCP( "TCP: <Init port:%d\n", Port);

    memset( Appl, 0, sizeof( *Appl ) );
    memcpy( &Appl->Func, FuncTable, sizeof( TCPAPPLFUNCTABLE ) );

    Appl->doomsday = FALSE;
	Appl->Addr     = Addr;
    Appl->Port     = Port;
    Appl->NumConn  = NumConn + 1;

    ListInit( &Appl->SndQueue);

    lockSet = ( struct LockSet *)Alloc( sizeof( struct LockSet));
    if ( lockSet)
    {
        spin_lock_init( &( lockSet->lock));
    }

    Appl->lock = lockSet;
    if ( !Appl->lock)
    {
        Status = -1;
    }

    if ( !Status)
    {
        Appl->ConnArr = ( PTCPCONN)Alloc( sizeof( TCPCONN) * Appl->NumConn);
        if ( Appl->ConnArr == NULL)
        {
            Status = -1;
        }
    }

    if ( !Status)
    {
        memset( Appl->ConnArr, 0, sizeof( TCPCONN) * Appl->NumConn);

        for ( i = 0; i < Appl->NumConn; i++)
        {
            Conn = &Appl->ConnArr[i];
            Conn->Appl = Appl;
            ListInit( &Conn->RcvQueue);

            semaSet = ( struct semaphore *)Alloc( sizeof( struct semaphore));
            if ( semaSet)
            {
                sema_init( semaSet, 0);
            }

            Conn->receiver_sem = semaSet;
            if ( Conn->receiver_sem == NULL)
            {
                Status = -1;
                break;
            }
            DEB_KSOCK_TCP( "TCP: conn %d, receive semaphore %lX OK\n", i, ( unsigned long)Conn->receiver_sem);

            lockSet = ( struct LockSet *)Alloc( sizeof( struct LockSet));
            if( lockSet)
            {
                spin_lock_init( &( lockSet->lock));
            }

            Conn->lock = lockSet;
            if ( Conn->lock == NULL)
            {
                Status = -1;
                break;
            }
            DEB_KSOCK_TCP( "TCP: conn %d, spinlock %lX OK\n", i, ( unsigned long)Conn->lock);
        }
    }

    if ( !Status && ksock_create_socket( &Appl->sock, KSOCKWRAP_PROTO_TCP, Addr, Port) < 0)
    {
        Status = -1;
    }
    if ( !Status)
    {
        DEB_KSOCK_TCP( "TCP: create socket %lX OK\n", ( unsigned long)Appl->sock);
    }
    if ( !Status && ksock_listen( Appl->sock, Appl->NumConn))
    {
        Status = -1;
    }
    if ( !Status)
    {
        DEB_KSOCK_TCP( "TCP: listen socket %lX OK\n", ( unsigned long)Appl->sock);
    }
    if ( !Status)
    {
        semaSet = ( struct semaphore *)Alloc( sizeof( struct semaphore));
        if ( semaSet)
        {
            sema_init( semaSet, 0);
        }

        Appl->worker_sem = semaSet;
        if ( !Appl->worker_sem)
        {
            Status = -1;
        }
    }
    // if ( !Status)
        DEB_KSOCK_TCP( "TCP: worker semaphore %lX OK\n", ( unsigned long)Appl->worker_sem);

    if ( !Status)
    {
        threadSet = ( struct ThreadSet *)Alloc( sizeof( struct ThreadSet));
        if ( threadSet)
        {
            pid_t pid;
            threadSet->thread_pid = NULL;
            threadSet->fn         = _KsockTcpWorkerThread;
            threadSet->arg        = ( void * )Appl;
            threadSet->name       = "ksock tcp worker";

            init_completion( &threadSet->complete);
            pid = kernel_thread( _thread_callfn, ( void *)threadSet, CLONE_KERNEL);

            if (pid < 0)
            {
                Free( ( void *)threadSet);
                threadSet = NULL;
            }
        }
        
        Appl->worker_thread = threadSet;
        if ( !Appl->worker_thread)
        {
            Status = -1;
        }
    }
    if ( !Status)
    {    
        DEB_KSOCK_TCP( "TCP: worker thread %lX OK\n", ( unsigned long)Appl->worker_thread);
    }
    if ( !Status)
    {
        wqHead = ( wait_queue_head_t *)Alloc( sizeof( wait_queue_head_t));
        if ( wqHead )
        {
            init_waitqueue_head( wqHead);
        }
        Appl->server_wq = wqHead;
        if ( !Appl->server_wq)
        {
            Status = -1;
        }
    }
    if ( !Status)
    {
        DEB_KSOCK_TCP( "TCP: server wait queue %lX OK\n", ( unsigned long)Appl->server_wq);
    }
    if ( !Status)
    {
        threadSet = ( struct ThreadSet *)Alloc( sizeof( struct ThreadSet));
        if ( threadSet)
        {
            pid_t pid;
            threadSet->thread_pid = NULL;
            threadSet->fn         = _KsockTcpServerThread;
            threadSet->arg        = ( void * )Appl;
            threadSet->name       = "ksock tcp server";

            init_completion( &threadSet->complete);
            pid = kernel_thread( _thread_callfn, ( void *)threadSet, CLONE_KERNEL);

            if ( pid < 0)
            {
                Free( ( void *)threadSet);
                threadSet = NULL;
            }
        }
        
        Appl->server_thread = threadSet;
        if ( !Appl->server_thread)
        {
            Status = -1;
        }
    }
    if ( !Status) 
    {
        DEB_KSOCK_TCP( "TCP: server thread %lX OK\n", ( unsigned long)Appl->server_thread);
    }

    if ( Status)
    { 
        KsockTcpDeinit( Appl);
    }

    DEB_KSOCK_TCP( "TCP: <Init %ld\n", Status);

    return Status;
}

void KsockTcpDeinit( PTCPAPPL Appl)
{
    ULONG    i;
    PTCPCONN Conn;

//	MYDBGVAL( "TCP: >Deinit", 0, 0 );

    Appl->doomsday          = TRUE;
    Appl->Func.EventHandler = NULL;

    if ( Appl->server_thread)
    {
        if ( ( ( struct ThreadSet * )Appl->server_thread)->thread_pid)
        {
            send_sig(SIGTERM, ( ( struct ThreadSet * )Appl->server_thread)->thread_pid, 1);
            (( struct ThreadSet * )Appl->server_thread)->thread_pid = NULL;
            wait_for_completion( &( ( struct ThreadSet * )Appl->server_thread)->complete);
        }

        Free( Appl->server_thread);
        Appl->server_thread = 0;
    }

    if ( Appl->server_wq)
    {   
		Free( ( void * )Appl->server_wq);
    }

    if ( Appl->worker_thread)
    {
        if ( ( ( struct ThreadSet * )Appl->worker_thread)->thread_pid)
        {
            send_sig(SIGTERM, ( ( struct ThreadSet * )Appl->worker_thread)->thread_pid, 1);
            (( struct ThreadSet * )Appl->worker_thread)->thread_pid = NULL;
            wait_for_completion( &( ( struct ThreadSet * )Appl->worker_thread)->complete);
        }
        Free( Appl->worker_thread);
        Appl->worker_thread = 0;
    }

    if ( Appl->ConnArr)
    {
        for ( i = 0; i < Appl->NumConn; i++)
        {
            Conn = &Appl->ConnArr[i];

            if ( Conn->State != TCPCONNSTATE_IDLE)
            {
                if ( Conn->receiver_thread)
                {
                    if ( ( ( struct ThreadSet * )Conn->receiver_thread)->thread_pid)
                    {
                        send_sig(SIGTERM, ( ( struct ThreadSet * )Conn->receiver_thread)->thread_pid, 1);
                        (( struct ThreadSet * )Conn->receiver_thread)->thread_pid = NULL;
                        wait_for_completion( &( ( struct ThreadSet * )Conn->receiver_thread)->complete);
                    }

                    Free( Conn->receiver_thread);
                    Conn->receiver_thread = 0;
                }
                ksock_release_socket( Conn->sock);
            }

            if ( Conn->lock)
            {
                Free( ( void * )Conn->lock);
            }

            if ( Conn->receiver_sem)
            {
                Free( ( void * )Conn->receiver_sem);
            }
        }

        Free( Appl->ConnArr);
    }

    if ( Appl->lock)
    {
        Free( ( void * )Appl->lock);
    }

    if ( Appl->worker_sem)
    {
        Free( ( void * )Appl->worker_sem);
    }
    
    ksock_release_socket( Appl->sock );

//	MYDBGVAL( "TCP: <Deinit", 0, 0 );
}

void _KsockTcpConnStateHandler( PTCPCONN Conn, ULONG State, DWORD Info )
{
    PTCPAPPL  Appl  = Conn->Appl;

//	MYDBGVAL( "TCP: STATE", State, 0 );

    Conn->State = State;

    switch( State )
    {
      case TCPCONNSTATE_IDLE:
        Conn->UserCtx = NULL;
        Conn->LclAddr = 0;
        Conn->LclPort = 0;
        Conn->RmtAddr = 0;
        Conn->RmtPort = 0;
        Conn->InUse = FALSE;
        break;

      case TCPCONNSTATE_OFFER:
        if( !Appl->Func.EventHandler )
            KsockTcpDisconnect( Appl, Conn );
        else
        {
            TCPEVENTINFO  Event;

            Event.Appl = Appl;
            Event.Code = TCPEVENT_OFFER;
            Event.Conn = ( HANDLE ) Conn;
            Event.Ctx = NULL;
            Event.Data.Offer.LclAddr = Conn->LclAddr;
            Event.Data.Offer.LclPort = Conn->LclPort;
            Event.Data.Offer.RmtAddr = Conn->RmtAddr;
            Event.Data.Offer.RmtPort = Conn->RmtPort;
            Appl->Func.EventHandler( &Event );
        }
        break;

      case TCPCONNSTATE_ACCEPTING:
        Conn->DoAccept = TRUE;
        _KsockTcpSignalWork( Appl );
        break;

      case TCPCONNSTATE_OPENING:
        Conn->DoConn = TRUE;
        _KsockTcpSignalWork( Appl );
        break;

      case TCPCONNSTATE_OPENED:
        if( !Appl->Func.EventHandler )
            KsockTcpDisconnect( Appl, Conn );
        else
        {
            TCPEVENTINFO  Event;

            Event.Appl = Appl;
            Event.Code = TCPEVENT_CONNECTED;
            Event.Conn = ( HANDLE ) Conn;
            Event.Ctx = Conn->UserCtx;
            Event.Data.Connected.LclAddr = Conn->LclAddr;
            Event.Data.Connected.LclPort = Conn->LclPort;
            Event.Data.Connected.RmtAddr = Conn->RmtAddr;
            Event.Data.Connected.RmtPort = Conn->RmtPort;
            Appl->Func.EventHandler( &Event );
        }
        break;

      case TCPCONNSTATE_CLOSING:
        Conn->DoDisc = TRUE;
        _KsockTcpSignalWork( Appl);
        break;

      case TCPCONNSTATE_CLOSED:
        ksock_release_socket( Conn->sock);

        _KsockTcpCleanupRcvQueue( Conn);
        if ( Appl->Func.EventHandler)
        {
            TCPEVENTINFO  Event;

            Event.Appl = Appl;
            Event.Code = TCPEVENT_DISCONNECTED;
            Event.Conn = ( HANDLE ) Conn;
            Event.Ctx = Conn->UserCtx;
            Event.Data.Disconnected.Cause = Info;
            Appl->Func.EventHandler( &Event );
        }
        _KsockTcpDoSnd( Appl );
        _KsockTcpCleanupRcvQueue( Conn );
        _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_IDLE, 0 );
        break;
    }
}

DWORD KsockTcpAccept( PTCPAPPL Appl, HANDLE hConn, ULONG RmtAddr, USHORT RmtPort, PVOID Ctx )
{
    PTCPCONN  Conn  = ( PTCPCONN )hConn;
    UNUSED_PARAM(Appl);
    
    Conn->UserCtx = Ctx;
    Conn->AcceptAddr = RmtAddr;
    Conn->AcceptPort = RmtPort;

    _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_ACCEPTING, 0 );

    return 0;
}

void _KsockTcpDoAccept( PTCPAPPL Appl, PTCPCONN Conn)
{
    struct ThreadSet *threadSet;
    UNUSED_PARAM(Appl);
    
    Conn->DoAccept = FALSE;

    /* start receive thread */
    threadSet = ( struct ThreadSet *)Alloc( sizeof( struct ThreadSet));
    if ( threadSet)
    {
        pid_t pid;
        threadSet->thread_pid = NULL;
        threadSet->fn         = _KsockTcpReceiverThread;
        threadSet->arg        = ( void * )Conn;
        threadSet->name       = "ksock tcp receiver";

        init_completion( &threadSet->complete);
        pid = kernel_thread( _thread_callfn, ( void *)threadSet, CLONE_KERNEL);

        if ( pid < 0)
        {
            Free( ( void *)threadSet);
            threadSet = NULL;
        }
    }
    
    Conn->receiver_thread = threadSet;
    if( !Conn->receiver_thread )
    {
        _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSING, 0);
        return;
    }

	ksock_getname( Conn->sock, &Conn->LclAddr, &Conn->LclPort);
   	_KsockTcpConnStateHandler( Conn, TCPCONNSTATE_OPENED, 0);
}

HANDLE KsockTcpConnect( PTCPAPPL Appl, ULONG RmtAddr, USHORT RmtPort, PVOID Ctx )
{
    ULONG     i;
    PTCPCONN  Conn  = NULL;

    for ( i = 0; i < Appl->NumConn; i++)
    {
        if ( !Appl->ConnArr[i].InUse)
        {
            Conn = &Appl->ConnArr[i];
            Conn->InUse = TRUE;
            break;
        }
    }

    if ( Conn)
    {
		Conn->LclAddr = Appl->Addr;
		Conn->LclPort = 0;
        Conn->RmtAddr = RmtAddr;
        Conn->RmtPort = RmtPort;
        Conn->UserCtx = Ctx;

        _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_OPENING, 0);
    }

    return Conn;
}

void _KsockTcpDoConnect( PTCPAPPL Appl, PTCPCONN Conn)
{
    struct ThreadSet *threadSet;
    UNUSED_PARAM(Appl);
    
    Conn->DoConn = FALSE;

    if ( Conn->State != TCPCONNSTATE_OPENING)
        return;

    if( ksock_create_socket( &Conn->sock, KSOCKWRAP_PROTO_TCP, Conn->LclAddr, 0 ) < 0)
    {
        _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSED, 0);
        return;
    }

    if( !ksock_connect( Conn->sock, Conn->RmtAddr, Conn->RmtPort ) )
    {
        /* start receive thread */
        threadSet = ( struct ThreadSet *)Alloc( sizeof( struct ThreadSet));
        if ( threadSet)
        {
            pid_t pid;
            threadSet->thread_pid = NULL;
            threadSet->fn         = _KsockTcpReceiverThread;
            threadSet->arg        = ( void * )Conn;
            threadSet->name       = "ksock tcp receiver";

            init_completion( &threadSet->complete);
            pid = kernel_thread( _thread_callfn, ( void *)threadSet, CLONE_KERNEL);

            if ( pid < 0)
            {
                Free( ( void *)threadSet);
                threadSet = NULL;
            }
        }
        
        Conn->receiver_thread = threadSet;
        if ( Conn->receiver_thread)
        {
			ksock_getname( Conn->sock, &Conn->LclAddr, &Conn->LclPort);
            _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_OPENED, 0);
            return;
		}
    }

    _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSING, 0);
}

DWORD KsockTcpQueryAddress( PTCPAPPL Appl, HANDLE hConn, ULONG *Addr, USHORT *Port)
{
    PTCPCONN Conn = (PTCPCONN)hConn;
    UNUSED_PARAM(Appl);

    return ksock_getname( Conn->sock, Addr, Port);
}

DWORD KsockTcpDisconnect( PTCPAPPL Appl, HANDLE hConn)
{
    PTCPCONN Conn = (PTCPCONN)hConn;
    UNUSED_PARAM(Appl);
    
    if ( ( Conn->State != TCPCONNSTATE_OFFER)
      && ( Conn->State != TCPCONNSTATE_OPENED))
    	return -1;

   	_KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSING, 0);
    return 0;
}

void _KsockTcpDoDisconnect( PTCPAPPL Appl, PTCPCONN Conn)
{
    Conn->DoDisc = FALSE;
    UNUSED_PARAM(Appl);
    
    if ( Conn->State != TCPCONNSTATE_CLOSING)
        return;

    if ( Conn->receiver_thread)
    {
        if ( ( ( struct ThreadSet * )Conn->receiver_thread)->thread_pid)
        {
            send_sig(SIGTERM, ( ( struct ThreadSet * )Conn->receiver_thread)->thread_pid, 1);
            (( struct ThreadSet * )Conn->receiver_thread)->thread_pid = NULL;
            wait_for_completion( &( ( struct ThreadSet * )Conn->receiver_thread)->complete);
        }

        Free( Conn->receiver_thread);
        Conn->receiver_thread = 0;
    }
    _KsockTcpConnStateHandler( Conn, TCPCONNSTATE_CLOSED, 0);
}

void KsockTcpSndPkt( PTCPAPPL Appl, HANDLE hConn, PTCPPKT Pkt)
{
    unsigned long flags;
    PTCPCONN Conn = (PTCPCONN)hConn;

	Pkt->Conn = Conn;

    spin_lock_irqsave( &((( struct LockSet *)Appl->lock)->lock), flags);
    ListAppend( &Appl->SndQueue, &Pkt->Next );
    spin_unlock_irqrestore( &((( struct LockSet *)Appl->lock)->lock), flags);

    _KsockTcpSignalWork( Appl );
}

void _KsockTcpDoSnd( PTCPAPPL Appl)
{
    unsigned long flags;
    PTCPPKT   Pkt;
    PTCPCONN  Conn;
    int       len;

	/* get first packet from send queue */
    spin_lock_irqsave( &((( struct LockSet *)Appl->lock)->lock), flags);
	Pkt = (PTCPPKT)ListPop( &Appl->SndQueue );
    spin_unlock_irqrestore( &((( struct LockSet *)Appl->lock)->lock), flags);

    while( Pkt)
    {
        Conn = Pkt->Conn;

		/* send packet out */
		if( Conn->State == TCPCONNSTATE_OPENED )
        	len = ksock_send( Conn->sock, Pkt->Buf, Pkt->Len );
        else
        	len = -1;

        Pkt->Len = (len < 0) ? 0 : len;

		/* send packet completion to application */
        if( Appl->Func.EventHandler )
        {
            TCPEVENTINFO  Event;

            Event.Appl = Appl;
            Event.Code = TCPEVENT_SENDCOMP;
            Event.Conn = (HANDLE)Conn;
            Event.Ctx  = Conn->UserCtx;
            Event.Data.SendComp.Pkt = Pkt;
            Event.Data.SendComp.Status = ( len < 0 ) ? len : 0;

            Appl->Func.EventHandler( &Event );
        }

		/* get next packet from send queue */
        spin_lock_irqsave( &((( struct LockSet *)Appl->lock)->lock), flags);
		Pkt = (PTCPPKT)ListPop( &Appl->SndQueue );
        spin_unlock_irqrestore( &((( struct LockSet *)Appl->lock)->lock), flags);
    }
}

void KsockTcpRcvPkt( PTCPAPPL Appl, HANDLE hConn, PTCPPKT Pkt)
{
    unsigned long flags;
    PTCPCONN  Conn  = ( PTCPCONN ) hConn;

    Pkt->Conn = Conn;

    spin_lock_irqsave( &((( struct LockSet *)Conn->lock)->lock), flags);
    ListAppend( &Conn->RcvQueue, &Pkt->Next );
    spin_unlock_irqrestore( &((( struct LockSet *)Conn->lock)->lock), flags);

	if ( Conn->State == TCPCONNSTATE_OPENED)
	    up( Conn->receiver_sem);
	else
	{
		Conn->DoRcvErr = TRUE;
        _KsockTcpSignalWork( Appl);
	}
}
