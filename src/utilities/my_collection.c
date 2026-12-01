#include "my_collection.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>



#pragma region Queue
struct Queue {
    void* items;
    size_t count;
    size_t capacity;
    size_t itemSize;
    size_t tail;
    size_t head;
};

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

size_t myCol_QueueCount(Queue_t* q)
{
    return q->capacity;
}
