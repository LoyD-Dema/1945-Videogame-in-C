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
#pragma endregion // Queue


#pragma region VectorList


typedef struct VectorList {
    void* items;
    size_t count;
    size_t capacity;
    size_t itemSize;
}VectorList_t;

void myCol_CreateVectorList(size_t itemSize, VectorList_t* outV);
void myCol_AddToVectorList(VectorList_t* v, void* item);
void myCol_RemoveItemFromVectorList(VectorList_t* v, void* item, bool (*comparator)(const void*, const void*));
void myCol_RemoveItemAtVectorList(VectorList_t* v, size_t index);
bool myCol_GetItemFromVectorList(VectorList_t* v, size_t index, void* outItem);
void myCol_DestroyVectorList(VectorList_t* v);

size_t myCol_VectorListCount(VectorList_t* v);
size_t myCol_VectorListCapacity(VectorList_t* v);


#pragma endregion // VectorList


#endif // MY_COLLECTION_H