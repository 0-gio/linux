/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/queue_a.h 1.3 2005/06/29 08:38:48Z broesicke Draft $

    $Id: queue_a.h 1.3 2005/06/29 08:38:48Z broesicke Draft $

    $Log: queue_a.h $
    Revision 1.3  2005/06/29 08:38:48Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:37Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:40Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:12:04Z  MPlein
    Neu von Bernd/Nils
    Revision 1.7  2004/12/22 07:47:41Z  broesicke
    LAPB
    Revision 1.6  2004/11/18 14:14:09Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.5  2004/06/03 10:49:45Z  broesicke
    angepasst an struct _kanal_transfer *
    Revision 1.4  2004/06/01 11:49:32Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.3  2004/05/28 12:30:49Z  broesicke
    Revision 1.2  2004/05/26 11:20:18Z  broesicke
    Revision 1.1  2004/05/24 08:35:30Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef QUEUE_H
#define QUEUE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _node
{
    struct _node *p_prev;
	struct _node *p_next;
    struct _kanal_transfer *p_data;
} s_node;

/* admin of queue */
typedef struct _queue   
{
	s_node *p_write;
	s_node *p_read;
    DWORD   nnodes;
    DWORD   frms_to_send;
    DWORD   frms_to_ackn;
} s_queue;

BOOL queue_create( s_queue *p_queue, unsigned nnodes );
#if defined(D2L_NT) && defined(C_PASSIV)
void queue_remove( s_queue *p_queue );
#endif
void queue_discard( s_queue *p_queue );
DWORD queue_get_frms_to_send( s_queue *p_queue );
BOOL queue_ackn( s_queue *p_queue );
BOOL queue_backstep( s_queue *p_queue );
BOOL queue_write( s_queue *p_queue, struct _kanal_transfer *p_data );
void *queue_get_next( s_queue *p_queue );
struct _kanal_transfer *queue_get_pending( s_queue *p_queue );

#ifdef __cplusplus
}
#endif
#endif /* QUEUE_H */
