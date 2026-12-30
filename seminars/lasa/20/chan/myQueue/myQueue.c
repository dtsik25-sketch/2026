#include "myQueue.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void queueInit(Queue *queue, int elemSize) {
    assert(queue);
    assert(elemSize > 0);
    queue->elemSize = elemSize;
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
}

void enQueue(Queue *queue, void *elem) {
    assert(queue && elem);
    Node *newNode = malloc(sizeof(Node));
    assert(newNode);
    newNode->elem = malloc(queue->elemSize);
    assert(newNode->elem);
    newNode->next = NULL;
    memcpy(newNode->elem, elem, queue->elemSize);

    if(queue->size == 0) {
        queue->head = newNode;
    }
    if(queue->tail != NULL) {
        queue->tail->next = newNode;
    }
    
    queue->tail = newNode;
    queue->size++;
}

void deQueue(Queue *queue, void *elem) {
    assert(queue);
    assert(queue->size);
    assert(elem != NULL);
    Node* toFree = queue->head;
    memcpy(elem, toFree->elem, queue->elemSize);
    queue->head = queue->head->next;

    if(queue->size == 1) {
        queue->tail = NULL;
    }

    free(toFree->elem);
    free(toFree);

    queue->size--;
}

void queueDestroy(Queue *queue) {
    assert(queue);
    for(int i = 0; i < queue->size; i++) {
        Node *next = queue->head->next;
        free(queue->head->elem);
        free(queue->head);
        queue->head = next;
    }
    queue->tail = NULL;
    queue->size = 0;
    queue->elemSize = 0;
}