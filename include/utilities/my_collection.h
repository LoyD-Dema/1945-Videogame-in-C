#ifndef MY_COLLECTION_H
#define MY_COLLECTION_H

#include <stdbool.h>


#pragma region Queue
typedef struct Queue {
    void* items;
    size_t count;
    size_t capacity;
    size_t itemSize;
    size_t tail;
    size_t head;
} Queue_t;

void myCol_CreateQueue(size_t itemSize, Queue_t* outQ);
void myCol_Enqueue(Queue_t* q, void* item);
bool myCol_Dequeue(Queue_t* q, void* outItem);
void myCol_DestroyQueue(Queue_t* q);

size_t myCol_QueueCount(Queue_t* q);
size_t myCol_QueueCapacity(Queue_t* q);

#endif // MY_COLLECTION_H