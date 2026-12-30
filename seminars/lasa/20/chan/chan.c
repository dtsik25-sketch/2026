#include "chan.h"

#include <stdlib.h>
#include <assert.h>

void chanInit(chan_t *chan, int elem_size, int buffer_size)
{
    chan->queue = malloc(sizeof(Queue));
    assert(chan->queue);
    queueInit(chan->queue, elem_size);
    chan->buffer_size = buffer_size;
    sem_init(&chan->sem_recv, 0, 0);
    sem_init(&chan->sem_send, 0, buffer_size);
    pthread_mutex_init(&chan->lock, NULL);
}

void chanSend(chan_t *chan, void *elem)
{
    sem_wait(&chan->sem_send);
    pthread_mutex_lock(&chan->lock);
    enQueue(chan->queue, elem);
    pthread_mutex_unlock(&chan->lock);
    sem_post(&chan->sem_recv);
}

void chanRecv(chan_t *chan, void *elem)
{
    if(chan->buffer_size == 0) {
        sem_post(&chan->sem_send);
    }
    sem_wait(&chan->sem_recv);
    pthread_mutex_lock(&chan->lock);
    deQueue(chan->queue, elem);
    pthread_mutex_unlock(&chan->lock);
    if(chan->buffer_size != 0) {
        sem_post(&chan->sem_send);
    }  
}

void chanDestroy(chan_t *chan)
{
   queueDestroy(chan->queue);
   free(chan->queue);
   chan->queue =  NULL;
   sem_destroy(&chan->sem_recv);
   sem_destroy(&chan->sem_send);
   pthread_mutex_destroy(&chan->lock);
}
