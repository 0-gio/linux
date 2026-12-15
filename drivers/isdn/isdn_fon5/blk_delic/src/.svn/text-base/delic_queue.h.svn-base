/*--------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#ifndef QUEUE_H
#define QUEUE_H

#include <linux/list.h>

typedef struct _node
{
    struct list_head list;
    void *p_data;
} node_t;

/* admin of queue */
typedef struct _queue   
{
	struct list_head list;
	struct list_head *p_write;
	struct list_head *p_read;
    unsigned int n_nodes;   /* depth of queue */ 
    unsigned int n_data;    /* number of data pointer currently in queue */ 
} dq_t;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int dq_create( dq_t *p_queue, unsigned n_nodes );
void dq_exit( dq_t *p_queue );
void *dq_read( dq_t *p_queue );
void dq_write( dq_t *p_queue, void *p_data );
void dq_write_head( dq_t *p_queue, void *p_data );

#define Q_CREATE( q, n )            dq_create( q, n )
#define Q_ENQUEUE( q, p_data )      dq_write( q, ( void * ) p_data )
#define Q_ENQUEUE_HEAD( q, p_data ) dq_write_head( q, ( void * ) p_data )
#define Q_DEQUEUE( q )              dq_read( q )
#define Q_EXIT( q )                 dq_exit( q )

#endif /* QUEUE_H */
