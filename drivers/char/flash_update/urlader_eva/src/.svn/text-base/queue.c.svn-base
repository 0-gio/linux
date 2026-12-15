/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "sysdefs.h"
#include "urlader_config.h"
#include "memory.h"
#include "queue.h"
#include "hw.h"

#include "main.h"

#ifndef NDEBUG
/*--- #define DEBUG_QUEUE ---*/
#endif

#ifndef FLASH_UPDATE_DRIVER
/*--- Queues zum senden und empfangen von Daten ---*/
Queue   free_Queue;
extern  Queue timer_Queue;

/*--- Buffer des UR8 muessen aligned sein ---*/
Item __attribute__ ((aligned(128)))Queue_buffer[MAX_BUFFERS];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
Item *Dequeue_Buffer_Tail(Queue *queue) {

    Item *tmp = NULL, *prev = NULL;

    /*--- kein Element in der Queue ---*/
    if (queue->head) {
        /*--- nur ein Element in der Queue ---*/
        if (queue->head == queue->tail) {
            tmp = queue->head;
            queue->head = queue->tail = NULL;
        } else {
            /*--- es gibt mehrere Elemente ---*/
            tmp = queue->head;
            while (tmp != queue->tail) {
                prev = tmp;
                tmp = tmp->next;
            }
            prev->next = NULL;
            queue->tail = prev;
        }
        queue->size--;
    }
    return tmp;

}
#endif /*--- #ifndef FLASH_UPDATE_DRIVER ---*/

/*------------------------------------------------------------------------------------------*\
 * queued immer das erste Element aus
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG_QUEUE)
Item *_Dequeue_Buffer(Queue *queue, unsigned int Line, unsigned char *File) {
#else/*--- #if defined(DEBUG_QUEUE) ---*/
Item *Dequeue_Buffer(Queue *queue) {
#endif/*--- #else ---*//*--- #if defined(DEBUG_QUEUE) ---*/

    Item *tmp = NULL;
#ifdef DEBUG_QUEUE
    Item *old_head = queue->head;
#endif
    
    if (queue->head) {
        tmp = queue->head;
        queue->head = tmp->next;
        tmp->next = NULL;

        if (!queue->head)
            queue->tail = NULL;

#ifndef FLASH_UPDATE_DRIVER
        /*--- eine Extrabehandlung für die free_Queue ---*/
        if (queue == &free_Queue) {
#ifdef DEBUG_QUEUE
            memset(tmp->Data, 0, BUFFER_DATA_SIZE);
#endif
            tmp->Buffer.Dword = tmp->UserDataLen = 0;
            tmp->dest_Queue = &free_Queue;      /*--- nach dem Senden kommt das Packet in diese Queue ---*/ 
            tmp->pData = tmp->Data;             /*--- wenn nichts anderes angegeben wird ---*/
        }
        queue->size--;
    } else if (queue == &free_Queue) {
        DebugPrintf("<[Dequeue] from free_Queue no buffer>\n");
        /*--- while (1); ---*/
        reboot();
#endif /*--- #ifndef FLASH_UPDATE_DRIVER ---*/
    }
#ifdef DEBUG_QUEUE
    if (tmp)
        DebugPrintf("[Dequeue] %s index %d type %x %s:%u\n", queue->name, tmp->index, tmp->type, File, Line);
    if ((!queue->head) && (queue == &free_Queue)) {
        DebugPrintf("head == 0 old_head %x\n", old_head);
        DebugPrintf("size %d tail 0x%x\n", queue->size, queue->tail);
    }
#endif
    return tmp;
}

/*------------------------------------------------------------------------------------------*\
 * queued ein Element am Ende der Liste ein
\*------------------------------------------------------------------------------------------*/
#if defined(DEBUG_QUEUE)
void _Enqueue_Buffer(Queue *queue, Item *buffer, unsigned int Line, unsigned char *File) {
#else/*--- #if defined(DEBUG_QUEUE) ---*/
void Enqueue_Buffer(Queue *queue, Item *buffer) {
#endif/*--- #else ---*//*--- #if defined(DEBUG_QUEUE) ---*/

#ifdef DEBUG_QUEUE
    DebugPrintf("[Enqueue %s %s:%u]", queue->name, File, Line);
#endif

    buffer = (Item *)CACHED(buffer);
    if (buffer) {
        buffer->next = NULL;
        if (!queue->head) {
            queue->head = buffer;
        } else {
            queue->tail->next = buffer;
        }
        queue->tail = buffer;
        queue->size++;
#ifdef DEBUG_QUEUE
        DebugPrintf("index %d type %x\n", buffer->index, buffer->type);
#endif
    }
#ifdef DEBUG_QUEUE
    else
        DebugPrintf("<no buffer>\n");
#endif
    if((queue->size > 1) && (queue->head == queue->tail))
        DebugPrintf("QueueError: tail == head\n");
    return;
}

#ifndef FLASH_UPDATE_DRIVER
/*------------------------------------------------------------------------------------------*\
 * initialisiert die free_Queue
\*------------------------------------------------------------------------------------------*/
unsigned int init_queue(void) {

    int i;

    free_Queue.head = free_Queue.tail = NULL;
    free_Queue.size = 0;
#ifdef QUEUE_NAME
    free_Queue.name = "free_Queue";
#endif

    for (i=0; i<MAX_BUFFERS; i++) {
#ifdef DEBUG_QUEUE
        DebugPrintf("Queue_init ");
#endif
        Queue_buffer[i].index = i;
        Queue_buffer[i].Buffer.Dword = 0;
        Queue_buffer[i].pData = Queue_buffer[i].Data;
        
        Enqueue_Buffer(&free_Queue, &Queue_buffer[i]);
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * queued alle Elemente in die free_Queue
\*------------------------------------------------------------------------------------------*/
void Free_Queue(Queue *queue) {

    Item *buffer;
    
    while ((buffer = Dequeue_Buffer(queue)) != NULL) {
        Enqueue_Buffer(&free_Queue, buffer);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Enqueue_Message(Queue *queue, Queue *DataHandler, unsigned short type, unsigned char *data, int len) {

    Item    *buffer = Dequeue_Buffer(&free_Queue);
    
    if (buffer) {
        buffer->DataHandler = DataHandler;
        buffer->type = type;
        if (data) {
            memcpy(buffer->pData, data, len);
        }
        Enqueue_Buffer(queue, buffer);
    }
#ifdef DEBUG_QUEUE
    else {
        DebugPrintf("[Enqueue_Message]<no buffer>\n");
        while (1);
    }
#endif
    return;

}
#endif /*--- #ifndef FLASH_UPDATE_DRIVER ---*/

