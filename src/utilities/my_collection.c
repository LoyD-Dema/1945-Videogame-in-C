#include "my_collection.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


#pragma region Queue

void myCol_CreateQueue(size_t itemSize, Queue_t* outQ)
{
    outQ-> capacity = 8;       // default capacity
    outQ->itemSize = itemSize;
    outQ->count = 0;
    outQ->tail = 0;
    outQ->head = 0;

    outQ->items = malloc(outQ-> capacity * outQ->itemSize); 
}

void myCol_Enqueue(Queue_t* q, void* item)
{
    if(q->tail == q->capacity)  // No room at the end
    {
        if(q->head > 0)         
        {
            // Some free space at the start
            // Move the queue back to the start of the pointer 
            memmove(q->items,
                    (uint8_t*)q->items + q->head * q->itemSize,
                    q->count * q->itemSize);

            q->tail = q->count;
            q->head = 0;
        }
        else
        {
            // The Queue is full

            size_t newCapacity = q->capacity * 2;
            q->items = realloc(q->items, newCapacity * q->itemSize);
            q->capacity = newCapacity;
        }
    }

    // Copy the item to the next slot in the Queue
    memcpy((uint8_t*)q->items + q->tail * q->itemSize, item, q->itemSize);
    ++q->tail;
    ++q->count;
}

bool myCol_Dequeue(Queue_t* q, void* outItem)
{
    if(q->count == 0)
    {
        // No items in the Queue
        return false;
    }

    if(outItem == NULL)
    {
        return false;
    }

    uint8_t* src = (uint8_t*)q->items + q->head * q->itemSize;
    memcpy(outItem, src, q->itemSize);
    ++q->head;
    --q->count;
    
    return true;
}

void myCol_DestroyQueue(Queue_t* q)
{
    free(q->items);
    q->items = NULL;
    q->count = 0;
    q->head = 0;
    q->tail = 0;
    q->itemSize = 0;    
}

size_t myCol_QueueCount(Queue_t* q)
{
    return q->count;
}

size_t myCol_QueueCapacity(Queue_t* q)
{
    return q->capacity;
}

#pragma endregion // Queue

#pragma region VectorList 

struct VectorList {
    void* items;
    size_t count;
    size_t capacity;
    size_t itemSize;
};

void myCol_CreateVectorList(size_t itemSize, VectorList_t* outV)
{
    outV->capacity = 8;
    outV->itemSize = itemSize;
    outV->count = 0;

    outV->items = malloc(outV->capacity * outV->itemSize);
}

void myCol_AddToVectorList(VectorList_t* v, void* item)
{
    if(v->count == v->capacity)
    {
        // Vector is full
        v->capacity *= 2;
        v->items = realloc(v->items, v->capacity * v->itemSize);
    }

    memcpy((uint8_t*)v->items + v->count * v->itemSize, item, v->itemSize);
    ++v->count;
}

void myCol_RemoveItemFromVectorList(VectorList_t* v, void* item, int (*comparator)(void*, void*))
{
    for(size_t i = 0; i < v->count; ++i)
    {
        void* itemI = (uint8_t*)v->items + v->itemSize * i;

        if(comparator(itemI, item) == 0)
        {
            myCol_RemoveItemAtVectorList(v, i);
            return;
        }  
    }
}

void myCol_RemoveItemAtVectorList(VectorList_t* v, size_t index)
{
    size_t last = v->count - 1;

    if (index < last)
        // Copy the last item to the index slot: index = 2 [A B C D E] -> [A B E D E]
        memcpy((uint8_t*)v->items + index * v->itemSize,
               (uint8_t*)v->items + last  * v->itemSize,
               v->itemSize);

    --v->count;
}

bool myCol_GetItemFromVectorList(VectorList_t* v, size_t index, void* outItem)
{
    if (index >= v->count)
        return false;

    memcpy(outItem, (uint8_t*)v->items + index * v->itemSize, v->itemSize);
    return true;
}

void myCol_DestroyVectorList(VectorList_t* v)
{
    free(v->items);
    v->items = NULL;
    v->count = 0;
    v->itemSize = 0;
}

size_t myCol_VectorListCount(VectorList_t* v)
{
    return v->count;
}

size_t myCol_VectorListCapacity(VectorList_t* v)
{
    return v->capacity;
}


#pragma endregion // VectorList
