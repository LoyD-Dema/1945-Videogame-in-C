#include "bullet.h"
#include "spriteHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game.h>

static Sprite_t __playerBulletSprite;
static Sprite_t __enemyBulletSprite;

static Sprite_t __GetBulletSprite(BulletType_t type)
{
    switch (type)
    {
        default:
        case BULLET_TYPE_Player:
            return __playerBulletSprite;
        case BULLET_TYPE_Enemy:
            return __enemyBulletSprite;
    }   
}


void __DrawBulletCollider(Bullet_t* e)
{
        DrawRectangleLines( e->bulletCollider.collider.x,
                            e->bulletCollider.collider.y,
                            e->bulletCollider.collider.width,
                            e->bulletCollider.collider.height,
                            GREEN);
}


void InitBullet()
{
    __playerBulletSprite = (Sprite_t){4, 202, 32, 32, CENTERED_PIVOT};
    __enemyBulletSprite = (Sprite_t){268, 169, 32, 32, CENTERED_PIVOT};
}

void UpdateBullets(VectorList_t* v, Queue_t* q)
{
    for(int i = myCol_VectorListCount(v) - 1; i > -1; --i)
    {
        Bullet_t* b;
        if(!myCol_GetItemFromVectorList(v, i, &b))
        {
            TraceLog(LOG_ERROR, "%s: Trying to take a bullet from an ivalid index - %s#%d", __FUNCTION__, __FILE__, __LINE__);
            exit(-1);
        }
        
        if(b->position.y < -100 || b->position.y > screenHeight + 100)
        {
            myCol_RemoveItemAtVectorList(v, i);
            ReturnBullet(q, b);
            continue;
        }
        
        b->position.x += b->speed * b->direction.x * GetFrameTime();
        b->position.y += b->speed * b->direction.y * GetFrameTime();
        SET_COLLIDER_POS(b->bulletCollider, b->position);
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
            exit(-1);
        }

        DrawSprite(b->sprite, b->position, 0, WHITE);
       // __DrawBulletCollider(b);
    }
}

// Queue
void CreateBullets(Queue_t* q, BulletType_t type, float damage, float speed, OnCollisionFunc OnCollision)
{
    myCol_CreateQueue(sizeof(Bullet_t*), q);
    
    for(size_t i = 0; i < myCol_QueueCapacity(q); ++i)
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
    b->direction = (Vector2){0 ,0};


    // Collider
    b->bulletCollider.offset = b->sprite.pivot;
    b->bulletCollider.collider = (Rectangle){0, 0, (b->sprite.width - 15) * GetScale().x, (b->sprite.height - 15) * GetScale().y}; 
    SET_COLLIDER_POS(b->bulletCollider, b->position)

    b->bulletCollider.layer = (type == BULLET_TYPE_Player) ? (LAYER_PlayerBullet) : (LAYER_EnemyBullet);
    b->bulletCollider.mask = (type == BULLET_TYPE_Player) ? (LAYER_Enemy | LAYER_EnemyBullet) : (LAYER_Player | LAYER_PlayerBullet);
    b->bulletCollider.owner = b;
    b->bulletCollider.onHit = OnCollision;
    b->bulletCollider.isActive = false;

    *outB = b;
}

void ReturnBullet(Queue_t* q, Bullet_t* b)
{
    RemoveCollider(&b->bulletCollider);
    myCol_Enqueue(q, &b);
}

bool GetBullet(Queue_t* q, Bullet_t** outB)
{
    Bullet_t* b;
    if(!myCol_Dequeue(q, &b) || b == NULL)
    {   
        return false;
    }
    
    AddCollider(&b->bulletCollider);
    *outB = b;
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

bool CompareTwoBullets(const void* b1, const void* b2)
{
    Bullet_t* a = (Bullet_t*)b1;
    Bullet_t* b = (Bullet_t*)b2;
    return a == b;
}



