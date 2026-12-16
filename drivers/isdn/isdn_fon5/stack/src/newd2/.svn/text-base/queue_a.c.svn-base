/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/queue_a.c 1.6 2006/02/20 15:46:50Z broesicke Draft $

    $Id: queue_a.c 1.6 2006/02/20 15:46:50Z broesicke Draft $

    $Log: queue_a.c $
    Revision 1.6  2006/02/20 15:46:50Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.5  2006/02/16 18:00:34Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.4  2005/10/20 12:18:12Z  strevisany
    Revision 1.3  2005/06/29 08:38:48Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:37Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:49:21Z  broesicke
    Initial revision
    Revision 1.3  2005/03/10 17:06:24Z  strevisany
    Revision 1.2  2005/02/10 10:12:04Z  MPlein
    Neu von Bernd/Nils
    Revision 1.12  2004/12/22 07:47:46Z  broesicke
    LAPB
    Revision 1.11  2004/12/10 11:46:00Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.10  2004/11/18 14:14:14Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.9  2004/11/18 07:15:07Z  broesicke
    Revision 1.8  2004/10/29 09:26:31Z  broesicke
    network side, TEI verify
    Revision 1.7  2004/10/20 12:38:07Z  broesicke
    Revision 1.6  2004/09/15 06:27:10Z  broesicke
    Revision 1.5  2004/06/03 10:49:18Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.4  2004/06/01 11:49:34Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.3  2004/05/26 11:20:19Z  broesicke
    Revision 1.2  2004/05/26 08:13:47Z  broesicke
    Revision 1.1  2004/05/24 08:36:05Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/* queue with dynamically created circular double linked list 
 * handling I-frames from D3 to D2 ...
*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "frmcodec.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "eventhdl.h"
#include "d2_error.h"
#include "queue_a.h"

#include "d2_debug.h"

#if !defined(NDEBUG) && 0
#define DEBUG_IQUEUE
#endif


#if defined(DEBUG_IQUEUE)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void queue_trace( char *p_context, s_queue *p_queue, int level )
{
    int i;
	s_node *p_node = NULL;
    char buf[0x100] = "";

    ASSERT( p_queue != NULL );
	p_node = p_queue->p_write;

    if ( p_context == NULL ) 
        p_context = "???";

    DBG( level, ( "[IQUEUE] ( %s ) frms_to_send: %d, frms_to_ackn: %d", p_context, p_queue->frms_to_send, p_queue->frms_to_ackn ));

    for ( i=0; i<p_queue->nnodes; i++ )
    {
        buf[0] = '\0';
        if ( p_node->p_data != NULL )
        {
            ASSERT( p_node->p_data->Data != NULL );
            print_hex_buf( buf, sizeof( buf )-1, p_node->p_data->Data, p_node->p_data->Header.DataLength );
        }
        DBG( level, ( "[IQUEUE] node: 0x%08X = %s", ( unsigned int ) p_node, buf ));
        p_node = p_node->p_next;
    }
    DBG( level, ( "[IQUEUE] p_write: 0x%08X", ( unsigned int ) p_queue->p_write ));
    DBG( level, ( "[IQUEUE] p_read:  0x%08X", ( unsigned int ) p_queue->p_read ));
}
#endif    

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL queue_create( s_queue *p_queue, unsigned nnodes )
{
	s_node *p_node = NULL, *p_prev, *p_first = NULL;
	DWORD i;

    ASSERT( p_queue != NULL );
    ASSERT( nnodes > 0 );
    if ( 0 == nnodes )
        return FALSE;

	p_prev = NULL;
    
    p_queue->nnodes = nnodes;
	for ( i=0; i<nnodes; i++ )
	{	
		p_node = MALLOC( sizeof( s_node ));
		if ( p_node == NULL )
        {   
            STOP(("Memory allocation failed"));
			return FALSE;
        }    
		p_node->p_next = NULL;
        p_node->p_data = NULL;
        p_node->p_prev = p_prev;
		if ( p_prev )
        {
			p_prev->p_next = p_node;
        }
		else
        {   /* keep first in list to complete circle at end */
			p_first = p_node;
        }    
		p_prev = p_node;
	}

    p_node->p_next = p_first;
    p_first->p_prev = p_node;
    p_queue->p_write = p_queue->p_read = p_first;

    p_queue->frms_to_send = 0;
    p_queue->frms_to_ackn = 0;

#if defined(DEBUG_IQUEUE)
    queue_trace( "queue_create finished ...", p_queue, DID_TRC );
#endif         
     return TRUE;
}

#if defined(D2L_NT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void queue_remove( s_queue *p_queue )
{
	s_node *p_node;
	s_node *p_free;

    ASSERT( p_queue != NULL );

#if defined(DEBUG_IQUEUE)
    queue_trace( "queue_remove", p_queue, DID_TRC );
#endif         
    p_node = p_queue->p_read;
    if (p_node != NULL && p_node->p_prev != NULL)
    {   /* break up the circle to terminate the loop */
        p_node->p_prev->p_next = NULL;
    }
    while( p_node )
    {
        p_free = p_node;
        p_node = p_node->p_next;
        FREE( p_free );
    }
	p_queue->p_read = NULL;
	p_queue->p_write = NULL;
    p_queue->frms_to_send = 0;
    p_queue->frms_to_ackn = 0;

    return;
}
#endif /* defined(D2L_NT) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void queue_discard( s_queue *p_queue )
{
    s_node *p_node;
    ASSERT( p_queue != NULL );

#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_discard", p_queue, DID_TRC );
#endif         
    EnterCritical( );
    p_node = p_queue->p_read;
    do 
    {
        if ( p_node->p_data != NULL )
        {
            if ( p_node->p_data->Header.Link > 0 )
            {
                p_node->p_data->Header.Link = 1;
                Transfer_Unlink( p_node->p_data );
                p_node->p_data = NULL;
            }
            else
            {
                DBG( DID_ERR, ( "queue_discard: invalid transfer in queue" ));
            }
        }
        p_node = p_node->p_next;
    }
    while ( p_node != p_queue->p_read );

    p_queue->frms_to_send = 0;
    p_queue->frms_to_ackn = 0;
    p_queue->p_read = p_queue->p_write;
    LeaveCritical( );
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL queue_write( s_queue *p_queue, struct _kanal_transfer *p_data )
{
    ASSERT( p_data != NULL );
    ASSERT( p_data->Header.DataLength > 0 ); 
    ASSERT( p_queue != NULL );
    ASSERT( p_queue->p_write != NULL );

#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_write", p_queue, DID_TRC );
#endif         
    EnterCritical( );
    if (( p_queue->frms_to_send + p_queue->frms_to_ackn ) < p_queue->nnodes )
    {
        Transfer_Link( p_data );
        ASSERT( p_queue->p_write->p_data == NULL );
        p_queue->p_write->p_data = p_data;
        p_queue->p_write = p_queue->p_write->p_next;
        p_queue->frms_to_send++;
        LeaveCritical( );
        return TRUE;
        
    }
    else
    {
        LeaveCritical( );
        D2L_SYSTEM_ERROR( ERR_IQUEUE, 0, 0 );
    }    
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * entry is removed completly from queue
\*-------------------------------------------------------------------------------------*/
BOOL queue_ackn( s_queue *p_queue )
{
    ASSERT( p_queue != NULL );
    ASSERT( p_queue->p_read != NULL );

#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_ackn", p_queue, DID_TRC );
#endif         
    EnterCritical( );
    if ( p_queue->frms_to_ackn == 0 )
    {
        /*--- DBG( DID_WAR, ( "nothing to ackn." )); ---*/
        LeaveCritical( );
        return FALSE;
    }    
    else
    {
        DBG( DID_TRC, ( "frame ackn. in IQUEUE" ));
        ASSERT( p_queue->p_read->p_prev->p_data != NULL );
        if ( p_queue->p_read->p_prev->p_data != NULL )
            Transfer_Unlink( p_queue->p_read->p_prev->p_data );
        --p_queue->frms_to_ackn;
        p_queue->p_read->p_prev->p_data = NULL;
        LeaveCritical( );

        return TRUE;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DWORD queue_get_frms_to_send( s_queue *p_queue )
{
    ASSERT( p_queue != NULL );

    return p_queue->frms_to_send ;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *queue_get_next( s_queue *p_queue )
{
    void *p_data;
    ASSERT( p_queue != NULL );

#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_get_next", p_queue, DID_TRC );
#endif         
    EnterCritical( );
    if ( p_queue->frms_to_send > 0 )
    {
        p_data = p_queue->p_read->p_data;
        ASSERT( p_data != NULL );
        --p_queue->frms_to_send;
        ++p_queue->frms_to_ackn;
        p_queue->p_read = p_queue->p_read->p_next;
        LeaveCritical( );
        return p_data;
    }
    LeaveCritical( );
    return NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _kanal_transfer *queue_get_pending( s_queue *p_queue )
{
    ASSERT( p_queue != NULL );
   
    /* k = 1 -> must be previous entry */
#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_get_pending", p_queue, DID_TRC );
#endif         
    if ( p_queue->frms_to_ackn > 0 )
    {
        struct _kanal_transfer *p_transfer;

        p_transfer = p_queue->p_read->p_prev->p_data;
        ASSERT( p_transfer != NULL );

        return p_transfer;
    }
    return NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL queue_backstep( s_queue *p_queue )
{
    ASSERT( p_queue != NULL );

#if defined(DEBUG_IQUEUE)
     queue_trace( "queue_backstep", p_queue, DID_TRC );
#endif         
    EnterCritical( );
    if ( p_queue->frms_to_ackn > 0 )
    {
        p_queue->p_read = p_queue->p_read->p_prev;
        ++p_queue->frms_to_send;
        --p_queue->frms_to_ackn;
        LeaveCritical( );
        return TRUE;
    }
    LeaveCritical( );
    return FALSE;
}
