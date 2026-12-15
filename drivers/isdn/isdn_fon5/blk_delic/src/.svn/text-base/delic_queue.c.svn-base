/*--------------------------------------------------------------------------------------*\
 * queue utilizing linux kernel struct list_head
\*-------------------------------------------------------------------------------------*/

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_hdlc.h"
#include "delic_vip.h"
#include "blk_gen.h"

#include "delic_debug.h"

#include "debug.h"

#if !defined(NDEBUG)
/* #define DEBUG_QUEUE */
#endif

#if defined(DEBUG_QUEUE)
#define N_BUF_MAX 3
#define DBG_HEAD "[QUEUE] "
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dq_trace( char *p_context, dq_t *p_queue, int level )
{
    int i;
    unsigned n, n_nodes; 
	node_t *p_node = NULL;
    struct list_head *p_list;
    char buf[0x100] = "";
    struct _kanal_transfer *p_tbuf;

    if ( _ASSERT( p_queue != NULL ))
        return ;
	p_node = list_entry( p_queue->p_write, node_t, list );

    if ( p_context == NULL ) 
        p_context = "???";

    DBG( level, ( HEAD_F "( %s ) n_data: %d, free: %d"_LF_, p_context, p_queue->n_data, p_queue->n_nodes - p_queue->n_data ));

    p_list = p_queue->p_read; 
    n_nodes = p_queue->n_data;
    while ( n_nodes )
    {
        p_node = list_entry( p_list, node_t, list );
        if ( _ASSERT( NULL != p_node ))
            return ;
        p_tbuf = p_node->p_data;
        if ( _ASSERT( NULL != p_tbuf ))
            return ;
        n = p_tbuf->Header.DataLength < N_BUF_MAX ? p_tbuf->Header.DataLength : N_BUF_MAX; 
        for ( i=0; i<n; i++ )
        {
            sprintf( &buf[i*5], "%#x ", p_tbuf->Data[i] );
        }
        p_list = p_list->next;
        if ( p_list == &p_queue->list ) /* skip list head */ 
            p_list = p_list->next;
        n_nodes--;
    }
}
#endif    
/*-------------------------------------------------------------------------------------*\
 * return: 0 if error
\*-------------------------------------------------------------------------------------*/
int dq_create( dq_t *p_queue, unsigned n_nodes )
{
	node_t *p_node = NULL;
	int i;

    if ( _ASSERT( n_nodes > 0 && p_queue != NULL ))
        return 0;

    EnterCritical(  );
    INIT_LIST_HEAD( &p_queue->list );
	p_queue->n_data = 0;
	for ( i=0; i<n_nodes; i++ )
	{	
		p_node = MALLOC( sizeof( node_t ));
        if ( _ASSERT( NULL != p_node ))
            return 0;
        p_node->p_data = NULL;
        list_add( &p_node->list, &p_queue->list );
	}
    p_queue->n_nodes = i;
    p_queue->p_read = p_queue->p_write = p_queue->list.next;
    LeaveCritical(  );

    DBG( TRC_INIT, ( HEAD_F "done." _LF_, HEAD ));

#if defined(DEBUG_QUEUE)
    dq_trace( __FUNCTION__, p_queue, TRC );
#endif         
    return 1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dq_exit( dq_t *p_queue )
{
	node_t *p_node;
    struct list_head *p_pos, *p_next;

    if ( _ASSERT( p_queue != NULL ))
        return ;

#if defined(DEBUG_QUEUE)
    dq_trace( __FUNCTION__, p_queue, TRC );
#endif         
    EnterCritical(  );
    list_for_each_safe( p_pos, p_next, &p_queue->list )
    {
		 p_node = list_entry( p_pos, node_t, list );
		 list_del( p_pos );
		 FREE( p_node );
	}
	p_queue->n_data = 0;
	p_queue->n_nodes = 0;
	p_queue->p_read = NULL;
	p_queue->p_write = NULL;
	p_queue->list.prev = NULL;
	p_queue->list.next = NULL;
    LeaveCritical(  );

    DBG( TRC, ( HEAD_F "done." _LF_, HEAD ));

    return;
}
/*-------------------------------------------------------------------------------------*\
 * write to end of queue
\*-------------------------------------------------------------------------------------*/
void dq_write( dq_t *p_queue, void *p_data )
{
    node_t *p_node;
    if ( _ASSERT( p_data != NULL ))
        return ;
    if ( _ASSERT( p_queue != NULL ))
        return ;

    /* DBG( TRC, ( HEAD_F "event: 0x%X" _LF_, HEAD, ( unsigned int ) p_data )); */

    EnterCritical( );
    if ( p_queue->n_data < p_queue->n_nodes )
    {
        p_node = list_entry( p_queue->p_write, node_t, list );
        p_node->p_data = p_data;
        p_queue->n_data++;
        /* attention for traversing over list_head */
        if ( &p_queue->list == p_queue->p_write->next )
            p_queue->p_write = p_queue->list.next;
        else
            p_queue->p_write = p_queue->p_write->next;
    }
    else
    {
        DBG( ERR, ( HEAD_F " error, queue full"_LF_, HEAD ));
    }
    LeaveCritical( );
#if defined(DEBUG_QUEUE)
     dq_trace( "write complete", p_queue, TRC );
#endif         
    return;
}
/*-------------------------------------------------------------------------------------*\
 * write to top of queue -> insert on p_queue->p_read
\*-------------------------------------------------------------------------------------*/
void dq_write_head( dq_t *p_queue, void *p_data )
{
    struct list_head *p_pre_read;
    node_t *p_node;

    if ( _ASSERT( p_data != NULL ))
        return ;
    if ( _ASSERT( p_queue != NULL ))
        return ;

    EnterCritical( );
    if ( p_queue->n_data < p_queue->n_nodes )
    {
        p_pre_read = p_queue->p_read->prev;
        if ( p_pre_read == &p_queue->list )         /* skip list head */ 
            p_pre_read = p_pre_read->prev;
        p_node = list_entry( p_pre_read, node_t, list );
        p_node->p_data = p_data;
        p_queue->n_data++;
        p_queue->p_read = p_pre_read;
    }
    else
    {
        DBG( ERR, ( HEAD_F "refused, queue full"_LF_, HEAD ));
    }
    LeaveCritical( );
#if defined(DEBUG_QUEUE)
    dq_trace( "writing complete", p_queue, TRC );
#endif         
    return;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *dq_read( dq_t *p_queue )
{
    node_t *p_node;
    void *p_data = NULL;
    
    if ( _ASSERT( p_queue != NULL ))
        return NULL;

    if ( p_queue->n_data > 0 )
    {
        EnterCritical( );
        p_node = list_entry( p_queue->p_read, node_t, list );
        if ( _ASSERT( p_node != NULL ))
            return NULL;
        p_data = p_node->p_data;
        if ( _ASSERT( p_data != NULL ))
            return NULL;
        p_node->p_data = NULL;
        --p_queue->n_data;
        /* attention for traversing over list_head */
        if ( &p_queue->list == p_queue->p_read->next )
            p_queue->p_read = p_queue->list.next;
        else
            p_queue->p_read = p_queue->p_read->next;
        LeaveCritical( );
        /* DBG( TRC, ( HEAD_F "event: 0x%X" _LF_, HEAD, ( unsigned int ) p_data )); */
        return p_data;
    }
#if defined(DEBUG_QUEUE)
     dq_trace( "reading complete", p_queue, TRC );
#endif         
    return NULL;
}

