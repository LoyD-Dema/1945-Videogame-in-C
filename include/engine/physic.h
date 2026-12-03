#ifndef PHYSIC_H
#define PHYSIC_H
#include "raylib.h"

#include <stdbool.h>
#include <stdint.h>
#include "raylib.h"


#define SET_COLLIDER_POS(boxCollider, posistion) \
boxCollider.collider.x = posistion.x - boxCollider.collider.width * boxCollider.offset.x; \
boxCollider.collider.y = posistion.y - boxCollider.collider.height * boxCollider.offset.y;


typedef enum CollisionLayer
{
    LAYER_None          = 0,
    LAYER_Player        = 2,
    LAYER_Enemy         = 4,
    LAYER_PlayerBullet  = 8,
    LAYER_EnemyBullet   = 16,
} CollisionLayer_t;

typedef struct BoxCollider BoxCollider_t;
typedef void (*OnCollisionFunc)(BoxCollider_t* self, BoxCollider_t* other);

struct BoxCollider
{
    Rectangle collider;
    Vector2 offset;     
    CollisionLayer_t layer; 
    uint32_t mask;   
    OnCollisionFunc onHit;   
    void* owner;   
    bool  isActive;
};

void InitPhysic();
void AddCollider(BoxCollider_t* c);
void RemoveCollider(BoxCollider_t* c);
void CheckCollision();

#endif // PHYSIC_H
