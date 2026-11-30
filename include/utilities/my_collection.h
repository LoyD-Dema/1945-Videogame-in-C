#ifndef MY_COLLECTION_H
#define MY_COLLECTION_H

#include <stdbool.h>

typedef struct Queue Queue_t;
void myCol_CreateQueue(size_t itemSize, Queue_t* outQ);
void myCol_CreateQueue_Enqueue(Queue_t* q, void* item);
bool myCol_CreateQueue_Dequeue(Queue_t* q, void* outItem);
size_t myCol_QueueCount(Queue_t* q);
void myCol_DestroyQueue(Queue_t* q);


#endif // MY_COLLECTION_H