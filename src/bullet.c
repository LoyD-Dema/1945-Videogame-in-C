#include "bullet.h"
#include "spriteHandler.h"
#include <stdio.h>

static Sprite_t __playerBulletSprite;
static Sprite_t __enmyBulletSprite;

void InitBullet()
{
    __playerBulletSprite = (Sprite_t){4, 202, 32, 32, CENTERED_PIVOT(32, 32)};
    __enmyBulletSprite = (Sprite_t){268, 169, 32, 32, CENTERED_PIVOT(32, 32)};
}

static Sprite_t* __GetBulletSprite(BulletType_t type)
{
    switch (type)
    {
        default:
        case Player:
            return &__playerBulletSprite;
        case Enemy:
            return &__enmyBulletSprite;
    }
}

void UpdateBullets(BulletQueue_t* q)
{
    for (int i = 0; i < MAX_SIZE; ++i)
    {
        if(!q->bullets[i].isActive)
            continue;

        if( q->bullets[i].position.y < -100)
        {
            Enqueue(q, &q->bullets[i]);
            q->bullets[i].isActive = false;
            continue;
        }

        q->bullets[i].position.y -= q->bullets[i].speed * GetFrameTime();
        q->bullets[i].boxCollider.y =  q->bullets[i].position.y;
    }
}

void DrawBullets(const BulletQueue_t* q)
{
    
    // The type is always the same for the whole q
    Sprite_t* s = __GetBulletSprite(q->bullets[0].type);

    for (int i = 0; i < MAX_SIZE; ++i)
    {
        if(!q->bullets[i].isActive)
        continue;
        
        DrawSprite(*s, q->bullets[i].position, 0, WHITE);
    }
}

void DrawBulletsCollisionRect(const BulletQueue_t* q)
{
    for (int i = 0; i < MAX_SIZE; ++i)
    {
        if(!q->bullets[i].isActive)
        continue;
        
        Rectangle c = q->bullets[i].boxCollider;

        printf("w: %f\n, h: %f\n", c.width, c.height);

        DrawRectangleLines(c.x - c.width * 0.5f, 
                            c.y - c.height * 0.5f, 
                            c.width, c.height, GREEN);
    }
}


// Queue
void InitQueue(BulletQueue_t* q, BulletType_t type, Bullet_t bToCopy)
{
    q->head = 0;
    q->tail = 0;
    q->size = 0;

    for (int i = 0; i < MAX_SIZE; ++i)
    {
        
        q->bullets[i].type = type;
        Sprite_t* s = __GetBulletSprite(type);
        bToCopy.position = (Vector2){-100, 0};
        bToCopy.boxCollider = (Rectangle){bToCopy.position.x, bToCopy.position.y, 
                                    s->width * GetScale().x - 25,
                                    s->height * GetScale().y - 25};
        bToCopy.isActive = false;
        bToCopy.drawCollider = false;
        q->bullets[i] = bToCopy;
        Enqueue(q, &q->bullets[i]);
    }
}

bool IsEmpty(const BulletQueue_t* q) 
{
    return q->size == 0;
}

bool IsFull(const BulletQueue_t* q) 
{
    return q->size == MAX_SIZE;
}

void Enqueue(BulletQueue_t* q, Bullet_t* slot) 
{
    
    if (IsFull(q)) {
        return;
    }

    q->slots[q->tail] = slot;
    q->tail = (q->tail + 1) % MAX_SIZE;
    q->size++;
}

Bullet_t* Dequeue(BulletQueue_t* q) 
{
    if (IsEmpty(q)) {
        return NULL;
    }

    Bullet_t* slot = &(q->bullets[q->head]);
    q->head = (q->head + 1) % MAX_SIZE;
    q->size--;

    return slot;
}

