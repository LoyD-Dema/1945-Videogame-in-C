#include "bullet.h"
#include "spriteHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game.h>

static Sprite_t __playerBulletSprite;
static Sprite_t __enmyBulletSprite;

static Sprite_t __GetBulletSprite(BulletType_t type)
{
    switch (type)
    {
        default:
        case Player:
            return __playerBulletSprite;
        case Enemy:
            return __enmyBulletSprite;
    }   
}


void __DrawBulletCollider(Bullet_t* e)
{

        float x = e->bulletCollider.collider.x - e->bulletCollider.collider.width * 0.5f;
        float y = e->bulletCollider.collider.y - e->bulletCollider.collider.height * 0.5f;

        DrawRectangleLines(x,
                           y,
                            e->bulletCollider.collider.width,
                            e->bulletCollider.collider.height,
                            GREEN);
}


void InitBullet()
{
    __playerBulletSprite = (Sprite_t){4, 202, 32, 32, CENTERED_PIVOT(32, 32)};
    __enmyBulletSprite = (Sprite_t){268, 169, 32, 32, CENTERED_PIVOT(32, 32)};
}

void UpdateBullets(VectorList_t* v, Queue_t* q)
{
    for(int i = myCol_VectorListCount(v) - 1; i > -1; --i)
    {
        Bullet_t* b;
        if(!myCol_GetItemFromVectorList(v, i, &b))
        {
            TraceLog(LOG_ERROR, "%s: Trying to take a bullet from an ivalid index - %s#%d", __FUNCTION__, __FILE__, __LINE__);
            continue;
        }
        
        if(b->position.y < -100 || b->position.y > screenHeight + 100)
        {
            myCol_RemoveItemAtVectorList(v, i);
            ReturnBullet(q, b);
            continue;
        }
        
        b->position.y += b->speed * b->direction.y * GetFrameTime();
        b->bulletCollider.collider.y = b->position.y; 
    }
}

void DrawBullets(VectorList_t* v)
{
    for(size_t i = 0; i < myCol_VectorListCount(v); ++i)
    {
        Bullet_t* b;
        if(!myCol_GetItemFromVectorList(v, i, &b))
        {
            TraceLog(LOG_ERROR, "%s: Trying to take a bullet from an ivalid index - %s#%d", __FUNCTION__, __FILE__, __LINE__);
            continue;
        }

        DrawSprite(b->sprite, b->position, 0, WHITE);
        __DrawBulletCollider(b);
    }
}

// Queue
void CreateBullets(Queue_t* q, BulletType_t type, float damage, float speed, OnCollisionFunc OnCollision)
{
    myCol_CreateQueue(sizeof(Bullet_t*), q);
    
    for(int i = 0; i < myCol_QueueCapacity(q); ++i)
    {
        Bullet_t* b;
        CreateBullet(&b, type, damage, speed, OnCollision);
        myCol_Enqueue(q, &b);
    }
}

void CreateBullet(Bullet_t** outB, BulletType_t type, float damage, float speed, OnCollisionFunc OnCollision)
{
    Bullet_t* b = (Bullet_t*)malloc(sizeof(Bullet_t));          // Non tanto cache friendly
    b->sprite = __GetBulletSprite(type);
    b->position = (Vector2){-100, 0}; 
    b->baseDamage = damage;
    b->speed = speed;
    b->isActive = false;
    b->direction = (Vector2){0 ,0};


    // Collider
    b->bulletCollider.collider = (Rectangle){b->position.x,        
                                             b->position.y,
                                             (b->sprite.width - 10) * GetScale().x,
                                             (b->sprite.height - 10) * GetScale().y}; 
    b->bulletCollider.layer = type == Player ? LAYER_PlayerBullet : LAYER_EnemyBullet;
    b->bulletCollider.mask = type == Player ? LAYER_Player | LAYER_PlayerBullet : LAYER_Enemy | LAYER_EnemyBullet;
    b->bulletCollider.owner = b;
    b->bulletCollider.onHit = OnCollision;
    b->bulletCollider.isActive = false;

    

    *outB = b;
}

void ReturnBullet(Queue_t* q, Bullet_t* b)
{
    myCol_Enqueue(q, &b);
    b->isActive = false;
}

bool GetBullet(Queue_t* q, Bullet_t** outB)
{
    Bullet_t* b;
    if(!myCol_Dequeue(q, &b) || b == NULL)
    {   
        return false;
    }

    b->isActive = true;
    *outB = b;

    AddCollider(&b->bulletCollider);
    return true;
}

void DestroyBullets(Queue_t* q)
{
    Bullet_t* b;
    while(myCol_Dequeue(q, &b))
    {
        free(b);
    }

    myCol_DestroyQueue(q);
}



