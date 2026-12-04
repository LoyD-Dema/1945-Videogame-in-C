#include "enemy.h"
#include <stddef.h>
#include "bullet.h"
#include "spriteHandler.h"
#include "game.h"
#include <stdlib.h>
#include <math.h>



/* Un tot numero di nemici deve spawnare in riga fuori dallo schermo
 * Scendo piano e appena superano lo 0(y) iniziano a sparare (Bullets from pool)
 * Quando muoino devono segnalare la morte al player e ritornare nella pool
 * Finche non muoino tutte i nemici non ne possono spawnare altri
 * POSSIBILE IMPLEMENTAZIONE: 
 * finche' non muino tutti, solo i nemici volanti (entrano, sparano ed escono) possono spawnare
*/

// Collections
static Queue_t __eQueue;
static Queue_t __bQueue; 
static VectorList_t __activeEnemies;
static VectorList_t __activeBullets;

// Enemy params
static float __yPos;
static float __speed;
static float __spawnRate;
static float __elapsedSpawRate;
static float __fireRate;
static float __elapsedfireRate;
static Color __enemyColor;

// Bullets
static float __baseBulletDamage;
static float __baseBulleSpeed;

// Enemies Group
static int __numEnemiesGroup;
static bool __areEnemiesSpawned;
static int __enemiesAlive;
static float __yPosToReach;

static bool __CompareTwoEnemy(const void* e1, const void* e2)
{
    Enemy_t* a = (Enemy_t*)e1;
    Enemy_t* b = (Enemy_t*)e2;
    return a == b;
}

static void __OnCollision(BoxCollider_t* self, BoxCollider_t* other)
{

    // Enemy hitted

    Enemy_t* e = (Enemy_t*)self->owner;
    if(e->isInvicible)
        return;

    OnEnemyDie(e);
    RemoveCollider(self);
    myCol_RemoveItemFromVectorList(&__activeEnemies, e, __CompareTwoEnemy);
    e->isActive = false;
    myCol_Enqueue(&__eQueue, &e);

    if(--__enemiesAlive == 0)
    { 
        __areEnemiesSpawned = false;
        __yPos = -100;
    }
}
static void __OnCollisionBullets(BoxCollider_t* self, BoxCollider_t* other)
{
    RemoveCollider(self);
    myCol_RemoveItemFromVectorList(&__activeBullets, self->owner, CompareTwoBullets);
    ReturnBullet(&__bQueue, self->owner);
}


static void __CreateEnemy(Enemy_t** outE)
{
    Enemy_t* e = (Enemy_t*)malloc(sizeof(Enemy_t));          // Non tanto cache friendly
    e->position = (Vector2){-100, 0};
    e->sprite = (Sprite_t){4, 37, 32, 32, CENTERED_PIVOT};
    e->score = 10;

    // Collider
    e->enemyCollider.offset = e->sprite.pivot;
    e->enemyCollider.collider = (Rectangle){0, 0, e->sprite.width * GetScale().x, e->sprite.height * GetScale().y};
    SET_COLLIDER_POS(e->enemyCollider, e->position);
    e->enemyCollider.layer = LAYER_Enemy;
    e->enemyCollider.mask = LAYER_PlayerBullet;
    e->enemyCollider.owner = e;
    e->enemyCollider.onHit = __OnCollision;

    e->isActive = false;
    *outE = e;
}


static void __CreateEnemies(Queue_t* q)
{
    myCol_CreateQueue(sizeof(Enemy_t*), q);
    
    for(int i = 0; i < myCol_QueueCapacity(q); ++i)
    {
        Enemy_t* e;
        __CreateEnemy(&e);
        myCol_Enqueue(q, &e);
    }
}




void InitEnemy()
{
    __spawnRate = 1.5f;
    __elapsedSpawRate = __spawnRate;
    __areEnemiesSpawned = false;
    __fireRate = 0.8f;
    __elapsedfireRate = __fireRate;
    __yPos = -100;
    __speed = 100;

    __baseBulletDamage = 15;
    __baseBulleSpeed = 250;

    __numEnemiesGroup = 5;
    __yPosToReach = 100;
    
    CreateBullets(&__bQueue, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
    __CreateEnemies(&__eQueue);
    myCol_CreateVectorList(sizeof(Enemy_t*), &__activeEnemies);
    myCol_CreateVectorList(sizeof(Bullet_t*), &__activeBullets);

    UpdateFn_t updateFn = UpdateEnemy;
    myCol_AddToVectorList(&UpdateList, &updateFn);

    UpdateFn_t drawFn = DrawEnemy;
    myCol_AddToVectorList(&DrawList, &drawFn);
}

void UpdateEnemy()
{
    if(__areEnemiesSpawned)
    {
        if(__yPos > __yPosToReach)
        {
            __elapsedfireRate -= GetFrameTime();

            // Shoot
            if(__elapsedfireRate <= 0)
            {
                __elapsedfireRate = __fireRate;
                for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
                {
                    Enemy_t* e;
                    myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
                    Bullet_t* b;
                    if(!GetBullet(&__bQueue, &b))
                    {
                        CreateBullet(&b, Enemy, __baseBulletDamage, __baseBulleSpeed, __OnCollisionBullets);
                        b->isActive = true;
                    } 
                    if(b != NULL)
                    {
                        b->position.x = e->position.x;
                        b->position.y = e->position.y + 20;
                        SET_COLLIDER_POS(b->bulletCollider, b->position)
                        b->direction = (Vector2){0, 1};

                        myCol_AddToVectorList(&__activeBullets, &b);
                    }
                }
            }
        }
        else
        {
            // Move
            __yPos += __speed * GetFrameTime();
            for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
            {
                Enemy_t* e;
                myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
                e->position.y = __yPos;
                SET_COLLIDER_POS(e->enemyCollider, e->position)

                float a = sinf(GetTime() * 1000 * GetFrameTime()) * 80 + 125;
                e->color = (Color){ 255, 255, 255, (uint8_t)a};

                if(__yPos > __yPosToReach)
                {
                    e->color = WHITE;
                    e->isInvicible = false;
                }
            }
        }
    }
    else
    {
        
        //float startXPos = screenWidth * 0.5f - 32 * GetScale().x *
        
        // Spawn
        for (int i = 0; i < __numEnemiesGroup; ++i)
        {
            Enemy_t* e = NULL;
            if(!myCol_Dequeue(&__eQueue, &e))
            {
                __CreateEnemy(&e);
            }
            char* s = e == NULL ? "YES" : "NO";
            TraceLog(LOG_WARNING, "NULL_%d: %p ", i, e);
            e->isActive = true;
            e->position = (Vector2){200 + i * 100, __yPos};
            SET_COLLIDER_POS(e->enemyCollider, e->position)
            myCol_AddToVectorList(&__activeEnemies, &e);
            AddCollider(&e->enemyCollider);
            
        }

        __areEnemiesSpawned = true;
        __enemiesAlive = __numEnemiesGroup;
    }   

    UpdateBullets(&__activeBullets, &__bQueue);
}

void DrawEnemy()
{
    for(int i = 0; i < myCol_VectorListCount(&__activeEnemies); ++i)
    {
        Enemy_t* e;
        myCol_GetItemFromVectorList(&__activeEnemies, i, &e);
        if(!e->isActive)
            continue;

        DrawSprite(e->sprite, e->position, 0, e->color);
        DrawEnemyCollider(e);
    } 

    DrawBullets(&__activeBullets);
}

void DrawEnemyCollider(Enemy_t* e)
{
        DrawRectangleLines( e->enemyCollider.collider.x,
                            e->enemyCollider.collider.y,
                            e->enemyCollider.collider.width,
                            e->enemyCollider.collider.height,
                            GREEN);
}
