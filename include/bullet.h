#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "my_collection.h"
#include "spriteHandler.h"
#include "physic.h"

typedef enum BulletType {
    Player,
    Enemy,
} BulletType_t;

typedef struct Bullet {
    bool isActive;                  //  1 +
    float baseDamage;               //  4 +
    float speed;                    //  4 +
    Vector2 position;               //  8 +
    Vector2 direction;              //  8 +
    Sprite_t sprite;                // 24 +
    BoxCollider_t bulletCollider;   // 48 =
} Bullet_t;                         // 97 -> 104

void InitBullet();
void UpdateBullets(VectorList_t* v, Queue_t* q);
void DrawBullets(VectorList_t* v);

// Queue
void CreateBullets(Queue_t* q,  BulletType_t type, float damage, float speed, OnCollisionFunc OnCollision);
void CreateBullet(Bullet_t** outB, BulletType_t type, float damage, float speed, OnCollisionFunc OnCollision);
void ReturnBullet(Queue_t* q, Bullet_t* b);
bool GetBullet(Queue_t* q, Bullet_t** outB);
void DestroyBullets(Queue_t* q);
bool CompareTwoBullets(const void* b1, const void* b2);


#endif // BULLET_H