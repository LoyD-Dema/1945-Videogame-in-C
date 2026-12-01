#include "bullet.h"
#include "spriteHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Sprite_t __playerBulletSprite;
static Sprite_t __enmyBulletSprite;

void InitBullet()
{
    __playerBulletSprite = (Sprite_t){4, 202, 32, 32, CENTERED_PIVOT(32, 32)};
    __enmyBulletSprite = (Sprite_t){268, 169, 32, 32, CENTERED_PIVOT(32, 32)};
}


// Queue
void CreateBullets(Queue_t* q, BulletType_t type, float damage, float speed)
{
    myCol_CreateQueue(sizeof(Bullet_t*), q);
    Sprite_t s;

    if(type == Player) s = __playerBulletSprite;
    else if(type == Enemy) s = __enmyBulletSprite;

    for(int i = 0; i < myCol_QueueCapacity(q); ++i)
    {
        Bullet_t* b = (Bullet_t*)malloc(sizeof(Bullet_t));          // Non tanto cache friendly
        b->sprite = s;
        b->position = (Vector2){-100, 0}; 
        b->boxCollider = (Rectangle){b->position.x,        
                                    b->position.y,
                                    b->sprite.width * GetScale().x,
                                    b->sprite.height * GetScale().y}; 
        b->baseDamage = damage;
        b->speed = speed;
        b->isActive = false;
        b->direction = (Vector2){0 ,0};

        myCol_Enqueue(q, &b);
    }
}

void ReturnBullet(Queue_t* q, Bullet_t* b)
{
    myCol_Enqueue(q, &b);
    b->isActive = false;
}

void GetBullet(Queue_t* q, Bullet_t* outB)
{
    Bullet_t* b;
    myCol_Dequeue(q, &b);
    b->isActive = true;
    outB = b;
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

void UpdateBullets(Queue_t* q)
{
    for (int i = 0; i < myCol_QueueCount(q) ; ++i)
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

void DrawBullets(const Queue_t* q)
{
    
    // // The type is always the same for the whole q
    // Sprite_t* s = __GetBulletSprite(q->bullets[0].type);

    // for (int i = 0; i < myCol_QueueCount(q); ++i)
    // {
    //     if(!q->bullets[i].isActive)
    //         continue;
        
    //     DrawSprite(*s, q->bullets[i].position, 0, WHITE);
    // }
}

void DrawBulletsCollisionRect(const Queue_t* q)
{
//     for (int i = 0; i < myCol_QueueCount(q); ++i)
//     {
//         if(!q->bullets[i].isActive)
//         continue;
        
//         Rectangle c = q->bullets[i].boxCollider;

//         DrawRectangleLines(c.x - c.width * 0.5f, 
//                             c.y - c.height * 0.5f, 
//                             c.width, c.height, GREEN);
//     }
}



