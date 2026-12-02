#include "physic.h"
#include "my_collection.h"

static VectorList_t __colliders;

static void __RemoveInactive()
{
    for (int i = myCol_VectorListCount(&__colliders) - 1; i > -1; --i)
    {

        size_t count = myCol_VectorListCount(&__colliders);

        BoxCollider_t* c = NULL;

        myCol_GetItemFromVectorList(&__colliders, i, &c);
        if (c == NULL || !c->isActive)
            myCol_RemoveItemAtVectorList(&__colliders, i);
    }
}

void InitPhysic()
{
    myCol_CreateVectorList(sizeof(BoxCollider_t*), &__colliders);
}

void AddCollider(BoxCollider_t* c)
{
    size_t count = myCol_VectorListCount(&__colliders);

    // Check if __colliders contains c
    for (size_t i = 0; i < count; ++i)
    {
        BoxCollider_t* tmp;
        myCol_GetItemFromVectorList(&__colliders, i , &tmp);
        if (c == tmp)
        {
            c->isActive = true;
            return;
        }
    }

    c->isActive = true;
    myCol_AddToVectorList(&__colliders, &c);
}

void RemoveCollider(BoxCollider_t* c)
{
    if (c != NULL)
        c->isActive = false;
}

void CheckCollision()
{
    __RemoveInactive();

    size_t count = myCol_VectorListCount(&__colliders);
    for (size_t i = 0; i + 1 < count; ++i)
    {
        BoxCollider_t* a; 
        if(!myCol_GetItemFromVectorList(&__colliders, i, &a))
        {
            continue;
        }
        
        if (!a->isActive)
        continue;
        
        
        for (size_t j = i + 1; j < count; ++j)
        {
            BoxCollider_t* b; 
            myCol_GetItemFromVectorList(&__colliders, j, &b);
            if (b == NULL || !b->isActive)
            continue;
            
            if (!a->isActive)
            break;
            
            bool aWantsB = (a->mask & b->layer) != 0;
            bool bWantsA = (b->mask & a->layer) != 0;
            
            if (!aWantsB && !bWantsA)
            continue;
            
            
            if (!CheckCollisionRecs(a->collider, b->collider))
                continue;
            
            TraceLog(LOG_WARNING, "Colliso");
            if (aWantsB && a->onHit)
            a->onHit(a, b);

            if (bWantsA && b->onHit)
                b->onHit(b, a);
        }
    }
}