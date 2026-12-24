/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_sysi.c 1.9 2006/02/20 15:46:49Z broesicke Draft $

    $Id: d2l_sysi.c 1.9 2006/02/20 15:46:49Z broesicke Draft $

    $Log: d2l_sysi.c $
    Revision 1.9  2006/02/20 15:46:49Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.8  2006/02/16 18:00:32Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.7  2005/06/29 08:38:45Z  broesicke
    SVN-Abgleich
    Revision 1.6  2005/06/21 13:53:44Z  strevisany
    Revision 1.5  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.4  2005/03/17 10:24:53Z  broesicke
    d3n_send.h nur für NT
    Revision 1.3  2005/03/17 10:20:01Z  broesicke
    Revision 1.2  2005/03/17 10:10:19Z  broesicke
    Revision 1.1  2005/03/17 09:49:26Z  broesicke
    Initial revision
    Revision 1.4  2005/03/17 09:14:30Z  broesicke
    Revision 1.3  2005/03/16 06:51:41Z  broesicke
    dtrace
    Revision 1.2  2005/02/10 10:11:52Z  MPlein
    Neu von Bernd/Nils

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "frmcodec.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2l.h"
#include "d2_error.h"

#include "lower.h"
#include "d2_debug.h"
#include "trace.h"
#include "e1.h"
#include "basetype.h"
#include "messages.h"

#include "d2l_sysi.h"

#if defined(D2L_NT)

#include "d3n_send.h"

unsigned int BKanalBlockSize;
unsigned int DKanalBlockSize;

static struct _kanal_transfer *gpTransferListHead;

#if defined(TRACE_ALLOC)
int n_pending_transfer_bufs = 0;
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Init(unsigned int BSize, unsigned int DSize)
{
#if !defined (NDEBUG)
    CA_PRINTF("Transfer_Init\n");
#endif
    BKanalBlockSize = BSize;
    DKanalBlockSize = DSize;

    gpTransferListHead = NULL;

#if defined(TRACE_ALLOC)
    n_pending_transfer_bufs = 0;
#endif
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Exit( void )
{
    struct _kanal_transfer *pTransferList = NULL;
#if !defined(NDEBUG)    
    int Linked = 0;
#endif
#if defined(TRACE_ALLOC)
    DBG( DID_INF, ( "Transfer_EXIT: (pending buffers: %d)", n_pending_transfer_bufs ));
    n_pending_transfer_bufs = 0;
#endif
 
    DBG( DID_INF, ( "Transfer_Exit()\n" ));

    while ( gpTransferListHead != NULL )  /* wird in Transfer_UNLINK gesetzt */ 
    {
        pTransferList = gpTransferListHead;
        pTransferList->Header.Link = 1;
        Transfer_Unlink( pTransferList );
#if !defined(NDEBUG)    
        Linked++;
#endif
    };
#if !defined(NDEBUG)    
    DBG( DID_ERR, ( "Transfer_Exit: %d buffers where released ...", Linked ));
#endif
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (TRANSFER_DEBUG) && !defined (NDEBUG)
struct _kanal_transfer *_Transfer_Alloc(char *file, unsigned line)
#else
struct _kanal_transfer *Transfer_Alloc(void)
#endif
{
    struct _kanal_transfer *pTransfer;

    pTransfer = (struct _kanal_transfer*)MEM_SubAlloc(0, sizeof(struct _kanal_transfer) + DKanalBlockSize);
#if defined (TRANSFER_DEBUG) && !defined (NDEBUG)
    CA_PRINTF("Transfer_Alloc(%p) %s(%u)\n", pTransfer, file, line);
#endif
    if ( pTransfer == NULL )
    {
        DBG( DID_ERR, ( "Transfer_ALLOC: memory allocation failed" ));
        return NULL;
    }
    /* memset( pTransfer, 0, sizeof(struct _kanal_transfer )); */
    pTransfer->Header.Link    = 1;
    pTransfer->Header.DataLength = 0;
    pTransfer->Header.Next = pTransfer->Header.Previous = NULL;

    /* on top of list */ 
    EnterCritical(  );
    pTransfer->Header.Next = gpTransferListHead;
    if ( gpTransferListHead )
        gpTransferListHead->Header.Previous = pTransfer;
    gpTransferListHead = pTransfer;
    LeaveCritical(  );

#if defined(TRACE_ALLOC)
    n_pending_transfer_bufs++;
    DBG( DID_INF, ( "Transfer_ALLOC: now %d buffers pending", n_pending_transfer_bufs ));
#endif
    return pTransfer;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Link(struct _kanal_transfer *Transfer)
{
    Transfer->Header.Link++;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Unlink(struct _kanal_transfer *Transfer)
{
    assert( Transfer != NULL );
    assert( NULL != gpTransferListHead );
    if ( NULL == gpTransferListHead || NULL == Transfer )
    {
        DBG( DID_ERR, ( "Transfer_UNLINK: FATAL ERROR" ));
        return ;
    }

    EnterCritical();
    if ( --Transfer->Header.Link == 0 )
    {
        if ( Transfer->Header.Next )
            Transfer->Header.Next->Header.Previous = Transfer->Header.Previous;
        if ( Transfer->Header.Previous )
            Transfer->Header.Previous->Header.Next = Transfer->Header.Next;
        else
            gpTransferListHead = Transfer->Header.Next;

        MEM_SubFree(0, Transfer);
        Transfer = NULL;
#if defined(TRACE_ALLOC)
        assert( n_pending_transfer_bufs > 0 ) ;
        n_pending_transfer_bufs--;
        DBG( DID_INF, ( "Transfer_UNLINK: yet %d buffers pending", n_pending_transfer_bufs ));
#endif        
    }
    LeaveCritical();
    return ;
}
#endif /* #if defined(D2L_NT) */

#if !defined(KILL_NT_MODE)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _kanal_transfer *alloc_transfer_buf( void )
{
    struct _kanal_transfer *p_transfer = NULL;
#if defined(C_PASSIV)
    p_transfer = Transfer_Alloc( );
#else
    p_transfer = Transfer_Alloc( &DKanalTransferPool, NU_SUSPEND );
#endif    
    ASSERT( p_transfer != NULL );
    if ( p_transfer == NULL )
    {
        STOP(( "Transfer_Alloc failed!" ));
        return NULL; 
    }
    p_transfer->Header.Kanal      = DKANAL_KENN;

#if !defined(ALADIN4) && 0
    p_transfer->Header.Kontroller = 0;
#endif 

    p_transfer->Header.DataLength = 0;

    return p_transfer; 
}

#endif /* #if !defined(KILL_NT_MODE) */

static unsigned NUR_FUER_DEN_COMPILER __attribute__((unused));
